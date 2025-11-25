/*************************************************************************\
* (c) Copyright 2023, Cohu, Inc.                                          *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_MemsTests.cpp
//
// Purpose: Check for leakage at MEMs switches to catch potential EOS damage
//
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_MemsTests.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#include "PRISM_Check_TestID_Registry.h"
#include "../common/PRISM_DiagUtil.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"
#include <iomanip>
#include "UnisonDiag.h"
#include "DCVDatalog/genericDlog.h"

using namespace LTXC;
using namespace PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;

// ---------------------------------------------------------------------------
bool LeakageOffDig(const utl_IPinML& iPins){
  bool testPassed = true;
  PinML srcPins;
  PinML digPins;
  PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
  utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
  utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  int verbose(0);
  int nSamples = 8192;
  double sampleRate = 400e6;
  //double measureVRange = 0.2;
  double measureVRange = 1.0;
  double digVcmVal(3.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("nSamples", nSamples);
  DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
  DiagSupportLib::GetCharParameter("DigVcmVal", digVcmVal);
  
  DCV::GenericDlog::DLogSubtitle("Leakage Off Test - DIG");
  
  PRISMDcvUtil::disconnectAll(iPins); // Open all Switches

  int pinIdx = 0;
  for (utl_IPinMLIter pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    PinML digPin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
    utl_IPinML digiPin = UTL_GetInternalPinML(digPin);
    LTXC::Core::Resource digRsrc(pinItr->GetTesterBusResourceItem());
    int numPins = digPin.GetNumPins();
    
    PRISMDcvUtil::setTermination((*pinItr), PRISMDcvUtil::HiZ); // Set Dig into Hi-Z Mode
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V
    Cosmos::MicroSecDelay::wait(settleTime);    
    
    //Starting DIG Capture..
    FloatM2D digData(numPins, nSamples, 0);
    FloatM2D simData(numPins, nSamples, 0);
    StringS name = "DIGCapture";    
    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D digOffset(numPins);
    digOffset = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    double vexpect(0);
    double loLim(-500e-6);
    double hiLim(500e-6);
    DiagSupportLib::GetTaskLimits("DIG_OFFSET", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 1000,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ digOffset,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "Offset",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );

    // Close MB_DIG_P
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    
    
    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D digPLeakV(numPins);
    digPLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 2000,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ digPLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "DIG_P Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );
        
    FloatS1D digPLeakI(numPins);
    digPLeakI = (digPLeakV - digOffset) / 100e3;
    DiagSupportLib::GetTaskLimits("digPLeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 3000,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ digPLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "DIG_P Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    
    // Close MB_P and DUT_AP
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    
    
    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P 
                                |  DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D digPandDutPLeakV(numPins);
    digPandDutPLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 2010,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ digPandDutPLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "DIG_P and DUT_AP Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );

    FloatS1D digPandDutPLeakI(numPins);
    digPandDutPLeakI = (digPandDutPLeakV - digPLeakV) / 100e3;
    DiagSupportLib::GetTaskLimits("digP_dutAP_LeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 3010,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ digPandDutPLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "DIG_P and DUT_AP Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    // Close MB_DIG_P, DUT_AP, DUT_BP
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    
    
    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P 
                                |  DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP
                                |  DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D digPandDutAPandDutBPLeakV(numPins);
    digPandDutAPandDutBPLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 2020,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ digPandDutAPandDutBPLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "DIG_P and DUT_AP and DUT_BP Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );

    FloatS1D digPandDutAPandDutBPLeakI(numPins);
    digPandDutAPandDutBPLeakI = (digPandDutAPandDutBPLeakV - digPLeakV) / 100e3;
    DiagSupportLib::GetTaskLimits("digP_dutAP_dutBP_LeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 3020,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ digPandDutAPandDutBPLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "DIG_P and DUT_AP and DUT_BP Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    // Open MB_DIG_P and Close MB_DIG_N
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    

    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_MB_P_WE
          | DBG_DUT_CONNECT_1_DUT_AP_WE
          | DBG_DUT_CONNECT_1_DUT_BP_WE);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    // Close DUT_AP, DUT_BP
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    
    
    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1,  DBG_DUT_CONNECT_1_MB_P_WE
                                  | DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP
                                  | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D DutAPandDutBPLeakV(numPins);
    DutAPandDutBPLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 2040,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ DutAPandDutBPLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "DUT_AP and DUT_BP Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );

    FloatS1D DutAPandDutBPLeakI(numPins);
    DutAPandDutBPLeakI = (DutAPandDutBPLeakV - digOffset) / 100e3;
    DiagSupportLib::GetTaskLimits("dutAP_dutBP_LeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 3040,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ DutAPandDutBPLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "DUT_AP and DUT_BP Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    // Open DUT_AP and DUT_BP
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    

    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_AP_WE
                                 | DBG_DUT_CONNECT_1_DUT_BP_WE);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    // All Open
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D allOpenLeakV(numPins);
    allOpenLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 2050,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ allOpenLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "All Open Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );

    FloatS1D allOpenLeakI(numPins);
    allOpenLeakI = (allOpenLeakV - digOffset) / 100e3;
    DiagSupportLib::GetTaskLimits("all_open_LeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 3050,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ allOpenLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "All Open Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    // N-Side Tests
    // Close MB_DIG_N
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    
    
    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D digNLeakV(numPins);
    digNLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 4000,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ digNLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "DIG_N Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );
        
    FloatS1D digNLeakI(numPins);
    digNLeakI = (digNLeakV - digOffset) / 100e3;
    DiagSupportLib::GetTaskLimits("digNLeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 5000,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ digNLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "DIG_N Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    
    // Close MB_N and DUT_AN
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    
    
    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N 
                                |  DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D digNandDutNLeakV(numPins);
    digNandDutNLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 4010,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ digNandDutNLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "DIG_N and DUT_AN Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );

    FloatS1D digNandDutNLeakI(numPins);
    digNandDutNLeakI = (digNandDutNLeakV - digNLeakV) / 100e3;
    DiagSupportLib::GetTaskLimits("digN_dutAN_LeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 5010,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ digNandDutNLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "DIG_N and DUT_AN Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    
    // Close MB_DIG_N, DUT_AN, DUT_BN
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    
    
    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N 
                                |  DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN
                                |  DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D digNandDutANandDutBNLeakV(numPins);
    digNandDutANandDutBNLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 4020,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ digNandDutANandDutBNLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "DIG_N and DUT_AN and DUT_BN Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );

    FloatS1D digNandDutANandDutBNLeakI(numPins);
    digNandDutANandDutBNLeakI = (digNandDutANandDutBNLeakV - digNLeakV) / 100e3;
    DiagSupportLib::GetTaskLimits("digN_dutAN_dutBN_LeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 5020,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ digNandDutANandDutBNLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "DIG_N and DUT_AN and DUT_BN Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    // Open MB_DIG_N Close DUT_AP, DUT_BP
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    
    
    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1,  DBG_DUT_CONNECT_1_MB_N_WE
                                  | DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN
                                  | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D DutANandDutBNLeakV(numPins);
    DutANandDutBNLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 4040,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ DutANandDutBNLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "DUT_AN and DUT_BN Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );

    FloatS1D DutANandDutBPLeakI(numPins);
    DutANandDutBPLeakI = (DutANandDutBNLeakV - digOffset) / 100e3;
    DiagSupportLib::GetTaskLimits("dutAN_dutBN_LeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 5040,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ DutANandDutBPLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "DUT_AN and DUT_BN Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    // Open DUT_AN and DUT_BN
    DSP.SetCommonModeOffset(digPin, 0.0); // Set DIG_VCM_DAC = 0V (Avoid Hot-Switching)
    Cosmos::MicroSecDelay::wait(settleTime);    

    for (Core::SegmentRsrcIter digItr(digRsrc); !digItr.atEnd(); ++digItr){
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_DUT_AN_WE
                                 | DBG_DUT_CONNECT_1_DUT_BN_WE);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    // All Open
    DSP.SetCommonModeOffset(digPin, digVcmVal); // Set DIG_VCM_DAC = 3V 
    Cosmos::MicroSecDelay::wait(settleTime);    

    DSP.DefineWaveform(name, digPin);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, measureVRange);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPin);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPin);
    DSP.Wait(digPin);
    DSP.Stop(digPin);
    DSP.ReadWaveform(name, digPin, digData, simData[SITE_1]);

    FloatS1D allOpenNLeakV(numPins);
    allOpenNLeakV = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);
    DiagSupportLib::GetTaskLimits("digPLeakV", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
            /* testID    */ 4050,
            /* utl_IPinML*/ digiPin,
            /* FloatS1D  */ allOpenNLeakV,
            /* expected  */ vexpect,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ "All Open Leakage V",
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );

    FloatS1D allOpenNLeakI(numPins);
    allOpenNLeakI = (allOpenNLeakV - digOffset) / 100e3;
    DiagSupportLib::GetTaskLimits("all_open_LeakI", vexpect, loLim, hiLim, 0.0, 0.0, 0.0);    
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ 5050,
        /* utl_IPinML*/ digiPin,
        /* FloatS1D  */ allOpenNLeakI,
        /* expected  */ vexpect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ "All Open Leakage I",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    DSP.SetCommonModeOffset(digPin, 0.0); 
    Cosmos::MicroSecDelay::wait(settleTime);    
  }

  return testPassed;
}
LTXC::DCVAPI::DiagStatus PRISM_Mems::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool testPassed = true;
    testPassed &= LeakageOffDig(iPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_Mems::TaskCleanup(const utl_IPinML& iPins)
{
    // Open all loopback and cal bus switches
    PRISMDcvUtil::disconnectAll(iPins);
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
}

// ---------------------------------------------------------------------------
