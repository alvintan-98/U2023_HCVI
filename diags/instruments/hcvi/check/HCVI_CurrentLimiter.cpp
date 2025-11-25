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
// Module: HCVI_CurrentLimiter.cpp
//
// Purpose: Checks the current limiter.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_CurrentLimiter.h"
#include "../common/HCVI_DiagUtil.h"
#include "core/testerbus/hwaccess/HWContext.h"    // LTXC::Core::HWContext
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CheckTestIdRegistry.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/config/hcviCalData.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include <math.h>

using namespace UTL;
using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_CurrentLimiter::Execute(const utl_IPinML& iPins)
{
    bool totalTestPassed(true);
    bool currentLimiterResistance(false);
    bool currentLimiterDynamic(false);

    DiagSupportLib::GetCharParameter("CurrentLimiterResistance", currentLimiterResistance);
    DiagSupportLib::GetCharParameter("CurrentLimiterDynamic", currentLimiterDynamic);

    GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (currentLimiterResistance == true) {
        DCV::GenericDlog::DLogSubtitle("Current Limiter Resistance Test");
        totalTestPassed &= CurrentLimiterResistance(iPins);
    }
    
    if (currentLimiterDynamic == true) {
        DCV::GenericDlog::DLogSubtitle("Current Limiter Dynamic Test");
        totalTestPassed &= CurrentLimiterDynamic(iPins);
    }

    return totalTestPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

bool HCVI_CurrentLimiter::CurrentLimiterResistance(const utl_IPinML& iPins)
{
    // TODO: It need to be checked when doing integration. 30A has not yet been defined.
    double rcl[MAX_MI_RANGES] = { 4.0, 4.0, 4.0, 4.0, 2.425, 0.640, 0.075, 0.0 }; // Actual resistor values
    // TODO: It need to be checked when doing integration. 30A has not yet been defined.
    double fetRdson[MAX_MI_RANGES] = { 0.450, 0.450, 0.450, 0.450, 0.220, 0.220, 0.0525, 0.0 }; // empirical measurements for FPVIx
    int samples(0);
    int selectChannel(0);
    double selectIRange(0.0);
    double selectBWRange(5000);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectChannel", selectChannel);
    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    bool testPassed(true);
    UTL::PinML viAPins, slotAPins, testPins, loadPins;
    utl_IPinML viAiPins, slotAiPins, testiPins, loadiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // Initialize
    VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetClampsV(viAPins, HCVI_DcvUtil::r5V, -HCVI_DcvUtil::r5V);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25.0, -25.0);
#else
    VI.SetRailsV(viAPins, HCVI_DcvUtil::r10V, -HCVI_DcvUtil::r10V);
#endif
    for (int pin = 1; pin <= NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
        if (selectChannel != 0 && selectChannel != pin)
            continue;
        HCVI_DcvUtil::getOnePinPerSlot(viAiPins, testPins, testiPins, pin);
        // test pin is 1, load pin is 2
        // test pin is 2, load pin is 3
        // test pin is 3, load pin is 4
        // test pin is 4, load pin is 1
        if (pin == 4)
            HCVI_DcvUtil::getOnePinPerSlot(viAiPins, loadPins, loadiPins, 1);
        else
            HCVI_DcvUtil::getOnePinPerSlot(viAiPins, loadPins, loadiPins, pin + 1);
        if (testPins.GetNumPins() == 0 || loadPins.GetNumPins() == 0)
            continue;
        PinML pairPins = testPins + loadPins;
        utl_IPinML pairiPins(UTL_GetInternalPinML(pairPins));
        FloatM1D measI1(testPins.GetNumPins(), 0.0);
        FloatM1D measI2(testPins.GetNumPins(), 0.0);
        CalConnect::connectChanHsLsRelays(pairiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
        CalConnect::connectChanHfLfRelays(pairiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
        for (int iRange = 4; iRange < 7; ++iRange) { // IRange: 50mA, 500mA, 5A
            if (selectIRange != 0 && selectIRange != HCVI_DcvUtil::IRanges[iRange])
                continue;
            double iForce = HCVI_DcvUtil::IRanges[iRange] * 0.4; // Force 40% of full scale range
            VI.SetMeasureIRange(testPins, HCVI_DcvUtil::IRanges[iRange]);
            VI.SetClampsI(testPins, HCVI_DcvUtil::IRanges[iRange], -HCVI_DcvUtil::IRanges[iRange]);
            VI.SetMeasureVRange(loadPins, HCVI_DcvUtil::r25V);
            VI.ForceV(testPins, 5.0);
            VI.ForceI(loadPins, iForce);
            VI.Gate(pairPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
            VI.MeasureIAverage(testPins, measI1, 0.0);
            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            VI.Gate(loadPins, VI_GATE_OFF_HIZ);
            reg.setResource(testiPins.GetFilteredTesterBusResource());
            // CLT: Current limit test. See Section 3.19 for information related to AMP_OUT.
            // Controls two outputs from FC: 0: IMEAS_MUX_EN = 1 and MUX_AMP_OUT = 0 and 1: IMEAS_MUX_EN = 0 and MUX_AMP_OUT = 1
            reg.write(CH_CSR1, CH_CSR1_CLT_WE | (1 << CH_CSR1_CLT_OFFSET)); // Controls IMEAS_MUX_EN and MUX_AMP_OUT
            VI.Gate(pairPins, VI_GATE_ON);
            VI.MeasureIAverage(testPins, measI2, 0.0);
            FloatM1D testRes(testPins.GetNumPins(), 0.0);
            testRes = ((measI1 - measI2) - 1.0) * 0.5 / HCVI_DcvUtil::IRanges[iRange] - fetRdson[iRange];
            std::stringstream dlogMsg;
            dlogMsg << "Current Limiter Resistance / IRange " << HCVI_DcvUtil::convertToString(HCVI_DcvUtil::IRanges[iRange]) << std::endl;
            double expectedValue = rcl[iRange];
            double loLim(expectedValue - (fabs(expectedValue) * 0.2));
            double hiLim(expectedValue + (fabs(expectedValue) * 0.2));
            if (HCVI_DcvUtil::isSim())
                testRes[SITE_1] = expectedValue;
            int testID = 10 * iRange;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ testRes[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_OHM,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
            reg.write(CH_CSR1, CH_CSR1_CLT_WE | (0 << CH_CSR1_CLT_OFFSET)); // Reset Current Limiter Test controls
            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            VI.Gate(loadPins, VI_GATE_OFF_HIZ);
            VI.ForceV(pairPins, 0.0);
            VI.Gate(pairPins, VI_GATE_OFF_LOZ);
        }
        CalConnect::disconnectChanHsLsRelays(pairiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
        CalConnect::disconnectChanHfLfRelays(pairiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

bool HCVI_CurrentLimiter::CurrentLimiterDynamic(const utl_IPinML& iPins)
{
    int samples(0);
    int selectChannel(0);
    double selectIRange(0.0);
    int curLimSampStart(0);
    int curLimSampEnd(0);
    int clampSampStart(0);
    int clampSampEnd(0);
    bool dumpData(false);

    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectChannel", selectChannel);
    DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
    DiagSupportLib::GetCharParameter("CurLimSampStart", curLimSampStart);
    DiagSupportLib::GetCharParameter("CurLimSampEnd", curLimSampEnd);
    DiagSupportLib::GetCharParameter("ClampSampStart", clampSampStart);
    DiagSupportLib::GetCharParameter("ClampSampEnd", clampSampEnd);
    DiagSupportLib::GetCharParameter("DumpData", dumpData);

    // TODO: It need to be checked when doing integration.
    const double iClampLoLim[2] = { 0.07, 0.5 }; // 50mA, 500mA
    const double iClampHiLim[2] = { 0.45, 1.45 }; // 50mA, 500mA

    bool testPassed(true);
    UTL::PinML viAPins, slotAPins, testPins, loadPins;
    utl_IPinML viAiPins, slotAiPins, testiPins, loadiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    // Initialize
    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    for (int pin = 1; pin <= NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
        if (selectChannel != 0 && selectChannel != pin)
            continue;
        HCVI_DcvUtil::getOnePinPerSlot(viAiPins, testPins, testiPins, pin);
        // test pin is 1, load pin is 2
        // test pin is 2, load pin is 3
        // test pin is 3, load pin is 4
        // test pin is 4, load pin is 1
        if (pin == 4)
            HCVI_DcvUtil::getOnePinPerSlot(viAiPins, loadPins, loadiPins, 1);
        else
            HCVI_DcvUtil::getOnePinPerSlot(viAiPins, loadPins, loadiPins, pin + 1);
        if (testPins.GetNumPins() == 0 || loadPins.GetNumPins() == 0)
            continue;
        PinML pairPins = testPins + loadPins;
        utl_IPinML pairiPins(UTL_GetInternalPinML(pairPins));
        FloatM2D measI(testPins.GetNumPins(), samples);
        CalConnect::connectChanHsLsRelays(pairiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
        CalConnect::connectChanHfLfRelays(pairiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
        for (int posNeg = 0; posNeg < 2; ++posNeg) {
            int sign = (posNeg == 0) ? 1 : -1;
            double posVoltage = (posNeg == 0) ? 50.0 : 0.0;
            double negVoltage = (posNeg == 0) ? 0.0 : -50.0;
#ifdef USE_FPVI_POWERBOX
            HCVI_DcvUtil::setRailsV(pairPins, posVoltage, negVoltage);
#else
            VI.SetRailsV(pairPins, posVoltage, negVoltage);
#endif
            VI.SetClampsV(loadPins, posVoltage, negVoltage);
            VI.SetBandwidth(testPins, HCVI_DcvUtil::BW20k);
            VI.SetBandwidth(loadPins, HCVI_DcvUtil::BW80k);
            for (int iRange = 4; iRange < 6; ++iRange) { // IRange: 50mA, 500mA
                if (selectIRange != 0 && selectIRange != HCVI_DcvUtil::IRanges[iRange])
                    continue;
                VI.SetMeasureIRange(testPins, HCVI_DcvUtil::IRanges[iRange]);
                VI.SetClampsI(testPins, HCVI_DcvUtil::IRanges[iRange], -HCVI_DcvUtil::IRanges[iRange]);
                VI.SetMeasureIRange(loadPins, HCVI_DcvUtil::IRanges[iRange] * 10);
                VI.ForceV(testPins, 50.0 * sign);
                VI.ForceI(loadPins, 0.0);
                VI.Gate(pairPins, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
                VI.ClearMeasurements(loadPins);
                VI.StartMeasure(loadPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, HCVI_DcvUtil::IRanges[iRange] * 10, samples, UTL_VOID, 1);
                VI.ForceI(loadPins, -HCVI_DcvUtil::IRanges[iRange] * 10 * sign);
                VI.Wait(loadPins);
                VI.ReadMeasureSamples(loadPins, measI, 0.0);
                int iPinsItrIdx(0);
                for (utl_IPinMLIter iPinsItr = testiPins.Begin(); !iPinsItr.End(); ++iPinsItr, ++iPinsItrIdx) {
                    int slot = (*iPinsItr).GetBoardSlot();
                    int chan = (*iPinsItr).GetBoardChannel();
                    if (dumpData) {
                        std::stringstream dataPath;
                        dataPath << "/tmp/currentLimiter_" << HCVI_DcvUtil::convertToString(HCVI_DcvUtil::IRanges[iRange]) << "_Slot" << slot << "_Ch" << chan << ".csv";
                        HCVI_DcvUtil::dumpCapture(measI[SITE_1][iPinsItrIdx], dataPath.str().c_str());
                    }
                    double avgLim(0);
                    double avgRes(0);
                    for (int i = curLimSampStart; i < curLimSampEnd; ++i)
                        avgLim += measI[SITE_1][iPinsItrIdx][i];
                    for (int i = clampSampStart; i < clampSampEnd; ++i)
                        avgRes += measI[SITE_1][iPinsItrIdx][i];
                    avgLim /= (curLimSampEnd - curLimSampStart);
                    avgRes /= (clampSampEnd - clampSampStart);
                    std::stringstream dlogMsg;
                    dlogMsg << "Current limiter response / IRange " << HCVI_DcvUtil::convertToString(HCVI_DcvUtil::IRanges[iRange]) << std::endl;
                    // iClampLoLim[0]-> 50mA, iClampLoLim[1]-> 500mA
                    // iClampHiLim[0]-> 50mA, iClampHiLim[1]-> 500mA
                    double expectedValue = -((iClampHiLim[iRange - 4] + iClampLoLim[iRange - 4]) / 2) * sign;
                    double tolerance = (iClampHiLim[iRange - 4] - iClampLoLim[iRange - 4]) / 2;
                    double loLim = expectedValue - tolerance;
                    double hiLim = expectedValue + tolerance;
                    if (HCVI_DcvUtil::isSim())
                        avgLim = expectedValue;
                    int testID = 10000 + iRange * 1000 + posNeg * 100;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testID,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ avgLim,
                        /* expected */ expectedValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ dlogMsg.str().c_str());
                    testID += 10;
                    dlogMsg.str("");
                    dlogMsg << "Current clamp response / IRange " << HCVI_DcvUtil::convertToString(HCVI_DcvUtil::IRanges[iRange]) << std::endl;
                    expectedValue = -HCVI_DcvUtil::IRanges[iRange] * sign;
                    tolerance = fabs(expectedValue) * 0.1;
                    loLim = expectedValue - tolerance;
                    hiLim = expectedValue + tolerance;
                    if (HCVI_DcvUtil::isSim())
                        avgRes = expectedValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testID,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ avgRes,
                        /* expected */ expectedValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ dlogMsg.str().c_str());
                }
                VI.ForceV(testPins, 0.0);
                VI.Gate(testPins, VI_GATE_OFF_LOZ);
                VI.ForceI(loadPins, 0.0);
                VI.Gate(loadPins, VI_GATE_OFF_HIZ);
                VI.ForceV(pairPins, 0.0);
                VI.Gate(pairPins, VI_GATE_OFF_LOZ);
                VI.SetMeasureIRange(loadPins, HCVI_DcvUtil::r5mA);
                VI.SetClampsI(pairPins, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA);
            }
        }
        CalConnect::disconnectChanHsLsRelays(pairiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
        CalConnect::disconnectChanHfLfRelays(pairiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------