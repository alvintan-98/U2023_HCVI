//-----------------------------------------------------------------------------------------------------
// WDSPADCSupport.cpp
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
 *   WDSP/D ADC Support Module
*/

//-----------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------
#include "ADCRegisters.h"
#include "WDSPADCSupport.h"
#include "WDSPHMCSupport.h"
#include "WDSPJESDSupport.h"
#include "WDSPConfigSupport.h"
#include "WDSPSupport.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
#include "Profiler/Region_Timer.hxx"
#endif
#include <iomanip>
#include <math.h>

using namespace LTXC;
using WDSP_DIG::WDSPADCSupport;

namespace {

  static constexpr double ftwMultiplier(1LL << 48);
  static constexpr double NCO_FREQ_LSB(1.0 / ftwMultiplier);
  static constexpr double NCO_FREQ_FACTOR(0.5);  // +-50% of the converter rate
  static constexpr uint64_t NCO_FTW_MASK((1LL << 48)-1);  // 48 bits, 0xffffffffffff

  const double Int48ToDouble(const uint64_t &hexval) {
    double myval = 0.0;
    if ( (hexval >> 47) & 0x1 ) {
      // we are dealing with a negative number
      myval = double(double((hexval ^ NCO_FTW_MASK) + 1LL) * -1.0);
    } else {
      myval = double(hexval);
    }
    //std::cout << "hexval = 0x" << std::setw(12) << std::setfill('0') << std::hex << hexval << std::dec << " myval = " << myval << std::endl;
    return myval;
  }

  static constexpr double FIR_COEFF_LSB(1.0 / (1 << 15));

  const int doubleToInt(const double &val) {
    int myval;
    if ( val < 0 ) {
      myval = (1 << 16) + (val*(1 << 15)+0.5);
      if (myval >= 0x10000)
        myval = 0;
    } else {
      myval = val*(1 << 15)+0.5;
    }
    //std::cout << "val = " << val << " myval = " << myval << std::endl;
    return myval;
  }

  const double intToDouble(const int &hexval) {
    double myval = 0.0;
    if ( (hexval >> 15) & 0x1 ) {
      myval = double(double(hexval - (1 << 16))/double(1 << 15));
    } else {
      myval = double(double(hexval)/double(1 << 15));
    }
    //std::cout << "hexval = " << hexval << " myval = " << myval << std::endl;
    return myval;
  }
  
  // Define the Chip Decimation Ratio to be programmed to the ADC (Addr.
  // 0x201), from given Block_1_Decimation
  std::map<int,int> const chipDecRatio = { {1, 0},   {2, 1},   {3, 8},   {4, 2},
                                           {5, 5},   {6, 9},   {8, 3},   {10, 6},
                                           {12, 10}, {15, 7},  {16, 4},  {20, 13},
                                           {24, 11}, {30, 14}, {40, 15}, {48, 12}  };

  std::map<int,int> const sysrefSetup = { {0x00, -27}, {0x01, -26}, {0x02, -25}, {0x03, -24},
                                          {0x04, -23}, {0x05, -22}, {0x06, -21}, {0x07, -20},
                                          {0x08, -12}, {0x18, -11}, {0x28, -10}, {0x38,  -9},
                                          {0x48,  -8}, {0x58,  -7}, {0x68,  -6}, {0x78,  -5},
                                          {0x88,  -4}, {0x89,  -3}, {0x8a,  -2}, {0x8b,  -1},
                                          {0x8c,   0}, {0x8d,   1}, {0x8e,   2}, {0x8f,   3},
                                          {0x80,  11}, {0x90,  20}, {0xa0,  21}, {0xb0,  22},
                                          {0xc0,  23}, {0xd0,  24}, {0xe0,  25}, {0xf0,  26}  };

  static bool isSim = Core::TesterBusIf::isSimMode();
  double spiWait(isSim ? 1 : 10000); // wait 10 ms on HW
  std::vector<LTXC::WDSP_DIG::WDSPSupport::initVals> expectData = {{CHIP_MODE, INIT_CHIP_MODE},
                                                                   {CHIP_DECIMATION_MODE, INIT_CHIP_DECIMATION_MODE},
                                                                   {SYSREF_CTRL_1, INIT_SYSREF_CTRL_1},
                                                                   {SYSREF_CTRL_2, INIT_SYSREF_CTRL_2},
                                                                   {DDC_SYNC_CTRL, INIT_DDC_SYNC_CTRL},
                                                                   {DDC_0_CTRL, INIT_DDC_0_CTRL},
                                                                   {DDC_1_CTRL, INIT_DDC_1_CTRL},
                                                                   {PLL_CTRL, INIT_PLL_CTRL},
                                                                   {JESD_LANES, INIT_JESD_LANES},
                                                                   {JESD_FRAMES, INIT_JESD_FRAMES},
                                                                   {JESD_M, INIT_JESD_M},
                                                                   {JESD_LINK_CONTROL_1, JESD_LINK_CONTROL_PWR_UP},
                                                                   {CHIP_PIN_CONTROL_1, INIT_CHIP_PIN_CONTROL_1},
                                                                   {XFER_FIR_COEFF, INIT_XFER_FIR_COEFF},
                                                                   {OUT_OVERRANGE_CLEAR, INIT_OUT_OVERRANGE_CLEAR} };

  std::vector<LTXC::WDSP_DIG::WDSPSupport::initVals> expectDataPerChan = {{IN_FULL_SCALE_LOCAL, INIT_IN_FULL_SCALE_LOCAL},
                                                                   {FIR_FILT_CTRL, FIR_FILT_CTRL_BYPASS},
                                                                   {FIR_FILT_X_COEFF_FIRST, INIT_FIR_FILT_X_COEFF_0},
                                                                   {FIR_FILT_X_COEFF_FIRST+1, INIT_FIR_FILT_X_COEFF_1},
                                                                   {FAST_DETECT_CONTROL_LOCAL, INIT_FAST_DETECT_CONTROL_LOCAL},
                                                                   {FAST_DETECT_UP_LSB_LOCAL, INIT_FAST_DETECT_UP_LSB_LOCAL},
                                                                   {FAST_DETECT_UP_MSB_LOCAL, INIT_FAST_DETECT_UP_MSB_LOCAL},
                                                                   {FAST_DETECT_LOW_LSB_LOCAL, INIT_FAST_DETECT_LOW_LSB_LOCAL},
                                                                   {FAST_DETECT_LOW_MSB_LOCAL, INIT_FAST_DETECT_LOW_MSB_LOCAL},
                                                                   {FAST_DETECT_DWELL_LSB_LOCAL, INIT_FAST_DETECT_DWELL_LSB_LOCAL} };

  std::vector<LTXC::WDSP_DIG::WDSPSupport::initVals> expectData_1817 = {{JESD_LANE_ASSIGN_1, JESD_LANE_ASSIGN_1_1817},
                                                                        {JESD_LANE_ASSIGN_2, JESD_LANE_ASSIGN_2_1817},
                                                                        {JESD_LANE_ASSIGN_3, JESD_LANE_ASSIGN_3_1817},
                                                                        {JESD_LANE_ASSIGN_4, JESD_LANE_ASSIGN_4_1817} };

}

const WDSPADCSupport &WDSPADCSupport::reference() {
  static WDSPADCSupport instance;
  return instance;
}

