//-----------------------------------------------------------------------------------------------------
// WDSPDDSSupport.cpp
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
 *   WDSP/D DDS Support Module
*/

//-----------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------
#include "WDSPDDSSupport.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
#include "Profiler/Region_Timer.hxx"
#endif

using namespace LTXC;
using WDSP_DIG::WDSPDDSSupport;

namespace {
  bool waitFor(Core::HWContext &hwc, unsigned int &rdata, int func, unsigned int mdat, bool isZero) {
    Core::Register &reg(hwc.getRegister());
    bool tout(false);
    int trys(2);
    while(trys > 0) {
      rdata = reg.read(func);
      unsigned int ldat(mdat & ((isZero) ? rdata : ~rdata));
      if (ldat == 0) return true; // Wait condition met.
      if (!tout) {
        tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
        if (!tout) Cosmos::MicroSecDelay::wait(25); // Do a hard wait between polls.
      }
      else --trys;
    }
    return false;       // Timeout.
  }

  bool ddsWait(Core::HWContext &hwc) {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
    Region_Timer rt("WDSPDDSSupport::ddsWait", __FILE__, __LINE__, 0);
#endif
    Core::Register &reg(hwc.getRegister());
    using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.
    hwc.usDelay() |= reg.getTag(250).get(); // Use a 250us time-out delay
    unsigned int rdata(0);
    if (!waitFor(hwc, rdata, CLK_DDS_CSR_Kayak, (CLK_DDS_CSR_Kayak_BUSY), true)) {
      std::cout<<"**WDSP/D-DDS Busy error: CLK_DDS_CSR=0x"<<std::hex<<rdata<<std::dec<<" (";
      std::cout<<" BUSY";
      std::cout<<" )"<<std::endl;
      return false;
    }
    hwc.usDelay() = 0; // Clear remaining timeout.
    return true;
  }

  bool waitSailStatus(Core::Register &reg, const std::string &statItem, Core::HwStatus::Condition cmplStat, int timeout) {
    if (Core::TesterBusIf().isSimMode())
      return true;
    Core::HwStatus::ItemPtr busy(reg.getStatusItem(statItem).get());
    Core::HwStatus::TagPtr busyTag = reg.getTag(50).get();
    busyTag->append(Core::HwStatus::Event(busy, cmplStat), timeout); 
    reg.waitForTag(busyTag);
    return busy->isClear();
  }

  typedef union {
    Cosmos::ulong64 whole;
    unsigned short i[4];
  } ddsSplitter;

  int const _ddsResetDly = 20000;
  Cosmos::ulong64 const maxFTW = 1ll << 48; // Number of tuning word bits
  double const measFreqCntMidpoint = ((8191 / 2.0) + 0.5);  // 4096
  double const measFreqCntFactor = 8.0;
  unsigned int const winSizeMin(2), winSizeMax(254);
  unsigned int const digDivisor = 16;
  unsigned long long const clk1074 = 1 << 30;
  // DIG formula is FTW=(( 2^48)/( 2^30 Hz*16))* DIG_desired Hz)
  unsigned int const digFactor = maxFTW/(clk1074 * digDivisor);
}

const WDSPDDSSupport &WDSPDDSSupport::reference() {
  static WDSPDDSSupport instance;
  return instance;
}

