//-----------------------------------------------------------------------------
// WDSPSupport.cpp
//-----------------------------------------------------------------------------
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
 *   WDSP/D General Support Module
*/

//-----------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <unistd.h>
#include "WDSPSupport.h"
#include "ADCRegisters.h"
#include "WDSPADCSupport.h"
#include "WDSPHMCSupport.h"
#include "WDSPJESDSupport.h"
#include "WDSPConfigSupport.h"
#include "WDSPDDSSupport.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "cosmlib/autolog/GenericLogControl.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SitelessHwResource.h"
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
#include "Profiler/Region_Timer.hxx"
#endif

#include "UTLRFDSPRecorderSupport.h"

using namespace LTXC;
using namespace LTXC::WDSP_DIG;

// ----------------------------------------------------------------------------
// WDSP Debug Support
// ----------------------------------------------------------------------------

WDSPDebugManager::WDSPDebugManager() : _WDSP_Debug(WDSP_DEBUG_OFF), _WDSP_Debug_Active(false), _WDSP_Debug_VerboseLevel(0)
{
  char *debug_dir(getenv(_WDSP_DebugDir_EnvName));
  const char* const cross_session_default_dir("/opt/ltx_nic/log");
  const char* const per_session_default_dir("/tmp");
  
  if ( NULL != debug_dir ) {
    _WDSP_Debug_LogFilename = debug_dir;
  } else {
    if ( 0 == access(cross_session_default_dir, W_OK) ) {
      _WDSP_Debug_LogFilename = cross_session_default_dir;
    } else {
      _WDSP_Debug_LogFilename = per_session_default_dir;
    }
  }
  _WDSP_Debug_LogFilename += _WDSP_DebugLog;

  if ( NULL != debug_dir ) {
    _WDSP_Debug_Filename = debug_dir;
  } else {
    _WDSP_Debug_Filename = per_session_default_dir;
  }
  _WDSP_Debug_Filename += _WDSP_DebugLog;

  // Only truncate the per session debug info; not the persistent (cross session) log info.
  FILE* log = fopen(_WDSP_Debug_Filename.c_str(), "w"); 
  if ( NULL != log ) {
    fclose(log);
  } else {
    std::cout << "WDSPDebugManager: Can't create/truncate " << _WDSP_Debug_Filename << ", errno(" << errno << ")." << std::endl;
  }

  refresh();  // Determine the desired debug verbosity and filter settings
}

WDSPDebugManager& WDSPDebugManager::reference()
{
  static WDSPDebugManager *instance = new WDSPDebugManager(); // proper way to create a singleton per Colm.
  return *instance;
}

void WDSPDebugManager::refresh(void)
{
  // Determine the debug verbosity level. Do this regardless of the debug activity filters.

  char *tmp(getenv("WDSP_DIG_DEBUG"));
  if (tmp)
    _WDSP_Debug_VerboseLevel = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);

  // Determine the debug activity filters.
  // - Use files rather than environment variables so it is easier to change the settings on the fly
  //   (no need to recompile or reload the program)
  // - To minimize the impact on test program performance,
  //     don't check all filter flags if the master debug flag is not present.

  if ( 0 != access("/tmp/WDSP_DEBUG", F_OK) ) { // Master switch. Must have to log anything.
    _WDSP_Debug = WDSP_DEBUG_OFF;
  } else {
    if ( 0 == access("/tmp/WDSP_DEBUG_TRACE", F_OK) ) { // Must have to print DEBUG Messages to Debug file or to stdout
      _WDSP_Debug |= WDSP_DEBUG_TRACE; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_TRACE; 
    }

    if ( 0 == access("/tmp/WDSP_DEBUG_INFO", F_OK) ) { 
      _WDSP_Debug |= WDSP_DEBUG_INFO; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_INFO; 
    }

    if ( 0 == access("/tmp/WDSP_DEBUG_FILE", F_OK) ) { // Must have to send DEBUG info to file.  Otherwise will send DEBUG info to stdout.
      _WDSP_Debug |= WDSP_DEBUG_FILE; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_FILE; 
    }

    if ( 0 == access("/tmp/WDSP_DEBUG_DUMP", F_OK) ) {
      _WDSP_Debug |= WDSP_DEBUG_DUMP; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_DUMP; 
    }

    if ( 0 == access("/tmp/WDSP_DEBUG_HARDWARE", F_OK) ) {
      _WDSP_Debug |= WDSP_DEBUG_HARDWARE; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_HARDWARE; 
    }

    if ( 0 == access("/tmp/WDSP_DEBUG_KAYAK", F_OK) ) {
      _WDSP_Debug |= WDSP_DEBUG_KAYAK; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_KAYAK; 
    }

    if ( 0 == access("/tmp/WDSP_DEBUG_CLK_MODULE", F_OK) ) {
      _WDSP_Debug |= WDSP_DEBUG_CLK_MODULE; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_CLK_MODULE; 
    }

    if ( 0 == access("/tmp/WDSP_DEBUG_SAILBOAT", F_OK) ) {
      _WDSP_Debug |= WDSP_DEBUG_SAILBOAT; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_SAILBOAT; 
    }

    if ( 0 == access("/tmp/WDSP_DEBUG_REGISTERS", F_OK) ) {
      _WDSP_Debug |= WDSP_DEBUG_REGISTERS; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_REGISTERS; 
    }

    if ( 0 == access("/tmp/WDSP_DEBUG_CAL", F_OK) ) {
      _WDSP_Debug |= WDSP_DEBUG_CAL; 
    } else {
      _WDSP_Debug &= ~WDSP_DEBUG_CAL; 
    }
  }

  // set debug active status
  _WDSP_Debug_Active = (_WDSP_Debug != WDSP_DEBUG_OFF);
}

bool WDSPDebugManager::isDebugActive(void)
{
  return _WDSP_Debug_Active;
}

uint32_t WDSPDebugManager::getVerboseLevel(void)
{
  return _WDSP_Debug_VerboseLevel;
}

std::string WDSPDebugManager::getDebugFileLocation(void)
{
  return _WDSP_Debug_Filename;
}

std::string WDSPDebugManager::getLogFileLocation(void)
{
  return _WDSP_Debug_LogFilename;
}

namespace {
  static constexpr uint16_t Nprime(16);  // N' = JESD Word Size in bits
  static constexpr uint16_t N(16);       // N  = JESD Virtual Converter Resolution in bits
  static constexpr uint16_t CS(0);       // CS = JESD Control Bits per Sample
  static constexpr uint16_t K(32);       // K  = JESD Frames per Multiframe
  static constexpr uint16_t HD(0);       // HD = JESD High Density Mode
  static constexpr uint16_t CF(0);       // CF = JESD Control Words per Device Clk per Link
  const double DDS_MIN(LTXC::WDSP_DIG::WDSPDDSSupport::digDdsMin);
  const double DDS_1960M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds1960M);
  const double DDS_2000M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2000M);
  const double DDS_2046M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2046M);
  const double DDS_2200M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2200M);
  const double DDS_2400M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2400M);
  const double DDS_2456M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2456M);
  const double DDS_2500M(LTXC::WDSP_DIG::WDSPDDSSupport::digDds2500M);
  const double DDS_MAX(LTXC::WDSP_DIG::WDSPDDSSupport::digDdsMax);
  const bool isSim = Core::TesterBusIf::isSimMode();

  // Coefficients to program into the Sailboat DIG_REORDER_DAT hydrant
  static constexpr uint16_t numReorderDatWords(4);
  const unsigned int adcReorderTable[][numReorderDatWords] = {
  //  M7-M0       M15-M8      TM_SE    RSVD  // ADC_Dec QPLL I,IQ(Real or Complex)
    { 0x75316420, 0xFDB9ECA8, 0x0FFFF, 0 },  //    1    both real
    { 0x75643120, 0xFDECB9A8, 0x00F0F, 0 },  //    2    both real
    { 0x75643120, 0xFDECB9A8, 0x0FFFF, 0 },  //    2    both cmplx
    { 0x75643120, 0xFDECB9A8, 0x00F0F, 0 },  //    3    both real
    { 0x75643120, 0xFDECB9A8, 0x0FFFF, 0 },  //    3    both cmplx
    { 0x75643120, 0xFDECB9A8, 0x00F0F, 0 },  //    4    0    real
    { 0x75643120, 0xFDECB9A8, 0x0FFFF, 0 },  //    4    0    cmplx
    { 0x00540010, 0x00DC0098, 0x03333, 0 },  //    4    1    both
    { 0x00640020, 0x00EC00a8, 0x03333, 0 },  //    6    both both
    { 0x00540010, 0x00DC0098, 0x03333, 0 },  //    8    0    both
    { 0x00040000, 0x000C0008, 0x01111, 0 },  //    8    1    both
    { 0x00010000, 0x00030002, 0x01111, 0 },  //   10    both both
    { 0x00640020, 0x00EC00A8, 0x23333, 0 },  //   12    both both
    { 0x00040000, 0x000C0008, 0x01111, 0 },  //   16    0    both
    { 0x00040000, 0x000C0008, 0x11111, 0 }   //   16    1    both
  };

  // DIG_DPATH_DEL DELAY1 component in terms of DSP domain clock cycles
  // Based on ADC decimation; Used when FPGA DDC is being used
  // See Table 19 in Sailboat FS
  //      ADC Decimation                      0   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15  16
  const uint16_t FPGA_DDC_DPATH_DELAY1[] =  { 0, 31, 35, 46, 29,  0, 36,  0,  9,  0,  0,  0,  0,  0,  0,  0,  0 };

  // DIG_DPATH_DELAY DELAY2 component in terms of DSP domain clock cycles
  // Based on FPGA Decimation (number of stages); Used when FPGA DDC is being used.
  // These values are used when ADC decimation 16 and converter rate is NOT greater than 2.5GHz
  // See Table 21 in Sailboat FS
  //      SailNumOfDecStages                    0      1      2      3      4      5       6       7       8       9
  const uint16_t FPGA_DDC_DPATH_DELAY2_16[] = { 0,   231,   446,   845,  1624,  3154,   6206,  12305,  24482,  48871 };

  // DIG_DPATH_DELAY DELAY2 component in terms of DSP domain clock cycles
  // Based on FPGA Decimation (number of stages); Used when FPGA DDC is being used.
  // These values are used when (ADC decimation 16 and converter rate is NOT greater than 2.5GHz) is false
  // See Table 20 in Sailboat FS
  //      SailNumOfDecStages                     0     1      2      3      4      5      6       7       8       9
  const uint16_t FPGA_DDC_DPATH_DELAY2_NOM[] = { 0,  145,   261,   470,   870,  1657,  3214,   6313,  12505,  24893 };

  // Note: If Table 13 values change then run REDDRAGONTestHUT with OpVar "Test_SPR181489_ExtendedCoverage" set to TRUE
  // ADC (Block 1) decimation delays in terms of DSP domain clock cycles
  // Used when FPGA number of decimation stages is 0 and FPGA DDC is not being used
  // See Table 13 in Sailboat FS
  //        ADC Decimation      0   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15   16
  const uint16_t tblock1[] =  { 0, 55, 51, 40, 57,  0, 50,  0, 77,  0, 87,  0, 68,  0,  0,  0, 104 };

  // Note: If Table 14 values change then run REDDRAGONTestHUT with OpVar "Test_SPR181489_ExtendedCoverage" set to TRUE
  // Sailboat Block 2 decimation delays in terms of DSP domain clock cycles
  // Used when ADC decimation 10 and FPGA DDC is not being used
  // See Table 14 in Sailboat FS
  //      SailNumOfDecStages                             0     1      2      3      4      5      6       7       8       9
  const uint16_t tblock2_10[]             =  { tblock1[10],  168,   286,   499,   902,  1696,  3266,   6380,  12608,  25047 };

  // Note: If Table 15 or 16 values change then run REDDRAGONTestHUT with OpVar "Test_SPR181489_ExtendedCoverage" set to TRUE
  // Sailboat Block 2 decimation delays in terms of DSP domain clock cycles
  // Used when ADC decimation is 12 and FPGA DDC is not being used
  // See Table 15 and 16 in Sailboat FS
  //      SailNumOfDecStages                             0     1      2      3      4      5      6       7       8       9
  const uint16_t tblock2_12_over2500MHz[] =  { tblock1[12],  149,   269,   480,   883,  1679,  3245,   6361,  12586,  25045 };
  const uint16_t tblock2_12[]             =  { tblock1[12],  149,   269,   480,   883,  1679,  3245,   6361,  12586,  25045 };

  // Note: If Table 17 or 18 values change then run REDDRAGONTestHUT with OpVar "Test_SPR181489_ExtendedCoverage" set to TRUE
  // Sailboat Block 2 decimation delays in terms of DSP domain clock cycles
  // Used when ADC decimation is 16 and FPGA DDC is not being used
  // See Table 17 and 18 in Sailboat FS
  //      SailNumOfDecStages                             0     1      2      3      4      5      6       7       8       9
  const uint16_t tblock2_16_over2500MHz[] =  {          52,  115,   223,   422,   812,  1577,  3103,   6152,  12241,  24435 };
  const uint16_t tblock2_16[]             =  { tblock1[16],  231,   446,   845,  1624,  3154,  6206,  12305,  24482,  48871 };

  const uint16_t INIT_DPATH_DELAY(tblock1[1]); 
  static constexpr uint16_t UNUSED_DECIMATION(9999);

