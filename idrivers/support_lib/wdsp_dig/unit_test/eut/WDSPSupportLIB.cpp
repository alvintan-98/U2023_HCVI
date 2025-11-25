/*************************************************************************\
* (c) Copyright 2019-2021 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/

// This unit test tests all the functionality of the WDSP/D support functionality.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iomanip>
#include <vector>
#include <sys/file.h>
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "config/icpi_wdsp/WDSPGlobals.h"
#include "support_lib/wdsp_dig/wdspUnitTestDebug.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPDDSSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "support_lib/wdsp_dig/WDSPADCSupport.h"
#include "support_lib/wdsp_dig/WDSPHMCSupport.h"
#include "support_lib/wdsp_dig/WDSPJESDSupport.h"

using namespace LTXC;
using namespace LTXC::WDSP_DIG;
using WDSP_DIG::WDSPDDSSupport;
using WDSP_DIG::WDSPSupport;

#define DEBUG_INFO 0

namespace {
  static constexpr double Fdelta(1.0e-6);          // min Freq change to detect endpoint of range
  static constexpr double Fresolution(61.035e-6);  // The sample clock resolution (1 LSB)
//static constexpr uint16_t K(32);                 // K = JESD Frames per Multiframe
  static constexpr uint16_t Nprime(16);            // N' = JESD Word Size in bits
  static constexpr uint16_t UNUSED_DECIMATION(9999);
  
  unsigned const PLL_CTRL = 0x056e;
  unsigned const CHIP_MODE = 0x0200;
  unsigned const CHIP_DECIMATION_MODE = 0x0201;
  unsigned const DDC_0_CTRL = 0x0310;
  unsigned const DDC_0_INPUT_SELECT = 0x0311;
  unsigned const DDC_1_CTRL = 0x0330;
  unsigned const DDC_1_INPUT_SELECT = 0x0331;
  unsigned const JESD_LANES = 0x058b;
  unsigned const JESD_FRAMES = 0x058c;
  unsigned const JESD_M = 0x058e;

  const double DDS_MIN(LTXC::WDSP_DIG::WDSPDDSSupport::digDdsMin);
  const double DDS_1960M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds1960M);
  const double DDS_2000M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2000M);
  const double DDS_2046M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2046M);
  const double DDS_2200M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2200M);
  const double DDS_2400M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2400M);
  const double DDS_2456M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2456M);
  const double DDS_2500M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2500M);
  const double DDS_MAX(LTXC::WDSP_DIG::WDSPDDSSupport::digDdsMax);

  enum wdspTypeTestValid {
    TEST_SAMP_CONV = 0,  // test scenario is valid for both the sample rate and converter rate oriented interface
    TEST_SAMPLE,         // test scenario is only valid for the sample rate oriented interface
    TEST_CONVERTER       // test scenario is only valid for the converter rate oriented interface
  };

  //----------------------------------------------------------------------------
  // Helper functions and classes
  //----------------------------------------------------------------------------

  WDSPDebugManager &wdspDbgMgr(WDSPDebugManager::reference());

  void clearClkSubsystemInfo(Clk_Subsystem_Info& csi)
  {
    // this helper will set the contents of a Clk_Subsystem_Info instance so that residual values won't be confused with new values
    // - each of the values used are considered invalid values for the associated data member
    csi.sampleRate    = -1.0;
    csi.converterRate = -1.0;
    csi.decimationFactor = 0;
    csi.captureType = static_cast<wdspCaptureType>(-1);
    csi.hmc.fpgaClkDiv   = 0;
    csi.hmc.sysrefClkDiv   = 0;
    csi.sail.F = 0;
    csi.sail.K = 0;
    csi.sail.L = 0;
    csi.sail.PLL_Select = CPLL;
    csi.sail.M = 0;
    csi.sail.N = 0;
    csi.sail.D = 0;
    csi.sail.Block2_Decimation = UNUSED_DECIMATION;
    csi.sail.reorderDataSelect = static_cast<wdspReorderDataSelect>(-1);
    csi.adc.F  = 0;
    csi.adc.L  = 0;
    csi.adc.M  = 0;
    csi.adc.S  = 0;
    csi.adc.SLR = 0xFFFFu;
    csi.adc.SLR_Freq_Hz = -1.0;
    csi.adc.Block1_Decimation = UNUSED_DECIMATION;
    csi.adc.Chip_Mode = 0xFF;
    csi.adc.Chip_Decimation_Ratio = 0xFF;
    csi.adc.DDC0_Decimation_Rate_Sel1 = 0xFF;
    csi.adc.DDC0_Decimation_Rate_Sel2 = 0xFF;
    csi.adc.DDC1_Decimation_Rate_Sel1 = 0xFF;
    csi.adc.DDC1_Decimation_Rate_Sel2 = 0xFF;
  }

  class ClkSubsystemTestInfo {
  public:
    wdspGetClkSubsystemInfoStatus expectRc;             // value expected to be returned from the call to GetClkSubsytemInfo
    wdspCaptureType               userCaptureType;      // value to be passed to GetClkSubsystemInfo
    wdspTypeTestValid             userTestValid;        // enum used to see if row is to be tested.
    double                        userSampleRate;       // value to be passed to GetClkSubsystemInfo
    double                        userConverterRate;    // value to be passed to GetClkSubsystemInfo
    uint16_t                      userDecimationFactor; // value to be passed to GetClkSubsystemInfo
    Clk_Subsystem_Info            expectCSI;            // values to be returned from GetClkSubsystemInfo
    std::string                   comment;              // concept of what this test instance is covering

    ClkSubsystemTestInfo(wdspGetClkSubsystemInfoStatus erc,
                         wdspCaptureType               uct,
                         wdspTypeTestValid             utv,
                         double                        usr,
                         double                        ucr,
                         uint16_t                      udf,
                         uint16_t                      fcd,  // hmc
                         uint16_t                      scd,  // hmc
                         uint32_t                      sf,
                         uint32_t                      sk,
                         uint32_t                      slmask,
                         wdspPllSelect                 spll,
                         uint32_t                      sm,
                         uint32_t                      sn,
                         uint16_t                      sd,
                         uint32_t                      sb2d,
                         uint32_t                      reorder,
                         uint32_t                      af,   // adc info
                         uint32_t                      al,   
                         uint32_t                      am, 
                         uint32_t                      as,  
                         uint32_t                      aslr,
                         uint32_t                      ab1d,
                         uint32_t                      acm,
                         uint32_t                      acdr,
                         uint32_t                      d0s1,
                         uint32_t                      d0s2,
                         uint32_t                      d1s1,
                         uint32_t                      d1s2,
                         std::string                   comment)
      : expectRc(erc), userCaptureType(uct), userTestValid(utv), userSampleRate(usr), userConverterRate(ucr), userDecimationFactor(udf), comment(comment)
    {
      expectCSI.sampleRate = usr;
      expectCSI.converterRate = ucr;
      expectCSI.decimationFactor = udf;
      expectCSI.captureType = uct;
      expectCSI.hmc.fpgaClkDiv = fcd;
      expectCSI.hmc.sysrefClkDiv = scd;
      expectCSI.sail.F = sf;
      expectCSI.sail.K = sk;
      expectCSI.sail.L = slmask;
      expectCSI.sail.PLL_Select = spll;
      expectCSI.sail.M = sm;
      expectCSI.sail.N = sn;
      expectCSI.sail.D = sd;
      expectCSI.sail.Block2_Decimation = sb2d;
      expectCSI.sail.reorderDataSelect = static_cast<wdspReorderDataSelect>(reorder);
      expectCSI.adc.F = af;
      expectCSI.adc.L = al;
      expectCSI.adc.M = am;
      expectCSI.adc.S = as;
      expectCSI.adc.SLR = aslr;
      expectCSI.adc.SLR_Freq_Hz = ucr * (double(am) * double(Nprime) * 10.0 / 8.0 / double(al) / double(acdr)); // calculate for exact match.
      expectCSI.adc.Block1_Decimation = ab1d;
      expectCSI.adc.Chip_Mode = acm;
      expectCSI.adc.Chip_Decimation_Ratio = acdr;
      expectCSI.adc.DDC0_Decimation_Rate_Sel1 = d0s1;
      expectCSI.adc.DDC0_Decimation_Rate_Sel2 = d0s2;
      expectCSI.adc.DDC1_Decimation_Rate_Sel1 = d1s1;
      expectCSI.adc.DDC1_Decimation_Rate_Sel2 = d1s2;
    }

    virtual ~ClkSubsystemTestInfo() {
    }
  };

  // For positive testing of each supported frequency band, test the min and max frequency that will be used by the band;
  // i.e. if overlap between bands exist, use the frequency endpoints that will result in the desired band.
  // - The frequency band (FB_#_Endpoint_QPLL#) comment refers to the total decimation value, the min or max endpoint and the QPLL select (0 or 1)
  // with respect to each row in the tables of the rates tab
  // in http://pdeng.ltx.com/projects/swordfish/phase3-design/SW/Sprint_21_UTP_DFA_Readback/Sprint_21_UTP_DFA_Readback.xlsx
  // These tables are based on information from date stamp 2019-12-10
  // PLL1 should win if same sample rate supported by both plls (pll0 and pll1).
  // Search top down rate table. If valid row use that row. 
  // The test does the MAX value of each row and then MIN value of each row.
  // If sample rate is different than converter rate / decimation then there is a separate test for each.

  std::vector<ClkSubsystemTestInfo> const csti_real = {
    //                                                                                                       ---hmc---   ------------------SAIL---------------------    -----------------------ADC-------------------------------
    //    erc,       uct,      utv              usr,                       ucr,                       udf   fcd   scd   F    K  LMask   PLL    M    N   D B2D  Rodr   F   L   M   S  SLR B1D  CM   CDR  D0S1    D0S2  D1S1   D1S2  comment
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2500M,                     DDS_2500M,                   1,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   0,   2,  8,  2,  4,  0,  1,    0,   1,    0,      0,    0,    5, "FB_1_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN,                       DDS_MIN,                     1,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   0,   2,  8,  2,  4,  0,  1,    0,   1,    0,      0,    0,    5, "FB_1_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2500M/2,                   DDS_2500M,                   2,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   1,   2,  8,  4,  2,  0,  2,    3,   2,    3,      0,    3,    5, "FB_2_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/2,                     DDS_MIN,                     2,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   1,   2,  8,  4,  2,  0,  2,    3,   2,    3,      0,    3,    5, "FB_2_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MAX/3-(Fdelta/3),          DDS_MAX-Fdelta,              3,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   3,   2,  8,  4,  2,  0,  3,    3,   3,    7,    112,    7,  117, "FB_3_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2400M/3,                   DDS_2400M,                   3,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   3,   2,  8,  4,  2,  0,  3,    3,   3,    7,    112,    7,  117, "FB_3_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2400M/3-(Fdelta/3),        DDS_2400M-Fdelta,            3,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   3,   2,  8,  4,  2,  0,  3,    3,   3,    7,    112,    7,  117, "FB_3_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/3,                     DDS_MIN,                     3,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   3,   2,  8,  4,  2,  1,  3,    3,   3,    7,    112,    7,  117, "FB_3_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_2400M/4-(Fdelta/4),        DDS_2400M-Fdelta,            4,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   7,   2,  8,  4,  2,  0,  4,    3,   2,    0,      0,    0,    5, "FB_4_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/4,                   DDS_2500M,                   4,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   7,   2,  8,  4,  2,  0,  4,    3,   2,    0,      0,    0,    5, "FB_4_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/4,                     DDS_MIN,                     4,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   7,   2,  8,  4,  2,  0,  4,    3,   2,    0,      0,    0,    5, "FB_4_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/4+(Fdelta/4),        DDS_2500M+Fdelta,            4,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   5,   2,  8,  4,  2,  1,  4,    3,   4,    0,      0,    0,    5, "FB_4_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/4,                     DDS_MAX,                     4,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   5,   2,  8,  4,  2,  1,  4,    3,   4,    0,      0,    0,    5, "FB_4_Max_0" }, 
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MAX/6-(Fdelta/6),          DDS_MAX-Fdelta,              6,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   8,   2,  8,  4,  2,  0,  6,    3,   3,    4,      0,    4,    5, "FB_6_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/6,                     DDS_MAX,                     6,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   8,   2,  8,  4,  2,  0,  6,    3,   3,    4,      0,    4,    5, "FB_6_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2400M/6,                   DDS_2400M,                   6,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   8,   2,  8,  4,  2,  0,  6,    3,   3,    4,      0,    4,    5, "FB_6_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2400M/6-(Fdelta/6),        DDS_2400M-Fdelta,            6,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   8,   2,  8,  4,  2,  0,  6,    3,   3,    4,      0,    4,    5, "FB_6_Min_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/6,                     DDS_MIN,                     6,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   8,   2,  8,  4,  2,  1,  6,    3,   3,    4,      0,    4,    5, "FB_6_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_2400M/8-(Fdelta/8),        DDS_2400M-Fdelta,            8,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   10,  2,  8,  4,  2,  0,  8,    3,   2,    1,      0,    1,    5, "FB_8_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/8,                   DDS_2500M,                   8,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   10,  2,  8,  4,  2,  0,  8,    3,   2,    1,      0,    1,    5, "FB_8_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/8,                     DDS_MIN,                     8,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   10,  2,  8,  4,  2,  0,  8,    3,   2,    1,      0,    1,    5, "FB_8_Min_1" }, 
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/8,                     DDS_MAX,                     8,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   9,   2,  8,  4,  2,  1,  8,    3,   4,    1,      0,    1,    5, "FB_8_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/8+(Fdelta/8),        DDS_2500M+Fdelta,            8,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   9,   2,  8,  4,  2,  1,  8,    3,   4,    1,      0,    1,    5, "FB_8_Min_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/8-(Fdelta/10),         DDS_MIN/8*10-Fdelta,        10,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  0,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_10_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/10,                  DDS_2000M,                  10,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  0,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_10_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/10-(Fdelta/10),      DDS_2000M-Fdelta,           10,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  0,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_10_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/10,                    DDS_MIN,                    10,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  0,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_10_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/12,                    DDS_MAX,                    12,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_12_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/12,                  DDS_2400M,                  12,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_12_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/10-(Fdelta/12),        DDS_MIN/10*12-Fdelta,       12,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_12_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/12-(Fdelta/12),      DDS_2400M-Fdelta,           12,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_12_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/12,                    DDS_MIN,                    12,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_12_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/12-(Fdelta/16),        DDS_MIN/12*16-Fdelta,       16,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_16_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/16,                  DDS_2500M,                  16,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_16_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/16,                    DDS_MIN,                    16,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_16_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/16,                    DDS_MAX,                    16,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_16_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/16+(Fdelta/16),      DDS_2500M+Fdelta,           16,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_16_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/16-(Fdelta/20),        DDS_MIN/16*20-Fdelta,       20,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  1,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_20_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/20,                    DDS_MAX,                    20,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  1,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_20_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/20,                  DDS_2000M,                  20,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  1,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_20_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/20-(Fdelta/20),      DDS_2000M-Fdelta,           20,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  1,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_20_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/20,                    DDS_MIN,                    20,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  1,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_20_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/24,                    DDS_MAX,                    24,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_24_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/24,                  DDS_2400M,                  24,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_24_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/20-(Fdelta/24),        DDS_MIN/20*24-Fdelta,       24,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_24_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/24-(Fdelta/24),      DDS_2400M-Fdelta,           24,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_24_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/24,                    DDS_MIN,                    24,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_24_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/24-(Fdelta/32),        DDS_MIN/24*32-Fdelta,       32,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_32_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/32,                  DDS_2500M,                  32,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_32_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/32,                    DDS_MIN,                    32,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_32_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/32,                    DDS_MAX,                    32,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_32_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/32+(Fdelta/32),      DDS_2500M+Fdelta,           32,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_32_Min_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/32-(Fdelta/40),        DDS_MIN/32*40-Fdelta,       40,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  2,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_40_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/40,                  DDS_2000M,                  40,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  2,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_40_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/40-(Fdelta/40),      DDS_2000M-Fdelta,           40,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  2,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_40_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/40,                    DDS_MIN,                    40,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  2,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_40_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/48,                    DDS_MAX,                    48,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_48_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/48,                  DDS_2400M,                  48,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_48_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/40-(Fdelta/48),        DDS_MIN/40*48-Fdelta,       48,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_48_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/48-(Fdelta/48),      DDS_2400M-Fdelta,           48,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_48_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/48,                    DDS_MIN,                    48,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_48_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/48-(Fdelta/64),        DDS_MIN/48*64-Fdelta,       64,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_64_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/64,                  DDS_2500M,                  64,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_64_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/64,                    DDS_MIN,                    64,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_64_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/64,                    DDS_MAX,                    64,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_64_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/64+(Fdelta/64),      DDS_2500M+Fdelta,           64,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_64_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/64-(Fdelta/80),        DDS_MIN/64*80-Fdelta,       80,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  3,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_80_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/80,                    DDS_MAX,                    80,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  3,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_80_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/80,                  DDS_2000M,                  80,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  3,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_80_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/80-(Fdelta/80),      DDS_2000M-Fdelta,           80,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  3,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_80_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/80,                    DDS_MIN,                    80,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  3,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_80_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/96,                    DDS_MAX,                    96,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_96_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/96,                  DDS_2400M,                  96,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_96_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/80-(Fdelta/96),        DDS_MIN/80*96-Fdelta,       96,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_96_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/96-(Fdelta/96),      DDS_2400M-Fdelta,           96,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_96_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/96,                    DDS_MIN,                    96,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_96_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/96-(Fdelta/128),       DDS_MIN/96*128-Fdelta,     128,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_128_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/128,                 DDS_2500M,                 128,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_128_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/128,                   DDS_MIN,                   128,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_128_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/128,                   DDS_MAX,                   128,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_128_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/128+(Fdelta/128),    DDS_2500M+Fdelta,          128,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_128_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/128-(Fdelta/160),      DDS_MIN/128*160-Fdelta,    160,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  4,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_160_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/160,                   DDS_MAX,                   160,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  4,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_160_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/160,                 DDS_2000M,                 160,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  4,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_160_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/160-(Fdelta/160),    DDS_2000M-Fdelta,          160,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  4,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_160_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/160,                   DDS_MIN,                   160,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  4,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_160_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/192,                   DDS_MAX,                   192,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_192_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/192,                 DDS_2400M,                 192,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_192_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/160-(Fdelta/192),      DDS_MIN/160*192-Fdelta,    192,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_192_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/192-(Fdelta/192),    DDS_2400M-Fdelta,          192,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_192_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/192,                   DDS_MIN,                   192,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_192_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/192-(Fdelta/256),      DDS_MIN/192*256-Fdelta,    256,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_256_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/256,                 DDS_2500M,                 256,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_256_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/256,                   DDS_MIN,                   256,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_256_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/256,                   DDS_MAX,                   256,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_256_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/256+(Fdelta/256),    DDS_2500M+Fdelta,          256,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_256_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/256-(Fdelta/320),      DDS_MIN/256*320-Fdelta,    320,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  5,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_320_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/320,                   DDS_MAX,                   320,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  5,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_320_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/320,                 DDS_2000M,                 320,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  5,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_320_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/320-(Fdelta/320),    DDS_2000M-Fdelta,          320,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  5,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_320_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/320,                   DDS_MIN,                   320,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  5,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_320_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/384,                   DDS_MAX,                   384,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_384_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/384,                 DDS_2400M,                 384,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_384_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/320-(Fdelta/384),      DDS_MIN/320*384-Fdelta,    384,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_384_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/384-(Fdelta/384),    DDS_2400M-Fdelta,          384,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_384_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/384,                   DDS_MIN,                   384,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_384_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/384-(Fdelta/512),      DDS_MIN/384*512-Fdelta,    512,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_512_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/512,                 DDS_2500M,                 512,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_512_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/512,                   DDS_MIN,                   512,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_512_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/512,                   DDS_MAX,                   512,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_512_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/512+(Fdelta/512),    DDS_2500M+Fdelta,          512,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_512_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/512-(Fdelta/640),      DDS_MIN/512*640-Fdelta,    640,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  6,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_640_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/640,                   DDS_MAX,                   640,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  6,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_640_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/640,                 DDS_2000M,                 640,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  6,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_640_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/640-(Fdelta/640),    DDS_2000M-Fdelta,          640,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  6,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_640_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/640,                   DDS_MIN,                   640,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  6,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_640_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/768,                   DDS_MAX,                   768,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_768_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/768,                 DDS_2400M,                 768,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_768_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/640-(Fdelta/768),      DDS_MIN/640*768-Fdelta,    768,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_768_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/768-(Fdelta/768),    DDS_2400M-Fdelta,          768,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_768_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/768,                   DDS_MIN,                   768,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_768_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/768-(Fdelta/1024),     DDS_MIN/768*1024-Fdelta,  1024,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_1024_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/1024,                DDS_2500M,                1024,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_1024_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/1024,                  DDS_MIN,                  1024,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_1024_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/1024,                  DDS_MAX,                  1024,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_1024_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/1024+(Fdelta/1024),  DDS_2500M+Fdelta,         1024,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_1024_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/1024-(Fdelta/1280),    DDS_MIN/1024*1280-Fdelta, 1280,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  7,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_1280_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/1280,                  DDS_MAX,                  1280,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  7,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_1280_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/1280,                DDS_2000M,                1280,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  7,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_1280_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/1280-(Fdelta/1280),  DDS_2000M-Fdelta,         1280,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  7,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_1280_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/1280,                  DDS_MIN,                  1280,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  7,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_1280_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/1536,                  DDS_MAX,                  1536,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_1536_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/1536,                DDS_2400M,                1536,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_1536_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/1280-(Fdelta/1536),    DDS_MIN/1280*1536-Fdelta, 1536,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_1536_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/1536-(Fdelta/1536),  DDS_2400M-Fdelta,         1536,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_1536_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/1536,                  DDS_MIN,                  1536,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_1536_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/1536-(Fdelta/2048),    DDS_MIN/1536*2048-Fdelta, 2048,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_2048_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/2048,                DDS_2500M,                2048,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_2048_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/2048,                  DDS_MIN,                  2048,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_2048_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/2048,                  DDS_MAX,                  2048,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_2048_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/2048+(Fdelta/2048),  DDS_2500M+Fdelta,         2048,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_2048_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/2048-(Fdelta/2560),    DDS_MIN/2048*2560-Fdelta, 2560,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  8,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_2560_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/2560,                  DDS_MAX,                  2560,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  8,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_2560_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/2560,                DDS_2000M,                2560,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  8,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_2560_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/2560-(Fdelta/2560),  DDS_2000M-Fdelta,         2560,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  8,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_2560_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/2560,                  DDS_MIN,                  2560,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  8,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_2560_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/3072,                  DDS_MAX,                  3072,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_3072_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/3072,                DDS_2400M,                3072,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_3072_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/2560-(Fdelta/3072),    DDS_MIN/2560*3072-Fdelta, 3072,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_3072_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/3072-(Fdelta/3072),  DDS_2400M-Fdelta,         3072,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_3072_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/3072,                  DDS_MIN,                  3072,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_3072_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/3072-(Fdelta/4096),    DDS_MIN/3072*4096-Fdelta, 4096,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_4096_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/4096,                DDS_2500M,                4096,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_4096_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/4096,                  DDS_MIN,                  4096,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_4096_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/4096,                  DDS_MAX,                  4096,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_4096_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/4096+(Fdelta/4096),  DDS_2500M+Fdelta,         4096,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_4096_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/4096-(Fdelta/5120),    DDS_MIN/4096*5120-Fdelta, 5120,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  9,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_5120_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/5120,                  DDS_MAX,                  5120,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  9,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_5120_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/5120,                DDS_2000M,                5120,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  9,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_5120_Min_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_2000M/5120-(Fdelta/5120),  DDS_2000M-Fdelta,         5120,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  9,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_5120_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/5120,                  DDS_MIN,                  5120,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  9,   11,  4,  2,  4,  1,  0,  10,   3,  10,    7,     32,    7,   37, "FB_5120_Min_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/6144,                  DDS_MAX,                  6144,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_6144_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/6144,                DDS_2400M,                6144,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_6144_Min_1" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/5120-(Fdelta/6144),    DDS_MIN/5120*6144-Fdelta, 6144,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_6144_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2400M/6144-(Fdelta/6144),  DDS_2400M-Fdelta,         6144,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,   12,  2,  8,  4,  2,  0,  12,   3,   3,    5,      0,    5,    5, "FB_6144_Max_0" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/6144,                  DDS_MIN,                  6144,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,   12,  2,  8,  4,  2,  1,  12,   3,   3,    5,      0,    5,    5, "FB_6144_Min_0" },
    { Success, wdsp_real,  TEST_SAMPLE,     DDS_MIN/6144-(Fdelta/8192),    DDS_MIN/6144*8192-Fdelta, 8192,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_8192_Max_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/8192,                DDS_2500M,                8192,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_8192_Max_1" },
    { Success, wdsp_real,  TEST_SAMP_CONV,  DDS_MIN/8192,                  DDS_MIN,                  8192,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,   14,  2,  8,  4,  2,  0,  16,   3,   2,    2,      0,    2,    5, "FB_8192_Min_1" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_MAX/8192,                  DDS_MAX,                  8192,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_8192_Max_0" },
    { Success, wdsp_real,  TEST_CONVERTER,  DDS_2500M/8192+(Fdelta/8192),  DDS_2500M+Fdelta,         8192,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,   13,  2,  8,  4,  2,  1,  16,   3,   4,    2,      0,    2,    5, "FB_8192_Min_0" }
  };

  std::vector<ClkSubsystemTestInfo> const csti_complex = {
    //                                                                                                     ---hmc---  ------------------SAIL---------------------------   -----------------------ADC-------------------------------
    //    erc,       uct,      utv              usr,                           ucr,                       udf    fcd   scd  F    K  LMask   PLL    M    N   D B2D  Rodr    F   L   M  S  SLR  B1D   CM   CDR  D0S1  D0S2  D1S1  D1S2  comment
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2500M/2,                   DDS_2500M,                   2,     8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   2,    2,  8,  4,  2,  0,  2,   3,   2,   3,      0,    3,    5, "FB_2_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/2,                     DDS_MIN,                     2,     8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   2,    2,  8,  4,  2,  0,  2,   3,   2,   3,      0,    3,    5, "FB_2_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MAX/3-(Fdelta/3),          DDS_MAX-Fdelta,              3,    12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   4,    2,  8,  4,  2,  0,  3,   3,   3,   7,    112,    7,  117, "FB_3_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2400M/3,                   DDS_2400M,                   3,    12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   4,    2,  8,  4,  2,  0,  3,   3,   3,   7,    112,    7,  117, "FB_3_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2400M/3-(Fdelta/3),        DDS_2400M-Fdelta,            3,    12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   4,    2,  8,  4,  2,  0,  3,   3,   3,   7,    112,    7,  117, "FB_3_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/3,                     DDS_MIN,                     3,    12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   4,    2,  8,  4,  2,  1,  3,   3,   3,   7,    112,    7,  117, "FB_3_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/3-(Fdelta/4),          DDS_MIN/3*4-Fdelta,          4,     8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   7,    2,  8,  4,  2,  0,  4,   3,   2,   0,      0,    0,    5, "FB_4_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/4,                   DDS_2500M,                   4,     8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   7,    2,  8,  4,  2,  0,  4,   3,   2,   0,      0,    0,    5, "FB_4_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/4,                     DDS_MIN,                     4,     8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   7,    2,  8,  4,  2,  0,  4,   3,   2,   0,      0,    0,    5, "FB_4_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/4,                     DDS_MAX,                     4,    16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   6,    2,  8,  4,  2,  1,  4,   3,   4,   0,      0,    0,    5, "FB_4_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/4+(Fdelta/4),        DDS_2500M+Fdelta,            4,    16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   6,    2,  8,  4,  2,  1,  4,   3,   4,   0,      0,    0,    5, "FB_4_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MAX/6-(Fdelta/6),          DDS_MAX-Fdelta,              6,    12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   8,    2,  8,  4,  2,  0,  6,   3,   3,   4,      0,    4,    5, "FB_6_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/6,                     DDS_MAX,                     6,    12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   8,    2,  8,  4,  2,  0,  6,   3,   3,   4,      0,    4,    5, "FB_6_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2400M/6,                   DDS_2400M,                   6,    12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   8,    2,  8,  4,  2,  0,  6,   3,   3,   4,      0,    4,    5, "FB_6_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2400M/6-(Fdelta/6),        DDS_2400M-Fdelta,            6,    12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   8,    2,  8,  4,  2,  0,  6,   3,   3,   4,      0,    4,    5, "FB_6_Min_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/6,                     DDS_MIN,                     6,    12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   8,    2,  8,  4,  2,  1,  6,   3,   3,   4,      0,    4,    5, "FB_6_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/6-(Fdelta/8),          DDS_MIN/6*8-Fdelta,          8,     8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,  10,    2,  8,  4,  2,  0,  8,   3,   2,   1,      0,    1,    5, "FB_8_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/8,                   DDS_2500M,                   8,     8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,  10,    2,  8,  4,  2,  0,  8,   3,   2,   1,      0,    1,    5, "FB_8_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/8,                     DDS_MIN,                     8,     8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,  10,    2,  8,  4,  2,  0,  8,   3,   2,   1,      0,    1,    5, "FB_8_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/8,                     DDS_MAX,                     8,    16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   9,    2,  8,  4,  2,  1,  8,   3,   4,   1,      0,    1,    5, "FB_8_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/8+(Fdelta/8),        DDS_2500M+Fdelta,            8,    16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,   9,    2,  8,  4,  2,  1,  8,   3,   4,   1,      0,    1,    5, "FB_8_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/8-(Fdelta/10),         DDS_MIN/8*10-Fdelta,         10,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  0,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_10_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/10,                    DDS_MAX,                     10,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  0,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_10_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/10,                  DDS_2000M,                   10,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  0,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_10_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/10-(Fdelta/10),      DDS_2000M-Fdelta,            10,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  0,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_10_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/10,                    DDS_MIN,                     10,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  0,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_10_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/12,                    DDS_MAX,                     12,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_12_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/12,                  DDS_2400M,                   12,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_12_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/10-(Fdelta/12),        DDS_MIN/10*12-Fdelta,        12,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_12_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/12-(Fdelta/12),      DDS_2400M-Fdelta,            12,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_12_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/12,                    DDS_MIN,                     12,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_12_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/12-(Fdelta/16),        DDS_MIN/12*16-Fdelta,        16,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_16_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/16,                  DDS_2500M,                   16,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_16_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/16,                    DDS_MIN,                     16,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_16_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/16,                    DDS_MAX,                     16,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_16_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/16+(Fdelta/16),      DDS_2500M+Fdelta,            16,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  0,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_16_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/16-(Fdelta/20),        DDS_MIN/16*20-Fdelta,        20,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  1,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_20_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/20,                    DDS_MAX,                     20,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  1,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_20_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/20,                  DDS_2000M,                   20,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  1,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_20_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/20-(Fdelta/20),      DDS_2000M-Fdelta,            20,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  1,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_20_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/20,                    DDS_MIN,                     20,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  1,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_20_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/24,                    DDS_MAX,                     24,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_24_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/24,                  DDS_2400M,                   24,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_24_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/20-(Fdelta/24),        DDS_MIN/20*24-Fdelta,        24,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_24_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/24-(Fdelta/24),      DDS_2400M-Fdelta,            24,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_24_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/24,                    DDS_MIN,                     24,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_24_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/24-(Fdelta/32),        DDS_MIN/24*32-Fdelta,        32,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_32_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/32,                  DDS_2500M,                   32,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_32_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/32,                    DDS_MIN,                     32,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  1,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_32_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/32,                    DDS_MAX,                     32,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_32_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/32+(Fdelta/32),      DDS_2500M+Fdelta,            32,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  1,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_32_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/32-(Fdelta/40),        DDS_MIN/32*40-Fdelta,        40,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  2,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_40_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/40,                    DDS_MAX,                     40,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  2,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_40_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/40,                  DDS_2000M,                   40,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  2,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_40_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/40-(Fdelta/40),      DDS_2000M-Fdelta,            40,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  2,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_40_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/40,                    DDS_MIN,                     40,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  2,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_40_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/48,                    DDS_MAX,                     48,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_48_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/48,                  DDS_2400M,                   48,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_48_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/40-(Fdelta/48),        DDS_MIN/40*48-Fdelta,        48,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_48_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/48-(Fdelta/48),      DDS_2400M-Fdelta,            48,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_48_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/48,                    DDS_MIN,                     48,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_48_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/48-(Fdelta/64),        DDS_MIN/48*64-Fdelta,        64,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_64_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/64,                  DDS_2500M,                   64,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_64_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/64,                    DDS_MIN,                     64,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  2,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_64_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/64,                    DDS_MAX,                     64,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_64_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/64+(Fdelta/64),      DDS_2500M+Fdelta,            64,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  2,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_64_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/64-(Fdelta/80),        DDS_MIN/64*80-Fdelta,        80,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  3,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_80_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/80,                    DDS_MAX,                     80,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  3,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_80_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/80,                  DDS_2000M,                   80,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  3,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_80_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/80-(Fdelta/80),      DDS_2000M-Fdelta,            80,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  3,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_80_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/80,                    DDS_MIN,                     80,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  3,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_80_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/96,                    DDS_MAX,                     96,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_96_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/96,                  DDS_2400M,                   96,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_96_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/80-(Fdelta/96),        DDS_MIN/80*96-Fdelta,        96,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_96_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/96-(Fdelta/96),      DDS_2400M-Fdelta,            96,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_96_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/96,                    DDS_MIN,                     96,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_96_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/96-(Fdelta/128),       DDS_MIN/96*128-Fdelta,      128,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_128_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/128,                 DDS_2500M,                  128,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_128_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/128,                   DDS_MIN,                    128,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  3,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_128_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/128,                   DDS_MAX,                    128,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_128_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/128+(Fdelta/128),    DDS_2500M+Fdelta,           128,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  3,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_128_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/128-(Fdelta/160),      DDS_MIN/128*160-Fdelta,     160,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  4,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_160_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/160,                   DDS_MAX,                    160,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  4,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_160_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/160,                 DDS_2000M,                  160,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  4,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_160_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/160-(Fdelta/160),    DDS_2000M-Fdelta,           160,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  4,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_160_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/160,                   DDS_MIN,                    160,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  4,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_160_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/192,                   DDS_MAX,                    192,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_192_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/192,                 DDS_2400M,                  192,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_192_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/160-(Fdelta/192),      DDS_MIN/160*192-Fdelta,     192,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_192_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/192-(Fdelta/192),    DDS_2400M-Fdelta,           192,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_192_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/192,                   DDS_MIN,                    192,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_192_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/192-(Fdelta/256),      DDS_MIN/192*256-Fdelta,     256,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_256_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/256,                 DDS_2500M,                  256,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_256_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/256,                   DDS_MIN,                    256,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  4,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_256_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/256,                   DDS_MAX,                    256,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_256_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/256+(Fdelta/256),    DDS_2500M+Fdelta,           256,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  4,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_256_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/256-(Fdelta/320),      DDS_MIN/256*320-Fdelta,     320,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  5,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_320_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/320,                   DDS_MAX,                    320,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  5,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_320_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/320,                 DDS_2000M,                  320,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  5,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_320_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/320-(Fdelta/320),    DDS_2000M-Fdelta,           320,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  5,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_320_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/320,                   DDS_MIN,                    320,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  5,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_320_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/384,                   DDS_MAX,                    384,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_384_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/384,                 DDS_2400M,                  384,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_384_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/320-(Fdelta/384),      DDS_MIN/320*384-Fdelta,     384,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_384_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/384-(Fdelta/384),    DDS_2400M-Fdelta,           384,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_384_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/384,                   DDS_MIN,                    384,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_384_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/384-(Fdelta/512),      DDS_MIN/384*512-Fdelta,     512,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_512_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/512,                 DDS_2500M,                  512,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_512_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/512,                   DDS_MIN,                    512,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  5,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_512_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/512,                   DDS_MAX,                    512,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_512_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/512+(Fdelta/512),    DDS_2500M+Fdelta,           512,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  5,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_512_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/512-(Fdelta/640),      DDS_MIN/512*640-Fdelta,     640,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  6,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_640_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/640,                   DDS_MAX,                    640,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  6,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_640_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/640,                 DDS_2000M,                  640,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  6,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_640_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/640-(Fdelta/640),    DDS_2000M-Fdelta,           640,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  6,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_640_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/640,                   DDS_MIN,                    640,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  6,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_640_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/768,                   DDS_MAX,                    768,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_768_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/768,                 DDS_2400M,                  768,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_768_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/640-(Fdelta/768),      DDS_MIN/640*768-Fdelta,     768,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_768_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/768-(Fdelta/768),    DDS_2400M-Fdelta,           768,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_768_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/768,                   DDS_MIN,                    768,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_768_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/768-(Fdelta/1024),     DDS_MIN/768*1024-Fdelta,   1024,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_1024_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/1024,                DDS_2500M,                 1024,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_1024_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/1024,                  DDS_MIN,                   1024,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  6,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_1024_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/1024,                  DDS_MAX,                   1024,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_1024_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/1024+(Fdelta/1024),  DDS_2500M+Fdelta,          1024,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  6,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_1024_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/1024-(Fdelta/1280),    DDS_MIN/1024*1280-Fdelta,  1280,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  7,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_1280_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/1280,                  DDS_MAX,                   1280,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  7,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_1280_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/1280,                DDS_2000M,                 1280,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  7,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_1280_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/1280-(Fdelta/1280),  DDS_2000M-Fdelta,          1280,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  7,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_1280_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/1280,                  DDS_MIN,                   1280,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  7,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_1280_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/1536,                  DDS_MAX,                   1536,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_1536_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/1536,                DDS_2400M,                 1536,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_1536_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/1280-(Fdelta/1536),    DDS_MIN/1280*1536-Fdelta,  1536,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_1536_Max_0" }, // TODO: Sukh-Manually verify this is correct
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/1536-(Fdelta/1536),  DDS_2400M-Fdelta        ,  1536,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_1536_Max_0" }, // TODO: Sukh-Manually verify this is correct
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/1536,                  DDS_MIN,                   1536,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_1536_Min_0" }, // TODO: Sukh-Manually verify this is correct
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/1536-(Fdelta/2048),    DDS_MIN/1536*2048-Fdelta,  2048,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_2048_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/2048,                DDS_2500M,                 2048,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_2048_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/2048,                  DDS_MIN,                   2048,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  7,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_2048_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/2048,                  DDS_MAX,                   2048,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_2048_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/2048+(Fdelta/2048),  DDS_2500M+Fdelta,          2048,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  7,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_2048_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/2048-(Fdelta/2560),    DDS_MIN/2048*2560-Fdelta,  2560,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  8,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_2560_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/2560,                  DDS_MAX,                   2560,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  8,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_2560_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/2560,                DDS_2000M,                 2560,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  8,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_2560_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/2560-(Fdelta/2560),  DDS_2000M-Fdelta,          2560,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  8,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_2560_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/2560,                  DDS_MIN,                   2560,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  8,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_2560_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/3072,                  DDS_MAX,                   3072,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_3072_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/3072,                DDS_2400M,                 3072,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_3072_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/2560-(Fdelta/3072),    DDS_MIN/2560*3072-Fdelta,  3072,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_3072_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/3072-(Fdelta/3072),  DDS_2400M-Fdelta,          3072,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_3072_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/3072,                  DDS_MIN,                   3072,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_3072_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/3072-(Fdelta/4096),    DDS_MIN/3072*4096-Fdelta,  4096,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_4096_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/4096,                DDS_2500M,                 4096,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_4096_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/4096,                  DDS_MIN,                   4096,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  8,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_4096_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/4096,                  DDS_MAX,                   4096,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_4096_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/4096+(Fdelta/4096),  DDS_2500M+Fdelta,          4096,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  8,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_4096_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/4096-(Fdelta/5120),    DDS_MIN/4096*5120-Fdelta,  5120,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  9,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_5120_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/5120,                  DDS_MAX,                   5120,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  9,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_5120_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/5120,                DDS_2000M,                 5120,   10,   15,  4,  32,  0x03, QPLL1,  1,  40,  1,  9,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_5120_Min_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_2000M/5120-(Fdelta/5120),  DDS_2000M-Fdelta,          5120,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  9,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_5120_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/5120,                  DDS_MIN,                   5120,   10,   15,  4,  32,  0x03, QPLL0,  1,  80,  2,  9,  11,    4,  2,  4,  1,  0, 10,   3,  10,   7,     32,    7,   37, "FB_5120_Min_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/6144,                  DDS_MAX,                   6144,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_6144_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/6144,                DDS_2400M,                 6144,   12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_6144_Min_1" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/5120-(Fdelta/6144),    DDS_MIN/5120*6144-Fdelta,  6144,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_6144_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2400M/6144-(Fdelta/6144),  DDS_2400M-Fdelta,          6144,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,  12,    2,  8,  4,  2,  0, 12,   3,   3,   5,      0,    5,    5, "FB_6144_Max_0" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/6144,                  DDS_MIN,                   6144,   12,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,  12,    2,  8,  4,  2,  1, 12,   3,   3,   5,      0,    5,    5, "FB_6144_Min_0" },
    { Success, wdsp_complex,  TEST_SAMPLE,     DDS_MIN/6144-(Fdelta/8192),    DDS_MIN/6144*8192-Fdelta,  8192,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_8192_Max_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/8192,                DDS_2500M,                 8192,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_8192_Max_1" },
    { Success, wdsp_complex,  TEST_SAMP_CONV,  DDS_MIN/8192,                  DDS_MIN,                   8192,    8,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  9,  14,    2,  8,  4,  2,  0, 16,   3,   2,   2,      0,    2,    5, "FB_8192_Min_1" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_MAX/8192,                  DDS_MAX,                   8192,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_8192_Max_0" },
    { Success, wdsp_complex,  TEST_CONVERTER,  DDS_2500M/8192+(Fdelta/8192),  DDS_2500M+Fdelta,          8192,   16,   12,  2,  32,  0xFF, QPLL0,  1,  80,  2,  9,  13,    2,  8,  4,  2,  1, 16,   3,   4,   2,      0,    2,    5, "FB_8192_Min_0" }
  };

  std::vector<unsigned> const validDecimations {
      1,    2,    3,    4,    6,    8,   10,   12,   16,
     20,   24,   32,   40,   48,   64,   80,   96,  128,
    160,  192,  256,  320,  384,  512,  640,  768, 1024,
   1280, 1536, 2048, 2560, 3072, 4096, 5120, 6144, 8192
  };

  void printIncorrectInitialHwStates(WDSPSupport::IncorrectClockHwStates hwState)
  {
    for(auto failReg : hwState) {
      cout << std::setw(4)  << std::setfill(' ') << std::get<0>(failReg) << ": Slot:" 
        << std::setw(2)  << std::setfill(' ') << std::hex << std::get<1>(failReg) << " RegBus:" 
        << std::setw(10) << std::setfill(' ') << std::hex << std::get<2>(failReg) << " Addr:" 
        << std::setw(4)  << std::setfill(' ') << std::hex << std::get<3>(failReg) << " Act:" 
        << std::setw(5)  << std::setfill(' ') << std::hex << std::get<4>(failReg) << " Exp:" 
        << std::setw(5)  << std::setfill(' ') << std::hex << std::get<5>(failReg) << std::endl;
    }
  }

  const unsigned int digGainTable[64] = { 7, 7, 7, 7, 7, 7, 7, 7,
                                          7, 7, 7, 7, 7, 7, 7, 7,
                                          7, 7, 7, 7, 7, 7, 7, 7,
                                          7, 7, 7, 7, 7, 7, 7, 7,
                                          7, 7, 7, 7, 7, 7, 7, 7,
                                          7, 7, 7, 7, 7, 7, 7, 7,
                                          7, 7, 7, 7, 7, 7, 7, 7,
                                          7, 7, 7, 7, 7, 7, 7, 7 };
  
  // Define the Chip Decimation Ratio to be programmed to the ADC (Addr.
  // 0x201), from given Block_1_Decimation
  std::map<int,int> chipDecRatio = { {1, 0},   {2, 1},   {3, 8},   {4, 2},
                                     {5, 5},   {6, 9},   {8, 3},   {10, 6},
                                     {12, 10}, {15, 7},  {16, 4},  {20, 13},
                                     {24, 11}, {30, 14}, {40, 15}, {48, 12}  };
}

TEST(WDSPDebugManagerMethods)
{
  PrintTestName();
  const char* const wdsp_dig_debug = "WDSP_DIG_DEBUG";
  static char env_WDSP_DIG_DEBUG[256];

  // SPR179942 - Prevent multiple processes from running this test concurrently
  // - multiple processes (by the same or different users) running on the same host can interfere with each other where the log file content checking occurs
  // - multiple processes (by the same or different users) running on the same domain (aka site) but different hosts can interfere with each other where the log file content checking occurs

  std::string test_lock_name(wdspDbgMgr.getLogFileLocation());
  test_lock_name.erase(test_lock_name.rfind('/'));  // erase from the last pathname seperator to the end of the string
  test_lock_name += "/test_WDSPDebugManagerMethods.lock";
  int const lock_file_mode(S_IRWXU|S_IRWXG|S_IRWXO);
  int fd_lockfile = open(test_lock_name.c_str(), O_CREAT, lock_file_mode);

  if ( 0 <= fd_lockfile ) {
    int flock_rc = flock(fd_lockfile, LOCK_EX);
    if ( 0 != flock_rc ) {
      std::cout << "Error: Can't lock " << test_lock_name  << ", errno(" << errno << ")." << std::endl;
      VERBOSE_CHECK_EQUAL(0, flock_rc);
    }
  } else {
    std::cout << "Error: Can't create " << test_lock_name  << ", errno(" << errno << ")." << std::endl;
    VERBOSE_CHECK(0 <= fd_lockfile);
  }

  std::string logFile(wdspDbgMgr.getLogFileLocation());
  std::cout << "Log File Location : " << logFile << std::endl;

  std::string debugFile(wdspDbgMgr.getDebugFileLocation());
  std::cout << "Debug File Location : " << debugFile << std::endl;

  // Check Verbosity handling
  {
    uint32_t debugMgr_VerboseLevel[2] = { 0, 0 };
    debugMgr_VerboseLevel[0] = wdspDbgMgr.getVerboseLevel();         // get the currently active value
    uint32_t newVerboseLevel = debugMgr_VerboseLevel[0] + 2; 
    snprintf(env_WDSP_DIG_DEBUG, sizeof(env_WDSP_DIG_DEBUG), "%s=%d", wdsp_dig_debug, newVerboseLevel);
    putenv(env_WDSP_DIG_DEBUG);                                      // setup a different verbosity level
    wdspDbgMgr.refresh();                                            // cause the detected verbosity level to be updated 
    debugMgr_VerboseLevel[1] = wdspDbgMgr.getVerboseLevel();         // get the currently active value
    VERBOSE_CHECK_EQUAL(newVerboseLevel, debugMgr_VerboseLevel[1]);
    snprintf(env_WDSP_DIG_DEBUG, sizeof(env_WDSP_DIG_DEBUG), "%s=%d", wdsp_dig_debug, debugMgr_VerboseLevel[0]);
    putenv(env_WDSP_DIG_DEBUG);                                      // restore the previous verbosity level
    wdspDbgMgr.refresh();                                            // cause the detected verbosity level to be updated
    VERBOSE_CHECK_EQUAL(debugMgr_VerboseLevel[0], wdspDbgMgr.getVerboseLevel());
  }

  // Check WDSP_LOG handling
  // - get the size of the log file before we make an entry
  // - make an entry in the log file
  // - confirm the size of the file increased by the expected amount
  //   - the expected amount has 3 characters added by the WDSP_LOG method: square brackets and a newline
  {
    off_t logSize(0), newLogSize(0);
    struct stat sb;
    if ( 0 == stat(logFile.c_str(), &sb) ) {
      logSize = sb.st_size;
    }
    std::ostringstream logMsg;
    time_t tNow(time(NULL));
    logMsg << ctime(&tNow) << "    EUT of wdspDbgMgr.WDSP_LOG()";
    size_t logMsgLength(strlen(logMsg.str().c_str()));
    wdspDbgMgr.WDSP_LOG("%s", logMsg.str().c_str());
    if ( 0 == stat(logFile.c_str(), &sb) ) {
      newLogSize = sb.st_size;
    }
    VERBOSE_CHECK_EQUAL((logSize + logMsgLength + 3), newLogSize);
  }

  // Check ActiveStatus handling
  bool debugMgr_ActiveStatus[2] = { false, false };

  enum WDSP_FILTER_INDEX
  {
    WDSP_FI_DEBUG,
    WDSP_FI_TRACE,
    WDSP_FI_INFO,
    WDSP_FI_FILE,
    WDSP_FI_DUMP,
    WDSP_FI_HARDWARE,
    WDSP_FI_KAYAK,
    WDSP_FI_CLK_MODULE,
    WDSP_FI_SAILBOAT,
    WDSP_FI_REGISTERS,
    WDSP_FI_CAL,
  };

  struct debugFilter {
    bool exists;
    WDSP_DEBUG_TYPE flag;
    const char* const filterLoc;
  } debugFilters[] = {
    { false, WDSP_DEBUG_OFF,        "/tmp/WDSP_DEBUG" },
    { false, WDSP_DEBUG_TRACE,      "/tmp/WDSP_DEBUG_TRACE" },
    { false, WDSP_DEBUG_INFO,       "/tmp/WDSP_DEBUG_INFO" },
    { false, WDSP_DEBUG_FILE,       "/tmp/WDSP_DEBUG_FILE" },
    { false, WDSP_DEBUG_DUMP,       "/tmp/WDSP_DEBUG_DUMP" },
    { false, WDSP_DEBUG_HARDWARE,   "/tmp/WDSP_DEBUG_HARDWARE" },
    { false, WDSP_DEBUG_KAYAK,      "/tmp/WDSP_DEBUG_KAYAK" },
    { false, WDSP_DEBUG_CLK_MODULE, "/tmp/WDSP_DEBUG_CLK_MODULE" },
    { false, WDSP_DEBUG_SAILBOAT,   "/tmp/WDSP_DEBUG_SAILBOAT" },
    { false, WDSP_DEBUG_REGISTERS,  "/tmp/WDSP_DEBUG_REGISTERS" },
    { false, WDSP_DEBUG_CAL,        "/tmp/WDSP_DEBUG_CAL" },
  };
  uint16_t const numFilters(sizeof(debugFilters) / sizeof(struct debugFilter));

  for ( uint16_t i(0); i < numFilters; ++i ) {
    debugFilters[i].exists = (0 == access(debugFilters[i].filterLoc, F_OK));
    if ( (WDSP_FI_DEBUG != i) && debugFilters[i].exists )
      debugMgr_ActiveStatus[0] = true;
  }
  if ( !debugFilters[WDSP_FI_DEBUG].exists ) {
    debugMgr_ActiveStatus[0] = false;
  }
  debugMgr_ActiveStatus[1] = wdspDbgMgr.isDebugActive();
  VERBOSE_CHECK_EQUAL(debugMgr_ActiveStatus[0], debugMgr_ActiveStatus[1]);

  // Check WDSP_DEBUG handling
  {
    // Ensure needed filters are present to enable WDSP_DEBUG file updates
    bool refreshNeeded(false);
    std::vector<WDSP_FILTER_INDEX> filtersNeeded = { WDSP_FI_DEBUG, WDSP_FI_TRACE, WDSP_FI_INFO, WDSP_FI_FILE };
    for ( auto filterIdx : filtersNeeded ) {
      if ( !debugFilters[filterIdx].exists ) {
        FILE* f = fopen(debugFilters[filterIdx].filterLoc, "a"); 
        VERBOSE_CHECK(NULL != f);
        if ( NULL != f ) {
          fclose(f);
          refreshNeeded = true;
        } else {
          std::cout << "Error: Can't create " << debugFilters[filterIdx].filterLoc << ", errno(" << errno << ")." << std::endl;
        }
      }
    }
    if ( refreshNeeded ) {
      wdspDbgMgr.refresh();
    }
    // Check the form of WDSP_DEBUG() that does NOT take a WDSP_DEBUG_TYPE parameter
    // - get the size of the debug file before we make an entry
    // - make an entry in the debug file
    // - confirm the size of the file increased by the expected amount
    //   - the expected amount has 1 character added by the WDSP_DEBUG method: a newline
    {
      off_t logSize(0), newLogSize(0);
      struct stat sb;
      if ( 0 == stat(debugFile.c_str(), &sb) ) {
        logSize = sb.st_size;
      }
      std::ostringstream logMsg;
      time_t tNow(time(NULL));
      logMsg << ctime(&tNow) << "    EUT of wdspDbgMgr.WDSP_DEBUG()";
      size_t logMsgLength(strlen(logMsg.str().c_str()));
      wdspDbgMgr.WDSP_DEBUG("%s", logMsg.str().c_str());
      if ( 0 == stat(debugFile.c_str(), &sb) ) {
        newLogSize = sb.st_size;
      }
      VERBOSE_CHECK_EQUAL((logSize + logMsgLength + 1), newLogSize);
    }
    // Check the form of WDSP_DEBUG() that DOES take a WDSP_DEBUG_TYPE parameter
    // - get the size of the debug file before we make an entry
    // - invoke the WDSP_DEBUG() with a flag that does not have its filter enabled
    // - confirm the size of the file did not change
    // - make an entry in the debug file
    // - confirm the size of the file increased by the expected amount
    //   - the expected amount has 1 character added by the WDSP_DEBUG method: a newline
    {
      off_t logSize(0), newLogSize(0);
      struct stat sb;
      if ( 0 == stat(debugFile.c_str(), &sb) ) {
        logSize = sb.st_size;
      }
      std::ostringstream logMsg;
      time_t tNow(time(NULL));
      logMsg << ctime(&tNow) << "    EUT of wdspDbgMgr.WDSP_DEBUG(WDSP_DEBUG_OFF, ...)";
      size_t logMsgLength(strlen(logMsg.str().c_str()));
      wdspDbgMgr.WDSP_DEBUG(WDSP_DEBUG_OFF, "%s", logMsg.str().c_str());
      if ( 0 == stat(debugFile.c_str(), &sb) ) {
        newLogSize = sb.st_size;
      }
      VERBOSE_CHECK_EQUAL(logSize, newLogSize);
    }
    {
      off_t logSize(0), newLogSize(0);
      struct stat sb;
      if ( 0 == stat(debugFile.c_str(), &sb) ) {
        logSize = sb.st_size;
      }
      std::ostringstream logMsg;
      time_t tNow(time(NULL));
      logMsg << ctime(&tNow) << "    EUT of wdspDbgMgr.WDSP_DEBUG(WDSP_DEBUG_INFO, ...)";
      size_t logMsgLength(strlen(logMsg.str().c_str()));
      wdspDbgMgr.WDSP_DEBUG(WDSP_DEBUG_INFO, "%s", logMsg.str().c_str());
      if ( 0 == stat(debugFile.c_str(), &sb) ) {
        newLogSize = sb.st_size;
      }
      VERBOSE_CHECK_EQUAL((logSize + logMsgLength + 1), newLogSize);
    }
    // Check that disabling the master filter does prevent debug File updates
    // - disable the master filter
    // - get the size of the debug file before we try to make an entry
    // - invoke the WDSP_DEBUG()
    // - confirm the size of the file did not change
    {
      std::string mf(debugFilters[WDSP_FI_DEBUG].filterLoc); 
      std::string mfDisabled = mf + ".disabled";
      link(mf.c_str(), mfDisabled.c_str());
      unlink(mf.c_str());
      wdspDbgMgr.refresh();
      off_t logSize(0), newLogSize(0);
      struct stat sb;
      if ( 0 == stat(debugFile.c_str(), &sb) ) {
        logSize = sb.st_size;
      }
      std::ostringstream logMsg;
      time_t tNow(time(NULL));
      logMsg << ctime(&tNow) << "    EUT of disabled wdspDbgMgr.WDSP_DEBUG()";
      size_t logMsgLength(strlen(logMsg.str().c_str()));
      wdspDbgMgr.WDSP_DEBUG("%s", logMsg.str().c_str());
      if ( 0 == stat(debugFile.c_str(), &sb) ) {
        newLogSize = sb.st_size;
      }
      VERBOSE_CHECK_EQUAL(logSize, newLogSize);
      link(mfDisabled.c_str(), mf.c_str());
      unlink(mfDisabled.c_str());
    }
    // Restore the filters to their state at the start of the test
    for ( auto filterIdx : filtersNeeded ) {
      if ( !debugFilters[filterIdx].exists ) {
        unlink(debugFilters[filterIdx].filterLoc);
      }
    }
    wdspDbgMgr.refresh();
    debugMgr_ActiveStatus[1] = wdspDbgMgr.isDebugActive();
    VERBOSE_CHECK_EQUAL(debugMgr_ActiveStatus[0], debugMgr_ActiveStatus[1]);
  }

  if ( 0 <= fd_lockfile ) {
    flock(fd_lockfile, LOCK_UN);  // release the lock so other processes can get it
    close(fd_lockfile);
  }
}

TEST(GetClockSubsystemInfoFromSampleRate)
{
  PrintTestName();
  Clk_Subsystem_Info csi;

  // Negative scenario checks
  // [a]  as appropriate (i.e. endpoint is not in a different range),
  //      add checks for endpoints of the ranges +- Fdelta yield InvalidRate
  // [b]  see if InvalidSLR condition can occur.
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_real, (DDS_MIN-Fdelta),     csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_real, (DDS_2500M/2+Fdelta), csi));

  // add equivalent test scenarios for each unsupported complex frequency band.
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_complex, (DDS_MIN-Fdelta),       csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_complex, (DDS_2500M/2+Fdelta),   csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_complex, (DDS_MAX+Fdelta),       csi));

  // Positive scenario checks
  // [a]  add checks for endpoints of the ranges yield Success and correct information is returned

  // Test supported real frequency bands
  for ( int i(0); i < csti_real.size(); ++i ) {
    std::stringstream ss;
    // std::cout << "i = " << i << std::endl;
    ss << ((wdsp_real == csti_real[i].userCaptureType) ? "Real: " : "Complex: ") << csti_real[i].comment;
    subTestHeader(ss.str());

    // Some entries in csti_real can only be tested via converter rate and decimation.
    // skip those entries in this test.
 
    if (csti_real[i].userTestValid == TEST_CONVERTER) {
      continue;
    }

    clearClkSubsystemInfo(csi);
    CHECK_EQUAL(csti_real[i].expectRc, GetClkSubsystemInfo(csti_real[i].userCaptureType, csti_real[i].userSampleRate, csi));
    CHECK_EQUAL(csti_real[i].expectCSI.sampleRate,                     csi.sampleRate);
    CHECK_EQUAL(csti_real[i].expectCSI.converterRate,                  csi.converterRate);
    CHECK_EQUAL(csti_real[i].expectCSI.decimationFactor,               csi.decimationFactor);
    CHECK_EQUAL(csti_real[i].expectCSI.captureType,                    csi.captureType);
    CHECK_EQUAL(csti_real[i].expectCSI.hmc.fpgaClkDiv,                 csi.hmc.fpgaClkDiv);
    CHECK_EQUAL(csti_real[i].expectCSI.hmc.sysrefClkDiv,               csi.hmc.sysrefClkDiv);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.F,                         csi.sail.F);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.K,                         csi.sail.K);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.L,                         csi.sail.L);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.PLL_Select,                csi.sail.PLL_Select);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.M,                         csi.sail.M);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.N,                         csi.sail.N);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.D,                         csi.sail.D);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.Block2_Decimation,         csi.sail.Block2_Decimation);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.reorderDataSelect,         csi.sail.reorderDataSelect);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.F,                          csi.adc.F);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.L,                          csi.adc.L);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.M,                          csi.adc.M);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.S,                          csi.adc.S);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.SLR,                        csi.adc.SLR);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.SLR_Freq_Hz,                csi.adc.SLR_Freq_Hz);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.Block1_Decimation,          csi.adc.Block1_Decimation);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.Chip_Mode,                  csi.adc.Chip_Mode);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.Chip_Decimation_Ratio,      csi.adc.Chip_Decimation_Ratio);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.DDC0_Decimation_Rate_Sel1,  csi.adc.DDC0_Decimation_Rate_Sel1);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.DDC0_Decimation_Rate_Sel2,  csi.adc.DDC0_Decimation_Rate_Sel2);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.DDC1_Decimation_Rate_Sel1,  csi.adc.DDC1_Decimation_Rate_Sel1);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.DDC1_Decimation_Rate_Sel2,  csi.adc.DDC1_Decimation_Rate_Sel2);

#if DEBUG_INFO
    // dump each info so we can see all variables.
    WDSPSupport::reference().DumpCsi(csi);
    std::cout << std::endl;
#endif
  }

  // Test supported real frequency bands
  for ( int i(0); i < csti_complex.size(); ++i ) {
    std::stringstream ss;
    ss << ((wdsp_real == csti_complex[i].userCaptureType) ? "Real: " : "Complex: ") << csti_complex[i].comment;
    // std::cout << "i = " << i << std::endl;
    subTestHeader(ss.str());

    // Some entries in csti_complex can only be tested via converter rate and decimation.
    // skip those entries in this test.
 
    if (csti_complex[i].userTestValid == TEST_CONVERTER) {
      continue;
    }

    clearClkSubsystemInfo(csi);
    CHECK_EQUAL(csti_complex[i].expectRc, GetClkSubsystemInfo(csti_complex[i].userCaptureType, csti_complex[i].userSampleRate, csi));
    CHECK_EQUAL(csti_complex[i].expectCSI.sampleRate,                     csi.sampleRate);
    CHECK_EQUAL(csti_complex[i].expectCSI.converterRate,                  csi.converterRate);
    CHECK_EQUAL(csti_complex[i].expectCSI.decimationFactor,               csi.decimationFactor);
    CHECK_EQUAL(csti_complex[i].expectCSI.captureType,                    csi.captureType);
    CHECK_EQUAL(csti_complex[i].expectCSI.hmc.fpgaClkDiv,                 csi.hmc.fpgaClkDiv);
    CHECK_EQUAL(csti_complex[i].expectCSI.hmc.sysrefClkDiv,               csi.hmc.sysrefClkDiv);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.F,                         csi.sail.F);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.K,                         csi.sail.K);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.L,                         csi.sail.L);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.PLL_Select,                csi.sail.PLL_Select);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.M,                         csi.sail.M);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.N,                         csi.sail.N);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.D,                         csi.sail.D);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.Block2_Decimation,         csi.sail.Block2_Decimation);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.reorderDataSelect,         csi.sail.reorderDataSelect);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.F,                          csi.adc.F);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.L,                          csi.adc.L);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.M,                          csi.adc.M);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.S,                          csi.adc.S);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.SLR,                        csi.adc.SLR);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.SLR_Freq_Hz,                csi.adc.SLR_Freq_Hz);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.Block1_Decimation,          csi.adc.Block1_Decimation);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.Chip_Mode,                  csi.adc.Chip_Mode);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.Chip_Decimation_Ratio,      csi.adc.Chip_Decimation_Ratio);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.DDC0_Decimation_Rate_Sel1,  csi.adc.DDC0_Decimation_Rate_Sel1);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.DDC0_Decimation_Rate_Sel2,  csi.adc.DDC0_Decimation_Rate_Sel2);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.DDC1_Decimation_Rate_Sel1,  csi.adc.DDC1_Decimation_Rate_Sel1);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.DDC1_Decimation_Rate_Sel2,  csi.adc.DDC1_Decimation_Rate_Sel2);
#if DEBUG_INFO
    // dump each info so we can see all variables.
    WDSPSupport::reference().DumpCsi(csi);
    std::cout << std::endl;
#endif
  }
}

TEST(GetClockSubsystemInfoFromConverterRate)
{
  PrintTestName();
  unsigned const MaxDecimation(8193);  // 1 past max to test that over the max will fail.
  Clk_Subsystem_Info csi;

  // Negative scenario checks
  // [a]  as appropriate (i.e. endpoint is not in a different range),
  //      add checks for endpoints of the ranges +- Fdelta yield InvalidRate
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_real, DDS_MIN,          0, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_real, DDS_2500M,        5, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_real, DDS_MAX,          5, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_real, DDS_MIN,         15, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_real, DDS_MAX,         15, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_real, DDS_MIN,      10240, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_real, DDS_MAX,      10240, csi));

  // Test Invalid decimations up to MaxDecimation
  {
    auto validItr(validDecimations.begin());
    for ( int ii(0); ii < MaxDecimation; ++ii ) {
      if ( *validItr == ii ) {
        if ( validItr != validDecimations.end() ) {
          ++validItr;
        }
        continue;
      }

      wdspGetClkSubsystemInfoStatus result = GetClkSubsystemInfo(wdsp_real, DDS_2000M, ii, csi);
      CHECK_EQUAL(InvalidDecimation, result);
      if ( InvalidDecimation != result )
        std::cout << "decimation:" << ii << " validDecimation:" << *validItr << std::endl;
    }
  }

  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_real, (DDS_MIN-Fdelta),   1, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_real, (DDS_2500M+Fdelta), 1, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_real, (DDS_2500M+Fdelta), 2, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_real, (DDS_MIN-Fdelta),   2, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_real, (DDS_MAX+Fdelta),   3, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_real, (DDS_MIN-Fdelta),   4, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_real, (DDS_MAX+Fdelta),   6, csi));

 // add equivalent test scenarios for each unsupported complex frequency band.
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_complex, DDS_MIN,          0, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_complex, DDS_MIN,          1, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_complex, DDS_2500M,        5, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_complex, DDS_MAX,          5, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_complex, DDS_MIN,         15, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_complex, DDS_MAX,         15, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_complex, DDS_MIN,      10240, csi));
  CHECK_EQUAL(InvalidDecimation, GetClkSubsystemInfo(wdsp_complex, DDS_MAX,      10240, csi));

  // Test Invalid decimations up to MaxDecimation
  {
    auto validItr(validDecimations.begin());
    for ( int ii(0); ii < MaxDecimation; ++ii ) {
      if ( *validItr == ii ) {
        if ( validItr != validDecimations.end() ) {
          ++validItr;
        }
        continue;
      }
      wdspGetClkSubsystemInfoStatus result = GetClkSubsystemInfo(wdsp_complex, DDS_2000M, ii, csi);
      CHECK_EQUAL(InvalidDecimation, result);
      if ( InvalidDecimation != result )
        std::cout << "decimation:" << ii << " validDecimation:" << *validItr << std::endl;
    }
  }

  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_complex, (DDS_2500M+Fdelta), 2, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_complex, (DDS_MIN-Fdelta),   2, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_complex, (DDS_MAX+Fdelta),   3, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_complex, (DDS_MIN-Fdelta),   4, csi));
  CHECK_EQUAL(InvalidRate, GetClkSubsystemInfo(wdsp_complex, (DDS_MAX+Fdelta),   6, csi));

  // Positive scenario checks
  // [a]  add checks for endpoints of the ranges yield Success and correct information is returned

  for ( int i(0); i < csti_real.size(); ++i ) {
    std::stringstream ss;
    // std::cout << "i = " << i << std::endl;
    ss << ((wdsp_real == csti_real[i].userCaptureType) ? "Real: " : "Complex: ") << csti_real[i].comment;
    subTestHeader(ss.str());

    // Some entries in csti_real can only be tested via sample rate.
    // skip those entries in this test.
    
    if (csti_real[i].userTestValid == TEST_SAMPLE) {
      continue;
    }

    clearClkSubsystemInfo(csi);
    CHECK_EQUAL(csti_real[i].expectRc, GetClkSubsystemInfo(csti_real[i].userCaptureType, csti_real[i].userConverterRate,
                                                                                         csti_real[i].userDecimationFactor, csi));
    CHECK_EQUAL(csti_real[i].expectCSI.sampleRate,       csi.sampleRate);
    CHECK_EQUAL(csti_real[i].expectCSI.converterRate,    csi.converterRate);
    CHECK_EQUAL(csti_real[i].expectCSI.decimationFactor, csi.decimationFactor);
    CHECK_EQUAL(csti_real[i].expectCSI.captureType,      csi.captureType);
    CHECK_EQUAL(csti_real[i].expectCSI.hmc.fpgaClkDiv,     csi.hmc.fpgaClkDiv);
    CHECK_EQUAL(csti_real[i].expectCSI.hmc.sysrefClkDiv,   csi.hmc.sysrefClkDiv);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.F,                 csi.sail.F);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.K,                 csi.sail.K);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.L,                 csi.sail.L);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.PLL_Select,        csi.sail.PLL_Select);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.M,                 csi.sail.M);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.N,                 csi.sail.N);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.D,                 csi.sail.D);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.Block2_Decimation, csi.sail.Block2_Decimation);
    CHECK_EQUAL(csti_real[i].expectCSI.sail.reorderDataSelect, csi.sail.reorderDataSelect);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.F,                         csi.adc.F);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.L,                         csi.adc.L);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.M,                         csi.adc.M);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.S,                         csi.adc.S);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.SLR,                       csi.adc.SLR);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.SLR_Freq_Hz,               csi.adc.SLR_Freq_Hz);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.Block1_Decimation,         csi.adc.Block1_Decimation);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.Chip_Mode,                 csi.adc.Chip_Mode);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.Chip_Decimation_Ratio,     csi.adc.Chip_Decimation_Ratio);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.DDC0_Decimation_Rate_Sel1, csi.adc.DDC0_Decimation_Rate_Sel1);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.DDC0_Decimation_Rate_Sel2, csi.adc.DDC0_Decimation_Rate_Sel2);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.DDC1_Decimation_Rate_Sel1, csi.adc.DDC1_Decimation_Rate_Sel1);
    CHECK_EQUAL(csti_real[i].expectCSI.adc.DDC1_Decimation_Rate_Sel2, csi.adc.DDC1_Decimation_Rate_Sel2);

#if DEBUG_INFO
    // dump each info so we can see all variables.
    WDSPSupport::reference().DumpCsi(csi);
    std::cout << std::endl;
#endif
  }

  for ( int i(0); i < csti_complex.size(); ++i ) {
    std::stringstream ss;
    ss << ((wdsp_real == csti_complex[i].userCaptureType) ? "Real: " : "Complex: ") << csti_complex[i].comment;
    //std::cout << "i = " << i << std::endl;
    subTestHeader(ss.str());

    // Some entries in csti_complex can only be tested via sample rate.
    // skip those entries in this test.
    
    if (csti_complex[i].userTestValid == TEST_SAMPLE) {
      continue;
    }

    clearClkSubsystemInfo(csi);
    CHECK_EQUAL(csti_complex[i].expectRc, GetClkSubsystemInfo(csti_complex[i].userCaptureType, csti_complex[i].userConverterRate,
                                                                                               csti_complex[i].userDecimationFactor, csi));
    CHECK_EQUAL(csti_complex[i].expectCSI.sampleRate,                     csi.sampleRate);
    CHECK_EQUAL(csti_complex[i].expectCSI.converterRate,                  csi.converterRate);
    CHECK_EQUAL(csti_complex[i].expectCSI.decimationFactor,               csi.decimationFactor);
    CHECK_EQUAL(csti_complex[i].expectCSI.captureType,                    csi.captureType);
    CHECK_EQUAL(csti_complex[i].expectCSI.hmc.fpgaClkDiv,                 csi.hmc.fpgaClkDiv);
    CHECK_EQUAL(csti_complex[i].expectCSI.hmc.sysrefClkDiv,               csi.hmc.sysrefClkDiv);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.F,                         csi.sail.F);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.K,                         csi.sail.K);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.L,                         csi.sail.L);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.PLL_Select,                csi.sail.PLL_Select);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.M,                         csi.sail.M);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.N,                         csi.sail.N);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.D,                         csi.sail.D);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.Block2_Decimation,         csi.sail.Block2_Decimation);
    CHECK_EQUAL(csti_complex[i].expectCSI.sail.reorderDataSelect,         csi.sail.reorderDataSelect);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.F,                          csi.adc.F);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.L,                          csi.adc.L);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.M,                          csi.adc.M);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.S,                          csi.adc.S);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.SLR,                        csi.adc.SLR);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.SLR_Freq_Hz,                csi.adc.SLR_Freq_Hz);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.Block1_Decimation,          csi.adc.Block1_Decimation);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.Chip_Mode,                  csi.adc.Chip_Mode);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.Chip_Decimation_Ratio,      csi.adc.Chip_Decimation_Ratio);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.DDC0_Decimation_Rate_Sel1,  csi.adc.DDC0_Decimation_Rate_Sel1);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.DDC0_Decimation_Rate_Sel2,  csi.adc.DDC0_Decimation_Rate_Sel2);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.DDC1_Decimation_Rate_Sel1,  csi.adc.DDC1_Decimation_Rate_Sel1);
    CHECK_EQUAL(csti_complex[i].expectCSI.adc.DDC1_Decimation_Rate_Sel2,  csi.adc.DDC1_Decimation_Rate_Sel2);

#if DEBUG_INFO
    // dump each info so we can see all variables.
    WDSPSupport::reference().DumpCsi(csi);
    std::cout << std::endl;
#endif
  }
}

TEST(GetSweptSClockSubsystemInfo)
{
  PrintTestName();

  // See WDSPSupport.h for how the values are derived for SweptS.
  // These values should be the same that the support_lib uses.
  const unsigned sweptAdcDecimation(3);
  const unsigned sweptFpgaDecimationStage(4); // the number of stages of 2^n for fpgaDecimation of 16
  const double   sweptConverterRate(2.4576e9);
  const double   sweptEffectiveSampleRate(12.8e6);
  // Data path delay to be programmed to DIG_DPATH_DEL when Fpga DDC is on    
  // Use Table 19 (delay1) and Table 20 (delay2) in the Sailboat FS
  // DIG_DPATH_DEL = delay2 - delay1
  // delay1 = FPGA_DDC_DPATH_DELAY1[WDSPSupport::sweptSAdcDecimation] = 46
  // delay2 = FPGA_DDC_DPATH_DELAY2_NOM[WDSPSupport::sweptSFpgaDecimationStage] = 870
  const uint16_t delay1(46);
  const uint16_t delay2(870);
  uint16_t sweptDataPathDelay(delay2 - delay1); 
  // There is a 23 JESD clock cycle difference in the datpath latency
  // between Mod 1/2 firmware and Mod 16/32 firmmare.
  bool mod2(WDSPSupport::reference().isMod2(0));
  if(!mod2)
    sweptDataPathDelay -= 23;

  Clk_Subsystem_Info csi;
  
  //                                                                                                                     ---hmc---  ------------------SAIL---------------------------   -----------------------ADC-------------------------------
  //                                 erc,       uct,        utv              usr,                  ucr,                  udf    fcd   scd  F    K  LMask   PLL    M    N   D B2D  Rodr    F   L   M  S  SLR  B1D   CM   CDR  D0S1  D0S2  D1S1  D1S2  comment
  ClkSubsystemTestInfo testCsiInfo(Success, wdsp_complex,  TEST_SAMP_CONV,  sweptConverterRate/3,  sweptConverterRate,   3,    12,   12,  2,  32,  0xFF, QPLL1,  1,  40,  1,  0,   4,    2,  8,  4,  2,  0,  3,   3,   3,   7,    112,    7,  117, "FB_3_Min_1");
  testCsiInfo.expectCSI.isSweptS = true;
  testCsiInfo.expectCSI.sail.Block2_Decimation = sweptFpgaDecimationStage;
  testCsiInfo.expectCSI.sampleRate = sweptEffectiveSampleRate;

  // Verify GetSweptClkSubsystemInfo returns that swept-s is enabled 
  // and the Block2_Decimation stage is set to 4.

  clearClkSubsystemInfo(csi);
  CHECK_EQUAL(testCsiInfo.expectRc, GetSweptSClkSubsystemInfo(csi));
  CHECK_EQUAL(testCsiInfo.expectCSI.sampleRate,       csi.sampleRate);
  CHECK_EQUAL(testCsiInfo.expectCSI.converterRate,    csi.converterRate);
  CHECK_EQUAL(testCsiInfo.expectCSI.decimationFactor, csi.decimationFactor);
  CHECK_EQUAL(testCsiInfo.expectCSI.captureType,      csi.captureType);
  CHECK_EQUAL(testCsiInfo.expectCSI.isSweptS,         csi.isSweptS);
  CHECK_EQUAL(testCsiInfo.expectCSI.hmc.fpgaClkDiv,     csi.hmc.fpgaClkDiv);
  CHECK_EQUAL(testCsiInfo.expectCSI.hmc.sysrefClkDiv,   csi.hmc.sysrefClkDiv);
  CHECK_EQUAL(testCsiInfo.expectCSI.sail.F,                 csi.sail.F);
  CHECK_EQUAL(testCsiInfo.expectCSI.sail.K,                 csi.sail.K);
  CHECK_EQUAL(testCsiInfo.expectCSI.sail.L,                 csi.sail.L);
  CHECK_EQUAL(testCsiInfo.expectCSI.sail.PLL_Select,        csi.sail.PLL_Select);
  CHECK_EQUAL(testCsiInfo.expectCSI.sail.M,                 csi.sail.M);
  CHECK_EQUAL(testCsiInfo.expectCSI.sail.N,                 csi.sail.N);
  CHECK_EQUAL(testCsiInfo.expectCSI.sail.D,                 csi.sail.D);
  CHECK_EQUAL(testCsiInfo.expectCSI.sail.Block2_Decimation, csi.sail.Block2_Decimation);
  CHECK_EQUAL(testCsiInfo.expectCSI.sail.reorderDataSelect, csi.sail.reorderDataSelect);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.F,                         csi.adc.F);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.L,                         csi.adc.L);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.M,                         csi.adc.M);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.S,                         csi.adc.S);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.SLR,                       csi.adc.SLR);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.SLR_Freq_Hz,               csi.adc.SLR_Freq_Hz);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.Block1_Decimation,         csi.adc.Block1_Decimation);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.Chip_Mode,                 csi.adc.Chip_Mode);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.Chip_Decimation_Ratio,     csi.adc.Chip_Decimation_Ratio);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.DDC0_Decimation_Rate_Sel1, csi.adc.DDC0_Decimation_Rate_Sel1);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.DDC0_Decimation_Rate_Sel2, csi.adc.DDC0_Decimation_Rate_Sel2);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.DDC1_Decimation_Rate_Sel1, csi.adc.DDC1_Decimation_Rate_Sel1);
  CHECK_EQUAL(testCsiInfo.expectCSI.adc.DDC1_Decimation_Rate_Sel2, csi.adc.DDC1_Decimation_Rate_Sel2);
  CHECK_EQUAL(sweptDataPathDelay, csi.sail.Datapath_Delay);
}

TEST(InitClockSubsystem)
{
  PrintTestName();

  const WDSPDDSSupport &suppRefDDS(WDSPDDSSupport::reference());
  const WDSPSupport &suppRef(WDSPSupport::reference());

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::Register &reg(hwc.getRegister());
  using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.

  for (Core::SlotRsrcIter rItr(wdspRsrc); !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher push(hwc, *rItr);
    const Core::Instrument &instr(rItr.getInstrument());

    // Set non-default clock subsystem values for things that can be checked in simulation
    CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, suppRefDDS.programDds(hwc, WDSPDDSSupport::digDDS, WDSPDDSSupport::digDdsMax));

    // Set clock subsystem values back to their default state
    CHECK_EQUAL(WDSPSupport::Success, suppRef.InitClockSubsystem(hwc));

    reg.setResource(*rItr);
    reg.setRegisterBus(instr.getRegisterBusByName("Kayak"));
    // Verify default clock subsystem values were achieved from the call to InitClockSubsystem()
    CHECK_EQUAL((int)(WDSPDDSSupport::digDdsDef / 100e+6), (reg.read(CLK_DIG_FREQ_Kayak) & CLK_DIG_FREQ_Kayak_VAL));

    // Verify the Dig Gain Table is properly loaded
    Cosmos::ArrayOfInt digGainRead(sizeof(digGainTable)/sizeof(int));
    reg.write(CLK_DIG_GAIN_TABLE_P_Kayak, 0); // Read DIG Gain table
    reg.dmaRead(CLK_DIG_GAIN_TABLE_Kayak, digGainRead);
    for ( int i(0); i < digGainRead.size(); ++i )
      CHECK_EQUAL(digGainTable[i], digGainRead[i]);

    // Verify the ADC, HMC, and FPGA JESD are all at their initial condition
    // - note this call to GetIncorrectInitialHwregStates will also check the reorder table content
    WDSPSupport::IncorrectClockHwStates hwState;
    CHECK_EQUAL(true, suppRef.GetIncorrectInitialHwRegStates(hwc, hwState));
    if (!hwState.empty()) {
      printIncorrectInitialHwStates(hwState);
    }
  }
}

TEST(GetFpgaClkDivRatio)
{
  PrintTestName();

  const WDSPDDSSupport &suppRefDDS(WDSPDDSSupport::reference());
  const WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());
  const WDSPSupport &suppRef(WDSPSupport::reference());

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);

  for (Core::SlotRsrcIter rItr(wdspRsrc); !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher push(hwc, *rItr);

    // Set clock subsystem values back to their default state
    CHECK_EQUAL(WDSPSupport::Success, suppRef.InitClockSubsystem(hwc));
  }

  Core::SegmentRsrcIter rItr(wdspRsrc);
  Core::HWContext::ResourcePusher push(hwc, *rItr);
  double fadc(0.0);
  WDSPDDSSupport::wdspDDSErr dds_rc = suppRefDDS.getFrequency(hwc, WDSPDDSSupport::digDDS, fadc);
  CHECK_EQUAL(WDSPDDSSupport::ddsSuccess, dds_rc);
 
  Clk_Subsystem_Info csi;
  CHECK_EQUAL(Success, GetClkSubsystemInfo(wdsp_real, fadc, csi));

  for ( ; !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher push(hwc, *rItr);
    uint16_t fpgaClkDiv(0);
    bool hmc_rc = hmcRef.GetFpgaClkDivRatio(hwc, fpgaClkDiv); 
    CHECK_EQUAL(true, hmc_rc);
    CHECK_EQUAL(csi.hmc.fpgaClkDiv, fpgaClkDiv);
  }
}

TEST(GetIncorrectInitialHwRegStates)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);

  WDSPSupport::IncorrectClockHwStates hwState;
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  const WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());
  const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
  const WDSPSupport &suppRef(WDSPSupport::reference());

  CHECK_EQUAL(true, adcRef.Init(hwc));
  CHECK_EQUAL(true, adcRef.GetAdcIncorrectInitialHwRegStates(hwc, hwState));
  if (!hwState.empty()) {
    printIncorrectInitialHwStates(hwState);
  }

  CHECK_EQUAL(true, hmcRef.Init(hwc));
  jesdRef.SyncJesd(hwc); // After HMC reset, SyncJesd() must be called
  CHECK_EQUAL(true, hmcRef.GetHmcIncorrectInitialHwRegStates(hwc, hwState));
  if (!hwState.empty()) {
    printIncorrectInitialHwStates(hwState);
  }

  CHECK_EQUAL(true, jesdRef.Init(hwc));
  CHECK_EQUAL(true, jesdRef.GetJesdIncorrectInitialHwRegStates(hwc, hwState));
  if (!hwState.empty()) {
    printIncorrectInitialHwStates(hwState);
  }
  CHECK_EQUAL(true, suppRef.GetIncorrectInitialHwRegStates(hwc, hwState));
  CHECK_EQUAL(true, hwState.empty());
  if (!hwState.empty()) {
    printIncorrectInitialHwStates(hwState);
  }

  bool mod2(suppRef.isMod2(0));
  unsigned expStateSize(mod2 ? 10 : 4);

  // Check fail conditions
  jesdRef.WriteToInternalJesd(hwc, 0x020/*FPGA_JESD_FRAMES*/, 0x2);
  //std::cout << "FPGA_JESD_FRAMES = " << jesdRef.ReadFromInternalJesd(hwc, 0x020/*FPGA_JESD_FRAMES*/);
  CHECK_EQUAL(false, jesdRef.GetJesdIncorrectInitialHwRegStates(hwc, hwState));
  CHECK_EQUAL(expStateSize, hwState.size()); // All 4 channels will fail for reg 0x020
  hwState.clear(); // Empty the vector
  CHECK_EQUAL(false, suppRef.GetIncorrectInitialHwRegStates(hwc, hwState));
  CHECK_EQUAL(expStateSize, hwState.size()); // All 4 channels will fail for reg 0x020
}

