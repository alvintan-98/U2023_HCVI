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
// Module: VI100_RailTest.cpp
//
// Purpose: Check functionality of the channel Rail range
//
// History:
//          04/26/2021 Wayne Wang  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_RailTest.h"                 //class definition
#include "VI100_Check_TestID_Registry.h"    //for VI100_ck_Registry
#include "../common/VI100_DiagUtil.h"
#include "genericDlog.h"                   // for GenericDlog::
#include "UDSDiagSupport.h"                // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 register defs
#include "config/phx_vi100/VI100Globals.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;

//------------------------------------------------------------------------
// Subtest 1: Validate rail configurations. Measure Rail voltages directly.
//            Verify one channel for every four channel.
//            A programmable compliance Rail applies to a bank of 4 channels,
//            not every channel with a dedicated programmable compliance Rail. 
// 1.   SetRailsV(-45V,4.5V)
// 2.   Measure Positive Rail (Expect 4.5V)
// 3.   Measure Negative Rail (Expect -45V)
// 4.   SetRailsV(-4.5V, 48V)
// 5.   Measure Positive Rail (Expect 48V)
// 6.   Measure Negative Rail (Expect -4.5V)
// 7.   See table below for more test points
//      Test   Positive Rails  Negative Rails
//      (1)    4.5V            -45V
//      (2)    48V             -4.5V
//      (3)    24V             -24V
//      (4)    10V             -35V
//      (5)    35V             -10V
// 8.   Repeat for all Programmable rails (8 on NG-VI32, 2 on NG-VI8).
// Subtest 2: Validate functionality of 100V rails.
// 1.   SetRailsV(-4.5V, 100V)
// 2.   Wait for settle? // TODO: Should be handled in FW or SW API
// 3.   Gate Off
// 4.   SetIClamps(VI100_RANGE_5uA)
// 5.   Set VRange to 100V
// 6.   Force 100V at 100V Range
// 7.   Gate On
// 8.   Settling Delay // TODO: Should be handled in FW or SW API
// 9.   Measure Voltage
//10.   Force -2V at Lowest Voltage Range
//11.   Settling Delay // TODO: Should be handled in FW or SW API
//12.   Measure Voltage
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