//#define DEBUG_CSIE

  enum wdspInfoTypeValid {
    TYPE_SAMP_CONV = 0,  // clock info row is valid for both the sample rate and converter rate oriented interface
    TYPE_SAMPLE,         // clock info row is only valid for the sample rate oriented interface
    TYPE_CONVERTER       // clock info row is only valid for the converter rate oriented interface
  };

  typedef struct {
    wdspInfoTypeValid infoType;
    uint16_t          block1Dec;
    uint16_t          block2Dec; // Number of stages of decimation FIR filters to use in Fpga.
    uint16_t          decimationFactor;
    uint16_t          chipDecRatio;
    double            minSampleRate;
    double            maxSampleRate;
    wdspPllSelect     QPLLSelect;
    uint16_t          PLL_M;
    uint16_t          PLL_N;
    uint16_t          PLL_D;
    uint16_t          L;
    uint16_t          M;
    uint16_t          F;
    uint16_t          S;
    wdspReorderDataSelect RDSelect; // index into adcReorderTable
  } Clk_Subsystem_Info_Entry;

  // DDC Decimation Rate to be programmed to bits [2:0] of Adc reg 0x310 and bits [7:4]
  // of Adc reg 0x311 respectively.
  // 0x310, 0x330
  std::map<int,int> const ddcDecRateSel1 = {{2, 0x03},  { 3, 0x07}, {4, 0x00},  {6, 0x04},
                                      {8, 0x01},  {10, 0x07}, {12, 0x05}, {16, 0x02} };

  // 0x311, 0x331
  std::map<int,int> const ddcDecRateSel2 = {{2, 0x00},  { 3, 0x70}, {4, 0x00},  {6, 0x00},
                                      {8, 0x00},  {10, 0x20}, {12, 0x00}, {16, 0x00} };

  // 0x350, 0x370
  std::map<int,int> const ddcDecRateSel3 = {{2, 0x02},  { 3, 0x05}, {4, 0x02},  {6, 0x05},
                                      {8, 0x02},  {10, 0x07}, {12, 0x05}, {16, 0x02} };

  // 0x351, 0x371
  std::map<int,int> const ddcDecRateSel4 = {{2, 0x00},  { 3, 0x00}, {4, 0x00},  {6, 0x00},
                                      {8, 0x00},  {10, 0x30}, {12, 0x00}, {16, 0x00} };
  int ddcDecConstAccess(std::map<int,int> const &tref, int idx) {    
      auto fitr(tref.find(idx));
      if (fitr != tref.end()) return fitr->second;
      return 0;
  }

  // Define the tables of supported sample rates, based on capture type.
  // The ordering of the entries in a tables are important since a table must be searched
  // from its first entry to its last entry (some entries have overlap in the frequency bands)
  // looking for the first band that encompasses the specified sample rate.
  //
  // These tables are based on information from date stamp 2019-08-28 12:16:48 of
  // http://pdeng.ltx.com/projects/swordfish/phase3-design/SW/Sprint_8_CookedCapture/Sprint_8_CookedCapture.xlsx
  // See the tabs "rates" for more detailed information.
 std::vector<uint16_t> const ValidDecFactor = {
      1,    2,    3,    4,    6,    8,   10,   12,   16,
     20,   24,   32,   40,   48,   64,   80,   96,  128,
    160,  192,  256,  320,  384,  512,  640,  768, 1024,
   1280, 1536, 2048, 2560, 3072, 4096, 5120, 6144, 8192
 };

 std::vector<Clk_Subsystem_Info_Entry> const WdspRealCSI = {
  //         InfoType,  blk1Dec, blk2Dec, decFactor, chipDec, minSampleRate,  maxSampleRate,   QPLLSelect,  PLL(M) PLL(N) PLL(D)  L,  M,  F,  S,    RDSelect
   {   TYPE_SAMP_CONV,        1,       0,         1,       1,    DDS_MIN,        DDS_2500M,       QPLL1,     1,     40,     1,    8,  2,  2,  4, RDS_D1_QB_R   },
    {  TYPE_SAMP_CONV,        2,       0,         2,       2,    DDS_MIN/2,      DDS_2500M/2,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D2_QB_R   },
    {  TYPE_SAMP_CONV,        3,       0,         3,       3,    DDS_2400M/3,    DDS_MAX/3,       QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D3_QB_R   },
    {  TYPE_SAMP_CONV,        3,       0,         3,       3,    DDS_MIN/3,      DDS_2456M/3,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D3_QB_R   },
    {  TYPE_SAMP_CONV,        4,       0,         4,       2,    DDS_MIN/4,      DDS_2500M/4,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D4_Q1_RC  },
    {  TYPE_CONVERTER,        4,       0,         4,       4,    DDS_1960M/4,    DDS_MAX/4,       QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D4_Q0_R   },
    {  TYPE_SAMP_CONV,        6,       0,         6,       3,    DDS_2400M/6,    DDS_MAX/6,       QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D6_QB_RC  },
    {  TYPE_SAMP_CONV,        6,       0,         6,       3,    DDS_MIN/6,      DDS_2456M/6,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D6_QB_RC  },
    {  TYPE_SAMP_CONV,        8,       0,         8,       2,    DDS_MIN/8,      DDS_2500M/8,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D8_Q1_RC  },
    {  TYPE_CONVERTER,        8,       0,         8,       4,    DDS_1960M/8,    DDS_MAX/8,       QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D8_Q0_RC  },
    {  TYPE_SAMP_CONV,       10,       0,        10,      10,    DDS_2000M/10,   DDS_MAX/10,      QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       0,        10,      10,    DDS_MIN/10,     DDS_2046M/10,    QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       0,        12,       3,    DDS_2400M/12,   DDS_MAX/12,      QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       0,        12,       3,    DDS_MIN/12,     DDS_2456M/12,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       0,        16,       2,    DDS_MIN/16,     DDS_2500M/16,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       0,        16,       4,    DDS_1960M/16,   DDS_MAX/16,      QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       1,        20,      10,    DDS_2000M/20,   DDS_MAX/20,      QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       1,        20,      10,    DDS_MIN/20,     DDS_2046M/20,    QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       1,        24,       3,    DDS_2400M/24,   DDS_MAX/24,      QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       1,        24,       3,    DDS_MIN/24,     DDS_2456M/24,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       1,        32,       2,    DDS_MIN/32,     DDS_2500M/32,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       1,        32,       4,    DDS_1960M/32,   DDS_MAX/32,      QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       2,        40,      10,    DDS_2000M/40,   DDS_MAX/40,      QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       2,        40,      10,    DDS_MIN/40,     DDS_2046M/40,    QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       2,        48,       3,    DDS_2400M/48,   DDS_MAX/48,      QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       2,        48,       3,    DDS_MIN/48,     DDS_2456M/48,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       2,        64,       2,    DDS_MIN/64,     DDS_2500M/64,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       2,        64,       4,    DDS_1960M/64,   DDS_MAX/64,      QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       3,        80,      10,    DDS_2000M/80,   DDS_MAX/80,      QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       3,        80,      10,    DDS_MIN/80,     DDS_2046M/80,    QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       3,        96,       3,    DDS_2400M/96,   DDS_MAX/96,      QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       3,        96,       3,    DDS_MIN/96,     DDS_2456M/96,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       3,       128,       2,    DDS_MIN/128,    DDS_2500M/128,   QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       3,       128,       4,    DDS_1960M/128,  DDS_MAX/128,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       4,       160,      10,    DDS_2000M/160,  DDS_MAX/160,     QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       4,       160,      10,    DDS_MIN/160,    DDS_2046M/160,   QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       4,       192,       3,    DDS_2400M/192,  DDS_MAX/192,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       4,       192,       3,    DDS_MIN/192,    DDS_2456M/192,   QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       4,       256,       2,    DDS_MIN/256,    DDS_2500M/256,   QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       4,       256,       4,    DDS_1960M/256,  DDS_MAX/256,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       5,       320,      10,    DDS_2000M/320,  DDS_MAX/320,     QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       5,       320,      10,    DDS_MIN/320,    DDS_2046M/320,   QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       5,       384,       3,    DDS_2400M/384,  DDS_MAX/384,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       5,       384,       3,    DDS_MIN/384,    DDS_2456M/384,   QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       5,       512,       2,    DDS_MIN/512,    DDS_2500M/512,   QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       5,       512,       4,    DDS_1960M/512,  DDS_MAX/512,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       6,       640,      10,    DDS_2000M/640,  DDS_MAX/640,     QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       6,       640,      10,    DDS_MIN/640,    DDS_2046M/640,   QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       6,       768,       3,    DDS_2400M/768,  DDS_MAX/768,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       6,       768,       3,    DDS_MIN/768,    DDS_2456M/768,   QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       6,      1024,       2,    DDS_MIN/1024,   DDS_2500M/1024,  QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       6,      1024,       4,    DDS_1960M/1024, DDS_MAX/1024,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       7,      1280,      10,    DDS_2000M/1280, DDS_MAX/1280,    QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       7,      1280,      10,    DDS_MIN/1280,   DDS_2046M/1280,  QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       7,      1536,       3,    DDS_2400M/1536, DDS_MAX/1536,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       7,      1536,       3,    DDS_MIN/1536,   DDS_2456M/1536,  QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       7,      2048,       2,    DDS_MIN/2048,   DDS_2500M/2048,  QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       7,      2048,       4,    DDS_1960M/2048, DDS_MAX/2048,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       8,      2560,      10,    DDS_2000M/2560, DDS_MAX/2560,    QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       8,      2560,      10,    DDS_MIN/2560,   DDS_2046M/2560,  QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       8,      3072,       3,    DDS_2400M/3072, DDS_MAX/3072,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       8,      3072,       3,    DDS_MIN/3072,   DDS_2456M/3072,  QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       8,      4096,       2,    DDS_MIN/4096,   DDS_2500M/4096,  QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       8,      4096,       4,    DDS_1960M/4096, DDS_MAX/4096,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       9,      5120,      10,    DDS_2000M/5120, DDS_MAX/5120,    QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       9,      5120,      10,    DDS_MIN/5120,   DDS_2046M/5120,  QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       9,      6144,       3,    DDS_2400M/6144, DDS_MAX/6144,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       9,      6144,       3,    DDS_MIN/6144,   DDS_2456M/6144,  QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       9,      8192,       2,    DDS_MIN/8192,   DDS_2500M/8192,  QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       9,      8192,       4,    DDS_1960M/8192, DDS_MAX/8192,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC }
  };

  std::vector<Clk_Subsystem_Info_Entry> const WdspComplexCSI = {
  //         InfoType,  blk1Dec, blk2Dec, decFactor, chipDec, minSampleRate,  maxSampleRate,   QPLLSelect, PLL(M) PLL(N) PLL(D)   L,  M,  F,  S, RDSelect
    {  TYPE_SAMP_CONV,        2,       0,         2,       2,    DDS_MIN/2,      DDS_2500M/2,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D2_QB_C   },
    {  TYPE_SAMP_CONV,        3,       0,         3,       3,    DDS_2400M/3,    DDS_MAX/3,       QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D3_QB_C   },
    {  TYPE_SAMP_CONV,        3,       0,         3,       3,    DDS_MIN/3,      DDS_2456M/3,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D3_QB_C   },
    {  TYPE_SAMP_CONV,        4,       0,         4,       2,    DDS_MIN/4,      DDS_2500M/4,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D4_Q1_RC  },
    {  TYPE_CONVERTER,        4,       0,         4,       4,    DDS_1960M/4,    DDS_MAX/4,       QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D4_Q0_C   },
    {  TYPE_SAMP_CONV,        6,       0,         6,       3,    DDS_2400M/6,    DDS_MAX/6,       QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D6_QB_RC  },
    {  TYPE_SAMP_CONV,        6,       0,         6,       3,    DDS_MIN/6,      DDS_2456M/6,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D6_QB_RC  },
    {  TYPE_SAMP_CONV,        8,       0,         8,       2,    DDS_MIN/8,      DDS_2500M/8,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D8_Q1_RC  },
    {  TYPE_CONVERTER,        8,       0,         8,       4,    DDS_1960M/8,    DDS_MAX/8,       QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D8_Q0_RC  },
    {  TYPE_SAMP_CONV,       10,       0,        10,      10,    DDS_2000M/10,   DDS_MAX/10,      QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       0,        10,      10,    DDS_MIN/10,     DDS_2046M/10,    QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       0,        12,       3,    DDS_2400M/12,   DDS_MAX/12,      QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       0,        12,       3,    DDS_MIN/12,     DDS_2456M/12,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       0,        16,       2,    DDS_MIN/16,     DDS_2500M/16,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       0,        16,       4,    DDS_1960M/16,   DDS_MAX/16,      QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       1,        20,      10,    DDS_2000M/20,   DDS_MAX/20,      QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       1,        20,      10,    DDS_MIN/20,     DDS_2046M/20,    QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       1,        24,       3,    DDS_2400M/24,   DDS_MAX/24,      QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       1,        24,       3,    DDS_MIN/24,     DDS_2456M/24,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       1,        32,       2,    DDS_MIN/32,     DDS_2500M/32,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       1,        32,       4,    DDS_1960M/32,   DDS_MAX/32,      QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       2,        40,      10,    DDS_2000M/40,   DDS_MAX/40,      QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       2,        40,      10,    DDS_MIN/40,     DDS_2046M/40,    QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       2,        48,       3,    DDS_2400M/48,   DDS_MAX/48,      QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       2,        48,       3,    DDS_MIN/48,     DDS_2456M/48,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       2,        64,       2,    DDS_MIN/64,     DDS_2500M/64,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       2,        64,       4,    DDS_1960M/64,   DDS_MAX/64,      QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       3,        80,      10,    DDS_2000M/80,   DDS_MAX/80,      QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       3,        80,      10,    DDS_MIN/80,     DDS_2046M/80,    QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       3,        96,       3,    DDS_2400M/96,   DDS_MAX/96,      QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       3,        96,       3,    DDS_MIN/96,     DDS_2456M/96,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       3,       128,       2,    DDS_MIN/128,    DDS_2500M/128,   QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       3,       128,       4,    DDS_1960M/128,  DDS_MAX/128,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       4,       160,      10,    DDS_2000M/160,  DDS_MAX/160,     QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       4,       160,      10,    DDS_MIN/160,    DDS_2046M/160,   QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       4,       192,       3,    DDS_2400M/192,  DDS_MAX/192,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       4,       192,       3,    DDS_MIN/192,    DDS_2456M/192,   QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       4,       256,       2,    DDS_MIN/256,    DDS_2500M/256,   QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       4,       256,       4,    DDS_1960M/256,  DDS_MAX/256,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       5,       320,      10,    DDS_2000M/320,  DDS_MAX/320,     QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       5,       320,      10,    DDS_MIN/320,    DDS_2046M/320,   QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       5,       384,       3,    DDS_2400M/384,  DDS_MAX/384,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       5,       384,       3,    DDS_MIN/384,    DDS_2456M/384,   QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       5,       512,       2,    DDS_MIN/512,    DDS_2500M/512,   QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       5,       512,       4,    DDS_1960M/512,  DDS_MAX/512,     QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       6,       640,      10,    DDS_2000M/640,  DDS_MAX/640,     QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       6,       640,      10,    DDS_MIN/640,    DDS_2046M/640,   QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       6,       768,       3,    DDS_2400M/768,  DDS_MAX/768,     QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       6,       768,       3,    DDS_MIN/768,    DDS_2456M/768,   QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       6,      1024,       2,    DDS_MIN/1024,   DDS_2500M/1024,  QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       6,      1024,       4,    DDS_1960M/1024, DDS_MAX/1024,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       7,      1280,      10,    DDS_2000M/1280, DDS_MAX/1280,    QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       7,      1280,      10,    DDS_MIN/1280,   DDS_2046M/1280,  QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       7,      1536,       3,    DDS_2400M/1536, DDS_MAX/1536,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       7,      1536,       3,    DDS_MIN/1536,   DDS_2456M/1536,  QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       7,      2048,       2,    DDS_MIN/2048,   DDS_2500M/2048,  QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       7,      2048,       4,    DDS_1960M/2048, DDS_MAX/2048,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       8,      2560,      10,    DDS_2000M/2560, DDS_MAX/2560,    QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       8,      2560,      10,    DDS_MIN/2560,   DDS_2046M/2560,  QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       8,      3072,       3,    DDS_2400M/3072, DDS_MAX/3072,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       8,      3072,       3,    DDS_MIN/3072,   DDS_2456M/3072,  QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       8,      4096,       2,    DDS_MIN/4096,   DDS_2500M/4096,  QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       8,      4096,       4,    DDS_1960M/4096, DDS_MAX/4096,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC },
    {  TYPE_SAMP_CONV,       10,       9,      5120,      10,    DDS_2000M/5120, DDS_MAX/5120,    QPLL1,     1,     40,     1,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_SAMP_CONV,       10,       9,      5120,      10,    DDS_MIN/5120,   DDS_2046M/5120,  QPLL0,     1,     80,     2,    2,  4,  4,  1, RDS_D10_QB_RC },
    {  TYPE_CONVERTER,       12,       9,      6144,       3,    DDS_2400M/6144, DDS_MAX/6144,    QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       12,       9,      6144,       3,    DDS_MIN/6144,   DDS_2456M/6144,  QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D12_QB_RC },
    {  TYPE_SAMP_CONV,       16,       9,      8192,       2,    DDS_MIN/8192,   DDS_2500M/8192,  QPLL1,     1,     40,     1,    8,  4,  2,  2, RDS_D16_Q1_RC },
    {  TYPE_CONVERTER,       16,       9,      8192,       4,    DDS_1960M/8192, DDS_MAX/8192,    QPLL0,     1,     80,     2,    8,  4,  2,  2, RDS_D16_Q0_RC }
  };

  bool waitFor(Core::HWContext &hwc, unsigned int &rdata, int func, unsigned int mdat, bool isZero)
  {
    Core::Register &reg(hwc.getRegister());
    bool tout(false);
    int trys(2);
    while(trys > 0) {
      rdata = reg.read(func);
      unsigned int ldat(mdat & ((isZero) ? rdata : ~rdata));
      if (ldat == 0)
        return true; // Wait condition met.
      if (!tout) {
        tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
        if (!tout) Cosmos::MicroSecDelay::wait(25); // Do a hard wait between polls.
      }
      else --trys;
    }
    return false;       // Timeout.
  }

  bool ddsWait(Core::HWContext &hwc)
  {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
    Region_Timer rt("WDSPSupport::ddsWait", __FILE__, __LINE__, 0);
#endif
    LTXC::Core::Register &reg(hwc.getRegister());
    using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to THC FPGA reg-space.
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

  const int _ddsResetDly = 20000;

  // Gain Table values for Clock Mod -01
  const unsigned int digGainTable[64] = {
    7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7
  };
  Cosmos::ConstArrayOfInt digGainArray((const int *)digGainTable, sizeof(digGainTable)/sizeof(int), false);

  wdspGetClkSubsystemInfoStatus getClkSubsystemInfo(
    wdspCaptureType captureType,  // real or complex
    double sampleRate,            // the rate at which samples go into the capture memory
    Clk_Subsystem_Info& csi,
    uint16_t decimationFactor)    // the desired decimation ratio, ignore when decimationFactor == UNUSED_DECIMATION
  {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
    Region_Timer rt("WDSPSupport::getClkSubsystemInfo", __FILE__, __LINE__, 0);
#endif
    // search the table of supported sample rate bands to find the entry for the specified sample rate
    auto itr  (( wdsp_real == captureType ) ? WdspRealCSI.begin() : WdspComplexCSI.begin());
    auto iEnd (( wdsp_real == captureType ) ? WdspRealCSI.end()   : WdspComplexCSI.end());
#ifdef DEBUG_CSIE
    int csieIdx = -1;
#endif
    for ( ; itr != iEnd; ++itr) {
#ifdef DEBUG_CSIE
      ++csieIdx;
#endif
      Clk_Subsystem_Info_Entry const &csie(*itr);

      // For the sample rate interface skip rows that are converter interface only.
      // sample rate interface doesn't use decimation.
      if (decimationFactor == UNUSED_DECIMATION) {
        if (csie.infoType == TYPE_CONVERTER) {
          continue;
        }
      }
      // For the converter rate interface skip rows that are sample interface only.
      // converter rate interface uses decimation.
      else if (csie.infoType == TYPE_SAMPLE) {
        continue;
      }

      if ( (csie.minSampleRate <= sampleRate) && (sampleRate <= csie.maxSampleRate) ) {
#ifdef DEBUG_CSIE
        std::cout << "Clk_Subsystem_Info_Entry_" <<  csieIdx  << " dump: " << std::endl;
        std::cout << "      usersampleRate = " << sampleRate << std::endl;
        std::cout << "      userDecFac     = " << decimationFactor << std::endl;
        std::cout << "      block1Dec     = " << csie.block1Dec << std::endl;
        std::cout << "      block2Dec     = " << csie.block2Dec << std::endl;
        std::cout << "      DecFactor     = " << csie.decimationFactor << std::endl;
        std::cout << "      chipDecRatio  = " << csie.chipDecRatio << std::endl;
        std::cout << "      minSampleRate = " << csie.minSampleRate << std::endl;
        std::cout << "      maxSampleRate = " << csie.maxSampleRate << std::endl;
        std::cout << "      QPLLSelect    = " << csie.QPLLSelect << std::endl;
        std::cout << "              PLL_M = " << csie.PLL_M << std::endl;
        std::cout << "              PLL_N = " << csie.PLL_N << std::endl;
        std::cout << "              PLL_D = " << csie.PLL_D << std::endl;
        std::cout << "                  L = " << csie.L << std::endl;
        std::cout << "                  M = " << csie.M << std::endl;
        std::cout << "                  F = " << csie.F << std::endl;
        std::cout << "                  S = " << csie.S << std::endl;
        std::cout << "  ReorderDataSelect = " << csie.RDSelect << std::endl;
#endif

        if ((decimationFactor != UNUSED_DECIMATION) && (decimationFactor != csie.decimationFactor)) {
          continue; // not the right decimation, move to the next one
        } 
        
        // Fill in the Clk_Subsystem_Info for the specified sample rate
        csi.captureType = captureType;                              // real or complex
        csi.isSweptS = false;
        csi.sampleRate = sampleRate;
        csi.decimationFactor = csie.decimationFactor;               // aka decimation ratio
        csi.converterRate = csi.sampleRate * csi.decimationFactor;  // the ADC sample clock
        csi.adc.Block1_Decimation  = csie.block1Dec;
        csi.adc.Chip_Decimation_Ratio = csie.chipDecRatio;          
        csi.sail.Block2_Decimation = csie.block2Dec;
        csi.sail.PLL_Select        = csie.QPLLSelect;
        csi.sail.M                 = csie.PLL_M;
        csi.sail.N                 = csie.PLL_N;
        csi.sail.D                 = csie.PLL_D;
        csi.sail.reorderDataSelect = csie.RDSelect;

        // uint16_t LMFC_ratio(csie.decimationFactor * csie.S * K);

        // The formula for calculating the FPGA clock divider value comes from column S
        // (FPGA clk ratio) of the calc tab in AD9689_design_info.xlsx
        // The order of performing the calculation is manipulated to avoid overflow/underflow.
        // csi.hmc.fpgaClkDiv = csie.chipDecRatio * csie.L / csie.M / Nprime / 10 * 8 * 40;
        double fpgaClkDiv = (double)csie.chipDecRatio * (double)csie.L / (double)csie.M;
        fpgaClkDiv /= (double)Nprime;
        fpgaClkDiv /= 10.0;
        fpgaClkDiv *= (8 * 40);
        csi.hmc.fpgaClkDiv = static_cast<uint16_t>(fpgaClkDiv);

        // The Sysref clock divider value comes from column T (Sysref Ratio) of the calc tab
        // in AD9689_design_info.xlsx. The value is will be 3840 (0xf) for all
        // decimations except for a decimation of 16. For decimation 16, it will
        // be 1536 (0x6). The reason decimation 16 cannot be 3840 is because the
        // Sysref/LFMC ratio must be an integer value.
        if (csi.adc.Block1_Decimation == 10)
          csi.hmc.sysrefClkDiv = 0xf;
        else
          csi.hmc.sysrefClkDiv = 0xc;

        csi.sail.F = csie.F;
        csi.sail.K = K;
        uint16_t lanesUsedMask(0x00);
        for ( int i(0); i < csie.L; ++i )
          lanesUsedMask |= (0x1 << i);
        csi.sail.L = lanesUsedMask;
         
        // Data path delay to be programmed to DIG_DPATH_DEL
        if ( (0 == csi.sail.Block2_Decimation) && (16 != csi.adc.Block1_Decimation) ) {
          csi.sail.Datapath_Delay = tblock1[csi.adc.Block1_Decimation];
        } else if ( 10 == csi.adc.Block1_Decimation ) {
          csi.sail.Datapath_Delay = tblock2_10[csi.sail.Block2_Decimation];
        } else if ( 12 == csi.adc.Block1_Decimation ) {
          if ( DDS_2500M < csi.converterRate )
            csi.sail.Datapath_Delay = tblock2_12_over2500MHz[csi.sail.Block2_Decimation];
          else
            csi.sail.Datapath_Delay = tblock2_12[csi.sail.Block2_Decimation];
        } else if ( 16 == csi.adc.Block1_Decimation ) {
          if ( DDS_2500M < csi.converterRate )
            csi.sail.Datapath_Delay = tblock2_16_over2500MHz[csi.sail.Block2_Decimation];
          else
            csi.sail.Datapath_Delay = tblock2_16[csi.sail.Block2_Decimation];
        }

        // There is a 23 JESD clock cycle difference in the datpath latency
        // between Mod 1/2 firmware and Mod 16/32 firmmare.
        static bool anyMod2(WDSPSupport::reference().isMod2(0));            
        if(!anyMod2 && csi.sail.Datapath_Delay >= 23)
          csi.sail.Datapath_Delay -= 23;

        // From SPR 189569, a 200nsec delay must be added to fix trigger variability.
        // Must be applied to kayak v2.1.13
        Core::Resource rsrc("WDSPDIG");
        Core::Fpga &kayakFpga = rsrc.getFirstResourceItem().getInstrument().getModule("Kayak").getFpga("KayakWdsp");

        // DPATH delay is dependent on the converter rate. Calc # cycles for 200nsec
        if (kayakFpga.getDesignRev() == 0x2010D)
          csi.sail.Datapath_Delay += static_cast<uint16_t>( std::floor((csi.converterRate/csi.hmc.fpgaClkDiv)*200e-9) );

        // correct delay shift between Xseg ON & OFF
        if (!WDSPSupport::reference().IsXsegEnabled())
          csi.sail.Datapath_Delay += static_cast<uint16_t>( std::floor((csi.converterRate/csi.hmc.fpgaClkDiv)*65e-9) );

        csi.adc.F = csie.F;  // Octets Per Frame
        csi.adc.L = csie.L;  // Num Lanes
        csi.adc.M = csie.M;  // Num Converters
        csi.adc.S = csie.S;  // Samples Per Converter Frame

        // Chip mode selection is 0 (full BW) for decimation 1, and 2 (two DDCs)
        // for all other decimations
        if (csi.adc.Block1_Decimation == 1)
          csi.adc.Chip_Mode = 0x0;
        else
        csi.adc.Chip_Mode = 0x3;
            
        // The DDC decimation values come from p.106/107 of the AD9689 Datasheet.
        // DDC Decimation Rate to be programmed to Adc reg 0x310 and Adc reg 0x311
        // respectively. The decimation values must be the same for both DDCs,
        // with only input selections varying for Chan A and Chan B
        csi.adc.DDC0_Decimation_Rate_Sel1 = ddcDecConstAccess(ddcDecRateSel1, csi.adc.Block1_Decimation); // 0x310
        csi.adc.DDC0_Decimation_Rate_Sel2 = ddcDecConstAccess(ddcDecRateSel2, csi.adc.Block1_Decimation); // 0x311
        csi.adc.DDC1_Decimation_Rate_Sel1 = ddcDecConstAccess(ddcDecRateSel1, csi.adc.Block1_Decimation); // 0x330
        csi.adc.DDC1_Decimation_Rate_Sel2 = ddcDecConstAccess(ddcDecRateSel2, csi.adc.Block1_Decimation) | 0x5; // Ch B select - 0x331
        
        csi.adc.DDC2_Decimation_Rate_Sel1 = ddcDecConstAccess(ddcDecRateSel3, csi.adc.Block1_Decimation); // 0x350
        csi.adc.DDC2_Decimation_Rate_Sel2 = ddcDecConstAccess(ddcDecRateSel4, csi.adc.Block1_Decimation); // 0x351
        
        csi.adc.DDC3_Decimation_Rate_Sel1 = ddcDecConstAccess(ddcDecRateSel3, csi.adc.Block1_Decimation); // 0x370
        csi.adc.DDC3_Decimation_Rate_Sel2 = ddcDecConstAccess(ddcDecRateSel4, csi.adc.Block1_Decimation) | 0x5; // Ch B select - 0x371
        
        // The formula for calculating the SLR Frequency comes from the calc tab in AD9689_design_info.xlsx
        // The order of performing the calculation is manipulated to avoid overflow/underflow.
        csi.adc.SLR_Freq_Hz = csi.converterRate * (double(csi.adc.M) * double(Nprime) * 10.0 / 8.0 / double(csi.adc.L) / double(csie.chipDecRatio));
        
        // Determine the Serial Lane Rate (the SLR range selection value)
        double const SLR_Freq_Gbps(csi.adc.SLR_Freq_Hz * 1e-9);
        if ( (1.6875 <= SLR_Freq_Gbps) && (SLR_Freq_Gbps <= 3.375) ) {
          csi.adc.SLR = 5;  // blue
        } else if ( (3.375 < SLR_Freq_Gbps) && (SLR_Freq_Gbps <= 6.75) ) {
          csi.adc.SLR = 1;  // green
        } else if ( (6.75 < SLR_Freq_Gbps) && (SLR_Freq_Gbps <= 12.5) ) {
          csi.adc.SLR = 0;  // orange
        } else {
          return wdspGetClkSubsystemInfoStatus::InvalidSLR;
        }
        break;
      }
    }

    if ( itr == iEnd )
      // The iteration made it to the end of the table so the specified rate is not supported
      return wdspGetClkSubsystemInfoStatus::InvalidRate;
    else
      return wdspGetClkSubsystemInfoStatus::Success;
  }

  static const char sysrefCalMap[] = {
    -27, -26, -25, -24, -23, -22, -21, -20, -12, -50, -50, -50, -50, -50, -50, -50,
    -50, -50, -50, -50, -50, -50, -50, -50, -11, -50, -50, -50, -50, -50, -50, -50,
    -50, -50, -50, -50, -50, -50, -50, -50, -10, -50, -50, -50, -50, -50, -50, -50,
    -50, -50, -50, -50, -50, -50, -50, -50,  -9, -50, -50, -50, -50, -50, -50, -50,
    -50, -50, -50, -50, -50, -50, -50, -50,  -8, -50, -50, -50, -50, -50, -50, -50,
    -50, -50, -50, -50, -50, -50, -50, -50,  -7, -50, -50, -50, -50, -50, -50, -50,
    -50, -50, -50, -50, -50, -50, -50, -50,  -6, -50, -50, -50, -50, -50, -50, -50,
    -50, -50, -50, -50, -50, -50, -50, -50,  -5, -50, -50, -50, -50, -50, -50, -50,
     11, -50, -50, -50, -50, -50, -50, -50,  -4,  -3,  -2,  -1,   0,   1,   2,   3,
     20, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50,
     21, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50,
     22, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50,
     23, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50,
     24, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50,
     25, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50,
     26, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50, -50
  };
} // end namespace


