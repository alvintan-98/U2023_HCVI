/*************************************************************************\
* (c) Copyright 2021-, Cohu, Inc.                                         *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_VoltmeterModeChk.cpp
// Created: 09/29/2021
// Purpose: For VI100 Volt meter check
//
//
///////////////////////////////////////////////////////////////////////////

#include "VI100_VoltmeterModeChk.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"
#include "../common/VI100_DiagUtil.h"
#include "VI100_Check_TestID_Registry.h"
#include "cosmos/cosmlib/numeric/EngValue.h"
#include "UnisonDiag.h"
#include "DcvDlogControl.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_VoltmeterModeChk::Execute(const utl_IPinML& iPins)
{
    PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = true;
    int meaSamples = 2048;
    int rinDlogID = 10000;
    double inResistance = 0.0;
    double expected = 0.0;
    double loLimit = 0.0;
    double hiLimit = 0.0;
    double selectRange = 0.0;
    stringstream limitName;
    stringstream DlogMsg;

    // Char Parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", meaSamples);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);

    GenericDlog::useRegistry(VI100_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Initialize VI100
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    VI.SetBandwidth(viAPins, VI100_DcvUtil::BW5k);
    VI.SetMeasureSamples(viAPins, meaSamples);

    UTL::PinML oddPinML;
    UTL::PinML evenPinML;
    utl_IPinML oddIPinML;
    utl_IPinML evenIPinML;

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
        int swapCount(1);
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
            
            VI100_DcvUtil::SafeMode(pinMLSegPairCh);
            // TODO: Currently must be in FIMode to program VClamps. Needs to
            // be re-visited once VM mode and Vclamp behavior is defined
            VI.ForceI(pinMLSegChA, 0.0, VI100_DcvUtil::r500nA);
            VI.SetClampsV(pinMLSegChA, VI100_DcvUtil::r100V, 0);
            //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Before VM Mode", "Before Captures");
            VI.Connect(pinMLSegChA, VI_TO_DUT, VI_MODE_VM);
            VI.SetClampsV(pinMLSegChA, VI100_DcvUtil::r100V, 0);
            // Connect 2 channels' sense lines together and disconnect remote
            // connections made by the Connect API
            VI100_DcvUtil::ConnectChannelSwitches(iPinsSegPairCh, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(iPinsSegPairCh, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(iPinsSegPairCh, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
            // On the -04 boards, this will disconnect all 3 LS switches. 
            // On the -03 and older boards, there is a 3-8 mux where all connections
            // cannot be disconnected and the 0.5ohm gnd is left connected
            VI100_DcvUtil::ConnectVI100CalResistor(iPinsSegPairCh, 0.5, VI100_DcvUtil::DISCONNECT);

            
#if 0 // Work-around to Voltmeter-Mode API
            //VI.SetClampsV(pinMLSegChA, VI100_DcvUtil::r100V, 0);
            //VI.SetMeasureVRange(pinMLSegChA, VI100_DcvUtil::r100V);
            //VI.ForceI(pinMLSegChA, 0.0, VI100_DcvUtil::r500nA);
#endif
            
            VI.SetClampsI(pinMLSegChB, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(pinMLSegChB, selectRange);
            VI.SetClampsI(pinMLSegChB, selectRange, -selectRange);
            //VI.SetMeasureIRange(pinMLSegChB, selectRange);
            VI.SetMeasureVRange(pinMLSegChB, VI100_DcvUtil::r100V);
            double vForce(0.0);
            VI.ForceV(pinMLSegChB, vForce, VI100_DcvUtil::r100V);
            
            //VI.Gate(pinMLSegChA, VI_GATE_OFF_HIZ);// Not sure if it needs to be opened or closed.
            VI.Gate(pinMLSegChB, VI_GATE_ON);
            VI.Wait(pinMLSegChB);

#ifdef DEBUG_DELAY
        Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3ms delay
#endif
            
            FloatM1D measVcp(iPinsSegChB.GetNumPins(), 0.0);
            FloatM1D measIcp(iPinsSegChB.GetNumPins(), 0.0);
            FloatM1D measVcn(iPinsSegChB.GetNumPins(), 0.0);
            FloatM1D measIcn(iPinsSegChB.GetNumPins(), 0.0);
            VI.MeasureVAverage(pinMLSegChB, measVcp, 0.0);
            VI.MeasureIAverage(pinMLSegChB, measIcp, 0.0);
        
            int testID = 1000;
            double expectedValue(0);
            double loLim(0);
            double hiLim(0);
            expectedValue = vForce;
            loLim = expectedValue - VI100_DcvUtil::r100V * 0.05;
            hiLim = expectedValue + VI100_DcvUtil::r100V * 0.05;
            
            std::stringstream measureDlogMsg;
            measureDlogMsg << " FV = " << vForce << "V / ADC MV";
            if(VI100_DcvUtil::isSim())
                measVcp[SITE_1] = expectedValue;
            if(verbose > 0) {
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ iPinsSegChB,
                    /* FloatS1D  */ measVcp[SITE_1],
                    /* expected  */ expectedValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
            }
                
            expectedValue = 0.0;
            loLim = expectedValue - VI100_DcvUtil::r500mA * 0.05;
            hiLim = expectedValue + VI100_DcvUtil::r500mA * 0.05;
            measureDlogMsg.str("");
            measureDlogMsg << " FV = " << vForce << "V / ADC MI";
            if(VI100_DcvUtil::isSim())
                measIcp[SITE_1] = expectedValue;
            testID += 100;
            if(verbose > 0) {
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ iPinsSegChB,
                    /* FloatS1D  */ measIcp[SITE_1],
                    /* expected  */ expectedValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
            }

            vForce = 100.0;
            VI.ForceV(pinMLSegChB, vForce, VI100_DcvUtil::r100V);
