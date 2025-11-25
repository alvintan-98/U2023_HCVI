
/*************************************************************************\
 * (c) Copyright 2022, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_ConnectionResistance.cpp
//
// Purpose: Verify resistance from board DUT to the loadboard in within expected magnitudes.
//
// History:
//          12/21/2022 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Vrf_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UnisonDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_ConnectionResistance.h"
#include "vi/diag/VIDiag.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_ConnectionResistance::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    double miRangeCurrent(6.0);
    double mvRangeVoltage(0.0);
    int measSamples(1);
    double measDelay(0.0);
    double fvVal(0.0);
    double iClampVal(0.0);

    double connectionResistanceExpect(0.0);
    double connectionResistanceLoLimit(0.0);
    double connectionResistanceHiLimit(0.0);
    int connectionResistanceDlogId(10000);

    const int NUM_CHANNELS_PER_PMU_IC(8);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MIRangeCurrent", miRangeCurrent);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("FVVal", fvVal);
    DiagSupportLib::GetCharParameter("IClampVal", iClampVal);

    DiagSupportLib::GetTaskLimits("ConnectionResistance", connectionResistanceExpect, connectionResistanceLoLimit, connectionResistanceHiLimit, 0.0, 0.0, 0.0);

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    //1. Check finger board on the instrument.
    bool isFBOn = (isSim) ? true : PD3xDcvUtil::checkFingerBoard(iPins);

    if (!isFBOn)
        return false;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //2. Set PMUs and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    //11. Repeat 3-9 for all channel in the PMUs.
    for (int idxPmuCh = 0; idxPmuCh < NUM_CHANNELS_PER_PMU_IC; ++idxPmuCh) {

        std::map<int,std::map<int,double>> chMIMeas; // indexed by slot, channel, and measurement;
        std::map<int,std::map<int,double>> chMVMeas; // indexed by slot, channel, and measurement;

        //3. Group PMU channels into test channels and load channels (test channel number - 1).
        PinGroupFilter filtGrpTestChs(iPins, NUM_CHANNELS_PER_PMU_IC, idxPmuCh);
        utl_IPinML iPinsTestChs = filtGrpTestChs.PinMLGroup();
        PinML pinMLTestChs(UTL_GetPinMLFromPgid(iPinsTestChs.GetPgid()));

        PinGroupFilter filtGrpLoadChs(iPins, NUM_CHANNELS_PER_PMU_IC, (idxPmuCh-1));
        utl_IPinML iPinsLoadChs = filtGrpLoadChs.PinMLGroup();
        PinML pinMLLoadChs(UTL_GetPinMLFromPgid(iPinsLoadChs.GetPgid()));

        PinML pinMLGrpChs = pinMLLoadChs+pinMLTestChs; //this will make channels datalog in order
        utl_IPinML iPinsGrpChs = UTL_GetInternalPinML(pinMLGrpChs);

        //4. Set test channels to FV 1.5V with 2mA current clamps.
        VIDIAG.ForceDCV(pinMLTestChs, VI_FORCE_V, fvVal, mvRangeVoltage, iClampVal);

        //5. Set load channels to FV 0V with 2mA current clamps.
        if (idxPmuCh != 0)
            VIDIAG.ForceDCV(pinMLLoadChs, VI_FORCE_V, 0.0, mvRangeVoltage, iClampVal);

        //6. Connect test channels and load channels to DUT.
        VI.Connect(pinMLGrpChs, VI_TO_DUT, VI_MODE_LOCAL);

        hwc.usDelay().wait(reg.getTag(5000).get()); // wait 5ms

        //8. Set test channels to MV HP range (Mode1: 12.5V; Mode2: 25V), samples, and sample rate and measure.
        VI.SetMeasureSamples(pinMLGrpChs, measSamples);
        VI.SetMeasureVRange(pinMLGrpChs, mvRangeVoltage);
        VI.SetMeasureDelay(pinMLGrpChs, measDelay);

        FloatM1D chMVMeasM1D(pinMLGrpChs.GetNumPins(), 0.0);

        VI.ClearMeasurements(pinMLGrpChs);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinMLGrpChs, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinMLGrpChs, chMVMeasM1D, 0.0);

        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter chMVMeasM1DIter(chMVMeasM1D, pinItr);

        for (pinItr = iPinsGrpChs.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double chMVMeasVal(*chMVMeasM1DIter);

            if(isSim)
                chMVMeasVal = (idxPmuCh == (chan%8)) ? fvVal : 0.0;

            chMVMeas[slot][chan] = chMVMeasVal;

            if (verbose & SUPPORT_INFO) {

                if (idxPmuCh == (chan%8))
                    status &= GenericDlog::DLog(
                            /* testID   */ 1000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ chMVMeasVal,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE Test Channel FV Voltage at DUT");

                else
                    status &= GenericDlog::DLog(
                            /* testID   */ 2000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ chMVMeasVal,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE Load Channel FV Voltage at DUT");
            }
        }

        //7. Set test channels to MI 4mA range, samples, and sample rate and measure.
        VI.SetMeasureSamples(pinMLGrpChs, measSamples);
        VI.SetMeasureIRange(pinMLGrpChs, miRangeCurrent);
        VI.SetMeasureDelay(pinMLGrpChs, measDelay);

        FloatM1D chMIMeasM1D(pinMLGrpChs.GetNumPins(), 0.0);

        VI.ClearMeasurements(pinMLGrpChs);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinMLGrpChs, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinMLGrpChs, chMIMeasM1D, 0.0);

        utl_IRWFloatM1DIter chMIMeasM1DIter(chMIMeasM1D, pinItr);

        for (pinItr = iPinsGrpChs.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double chMIMeasVal(*chMIMeasM1DIter);

            if(isSim)
                chMIMeasVal = (idxPmuCh == (chan%8)) ? fvVal/1000.0 : -fvVal/1000.0;

            chMIMeas[slot][chan] =  chMIMeasVal;

            if (verbose & SUPPORT_INFO) {

                if (idxPmuCh == (chan%8))
                    status &= GenericDlog::DLog(
                            /* testID   */ 5000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ chMIMeasVal,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ "VERBOSE Test Channel MI Current at DUT");

                else
                    status &= GenericDlog::DLog(
                            /* testID   */ 6000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ chMIMeasVal,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ "VERBOSE Load Channel MI Current at DUT");
            }
        }

        //9. Calculate test channel contact resistance for test channels ((MV_testCh – MV_loadCh)/MI_testCh – 1KOhms) and datalog.
        for (pinItr = iPinsGrpChs.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            int pmuChan = chan%NUM_CHANNELS_PER_PMU_IC;

            if (pmuChan != idxPmuCh)
                continue;

            double testChMV = chMVMeas[slot][chan];
            double loadChMV = (pmuChan == 0) ? 0.0 : chMVMeas[slot][chan-1];
            double testChMI = chMIMeas[slot][chan];


            double connectionResistance = (testChMV-loadChMV)/testChMI - 1000.0; //Note: negative resistance values are accepted in this test because of FingerBoard hardware limitations

            if(isSim)
                connectionResistance = connectionResistanceExpect;

            status &= GenericDlog::DLog(
                    /* testID   */ connectionResistanceDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ connectionResistance,
                    /* expected */ connectionResistanceExpect,
                    /* loLim    */ connectionResistanceLoLimit,//TR_NO_FLOAT,
                    /* hiLim    */ connectionResistanceHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_OHM,
                    /* comment  */ "Channel DUT connection resistance");
        }

        //10. Disconnect test and load channels.
        VI.Disconnect(pinMLGrpChs);
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_ConnectionResistance::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_vrf_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_ConnectionResistance::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //12. Set PMUs, and ADCs to Default state.
    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);
}