wdspGetClkSubsystemInfoStatus LTXC::WDSP_DIG::GetSweptSClkSubsystemInfo(
  Clk_Subsystem_Info& csi )
{
  // For sweptS use the Swept-S paramters. 
  wdspGetClkSubsystemInfoStatus status = GetClkSubsystemInfo(wdsp_complex, WDSPSupport::sweptSConverterRate, WDSPSupport::sweptSAdcDecimation, csi);
  if (Success == status) {
    csi.sail.Block2_Decimation =  WDSPSupport::sweptSFpgaDecimationStage;
    csi.sampleRate = WDSPSupport::sweptSEffectiveSampleRate;
    csi.isSweptS = true;
    // Data path delay to be programmed to DIG_DPATH_DEL when Fpga DDC is on    
    // Use Table 19 (delay1) and Table 20 (delay2) in the Sailboat FS
    // DIG_DPATH_DEL = delay2 - delay1
    const uint16_t delay1(FPGA_DDC_DPATH_DELAY1[WDSPSupport::sweptSAdcDecimation]);
    const uint16_t delay2(FPGA_DDC_DPATH_DELAY2_NOM[WDSPSupport::sweptSFpgaDecimationStage]);
    csi.sail.Datapath_Delay = delay2 - delay1;
    
    // There is a 23 JESD clock cycle difference in the datpath latency
    // between Mod 1/2 firmware and Mod 16/32 firmmare.
    static bool anyMod2(WDSPSupport::reference().isMod2(0));    
    if(!anyMod2 && csi.sail.Datapath_Delay >= 23)
      csi.sail.Datapath_Delay -= 23;

    // From SPR 189569, a 200nsec delay must be added to fix trigger variability.
    // Must be applied to kayak v2.1.13
    Core::Resource rsrc("WDSPDIG");
    Core::Fpga &kayakFpga = rsrc.getFirstResourceItem().getInstrument().getModule("Kayak").getFpga("KayakWdsp");

    // DPATH delay is dependent on the converter rate. Calc # cycles for 200nsec
    if (kayakFpga.getDesignRev() == 0x2010D)
      csi.sail.Datapath_Delay += static_cast<uint16_t>( std::floor((csi.converterRate/csi.hmc.fpgaClkDiv)*200e-9) );

    // correct delay shift between Xseg ON & OFF
    if (!WDSPSupport::reference().IsXsegEnabled())
      csi.sail.Datapath_Delay += static_cast<uint16_t>( std::floor((csi.converterRate/csi.hmc.fpgaClkDiv)*65e-9) );
  }
  
  return status;
}

