/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit test tests all the functionality of the WDSP ADC support functions.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iomanip>
#include <iostream>
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "config/icpi_wdsp/WDSPGlobals.h"
#include "support_lib/wdsp_dig/WDSPADCSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "support_lib/wdsp_dig/wdspUnitTestDebug.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace LTXC::WDSP_DIG;

namespace {
  int isDebug() {
    static int debug(0);
    static bool first(true);
    if (first) {
      first = false;
      char *tmp(getenv("WDSP_DIG_DEBUG"));
      if (tmp)
        debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
    }
    return debug;
  }

  // Register names ending in _LOCAL are per channel registers
  unsigned const SPI_SOFT_RESET = 0x0;
  unsigned const SYSREF_CTRL_1  = 0x0120;
  unsigned const SYSREF_CTRL_2  = 0x0121;
  unsigned const PLL_CAL = 0x1222;
  unsigned const PLL_STARTUP_CTRL = 0x1228;
  unsigned const PLL_LOL = 0x1262;
  unsigned const IN_FULL_SCALE_LOCAL = 0x1910;
  unsigned const DC_OFF_CAL_CTRL_1_LOCAL = 0x0701;
  unsigned const DC_OFF_CAL_CTRL_2_LOCAL = 0x073b;
  unsigned const SYSREF_STATUS_3 = 0x012a;
  unsigned const CHIP_MODE = 0x0200;
  unsigned const CHIP_DECIMATION_MODE = 0x0201;
  unsigned const JESD_LANES = 0x058b;
  unsigned const JESD_FRAMES = 0x058c;
  unsigned const JESD_M = 0x058e;
  unsigned const JESD_LINK_CONTROL_3 = 0x0573;
  unsigned const ADC_TEST_MODE_CONTROL_LOCAL = 0x0550;
  unsigned const ADC_TEST_MODE_USER_PATTERN = 0x0551;
  unsigned const PLL_CTRL = 0x056e;
  unsigned const DDC_0_CTRL = 0x0310;
  unsigned const DDC_0_PHASE_INCREMENT = 0x0316;
  unsigned const DDC_1_CTRL = 0x0330;
  unsigned const DDC_1_PHASE_INCREMENT = 0x0336;
  unsigned const JESD_LINK_CONTROL_1 = 0x0571;
  unsigned const DDC_SYNC_CTRL = 0x0300;

  unsigned const INIT_CHIP_MODE = 0x00;
  unsigned const INIT_CHIP_DECIMATION_MODE = 0x00;
  unsigned const INIT_SYSREF_CTRL_1  = 0x00; // we program this reg to 0x4, but once it receives the sysref pulses, it will auto-clear to 0
  unsigned const INIT_SYSREF_CTRL_2  = 0x03;
  unsigned const INIT_DDC_SYNC_CTRL = 0x03;
  unsigned const INIT_DDC_0_CTRL = 0x010;
  unsigned const INIT_DDC_1_CTRL = 0x010;
  unsigned const INIT_PLL_CTRL = 0x00;
  unsigned const INIT_JESD_LANES = 0x87; 
  unsigned const INIT_JESD_FRAMES = 0x01;
  unsigned const INIT_JESD_M = 0x01;
  unsigned const INIT_FIR_FILT_CTRL = 0x02;
  unsigned const INIT_FIR_FILT_X_COEFF_0 = 0xff;
  unsigned const INIT_FIR_FILT_X_COEFF_1 = 0x7f;
  unsigned const INIT_JESD_LINK_CONTROL_1 = 0x14;
  unsigned const INIT_IN_FULL_SCALE_LOCAL = 0x00;
  unsigned const INIT_DC_OFF_CAL_CTRL_1_LOCAL = 0x86;
  unsigned const INIT_DC_OFF_CAL_CTRL_2_LOCAL = 0x37;

  std::map<int,int> convMLtoBitVal = {{1, 0x0}, {2, 0x1}, {4, 0x3}, {8, 0x7} };
}

