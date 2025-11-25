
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
// Module: VI100_DUTIOTest.cpp
//
// Purpose: Check the board's paths to the DUT per channel 
//          by doing a continuity test using FV/FI and ADCs with Fingerboard.
// History:
//          07/15/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_DUTIOTest.h"
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "DCVBase.h"
#include "cap/area/CapArea.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;

namespace {
    // Subtask testID
    int ALL_DUTIO_DISCONNECT = 0;
    int HIGH_FORCE_PATH      = 10000;
    int HIGH_SENSE_PATH      = 20000;
    int HIGH_GUARD_PATH      = 30000;

    int samplePoint = 2048;
}
// -----------------------------------------------------------------------

// All DUT I/O Path Disconnect Test
// Test Step:
// 1. Force V = 0, set measure current range +/- 500uA and current clamp +/- 500uA. //TODO "+/-"
// 2. Open all DUT I/O switches (HF_A, HF_B, HS_A, HS_B, and LS)
// 3. Force V=1V. Measure Current.
bool VI100_DUTIOTest::TestAllDutIoOpen(const utl_IPinML& iPins)
{
    bool   testPassed(true);
    double expVal(0.0);
    double loLim(0.0);
    double hiLim(0.0);
    std::stringstream dLogMsg;

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // 1. Force V = 0, set measure current range +/- 500uA and current clamp +/- 500uA.
    VI.ForceV(viAPins, 0.0);
    VI.SetClampsI(viAPins, 500e-9);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500uA);
    VI.SetClampsI(viAPins,500e-6, -500e-6);
    VI.SetMeasureSamples(viAPins, samplePoint);

    // 2. Open all DUT I/O switches (HF_A, HF_B, HS_A, HS_B, and LS)
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    dLogMsg << "All Open" << std::endl;
    DiagSupportLib::GetTaskLimits("All Open", expVal, loLim, hiLim, 0.0, 0.0, 0.0);

    // 3. Force V=1V. Measure Current.
    VI.ForceV(viAPins, 1.0);

    VI.Gate(viAPins, VI_GATE_ON);

    FloatM1D measCurrentVal(viAPins.GetNumPins(), 0.0);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, measCurrentVal, expVal);
    if (VI100_DcvUtil::isSim())
        measCurrentVal = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ ALL_DUTIO_DISCONNECT,
    /* utl_IPinML*/ viAiPins,
    /* FloatS1D  */ measCurrentVal[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );
    // Initialize
    //VI.Initialize(viAPins);
    //VI.ForceV(viAPins, 0.0); // TODO: Initialize API might not ready
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);

    return true;
}
// -----------------------------------------------------------------------