wdspGetClkSubsystemInfoStatus LTXC::WDSP_DIG::GetClkSubsystemInfo(
  wdspCaptureType captureType,  // real or complex
  double sampleRate,            // the rate at which samples go into the capture memory
  Clk_Subsystem_Info& csi)
{
  if (sampleRate < DDS_MIN/8192 || sampleRate > DDS_MAX)
    return wdspGetClkSubsystemInfoStatus::InvalidRate;

  return getClkSubsystemInfo(captureType, sampleRate, csi, UNUSED_DECIMATION);
}

wdspGetClkSubsystemInfoStatus LTXC::WDSP_DIG::GetClkSubsystemInfo(
  wdspCaptureType captureType,  // real or complex
  double converterRate,         // the rate at which the ADC samples its input
  uint16_t decimationFactor,    // the desired decimation ratio
  Clk_Subsystem_Info& csi )
{
  bool found = true;

  if ((converterRate < DDS_MIN) || (DDS_MAX < converterRate))
    return wdspGetClkSubsystemInfoStatus::InvalidRate;

  if ( ((captureType == wdsp_complex) && (decimationFactor <= 1)) ||
       (!(found = (std::find(ValidDecFactor.begin(), ValidDecFactor.end(), decimationFactor) != ValidDecFactor.end()))) ) {
    return wdspGetClkSubsystemInfoStatus::InvalidDecimation;
  }

  double sampleRate(converterRate / decimationFactor);
  wdspGetClkSubsystemInfoStatus stat = getClkSubsystemInfo(captureType, sampleRate, csi, decimationFactor);
  return stat;
}

WDSPSupport& WDSPSupport::reference()
{
  static WDSPSupport instance;
  return instance;
}

WDSPSupport::WDSPSupport() : enableDelayFromRegister(false), isDMDx(false), isXsegEnabled(true)
{
  smaRscMap.clear();
  testSqrRscMap.clear();
  testSineRscMap.clear();
  segRscMap.clear();

  std::string const& tester_type(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (tester_type == "PHX")
    isDMDx = true;
}

WDSPSupport::wdspClockSubsystemErr WDSPSupport::InitClockSubsystem(Core::HWContext &hwc) const
{
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPSupport::InitClockSubsystem", __FILE__, __LINE__, 0);
#endif
  wdspClockSubsystemErr initStatus;
  bool syncAchieved(false);
  bool sysrefAchieved(false);
  uint32_t linkErrStatus(0xffffffff);
  uint32_t debugStatus(0);
  bool noTimeout(true);

  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter iIter(hwc.getResource());!iIter.atEnd();++iIter) { // Iterate across instruments in resource
    Core::Instrument &instr(iIter.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument
    using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to the SPIBUS register space.
    reg.write(CLK_DIG_CTRL_Kayak, CLK_DIG_CTRL_Kayak_DRIVE_EN | CLK_DIG_CTRL_Kayak_DRIVE_EN_WE); // Make sure clock drive enabled
    reg.write(CLK_DIG_GAIN_TABLE_P_Kayak, 0); // Set hydrant pointer to 0
#if 1
    for ( int i(0); i < 64; ++i ) {
      reg.write(CLK_DIG_GAIN_TABLE_Kayak, digGainTable[i]);
    }
#else // TODO: Not working on hw, need to investigate
    reg.dmaWrite(CLK_DIG_GAIN_TABLE_Kayak, digGainArray);
#endif
    // reset DDS and restore
    reg.write(CLK_DDS_SETTLE_Kayak, 100 | CLK_DDS_SETTLE_Kayak_TIME_WE); // Time required for DDS to settle if loop gain changed
    reg.write(CLK_DDS_CSR_Kayak, CLK_DDS_CSR_Kayak_DDS_RST |  CLK_DDS_CSR_Kayak_DDS_RST_WE);
    ddsWait(hwc);        // Wait for Shifter Busy.
    reg.write(CLK_DDS_CSR_Kayak, CLK_DDS_CSR_Kayak_DDS_RST_WE);
    ddsWait(hwc);        // Wait for Shifter Busy.
    hwc.usDelay().wait(reg.getTag(_ddsResetDly).get());
    // Setup Main DDS (clk1074)
    reg.write(CLK_DDS_CSR_Kayak, 1 | CLK_DDS_CSR_Kayak_DDS_SEL_WE);

    //-----------------------------------
    reg.write(CLK_DDS_DATA0_Kayak,   0x99);  // Setup serial config port.
    reg.write(CLK_DDS_DATA1_Kayak,  0x902);
    reg.write(CLK_DDS_DATA2_Kayak,      0);
    reg.write(CLK_DDS_DATA3_Kayak,      0);
    reg.write(CLK_DDS_INS_Kayak, (CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW_WE | (0x10 << CLK_DDS_INS_Kayak_INST_OFFSET)));
    ddsWait(hwc);        // Wait for Shifter Busy.

    reg.write(CLK_DDS_DATA0_Kayak,   0x90); // Power down un-used sections.
    reg.write(CLK_DDS_DATA1_Kayak,      0);
    reg.write(CLK_DDS_DATA2_Kayak,      0);
    reg.write(CLK_DDS_DATA3_Kayak,      0);
    reg.write(CLK_DDS_INS_Kayak, (CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW_WE | (0x11 << CLK_DDS_INS_Kayak_INST_OFFSET)));
    ddsWait(hwc);        // Wait for Shifter Busy.

    reg.write(CLK_DDS_DATA0_Kayak,      0); // Write the frequency tuning word.
    reg.write(CLK_DDS_DATA1_Kayak, 0x5a00);
    reg.write(CLK_DDS_DATA2_Kayak,  0x262);
    reg.write(CLK_DDS_DATA3_Kayak,      0);
    reg.write(CLK_DDS_INS_Kayak, (CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW_WE | (0x14 << CLK_DDS_INS_Kayak_INST_OFFSET)));
    ddsWait(hwc);        // Wait for Shifter Busy.

    // Setup DIG DDS (default 1.9Ghz)
    reg.write(CLK_DDS_CSR_Kayak, 3 | CLK_DDS_CSR_Kayak_DDS_SEL_WE);

    //-----------------------------------
    reg.write(CLK_DDS_DATA0_Kayak,   0x99);  // Setup serial config port.
    reg.write(CLK_DDS_DATA1_Kayak,  0x902);
    reg.write(CLK_DDS_DATA2_Kayak,      0);
    reg.write(CLK_DDS_DATA3_Kayak,      0);
    reg.write(CLK_DDS_INS_Kayak, (CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW_WE | (0x10 << CLK_DDS_INS_Kayak_INST_OFFSET)));
    ddsWait(hwc);        // Wait for Shifter Busy.

    reg.write(CLK_DDS_DATA0_Kayak,   0x90); // Power down un-used sections.
    reg.write(CLK_DDS_DATA1_Kayak,      0);
    reg.write(CLK_DDS_DATA2_Kayak,      0);
    reg.write(CLK_DDS_DATA3_Kayak,      0);
    reg.write(CLK_DDS_INS_Kayak, (CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW_WE | (0x11 << CLK_DDS_INS_Kayak_INST_OFFSET)));
    ddsWait(hwc);        // Wait for Shifter Busy.

    reg.write(CLK_DDS_CSR_Kayak, 0 | CLK_DDS_CSR_Kayak_DDS_SEL_WE);
  }

  // Set DIG DDS freq to default value
  const WDSPDDSSupport &ddsRef(WDSPDDSSupport::reference());
  WDSPDDSSupport::wdspDDSErr digDdsErr = ddsRef.programDds(hwc, WDSPDDSSupport::digDDS, WDSPDDSSupport::digDdsDef);

  if ( WDSPDDSSupport::ddsSuccess == digDdsErr )
  {
    // Load reorder data
    SetReorderData(hwc, RDS_D1_QB_R);
    
    // Set datapath delay
    SetDatapathDelay(hwc, INIT_DPATH_DELAY);

    // Init the HMC, ADC, JESD respectively
    const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
    noTimeout = adcRef.Init(hwc); // Calls Init() for HMC, ADC, and JESD

    if (noTimeout)
    {
      // Check link status
      const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
      for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        Core::SitelessHwResource segRsrcSiteLess(segItr.getFirstResourceItem());        
        Core::HWContext::ResourcePusher push(hwc, segRsrcSiteLess);
        noTimeout &= jesdRef.GetFpgaJesdLinkStatus(hwc, syncAchieved, sysrefAchieved, linkErrStatus, debugStatus);
      }
    }
  }

  if ( (WDSPDDSSupport::ddsSuccess == digDdsErr) && noTimeout && syncAchieved && sysrefAchieved )
    initStatus = Success;
  else if ((WDSPDDSSupport::ddsTimeout == digDdsErr))
    initStatus = ProgramDdsErr;
  else if ((!noTimeout) )
    initStatus = Timeout;
  else if (!syncAchieved || !sysrefAchieved)
    initStatus = LinkStateBad;
  else
    initStatus = ErrUnknownState;

  return initStatus;
}