TEST(GainControl)
{
  PrintTestName();

  struct GainControlStruct
  {
    unsigned AdcDecimation;
    bool IsDDC;
    unsigned FpgaDecimationStage;
    bool IsSweptS;
    bool ExpAdcGainOn;
    bool ExpFpgaGainOn;
    bool ExpResult;
    std::string Comment;

    // constructor
    GainControlStruct (unsigned AdcDecimation,
                       bool IsDDC,
                       unsigned FpgaDecimationStage,
                       bool IsSweptS,
                       bool ExpAdcGainOn,
                       bool ExpFpgaGainOn,
                       bool ExpResult,
                       std::string Comment) :
      AdcDecimation(AdcDecimation),
      IsDDC(IsDDC),
      FpgaDecimationStage(FpgaDecimationStage),
      IsSweptS(IsSweptS),
      ExpAdcGainOn(ExpAdcGainOn),
      ExpFpgaGainOn(ExpFpgaGainOn),
      ExpResult(ExpResult),
      Comment(Comment)
    {}
  };

  // See table from SPR 179767 FpgaoverrangeHUT.docx

  std::vector<GainControlStruct> gainControlStructs = {
    // AdcDecimation   IsDDC  FpgaDecimationStage  IsSweptS  ExpAdcGainOn  ExpFpgaGainOn  ExpResult  Comment
    // -------------   -----  -------------------  --------  ------------  -------------  ---------  -------
    {              3,   true,                   0,    false,        false,          true,      true, "decimation=3 w/NCO" },
    {              3,   true,                   1,    false,        false,         false,     false, "not valid state 1" },
    {              3,   true,                   4,     true,        false,          true,      true, "SweptS Test (FPGA NCO)" },
    {              3,   true,                   1,     true,        false,         false,     false, "not valid state 2" },
    {              3,  false,                   0,    false,        false,         false,      true, "decimation=3 no NCO" },
    {              3,  false,                   1,    false,        false,         false,     false, "not valid state 3" },
    {              2,   true,                   0,    false,         true,         false,      true, "decimation<=16 (but not 3)" },
    {              2,   true,                   2,    false,        false,          true,      true, "decimation>16 w/NCO" },
    {              4,  false,                   6,    false,        false,         false,      true, "decimation<=16 (but not 3) no NCO (default)" },
    {              4,  false,                   6,    false,        false,         false,      true, "decimation>16 no NCO" },    
  };

  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());

  for (auto test : gainControlStructs) {
    subTestHeader(test.Comment);
    
    bool adcGain(false);
    bool fpgaGain(false);
    bool valid = adcRef.GetGainControl(test.AdcDecimation, test.FpgaDecimationStage, test.IsDDC, test.IsSweptS, adcGain, fpgaGain);
    VERBOSE_CHECK(test.ExpResult == valid);
    VERBOSE_CHECK(test.ExpAdcGainOn == adcGain);
    VERBOSE_CHECK(test.ExpFpgaGainOn == fpgaGain);
  }
}

TEST(SetAdcTestMode)
{
  PrintTestName();
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());

  const uint8_t user_pattern[8] = { 0x11, 0x34, 0xFF, 0x55,
                                    0x66, 0x77, 0x88, 0x99};

  CHECK_EQUAL(true, adcRef.SetAdcTestMode(hwc, WDSPADCSupport::UserRepeatPattern, user_pattern));

  // Verify correct pattern data is written to adc
  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    // Verify correct user pattern is selected
    CHECK_EQUAL(WDSPADCSupport::UserRepeatPattern, reg.read(ADC_TEST_MODE_CONTROL_LOCAL));
    // Verify correct pattern data is written to adc
    unsigned int addr = ADC_TEST_MODE_USER_PATTERN;
    for(int idx(0); idx < 8; ++idx, ++addr) {
      CHECK_EQUAL(user_pattern[idx], reg.read(addr));
      if (isDebug()) std::cout << "userPattern[" << idx << "] = 0x" << std::setw(2) << std::hex << static_cast<unsigned short>(user_pattern[idx]) << std::endl;
    }
  }
  // Validate Off and that NULL ptr does not overwrite test data registers
  CHECK_EQUAL(true, adcRef.SetAdcTestMode(hwc, WDSPADCSupport::Off));
  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    // Verify correct user pattern is selected
    CHECK_EQUAL(WDSPADCSupport::Off, reg.read(ADC_TEST_MODE_CONTROL_LOCAL));
    // Verify correct pattern data is written to adc
    unsigned int addr = ADC_TEST_MODE_USER_PATTERN;
    for(int idx(0); idx < 8; ++idx, ++addr) {
      CHECK_EQUAL(user_pattern[idx], reg.read(addr));
      if (isDebug()) std::cout << "userPattern[" << idx << "] = 0x" << std::setw(2) << std::hex << static_cast<unsigned short>(user_pattern[idx]) << std::endl;
    }
  }
}