DiagStatus VI100_RailTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(VI100_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int    verbose                = false;
    bool   enableProgrammableRail = false; //TODO: Because XADC reg is not ready.
    bool   enableFixedRail        = true;
    bool   enableRailValidation   = false;
    double PosRail                = 0.0;
    double NegRail                = 0.0;
    double highForceVal           = 0.0;
    double lowForceVal            = 0.0;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("EnableProgrammableRail", enableProgrammableRail);
    DiagSupportLib::GetCharParameter("EnableFixedRail", enableFixedRail);
    DiagSupportLib::GetCharParameter("PosRail", PosRail);
    DiagSupportLib::GetCharParameter("NegRail", NegRail);
    DiagSupportLib::GetCharParameter("HighForceVal", highForceVal);
    DiagSupportLib::GetCharParameter("LowForceVal", lowForceVal);

    // Used for debugging rails
    double posRail_1(0);
    double negRail_1(0);
    double posRail_2(0);
    double negRail_2(0);
    double posRail_3(0);
    double negRail_3(0);
    double delay(0);
    DiagSupportLib::GetCharParameter("EnableRailValidation", enableRailValidation);
    DiagSupportLib::GetCharParameter("PosRail_1", posRail_1);
    DiagSupportLib::GetCharParameter("NegRail_1", negRail_1);
    DiagSupportLib::GetCharParameter("PosRail_2", posRail_2);
    DiagSupportLib::GetCharParameter("NegRail_2", negRail_2);
    DiagSupportLib::GetCharParameter("PosRail_3", posRail_3);
    DiagSupportLib::GetCharParameter("NegRail_3", negRail_3);
    DiagSupportLib::GetCharParameter("Delay_us", delay);
    
    double vMeasTolerance = 0.1;
    double dummy  = 0.0;
    double railTolerance = 0.0;
    double vMeasRailOffset = 0.0;
    DiagSupportLib::GetTaskLimits("VMeasTolerance", vMeasTolerance, dummy, dummy, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("RailTolerance", railTolerance, dummy, dummy, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("VMeasRailOffset", vMeasRailOffset, dummy, dummy, 0.0, 0.0, 0.0);

    // Compliance Range Information
    struct railRangeInfo {
        const char*       posRailComment; // positive rail comment
        const char*       negRailComment; // negtive rail comment
        const char*       posRailLimits;
        const char*       negRailLimits;
        double            posRail;        // positive rail
        double            negRail;        // negtive rail
    };

    railRangeInfo railProgrammable[] = {
        /*                     posRailComment|                      negRailComment|       posRailLimits|       negRailLimits|posRail|negRail */
#if 1
        { "Positive Rail  0V  (0V to -45V)","Negative Rail -45V  (0V to -45V)", "PosRailLimitsP0V", "NegRailLimitsN45V",  0.0,  -45.0},
        { "Positive Rail  45V  (45V to 0V)","Negative Rail 0V  (45V to 0V)", "PosRailLimitsP45V",  "NegRailLimitsN0V",  45.0,  0.0},
        { "Positive Rail  24V  (24V to -24V)", "Negative Rail -24V  (24V to -24V)",  "PosRailLimitsP24V",  "NegRailLimitsN24V",   24.0, -24.0},
        { "Positive Rail  10V  (10V to -35V)", "Negative Rail -35V  (10V to -35V)",  "PosRailLimitsP10V",  "NegRailLimitsN35V",   10.0, -35.0},
        { "Positive Rail  35V  (35V to -10V)", "Negative Rail -10V  (35V to -10V)",  "PosRailLimitsP35V",  "NegRailLimitsN10V",   35.0, -10.0}
#else
        { "Positive Rail  5V (4.5V to -45V)","Negative Rail -5V  (4.5V to -45V)", "PosRailLimitsP4p5V", "NegRailLimitsN48V",    5, -5.0},
        { "Positive Rail  10V (4.5V to -45V)","Negative Rail -10V  (4.5V to -45V)", "PosRailLimitsP4p5V", "NegRailLimitsN48V",    10, -10.0},
        { "Positive Rail  15V (4.5V to -45V)","Negative Rail -15V  (4.5V to -45V)", "PosRailLimitsP4p5V", "NegRailLimitsN48V",    15, -15.0},
        { "Positive Rail  20V (4.5V to -45V)","Negative Rail -20V  (4.5V to -45V)", "PosRailLimitsP4p5V", "NegRailLimitsN48V",    20, -20.0},
        { "Positive Rail  25V (4.5V to -45V)","Negative Rail -25V  (4.5V to -45V)", "PosRailLimitsP4p5V", "NegRailLimitsN48V",    25, -25.0},
        { "Positive Rail  30V (4.5V to -45V)","Negative Rail -30V  (4.5V to -45V)", "PosRailLimitsP4p5V", "NegRailLimitsN48V",    30, -30.0},
#endif
    };

    railRangeInfo railFixed = { // For fixed rail, only need "posRail"/"negRail" data.
        //posRailComment|negRailComment|posRailLimits|negRailLimits|posRail|negRail
        "",              "",            "",           "",           PosRail, NegRail};

    int sizeProgrammable = sizeof(railProgrammable) / sizeof(railProgrammable[0]);
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::GetEveryFourAPins(iPins, viAPins, viAiPins);
    
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    // initialization
    VI.ForceV(viAPins, 0.0); 
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);

    bool testPassed(true);
    int testID = 200;
    int railMaxTestID = 0;
    int railMinTestID = 0;
    double railMax(0.0);
    double railMin(0.0);
    double expRail(0.0), railLoLim(0.0), railHiLim(0.0);
    double vMeasLoLim(0.0), vMeasHiLim(0.0);
    // There is a rail overhead in the driver that needs to be accounted for
    double railOffset(0.75);
        
    // Subtest 1: Validate rail configurations. Measure Rail voltages directly.
if (enableProgrammableRail == true) {
    const Core::Resource groupRsrc(viAiPins.GetFilteredTesterBusResource());
    for (int i = 0; i < sizeProgrammable; ++i){
        // 1.   SetRailsV
        VI.SetRailsV(viAPins, railProgrammable[i].posRail, railProgrammable[i].negRail);
        Cosmos::MicroSecDelay::wait(8000); // 8ms delay
        
        railMaxTestID = 20 *i;
        railMinTestID = railMaxTestID +10;

        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {

            int slot = (*segItr).getSlotId();
            int rsrcItemCnt(0);
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr, ++rsrcItemCnt) {

                int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                
                Core::Register &reg(hwc.getRegister());
                reg.setResource(*rItr);
                
                DiagSupportLib::GetTaskLimits(railProgrammable[i].posRailLimits, expRail, railLoLim, railHiLim, 0.0, 0.0, 0.0);
                expRail += VI100_DcvUtil::railOverheadPos;
                railLoLim = (expRail - (fabs(expRail) * railTolerance) - railOffset);
                railHiLim = (expRail + (fabs(expRail) * railTolerance) + railOffset);

                // Set Averages to 256
                reg.write(XADC_CSR, XADC_CSR_AVG_WE | XADC_CSR_AVG);
                //Cosmos::MicroSecDelay::wait(5000); // 5ms delay
                
                int modChan = chan % 16;
                if (modChan == 0)
                  modChan = 16;   
                int muxSel = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (((modChan-1) / 4) << XADC_CSR_DBG_AMUX_OFFSET);
                if (verbose > 1) std::cout << "Chan: " << chan  << " modChan: " << modChan << " muxSel: " << std::hex << muxSel << std::dec << std::endl;
                if (verbose) std::cout << "Pos Rail Select: " << std::hex << muxSel << std::dec << std::endl;
                reg.write(XADC_CSR, muxSel); // Select Pos Rail Readback
                Cosmos::MicroSecDelay::wait(1000);

                // Write XADC_READ_P to set the address pointer for the read location
                reg.write(SEG1::VIC::XADC_READ_P, (chan / 4) + 16 );//positive rail
                Cosmos::MicroSecDelay::wait(5000);
                
                // 2. Measure Positive Rail                
                int xAdcRead = reg.read(XADC_READ);
                if (verbose > 0)
                  std::cout << "railmax (" << railProgrammable[i].posRail << "V): 0x" << std::hex << xAdcRead << std::dec << " (" << xAdcRead << ")\n";
                //railMax = (xAdcRead & XADC_READ_VAL) * XADC_READ_VAL_LSB_arr[1];
                railMax = ((xAdcRead & XADC_READ_VAL) * VI100_DcvUtil::posRailLsb) + VI100_DcvUtil::posRailOffset;
                
                if (VI100_DcvUtil::isSim())
                    railMax = railProgrammable[i].posRail + VI100_DcvUtil::railOverheadPos;
                
                testPassed &= GenericDlog::DLog(
                    /* testID   */ railMaxTestID,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ railMax,
                    /* expected */ expRail,
                    /* loLim    */ railLoLim,
                    /* hiLim    */ railHiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ railProgrammable[i].posRailComment);
                
                DiagSupportLib::GetTaskLimits(railProgrammable[i].negRailLimits, expRail, railLoLim, railHiLim, 0.0, 0.0, 0.0);
                expRail += VI100_DcvUtil::railOverheadNeg;
                railLoLim = (expRail - (fabs(expRail) * railTolerance) - railOffset);
                railHiLim = (expRail + (fabs(expRail) * railTolerance) + railOffset);
               
                muxSel =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((((modChan-1) / 4 + 24)) << XADC_CSR_DBG_AMUX_OFFSET);
                if (verbose) std::cout << "Neg Rail Select: " << std::hex << muxSel << std::dec << std::endl;
                reg.write(XADC_CSR, muxSel); // Select Neg Rail Readback
                Cosmos::MicroSecDelay::wait(1000);

                // 3. Measure Negative Rail
                reg.write(SEG1::VIC::XADC_READ_P, (chan / 4) + 24 );//negative rail
                Cosmos::MicroSecDelay::wait(5000);
                xAdcRead = reg.read(XADC_READ);
                if (verbose > 0)
                  std::cout << "railMin (" << railProgrammable[i].posRail << "V): 0x" << std::hex << xAdcRead << std::dec << " (" << xAdcRead << ")\n";                  
                //railMin = (xAdcRead & XADC_READ_VAL) * XADC_READ_VAL_LSB_arr[2];
                railMin = ((xAdcRead & XADC_READ_VAL) * VI100_DcvUtil::negRailLsb) + VI100_DcvUtil::negRailOffset;
                    
                if (VI100_DcvUtil::isSim())
                    railMin = railProgrammable[i].negRail + VI100_DcvUtil::railOverheadNeg;
                    
                testPassed &= GenericDlog::DLog(
                    /* testID   */ railMinTestID,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ railMin,
                    /* expected */ expRail,
                    /* loLim    */ railLoLim,
                    /* hiLim    */ railHiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ railProgrammable[i].negRailComment);
            } // RsrcItemIter
        } // SegmentRsrc
    } // Iterate test points
} // Enable programmable rail

    // Subtest 2: Validate functionality of 110V rails.
if (enableFixedRail == true) {

    FloatM1D vmeasVal(viAPins.GetNumPins(), 0.0);
    std::stringstream dLogMsg;
    dLogMsg << "ForceV " << highForceVal << "V and MeasureV (" << railFixed.posRail << "V to " << railFixed.negRail << "V)" << std::endl;

    vMeasHiLim = (highForceVal >= 0) ? highForceVal * (1 + vMeasTolerance) + vMeasRailOffset : highForceVal * (1 - vMeasTolerance) - vMeasRailOffset;
    vMeasLoLim = (highForceVal >= 0) ? highForceVal * (1 - vMeasTolerance) - vMeasRailOffset : highForceVal * (1 + vMeasTolerance) + vMeasRailOffset;

    // 1. SetRailsV(-4.5V, 100V) i.e. Fixed Rails
    VI.SetRailsV(viAPins, railFixed.posRail, railFixed.negRail);
    
    // 3. Gate Off
    VI.ForceV(viAPins, 0.0); // TODO: Gate off API not ready
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    
    // 4. SetIClamps(VI100_RANGE_5mA)
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r5mA);    
    VI.SetClampsI(viAPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
    
    // 5. Force 100V 
    VI.ForceV(viAPins, highForceVal);
    
    // 6. Set Measure VRange to 1.25V if force < 1.25
    if (highForceVal <= 1.25)
      VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r1p25V);
    
    // 7. Gate On
    VI.Gate(viAPins, VI_GATE_ON);
    VI.Wait(viAPins);
    
    // 9. Measure Voltage
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(20000); // 20ms delay
#endif
    VI.MeasureVAverage(viAPins, vmeasVal, highForceVal);
    
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testID,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ vmeasVal[SITE_1],
        /* expected  */ highForceVal,
        /* loLim     */ vMeasLoLim,
        /* hiLim     */ vMeasHiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    testID = testID + 10;
    
    //10. Force -1V 
    VI.ForceV(viAPins, lowForceVal);
    VI.Wait(viAPins);

    dLogMsg.str("");
    dLogMsg << "ForceV " << lowForceVal << "V and MeasureV (" << railFixed.posRail << "V to " << railFixed.negRail << "V)" << std::endl;

    vMeasHiLim = (lowForceVal >= 0) ? lowForceVal * (1 + vMeasTolerance) : lowForceVal * (1 - vMeasTolerance);
    vMeasLoLim = (lowForceVal >= 0) ? lowForceVal * (1 - vMeasTolerance) : lowForceVal * (1 + vMeasTolerance);

    //12. Measure Voltage
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(100000); // 100ms delay
#endif
    VI.MeasureVAverage(viAPins, vmeasVal, lowForceVal);
       
    testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ testID,
        /* utl_IPinML*/ viAiPins,
        /* FloatS1D  */ vmeasVal[SITE_1],
        /* expected  */ lowForceVal,
        /* loLim     */ vMeasLoLim,
        /* hiLim     */ vMeasHiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ dLogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    
    VI.ForceV(viAPins, 0.0, VI100_DcvUtil::r2p5V);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ); // initialization
} // enableFixedRail