// ----------------------------------------------------------------------------
// Validates the correct init values are programmed to the appropriate
// registers
// ----------------------------------------------------------------------------
bool WDSPSupport::GetIncorrectInitialHwRegStates(Core::HWContext &hwc, IncorrectClockHwStates &hwState) const
{
  bool testPassed(true);
  Core::Register &reg(hwc.getRegister());  
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  const WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());
  const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());

  testPassed &= adcRef.GetAdcIncorrectInitialHwRegStates(hwc, hwState);
  testPassed &= hmcRef.GetHmcIncorrectInitialHwRegStates(hwc, hwState);
  testPassed &= jesdRef.GetJesdIncorrectInitialHwRegStates(hwc, hwState);

  // Check the Adc Reorder Table and Dig Datapath Delay are initialized to correct values
  using namespace WDSP_DIG::SEG1::SAIL;  
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    int slot = segItr.getSlotId();
    std::string regbusName = (*segItr).getRegisterBus().getName(false);
    std::vector<unsigned int> reorderData = GetReorderData(hwc);
    for ( int i(0); i < numReorderDatWords; ++i ) {
      if (reorderData[i] != adcReorderTable[0][i]) {
        hwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("SAILBOAT", slot, regbusName, DIG_REORDER_DAT, reorderData[i], adcReorderTable[0][i]));
        testPassed = false;
      }
    }
    // Check the Dig Datapath Delay and UTP registers are initialized to correct values
    // DIG_DPATH_DELAY, DIG_CONTROL, DIG_UTP_PERIOD, DIG_TEST_DDS_CTL and DIG_TEST_AUX are per-channel registers
    for (Core::RsrcItemIter itemItr(*segItr); !itemItr.atEnd(); ++itemItr) {
      reg.setResource(*itemItr);  
      unsigned dpathDelay = reg.read(DIG_DPATH_DEL);
      unsigned digUtpPeriod = reg.read(DIG_UTP_PERIOD);
      unsigned digControl = reg.read(DIG_CONTROL);
      unsigned digTestDdsCtl = reg.read(DIG_TEST_DDS_CTL);
      unsigned digTestAux = reg.read(DIG_TEST_AUX);

      if (dpathDelay != INIT_DPATH_DELAY) {
        hwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("SAILBOAT", slot, regbusName, DIG_DPATH_DEL, dpathDelay, INIT_DPATH_DELAY));
        testPassed = false;
      }  
      uint16_t digControlDefault(DIG_CONTROL_ARM_DELAY_EN);
      // 2nd chan of each WDSP slice has its ADC data inverted in the artwork of the board
      bool adcDataInverted((1 & WDSPConfigSupport::getDspRelChannelId(itemItr->getFirstResourceItem())) ? false : true);
      if ( adcDataInverted )
         digControlDefault |= DIG_CONTROL_ADC_DATA_INVERT;
      if (digControl != digControlDefault) {
        hwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("SAILBOAT", slot, regbusName, DIG_CONTROL, digControl, digControlDefault));
        testPassed = false;
      }
      if (digUtpPeriod != 0) {
        hwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("SAILBOAT", slot, regbusName, DIG_UTP_PERIOD, digUtpPeriod, 0));
        testPassed = false;
      }
      if (digTestDdsCtl != 0) {
        hwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("SAILBOAT", slot, regbusName, DIG_TEST_DDS_CTL, digTestDdsCtl, 0));
        testPassed = false;
      }
      if (digTestAux != 0) {
        hwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("SAILBOAT", slot, regbusName, DIG_TEST_AUX, digTestAux, 0));
        testPassed = false;
      }
    }
  }
  return testPassed;
}

// ----------------------------------------------------------------------------
// Change the DDS freq and perform all update actions required after
// change in converter rate (ResetAdcJesd, SyncJesd, and SetDecimation)
// ----------------------------------------------------------------------------
WDSPSupport::wdspClockSubsystemErr WDSPSupport::ProgramClockSubsystem(Core::HWContext &hwc, const Clk_Subsystem_Info& csi) const
{
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPSupport::ProgramClockSubsystem all", __FILE__, __LINE__, 0);
#endif
  Core::Register &reg(hwc.getRegister());
  const Core::Resource &rsrc(hwc.getResource());
  const WDSPDDSSupport &ddsRef(WDSPDDSSupport::reference());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  WDSPADCSupport::wdspDecimationErr decStatus(WDSPADCSupport::Success);

  if (!rsrc.getFirstResourceItem().getInstrument().getModule("Kayak").isAlive(hwc, 0)) return ErrUnknownState;; // Kayak FPGA not loaded yet so let's skip programming jesd

  // Set DIG DDS freq
  WDSPDDSSupport::wdspDDSErr digDdsErr = ddsRef.programDds(hwc, WDSPDDSSupport::digDDS, csi.converterRate);

  if ( WDSPDDSSupport::ddsSuccess == digDdsErr )
  {
    // Load reorder data
    SetReorderData(hwc, csi.sail.reorderDataSelect);
    
    // Set datapath delay
    SetDatapathDelay(hwc, csi.sail.Datapath_Delay);

    // Set appropriate Adc decimation and resync. SetDecimation will always call SyncJesd and will always take 10-18ms.
    decStatus = adcRef.SetDecimation(hwc, csi);

    // Set appropriate Fpga decimation
    using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(Core::SitelessHwResource(*segItr));
      unsigned int val = DIG_DSP_REAL_OR_CMPLX_WE | (csi.captureType <<  DIG_DSP_REAL_OR_CMPLX_OFFSET) |
        DIG_DSP_FPGA_DSP_DECIM_WE | (csi.sail.Block2_Decimation << DIG_DSP_FPGA_DSP_DECIM_OFFSET);
      reg.write(DIG_DSP, val);
    }
  }

  if ((WDSPDDSSupport::ddsSuccess == digDdsErr) && (WDSPADCSupport::Success == decStatus))
    return SuccessAndSyncJesd; // instead of Success because SyncJesd occurred within SetDecimation.
  else if ((WDSPDDSSupport::ddsSuccess != digDdsErr))
    return ProgramDdsErr;
  else if ((WDSPADCSupport::Timeout == decStatus))
    return Timeout;
  else if ((WDSPADCSupport::LinkStateBad == decStatus))
    return LinkStateBad;
  else 
    return ErrUnknownState; 
}


// ----------------------------------------------------------------------------
// WDSPSupport::FindAlternateDsp (used with RF DSP Recorder)
// ----------------------------------------------------------------------------
std::string WDSPSupport::FindAlternateDsp(const  Clk_Subsystem_Info &csiInCurrent, const  Clk_Subsystem_Info &csiInPrevious) const
{
    std::stringstream dataOut;
    double sampleRate = csiInCurrent.converterRate/csiInCurrent.decimationFactor;

    dataOut << "DSP Setups To Achieve " << sampleRate/1e6 << "MHz" << std::endl;
    dataOut << "----------------------------------------" << std::endl;
    dataOut << " Converter Rate (MHz)   Decimation" << std::endl;

    //Given the current csi setup, lets find some other settings the provide the equivalent effective sample rate
    
    wdspCaptureType captureType = csiInCurrent.captureType;
    auto itr  (( wdsp_real == captureType ) ? WdspRealCSI.begin() : WdspComplexCSI.begin());
    auto iEnd (( wdsp_real == captureType ) ? WdspRealCSI.end()   : WdspComplexCSI.end());
    
    std::map<std::pair<double, uint32_t>,uint32_t> ratePairs;
    size_t x(0);
    for ( ; itr != iEnd; ++itr) 
    {
        Clk_Subsystem_Info_Entry const &csie(*itr);
        if ( (csie.minSampleRate <= sampleRate) && (sampleRate <= csie.maxSampleRate) ) 
        {
            ratePairs[std::pair<double, uint32_t>(sampleRate*csie.decimationFactor, csie.decimationFactor)] = x;
            ++x;
        }
    }
    
    std::map<std::pair<double, uint32_t>,uint32_t>::iterator rpIt;
    for(rpIt=ratePairs.begin();rpIt!=ratePairs.end();++rpIt)
    {
       dataOut << std::setw(13) << rpIt->first.first/1e6 << std::setw(17) << rpIt->first.second << std::endl; 
    }
  
    std::string outputString(dataOut.str());
    outputString +=FindAlternateRates(csiInPrevious);
 
    return(outputString);
}

// ----------------------------------------------------------------------------
// WDSPSupport::FindAlternateRates (used with RF DSP Recorder)
// ----------------------------------------------------------------------------
std::string WDSPSupport::FindAlternateRates(const Clk_Subsystem_Info &csiIn ) const
{
    std::stringstream dataOut; 
    const std::vector<std::vector<uint32_t>> deciGroups = {{1, 2, 4, 8, 16}, {3, 6, 12}, {10}};
    const uint32_t maxBlock2 = 512;
    double ConverterRate = csiIn.converterRate;

    wdspCaptureType ctype =  csiIn.captureType;
    bool isComplex = (ctype == wdsp_complex);

    dataOut << std::endl << "Alternative DSP Setups To Avoid Resync" << std::endl;
    dataOut <<              "--------------------------------------" << std::endl;
    dataOut << " Sample Rate   Decimation    Converter Rate" << std::endl;

    for(size_t grp = 0;grp<deciGroups.size();++grp)
    {
        uint32_t currentBlock1 = csiIn.adc.Block1_Decimation;
        std::vector<uint32_t>::iterator it;
        if(std::find(deciGroups[grp].begin(), deciGroups[grp].end(), currentBlock1)!=deciGroups[grp].end())
        {
            for(size_t dindex = 0; dindex < deciGroups[grp].size(); ++dindex)
            {
                uint16_t deci1 = deciGroups[grp][dindex];

                for(uint16_t deci2 = 1; deci2 <= maxBlock2; deci2 <<= 1)
                {
                    uint16_t deciTotal = deci1*deci2;
                    double rate = ConverterRate/(double)deciTotal;

                    wdspCaptureType captype = wdsp_real;

                    if(isComplex)
                        captype = wdsp_complex;

                    Clk_Subsystem_Info csiLocal;
                    wdspGetClkSubsystemInfoStatus status = getClkSubsystemInfo(captype,  // real or complex
                                                                               rate,     // the rate at which samples go into the capture memory
                                                                               csiLocal,
                                                                               deciTotal);
                                        
                    if(status==wdspGetClkSubsystemInfoStatus::Success && 
                       csiLocal.adc.Block1_Decimation == deci1        && 
                       ::pow(2, csiLocal.sail.Block2_Decimation) == deci2)
                    {
                        dataOut << std::fixed << std::setw(12) << rate/1e6 << std::setw(12) << deciTotal << std::setw(18) << ConverterRate/1e6 << std::endl;
                    }
                }
            }
        }
    }
 
    return(dataOut.str());
}