// ----------------------------------------------------------------------------
// Initialize the ADC
// ----------------------------------------------------------------------------
bool WDSPADCSupport::Init(Core::HWContext& hwc) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPADCSupport::Init", __FILE__, __LINE__, 0);
#endif

  // Please keep this comment about traceability of the information up to date.
  // See Peter Ho's spreadsheet WDSP/D AD9689 ADC design info as per date stamp 2020-02-12 19:43:58 
  // of http://pdeng.ltx.com/projects/swordfish/phase3-design/HW-Analog./WDSPD_AD9689_design_info.xlsx

  Core::Register &reg(hwc.getRegister());
  const Core::Resource &rsrc(hwc.getResource());
  bool initSuccess(true);

  // Step 1
  const WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());
  initSuccess = hmcRef.Init(hwc); // init HMC

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));

    // Step 2
    reg.write(SPI_SOFT_RESET, RESET_SPI_VALUE); // Soft reset SPI

    // Step 3
    Cosmos::MicroSecDelay::wait(spiWait); // Wait 10ms

    // Step 4
    reg.write(CHIP_MODE, INIT_CHIP_MODE); // Full BW mode, no DDC

    // Step 5
    reg.write(CHIP_DECIMATION_MODE, INIT_CHIP_DECIMATION_MODE); // Chip decimation = 1

    // Step 6
    reg.write(JESD_LINK_CONTROL_1, JESD_LINK_CONTROL_PWR_DOWN); // Pwr down JESD link

    // Step 7
    reg.write(SYSREF_CTRL_1, INIT_SYSREF_CTRL_1); // Don't set N-Shot to avoid capturing sysref during startup
    reg.write(SYSREF_CTRL_2, INIT_SYSREF_CTRL_2); // Skip 3 SYSREFs
    reg.write(DDC_SYNC_CTRL, INIT_DDC_SYNC_CTRL); // Enable NCO sync (w/sysref)
    reg.write(DDC_0_CTRL, INIT_DDC_0_CTRL); // Real input, 0dB gain, no NCO, cmplx-to-real off
    reg.write(DDC_1_CTRL, INIT_DDC_1_CTRL); // Real input, 0dB gain, no NCO, cmplx-to-real off
    reg.write(PLL_CTRL, INIT_PLL_CTRL); // Set lane rate to 6.75-13.5 Gbps
    reg.write(JESD_LANES, INIT_JESD_LANES); // Enable srcambling, L=8
    reg.write(JESD_FRAMES, INIT_JESD_FRAMES); //octets/frame F=2
    reg.write(JESD_M, INIT_JESD_M); // Converters/link M=2
    reg.write(SERDOUT_DATA_INVERT, SERDOUT_DATA_INVERT_VAL); // JESD SERDES invert

    // As needed, configure the JESD Logical Lane Assignments
    // - The JESD lanes assignments on the WDSP-1817, WDSPx-1847 are reversed due to board routing accomodations
    if (( 0 == instr.getName().compare("WDSP") ) || ( 0 == instr.getName().compare("PHX_WDSP") )) {
      reg.write(JESD_LANE_ASSIGN_1, JESD_LANE_ASSIGN_1_1817);
      reg.write(JESD_LANE_ASSIGN_2, JESD_LANE_ASSIGN_2_1817);
      reg.write(JESD_LANE_ASSIGN_3, JESD_LANE_ASSIGN_3_1817);
      reg.write(JESD_LANE_ASSIGN_4, JESD_LANE_ASSIGN_4_1817);
    }

    // Step 8
    // Skip wait to allow FIR filter to pwr up because FIR coeffs are
    // programmed later

    // Step 9
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    reg.write(SPI_CONFIG_B, DPATH_SOFT_RESET_VAL); // Datapath soft reset

    // Step 10
    reg.write(JESD_LINK_CONTROL_1, JESD_LINK_CONTROL_PWR_UP); // Pwr up JESD link

    // Step 11
    // Skip wait since polling PLL lock in ResyncJesd()

    // Step 12
    reg.write(PLL_STARTUP_CTRL, INIT_JESD_RESET_0); // Reset JESD
    reg.write(PLL_STARTUP_CTRL, INIT_JESD_RESET_1); // Reset JESD

    // Step 13
    reg.write(PLL_CAL, INIT_PLL_RESET_0); // Reset PLL
    reg.write(PLL_CAL, INIT_PLL_RESET_1); // Reset PLL
    reg.write(PLL_CAL, INIT_PLL_RESET_2); // Reset PLL

    // Step 14
    // Skip wait to allow PLL to lock, since LOL is cleared later

    // Step 15
    reg.write(CHIP_PIN_CONTROL_1, INIT_CHIP_PIN_CONTROL_1); // Select fast detect for GPIO outputs
    // Following registers are per channel
    for (Core::RsrcItemIter itemItr(*segItr); !itemItr.atEnd(); ++itemItr) {
      std::string adcRsrcName, adcRegbusName;
      WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      reg.write(IN_FULL_SCALE_LOCAL, INIT_IN_FULL_SCALE_LOCAL); // Set 2.04V (max) input range
      // The DC Offset correction takes between 50mS to 100mS to settle after a
      // converter frequency change. This feature will no longer be supported
      // for WDSP.
      //reg.write(DC_OFF_CAL_CTRL_1_LOCAL, INIT_DC_OFF_CAL_CTRL_1_LOCAL);
      //reg.write(DC_OFF_CAL_CTRL_2_LOCAL, INIT_DC_OFF_CAL_CTRL_2_LOCAL);
      reg.write(FAST_DETECT_CONTROL_LOCAL, INIT_FAST_DETECT_CONTROL_LOCAL);
      reg.write(FAST_DETECT_UP_LSB_LOCAL, INIT_FAST_DETECT_UP_LSB_LOCAL);
      reg.write(FAST_DETECT_UP_MSB_LOCAL, INIT_FAST_DETECT_UP_MSB_LOCAL);
      reg.write(FAST_DETECT_LOW_LSB_LOCAL, INIT_FAST_DETECT_LOW_LSB_LOCAL);
      reg.write(FAST_DETECT_LOW_MSB_LOCAL, INIT_FAST_DETECT_LOW_MSB_LOCAL);
      reg.write(FAST_DETECT_DWELL_LSB_LOCAL, INIT_FAST_DETECT_DWELL_LSB_LOCAL);
    }
  } // End SegmentRsrcIter

  // Step 16
  const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
  initSuccess &= jesdRef.Init(hwc); // Init jesd

  // Step 17
  initSuccess &= jesdRef.SyncJesd(hwc); // Send sysref pulses, adj ADC sysref setup/hold, CGS, ILA

  // Step 18
  // sysref alignment

  // Step 19
  // Writing to hidden register prevents FIR Filters from getting wiped away after first Sysref 
  // following a HMC reset.
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    reg.write(FIR_FILT_PWR_UPDOWN, INIT_FIR_FILT_PWR_UPDOWN_0);
    reg.write(FIR_FILT_PWR_UPDOWN, INIT_FIR_FILT_PWR_UPDOWN_1);
    reg.write(FIR_FILT_PWR_UPDOWN, INIT_FIR_FILT_PWR_UPDOWN_2);
    reg.write(FIR_FILT_PWR_UPDOWN, INIT_FIR_FILT_PWR_UPDOWN_3);
  } // End SegmentRsrcIter

  // Step 20/21
  wdspFirCoefficientErr firResult = SetFirFilterDefaults(hwc); 
  if (firResult == FirSuccess) {
    initSuccess &= true;
  }
  else {
    initSuccess &= false;
  }
  bool bypassEnable(true);
  firResult = SetFirFilterBypass(hwc, bypassEnable);
  if (firResult == FirSuccess) {
    initSuccess &= true;
  }
  else {
    initSuccess &= false;
  }

  // Step 22
  initSuccess &= ClearAdcPllLol(hwc);
  // Clear Adc overrange bits
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    reg.write(OUT_OVERRANGE_CLEAR, OUT_OVERRANGE_CLEAR_SET_CLEAR);
    reg.write(OUT_OVERRANGE_CLEAR, OUT_OVERRANGE_CLEAR_UNSET_CLEAR);
  }

  // Set ADC DATA invert on second channel of each WDSP Slice
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    uint16_t dataInvert((1 & WDSPConfigSupport::getDspRelChannelId(itemItr->getFirstResourceItem())) ? 0 : 1);
    using namespace WDSP_DIG::SEG1::SAIL;
    //std::cout << "Setting ADC_DATA_INVERT control for " << (*itemItr) << " to " << dataInvert << std::endl;
    reg.setResource(itemItr.getFirstResourceItem());
    reg.write(DIG_CONTROL, DIG_CONTROL_ADC_DATA_INVERT_WE | ((dataInvert) << DIG_CONTROL_ADC_DATA_INVERT_OFFSET));
  }

  return initSuccess;
}

