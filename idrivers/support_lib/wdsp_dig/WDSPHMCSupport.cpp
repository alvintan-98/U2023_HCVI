//-----------------------------------------------------------------------------------------------------
// WDSPHMCSupport.cpp
//-----------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *   WDSP/D HMC Support Module
*/

//-----------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------
#include "HMCRegisters.h"
#include "WDSPHMCSupport.h"
#include "WDSPJESDSupport.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/icpi_wdsp/WDSPGlobals.h"
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
#include "Profiler/Region_Timer.hxx"
#endif

using namespace LTXC;
using WDSP_DIG::WDSPHMCSupport;

namespace {
  std::vector<LTXC::WDSP_DIG::WDSPSupport::initVals> expectData = { 
    {CH_0_OUT_CTRL_0, 0x90}, // 0
    {CH_1_OUT_CTRL_0, 0x90}, // 1
    {CH_2_OUT_CTRL_0, 0x90}, // 2
    {CH_3_OUT_CTRL_0, 0x90}, // 3
    {CH_8_OUT_CTRL_0, 0x90}, // 4
    {CH_9_OUT_CTRL_0, 0x90}, // 5
    {CH_10_OUT_CTRL_0, 0x91}, // 6
    {CH_11_OUT_CTRL_0, 0xDD}, // 7
    {CH_4_OUT_CTRL_0, 0xD1}, // 8
    {CH_5_OUT_CTRL_0, 0xDD}, // 9
    {CH_6_OUT_CTRL_0, 0xD1}, // 10
    {CH_7_OUT_CTRL_0, 0xDD}, // 11
    {CH_12_OUT_CTRL_0, 0x91}, // 12
    {CH_13_OUT_CTRL_0, 0xDD}, // 13
    {GLOBAL_REQUEST_MODE_CTRL, 0x40}, // 14
    {GLOBAL_ENABLE_CTRL_0, 0x10}, // 15 SendSysref() will turn off timer
    {GLOBAL_ENABLE_CTRL_1, 0x6C}, // 16
    {CLK_IN_0_IN_BUFFER_CTRL, 0x03}, // 17
    {PULSE_GEN_CTRL, 0x03}, // 18
    {SYNC_CTRL, 0x00}, // 19
    {SYSREF_TIMER_CTRL_0, 0x00}, // 20
    {SYSREF_TIMER_CTRL_1, 0x0C}, // 21
    {CLK_IN_CTRL, 0x00}, // 22
    {BIAS_SETTINGS_LOW_POWER, 0x4D}, // 23
    {BIAS_SETTINGS_HIGH_POWER, 0xDF}, // 24
    {CH_0_OUT_CTRL_7, 0x03}, // 25
    {CH_0_OUT_CTRL_8, 0x09}, // 26
    {CH_1_OUT_CTRL_1, 0x00}, // 27
    {CH_1_OUT_CTRL_2, 0x01}, // 28
    {CH_1_OUT_CTRL_7, 0x03}, // 29
    {CH_1_OUT_CTRL_8, 0x09}, // 30
    {CH_2_OUT_CTRL_1, 0x08}, // 31
    {CH_2_OUT_CTRL_2, 0x00}, // 32
    {CH_2_OUT_CTRL_7, 0x03}, // 33
    {CH_2_OUT_CTRL_8, 0x09}, // 34
    {CH_3_OUT_CTRL_1, 0x00}, // 35
    {CH_3_OUT_CTRL_2, 0x01}, // 36
    {CH_3_OUT_CTRL_7, 0x03}, // 37
    {CH_3_OUT_CTRL_8, 0x09}, // 38
    {CH_4_OUT_CTRL_1, 0x08}, // 39
    {CH_4_OUT_CTRL_2, 0x00}, // 40
    {CH_4_OUT_CTRL_8, 0x09}, // 41
    {CH_5_OUT_CTRL_1, 0x00}, // 42
    {CH_5_OUT_CTRL_2, 0x0C}, // 43
    {CH_5_OUT_CTRL_8, 0x89}, // 44
    {CH_6_OUT_CTRL_1, 0x08}, // 45
    {CH_6_OUT_CTRL_2, 0x00}, // 46
    {CH_6_OUT_CTRL_8, 0x09}, // 47
    {CH_7_OUT_CTRL_1, 0x00}, // 48
    {CH_7_OUT_CTRL_2, 0x0C}, // 49
    {CH_7_OUT_CTRL_8, 0x89}, // 50
    {CH_8_OUT_CTRL_7, 0x03}, // 51
    {CH_8_OUT_CTRL_8, 0x09}, // 52
    {CH_9_OUT_CTRL_7, 0x03}, // 53
    {CH_9_OUT_CTRL_8, 0x09}, // 54
    {CH_10_OUT_CTRL_1, 0x00}, // 55
    {CH_10_OUT_CTRL_7, 0x03}, // 56
    {CH_10_OUT_CTRL_8, 0x09}, // 57
    {CH_11_OUT_CTRL_1, 0x00}, // 58
    {CH_11_OUT_CTRL_2, 0x0C}, // 59
    {CH_11_OUT_CTRL_7, 0x01}, // 60
    {CH_11_OUT_CTRL_8, 0x89}, // 61
    {CH_12_OUT_CTRL_1, 0x00}, // 62
    {CH_12_OUT_CTRL_7, 0x03}, // 63
    {CH_12_OUT_CTRL_8, 0x09}, // 64
    {CH_13_OUT_CTRL_1, 0x00}, // 65
    {CH_13_OUT_CTRL_2, 0x0C}, // 66
    {CH_13_OUT_CTRL_7, 0x01}, // 67
    {CH_13_OUT_CTRL_8, 0x89} // 68
  };
  static bool isSim = Core::TesterBusIf::isSimMode();
    static std::pair<unsigned int, unsigned int> dfltSysref{12, 12};
}