bool WDSPDDSSupport::writeTuningWord(Core::HWContext &hwc, WDSPDDSSupport::wdspDDSTypes ddsType, Cosmos::ulong64 tuningWord) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPDDSSupport::writeTuningWord", __FILE__, __LINE__, 0);
#endif
  if (ddsType != digDDS) {
    return false;
  }
  Core::Register &reg(hwc.getRegister());
  using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.
  unsigned int rdata;
  reg.write(CLK_DIG_FREQ_Kayak, (int)(calcFrequency(ddsType, tuningWord)/100.0e+6) | CLK_DIG_FREQ_Kayak_VAL_WE); //| CLK_DIG_FREQ_Kayak_GAIN_ZERO_WE);
  unsigned int settleDly(reg.read(CLK_DDS_SETTLE_Kayak & CLK_DDS_SETTLE_Kayak_TIME));
  if (settleDly == 0)
    settleDly = 1024;
  hwc.usDelay() |= reg.getTag(settleDly+25).get();
  if (!waitFor(hwc, rdata, KAYAK_STATUS_Kayak, KAYAK_STATUS_Kayak_DIG_CLK_BUSY, true)) {
    std::cout<<"**WDSP/D-DDS Busy error: KAYAK_STATUS=0x"<<std::hex<<rdata<<std::dec<<" (";
    std::cout<<" BUSY";
    std::cout<<" )"<<std::endl;
    return false;
  }
  ddsSplitter splitter;
  splitter.whole = tuningWord;
  reg.write(CLK_DDS_CSR_Kayak, (int)ddsType | CLK_DDS_CSR_Kayak_DDS_SEL_WE); // First select which DDS to talk to
  reg.write(CLK_DDS_DATA0_Kayak, splitter.i[0]); // Write the frequency tuning word, 16 bits at a time.
  reg.write(CLK_DDS_DATA1_Kayak, splitter.i[1]);
  reg.write(CLK_DDS_DATA2_Kayak, splitter.i[2]);
  reg.write(CLK_DDS_DATA3_Kayak, splitter.i[3]);
  //reg.write(CLK_DIG_FREQ_Kayak, CLK_DIG_FREQ_Kayak_GAIN_ZERO | CLK_DIG_FREQ_Kayak_GAIN_ZERO_WE);
  //reg.write(CLK_DIG_CTRL_Kayak, CLK_DIG_CTRL_Kayak_SPEEDUP | CLK_DIG_CTRL_Kayak_SPEEDUP_WE);
  reg.write(CLK_DDS_INS_Kayak, (CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW_WE | (0x14 << CLK_DDS_INS_Kayak_INST_OFFSET))); // Set tuning word instruction
  if (!ddsWait(hwc))        // Wait for Shifter Busy.
    return false;

  //reg.write(CLK_DIG_CTRL_Kayak, CLK_DIG_CTRL_Kayak_SPEEDUP_WE);
  return true;
}

// calcTuningWord. Given the desired DDS type and frequency, calculate the tuning word to program
Cosmos::ulong64 WDSPDDSSupport::calcTuningWord(wdspDDSTypes ddsType, double frequency) const {
  if (ddsType == digDDS)
    return frequency * digFactor;
  else
    return 0x2625a000000; // Default clk1074 tuning word
}

// calcFrequency. Given the desired DDS type and tuning word, calculate frequency
double WDSPDDSSupport::calcFrequency(wdspDDSTypes ddsType, Cosmos::ulong64 tuningWord) const {
  if (ddsType == digDDS)
    return tuningWord/digFactor;
  else
    return 1073741824.0; // Default clk1074 frequency
}

// programDds. Program the desired DDS frequency on the instrument(s) specified in the resource pushed on the HWContext
WDSPDDSSupport::wdspDDSErr WDSPDDSSupport::programDds(Core::HWContext &hwc, wdspDDSTypes ddsType, double frequency) const {
  if (ddsType != digDDS)
    return ddsUnsupp;
  if (frequency < digDdsMin || frequency > digDdsMax)
    return ddsRange;
  Core::Register &reg(hwc.getRegister());
  Cosmos::ulong64 tuningWord(calcTuningWord(ddsType, frequency));
  for (Core::SlotRsrcIter iIter(hwc.getResource());!iIter.atEnd();++iIter) { // Iterate across instruments in resource
    Core::Instrument &instr(iIter.getInstrument());
    Core::InstrumentModule &kayakModule(instr.getModule("Kayak"));
    if (!kayakModule.isAlive(hwc, 0)) continue; // on DMDx we could get here before Kayak FPGA load
    reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument
    if (!writeTuningWord(hwc, ddsType, tuningWord))
      return ddsTimeout;
  }
  return ddsSuccess;
}

