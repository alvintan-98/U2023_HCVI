
/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_CalDac.cpp
//
// Purpose: Test the CDAC output voltage.
//
// History:
//          03/17/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Chk_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "UnisonDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_CalDac.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_CalDac::runtest(const utl_IPinML& iPins)
{
    double dummyVar(0.0);
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    int verbose(0);
    int testChsPerSeg(1);
    int measSamples(1);
    double vrange(6.0);
    double tpCDacLow(0.0);
    double tpCDacMid(0.0);
    double tpCDacHigh(0.0);
    int numTestPoints(2);
    double tpCDacPercentLimit(0.0);
    double tpCDacOffsetLimit(0.0);

    bool modeHVRange(false);

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestChsPerSeg", testChsPerSeg);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("Vrange", vrange);
    DiagSupportLib::GetCharParameter("TpCDacLow", tpCDacLow);
    DiagSupportLib::GetCharParameter("TpCDacMid", tpCDacMid);
    DiagSupportLib::GetCharParameter("TpCDacHigh", tpCDacHigh);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);

    DiagSupportLib::GetTaskLimits("TpCDacPercentLimit", dummyVar, dummyVar, tpCDacPercentLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("TpCDacOffsetLimit", dummyVar, dummyVar, tpCDacOffsetLimit, 0.0, 0.0, 0.0);

    modeHVRange = (pwrMode == 2) ? true : false;

    std::vector<double> testPoints;

    //Mid point from char param is only used when the number of testpoints is three; otherwise, it is ignored.
    if (numTestPoints == 3) {

        testPoints.push_back(tpCDacLow);
        testPoints.push_back(tpCDacMid);
        testPoints.push_back(tpCDacHigh);

    } else {

        double stepTp = (tpCDacHigh - tpCDacLow)/ (numTestPoints - 1);

        for (int idx = 0; idx < numTestPoints; ++idx) {
            double tp(tpCDacLow + idx * stepTp);
            testPoints.push_back(tp);
        }
    }

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    PinGroupFilter filtGrpSegFirstCh(iPins, MAX_RESOURCES_PER_SEGMENT/testChsPerSeg);
    utl_IPinML iPinSegFirstCh(filtGrpSegFirstCh.PinMLGroup());
    PinML pinSegFirstCh = UTL_GetPinMLFromPgid(iPinSegFirstCh.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    //1. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    //2. Close CDACHVOUT to CAL_FORCE switches on all four segments.
    PD3xDcvUtil::setCalSwitch(iPins, CDAC_CF_ALL, CONNECT);

    //3. Close EXT_FORCE on first PMU channel of each segment.
    PD3xDcvUtil::setPmuExtSwitch(iPinSegFirstCh, PMU_SEQUENTIAL, PMU_CON_EF);

    //4. Connect K_PMU and K_ADC first channel of each segment.
    VI.InitializeMeasure(pins);
    VI.Connect(pinSegFirstCh, VI_TO_DUT, VI_MODE_VM);

    // Since the VI driver sets the FVMI operating mode by default, the firmware will manipuate or
    // disconnect K_PMU when it switches from MI to MV due to the connect state #4 (K_PMU open) for
    // FNMV. To work around the firmware, we need to call VI.StartMeasure to set MV and then
    // connect K_PMU for the special CalDac connection. When we call VI.StartMeasure to actually
    // do the measurement, firmware will not disconnect the K_PMU.
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

    //Do not connect K_PMU and K_ADC in -2V to 25V MV mode
    if (!modeHVRange)
        PD3xDcvUtil::connectChannelSwitch(iPinSegFirstCh, K_ADC | K_PMU, CONNECT);

    //5. Set ADC for MV (Mode1:+/-12.5V  or Mode2:-2V to 25V) Range.
    VI.SetMeasureSamples(pinSegFirstCh, measSamples);
    VI.SetMeasureVRange(pinSegFirstCh, vrange);

    //6. CDAC_HR switch (Mode1: Open or Mode2: Close).
    if (modeHVRange)
        PD3xDcvUtil::setCalSwitch(iPinSegFirstCh, CDAC_HR, CONNECT);
    else
        PD3xDcvUtil::setCalSwitch(iPinSegFirstCh, CDAC_HR, DISCONNECT);

    //10. Repeat step 7 to 8 for all Voltages.
    for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        const double tp = testPoints[tpIdx];
        double tpCalDacFVExpect(tp);
        double tpCalDacFVLoLimit = tp - (fabs(tp)*tpCDacPercentLimit + tpCDacOffsetLimit);
        double tpCalDacFVHiLimit = tp + (fabs(tp)*tpCDacPercentLimit + tpCDacOffsetLimit);
        int tpCalDacFVDlogId = 1000*tpIdx;

        //8.    FV with Cal DAC.
        PD3xDcvUtil::setCalDacFV(iPinSegFirstCh, tp, modeHVRange);

        char tpStr[80];
        sprintf(tpStr, "%g V", tp);
        std::stringstream tpCalDacFVDlogMsg;
        tpCalDacFVDlogMsg << "CDAC " << ((modeHVRange) ? "HV Range " : "LV Range ") << "FV " << tpStr;

        //9. MV with the first ADC channel from each segment.
        FloatM1D tpCalDacFVM1D(pinSegFirstCh.GetNumPins(), 0.0);

        VI.ClearMeasurements(pinSegFirstCh);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinSegFirstCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinSegFirstCh, tpCalDacFVM1D, 0.0);

        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter tpCalDacFVM1DIter(tpCalDacFVM1D, pinItr);

        for (pinItr = iPinSegFirstCh.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double tpCalDacFV(*tpCalDacFVM1DIter);

            if(isSim)
                tpCalDacFV = tpCalDacFVExpect;

            status &= GenericDlog::DLog(
                    /* testID   */ tpCalDacFVDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ tpCalDacFV,
                    /* expected */ tpCalDacFVExpect,
                    /* loLim    */ tpCalDacFVLoLimit,
                    /* hiLim    */ tpCalDacFVHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ tpCalDacFVDlogMsg.str().c_str());
        }

    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_CalDac::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_CalDac::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //10. Open CDAC_HR switch.
    //11. FV with Cal DAC to Low Voltage 0V.
    PD3xDcvUtil::setCalSwitch(iPins, CDAC_HR, DISCONNECT);
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    //12. Open MON_OUTPUT_ENA (MON-OE), K_PMU and K_PMU for all channels.
    //13. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);
}



