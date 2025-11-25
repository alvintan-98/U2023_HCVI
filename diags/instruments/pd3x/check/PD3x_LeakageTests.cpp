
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
// Module: PD3x_LeakageTests.cpp
//
// Purpose: Check the leakage current in the PMU, DUT, Cal Force/Sense, and ADC paths.
//
// History:
//          08/20/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "PD3x_Chk_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "../common/PD3x_DiagUtil.h"
#include "PD3x_LeakageTests.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


bool PD3x_LeakageTests::testOffsetCalLeakage(const utl_IPinML& iPins) {

    bool logStatus(true);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    //1. Open K_PMU and K_ADC on all channels.
    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    //2. On all channels, close EXT_FORCE switch.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_SEQUENTIAL, PMU_CON_EF);

    //8. Repeat 2-7 but switch odd/even channels roles.
    for (int idxPinRole = 0; idxPinRole < 2; ++idxPinRole) {

        PinGroupFilter filtGrpLoadChs(iPins, 2, idxPinRole);
        utl_IPinML iPinsLoadChs = filtGrpLoadChs.PinMLGroup();
        PinML pinMLLoadChs(UTL_GetPinMLFromPgid(iPinsLoadChs.GetPgid()));

        PinGroupFilter filtGrpMeasChs(iPins, 2, ((idxPinRole+1)%2));
        utl_IPinML iPinsMeasChs = filtGrpMeasChs.PinMLGroup();
        PinML pinMLMeasChs(UTL_GetPinMLFromPgid(iPinsMeasChs.GetPgid()));

        //3. On all measure(even) channels open PMU MI0 switch (Clear CPU-EN bit; do it for all MI0 Switch steps).
        PD3xDcvUtil::setPmuFBLoadBP(iPinsMeasChs, PMU_SEQUENTIAL, PMU_RT_CPU_WE, 0x0, 0x0, 0x0);

        //4. On all load(odd) channels close PMU MI0 switch (Set CPU-EN bit; do it for all MI0 Switch steps).
        PD3xDcvUtil::setPmuFBLoadBP(iPinsLoadChs, PMU_SEQUENTIAL, PMU_RT_CPU_WE, 0x0, 0x0, 0x1);

        //7. Repeat 5-6 for all Voltage values.
        for (int tpIdx = 0; tpIdx < 2; ++tpIdx) {

            FloatM1D tpMeasChsM1D(pinMLMeasChs.GetNumPins(), 0.0);

            char tpVLeakCalStr[80];
            sprintf(tpVLeakCalStr, "%g V", tpFV[tpIdx]);
            std::stringstream tpVLeakCalDlogMsg;
            tpVLeakCalDlogMsg << "VERBOSE Leakage Offset Cal @ " << tpVLeakCalStr;

            int tpVLeakCalDlogId = 100000 + tpIdx*10000;

            //5. FV (0V, 5V) on load(odds) channels.
            VI.ForceV(pinMLLoadChs, tpFV[tpIdx]);

            //6. Wait 50ms and MI on measure(even) channels and saved data as MIOffset(0V, 5V).
            hwc.usDelay().wait(reg.getTag(waitBeforeMeasMicroSec).get());

            VI.ClearMeasurements(pinMLMeasChs);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLMeasChs, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLMeasChs, tpMeasChsM1D, 0.0);

            utl_IPinMLIter pinItr;

            utl_IRWFloatM1DIter tpVLeakCalM1DIter(tpMeasChsM1D, pinItr);

            for (pinItr = iPinsMeasChs.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                double tpVLeakCal(*tpVLeakCalM1DIter);

                if(isSim || !applyOffsetCal)
                    tpVLeakCal = 0.0;

                offseCalChs[slot][chan][tpIdx] = tpVLeakCal;

                if (verbose & SUPPORT_INFO) {

                    logStatus &= GenericDlog::DLog(
                            /* testID   */ tpVLeakCalDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan+1,
                            /* value    */ tpVLeakCal,
                            /* expected */ 0.0,
                            /* loLim    */ -miRangeCurrent,
                            /* hiLim    */ miRangeCurrent,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ tpVLeakCalDlogMsg.str().c_str());
                }

            }
        }
    }

    return logStatus;
}