#ifdef DEBUG_DELAY
            Cosmos::MicroSecDelay::wait(10000); 
#endif
            VI.Wait(pinMLSegChB);

            VI.MeasureVAverage(pinMLSegChB, measVcn, 0.0);
            VI.MeasureIAverage(pinMLSegChB, measIcn, 0.0);

            expectedValue = vForce;
            loLim = expectedValue - VI100_DcvUtil::r100V * 0.05;
            hiLim = expectedValue + VI100_DcvUtil::r100V * 0.05;
            
            measureDlogMsg.str("");
            measureDlogMsg << " FV = " << vForce << "V / ADC MV";
            if(VI100_DcvUtil::isSim())
                measVcn[SITE_1] = expectedValue;
            testID += 100;
            if(verbose > 0) {
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ iPinsSegChB,
                    /* FloatS1D  */ measVcn[SITE_1],
                    /* expected  */ expectedValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
            }
            
            expectedValue = 0.0;
            loLim = expectedValue - VI100_DcvUtil::r500mA * 0.05;
            hiLim = expectedValue + VI100_DcvUtil::r500mA * 0.05;
            measureDlogMsg.str("");
            measureDlogMsg << " FV = " << vForce << "V / ADC MI";
            if(VI100_DcvUtil::isSim())
                measIcp[SITE_1] = expectedValue;
            testID += 100;
            if(verbose > 0) {
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ testID,
                    /* utl_IPinML*/ iPinsSegChB,
                    /* FloatS1D  */ measIcn[SITE_1],
                    /* expected  */ expectedValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
            }
            
            limitName.str("");
            limitName << "VM_InputResistance";
    
            int pinIdx = 0;
            for (utl_IPinMLIter pinIter = iPinsSegChA.Begin(); !pinIter.End(); ++pinIter, ++pinIdx){
                int slot = (*pinIter).GetBoardSlot();
                int chan = (*pinIter).GetBoardChannel() + 1;
                
                inResistance = (measVcp[SITE_1][pinIdx] - measVcn[SITE_1][pinIdx]) / (measIcp[SITE_1][pinIdx] - measIcn[SITE_1][pinIdx]);
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLimit, hiLimit, 0.0, 0.0, 0.0);
    
                if(VI100_DcvUtil::isSim()){
                    inResistance = expected;
                }
    
                DlogMsg.str("");
                DlogMsg << "Rin FV " << vForce << "V Range 500nA Range ";
    
                // Due to near infinte distribution, impossible to get good
                // Cpks for this test. This will be a Go/No-Go test and not
                // get stored in the STDF file (approved by HWENGR)
                DcvDlogControl::SetStdfEnable(false);                
                // Rin log
                testPassed &= GenericDlog::DLog(
                /* testID   */ rinDlogID,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ fabs(inResistance),
                /* expected */ expected,
                /* loLim    */ loLimit,
                /* hiLim    */ TR_NO_FLOAT,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_OHM,
                /* comment  */ DlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
                // Re-enable STDF logging
                DcvDlogControl::SetStdfEnable(true);                
            } // pinIter loop
            
            //VI.ForceI(pinMLSegChA, 0.0, VI100_DcvUtil::r500nA);
            VI.ForceV(pinMLSegChB, 0.0, VI100_DcvUtil::r100V);
            VI.Wait(pinMLSegChB);
            VI.SetClampsV(pinMLSegChA, 1.25, -1.25);
            //VI.Gate(pinMLSegChA, VI_GATE_OFF_HIZ);
            VI.Gate(pinMLSegChB, VI_GATE_OFF_LOZ);
            VI.Wait(pinMLSegChB);
            VI.Disconnect(pinMLSegChA);
            //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Disconnect", "");

            VI100_DcvUtil::SafeMode(pinMLSegPairCh);
            VI100_DcvUtil::ConnectChannelSwitches(iPinsSegPairCh, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(iPinsSegPairCh, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        }
    }
    VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_VoltmeterModeChk::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