// programDds. Program the desired DDS tuning word on the instrument(s) specified in the resource pushed on the HWContext
WDSPDDSSupport::wdspDDSErr WDSPDDSSupport::programDds(Core::HWContext &hwc, wdspDDSTypes ddsType, Cosmos::ulong64 tuningWord) const {
  if (ddsType != digDDS)
    return ddsUnsupp;
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter iIter(hwc.getResource());!iIter.atEnd();++iIter) {
    Core::Instrument &instr(iIter.getInstrument());
    Core::InstrumentModule &kayakModule(instr.getModule("Kayak"));
    if (!kayakModule.isAlive(hwc, 0)) continue; // on DMDx we could get here before Kayak FPGA load
    reg.setRegisterBus(instr.getRegisterBusByName("Kayak"));
    if (!writeTuningWord(hwc, ddsType, tuningWord))
      return ddsTimeout;
  }
  return ddsSuccess;
}

// getTuningWord. Read and return the current tuning word value programmed on the DDS from the first instrument in the resource.
WDSPDDSSupport::wdspDDSErr WDSPDDSSupport::getTuningWord(Core::HWContext &hwc, wdspDDSTypes ddsType, Cosmos::ulong64 &tuningWord) const {
  Core::Register &reg(hwc.getRegister());
  Core::SlotRsrcIter iIter(hwc.getResource());

  ddsSplitter splitter;
  splitter.whole = 0ll;
  if (!iIter.atEnd()) { // Use only first instrument in resource. Others are ignored
    Core::Instrument &instr(iIter.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("Kayak"));
    using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.
    reg.write(CLK_DDS_CSR_Kayak, (int)ddsType | CLK_DDS_CSR_Kayak_DDS_SEL_WE); // Select the desired DDS
    reg.write(CLK_DDS_INS_Kayak, (CLK_DDS_INS_Kayak_RW_WE | CLK_DDS_INS_Kayak_RW | // Issue read instruction
          CLK_DDS_INS_Kayak_INST_WE | (0x14 << CLK_DDS_INS_Kayak_INST_OFFSET)));
    if (!ddsWait(hwc))
      return ddsTimeout;
    splitter.i[0] = reg.read(CLK_DDS_DATA0_Kayak);
    splitter.i[1] = reg.read(CLK_DDS_DATA1_Kayak);
    splitter.i[2] = reg.read(CLK_DDS_DATA2_Kayak);
    splitter.i[3] = reg.read(CLK_DDS_DATA3_Kayak);
  }
  tuningWord = splitter.whole;
  return ddsSuccess;
}

// getFrequency. Read and return the current frequency programmed on the DDS from the first instrument in the resource.
WDSPDDSSupport::wdspDDSErr WDSPDDSSupport::getFrequency(Core::HWContext &hwc, wdspDDSTypes ddsType, double &frequency) const {
  Cosmos::ulong64 tuningWord;
  WDSPDDSSupport::wdspDDSErr rc(getTuningWord(hwc, ddsType, tuningWord));
  if ( ddsSuccess == rc )
    frequency = calcFrequency(ddsType, tuningWord);
  return rc;
}