bool PD3x_LeakageTests::testPMULeakage(const utl_IPinML& iPins) {

    bool logStatus(true);
    double tpVPMULeakExpect(0.0);
    double tpVPMULeakLoLimit(0.0);
    double tpVPMULeakHiLimit(0.0);

    DiagSupportLib::GetTaskLimits("TpVPMULeakLimit", tpVPMULeakExpect, tpVPMULeakLoLimit, tpVPMULeakHiLimit, 0.0, 0.0, 0.0);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //1. Open EXT_FORCE on all channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //2. Close PMU MI0 switches for all channels.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_RT_CPU_WE, 0x0, 0x0, 0x1);

    //3. Open K_PMU and K_ADC on all channels
    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    //6. Repeat 3-4 for all Voltage values.
    for (int tpIdx = 0; tpIdx < 2; ++tpIdx) {

        FloatM1D tpVPMULeakM1D(pins.GetNumPins(), 0.0);

        char tpVPMULeakStr[80];
        sprintf(tpVPMULeakStr, "%g V", tpFV[tpIdx]);
        std::stringstream tpVPMULeakDlogMsg;
        tpVPMULeakDlogMsg << "PMU Leakage @ " << tpVPMULeakStr;

        int tpVPMULeakDlogId = 200000 + tpIdx*10000;

        //4. FV (0V, 5V) on load(odds) channels.
        VI.ForceV(pins, tpFV[tpIdx]);

        //5. Wait 50ms, MI on all channels, and datalog corrected MI as PMULeakage @ (0V, 5V).
        hwc.usDelay().wait(reg.getTag(waitBeforeMeasMicroSec).get());

        VI.ClearMeasurements(pins);//Clear measurement buffer/fifo 
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pins, tpVPMULeakM1D, 0.0);

        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter tpVPMULeakM1DIter(tpVPMULeakM1D, pinItr);

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double tpVPMULeak(*tpVPMULeakM1DIter);

            tpVPMULeak -= offseCalChs[slot][chan][tpIdx];

            if(isSim)
                tpVPMULeak = 0.0;

            logStatus &= GenericDlog::DLog(
                    /* testID   */ tpVPMULeakDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ tpVPMULeak,
                    /* expected */ tpVPMULeakExpect,
                    /* loLim    */ tpVPMULeakLoLimit,
                    /* hiLim    */ tpVPMULeakHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ tpVPMULeakDlogMsg.str().c_str());

        }
    }

    return logStatus;
}


bool PD3x_LeakageTests::testDUTLeakage(const utl_IPinML& iPins) {

    bool logStatus(true);
    double tpVDUTLeakExpect(0.0);
    double tpVDUTLeakLoLimit(0.0);
    double tpVDUTLeakHiLimit(0.0);

    DiagSupportLib::GetTaskLimits("TpVDUTLeakLimit", tpVDUTLeakExpect, tpVDUTLeakLoLimit, tpVDUTLeakHiLimit, 0.0, 0.0, 0.0);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //1. Open EXT_FORCE on all channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //2. Close PMU MI0 switches for all channels.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_RT_CPU_WE, 0x0, 0x0, 0x1);

    //3. Close K_PMU and open K_ADC on all channels.
    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC, DISCONNECT);
    PD3xDcvUtil::connectChannelSwitch(iPins, K_PMU, CONNECT);

    //6. Repeat 3-4 for all Voltage values.
    for (int tpIdx = 0; tpIdx < 2; ++tpIdx) {

        FloatM1D tpVDUTLeakM1D(pins.GetNumPins(), 0.0);

        char tpVDUTLeakStr[80];
        sprintf(tpVDUTLeakStr, "%g V", tpFV[tpIdx]);
        std::stringstream tpVDUTLeakDlogMsg;
        tpVDUTLeakDlogMsg << "DUT Leakage @ " << tpVDUTLeakStr;

        int tpVDUTLeakDlogId = 300000 + tpIdx*10000;

        //4. FV (0V, 5V) on load(odds) channels.
        VI.ForceV(pins, tpFV[tpIdx]);

        //5. Wait 50ms, MI on all channels, and datalog corrected MI as DUTLeakage @ (0V, 5V).
        hwc.usDelay().wait(reg.getTag(waitBeforeMeasMicroSec).get());

        VI.ClearMeasurements(pins);//Clear measurement buffer/fifo 
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pins, tpVDUTLeakM1D, 0.0);

        utl_IPinMLIter pinItr;

        utl_IRWFloatM1DIter tpVDUTLeakM1DIter(tpVDUTLeakM1D, pinItr);

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel();

            double tpVDUTLeak(*tpVDUTLeakM1DIter);

            tpVDUTLeak -= offseCalChs[slot][chan][tpIdx];

            if(isSim)
                tpVDUTLeak = 0.0;

            logStatus &= GenericDlog::DLog(
                    /* testID   */ tpVDUTLeakDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ tpVDUTLeak,
                    /* expected */ tpVDUTLeakExpect,
                    /* loLim    */ tpVDUTLeakLoLimit,
                    /* hiLim    */ tpVDUTLeakHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ tpVDUTLeakDlogMsg.str().c_str());

        }
    }

    return logStatus;
}


