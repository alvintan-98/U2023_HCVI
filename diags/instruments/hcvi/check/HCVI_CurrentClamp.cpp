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
// Module: HCVI_CurrentClamp.cpp
//
// Purpose: Checks the basic functionality of current clamps of each channel.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_CurrentClamp.h"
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

LTXC::DCVAPI::DiagStatus HCVI_CurrentClamp::Execute(const utl_IPinML& iPins)
{
    std::vector<iClampStruct> iClampStructs = {
        //vforce           vRange          iClamp    resistor            iRange           iRangeIdx
        //------  ---------------------  ---------   ---------     --------------------   ---------
        {   2.0,   HCVI_DcvUtil::r2p5V,      5e-6,      100e3,      HCVI_DcvUtil::r5uA,         0 },
        {   2.0,   HCVI_DcvUtil::r2p5V,     50e-6,       10e3,     HCVI_DcvUtil::r50uA,         1 },
        {   2.0,   HCVI_DcvUtil::r2p5V,    500e-6,        1e3,    HCVI_DcvUtil::r500uA,         2 },
        {   2.0,   HCVI_DcvUtil::r2p5V,      5e-3,        100,      HCVI_DcvUtil::r5mA,         3 },
        {   2.0,   HCVI_DcvUtil::r2p5V,     50e-3,         10,     HCVI_DcvUtil::r50mA,         4 },
        {   2.0,   HCVI_DcvUtil::r2p5V,    500e-3,          1,    HCVI_DcvUtil::r500mA,         5 },
        {   2.0,   HCVI_DcvUtil::r2p5V,       5.0,        0.1,       HCVI_DcvUtil::r5A,         6 },
        {   2.0,   HCVI_DcvUtil::r2p5V,      30.0,     0.0167,      HCVI_DcvUtil::r30A,         7 },
    };
    
    bool testPassed(true);
    int dcvMode = 0;
    int numTestPoints(4);
    int samples(0);
    double selectIRange(0.0);
    double selectBWRange(5000);
    bool skip30ARange(false);
    double delayTime(0.0);
    bool readAlarmsFromRegister(false);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("Skip30ARange", skip30ARange);
    DiagSupportLib::GetCharParameter("DelayTime", delayTime);
    DiagSupportLib::GetCharParameter("ReadAlarmsFromRegister", readAlarmsFromRegister);

    double miTolerance(0.0);
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // Initialize
    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetClampsI(viAPins, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
    VI.SetMeasureIRange(viAPins, HCVI_DcvUtil::r5uA);
    VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::r2p5V);
    VI.SetBandwidth(viAPins, selectBWRange);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#endif

    UTL::PinML testPins;
    utl_IPinML testiPins;
    double vForce(0.0);
    double minIClamp(0.0);
    double maxIClamp(0.0);
    double expectedValue(0.0);
    std::stringstream dlogMsg;
    for (auto tp : iClampStructs) {
        if((selectIRange != 0) && (tp.iRange != selectIRange))
            continue;
        if (skip30ARange && HCVI_DcvUtil::IRanges[tp.iRangeIdx] == HCVI_DcvUtil::r30A)
            continue;
        if (HCVI_DcvUtil::IRanges[tp.iRangeIdx] == HCVI_DcvUtil::r30A)
            VI.SetRailsV(viAPins, HCVI_DcvUtil::r25V, -HCVI_DcvUtil::r25V, VI_RAILS_HIGH_CURRENT);
        VI.SetMeasureIRange(viAPins, tp.iRange);

        for (int pin = 1; pin <= NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
            HCVI_DcvUtil::getOnePinPerSlot(viAiPins, testPins, testiPins, pin);
            FloatM1D measI(testPins.GetNumPins(), 0.0);
            CalConnect::connectBoardGndCalRelay(testiPins);
            CalConnect::connectBoardCalResistor(testiPins, tp.resistor);
            CalConnect::connectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
            CalConnect::connectChanHsLsRelays(testiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
            CalConnect::connectChanHfLfRelays(testiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
            CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
            for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
                switch(tpIdx) {
                    case 0:
                        minIClamp = -tp.iClamp;
                        maxIClamp = tp.iClamp/2.0;
                        vForce = -tp.vForce;
                        expectedValue = minIClamp;
                        break;
                    case 1:
                        minIClamp = -tp.iClamp;
                        maxIClamp = 0.0;
                        vForce = tp.vForce;
                        expectedValue = 0.0;
                        break;
                    case 2:
                        minIClamp = 0.0;
                        maxIClamp = tp.iClamp;
                        vForce = -tp.vForce;
                        expectedValue = 0.0;
                        break;
                    case 3:
                        minIClamp = -tp.iClamp/2.0;
                        maxIClamp = tp.iClamp;
                        vForce = tp.vForce;
                        expectedValue = maxIClamp;
                        break;
                }
                    
                VI.SetClampsI(testPins, maxIClamp, minIClamp);
                VI.ForceV(testPins, vForce);
                VI.Gate(testPins, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(delayTime * 1e6); // delayTime default value is 10ms
                VI.ClearMeasurements(testPins);
                VI.MeasureIAverage(testPins, measI, expectedValue);
                //HCVI_DcvUtil::printDebugEmulatorRegs(testiPins);


                dlogMsg.str("");
                dlogMsg << "TP " << HCVI_DcvUtil::convertToString(expectedValue) << " / Force " << vForce << "V / " << HCVI_DcvUtil::convertToString(tp.iRange);
                expectedValue = (tpIdx % 2 == 0) ? HCVI_DcvUtil::getAdjustedClampImin(expectedValue, tp.iRange) : HCVI_DcvUtil::getAdjustedClampImax(expectedValue, tp.iRange);
                double loLim = expectedValue - tp.iRange * miTolerance;
                double hiLim = expectedValue + tp.iRange * miTolerance;
                int testID = tp.iRangeIdx * 1000 + tpIdx * 100;
                if (HCVI_DcvUtil::isSim())
                    measI[SITE_1] = expectedValue;
                testPassed &= HCVI_DcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ testiPins,
                    /* FloatS1D  */ measI[SITE_1],
                    /* expected  */ expectedValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ dlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR);
                if (dcvMode == DCV::checker) {
                    VI.ReadAlarms(testPins); // clear alarm status
                    IntM1D alarms = readAlarmsFromRegister ? HCVI_DcvUtil::readAlarms(testiPins) : VI.ReadAlarms(testPins, VI_ALARM_NONE);
                    dlogMsg.str("");
                    if (vForce > 0) {
                        DiagSupportLib::GetTaskLimits("AlarmClampMax", expectedValue, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        dlogMsg << "Alarm Check: VI_ALARM_CLAMP_MAX" << std::endl;
                    }
                    else {
                        DiagSupportLib::GetTaskLimits("AlarmClampMin", expectedValue, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                        dlogMsg << "Alarm Check: VI_ALARM_CLAMP_MIN" << std::endl;
                    }
                    bool triggerAlarm = true;
                    int iPinsItrIdx(0);
                    for (utl_IPinMLIter iPinsItr = testiPins.Begin(); !iPinsItr.End(); ++iPinsItr, ++iPinsItrIdx) {
                        int slot = (*iPinsItr).GetBoardSlot();
                        int chan = (*iPinsItr).GetBoardChannel();
                        if (vForce > 0)
                            triggerAlarm = (alarms[iPinsItrIdx] & VI_ALARM_CLAMP_MAX).AnyEqual(VI_ALARM_CLAMP_MAX);
                        else
                            triggerAlarm = (alarms[iPinsItrIdx] & VI_ALARM_CLAMP_MIN).AnyEqual(VI_ALARM_CLAMP_MIN);
                        if (HCVI_DcvUtil::isSim())
                            triggerAlarm = expectedValue;
                        testID += 10;
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ testID,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ (triggerAlarm == true) ? 1.0 : 0.0,
                            /* expected */ expectedValue,
                            /* loLim    */ expectedValue,
                            /* hiLim    */ expectedValue,
                            /* scaling  */ DCV::DLOG_SCALE_NONE,
                            /* units    */ DCV::DLOG_UNIT_INT,
                            /* comment  */ dlogMsg.str().c_str());
                    } // utl_IPinMLIter iPinsItr
                }
                VI.Gate(testPins, VI_GATE_OFF_LOZ);
                Cosmos::MicroSecDelay::wait(50000); // Allow to get out of clamp condition
            } // for tpIdx
            VI.ForceV(testPins, 0.0);
            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);
            CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
            CalConnect::disconnectBoardCalResistor(testiPins, tp.resistor);
            CalConnect::disconnectChanHfLfRelays(testiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
            CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
        } // for pin
    } // for tp
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------