// ----------------------------------------------------------------------------
// WDSPSupport::GetResyncGroup (used with RF DSP Recorder)
// ----------------------------------------------------------------------------
unsigned WDSPSupport::GetResyncGroup(unsigned block1Deci, double converterRate)
{
    const std::vector<std::vector<unsigned>> deciGroups = {{1, 2, 4, 8, 16}, {3, 6, 12}, {10}};

    unsigned groupNum = 0;

    for(size_t grp = 0;grp<deciGroups.size();++grp)
    {
        unsigned currentBlock1 = block1Deci;

        if (std::find(deciGroups[grp].begin(), deciGroups[grp].end(), currentBlock1)!=deciGroups[grp].end())
        {    
            std::pair<double, unsigned> rgroupPair(converterRate, grp);
            std::vector<std::pair<double, unsigned>>::iterator p = std::find(m_globalGroups.begin(), m_globalGroups.end(), rgroupPair);

            if (p == m_globalGroups.end())
            {
                m_globalGroups.push_back(rgroupPair);
                groupNum = m_globalGroups.size()-1;
            }
            else
                groupNum = p-m_globalGroups.begin();
        }
    }

    return(groupNum);
}


// ----------------------------------------------------------------------------
// Compare csi and csiPrev and perform only necessary update actions.
// ----------------------------------------------------------------------------
WDSPSupport::wdspClockSubsystemErr WDSPSupport::ProgramClockSubsystem(Core::HWContext &hwc, const Clk_Subsystem_Info& csi, const Clk_Subsystem_Info& csiPrev) const
{
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPSupport::ProgramClockSubsystem deltas", __FILE__, __LINE__, 0);
#endif
  Core::Register &reg(hwc.getRegister());
  const Core::Resource &rsrc(hwc.getResource());
  const WDSPDDSSupport &ddsRef(WDSPDDSSupport::reference());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());
  WDSPDDSSupport::wdspDDSErr digDdsErr(WDSPDDSSupport::ddsSuccess);
  WDSPADCSupport::wdspDecimationErr decStatus(WDSPADCSupport::Success);  
  bool syncCheck(true);
  bool noTimeout(true);
  bool changeFreq(false);
  bool changeDecGroup(false);
  bool syncJesdOccurred(false);

  if (!rsrc.getFirstResourceItem().getInstrument().getModule("Kayak").isAlive(hwc, 0)) return wdspClockSubsystemErr::ErrUnknownState;

  if (csi.converterRate != csiPrev.converterRate) {
    // Set DIG DDS freq
    digDdsErr = ddsRef.programDds(hwc, WDSPDDSSupport::digDDS, csi.converterRate);
    changeFreq = true;
  }

  if ( WDSPDDSSupport::ddsSuccess == digDdsErr )
  {
    if (csi.sail.reorderDataSelect != csiPrev.sail.reorderDataSelect)
      SetReorderData(hwc, csi.sail.reorderDataSelect);

    if (csi.sail.Datapath_Delay != csiPrev.sail.Datapath_Delay) 
      SetDatapathDelay(hwc, csi.sail.Datapath_Delay);

    if ((csi.adc.Chip_Decimation_Ratio != csiPrev.adc.Chip_Decimation_Ratio) || (csi.adc.Block1_Decimation != csiPrev.adc.Block1_Decimation)) {
      // A SyncJesd() is only required if freq is changed or the decimation is not within the same
      // decimation group as the previous value 
      if (changeFreq || (csi.adc.Chip_Decimation_Ratio != csiPrev.adc.Chip_Decimation_Ratio)) 
      {
        decStatus = adcRef.SetDecimation(hwc, csi);
        changeDecGroup = true;
        syncJesdOccurred = true;
      } 
      else  // (currDecGroup == prevDecGroup)
      {
       // There is an issue when programming the ADC decimation from 12 to 3 or from 3 to 12.
       // Even though the decimations are within the same group the adc loses alignment.
       // We found that going from 12 to 6 to 3 or from 3 to 6 to 12 the adc doesn't lose alignment.
       // So check if the adc is going from 12 to 3 or 3 to 12 and program the clock subsystem to decimation 6 first 
       // and then to the desired decimation.

        uint32_t curBlock1Decimation(csi.adc.Block1_Decimation);
        uint32_t prevBlock1Decimation(csiPrev.adc.Block1_Decimation);

        if (((prevBlock1Decimation == 3) && (curBlock1Decimation == 12)) ||
           ((prevBlock1Decimation == 12) && (curBlock1Decimation == 3))) {

          Clk_Subsystem_Info dec6csi;
          unsigned decimation6(6);

          // Get Clock Info for decimation 6.
          // The converterRate and captureType are the same between csi and csiPrev.
          // If the decimation 6 clock info is valid then program the decimation to 6 by calling SetDecimationWithinGroup.
          // If the decimation 6 clock info is not valid then don't program the decimation to 6 and just continue
          // and program the current decimation by calling SetDecimationWithinGroup.
          // If programming the decimation to 6 fails then don't try to program the current decimation and let the
          // error be propagated up to the driver.

          wdspGetClkSubsystemInfoStatus dec6InfoStatus = GetClkSubsystemInfo(csi.captureType, csi.converterRate, decimation6, dec6csi);

          if (dec6InfoStatus == wdspGetClkSubsystemInfoStatus::Success) {
            decStatus = adcRef.SetDecimationWithinGroup(hwc, dec6csi);
          }
        }

        if (decStatus == WDSPADCSupport::Success)
          decStatus = adcRef.SetDecimationWithinGroup(hwc, csi);
      }
    }

    if ( (csi.captureType != csiPrev.captureType) || (csi.sail.Block2_Decimation != csiPrev.sail.Block2_Decimation) ) {
      // Set appropriate Fpga decimation
      using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(Core::SitelessHwResource(*segItr));
        unsigned int val = DIG_DSP_REAL_OR_CMPLX_WE | (csi.captureType <<  DIG_DSP_REAL_OR_CMPLX_OFFSET) |
          DIG_DSP_FPGA_DSP_DECIM_WE | (csi.sail.Block2_Decimation << DIG_DSP_FPGA_DSP_DECIM_OFFSET);
        reg.write(DIG_DSP, val);
      }
    }

    if (changeFreq && (!changeDecGroup))
    {
      // Changing Freq requires a SyncJesd(), which is called in SetDecimation()
      const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
      const WDSPHMCSupport  &hmcRef (WDSPHMCSupport::reference());
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::Instrument &instr(segItr.getInstrument());
        int slot = segItr.getSlotId();
        std::string adcRsrcName, adcRegbusName;
        WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
        reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));

        reg.write(PLL_CTRL, csi.adc.SLR << 4); // Bits [7:4], set lane rate
      }
      noTimeout &= adcRef.ResetAdcJesd(hwc);
      hmcRef.ChangeDivRatios(hwc, csi.hmc.fpgaClkDiv, csi.hmc.sysrefClkDiv);
      noTimeout &= jesdRef.UpdateJesdSettings(hwc, csi);
      syncCheck = jesdRef.SyncJesd(hwc);
      noTimeout &= adcRef.ClearAdcPllLol(hwc);
      syncJesdOccurred = true;
    }
  }

  if ((WDSPDDSSupport::ddsSuccess == digDdsErr) && noTimeout && syncCheck && (WDSPADCSupport::Success == decStatus)) {
  
    // if RFDSP Recorder Tool Recording, add DSP record
    FindAlternateDsp(csi, csiPrev);
 
    if (syncJesdOccurred) {
      return wdspClockSubsystemErr::SuccessAndSyncJesd;
    } else {
      return wdspClockSubsystemErr::Success;
    }
  }
  else if ((WDSPDDSSupport::ddsSuccess != digDdsErr))
    return wdspClockSubsystemErr::ProgramDdsErr;
  else if ((!syncCheck || (WDSPADCSupport::LinkStateBad == decStatus)) && noTimeout)
    return wdspClockSubsystemErr::LinkStateBad;
  else if (syncCheck && (!noTimeout ||(WDSPADCSupport::Timeout == decStatus)))
    return wdspClockSubsystemErr::Timeout;
  return wdspClockSubsystemErr::ErrUnknownState; 
}

// ----------------------------------------------------------------------------
// Load reorder data
// ----------------------------------------------------------------------------
void WDSPSupport::SetReorderData(Core::HWContext &hwc, const wdspReorderDataSelect reorderDataSelect) const
{
  using namespace WDSP_DIG::SEG1::SAIL;
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(segItr.getFirstResourceItem()); // ResourceItem is always Siteless    
    reg.write(DIG_REORDER_DAT_P, 0); // Set hydrant pointer
    for ( int i(0); i < numReorderDatWords; ++i )
      reg.write(DIG_REORDER_DAT, adcReorderTable[reorderDataSelect][i]);
  }
}

// ----------------------------------------------------------------------------
// Get Current Program Context (Flow, Test Group, Test Block)
// ----------------------------------------------------------------------------
std::string WDSPSupport::GetProgramContextString() const
{
    if (UTLRFDSPRecorderSupport::IsRecording())
        return UTLRFDSPRecorderSupport::GetProgramContextString();
    else
        return "";
}
// ----------------------------------------------------------------------------
// Add record to RF DSP Record Tool if recording is on
// ----------------------------------------------------------------------------
void WDSPSupport::addRFDSPRecord(double sampleRate,
                                 double converterRate,
                                 unsigned decADC,
                                 unsigned decFPGA,
                                 const std::string msrDesc,
                                 const std::string testID,
                                 bool resyncNeeded,
                                 const std::string suggestionText,
                                 unsigned groupNumber,
                                 unsigned instrumentSlot)
{
    UTLRFDSPRecorderSupport::addRFDSPRecord(sampleRate, converterRate, decADC, decFPGA, msrDesc, testID, resyncNeeded, suggestionText, groupNumber, instrumentSlot);
}

// ----------------------------------------------------------------------------
// Check if RFDSP Recording Tool has recording enabled
// ----------------------------------------------------------------------------
bool WDSPSupport::IsRecordingRFDSP() const
{
    return UTLRFDSPRecorderSupport::IsRecording();
}

// ----------------------------------------------------------------------------
// Get reorder data
// ----------------------------------------------------------------------------
std::vector<unsigned int> WDSPSupport::GetReorderData(Core::HWContext &hwc) const
{
  using namespace WDSP_DIG::SEG1::SAIL;
  std::vector<unsigned int> data;
  Core::Register &reg(hwc.getRegister());
  reg.setResource(Core::SitelessHwResource(hwc.getResource()));    
  reg.write(DIG_REORDER_DAT_P, 0); // Set hydrant pointer
  for ( int i(0); i < numReorderDatWords; ++i )
    data.push_back(reg.read(DIG_REORDER_DAT));
  return data;
}

// ----------------------------------------------------------------------------
// Set datapath delay
// ----------------------------------------------------------------------------
void WDSPSupport::SetDatapathDelay(Core::HWContext &hwc, const uint16_t dpathDelay) const
{
  using namespace WDSP_DIG::SEG1::SAIL;
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(Core::SitelessHwResource(*segItr));
    reg.write(DIG_DPATH_DEL, DIG_DPATH_DEL_VAL_WE | dpathDelay); 
  }
}

// ----------------------------------------------------------------------------
// Set UTP Period
// ----------------------------------------------------------------------------
bool WDSPSupport::ProgramUtpPeriod(Core::HWContext &hwc, bool enable, Clk_Subsystem_Info& csi, double utpPeriod, std::string &errMsg) const
{
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPSupport::ProgramUtpPeriod", __FILE__, __LINE__, 0);
#endif
  using namespace WDSP_DIG::SEG1::SAIL;
  Core::Register &reg(hwc.getRegister());
  unsigned int controlBits(DIG_CONTROL_UTP_EN_WE);

  // With mod2 firmware the DIG_UTP_PERIOD register exists but does nothing
  // no need to program DIG_UTP_PERIOD with mod2 firmware.
  // index zero tells if any board has mod2 firmware
  static bool anyMod2(WDSPSupport::reference().isMod2(0));    
  
  if (!anyMod2) {
    uint32_t jesdClkCycles(0); 
    if (enable) {
      controlBits = DIG_CONTROL_UTP_EN_WE | DIG_CONTROL_UTP_EN;    
      jesdClkCycles = ((csi.converterRate/csi.hmc.fpgaClkDiv) * utpPeriod) + 0.5;
      if ((jesdClkCycles < 1) || (jesdClkCycles > (2.0e9 - 1))) {
        std::stringstream error;
        error << "**Invalid UTP Period Value" << utpPeriod;
        errMsg = error.str();
        return false;
      }
    }
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(DIG_UTP_PERIOD, jesdClkCycles); 
      reg.write(DIG_CONTROL, controlBits); 
    }
  }
  else {
    if (enable) {
      controlBits = DIG_CONTROL_UTP_EN_WE | DIG_CONTROL_UTP_EN; 
    }   

    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(DIG_CONTROL, controlBits); 
    }
  }
  return true;
}