TEST(ProgramClockSubsystem)
{
  PrintTestName();
  
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());

  const WDSPSupport &suppRef(WDSPSupport::reference());
  Clk_Subsystem_Info csi;

  // Write DDC_x_CTRL and DDC_x_INPUT_SELECT to known values
  // check down below that they got re-written or skipped depending on DDCx_Decimation_Rate_Sel1
  
  unsigned32 DDC_0_CTRL_val(0x23);
  unsigned32 DDC_1_CTRL_val(0x45);
  unsigned32 DDC_0_INPUT_SELECT_val(0x67);
  unsigned32 DDC_1_INPUT_SELECT_val(0x78);  
  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    reg.write(DDC_0_CTRL, DDC_0_CTRL_val);
    reg.write(DDC_1_CTRL, DDC_1_CTRL_val);
    reg.write(DDC_0_INPUT_SELECT, DDC_0_INPUT_SELECT_val);
    reg.write(DDC_1_INPUT_SELECT, DDC_1_INPUT_SELECT_val);
  }
  CHECK_EQUAL(csti_real[0].expectRc, GetClkSubsystemInfo(csti_real[0].userCaptureType, csti_real[0].userSampleRate, csi));
  CHECK_EQUAL(WDSPSupport::SuccessAndSyncJesd, suppRef.ProgramClockSubsystem(hwc, csi));

  // Verify DDS is programmed correctly in the Kayak
  using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.
  for (Core::SlotRsrcIter rItr(wdspRsrc); !rItr.atEnd(); ++rItr) {
    //Core::HWContext::ResourcePusher push(hwc, *rItr);
    const Core::Instrument &instr(rItr.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("Kayak"));
    CHECK_EQUAL((int)(WDSPDDSSupport::digDds2500M / 100e+6), (reg.read(CLK_DIG_FREQ_Kayak) & CLK_DIG_FREQ_Kayak_VAL));
  }

  // Verify SLR is programmed correctly after change in sampling clk freq
  // Verify correct Decimation settings are applied
  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
    Core::Resource adcRsrc(adcRsrcName);
    reg.setResource(adcRsrc);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    CHECK_EQUAL(csi.adc.SLR << 4, reg.read(PLL_CTRL)); // Bits [7:4], lane rate
    CHECK_EQUAL(csi.adc.Chip_Mode, reg.read(CHIP_MODE));
    CHECK_EQUAL(chipDecRatio[csi.adc.Chip_Decimation_Ratio], reg.read(CHIP_DECIMATION_MODE));
    CHECK_EQUAL(csi.adc.DDC0_Decimation_Rate_Sel1, (reg.read(DDC_0_CTRL) & 0x7));
    CHECK_EQUAL(csi.adc.DDC1_Decimation_Rate_Sel1, (reg.read(DDC_1_CTRL) & 0x7));

    unsigned32 DDC_0_INPUT_SELECT_ExpVal(DDC_0_INPUT_SELECT_val);
    unsigned32 DDC_1_INPUT_SELECT_ExpVal(DDC_1_INPUT_SELECT_val);
    if ((csi.adc.DDC0_Decimation_Rate_Sel1 & 0x7) == 0x7) {
      DDC_0_INPUT_SELECT_ExpVal = csi.adc.DDC0_Decimation_Rate_Sel2;
    }
    if ((csi.adc.DDC1_Decimation_Rate_Sel1 & 0x7) == 0x7) {
      DDC_1_INPUT_SELECT_ExpVal = csi.adc.DDC1_Decimation_Rate_Sel2;
    }
    CHECK_EQUAL(DDC_0_INPUT_SELECT_ExpVal, reg.read(DDC_0_INPUT_SELECT));
    CHECK_EQUAL(DDC_1_INPUT_SELECT_ExpVal, reg.read(DDC_1_INPUT_SELECT));
    CHECK_EQUAL(csi.adc.L -1, reg.read(JESD_LANES) & 0xf); // Bits [0:4], # of Jesd Lanes
    CHECK_EQUAL(csi.adc.M -1, reg.read(JESD_M));
    CHECK_EQUAL(csi.adc.F -1, reg.read(JESD_FRAMES));
  }

  // Verify correct decimation settings are programmed to the Fpga
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space
  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    unsigned int val = ((csi.captureType <<  DIG_DSP_REAL_OR_CMPLX_OFFSET) |
                        (csi.sail.Block2_Decimation << DIG_DSP_FPGA_DSP_DECIM_OFFSET));
    CHECK_EQUAL(val, reg.read(DIG_DSP));
  }

  // DumpCsi() called for GCOV coverage
  WDSPSupport::reference().DumpCsi(csi);
}

