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
// Module: HCVI_FullLoad.cpp
//
// Purpose: 
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_FullLoad.h"
#include "../common/HCVI_DiagUtil.h"
#include "../common/HCVI_CalVrfTestIdRegistry.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                 // for GenericDlog
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/idriver/calConnect.h"
#include <math.h>

using namespace UTL;
using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_HCVI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_FullLoad::Execute(const utl_IPinML& iPins)
{
    std::vector<fullLoadStruct> fullLoadStructs = {
        // vForce  iForce  negVClamp  posVClamp  iClamp  negRail  posRail      msgStr
        // ------  ------  ---------  ---------  ------  -------  -------  ---------------
        {   55.0,  -1.67,      -1.0,      56.0,    5.0,    -1.0,    56.0,  "+55V at +5.0A" },
        {   55.0,   1.67,      -1.0,      56.0,    5.0,    -1.0,    56.0,  "+55V at -5.0A" },
        {   60.0, -0.835,      -1.0,      60.0,    2.5,    -1.0,    60.0,  "+60V at +2.5A" },
        {   60.0,  0.835,      -1.0,      60.0,    2.5,    -1.0,    60.0,  "+60V at -2.5A" },
        {  -60.0, -0.835,     -60.0,       1.0,    2.5,   -60.0,     1.0,  "-60V at +2.5A" },
        {  -60.0,  0.835,     -60.0,       1.0,    2.5,   -60.0,     1.0,  "-60V at -2.5A" },
        {  -55.0,  -1.67,     -56.0,       1.0,    5.0,   -56.0,     1.0,  "-55V at +5.0A" },
        {  -55.0,   1.67,     -56.0,       1.0,    5.0,   -56.0,     1.0,  "-55V at -5.0A" },

        {    4.5,  -10.0,      -1.0,       4.5,   30.0,   -25.0,    25.0,  "+4.5V at +30.0A" },
        {   -4.5,   10.0,      -4.5,       1.0,   30.0,   -25.0,    25.0,  "-4.5V at -30.0A" },
        {    4.5,   3.33,      -1.0,       4.5,   30.0,   -25.0,    25.0,  "+4.5V at -10.0A" },
        {   -4.5,  -3.33,      -4.5,       1.0,   30.0,   -25.0,    25.0,  "-4.5V at +10.0A" },
    };

    bool testPassed(true);
    int dcvMode = 0;
    int verbose(0);
    int samples(0);
    int highCurrentSamples(0);
    bool skip30ARange(false);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("HighCurrentSamples", highCurrentSamples);
    DiagSupportLib::GetCharParameter("Skip30ARange", skip30ARange);

    GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    UTL::PinML allAPins, viAPins, testPins, loadPins;
    utl_IPinML allAiPins, viAiPins, testiPins, loadiPins;
    HCVI_DcvUtil::getAPins(iPins, allAPins, allAiPins);
    double gateTime(highCurrentSamples * 500e-9);
    VI.Initialize(allAPins);
    PinGroupFilter filtGrpBy1(allAiPins, 1);
    SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
        utl_IPinML thisSlotiPinML = ((*slotItr).second); // contains all the pins for this slot
        int slot = (*slotItr).first; // first slot for this cage
        if (thisSlotiPinML.GetNumPins() != 4)
            std::cout << "Error: Incorrect number of pins on slot " << slot << "." << std::endl;
        else
            viAPins += UTL_GetPinMLFromPgid(thisSlotiPinML.GetPgid());
    }
    if (viAPins.GetNumPins() == 0) {
        std::cout << "Error: No valid pins." << std::endl;
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    viAiPins = UTL_GetInternalPinML(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    CalConnect::connectBoardGndCalRelay(allAiPins);
    CalConnect::connectBoardCalResistor(allAiPins, 100e3);
    CalConnect::disconnectChanHfLfRelays(allAiPins, CalConnect::LF_CAL);
    CalConnect::disconnectChanHsLsRelays(allAiPins, CalConnect::GND_COMM);
    CalConnect::connectChanHsLsRelays(allAiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    CalConnect::connectChanHfLfRelays(allAiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
    CalConnect::disconnectChanHsLsRelays(allAiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
    for (int pin = 1; pin <= NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
        HCVI_DcvUtil::getOnePinPerSlot(viAiPins, testPins, testiPins, pin);
        loadPins = viAPins - testPins;
        loadiPins = UTL_GetInternalPinML(loadPins);
        testPassed &= checkAndDlogAlarms(100, testiPins, loadiPins, "Initial State");
        FloatM1D measV(testPins.GetNumPins(), 0.0);
        FloatM1D measI(loadiPins.GetNumPins(), 0.0);
        VI.SetBandwidth(testPins, HCVI_DcvUtil::BW40k);
        VI.SetBandwidth(loadPins, HCVI_DcvUtil::BW80k);
        VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::r60V);
        VI.SetClampsI(viAPins, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
        VI.SetMeasureIRange(viAPins, HCVI_DcvUtil::r5A);
        int testID(0);
        for (auto tp : fullLoadStructs) {
            if (skip30ARange && tp.iForce > 2.0)
                continue;
            FloatM2D measureVIData(viAPins.GetNumPins(), highCurrentSamples * 2, 0.0);
            FloatM2D measureVData(viAPins.GetNumPins(), highCurrentSamples * 2, 0.0);
            FloatM2D measureIData(viAPins.GetNumPins(), highCurrentSamples * 2, 0.0);
            VI.SetRailsV(viAPins, tp.posRail, tp.negRail);
            if (fabs(tp.iForce) < 2) {
                VI.SetClampsI(testPins, tp.iClamp, -tp.iClamp);
                VI.SetClampsV(loadPins, tp.posVClamp, tp.negVClamp);
                VI.ForceV(testPins, tp.vForce, HCVI_DcvUtil::r60V); // When FV or FI is 0, the measurement range will change and needs to be reset.
                VI.ForceI(loadPins, tp.iForce, HCVI_DcvUtil::r5A); // Same as the FV comment.
                VI.Gate(viAPins, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                VI.MeasureVAverage(testPins, measV, 0.0);
                VI.MeasureIAverage(loadPins, measI, 0.0);
            }
            else {
                VI.SetMeasureSamples(viAPins, highCurrentSamples * 2);
                VI.SetRailsV(viAPins, tp.posRail, tp.negRail, VI_RAILS_HIGH_CURRENT);
                VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::r5V);
                VI.SetMeasureIRange(viAPins, HCVI_DcvUtil::r30A);
                VI.SetClampsI(testPins, tp.iClamp, -tp.iClamp);
                VI.SetClampsV(loadPins, tp.posVClamp, tp.negVClamp);
                VI.ForceV(testPins, tp.vForce, HCVI_DcvUtil::r5V); // When FV or FI is 0, the measurement range will change and needs to be reset.
                VI.ForceI(loadPins, tp.iForce, HCVI_DcvUtil::r30A); // Same as the FV comment.
                VI.Gate(loadPins, VI_GATE_OFF_HIZ);
                HCVI_DcvUtil::measureGateTrigger(viAiPins, VI_MEASURE_V_I, gateTime, highCurrentSamples * 2);
                Cosmos::MicroSecDelay::wait(60000); // 60ms delay
                VI.ReadMeasureSamples(viAPins, measureVIData, 0.0);
                int testPinsDataIdx(0);
                int loadPinsDataIdx(0);
                int iPinsItrIdx(0);
                for (utl_IPinMLIter iPinsItr = viAiPins.Begin(); !iPinsItr.End(); ++iPinsItr, ++iPinsItrIdx) {
                    int slot = (*iPinsItr).GetBoardSlot();
                    int chan = (*iPinsItr).GetBoardChannel();
                    VP.Pick(measureVIData[SITE_1][iPinsItrIdx], 0, 2, measureVData[SITE_1][iPinsItrIdx], 0, 1, highCurrentSamples);
                    VP.Pick(measureVIData[SITE_1][iPinsItrIdx], 1, 2, measureIData[SITE_1][iPinsItrIdx], 0, 1, highCurrentSamples);
                    if (pin == chan) {
                        measV[SITE_1][testPinsDataIdx] = MATH.Average(measureVData[SITE_1][iPinsItrIdx]);
                        testPinsDataIdx++;
                    }
                    else {
                        measI[SITE_1][loadPinsDataIdx] = MATH.Average(measureIData[SITE_1][iPinsItrIdx]);
                        loadPinsDataIdx++;
                    }
                    if (verbose)
                        std::cout << "Slot " << slot << " Chan " << chan << " testPinsDataIdx: " << testPinsDataIdx << " loadPinsDataIdx: " << loadPinsDataIdx << std::endl;
                }
            }
            std::stringstream dlogMsg;
            dlogMsg << "Test Pin Forcing " << tp.vForce << "V" << std::endl;
            double expectedValue = tp.vForce;
            double loLim(expectedValue - (fabs(expectedValue) * 0.05));
            double hiLim(expectedValue + (fabs(expectedValue) * 0.05));
            if (HCVI_DcvUtil::isSim())
                measV[SITE_1] = expectedValue;
            testID += 10000;
            // Log Voltage
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ measV[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
            int iPinsItrIdx(0);
            for (utl_IPinMLIter iPinsItr = loadiPins.Begin(); !iPinsItr.End(); ++iPinsItr, ++iPinsItrIdx) {
                int slot = (*iPinsItr).GetBoardSlot();
                int chan = (*iPinsItr).GetBoardChannel();
                dlogMsg.str("");
                dlogMsg << "Load Pin " << chan << " Forcing " << tp.iForce << "A" << std::endl;
                expectedValue = -(tp.iForce) * 3;
                loLim = expectedValue - (fabs(expectedValue) * 0.05);
                hiLim = expectedValue + (fabs(expectedValue) * 0.05);
                if (HCVI_DcvUtil::isSim())
                    measI[SITE_1][iPinsItrIdx] = expectedValue;
                // Log Current
                testID += 1000;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ testID,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measI[SITE_1][iPinsItrIdx],
                    /* expected */ expectedValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ dlogMsg.str().c_str());
            }
            VI.ForceI(loadPins, 0.0);
            VI.Gate(loadPins, VI_GATE_OFF_HIZ);
            VI.ForceV(viAPins, 0.0);
            VI.Gate(viAPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
            testPassed &= checkAndDlogAlarms(testID, testiPins, loadiPins, tp.msgStr);
        }
    }
    CalConnect::connectChanHsLsRelays(allAiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
    CalConnect::disconnectChanHfLfRelays(allAiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
    CalConnect::disconnectChanHsLsRelays(allAiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    CalConnect::connectChanHsLsRelays(allAiPins, CalConnect::GND_COMM);
    CalConnect::disconnectBoardCalResistor(allAiPins, 1003e3);
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------
bool HCVI_FullLoad::checkAndDlogAlarms(const int testID, const utl_IPinML& testiPins, const utl_IPinML& loadiPins, const std::string& msg) {
    PinML testPins = UTL_GetPinMLFromPgid(testiPins.GetPgid());
    PinML loadPins = UTL_GetPinMLFromPgid(loadiPins.GetPgid());
    bool readAlarmsFromRegister(false);
    DiagSupportLib::GetCharParameter("ReadAlarmsFromRegister", readAlarmsFromRegister);
    IntM1D alarms = readAlarmsFromRegister ? HCVI_DcvUtil::readAlarms(testiPins) : VI.ReadAlarms(testPins, VI_ALARM_NONE);
    int clampAlarm(0);
    bool gateAlarm(true);
    double dutyCycle(0.0);
    int iPinsItrIdx(0);
    double expectedValue(0.0);
    std::stringstream dlogMsg;
    bool testPassed(true);
    int alarmTestID = testID + 1;
    for (utl_IPinMLIter iPinsItr = testiPins.Begin(); !iPinsItr.End(); ++iPinsItr, ++iPinsItrIdx) {
        int slot = (*iPinsItr).GetBoardSlot();
        int chan = (*iPinsItr).GetBoardChannel();
        PinM readPin = UTL_GetPinMFromPgid((*iPinsItr).GetPgid());
        utl_IPinML readiPin(UTL_GetInternalPinML(readPin));
        clampAlarm = alarms[iPinsItrIdx][SITE_1] & 0x3; // VI_ALARM_CLAMP_MIN and VI_ALARM_CLAMP_MAX
        gateAlarm = (alarms[iPinsItrIdx] & VI_ALARM_GATE).AnyEqual(VI_ALARM_GATE);
        dutyCycle = VI.ReadDutyCycleCredit(readPin)[SITE_1] * 100.0;
        if (HCVI_DcvUtil::isSim()) {
            clampAlarm = expectedValue;
            gateAlarm = expectedValue;
            dutyCycle = expectedValue;
        }
        dlogMsg.str("");
        dlogMsg << "Test Pin Clamp Alarm / " << msg;
        // Log Clamp Alarm
        testPassed &= GenericDlog::DLog(
            /* testID   */ alarmTestID,
            /* slot     */ slot,
            /* chan     */ chan,
            /* value    */ clampAlarm,
            /* expected */ expectedValue,
            /* loLim    */ expectedValue,
            /* hiLim    */ expectedValue,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_INT,
            /* comment  */ dlogMsg.str().c_str());
        dlogMsg.str("");
        dlogMsg << "Test Pin Gate Alarm / " << msg;
        // Log Gate Alarm
        alarmTestID += 1;
        testPassed &= GenericDlog::DLog(
            /* testID   */ alarmTestID,
            /* slot     */ slot,
            /* chan     */ chan,
            /* value    */ gateAlarm,
            /* expected */ expectedValue,
            /* loLim    */ expectedValue,
            /* hiLim    */ expectedValue,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_INT,
            /* comment  */ dlogMsg.str().c_str());
        dlogMsg.str("");
        dlogMsg << "Test Pin Duty Cycle / " << msg;
        double loLim(-0.5);
        double hiLim(100.0);
        // Log Duty Cycle
        alarmTestID += 1;
        testPassed &= GenericDlog::DLog(
            /* testID   */ alarmTestID,
            /* slot     */ slot,
            /* chan     */ chan,
            /* value    */ dutyCycle,
            /* expected */ expectedValue,
            /* loLim    */ loLim,
            /* hiLim    */ hiLim,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_PERCENT,
            /* comment  */ dlogMsg.str().c_str());
    } // utl_IPinMLIter iPinsItr
    alarms = readAlarmsFromRegister ? HCVI_DcvUtil::readAlarms(loadiPins) : VI.ReadAlarms(loadPins, VI_ALARM_NONE);
    iPinsItrIdx = 0;
    for (utl_IPinMLIter iPinsItr = loadiPins.Begin(); !iPinsItr.End(); ++iPinsItr, ++iPinsItrIdx) {
        alarmTestID += 10;
        int slot = (*iPinsItr).GetBoardSlot();
        int chan = (*iPinsItr).GetBoardChannel();
        PinM readPin = UTL_GetPinMFromPgid((*iPinsItr).GetPgid());
        utl_IPinML readiPin(UTL_GetInternalPinML(readPin));
        clampAlarm = alarms[iPinsItrIdx][SITE_1] & 0x3; // VI_ALARM_CLAMP_MIN and VI_ALARM_CLAMP_MAX
        gateAlarm = (alarms[iPinsItrIdx] & VI_ALARM_GATE).AnyEqual(VI_ALARM_GATE);
        dutyCycle = VI.ReadDutyCycleCredit(readPin)[SITE_1] * 100.0;
        if (HCVI_DcvUtil::isSim()) {
            clampAlarm = expectedValue;
            gateAlarm = expectedValue;
            dutyCycle = expectedValue;
        }
        dlogMsg.str("");
        dlogMsg << "Load Pin " << chan << " Clamp Alarm / " << msg;
        // Log Clamp Alarm
        testPassed &= GenericDlog::DLog(
            /* testID   */ alarmTestID,
            /* slot     */ slot,
            /* chan     */ chan,
            /* value    */ clampAlarm,
            /* expected */ expectedValue,
            /* loLim    */ expectedValue,
            /* hiLim    */ expectedValue,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_INT,
            /* comment  */ dlogMsg.str().c_str());
        dlogMsg.str("");
        dlogMsg << "Load Pin " << chan << " Gate Alarm / " << msg;
        // Log Gate Alarm
        alarmTestID += 1;
        testPassed &= GenericDlog::DLog(
            /* testID   */ alarmTestID,
            /* slot     */ slot,
            /* chan     */ chan,
            /* value    */ gateAlarm,
            /* expected */ expectedValue,
            /* loLim    */ expectedValue,
            /* hiLim    */ expectedValue,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_INT,
            /* comment  */ dlogMsg.str().c_str());
        dlogMsg.str("");
        dlogMsg << "Load Pin " << chan << " Duty Cycle / " << msg;
        double loLim(-0.5);
        double hiLim(100.0);
        // Log Duty Cycle
        alarmTestID += 1;
        testPassed &= GenericDlog::DLog(
            /* testID   */ alarmTestID,
            /* slot     */ slot,
            /* chan     */ chan,
            /* value    */ dutyCycle,
            /* expected */ expectedValue,
            /* loLim    */ loLim,
            /* hiLim    */ hiLim,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_PERCENT,
            /* comment  */ dlogMsg.str().c_str());
    } // utl_IPinMLIter iPinsItr
    VI.ReadAlarms(testPins); // clear alarm status
    VI.ReadAlarms(loadPins); // clear alarm status

    return testPassed;
}