// ----------------------------------------------------------------------------
// Resets the internal Adc JESD
// ----------------------------------------------------------------------------
bool WDSPADCSupport::ResetAdcJesd(Core::HWContext& hwc) const {
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter rsrcItr(hwc.getResource()); !rsrcItr.atEnd(); ++rsrcItr) {
    Core::Instrument &instr(rsrcItr.getInstrument());
    int slot = rsrcItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    reg.write(PLL_STARTUP_CTRL, INIT_JESD_RESET_0);
    reg.write(PLL_STARTUP_CTRL, INIT_JESD_RESET_1);
    reg.write(PLL_CAL, INIT_PLL_RESET_0);
    reg.write(PLL_CAL, INIT_PLL_RESET_1);
    reg.write(PLL_CAL, INIT_PLL_RESET_2);
  }
  return true;
}

// ----------------------------------------------------------------------------
// Clear Adc PLL LOL
// ----------------------------------------------------------------------------
bool WDSPADCSupport::ClearAdcPllLol(Core::HWContext& hwc) const {
  Core::Register &reg(hwc.getRegister());

  unsigned lolClear(0);
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    reg.write(PLL_LOL, PLL_LOL_VAL_0);
    reg.write(PLL_LOL, PLL_LOL_VAL_1);
    lolClear |= (reg.read(PLL_STAT) & 0x8); // Make sure PLL loss of lock bit is cleared
  }
  if ((lolClear & 0x8) != 0)
    return false;
  return true;
}

#ifdef UNUSED_CODE
// ----------------------------------------------------------------------------
// 0 = 6.75-13.5Gbps
// 1 = 3.375-6.75Gbps
// 3 = 13.5-16Gbps (Not currently supported)
// 5 = 1.6875-3.375Gbps
//
// ----------------------------------------------------------------------------
bool WDSPADCSupport::UpdateSamplingClkFreq(Core::HWContext& hwc, uint32_t SLR) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());

  for (Core::SegmentRsrcIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    Core::Instrument &instr(rsrcItr.getInstrument());
    int slot = rsrcItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    // Pwr down Jesd
    unsigned int newVal = 0x1;
    unsigned int oldVal = reg.read(JESD_LINK_CONTROL_1);
    unsigned int clearedVal = oldVal & ~(0x1); // Clear bit 0
    newVal = ((newVal & 0x1)) | clearedVal; // Set bits 0
    reg.write(JESD_LINK_CONTROL_1, newVal);

    reg.write(PLL_CTRL, SLR << 4); // Bits [7:4], set lane rate
    reg.write(JESD_LINK_CONTROL_1, clearedVal); // Pwr up Jesd
    Cosmos::MicroSecDelay::wait(spiWait); // Wait 10ms
  }
  ResetAdcJesd(hwc);
  const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
  jesdRef.SyncJesd(hwc);
  return true;
}
#endif // UNUSED_CODE

// ----------------------------------------------------------------------------
// Program the ADC to run JESD test mode patterns
// ----------------------------------------------------------------------------
bool WDSPADCSupport::SetAdcTestMode(Core::HWContext &hwc, wdspAdcTestMode testMode, const uint8_t* userTestData) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());

  bool status(true);
  bool flushFIFO(false);

  for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    //Core::Instrument &instr(rsrcItr.getInstrument());
    int slot = rsrcItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    //reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));

    // If needed, Write userTestData to Adc registers 0x551-0x558
    // Do this before actually changing the test mode so that the desired userTestData is in place before the test mode takes effect.
    // Otherwise, a mixture of old and new user test data might be generated when the test mode is set
    // (until all the user test data has been programmed).
    // If userTestData is NULL, it is not an error. It means the preexisting
    // user test data in the device's registers will not be changed.
    if ( userTestData != NULL ) {
      unsigned int addr = ADC_TEST_MODE_USER_PATTERN;
      for(int idx(0); idx < 8; ++idx, ++addr)
        reg.write(addr, userTestData[idx]);
    }

    // Set the requested test mode which will immediately cause the ADC to start producing the requested data.
    // That is once the command transits the ADC SPI BUS FIFO in the Sailboat FPGA and makes it to the ADC device.
    reg.write(ADC_TEST_MODE_CONTROL_LOCAL, testMode);
    flushFIFO = true;
  }

  if ( flushFIFO ) {
    // Effective with Sprint 8, the ADC regbus object does not wait for ADC SPI BUSY to deassert before performing
    // a write to the SPI BUS. This permits "streaming" of writes to the ADC and thus improved performance. As a consequence,
    // we need to make certain the writes to the ADC have actually completed before being truely ready to start a capture.
    // This can be accomplished by polling for SAIL_STATUS.DIG SPI BUSY to be false or performing a read from the ADC which won't complete
    // until the previously posted writes to the ADC SPI BUS FIFO have been processed. This is done on the last ADC processed since
    // it should be the last one to finish processing its queued commands.
    uint8_t newTestMode(reg.read(ADC_TEST_MODE_CONTROL_LOCAL));
    status = (newTestMode == testMode);
  }
  return status;
}

// ----------------------------------------------------------------------------
// Program the Nco test mode to force input samples to 0.999 
// ----------------------------------------------------------------------------
bool WDSPADCSupport::SetDdcTestMode(Core::HWContext &hwc, bool enable, bool isAdc6dBGain, uint32_t &prevVal) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  bool status(true);

  for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    //Core::Instrument &instr(rsrcItr.getInstrument());
    unsigned int ddcCtrlAddr(0);    
    int slot = rsrcItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));    
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    //reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));

    if (chan & 1) { // Chan 1 or 3
      ddcCtrlAddr =  DDC_0_CTRL;
    } 
    else { // Chan 2 or 4
      ddcCtrlAddr =  DDC_1_CTRL;
    }

    unsigned int newVal(0x30);  // DDC IF mode to test mode
    prevVal = reg.read(ddcCtrlAddr);
    if (enable) {
      // Read, modify, write DDC0/DDC1 test mode and 6dB gain
      unsigned int clearedVal = prevVal & ~((DDC_CTRL_WIDTH << DDC_MODE_OFFSET) | DDC_6DB_GAIN_SELECT);
      unsigned int writeVal = (newVal & (DDC_CTRL_WIDTH << DDC_MODE_OFFSET)) | (isAdc6dBGain ? DDC_6DB_GAIN_SELECT : 0) | clearedVal;
      //std::cout << "In WDSPADCSupport::SetDdcTestMode(), writeVal = 0x" << std::hex << writeVal << std::dec << std::endl;
      reg.write(ddcCtrlAddr, writeVal);
    }
    else {
      unsigned int writeVal =  prevVal & ~(newVal); // disable DDC     
      reg.write(ddcCtrlAddr, writeVal);
    }
  }

  return status;  // FIXME: Have a more useful return status that isn't always true
}