TEST(ProgramUtpPeriod)
{
  PrintTestName();
  
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());

  const WDSPSupport &suppRef(WDSPSupport::reference());
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space
  Clk_Subsystem_Info csi;
  double sampleRate(1.9e9);
  int samples(1 << 14); // 16k samples
  double utpPeriod(samples/sampleRate);
  std::string errMsg;

  // get if mod2 supported fw
  // index 0 is true if any board is mod2
  bool mod2(suppRef.isMod2(0));

  GetClkSubsystemInfo(wdsp_real, sampleRate, csi);
  uint32_t expectedJesdClkCycles(mod2 ? 0 : (((csi.converterRate/csi.hmc.fpgaClkDiv) * utpPeriod) + 0.5));

  // Verify UTP is enabled and correct UTP Period value is stored  
  CHECK_EQUAL(true, suppRef.ProgramUtpPeriod(hwc, true/*enable*/, csi, utpPeriod, errMsg));
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    CHECK_EQUAL(expectedJesdClkCycles, reg.read(DIG_UTP_PERIOD));
    CHECK_EQUAL(DIG_CONTROL_UTP_EN, reg.read(DIG_CONTROL) & DIG_CONTROL_UTP_EN);
  }

  // Negative Testing 
  // We don't program the UTP Period if we're mod2
  if(!mod2) {
    CHECK_EQUAL(false, suppRef.ProgramUtpPeriod(hwc, true/*enable*/, csi, 0, errMsg));
    CHECK_EQUAL(false, suppRef.ProgramUtpPeriod(hwc, true/*enable*/, csi, 2e9, errMsg));
  }

  // Verify UTP is disabled and UTP Period value is cleared
  CHECK_EQUAL(true, suppRef.ProgramUtpPeriod(hwc, false/*enable*/, csi, 0xffffffff, errMsg));
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    CHECK_EQUAL(0, reg.read(DIG_UTP_PERIOD));
    CHECK_EQUAL(0, reg.read(DIG_CONTROL) & DIG_CONTROL_UTP_EN);
  }
}

