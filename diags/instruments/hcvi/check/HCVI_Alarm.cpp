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
// Module: HCVI_Alarm.cpp
//
// Purpose: Checks the alarms bit set by the FPGA are set when the hardware 
//          conditions trigger them.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_Alarm.h"
#include "../common/HCVI_DiagUtil.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CheckTestIdRegistry.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/idriver/calConnect.h"
#include <math.h>

using namespace UTL;
using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_HCVI;

// ---------------------------------------------------------------------------
bool HCVI_Alarm::AlarmTestOnMV(const utl_IPinML& iPins)
{
    std::vector<mvAlarmStruct> mvAlarmStructs = {
        // iForce        vRange        expectedValue  alarmStatus     testMsg
        // ------  ------------------  -------------  -----------  --------------
        {    0.0,  HCVI_DcvUtil::r5V,           0.0,           0,  "Clear Alarms" }, // VI_ALARM_NONE
        {  0.001,  HCVI_DcvUtil::r5V,           5.0,           1,  "Overflow"     }, // VI_ALARM_MEASURE_OVERFLOW
        {    0.0,  HCVI_DcvUtil::r5V,           0.0,           0,  "Clear Alarms" }, // VI_ALARM_NONE
        { -0.001,  HCVI_DcvUtil::r5V,          -5.0,           1,  "Underflow"    }, // VI_ALARM_MEASURE_UNDERFLOW
        {    0.0,  HCVI_DcvUtil::r5V,           0.0,           0,  "Clear Alarms" }  // VI_ALARM_NONE
    };
    int verbose(0);
    int samples(2048);
    double delayTime(0.0);
    bool readAlarmsFromRegister(false);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("DelayTime", delayTime);
    DiagSupportLib::GetCharParameter("ReadAlarmsFromRegister", readAlarmsFromRegister);

    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#endif
    std::stringstream dlogMsg;
    FloatM1D measV(viAPins.GetNumPins(), 0.0);
    int expOvfUnf(0);
    bool testPassed(true);
    int testId(0);

    for (auto tp : mvAlarmStructs) {
        testId++;
        VI.SetClampsV(viAPins, tp.vRange, -tp.vRange);
        VI.SetMeasureVRange(viAPins, tp.vRange);
        VI.ForceI(viAPins, tp.iForce);
        VI.Gate(viAPins, VI_GATE_ON);
        Cosmos::MicroSecDelay::wait(delayTime * 1e6); // delayTime default value is 10ms
        VI.MeasureVAverage(viAPins, measV, tp.expectedValue);
        if (verbose) {
            double expectedValue(0.0);
            if (tp.iForce != 0)
                expectedValue = (tp.iForce < 0) ? HCVI_DcvUtil::getAdjustedClampVmin(tp.expectedValue) : HCVI_DcvUtil::getAdjustedClampVmax(tp.expectedValue);
            double loLim(expectedValue - 0.5);
            double hiLim(expectedValue + 0.5);
            dlogMsg.str("");
            dlogMsg << tp.testMsg << " / FI: " << HCVI_DcvUtil::convertToString(tp.iForce) << " MV Range: " << tp.vRange << "V";
            if (HCVI_DcvUtil::isSim())
                measV[SITE_1] = expectedValue;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ viAiPins,
                /* FloatS1D  */ measV[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
        }
        for (utl_IPinMLIter iPinsItr = viAiPins.Begin(); !iPinsItr.End(); ++iPinsItr) {
            int slot = (*iPinsItr).GetBoardSlot();
            int chan = (*iPinsItr).GetBoardChannel();
            PinML testPins = UTL_GetPinMLFromPgid((*iPinsItr).GetPgid());
            utl_IPinML testiPins = UTL_GetInternalPinML(testPins);
            VI.ReadAlarms(viAPins); // clear alarm status
            IntM1D bitOvfUnf = readAlarmsFromRegister ? HCVI_DcvUtil::readAlarms(testiPins) : VI.ReadAlarms(testPins, VI_ALARM_NONE);
            if (verbose)
                std::cout << "alarm status: " << std::hex << bitOvfUnf << std::endl;
            if (tp.iForce > 0)
                bitOvfUnf = bitOvfUnf & tp.alarmStatus;
            else
                bitOvfUnf = bitOvfUnf & (tp.alarmStatus << 1);
            int alarmResult = (bitOvfUnf > 0) ? 1 : 0;
            expOvfUnf = tp.alarmStatus;
            if (HCVI_DcvUtil::isSim())
                alarmResult = expOvfUnf;
            dlogMsg.str("");
            dlogMsg << tp.testMsg << " / FI: " << HCVI_DcvUtil::convertToString(tp.iForce) << " MV Range: " << tp.vRange << "V";
            testPassed &= GenericDlog::DLog(
                /* testID   */ testId * 10,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ alarmResult,
                /* expected */ expOvfUnf, // bitOvfUnf value = 1 or 0
                /* loLim    */ expOvfUnf,
                /* hiLim    */ expOvfUnf,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_INT,
                /* comment  */ dlogMsg.str().c_str());
        }
        VI.ForceI(viAPins, 0.0);
        VI.Gate(viAPins, VI_GATE_OFF_HIZ);
        Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
        VI.ReadAlarms(viAPins); // clear alarm status
    }
    VI.Initialize(viAPins);
    return testPassed;
}

bool HCVI_Alarm::AlarmTestOnMI(const utl_IPinML& iPins)
{
    std::vector<miAlarmStruct> miAlarmStructs = {
        // vForce         iRange        expectedValue  alarmStatus     testMsg
        // ------  -------------------  -------------  -----------  --------------
        {    0.0,  HCVI_DcvUtil::r5mA,           0.0,           0,  "Clear Alarms" }, // VI_ALARM_NONE
        {    1.0,  HCVI_DcvUtil::r5mA,         0.005,           1,  "Overflow"     }, // VI_ALARM_MEASURE_OVERFLOW
        {    0.0,  HCVI_DcvUtil::r5mA,           0.0,           0,  "Clear Alarms" }, // VI_ALARM_NONE
        {   -1.0,  HCVI_DcvUtil::r5mA,        -0.005,           1,  "Underflow"    }, // VI_ALARM_MEASURE_UNDERFLOW
        {    0.0,  HCVI_DcvUtil::r5mA,           0.0,           0,  "Clear Alarms" }  // VI_ALARM_NONE
    };
    int verbose(0);
    int samples(2048);
    double delayTime(0.0);
    bool readAlarmsFromRegister(false);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("DelayTime", delayTime);
    DiagSupportLib::GetCharParameter("ReadAlarmsFromRegister", readAlarmsFromRegister);

    PinML viAPins, testPins;
    utl_IPinML viAiPins, testiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    std::stringstream dlogMsg;
    int expOvfUnf(0);
    bool testPassed(true);
    int testId(0);

    for (auto tp : miAlarmStructs) {
        testId ++;
        VI.SetClampsI(viAPins, tp.iRange, -tp.iRange);
        VI.SetMeasureIRange(viAPins, tp.iRange);
        for (int pin = 1; pin <= NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
            HCVI_DcvUtil::getOnePinPerSlot(viAiPins, testPins, testiPins, pin);
            FloatM1D measI(testPins.GetNumPins(), 0.0);
            CalConnect::connectBoardGndCalRelay(testiPins);
            CalConnect::connectBoardCalResistor(testiPins, HCVI_DcvUtil::r100ohm);
            CalConnect::connectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
            CalConnect::connectChanHsLsRelays(testiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
            CalConnect::connectChanHfLfRelays(testiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
            CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
            VI.ForceV(testPins, tp.vForce);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(delayTime * 1e6); // delayTime default value is 10ms
            VI.MeasureIAverage(testPins, measI, tp.expectedValue);
            if (verbose) {
                double expectedValue(0.0);
                double loLim(expectedValue - 0.005);
                double hiLim(expectedValue + 0.005);
                if (tp.vForce != 0) {
                    expectedValue = (tp.vForce < 0) ? HCVI_DcvUtil::getAdjustedClampImin(tp.expectedValue, tp.iRange) : HCVI_DcvUtil::getAdjustedClampImax(tp.expectedValue, tp.iRange);
                    loLim = expectedValue - fabs(expectedValue) * 0.05;
                    hiLim = expectedValue + fabs(expectedValue) * 0.05;
                }
                dlogMsg.str("");
                dlogMsg << tp.testMsg << " / FV: " << tp.vForce << "V MI Range: " << HCVI_DcvUtil::convertToString(tp.iRange);
                if (HCVI_DcvUtil::isSim())
                    measI[SITE_1] = expectedValue;
                testPassed &= HCVI_DcvUtil::DLog(
                    /* testID    */ testId * 100,
                    /* utl_IPinML*/ testiPins,
                    /* FloatS1D  */ measI[SITE_1],
                    /* expected  */ expectedValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ dlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR);
            }
            for (utl_IPinMLIter iPinsItr = testiPins.Begin(); !iPinsItr.End(); ++iPinsItr) {
                int slot = (*iPinsItr).GetBoardSlot();
                int chan = (*iPinsItr).GetBoardChannel();
                PinML testPerPins = UTL_GetPinMLFromPgid((*iPinsItr).GetPgid());
                utl_IPinML testPeriPins = UTL_GetInternalPinML(testPerPins);
                VI.ReadAlarms(viAPins); // clear alarm status
                IntM1D bitOvfUnf = readAlarmsFromRegister ? HCVI_DcvUtil::readAlarms(testPeriPins) : VI.ReadAlarms(testPerPins, VI_ALARM_NONE);
                if (verbose)
                    std::cout << "alarm status: " << std::hex << bitOvfUnf << std::endl;
                if (tp.vForce > 0)
                    bitOvfUnf = bitOvfUnf & tp.alarmStatus;
                else
                    bitOvfUnf = bitOvfUnf & (tp.alarmStatus << 1);
                int alarmResult = (bitOvfUnf > 0) ? 1 : 0;
                expOvfUnf = tp.alarmStatus;
                if (HCVI_DcvUtil::isSim())
                    alarmResult = expOvfUnf;
                dlogMsg.str("");
                dlogMsg << tp.testMsg << " / FV: " << tp.vForce << "V MI Range: " << HCVI_DcvUtil::convertToString(tp.iRange);
                testPassed &= GenericDlog::DLog(
                    /* testID   */ testId * 1000,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ alarmResult,
                    /* expected */ expOvfUnf, // bitOvfUnf value = 1 or 0
                    /* loLim    */ expOvfUnf,
                    /* hiLim    */ expOvfUnf,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_INT,
                    /* comment  */ dlogMsg.str().c_str());
            }
            VI.ForceV(testPins, 0.0);
            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
            VI.ReadAlarms(viAPins); // clear alarm status
            CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
            CalConnect::disconnectBoardCalResistor(testiPins, HCVI_DcvUtil::r100ohm);
            CalConnect::disconnectChanHfLfRelays(testiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
            CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
        }
        VI.Initialize(viAPins);
    }

    return testPassed;
}

LTXC::DCVAPI::DiagStatus HCVI_Alarm::Execute(const utl_IPinML& iPins)
{
    bool totalTestPassed(true);
    
    bool alarmTestOnMV(true);
    bool alarmTestOnMI(true);
    DiagSupportLib::GetCharParameter("AlarmTestOnMV", alarmTestOnMV);
    DiagSupportLib::GetCharParameter("AlarmTestOnMI", alarmTestOnMI);

    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Subtask
    if (alarmTestOnMV == true) {
        DCV::GenericDlog::DLogSubtitle("MV Overrange Test");
        totalTestPassed &= AlarmTestOnMV(iPins);
    }
    
    if (alarmTestOnMI == true) {
        DCV::GenericDlog::DLogSubtitle("MI Overrange Test");
        totalTestPassed &= AlarmTestOnMI(iPins);
    }
    
    return totalTestPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void HCVI_Alarm::TaskCleanup(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.Initialize(viAPins);
}
//-----------------------------------------------------------------------------