// High Force Path Test: High Force (HF) pins and Low Force (GND)
// Test Step:
// For CH1 to CH32 parallel tests:
// 1. Force V = 0V, Set all DUT I/O Switches to Open with local kelvin.
// 2. Set Force Voltage range to be +/-2.5V, set Measure current range +/-500uA and current clamp +/-500uA.
// 3. Close HF_A.
// 4. Force V = 1V. Measure Current.
// 5. Force V = 0V, Open HF_A and Close HF_B.
// 6. Force V = 1V. Measure Current.
bool VI100_DUTIOTest::TestHighForcePath(const utl_IPinML& iPins)
{
    bool   testPassed(true);
    int    testId(0);
    double expVal(0.0);
    double loLim(0.0);
    double hiLim(0.0);
    std::stringstream dLogMsg;

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // For CH1 to CH32 parallel tests:
    // 1. Force V = 0V, Set all DUT I/O Switches to Open with local kelvin.
    VI.ForceV(viAPins, 0.0);
    VI.SetClampsI(viAPins, 500e-9);    
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    // 2. Set Force Voltage range to be +/-2.5V, set Measure current range +/-500uA and current clamp +/-500uA
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500uA);
    VI.SetClampsI(viAPins, 500e-6);
    VI.SetMeasureSamples(viAPins, samplePoint);

    // 3. Close HF_A.
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF, VI100_DcvUtil::CONNECT);
    dLogMsg.str("");
    dLogMsg << "A_HF to GND" << std::endl;
    DiagSupportLib::GetTaskLimits("1_A_HF to GND", expVal, loLim, hiLim, 0.0, 0.0, 0.0);
    VI.Gate(viAPins, VI_GATE_ON); // For all channel

    // 4. Force V = 1V. Measure Current.
    VI.ForceV(viAPins, 1.0, VI100_DcvUtil::r2p5V);

    FloatM1D measCurrentVal(viAPins.GetNumPins(), 0.0);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, measCurrentVal, expVal);
    if (VI100_DcvUtil::isSim())
        measCurrentVal = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_FORCE_PATH + testId*1000,
    /* utl_IPinML*/ viAiPins,
    /* FloatS1D  */ measCurrentVal[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );
    ++testId;

    // 5. Force V = 0V, Open HF_A and Close HF_B.
    //VI.ForceV(viAPins, 0.0, VI100_DcvUtil::r2p5V);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::B_HF, VI100_DcvUtil::CONNECT);
    VI.SetClampsI(viAPins, 500e-6);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500uA);
    VI.Gate(viAPins, VI_GATE_ON);
    dLogMsg.str("");
    dLogMsg << "B_HF to GND" << std::endl;
    DiagSupportLib::GetTaskLimits("1_B_HF to GND", expVal, loLim, hiLim, 0.0, 0.0, 0.0);

    // 6. Force V = 1V. Measure Current.
    VI.ForceV(viAPins, 1.0, VI100_DcvUtil::r2p5V);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, measCurrentVal, expVal);
    if (VI100_DcvUtil::isSim())
        measCurrentVal = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_FORCE_PATH + testId*1000,
    /* utl_IPinML*/ viAiPins,
    /* FloatS1D  */ measCurrentVal[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );
    ++testId;

    // Initialize
    //VI.Initialize(viAPins);
    //VI.ForceV(viAPins, 0.0); // TODO: Initialize API might not ready
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    return true; 
}
// -----------------------------------------------------------------------