bool PD3x_LeakageTests::testForceSenseLeakage(const utl_IPinML& iPins) {

    bool logStatus(true);
    double tpVFSLeakExpect(0.0);
    double tpVFSLeakLoLimit(0.0);
    double tpVFSLeakHiLimit(0.0);

    DiagSupportLib::GetTaskLimits("TpVForceSenseLeakLimit", tpVFSLeakExpect, tpVFSLeakLoLimit, tpVFSLeakHiLimit, 0.0, 0.0, 0.0);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //1. Open EXT_FORCE on all channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //2. Close PMU MI0 switches for all channels.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_RT_CPU_WE, 0x0, 0x0, 0x1);

    //3. Open K_PMU and K_ADC on all channels
    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    //8. Repeat 4-7 with EXT_FORCE open and EXT_SENSE close.
    for (int idxBusSw = 0; idxBusSw < 2; ++idxBusSw) {

        PinGroupFilter filtGrpSegChs(iPins, 80);
        utl_IPinML iPinsSegChs = filtGrpSegChs.PinMLGroup();
        PinML pinMLSegChs(UTL_GetPinMLFromPgid(iPinsSegChs.GetPgid()));

        bool isSenseBus = (idxBusSw == 1) ? true : false;
        int selExtSw = (isSenseBus) ? PMU_CON_ES : PMU_CON_EF;

        //4. Close EXT_FORCE on selected channels.
        PD3xDcvUtil::setPmuExtSwitch(iPinsSegChs, PMU_SEQUENTIAL, selExtSw);

        //7. Repeat 5-6 for all Voltage values.
        for (int tpIdx = 0; tpIdx < 2; ++tpIdx) {

            FloatM1D tpVFSLeakM1D(pinMLSegChs.GetNumPins(), 0.0);

            char tpVFSLeakStr[80];
            sprintf(tpVFSLeakStr, "%g V", tpFV[tpIdx]);
            std::stringstream tpVFSLeakDlogMsg;
            tpVFSLeakDlogMsg << "Cal " << ((isSenseBus) ? "Sense " : "Force ") << "Leakage @ " << tpVFSLeakStr;

            int tpVFSLeakDlogId = 400000 + idxBusSw*100000 + tpIdx*10000;

            //5. FV (0V, 5V) on load(odds) channels.
            VI.ForceV(pinMLSegChs, tpFV[tpIdx]);

            //6. Wait 50ms, MI on all channels, and datalog corrected MI as EXT_FORCELeakage @ (0V, 5V).
            hwc.usDelay().wait(reg.getTag(waitBeforeMeasMicroSec).get());

            VI.ClearMeasurements(pinMLSegChs);//Clear measurement buffer/fifo 
            VI.StartMeasure(pinMLSegChs, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pinMLSegChs, tpVFSLeakM1D, 0.0);

            utl_IPinMLIter pinItr;

            utl_IRWFloatM1DIter tpVFSLeakM1DIter(tpVFSLeakM1D, pinItr);

            for (pinItr = iPinsSegChs.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();

                double tpVFSLeak(*tpVFSLeakM1DIter);

                tpVFSLeak -= offseCalChs[slot][chan][tpIdx];

                if(isSim)
                    tpVFSLeak = 0.0;

                logStatus &= GenericDlog::DLog(
                        /* testID   */ tpVFSLeakDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ tpVFSLeak,
                        /* expected */ tpVFSLeakExpect,
                        /* loLim    */ tpVFSLeakLoLimit,
                        /* hiLim    */ tpVFSLeakHiLimit,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ tpVFSLeakDlogMsg.str().c_str());

            }
        }
    }

    return logStatus;
}


