/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_Credit.cpp
//
// Purpose: Checks the hardware Vmonitor & Imonitor works together with 
//          the firmware to provide the correct timing and thermo
//          shutdown per the credit table.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_Credit.h"
#include "../common/HCVI_DiagUtil.h"
#include "core/testerbus/hwaccess/HWContext.h"    // LTXC::Core::HWContext
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CheckTestIdRegistry.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/idriver/calConnect.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include <math.h>

using namespace UTL;
using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_Credit::Execute(const utl_IPinML& iPins)
{
    // =========================================================================
    //    This test will do the following:
    //    Check the Credit Check table. It will verify the hardware Vmonitor & Imonitor
    //    works togehter with the firmware to provide the correct timing and thermo
    //    shutdown per the credit table. The test channel will be in FV = 0V and the 3
    //    remaining channels on the board will be load channels forcing the desired current
    //    equally to provide the desired current the test channel needs to test the credit
    //    check table. The rail voltage on the test channel will also be changed to create
    //    the desired voltage difference (RailV - FV = Vmonitor trip voltage) to satisfy
    //    the credit table conditions.
    // 
    //    The table below is the Credit Check table
    // 
    //                                        Current region
    //    Voltage region      5A - 3A     3A - 1.5A       1.5A - 0.75A    0.75A - 0.25A   0.25A - 0A
    //
    //    33.5V - 77V         5%          8%              15%             30%             100%
    //                        500uS ON    3.47mS ON       7.06mS ON       34.3mS ON       DC
    //                        10mS  OFF   40mS   OFF      40mS   OFF      80mS   OFF      DC
    // 
    //    22.5V - 33.5V       10%         15%             33%             66%             100%
    //                        8.89mS ON   14.12mS ON      39.4mS ON       155.3mS ON      DC
    //                        80mS  OFF   80mS   OFF      80mS   OFF      80mS   OFF      DC
    // 
    //    16.8V - 22.5V       15%         25%             50%             100%            100%
    //                        14.12mS ON  26.7mS ON       80mS   ON       DC              DC
    //                        80mS  OFF   80mS   OFF      80mS   OFF      DC              DC
    // 
    //    10.2V - 16.8V       20%         33%             66%             100%            100%
    //                        20mS  ON    39.4mS ON       155.3mS ON      DC              DC
    //                        80mS  OFF   80mS   OFF      80mS   OFF      DC              DC
    // 
    //    5.0V - 10.2V        33%         55%             100%            100%            100%
    //                        39.4mS ON   97.8mS ON       DC              DC              DC
    //                        80mS  OFF   80mS   OFF      DC              DC              DC
    //
    //    The table below are the rail and and currents used to test the above table
    // 
    //                                        Current region
    //    Voltage region      5A - 3A     3A - 1.5A       1.5A - 0.75A    0.75A - 0.25A   0.25A - 0A
    //
    //    33.5V - 77V         56V, 4.4A   56V, 2.2A       56V, 1.1A       56V, 0.5A       56V, 0.1A
    // 
    //    22.5V - 33.5V       28V, 4.4A   28V, 2.2A       28V, 1.1A       28V, 0.5A       28V, 0.1A
    // 
    //    16.8V - 22.5V       19.6V, 4.4A 19.6V, 2.2A     19.6V, 1.1A     19.6V, 0.5A     19.6V, 0.1A
    // 
    //    10.2V - 16.8V       16V, 4.4A   16V, 2.2A       16V, 1.1A       16V, 0.5A       16V, 0.1A
    //
    //    5.0V - 10.2V       This range can not be tested because the rails will not go below 15V 
    // 
    //    This test will sample the output at 7 locations to ensure proper function of the instrument's 
    //    Credit check and alarms.
    //                    _______________________________ 
    //                   |                               |
    //        ___________|                               |_______________________
    // 
    //            ^            ^        ^       ^        ^       ^       ^
    //            |            |        |       |        |       |       |
    //         Sample1      Sample2  Sample3 Sample4  Sample5 Sample6 Sample 7
    //        Gated OFF       75%      50%     25%       0%   Gated   Gated OFF &
    //                                                         OFF    Alarms Cleared
    //                                                        Due to
    //                                                        DUTY CYCLE
    //                                                        ALARM
    //
    // ========================================================================= 
    double currentRegion[6] = { 0.0, 0.125, 0.5, 1.125, 2.25, 4.0 };
    double voltageRegion[6] = { 0.0, 7.6, 14.5, 21.0, 28.0, 56.0 };

    // [current_region, voltage_region] time in uS
    double timeRegion[6][6] = {  {00.0,     00.0,     00.0,     00.0,     00.0,    00.0},
                                 {00.0,  40000.0,  50000.0,  40000.0,  97800.0, 40000.0},
                                 {00.0,  40000.0,  50000.0, 160000.0,  40000.0, 20000.0},
                                 {00.0,  40000.0,  50000.0,  80000.0,  26600.0, 14000.0},
                                 {00.0,  40000.0, 160000.0,  40000.0,  14000.0,  8800.0},
                                 {00.0,  40000.0,  34200.0,   7000.0,   3400.0,   500.0}
                              };
    double overhead(HCVI_DcvUtil::railOverhead);

    bool testPassed(true);
    int dcvMode = 0;
    int verbose(0);
    int samples(0);
    bool readAlarmsFromRegister(false);
    int selectChannel(0);
    int selectVRange(0);
    int selectIRange(0);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("ReadAlarmsFromRegister", readAlarmsFromRegister);
    DiagSupportLib::GetCharParameter("SelectChannel", selectChannel);
    DiagSupportLib::GetCharParameter("SelectVRange", selectVRange);
    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);

    GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    UTL::PinML viAPins, slotAPins, testPins, loadPins;
    utl_IPinML viAiPins, slotAiPins, testiPins, loadiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // Initialize
    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    PinGroupFilter filtGrpBy1(viAiPins, 1);
    SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
        utl_IPinML thisSlotiPinML = ((*slotItr).second); // contains all the pins for this slot
        int slot = (*slotItr).first; // first slot for this cage
        if (thisSlotiPinML.GetNumPins() != 4) {
            std::cout << "This test requires all channels to be selected. Skipping test for slot " << slot << "." << std::endl;
            continue;
        }
        slotAPins = UTL_GetPinMLFromPgid(thisSlotiPinML.GetPgid());
        slotAiPins = UTL_GetInternalPinML(slotAPins);
        VI.SetRailsV(slotAPins, 10.0, -10.0);
        CalConnect::connectBoardGndCalRelay(slotAiPins);
        CalConnect::disconnectChanHsLsRelays(slotAiPins, CalConnect::GND_COMM);
        CalConnect::connectChanHsLsRelays(slotAiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
        CalConnect::connectChanHfLfRelays(slotAiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
        CalConnect::disconnectChanHsLsRelays(slotAiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
        CalConnect::disconnectBoardGndCalRelay(slotAiPins);
        for (int pin = 1; pin <= NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
            if (selectChannel != 0 && selectChannel != pin)
                continue;
            HCVI_DcvUtil::getOnePinPerSlot(slotAiPins, testPins, testiPins, pin);
            loadPins = slotAPins - testPins;
            loadiPins = UTL_GetInternalPinML(loadPins);
            VI.SetBandwidth(slotAPins, HCVI_DcvUtil::BW40k);
            VI.SetMeasureVRange(slotAPins, HCVI_DcvUtil::r10V);
            VI.SetClampsV(slotAPins, HCVI_DcvUtil::r10V, -HCVI_DcvUtil::r10V);
            VI.SetMeasureIRange(slotAPins, HCVI_DcvUtil::r5A);
            VI.SetClampsI(slotAPins, HCVI_DcvUtil::r5A, -HCVI_DcvUtil::r5A);
            VI.SetRailsV(testPins, 40.0, 0.0);
            VI.ForceV(testPins, 0.0);
            VI.ForceI(loadPins, 0.0);
            for (int vRange = 2; vRange < 6; ++vRange) {
                if (selectVRange != 0 && selectVRange != vRange)
                    continue;
                double railV = voltageRegion[vRange] - overhead;
                //double negRail = 0.0;
                if (railV < 0.0 && vRange < 3)
                    railV = 0.0;
                VI.SetRailsV(testPins, railV, 0.0);
                reg.setResource(testiPins.GetFilteredTesterBusResource());
                reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (2 << CH_GATE_OFF_MEAS_TYPE_SEL_WE_OFFSET)); // measure rail voltage
                VI.Gate(testPins, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                FloatM1D measV(testPins.GetNumPins(), 0.0);
                FloatM1D measI(slotAPins.GetNumPins(), 0.0);
                VI.MeasureVAverage(testPins, measV, 0.0);
                double railError = railV + overhead - measV[SITE_1][0];
                int counter(0);
                double railMod(railV);
                // Adjust the Rail to be closer to the Rail programmed value
                while ((counter < 30) && (fabs(railError) > 0.1)) {
                    if (railError > 0.1)
                        railMod += 0.1;
                    else if (railError < -0.1)
                        railMod -= 0.1;
                    VI.SetRailsV(testPins, railMod, 0.0);
                    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                    VI.MeasureVAverage(testPins, measV, 0.0);
                    railError = railV + overhead - measV[SITE_1][0];
                    counter++;
                    if (verbose > 1)
                        std::cout << "Rail Error: " << railError << ", Counter: " << counter << std::endl;
                }
                VI.Gate(testPins, VI_GATE_OFF_LOZ);
                for (int iRange = 1; iRange < 6; ++iRange) {
                    if (selectIRange != 0 && selectIRange != iRange)
                        continue;
                    if (verbose)
                        std::cout << "Voltage[" << vRange << "] " << voltageRegion[vRange] << "V, Current[" << iRange << "] " 
                                  << currentRegion[iRange] << "A, On Time " << timeRegion[iRange][vRange] / 1000 << "mS" << std::endl;
                    double iForce = -(currentRegion[iRange]) / 3;
                    double vForce = 0.0;
                    int onTime = (int)(timeRegion[iRange][vRange] / 4);
                    double dutyCycleValue[7];
                    int gateAlarmState[7];
                    int clampAlarmState[7];
                    double testPinMI[7];
                    double loadPinMI[7][3];
                    VI.ForceV(testPins, vForce);
                    VI.ForceI(loadPins, iForce);
                    dutyCycleValue[0] = VI.ReadDutyCycleCredit(testPins)[SITE_1][0];
                    IntM1D alarms = readAlarmsFromRegister ? HCVI_DcvUtil::readAlarms(testiPins) : VI.ReadAlarms(testPins, VI_ALARM_NONE);
                    gateAlarmState[0] = (alarms[SITE_1][0] & VI_ALARM_GATE) ? 1 : 0;
                    clampAlarmState[0] = (alarms[SITE_1][0] & VI_ALARM_CLAMP) ? 1 : 0;
                    int maxSample(6);
                    // Sample 7 is only for 56V and 4A test
                    // At 56V and 4A, the sample 3 only reads duty cycle credit and does not measure current
                    // the sample 7 measures current and does not read duty cycle credit
                    // If total time of reading duty cycle and measuring current is less than 500uS, the sample 7 might be not needed.
                    if (vRange == 5 && iRange == 5)
                        maxSample = 7;
                    for (int sample = 2; sample <= maxSample; ++sample) {
                        int smpIndex = sample;
                        if (sample == 7)
                            smpIndex = 3;
                        double waitTime = onTime * (smpIndex - 1) * 1e-6;
                        if (samples > (waitTime / 500e-9))
                            VI.SetMeasureSamples(slotAPins, ((waitTime / 500e-9 * 0.8) + 1));
                        HCVI_DcvUtil::measureGateTrigger(testiPins, VI_MEASURE_V, waitTime, 0, 0, false); // Only use gate trigger, no measurement required.
                        if (sample != 7)
                            dutyCycleValue[smpIndex - 1] = VI.ReadDutyCycleCredit(testPins)[SITE_1][0];
                        if (sample == 3 || sample == 6 || sample == 7)
                            VI.MeasureIAverage(slotAPins, measI, 0.0);
                        if (sample != 6)
                            VI.ReadAlarms(slotAPins); // clear alarm status
                        alarms = readAlarmsFromRegister ? HCVI_DcvUtil::readAlarms(viAiPins) : VI.ReadAlarms(viAPins, VI_ALARM_NONE);
                        gateAlarmState[smpIndex - 1] = (alarms[SITE_1][0] & VI_ALARM_GATE) ? 1 : 0;
                        clampAlarmState[smpIndex - 1] = (alarms[SITE_1][0] & VI_ALARM_CLAMP) ? 1 : 0;
                        testPinMI[smpIndex - 1] = measI[SITE_1][pin - 1];
                        int writeIdx = 0;
                        for (int idx = 0; idx < slotAiPins.GetNumPins(); ++idx) {
                            if (idx != (pin - 1)) {
                                loadPinMI[smpIndex - 1][writeIdx] = measI[SITE_1][idx];
                                writeIdx++;
                            }
                        }
                        VI.Gate(testPins, VI_GATE_OFF_LOZ);
                        VI.Gate(loadPins, VI_GATE_OFF_HIZ);
                    }
                    dutyCycleValue[6] = VI.ReadDutyCycleCredit(testPins)[SITE_1][0];
                    VI.ReadAlarms(slotAPins); // clear alarm status
                    alarms = readAlarmsFromRegister ? HCVI_DcvUtil::readAlarms(testiPins) : VI.ReadAlarms(testPins, VI_ALARM_NONE);
                    gateAlarmState[6] = (alarms[SITE_1][0] & VI_ALARM_GATE) ? 1 : 0;
                    clampAlarmState[6] = (alarms[SITE_1][0] & VI_ALARM_CLAMP) ? 1 : 0;
                    for (int dlogIdx = 0; dlogIdx < 7; ++dlogIdx) {
                        utl_IPinMLIter iPinsItr = testiPins.Begin();
                        int slot = (*iPinsItr).GetBoardSlot();
                        int chan = (*iPinsItr).GetBoardChannel();
                        double expectedValue = 100.0;
                        std::ostringstream dlogMsg;
                        if (dlogIdx == 0) {
                            dlogMsg << "Before Gate On / Voltage " << voltageRegion[vRange] << "V / Current " << currentRegion[iRange] << "A";
                            expectedValue = 100.0;
                        }
                        else if (dlogIdx == 1) {
                            dlogMsg << "At 75 percent / After Gate On";
                            if (currentRegion[iRange] > 0.25)
                                expectedValue = 75.0;
                        }
                        else if (dlogIdx == 2) {
                            dlogMsg << "At 50 percent / After Gate On";
                            if (currentRegion[iRange] > 0.25)
                                expectedValue = 50.0;
                        }
                        else if (dlogIdx == 3) {
                            dlogMsg << "At 25 percent / After Gate On";
                            if (currentRegion[iRange] > 0.25)
                                expectedValue = 25.0;
                        }
                        else if (dlogIdx == 4) {
                            dlogMsg << "At 0 percent / After Gate On";
                            if (currentRegion[iRange] > 0.25)
                                expectedValue = 0.0;
                        }
                        else if (dlogIdx == 5 && ((currentRegion[iRange] < 0.25) || ((currentRegion[iRange] < 0.75) && voltageRegion[vRange] < 22.5))) {
                            dlogMsg << "Gated On DC";
                            if (currentRegion[iRange] > 0.25)
                                expectedValue = 0.0;
                        }
                        else if (dlogIdx == 5)
                            dlogMsg << "Gated Off Duty Cycle Alarm";
                        else if (dlogIdx == 6)
                            dlogMsg << "After Gate Off and cleared alarms";
                        double loLim = expectedValue - 5;
                        double hiLim = expectedValue + 5;
                        if (HCVI_DcvUtil::isSim())
                            dutyCycleValue[dlogIdx] = expectedValue;
                        int testId = vRange * 10000 + iRange * 1000 + dlogIdx * 100;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ testId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ dutyCycleValue[dlogIdx],
                            /* expected */ expectedValue,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_PERCENT,
                            /* comment  */ dlogMsg.str().c_str());
                        expectedValue = 0;
                        if (HCVI_DcvUtil::isSim())
                            gateAlarmState[dlogIdx] = expectedValue;
                        dlogMsg.str("");
                        dlogMsg << "Gate Alarm State";
                        testId += 10;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ testId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ gateAlarmState[dlogIdx],
                            /* expected */ expectedValue,
                            /* loLim    */ gateAlarmState[dlogIdx],
                            /* hiLim    */ gateAlarmState[dlogIdx],
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_INT,
                            /* comment  */ dlogMsg.str().c_str());
                        expectedValue = 0;
                        if (HCVI_DcvUtil::isSim())
                            gateAlarmState[dlogIdx] = expectedValue;
                        dlogMsg.str("");
                        dlogMsg << "Clamp Alarm State";
                        testId += 10;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ testId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ clampAlarmState[dlogIdx],
                            /* expected */ expectedValue,
                            /* loLim    */ clampAlarmState[dlogIdx],
                            /* hiLim    */ clampAlarmState[dlogIdx],
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_INT,
                            /* comment  */ dlogMsg.str().c_str());
                        if (dlogIdx == 2 || dlogIdx == 5) {
                            expectedValue = -iForce * 3.0;
                            loLim = expectedValue - expectedValue * 0.05;
                            hiLim = expectedValue + expectedValue * 0.05;
                            if (HCVI_DcvUtil::isSim())
                                testPinMI[dlogIdx] = expectedValue;
                            dlogMsg.str("");
                            dlogMsg << "Test Pin " << chan << " ADC MI";
                            testId += 1;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ testId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ testPinMI[dlogIdx],
                                /* expected */ expectedValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_AMP,
                                /* comment  */ dlogMsg.str().c_str());
                            int chIdx = 0;
                            if (dlogIdx == 2) {
                                for (utl_IPinMLIter pinItr = loadiPins.Begin(); !pinItr.End(); ++pinItr, ++chIdx) {
                                    slot = (*pinItr).GetBoardSlot();
                                    chan = (*pinItr).GetBoardChannel();
                                    expectedValue = iForce;
                                    loLim = expectedValue - fabs(expectedValue) * 0.05;
                                    hiLim = expectedValue + fabs(expectedValue) * 0.05;
                                    if (HCVI_DcvUtil::isSim())
                                        loadPinMI[dlogIdx][chIdx] = expectedValue;
                                    dlogMsg.str("");
                                    dlogMsg << "Load Pin " << chan << " ADC MI";
                                    testId += 1;
                                    testPassed &= GenericDlog::DLog(
                                        /* testID   */ testId,
                                        /* slot     */ slot,
                                        /* chan     */ chan,
                                        /* value    */ loadPinMI[dlogIdx][chIdx],
                                        /* expected */ expectedValue,
                                        /* loLim    */ loLim,
                                        /* hiLim    */ hiLim,
                                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                        /* units    */ DCV::DLOG_UNIT_AMP,
                                        /* comment  */ dlogMsg.str().c_str());
                                }
                            }
                        }
                    } // for each dlogIdx
                } // for each iRange
            } // for each vRange
            VI.ForceV(testPins, 0.0);
            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            VI.SetClampsI(loadPins, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
            VI.ForceI(loadPins, 0.0);
            VI.Gate(loadPins, VI_GATE_OFF_HIZ);
            VI.ForceV(loadPins, 0.0);
            VI.Gate(loadPins, VI_GATE_OFF_LOZ);\
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
            VI.SetRailsV(slotAPins, 25.0, -25.0);
        }
        CalConnect::connectBoardGndCalRelay(slotAiPins);
        CalConnect::connectChanHsLsRelays(slotAiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
        CalConnect::disconnectChanHfLfRelays(slotAiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
        CalConnect::disconnectChanHsLsRelays(slotAiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
        CalConnect::connectChanHsLsRelays(slotAiPins, CalConnect::GND_COMM);
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------