TEST(SetDecimation)
{
  PrintTestName();
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  const WDSPSupport &suppRef(WDSPSupport::reference());
  Clk_Subsystem_Info csi;

  CHECK_EQUAL(Success, GetClkSubsystemInfo(wdsp_real,1.9e9, csi));
  CHECK_EQUAL(WDSPADCSupport::Success, adcRef.SetDecimation(hwc, csi));

  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    CHECK_EQUAL(0, reg.read(CHIP_MODE));
    CHECK_EQUAL(0, reg.read(CHIP_DECIMATION_MODE));
    CHECK_EQUAL(convMLtoBitVal[csi.adc.L], reg.read(JESD_LANES) & 0xf);
    CHECK_EQUAL(convMLtoBitVal[csi.adc.M], reg.read(JESD_M));
    CHECK_EQUAL(csi.adc.F - 1, reg.read(JESD_FRAMES));
    CHECK_EQUAL(csi.adc.SLR << 4, reg.read(PLL_CTRL));
  }
}

TEST(SetNCO)
{
  PrintTestName();
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  unsigned int ddcCtrlAddr(0);  
  unsigned int ddcFtwAddr(0);    
  
  const double   convRate(2.5e9);  // 2.5 GHz
  const double   expectedFreq(600e6);
  const uint64_t expectedFtw(0x3d70a3d70a3d);
  
  uint64_t ftw(0);
  adcRef.ConvNcoFreqToFtw(expectedFreq, convRate, ftw); 
  if ( isDebug() ) std::cout << "ConvNcoFreqToFtw(" << expectedFreq << ", " << convRate << ", ftw = 0x" << std::setw(12) << std::setfill('0') << std::hex << ftw << ")" << std::endl;
  
  // Test DDC on
  bool enable(true);
  bool isAdc6dbGain(true);
  CHECK_EQUAL(WDSPADCSupport::ncoSuccess, adcRef.SetNcoFreq(hwc, enable, isAdc6dbGain, expectedFreq, convRate));      
  
  for (Core::RsrcItemIter rsrcItr(wdspRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    int slot = rsrcItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
    Core::Resource adcRsrc(adcRsrcName);    
    reg.setResource(adcRsrc);
    if ( (chan % 2) != 0 ) { // Chan 1 or 3
      ddcCtrlAddr =  DDC_0_CTRL;
      ddcFtwAddr = DDC_0_PHASE_INCREMENT;
    } else { // Chan 2 or 4
      ddcCtrlAddr =  DDC_1_CTRL;
      ddcFtwAddr = DDC_1_PHASE_INCREMENT;
    }
    if ( isDebug() ) std::cout << "Check DDC On for Slot " << slot << ", Chan " << chan << std::endl;

    CHECK_EQUAL(0x40, reg.read(ddcCtrlAddr));

    int shift(0);
    int splitVal(0);
    for (int addr(0); addr < 6; ++addr) {
      splitVal = (ftw >> shift) & 0xff; // Split into 1 byte increments
      if ( isDebug() ) std::cout << "Split Val[0x" << std::hex << ddcFtwAddr << "] = 0x" << std::setw(2) << std::setfill('0') << splitVal << std::dec << std::endl;
      CHECK_EQUAL(splitVal, reg.read(ddcFtwAddr));
      ++ddcFtwAddr;
      shift += 8;
    }
  }

  // Test DDC off
  enable = false;
  isAdc6dbGain = false;
  CHECK_EQUAL(WDSPADCSupport::ncoSuccess, adcRef.SetNcoFreq(hwc, false, isAdc6dbGain));      

  for (Core::RsrcItemIter rsrcItr(wdspRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    int slot = rsrcItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
    Core::Resource adcRsrc(adcRsrcName);    
    reg.setResource(adcRsrc);
    if ( (chan % 2) != 0 ) { // Chan 1 or 3
      ddcCtrlAddr =  DDC_0_CTRL;
    } else { // Chan 2 or 4
      ddcCtrlAddr =  DDC_1_CTRL;
    }
    if ( isDebug() ) std::cout << "Check DDC Off for Slot " << slot << ", Chan " << chan << std::endl;

    CHECK_EQUAL(0x10, reg.read(ddcCtrlAddr));
  }

  // Test GetNcoFtw() and ConvFtwToNCOFreq() for positive frequency
  ftw = 0;
  double freq(0);

  for (Core::RsrcItemIter rsrcItr(wdspRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rsrcItr); 
    adcRef.GetNcoFtw(hwc, ftw);    
    CHECK_EQUAL(expectedFtw, ftw);
    adcRef.ConvFtwToNcoFreq(ftw, convRate, freq); 
    CHECK_CLOSE(expectedFreq, freq, 1); // 1 Hz Tolerance   
  }
}

TEST(SetNCO_Limits)
{
  PrintTestName();

  struct NCOTestStruct
  {
    double      NcoFreq;
    uint64_t    NcoFtw;
    const char* NcoFreqDescription;

    NCOTestStruct(double NcoFreq, uint64_t NcoFtw, const char* NcoFreqDescription) :
      NcoFreq(NcoFreq),
      NcoFtw(NcoFtw),
      NcoFreqDescription(NcoFreqDescription)
    {}
  };

  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushAll(hwc, wdspRsrc);
  Core::RsrcItemIter rsrcItr(wdspRsrc);
  std::string adcRsrcName, adcRegbusName;
  const int slot(rsrcItr.getSlotId());
  const int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
  Core::Resource adcRsrc(adcRsrcName);    
  reg.setResource(adcRsrc);

  // Tuning words to test (get the corner conditions)
  // 0x0, 0x1, 0x00007FFFFFFFFFFF, 0x0000800000000000, 0x0000800000000001, 0x0000FFFFFFFFFFFF

  const double convRate(2.0e9);  // 2.0GHz
  const double nyquist(convRate / 2.0);
  const double NCO_FREQ_LSB(pow(2, -48));
  const double lsb(convRate * NCO_FREQ_LSB);

  if (isDebug())
    std::cout << "convRate = " << convRate << "; Nyquist = " << nyquist
              << "; 1 LSB(Hz) = " << lsb << std::endl;

  std::vector<NCOTestStruct> ncoTestStructs = {
    // NCO Freq                    NCO FTW         NCO Freq Description
    // ------------------------    -------         -----------------------
    { -convRate-lsb,               0xFFFFFFFFFFFF, "(-convRate-lsb) "   },
    { -convRate,                   0x000000000000, "(-convRate) "       },
    { -convRate+lsb,               0x000000000001, "(-convRate+lsb) "   },
    { -nyquist-lsb,                0x7FFFFFFFFFFF, "(-nyquist-lsb) "    },
    { -nyquist,                    0x800000000000, "(-nyquist) "        },
    { -nyquist+lsb,                0x800000000001, "(-nyquist+lsb) "    },
    { -lsb,                        0xFFFFFFFFFFFF, "(-lsb) "            },
    {  0.0,                        0x000000000000, ""                   },
    {  lsb,                        0x000000000001, "(lsb) "             },
    {  nyquist-lsb,                0x7FFFFFFFFFFF, "(nyquist-lsb) "     },
    {  nyquist,                    0x800000000000, "(nyquist) "         },
    {  nyquist+lsb,                0x800000000001, "(nyquist+lsb) "     },
    {  convRate-lsb,               0xFFFFFFFFFFFF, "(convRate-lsb) "    },
    {  convRate,                   0x000000000000, "(convRate) "        },
    {  convRate+lsb,               0x000000000001, "(convRate+lsb) "    },
    {  999.999e6,                  0x7ffff79c8430, "(nyquist-1kHz) "    },
    { -999.999e6,                  0x800008637bd0, "(-nyquist+1kHz) "   },
    {  999.999e6+(1 * nyquist),    0xfffff79c8430, "(convRate-1kHz) "   },
    { -999.999e6-(1 * nyquist),    0x000008637bd0, "(-convRate+1kHz) "  },
    {  999.999e6+(2 * nyquist),    0x7ffff79c8430, "(3*nyquist-1kHz) "  },
    { -999.999e6-(2 * nyquist),    0x800008637bd0, "(-3*nyquist+1kHz) " },
  };

  unsigned int ddcCtrlAddr(0);
  unsigned int ddcFtwAddr(0);
  uint64_t ftw(0);
  
  for (auto test : ncoTestStructs) {

    std::stringstream ss;
    ss << "NcoFreq " << test.NcoFreqDescription << std::setprecision(20) << std::fixed << test.NcoFreq;
    subTestHeader(ss.str());
    
    if ( (chan % 2) != 0 ) { // Chan 1 or 3
      ddcCtrlAddr =  DDC_0_CTRL;
      ddcFtwAddr = DDC_0_PHASE_INCREMENT;
    } else { // Chan 2 or 4
      ddcCtrlAddr =  DDC_1_CTRL;
      ddcFtwAddr = DDC_1_PHASE_INCREMENT;
    }
  
    adcRef.ConvNcoFreqToFtw(test.NcoFreq, convRate, ftw); 
    if (isDebug())
      std::cout << "freq = " << std::setprecision(20) << std::fixed << test.NcoFreq
                << " expectedFtw = 0x" << std::setw(12) << std::setfill('0') << std::hex << test.NcoFtw
                << " ftw = 0x" << ftw << std::endl;
  
    // Test DDC on
    bool enable(true);
    bool isAdc6dbGain(true);
    if ( isDebug() ) 
        std::cout << "Do DDC On for Slot " << slot << ", Chan " << chan << std::endl;
    CHECK_EQUAL(WDSPADCSupport::ncoSuccess, adcRef.SetNcoFreq(hwc, enable, isAdc6dbGain, test.NcoFreq, convRate));      
    CHECK_EQUAL(0x40, reg.read(ddcCtrlAddr));

    int shift(0);
    int splitVal(0);
    for ( int addr(0); addr < 6; ++addr ) {
      splitVal = (ftw >> shift) & 0xff; // Split into 1 byte increments
      if (isDebug())
        std::cout << "Split Val[0x" << std::hex << ddcFtwAddr << "] = 0x" << std::setw(2) << std::setfill('0') << splitVal << std::dec << std::endl;
      CHECK_EQUAL(splitVal, reg.read(ddcFtwAddr));
      ++ddcFtwAddr;
      shift += 8;
    }

    // Test DDC off
    enable = false;
    isAdc6dbGain = false;
    if ( isDebug() ) 
        std::cout << "Do DDC Off for Slot " << slot << ", Chan " << chan << std::endl;
    CHECK_EQUAL(WDSPADCSupport::ncoSuccess, adcRef.SetNcoFreq(hwc, enable, isAdc6dbGain));      
    CHECK_EQUAL(0x10, reg.read(ddcCtrlAddr));

    // Check ftw and freq for one resource (all resources are the same)
    Core::RsrcItemIter resItr(wdspRsrc);
    Core::HWContext::ResourcePusher pushIt(hwc, *resItr); 
    adcRef.GetNcoFtw(hwc, ftw);    
    CHECK_EQUAL(test.NcoFtw, ftw);

    double expFreq(test.NcoFreq);    
    if (expFreq < -nyquist)
        expFreq += convRate;
    else 
        if (expFreq >= nyquist)
            expFreq -= convRate;
    double freq(0);
    adcRef.ConvFtwToNcoFreq(test.NcoFtw, convRate, freq); 
    CHECK_CLOSE(expFreq, freq, lsb); // 1 LSB(Hz) Tolerance
  }
}

TEST(ADCMethods)
{
  PrintTestName();
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  // Cannot verify following methods in sim. Called to make sure no exceptions
  // are thrown and for GCOV purposes.
  CHECK_EQUAL(true, adcRef.ResetAdcJesd(hwc));
  CHECK_EQUAL(true, adcRef.GetSysrefSetupHoldStatus(hwc));
}

TEST(ADCInit)
{
  PrintTestName();
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  CHECK_EQUAL(true, adcRef.Init(hwc));
  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    // Step 2
    CHECK_EQUAL(0x81,reg.read(SPI_SOFT_RESET)); // Soft reset SPI
    // Step 4
    CHECK_EQUAL(INIT_CHIP_MODE, reg.read(CHIP_MODE)); // Full BW mode, no DDC
    // Step 5
    CHECK_EQUAL(INIT_CHIP_DECIMATION_MODE, reg.read(CHIP_DECIMATION_MODE)); // Chip decimation = 1
    // Step 6
    CHECK_EQUAL(0x14, reg.read(JESD_LINK_CONTROL_1)); // Pwr up JESD link
    // Step 7
    CHECK_EQUAL(0x4, reg.read(SYSREF_CTRL_1)); // Set N-shot SYSREF
    CHECK_EQUAL(INIT_SYSREF_CTRL_2, reg.read(SYSREF_CTRL_2)); // Skip 3 SYSREFs
    CHECK_EQUAL(INIT_DDC_SYNC_CTRL, reg.read(DDC_SYNC_CTRL)); // Enable NCO sunc (w/sysref)
    CHECK_EQUAL(INIT_DDC_0_CTRL, reg.read(DDC_0_CTRL)); // Real input, 0dB gain, no NCO, cmplx-to-real off
    CHECK_EQUAL(INIT_DDC_1_CTRL, reg.read(DDC_1_CTRL)); // Real input, 0dB gain, no NCO, cmplx-to-real off
    CHECK_EQUAL(INIT_PLL_CTRL, reg.read(PLL_CTRL)); // Set lane rate to 6.75-13.5 Gbps
    CHECK_EQUAL(INIT_JESD_LANES, reg.read(JESD_LANES)); // Enable srcambling, L=8
    CHECK_EQUAL(INIT_JESD_FRAMES, reg.read(JESD_FRAMES)); //octets/frame F=2
    CHECK_EQUAL(reg.read(JESD_M), INIT_JESD_M); // Converters/link M=2
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    // Step 11
    CHECK_EQUAL(0x0F, reg.read(PLL_STARTUP_CTRL)); // Reset JESD
    // Step 12
    CHECK_EQUAL(0x00, reg.read(PLL_CAL)); // Reset PLL
    // Step 13
    CHECK_EQUAL(0x00, reg.read(PLL_LOL)); // Clear loss-of-lock
    // Step 14
    for (Core::RsrcItemIter itemItr(*segItr); !itemItr.atEnd(); ++itemItr) {
      int slot = itemItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      CHECK_EQUAL(INIT_IN_FULL_SCALE_LOCAL, reg.read(IN_FULL_SCALE_LOCAL)); // Set 2.04V (max) input range
    }
  }
}

TEST(FirFilterCoeffMethods)
{
  PrintTestName();

  static const WDSPADCSupport &adcRef = WDSPADCSupport::reference();
  static const int MAX_SIZE = 48;
  const std::vector<double> &firCoeffs = {
   0.999969, 0.5, 0.2, 0.999969, -1.0, -0.8, 0.3, -1.0,     0,0, 0.0,
   0.9,      0.4, 0.1, 0.999969,  0.0, -0.7, 0.0,  0.0,     0,0, 0.0,
   0.999969, 0.5, 0.2, 0.999969,  0.0, -0.6, 0.0,  0.0,     0,0, 0.0,
   0.999969, 0.4, 0.3, 0.999969,  0.0,  0.0, 0.0,  0.0,     0,0, 0.0,
   0.999969, 0.5, 0.2, 0.999969,  0.0,  0.0, 0.0,  0.999969 };
  std::vector<double> defaultFirCoeffs;
  defaultFirCoeffs.push_back(0.999969);
  
  for (int index = 1; index < MAX_SIZE; ++index)
     defaultFirCoeffs.push_back(0.0);
      
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  
  // Default coeff should be 0.999969 for the 1st entry and 0.0 for the rest
  std::vector<double> getFirCoeffs = adcRef.GetFirFilterCoefficients(hwc);
  for (int index = 0; index < MAX_SIZE; index++) {
     CHECK_CLOSE(defaultFirCoeffs[index], getFirCoeffs[index], 1e-4);
  }
  
  WDSPADCSupport::wdspFirCoefficientErr status = WDSPADCSupport::FirSuccess;
  std::string error = "";
  
  // Negative Test (invalid Y Coefficient)
  defaultFirCoeffs[27] = -1.001;
  status = adcRef.SetFirFilterCoefficients(hwc, defaultFirCoeffs, error);
  CHECK_EQUAL(WDSPADCSupport::InvalidFirCoeff, status);
  if ( WDSPADCSupport::InvalidFirCoeff == status )
     std::cout << "Error! " << error << std::endl;

  defaultFirCoeffs[27] = 1.0;
  error = "";
  status = adcRef.SetFirFilterCoefficients(hwc, defaultFirCoeffs, error);
  CHECK_EQUAL(WDSPADCSupport::InvalidFirCoeff, status);
  if ( WDSPADCSupport::InvalidFirCoeff == status )
     std::cout << "Error! " << error << std::endl;
  
  // Negative Test (invalid X Coefficient)
  defaultFirCoeffs[2] = -1.001;
  status = adcRef.SetFirFilterCoefficients(hwc, defaultFirCoeffs, error);
  CHECK_EQUAL(WDSPADCSupport::InvalidFirCoeff, status);
  if ( WDSPADCSupport::InvalidFirCoeff == status )
     std::cout << "Error! " << error << std::endl;

  defaultFirCoeffs[2] = 1.0;
  error = "";
  status = adcRef.SetFirFilterCoefficients(hwc, defaultFirCoeffs, error);
  CHECK_EQUAL(WDSPADCSupport::InvalidFirCoeff, status);
  if ( WDSPADCSupport::InvalidFirCoeff == status )
     std::cout << "Error! " << error << std::endl;
  
  // Positive Test
  error = "";
  status = adcRef.SetFirFilterCoefficients(hwc, firCoeffs, error);
  CHECK_EQUAL(WDSPADCSupport::FirSuccess, status);
  if ( WDSPADCSupport::FirSuccess != status )
     std::cout << "Error! " << error << std::endl;
  
  getFirCoeffs = adcRef.GetFirFilterCoefficients(hwc);
  for (int index = 0; index < MAX_SIZE; index++) {
     CHECK_CLOSE(firCoeffs[index], getFirCoeffs[index], 1e-4);  
  }
  defaultFirCoeffs.clear();  
  getFirCoeffs.clear();
}

TEST(DdcTestModes)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());  
  unsigned const DDC_0_TEST_ENABLE = 0x0327;
  unsigned const DDC_1_TEST_ENABLE = 0x0347;

  static const WDSPADCSupport &adcRef = WDSPADCSupport::reference();
  unsigned prevVal(0);
  bool enable(true);
  bool isAdc6dbGain(false);
  CHECK_EQUAL(true, adcRef.SetDdcTestMode(hwc, enable, isAdc6dbGain, prevVal));

  for (Core::RsrcItemIter rsrcItr(wdspRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    unsigned int ddcCtrlAddr(0);    
    int slot = rsrcItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));    
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    if ( (chan % 2) != 0 ) // Chan 1 or 3
      ddcCtrlAddr =  DDC_0_CTRL;
    else  // Chan 2 or 4
      ddcCtrlAddr =  DDC_1_CTRL;
    
    CHECK_EQUAL(0x30, reg.read(ddcCtrlAddr));
  }

  enable  = false;
  CHECK_EQUAL(true, adcRef.SetDdcTestMode(hwc, enable, isAdc6dbGain, prevVal));  

  for (Core::RsrcItemIter rsrcItr(wdspRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    unsigned int ddcCtrlAddr(0);    
    int slot = rsrcItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));    
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    if ( (chan % 2) != 0 ) // Chan 1 or 3
      ddcCtrlAddr =  DDC_0_CTRL;
    else  // Chan 2 or 4
      ddcCtrlAddr =  DDC_1_CTRL;

    CHECK_EQUAL(prevVal, reg.read(ddcCtrlAddr));
  }

  // Test WDSPADCSupport::SetDdcTestEnable()
  CHECK_EQUAL(true, adcRef.SetDdcTestEnable(hwc, true /*enable*/, 0));
  CHECK_EQUAL(true, adcRef.SetDdcTestEnable(hwc, false /*disable*/, 1));
  CHECK_EQUAL(false, adcRef.SetDdcTestEnable(hwc, false /*disable*/, 2)); // Negative Testing

  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    CHECK_EQUAL(0x5, reg.read(DDC_0_TEST_ENABLE));
    CHECK_EQUAL(0x0, reg.read(DDC_1_TEST_ENABLE));
  }
}