TEST(StopCapture)
{
  PrintTestName();
  
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());

  const WDSPSupport &suppRef(WDSPSupport::reference());
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space

  // Arm the capture engine
  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    reg.write(DIG_CONTROL, DIG_CONTROL_CAPTURE_ARM_WE | DIG_CONTROL_CAPTURE_ARM);
  }

  suppRef.StopCapture(hwc, true);
  suppRef.StopCapture(hwc, false); // Called for code coverage

  // Verify Capture ARM is cleared
  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    CHECK_EQUAL(0, (DIG_CONTROL_CAPTURE_ARM & reg.read(DIG_CONTROL)));
  }
}

TEST(Connect)
{
  PrintTestName();
  
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());

  WDSPSupport &suppRef(WDSPSupport::reference());
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space

  // Negative test: SMA connection only allow one resource pre channel pair
  CHECK_EQUAL(false, suppRef.Connect(hwc, WDSPSupport::SMA));
  
  // Negative test: TestSine100Mhz is not valid for chan1 and 3
  CHECK_EQUAL(false, suppRef.Connect(hwc, WDSPSupport::TEST_SINE_100MHZ));
  CHECK_EQUAL(false, suppRef.Disconnect(hwc, WDSPSupport::TEST_SINE_100MHZ));

  // Negative test: Invalid connect/disconnect mode
  CHECK_EQUAL(false, suppRef.Connect(hwc, WDSPSupport::InvalidConnectMode));
  CHECK_EQUAL(false, suppRef.Disconnect(hwc, WDSPSupport::InvalidConnectMode));
  
  // Connect pin_A to SMA, connect Pin_B to testclk100MHZ, connect chan 2,4 to testSine100
  // Connect all A to SMA, then when connect all B to testclk100mhz, which should first
  // disconnect all A from SMA then do connect all B to testclk100mhz
  // same thing will happen when try to connect testsine100 for all B, it will check if its A is
  // connected then will disconnect first before connect B to testsine100
  Core::Resource smaRsc;
  Core::Resource testClkRsc;
  Core::Resource testSineRsc;
  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    for (Core::RsrcItemIter itemItr(*segItr); !itemItr.atEnd(); ++itemItr) {
      if (!(WDSPConfigSupport::getDspRelChannelId(itemItr->getFirstResourceItem()) & 1))
        testSineRsc += *itemItr;
      if (itemItr->getFirstResourceItem().getInstrRelativeId() % 2 == 0)
        smaRsc += *itemItr;
      else
        testClkRsc += *itemItr;
    }
  }
  std::cout << "Connecting smaRsc: " << smaRsc << std::endl;
  Core::HWContext::ResourcePusher smaPush(hwc, smaRsc);
  CHECK_EQUAL(true, suppRef.Connect(hwc, WDSPSupport::SMA));
  std::cout << "Connecting testClkRsc: " << testClkRsc << std::endl;  
  Core::HWContext::ResourcePusher testClkPush(hwc, testClkRsc);  
  CHECK_EQUAL(true, suppRef.Connect(hwc, WDSPSupport::TEST_SQR_100MHZ));
  std::cout << "Connecting testSineRsc: " << testSineRsc << std::endl;  
  Core::HWContext::ResourcePusher testSinePush(hwc, testSineRsc);    
  CHECK_EQUAL(true, suppRef.Connect(hwc, WDSPSupport::TEST_SINE_100MHZ));  
  std::cout << "Disconnecting testSineRsc: " << testSineRsc << std::endl;  
  CHECK_EQUAL(true, suppRef.Disconnect(hwc, WDSPSupport::TEST_SINE_100MHZ));
  std::cout << "Disconnecting smaRsc: " << smaRsc << std::endl;
  Core::HWContext::ResourcePusher smaPush1(hwc, smaRsc);
  CHECK_EQUAL(true, suppRef.Disconnect(hwc, WDSPSupport::SMA));
  std::cout << "Disconnecting testClkRsc: " << testClkRsc << std::endl;  
  Core::HWContext::ResourcePusher testClkPush1(hwc, testClkRsc);  
  CHECK_EQUAL(true, suppRef.Disconnect(hwc, WDSPSupport::TEST_SQR_100MHZ));
}

TEST(isMod2)
{
  PrintTestName();
  WDSPSupport &suppRef(WDSPSupport::reference());
  
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::Register &reg(hwc.getRegister());
    
  bool expMod2(false);
  for (Core::SlotRsrcIter rItr(wdspRsrc); !rItr.atEnd(); ++rItr) {
    CHECK_EQUAL((rItr->getSlotId() < 21) ? false : true, suppRef.isMod2(rItr->getSlotId()));
    if (rItr->getSlotId() >= 21)
      expMod2 = true;
  }
  VERBOSE_CHECK_EQUAL(expMod2, suppRef.isMod2(0)); // Test the overall status
}