// ----------------------------------------------------------------------------
// Stop the capture and clear ADC_Overrange if flag is enabled
// Clears the Capture_Arm bit in sim only
// ----------------------------------------------------------------------------
void WDSPSupport::StopCapture(Core::HWContext &hwc, bool clearOverrangeFlag) const
{
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPSupport::StopCapture hwc", __FILE__, __LINE__, 0);
#endif
  using namespace WDSP_DIG::SEG1::SAIL;
  Core::Register &reg(hwc.getRegister());

  unsigned int controlBits(DIG_CONTROL_CAPTURE_STOP);
  if (clearOverrangeFlag)
    controlBits |= DIG_CONTROL_ADC_OVERRANGE_CLR;
  if(isSim) // Clear Capture Arm in sim (Stop will automatically clear it on hw)
    controlBits |= DIG_CONTROL_CAPTURE_ARM_WE;

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    if (clearOverrangeFlag) {
      reg.write(DIG_DSP, DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF); // clear fpga overrange
    }    
    reg.write(DIG_CONTROL, controlBits); 
  }
}

// ----------------------------------------------------------------------------
void WDSPSupport::StopCapture(Core::Register &reg, const Core::Resource &rsrc, bool clearOverrangeFlag) const
{
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPSupport::StopCapture reg", __FILE__, __LINE__, 0);
#endif
  using namespace WDSP_DIG::SEG1::SAIL;
  
  unsigned int controlBits(DIG_CONTROL_CAPTURE_STOP);
  if (clearOverrangeFlag)
    controlBits |= DIG_CONTROL_ADC_OVERRANGE_CLR;
  if(isSim) // Clear Capture Arm in sim (Stop will automatically clear it on hw)
    controlBits |= DIG_CONTROL_CAPTURE_ARM_WE;

  reg.setResource(rsrc);
  if (clearOverrangeFlag) {
    reg.write(DIG_DSP, DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF); // clear fpga overrange
  }    
  reg.write(DIG_CONTROL, controlBits); 
}

// ----------------------------------------------------------------------------
// Print out all attributes of the passed in Clock Subsystem Info structure
// For Debug purposes only
// ----------------------------------------------------------------------------
void WDSPSupport::DumpCsi(Clk_Subsystem_Info& csi) const
{
  // #if DEBUG_INFO
#if 1
  std::string qpll("QPLL0");
  if (csi.sail.PLL_Select == QPLL1)
    qpll = "QPLL1";
  std::cout << "capType sampleRate  converterRate  udf   fcd scd sf  sk  slmsk spll sm  sn sd sb2d  rordr  af al am as aslr ab1d acm  acdr  d0s1 d0s2  d1s1  d1s2" << std::endl;
  std::cout << csi.captureType << ",  " << csi.sampleRate << ",  " << csi.converterRate <<  ",  " << csi.decimationFactor  <<  ",   " 
            << csi.hmc.fpgaClkDiv  <<  ",   " << csi.hmc.sysrefClkDiv  <<  ",  " << csi.sail.F  <<  ",  " << csi.sail.K
            <<  ",  0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << csi.sail.L  << std::dec << std::nouppercase 
            <<  ",  " << qpll <<  ",  " << csi.sail.M  <<  ",  " << csi.sail.N
            <<  ",  " << csi.sail.D  <<  ",  " << csi.sail.Block2_Decimation  <<  ",  " << csi.sail.reorderDataSelect
            <<  ",    " << csi.adc.F  <<  ",  " << csi.adc.L  <<  ",  " << csi.adc.M  <<  ",  " << csi.adc.S << ",  " <<  csi.adc.SLR 
            <<  ",  " << csi.adc.Block1_Decimation  <<  ",   " << csi.adc.Chip_Mode  <<  ",    " << csi.adc.Chip_Decimation_Ratio
            <<  ",    " << csi.adc.DDC0_Decimation_Rate_Sel1  <<  ",    " << csi.adc.DDC0_Decimation_Rate_Sel2
            <<  ",    " << csi.adc.DDC1_Decimation_Rate_Sel1  <<  ",   " << csi.adc.DDC1_Decimation_Rate_Sel2 << std::endl;
#else
  std::cout << "sampleRate = " << csi.sampleRate << std::endl;
  std::cout << "converterRate = " << csi.converterRate << std::endl;
  std::cout << "decimationFactor = " << csi.decimationFactor << std::endl;
  std::cout << "captureType = " << csi.captureType << std::endl;

  std::cout << "hmc.fpgaClkDiv = " << csi.hmc.fpgaClkDiv << std::endl;
  std::cout << "hmc.sysrefClkDiv = " << csi.hmc.sysrefClkDiv << std::endl;

  std::cout << "sail.F = " << csi.sail.F << std::endl;
  std::cout << "sail.K = " << csi.sail.K << std::endl;
  std::cout << "sail.L = " << csi.sail.L << std::endl;
  std::string qpllSelected;
  if (csi.sail.PLL_Select == QPLL0)
    qpllSelected = "QPLL0";
  else
    qpllSelected = "QPLL1";
  std::cout << "sail.PLL_Select = " << csi.sail.PLL_Select << " (" << qpllSelected << ")" << std::endl;
  std::cout << "sail.M = " << csi.sail.M << std::endl;
  std::cout << "sail.N = " << csi.sail.N << std::endl;
  std::cout << "sail.D = " << csi.sail.D << std::endl;
  std::cout << "sail.Block2_Decimation = " << csi.sail.Block2_Decimation << std::endl;
  std::cout << "sail.reorderDataSelect = " << csi.sail.reorderDataSelect << std::endl;
  std::cout << "csi.sail.Datapath_Delay = " << csi.sail.Datapath_Delay << std::endl;

  std::cout << "adc.F = " << csi.adc.F << std::endl;
  std::cout << "adc.L = " << csi.adc.L << std::endl;
  std::cout << "adc.M = " << csi.adc.M << std::endl;
  std::cout << "adc.S = " << csi.adc.S << std::endl;
  std::cout << "adc.SLR = " << csi.adc.SLR << std::endl;
  std::cout << "adc.SLR_Freq_Hz = " << csi.adc.SLR_Freq_Hz << std::endl;
  std::cout << "adc.Block1_Decimation = " << csi.adc.Block1_Decimation << std::endl;
  std::cout << "adc.Chip_Mode = " << csi.adc.Chip_Mode << std::endl;
  std::cout << "adc.Chip_Decimation_Ratio = " << csi.adc.Chip_Decimation_Ratio << std::endl;
  std::cout << "adc.DDC0_Decimation_Rate_Sel1 = " << csi.adc.DDC0_Decimation_Rate_Sel1 << std::endl;
  std::cout << "adc.DDC0_Decimation_Rate_Sel2 = " << csi.adc.DDC0_Decimation_Rate_Sel2 << std::endl;
  std::cout << "adc.DDC1_Decimation_Rate_Sel1 = " << csi.adc.DDC1_Decimation_Rate_Sel1 << std::endl;
  std::cout << "adc.DDC1_Decimation_Rate_Sel2 = " << csi.adc.DDC1_Decimation_Rate_Sel2 << std::endl;
#endif
}

// ----------------------------------------------------------------------------
// Connect
// ----------------------------------------------------------------------------
bool WDSPSupport::Connect(Core::HWContext &hwc, WDSPSupport::wdspConnect connectMode)
{
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPSupport::Connect", __FILE__, __LINE__, 0);
#endif
  if (connectMode >= WDSPSupport::TEST_SQR_100MHZ && connectMode <= WDSPSupport::TEST_SINE_100MHZ) {
    using namespace WDSP_DIG::SEG1::SAIL;
    using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.    
           
    Core::Register &reg(hwc.getRegister());
    bool waitForDelay(false);
    unsigned int delay(SAIL_SWITCH_DEL_VAL_RESET); // value config driver writes SAIL_SWITCH_DEL register to.
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
         const Core::ResourceItem &segRscItem = segItr->getFirstResourceItem();
        reg.setResource(segRscItem);

        // The delay value can be changed by writing the SAIL_SWITCH_DEL register.
        // The config driver sets the value one time and the wdsp driver doesn't change it.
        // But for engineering the python dumpers can change the value.
        // If you want to read the delay value from the register then just define the 
        // environment variable "ENABLE_WDSP_READ_SWITCH_DELAY".
        if (enableDelayFromRegister) {
          delay = reg.read(SAIL_SWITCH_DEL) & SAIL_SWITCH_DEL_VAL;
        }
        const LTXC::Cosmos::BitMask &segMask((*segItr).constructMask());
        int slot = segItr.getSlotId();
        for (Core::RsrcItemIter itemItr(*segItr); !itemItr.atEnd(); ++itemItr) {
          Core::ResourceItem const &rsrcItem(itemItr->getFirstResourceItem());
          // check if error bit is set, then clear first
          reg.setResource(rsrcItem);      
          bool doPostDelay = false; 
          if (reg.read(SAIL_SWITCH_CTL) & SAIL_SWITCH_CTL_ERROR)
            reg.write(SAIL_SWITCH_CTL, SAIL_SWITCH_CTL_ERROR);
          else {  
            // if connectMode is testsine100mhz then error if connect channel is 1 or 3
            if (connectMode == WDSPSupport::TEST_SINE_100MHZ) {
              if (WDSPConfigSupport::getDspRelChannelId(itemItr->getFirstResourceItem()) & 1)
              {
                std::cout<<"**WDSPSupport::Connect() error: testsine100Mhz is not valid for resource '" << rsrcItem.getName() << "'" << std::endl;
                return false;
              }                 
            }
            // construct its pin pair resource
            unsigned int pairPinRsc = rsrcItem.getRsrcNum() ^ 1;               
            const LTXC::Core::Resource& rsc(segRscMap[std::make_pair(slot, pairPinRsc)]);
            if (!rsc.empty()) {
              // if connect SMA, error if both resource in a pin pair is trying to connect in the same call
              if (connectMode == WDSPSupport::SMA) {
                if (segMask.isInclusive(rsrcItem.getMask()) && segMask.isInclusive(rsc.getFirstResourceItem().getMask()))
                {
                  std::cout<<"**WDSPSupport::Connect() error: SMA connection is only valid for either '" << rsrcItem.getName() << "' or '" << rsc.getName() << "' at a time" << std::endl;
                  return false;              
                }                
              }  
              // check if its pair resource is connected then disconnect it first            
              if (smaRscMap[slot][pairPinRsc]) { 
                //std::cout << "Disconnecting from sma for rsc = " << rsc << std::endl;         
                reg.setResource(rsc); 
                reg.write(SAIL_SWITCH_CTL, SAIL_SWITCH_CTL_CONNECT_WE);
                smaRscMap[slot] -= pairPinRsc;
                doPostDelay = true;
              } else if (testSqrRscMap[slot][pairPinRsc] || testSineRscMap[slot][pairPinRsc]) {
                //std::cout << "Disconnecting from non sma for rsc = " << rsc << std::endl;         
                reg.setResource(rsc);
                reg.write(SAIL_DCV_CTL, SAIL_DCV_CTL_DCV_ADC_INPUT_WE);
                if (testSqrRscMap[slot][pairPinRsc])
                  testSqrRscMap[slot] -= pairPinRsc;
                else if (testSineRscMap[slot][pairPinRsc])
                  testSineRscMap[slot] -= pairPinRsc;
                doPostDelay = true;
              } 
            }
          }
          if (doPostDelay) {
            // Posting accumulated delay
            hwc.usDelay() |= reg.getTag(delay).get();   
            doPostDelay = false;
            waitForDelay = true;
          }            
          segRscMap[std::make_pair(slot, rsrcItem.getRsrcNum())] = *itemItr;
        }
    }

    if (waitForDelay)
      hwc.usDelay().wait();
    
    // Now do the connection
    // std::cout << "Connecting segMask = " <<  segMask << std::endl;
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        const LTXC::Cosmos::BitMask &segMask((*segItr).constructMask());

        int slot = segItr.getSlotId();
        if (connectMode == WDSPSupport::TEST_SQR_100MHZ)
          testSqrRscMap[slot] += segMask;        
        else if (connectMode == WDSPSupport::SMA)
          smaRscMap[slot] += segMask;        
        else
          testSineRscMap[slot] += segMask;        
        
        reg.setResource(*segItr);    
        if (connectMode == WDSPSupport::SMA)      // sma connect
          reg.write(SAIL_SWITCH_CTL, SAIL_SWITCH_CTL_CONNECT_WE | SAIL_SWITCH_CTL_CONNECT);
        else { 
          if (connectMode == WDSPSupport::TEST_SQR_100MHZ) // testsqr100mhz
            reg.write(SAIL_DCV_CTL, SAIL_DCV_CTL_TEST_MODE_WE | SAIL_DCV_CTL_DCV_ADC_INPUT_WE | SAIL_DCV_CTL_DCV_ADC_INPUT);
          else                       // testsine100mhz
            reg.write(SAIL_DCV_CTL, SAIL_DCV_CTL_TEST_MODE_WE | SAIL_DCV_CTL_TEST_MODE | SAIL_DCV_CTL_DCV_ADC_INPUT_WE | SAIL_DCV_CTL_DCV_ADC_INPUT);           
          Core::Instrument &instr((*segItr).getInstrument());                   
          reg.setRegisterBus(instr.getRegisterBusByName("Kayak"));
          if (instr.getName().compare("WDSP_DIG") == 0) // old board name
          {
            reg.write(KAYAK_CONTROL_Kayak, KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | (0x0 << KAYAK_CONTROL_Kayak_SQR_SIN_CTL_OFFSET));               
            reg.write(KAYAK_CONTROL_Kayak, KAYAK_CONTROL_Kayak_TEST_CLK100_EN_WE | KAYAK_CONTROL_Kayak_TEST_CLK100_EN);            
          } 
          else { // new WDSP board name
            if (connectMode == WDSPSupport::TEST_SQR_100MHZ) { // testsqr100mhz          
              reg.write(KAYAK_CONTROL_Kayak, KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | (0x2 << KAYAK_CONTROL_Kayak_SQR_SIN_CTL_OFFSET));                        
            } else {                       // testsine100mhz
              reg.write(KAYAK_CONTROL_Kayak, KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | (0x1 << KAYAK_CONTROL_Kayak_SQR_SIN_CTL_OFFSET));            
            }
          }
        }
    }
    // Posting accumulated delay
    hwc.usDelay() |= reg.getTag(delay).get();   
    return true;
  }
  std::cout<<"**WDSPSupport::Connect() error: invalid connection mode: " << connectMode << std::endl;    
  return false;
}

