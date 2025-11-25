/*************************************************************************\
* (c) Copyright 2019-2020      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/

// This unit test tests all the functionality of the WDSP/D DDS support functionality.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iostream>
#include "instrument_generic/generic/Instrument.h"
#include "support_lib/wdsp_dig/WDSPDDSSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "config/icpi_wdsp/WDSPGlobals.h"

using namespace LTXC;
using namespace LTXC::WDSP_DIG;
using WDSP_DIG::WDSPDDSSupport;

namespace {
  static const double clk1074Freq(1073741824.0);  // Default frequency for the CLK1074 DDS
  static const Cosmos::ulong64 clk1074Ftw(0x2625a000000ll); // Tuning word for CLK1074 DDS
  static const Cosmos::ulong64 digMinFtw(0x1ad274800000ll);  // Tuning word for DIG min frequency of 1.8Ghz
  static const Cosmos::ulong64 digDefFtw(0x1C4FECC00000ll);  // Tuning word for DIG default frequency of 1.9Ghz
  static const Cosmos::ulong64 digMaxFtw(0x283BAEC00000ll); // Tuning word for DIG max frequency of 2.7Ghz
  static const unsigned int winSizeMin(2), winSizeMax(254);
}

TEST(CalcAPITest)
{
//  testHeader("WDSP_DIG CalcAPITest");
// Simply check that the various conversion API's return the correct result
  const WDSPDDSSupport &suppRef(WDSPDDSSupport::reference());

  CHECK_EQUAL(clk1074Ftw, suppRef.calcTuningWord(WDSPDDSSupport::clkDDS, clk1074Freq));
  CHECK_EQUAL(digMinFtw, suppRef.calcTuningWord(WDSPDDSSupport::digDDS, WDSPDDSSupport::digDdsMin));
  CHECK_EQUAL(digMaxFtw, suppRef.calcTuningWord(WDSPDDSSupport::digDDS, WDSPDDSSupport::digDdsMax));

  CHECK_EQUAL(clk1074Freq, suppRef.calcFrequency(WDSPDDSSupport::clkDDS, clk1074Ftw));
  CHECK_EQUAL((double)WDSPDDSSupport::digDdsMin, suppRef.calcFrequency(WDSPDDSSupport::digDDS, digMinFtw));
  CHECK_EQUAL((double)WDSPDDSSupport::digDdsMax, suppRef.calcFrequency(WDSPDDSSupport::digDDS, digMaxFtw));
}

TEST(ParameterTest)
{
//  testHeader("WDSP_DIG ParameterTest");

  const WDSPDDSSupport &suppRef(WDSPDDSSupport::reference());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::Register &reg(hwc.getRegister());
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
  for (Core::SegmentRsrcIter sItr(wdspRsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher push(hwc, *sItr);
    reg.setRegisterBus(sItr.getRegisterBus());

    {
      //
      // Tests that provide GCOV for getFrequency() and getTuningWord()
      //
      double freq(0.0);
      CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.getFrequency(hwc, WDSPDDSSupport::clkDDS, freq));
      CHECK_EQUAL(clk1074Freq, freq);

      Cosmos::ulong64 ftw(0);
      CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.getTuningWord(hwc, WDSPDDSSupport::digDDS, ftw));
      CHECK_EQUAL(digDefFtw, ftw);
    }

    //
    // Tests that invalid parameters return the correct error result
    //

    // checking on programDds() for DDS type
    CHECK_EQUAL(WDSPDDSSupport::ddsUnsupp, suppRef.programDds(hwc, WDSPDDSSupport::clkDDS, clk1074Ftw));
    CHECK_EQUAL(WDSPDDSSupport::ddsUnsupp, suppRef.programDds(hwc, WDSPDDSSupport::clkDDS, clk1074Freq));

    // Range checking on programDds() for frequency
    CHECK_EQUAL(WDSPDDSSupport::ddsRange, suppRef.programDds(hwc, WDSPDDSSupport::digDDS, WDSPDDSSupport::digDdsMin-1.0));
    CHECK_EQUAL(WDSPDDSSupport::ddsRange, suppRef.programDds(hwc, WDSPDDSSupport::digDDS, WDSPDDSSupport::digDdsMax+1.0));
    
    // Range checking on measFreqCounter()
    unsigned int winSize(0), sampCnt(0);
    double freq(WDSPDDSSupport::digDdsMin-1.0);

    CHECK_EQUAL(WDSPDDSSupport::ddsUnsupp, suppRef.measFreqCounter(hwc, WDSPDDSSupport::clkDDS, freq, winSize, sampCnt));
    CHECK_EQUAL(WDSPDDSSupport::ddsUnsupp, suppRef.measFreqCounter(hwc, WDSPDDSSupport::clkDDS, winSizeMin-1, sampCnt));

    CHECK_EQUAL(WDSPDDSSupport::ddsRange, suppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, winSizeMin-1, sampCnt));
    CHECK_EQUAL(WDSPDDSSupport::ddsRange, suppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, winSizeMax+1, sampCnt));

    CHECK_EQUAL(WDSPDDSSupport::ddsRange, suppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, freq, winSize, sampCnt));
    freq = WDSPDDSSupport::digDdsMax+1.0;
    CHECK_EQUAL(WDSPDDSSupport::ddsRange, suppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, freq, winSize, sampCnt));
  }
}

TEST(ProgramDDSTest)
{
//  testHeader("WDSP_DIG ProgramDDSTest");
// In simulation, we do not have a SIM mirror for what is written to the DDS. We DO have a mirror on the Kayak
// RegisterBus, and part of the programming of the DDS is to write the frequency/100e+6 to the CLK_XXX_FREQ selection
// register to index the GAIN table. We use that readback to verify that the DDS did get programmed.

  const WDSPDDSSupport &suppRef(WDSPDDSSupport::reference());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::Register &reg(hwc.getRegister());
  using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.
  for (Core::SlotRsrcIter rItr(wdspRsrc); !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher push(hwc, *rItr);
    const Core::Instrument &instr(rItr.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("Kayak"));
    CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.programDds(hwc, WDSPDDSSupport::digDDS, WDSPDDSSupport::digDdsMin));
    CHECK_EQUAL((int)(WDSPDDSSupport::digDdsMin / 100e+6), (reg.read(CLK_DIG_FREQ_Kayak) & CLK_DIG_FREQ_Kayak_VAL));
    CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.programDds(hwc, WDSPDDSSupport::digDDS, WDSPDDSSupport::digDdsMax));
    CHECK_EQUAL((int)(WDSPDDSSupport::digDdsMax / 100e+6), (reg.read(CLK_DIG_FREQ_Kayak) & CLK_DIG_FREQ_Kayak_VAL));
    
    CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.programDds(hwc, WDSPDDSSupport::digDDS, digMinFtw));
    CHECK_EQUAL((int)(WDSPDDSSupport::digDdsMin / 100e+6), (reg.read(CLK_DIG_FREQ_Kayak) & CLK_DIG_FREQ_Kayak_VAL));
    CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.programDds(hwc, WDSPDDSSupport::digDDS, digMaxFtw));
    CHECK_EQUAL((int)(WDSPDDSSupport::digDdsMax / 100e+6), (reg.read(CLK_DIG_FREQ_Kayak) & CLK_DIG_FREQ_Kayak_VAL));
  }
}

TEST(FreqCounterTest)
{
//  testHeader("WDSP_DIG FreqCounterTest");
// The frequency counter is triggered by HW. We can only test in SIM that the HW registers are written to the expected values

  const WDSPDDSSupport &suppRef(WDSPDDSSupport::reference());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::Register &reg(hwc.getRegister());
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
  for (Core::SegmentRsrcIter sItr(wdspRsrc); !sItr.atEnd(); ++sItr) {
    unsigned int winSize(0), sampCnt(0);
    double freq(WDSPDDSSupport::digDdsMin);
    Core::HWContext::ResourcePusher push(hwc, *sItr);
    reg.setRegisterBus(sItr.getRegisterBus());
    // Check the expected frequency interface
    CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, freq, winSize, sampCnt));
    CHECK_EQUAL(28, winSize);
    CHECK_EQUAL(28, ((reg.read(DIG_JESD_CLK_FREQ) & DIG_JESD_CLK_FREQ_WINDOW) >> DIG_JESD_CLK_FREQ_WINDOW_OFFSET));
    freq = WDSPDDSSupport::digDdsMax;
    CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, freq, winSize, sampCnt));
    CHECK_EQUAL(18, winSize);
    CHECK_EQUAL(18, ((reg.read(DIG_JESD_CLK_FREQ) & DIG_JESD_CLK_FREQ_WINDOW) >> DIG_JESD_CLK_FREQ_WINDOW_OFFSET));
    // Check the direct windowSize interface
    CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, winSizeMin, sampCnt));
    CHECK_EQUAL(winSizeMin, ((reg.read(DIG_JESD_CLK_FREQ) & DIG_JESD_CLK_FREQ_WINDOW) >> DIG_JESD_CLK_FREQ_WINDOW_OFFSET));
    CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRef.measFreqCounter(hwc, WDSPDDSSupport::digDDS, winSizeMax, sampCnt));
    CHECK_EQUAL(winSizeMax, ((reg.read(DIG_JESD_CLK_FREQ) & DIG_JESD_CLK_FREQ_WINDOW) >> DIG_JESD_CLK_FREQ_WINDOW_OFFSET));
  }
}
