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
// Module: HCVI_VoltageClamp.cpp
//
// Purpose: Checks the basic functionality of voltages clamps of each channel.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_VoltageClamp.h"
#include "../common/HCVI_DiagUtil.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CheckTestIdRegistry.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include <math.h>

using namespace UTL;
using namespace LTXC;
using namespace DCV;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_VoltageClamp::Execute(const utl_IPinML& iPins)
{
    bool testPassed(true);
    int dcvMode = 0;
    int numTestPoints(4);
    int samples(0);
    double selectBWRange(5000);
    double delayTime(0.0);
    bool readAlarmsFromRegister(false);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("DelayTime", delayTime);
    DiagSupportLib::GetCharParameter("ReadAlarmsFromRegister", readAlarmsFromRegister);

    double vClampGainSpec = 0.0;
    double vClampOffsetSpec = 0.0;
    double dummyVar = 0.0;

    if (dcvMode == DCV::checker) {
        DiagSupportLib::GetTaskLimits("VClampGainSpec", vClampGainSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("VClampOffsetSpec", vClampOffsetSpec, dummyVar, dummyVar, 0.0, 0.0, 0.0);
    }

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // Initialize
    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::r60V);
    VI.SetBandwidth(viAPins, selectBWRange);
    double minVCalmp(-60.0);
    double maxVClamp(60.0);
    double iForce(5e-3);
    FloatM1D measV(viAPins.GetNumPins(), 0.0);
    std::stringstream dlogMsg;
    double expectedValue(0.0);
    for (int tp = 0; tp < numTestPoints; ++tp) {
        if ( tp < numTestPoints / 2) {
            iForce = (tp % 2 == 1) ? HCVI_DcvUtil::r5mA : -HCVI_DcvUtil::r5mA;
            expectedValue = (tp % 2 == 1) ? 0.0 : minVCalmp;
#ifdef USE_FPVI_POWERBOX
            HCVI_DcvUtil::setRailsV(viAPins, 0, -60);
#endif
            VI.SetClampsV(viAPins, 0.0, minVCalmp);
        }
        else {
            iForce = (tp % 2 == 1) ? HCVI_DcvUtil::r5mA : -HCVI_DcvUtil::r5mA;
            expectedValue = (tp % 2 == 1) ? maxVClamp : 0.0;
#ifdef USE_FPVI_POWERBOX
            HCVI_DcvUtil::setRailsV(viAPins, 60, 0);
#endif
            VI.SetClampsV(viAPins, maxVClamp, 0.0);
        }
        expectedValue = (tp % 2 == 0) ? HCVI_DcvUtil::getAdjustedClampVmin(expectedValue) : HCVI_DcvUtil::getAdjustedClampVmax(expectedValue);
        double loLim = expectedValue - (fabs(expectedValue) * vClampGainSpec + vClampOffsetSpec);
        double hiLim = expectedValue + (fabs(expectedValue) * vClampGainSpec + vClampOffsetSpec);
        VI.ForceI(viAPins, iForce);
        VI.Gate(viAPins, VI_GATE_ON);
        Cosmos::MicroSecDelay::wait(delayTime * 1e6); // delayTime default value is 10ms
        VI.MeasureVAverage(viAPins, measV, expectedValue);
        
        dlogMsg.str("");
        dlogMsg << "TP " << expectedValue << "V / Force " << iForce<< "A";
        int testID = tp * 100;
        if (HCVI_DcvUtil::isSim())
            measV[SITE_1] = expectedValue;

        testPassed &= HCVI_DcvUtil::DLog(
            /* testID    */ testID,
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
        if (dcvMode == DCV::checker) {
            testID += 1;
            expectedValue = 0.0;
            VI.ReadAlarms(viAPins); // clear alarm status
            IntM1D alarms = readAlarmsFromRegister ? HCVI_DcvUtil::readAlarms(viAiPins) : VI.ReadAlarms(viAPins, VI_ALARM_NONE);
            dlogMsg.str("");
            if (iForce > 0) {
                DiagSupportLib::GetTaskLimits("AlarmClampMax", expectedValue, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                dlogMsg << "Alarm Check: VI_ALARM_CLAMP_MAX" << std::endl;
            }
            else {
                DiagSupportLib::GetTaskLimits("AlarmClampMin", expectedValue, dummyVar, dummyVar, 0.0, 0.0, 0.0);
                dlogMsg << "Alarm Check: VI_ALARM_CLAMP_MIN" << std::endl;
            }
            bool triggerAlarm = true;
            int iPinsItrIdx(0);
            for (utl_IPinMLIter iPinsItr = viAiPins.Begin(); !iPinsItr.End(); ++iPinsItr, ++iPinsItrIdx) {
                int slot = (*iPinsItr).GetBoardSlot();
                int chan = (*iPinsItr).GetBoardChannel();
                if (iForce > 0)
                    triggerAlarm = (alarms[iPinsItrIdx] & VI_ALARM_CLAMP_MAX).AnyEqual(VI_ALARM_CLAMP_MAX);
                else
                    triggerAlarm = (alarms[iPinsItrIdx] & VI_ALARM_CLAMP_MIN).AnyEqual(VI_ALARM_CLAMP_MIN);

                if (HCVI_DcvUtil::isSim())
                    triggerAlarm = expectedValue;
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
        } // check alarm
    } // tp
    VI.ForceI(viAPins, 0.0);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------