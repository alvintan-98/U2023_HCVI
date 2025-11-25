
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_ComparatorChk.cpp
//
// Purpose: Test the Comparators functions and connections.
//
// History:
//          06/15/2021 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Chk_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UnisonDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_ComparatorChk.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_ComparatorChk::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int pwrMode(0);
    int verbose(0);
    int measSamples(1);
    double mvRangeVoltage(6.0);
    double levelVoh(0.0);
    double levelVol(0.0);
    int numTestPoints(2);
    double tpVoltFromComp1(0.0);
    double tpVoltFromComp2(0.0);
    double tpVoltFromComp3(0.0);
    double shortChkLevelVoh(0.0);
    double shortChkLevelVol(0.0);
    double shortChkFV(0.0);

    bool modeHVRange(false);

    double comparatorLevelHighExpect(0.0);
    double comparatorLevelHighLoLimit(0.0);
    double comparatorLevelHighHiLimit(0.0);

    double comparatorLevelLowExpect(0.0);
    double comparatorLevelLowLoLimit(0.0);
    double comparatorLevelLowHiLimit(0.0);

    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MVRangeVoltage", mvRangeVoltage);
    DiagSupportLib::GetCharParameter("LevelVoh", levelVoh);
    DiagSupportLib::GetCharParameter("LevelVol", levelVol);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("TpVoltFromComp1", tpVoltFromComp1);
    DiagSupportLib::GetCharParameter("TpVoltFromComp2", tpVoltFromComp2);
    DiagSupportLib::GetCharParameter("TpVoltFromComp3", tpVoltFromComp3);
    DiagSupportLib::GetCharParameter("ShortChkLevelVoh", shortChkLevelVoh);
    DiagSupportLib::GetCharParameter("ShortChkLevelVol", shortChkLevelVol);
    DiagSupportLib::GetCharParameter("ShortChkFV", shortChkFV);

    DiagSupportLib::GetTaskLimits("ComparatorLevelHigh", comparatorLevelHighExpect, comparatorLevelHighLoLimit, comparatorLevelHighHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("ComparatorLevelLow", comparatorLevelLowExpect, comparatorLevelLowLoLimit, comparatorLevelLowHiLimit, 0.0, 0.0, 0.0);

    modeHVRange = (pwrMode == 2) ? true : false;

    std::vector<double> testPoints;

    //Mid point from char param is only used when the number of testpoints is three; otherwise, it is ignored.
    if (numTestPoints == 3) {

        testPoints.push_back(tpVoltFromComp1);
        testPoints.push_back(tpVoltFromComp2);
        testPoints.push_back(tpVoltFromComp3);

    } else {

        double stepTp = (tpVoltFromComp3 - tpVoltFromComp1)/ (numTestPoints - 1);

        for (int idx = 0; idx < numTestPoints; ++idx) {
            double tp(tpVoltFromComp1 + idx * stepTp);
            testPoints.push_back(tp);
        }
    }

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);

    VI.InitializeMeasure(pins);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);

    //2. Close CDACHVOUT to CAL_FORCE switches on all four segments.
    PD3xDcvUtil::setCalSwitch(iPins, CDAC_CF_ALL, CONNECT);

    //3. Close EXT_FORCE on all channels
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, PMU_CON_EF);

    //4. Open K_PMU and K_ADC for all channels.

    // Since the VI driver sets the FVMI operating mode by default, the firmware will manipuate or
    // disconnect K_PMU when it switches from MI to MV due to the connect state #4 (K_PMU open) for
    // FNMV. To work around the firmware, we need to call VI.StartMeasure to set MV and then
    // connect K_PMU for the special CalDac connection. When we call VI.StartMeasure to actually
    // do the measurement, firmware will not disconnect the K_PMU.
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    //5. Set ADC for MV (Mode1:+/-12.5V or Mode2:0V to 25V) Range.
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureVRange(pins, mvRangeVoltage);

    //7. Set Comparators Voh and Vol.
    DIGITAL.SetVohVol(pins, levelVoh, levelVol);

    //6. Close MON-OE for all channels.
    //8. Set PMU even channels to mon shift to 0V (MON-Shift 0101b) and scale gain 1 (MON-Scale 100b).
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE | PMU_MON_SCALE_WE, 0x1, PMU_MON_SHIFT_0V, 0x4);
    PD3xDcvUtil::setPmuCompMonEnaSelInv(iPins, PMU_PARALLEL, PMU_COMP_MON_OE_WE, 0x1, 0x0);

    //13. Repeat 9-12 for all FV voltages.
    for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        const double tp = testPoints[tpIdx];
        const int tpDlogId = tpIdx*10000;

        //9. FV with Cal DAC away from comparator Voh voltage.
        PD3xDcvUtil::setCalDacFV(iPins, tp, modeHVRange);
        hwc.usDelay().wait(reg.getTag(5000).get()); // wait 5ms, gives time for comparators to stabilize

        //12. Repeat 10-11 for Comparator Vol/CompB.
        for (int compIdx = 0; compIdx < COMP_MAX; ++compIdx) { //0:Voh     1:Vol

            double voLevel = (compIdx == VOH) ? levelVoh : levelVol;
            bool compOutput = (voLevel < tp);
            compOutput = (compIdx == VOH) ? compOutput : !compOutput;
            int diagSelComp =  (compIdx == VOH) ? 0x6 : 0x7;

            double compAnaExpect = (compOutput) ? comparatorLevelHighExpect : comparatorLevelLowExpect;
            double compAnaLoLimit = (compOutput) ? comparatorLevelHighLoLimit : comparatorLevelLowLoLimit;
            double compAnaHiLimit = (compOutput) ? comparatorLevelHighHiLimit : comparatorLevelLowHiLimit;
            int compAnaDlogId = (compIdx == VOH) ? 0 : 1000000;
            compAnaDlogId += tpDlogId;
            int compDigDlogId = compAnaDlogId + 1000;

            int compDigExpect = (compOutput) ? 1 : 0;

            char voLevelStr[80];
            sprintf(voLevelStr, "%g V ", voLevel);
            char vinVoltStr[80];
            sprintf(vinVoltStr, "Vin @ %g V ", tp);
            std::stringstream commonDlogMsgStream;
            commonDlogMsgStream << "Comparator " << ((compIdx == VOH) ? "Voh" : "Vol") << " @ " << voLevelStr << vinVoltStr;

            std::string compAnaDlogMsg = commonDlogMsgStream.str() + "Analog Output";
            std::string compDigDlogMsg = commonDlogMsgStream.str() + "Digital Output";

            //10. Set channel PMU mon input to Vpos to Diag, Vneg to GND, and Diag to CompA.
            PD3xDcvUtil::setPmuMonVoutSrc(iPins, PMU_PARALLEL, PMU_SEL_DIAG_WE | PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, diagSelComp, 0x2, 0x0);

            //11. Read the digital state and MV (8 samples) the output voltage of the comparator for Voh and datalog.
            FloatM1D compAnaLevelM1D(pins.GetNumPins(), 0.0);
            DigitalCmpStateM1D compDigLevelM1D(pins.GetNumPins(), DIGITAL_CMP_STATE_LOW);

            VI.ClearMeasurements(pins);//Clear measurement buffer/fifo 
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pins, compAnaLevelM1D, 0.0);

            DIGITAL.ReadCompareState(pins, compDigLevelM1D, DIGITAL_CMP_STATE_HIGH);

            utl_IPinMLIter pinItr;
            utl_IRWFloatM1DIter compAnaLevelM1DIter(compAnaLevelM1D, pinItr);
            utl_IRWEnumM1DIter compDigLevelM1DIter(compDigLevelM1D, pinItr);

            for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                double compAnaLevel(*compAnaLevelM1DIter);
                int compDigLevel(0);

                if (compIdx == VOH)
                    compDigLevel = ((*compDigLevelM1DIter == DIGITAL_CMP_STATE_HIGH) || (*compDigLevelM1DIter == DIGITAL_CMP_STATE_REVERSE)) ? 1 : 0;
                else
                    compDigLevel = ((*compDigLevelM1DIter == DIGITAL_CMP_STATE_LOW) || (*compDigLevelM1DIter == DIGITAL_CMP_STATE_REVERSE)) ? 1 : 0;

                if(isSim) {
                    compAnaLevel = compAnaExpect;
                    compDigLevel = compDigExpect;
                }

                status &= GenericDlog::DLog(
                        /* testID   */ compAnaDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ compAnaLevel,
                        /* expected */ compAnaExpect,
                        /* loLim    */ compAnaLoLimit,
                        /* hiLim    */ compAnaHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ compAnaDlogMsg.c_str());

                status &= GenericDlog::DLog(
                        /* testID   */ compDigDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ compDigLevel,
                        /* expected */ compDigExpect,
                        /* loLim    */ compDigExpect,
                        /* hiLim    */ compDigExpect,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_INT,
                        /* comment  */ compDigDlogMsg.c_str());

            }
        }
    }


    //17. FV with Cal DAC.
    PD3xDcvUtil::setCalDacFV(iPins, shortChkFV, modeHVRange);

    //18. Set all channels Comparator Voh and Vol.
    DIGITAL.SetVohVol(pins, shortChkLevelVoh, shortChkLevelVol);

    //22. Repeat 18-21 for Comparator Vol.
    for (int compIdx = 0; compIdx < COMP_MAX; ++compIdx) { //0:Voh     1:Vol

        double vohLevel = (compIdx == VOH) ? shortChkLevelVol : shortChkLevelVoh;
        double volLevel = (compIdx == VOH) ? shortChkLevelVol : shortChkLevelVoh;

        std::stringstream compShortConnChkDlogMsg;
        compShortConnChkDlogMsg << "Short connection on comparator " << ((compIdx == VOH) ? "Voh" : "Vol");
        int compShortConnChkDlogId = 2000000 + ((compIdx == VOH) ? 0 : 10000);

        //21. Repeat 18-20 for all channels in each segment.
        for (int segChIdx = 0; segChIdx < MAX_RESOURCES_PER_SEGMENT; ++segChIdx) {

            PinGroupFilter filtGrpPerSegCh(iPins, MAX_RESOURCES_PER_SEGMENT, segChIdx);
            utl_IPinML iPinPerSegCh(filtGrpPerSegCh.PinMLGroup());
            PinML pinPerSegChh = UTL_GetPinMLFromPgid(iPinPerSegCh.GetPgid());

            //Skip if load or drive pin is missing.
            if (pinPerSegChh.GetNumPins() <= 0)
                continue;

            //19. Set one channel per segment Comparators Voh to Vol voltage.
            DIGITAL.SetVohVol(pinPerSegChh, vohLevel, volLevel);
            hwc.usDelay().wait(reg.getTag(5000).get()); // wait 5ms, gives time for comparators to stabilize

            //20. Check that only selected channels are low while the other channels are high and datalog.
            DigitalCmpStateM1D compDigLevelM1D(pins.GetNumPins(), DIGITAL_CMP_STATE_LOW);

            DIGITAL.ReadCompareState(pins, compDigLevelM1D, DIGITAL_CMP_STATE_HIGH);

            utl_IPinMLIter pinItr;
            utl_IRWEnumM1DIter compDigLevelM1DIter(compDigLevelM1D, pinItr);

            //Set result map to initial state.
            std::map<int,std::map<int,bool>> segChsResult; //indexed by slot, segment, result
            for (pinItr = iPinPerSegCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                int segNum = chan/MAX_RESOURCES_PER_SEGMENT;

                segChsResult[slot][segNum] = true;
            }


            for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                int segChan = chan%MAX_RESOURCES_PER_SEGMENT;
                int segNum = chan/MAX_RESOURCES_PER_SEGMENT;

                int compDigLevel(0);

                if (compIdx == VOH)
                    compDigLevel = (*compDigLevelM1DIter == DIGITAL_CMP_STATE_HIGH || *compDigLevelM1DIter == DIGITAL_CMP_STATE_REVERSE) ? 1 : 0;
                else
                    compDigLevel = (*compDigLevelM1DIter == DIGITAL_CMP_STATE_LOW || *compDigLevelM1DIter == DIGITAL_CMP_STATE_REVERSE) ? 1 : 0;

                if (!((compDigLevel == 0 && segChan == segChIdx) || (compDigLevel == 1 && segChan != segChIdx)))
                    segChsResult[slot][segNum] &= false;
            }

            for (pinItr = iPinPerSegCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                int segNum = chan/MAX_RESOURCES_PER_SEGMENT;

                if(isSim)
                    segChsResult[slot][segNum] = true;

                status &= GenericDlog::DLog(
                        /* testID   */ compShortConnChkDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ (segChsResult[slot][segNum]) ? 0 : 1,
                        /* expected */ 0,
                        /* loLim    */ 0,
                        /* hiLim    */ 0,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_INT,
                        /* comment  */ compShortConnChkDlogMsg.str().c_str());

            }
            //Part of step 18.
            DIGITAL.SetVohVol(pinPerSegChh, shortChkLevelVoh, shortChkLevelVol);
        }
    }


    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_ComparatorChk::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_ComparatorChk::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //14. Set all channels to mon shift to default (2.5V MON-Shift 1010b).
    //15. Open MON-OE for all PMU channels.
    PD3xDcvUtil::setPmuCompMonEnaSelInv(iPins, PMU_PARALLEL, PMU_COMP_MON_OE_WE, 0x0, 0x0);
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE, 0x0, PMU_MON_SHIFT_DEFAULT, 0x0);

    //16. Set all PMU channels mon input to Default.
    PD3xDcvUtil::setPmuMonVoutSrc(iPins, PMU_PARALLEL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, PMU_SEL_VPOS_DEFAULT, PMU_SEL_VNEG_DEFAULT);

    //23. FV 0V with Cal DAC.
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    //24. Close EXT_FORCE on all channels
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //25. Close CDACHVOUT to CAL_FORCE switches on all four segments.
    PD3xDcvUtil::setCalSwitch(iPins, CDAC_CF_ALL, DISCONNECT);

    //26. Set PMUs, ADCs, and Cal DAC to Default state.
    DIGITAL.SetVohVol(pins, 0.0, 0.0);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

}