// ----------------------------------------------------------------------------
// Disconnect
// ----------------------------------------------------------------------------
bool WDSPSupport::Disconnect(Core::HWContext &hwc, WDSPSupport::wdspConnect disconnectMode) 
{
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPSupport::Disconnect", __FILE__, __LINE__, 0);
#endif
  if (disconnectMode >= WDSPSupport::TEST_SQR_100MHZ && disconnectMode <= WDSPSupport::TEST_SINE_100MHZ) {
    using namespace WDSP_DIG::SEG1::SAIL;
    using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.    
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        // if disconnectMode is testsine100mhz then error if disconnect channel is 1 or 3
        if (disconnectMode == WDSPSupport::TEST_SINE_100MHZ) {
          for (Core::RsrcItemIter itemItr(*segItr); !itemItr.atEnd(); ++itemItr) {
            Core::ResourceItem const &rsrcItem(itemItr->getFirstResourceItem());
            if (WDSPConfigSupport::getDspRelChannelId(itemItr->getFirstResourceItem()) & 1)
            {
              std::cout<<"**WDSPSupport::Disconnect() error: testsine100Mhz is not valid for resource '" << rsrcItem.getName() << "'" << std::endl;
              return false;
            }                 
          }
        } 
        int slot = segItr.getSlotId();
        // Now do the disconnection
        // std::cout << "Disconnecting segItr = " << *segItr << std::endl;              
        if (disconnectMode == WDSPSupport::TEST_SQR_100MHZ || disconnectMode == WDSPSupport::TEST_SINE_100MHZ) {  // disconnect from estsqr100mhz or testsine100mhz          reg.write(SAIL_SWITCH_CTL, SAIL_SWITCH_CTL_CONNECT_WE);
          if (disconnectMode == WDSPSupport::TEST_SQR_100MHZ)  // disconnect from testsqr100mhz
            testSqrRscMap[slot] -= segItr.getCurrIterMask();
          else                      // disconnect from testsine100mhz
            testSineRscMap[slot] -= segItr.getCurrIterMask();  
          Core::Instrument &instr(segItr.getInstrument());
          reg.setRegisterBus(instr.getRegisterBusByName("Kayak"));
          if (instr.getName().compare("WDSP_DIG") == 0) // old board name
          {    
            if (testSqrRscMap[slot].empty() && testSineRscMap[slot].empty()) {
              //std::cout << "Clear KAYAK_CONTROL_Kayak_TEST_CLK100_EN bit" << std::endl;
              reg.write(KAYAK_CONTROL_Kayak, KAYAK_CONTROL_Kayak_TEST_CLK100_EN_WE | 0);            
              //std::cout << "read " << std::hex << reg.read(KAYAK_CONTROL_Kayak) << std::dec << std::endl;
            }
          } else { // new WDSP board
            unsigned int mask = 0x200;
            if (disconnectMode == WDSPSupport::TEST_SQR_100MHZ)
              mask = 0x400;
            unsigned int oldVal = reg.read(KAYAK_CONTROL_Kayak) & KAYAK_CONTROL_Kayak_SQR_SIN_CTL; 
            unsigned int clearedVal = oldVal & ~(mask); // Clear bit disconnect
            unsigned int newVal = (0 & KAYAK_CONTROL_Kayak_SQR_SIN_CTL) | clearedVal; // Set bits disconnect
            reg.write(KAYAK_CONTROL_Kayak, KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | newVal);
          }
          reg.setResource(*segItr); 
          reg.write(SAIL_DCV_CTL, SAIL_DCV_CTL_TEST_MODE_WE | SAIL_DCV_CTL_DCV_ADC_INPUT_WE);            
        } else {
          reg.setResource(*segItr); 
          smaRscMap[slot] -= segItr.getCurrIterMask();       
          reg.write(SAIL_SWITCH_CTL, SAIL_SWITCH_CTL_CONNECT_WE | 0);
        }
        // Posting accumulated delay
        unsigned int delay = reg.read(SAIL_SWITCH_DEL) & SAIL_SWITCH_DEL_VAL;    
        hwc.usDelay() |= reg.getTag(delay).get();  
    }
    return true;
  }
  std::cout<<"**WDSPSupport::Disconnect() error: invalid disconnection mode: " << disconnectMode << std::endl;  
  return false;
}

// ----------------------------------------------------------------------------
// SysrefAlign
// This uses the setup/hold detector in the ADC to detect the margins on the sysref from the HMC.
// By incrementing from 0 the fine delay on the sysref clock in the HMC, we can optimize the
// edges as they arrive at the ADC
// ----------------------------------------------------------------------------
void WDSPSupport::SysrefAlign(Core::HWContext &hwc) const
{
  if (hwc.isSimMode())
    return;
  Core::Register &reg(hwc.getRegister());
  const Core::Resource &rsrc(hwc.getResource());
  const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
  Clk_Subsystem_Info csi;  
  int slot(-1);
  unsigned int hmcIdx(-1);

  if (!rsrc.getFirstResourceItem().getInstrument().getModule("Kayak").isAlive(hwc, 0)) return; // Kayak FPGA not loaded yet so let's skip programming jesd
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::HWContext::ResourcePusher pusher(hwc, *segItr);
    
    // Do alignment at max frequency. Max converter rate (2.7GHz) is only
    // supported for Decimations 3 and above 
    GetClkSubsystemInfo(wdsp_real, WDSPDDSSupport::digDdsMax, 3, csi);  
    WDSPSupport::wdspClockSubsystemErr digDdsStat = ProgramClockSubsystem(hwc, csi);
    Core::Instrument &myInstr(segItr.getInstrument());

    if (( WDSPSupport::Success == digDdsStat) || ( WDSPSupport::SuccessAndSyncJesd == digDdsStat)) {
      int relId(segItr.getFirstResourceItem().getInstrRelativeId());
      slot = segItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());
      std::pair<unsigned int, unsigned int> sysrefFactors = hmcRef.getSysrefDly(slot);
      hmcIdx = WDSPConfigSupport::getAdcRsrcStrFromRelId(relId, slot, adcRsrcName, adcRegbusName) <= 2 ? 0 : 1;
      unsigned int HMC_FINE_DELAY_ADDR((hmcIdx == 0) ? 0x139 : 0x14D);
      Core::RegisterBus &adcBus(myInstr.getRegisterBusByName(adcRegbusName));
      unsigned int bestScore = 50;
      unsigned int bestDelay = 0;
      for (int i(0);i < 25;i++) {
        reg.setRegisterBus(myInstr.getRegisterBusByName("DigClkBus"));
        hmcRef.setSysrefDly(slot, sysrefFactors); // Set the cache        
        if (hmcIdx == 0) {
          sysrefFactors.first = i;
          reg.write(HMC_FINE_DELAY_ADDR, sysrefFactors.first);  // CH_11_FINE_DELAY
        }
        else {
          sysrefFactors.second = i;
          reg.write(HMC_FINE_DELAY_ADDR, sysrefFactors.second); // CH_13_FINE_DELAY          
        }
        Core::HWContext::ResourcePusher pusher1(hwc, *segItr);
        jesdRef.SyncJesd(hwc);
        reg.setRegisterBus(adcBus);
        unsigned int sysrefStat(reg.read(SYSREF_SETUP_HOLD_ADR) & 0xFF); // read ADC setup/hold value
        unsigned int aScore(abs(sysrefCalMap[sysrefStat])); // Only interested in absolute value
        if (aScore < bestScore) { // Looking for lowest score
          bestScore = aScore; // Keep track of best score
          bestDelay = i;
        }
        else if (bestScore <= 4 && aScore > bestScore) { // If the score starts increasing, then we are done
          reg.setRegisterBus(myInstr.getRegisterBusByName("DigClkBus"));        
          reg.write(HMC_FINE_DELAY_ADDR, bestDelay);
          break;
        }
      }
      if (hmcIdx == 0)
        sysrefFactors.first = bestDelay;
      else
        sysrefFactors.second = bestDelay;
      hmcRef.setSysrefDly(slot, sysrefFactors); // Set the cache
      if (bestScore > 12)
        std::cout << "WDSPSupport::SysrefAlign, could not get score below 12. Delay = " <<  bestDelay << ", best score = " << bestScore << std::endl;
    }
    else {
      std::cout << "WDSPSupport::SysrefAlign, Error Programming DDS\n";
    }
  }
  
  // After Sysref Alignment, we need to restore default settings for the entire board
  // Only needs to be done after Segment 2
  if (hmcIdx == 1) 
  {
    Core::Resource allResources("Slot"+std::to_string(slot)+".DIG_1_A");
    allResources |= Core::Resource("Slot"+std::to_string(slot)+".DIG_2_A");
    allResources |= Core::Resource("Slot"+std::to_string(slot)+".DIG_3_A");
    allResources |= Core::Resource("Slot"+std::to_string(slot)+".DIG_4_A");
    Core::HWContext::ResourcePusher pusher2(hwc, allResources);
    GetClkSubsystemInfo(wdsp_real, WDSPDDSSupport::digDdsDef, 1, csi);  
    ProgramClockSubsystem(hwc, csi);
  }
}

// ----------------------------------------------------------------------------
// Called by the WDSP Driver by setting the environment variable ENABLE_WDSP_READ_SWITCH_DELAY to true.
// ----------------------------------------------------------------------------
void WDSPSupport::EnableSwitchDelay(bool value) 
{
  enableDelayFromRegister = value;
}


// ----------------------------------------------------------------------------
// Returns True if Tester Type is DMDx.
// ----------------------------------------------------------------------------
bool WDSPSupport::IsDmdx() const
{
  return isDMDx;
}

// ----------------------------------------------------------------------------
// Called by the config driver during initialization to build the mask of instruments that are modulo 2 capable
// ----------------------------------------------------------------------------
void WDSPSupport::BuildMod2Mask(Core::HWContext &hwc, int slotNum)
{
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::Register &reg(hwc.getRegister());
  bool mod2(false);
  for (Core::SlotRsrcIter rItr(wdspRsrc); !rItr.atEnd(); ++rItr)
  { // Loop through to make sure only WDSP instrument slot is passed
    if (slotNum != rItr -> getSlotId())
      continue;
    if (!isSim)
    { // If not in SIM, then read the status register on the SailBoat
      Core::SegmentRsrcIter sItr(*rItr);
      using namespace WDSP_DIG::SEG1::SAIL;  
      reg.setRegisterBus(sItr->getRegisterBus());
      mod2 = (reg.read(SAIL_STATUS) & SAIL_STATUS_MOD2_CAPTURE_EN) != 0;
    }
    else // Parse the SIM instrument ID to determine
    {
      const Core::InstrumentId &instrId(rItr->getInstrInfo().getId());
      std::string revId(instrId.revisionId());
      std::transform(revId.begin(), revId.end(), revId.begin(),
                     [](unsigned char c){ return std::tolower(c); }); // Ignore case
      if (instrId.partNum().substr(4,4) == "1801") // Original WDSP
      {
        if (instrId.variationId() > "01"
            || (instrId.variationId() == "01" && revId > "dd") // higher rev boards
            || revId < "a") // Numeric or invalid ('?'), force to mod2
          mod2 = true;
      }
      else // New 1817 WDSP (smaller FPGA)
      {
        if (instrId.variationId() > "00" || revId > "ia" // Higher rev boards
            || revId < "a") // Numeric or invalid ('?'), force to mod2
        mod2 = true;
      }
    }
    mod2Mask -= slotNum;    // Pre-clear bit     ;
    if (mod2)
      mod2Mask += slotNum;  // Put it in the map for future use
    if (mod2Mask.any()) // Slot 0 is set if any boards are mod2.
      mod2Mask += 0;
    else
      mod2Mask -= 0;
    break; // Processed our slot, done for now.
  }
}

void WDSPSupport::SetXsegDelayPathReg(bool xSegStatus)
{
    isXsegEnabled = xSegStatus;
}