// ----------------------------------------------------------------------------
// Programs the Adc decimation settings based on the information from
// Clk_Subsystem_Info.
// ----------------------------------------------------------------------------
WDSPADCSupport::wdspDecimationErr WDSPADCSupport::SetDecimation(Core::HWContext& hwc, const Clk_Subsystem_Info& csi) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPADCSupport::SetDecimation", __FILE__, __LINE__, 0);
#endif
  Core::Register &reg(hwc.getRegister());
  const WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());
  const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
  bool noTimeout(true);
  bool syncCheck(true);

  // Decimation must be coupled for both Adcs, so segment Itr is appropriate
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));

    reg.write(JESD_LINK_CONTROL_1, JESD_LINK_CONTROL_PWR_DOWN); // Pwr down JESD link

    unsigned int newVal = csi.adc.Chip_Mode;
    unsigned int oldVal = reg.read(CHIP_MODE);
    unsigned int clearedVal = oldVal & ~(0xf); // Clear bits [0:3]
    newVal = ((newVal & 0xf)) | clearedVal; // Set bits [0:3]
    reg.write(CHIP_MODE, newVal);

    auto fitr(chipDecRatio.find(csi.adc.Chip_Decimation_Ratio));
    reg.write(CHIP_DECIMATION_MODE, (fitr != chipDecRatio.end() ? fitr->second : 0));

    // Check if the ADC 6dB gain should be enabled.
    bool isAdc6dBGain(false);
    bool isFpga2xGain(false);
    GetGainControl(csi.adc.Block1_Decimation, csi.sail.Block2_Decimation,
                   (csi.captureType == wdsp_complex), csi.isSweptS, isAdc6dBGain, isFpga2xGain); 

    // If csi.adc.DDC0_Decimation_Rate_Sel1 is 7 then need to program 
    // DDC_0_INPUT_SELECT and DDC_1_INPUT_SELECT first to Sel2 value.
    // Then program DDC_0_CTRL and DDC_1_CTRL to prevent going thru an invalid decimation.
    // if csi.adc.DDC0_Decimation_Rate_Sel1 is not 7 then
    // DDC_0_INPUT_SELECT and DDC_1_INPUT_SELECT are not used and do not change.

    newVal = csi.adc.DDC0_Decimation_Rate_Sel1;
    if ((newVal & 0x7) == 0x7) {
      reg.write(DDC_0_INPUT_SELECT, csi.adc.DDC0_Decimation_Rate_Sel2); // 0x311
    }
    oldVal = reg.read(DDC_0_CTRL);
    clearedVal = oldVal & ~(0x7 | DDC_6DB_GAIN_SELECT); // Clear bits [0:2] and 6dB Gain
    newVal = ((newVal & 0x7)) | (isAdc6dBGain ? DDC_6DB_GAIN_SELECT : 0) | clearedVal; // Set bits [0:2] and 6dB gain if enabled
    reg.write(DDC_0_CTRL, newVal); // 0x310

    newVal = csi.adc.DDC1_Decimation_Rate_Sel1;
    if ((newVal & 0x7) == 0x7) {
      reg.write(DDC_1_INPUT_SELECT, csi.adc.DDC1_Decimation_Rate_Sel2); // 0x331
    } 
    oldVal = reg.read(DDC_1_CTRL);
    clearedVal = oldVal & ~(0x7 | DDC_6DB_GAIN_SELECT); // Clear bits [0:2] and 6dB Gain
    newVal = ((newVal & 0x7)) | (isAdc6dBGain ? DDC_6DB_GAIN_SELECT : 0) | clearedVal; // Set bits [0:2] and 6dB gain if enabled
    reg.write(DDC_1_CTRL, newVal); // 0x330

    newVal = csi.adc.DDC2_Decimation_Rate_Sel1;
    if ((newVal & 0x7) == 0x7) {
      reg.write(DDC_2_INPUT_SELECT, csi.adc.DDC2_Decimation_Rate_Sel2); // 0x351
    }
    oldVal = reg.read(DDC_2_CTRL);
    clearedVal = oldVal & ~(0x7); // Clear bits [0:2]
    newVal = ((newVal & 0x7)) | clearedVal; // Set bits [0:2]
    reg.write(DDC_2_CTRL, newVal); // 0x350

    newVal = csi.adc.DDC3_Decimation_Rate_Sel1;
    if ((newVal & 0x7) == 0x7) {
      reg.write(DDC_3_INPUT_SELECT, csi.adc.DDC3_Decimation_Rate_Sel2); // 0x371
    }
    oldVal = reg.read(DDC_3_CTRL);
    clearedVal = oldVal & ~(0x7); // Clear bits [0:2]
    newVal = ((newVal & 0x7)) | clearedVal; // Set bits [0:2]
    reg.write(DDC_3_CTRL, newVal); // 0x370

    // Set # of lanes
    newVal = csi.adc.L - 1;
    oldVal = reg.read(JESD_LANES);
    clearedVal = oldVal & ~(0xf); // Clear bits [0:4]
    newVal = ((newVal & 0xf)) | clearedVal; // Set bits [0:4]
    reg.write(JESD_LANES, newVal);

    reg.write(JESD_M, csi.adc.M - 1); // Set # of converters
    reg.write(JESD_FRAMES, csi.adc.F - 1); // Set Octets per frame
    reg.write(PLL_CTRL, csi.adc.SLR << 4); // Bits [7:4], set lane rate

    reg.write(JESD_LINK_CONTROL_1, JESD_LINK_CONTROL_PWR_UP); // Pwr up JESD link
  }

  noTimeout &= ResetAdcJesd(hwc);
  noTimeout &= hmcRef.ChangeDivRatios(hwc, csi.hmc.fpgaClkDiv, csi.hmc.sysrefClkDiv);
  noTimeout &= jesdRef.UpdateJesdSettings(hwc, csi);
  syncCheck &= jesdRef.SyncJesd(hwc);
  noTimeout &= ClearAdcPllLol(hwc);

  if (noTimeout && syncCheck)
    return Success;
  else if (!syncCheck && noTimeout)
    return LinkStateBad;
  else if (syncCheck && !noTimeout)
    return Timeout;
  return ErrUnknownState; 
}

