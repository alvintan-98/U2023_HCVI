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
// Module: HCVI_FvMvFloat.cpp
//
// Purpose: Check instrument floating capability.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_FvMvFloat.h"
#include "../common/HCVI_DiagUtil.h"
#include "genericDlog.h"                   // for GenericDlog::
#include "HCVI_CheckTestIdRegistry.h"
#include "UDSDiagSupport.h"                // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/idriver/calConnect.h"

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace DCVAPI;    // for PinGroupFilter

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_FvMvFloat::Execute(const utl_IPinML& iPins)
{
    bool testPassed(true);
    int verbose(0);
    
    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    UTL::PinML oddPinML;
    UTL::PinML evenPinML;
    utl_IPinML oddIPinML;
    utl_IPinML evenIPinML;
    
    VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);
    VI.SetMeasureSamples(viAPins, 2048);
    CalConnect::connectBoardGndCalRelay(viAiPins);
    
    double iMax = HCVI_DcvUtil::r5mA;
    double vMax = HCVI_DcvUtil::r60V;
    double mvTolerance = 0.05; // 5%
    double miTolerance = 0.10; // 10%
    double miToleranceGndCommClosed = 0.17; // 17%
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MiToleranceGndCommClosed", dummyVar, dummyVar, miToleranceGndCommClosed, 0.0, 0.0, 0.0);

    HCVI_DcvUtil::getMatchedPairPins(viAiPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
    
    if(verbose == 2) {
        std::cout << "All Odd Pins: " << oddPinML << std::endl;
        std::cout << "All Even Pins: " << evenPinML << std::endl;
    }
    for (int pin = 0; pin < NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
        UTL::PinML oneOddPinPerSlot;
        UTL::PinML oneEvenPinPerSlot;
        utl_IPinML oneOddiPinPerSlot;
        utl_IPinML oneEveniPinPerSlot;
        
        HCVI_DcvUtil::getOnePinPerSlot(oddIPinML, oneOddPinPerSlot, oneOddiPinPerSlot, pin);
        HCVI_DcvUtil::getOnePinPerSlot(evenIPinML, oneEvenPinPerSlot, oneEveniPinPerSlot, pin+1);
        if (oneOddPinPerSlot.GetNumPins() == 0 || oneEvenPinPerSlot.GetNumPins() == 0)
            continue;
        if(verbose == 2) {
            std::cout << "1 Odd Pin Per Slot: " << oneOddPinPerSlot << std::endl;
            std::cout << "1 Even Pin Per Slot: " << oneEvenPinPerSlot << std::endl;
        }
        for (int swapIdx(0); swapIdx < 2; ++swapIdx) { // Swap the test and load channels
            UTL::PinML testPins; // FV Chan
            UTL::PinML loadPins; // FI Chan
            if (swapIdx == 0) {
                testPins = oneOddPinPerSlot;
                loadPins = oneEvenPinPerSlot;
            } else {
                testPins = oneEvenPinPerSlot;
                loadPins = oneOddPinPerSlot;
            }
            if(verbose == 2) {
                std::cout << "Test Pin: " << testPins << std::endl;
                std::cout << "Load Pin: " << loadPins << std::endl;
            }
            utl_IPinML testiPins = UTL_GetInternalPinML(testPins);
            utl_IPinML loadiPins = UTL_GetInternalPinML(loadPins);
            // Set IClamps and IRange to 5uA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(testPins + loadPins, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
            VI.SetMeasureIRange(testPins + loadPins, HCVI_DcvUtil::r5uA);

            CalConnect::connectChanHfLfRelays(testiPins, CalConnect::HF_CAL);
            CalConnect::connectChanHfLfRelays(loadiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
            CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays
            CalConnect::disconnectChanHsLsRelays(loadiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays
            CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
            CalConnect::disconnectChanHsLsRelays(loadiPins, CalConnect::GND_COMM);

            VI.SetMeasureIRange(testPins + loadPins, iMax);
            VI.SetClampsI(testPins + loadPins, iMax, -iMax);

#ifdef USE_FPVI_POWERBOX
            HCVI_DcvUtil::setRailsV(testPins, vMax, 0);
            HCVI_DcvUtil::setRailsV(loadPins, 0, -vMax);

#else
            VI.SetRailsV(testPins, vMax, 0.0);
            VI.SetRailsV(loadPins, 0.0, -vMax);
#endif

            VI.ForceV(testPins, vMax);
            VI.ForceV(loadPins, -vMax);
            VI.SetMeasureVRange(testPins + loadPins, vMax);
            VI.Gate(testPins + loadPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay

            FloatM1D testPinMv(testPins.GetNumPins());
            FloatM1D loadPinMv(loadPins.GetNumPins());
            FloatM1D testPinMi(testPins.GetNumPins());
            FloatM1D loadPinMi(loadPins.GetNumPins());
            FloatM1D totalMv(testPins.GetNumPins());
            FloatM testPinSimMv = vMax;
            FloatM loadPinSimMv = -vMax;
            FloatM testPinSimMi = 0.0;
            FloatM loadPinSimMi = 0.0;

            VI.MeasureVAverage(testPins, testPinMv, testPinSimMv);
            VI.MeasureVAverage(loadPins, loadPinMv, loadPinSimMv);
            VI.MeasureIAverage(testPins, testPinMi, testPinSimMi);
            VI.MeasureIAverage(loadPins, loadPinMi, loadPinSimMi);

            int testID = 1000;
            double expectedValue = vMax;
            double loLim = expectedValue * (1.0 - mvTolerance);
            double hiLim = expectedValue * (1.0 + mvTolerance);
            std::stringstream dlogMsg;
            dlogMsg << "Test Chan Force " << vMax << "V Measure Voltage";
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ testPinMv[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            testID = 2000;
            expectedValue = 0.0;
            loLim = -iMax * miTolerance;
            hiLim = iMax * miTolerance;
            dlogMsg.str("");
            dlogMsg << "Test Chan Force " << vMax << "V Measure Current";
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ testPinMi[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            testID = 3000;
            expectedValue = -vMax;
            loLim = expectedValue * (1.0 + mvTolerance);
            hiLim = expectedValue * (1.0 - mvTolerance);
            dlogMsg.str("");
            dlogMsg << "Load Chan Force " << -vMax << "V Measure Voltage";
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ loadiPins,
                /* FloatS1D  */ loadPinMv[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            testID = 4000;
            expectedValue = 0.0;
            loLim = -iMax * miTolerance;
            hiLim = iMax * miTolerance;
            dlogMsg.str("");
            dlogMsg << "Load Chan Force " << -vMax << "V Measure Current";
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ loadiPins,
                /* FloatS1D  */ loadPinMi[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            testID = 5000;
            expectedValue = vMax * -2;
            loLim = expectedValue * (1.0 + mvTolerance);
            hiLim = expectedValue * (1.0 - mvTolerance);
            dlogMsg.str("");
            dlogMsg << "Total Force V with LF to GND (Load MV - Test MV)";
            totalMv = loadPinMv - testPinMv;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ totalMv[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            // Close the GND_COMM relay on the test channel (Gate off to avoid hot switch)
            VI.Gate(testPins + loadPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
            CalConnect::connectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
            VI.Gate(testPins + loadPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay

            testPinSimMi = (vMax * 2) / 100e3; // 100k resistor to GND
            loadPinSimMi = -(vMax * 2) / 100e3; // 100k resistor to GND

            VI.MeasureVAverage(testPins, testPinMv, testPinSimMv);
            VI.MeasureVAverage(loadPins, loadPinMv, loadPinSimMv);
            VI.MeasureIAverage(testPins, testPinMi, testPinSimMi);
            VI.MeasureIAverage(loadPins, loadPinMi, loadPinSimMi);

            testID = 10000;
            expectedValue = vMax;
            loLim = expectedValue * (1.0 - mvTolerance);
            hiLim = expectedValue * (1.0 + mvTolerance);
            dlogMsg.str("");
            dlogMsg << "GND_COMM Closed: Test Chan Force " << vMax << "V Measure Voltage";
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ testPinMv[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            testID = 20000;
            expectedValue = testPinSimMi[SITE_1];
            loLim = expectedValue * (1.0 - miToleranceGndCommClosed);
            hiLim = expectedValue * (1.0 + miToleranceGndCommClosed);
            dlogMsg.str("");
            dlogMsg << "GND_COMM Closed: Test Chan Force " << vMax << "V Measure Current";
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ testPinMi[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            testID = 30000;
            expectedValue = -vMax;
            loLim = expectedValue * (1.0 + mvTolerance);
            hiLim = expectedValue * (1.0 - mvTolerance);
            dlogMsg.str("");
            dlogMsg << "GND_COMM Closed: Load Chan Force " << -vMax << "V Measure Voltage";
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ loadiPins,
                /* FloatS1D  */ loadPinMv[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            testID = 40000;
            expectedValue = loadPinSimMi[SITE_1];
            loLim = expectedValue * (1.0 + miToleranceGndCommClosed);
            hiLim = expectedValue * (1.0 - miToleranceGndCommClosed);
            dlogMsg.str("");
            dlogMsg << "GND_COMM Closed: Load Chan Force " << -vMax << "V Measure Current";
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ loadiPins,
                /* FloatS1D  */ loadPinMi[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            testID = 50000;
            expectedValue = vMax * -2;
            loLim = expectedValue * (1.0 + mvTolerance);
            hiLim = expectedValue * (1.0 - mvTolerance);
            dlogMsg.str("");
            dlogMsg << "GND_COMM Closed: Total Force V with LF to GND (Load MV - Test MV)";
            totalMv = loadPinMv - testPinMv;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ totalMv[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
            
            // Gate off and disconnect all pins
            VI.Gate(testPins + loadPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);
            CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS); // connect Local Kelvin relays
            CalConnect::connectChanHsLsRelays(loadiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS); // connect Local Kelvin relays
            CalConnect::disconnectChanHfLfRelays(testiPins, CalConnect::HF_CAL);
            CalConnect::disconnectChanHfLfRelays(loadiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
            CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
        } // swap loop
    }

    VI.Initialize(viAPins);    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

// ---------------------------------------------------------------------------