WDSPHMCSupport &WDSPHMCSupport::reference() {
  static WDSPHMCSupport instance;
  return instance;
}

// ----------------------------------------------------------------------------
// Initialize the HMC7043 device (1 per instrument)
// ----------------------------------------------------------------------------
bool WDSPHMCSupport::Init(Core::HWContext& hwc) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPHMCSupport::Init", __FILE__, __LINE__, 0);
#endif
  Core::Register &reg(hwc.getRegister());

  // Please keep this comment about traceability of the information up to date.
  // Initialize clock buffer (HMC7043) as per date stamp 2020-01-22 11:56:13 for WDSP/D.
  // of pdeng.ltx.com/projects/swordfish/phase3-design/HW-Analog./HMC7043wdsp.xlsx

  for (Core::SlotRsrcIter slotIter(hwc.getResource());!slotIter.atEnd();++slotIter) { // Iterate across instruments in resource
    Core::Instrument &instr(slotIter.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
    
    // Step 1 : Issue Soft Reset
    reg.write(GLOBAL_SOFT_RESET_CTRL, GLOBAL_SOFT_RESET_CTRL_ASSERT_RESET); // Global soft reset assert
    reg.write(GLOBAL_SOFT_RESET_CTRL, GLOBAL_SOFT_RESET_CTRL_RELEASE_RESET); // Global soft reset release

    int slot = slotIter.getSlotId();
    reg.write(SEG_1_ADC_FINE_DELAY, getSysrefDly(slot).first); // Restore sysref alignment delays
    reg.write(SEG_2_ADC_FINE_DELAY, getSysrefDly(slot).second);
    // Step 2 : Turn On Outputs early to prevent clock balance, which wipe out
    // FIR coeffs
    // Step 3 disable unused outputs
      reg.write(CH_0_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 0 output control : disabled
      reg.write(CH_1_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 1 output control : disabled
      reg.write(CH_2_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 2 output control : disabled
      reg.write(CH_3_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 3 output control : disabled
      reg.write(CH_4_OUT_CTRL_0, HIGH_PERF_FPGA_CLK); // Ch 4 output control : high-performance clk for FPGA2, sync, no slip
      reg.write(CH_5_OUT_CTRL_0, SYSREF_OUTPUT); // Ch 5 output control : high-performance sysref for FPGA2, sync, no slip
      reg.write(CH_6_OUT_CTRL_0, HIGH_PERF_FPGA_CLK); // Ch 6 output control : high performance clk for FPGA1, sync, no slip
      reg.write(CH_7_OUT_CTRL_0, SYSREF_OUTPUT); // Ch 7 output control : high performance sysref for FPGA1, sync, no slip
      reg.write(CH_8_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 8 output control : disabled
      reg.write(CH_9_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 9 output control : disabled
      reg.write(CH_10_OUT_CTRL_0, ADC_CLK); // Ch 10 output control : high-performance ADC1 clk, no sync, no slip
      reg.write(CH_11_OUT_CTRL_0, SYSREF_OUTPUT); // Ch 11 output control : high-performance ADC1 sysref, sync, no slip
      reg.write(CH_12_OUT_CTRL_0, ADC_CLK); // Ch 12 output control : high-performance ADC2 clk, no sync, no slip
      reg.write(CH_13_OUT_CTRL_0, SYSREF_OUTPUT); // Ch 13 output control : high-performance ADC2 sysref, sync, no slip

    // Step 3 : Initialize registers
    //
    // Since the soft reset put all the registers back to their HMC defined default, we only need
    // to twiddle the registers that need to be different from their HMC defined default.
    reg.write(GLOBAL_REQUEST_MODE_CTRL, GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE); // Global request & mode control byte 0 : set high performance mode
    reg.write(GLOBAL_ENABLE_CTRL_0, GLOBAL_ENABLE_CTRL_0_SYSREF_ENTIMER); // Global enable control : no RF reseed since only 1 HMC7043 ; enable sysref timer by default
    reg.write(GLOBAL_ENABLE_CTRL_1, GLOBAL_ENABLE_CTRL_1_OUTPUT_CHAN);        // Global enable control : enable output channel pairs
    reg.write(CLK_IN_0_IN_BUFFER_CTRL, CLK_IN_0_IN_BUFFER_CTRL_BUFFER_ENABLE); // CLKIN0 input buffer control : not using RFSYNCIN
    reg.write(PULSE_GEN_CTRL, PULSE_GEN_CTRL_FOUR_PULSES); // Pulse generator control : 4 pulses
    reg.write(SYNC_CTRL, SYNC_CTRL_NO_EXT_SYNC); // SYNC control : no external SYNC
    reg.write(SYSREF_TIMER_CTRL_0, INIT_SYSREF_RATIO_LSB); // SYSREF timer control(LSB) : sample rate/3072
    reg.write(SYSREF_TIMER_CTRL_1, SYSREF_TIMER_CTRL_1_VAL); // SYSREF timer control(MSB) : sample rate/3072
    reg.write(CLK_IN_CTRL, CLK_IN_CTRL_DIV_BY_TWO_OFF); // Clock input control : no input divide by 2
    reg.write(BIAS_SETTINGS_LOW_POWER, BIAS_SETTINGS_LOW_POWER_SET); // Bias settings from table 40 of HMC7043 datasheet
    reg.write(BIAS_SETTINGS_HIGH_POWER, BIAS_SETTINGS_HIGH_POWER_SET); // Bias settings from table 40 of HMC7043 datasheet
    reg.write(CH_4_OUT_CTRL_1, INIT_FPGA_DIV_LSB); // Ch 4 output control : set FPGA2 clk freq (Flane/40=Fadc/8, need to change w/decimation)
    reg.write(CH_4_OUT_CTRL_2, INIT_FPGA_DIV_MSB); // Ch 4 output control : set FPGA2 clk freq (Flane/40=Fadc/8)
    reg.write(CH_4_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 4 output control : FPGA2 LVPECL clk
    reg.write(CH_5_OUT_CTRL_1, INIT_SYSREF_RATIO_LSB); // Ch 5 output control : set FPGA2 SYSREF freq (div 3072)
    reg.write(CH_5_OUT_CTRL_2, INIT_SYSREF_RATIO_MSB); // Ch 5 output control : set FPGA2 SYSREF freq (div 3072)
    reg.write(CH_5_OUT_CTRL_8, LVPECL_SYSREF); // Ch 5 output control : FPGA2 LVPECL sysref, force logic 0 when idle
    reg.write(CH_6_OUT_CTRL_1, INIT_FPGA_DIV_LSB); // Ch 6 output control : set FPGA1 clk freq (Flane/40=Fadc/8, need to change w/decimation)
    reg.write(CH_6_OUT_CTRL_2, INIT_FPGA_DIV_MSB); // Ch 6 output control : set FPGA1 clk freq (Flane/40=Fadc/8)
    reg.write(CH_6_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 6 output control : FPGA1 LVPECL clk
    reg.write(CH_7_OUT_CTRL_1, INIT_SYSREF_RATIO_LSB); // Ch 7 output control : set FPGA1 SYSREF freq (div 3072)
    reg.write(CH_7_OUT_CTRL_2, INIT_SYSREF_RATIO_MSB); // Ch 7 output control : set FPGA1 SYSREF freq (div 3072)
    reg.write(CH_7_OUT_CTRL_8, LVPECL_SYSREF); // Ch 7 output control : FPGA1 LVPECL sysref, force logic 0 when idle
    reg.write(CH_10_OUT_CTRL_1, DIV_RATIO_0); // Ch 10 output control : set to 0 to reduce sub-harmonic tones
    reg.write(CH_10_OUT_CTRL_7, UNDIVIDED_CLK); // Ch 10 output control : ADC1 select undivided clock
    reg.write(CH_10_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 10 output control : ADC1 LVPECL clk
    reg.write(CH_11_OUT_CTRL_1, INIT_SYSREF_RATIO_LSB); // Ch 11 output control : set ADC1 SYSREF freq (div 3072)
    reg.write(CH_11_OUT_CTRL_2, INIT_SYSREF_RATIO_MSB); // Ch 11 output control : set ADC1 SYSREF freq (div 3072)
    reg.write(CH_11_OUT_CTRL_7, ANALOG_DELAY); // Ch 11 output control : ADC1 enable analog delay adjust for ADC sysref
    reg.write(CH_11_OUT_CTRL_8, LVPECL_SYSREF); // Ch 11 output control : ADC1 LVPECL sysref, force logic 0 when idle
    reg.write(CH_12_OUT_CTRL_1, DIV_RATIO_0); // Ch 12 output control : ADC2 set to 0 to reduce sub-harmonic tones
    reg.write(CH_12_OUT_CTRL_7, UNDIVIDED_CLK); // Ch 12 output control : ADC2 ADC2 select undivided clock
    reg.write(CH_12_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 12 output control : ADC2 LVPECL clk
    reg.write(CH_13_OUT_CTRL_1, INIT_SYSREF_RATIO_LSB); // Ch 13 output control : set ADC2 SYSREF freq (div 3840)
    reg.write(CH_13_OUT_CTRL_2, INIT_SYSREF_RATIO_MSB); // Ch 13 output control : set ADC2 SYSREF freq (div 3840)
    reg.write(CH_13_OUT_CTRL_7, ANALOG_DELAY); // Ch 13 output control : ADC2 enable analog delay adjust for ADC sysref
    reg.write(CH_13_OUT_CTRL_8, LVPECL_SYSREF); // Ch 13 output control : ADC2 LVPECL sysref, force logic 0 when idle
    reg.write(CH_0_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 0 output control
    reg.write(CH_1_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 1 output control
    reg.write(CH_2_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 2 output control
    reg.write(CH_3_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 3 output control
    reg.write(CH_8_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 8 output control
    reg.write(CH_9_OUT_CTRL_0, DISABLED_OUTPUT); // Ch 9 output control
    reg.write(CH_0_OUT_CTRL_7, UNDIVIDED_CLK); // Ch 0 output control : select undivided clock
    reg.write(CH_1_OUT_CTRL_7, UNDIVIDED_CLK); // Ch 1 output control : select undivided clock
    reg.write(CH_2_OUT_CTRL_7, UNDIVIDED_CLK); // Ch 2 output control : select undivided clock
    reg.write(CH_3_OUT_CTRL_7, UNDIVIDED_CLK); // Ch 3 output control : select undivided clock
    reg.write(CH_8_OUT_CTRL_7, UNDIVIDED_CLK); // Ch 8 output control : select undivided clock
    reg.write(CH_9_OUT_CTRL_7, UNDIVIDED_CLK); // Ch 9 output control : select undivided clock
    reg.write(CH_0_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 0 output control : LVPECL clk
    reg.write(CH_1_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 1 output control : LVPECL clk
    reg.write(CH_2_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 2 output control : LVPECL clk
    reg.write(CH_3_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 3 output control : LVPECL clk
    reg.write(CH_8_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 8 output control : LVPECL clk
    reg.write(CH_9_OUT_CTRL_8, LVPECL_OUTPUT); // Ch 9 output control : LVPECL clk
    // Step 4 : Reseed Dividers
    reg.write(GLOBAL_REQUEST_MODE_CTRL, GLOBAL_REQUEST_MODE_CTRL_RESEED_HIGH_PERFORMANCE);
    reg.write(GLOBAL_REQUEST_MODE_CTRL, GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE); // Global request & mode control byte 0 : set high performance mode
  } // for Slot Itr
  return true;
}

#ifdef UNUSED_CODE
// ----------------------------------------------------------------------------
// Restart HMC7043 dividers.
// ----------------------------------------------------------------------------
bool WDSPHMCSupport::Reseed(Core::HWContext& hwc) const {
  Core::Register &reg(hwc.getRegister());

  for (Core::SlotRsrcIter slotIter(hwc.getResource());!slotIter.atEnd();++slotIter) { // Iterate across instruments in resource
    Core::Instrument &instr(slotIter.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
    reg.write(GLOBAL_ENABLE_CTRL_0, GLOBAL_ENABLE_CTRL_0_SYSREF_ENTIMER); // turn on sysref timer
    reg.write(GLOBAL_REQUEST_MODE_CTRL, GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE_RESTART_DIV); 
    reg.write(GLOBAL_REQUEST_MODE_CTRL, GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE); 
    reg.write(GLOBAL_REQUEST_MODE_CTRL, GLOBAL_REQUEST_MODE_CTRL_RESEED_HIGH_PERFORMANCE); // reseed request
    reg.write(GLOBAL_REQUEST_MODE_CTRL, GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE); // release request
    Cosmos::MicroSecDelay::wait(10000); // 7ms Delay required 
  }
  return true;
}
#endif // UNUSED_CODE

// ----------------------------------------------------------------------------
// Turn on Sysref timer
// ----------------------------------------------------------------------------
bool WDSPHMCSupport::EnableTimer(Core::HWContext& hwc) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPHMCSupport::EnableTimer", __FILE__, __LINE__, 0);
#endif
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter slotIter(hwc.getResource());!slotIter.atEnd();++slotIter) { // Iterate across instruments in resource
    Core::Instrument &instr(slotIter.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
    reg.write(GLOBAL_ENABLE_CTRL_0, GLOBAL_ENABLE_CTRL_0_SYSREF_ENTIMER); // turn on sysref timer
  }
  Cosmos::MicroSecDelay::wait(100); // 100us delay
  return true;
}

// ----------------------------------------------------------------------------
// Send sysref from HMC7043. Required to sync JESD
// ----------------------------------------------------------------------------
bool WDSPHMCSupport::SendSysrefPulse(Core::HWContext& hwc) const {
  //unsigned const FPGA_JESD_RESET = 0x004;
  Core::Register &reg(hwc.getRegister());

  for (Core::SlotRsrcIter slotIter(hwc.getResource());!slotIter.atEnd();++slotIter) { // Iterate across instruments in resource
    Core::Instrument &instr(slotIter.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
    reg.write(GLOBAL_REQUEST_MODE_CTRL, GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE_PULSE_SYSREF); 
    reg.write(GLOBAL_REQUEST_MODE_CTRL, GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE); 
    reg.write(GLOBAL_ENABLE_CTRL_0, GLOBAL_ENABLE_CTRL_0_SYSREF_ENTIMER_OFF); // turn off sysref timer
    //Cosmos::MicroSecDelay::wait(10000); // 7ms Delay required, TODO: Is this delay really required? 
  }
  return true;
}

// ----------------------------------------------------------------------------
// Update the FPGA Clk ratio for a change in decimation TODO:(In Construction...)
// ----------------------------------------------------------------------------
bool WDSPHMCSupport::ChangeDivRatios(Core::HWContext& hwc, uint16_t fpgaClkDiv, uint16_t sysrefClkDiv) const {
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segIter(hwc.getResource());!segIter.atEnd();++segIter) { // Iterate across segments in slot
    Core::Instrument &instr(segIter.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
    int segIdx(segIter.getFirstResourceItem().getInstrRelativeId() / MAX_RESOURCES_PER_SEGMENT);
    if (segIdx == 0) {
        reg.write(CH_6_OUT_CTRL_1, fpgaClkDiv); // Clock divider FPGA1
        reg.write(CH_11_OUT_CTRL_2, sysrefClkDiv); // SYSref ADC1
        reg.write(CH_7_OUT_CTRL_2, sysrefClkDiv); // SYSref FPGA1
        reg.write(SYSREF_TIMER_CTRL_1, sysrefClkDiv);  // Only set once per board; don't do again for seg2
    } else {
        reg.write(CH_4_OUT_CTRL_1, fpgaClkDiv); // Clock divider FPGA2
        reg.write(CH_13_OUT_CTRL_2, sysrefClkDiv); // SYSref ADC2
        reg.write(CH_5_OUT_CTRL_2, sysrefClkDiv); // SYSref FPGA2
    }
  }
  return true;
}

#ifdef UNUSED_CODE
// ----------------------------------------------------------------------------
// Update the Sysref Div ratio for a change in decimation
// ----------------------------------------------------------------------------
bool WDSPHMCSupport::UpdateSysrefDivRatio(Core::HWContext& hwc, uint16_t sysrefDivRatio) const {
  Core::Register &reg(hwc.getRegister());
  
  for (Core::SegmentRsrcIter segIter(hwc.getResource());!segIter.atEnd();++segIter) { // Iterate across segments in slot
    Core::Instrument &instr(segIter.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
    int segIdx(segIter.getFirstResourceItem().getInstrRelativeId() / MAX_RESOURCES_PER_SEGMENT);
    if (segIdx == 0) {
        reg.write(CH_11_OUT_CTRL_2, sysrefDivRatio); // SYSref ADC1
        reg.write(CH_7_OUT_CTRL_2, sysrefDivRatio); // SYSref FPGA1
        reg.write(SYSREF_TIMER_CTRL_1, sysrefDivRatio);  // Only set once per board; don't do again for seg2
    } else {
        reg.write(CH_13_OUT_CTRL_2, sysrefDivRatio); // SYSref ADC2
        reg.write(CH_5_OUT_CTRL_2, sysrefDivRatio); // SYSref FPGA2
    }
  }
  return true;
}

// ----------------------------------------------------------------------------
// Update the FPGA Clk ratio for a change in decimation
// ----------------------------------------------------------------------------
bool WDSPHMCSupport::UpdateFpgaClkDivRatio(Core::HWContext& hwc, uint16_t fpgaClkDivRatio) const {
  Core::Register &reg(hwc.getRegister());
  
  for (Core::SegmentRsrcIter segIter(hwc.getResource());!segIter.atEnd();++segIter) { // Iterate across segments in slot
    Core::Instrument &instr(segIter.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
    int segIdx(segIter.getFirstResourceItem().getInstrRelativeId() / MAX_RESOURCES_PER_SEGMENT);
    if (segIdx == 0) {
        reg.write(CH_6_OUT_CTRL_1, fpgaClkDivRatio); // Clock divider FPGA1
    } else {
        reg.write(CH_4_OUT_CTRL_1, fpgaClkDivRatio); // Clock divider FPGA2
    }
  }
  return true;
}
#endif // UNUSED_CODE

// ----------------------------------------------------------------------------
// Get the FPGA Clk Div ratio for the first resource in the context
// ----------------------------------------------------------------------------
bool WDSPHMCSupport::GetFpgaClkDivRatio(Core::HWContext& hwc, uint16_t& fpgaClkDivRatio) const {
  Core::Register &reg(hwc.getRegister());
  Core::SegmentRsrcIter segIter(hwc.getResource());
  Core::Instrument &instr(segIter.getInstrument());
  
  reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus")); // Set the Clock register bus from the instrument
  uint16_t regAddr;
  int segIdx(segIter.getFirstResourceItem().getInstrRelativeId() / MAX_RESOURCES_PER_SEGMENT);
  if (segIdx == 0) {
      regAddr = CH_6_OUT_CTRL_1; // Clock divider FPGA1
  } else {
      regAddr = CH_4_OUT_CTRL_1; // Clock divider FPGA2
  }
  fpgaClkDivRatio = reg.read(regAddr);
  return true;
}

// ----------------------------------------------------------------------------
// Verify the HMC registers are at the correct init state
// ----------------------------------------------------------------------------
bool WDSPHMCSupport::GetHmcIncorrectInitialHwRegStates(Core::HWContext &hwc, WDSPSupport::IncorrectClockHwStates &hmcHwState) const {
  Core::Register &reg(hwc.getRegister());
  bool testPassed(true);
  for (Core::SlotRsrcIter slotIter(hwc.getResource());!slotIter.atEnd();++slotIter) { // Iterate across instruments in resource
    Core::Instrument &instr(slotIter.getInstrument());
    std::vector<LTXC::WDSP_DIG::WDSPSupport::initVals> initData(expectData);
    if (isSim)
	{
	    initData[28].val =  0x00; // CH_1_OUT_CTRL_2
	    initData[31].val =  0x00; // CH_2_OUT_CTRL_1
	    initData[36].val =  0x00; // CH_3_OUT_CTRL_2
	}
    int slot = slotIter.getSlotId();
    for (std::vector<WDSPSupport::initVals>::iterator it = initData.begin() ; it != initData.end(); ++it){
      reg.setRegisterBus(instr.getRegisterBusByName("DigClkBus"));
      unsigned int readVal = reg.read((*it).addr) & 0xff;
      if (readVal != (*it).val){
        hmcHwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("HMC", slot, "DIGCLKBUS", (*it).addr, readVal, (*it).val));
        testPassed = false;
      }
    }
  }
  return testPassed;
}

// ----------------------------------------------------------------------------
// Routines to set and get the sysref clock delay
// ----------------------------------------------------------------------------
std::pair<unsigned int, unsigned int> WDSPHMCSupport::getSysrefDly(const unsigned int slot) const {
    sysrefDly::const_iterator iter = sysrefMap.find(slot);
    if (iter == sysrefMap.end())
	return dfltSysref; // If no slot data yet, then just return some default values
    return iter -> second;
}

void WDSPHMCSupport::setSysrefDly(const unsigned int slot, const std::pair<unsigned int, unsigned int> &factors) {
    sysrefMap[slot] = factors; // Save delay values per slot. Create new element or overwrite existing.
}