// ----------------------------------------------------------------------------
// Programs the Adc decimation settings based on the information from
// Clk_Subsystem_Info.
// Only to be called if change decimation is called within the same group.
// Group 1: 2,4,8,16 (QPLL1)
// Group 2: 3,6,12
// Group 3: 4,8,16 (QPLL0)
// Group 4: 10
// ----------------------------------------------------------------------------
WDSPADCSupport::wdspDecimationErr WDSPADCSupport::SetDecimationWithinGroup(Core::HWContext& hwc, const Clk_Subsystem_Info& csi) const {
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));

    // Check if the ADC 6dB gain should be enabled.
    bool isAdc6dBGain(false);
    bool isFpga2xGain(false);
    GetGainControl(csi.adc.Block1_Decimation, csi.sail.Block2_Decimation,
                   (wdsp_complex == csi.captureType), csi.isSweptS, isAdc6dBGain, isFpga2xGain); 

    // If csi.adc.DDC0_Decimation_Rate_Sel1 is 7 then need to program 
    // DDC_0_INPUT_SELECT and DDC_1_INPUT_SELECT first to Sel2 value.
    // Then program DDC_0_CTRL and DDC_1_CTRL to prevent going thru an invalid decimation.
    // if csi.adc.DDC0_Decimation_Rate_Sel1 is not 7 then
    // DDC_0_INPUT_SELECT and DDC_1_INPUT_SELECT are not used and do not change.

    unsigned int newVal = csi.adc.DDC0_Decimation_Rate_Sel1;
    if ((newVal & 0x7) == 0x7) {
      reg.write(DDC_0_INPUT_SELECT, csi.adc.DDC0_Decimation_Rate_Sel2);
    }
    unsigned int oldVal = reg.read(DDC_0_CTRL);
    unsigned int clearedVal = oldVal & ~(0x7 | DDC_6DB_GAIN_SELECT); // Clear bits [0:2] and 6dB Gain
    newVal = ((newVal & 0x7)) | (isAdc6dBGain ? DDC_6DB_GAIN_SELECT : 0) | clearedVal; // Set bits [0:2]] and 6dB gain if enabled
    reg.write(DDC_0_CTRL, newVal);

    newVal = csi.adc.DDC1_Decimation_Rate_Sel1;
    if ((newVal & 0x7) == 0x7) {
      reg.write(DDC_1_INPUT_SELECT, csi.adc.DDC1_Decimation_Rate_Sel2);
    }
    oldVal = reg.read(DDC_1_CTRL);
    clearedVal = oldVal & ~(0x7 | DDC_6DB_GAIN_SELECT); // Clear bits [0:2] and 6dB Gain
    newVal = ((newVal & 0x7)) | (isAdc6dBGain ? DDC_6DB_GAIN_SELECT : 0) | clearedVal; // Set bits [0:2]] and 6dB gain if enabled
    reg.write(DDC_1_CTRL, newVal);
  }

  return Success;
}

// ----------------------------------------------------------------------------
// Enable/Disable NCO and program NCO ftw
// DDC0 is for Converter A (Chan 1 A/B or 3 A/B)
// DDC1 is for Converter B (Chan 2 A/B or 4 A/B)
// ----------------------------------------------------------------------------
WDSPADCSupport::wdspNCOErr WDSPADCSupport::SetNcoFreq(Core::HWContext& hwc, bool enable, bool isAdc6dBGain, double ncoFreq, double convRate) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());

  for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    WDSPADCSupport::wdspNCOErr result = SetNcoFreq(reg, *rsrcItr, enable, isAdc6dBGain, ncoFreq, convRate);
    if (result != ncoSuccess)
      return result;
  }
  return ncoSuccess;
 }

// ----------------------------------------------------------------------------
// Enable/Disable NCO and program NCO ftw
// DDC0 is for Converter A (Chan 1 A/B or 3 A/B)
// DDC1 is for Converter B (Chan 2 A/B or 4 A/B)
// ----------------------------------------------------------------------------
WDSPADCSupport::wdspNCOErr WDSPADCSupport::SetNcoFreq(Core::Register &reg, const Core::Resource &rsrc, bool enable, bool isAdc6dBGain, double ncoFreq, double convRate) const 
{
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPADCSupport::SetNcoFreq", __FILE__, __LINE__, 0);
#endif
  // Core::Register &reg(hwc.getRegister());
  // Core::Resource rsrc(hwc.getResource());
  uint64_t ftw(0);

  if ( enable ) {
#if 0
    // The unaliased NCO supported frequency range is (-convRate/2) <= ncoFreq <= ((convRate/2) - 1LSB)
    double ncoTerm(convRate * NCO_FREQ_FACTOR);
    double const lsb(convRate * NCO_FREQ_LSB);
    double minValidNcoFreq(ncoTerm * -1.0);
    double const maxValidNcoFreq(ncoTerm - (lsb/2.0));

    std::cout << "minValidNcoFreq = " << std::setprecision(12) << minValidNcoFreq
              << "; ncoFreq(Requested) = " << ncoFreq
              << "; maxValidNcoFreq = " << maxValidNcoFreq
              << "; convRate = " << convRate
              << "; ncoTerm = " << ncoTerm
              << "; LSB(Hz) = " << lsb
              << std::endl;
#endif

    ConvNcoFreqToFtw(ncoFreq, convRate, ftw);
  }

  unsigned int newVal = (enable ? 0x0 :0x10);  // DDC IF mode

  unsigned int ddcCtrlAddr(0);
  unsigned int ddcFtwAddr(0);

  int slot = rsrc.getSlotId();
  std::string adcRsrcName, adcRegbusName;
  int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrc.getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
  Core::Resource adcRsrc(adcRsrcName);
  reg.setResource(adcRsrc);
  if (chan & 1) { // Chan 1 or 3
    ddcCtrlAddr =  DDC_0_CTRL;
    ddcFtwAddr = DDC_0_PHASE_INCREMENT;
  } else { // Chan 2 or 4
    ddcCtrlAddr =  DDC_1_CTRL;
    ddcFtwAddr = DDC_1_PHASE_INCREMENT;
  }

  // Read, modify, write DDC0/DDC1 IF mode and 6dB gain

  unsigned int oldVal(0);
  oldVal = reg.read(ddcCtrlAddr);
  unsigned int clearedVal = oldVal & ~((DDC_CTRL_WIDTH << DDC_MODE_OFFSET) | DDC_6DB_GAIN_SELECT);
  unsigned int writeVal = (newVal & (DDC_CTRL_WIDTH << DDC_MODE_OFFSET)) | (isAdc6dBGain ? DDC_6DB_GAIN_SELECT : 0) | clearedVal;
  reg.write(ddcCtrlAddr, writeVal);
 
  // TODO : Determine if order of updating the FTW vs the mode/gain is important
  if (enable) {
    int shift(0);
    int splitVal(0);
    for ( int addr(0); addr < 6; ++addr ) {
      splitVal = (ftw >> shift) & 0xff; // Split into 1 byte increments
      reg.write(ddcFtwAddr, splitVal);
      //std::cout << "Split val = 0x" << std::setw(2) << std::setfill('0') << std::hex << splitVal << " at addr = 0x " << ddcFtwAddr << std::dec << std::endl;
      ++ddcFtwAddr;
      shift += 8;
    }
  }

  return ncoSuccess;
}

// ----------------------------------------------------------------------------
// Program the NCO ftw
// ----------------------------------------------------------------------------
WDSPADCSupport::wdspNCOErr WDSPADCSupport::SetNcoFtw(Core::HWContext& hwc, bool isAdc6dBGain, uint64_t ftw) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());

  if ( NCO_FTW_MASK < ftw )
    return ncoFtwUnsupp;

  for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    wdspNCOErr result = SetNcoFtw(reg, rsrc, isAdc6dBGain, ftw);
    if (result != ncoSuccess)
      return result;
  }
  return ncoSuccess;
 }

