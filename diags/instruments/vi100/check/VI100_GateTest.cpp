/**************************************************************************
 * (c) Copyright 2021-, Cohu, Inc.                                        *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_GateTest.cpp
//
// Purpose: Check functionality of the per channel Gate control 
//
// History:
//          04/20/2021 Wayne Wang  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_GateTest.h"                 //class definition
#include "VI100_Check_TestID_Registry.h"    //for VI100_ck_Registry
#include "../common/VI100_DiagUtil.h"
#include "genericDlog.h"                   // for GenericDlog::
#include "UDSDiagSupport.h"                // DiagSupportLib::GetTaskParameter
#include "cosmlib/numeric/EngValue.h"
#include "config/phx_vi100/VI100Globals.h"
#include "dev/PinGroupFilter.h"
#include <iomanip>

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI;    // for PinGroupFilter
using namespace DCV;       // for DLOG
using namespace LTXC::PHX_VI100;
using namespace std;

 
DiagStatus VI100_GateTest::Execute(const utl_IPinML& iPins)
{
    bool totalTestPassed(true);
    
    bool gateTestForceV(true);
    bool gateTestForceI(true);
    bool loopbackTest(true);
    DiagSupportLib::GetCharParameter("GateTestForceV", gateTestForceV);
    DiagSupportLib::GetCharParameter("GateTestForceI", gateTestForceI);
    DiagSupportLib::GetCharParameter("LoopbackTest", loopbackTest);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Subtask
    if (gateTestForceV == true) {
        DCV::GenericDlog::DLogSubtitle("Gate Test On ForceV");
        totalTestPassed &= GateTestOnForceV(iPins);
    }
    
    if (gateTestForceI == true) {
        DCV::GenericDlog::DLogSubtitle("Gate Test On ForceI");
        totalTestPassed &= GateTestOnForceI(iPins);
    }
    
    if (loopbackTest == true) {
        DCV::GenericDlog::DLogSubtitle("Loopback Test");
        totalTestPassed &= LoopbackTest(iPins);
    }
    
    return totalTestPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
    
bool VI100_GateTest::GateTestOnForceV(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    double vForce(2);
    double expectedValue(0.0);
    FloatM1D resultM1D(viAPins.GetNumPins());
    FloatM simM = (float) expectedValue;
    
    VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, VI100_DcvUtil::BW5k);
    VI.SetRailsV(viAPins, VI100_DcvUtil::r10V, -VI100_DcvUtil::r10V);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
    VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r2p5V);
    VI.ForceV(viAPins, vForce, VI100_DcvUtil::r2p5V);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
    VI.MeasureVAverage(viAPins, resultM1D, simM);

    double dummyVar(0.0);
    double mvTolerance(0.0);

    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);

    double loLim(0);
    double hiLim(0);
    loLim = expectedValue - (VI100_DcvUtil::r2p5V * mvTolerance);
    hiLim = expectedValue + (VI100_DcvUtil::r2p5V * mvTolerance);
    
    bool testPassed(true);
    int testID = 10000 + 100;
    std::stringstream gateDlogMsg;
    gateDlogMsg << "Gate Off FV = " << vForce << "V ADC MV";
    if(VI100_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testPassed &= VI100_DcvUtil::DLog(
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
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
    VI.MeasureVAverage(viAPins, resultM1D, simM);
    
    expectedValue = vForce;
    simM = (float) expectedValue;
    loLim = expectedValue - (VI100_DcvUtil::r2p5V * mvTolerance);
    hiLim = expectedValue + (VI100_DcvUtil::r2p5V * mvTolerance);
    gateDlogMsg.str("");
    gateDlogMsg << "Gate On FV = " << vForce << "V ADC MV";
    
    if(VI100_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testID += 100;
    testPassed &= VI100_DcvUtil::DLog(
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
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
    VI.MeasureVAverage(viAPins, resultM1D, simM);
    
    expectedValue = 0.0;
    simM = (float) expectedValue;
    loLim = expectedValue - (VI100_DcvUtil::r2p5V * mvTolerance);
    hiLim = expectedValue + (VI100_DcvUtil::r2p5V * mvTolerance);
    gateDlogMsg.str("");
    gateDlogMsg << "Gate Off FV = " << vForce << "V ADC MV";
    
    if(VI100_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testID += 100;
    testPassed &= VI100_DcvUtil::DLog(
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

bool VI100_GateTest::GateTestOnForceI(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    double iForce(40e-6);
    double expectedValue(0.0);
    FloatM1D resultM1D(viAPins.GetNumPins());
    FloatM simM = (float) expectedValue;
    
    VI.Initialize(viAPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);    
    VI.SetBandwidth(viAPins, VI100_DcvUtil::BW5k);
    VI.SetRailsV(viAPins, VI100_DcvUtil::r10V, -VI100_DcvUtil::r10V);
    VI.SetClampsV(viAPins, VI100_DcvUtil::r10V, -VI100_DcvUtil::r10V);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r50uA, -VI100_DcvUtil::r50uA);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r50uA);
    VI.ForceI(viAPins, iForce, VI100_DcvUtil::r50uA);
    VI.Gate(viAPins, VI_GATE_OFF_HIZ);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, resultM1D, simM);

    double dummyVar(0.0);
    double miTolerance(0.0);

    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);

    double loLim(0);
    double hiLim(0);
    loLim = expectedValue - (VI100_DcvUtil::r50uA * miTolerance);
    hiLim = expectedValue + (VI100_DcvUtil::r50uA * miTolerance);
    
    bool testPassed(true);
    int testID = 20000 + 100;
    std::stringstream gateDlogMsg;
    gateDlogMsg << "Gate Off FI = " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " ADC MI";
    if(VI100_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testPassed &= VI100_DcvUtil::DLog(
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
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, resultM1D, simM);
    
    expectedValue = iForce;
    simM = (float) expectedValue;
    loLim = expectedValue - (VI100_DcvUtil::r50uA * miTolerance);
    hiLim = expectedValue + (VI100_DcvUtil::r50uA * miTolerance);
    gateDlogMsg.str("");
    gateDlogMsg << "Gate On FI = " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " ADC MI";
    
    if(VI100_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testID += 100;
    testPassed &= VI100_DcvUtil::DLog(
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
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
    VI.MeasureIAverage(viAPins, resultM1D, simM);
    
    expectedValue = 0.0;
    simM = (float) expectedValue;
    loLim = expectedValue - (VI100_DcvUtil::r50uA * miTolerance);
    hiLim = expectedValue + (VI100_DcvUtil::r50uA * miTolerance);
    gateDlogMsg.str("");
    gateDlogMsg << "Gate Off FI = " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " ADC MI";
    
    if(VI100_DcvUtil::isSim())
        resultM1D[SITE_1] = expectedValue;
    testID += 100;
    testPassed &= VI100_DcvUtil::DLog(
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
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);    
    VI.Initialize(viAPins);
    
    return testPassed;
}
bool VI100_GateTest::LoopbackTest(const utl_IPinML& iPins)
{
    struct loopbackStruct
    {
        double vForceChA;
        double vRangeChA;
        double iClampChA;
        double iForceChB;
        double iRangeChB;
        double vRangeChB;
        double vClampChB;
        VI_GATE_STATE gateChA;
        string gateChAStr;
        VI_GATE_STATE gateChB;
        string gateChBStr;
        double measChA;
        double measChB
        ;

        // Constructor
        loopbackStruct(
                double vForceChA,
                double vRangeChA,
                double iClampChA,
                double iForceChB,
                double iRangeChB,
                double vRangeChB,
                double vClampChB,
                VI_GATE_STATE gateChA,
                string gateChAStr,
                VI_GATE_STATE gateChB,
                string gateChBStr,
                double measChA,
                double measChB) :
            vForceChA(vForceChA),
            vRangeChA(vRangeChA),
            iClampChA(iClampChA),
            iForceChB(iForceChB),
            iRangeChB(iRangeChB),
            vRangeChB(vRangeChB),
            vClampChB(vClampChB),
            gateChA(gateChA),
            gateChAStr(gateChAStr),
            gateChB(gateChB),
            gateChBStr(gateChBStr),
            measChA(measChA),
            measChB(measChB)
        {}
    };

    std::vector<loopbackStruct> loopbackStructs = {
        // vForceChA  vRangeChA  iClampChA  iForceChB  iRangeChB  vRangeChB  vClampChB       gateChA      gateChAStr        gateChB     gateChBStr  measChA  measChB
        // ---------  ---------  ---------  ---------  ---------  ---------  ---------  ----------------  ----------  ----------------  ----------  -------  -------
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,       VI_GATE_ON,   "GateOn",       VI_GATE_ON,   "GateOn",     2.0,    4e-3, },
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,       VI_GATE_ON,   "GateOn",  VI_GATE_OFF_HIZ,  "Off_HiZ",     2.0,     0.0, },
        {       2.0,       2.5,    2.5e-3,      4e-3,      5e-3,       5.0,       5.0,       VI_GATE_ON,   "GateOn",  VI_GATE_OFF_LOZ,  "Off_LoZ",     0.0, -2.5e-3, },
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,  VI_GATE_OFF_LOZ,  "Off_LoZ",       VI_GATE_ON,   "GateOn",     0.0,    4e-3, },
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,  VI_GATE_OFF_LOZ,  "Off_LoZ",  VI_GATE_OFF_HIZ,  "Off_HiZ",     0.0,     0.0, },
        {       2.0,      10.0,      5e-3,      4e-3,      5e-3,       5.0,       5.0,  VI_GATE_OFF_HIZ,  "Off_HiZ",       VI_GATE_ON,   "GateOn",     5.8,     0.0, },//
        {       2.0,       2.5,      5e-3,      4e-3,      5e-3,       5.0,       5.0,  VI_GATE_OFF_HIZ,  "Off_HiZ",  VI_GATE_OFF_LOZ,  "Off_LoZ",     0.0,     0.0, }
    };
    
    bool testPassed(true);
    int verbose(0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    UTL::PinML oddPinML;
    UTL::PinML evenPinML;
    utl_IPinML oddIPinML;
    utl_IPinML evenIPinML;
    
    VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, VI100_DcvUtil::BW5k);
    VI.SetMeasureSamples(viAPins, 2048);    
    
    double dummyVar(0.0);
    double miTolerance(0.0);
    double mvTolerance(0.0);

    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);
    
    VI100_DcvUtil::GetPairPins(viAiPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
    if(verbose == 2) {
        std::cout << "All Odd Pins: " << oddPinML << std::endl;
        std::cout << "All Even Pins: " << evenPinML << std::endl;
    }
    for (int pin = 0; pin < MAX_CHANNELS_PER_SEGMENT; ++pin) {
        UTL::PinML prePinMLSegChA;
        UTL::PinML prePinMLSegChB;
        utl_IPinML preIPinsSegChA;
        utl_IPinML preIPinsSegChB;
        
        VI100_DcvUtil::GetOneSpecificPinPerSegment(oddIPinML, prePinMLSegChA, preIPinsSegChA, pin);
        VI100_DcvUtil::GetOneSpecificPinPerSegment(evenIPinML, prePinMLSegChB, preIPinsSegChB, pin+1);
        if (prePinMLSegChA.GetNumPins() == 0 || prePinMLSegChB.GetNumPins() == 0)
            continue;
        if(verbose == 2) {
            std::cout << "Seg Odd Pins: " << prePinMLSegChA << std::endl;
            std::cout << "Seg Even Pins: " << prePinMLSegChB << std::endl;
        }
        // For ChA and ChB swap
        int swapCount(2);
        for(int i = 0; i < swapCount; ++i) {

            UTL::PinML pinMLSegChA;
            UTL::PinML pinMLSegChB;
            UTL::PinML pinMLSegPairCh;

            utl_IPinML iPinsSegChA;
            utl_IPinML iPinsSegChB;
            utl_IPinML iPinsSegPairCh;

            if (i == 0) { // ChA=Odd Ch , ChB=Even Ch
                pinMLSegChA = prePinMLSegChA;
                pinMLSegChB = prePinMLSegChB;
            }
            else { // ChA=Even Ch, ChB=Odd Ch
                pinMLSegChA = prePinMLSegChB;
                pinMLSegChB = prePinMLSegChA;
            }
            
            if(verbose == 2) {
                std::cout << "pinMLSegChA: " << pinMLSegChA << std::endl;
                std::cout << "pinMLSegChB: " << pinMLSegChB << std::endl;
            }
            
            pinMLSegPairCh += pinMLSegChA;
            pinMLSegPairCh += pinMLSegChB;

            iPinsSegChA = UTL_GetInternalPinML(pinMLSegChA);
            iPinsSegChB  = UTL_GetInternalPinML(pinMLSegChB);
            iPinsSegPairCh  = UTL_GetInternalPinML(pinMLSegPairCh);
            
            //check pin
            for(utl_IPinMLIter chAPinItr = iPinsSegChA.Begin(), chBPinItr = iPinsSegChB.Begin(); !chAPinItr.End(), !chBPinItr.End(); ++chAPinItr, ++chBPinItr) {
                int chASlot = (*chAPinItr).GetBoardSlot();
                int chAChan = (*chAPinItr).GetBoardChannel() + 1;
                int chBSlot = (*chBPinItr).GetBoardSlot();
                int chBChan = (*chBPinItr).GetBoardChannel() + 1;
                
                if(chASlot != chBSlot) {
                    std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                    continue;
                }
                if(i == 0 && ((chAChan >= chBChan) || (abs(chBChan - chAChan) != 1))) {
                    std::cout << "i" << i << std::endl;
                    std::cout << "chAChan" << chAChan << std::endl;
                    std::cout << "chBChan" << chBChan << std::endl;
                    std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                    continue;
                }
                if(i == 1 && ((chAChan <= chBChan) || (abs(chBChan - chAChan) != 1))) {
                    std::cout << "i" << i << std::endl;
                    std::cout << "chAChan" << chAChan << std::endl;
                    std::cout << "chBChan" << chBChan << std::endl;
                    std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                    continue;
                }
            }
            
            if (i == 0) { // ChA=Odd Ch , ChB=Even Ch
              VI.Gate(pinMLSegChA, VI_GATE_OFF_LOZ);
              VI.Gate(pinMLSegChB, VI_GATE_OFF_HIZ);
            }
            else {
              VI.SetClampsV(pinMLSegChA, 1.25, -1.25);
              VI.Gate(pinMLSegChA, VI_GATE_OFF_HIZ);
              VI.Gate(pinMLSegChB, VI_GATE_OFF_LOZ);
            }

            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(pinMLSegPairCh, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(pinMLSegPairCh, VI100_DcvUtil::r500nA);
            VI100_DcvUtil::ConnectChannelSwitches(iPinsSegPairCh, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(iPinsSegChB, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);   
            VI.SetMeasureIRange(pinMLSegPairCh, VI100_DcvUtil::r5mA);
            VI.SetClampsI(pinMLSegPairCh, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
            
            int tpIdx(0);
            for(auto tp : loopbackStructs) {
                VI.SetClampsI(pinMLSegChA, tp.iClampChA, -tp.iClampChA);
                if (tpIdx == 2) {
                  // This is not a legal configuration. Both channels would be
                  // in FV mode and fight each other, causing the clamps to
                  // engage
                  //VI.SetClampsI(pinMLSegChB, tp.iClampChA*2, -tp.iClampChA*2);
                  tpIdx++;
                  continue;
                }
                // Need to set the Vclmaps out of the way for the GateOff HiZ
                // channel. Since prior to Gate Off, the channel is in FV
                // mode, the SetClampsV() will only update the cache.
                // Therefore need to first go into FI mode before updating VClmaps
                if (tpIdx == 5) {
                  VI.SetMeasureVRange(pinMLSegChA, 10);
                  // Need to specify IRange to 5mA, or else will default to
                  // 500nA range, causing a clamp timeout
                  VI.ForceI(pinMLSegChA, 0, tp.iClampChA);
                  VI.SetClampsV(pinMLSegChA, 8.0, -8.0);
                }
                if (tpIdx == 6)
                  VI.SetClampsV(pinMLSegChA, 2.5, -2.5);

                VI.ForceV(pinMLSegChA, tp.vForceChA, 2.5);
                VI.SetMeasureVRange(pinMLSegChA, tp.vRangeChA);
                
                VI.SetMeasureVRange(pinMLSegChB, tp.vRangeChB);
                VI.SetClampsV(pinMLSegChB, tp.vClampChB, -tp.vClampChB);
                VI.SetMeasureIRange(pinMLSegChB, tp.iRangeChB);
                VI.ForceI(pinMLSegChB, tp.iForceChB, tp.iRangeChB);
                
                VI.Gate(pinMLSegChA, tp.gateChA);
                VI.Gate(pinMLSegChB, tp.gateChB);

                Cosmos::MicroSecDelay::wait(3000);//3ms delay                
                
                FloatM1D measV(iPinsSegChA.GetNumPins(), 0.0);
                FloatM1D measI(iPinsSegChB.GetNumPins(), 0.0);
                VI.MeasureVAverage(pinMLSegChA, measV, tp.vForceChA);
                VI.MeasureIAverage(pinMLSegChB, measI, tp.iForceChB);
            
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
                gateDlogMsg << " FV = " << tp.vForceChA << "V / ADC MV / ChA: " << tp.gateChAStr << " ChB: " << tp.gateChBStr;
                if(VI100_DcvUtil::isSim())
                    measV[SITE_1] = expectedValue;
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ iPinsSegChA,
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
                gateDlogMsg << " FI = " << std::setprecision(1) << Cosmos::AmperageValue(tp.iForceChB) << " / ADC MI / ChA: " << tp.gateChAStr << " ChB: " << tp.gateChBStr;
                if(VI100_DcvUtil::isSim())
                    measI[SITE_1] = expectedValue;
                testID += 100;
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ iPinsSegChB,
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
                
                VI.Gate(pinMLSegChB, VI_GATE_OFF_HIZ);
                VI.Gate(pinMLSegChA, VI_GATE_OFF_LOZ);
                tpIdx++;
            }
            Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay*5);//3ms * 5 = 15mS delay            

            VI100_DcvUtil::ConnectKelvinSwitches(iPinsSegChB, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);    
            VI100_DcvUtil::ConnectChannelSwitches(iPinsSegPairCh, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
            VI.Gate(pinMLSegChB, VI_GATE_OFF_LOZ);
        }
    }
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    
    return testPassed;
}