// High Sense Path Test: Cover the relays test for HS_A, HS_B and LS.
// Test Step:
// For CH1 to CH32 parallel tests:
// 1. Force V = 0V, Set all DUT I/O Switches to Open with local kelvin.
// 2. Set Force Voltage range to be +/-2.5V, set Measure current range +/-50uA and current clamp +/-50uA
// 3. Close HS_A, HS_B and LS.
// 4. Force V = 3V. Measure Current.
// 5. Force V = 0V, Close HS_A, HS_B, and Open LS.
// 6. Force V = 3V. Measure Current.
// 7. Force V = 0V, Close HS_A, LS, and Open HS_B.
// 8. Force V = 3V. Measure Current.
// 9. Force V = 0V, Close HS_B, LS, and Open HS_A.
// 10.Force V = 3V. Measure Current.
bool VI100_DUTIOTest::TestHighSensePath(const utl_IPinML& iPins)
{
    bool   testPassed(true);
    int    testId(0);
    double expVal(0.0);
    double loLim(0.0);
    double hiLim(0.0);
    std::stringstream dLogMsg;

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // For CH1 to CH32 parallel tests:
    // 1. Force V = 0V, Set all DUT I/O Switches to Open with local kelvin
    VI.ForceV(viAPins, 0.0);
    VI.SetClampsI(viAPins, 500e-9);    
    
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    // 2. Set Force Voltage range to be +/-2.5V, set Measure current range +/-50uA and current clamp +/-50uA (Set Force Voltage range by VI.ForceV)
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r50uA);
    VI.SetClampsI(viAPins, 50e-6);
    VI.SetMeasureSamples(viAPins, samplePoint);
    FloatM1D measCurrentVal(viAPins.GetNumPins(), 0.0);

    // 3. Close HS_A, HS_B and LS.
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HS | VI100_DcvUtil::B_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
    dLogMsg.str("");
    dLogMsg << "LS Connect" << std::endl;
    DiagSupportLib::GetTaskLimits("LS Connect", expVal, loLim, hiLim, 0.0, 0.0, 0.0);
    VI.Gate(viAPins, VI_GATE_ON);

    // 4. Force V = 3V. Measure Current.
    VI.ForceV(viAPins, 3.0, VI100_DcvUtil::r5V);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, measCurrentVal, expVal);
    if (VI100_DcvUtil::isSim())
        measCurrentVal = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_SENSE_PATH + testId*1000,
    /* utl_IPinML*/ viAiPins,
    /* FloatS1D  */ measCurrentVal[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );
    ++testId;

    // 5. Force V = 0V, Close HS_A, HS_B, and Open LS.(HS_A, HS_B is closed).
    VI.ForceV(viAPins, 0.0, VI100_DcvUtil::r2p5V);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
    VI.SetClampsI(viAPins, 50e-6);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r50uA);
    VI.Gate(viAPins, VI_GATE_ON);
    dLogMsg.str("");
    dLogMsg << "LS Disconnect" << std::endl;
    DiagSupportLib::GetTaskLimits("LS Disconnect", expVal, loLim, hiLim, 0.0, 0.0, 0.0);

    // 6. Force V = 3.0V. Measure Current.
    VI.ForceV(viAPins, 3.0, VI100_DcvUtil::r5V);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, measCurrentVal, expVal);
    if (VI100_DcvUtil::isSim())
        measCurrentVal = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_SENSE_PATH + testId*1000,
    /* utl_IPinML*/ viAiPins,
    /* FloatS1D  */ measCurrentVal[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );
    ++testId;

    // 7. Force V = 0V, Close HS_A,LS, and Open HS_B (HS_A is closed).
    //VI.ForceV(viAPins, 0.0, VI100_DcvUtil::r2p5V);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::B_HS, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
    VI.SetClampsI(viAPins, 50e-6);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r50uA);
    VI.Gate(viAPins, VI_GATE_ON);
    dLogMsg.str("");
    dLogMsg << "HS_A, LS" << std::endl;
    DiagSupportLib::GetTaskLimits("HS_A, LS", expVal, loLim, hiLim, 0.0, 0.0, 0.0);

    // 8. Force V = 3.0V. Measure Current.
    VI.ForceV(viAPins, 3.0, VI100_DcvUtil::r5V);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, measCurrentVal, expVal);
    if (VI100_DcvUtil::isSim())
        measCurrentVal = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_SENSE_PATH + testId*1000,
    /* utl_IPinML*/ viAiPins,
    /* FloatS1D  */ measCurrentVal[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );
    ++testId;

    // 9. Force V = 0V, Close HS_B, LS, and Open HS_A.(LS is closeed)
    //VI.ForceV(viAPins, 0.0, VI100_DcvUtil::r2p5V);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HS, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::B_HS, VI100_DcvUtil::CONNECT);
    VI.SetClampsI(viAPins, 50e-6);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r50uA);
    VI.Gate(viAPins, VI_GATE_ON);
    dLogMsg.str("");
    dLogMsg << "HS_B, LS" << std::endl;
    DiagSupportLib::GetTaskLimits("HS_B, LS", expVal, loLim, hiLim, 0.0, 0.0, 0.0);

    // 10. Force V = 3.0V. Measure Current.
    VI.ForceV(viAPins, 3.0, VI100_DcvUtil::r5V);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, measCurrentVal, expVal);
    if (VI100_DcvUtil::isSim())
        measCurrentVal = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_SENSE_PATH + testId*1000,
    /* utl_IPinML*/ viAiPins,
    /* FloatS1D  */ measCurrentVal[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );

    // Initialize
    //VI.Initialize(viAPins);
    //VI.ForceV(viAPins, 0.0); // TODO: Initialize API might not ready
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    return true;
}
// -----------------------------------------------------------------------

