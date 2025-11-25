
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
// Module: PD3x_DutIO.cpp
//
// Purpose: Check the continuity of the board's path to the DUT.
//
// History:
//          05/01/2020 Hossein Moghadam  Rev. 1.0  Created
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
#include "PD3x_DutIO.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_DutIO::runtest(const utl_IPinML& iPins)
{
    double dummyVar(0.0);
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);
    int measSamples(1);
    double mvRangeVoltage(6.0);
    double fvRefDut(0.0);
    double fvRefVcom(0.0);
    double fvRefDutOffsetLimit(0.0);
    double fvRefVcomOffsetLimit(0.0);

    double actFVRefDut(0.0);
    double stepFVRefDut(0.0);

    double actFVRefVcom(0.0);
    double stepFVRefVcom(0.0);

    const int NUM_CHANNELS_PER_PMU_IC(8);
    const int NUM_PMU_IC_PER_BOARD(MAX_CHANNELS_PER_BOARD/NUM_CHANNELS_PER_PMU_IC);
    const int NUM_VCOM_PER_BOARD(4);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("FVRefDut", fvRefDut);
    DiagSupportLib::GetCharParameter("FVRefVcom", fvRefVcom);

    DiagSupportLib::GetTaskLimits("FVRefDutOffsetLimit", dummyVar, dummyVar, fvRefDutOffsetLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("FVRefVcomOffsetLimit", dummyVar, dummyVar, fvRefVcomOffsetLimit, 0.0, 0.0, 0.0);

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    PinGroupFilter filtGrpVcomCh(iPins, MAX_RESOURCES_PER_SEGMENT); //Vcom0 to Vcom3 correspond to pins on Segment1 to Segment4, respectively.
    utl_IPinML iPinVcomCh(filtGrpVcomCh.PinMLGroup());
    PinML pinVcomCh = UTL_GetPinMLFromPgid(iPinVcomCh.GetPgid());

    actFVRefDut = fvRefDut*8000.0/8250.0; //8 1kohm FB series resistors, 150ohm EXT_FORCE switch, and 100ohms CalDac output resistor
    stepFVRefDut = actFVRefDut/8.0;

    //Because of the series resistors on the FingerBoard, the voltage coming through the 8th channel of PMU IC will be
    //divided by the resistors and appear at the DUT of each PMU channel

    std::vector<double> mvFVRefDutExpect;
    std::vector<double> mvFVRefDutLoLimit;
    std::vector<double> mvFVRefDutHiLimit;

    for (int idxChDutLim = 0; idxChDutLim < NUM_CHANNELS_PER_PMU_IC; ++idxChDutLim) {
        double expect = (idxChDutLim + 1.0) * stepFVRefDut;
        double loLimit = expect - fvRefDutOffsetLimit;
        double hiLimit = expect + fvRefDutOffsetLimit;

        mvFVRefDutExpect.push_back(expect);
        mvFVRefDutLoLimit.push_back(loLimit);
        mvFVRefDutHiLimit.push_back(hiLimit);
    }

    actFVRefVcom = fvRefVcom*4000.0/4050.0; //4 1kohm FB series resistors and 50ohms Mid-Swing output buffer resistor
    stepFVRefVcom = actFVRefVcom/4.0;

    //Because of the series resistors on the FingerBoard for VCOM, the voltage coming throught VCOM3 will be
    //divided by the resistors and change the ground level of the ADCs on each segment by the voltage value at each VCOM DUT pin.

    std::vector<double> mvFVRefVcomExpect;
    std::vector<double> mvFVRefVcomLoLimit;
    std::vector<double> mvFVRefVcomHiLimit;
    std::vector<std::string> mvFVRefVcomDlogMsg;

    for (int idxVcomLim = 0; idxVcomLim < NUM_VCOM_PER_BOARD; ++idxVcomLim) {
        double expect = -1.0*((idxVcomLim + 1.0) * stepFVRefVcom);
        double loLimit = expect - fvRefVcomOffsetLimit;
        double hiLimit = expect + fvRefVcomOffsetLimit;

        mvFVRefVcomExpect.push_back(expect);
        mvFVRefVcomLoLimit.push_back(loLimit);
        mvFVRefVcomHiLimit.push_back(hiLimit);

        std::stringstream vcomDlogMsg;
        vcomDlogMsg << "Vcom" << idxVcomLim << " DUT connection";
        mvFVRefVcomDlogMsg.push_back(vcomDlogMsg.str());
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    //1. Check finger board on the instrument.
    bool isFBOn = (isSim) ? true : PD3xDcvUtil::checkFingerBoard(iPins);

    if (!isFBOn)
        return false;

    //2. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    // Since the VI driver sets the FVMI operating mode by default, the firmware will manipuate or
    // disconnect K_PMU when it switches from MI to MV due to the connect state #4 (K_PMU open) for
    // FNMV. To work around the firmware, we need to call VI.StartMeasure to set MV and then
    // connect K_PMU for the special CalDac connection. When we call VI.StartMeasure to actually
    // do the measurement, firmware will not disconnect the K_PMU.
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    //3. Close CDACHVOUT to CAL_FORCE switches on all four segments.
    PD3xDcvUtil::setCalSwitch(iPins, CDAC_CF_ALL, CONNECT);

    const double pmuChsRatio = 1.0/NUM_PMU_IC_PER_BOARD;
    for (int idxPmuIC = 0; idxPmuIC < NUM_PMU_IC_PER_BOARD; ++idxPmuIC) {
        PinGroupFilter filtMVChs(iPins, MAX_CHANNELS_PER_BOARD, pmuChsRatio, idxPmuIC);
        utl_IPinML iPinsMVChs = filtMVChs.PinMLGroup();
        PinML pinMLMVChs(UTL_GetPinMLFromPgid(iPinsMVChs.GetPgid()));

        PinGroupFilter filtGrpFVRefDutChs(iPinsMVChs, NUM_CHANNELS_PER_PMU_IC, 7); //pin group corresponding to 8th channel of every PMU IC
        utl_IPinML iPinsFVRefDutChs = filtGrpFVRefDutChs.PinMLGroup();
        PinML pinMLFVRefDutChs(UTL_GetPinMLFromPgid(iPinsFVRefDutChs.GetPgid()));


        //4. Close EXT_FORCE and K_PMU on 8th PMU channel.
        PD3xDcvUtil::connectChannelSwitch(iPinsFVRefDutChs, K_PMU, CONNECT);

        PD3xDcvUtil::setPmuExtSwitch(iPinsFVRefDutChs, PMU_SEQUENTIAL, PMU_CON_EF);

        //5. Close K_ADC and for all PMU channels.
        PD3xDcvUtil::connectChannelSwitch(iPinsMVChs, K_ADC, CONNECT);

        //6. Set ADC to +/-12.5V MV.
        VI.SetMeasureSamples(pinMLMVChs, measSamples);
        VI.SetMeasureVRange(pinMLMVChs, mvRangeVoltage);

        //7. Open CDAC_HR switch.
        //8. FV 8.35V with Cal DAC.
        PD3xDcvUtil::setCalDacFV(iPinsFVRefDutChs, fvRefDut, false);

        //9. MV on all channels.
        //10. If the 7 channels of a PMU pass, then datalog the 8th channel as passing.
        FloatM1D mvFVRefDutM1D(pinMLMVChs.GetNumPins(), 0.0);

        VI.ClearMeasurements(pinMLMVChs);//Clear measurement buffer/fifo 
        VI.StartMeasure(pinMLMVChs, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pinMLMVChs, mvFVRefDutM1D, 0.0);

        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter mvFVRefDutM1DIter(mvFVRefDutM1D, pinItr);


        bool pmuICStatus(true);
        for (pinItr = iPinsMVChs.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();
            int pmuChan = chan%NUM_CHANNELS_PER_PMU_IC;
            int mvFVRefDutDlogId = pmuChan * 10000;


            if((pmuChan != 7) || (verbose & SUPPORT_INFO)) {

                double mvFVRefDut(*mvFVRefDutM1DIter);
                if(isSim)
                    mvFVRefDut = mvFVRefDutExpect[pmuChan];

                pmuICStatus &= GenericDlog::DLog(
                        /* testID   */ mvFVRefDutDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ mvFVRefDut,
                        /* expected */ mvFVRefDutExpect[pmuChan],
                        /* loLim    */ mvFVRefDutLoLimit[pmuChan],
                        /* hiLim    */ mvFVRefDutHiLimit[pmuChan],
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ "Channel DUT connection");

            } else {
                //The FV channel will measure a passing voltage whether it is connected to the DUT or not.
                //Therefore, its connection to the DUT is determined by the the other channels showing a passing condition
                //as a missing FV will cause all other channel to measure no voltage.
                status &= GenericDlog::DLog(
                        /* testID   */ mvFVRefDutDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ (pmuICStatus ? 1 : 0),
                        /* expected */ 1,
                        /* loLim    */ 1,
                        /* hiLim    */ 1,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_INT,
                        /* comment  */ "Channel DUT connection");

                pmuICStatus = true;
            }
        }

        //  Open EXT_FORCE switches for PMU IC.
        PD3xDcvUtil::setPmuExtSwitch(iPinsFVRefDutChs, PMU_PARALLEL, 0x0);
    }

    //11. FV 0V with Cal DAC.
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    //12. Open K_ADC, K_PMU, EXT_FORCE, and CDACHVOUT to CAL_FORCE switches for all PMU channels.
    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    //13. Close GND_SENSE_241-320 to Cal_TIE_PT1 and BD_CAL_HS to Cal_TIE_PT1.
    //14. Close CDACHVOUT0 to BD_CAL_HS.
    PD3xDcvUtil::setCalSwitch(iPins, GS4_TIE | CAL_HS_TIE | CDAC1_HS, CONNECT);

    //15. Close MON-OE on 1st PMU channel of each segment.
    //16. Set 1st PMU channel of each segment mon output to GND (Vpos 0V; Vneg 0V; 000b), scale gain 1 (MON-Scale 100b), mon shift to 0 (MON-Shift 1010b).
    PD3xDcvUtil::setPmuMonVoutSrc(iPinVcomCh, PMU_SEQUENTIAL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, 0x0, 0x0);
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinVcomCh, PMU_SEQUENTIAL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE | PMU_MON_SCALE_WE, 0x1, PMU_MON_SHIFT_0V, 0x4);

    //17. FV 4.05V with Cal DAC.
    PD3xDcvUtil::setCalDacFV(iPinVcomCh, fvRefVcom, false);

    //18. MV on all 1st channels of each segment.
    FloatM1D mvFVRefVcomM1D(pinVcomCh.GetNumPins(), 0.0);

    VI.ClearMeasurements(pinVcomCh);//Clear measurement buffer/fifo 
    VI.StartMeasure(pinVcomCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(pinVcomCh, mvFVRefVcomM1D, 0.0);

    utl_IPinMLIter pinItr;

    utl_IRWFloatM1DIter mvFVRefVcomM1DIter(mvFVRefVcomM1D, pinItr);

    //19. If VCOM0-2 pass, then datalog VCOM 3 as passing.
    bool vcomStatus(true);
    for (pinItr = iPinVcomCh.Begin(); !pinItr.End(); ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        int vcomNum = chan/MAX_RESOURCES_PER_SEGMENT;
        int mvFVRefVcomDlogId = vcomNum * 10000 + 100000;


        if((vcomNum != 3) || (verbose & SUPPORT_INFO)) {

            double mvFVRefVcom(*mvFVRefVcomM1DIter);
            if(isSim)
                mvFVRefVcom = mvFVRefVcomExpect[vcomNum];

            vcomStatus &= GenericDlog::DLog(
                    /* testID   */ mvFVRefVcomDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ mvFVRefVcom,
                    /* expected */ mvFVRefVcomExpect[vcomNum],
                    /* loLim    */ mvFVRefVcomLoLimit[vcomNum],
                    /* hiLim    */ mvFVRefVcomHiLimit[vcomNum],
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ mvFVRefVcomDlogMsg[vcomNum].c_str());

        } else {
            //The VCOM3 will measure a passing voltage whether it is connected to the DUT or not.
            //Therefore, its connection to the DUT is determined by the the other VCOMs showing a passing condition
            //as a missing VCOM3 connection will cause all other channel to measure a failing condition voltage.
            status &= GenericDlog::DLog(
                    /* testID   */ mvFVRefVcomDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ (vcomStatus ? 1 : 0),
                    /* expected */ 1,
                    /* loLim    */ 1,
                    /* hiLim    */ 1,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_INT,
                    /* comment  */ mvFVRefVcomDlogMsg[vcomNum].c_str());

            vcomStatus = true;
        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_DutIO::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_DutIO::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE | PMU_MON_SCALE_WE, 0x0, PMU_MON_SHIFT_DEFAULT, 0x4);
    PD3xDcvUtil::setPmuMonVoutSrc(iPins, PMU_PARALLEL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, PMU_SEL_VPOS_DEFAULT, PMU_SEL_VNEG_DEFAULT);

    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);
}



