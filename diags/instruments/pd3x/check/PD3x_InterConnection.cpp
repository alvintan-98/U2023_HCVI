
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
// Module: PD3x_InterConnection.cpp
//
// Purpose: Check the SPI interface to switches and modules on the board.
//
// History:
//          03/10/2020 Hossein Moghadam  Rev. 1.0  Created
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
#include "PD3x_InterConnection.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_InterConnection::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    int numLoops(1);
    int verbose(0);
    int measSamples(1);
    double vrange(6.0);
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    DiagSupportLib::GetTaskParameter("NumLoops", numLoops, 1);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("Vrange", vrange);

    double calDacToAdcPathClosedExpect(0.0);
    double calDacToAdcPathClosedLoLimit(0.0);
    double calDacToAdcPathClosedHiLimit(0.0);
    int calDacToAdcPathClosedDlogId(0);

    double kAdcOpenExpect(0.0);
    double kAdcOpenLoLimit(0.0);
    double kAdcOpenHiLimit(0.0);
    int kAdcOpenDlogId(0);

    double kPmuOpenExpect(0.0);
    double kPmuOpenLoLimit(0.0);
    double kPmuOpenHiLimit(0.0);
    int kPmuOpenDlogId(0);

    double extForceOpenExpect(0.0);
    double extForceOpenLoLimit(0.0);
    double extForceOpenHiLimit(0.0);
    int extForceOpenDlogId(0);

    double extSenseClosedExpect(0.0);
    double extSenseClosedLoLimit(0.0);
    double extSenseClosedHiLimit(0.0);
    int extSenseClosedDlogId(0);

    DiagSupportLib::GetTaskLimits("CalDacToAdcPathClosed", calDacToAdcPathClosedExpect, calDacToAdcPathClosedLoLimit, calDacToAdcPathClosedHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("KAdcOpen", kAdcOpenExpect, kAdcOpenLoLimit, kAdcOpenHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("KPmuOpen", kPmuOpenExpect, kPmuOpenLoLimit, kPmuOpenHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("ExtForceOpen", extForceOpenExpect, extForceOpenLoLimit, extForceOpenHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("ExtSenseClosed", extSenseClosedExpect, extSenseClosedLoLimit, extSenseClosedHiLimit, 0.0, 0.0, 0.0);

    calDacToAdcPathClosedDlogId = 0;
    kPmuOpenDlogId = 10000;
    kAdcOpenDlogId = 20000;
    extForceOpenDlogId = 30000;
    extSenseClosedDlogId = 40000;

    utl_IPinMLIter pinItr;

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    // Since the VI driver sets the FVMI operating mode by default, the firmware will manipuate or
    // disconnect K_PMU when it switches from MI to MV due to the connect state #4 (K_PMU open) for
    // FNMV. To work around the firmware, we need to call VI.StartMeasure to set MV and then
    // connect K_PMU for the special CalDac connection. When we call VI.StartMeasure to actually
    // do the measurement, firmware will not disconnect the K_PMU.
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

    //2. FV 3V with Cal DAC (DAC0_LVL reg LV mode).
    PD3xDcvUtil::setCalDacFV(iPins, 3.0, false);

    hwc.usDelay().wait(reg.getTag(500).get());

    //Set MV measure setup
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureVRange(pins, vrange);

    for (int idxLoops = 0; idxLoops < numLoops; ++idxLoops) {
        std::stringstream strLoopCount("");

        if (numLoops != 1)
            strLoopCount << ", Loop " << (idxLoops+1);

        std::string calDacToAdcPathClosedDlogMsg = "CDAC to ADC path: EXT_FORCE, K_PMU, K_ADC, and MON_OE closed" + strLoopCount.str();
        std::string kPmuOpenDlogMsg = "CDAC to ADC path: K_PMU open" + strLoopCount.str();
        std::string kAdcOpenDlogMsg = "CDAC to ADC path: K_ADC open" + strLoopCount.str();
        std::string extForceOpenDlogMsg = "CDAC to ADC path: EXT_FORCE open" + strLoopCount.str();
        std::string extSenseClosedDlogMsg = "CDAC to ADC path: EXT_SENSE, K_PMU, K_ADC, and MON_OE closed" + strLoopCount.str();

        int prevSegCalSwitches(0);
        for (int chIdx = 0; chIdx < PHX_PD3x::MAX_CHANNELS_PER_BOARD; ++chIdx) {

            PinGroupFilter filtGrpTestCh(iPins, PHX_PD3x::MAX_CHANNELS_PER_BOARD, chIdx);
            utl_IPinML iPinsTestCh = filtGrpTestCh.PinMLGroup();
            PinML pinMLTestCh(UTL_GetPinMLFromPgid(iPinsTestCh.GetPgid()));

            //Skip if load or drive pin is missing.
            if (iPinsTestCh.GetNumPins() <= 0)
                continue;

            //3. Close the CAL_FORCE to CDACHVOUT switches for channel segment.
            //4. Close the CAL_SENSE to BD_CAL_HS and CDACHVOUT to BD_CAL_HS (CDAC1_HS) to switches for channel segment.
            int segIdx = chIdx / PHX_PD3x::MAX_RESOURCES_PER_SEGMENT;
            int segCalSwitches(0);
            switch (segIdx) {
                case 0:
                    segCalSwitches = CDAC1_CF1 | CAL_SENSE1;
                    break;
                case 1:
                    segCalSwitches = CDAC2_CF2 | CAL_SENSE2;
                    break;
                case 2:
                    segCalSwitches = CDAC3_CF3 | CAL_SENSE3;
                    break;
                case 3:
                    segCalSwitches = CDAC4_CF4 | CAL_SENSE4;
                    break;
                default:
                    segCalSwitches = 0;
                    break;
            }

            //Only update if the segment on current test channel is different from previous channel
            if (segCalSwitches != prevSegCalSwitches) {
                PD3xDcvUtil::setCalSwitch(iPinsTestCh, prevSegCalSwitches, DISCONNECT); //disconnect previous segment switches
                PD3xDcvUtil::setCalSwitch(iPinsTestCh, segCalSwitches | CDAC1_HS, CONNECT); //connect the current segment switches
                prevSegCalSwitches = segCalSwitches;
            }

            //5. Set all PMU channels mon input to Ground (Vpos 0V; Vneg 0V; 000b), scale gain 1 (MON-Scale 100b), mon shift to 0V (MON-Shift 1010b).
            //6. Close all PMUs MON_OUTPUT_ENA internal switch (MON-OE).
            PD3xDcvUtil::setPmuMonVoutSrc(iPinsTestCh, PMU_SEQUENTIAL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, 0x0, 0x4);
            PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinsTestCh, PMU_SEQUENTIAL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE | PMU_MON_SCALE_WE, 0x1, PMU_MON_SHIFT_0V, 0x0);

            //7. Close all PMU channels EXT_FORCE internal switches.
            PD3xDcvUtil::setPmuExtSwitch(iPinsTestCh, PMU_SEQUENTIAL, PMU_CON_EF);

            //8. Close K_PMU and Close K_ADC for all channels.
            VI.Connect(pinMLTestCh, VI_TO_DUT, VI_MODE_VM);
            PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_ADC | K_PMU, CONNECT);

            //9. MV with ADC on all channels (datalog to confirm all closed).
            FloatM1D calDacToAdcPathClosedM1D(pinMLTestCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLTestCh, calDacToAdcPathClosedM1D, 0.0);

            utl_IRWFloatM1DIter calDacToAdcPathClosedM1DIter(calDacToAdcPathClosedM1D, pinItr);

            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                double calDacToAdcPathClosed(*calDacToAdcPathClosedM1DIter);

                if(isSim)
                    calDacToAdcPathClosed = calDacToAdcPathClosedExpect;

                status &= GenericDlog::DLog(
                        /* testID   */ calDacToAdcPathClosedDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ calDacToAdcPathClosed,
                        /* expected */ calDacToAdcPathClosedExpect,
                        /* loLim    */ calDacToAdcPathClosedLoLimit,
                        /* hiLim    */ calDacToAdcPathClosedHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ calDacToAdcPathClosedDlogMsg.c_str());
            }

            //10. Open K_PMU and all channels.
            PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_PMU, DISCONNECT);

            //11. MV with ADC on all channels (datalog to confirm K_PMU can open).
            FloatM1D kPmuOpenM1D(pinMLTestCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLTestCh, kPmuOpenM1D, 0.0);

            utl_IRWFloatM1DIter kPmuOpenM1DIter(kPmuOpenM1D, pinItr);

            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                double kPmuOpen(*kPmuOpenM1DIter);

                if(isSim)
                    kPmuOpen = kPmuOpenExpect;

                status &= GenericDlog::DLog(
                        /* testID   */ kPmuOpenDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ kPmuOpen,
                        /* expected */ kPmuOpenExpect,
                        /* loLim    */ kPmuOpenLoLimit,
                        /* hiLim    */ kPmuOpenHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ kPmuOpenDlogMsg.c_str());
            }

            //12. Open K_ADC and Close K_PMU on all channels.
            PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_ADC, DISCONNECT);
            PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_PMU, CONNECT);

            //13. MV with ADC on all channels (datalog to confirm K_ADC can open).
            FloatM1D kAdcOpenM1D(pinMLTestCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLTestCh, kAdcOpenM1D, 0.0);

            utl_IRWFloatM1DIter kAdcOpenM1DIter(kAdcOpenM1D, pinItr);

            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                double kAdcOpen(*kAdcOpenM1DIter);

                if(isSim)
                    kAdcOpen = kAdcOpenExpect;

                status &= GenericDlog::DLog(
                        /* testID   */ kAdcOpenDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ kAdcOpen,
                        /* expected */ kAdcOpenExpect,
                        /* loLim    */ kAdcOpenLoLimit,
                        /* hiLim    */ kAdcOpenHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ kAdcOpenDlogMsg.c_str());
            }

            //14. Open EXT_FORCE on all PMU channels.
            PD3xDcvUtil::setPmuExtSwitch(iPinsTestCh, PMU_SEQUENTIAL, 0x0);

            //15. Close K_ADC on all channels.
            PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_ADC, CONNECT);

            //16. MV with ADC on all channels (datalog to confirm EXT_FORCE can open).
            FloatM1D extForceOpenM1D(pinMLTestCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLTestCh, extForceOpenM1D, 0.0);

            utl_IRWFloatM1DIter extForceOpenM1DIter(extForceOpenM1D, pinItr);

            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                double extForceOpen(*extForceOpenM1DIter);

                if(isSim)
                    extForceOpen = extForceOpenExpect;

                status &= GenericDlog::DLog(
                        /* testID   */ extForceOpenDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ extForceOpen,
                        /* expected */ extForceOpenExpect,
                        /* loLim    */ extForceOpenLoLimit,
                        /* hiLim    */ extForceOpenHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ extForceOpenDlogMsg.c_str());
            }

            //17. Close EXT_SENSE and Open EXT_FORCE on all PMU channels.
            PD3xDcvUtil::setPmuExtSwitch(iPinsTestCh, PMU_SEQUENTIAL, PMU_CON_ES);

            //18. MV with ADC on all channels.
            FloatM1D extSenseClosedM1D(pinMLTestCh.GetNumPins(), 0.0);

            VI.ClearMeasurements(pinMLTestCh);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLTestCh, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLTestCh, extSenseClosedM1D, 0.0);

            utl_IRWFloatM1DIter extSenseClosedM1DIter(extSenseClosedM1D, pinItr);

            for (pinItr = iPinsTestCh.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                double extSenseClosed(*extSenseClosedM1DIter - *extForceOpenM1DIter);

                if(isSim)
                    extSenseClosed = extSenseClosedExpect;

                status &= GenericDlog::DLog(
                        /* testID   */ extSenseClosedDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ extSenseClosed,
                        /* expected */ extSenseClosedExpect,
                        /* loLim    */ extSenseClosedLoLimit,
                        /* hiLim    */ extSenseClosedHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ extSenseClosedDlogMsg.c_str());

                if (verbose & SUPPORT_INFO) {

                    double extSenseClosedRaw(*extSenseClosedM1DIter);

                    if(isSim)
                        extSenseClosedRaw = extSenseClosedExpect;

                    status &= GenericDlog::DLog(
                            /* testID   */ extSenseClosedDlogId+1000,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ extSenseClosedRaw,
                            /* expected */ TR_NO_FLOAT,
                            /* loLim    */ TR_NO_FLOAT,
                            /* hiLim    */ TR_NO_FLOAT,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ "VERBOSE CDAC to ADC path: EXT_SENSE, K_PMU, K_ADC, and MON_OE closed raw");
                }
            }

            //20. Open K_ADC and K_PMU.
            //21. Open EXT_FORCE, EXT_SENSE, and MON-OE.
            VI.Disconnect(pinMLTestCh);
            PD3xDcvUtil::connectChannelSwitch(iPinsTestCh, K_ADC | K_PMU, DISCONNECT);

            PD3xDcvUtil::setPmuExtSwitch(iPinsTestCh, PMU_SEQUENTIAL, 0x0);

            PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinsTestCh, PMU_SEQUENTIAL, PMU_MON_OE_WE, 0x0, 0x0, 0x4);

        }
    }

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_InterConnection::Execute(const utl_IPinML& iPins)
{
    bool runScreeningTest(false);
    DiagSupportLib::GetTaskParameter("RunScreeningTest", runScreeningTest, false);

    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (!runScreeningTest)
        runtest(iPins);   // pass the full pin list

    PinGroupFilter filtGrpBy1(iPins, 1);

    SlotIPinMLMap slotPinsGrpBySlotMap(filtGrpBy1.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    //Notes: because this test runs multiple times, it will cause STDFChecker to throw error because of the SMC+ loop count not matching with the number of times this task datalogs a test.
    //       For that reason, it has been agreed by the DCV team that all STDFChecker errors will be waived for this test only.
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end() && runScreeningTest; ++slotItr) {
        utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 

        runtest(iPinsPerSlot);
    }

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_InterConnection::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //19. FV 0V with Cal DAC.
    PD3xDcvUtil::setCalDacFV(iPins, 0.0, false);

    //20. Open K_ADC and K_PMU.
    //21. Open EXT_FORCE and EXT_SENSE.
    //22. Set Cal DAC, PMUs, and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE | PMU_MON_SHIFT_WE, 0x0, PMU_MON_SHIFT_DEFAULT, 0x4);
    PD3xDcvUtil::setPmuMonVoutSrc(iPins, PMU_PARALLEL, PMU_SEL_VPOS_WE | PMU_SEL_VNEG_WE, 0x0, PMU_SEL_VPOS_DEFAULT, PMU_SEL_VNEG_DEFAULT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);
}