// ----------------------------------------------------------------------------
// Program the NCO ftw
// ----------------------------------------------------------------------------
WDSPADCSupport::wdspNCOErr WDSPADCSupport::SetNcoFtw(Core::Register &reg, const Core::Resource &rsrc, bool isAdc6dBGain, uint64_t ftw) const 
{
  // Core::Register &reg(hwc.getRegister());
  //  Core::Resource rsrc(hwc.getResource());

  if ( NCO_FTW_MASK < ftw )
    return ncoFtwUnsupp;

  unsigned int const newVal = 0x40;  // Enable DDC

  unsigned int ddcCtrlAddr(0);
  unsigned int ddcFtwAddr(0);

  int slot = rsrc.getSlotId();
  std::string adcRsrcName, adcRegbusName;
  int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrc.getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
  Core::Resource adcRsrc(adcRsrcName);
  reg.setResource(adcRsrc);
  //reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
  if (chan & 2) { // Chan 1 or 3
    ddcCtrlAddr =  DDC_0_CTRL;
    ddcFtwAddr = DDC_0_PHASE_INCREMENT;
  } else { // Chan 2 or 4
    ddcCtrlAddr =  DDC_1_CTRL;
    ddcFtwAddr = DDC_1_PHASE_INCREMENT;
  }

  // TODO : Determine if order of updating the FTW vs the mode/gain is important

  // Read and modify write DDC0/DDC1 IF mode and 6dB gain
  unsigned int oldVal = reg.read(ddcCtrlAddr);
  unsigned int clearedVal = oldVal & ~((DDC_CTRL_WIDTH << DDC_MODE_OFFSET) | DDC_6DB_GAIN_SELECT);
  unsigned int writeVal = (newVal & (DDC_CTRL_WIDTH << DDC_MODE_OFFSET)) | (isAdc6dBGain ? DDC_6DB_GAIN_SELECT : 0) | clearedVal;
  reg.write(ddcCtrlAddr, writeVal);

  int shift(0);
  int splitVal(0);
  for ( int addr(0); addr < 6; ++addr ) {
    splitVal = (ftw >> shift) & 0xff; // Split into 1 byte increments
    reg.write(ddcFtwAddr, splitVal);
    //std::cout << "Split val = 0x" << std::setw(2) << std::setfill('0') << std::hex << splitVal << " at addr = 0x " << ddcFtwAddr << std::dec << std::endl;
    ++ddcFtwAddr;
    shift += 8;
  }

  return ncoSuccess;
}

// ----------------------------------------------------------------------------
// Get the programmed NCO ftw
// This will only perform a read from a single resource passed into the hwc.
// The caller is responsible for iterating over multiple resources if required.
// ----------------------------------------------------------------------------
void WDSPADCSupport::GetNcoFtw(Core::HWContext& hwc, uint64_t& ftw) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  unsigned int ddcFtwAddr(0);

  int slot = rsrc.getSlotId();
  std::string adcRsrcName, adcRegbusName;
  int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrc.getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
  Core::Resource adcRsrc(adcRsrcName);
  reg.setResource(adcRsrc);
  if (chan & 1) { // Chan 1 or 3
    ddcFtwAddr = DDC_0_PHASE_INCREMENT;
  } else { // Chan 2 or 4
    ddcFtwAddr = DDC_1_PHASE_INCREMENT;
  }

  ftw = 0;
  for ( int addr(0); addr < 6; ++addr ) {
    uint64_t readVal = reg.read(ddcFtwAddr) & 0xff;
    ftw = ftw | (readVal << (addr * 8));
    ++ddcFtwAddr;
  }
}

// ----------------------------------------------------------------------------
// FIR Filter Coefficient Methods.
// ----------------------------------------------------------------------------
WDSPADCSupport::wdspFirCoefficientErr WDSPADCSupport::SetFirFilterBypass(Core::HWContext& hwc, bool enable) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPADCSupport::SetFirFilterBypass", __FILE__, __LINE__, 0);
#endif
  wdspFirCoefficientErr result(FirSuccess);
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  unsigned const value(enable ? FIR_FILT_CTRL_BYPASS : INIT_FIR_FILT_CTRL); // Set FIR filter to bypass or tap48
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    reg.write(FIR_FILT_CTRL, value);    
  }
  return result;
}

// ----------------------------------------------------------------------------
// FIR Filters get wiped out if the clock amplitude drops below a certain
// threshold. This method should be called after any converter rate change, or
// calls to SyncJesd()/ResyncJesd().
// ----------------------------------------------------------------------------
WDSPADCSupport::wdspFirCoefficientErr WDSPADCSupport::SetFirFilterDefaults(Core::HWContext& hwc) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPADCSupport::SetFirFilterDefaults", __FILE__, __LINE__, 0);
#endif
  wdspFirCoefficientErr result(FirSuccess);
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  // FIR Filters get wiped away after first Sysref following a HMC reset, so
  // programmed after sysref call in SyncJesd(). They are per Channel registers.
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);

    unsigned addr = FIR_FILT_X_COEFF_FIRST;
    // need to init the first 2 addr to set FIR filter coefficient 0 to ~1
    reg.write(addr++, INIT_FIR_FILT_X_COEFF_0);
    reg.write(addr++, INIT_FIR_FILT_X_COEFF_1);
    // set the rest of the coefficient values to 0
    for ( ; addr <= FIR_FILT_X_COEFF_LAST; ++addr ) {
      reg.write(addr,   0);
    }
    for ( addr = FIR_FILT_Y_COEFF_FIRST; addr <= FIR_FILT_Y_COEFF_LAST; ++addr ) {
      reg.write(addr,   0);
    }
  }

  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    unsigned saveCtrl(reg.read(FIR_FILT_CTRL)); 
    if (saveCtrl == FIR_FILT_CTRL_BYPASS)
      reg.write(FIR_FILT_CTRL, INIT_FIR_FILT_CTRL);        // need to disable bypass to transfer coeffs     
    reg.write(XFER_FIR_COEFF, XFER_FIR_COEFF_SYNC_XFER);   // Transfer FIR filter coeffs (self-clearing)
    if (saveCtrl == FIR_FILT_CTRL_BYPASS)
      reg.write(FIR_FILT_CTRL, saveCtrl);       
  }

  // Verify FIR Coeffs complete transfer
  bool retry(!isSim);
  int retryCount(isSim ? 1 : 10);
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    for ( int count(0); count < retryCount; ++count ) {
      unsigned int val = reg.read(XFER_FIR_COEFF);
      if ( (val & 0x1) != 0 ) {
        Cosmos::MicroSecDelay::wait(100); // Wait 100 us
      } else {
        retry = false;
        break;
      }
    }
    if (retry) {
      std::cout << "WDSP/D Error: In WDSPADCSupport::SetFirFilterDefaults(), FIR Coeffs failed to complete transfer" << std::endl;
      result = FailedFirTransfer;
      return result;
    }
  }
  return result;
}

