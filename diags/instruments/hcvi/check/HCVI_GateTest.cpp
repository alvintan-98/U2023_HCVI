/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                        *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_GateTest.cpp
//
// Purpose: Check functionality of the per channel Gate control 
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_GateTest.h"                 //class definition
#include "../common/HCVI_DiagUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "genericDlog.h"                   // for GenericDlog::
#include "HCVI_CheckTestIdRegistry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h"                // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/idriver/calConnect.h"
#include <iomanip>

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI;    // for PinGroupFilter
using namespace DCV;       // for DLOG
using namespace LTXC::PHX_HCVI;
using namespace std;

 
void HCVI_GateTest::TaskSetup(const utl_IPinML& iPins)
{
    loopbackStructs = {
        // vForceChA  vRangeChA  iClampChA  iForceChB  iRangeChB  vRangeChB  vClampChB       gateChA      gateChAStr        gateChB     gateChBStr  measChA  measChB
        // ---------  ---------  ---------  ---------  ---------  ---------  ---------  ----------------  ----------  ----------------  ----------  -------  -------
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,       VI_GATE_ON,   "GateOn",       VI_GATE_ON,   "GateOn",     2.0,    4e-3, },
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,       VI_GATE_ON,   "GateOn",  VI_GATE_OFF_HIZ,  "Off_HiZ",     2.0,     0.0, },
        {       2.0,       2.5,    2.5e-3,      4e-3,      5e-3,       5.0,       5.0,       VI_GATE_ON,   "GateOn",  VI_GATE_OFF_LOZ,  "Off_LoZ",     0.0, -2.5e-3, },
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,  VI_GATE_OFF_LOZ,  "Off_LoZ",       VI_GATE_ON,   "GateOn",     0.0,    4e-3, },
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,  VI_GATE_OFF_LOZ,  "Off_LoZ",  VI_GATE_OFF_HIZ,  "Off_HiZ",     0.0,     0.0, },
        {       2.0,      10.0,      5e-3,      4e-3,      5e-3,       5.0,       5.0,  VI_GATE_OFF_HIZ,  "Off_HiZ",       VI_GATE_ON,   "GateOn",     5.8,     0.0, },
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,  VI_GATE_OFF_HIZ,  "Off_HiZ",  VI_GATE_OFF_LOZ,  "Off_LoZ",     0.0,     0.0, }
    };
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);
}
DiagStatus HCVI_GateTest::Execute(const utl_IPinML& iPins)
{
    bool totalTestPassed(true);
    
    bool gateTestForceV(true);
    bool gateTestForceI(true);
    bool loopbackTest(true);
    DiagSupportLib::GetCharParameter("GateTestForceV", gateTestForceV);
    DiagSupportLib::GetCharParameter("GateTestForceI", gateTestForceI);
    DiagSupportLib::GetCharParameter("LoopbackTest", loopbackTest);

    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Subtask
    if (gateTestForceV == true) {
        DCV::GenericDlog::DLogSubtitle("Gate Test On/Off ForceV");
        totalTestPassed &= GateTestOnOffForceV(iPins);
    }
    
    if (gateTestForceI == true) {
        DCV::GenericDlog::DLogSubtitle("Gate Test On/Off ForceI");
        totalTestPassed &= GateTestOnOffForceI(iPins);
    }
    
    if (loopbackTest == true) {
        DCV::GenericDlog::DLogSubtitle("Loopback Test");
        totalTestPassed &= LoopbackTest(iPins);
    }
    
    return totalTestPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
    
bool HCVI_GateTest::GateTestOnOffForceV(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    double vForce(2.0);
    double expectedValue(0.0);
    FloatM1D resultM1D(viAPins.GetNumPins());
    FloatM simM = (float) expectedValue;
    
    VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#else
    VI.SetRailsV(viAPins, HCVI_DcvUtil::r10V, -HCVI_DcvUtil::r10V);
#endif
    VI.SetClampsI(viAPins, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA);
    VI.SetMeasureIRange(viAPins, HCVI_DcvUtil::r5mA);
    VI.SetMeasureVRange(viAPins, HCVI_DcvUtil::r2p5V);
    VI.ForceV(viAPins, vForce, HCVI_DcvUtil::r2p5V);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
    VI.MeasureVAverage(viAPins, resultM1D, simM);

    double loLim(0);
    double hiLim(0);
    loLim = expectedValue - (HCVI_DcvUtil::r2p5V * mvTolerance);
    hiLim = expectedValue + (HCVI_DcvUtil::r2p5V * mvTolerance);
    
    bool testPassed(true);
    int testID = 10000;
    std::stringstream gateDlogMsg;
    gateDlogMsg << "Gate Off FV = " << vForce << "V ADC MV";
    if(HCVI_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testPassed &= HCVI_DcvUtil::DLog(
        /* testID    */ testID,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ resultM1D[SITE_1],
        /* expected  */ expectedValue,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ gateDlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    
    VI.Gate(viAPins, VI_GATE_ON);
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
    VI.MeasureVAverage(viAPins, resultM1D, simM);
    
    expectedValue = vForce;
    simM = (float) expectedValue;
    loLim = expectedValue - (HCVI_DcvUtil::r2p5V * mvTolerance);
    hiLim = expectedValue + (HCVI_DcvUtil::r2p5V * mvTolerance);
    gateDlogMsg.str("");
    gateDlogMsg << "Gate On FV = " << vForce << "V ADC MV";
    
    if(HCVI_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testID = 10100;
    testPassed &= HCVI_DcvUtil::DLog(
        /* testID    */ testID,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ resultM1D[SITE_1],
        /* expected  */ expectedValue,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ gateDlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
    VI.MeasureVAverage(viAPins, resultM1D, simM);
    
    expectedValue = 0.0;
    simM = (float) expectedValue;
    loLim = expectedValue - (HCVI_DcvUtil::r2p5V * mvTolerance);
    hiLim = expectedValue + (HCVI_DcvUtil::r2p5V * mvTolerance);
    gateDlogMsg.str("");
    gateDlogMsg << "Gate Off FV = " << vForce << "V ADC MV";
    
    if(HCVI_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testID = 10200;    
    testPassed &= HCVI_DcvUtil::DLog(
        /* testID    */ testID,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ resultM1D[SITE_1],
        /* expected  */ expectedValue,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ gateDlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    VI.ForceV(viAPins, 0.0);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Initialize(viAPins);
    return testPassed;
}

bool HCVI_GateTest::GateTestOnOffForceI(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    double iForce(40e-6);
    double expectedValue(0.0);
    FloatM1D resultM1D(viAPins.GetNumPins());
    FloatM simM = (float) expectedValue;

    VI.Initialize(viAPins);
    CalConnect::connectChanHsLsRelays(viAiPins, CalConnect::LOCAL_LS | CalConnect::LOCAL_HS | CalConnect::HS_LS);

    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#else
    VI.SetRailsV(viAPins, HCVI_DcvUtil::r10V, -HCVI_DcvUtil::r10V);
#endif
    VI.SetClampsV(viAPins, HCVI_DcvUtil::r10V, -HCVI_DcvUtil::r10V);
    VI.SetClampsI(viAPins, HCVI_DcvUtil::r50uA, -HCVI_DcvUtil::r50uA);
    VI.SetMeasureIRange(viAPins, HCVI_DcvUtil::r50uA);
    VI.ForceI(viAPins, iForce, HCVI_DcvUtil::r50uA);
    VI.Gate(viAPins, VI_GATE_OFF_HIZ);
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
    VI.MeasureIAverage(viAPins, resultM1D, simM);

    double loLim(0);
    double hiLim(0);
    loLim = expectedValue - (HCVI_DcvUtil::r50uA * miTolerance);
    hiLim = expectedValue + (HCVI_DcvUtil::r50uA * miTolerance);
    
    bool testPassed(true);
    int testID = 20000;
    std::stringstream gateDlogMsg;
    gateDlogMsg << "Gate Off FI = " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " ADC MI";
    if(HCVI_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testPassed &= HCVI_DcvUtil::DLog(
        /* testID    */ testID,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ resultM1D[SITE_1],
        /* expected  */ expectedValue,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ gateDlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    
    VI.Gate(viAPins, VI_GATE_ON);
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
    VI.MeasureIAverage(viAPins, resultM1D, simM);
    
    expectedValue = iForce;
    simM = (float) expectedValue;
    loLim = expectedValue - (HCVI_DcvUtil::r50uA * miTolerance);
    hiLim = expectedValue + (HCVI_DcvUtil::r50uA * miTolerance);
    gateDlogMsg.str("");
    gateDlogMsg << "Gate On FI = " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " ADC MI";
    
    if(HCVI_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testID = 20100;
    testPassed &= HCVI_DcvUtil::DLog(
        /* testID    */ testID,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ resultM1D[SITE_1],
        /* expected  */ expectedValue,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ gateDlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
        
    VI.Gate(viAPins, VI_GATE_OFF_HIZ);
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3ms delay
    VI.MeasureIAverage(viAPins, resultM1D, simM);
    
    expectedValue = 0.0;
    simM = (float) expectedValue;
    loLim = expectedValue - (HCVI_DcvUtil::r50uA * miTolerance);
    hiLim = expectedValue + (HCVI_DcvUtil::r50uA * miTolerance);
    gateDlogMsg.str("");
    gateDlogMsg << "Gate Off FI = " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " ADC MI";
    
    if(HCVI_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testID = 20200;
    testPassed &= HCVI_DcvUtil::DLog(
        /* testID    */ testID,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ resultM1D[SITE_1],
        /* expected  */ expectedValue,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ gateDlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    VI.ForceI(viAPins, 0.0);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Initialize(viAPins);
    CalConnect::disconnectChanHsLsRelays(viAiPins, CalConnect::HS_LS); // Leave the local kelvin relays connected
    return testPassed;
}

bool HCVI_GateTest::LoopbackTest(const utl_IPinML& iPins)
{
    bool testPassed(true);
    int verbose(0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    UTL::PinML oddPinML;
    UTL::PinML evenPinML;
    utl_IPinML oddIPinML;
    utl_IPinML evenIPinML;
    
    VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);
    VI.SetMeasureSamples(viAPins, 2048);
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#endif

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
        // Test with ChA=Odd, ChB=Even (swapIndex = 0)
        performLoopbackTest(oneOddiPinPerSlot, oneEveniPinPerSlot, 0);

        // Test with ChA=Even, ChB=Odd (swapIndex = 1)
        performLoopbackTest(oneEveniPinPerSlot, oneOddiPinPerSlot, 1);
    }

    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    
    return testPassed;
}

void HCVI_GateTest::performLoopbackTest(const utl_IPinML& ipinsChA, const utl_IPinML& ipinsChB, int swapIndex) {
    // Convert utl_IPinML to PinML
    UTL::PinML pinsChA = UTL_GetPinMLFromPgid(ipinsChA.GetPgid());
    UTL::PinML pinsChB = UTL_GetPinMLFromPgid(ipinsChB.GetPgid());
    
    UTL::PinML pinsPair;
    utl_IPinML ipinsPair;
    
    pinsPair += pinsChA;
    pinsPair += pinsChB;
    ipinsPair = UTL_GetInternalPinML(pinsPair);
                
    if (swapIndex == 0) { // ChA=Odd Ch , ChB=Even Ch
        VI.Gate(pinsChA, VI_GATE_OFF_LOZ);
        VI.Gate(pinsChB, VI_GATE_OFF_HIZ);
    }
    else {
        VI.SetClampsV(pinsChA, 1.25, -1.25);
        VI.Gate(pinsChA, VI_GATE_OFF_HIZ);
        VI.Gate(pinsChB, VI_GATE_OFF_LOZ);
    }

    // Set IClamps and IRange to 5uA to avoid triggering hot-switches on the connect to calbus
    VI.SetClampsI(pinsPair, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
    VI.SetMeasureIRange(pinsPair, HCVI_DcvUtil::r5uA);
    HCVI_DcvUtil::connectInternalLoopback(ipinsChA, ipinsChB);

    VI.SetMeasureIRange(pinsPair, HCVI_DcvUtil::r5mA);
    VI.SetClampsI(pinsPair, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA);
    
    int tpIdx(0);
    for(auto tp : loopbackStructs) {
        VI.SetClampsI(pinsChA, tp.iClampChA, -tp.iClampChA);
        if (tpIdx == 2) {
            // This is not a legal configuration. Both channels would be
            // in FV mode and fight each other, causing the clamps to engage
            tpIdx++;
            continue;
        }
        // Need to set the Vclmaps out of the way for the GateOff HiZ
        // channel. Since prior to Gate Off, the channel is in FV
        // mode, the SetClampsV() will only update the cache.
        // Therefore need to first go into FI mode before updating VClamps
        if (tpIdx == 5) {
            VI.SetMeasureVRange(pinsChA, 25); // needs to be min 25V range because of Rails are set to 25V
            // Need to specify IRange to 5mA, or else will default to
            // 5uA range, causing a clamp timeout
            VI.ForceI(pinsChA, 0, tp.iClampChA);
            VI.SetClampsV(pinsChA, 8.0, -8.0);
        }
        if (tpIdx == 6)
            VI.SetClampsV(pinsChA, 2.5, -2.5);

        VI.ForceV(pinsChA, tp.vForceChA, 2.5);
        VI.SetMeasureVRange(pinsChA, tp.vRangeChA);
        
        VI.SetMeasureVRange(pinsChB, tp.vRangeChB);
        VI.SetClampsV(pinsChB, tp.vClampChB, -tp.vClampChB);
        VI.SetMeasureIRange(pinsChB, tp.iRangeChB);
        VI.ForceI(pinsChB, tp.iForceChB, tp.iRangeChB);
        
        VI.Gate(pinsChA, tp.gateChA);
        VI.Gate(pinsChB, tp.gateChB);

        Cosmos::MicroSecDelay::wait(3000);//3ms delay                
        
        FloatM1D measV(ipinsChA.GetNumPins(), 0.0);
        FloatM1D measI(ipinsChB.GetNumPins(), 0.0);
        VI.MeasureVAverage(pinsChA, measV, tp.vForceChA);
        VI.MeasureIAverage(pinsChB, measI, tp.iForceChB);
    
        int testID = 30000 + tpIdx * 200;
        double expectedValue(0);
        double loLim(0);
        double hiLim(0);
        expectedValue = tp.measChA;
        loLim = expectedValue - (tp.vRangeChA * mvTolerance);
        hiLim = expectedValue + (tp.vRangeChA * mvTolerance);
        if (tpIdx == 5) {
            loLim = expectedValue - 1.0;
            hiLim = expectedValue + 1.0;
        }
        
        std::stringstream gateDlogMsg;
        gateDlogMsg << " ChA FV = " << tp.vForceChA << "V / " << "ChB FI = " << Cosmos::AmperageValue(tp.iForceChB)  
                    << " / ChA : " << tp.gateChAStr << " / ChB : " << tp.gateChBStr << " / TP : " << tpIdx << " / ChA MV";
                                                                                                                                                                     
        if (HCVI_DcvUtil::isSim()) 
            measV[SITE_1] = expectedValue;
         HCVI_DcvUtil::DLog(
            /* testID    */ testID,
            /* utl_IPinML*/ ipinsChA,
            /* FloatS1D  */ measV[SITE_1],
            /* expected  */ expectedValue,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ gateDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );
            
        expectedValue = tp.measChB;
        loLim = expectedValue - (tp.iRangeChB * miTolerance);
        hiLim = expectedValue + (tp.iRangeChB * miTolerance);
        gateDlogMsg.str("");
        gateDlogMsg << " ChA FV = " << tp.vForceChA << "V / " << "ChB FI = " << Cosmos::AmperageValue(tp.iForceChB)
                    << " / ChA : " << tp.gateChAStr << " / ChB : " << tp.gateChBStr << " / TP : " << tpIdx << " / ChB MI";
        if (HCVI_DcvUtil::isSim())
            measI[SITE_1] = expectedValue;
        testID += 100;
        HCVI_DcvUtil::DLog(
            /* testID    */ testID,
            /* utl_IPinML*/ ipinsChB,
            /* FloatS1D  */ measI[SITE_1],
            /* expected  */ expectedValue,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_AMP,
            /* comment   */ gateDlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );
        
        VI.Gate(pinsChB, VI_GATE_OFF_HIZ);
        VI.Gate(pinsChA, VI_GATE_OFF_LOZ);
        tpIdx++;
    }
    Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay*5);//3ms * 5 = 15mS delay            
    // Disconnect the loopback
    HCVI_DcvUtil::disconnectInternalLoopback(ipinsChA, ipinsChB);
    VI.Gate(pinsChB, VI_GATE_OFF_LOZ);
}