if (enableRailValidation) {
  GenericDlog::DLogPassMessage(0, 0, 0, "BeforeRail 1", "");
  VI.SetRailsV(viAPins, posRail_1, negRail_1);
  GenericDlog::DLogPassMessage(0, 0, 1, "BeforeRail 2", "");
  if (delay > 0)
    Cosmos::MicroSecDelay::wait(delay); 
  VI.SetRailsV(viAPins, posRail_2, negRail_2);
  GenericDlog::DLogPassMessage(0, 0, 2, "AfterRail 2", "");
  if (delay > 0)
    Cosmos::MicroSecDelay::wait(delay); 
  VI.SetRailsV(viAPins, posRail_3, negRail_3);
  GenericDlog::DLogPassMessage(0, 0, 3, "AfterRail 3", "");
}



    // Reset XADC Mux Override
    for (Core::SegmentRsrcIter segItr(viAiPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);

      int muxSel = XADC_CSR_DBG_AMUX_WE;
      reg.write(XADC_CSR, muxSel); 
      Cosmos::MicroSecDelay::wait(1000); // 1ms delay
    }

    // Reset the rails back to SW default safely
    VI100_DcvUtil::ResetRails(viAiPins);

    //VI.Initialize(viAPins);
    //TODO: Add for VI.Initialize might not ready
    //VI.SetRailsV(viAPins, 1.5, -1.5); // RailMax should be bigger than RailMin
    //VI.EnableAutomaticRails(viAPins);
    //VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r500mA);
    //VI.SetClampsI(viAPins, VI100_DcvUtil::r500mA, -VI100_DcvUtil::r500mA);
    //VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r100V); // Set the Max Range
    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