bool PD3x_LeakageTests::testADCLeakage(const utl_IPinML& iPins) {

    bool logStatus(true);
    double tpVADCLeakExpect(0.0);
    double tpVADCLeakLoLimit(0.0);
    double tpVADCLeakHiLimit(0.0);

    DiagSupportLib::GetTaskLimits("TpVADCLeakLimit", tpVADCLeakExpect, tpVADCLeakLoLimit, tpVADCLeakHiLimit, 0.0, 0.0, 0.0);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //1. Open EXT_FORCE on all channels.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);

    //2. Close PMU MI0 switches for all channels.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_RT_CPU_WE, 0x0, 0x0, 0x1);

    //3. Open K_PMU and K_ADC on all channels
    PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

    //16. Repeat 4-18 and switch the roles of measure(even) and tested(odd) channels.
    for (int idxChRole = 0; idxChRole < 2; ++idxChRole) {

        int chanCorr = (idxChRole == 0) ? -1 : 1;

        //15. Repeat 4-14 for all other segment channel pairs.
        for (int chIdx = 0; chIdx < PHX_PD3x::MAX_RESOURCES_PER_SEGMENT; chIdx+=2) {
            //4. Select a pair of pins on each segment.
            PinGroupFilter filtGrpSegTestCh(iPins, PHX_PD3x::MAX_RESOURCES_PER_SEGMENT, (chIdx+idxChRole));
            utl_IPinML iPinsSegTestCh = filtGrpSegTestCh.PinMLGroup();
            PinML pinMLSegTestCh(UTL_GetPinMLFromPgid(iPinsSegTestCh.GetPgid()));

            PinGroupFilter filtGrpSegMeasCh(iPins, PHX_PD3x::MAX_RESOURCES_PER_SEGMENT, (chIdx+1-idxChRole));
            utl_IPinML iPinsSegMeasCh = filtGrpSegMeasCh.PinMLGroup();
            PinML pinMLSegMeasCh(UTL_GetPinMLFromPgid(iPinsSegMeasCh.GetPgid()));

            //Skip if load or drive pin is missing.
            if ((iPinsSegTestCh.GetNumPins() <= 0) || (iPinsSegMeasCh.GetNumPins() <= 0))
                continue;

            //5. On tested(odd) segment channel, open MON-OE switch.
            PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPinsSegTestCh, PMU_SEQUENTIAL, PMU_MON_OE_WE, 0x0, 0x0, 0x0);

            //6. On tested(odd) segment channel, close K_PMU and K_ADC.
            PD3xDcvUtil::connectChannelSwitch(iPinsSegTestCh, K_ADC | K_PMU, CONNECT);

            //7. On measure(even) segment channel, close K_PMU and open K_ADC.
            PD3xDcvUtil::connectChannelSwitch(iPinsSegMeasCh, K_PMU, CONNECT);
            PD3xDcvUtil::connectChannelSwitch(iPinsSegMeasCh, K_ADC, DISCONNECT);

            //8. On measure(even) segment channel, close MI0 switch.
            PD3xDcvUtil::setPmuFBLoadBP(iPinsSegMeasCh, PMU_SEQUENTIAL, PMU_RT_CPU_WE, 0x0, 0x0, 0x1);

            //9. On tested(odd) segment channel, open MI0 switch.
            PD3xDcvUtil::setPmuFBLoadBP(iPinsSegTestCh, PMU_SEQUENTIAL, PMU_RT_CPU_WE, 0x0, 0x0, 0x0);

            //10. Close EXT_FORCE on segment pair channels.
            PD3xDcvUtil::setPmuExtSwitch(iPinsSegTestCh, PMU_SEQUENTIAL, PMU_CON_EF);
            PD3xDcvUtil::setPmuExtSwitch(iPinsSegMeasCh, PMU_SEQUENTIAL, PMU_CON_EF);


            //13. Repeat 11-12 for all Voltage values.
            for (int tpIdx = 0; tpIdx < 2; ++tpIdx) {

                FloatM1D tpVADCLeakM1D(pinMLSegMeasCh.GetNumPins(), 0.0);

                char tpVADCLeakStr[80];
                sprintf(tpVADCLeakStr, "%g V", tpFV[tpIdx]);
                std::stringstream tpVADCLeakDlogMsg;
                tpVADCLeakDlogMsg << "ADC Leakage @ " << tpVADCLeakStr;

                int tpVADCLeakDlogId = 600000 + tpIdx*10000;

                //11. FV (0V, 5V) on all measure(even) channels.
                VI.ForceV(pinMLSegMeasCh, tpFV[tpIdx]);

                //12. Wait 50ms, MI on all measure(even) segment channels, and datalog corrected MI as ADC_Leakage @ (0V, 5V). (Measure(even) channel is measuring but datalog should be reported to tested(odd) channel)
                hwc.usDelay().wait(reg.getTag(waitBeforeMeasMicroSec).get());

                VI.ClearMeasurements(pinMLSegMeasCh);//Clear measurement buffer/fifo 
                VI.StartMeasure(pinMLSegMeasCh, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage(pinMLSegMeasCh, tpVADCLeakM1D, 0.0);

                utl_IPinMLIter pinItr;

                utl_IRWFloatM1DIter tpVADCLeakM1DIter(tpVADCLeakM1D, pinItr);

                for (pinItr = iPinsSegMeasCh.Begin(); !pinItr.End(); ++pinItr) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel();

                    double tpVADCLeak(*tpVADCLeakM1DIter);

                    tpVADCLeak -= offseCalChs[slot][chan][tpIdx];

                    if(isSim)
                        tpVADCLeak = 0.0;

                    logStatus &= GenericDlog::DLog(
                            /* testID   */ tpVADCLeakDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan+chanCorr+1,
                            /* value    */ tpVADCLeak,
                            /* expected */ tpVADCLeakExpect,
                            /* loLim    */ tpVADCLeakLoLimit,
                            /* hiLim    */ tpVADCLeakHiLimit,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_AMP,
                            /* comment  */ tpVADCLeakDlogMsg.str().c_str());

                }
            }

            //14. Open EXT_FORCE for all channels.
            PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);
        }

        //16. Close MI0 switch for all channels.
        PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_RT_CPU_WE, 0x0, 0x0, 0x1);

        //17. Open K_PMU and K_ADC on all channels.
        PD3xDcvUtil::connectChannelSwitch(iPins, K_ADC | K_PMU, DISCONNECT);

        //18. Close MON-OE switch for all channels.
        PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE, 0x1, 0x0, 0x0);

    }

    return logStatus;
}