// measFreqCounter. Measure the frequency using the built-in counter
// freq is both input and output, the value when called specifies the expected frequency. The actual measured frequency is
// written back into freq. This allows the routine to select the most appropriate sample window for the expected measurement.
// Note that because the measured frequency is 1/8th of the actual, the result may differ from ideal due to rounding.
WDSPDDSSupport::wdspDDSErr WDSPDDSSupport::measFreqCounter(Core::HWContext &hwc, wdspDDSTypes ddsType, double &freq,
                 unsigned int &windowSize, unsigned int &sampleCount) const {
  if (ddsType != digDDS)
    return ddsUnsupp;
  if (freq < digDdsMin || freq > digDdsMax)
    return ddsRange;
  Core::Register &reg(hwc.getRegister());
  Core::SegmentRsrcIter segIter(hwc.getResource());
  if (!segIter.atEnd()) { // Use only first segment in resource. Others are ignored
    windowSize = measFreqCntMidpoint / ((freq / measFreqCntFactor) * windowLSB); // Frequency being counted is 1/8th. Try to get as close to readback mid-point as possible.
    unsigned int rdata;
    reg.setRegisterBus(segIter.getRegisterBus());
    using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
    reg.write(DIG_JESD_CLK_FREQ, (windowSize << DIG_JESD_CLK_FREQ_WINDOW_OFFSET) | DIG_JESD_CLK_FREQ_WINDOW_WE
          | DIG_JESD_CLK_FREQ_CLK_DET | DIG_JESD_CLK_FREQ_CNT_EN | DIG_JESD_CLK_FREQ_CNT_OVF); // Program count window, clear detect and overflow bits, and start
    if (!waitSailStatus(reg, "DIG_CLK_FREQ_BUSY", Core::HwStatus::IsClear, 1000)) {
      rdata = reg.read(DIG_JESD_CLK_FREQ);
      std::cout<<"**WDSP/D-JESD COUNTER Busy error: DIG_JESD_CLK_FREQ=0x"<<std::hex<<rdata<<std::dec<<" (";
      std::cout<<" BUSY";
      std::cout<<" )"<<std::endl;
      return ddsTimeout;
    }
    rdata = reg.read(DIG_JESD_CLK_FREQ);
    sampleCount = (rdata & DIG_JESD_CLK_FREQ_CNT_RB) >> DIG_JESD_CLK_FREQ_CNT_RB_OFFSET;
    if (rdata & DIG_JESD_CLK_FREQ_CNT_OVF)
      return ddsOverflow;
    freq = (sampleCount / (windowSize * windowLSB)) * measFreqCntFactor;
  }
  return ddsSuccess;
}

// measFreqCounter. Measure the frequency using the built-in counter
// This is different from above as it takes the actual measure window value to use. Primarily used for DCV
WDSPDDSSupport::wdspDDSErr WDSPDDSSupport::measFreqCounter(Core::HWContext &hwc, wdspDDSTypes ddsType, 
                 unsigned int windowSize, unsigned int &sampleCount) const {
  if (ddsType != digDDS)
    return ddsUnsupp;
  if (windowSize < winSizeMin || windowSize > winSizeMax)
    return ddsRange;
  Core::Register &reg(hwc.getRegister());
  Core::SegmentRsrcIter segIter(hwc.getResource());
  if (!segIter.atEnd()) { // Use only first segment in resource. Others are ignored
    unsigned int rdata;
    reg.setRegisterBus(segIter.getRegisterBus());
    using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
    reg.write(DIG_JESD_CLK_FREQ, (windowSize << DIG_JESD_CLK_FREQ_WINDOW_OFFSET) | DIG_JESD_CLK_FREQ_WINDOW_WE
          | DIG_JESD_CLK_FREQ_CLK_DET | DIG_JESD_CLK_FREQ_CNT_EN | DIG_JESD_CLK_FREQ_CNT_OVF); // Program count window, clear detect and overflow bits, and start
    if (!waitSailStatus(reg, "DIG_CLK_FREQ_BUSY", Core::HwStatus::IsClear, 1000)) {
      rdata = reg.read(DIG_JESD_CLK_FREQ);
      std::cout<<"**WDSP/D-JESD COUNTER Busy error: DIG_JESD_CLK_FREQ=0x"<<std::hex<<rdata<<std::dec<<" (";
      std::cout<<" BUSY";
      std::cout<<" )"<<std::endl;
      return ddsTimeout;
    }
    rdata = reg.read(DIG_JESD_CLK_FREQ);
    if (rdata & DIG_JESD_CLK_FREQ_CNT_OVF)
      return ddsOverflow;
    sampleCount = (rdata & DIG_JESD_CLK_FREQ_CNT_RB) >> DIG_JESD_CLK_FREQ_CNT_RB_OFFSET;
  }
  return ddsSuccess;
}