WDSPADCSupport::wdspFirCoefficientErr WDSPADCSupport::SetFirFilterCoefficients(Core::HWContext& hwc, const std::vector<double> &coeffs, std::string &error) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPADCSupport::SetFirFilterCoefficients", __FILE__, __LINE__, 0);
#endif
  //static constexpr double NEGATIVE_1_FIR_COEFF_LSB(-1.0 / (1 << 15));
  wdspFirCoefficientErr result(FirSuccess);
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  std::stringstream pinError;
  // FIR Filters get wiped away after first Sysref following a HMC reset, so
  // programmed after sysref call in SyncJesd(). They are per Channel registers.
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    int index = 0;
    for ( unsigned addr = FIR_FILT_X_COEFF_FIRST; addr < FIR_FILT_X_COEFF_LAST; addr += 2 ) {
      double val = double(coeffs[index++]);
      int data = doubleToInt(val); // coeffs[index++]);
      if ( ((val < -FIR_COEFF_LSB) && (static_cast<uint32_t>(data) < 0x8000)) ||
           ((val > 0.0) && (static_cast<uint32_t>(data) > 0x7FFF)) ) {
        std::cout << "** Invalid FIR Coeff[" << (index-1) << "] val = " << val << ", data = " << data << ", hexval = 0x" << std::setw(8) << std::setfill('0') << std::hex << data << std::dec << std::endl << std::endl;
        pinError << "Resource \'" << adcRsrcName << "\'"
                 << " has invalid fir coefficients value = " << val << " at index = " << index - 1 << ".";
        error = pinError.str();
        result = InvalidFirCoeff;
        return result;
      }
      reg.write(addr, data & 0xFF);
      reg.write(addr+1, (data >> 8) & 0xFF);
    }
    for ( unsigned addr = FIR_FILT_Y_COEFF_FIRST; addr < FIR_FILT_Y_COEFF_LAST; addr += 2 ) {
      double val = double(coeffs[index++]);
      int data = doubleToInt(val); // coeffs[index++]);
      if ( ((val < -FIR_COEFF_LSB) && (static_cast<uint32_t>(data) < 0x8000)) ||
           ((val > 0.0) && (static_cast<uint32_t>(data) > 0x7FFF)) ) {
        std::cout << "** Invalid FIR Coeff[" << (index-1) << "] val = " << val << ", data = " << data << ", hexval = 0x" << std::setw(8) << std::setfill('0') << std::hex << data << std::dec << std::endl << std::endl;
        pinError << "Resource \'" << adcRsrcName << "\'"
                 << " has invalid fir coefficients value = " << val << " at index = " << index - 1 << ".";
        error = pinError.str();
        result = InvalidFirCoeff;
        return result;
      }
      reg.write(addr, data & 0xFF);
      reg.write(addr+1, (data >> 8) & 0xFF);
    }
  }

  // Transfer FIR filter coeffs (self-clearing)
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    unsigned saveCtrl(reg.read(FIR_FILT_CTRL)); 
    if (saveCtrl == FIR_FILT_CTRL_BYPASS)
      reg.write(FIR_FILT_CTRL, INIT_FIR_FILT_CTRL);        // need to disable bypass to transfer coeffs     
    reg.write(XFER_FIR_COEFF, XFER_FIR_COEFF_SYNC_XFER); // Transfer FIR filter coeffs (self-clearing)
    if (saveCtrl == FIR_FILT_CTRL_BYPASS)
      reg.write(FIR_FILT_CTRL, saveCtrl);       
  }

  // Verify FIR Coeffs complete transfer
  bool retry(!isSim);
  int retryCount(isSim ? 1 : 10);
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    for ( int count(0); count < retryCount; ++count ) {
      unsigned int val = reg.read(XFER_FIR_COEFF);
      if ( (val & 0x1) != 0 ) {
        Cosmos::MicroSecDelay::wait(100); // Wait 100 us
      } else {
        retry = false;
        break;
      }
    }
    if (retry) {
      std::cout << "WDSP/D Error: In WDSPADCSupport::SetFirFilterCoefficients(), FIR Coeffs failed to complete transfer" << std::endl;
      result = FailedFirTransfer;
      return result;
    }
  }
  return result;
}

const std::vector<double> WDSPADCSupport::GetFirFilterCoefficients(Core::HWContext& hwc) const
{
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  // FIR Filters get wiped away after first Sysref following a HMC reset, so
  // programmed after sysref call in SyncJesd(). They are per Channel registers.
  std::vector<double> coeffs;

  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    for ( unsigned addr = FIR_FILT_X_COEFF_FIRST; addr < FIR_FILT_X_COEFF_LAST; addr += 2 ) {
      int data = reg.read(addr) | (reg.read(addr+1) << 8);
      coeffs.push_back(intToDouble(data));
    }
    for ( unsigned addr = FIR_FILT_Y_COEFF_FIRST; addr < FIR_FILT_Y_COEFF_LAST; addr += 2 ) {
      int data = reg.read(addr) | (reg.read(addr+1) << 8);
      coeffs.push_back(intToDouble(data));
    }
  }
  return coeffs;
}

#ifdef UNUSED_CODE
// ----------------------------------------------------------------------------
// Setting register 0xe00 and 0xe01 to 0 will clear the fir coefficients. 
// If a capture is performed with cleared coefficients, the captured data will
// be all 0.
// ----------------------------------------------------------------------------
WDSPADCSupport::wdspFirCoefficientErr WDSPADCSupport::ClearFirFilterCoefficients(Core::HWContext& hwc) const {
  wdspFirCoefficientErr result(FirSuccess);
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    unsigned addr = FIR_FILT_X_COEFF_FIRST;
    // need to init the first 2 addr to set FIR filter coefficient 0 to ~1
    reg.write(addr, 0);
    reg.write(++addr, 0);
  }
  
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    reg.write(XFER_FIR_COEFF, XFER_FIR_COEFF_SYNC_XFER); // Transfer FIR filter coeffs (self-clearing)
  }

    // Verify FIR Coeffs complete transfer
  bool retry(!isSim);
  int retryCount(isSim ? 1 : 10);
  for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
    int slot = itemItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    for ( int count(0); count < retryCount; ++count ) {
      unsigned int val = reg.read(XFER_FIR_COEFF);
      if ( (val & 0x1) != 0 ) {
        Cosmos::MicroSecDelay::wait(100); // Wait 100 us
      } else {
        retry = false;
        break;
      }
    }
    if (retry) {
      std::cout << "WDSP/D Error: In WDSPADCSupport::ClearFirFilterCoefficients(), FIR Coeffs failed to complete transfer" << std::endl;
      result = FailedFirTransfer;
      return result;
    }
  }
  return result;
}
#endif // UNUSED_CODE

// ----------------------------------------------------------------------------
// Enable/Disable the DDC test modes.
// enable = true : Enable patterns for selected DDC
// enable = true : Disable patterns for selected DDC
// ddc = 0 or 1 : Selected DDC
// ----------------------------------------------------------------------------
bool WDSPADCSupport::SetDdcTestEnable(Core::HWContext &hwc, bool enable, const int ddc) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  unsigned addr(0);
  unsigned val(0);
  val = (enable ? 0x5 : 0x0);
  if (ddc == 0)
    addr = DDC_0_TEST_ENABLE;
  else if (ddc == 1)
    addr = DDC_1_TEST_ENABLE;
  else {
    std::cout << "Error in WDSPADCSupport::SetDdcTestEnable(), valid DDCs are 0 or 1\n";
    return false;
  }

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    reg.write(addr, val);
  }

  return true;
}

// ----------------------------------------------------------------------------
// Convert desired NCO frequency to ftw to be programmed to the adc
// ----------------------------------------------------------------------------
bool WDSPADCSupport::ConvNcoFreqToFtw(double ncoFreq, double convRate, uint64_t& ftw) const {
  // This handles multiple Nyquist bands and maps them into: -convRate/2 <= ncoFreq <= (convRate/2 - 1 LSB)
  // ftw = (NCO Freq / Converter Rate) * (2^^48)
  uint64_t freq(round((ncoFreq / convRate) * ftwMultiplier));
  // only take lower 48 bits of data
  ftw = freq % (uint64_t)ftwMultiplier;
#if 0
  std::cout << "ConvNcoFreqToFtw() ncoFreq = " << ncoFreq << " freq = " << freq << " FTW = 0x"
            << std::setw(12) << std::setfill('0') << std::hex << ftw << std::dec << std::endl;
#endif
  return true;
}

// ----------------------------------------------------------------------------
// Convert ftw to NCO Frequency
// ----------------------------------------------------------------------------
bool WDSPADCSupport::ConvFtwToNcoFreq(uint64_t ftw, double convRate, double& ncoFreq) const {
  // NCO Freq = ftw / (2^^48) * Converter Rate
  double freq(Int48ToDouble(ftw));
  ncoFreq = double((freq * convRate) / ftwMultiplier);
#if 0
  std::cout << "ConvFtwToNcoFreq FTW = 0x" << std::setw(12) << std::setfill('0') << std::hex << ftw << std::dec
            << " freq = " << freq << " ncoFreq = " << std::setprecision(20) << std::fixed << ncoFreq << std::endl;
#endif
  return true;
}