bool PD3x_LeakageTests::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    double waitBeforeMeasSec(0.0);

    isSim = TesterBusIf::isSimMode();
    numTestPoints = 2;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("ApplyOffsetCal", applyOffsetCal);
    DiagSupportLib::GetCharParameter("MIRangeCurrent", miRangeCurrent);
    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("MeasDelay", measDelay);
    DiagSupportLib::GetCharParameter("WaitBeforeMeasSec", waitBeforeMeasSec);
    DiagSupportLib::GetCharParameter("TpFV0", tpFV[0]);
    DiagSupportLib::GetCharParameter("TpFV1", tpFV[1]);


    waitBeforeMeasMicroSec = waitBeforeMeasSec * 1e6;

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    //1. Set PMUs and ADCs to Default state and Cal Switches to Open.
    PD3xDcvUtil::setCalSwitch(iPins, CAL_SW_DISCONNECT_ALL, DISCONNECT);

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);

    VI.ForceV(pins, 0.0);

    //2. Set all channels for FV and MI 4uA range.
    VI.SetMeasureIRange(pins, miRangeCurrent);
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);

    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

    //VI.StartMeasure() API call will overwrite DCV settings on the diags.
    //For that reason, the function is called once to force the channel into the chosen measure setting
    //so when the real measurement takes place it will not overwrite DCV settings.
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

    //3. Disable current load circuit and enable load-bypass path.
    PD3xDcvUtil::setPmuILenILAdjVrange(iPins, PMU_PARALLEL, PMU_IEN_WE, 0x0, 0x0, 0x0);
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_LOAD_BP_WE, 0x0, 0x1);


    status &= testOffsetCalLeakage(iPins);
    status &= testPMULeakage(iPins);
    status &= testDUTLeakage(iPins);
    status &= testForceSenseLeakage(iPins);
    status &= testADCLeakage(iPins);


    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_LeakageTests::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_LeakageTests::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    //1. Set FV to 0V.
    VI.ForceV(pins, 0.0);

    //2. Close PMU MI0 switches for all channels.
    //3. Enable current load circuit and disable load-bypass path.
    PD3xDcvUtil::setPmuFBLoadBP(iPins, PMU_PARALLEL, PMU_LOAD_BP_WE | PMU_RT_CPU_WE, 0x0, 0x0, 0x1);
    PD3xDcvUtil::setPmuILenILAdjVrange(iPins, PMU_PARALLEL, PMU_IEN_WE, 0x1, 0x0, 0x0);

    //4. Set PMUs and ADCs to Default state.
    PD3xDcvUtil::setPmuExtSwitch(iPins, PMU_PARALLEL, 0x0);
    PD3xDcvUtil::setPmuMonVoutEnaShiftScale(iPins, PMU_PARALLEL, PMU_MON_OE_WE, 0x0, 0x0, 0x0);

    VI.Disconnect(pins);
    VI.InitializeMeasure(pins);
}