// The HG Path Test Cover the Pogo test pin for P1 and P2
// Test Step:
// For channel pairs CH1&CH2 to CH31& CH32 parallel tests:
// 1. Force V = 0V, Set all DUT I/O Switches to Open with local kelvin.
// 2. Set Force Voltage range to be +/-2.5V, set Measure current range +/-500uA and current clamp +/-500uA
// 3. In channel pair CH_1 and CH_2 Close HF_A and Open HF_B - test HG P1 pogo
// 4. Force V = 1V on CH_1 and Force V= -1V on CH_2. 
// 5. Measure Current on CH_2 for CH_1 result and Measure Current on CH_1 for CH_2 result.
// 6. Force V = 0V, In channel pair CH_1 and CH_2 Close HF_B and Open HF_A - test HG P2 pogo
// 7. Force V = 1V on CH_1 and Force V= -1V on CH_2. 
// 8. Measure Current on CH_2 for CH_1 result and Measure Current on CH_1 for CH_2 result.
bool VI100_DUTIOTest::TestHighGuardPath(const utl_IPinML& iPins)
{
    bool   testPassed(true);
    int    testId(0);
    double expVal(0.0);
    double loLim(0.0);
    double hiLim(0.0);
    std::stringstream dLogMsg;

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // Due to the connection between CH pair,
    // the HG path in CH_1 tested by measure the current on CH_2, 
    // the HG path in CH_2 tested by measure the current on CH_1

    // 1. Force V = 0V, Set all DUT I/O Switches to Open local kelvin.
    VI.ForceV(viAPins, 0.0);
    VI.SetClampsI(viAPins, 500e-9);        
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    // CH1(odd channel), CH2(even channel)
    PinML      pinsCh1;
    utl_IPinML iPinsCh1;
    PinML      pinsCh2;
    utl_IPinML iPinsCh2;
    VI100_DcvUtil::GetOddAPins(viAiPins, pinsCh1, iPinsCh1);
    VI100_DcvUtil::GetEvenAPins(viAiPins, pinsCh2, iPinsCh2);

    // 2. Set Force Voltage range to be +/-2.5V, set Measure current range +/-500uA and current clamp +/-500uA (Set Force Voltage range by VI.ForceV)
    VI.SetMeasureIRange(pinsCh1, VI100_DcvUtil::r500uA);  // CH1 for source current
    VI.SetMeasureIRange(pinsCh2, -VI100_DcvUtil::r500uA); // CH2 for sink current
    VI.SetClampsI(viAPins, VI100_DcvUtil::r500uA, -VI100_DcvUtil::r500uA);

    VI.Gate(viAPins, VI_GATE_ON); // Gate On for all channel

    // 3. In channel pair CH_1 and CH_2 Close HF_A and Open HF_B - test HG P1 pogo
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF, VI100_DcvUtil::CONNECT);

    // 4. Force V = 1V on CH_1 and Force V= -1V on CH_2.
    VI.ForceV(pinsCh1,  1.0, VI100_DcvUtil::r2p5V);
    VI.ForceV(pinsCh2, -1.0, VI100_DcvUtil::r2p5V);

    // 5. Measure Current on CH_2 for CH_1 result and Measure Current on CH_1 for CH_2 result.
    // First, data log Ch2
    VI.SetMeasureSamples(viAPins, samplePoint);
    dLogMsg.str("");
    dLogMsg << "A_HG: 1_A_HF" << std::endl;
    DiagSupportLib::GetTaskLimits("A_HG: 1_A_HF", expVal, loLim, hiLim, 0.0, 0.0, 0.0);

    FloatM1D measCh2Current(pinsCh2.GetNumPins(), 0.0);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(pinsCh2, measCh2Current, expVal);
    if (VI100_DcvUtil::isSim())
        measCh2Current = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_GUARD_PATH + testId*1000,
    /* utl_IPinML*/ iPinsCh1,
    /* FloatS1D  */ measCh2Current[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );
    ++testId;
    
    // Second, data log Ch1
    dLogMsg.str("");
    dLogMsg << "A_HG: 2_A_HF" << std::endl;
    DiagSupportLib::GetTaskLimits("A_HG: 2_A_HF", expVal, loLim, hiLim, 0.0, 0.0, 0.0);

    FloatM1D measCh1Current(pinsCh1.GetNumPins(), 0.0);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(pinsCh1, measCh1Current, expVal);
    if (VI100_DcvUtil::isSim())
        measCh1Current = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_GUARD_PATH + testId*1000,
    /* utl_IPinML*/ iPinsCh2,
    /* FloatS1D  */ measCh1Current[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );
    ++testId;

    // 6. Force V = 0V, In channel pair CH_1 and CH_2 Close HF_B and Open HF_A - test HG pogo
    //VI.ForceV(viAPins,  0.0, VI100_DcvUtil::r2p5V);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::B_HF, VI100_DcvUtil::CONNECT);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r500uA, -VI100_DcvUtil::r500uA);
    VI.SetMeasureIRange(pinsCh1, VI100_DcvUtil::r500uA);  // CH1 for source current
    VI.SetMeasureIRange(pinsCh2, -VI100_DcvUtil::r500uA); // CH2 for sink current
    VI.Gate(viAPins, VI_GATE_ON);

    // 7. Force V = 1V on CH_1 and Force V= -1V on CH_2.
    VI.ForceV(pinsCh1,  1.0, VI100_DcvUtil::r2p5V);
    VI.ForceV(pinsCh2, -1.0, VI100_DcvUtil::r2p5V);

    // 8. Measure Current on CH_2 for CH_1 result and Measure Current on CH_1 for CH_2 result.
    // First, data log Ch2
    VI.SetMeasureSamples(viAPins, samplePoint);
    dLogMsg.str("");
    dLogMsg << "B_HG: 1_B_HF" << std::endl;
    DiagSupportLib::GetTaskLimits("B_HG: 1_B_HF", expVal, loLim, hiLim, 0.0, 0.0, 0.0);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(pinsCh2, measCh2Current, expVal);
    if (VI100_DcvUtil::isSim())
        measCh2Current = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_GUARD_PATH + testId*1000,
    /* utl_IPinML*/ iPinsCh1,
    /* FloatS1D  */ measCh2Current[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );
    ++testId;
    
    // Second, data log Ch1
    dLogMsg.str("");
    dLogMsg << "B_HG: 2_B_HF" << std::endl;
    DiagSupportLib::GetTaskLimits("B_HG: 2_B_HF", expVal, loLim, hiLim, 0.0, 0.0, 0.0);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
    VI.MeasureIAverage(pinsCh1, measCh1Current, expVal);
    if (VI100_DcvUtil::isSim())
        measCh1Current = expVal;

    testPassed &= VI100_DcvUtil::DLog(
    /* testID    */ HIGH_GUARD_PATH + testId*1000,
    /* utl_IPinML*/ iPinsCh2,
    /* FloatS1D  */ measCh1Current[SITE_1],
    /* expected  */ expVal,
    /* loLim     */ loLim,
    /* hiLim     */ hiLim,
    /* scaling   */ DCV::DLOG_SCALE_AUTO,
    /* units     */ DCV::DLOG_UNIT_AMP,
    /* comment   */ dLogMsg.str().c_str(),
    /* numDigits */ DCV::DlogDefaultPrecision,
    /*           */ DCV::STDF_RATIO_LINEAR
    );

    // Initialize
    //VI.Initialize(viAPins);
    //VI.ForceV(viAPins, 0.0); // TODO: Initialize API might not ready
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    return true;
}
// -----------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_DUTIOTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(VI100_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    DiagSupportLib::GetCharParameter("Samples", samplePoint);

    // Remove any loadboard overrides that may have been set
    char buff[256] = "Default";
    Cosmos::CapArea::Pointer adapterBoard = Cosmos::CapArea::rootArea("AdapterBoard");
    adapterBoard->setS("DutSiteEnable", buff);

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // Check slot's finger board is installed
    PinML          msrPins; // Pins with finger board installed
    PinGroupFilter filtGrpBy1(viAiPins, 1);
    SlotIPinMLMap  slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); ++slotItr) {

        const utl_IPinML iPinsPerSlot = ((*slotItr).second); // This contains all the pins for this slot

        bool fbInstalled = VI100_DcvUtil::CheckFingerBoard(iPinsPerSlot);

        // Only run the test for slots with the correct fingerboard
        if (fbInstalled == true) {
            for(utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr)
                msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
        }
    }
    
    if (msrPins.GetNumPins() != 0) {
      const utl_IPinML msrIPins = UTL_GetInternalPinML(msrPins);
      VI.EnableAutomaticRails(msrPins);

      // Subtask
      DCV::GenericDlog::DLogSubtitle("Test All DUT IO Disconnect");
      VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
      TestAllDutIoOpen(msrIPins);

      DCV::GenericDlog::DLogSubtitle("Test High Force Path");
      TestHighForcePath(msrIPins);

      VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
      DCV::GenericDlog::DLogSubtitle("Test High Sense Path");
      TestHighSensePath(msrIPins);

      DCV::GenericDlog::DLogSubtitle("Test High Guard Path");
      TestHighGuardPath(msrIPins);
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

// -----------------------------------------------------------------------