// ----------------------------------------------------------------------------
//  Returns True if status is "ok" or "good" and returns False if
//  status is "bad" or unknown
// ----------------------------------------------------------------------------
bool WDSPADCSupport::GetSysrefSetupHoldStatus (Core::HWContext& hwc) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());

  // Please keep this comment about traceability of the information up to date.
  // See Peter Ho's spreadsheet WDSP/D AD9689 ADC design info as per date stamp 2020-02-12 19:43:58 
  // of http://pdeng.ltx.com/projects/swordfish/phase3-design/HW-Analog./WDSPD_AD9689_design_info.xlsx
  int slot = rsrc.getSlotId();
  std::string adcRsrcName, adcRegbusName;
  WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrc.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
  Core::Resource adcRsrc(adcRsrcName);
  reg.setResource(adcRsrc);
  unsigned int sysrefStatus(0);
  unsigned int setup(0);
  unsigned int hold(0);
  int sysrefScore(0);
  if (isSim) {
    // In sim, set to best setup/hold state
    setup = JESD_SETUP_HOLD_GOOD_VAL + 1;
    hold  = JESD_SETUP_HOLD_GOOD_VAL;
  } else {
    sysrefStatus = reg.read(SYSREF_SETUP_HOLD_ADR);
    setup = sysrefStatus & SYSREF_SETUP_HOLD_WIDTH;
    hold = (sysrefStatus >> SYSREF_HOLD_OFFSET) & SYSREF_SETUP_HOLD_WIDTH;

    auto fitr(sysrefSetup.find(sysrefStatus));
    if (fitr == sysrefSetup.end()) {
      sysrefScore = -50;
    } else {
      sysrefScore = fitr->second;
    }
    if (abs(sysrefScore) > 15) {
      std::cout << "WDSP/D Error: Sysref hold/setup violation.\n"
                << "Setup = 0x" << std::hex << setup << " Hold = 0x" << hold << std::dec << std::endl;
      return false;
    }
  }
  return true;
}

// ----------------------------------------------------------------------------
// Validates Init() by verifying the correct initialization values are written to Hw
// ----------------------------------------------------------------------------
bool WDSPADCSupport::GetAdcIncorrectInitialHwRegStates(Core::HWContext &hwc, WDSPSupport::IncorrectClockHwStates &adcHwState) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  bool testPassed(true);

  if (isSim) {
    expectData[2].val  =  INIT_SYSREF_CTRL_1_SIM_VAL; // {SYSREF_CTRL_1, INIT_SYSREF_CTRL_1} Autoclears bit 0 when sysref is received
    expectData[4].val  =  INIT_DDC_SYNC_CTRL_SIM_VAL; // {DDC_SYNC_CTRL, INIT_DDC_SYNC_CTRL} Autoclears bit 0 when sync is achieved
    expectData[13].val =  INIT_XFER_FIR_COEFF_SIM_VAL; // {XFER_FIR_COEFF, INIT_XFER_FIR_COEFF} Autoclears bit 0 when transfer is complete
  }

  // Check Per Segment Adc Registers
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    for ( std::vector<WDSPSupport::initVals>::iterator it = expectData.begin(); it != expectData.end(); ++it ) {
      unsigned int readVal = reg.read((*it).addr);
      if ( readVal != (*it).val ) {
        adcHwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("ADC", slot, adcRegbusName, (*it).addr, readVal, (*it).val));
        testPassed = false;
      }
    }
    //Check items specific to the WDSP-1817, WDSPx-1947
    if (( 0 == instr.getName().compare("WDSP") ) || ( 0 == instr.getName().compare("PHX_WDSP") )) {
      for ( std::vector<WDSPSupport::initVals>::iterator it = expectData_1817.begin(); it != expectData_1817.end(); ++it ) {
        unsigned int readVal = reg.read((*it).addr);
        if ( readVal != (*it).val ) {
          adcHwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("ADC", slot, adcRegbusName, (*it).addr, readVal, (*it).val));
          testPassed = false;
        }
      }
    }
  }

  // Check Per Channel Adc Registers
  for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    //Core::Instrument &instr(rsrcItr.getInstrument());
    int slot = rsrcItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    for ( std::vector<WDSPSupport::initVals>::iterator it = expectDataPerChan.begin(); it != expectDataPerChan.end(); ++it ) {
      unsigned int readVal = reg.read((*it).addr);
      if ( readVal != (*it).val ) {
        adcHwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("ADC", slot, adcRsrcName, (*it).addr, readVal, (*it).val));
        testPassed = false;
      }
    }
  }
  return testPassed;
}

// ----------------------------------------------------------------------------
// Will determine if ADC 6dB gain should be On and if FPGA 2x gain should be on.
// Based off of SPR 179767 GainControl.xlsx
// returns true if isAdc6dBGain and isFpga2xGain are valid, false otherwise.
// ----------------------------------------------------------------------------
bool WDSPADCSupport::GetGainControl(const unsigned adcDecimation, const unsigned fpgaDecimationNumBits,
                                    const bool isDDC, const bool isSweptS, bool &isAdc6dBGain, bool &isFpga2xGain) const {

  // ADC Dec=3  DDC On       FPGA Dec=1  isSweptS  ADC 6dB On  FPGA Gain_2x  comment
  // ---------  ----------  ----------  --------  ----------  ------------  -------
  //    T          T           T           F           F           T        decimation=3 w/NCO
  //    T          T           F           F           N/A         N/A      not valid state
  //    T          T           F(=4)       T           F           T        SweptS Test (FPGA NCO)
  //    T          T           F(!=4)      T           F           F        not a valid state
  //    T          F           T           F           F           F        decimation=3 no NCO
  //    T          F           F           F           N/A         N/A      not valid state
  //    F          T           T           F           T           F        decimation<=16 (but not 3) w/NCO
  //    F          T           F           F           F           T        decimation>16 w/NCO
  //    F          F           T           F           F           F        decimation<=16 (but not 3) no NCO (default)
  //    F          F           F           F           F           F        decimation>16 no NCO
 
  bool result(false);
  isAdc6dBGain = false;
  isFpga2xGain = false;
  if (adcDecimation == 3) {
    if (isDDC) {
      if (fpgaDecimationNumBits == 0) { // no fpga decimation
        isAdc6dBGain = false;
        isFpga2xGain = true;
        result = true;
      }
      else {
        if ((fpgaDecimationNumBits == 4) && (isSweptS)) { // Swept-S Testing
          isAdc6dBGain = false;
          isFpga2xGain = true;
          result = true;
        }
      }
    }
    else { // nco off
      if (fpgaDecimationNumBits == 0) { // no fpga decimation
        isAdc6dBGain = false;
        isFpga2xGain = false;
        result = true;
      }
    }
  }
  else { // adcDecimation != 3
    if (isDDC) {
      if (fpgaDecimationNumBits == 0) { // no fpga decimation
        isAdc6dBGain = true;
        isFpga2xGain = false;
        result = true;
      }
      else { // fpga decimation
        isAdc6dBGain = false;
        isFpga2xGain = true;
        result = true;
      }
    }
    else { // nco off
        isAdc6dBGain = false;
        isFpga2xGain = false;
        result = true;
    }
  }
  return result;
}
