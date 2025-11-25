/*************************************************************************\
* (c) Copyright 2015-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the dps1 vi driver.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.
// HUT requires a tester with at least 1 DPS1x board. HUT does not require a physical loadboard.

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"
//#include "testerbus/hwaccess/DataSequencer.h"
#include "vi/dps1/dps1.h"
//#include <vector>
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
//#define DPS1_DEBUG_TIME

#if defined(DPS1_DEBUG_TIME)
#include "cosmlib/numeric/EngValue.h"
using namespace LTXC;
#endif

namespace {
#define DPS1_USE_XDB_POWER_FACTORS
#define TEST_WITHOUT_LOADBOARD
#define ENABLE_SEQ_TESTING  // Enable this testing after status poller support in seq recordings is fixed
//#define ENABLE_PIN_CONSTRAINT_EUT_TESTING  // Enable this testing after PinML.GetConstraints() is fixed for EUT's (SPR 163549)

#if 0
#define Test_MSITE_MI                                 1
#else
#define Test_SYS                                      1
#define Test_Defaults                                 1
#define Test_NoOp                                     1
#define Test_Constraints                              1
#define Test_NegativeTestsUnsupported                 1
#define Test_NegativeTestsInvalidUnganged             1
#define Test_NegativeTestsInvalid                     1
#define Test_Initialize                               1
#define Test_VmMode                                   1
#define Test_Connect                                  1
#define Test_Trigger                                  1
#define Test_Clamps                                   1
#define Test_Force                                    1
#define Test_Measure                                  1
#define Test_Compensation                             1
#define Test_Miscellaneous                            1
#define Test_Config                                   1
#define Test_GrossFVMV_Samples                        1
#define Test_GrossFVMI                                1
#define Test_GrossMV                                  1
#define Test_FVMV_DCtest                              1
#define Test_FVMI_DCtest                              1
#define Test_GDT_Support_Properties                   1
#define Test_Post_Sequence_Sync                       1
#define Test_EOT_State                                1
#define Test_OnlineNegTest_MeasureAndTriggerSetup     1
#define Test_NegativeTestsDPS16CompatiblityAndGang    1
#define Test_GangVFVMCpuTrigger                       1
#define Test_GangVFIMCpuTrigger                       1
#define Test_ForceIclamp                              0
#define Test_Sequencer                                1
#endif
  UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  UTL_PROPERTY_MANAGER *propMgr(dvrMgr->GetDriver(LTXC::DPS1_VI::DRIVER_NAME)->GetPropertyManager());
  int const MAX_RESOURCES_PER_BOARD_DPS1(16);
  unsigned const GANGED_CHANNELS_MAX(8);
  double gangMultiplier(1.0);
  bool avoidSEQ(true);
  bool enableOnlineConnectTests = !!::getenv("DPS1_ENABLE_ONLINE_CONNECT_TEST");
#if 1  // TODO - Change 1 to 0 after SPR 166459 is fixed to enable running of the HUT negative testing by default
  bool enableOnlineNegativeTests = !!::getenv("DPS1_ENABLE_ONLINE_NEG_TEST");
#else
  bool enableOnlineNegativeTests = !::getenv("DPS1_DISABLE_ONLINE_NEG_TEST");
#endif

  // Various accuracies in percent:
  const double ACC1 = 0.05;
  const double ACC2 = 0.1;
  const double ACC3 = 0.2;
  const double ACC4 = 0.7;

  double const PI = 4.0 * atan(1.0);
  double const DPS1_DOUBLE_LSB(1e-12); // tolerance for double value (16 digits)
  double const DPS1_CLAMPI_SINK_MIN(-0.6); // -100mA (+ -500mA if FV < FSense)
  double const DPS16_CLAMPI_SINK_MIN(-0.1);
  double const DPS1_CLAMPI_SINK_MAX(0.0);
  double const DPS1_CLAMPI_SINK_DEF(DPS1_CLAMPI_SINK_MIN);
  double const DPS16_CLAMPI_SINK_DEF(DPS16_CLAMPI_SINK_MIN);
  double const DPS1_CLAMPI_SRC_MIN(0.0); // sw min
  double const DPS1_CLAMPI_SRC_DEF(10.0e-3);  // 10mA
  double const DPS1_CLAMPI_SRC_MAX_USER(8.0);
  double const DPS16_CLAMPI_SRC_MAX_USER(2.0);
  double const DPS1_CONFIGI_MAX(DPS1_CLAMPI_SRC_MAX_USER * GANGED_CHANNELS_MAX);
  double const DPS16_CONFIGI_MAX(DPS16_CLAMPI_SRC_MAX_USER * GANGED_CHANNELS_MAX);
  double const DPS1_CLAMPV_DEF(0.0); // No VClamps but support needed by pintype (as noop)
  double const DPS1_FORCEV_MIN(0.0);
  double const DPS1_FORCEV_MAX_LI(6.0); // low current mode
  double const DPS1_FORCEV_MAX_HI(1.5); // high current mode
  double const DPS1_FORCEV_MAX(DPS1_FORCEV_MAX_LI); // validate against LI only
  double const DPS1_FORCEV_DEF(DPS1_FORCEV_MIN);
  double const DPS1_MEASURE_VRANGE_MIN(0.0);
  double const DPS1_MEASURE_VRANGE_4V(4.0);
  double const DPS1_MEASURE_VRANGE_MAX(8.0);
  double const DPS1_MEASURE_VRANGE_DEF(DPS1_MEASURE_VRANGE_MAX);
  double const DPS1_MEASURE_IRANGE_MIN(0.0);
  double const DPS1_MEASURE_IRANGE_MAX(8.0);
  double const DPS16_MEASURE_IRANGE_MAX(2.0);
  double const DPS1_MEASURE_IRANGE_DEF(DPS16_MEASURE_IRANGE_MAX);
  unsigned int const DPS1_MEASURE_AVGCOUNT_MIN(1);
  unsigned int const DPS1_MEASURE_AVGCOUNT_MAX(256);
  unsigned int const DPS1_MEASURE_SAMPLES_MIN(1);
  unsigned int const DPS1_MEASURE_SAMPLES_MAX(4096);
  double const DPS1_WAIT_ADC_READY_TIME(4.0e-6); // Amount of time firmware requires to rearm after the start of the last reading
  double const DPS1_MEASURE_SAMPLE_PERIOD_MIN(4.0e-6); // OK hardcode because it's multiple of LSB
  double const DPS16_MEASURE_SAMPLE_PERIOD_MIN(10.0e-6); // OK hardcode because it's multiple of LSB
  double const DPS1_MEASURE_SAMPLE_PERIOD_MAX(2.047e-3); // OK hardcode because it's multiple of LSB
  double const DPS16_MEASURE_SAMPLE_PERIOD_MAX(0.1e-3); // OK hardcode because it's multiple of LSB
  double const DPS1_MEASURE_SAMPLE_PERIOD_DEF(DPS1_MEASURE_SAMPLE_PERIOD_MIN);
  double const DPS16_MEASURE_SAMPLE_PERIOD_DEF(DPS16_MEASURE_SAMPLE_PERIOD_MIN);
  double const DPS1_MEASURE_TRIGGER_DELAY_MIN(0.0);
  double const DPS1_MEASURE_TRIGGER_DELAY_MAX(0.0);
  //
  double const DPS1_FILTER_CAP(390.0e-12);
  double const DPS1_ADC_NYQUIST_FREQ(250.0e3);  // any requested filter freq above this is effectively a bypass condition
  double const DPS1_BYPASS_FILTER_Fco(1.0/(2.0 * PI * 1.03e3 * DPS1_FILTER_CAP));  // R=1.03K =(1.3K // 6.19K // 24.9K)
  double const DPS1_FAST_FILTER_Fco(1.0/(2.0 * PI * 1.24e3 * DPS1_FILTER_CAP));    // R=1.24K =(1.3K // 24.9K)
  double const DPS1_MED_FILTER_Fco(1.0/(2.0 * PI * 4.97e3 * DPS1_FILTER_CAP));     // R=4.97K =(6.19K // 24.9K)
  double const DPS1_SLOW_FILTER_Fco(1.0/(2.0 * PI * 24.9e3 * DPS1_FILTER_CAP));    // R=(24.9K)
  double const DPS1_MEASURE_FILTER_FREQ_TOLERANCE(1.0e-10);
  double const DPS1_MEASURE_FILTER_FREQ_MIN(0.0);  // The minimum valid filter frequency value that the user can request
  double const DPS1_MEASURE_FILTER_FREQ_MAX(DBL_MAX);  // The maximum valid filter frequency value that the user can request
  double const DPS1_MEASURE_MAX_BANDWIDTH(DPS1_ADC_NYQUIST_FREQ);
  double const DPS1_MEASURE_FILTER_FREQ_DEF(DPS1_BYPASS_FILTER_Fco);  // The default filter frequency value (ref. VI.Initialize)

  double const HH_VCLOAD_MIN(0.0);
  double const DPS1_VCLOAD_MAX(100.0e-6);
  double const DPS16_VCLOAD_MAX(10.0e-6);
  double const HH_VCLOAD_DEF(HH_VCLOAD_MIN);

  double const DPS1_TIMEOUT_MIN = 0.0;
  double const DPS1_TIMEOUT_MAX = 120.0; // no max, comply with all other idrivers
  double const DPS1_TIMEOUT_DEF = 1.0; // default 1s in UTL

  double const DPS1_KELVIN_ALARM_THRESHOLD_MIN(0.0);
  double const DPS1_KELVIN_ALARM_THRESHOLD_MAX(0.288);
  double const DPS1_KELVIN_ALARM_THRESHOLD_DEF(DPS1_KELVIN_ALARM_THRESHOLD_MAX);

#ifdef DPS1_USE_XDB_POWER_FACTORS
  double const DPS1_DAC_V_REF_6V_LSB  (LTXC::PHX_DPS1::SEG1::HHOG::DAC_V_REF_VAL_LSB);
  double const DPS1_DAC_I_REF_LSB     (LTXC::PHX_DPS1::SEG1::HHOG::DAC_I_REF_VAL_LSB);  // This is also applicable to DAC_I_ADJ
  double const DPS1_VOH_VAL_LSB       (LTXC::PHX_DPS1::SEG1::HHOG::VOH_VAL_LSB);
  double const DPS1_PRES_8A_VAL_LSB   (LTXC::PHX_DPS1::SEG1::HHOG::PRES_8A_VAL_LSB);
  double const DPS1_PRES_2A_VAL_LSB   (LTXC::PHX_DPS1::SEG1::HHOG::PRES_2A_VAL_LSB);
  double const DPS1_PRES_LT2A_VAL_LSB (LTXC::PHX_DPS1::SEG1::HHOG::PRES_LT2A_VAL_LSB);
  int const DPS1_DAC_I_ADJ_VAL_RESET  (LTXC::PHX_DPS1::SEG1::HHOG::DAC_I_ADJ_VAL_RESET);
  int const DPS1_VOH_VAL_RESET        (LTXC::PHX_DPS1::SEG1::HHOG::VOH_VAL_RESET);
  int const DPS1_PRES_8A_VAL_RESET    (LTXC::PHX_DPS1::SEG1::HHOG::PRES_8A_VAL_RESET);
  int const DPS1_PRES_2A_VAL_RESET    (LTXC::PHX_DPS1::SEG1::HHOG::PRES_2A_VAL_RESET);
  int const DPS1_PRES_LT2A_VAL_RESET  (LTXC::PHX_DPS1::SEG1::HHOG::PRES_LT2A_VAL_RESET);
  int const DPS1_PWR_LIMIT_VAL_RESET  (LTXC::PHX_DPS1::SEG1::HHOG::PWR_LIMIT_PWR_LIMIT_RESET);
#else
  double const DPS1_DAC_V_REF_6V_LSB  (93.0e-6);
  double const DPS1_DAC_I_REF_LSB     (122.0722e-6);  // This is also applicable to DAC_I_ADJ
  double const DPS1_VOH_VAL_LSB       (DPS1_DAC_V_REF_6V_LSB);
  double const DPS1_PRES_8A_VAL_LSB   (DPS1_DAC_V_REF_6V_LSB);
  double const DPS1_PRES_2A_VAL_LSB   (DPS1_DAC_V_REF_6V_LSB);
  double const DPS1_PRES_LT2A_VAL_LSB (DPS1_DAC_V_REF_6V_LSB);
  int const DPS1_DAC_I_ADJ_VAL_RESET  (0x05C3);
  int const DPS1_VOH_VAL_RESET        (0x1F81);
  int const DPS1_PRES_8A_VAL_RESET    (0x0143);
  int const DPS1_PRES_2A_VAL_RESET    (0x0576);
  int const DPS1_PRES_LT2A_VAL_RESET  (0x2FE2);
  int const DPS1_PWR_LIMIT_VAL_RESET  (0x39828DFC);
#endif
  double const DPS1_DAC_V_REF_1P5V_LSB(DPS1_DAC_V_REF_6V_LSB / 4.0);
  double const DPS1_IQ(DPS1_DAC_I_REF_LSB * DPS1_DAC_I_ADJ_VAL_RESET);
  double const DPS1_VOH(DPS1_VOH_VAL_LSB * DPS1_VOH_VAL_RESET);
  double const DPS1_PRES_8A(DPS1_PRES_8A_VAL_LSB * DPS1_PRES_8A_VAL_RESET);
  double const DPS1_PRES_2A(DPS1_PRES_2A_VAL_LSB * DPS1_PRES_2A_VAL_RESET);
  double const DPS1_PRES_LT2A(DPS1_PRES_LT2A_VAL_LSB * DPS1_PRES_LT2A_VAL_RESET);
  double const DPS1_POWER_LSB(DPS1_DAC_I_REF_LSB * DPS1_DAC_V_REF_6V_LSB * 16);  // Number of Watts per LSB
  double const DPS1_POWER_LIMIT(DPS1_POWER_LSB * DPS1_PWR_LIMIT_VAL_RESET);

////////////////////////////////////////////////////////////////////////////////
//
void dprintf(const char* format, ...)
{
    {
        char s[1024];
        va_list arglist;
        va_start(arglist, format);
        int size = vsnprintf(s, 1024, format, arglist);
        cout<<s;
        va_end(arglist);
    }
}
////////////////////////////////////////////////////////////////////////////////
//
string resourceName(PinM pin, SITE siteNo)
{
    return (const char*) pin.GetChannelName(siteNo);
}
////////////////////////////////////////////////////////////////////////////////
//
string pinName(PinM pin)
{
    return (const char*) (const char*) pin.GetName();
}

////////////////////////////////////////////////////////////////////////////////
//
size_t pinColumnWidthMax(PinML pins)
{
    size_t szMax = 4;

    for (uint32_t pinNo = 0; pinNo < pins.GetNumPins(); pinNo++)
    {
        szMax = std::max(szMax, pinName(pins[pinNo]).size());
    }
    return szMax + 1;
}

////////////////////////////////////////////////////////////////////////////////
//
size_t resourceColumnWidthMax(PinML pins, Sites sites = LoadedSites)
{
    size_t szMax = 9;
    for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t pinNo = 0; pinNo < pins.GetNumPins(); pinNo++)
        {
            szMax = std::max(szMax, resourceName(pins[pinNo], siteNo).size());
        }
    }
    return szMax + 1;
}

void displayPins(PinML pins, Sites sites = LoadedSites, char separator = ' ', bool displayNullPins = false)
{
    uint32_t pinColumnWidth = pinColumnWidthMax(pins);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pins, sites);
    char format[64];
    snprintf(format, 64, "   %%-*s%c", separator);

    dprintf(format, pinColumnWidth, "Pin");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        stringstream s;
        s << "SITE_" << siteNo;
        dprintf(format, resourceColumnWidth, s.str().c_str());
    }

    dprintf("\n");
    dprintf(format, pinColumnWidth, "---");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        dprintf(format, resourceColumnWidth, "-------");
    }
    dprintf("\n");

    uint32_t numPins = pins.GetNumPins();

    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        PinM pin = pins[pinNo];
        string pinName = (const char*) pin.GetName();
        if (displayNullPins or resourceName(pin, sites.Begin().GetValue()).size())
        {
            dprintf(format, pinColumnWidth, pinName.c_str());

            for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = siteItr.GetValue();
                dprintf(format, resourceColumnWidth, resourceName(pin, siteNo).c_str());
            }
            dprintf("\n");
        }
    }
    dprintf("\n");
}

  // return true is on simulator
  bool isSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
  }

  int isDebug() {
    static int debug(0);
    static bool first(true);
    if ( first ) {
      first = false;
      char *tmp = getenv("DPS1_DEBUG");
      if ( NULL != tmp ) {
        debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
      }
    }
    return debug;
  }

  bool isDebugTrig() {
    static bool debugTrig = !!::getenv("DPS1_DEBUG_TRIG");
    return debugTrig;
  }

  bool skipSeqScenario(unsigned const scenario) {
    static unsigned debugSeqScenario(0);
    static char* tmp(getenv("DPS1_DEBUG_SEQ"));
    static bool first(true);
    if ( first ) {
      first = false;
      if ( NULL != tmp )
        debugSeqScenario = ('\0' == *tmp) ? 0 : strtoul(tmp, 0, 10);
    }
    if ( NULL != tmp ) {
      return((scenario != (debugSeqScenario-1)) && (scenario != debugSeqScenario));
    }
    return(false);
  }

  void Breakpoint(char const *BPName) {
    if (RunTime.BreakpointActive(BPName)) {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }
  void DumpDebug1M(std::string const &str, PinM const &pin) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinM " << pin << " " << padding << std::endl;
    }
  }

  void DumpSamplesM1D(FloatM1D const &fresult1D) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
        std::cout<<"P"<<std::setw(2)<<pdx<<": ("<<fresult1D[pdx]<<")"<<std::endl;
  }
  void DumpSamplesM2D(FloatM2D const &fresult2D) {
    if (isDebug() > 1) {
      for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
        std::cout<<"\nP"<<std::setw(2)<<pdx<<": ";
        for (int idx(0); idx < fresult2D.GetSize(1); ++idx) {
          std::cout<<"("<<fresult2D[pdx][idx]<<")";
          if ( (9 == (idx % 10)) && (idx != fresult2D.GetSize(1)-1) )
            std::cout<<"\n     ";
          if ( idx == fresult2D.GetSize(1)-1 )
            std::cout<<std::endl;
        }
      }
    }
  }

  void DumpCapture(FloatM2D const &fresult2D, FloatM2D const &fresult2Dexp) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
        std::cout<<"P"<<pdx<<std::endl;
        for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
          std::cout<<" "<<idx<<":"<<fresult2D[pdx][idx]<<" vs exp "<<fresult2Dexp[pdx][idx]<<std::endl;
      }
  }

  void DumpSeqTimeout(std::string const &str) {
    static char const padding[] = "#####";
    std::cout << padding << " ERROR: " << str << " Execution Timeout " << padding << "\n" << std::endl;
  }
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(Setup)
{
  DumpDebug0("Setup");

  StringS name = SYS.GetProgramFileName();
  std::ostringstream testing;
  testing << "Test Program Name: " << (const char*)name;
  DumpDebug1(testing.str());
  if ( isSim() && (0 == SYS.GetProgramFileName().Length()) ) {
    // For EUT's
//    int numImas(SYS.GetNumberOfIMAModules());
    StringS needAdapterboard("my_lb"); // (numImas > 1) ? "my_lb_Mima" : "my_lb");
    StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
    Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard);
    CHECK(desiredAdapterboard.Valid());
    if ( !desiredAdapterboard.Valid() ) {
      std::cout << "Aborting - Can't find valid required Adapterboard " << needAdapterboard << std::endl;
      return;
    }
    if ( activeAdapterboard != needAdapterboard ) {
      SetActiveAdapterboard(needAdapterboard);
      activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
      if ( activeAdapterboard != desiredAdapterboard.GetName() ) {
        std::cout << "Aborting - Failed to activate required Adapterboard " << needAdapterboard << std::endl;
        return;
      }
    }
  }
  {
    Expression expr(Expression::Find("GangMultiplier"));
    if (!expr.Valid()) {
      std::cout << "Testing in non-ganged mode." << std::endl;
    } else {
      std::cout << "Testing in ";
      // retrieve gangMultiplier
      gangMultiplier = expr.GetFloatValue().GetScalarValue();
      if (gangMultiplier < 2)
        std::cout << "non-ganged";
      else
        std::cout << "gang by " << static_cast<int>(gangMultiplier);
      std::cout << " mode." << std::endl;
    }
    Breakpoint("SetupGang");
  }
  {
    Expression expr(Expression::Find("AvoidSEQ"));
    if (!expr.Valid()) {
      avoidSEQ = true;
    } else {
      avoidSEQ = expr.GetBoolValue().GetScalarValue();
    }
  }
}

#if Test_SYS
// Test the SYS API's that return information specific to this instrument
struct Test_SysInfo {
//  public:
//    Test_SysInfo(IntS slot, IntS prefix, IntS partNumber, IntS variation, BoolS dps16Compa) :
//      slot(slot), prefix(prefix), partNumber(partNumber), variation(variation), dps16Compa(dps16Compa) {}
//    ~Test_SysInfo() {}

    int  slot;
    int  prefix;
    int  partNumber;
    int  variation;
    bool dps16Compa;
};

TEST(SYS)
{
  // run with non ganged and on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0 || gangMultiplier != 1.0) {
    DumpDebug0("Skipping SYS");
    return;
  } else {
    DumpDebug0("SYS");
  }

  // Test_SysInfo[] needs to match the unison_config PHX_DPS1x content
  std::vector<Test_SysInfo> const values {
    {  3, 979, 1652, 0, false },
    {  4, 979, 1652, 1, true  },
    { 10, 979, 1652, 1, false },
    { 11, 979, 1652, 1, false },
    { 33, 979, 1652, 1, false },
    { 47, 979, 1652, 1, false },
    { 48, 979, 1652, 1, false }
  };

  DumpDebug1("SYS.GetHardwareType");
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    StringS1D Info = SYS.GetHardwareType(tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      CHECK_EQUAL(3, Info.GetSize());
      bool found_DPS1(false);
      bool found_DPS16Compa(false);
      bool found_DPS1CBIT(false);
      for ( RStringS1DIter instr = Info.Begin(); ! instr.End(); ++instr ) {
        if ( isDebug() ) {
          std::cout << "Slot: " << std::setw(2) << tsi.slot << ", Instrument: " << *instr << std::endl;
        }
        if (*instr == "DPS1") {
          found_DPS1 = true;
        } else if (*instr == "DPS1d") {
          found_DPS16Compa = true; 
        } else if (*instr == "DPS1CBIT") {
          found_DPS1CBIT = true;
        }
      }
      //CHECK(found_DPS1 && found_DPS16Compa && found_DPS1CBIT);
      CHECK_EQUAL(true, (found_DPS1 && found_DPS16Compa && found_DPS1CBIT));
    }
  }

  DumpDebug1("SYS.TesterBoardInfo");
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    BoardInfoStruct Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      if ( isDebug() ) {
        std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << Info.PartName
                  << " " << std::setw(3) << Info.Prefix << "-" << std::setw(4) << Info.PartNumber << "-" << std::setw(2) << std::setfill('0') << Info.Variation << " Rev(" << Info.Revision
                  << "), Serial# : " << std::setw(8) << Info.SerialNumber << ", EEPROM Last Updated : \'" << Info.Date << "\'"
                  << std::endl;
      }
      //CHECK(Info.PartName == "PHX_DPS1x");
      CHECK_EQUAL("PHX_DPS1x", Info.PartName);
      CHECK_EQUAL(tsi.prefix, Info.Prefix);
      CHECK_EQUAL(tsi.partNumber, Info.PartNumber);
      CHECK_EQUAL(tsi.variation, Info.Variation);
      // Skip checking of Info.Revision, it isn't available in simulation mode
      //CHECK(Info.SerialNumber == "0");
      CHECK_EQUAL("0", Info.SerialNumber );
      // Skip checking of Info.Date, it isn't available in simulation mode
    }
  }
}
#endif

#if Test_Defaults
// Test the default status values
// Defaults are tested after test program load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
//
// TODO - Test Force VRange value based on voltage constraint of DPS1 pins
//
TEST(Defaults)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Defaults");
    return;
  } else {
    DumpDebug0("Defaults");
  }

  // test using pinlist
  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");
  CHECK(pins.Valid());
  CHECK(pinsDps1.Valid());
  CHECK(pinsDps16Compa.Valid());

  // loops: 1st for POST_LOAD, 2nd for PROGRAM_START and 3rd for END_OF_TEST
  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
  for (int cnt = 0; cnt < 3; ++cnt) {
    // Config
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
    if ( gangMultiplier < 2 ) {
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1));
    } else {
      CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDps1));
    }
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps16Compa));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps1));
    CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps16Compa));
    PinML Dps1PinML = "pin1Gangable";
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(Dps1PinML));
    CHECK_EQUAL(100.0e-3, VI.GetConfigI(Dps1PinML));
    if ( gangMultiplier < 2 ) {
      Dps1PinML = "pinGangableUnconstrained";
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(Dps1PinML));
      CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER, VI.GetConfigI(Dps1PinML));
      Dps1PinML = "pinGangableLV_IUnconstrained";
      CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(Dps1PinML));
      CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER, VI.GetConfigI(Dps1PinML));
      Dps1PinML = "pinGangableHV_IUnconstrained";
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(Dps1PinML));
      CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER, VI.GetConfigI(Dps1PinML));
      Dps1PinML = "pinGangableHV";
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(Dps1PinML));
      CHECK_EQUAL(1.0, VI.GetConfigI(Dps1PinML));
    } else {
      Dps1PinML = "pinGangedVunconstrained";
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(Dps1PinML));
      CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(Dps1PinML));
      Dps1PinML = "pinGangedHV";
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(Dps1PinML));
      CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(Dps1PinML));
    }

    // Connect
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));

    // Trigger
    // Not valid for Source or DPS16 compatibility testing
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_STEP));

    // Clamp
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangMultiplier, VI.GetClampImax(pins));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangMultiplier, VI.GetClampImin(pinsDps1));
    CHECK_EQUAL(DPS16_CLAMPI_SINK_DEF * gangMultiplier, VI.GetClampImin(pinsDps16Compa));

    // Force
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));

    // Measure
    CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
    CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1));
    CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa));
    CHECK_EQUAL(DPS1_MEASURE_FILTER_FREQ_DEF, VI.GetMeasureFilterFrequency(pins));
    CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_EQUAL(DPS1_MEASURE_VRANGE_DEF, VI.GetMeasureVRange(pins));
    CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pins));

    // Ripple - none

    // Ammeter and Load Compensation
    CHECK_EQUAL(HH_VCLOAD_DEF * gangMultiplier, VI.GetCompensationVCload(pins));
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));

    // Waveform - none

    // Transient Detect - none

    // Misc
    CHECK_EQUAL(1.0, VI.GetTimeout());
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    // TODO - Should compare values for GetRailVmax & GetRailVmin be dependent on adapterboard object pintype constraints
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins));
    CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins));
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
    CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
    CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_DEF, VI.GetKelvinAlarmThreshold(pins));

    // test again after sot and eot
    dvrMgr->ProcessEvent((!cnt) ? UTL_DRIVER_EVENT_PROGRAM_START : UTL_DRIVER_EVENT_END_OF_TEST);
  }
}
#endif

#if Test_NoOp
// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping NoOp");
    return;
  } else {
    DumpDebug0("NoOp");
  }

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");
  PinML pinsDps1Gangable("pgDps1Gangable");

  FloatM utlVoidM(UTL_VOID);
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;

  StringS1D names(0);

  // Initialize - none

  // Config
  DumpDebug1ML("Config");
  VI.SetConfig(pinsDps16Compa, 1.5, 1.5);
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps16Compa));
  CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps16Compa));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDps16Compa));

  VI.SetConfig(pinsDps16Compa, 3.0, 0.75, VI_CONFIG_PULSED);
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps16Compa));
  CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps16Compa));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDps16Compa));

  VI.SetConfigIndependent(pinsDps16Compa);
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps16Compa));
  CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps16Compa));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDps16Compa));

  // Use a master pin that is gangable but not ganged in the Adapterboard,
  // to confirm a gang request for the existing V & I configuration does not cause any change in the pins configuration
  // This also confirms the config mode is a No-Op for DPS1 pins
  FloatM maxI = VI.GetConfigI(pinsDps1Gangable[0]);
  FloatM maxV = VI.GetConfigV(pinsDps1Gangable[0]);
  VI.SetConfig(pinsDps1Gangable, maxV, maxI, VI_CONFIG_PULSED);
  CHECK_EQUAL(maxV, VI.GetConfigV(pinsDps1Gangable));
  CHECK_EQUAL(maxI, VI.GetConfigI(pinsDps1Gangable));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDps1Gangable));
  VI.SetConfig(pinsDps1Gangable, (DPS1_FORCEV_MAX_HI + DPS1_DOUBLE_LSB), DPS16_CLAMPI_SRC_MAX_USER);
  CHECK_EQUAL(maxV, VI.GetConfigV(pinsDps1Gangable));
  CHECK_EQUAL(maxI, VI.GetConfigI(pinsDps1Gangable));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDps1Gangable));
  VI.SetConfigIndependent(pinsDps1Gangable);
  CHECK_EQUAL(maxV, VI.GetConfigV(pinsDps1Gangable));
  CHECK_EQUAL(maxI, VI.GetConfigI(pinsDps1Gangable));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDps1Gangable));

  // Test condition of the specified pin is not a VI pin (i.e. NullPin).
  // The property manager will not direct the VI API to the DPS1 driver unless the PinType is VI.
  // No error is reported
  if ( gangMultiplier < 2 ) {
    PinML Dps1PinML = "pinNull";
    VI.SetConfig(Dps1PinML, 1.5, 16.0);
  }

  // Connect
  DumpDebug1ML("Connect");
  VI.ConnectDZ(pins, VI_MODE_REMOTE);
  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
  VI.SetSwitchMode(pins, VI_SWITCH_HOT);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins[0]));  // GCOV test PinM form

  // Trigger
  DumpDebug1ML("Trigger");
  { std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
      VI.DisconnectSourceTrigger(pins, *itr);
      VI.DisconnectMeasureTrigger(pinsDps16Compa, *itr);
    }
  }

  // Clamps - none
  // Force - none

  // Measure
  DumpDebug1ML("Measure");
  VI.GetMeasureRefPins();  // always supported -- implemented at the generic driver level
  VI.SetMeasureDelay(pins, utlVoidM, utlVoidM1D);  // GCOV test coverage for minDelay
  VI.SetMeasureDelay(pins, utlVoidM1D, utlVoidM);  // GCOV test coverage for minDelay

  // Ripple - none

  // Ammeter and Load Compensation
  DumpDebug1ML("Ammeter and Load Compensation");
  VI.SetDefaultBandwidth(pins);
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
  { std::vector<VI_COMPENSATION_TYPE> const values{VI_COMP_MIN_RISE_TIME, VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT};
    for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
      VI.SetBandwidthV(pins, *itr, HH_VCLOAD_DEF);
      CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
    }
  }

  // Waveform
  DumpDebug1ML("Waveform");
  CHECK_EQUAL(names, VI.GetWaveformNames(pins[0]));
  
  // Transient Detect - none

  // Miscellaneous
  DumpDebug1ML("Miscellaneous");
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins[0]));
  { std::vector<VI_RAILS_MODE> const values{VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, VI_RAILS_BALANCED};
    for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
      VI.SetRailsV(pins, (DPS1_FORCEV_MAX + DPS1_DOUBLE_LSB), (DPS1_FORCEV_MIN - DPS1_DOUBLE_LSB));
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins)); // constant
      CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins)); // constant
      VI.SetRailsV(pins, (DPS1_FORCEV_MAX + DPS1_DOUBLE_LSB), (DPS1_FORCEV_MIN - DPS1_DOUBLE_LSB), *itr);
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins)); // constant
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins[0])); // GCOV test PinM form
      CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins)); // constant
      CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins[0])); // GCOV test PinM form
    }
  }
  CHECK_EQUAL(false, VI.WaitForCharge(pins));
  CHECK_EQUAL(false, VI.WaitForCharge(pins[0]));  // GCOV test PinM form
  CHECK_EQUAL(0.0, VI.ReadOutputResistance(pins));  // no error message generated, serviced as VI internal property for instruments that don't support this property
  CHECK_EQUAL(0.0, VI.ReadOutputResistance(pins[0]));  // GCOV test PinM form

#ifdef ENABLE_SEQ_TESTING
  // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
  // - Same as above except for Config API's
  DumpDebug1("SEQ recording NoOP API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_NoOpTest");
  {
    // Initialize - none
    // Config - none

    // Connect
    DumpDebug1ML("Connect");
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    VI.SetSwitchMode(pins, VI_SWITCH_HOT);
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins[0]));  // GCOV test PinM form

    // Trigger
    DumpDebug1ML("Trigger");
    { std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
      for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
        VI.DisconnectSourceTrigger(pins, *itr);
        VI.DisconnectMeasureTrigger(pinsDps16Compa, *itr);
      }
    }

    // Clamps - none
    // Force - none

    // Measure
    DumpDebug1ML("Measure");
    VI.GetMeasureRefPins();  // always supported -- implemented at the generic driver level
    VI.SetMeasureDelay(pins, utlVoidM, utlVoidM1D);  // GCOV test coverage
    VI.SetMeasureDelay(pins, utlVoidM1D, utlVoidM);  // GCOV test coverage

    // Ripple - none

    // Ammeter and Load Compensation
    DumpDebug1ML("Ammeter and Load Compensation");
    VI.SetDefaultBandwidth(pins);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
    { std::vector<VI_COMPENSATION_TYPE> const values{VI_COMP_MIN_RISE_TIME, VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT};
      for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
        VI.SetBandwidthV(pins, *itr, HH_VCLOAD_DEF);
        CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
      }
    }

    // Waveform
    DumpDebug1ML("Waveform");
    CHECK_EQUAL(names, VI.GetWaveformNames(pins[0]));

    // Transient Detect - none

    // Miscellaneous
    DumpDebug1ML("Miscellaneous");
    VI.SetAccuracy(pins, VI_ACCURACY_LOW);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins[0]));
    { std::vector<VI_RAILS_MODE> const values{VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, VI_RAILS_BALANCED};
      for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
        VI.SetRailsV(pins, (DPS1_FORCEV_MAX + DPS1_DOUBLE_LSB), (DPS1_FORCEV_MIN - DPS1_DOUBLE_LSB));
        CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins)); // constant
        CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins)); // constant
        VI.SetRailsV(pins, (DPS1_FORCEV_MAX + DPS1_DOUBLE_LSB), (DPS1_FORCEV_MIN - DPS1_DOUBLE_LSB), *itr);
        CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins)); // constant
        CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins[0])); // GCOV test PinM form
        CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins)); // constant
        CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins[0])); // GCOV test PinM form
      }
    }
    CHECK_EQUAL(false, VI.WaitForCharge(pins));
    CHECK_EQUAL(false, VI.WaitForCharge(pins[0]));  // GCOV test PinM form
    CHECK_EQUAL(0.0, VI.ReadOutputResistance(pins));
    CHECK_EQUAL(0.0, VI.ReadOutputResistance(pins[0]));  // GCOV test PinM form
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start HH_VI_Seq_NoOpTest");
  SEQ.Start("HH_VI_Seq_NoOpTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("HH_VI_Seq_NoOpTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

#if Test_Constraints
// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Constraints");
    return;
  } else {
    DumpDebug0("Constraints");
  }

  // test using pinlist
  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");

  FloatS1D fmin, fmax;
  UnsignedS1D umin, umax;

  // Initialize - none

  // Config
  DumpDebug1ML("Config");
  VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
  CHECK_EQUAL(DPS1_FORCEV_MIN, fmin);
  CHECK_EQUAL(DPS1_FORCEV_MAX, fmax);

  // TODO - future enhancement
  // If ganged, check value is the user specified constraint from the pintype definition.
  // If not ganged, check value is the hardware constraint.
  VI.GetConstraints(pinsDps1, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN, fmin);
  CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier, fmax);
  VI.GetConstraints(pinsDps16Compa, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN, fmin);
  CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, fmax);

  // Connect - none

  // Trigger - none
#if 0
  // The measure trigger delay property is not supported by DPS1 or DPS16
  DumpDebug1ML("Trigger");
  VI.GetConstraints(pins, VI_CONSTR_MEASURE_TRIGGER_DELAY, fmax, fmin);
  CHECK_EQUAL(DPS1_MEASURE_TRIGGER_DELAY_MIN, fmin);
  CHECK_EQUAL(DPS1_MEASURE_TRIGGER_DELAY_MAX, fmax);
#endif

  // Clamps
  DumpDebug1ML("Clamps");
  VI.GetConstraints(pinsDps1, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(DPS1_CLAMPI_SINK_MIN * gangMultiplier, fmin);
  CHECK_EQUAL(DPS1_CLAMPI_SINK_MAX * gangMultiplier, fmax);
  VI.GetConstraints(pinsDps16Compa, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(DPS16_CLAMPI_SINK_MIN * gangMultiplier, fmin);
  CHECK_EQUAL(DPS1_CLAMPI_SINK_MAX * gangMultiplier, fmax);
  VI.GetConstraints(pinsDps1, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN * gangMultiplier, fmin);
  CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier, fmax);
  VI.GetConstraints(pinsDps16Compa, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN * gangMultiplier, fmin);
  CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, fmax);
  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(DPS1_FORCEV_MIN, fmin);
  CHECK_EQUAL(DPS1_FORCEV_MIN, fmax);
  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(DPS1_FORCEV_MIN, fmin);
  CHECK_EQUAL(DPS1_FORCEV_MAX, fmax);

  // Force
  DumpDebug1ML("Force");
  VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
  CHECK_EQUAL(DPS1_FORCEV_MIN, fmin);
  CHECK_EQUAL(DPS1_FORCEV_MAX, fmax);

  // Measure
  DumpDebug1ML("Measure");
  VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
  CHECK_EQUAL(DPS1_MEASURE_VRANGE_MIN, fmin);
  CHECK_EQUAL(DPS1_MEASURE_VRANGE_MAX, fmax);
  VI.GetConstraints(pinsDps1, VI_CONSTR_IMEASURE, fmax, fmin);
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_MIN * gangMultiplier, fmin);
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, fmax);
  VI.GetConstraints(pinsDps16Compa, VI_CONSTR_IMEASURE, fmax, fmin);
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_MIN * gangMultiplier, fmin);
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, fmax);
  VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
  CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, umin);
  CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MAX, umax);
  VI.GetConstraints(pinsDps1, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_MIN, fmin);
  CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_MAX, fmax);
  VI.GetConstraints(pinsDps16Compa, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_MIN, fmin);
  CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_MAX, fmax);

  // SPR 189112 - Test Measure Delay constraint for DPS16 and DPS1x pins together
  PinML pinsMixed("pgDps16"); // DPS16 pins (Slot6 on unison_config)
  pinsMixed += pinsDps1;
  VI.GetConstraints(pinsMixed, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_MIN, fmin.Slice(0, pinsMixed.GetNumPins()-pinsDps1.GetNumPins()-1));
  CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_MAX, fmax.Slice(0, pinsMixed.GetNumPins()-pinsDps1.GetNumPins()-1));
  CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_MIN, fmin.Slice(pinsMixed.GetNumPins()-pinsDps1.GetNumPins(), pinsMixed.GetNumPins()-1));
  CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_MAX, fmax.Slice(pinsMixed.GetNumPins()-pinsDps1.GetNumPins(), pinsMixed.GetNumPins()-1));

  // Ripple - none

  // Ammeter and Load Compensation
  DumpDebug1ML("Ammeter and Load Compensation");
  VI.GetConstraints(pinsDps1, VI_CONSTR_CLOAD, fmax, fmin);
  CHECK_EQUAL(HH_VCLOAD_MIN * gangMultiplier, fmin);
  CHECK_EQUAL(DPS1_VCLOAD_MAX * gangMultiplier, fmax);
  VI.GetConstraints(pinsDps16Compa, VI_CONSTR_CLOAD, fmax, fmin);
  CHECK_EQUAL(HH_VCLOAD_MIN * gangMultiplier, fmin);
  CHECK_EQUAL(DPS16_VCLOAD_MAX * gangMultiplier, fmax);

  // Waveform - none
  // Transient Detect - none

  // Miscellaneous
  DumpDebug1ML("Miscellaneous");
  VI.GetConstraints(pins, VI_CONSTR_KELVIN_ALARM_THRESHOLD, fmax, fmin);
  CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_MIN, fmin);
  CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_MAX, fmax);

#ifdef ENABLE_SEQ_TESTING
  // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
  // - Same as above
  DumpDebug1("SEQ recording Constraint API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_ConstraintTest");
  {
    // Initialize - none

    // Config
    DumpDebug1ML("Config");
    VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
    CHECK_EQUAL(DPS1_FORCEV_MIN, fmin);
    CHECK_EQUAL(DPS1_FORCEV_MAX, fmax);

    VI.GetConstraints(pinsDps1, VI_CONSTR_CONFIG_I, fmax, fmin);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN, fmin);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier, fmax);
    VI.GetConstraints(pinsDps16Compa, VI_CONSTR_CONFIG_I, fmax, fmin);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN, fmin);
    CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, fmax);

    // Connect - none
    // Trigger - none

    // Clamps
    DumpDebug1ML("Clamps");
    VI.GetConstraints(pinsDps1, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(DPS1_CLAMPI_SINK_MIN * gangMultiplier, fmin);
    CHECK_EQUAL(DPS1_CLAMPI_SINK_MAX * gangMultiplier, fmax);
    VI.GetConstraints(pinsDps16Compa, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(DPS16_CLAMPI_SINK_MIN * gangMultiplier, fmin);
    CHECK_EQUAL(DPS1_CLAMPI_SINK_MAX * gangMultiplier, fmax);
    VI.GetConstraints(pinsDps1, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN * gangMultiplier, fmin);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier, fmax);
    VI.GetConstraints(pinsDps16Compa, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN * gangMultiplier, fmin);
    CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, fmax);
    VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(DPS1_FORCEV_MIN, fmin);
    CHECK_EQUAL(DPS1_FORCEV_MIN, fmax);
    VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
    CHECK_EQUAL(DPS1_FORCEV_MIN, fmin);
    CHECK_EQUAL(DPS1_FORCEV_MAX, fmax);

    // Force
    DumpDebug1ML("Force");
    VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
    CHECK_EQUAL(DPS1_FORCEV_MIN, fmin);
    CHECK_EQUAL(DPS1_FORCEV_MAX, fmax);

    // Measure
    DumpDebug1ML("Measure");
    VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
    CHECK_EQUAL(DPS1_MEASURE_VRANGE_MIN, fmin);
    CHECK_EQUAL(DPS1_MEASURE_VRANGE_MAX, fmax);
    VI.GetConstraints(pinsDps1, VI_CONSTR_IMEASURE, fmax, fmin);
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MIN * gangMultiplier, fmin);
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, fmax);
    VI.GetConstraints(pinsDps16Compa, VI_CONSTR_IMEASURE, fmax, fmin);
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MIN * gangMultiplier, fmin);
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, fmax);
    VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
    CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, umin);
    CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MAX, umax);
    VI.GetConstraints(pinsDps1, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
    CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_MIN, fmin);
    CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_MAX, fmax);
    VI.GetConstraints(pinsDps16Compa, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
    CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_MIN, fmin);
    CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_MAX, fmax);

    // Ripple - none

    // Ammeter and Load Compensation
    DumpDebug1ML("Ammeter and Load Compensation");
    VI.GetConstraints(pinsDps1, VI_CONSTR_CLOAD, fmax, fmin);
    CHECK_EQUAL(HH_VCLOAD_MIN * gangMultiplier, fmin);
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangMultiplier, fmax);
    VI.GetConstraints(pinsDps16Compa, VI_CONSTR_CLOAD, fmax, fmin);
    CHECK_EQUAL(HH_VCLOAD_MIN * gangMultiplier, fmin);
    CHECK_EQUAL(DPS16_VCLOAD_MAX * gangMultiplier, fmax);

    // Waveform - none
    // Transient Detect - none

    // Miscellaneous
    DumpDebug1ML("Miscellaneous");
    VI.GetConstraints(pins, VI_CONSTR_KELVIN_ALARM_THRESHOLD, fmax, fmin);
    CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_MIN, fmin);
    CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_MAX, fmax);
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start HH_VI_Seq_ConstraintTest");
  SEQ.Start("HH_VI_Seq_ConstraintTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("HH_VI_Seq_ConstraintTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

#if Test_NegativeTestsUnsupported
// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// Running viDPS1EUT.ut generate the error. Error gold file is copy of it.
// to generate EUT.err gold files
//   setenv LTX_UT_ERROR_HANDLER Learn
TEST(NegativeTestsUnsupported)
{
  // run with non ganged and on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0 || gangMultiplier != 1.0) {
    DumpDebug0("Skipping NegativeTestsUnsupported");
    return;
  } else {
    DumpDebug0("NegativeTestsUnsupported");
  }

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");

  // Initialize
  // no negtest for dac/switch busy during init since unlikely scenario on hw

  // Config - none

  // Connect
  DumpDebug1("Connect");
  VI.ConnectMS(pins);
  VI.DisconnectMS(pins);
  { std::vector<VI_CONNECT_MS_MODE> const values{VI_CONNECT_MS_HS, VI_CONNECT_MS_LS, VI_CONNECT_MS_BOTH};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.ConnectMS(pins, *itr);
  }
  VIConnectMSModeM1D cmsv = VI.GetConnectMSMode(pins);
  CHECK(cmsv == (int)UTL_VOID_VALUE);
  ConnectStateM1D csv = VI.GetMSState(pins);
  CHECK(csv == (int)UTL_VOID_VALUE);
  { std::vector<VI_GATE_MODE> const values{VI_GATE_AUTO_OFF, VI_GATE_NO_AUTO_OFF, VI_GATE_TRIGGERED};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetGateMode(pins, *itr);
  }
  VIGateModeM1D gmv = VI.GetGateMode(pins);
  CHECK(gmv == (int)UTL_VOID_VALUE);
  VI.SetGateTime(pins, 0.0);
  FloatM1D fv = VI.GetGateTime(pins);
  CHECK(fv == UTL_VOID_VALUE);
  { std::vector<VI_GUARD_MODE> const values{VI_GUARD_FLOATING, VI_GUARD_GROUNDED, VI_GUARD_DRIVEN};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetGuardDisconnectMode(pins, *itr);
  }
  VIGuardModeM1D grmv =VI.GetGuardDisconnectMode(pins);
  CHECK(grmv == (int)UTL_VOID_VALUE);

  // Trigger
  // Note - DisconnectSourceTrigger() is a No-Op for DPS16 and consequently DPS1
  DumpDebug1("Trigger");

  // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  { std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
      VI.ConnectSourceTrigger(pins, *itr, "Sync0");
      VI.ConnectSourceTrigger(pinsDps1, *itr, "Sync1");
      csv = VI.GetSourceTriggerConnectState(pins, *itr);
      CHECK(csv == (int)UTL_VOID_VALUE);
      StringS1D sv = VI.GetSourceTriggerSyncRef(pins, *itr);
      CHECK(sv == "");
    }
  }
  VI.SetMeasureTriggerDelay(pins, FloatS(UTL_VOID));
  fv = VI.GetMeasureTriggerDelay(pins);
  CHECK(fv == UTL_VOID_VALUE);

  // Clamps
  DumpDebug1("Clamp");
  VI.SetClampsV(pins, DBL_MAX, DBL_MAX);
  CHECK_EQUAL(DPS1_CLAMPV_DEF, VI.GetClampVmin(pins));
  CHECK_EQUAL(DPS1_CLAMPV_DEF, VI.GetClampVmax(pins));

  // Force
  DumpDebug1("Force");
  VI.ForceI(pins, 0.0);
  VI.ForceI(pins, 0.0, 0.0);
  fv = VI.GetForceI(pins);
  CHECK(fv == UTL_VOID_VALUE);
  fv = VI.GetForceIRange(pins);
  CHECK(fv == UTL_VOID_VALUE);

  // Measure
  DumpDebug1("Measure");
  {
    FloatM1D resultM1D;
    VI.MeasureVdiffAverage(pins, UTL_VOID, resultM1D, resultM1D);
    FloatM2D resultM2D;
    VI.MeasureVdiffSamples(pins, UTL_VOID, resultM2D, resultM2D);

    std::vector<VI_MEASURE_TYPE> const ivalues{
        VI_MEASURE_UNDEFINED, VI_MEASURE_VDIFF, VI_MEASURE_V_I, VI_MEASURE_RAIL_MAX, VI_MEASURE_RAIL_MIN, VI_MEASURE_MS_HS, VI_MEASURE_MS_LS,
        VI_MEASURE_VCHARGE, VI_MEASURE_GROUND, VI_MEASURE_THEVENIN, VI_MEASURE_MS_DIFF, VI_MEASURE_V_SEQUENTIAL_CONTINUITY, VI_MEASURE_V_SEQUENTIAL_LEAKAGE};
    std::vector<VI_MEASURE_MODE> const jvalues{VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    double range = -100.0;
    unsigned samples = 0;
    double period = -1.0;
    for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr)
      for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr) {
        VI.StartMeasureDiff(pins, UTL_VOID, *itr, *jtr);
        VI.StartMeasureDiff(pins, UTL_VOID, *itr, *jtr, range, samples, period);
        VI.StartMeasureDiff(pins, UTL_VOID, *itr, *jtr, range, samples, period, samples);
      }
  }

  // Ripple
  DumpDebug1("Ripple");
  { std::vector<VI_RIPPLE_CONNECT_PATH> const ivalues{VI_RIPPLE_TO_DUT, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_TO_ABUS, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_SOURCE, VI_RIPPLE_DISCONNECTED};
    std::vector<VI_RIPPLE_MODE> const jvalues{VI_RIPPLE_NONINVERTED, VI_RIPPLE_INVERTED};
    for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr)
      for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr) {
        VI.ConnectRipple(pins, *itr, *jtr);
      }
  }
  VI.DisconnectRipple(pins);
  VIRippleConnectPathM1D rcpv = VI.GetRippleConnectPath(pins);
  CHECK(rcpv == (int)UTL_VOID_VALUE);
  VIRippleModeM1D rmv = VI.GetRippleMode(pins);
  CHECK(rmv == (int)UTL_VOID_VALUE);
  VI.SetRippleGain(pins, 0.0);
  fv = VI.GetRippleGain(pins);
  CHECK(fv == UTL_VOID_VALUE);

  // Ammeter and Load Compensation
  DumpDebug1("Ammeter and Load Compensation");
  VI.SetAmmeterCompensation(pins, false);
  BoolM1D bv = VI.GetAmmeterCompensationState(pins);
  CHECK(bv == (int)UTL_VOID_VALUE);
  VI.SetBandwidth(pins, 0.0);
  fv = VI.GetBandwidth(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VI.SetBandwidthFactors(pins, 0.0, 0.0, 0.0);
  FloatM1D t1, t2, gain;
  VI.GetBandwidthFactors(pins, t1, t2, gain);
  CHECK(t1 == UTL_VOID_VALUE);
  CHECK(t2 == UTL_VOID_VALUE);
  CHECK(gain == UTL_VOID_VALUE);

  // Waveform
  DumpDebug1("Waveform");
  VI.DefineWaveform("dummy", pins);  // This API does not generate an error, it sets up a condition for testing the other waveform API's
  { std::vector<VI_FORCE_TYPE> const values{VI_FORCE_V, VI_FORCE_I, VI_FORCE_R};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
      VI.DefineWaveform("dummy", pins, *itr);
      VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0, *itr);
      VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0, *itr);
      VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0, *itr);
    }
  }
  VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0);
  VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0);
  VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0);
  VI.GetWaveformType("");
  VI.GetWaveformForceType("");
  VI.GetRampWaveformStartLevel("");
  VI.GetRampWaveformStopLevel("");
  VI.GetSineWaveformAmplitude("");
  VI.GetSineWaveformFrequency("");
  VI.GetSineWaveformOffset("");
  VI.GetSineWaveformPhase("");
  VI.GetTriangleWaveformPeakLevel("");
  VI.GetTriangleWaveformStartLevel("");
  VI.SetWaveformLoopCount("", 0);
  VI.GetWaveformLoopCount("");
  VI.SetWaveformRange("", 0.0);
  VI.GetWaveformRange("", pins);
  VI.SetWaveformSampleRate("", 0.0);
  VI.GetWaveformSampleRate("", pins);
  VI.GetWaveformSamples("");
  VI.LoadWaveform("");
  VI.LoadWaveform("", FloatM1D());
  VI.SelectWaveform("", pins);
  VI.SelectWaveform("", pins, 0, 0);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.StopWaveform(pins);
  VI.DeleteWaveform("");
  VI.DeleteAllWaveforms();

  // Transient Detect
  DumpDebug1("Transient Detect");
  VI.EnableTransientDetect(pins);
  VI.DisableTransientDetect(pins);
  bv = VI.GetTransientEnable(pins);
  CHECK(bv == (int)UTL_VOID_VALUE);
  fv = VI.GetTransientHighLimit(pins);
  CHECK(fv == UTL_VOID_VALUE);
  fv = VI.GetTransientLowLimit(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VITransientStatusM1D tsv = VI.GetTransientMode(pins);
  CHECK(tsv == (int)UTL_VOID_VALUE);
  VIMeasureTypeM1D mtv = VI.GetTransientType(pins);
  CHECK(mtv == (int)UTL_VOID_VALUE);
  VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 6.0, 0.0);

  // Miscellaneous
  DumpDebug1("Miscellaneous");
  VI.EnableAutomaticRails(pins);
  bv = VI.GetAutoRailsState(pins);
  CHECK(bv == (int)UTL_VOID_VALUE);
  VI.SetChargeWaitThreshold(pins, 0.0);
  fv = VI.GetChargeWaitThreshold(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VIRailsModeM1D rlmv = VI.GetRailsMode(pins);
  CHECK(rlmv == (int)UTL_VOID_VALUE);
  { std::vector<VI_SOURCE_TYPE> const values{VI_SOURCE_VIS, VI_SOURCE_PAS, VI_SOURCE_LOAD_CONTINUITY, VI_SOURCE_LOAD_LEAKAGE};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetSource(pins, *itr);
  }
  VISourceM1D srcv = VI.GetSource(pins);
  CHECK(srcv == (int)UTL_VOID_VALUE);
}
#endif

#if Test_NegativeTestsInvalidUnganged
// The following code should call supported API's with invalid parameters
// or when the instrument is in an invalid state for doing the action
// to confirm that appropriate error messages are generated.
// These APIs do not depend on gang thus just test them in unganged mode only.
TEST(NegativeTestsInvalidUnganged)
{
  // run with non ganged and on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0 || gangMultiplier != 1.0) {
    DumpDebug0("Skipping NegativeTestsInvalidUnganged");
    return;
  } else {
    DumpDebug0("NegativeTestsInvalidUnganged");
  }

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");

  // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  // Initialize - none

  // Config - none

  // Connect
  DumpDebug1ML("Connect");
  { // Test the one legal connect path with all illegal connect modes.
    // Each Connect call should generate an error.
    std::vector<VI_CONNECT_MODE> const values{VI_MODE_LOCAL,
      VI_MODE_REMOTE_HIZ,
      VI_MODE_VM,
      VI_MODE_THROUGH};  // UTL_VOID?
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
      VI.Connect(pins, VI_TO_DUT, *itr);
      VI.ConnectDZ(pins, *itr);
    }
  }
  VI.Connect(pins, VI_LOOPBACK, VI_MODE_REMOTE);
  VI.Connect(pins, VI_TO_ABUS, VI_MODE_REMOTE);
  // Make sure the current state still == the initial state after all the illegal calls.
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

  DumpDebug1ML("Gate");
  VI.Gate(pins, VI_GATE_OFF_HIZ);
  VI.Gate(pins, static_cast<VIGateStateM>(-1));  // added for improvement in GCOV results

  // Trigger
  DumpDebug1ML("Trigger");
  // Skip testing of invalid syncref names, these are caught in the VI generic layer
  VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_GATE, "Sync1");
  VI.DisconnectMeasureTrigger(pinsDps1, VI_TRIGGER_GATE);
  // Note: VI Generic Layer does not correctly handle VI_TRIGGER_GATE for the GetMeasureTriggerXxx() API's
  //       it causes VI_TRIGGER_STEP behavior to be performed
  //VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_GATE);
  //VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_GATE);

  VI.ConnectMeasureTrigger(pinsDps16Compa, VI_TRIGGER_START, "Sync3_bad");  // Confirm multiple errors are reported (Invalid Pin and non-scalar SyncRefLines)
  VI.ConnectMeasureTrigger(pinsDps16Compa, VI_TRIGGER_STEP, "Sync3_bad");  // Confirm multiple errors are reported (Invalid Pin and non-scalar SyncRefLines)
  VI.ConnectMeasureTrigger(pinsDps16Compa, VI_TRIGGER_GATE, "Sync3_bad");  // Confirm multiple errors are reported (Invalid Pin, Invalid Trigger Type and non-scalar SyncRefLines)
  VI.GetMeasureTriggerConnectState(pinsDps16Compa, VI_TRIGGER_START);
  VI.GetMeasureTriggerConnectState(pinsDps16Compa, VI_TRIGGER_STEP);
  VI.GetMeasureTriggerConnectState(pinsDps16Compa, VI_TRIGGER_GATE);
  VI.GetMeasureTriggerSyncRef(pinsDps16Compa, VI_TRIGGER_START);
  VI.GetMeasureTriggerSyncRef(pinsDps16Compa, VI_TRIGGER_STEP);
  VI.GetMeasureTriggerSyncRef(pinsDps16Compa, VI_TRIGGER_GATE);

  // Clamps
  DumpDebug1ML("Clamps");
  VI.SetClampsI(pins, DPS1_CLAMPI_SRC_MIN - DPS1_DOUBLE_LSB);

  // Force
  DumpDebug1ML("Force");
  // unsupported apis
  VI.Force(pins, VI_FORCE_I, 0.0, 0.0, 0.0);
  VI.Force(pins, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0);
  { std::vector<VIForceControlS> const jvalues{VI_FORCE_APPLY, VI_FORCE_CONNECT, VI_FORCE_ENABLE, VI_FORCE_REMOVE, VI_FORCE_DISABLE};  // UTL_VOID?
    for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr)
      VI.Force(pins, VI_FORCE_I, 0.0, 0.0, DPS1_MEASURE_VRANGE_DEF, 0.0, 0.0, *jtr); // err
  }
  SITE firstSite = ActiveSites.Begin().GetValue();    
  // Note: when SPR 163549 gets fixed, invalid range error should not be possible
  VI.Force(pins, VI_FORCE_V, -DPS1_FORCEV_MAX, -DPS1_FORCEV_MAX, -DPS1_CLAMPI_SRC_MAX_USER);// invalid force voltage, range & iclamp value (3 errors should be reported)
  DumpDebug1ML("ForceV");
  VI.ForceV(pins, -DPS1_FORCEV_MAX); // invalid force voltage value (1 error should be reported)
  VI.ForceV(pins, -DPS1_FORCEV_MAX, -DPS1_FORCEV_MAX); // invalid force voltage & range value (2 errors should be reported)
  VI.ForceV(pins, 2.0, 1.9); // must comply with force <= range, imitate user constraints test
  {
    FloatM1D value(pins.GetNumPins(), 1.0);
    value[firstSite][1] = 2.0;
    VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), 1.9)); // must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
  }
  {
    DumpDebug1("ForceV Min");
    FloatM value(DPS1_FORCEV_MIN - DPS1_DOUBLE_LSB);
    VI.ForceV(pins, value); // invalid force voltage value (1 error should be reported)
    VI.ForceV(pins, value, DPS1_FORCEV_MAX); // invalid force voltage value (1 error should be reported)
    VI.ForceV(pins, value, value); // invalid force voltage & range value (2 errors should be reported)
    DumpDebug1("ForceV Max");
    value = DPS1_FORCEV_MAX + DPS1_DOUBLE_LSB;
    VI.ForceV(pins, value); // invalid force voltage value (1 error should be reported)
    VI.ForceV(pins, DPS1_FORCEV_MAX, value); // invalid force voltage range value (1 error should be reported)
    VI.ForceV(pins, value, value); // invalid force voltage & range value (2 errors should be reported)
  }

  // Measure
  DumpDebug1ML("GetMeasureDelay");
  FloatM minDelay = VI.GetMeasureDelay(pins[0], true);  // GCOV test coverage for minDelay PinM form
  CHECK(minDelay == UTL_VOID_VALUE);
  DumpDebug1ML("StartMeasure");
  { std::vector<VI_MEASURE_TYPE> const ivalues{
        VI_MEASURE_UNDEFINED, VI_MEASURE_VDIFF, VI_MEASURE_V_I, VI_MEASURE_RAIL_MAX, VI_MEASURE_RAIL_MIN, VI_MEASURE_MS_HS, VI_MEASURE_MS_LS,
        VI_MEASURE_VCHARGE, VI_MEASURE_GROUND, VI_MEASURE_THEVENIN, VI_MEASURE_MS_DIFF, VI_MEASURE_V_SEQUENTIAL_CONTINUITY, VI_MEASURE_V_SEQUENTIAL_LEAKAGE};
    std::vector<VI_MEASURE_MODE> const jvalues{VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr)
      for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr) {
        VI.StartMeasure(pins, *itr, *jtr);
        // Test to see if property validate flags multiple erroneous arguments.
        VI.StartMeasure(pins, *itr, *jtr, 0.0, 0, 0.0);
        VI.StartMeasure(pins, *itr, *jtr, 0.0, 0, 0.0, 0);
      }
  }

  // # samples = 0 is an error. Range = 0.0 is okay (driver will choose the closest available range).
  DumpDebug1("# samples = 0");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 0.0, 0, 0.0001);
  // Delay = 0 is an error
  DumpDebug1("Delay = 0");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 0.0, 1, 0.0);
  // SamplesAverageCount = 0 is an error
  DumpDebug1("SamplesAverageCount = 0");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 0.0, 1, 0.0001, 0);
  DumpDebug1("MEASURE_MODE = -1");
  VI.StartMeasure(pinsDps1, VI_MEASURE_V, static_cast<VI_MEASURE_MODE>(-1));
  DumpDebug1("Out of Range");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DBL_MAX, DPS1_MEASURE_SAMPLES_MIN, DPS16_MEASURE_SAMPLE_PERIOD_DEF);
  DumpDebug1("# samples = -1");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DPS1_FORCEV_MAX, -1, DPS16_MEASURE_SAMPLE_PERIOD_DEF);
  DumpDebug1("sample period = -1");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DPS1_FORCEV_MAX, DPS1_MEASURE_SAMPLES_MIN, -1);
  DumpDebug1("SamplesAverageCount = -1");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DPS1_FORCEV_MAX, DPS1_MEASURE_SAMPLES_MIN, DPS16_MEASURE_SAMPLE_PERIOD_DEF, -1);

  DumpDebug1ML("SetMeasureFilter");
  FloatM1D default_freq = VI.GetMeasureFilterFrequency(pins);
  CHECK_CLOSE(DPS1_MEASURE_FILTER_FREQ_DEF, default_freq, DPS1_MEASURE_FILTER_FREQ_TOLERANCE);  // No error expected for this line
  VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, -1.0);  // Expect error for invalid filter cutoff frequency
  CHECK_CLOSE(default_freq, VI.GetMeasureFilterFrequency(pins), DPS1_MEASURE_FILTER_FREQ_TOLERANCE);  // No error expected for this line
  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, -1.0);  // Expect error for invalid filter cutoff frequency
  CHECK_CLOSE(default_freq, VI.GetMeasureFilterFrequency(pins), DPS1_MEASURE_FILTER_FREQ_TOLERANCE);  // No error expected for this line
  CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));  // No error expected for this line

  DumpDebug1ML("SetMeasureIRange");
  VI.SetMeasureIRange(pins, DPS1_MEASURE_IRANGE_MIN - DPS1_DOUBLE_LSB);
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF, VI.GetMeasureIRange(pins));  // No error expected for this line
  DumpDebug1ML("SetMeasureVRange");
  VI.SetMeasureVRange(pins, DPS1_MEASURE_VRANGE_MAX + DPS1_DOUBLE_LSB);
  VI.SetMeasureVRange(pins, DPS1_MEASURE_VRANGE_MIN - DPS1_DOUBLE_LSB);
  CHECK_EQUAL(DPS1_MEASURE_VRANGE_DEF, VI.GetMeasureVRange(pins));  // No error expected for this line

  { // invalid setup or param
    FloatM1D fvalue(pins.GetNumPins(), 1.1);
    fvalue[firstSite][1] = 2.2;
    UnsignedM1D ivalue(pins.GetNumPins(), DPS1_MEASURE_SAMPLES_MIN);
    ivalue[firstSite][1] = 2;
    DumpDebug1ML("SetMeasureSamples");
    VI.SetMeasureSamples(pins, ivalue); // must be same value per instr
    VI.SetMeasureSamples(pins, DPS1_MEASURE_SAMPLES_MAX+1);
    CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
    DumpDebug1ML("SetSamplesAverageCount");
    VI.SetSamplesAverageCount(pins, ivalue); // must be same value per instr
    VI.SetSamplesAverageCount(pins, DPS1_MEASURE_AVGCOUNT_MAX+1);
    CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pins));
    DumpDebug1ML("SetMeasureDelay");
    fvalue = DPS16_MEASURE_SAMPLE_PERIOD_DEF;
    fvalue[firstSite][1] = 2.4 * DPS16_MEASURE_SAMPLE_PERIOD_DEF;
    VI.SetMeasureDelay(pins, fvalue); // must be same value per instr
    fvalue = DPS1_MEASURE_SAMPLE_PERIOD_MIN - DPS1_DOUBLE_LSB;
    fvalue.SetValue(pins.GetNumPins() - 1, DPS16_MEASURE_SAMPLE_PERIOD_MIN - DPS1_DOUBLE_LSB);
    VI.SetMeasureDelay(pins, fvalue);
    fvalue = DPS1_MEASURE_SAMPLE_PERIOD_MAX + DPS1_DOUBLE_LSB;
    fvalue.SetValue(pins.GetNumPins() - 1, DPS16_MEASURE_SAMPLE_PERIOD_MAX + DPS1_DOUBLE_LSB);
    VI.SetMeasureDelay(pins, fvalue);
    CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1));
    CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa));
  }

  // Ripple - none

  // Ammeter & Load Compensation
  DumpDebug1ML("SetBandwidthV");
  VI.SetBandwidthV(pins, VI_COMP_MIN_RESISTANCE, HH_VCLOAD_DEF);
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
  VI.SetBandwidthV(pinsDps16Compa, VI_COMP_MIN_OVERSHOOT, DPS16_VCLOAD_MAX + DPS1_DOUBLE_LSB);
  VI.SetBandwidthV(pinsDps1, VI_COMP_MIN_OVERSHOOT, DPS1_VCLOAD_MAX + DPS1_DOUBLE_LSB);
  VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, HH_VCLOAD_MIN - DPS1_DOUBLE_LSB);
  CHECK_EQUAL(HH_VCLOAD_DEF, VI.GetCompensationVCload(pins));

  // Waveform - none
  // Transient Detect - none

  // Miscellaneous API's
  { // invalid setup or param
    DumpDebug1("Timeout");
    VI.SetTimeout(DPS1_TIMEOUT_MAX + DPS1_DOUBLE_LSB);
    VI.SetTimeout(DPS1_TIMEOUT_MIN - DPS1_DOUBLE_LSB);
    CHECK_EQUAL(DPS1_TIMEOUT_DEF, VI.GetTimeout());
    DumpDebug1ML("SetKelvinAlarmThreshold");
    int const numPins(pins.GetNumPins());
    FloatM1D fvalue(numPins, DPS1_KELVIN_ALARM_THRESHOLD_MIN-DPS1_DOUBLE_LSB);
    for ( int i = 1; i < numPins; ++i )
      fvalue[firstSite][i] = -(DPS1_KELVIN_ALARM_THRESHOLD_MAX/(i*2));
    fvalue[(SITE)(firstSite+1)] = -DPS1_KELVIN_ALARM_THRESHOLD_MAX;
    BoolM1D success = VI.SetKelvinAlarmThreshold(pins, fvalue);
    CHECK_EQUAL(false, success);
  }

#ifdef ENABLE_SEQ_TESTING
  DumpDebug1("SEQ recording incompatible API's");
  {
    FloatM utlVoidM(UTL_VOID);
    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID;
    FloatM2D utlVoidM2D(pins.GetNumPins());
    utlVoidM2D = UTL_VOID;
    FloatM ResultsM;
    FloatM1D ResultsM1D;
    FloatM2D ResultsM2D;
    UnsignedM1D CountM1D;
    IntM1D Alarms;
    IntS alarmsToClear;

    SEQ.DeleteAll();
    SEQ.BeginRecording("HH_VI_Seq_NegTest");
    {
      VI.MeasureIAverage(pins, ResultsM1D, utlVoidM1D);
      VI.MeasureISamples(pins, ResultsM2D, utlVoidM2D);
      VI.MeasureVAverage(pins, ResultsM1D, utlVoidM1D);
      VI.MeasureVSamples(pins, ResultsM2D, utlVoidM2D);
      VI.ReadMeasureAverage(pins, ResultsM1D, utlVoidM1D);
      VI.ReadMeasureSamples(pins, ResultsM2D, utlVoidM2D);
      VI.ReadMeasureCount(pins, CountM1D, utlVoidM1D);
      VI.ReadMeasureGanged(pins, ResultsM, utlVoidM);
      Alarms = VI.ReadAlarms(pins, alarmsToClear);
      VI.SetConfig(pinsDps16Compa, 1.5, 1.5);
      VI.SetConfigIndependent(pinsDps16Compa);
      VI.Initialize(pins);
    }
    SEQ.EndRecording();
    SEQ.DeleteAll();
  }
#endif
}
#endif

#if Test_NegativeTestsInvalid
// The following code should call supported API's with invalid parameters
// or when the instrument is in an invalid state for doing the action
// to confirm that appropriate error messages are generated.
// These APIs depend on gang thus test them in unganged and ganged modes.
TEST(NegativeTestsInvalid)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping NegativeTestsInvalid");
    return;
  } else {
    DumpDebug0("NegativeTestsInvalid");
  }

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");
  PinML pinsDps1Gangable("pgDps1Gangable");

  // Config
  // TODO - Test no side effects from calls that failed (Config V, Config I, Source & Sink clamps, Measure Current Range, CompensationVCLoad)
  DumpDebug1ML("Config");
  {
    // Test SetConfig() for DPS16 & DPS1 with invalid voltage & current requested
    FloatM vmin(DPS1_FORCEV_MIN-DPS1_DOUBLE_LSB), vmax(DPS1_FORCEV_MAX+DPS1_DOUBLE_LSB);
    FloatM imin(DPS1_CLAMPI_SRC_MIN-DPS1_DOUBLE_LSB), imaxDps1(DPS1_CONFIGI_MAX+DPS1_DOUBLE_LSB), imaxDps16(DPS16_CONFIGI_MAX+DPS1_DOUBLE_LSB);
    DumpDebug1("Dps16 Min");
    VI.SetConfig(pinsDps16Compa, vmin, imin);
    DumpDebug1("Dps16 Max");
    VI.SetConfig(pinsDps16Compa, vmax, imaxDps16);
    DumpDebug1("Dps1 Min");
    VI.SetConfig(pinsDps1Gangable, vmin, imin);
    DumpDebug1("Dps1 Max");
    VI.SetConfig(pinsDps1Gangable, vmax, imaxDps1);
  }
  {
    FloatM vmin(DPS1_FORCEV_MIN), vmax(DPS1_FORCEV_MAX);
    FloatM imin(DPS1_CLAMPI_SRC_MIN), imaxDps1(DPS1_CONFIGI_MAX), imaxDps16(DPS16_CONFIGI_MAX);
    if ( 1 < gangMultiplier ) {
      DumpDebug1("Dps1 Pin already ganged");
      // Test when the specified pin is ganged via the Adapterboard definition
      VI.SetConfig(pinsDps1, vmin, imin);  // Request a current that will result in a different ganging than the ganging via the Adapterboard
      VI.SetConfigIndependent(pinsDps1);
      DumpDebug1("Dps1 Slaves already ganged");
      // Test when there are insufficient resources to achieve the requested current
      VI.SetConfig(pinsDps1Gangable, 1.5, 32.0);  // master available but some slaves already ganged via adapterboard
    }
    if ( gangMultiplier < 2 ) {
      DumpDebug1("Dps1 Gang Slave=Invalid Master");
      // Test when the specified pin is not a valid master pin
      PinML Dps1SlavePinML = "pinSlaveOnly";  // This pin is not a valid master pin for any gang configuration.
      VI.SetConfig(Dps1SlavePinML, 1.5, 16.0);
      DumpDebug1("Dps1 Invalid Master by Gang Factor");
      PinML Dps1PinML = "pin3Gangable";  // This pin is only a valid master pin for a gang by 2 configuration.
      VI.SetConfig(Dps1PinML, 1.5, 32.0);  // This is requesting a gang by 4 configuration
      DumpDebug1("Dps1 Gang - Slave incorrect state");
      // Test SetConfig() when the master pin is disconnected & gated off but the resources to be ganged to it are connected & gated on
      VI.Connect(Dps1SlavePinML, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(Dps1SlavePinML, VI_GATE_ON);
      VI.SetConfig(pinsDps1Gangable, 1.5, 16.0);
      DumpDebug1("Dps1 Gang - Master incorrect state");
      // Test SetConfig() when the master pin is connected & gated on
      VI.Connect(pinsDps1Gangable, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pinsDps1Gangable, VI_GATE_ON);
      VI.SetConfig(pinsDps1Gangable, 1.5, 16.0);
      DumpDebug1("Dps1 cleanup incorrect state");
      Dps1PinML = pinsDps1Gangable + Dps1SlavePinML;
      VI.Gate(Dps1PinML, VI_GATE_OFF_LOZ);
      CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(Dps1PinML));
      VI.Disconnect(Dps1PinML);
      CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(Dps1PinML));
      // Test SetConfig() when the voltage and current values are within range but violate max channel gang count due to voltage constraint on max current
      DumpDebug1("Dps1 vmax limits max gangable current");
      Dps1PinML = "pin9";
      double maxV(6.0), maxI(16.0 + DPS1_DOUBLE_LSB);
      VI.SetConfig(Dps1PinML, maxV, maxI);  // This is requesting a gang by 9 configuration since maxV limits channels to 2A each
    }
  }

  // Clamps
  DumpDebug1ML("Clamps");
  FloatM1D fvalue(pins.GetNumPins(), (DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier) + DPS1_DOUBLE_LSB);
  fvalue.SetValue(pins.GetNumPins() - 1, (DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier) + DPS1_DOUBLE_LSB); // dps16 compa pins
  CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, fvalue));
  CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangMultiplier, VI.GetClampImax(pins));  // no error expected from this line

  // Measure
  {
    DumpDebug1ML("SetMeasureIRange");
    VI.SetMeasureIRange(pinsDps1, (DPS1_MEASURE_IRANGE_MAX * gangMultiplier) + DPS1_DOUBLE_LSB);
    VI.SetMeasureIRange(pinsDps16Compa, (DPS16_MEASURE_IRANGE_MAX * gangMultiplier) + DPS1_DOUBLE_LSB);
    CHECK_EQUAL((DPS1_MEASURE_IRANGE_DEF * gangMultiplier), VI.GetMeasureIRange(pins));  // No error expected for this line
    FloatM1D mirange = VI.GetMeasureIRange(pinsDps1Gangable);
    FloatM1D iMax = VI.GetConfigI(pinsDps1Gangable);
    iMax += DPS1_DOUBLE_LSB;
    VI.SetMeasureIRange(pinsDps1Gangable, iMax);
    CHECK_EQUAL(mirange, VI.GetMeasureIRange(pinsDps1Gangable));  // No error expected for this line
  }

  // Test Detection & Reporting of Power Limit Violations
  DumpDebug1("Dps1 Power Limit Testing");
  int const numPins(pins.GetNumPins());
  FloatM1D vforce(numPins, 3.0);
  FloatM1D vrange(numPins, DPS1_FORCEV_MAX);
  FloatM1D isrc(numPins, DPS1_MEASURE_IRANGE_DEF * gangMultiplier);
  FloatM1D mirange(numPins, DPS1_MEASURE_IRANGE_DEF * gangMultiplier);
  VI.Force(pins, VI_FORCE_V, vforce, vrange, mirange, isrc, -isrc, VI_FORCE_APPLY);  // precondition - no error expected
  DumpDebug1ML("ForceV");
  vforce = 5.0;
  VI.ForceV(pins, vforce, vrange);  // expect ForceV overpower error
  CHECK_EQUAL(3.0, VI.GetForceV(pins));  // no error expected
  VI.Gate(pins, VI_GATE_OFF_LOZ);        // no error expected
  VI.ForceV(pins, vforce, vrange);       // no error expected
  DumpDebug1ML("Gate");
  VI.Gate(pins, VI_GATE_ON);  // expect Gate overpower error
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));  // no error expected
  VI.Disconnect(pins);                                  // no error expected
  VI.Gate(pins, VI_GATE_ON);                            // expect Gate overpower error
  DumpDebug1ML("Connect");
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);  // no error expected
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));  // no error expected
  mirange = 200.0e-3 * gangMultiplier;
  VI.Force(pins, VI_FORCE_V, vrange, vrange, mirange, isrc, -isrc, VI_FORCE_APPLY);  // no error expected
  DumpDebug1ML("SetMeasureIRange");
  mirange = DPS1_MEASURE_IRANGE_DEF * gangMultiplier;
  VI.SetMeasureIRange(pins, mirange);  // expect Measure IRange overpower error
  CHECK_EQUAL(200.0e-3 * gangMultiplier, VI.GetMeasureIRange(pins));  // no error expected
  DumpDebug1ML("StartMeasure");
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, (DPS1_MEASURE_IRANGE_DEF * gangMultiplier), DPS1_MEASURE_SAMPLES_MIN, DPS16_MEASURE_SAMPLE_PERIOD_MIN);  // expect Measure IRange overpower error
  CHECK_EQUAL(200.0e-3 * gangMultiplier, VI.GetMeasureIRange(pins));  // no error expected
  DumpDebug1ML("SetClampsI");
  isrc = 1.0 * gangMultiplier;
  CHECK_EQUAL(UTL_VOID, VI.SetClampsI(pins, isrc));  // no error expected
  VI.SetMeasureIRange(pins, mirange);            // no error expected
  VI.SetClampsI(pins, mirange);            // expect current clamp overpower error
  CHECK_EQUAL(isrc, VI.GetClampImax(pins));      // no error expected
  DumpDebug1ML("Force");
  VI.Force(pins, VI_FORCE_V, vrange, vrange, mirange);  // expect Force overpower error
  CHECK_EQUAL(isrc, VI.GetClampImax(pins));      // no error expected

  // Cleanup from power limit testing
  vforce = DPS1_FORCEV_DEF;
  isrc = DPS1_CLAMPI_SRC_DEF * gangMultiplier;
  mirange = DPS1_MEASURE_IRANGE_DEF * gangMultiplier;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, mirange, isrc, -isrc, VI_FORCE_REMOVE);
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
  CHECK_EQUAL(vforce, VI.GetForceV(pins));
  CHECK_EQUAL(isrc, VI.GetClampImax(pins));
  CHECK_EQUAL(mirange, VI.GetMeasureIRange(pins));
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
}
#endif

#if Test_Initialize
// Test order dependency occurs here.
// This test is expected to be the first viDPS1xHUT test executed (it cares about the hardware state from the program load phase)
//
// TODO - Test Initialize restores Force VRange value based on voltage constraint of DPS1 pins
//
TEST(Initialize)
{
  // run both on simulator and tester (exclude running for GangCpuTriggerHUT & Gang2HUT)
  StringS name = SYS.GetProgramFileName();
  if ( !((name.Find("GangCpuTriggerHUT", 0) < 0) && (name.Find("Gang2HUT", 0) < 0) && (name.Find("Gang2SeqHUT", 0) < 0)) ) {
    DumpDebug0("Skipping Initialize");
    return;
  } else {
    DumpDebug0("Initialize");
  }

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");
  PinML pinsTrig("trigOutShared");

  // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  // Check that the board initialization from the program load phase resulted in no alarms being active.
  // If there are any alarms at this point, report the failure but don't try to clear them at this time.
  // This gives a bit more test coverage that the VI.Initialize() clears alarms.
  // Testing of the VI.ReadAlarms() clearing of alarms is covered elsewhere.
  IntM1D Alarms = VI.ReadAlarms(pins, VI_ALARM_NONE);
  if ( Alarms.AnyGreater(VI_ALARM_NONE) ) {
    Breakpoint("InitAlarmsFound");
  }
  CHECK_EQUAL(VI_ALARM_NONE, Alarms);
  SITE firstSite = ActiveSites.Begin().GetValue();    

  // change values per site/pin to be non-default values
  // FloatM fvalueM(5.0);
  // fvalueM[firstSite] = 2.5;
  BoolM1D success;
  // Note: This test covers Adapterboard defined ganging not changed by Initialize. TEST(Config) covers dynamically defined ganging not changed by Initialize
  success = VI.SetKelvinAlarmThreshold(pinsDps1, DPS1_KELVIN_ALARM_THRESHOLD_MAX/2.0);
  CHECK_EQUAL(true, success);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);
  success = VI.SetClampsI(pins, 100.0e-3);
  CHECK_EQUAL(UTL_VOID, success);
  VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, 5.0e-6);
  VI.ForceV(pins, 1.0);
  VI.SetMeasureMethod(MEASURE_SERIAL);
  VI.SetMeasureIRange(pins, 200.0e-3);
  VI.SetMeasureVRange(pins, 1.0);
  VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_START, "Sync1");
//  VI.SetMeasureTriggerDelay(pins, 1e-6);  // Not supported by DPS1 or DPS16
  VI.SetMeasureSamples(pins, 1024); // set per segment
  VI.SetSamplesAverageCount(pins, 100); // set per segment
  VI.SetMeasureDelay(pins, 100e-6); // set per segment
  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 20.0e3);
  VI.SetInvalidMeasureValue(pins, -9999.9);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

  DumpDebug1ML("Initialize");
  VI.Initialize(pins);

  // Config
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
  if ( gangMultiplier < 2 ) {
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1));
  } else {
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDps1));
  }
  CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps1));
  if (!pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN)) {
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps16Compa));
    CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps16Compa));
  }
  if ( (0 == name.Length()) && (gangMultiplier < 2) ) {
    PinML pinsAltDps16("pinAltDps16");
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsAltDps16));
    CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER, VI.GetConfigI(pinsAltDps16));
  }

  // Connect
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));

  // Trigger
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_STEP));
  //CHECK_EQUAL(DPS1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));  // Not supported by DPS1 or DPS16

  // Clamps
  CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangMultiplier, VI.GetClampImax(pins));

  // Force
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
  if ( !pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN) )
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps16Compa));
  if ( gangMultiplier < 2 )
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1));
  else
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1));

  // Measure
  CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
  CHECK_EQUAL(DPS1_MEASURE_VRANGE_DEF, VI.GetMeasureVRange(pins));
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));
  CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1), DPS1_DOUBLE_LSB);
  if (!pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN))
    CHECK_CLOSE(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa), DPS1_DOUBLE_LSB);
  CHECK_CLOSE(DPS1_MEASURE_FILTER_FREQ_DEF, VI.GetMeasureFilterFrequency(pins), DPS1_MEASURE_FILTER_FREQ_TOLERANCE);
  CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());

  // Ammeter & Load Compensation
  CHECK_EQUAL(HH_VCLOAD_DEF * gangMultiplier, VI.GetCompensationVCload(pins));
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));

  // Misc
  CHECK_EQUAL(1.0, VI.GetTimeout());
  CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
  CHECK_EQUAL(false, VI.WaitForCharge(pins));
  CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins, VI_ALARM_NONE));
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins));
  CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins));
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
  CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_DEF, VI.GetKelvinAlarmThreshold(pins));

  // No need to do positive test of SEQ recording/playback for VI.Initialize() - See TEST(NegativeTestsInvalidUnganged)
}
#endif

// The test checks  implemantation of UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK and  UTL_VI_RESTORE_SAVED_STATE_TASK tasks of  VI_PR_CONNECT_SETUP property
// The UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK will error on unconnected DPS1 pins. 
// The UTL_VI_RESTORE_SAVED_STATE_TASK is no op on DPS1 pins.
#if Test_VmMode
TEST(VmMode)
{
    if (!isSim())
        return;

    PinML pg1("pin1");

    VI.Disconnect(pg1);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pg1));

    UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pg1, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT (UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, UTL_VOID, UTL_VOID));  //error

    VI.Connect(pg1, VI_TO_DUT, VI_MODE_REMOTE );
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pg1));

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pg1, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT (UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, UTL_VOID, UTL_VOID));  
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pg1));

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pg1, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK)); 
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pg1));

    VI.Disconnect(pg1);
}
#endif

#if Test_Connect
TEST(Connect)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Connect");
    return;
  } else {
    DumpDebug0("Connect");
  }

  PinML pins("pgAll");

  DumpDebug1ML("Connect");
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));

  // have to test connect before disconnect, because of cached defaults
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));

  // test using single pin and site
  // For DPS1, all of the mode and path selections can be made per-pin.
  // So, it is not possible to test unique values per pin here.  The code is
  // maintained as a template for future unit tests.
#if 0
  VIConnectPathM1D pathM1D(pins.GetNumPins(), VI_TO_DUT);
  VIConnectModeM1D modeM1D(pins.GetNumPins(), VI_MODE_REMOTE);
  modeM1D[firstSite][1] = VI_MODE_THROUGH;
  modeM1D[(SITE)(firstSite+1)][2] = VI_MODE_LOCAL;
  VI.Connect(pins, pathM1D, modeM1D);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(modeM1D, VI.GetConnectMode(pins));
  for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
    CHECK_EQUAL(modeM1D[idx], VI.GetConnectMode(pins[idx]));
  }

  modeM1D[firstSite][1] = VI_MODE_VM;
  modeM1D[firstSite][2] = VI_MODE_LOCAL;
  modeM1D[(SITE)(firstSite+1)][2] = VI_MODE_VM;
  VI.Connect(pins, pathM1D, modeM1D);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(modeM1D, VI.GetConnectMode(pins));
#endif

  DumpDebug1ML("Gate (while connected)");
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins[0]));  // GCOV test PinM form
  VI.Gate(pins, VI_GATE_ON);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
  // Confirm no change in connect state as a consequence of Gate Off
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));

#if 0
  // TODO - Test different gate states per pin and site.
  // TODO - put pins into correct state to test VI_GATE_OFF_LOZ vs VI_GATE_OFF_HIZ
  VIGateStateM1D gateM1D(pins.GetNumPins(), VI_GATE_OFF_LOZ);
  VIConnectPathM1D pathM1D(pins.GetNumPins(), VI_TO_DUT);
  VIConnectModeM1D modeM1D(pins.GetNumPins(), VI_MODE_REMOTE);
  gateM1D[firstSite][2] = VI_GATE_OFF_HIZ;
  gateM1D[(SITE)(firstSite+1)][3] = VI_GATE_OFF_HIZ;
  VI.Connect(pins, pathM1D, modeM1D);
  VI.Disconnect(pins);
  VI.Gate(pins, gateM1D);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
    CHECK_EQUAL(gateM1D[idx], VI.GetGateState(pins[idx]));
  }
#endif

  // test Disconnect and restore the pin's setup to default
  DumpDebug1ML("Disconnect");
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));

  DumpDebug1ML("Gate (while disconnected)");
  // TODO - put pins into correct state to test VI_GATE_OFF_LOZ vs VI_GATE_ON
  // TODO - use different gate state values by pin and site
  VI.Gate(pins, VI_GATE_ON);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
  // Confirm no change in disconnect state as a consequence of Gate On
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
  // return to the default state
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));

#ifdef ENABLE_SEQ_TESTING
  // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
  // - Same as above
  DumpDebug1("SEQ recording Connect API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_ConnectTest");
  {
    DumpDebug1ML("Connect");
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));

    // have to test connect before disconnect, because of cached defaults
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));

    DumpDebug1ML("Gate (while connected)");
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
    VI.Gate(pins, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
    // Confirm no change in connect state as a consequence of Gate Off
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));

    // test Disconnect and restore the pin's setup to default
    DumpDebug1ML("Disconnect");
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));

    DumpDebug1ML("Gate (while disconnected)");
    // TODO - put pins into correct state to test VI_GATE_OFF_LOZ vs VI_GATE_ON
    // TODO - use different gate state values by pin and site
    VI.Gate(pins, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
    // Confirm no change in disconnect state as a consequence of Gate On
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
    // return to the default state
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start HH_VI_Seq_ConnectTest");
  SEQ.Start("HH_VI_Seq_ConnectTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("HH_VI_Seq_ConnectTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

#if Test_Trigger
TEST(Trigger)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Trigger");
    return;
  } else {
    DumpDebug0("Trigger");
  }

  PinML pinsDps1("pgDps1");

  // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP};
  // When (i == 1) => Check that the last connect trigger type requested is in effect
  for ( int i = 0; i < 2; ++i ) {
    for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
      DumpDebug1ML("ConnectMeasureTrigger");
      VI.ConnectMeasureTrigger(pinsDps1, *itr, "Sync1");
      auto jtr(itr);
      if ( ++jtr == iEnd )
        jtr = values.begin();
      CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pinsDps1, *itr));
      CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pinsDps1[0], *itr));  // GCOV test PinM form
      CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, *jtr));
      CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pinsDps1, *itr));
      CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pinsDps1[0], *itr));  // GCOV test PinM form
      CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, *jtr));

      if ( (0 == i) || (values.begin() == jtr) ) {
        DumpDebug1ML("DisconnectMeasureTrigger");
        VI.DisconnectMeasureTrigger(pinsDps1, *itr);
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, *itr));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, *jtr));
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, *itr));
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, *jtr));
      }
    }
  }

#ifdef ENABLE_SEQ_TESTING
  // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
  // - Same as above
  DumpDebug1("SEQ recording Trigger API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_TriggerTest");
  {
    // When (i == 1) => Check that the last connect trigger type requested is in effect
    for ( int i = 0; i < 2; ++i ) {
      for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
        DumpDebug1ML("ConnectMeasureTrigger");
        VI.ConnectMeasureTrigger(pinsDps1, *itr, "Sync1");
        auto jtr(itr);
        if ( ++jtr == iEnd )
          jtr = values.begin();
        CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pinsDps1, *itr));
        CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pinsDps1[0], *itr));  // GCOV test PinM form
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, *jtr));
        CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pinsDps1, *itr));
        CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pinsDps1[0], *itr));  // GCOV test PinM form
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, *jtr));

        if ( (0 == i) || (values.begin() == jtr) ) {
          DumpDebug1ML("DisconnectMeasureTrigger");
          VI.DisconnectMeasureTrigger(pinsDps1, *itr);
          CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, *itr));
          CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, *jtr));
          CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, *itr));
          CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, *jtr));
        }
      }
    }
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start HH_VI_Seq_TriggerTest");
  SEQ.Start("HH_VI_Seq_TriggerTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("HH_VI_Seq_TriggerTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

#if Test_Clamps
TEST(Clamps)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Clamps");
    return;
  } else {
    DumpDebug0("Clamps");
  }

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");

  DumpDebug1ML("SetClampsI");
  FloatM1D fvalue(pins.GetNumPins(), 1.0);
  SITE firstSite = ActiveSites.Begin().GetValue();    
  fvalue[firstSite][0] = 2.0;
  FloatM1D fvalueM1Dexp(pins.GetNumPins(), DPS1_CLAMPI_SINK_DEF * gangMultiplier);
  fvalueM1Dexp.SetValue(pins.GetNumPins() - 1, DPS16_CLAMPI_SINK_DEF * gangMultiplier); // dps16 compa pins
  VI.SetClampsI(pins, fvalue * gangMultiplier);
  CHECK_EQUAL(fvalue * gangMultiplier, VI.GetClampImax(pins));
  CHECK_EQUAL(fvalueM1Dexp, VI.GetClampImin(pins));

  DumpDebug1ML("SetClampsI limited by Vrange");
  VI.SetMeasureIRange(pins[1], DPS1_MEASURE_IRANGE_MAX * gangMultiplier);
  fvalue[(SITE)(firstSite+1)][1] = 3.0;
  VI.SetClampsI(pins, fvalue * gangMultiplier, FloatM1D(pins.GetNumPins(), DBL_MAX));
  CHECK_EQUAL(fvalue * gangMultiplier, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value
  CHECK_EQUAL(fvalueM1Dexp, VI.GetClampImin(pins));

  DumpDebug1ML("SetClampsI limited by Irange");
  VI.SetMeasureIRange(pins, 0.1 * gangMultiplier);
  CHECK_EQUAL(fvalue * gangMultiplier, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value
  CHECK_EQUAL(fvalueM1Dexp, VI.GetClampImin(pins));

  DumpDebug1ML("SetClampsI autocorrected with setIrange");
  FloatM1D mirange(fvalue);
  mirange[(SITE)(firstSite+1)] = 4.0 * gangMultiplier;
  mirange[(SITE)(firstSite+1)][pins.GetNumPins() - 1] = 1.5 * gangMultiplier;
  VI.SetMeasureIRange(pins, mirange);
  CHECK_EQUAL(fvalue * gangMultiplier, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value
  CHECK_EQUAL(fvalueM1Dexp, VI.GetClampImin(pins));

  DumpDebug1ML("SetClampsI Max");
  VI.ForceV(pinsDps1, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX_HI);  // select the 1.5v FVrange
  fvalue = DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier;
  fvalue.SetValue(pins.GetNumPins() - 1, DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier); // dps16 compa pins
  VI.SetMeasureIRange(pins, fvalue);
  VI.SetClampsI(pins, fvalue);
  CHECK_EQUAL(fvalue, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value

  DumpDebug1ML("SetClampsI CI < 10mA");
  VI.SetMeasureIRange(pins, DPS1_MEASURE_IRANGE_DEF);
  VI.SetClampsI(pins, DPS1_CLAMPI_SRC_MIN * gangMultiplier); // ci < 10mA
  CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN * gangMultiplier, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value

  VI.SetMeasureIRange(pins, DPS1_MEASURE_IRANGE_DEF * gangMultiplier); // restore
  VI.ForceV(pinsDps1, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX_LI);  // select the 6v FVrange

#ifdef ENABLE_SEQ_TESTING
  // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
  // - Same as above
  DumpDebug1("SEQ recording Clamp API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_ClampTest");
  {
    DumpDebug1ML("SetClampsI");
    FloatM1D fvalue(pins.GetNumPins(), 1.0);
    fvalue[firstSite][0] = 2.0;
    FloatM1D fvalueM1Dexp(pins.GetNumPins(), DPS1_CLAMPI_SINK_DEF * gangMultiplier);
    fvalueM1Dexp.SetValue(pins.GetNumPins() - 1, DPS16_CLAMPI_SINK_DEF * gangMultiplier); // dps16 compa pins
    VI.SetClampsI(pins, fvalue * gangMultiplier);
    CHECK_EQUAL(fvalue * gangMultiplier, VI.GetClampImax(pins));
    CHECK_EQUAL(fvalueM1Dexp, VI.GetClampImin(pins));

    DumpDebug1ML("SetClampsI limited by Vrange");
    VI.SetMeasureIRange(pins[1], DPS1_MEASURE_IRANGE_MAX * gangMultiplier);
    fvalue[(SITE)(firstSite+1)][1] = 3.0;
    VI.SetClampsI(pins, fvalue * gangMultiplier, FloatM1D(pins.GetNumPins(), DBL_MAX));
    CHECK_EQUAL(fvalue * gangMultiplier, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(fvalueM1Dexp, VI.GetClampImin(pins));

    DumpDebug1ML("SetClampsI limited by Irange");
    VI.SetMeasureIRange(pins, 0.1 * gangMultiplier);
    CHECK_EQUAL(fvalue * gangMultiplier, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(fvalueM1Dexp, VI.GetClampImin(pins));

    DumpDebug1ML("SetClampsI autocorrected with setIrange");
    FloatM1D mirange(fvalue);
    mirange[(SITE)(firstSite+1)] = 4.0 * gangMultiplier;
    mirange[(SITE)(firstSite+1)][pins.GetNumPins() - 1] = 1.5 * gangMultiplier;
    VI.SetMeasureIRange(pins, mirange);
    CHECK_EQUAL(fvalue * gangMultiplier, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(fvalueM1Dexp, VI.GetClampImin(pins));

    DumpDebug1ML("SetClampsI Max");
    VI.ForceV(pinsDps1, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX_HI);  // select the 1.5v FVrange
    fvalue = DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier;
    fvalue.SetValue(pins.GetNumPins() - 1, DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier); // dps16 compa pins
    VI.SetMeasureIRange(pins, fvalue);
    VI.SetClampsI(pins, fvalue);
    CHECK_EQUAL(fvalue, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value

    DumpDebug1ML("SetClampsI CI < 10mA");
    VI.SetMeasureIRange(pins, DPS1_MEASURE_IRANGE_DEF);
    VI.SetClampsI(pins, DPS1_CLAMPI_SRC_MIN * gangMultiplier); // ci < 10mA
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MIN * gangMultiplier, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value

    VI.SetMeasureIRange(pins, DPS1_MEASURE_IRANGE_DEF * gangMultiplier); // restore
    VI.ForceV(pinsDps1, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX_LI);  // select the 6v FVrange
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start HH_VI_Seq_ClampTest");
  SEQ.Start("HH_VI_Seq_ClampTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("HH_VI_Seq_ClampTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

#if Test_Force
TEST(Force)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Force");
    return;
  } else {
    DumpDebug0("Force");
  }

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  SITE firstSite = ActiveSites.Begin().GetValue();    

  DumpDebug1ML("ForceV");
  FloatM1D frangeM1Dexp(pins.GetNumPins(), 1.5);
  frangeM1Dexp.SetValue(pins.GetNumPins() - 1, 6.0); // dps16 compa pins
  VI.ForceV(pins, DPS1_FORCEV_MIN, DPS1_FORCEV_MIN);
  CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetForceV(pins));
  CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));
  FloatM value(DPS1_FORCEV_MAX_HI - DPS1_DOUBLE_LSB);
  VI.ForceV(pins, value);
  CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));
  value = DPS1_FORCEV_MAX_HI;
  VI.ForceV(pins, value);
  CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));

  // SPR 164209 - test that DPS1 clamps are reduced to 2A when FVRange 1.5V => 6V
  VI.SetMeasureIRange(pinsDps1, DPS1_MEASURE_IRANGE_MAX * gangMultiplier);
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
  FloatM isrc(3.0 * gangMultiplier);
  VI.SetClampsI(pinsDps1, isrc);
  CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
  VI.ForceV(pinsDps1, 1.6, 2.0); // force vrange > 1.5V when iclamps > 2A: clamps auto-adjusted to 2A max & no mirange change & no errors
  CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
  // Test that clamps are auto-adjusted back up when FVRange goes back to 1.5V
  VI.ForceV(pins, value);
  CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));
  CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));

  value = DPS1_FORCEV_MAX_HI + DPS1_DOUBLE_LSB;
  frangeM1Dexp = DPS1_FORCEV_MAX;
  VI.ForceV(pins, value);
  CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));
  VI.ForceV(pins, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX); // restore
  isrc = DPS1_CLAMPI_SRC_DEF * gangMultiplier;
  VI.SetClampsI(pinsDps1, isrc); // restore
  VI.SetMeasureIRange(pinsDps1, DPS1_MEASURE_IRANGE_DEF * gangMultiplier); // restore
  CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
  CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value

  FloatM1D fvalue(pins.GetNumPins(), 1.0);
  fvalue[firstSite][0] = 2.0;
  VI.ForceV(pins, fvalue);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins[0]));  // GCOV test PinM form
  CHECK_EQUAL(fvalue, VI.GetForceV(pins));
  frangeM1Dexp = 1.5;
  frangeM1Dexp[firstSite][0] = 6.0;
  frangeM1Dexp.SetValue(pins.GetNumPins() - 1, 6.0); // dps16 compa pins
  CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));

  fvalue += 0.1;
  fvalue[firstSite][0] += 0.1;
  VI.ForceV(pins, fvalue, fvalue + 0.5);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(fvalue, VI.GetForceV(pins));
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));

  DumpDebug1ML("Force");
  FloatM1D ciVal(pins.GetNumPins(), 1.0 * gangMultiplier);
  fvalue += 0.1;
  fvalue[firstSite][0] += 0.1;
  ciVal += 0.1;
  VI.Force(pins, VI_FORCE_V, fvalue, fvalue + 0.5, ciVal);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(fvalue, VI.GetForceV(pins));
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
  CHECK_EQUAL(ciVal, VI.GetClampImax(pins));
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));

  fvalue += 0.1;
  fvalue[firstSite][0] += 0.1;
  ciVal += 0.1;
  VI.Force(pins, VI_FORCE_V, fvalue, fvalue + 0.5, ciVal, -ciVal + 0.1);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(fvalue, VI.GetForceV(pins));
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
  CHECK_EQUAL(ciVal, VI.GetClampImax(pins));
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));

  std::vector<VIForceControlS> const values{VI_FORCE_APPLY, VI_FORCE_REMOVE, VI_FORCE_CONNECT, VI_FORCE_ENABLE, VI_FORCE_DISABLE, UTL_VOID};
  for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
    fvalue += 0.1;
    fvalue[firstSite][0] += 0.1;
    ciVal += 0.1;
    VI.Force(pins, VI_FORCE_V, fvalue, fvalue + 0.5, ciVal, ciVal, -ciVal + 0.1, *itr);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(fvalue, VI.GetForceV(pins));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
    CHECK_EQUAL(ciVal, VI.GetClampImax(pins));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));
  }

  // SPR 164209 - test that DPS1 clamps are reduced to 2A when FVRange 1.5V => 6V
  // force vrange > 1.5V when iclamps > 2A: clamps auto-adjusted to 2A max & no mirange change & no errors
  VI.SetMeasureIRange(pinsDps1, DPS1_MEASURE_IRANGE_MAX * gangMultiplier);
  VI.Force(pinsDps1, VI_FORCE_V, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX_HI, DPS1_CLAMPI_SRC_DEF);
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
  isrc = 3.0 * gangMultiplier;
  VI.Force(pinsDps1, VI_FORCE_V, 1.6, 2.0, isrc);
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1));
  CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
  // Test that clamps are auto-adjusted back up when FVRange goes back to 1.5V
  VI.Force(pinsDps1, VI_FORCE_V, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX_HI, isrc);
  CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1));
  CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));

  // restore
  VI.SetMeasureIRange(pinsDps1, DPS1_MEASURE_IRANGE_DEF * gangMultiplier);
  VI.Force(pins, VI_FORCE_V, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX, DPS1_CLAMPI_SRC_DEF * gangMultiplier);
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
  CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangMultiplier, VI.GetClampImax(pins)); // warning: returns user value, not hw promoted value
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));

  DumpDebug1ML("ForceV & Gate interaction");
  FloatM1D expectVal(pinsDps1.GetNumPins());
  // Test interaction between ForceV and Gate
  VI.Gate(pins, VI_GATE_OFF_LOZ);  // This should act as a no-op
  expectVal = 1.0;
  VI.ForceV(pinsDps1, expectVal);  // This should update the cached voltage & range
  CHECK_EQUAL(expectVal, VI.GetForceV(pinsDps1));
  expectVal = 1.5;
  CHECK_EQUAL(expectVal, VI.GetForceVRange(pinsDps1));
  VI.Gate(pins, VI_GATE_ON);  // This should cause the voltage and range to be changed in the H/W
  VI.Gate(pins, VI_GATE_ON);  // This should act as a no-op
  expectVal = 1.3;
  VI.ForceV(pinsDps1, expectVal);  // This should only update the cached voltage
  CHECK_EQUAL(expectVal, VI.GetForceV(pinsDps1));
  expectVal = 1.5;
  CHECK_EQUAL(expectVal, VI.GetForceVRange(pinsDps1));
  VI.Gate(pins, VI_GATE_OFF_LOZ);  // This should cause H/W V=0 without range or cache change
  expectVal = 1.3;
  CHECK_EQUAL(expectVal, VI.GetForceV(pinsDps1));
  expectVal = 1.5;
  CHECK_EQUAL(expectVal, VI.GetForceVRange(pinsDps1));
  VI.Gate(pins, VI_GATE_ON);  // This should cause only the voltage to be changed in the H/W to 1.3V
  VI.ForceV(pins, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX); // This should cause H/W and cache to be 0.0V in 6V range
  VI.Gate(pins, VI_GATE_OFF_LOZ);  // This should only cause gate state change
  CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));

#ifdef ENABLE_PIN_CONSTRAINT_EUT_TESTING
  if ( 1 < gangMultiplier ) {
    // Test voltage constraint support (range < min constraint, max constraint < range)
    PinML pinsCV("pinConstrainedV");
    FloatM fmin(UTL_VOID), fmax(UTL_VOID);
    DumpDebug1("GetConstraints[Voltage]");
    pinsCV.GetConstraints(PINTYPE_VOLTAGE, fmin, fmax);
    if ( fmin != UTL_VOID )
      CHECK_EQUAL(0.5, fmin);
    if ( fmax != UTL_VOID )
      CHECK_EQUAL(1.0, fmax);
    FloatM1D fvalue(pinsCV.GetNumPins(), 0.25);
    FloatM1D fvrange(pinsCV.GetNumPins(), 1.5);
    DumpDebug1ML("ForceV range < min constraint");
    VI.ForceV(pinsCV, fvalue, fvalue);
    CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
    DumpDebug1ML("ForceV max constraint < range");
    VI.ForceV(pinsCV, fvalue, fvrange);
    CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
    DumpDebug1ML("Force range < min constraint");
    VI.Force(pinsCV, VI_FORCE_V, fvalue, fvalue, ciVal);
    CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
    DumpDebug1ML("Force max constraint < range");
    VI.Force(pinsCV, VI_FORCE_V, fvalue, fvrange, ciVal);
    CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
    DumpDebug1ML("Force Disable range < min constraint");
    VI.Force(pinsCV, VI_FORCE_V, fvalue, fvalue, ciVal, ciVal, -ciVal + 0.1, VI_FORCE_DISABLE);
    CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
    DumpDebug1ML("Force Disable max constraint < range");
    VI.Force(pinsCV, VI_FORCE_V, fvalue, fvrange, ciVal, ciVal, -ciVal + 0.1, VI_FORCE_DISABLE);
    CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
  }
#endif

#ifdef ENABLE_SEQ_TESTING
  // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
  // - Same as above
  DumpDebug1("SEQ recording Force API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_ForceTest");
  {
    DumpDebug1ML("ForceV");
    FloatM1D frangeM1Dexp(pins.GetNumPins(), 1.5);
    frangeM1Dexp.SetValue(pins.GetNumPins() - 1, 6.0); // dps16 compa pins
    VI.ForceV(pins, DPS1_FORCEV_MIN, DPS1_FORCEV_MIN);
    CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetForceV(pins));
    CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));
    FloatM value(DPS1_FORCEV_MAX_HI - DPS1_DOUBLE_LSB);
    VI.ForceV(pins, value);
    CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));
    value = DPS1_FORCEV_MAX_HI;
    VI.ForceV(pins, value);
    CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));

    // SPR 164209 - test that DPS1 clamps are reduced to 2A when FVRange 1.5V => 6V
    VI.SetMeasureIRange(pinsDps1, DPS1_MEASURE_IRANGE_MAX * gangMultiplier);
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
    FloatM isrc(3.0 * gangMultiplier);
    VI.SetClampsI(pinsDps1, isrc);
    CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
    VI.ForceV(pinsDps1, 1.6, 2.0); // force vrange > 1.5V when iclamps > 2A: clamps auto-adjusted to 2A max & no mirange change & no errors
    CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
    // Test that clamps are auto-adjusted back up when FVRange goes back to 1.5V
    VI.ForceV(pins, value);
    CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));
    CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));

    value = DPS1_FORCEV_MAX_HI + DPS1_DOUBLE_LSB;
    frangeM1Dexp = DPS1_FORCEV_MAX;
    VI.ForceV(pins, value);
    CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));
    VI.ForceV(pins, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX); // restore
    isrc = DPS1_CLAMPI_SRC_DEF * gangMultiplier;
    VI.SetClampsI(pinsDps1, isrc); // restore
    VI.SetMeasureIRange(pinsDps1, DPS1_MEASURE_IRANGE_DEF * gangMultiplier); // restore
    CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
    CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value

    FloatM1D fvalue(pins.GetNumPins(), 1.0);
    fvalue[firstSite][0] = 2.0;
    VI.ForceV(pins, fvalue);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins[0]));  // GCOV test PinM form
    CHECK_EQUAL(fvalue, VI.GetForceV(pins));
    frangeM1Dexp = 1.5;
    frangeM1Dexp[firstSite][0] = 6.0;
    frangeM1Dexp.SetValue(pins.GetNumPins() - 1, 6.0); // dps16 compa pins
    CHECK_EQUAL(frangeM1Dexp, VI.GetForceVRange(pins));

    fvalue += 0.1;
    fvalue[firstSite][0] += 0.1;
    VI.ForceV(pins, fvalue, fvalue + 0.5);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(fvalue, VI.GetForceV(pins));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));

    DumpDebug1ML("Force");
    FloatM1D ciVal(pins.GetNumPins(), 1.0 * gangMultiplier);
    fvalue += 0.1;
    fvalue[firstSite][0] += 0.1;
    ciVal += 0.1;
    VI.Force(pins, VI_FORCE_V, fvalue, fvalue + 0.5, ciVal);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(fvalue, VI.GetForceV(pins));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
    CHECK_EQUAL(ciVal, VI.GetClampImax(pins));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));

    fvalue += 0.1;
    fvalue[firstSite][0] += 0.1;
    ciVal += 0.1;
    VI.Force(pins, VI_FORCE_V, fvalue, fvalue + 0.5, ciVal, -ciVal + 0.1);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(fvalue, VI.GetForceV(pins));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
    CHECK_EQUAL(ciVal, VI.GetClampImax(pins));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));

    std::vector<VIForceControlS> const values{VI_FORCE_APPLY, VI_FORCE_REMOVE, VI_FORCE_CONNECT, VI_FORCE_ENABLE, VI_FORCE_DISABLE, UTL_VOID};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
      fvalue += 0.1;
      fvalue[firstSite][0] += 0.1;
      ciVal += 0.1;
      VI.Force(pins, VI_FORCE_V, fvalue, fvalue + 0.5, ciVal, ciVal, -ciVal + 0.1, *itr);
      CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
      CHECK_EQUAL(fvalue, VI.GetForceV(pins));
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
      CHECK_EQUAL(ciVal, VI.GetClampImax(pins));
      CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));
    }

    // SPR 164209 - test that DPS1 clamps are reduced to 2A when FVRange 1.5V => 6V
    // force vrange > 1.5V when iclamps > 2A: clamps auto-adjusted to 2A max & no mirange change & no errors
    VI.SetMeasureIRange(pinsDps1, DPS1_MEASURE_IRANGE_MAX * gangMultiplier);
    VI.Force(pinsDps1, VI_FORCE_V, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX_HI, DPS1_CLAMPI_SRC_DEF);
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
    isrc = 3.0 * gangMultiplier;
    VI.Force(pinsDps1, VI_FORCE_V, 1.6, 2.0, isrc);
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1));
    CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));
    // Test that clamps are auto-adjusted back up when FVRange goes back to 1.5V
    VI.Force(pinsDps1, VI_FORCE_V, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX_HI, isrc);
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1));
    CHECK_EQUAL(isrc, VI.GetClampImax(pinsDps1)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangMultiplier, VI.GetMeasureIRange(pinsDps1));

    // restore
    VI.SetMeasureIRange(pinsDps1, DPS1_MEASURE_IRANGE_DEF * gangMultiplier);
    VI.Force(pins, VI_FORCE_V, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX, DPS1_CLAMPI_SRC_DEF * gangMultiplier);
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangMultiplier, VI.GetClampImax(pins));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));

    DumpDebug1ML("ForceV & Gate interaction");
    FloatM1D expectVal(pinsDps1.GetNumPins());
    // Test interaction between ForceV and Gate
    VI.Gate(pins, VI_GATE_OFF_LOZ);  // This should act as a no-op
    expectVal = 1.0;
    VI.ForceV(pinsDps1, expectVal);  // This should update the cached voltage & range
    CHECK_EQUAL(expectVal, VI.GetForceV(pinsDps1));
    expectVal = 1.5;
    CHECK_EQUAL(expectVal, VI.GetForceVRange(pinsDps1));
    VI.Gate(pins, VI_GATE_ON);  // This should cause the voltage and range to be changed in the H/W
    VI.Gate(pins, VI_GATE_ON);  // This should act as a no-op
    expectVal = 1.3;
    VI.ForceV(pinsDps1, expectVal);  // This should only update the cached voltage
    CHECK_EQUAL(expectVal, VI.GetForceV(pinsDps1));
    expectVal = 1.5;
    CHECK_EQUAL(expectVal, VI.GetForceVRange(pinsDps1));
    VI.Gate(pins, VI_GATE_OFF_LOZ);  // This should cause H/W V=0 without range or cache change
    expectVal = 1.3;
    CHECK_EQUAL(expectVal, VI.GetForceV(pinsDps1));
    expectVal = 1.5;
    CHECK_EQUAL(expectVal, VI.GetForceVRange(pinsDps1));
    VI.Gate(pins, VI_GATE_ON);  // This should cause only the voltage to be changed in the H/W to 1.3V
    VI.ForceV(pins, DPS1_FORCEV_DEF, DPS1_FORCEV_MAX); // This should cause H/W and cache to be 0.0V in 6V range
    VI.Gate(pins, VI_GATE_OFF_LOZ);  // This should only cause gate state change
    CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pins));

#ifdef ENABLE_PIN_CONSTRAINT_EUT_TESTING
    if ( 1 < gangMultiplier ) {
      // Test voltage constraint support (range < min constraint, max constraint < range)
      PinML pinsCV("pinConstrainedV");
      FloatM fmin(UTL_VOID), fmax(UTL_VOID);
      DumpDebug1("GetConstraints[Voltage]");
      pinsCV.GetConstraints(PINTYPE_VOLTAGE, fmin, fmax);
      if ( fmin != UTL_VOID )
        CHECK_EQUAL(0.5, fmin);
      if ( fmax != UTL_VOID )
        CHECK_EQUAL(1.0, fmax);
      FloatM1D fvalue(pinsCV.GetNumPins(), 0.25);
      FloatM1D fvrange(pinsCV.GetNumPins(), 1.5);
      DumpDebug1ML("ForceV range < min constraint");
      VI.ForceV(pinsCV, fvalue, fvalue);
      CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
      DumpDebug1ML("ForceV max constraint < range");
      VI.ForceV(pinsCV, fvalue, fvrange);
      CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
      DumpDebug1ML("Force range < min constraint");
      VI.Force(pinsCV, VI_FORCE_V, fvalue, fvalue, ciVal);
      CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
      DumpDebug1ML("Force max constraint < range");
      VI.Force(pinsCV, VI_FORCE_V, fvalue, fvrange, ciVal);
      CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
      DumpDebug1ML("Force Disable range < min constraint");
      VI.Force(pinsCV, VI_FORCE_V, fvalue, fvalue, ciVal, ciVal, -ciVal + 0.1, VI_FORCE_DISABLE);
      CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
      DumpDebug1ML("Force Disable max constraint < range");
      VI.Force(pinsCV, VI_FORCE_V, fvalue, fvrange, ciVal, ciVal, -ciVal + 0.1, VI_FORCE_DISABLE);
      CHECK_EQUAL(fvrange, VI.GetForceVRange(pinsCV));
    }
#endif
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start HH_VI_Seq_ForceTest");
  SEQ.Start("HH_VI_Seq_ForceTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("HH_VI_Seq_ForceTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

#if Test_Measure
TEST(Measure)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Measure");
    return;
  } else {
    DumpDebug0("Measure");
  }

  // NOTE: Performing multiple measurements without an intervening read of the prior measurement results will cause the prior measurement results to be lost.
  //       Measurement results are only available for the last measurement performed.

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");
  PinML pinsTrig("trigOutShared");
  SITE firstSite = ActiveSites.Begin().GetValue();    

  // Load the Sync Table in preparation for Trigger API related testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  DumpDebug1("Set/Get MeasureMethod API's");
  // Test serial before parallel due to cache default state and ending up back in the default state
  std::vector<MEASURE_METHOD> const values { MEASURE_SERIAL, MEASURE_PARALLEL };
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    VI.SetMeasureMethod(*itr);
    CHECK_EQUAL(*itr, VI.GetMeasureMethod());
  }

  // Test SetInvalidMeasureValue here to validate effects on results from ReadXxx
  DumpDebug1ML("SetInvalidMeasureValue");
  FloatM1D finvalid(pins.GetNumPins(), UTL_FAIL_VALUE);
  finvalid[firstSite][0]= -9999.9;
  VI.SetInvalidMeasureValue(pins, finvalid);
  DumpDebug1ML("GetInvalidMeasureValue");
  CHECK_CLOSE(finvalid, VI.GetInvalidMeasureValue(pins), 1e-10);

  DumpDebug1ML("SetMeasureVRange");
  FloatM1D fvalue(pins.GetNumPins(), DPS1_MEASURE_VRANGE_4V);
  fvalue[firstSite][0] = DPS1_MEASURE_VRANGE_MIN;
  fvalue[firstSite][1] = DPS1_MEASURE_VRANGE_4V - DPS1_DOUBLE_LSB;
  fvalue[(SITE)(firstSite+1)][1] = DPS1_MEASURE_VRANGE_4V + DPS1_DOUBLE_LSB;
  FloatM1D fvalueM1Dexp(pins.GetNumPins(), DPS1_MEASURE_VRANGE_4V);
  fvalueM1Dexp[(SITE)(firstSite+1)][1] = DPS1_MEASURE_VRANGE_DEF;
  VI.SetMeasureVRange(pins, fvalue);
  DumpDebug1ML("GetMeasureVRange");
  CHECK_EQUAL(fvalueM1Dexp, VI.GetMeasureVRange(pins));
  VI.SetMeasureVRange(pins, DPS1_MEASURE_VRANGE_DEF);
  CHECK_EQUAL(DPS1_MEASURE_VRANGE_DEF, VI.GetMeasureVRange(pins));
  // TODO - Should DPS1_MEASURE_VRANGE_MAX+DPS1_DOUBLE_LSB be a negative test or a positive test with result of DPS1_MEASURE_VRANGE_MAX?

  int const pdxLast(pins.GetNumPins() - 1); // dps16 compa pins
  struct SetMeasureIRangeConditions {
	  double const testVal;
	  double const delta;
	  double const expectDps1;
	  double const expectDps16;
  } tmir[] = {
	// testVal delta            expectDps1; expectDps16
	{  0.0,    0.0,              20e-6,     200e-6 },
	{  20e-6,  0.0,              20e-6,     200e-6 },
	{  20e-6,  DPS1_DOUBLE_LSB, 200e-6,     200e-6 },
	{  200e-6, 0.0,             200e-6,     200e-6 },
	{  200e-6, DPS1_DOUBLE_LSB,   2e-3,       2e-3 },
	{  2e-3,   0.0,               2e-3,       2e-3 },
	{  2e-3,   DPS1_DOUBLE_LSB,  20e-3,     200e-3 },
	{  20e-3,  0.0,              20e-3,     200e-3 },
	{  20e-3,  DPS1_DOUBLE_LSB, 200e-3,     200e-3 },
	{  200e-3, 0.0,             200e-3,     200e-3 },
	{  200e-3, DPS1_DOUBLE_LSB,   2.0,        2.0  },
  };
  int const num_tmir = sizeof(tmir) / sizeof(struct SetMeasureIRangeConditions);
  DumpDebug1ML("SetMeasureIRange");
  for ( int idx(0); idx < num_tmir; ++idx ) {
    fvalue = (tmir[idx].testVal * gangMultiplier) + tmir[idx].delta;
    if ( isDebug() )
      std::cout << "  MIRange Test @ " << fvalue[firstSite][0] << " delta=" << tmir[idx].delta << std::endl;
    fvalueM1Dexp = tmir[idx].expectDps1;
    fvalueM1Dexp[firstSite][pdxLast] = tmir[idx].expectDps16;
    fvalueM1Dexp[(SITE)(firstSite+1)][pdxLast] = tmir[idx].expectDps16;
    VI.SetMeasureIRange(pins, fvalue);
    //DumpDebug1ML("GetMeasureIRange");
    CHECK_EQUAL(fvalueM1Dexp * gangMultiplier, VI.GetMeasureIRange(pins));
  }
  double fval = (DPS1_MEASURE_IRANGE_DEF * gangMultiplier) + DPS1_DOUBLE_LSB;
  if ( isDebug() )
    std::cout << "  MIRange Test @ " << fval << " delta=" << DPS1_DOUBLE_LSB << std::endl;
  VI.SetMeasureIRange(pinsDps1, fval);
  fval = DPS1_MEASURE_IRANGE_MAX * gangMultiplier;
  CHECK_EQUAL(fval, VI.GetMeasureIRange(pinsDps1));
  if ( isDebug() )
    std::cout << "  MIRange Test @ " << fval << std::endl;
  VI.SetMeasureIRange(pinsDps1, fval);
  CHECK_EQUAL(fval, VI.GetMeasureIRange(pinsDps1));
  fval = DPS1_MEASURE_IRANGE_DEF * gangMultiplier;
  if ( isDebug() )
    std::cout << "  MIRange Test @ " << fval << std::endl;
  VI.SetMeasureIRange(pins, fval);
  CHECK_EQUAL(fval, VI.GetMeasureIRange(pins));

  DumpDebug1ML("SetMeasureSamples");
  UnsignedM1D ivalue(pins.GetNumPins(), 1);
  ivalue[firstSite] = 16;
  ivalue.SetValue(pdxLast, 16); // dps16 compa pins
  VI.SetMeasureSamples(pins[0], ivalue[0]); // set per segment
  VI.SetMeasureSamples(pins[pdxLast], ivalue[pdxLast]); // set per segment
  DumpDebug1ML("GetMeasureSamples");
  CHECK_EQUAL(ivalue, VI.GetMeasureSamples(pins));

  DumpDebug1ML("SetSamplesAverageCount");
  VI.SetSamplesAverageCount(pins[0], ivalue[0]); // set per segment
  VI.SetSamplesAverageCount(pins[pdxLast], ivalue[pdxLast]); // set per segment
  DumpDebug1ML("GetSamplesAverageCount");
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_EQUAL(ivalue[0], VI.GetSamplesAverageCount(pins[0]));  // GCOV test PinM form

  DumpDebug1ML("SetMeasureDelay");
  fvalue[firstSite] = 22e-6;
  fvalue[(SITE)(firstSite+1)] = 11e-6;
  fvalue.SetValue(pdxLast, 15e-6); // dps16 compa pins
  fvalueM1Dexp = fvalue;
  fvalueM1Dexp.SetValue(pdxLast, 20e-6);  // dps16 behavior for non-integral period resolution values is to round to the nearest 10us period resolution value
  VI.SetMeasureDelay(pins[0], fvalue[0]); // set per segment
  VI.SetMeasureDelay(pins[pdxLast], fvalue[pdxLast]); // set per segment
  DumpDebug1ML("GetMeasureDelay");
  CHECK_EQUAL(fvalueM1Dexp, VI.GetMeasureDelay(pins));
  VI.SetMeasureDelay(pinsDps1, DPS1_MEASURE_SAMPLE_PERIOD_DEF); // set per segment
  VI.SetMeasureDelay(pinsDps16Compa, DPS16_MEASURE_SAMPLE_PERIOD_DEF); // set per segment
  CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1));
  CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa));

  // Testing Measure action following valid VI Measure models
  UnsignedM isamples(300); // hw sampling, sw avg
  isamples[firstSite] = 10; // hw avg
  DumpDebug1ML("MeasureVAverage");
  VI.SetMeasureSamples(pinsDps1, isamples);
  VI.SetMeasureSamples(pinsDps16Compa, isamples[firstSite]);
  FloatM1D fresult1D(pins.GetNumPins(), -1.0);
  VI.MeasureVAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins[0]));  // GCOV test PinM form
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins[0]));  // GCOV test PinM form
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(isamples[firstSite], VI.GetMeasureSamples(pinsDps16Compa));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

  DumpDebug1ML("MeasureIAverage");
  VI.MeasureIAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(isamples[firstSite], VI.GetMeasureSamples(pinsDps16Compa));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

  DumpDebug1ML("MeasureVSamples");
  // retrieve 12 samples, with numsamples (SITE1 10, SITE2 200)
  UnsignedM vsamples(300); // hw sampling, sw avg
  vsamples[firstSite] = 10; // hw avg
  vsamples[(SITE)(firstSite+1)] = 200; // hw avg
  VI.SetMeasureSamples(pinsDps1, vsamples);
  VI.SetMeasureSamples(pinsDps16Compa, vsamples[(SITE)(firstSite+1)]);
  FloatM2D fresult2D(pins.GetNumPins(), 12, -1.0);
  VI.MeasureVSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
  FloatM2D fresult2Dexp(pins.GetNumPins(), 12, 0.0);
  FloatM fresultPadded(0.0);
  fresultPadded[firstSite] = UTL_FAIL_VALUE; // SITE1 padded, SITE2 non-padded
  for (int pdx(0); pdx < fresult2D.GetSize(2) - 1; ++pdx) {
		//cout << "fresult2Dexp.SetValue(pdx, 10, fresultPadded)" << endl;
		//cout << "fresult2Dexp.SetValue(pdx, 11, fresultPadded)" << endl;
    fresult2Dexp.SetValue(pdx, 10, fresultPadded);
    fresult2Dexp.SetValue(pdx, 11, fresultPadded);
  }
  fresultPadded[firstSite] = finvalid[firstSite][0]; // SITE1 padded, SITE2 non-padded
  fresult2Dexp.SetValue(0, 10, fresultPadded);
  fresult2Dexp.SetValue(0, 11, fresultPadded);
  DumpCapture(fresult2D, fresult2Dexp);
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
  CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
  CHECK_EQUAL(vsamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(vsamples[(SITE)(firstSite+1)], VI.GetMeasureSamples(pinsDps16Compa));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

  {
  DumpDebug1ML("MeasureISamples");
  // retrieve 6 samples, with numsamples (SITE1 4, SITE2 20)
  UnsignedM isamples(300); // hw sampling, sw avg
  isamples[firstSite] = 4; // hw avg
  isamples[(SITE)(firstSite+1)] = 20; // hw avg
  VI.SetMeasureSamples(pinsDps1, isamples);
  VI.SetMeasureSamples(pinsDps16Compa, isamples[(SITE)(firstSite+1)]);
  FloatM2D fresult2D(pins.GetNumPins(), 6, -1.0);
  VI.MeasureISamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
  FloatM2D fresult2Dexp(pins.GetNumPins(), 6, 0.0);
  FloatM fresultPadded(0.0);
  fresultPadded[firstSite] = UTL_FAIL_VALUE; // SITE1 padded, SITE2 non-padded
  for (int pdx(0); pdx < fresult2D.GetSize(2) - 1; ++pdx) {
    fresult2Dexp.SetValue(pdx, 4, fresultPadded);
    fresult2Dexp.SetValue(pdx, 5, fresultPadded);
  }
  fresultPadded[firstSite] = finvalid[firstSite][0]; // SITE1 padded, SITE2 non-padded
  fresult2Dexp.SetValue(0, 4, fresultPadded);
  fresult2Dexp.SetValue(0, 5, fresultPadded);
  DumpCapture(fresult2D, fresult2Dexp);
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
  CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(isamples[(SITE)(firstSite+1)], VI.GetMeasureSamples(pinsDps16Compa));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  }

  {
  DumpDebug1ML("StartMeasure average atomic cpu trigger");
  UnsignedM isamples(100); // hw avg
  isamples[firstSite] = 4; // hw avg
  isamples[(SITE)(firstSite+1)] = 20; // hw avg
  // The DPS16 compatible pin is defined (in the adapterboard) as 2 sites on a
  // single board.  The DPS1 / DPS16 hardware requires all channels on the
  // board to have the same sample size.
  VI.SetMeasureSamples(pinsDps1, isamples);
  VI.SetMeasureSamples(pinsDps16Compa, isamples[(SITE)(firstSite+1)]);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
  CHECK_EQUAL(false, VI.Wait(pins));  // should not timeout in sim.
  DumpDebug1ML("ReadMeasureCount");
  UnsignedM1D iresult1D(pins.GetNumPins(), 0);
  VI.ReadMeasureCount(pins, iresult1D, static_cast<UnsignedM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : 1, iresult1D);
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  DumpDebug1ML("ReadMeasureGanged");
  FloatM fresult(-1.0);
  VI.ReadMeasureGanged(pins, fresult, UTL_VOID); // code only in generic vi.cpp
  CHECK_EQUAL(0.0, fresult);
  // FloatM2D xtor args:  (dim2 = NumPins, dim1 = 4, initial value).  Set dim1
  // to be smaller than the programmed # of samples, and the SV will resize
  // the array as necessary.  If you declare the array too large, then the
  // unused elements will cause a bogus CHECK_CLOSE failure.
  FloatM2D fresult2D(pins.GetNumPins(), 4, -1.0);
  FloatM2D fresult2Dexp(pins.GetNumPins(), 4, UTL_FAIL_VALUE);
  fresult2Dexp[firstSite][0] = finvalid[firstSite][0];
  // For ReadMeasureSamples() used when VI_MEASURE_AVERAGE was performed, the first sample for each pin will be the average reported for the pin by ReadMeasureAverage.
  // The remaining samples will be the Measure Invalid value.
  for ( int pdx(0); pdx < pins.GetNumPins(); ++pdx ) {
    fresult2Dexp[firstSite][pdx][0] = fresult1D[firstSite][pdx];
    fresult2Dexp[(SITE)(firstSite+1)][pdx][0] = fresult1D[(SITE)(firstSite+1)][pdx];
  }
  DumpDebug1ML("ReadMeasureSamples");
  VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  //CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(isamples[(SITE)(firstSite+1)], VI.GetMeasureSamples(pinsDps16Compa));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  // DPS1 has a smaller minimum sample period than DPS16, so this must also be
  // tested as a separate pin group.
  CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1));
  CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa));

  DumpDebug1ML("StartMeasure samples atomic cpu trigger");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pins, iresult1D, static_cast<UnsignedM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : isamples, iresult1D);
  DumpDebug1ML("ReadMeasureSamples");
  VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(0.0, fresult2D, 1e-10);
  DumpDebug1ML("ReadMeasureAverage");
  fresult1D = -1.0;
  VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(isamples[(SITE)(firstSite+1)], VI.GetMeasureSamples(pinsDps16Compa));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1));
  CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa));
  }

  {
  UnsignedM1D iresult1D(pinsDps1.GetNumPins(), 0);
  FloatM1D fresult1D(pinsDps1.GetNumPins(), -1.0);
  VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_START, "Sync1");
  SYS.ConnectSyncRef(pinsTrig, "Sync1");

  DumpDebug1ML("StartMeasure average trigger start");
  VI.SetMeasureSamples(pinsDps1, DPS1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pinsDps1));
  FloatM fdelay(20e-6);
  fdelay[firstSite] = 10e-6;
  VI.StartMeasure(pinsDps1, VI_MEASURE_V, VI_MEASURE_AVERAGE, DPS1_FORCEV_MAX, isamples, fdelay);
  SYS.GenerateTrigger(pinsTrig);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pinsDps1, iresult1D, static_cast<UnsignedM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : 1, iresult1D);
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pinsDps1, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  DumpDebug1ML("ReadMeasureSamples");
  // FloatM2D xtor args:  (dim2 = NumPins, dim1 = 4, initial value).  Set dim1
  // to be smaller than the programmed # of samples, and the SV will resize
  // the array as necessary.  If you declare the array too large, then the
  // unused elements will cause a bogus CHECK_CLOSE failure.
  FloatM2D fresult2D(pinsDps1.GetNumPins(), 4, -1.0);
  FloatM2D fresult2Dexp(pinsDps1.GetNumPins(), 4, UTL_FAIL_VALUE);
  fresult2Dexp[firstSite][0] = finvalid[firstSite][0];
  // For ReadMeasureSamples() used when VI_MEASURE_AVERAGE was performed, the first sample for each pin will be the average reported for the pin by ReadMeasureAverage.
  // The remaining samples will be the Measure Invalid value.
  for ( int pdx(0); pdx < pinsDps1.GetNumPins(); ++pdx ) {
    fresult2Dexp[firstSite][pdx][0] = fresult1D[firstSite][pdx];
    fresult2Dexp[(SITE)(firstSite+1)][pdx][0] = fresult1D[(SITE)(firstSite+1)][pdx];
  }
  VI.ReadMeasureSamples(pinsDps1, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsDps1));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pinsDps1), 1e-10);

  DumpDebug1ML("StartMeasure samples trigger start");
  VI.SetMeasureSamples(pinsDps1, DPS1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pinsDps1));
  VI.SetMeasureDelay(pinsDps1, DPS1_MEASURE_SAMPLE_PERIOD_DEF);
  CHECK_CLOSE(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1), 1e-10);
  VI.StartMeasure(pinsDps1, VI_MEASURE_V, VI_MEASURE_SAMPLES, DPS1_FORCEV_MAX, isamples, fdelay);
  SYS.GenerateTrigger(pinsTrig);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pinsDps1, iresult1D, static_cast<UnsignedM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : isamples, iresult1D);
  DumpDebug1ML("ReadMeasureSamples");
  VI.ReadMeasureSamples(pinsDps1, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(0.0, fresult2D, 1e-10);
  DumpDebug1ML("ReadMeasureAverage");
  fresult1D = -1.0;
  VI.ReadMeasureAverage(pinsDps1, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps1));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pinsDps1), 1e-10);

  VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_STEP, "Sync1");

  DumpDebug1ML("StartMeasure average trigger step");
  VI.SetMeasureSamples(pinsDps1, DPS1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pinsDps1));
  VI.SetSamplesAverageCount(pinsDps1, DPS1_MEASURE_AVGCOUNT_MIN); // set per segment
  CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pinsDps1));
  VI.SetMeasureDelay(pinsDps1, DPS1_MEASURE_SAMPLE_PERIOD_DEF);
  CHECK_CLOSE(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1), 1e-10);
  VI.StartMeasure(pinsDps1, VI_MEASURE_V, VI_MEASURE_AVERAGE, DPS1_FORCEV_MAX, isamples, fdelay, ivalue[0]);
  for (int idx(0); idx < isamples[(SITE)(firstSite+1)]; ++idx)
    SYS.GenerateTrigger(pinsTrig);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pinsDps1, iresult1D, static_cast<UnsignedM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : 1, iresult1D);
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pinsDps1, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  DumpDebug1ML("ReadMeasureSamples");
  // For ReadMeasureSamples() used when VI_MEASURE_AVERAGE was performed, the first sample for each pin will be the average reported for the pin by ReadMeasureAverage.
  // The remaining samples will be the Measure Invalid value.
  VI.ReadMeasureSamples(pinsDps1, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinsDps1));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(ivalue[0], VI.GetSamplesAverageCount(pinsDps1));
  CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pinsDps1), 1e-10);

  DumpDebug1ML("StartMeasure samples trigger step");
  VI.SetMeasureSamples(pinsDps1, DPS1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pinsDps1));
  VI.SetSamplesAverageCount(pinsDps1, DPS1_MEASURE_AVGCOUNT_MIN); // set per segment
  CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pinsDps1));
  VI.SetMeasureDelay(pinsDps1, DPS1_MEASURE_SAMPLE_PERIOD_DEF);
  CHECK_CLOSE(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1), 1e-10);
  VI.StartMeasure(pinsDps1, VI_MEASURE_V, VI_MEASURE_SAMPLES, DPS1_FORCEV_MAX, isamples, fdelay, ivalue[0]);
  for (int idx(0); idx < isamples[(SITE)(firstSite+1)]; ++idx)
    SYS.GenerateTrigger(pinsTrig);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pinsDps1, iresult1D, static_cast<UnsignedM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : isamples, iresult1D);
  DumpDebug1ML("ReadMeasureSamples");
  VI.ReadMeasureSamples(pinsDps1, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(0.0, fresult2D, 1e-10);
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pinsDps1, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinsDps1));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pinsDps1));
  CHECK_EQUAL(ivalue[0], VI.GetSamplesAverageCount(pinsDps1));
  CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pinsDps1), 1e-10);
  SYS.DisconnectSyncRef(pinsTrig);

  DumpDebug1ML("Start Measurement DPS16 pins");
  VI.StartMeasure(pinsDps16Compa, VI_MEASURE_I, VI_MEASURE_AVERAGE);
  }

  DumpDebug1ML("ClearMeasurements");
  UnsignedM1D iresult1D(pins.GetNumPins(), 0);
  VI.ClearMeasurements(pins);
  VI.ReadMeasureCount(pins, iresult1D, static_cast<UnsignedM>(UTL_VOID));
  CHECK_EQUAL(0, iresult1D);

  // Confirm ClearMeasurements did not change the external trigger setup state
  CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
  CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_STEP));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_START));

  // Test each measure filter selection (starts from default filter state, leaves the filter in a non-default state)
  DumpDebug1ML("SetMeasureFilter");
  CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
  CHECK_CLOSE(DPS1_MEASURE_FILTER_FREQ_DEF, VI.GetMeasureFilterFrequency(pins), DPS1_MEASURE_FILTER_FREQ_TOLERANCE);

  struct SetMeasureFilterConditions {
	  VIFilterTypeS const set_type;
	  double        const set_freq;
	  VIFilterTypeS const expect_type;
	  double        const expect_freq;
  } tmf[] = {
	// Set Type           Freq;                                                    Expect Type         Freq
	{ VI_FILTER_LOW_PASS, 0.0,                                                     VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco },
	{ VI_FILTER_BYPASS,   0.0,                                                     VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco-DPS1_MEASURE_FILTER_FREQ_TOLERANCE, VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco,                                    VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco },
	{ VI_FILTER_BYPASS,   DPS1_SLOW_FILTER_Fco,                                    VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco+DPS1_MEASURE_FILTER_FREQ_TOLERANCE, VI_FILTER_LOW_PASS, DPS1_MED_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DPS1_MED_FILTER_Fco-DPS1_MEASURE_FILTER_FREQ_TOLERANCE,  VI_FILTER_LOW_PASS, DPS1_MED_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DPS1_MED_FILTER_Fco,                                     VI_FILTER_LOW_PASS, DPS1_MED_FILTER_Fco },
	{ VI_FILTER_BYPASS,   DPS1_MED_FILTER_Fco,                                     VI_FILTER_LOW_PASS, DPS1_MED_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DPS1_MED_FILTER_Fco+DPS1_MEASURE_FILTER_FREQ_TOLERANCE,  VI_FILTER_LOW_PASS, DPS1_FAST_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DPS1_FAST_FILTER_Fco-DPS1_MEASURE_FILTER_FREQ_TOLERANCE, VI_FILTER_LOW_PASS, DPS1_FAST_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DPS1_FAST_FILTER_Fco,                                    VI_FILTER_LOW_PASS, DPS1_FAST_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DPS1_FAST_FILTER_Fco+DPS1_MEASURE_FILTER_FREQ_TOLERANCE, VI_FILTER_LOW_PASS, DPS1_BYPASS_FILTER_Fco },
	{ VI_FILTER_LOW_PASS, DBL_MAX,                                                 VI_FILTER_LOW_PASS, DPS1_BYPASS_FILTER_Fco },
	{ VI_FILTER_BYPASS,   DBL_MAX,                                                 VI_FILTER_LOW_PASS, DPS1_BYPASS_FILTER_Fco },
  };
  int const num_tmf = sizeof(tmf) / sizeof(struct SetMeasureFilterConditions);
  int const tmf_test[num_tmf] = { 0, 9, 1, 10, 5, 2, 6, 11, 3, 12, 7, 13, 8, 14, 4 }; // testing order results in a different state from previous measure filter state

  for (int idx(0); idx < num_tmf; ++idx) {
    //  std::cout << "  Test " << tmf_test[idx] << std::endl;
    VI.SetMeasureFilter(pins, tmf[tmf_test[idx]].set_type, tmf[tmf_test[idx]].set_freq);
    CHECK_EQUAL(tmf[tmf_test[idx]].expect_type, VI.GetMeasureFilterType(pins));
    CHECK_CLOSE(tmf[tmf_test[idx]].expect_freq, VI.GetMeasureFilterFrequency(pins), DPS1_MEASURE_FILTER_FREQ_TOLERANCE);
  }

  DumpDebug1ML("InitializeMeasure");
  // Setup up an armed measurement that uses non-default measurement attributes
  VI.SetInvalidMeasureValue(pins, -9999.9);
  VI.SetMeasureDelay(pins, 20.0e-6); // set per segment
  //VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco);  // inherited state from prior test
  VI.SetMeasureIRange(pins, 100.0e-3 * gangMultiplier);
  VI.SetMeasureMethod(MEASURE_SERIAL); // set per segment
  VI.SetMeasureSamples(pins, 20); // set per segment
  VI.SetMeasureVRange(pins, 3.0);
  VI.SetSamplesAverageCount(pins, 10); // set per segment
  VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_STEP, "Sync1"); // set per segment
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

  VI.InitializeMeasure(pins);
  CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
  CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1));
  CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa));
  CHECK_EQUAL(DPS1_MEASURE_FILTER_FREQ_DEF, VI.GetMeasureFilterFrequency(pins));
  CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
  CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));
  CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
  CHECK_EQUAL(DPS1_MEASURE_VRANGE_DEF, VI.GetMeasureVRange(pins));
  CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pins));

  // The VI.InitializeMeasure() should not change the external trigger properties
  CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
  CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_STEP));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_START));

  // Now clear the external trigger measurement setup
  VI.DisconnectMeasureTrigger(pinsDps1, VI_TRIGGER_STEP);
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_STEP));

  {
  DumpDebug1ML("StartMeasure Iaverage cpu trigger and abort");
  FloatM mirange(2 mA * gangMultiplier);  // this needs to be either the 2mA or 200uA range for improving GCOV results
  UnsignedM samples(DPS1_MEASURE_AVGCOUNT_MAX);
  FloatM period(DPS16_MEASURE_SAMPLE_PERIOD_MAX);
  VI.StartMeasure(pinsDps16Compa, VI_MEASURE_I, VI_MEASURE_AVERAGE, mirange, samples, period);  // non-atomic version for measure current with current range for improving GCOV results
  VI.InitializeMeasure(pinsDps16Compa);
  }

#ifdef ENABLE_SEQ_TESTING
  // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
  // - Same as above except for MeasureIAverage, MeasureISamples, MeasureVAverage, MeasureVSamples,
  //                            ReadMeasureCount, ReadMeasureGanged, ReadMeasureAverage, ReadMeasureSamples
  DumpDebug1("SEQ recording Measure API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_MeasureTest");
  {
    DumpDebug1("Set/Get MeasureMethod API's");
    // Test serial before parallel due to cache default state and ending up back in the default state
    std::vector<MEASURE_METHOD> const values { MEASURE_SERIAL, MEASURE_PARALLEL };
    for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
      VI.SetMeasureMethod(*itr);
      CHECK_EQUAL(*itr, VI.GetMeasureMethod());
    }

    // Test SetInvalidMeasureValue here to validate effects on results from ReadXxx
    DumpDebug1ML("SetInvalidMeasureValue");
    FloatM1D finvalid(pins.GetNumPins(), UTL_FAIL_VALUE);
    finvalid[firstSite][0]= -9999.9;
    VI.SetInvalidMeasureValue(pins, finvalid);
    DumpDebug1ML("GetInvalidMeasureValue");
    CHECK_CLOSE(finvalid, VI.GetInvalidMeasureValue(pins), 1e-10);

    DumpDebug1ML("SetMeasureVRange");
    FloatM1D fvalue(pins.GetNumPins(), DPS1_MEASURE_VRANGE_4V);
    fvalue[firstSite][0] = DPS1_MEASURE_VRANGE_MIN;
    fvalue[firstSite][1] = DPS1_MEASURE_VRANGE_4V - DPS1_DOUBLE_LSB;
    fvalue[(SITE)(firstSite+1)][1] = DPS1_MEASURE_VRANGE_4V + DPS1_DOUBLE_LSB;
    FloatM1D fvalueM1Dexp(pins.GetNumPins(), DPS1_MEASURE_VRANGE_4V);
    fvalueM1Dexp[(SITE)(firstSite+1)][1] = DPS1_MEASURE_VRANGE_DEF;
    VI.SetMeasureVRange(pins, fvalue);
    DumpDebug1ML("GetMeasureVRange");
    CHECK_EQUAL(fvalueM1Dexp, VI.GetMeasureVRange(pins));
    VI.SetMeasureVRange(pins, DPS1_MEASURE_VRANGE_DEF);
    CHECK_EQUAL(DPS1_MEASURE_VRANGE_DEF, VI.GetMeasureVRange(pins));
    // TODO - Should DPS1_MEASURE_VRANGE_MAX+DPS1_DOUBLE_LSB be a negative test or a positive test with result of DPS1_MEASURE_VRANGE_MAX?

    int const pdxLast(pins.GetNumPins() - 1); // dps16 compa pins
    struct SetMeasureIRangeConditions {
  	  double const testVal;
  	  double const delta;
  	  double const expectDps1;
  	  double const expectDps16;
    } tmir[] = {
  	// testVal delta            expectDps1; expectDps16
  	{  0.0,    0.0,              20e-6,     200e-6 },
  	{  20e-6,  0.0,              20e-6,     200e-6 },
  	{  20e-6,  DPS1_DOUBLE_LSB, 200e-6,     200e-6 },
  	{  200e-6, 0.0,             200e-6,     200e-6 },
  	{  200e-6, DPS1_DOUBLE_LSB,   2e-3,       2e-3 },
  	{  2e-3,   0.0,               2e-3,       2e-3 },
  	{  2e-3,   DPS1_DOUBLE_LSB,  20e-3,     200e-3 },
  	{  20e-3,  0.0,              20e-3,     200e-3 },
  	{  20e-3,  DPS1_DOUBLE_LSB, 200e-3,     200e-3 },
  	{  200e-3, 0.0,             200e-3,     200e-3 },
  	{  200e-3, DPS1_DOUBLE_LSB,   2.0,        2.0  },
    };
    int const num_tmir = sizeof(tmir) / sizeof(struct SetMeasureIRangeConditions);
    DumpDebug1ML("SetMeasureIRange");
    for ( int idx(0); idx < num_tmir; ++idx ) {
      fvalue = (tmir[idx].testVal * gangMultiplier) + tmir[idx].delta;
      if ( isDebug() )
        std::cout << "  MIRange Test @ " << fvalue[firstSite][0] << " delta=" << tmir[idx].delta << std::endl;
      fvalueM1Dexp = tmir[idx].expectDps1;
      fvalueM1Dexp[firstSite][pdxLast] = tmir[idx].expectDps16;
      fvalueM1Dexp[(SITE)(firstSite+1)][pdxLast] = tmir[idx].expectDps16;
      VI.SetMeasureIRange(pins, fvalue);
      //DumpDebug1ML("GetMeasureIRange");
      CHECK_EQUAL(fvalueM1Dexp * gangMultiplier, VI.GetMeasureIRange(pins));
    }
    double fval = (DPS1_MEASURE_IRANGE_DEF * gangMultiplier) + DPS1_DOUBLE_LSB;
    if ( isDebug() )
      std::cout << "  MIRange Test @ " << fval << " delta=" << DPS1_DOUBLE_LSB << std::endl;
    VI.SetMeasureIRange(pinsDps1, fval);
    fval = DPS1_MEASURE_IRANGE_MAX * gangMultiplier;
    CHECK_EQUAL(fval, VI.GetMeasureIRange(pinsDps1));
    if ( isDebug() )
      std::cout << "  MIRange Test @ " << fval << std::endl;
    VI.SetMeasureIRange(pinsDps1, fval);
    CHECK_EQUAL(fval, VI.GetMeasureIRange(pinsDps1));
    fval = DPS1_MEASURE_IRANGE_DEF * gangMultiplier;
    if ( isDebug() )
      std::cout << "  MIRange Test @ " << fval << std::endl;
    VI.SetMeasureIRange(pins, fval);
    CHECK_EQUAL(fval, VI.GetMeasureIRange(pins));

    DumpDebug1ML("SetMeasureSamples");
    UnsignedM1D ivalue(pins.GetNumPins(), 1);
    ivalue[firstSite] = 16;
    ivalue.SetValue(pdxLast, 16); // dps16 compa pins
    VI.SetMeasureSamples(pins[0], ivalue[0]); // set per segment
    VI.SetMeasureSamples(pins[pdxLast], ivalue[pdxLast]); // set per segment
    DumpDebug1ML("GetMeasureSamples");
    CHECK_EQUAL(ivalue, VI.GetMeasureSamples(pins));

    DumpDebug1ML("SetSamplesAverageCount");
    VI.SetSamplesAverageCount(pins[0], ivalue[0]); // set per segment
    VI.SetSamplesAverageCount(pins[pdxLast], ivalue[pdxLast]); // set per segment
    DumpDebug1ML("GetSamplesAverageCount");
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
    CHECK_EQUAL(ivalue[0], VI.GetSamplesAverageCount(pins[0]));  // GCOV test PinM form

    DumpDebug1ML("SetMeasureDelay");
    fvalue[firstSite] = 22e-6;
    fvalue[(SITE)(firstSite+1)] = 11e-6;
    fvalue.SetValue(pdxLast, 15e-6); // dps16 compa pins
    fvalueM1Dexp = fvalue;
    fvalueM1Dexp.SetValue(pdxLast, 20e-6);  // dps16 behavior for non-integral period resolution values is to round to the nearest 10us period resolution value
    VI.SetMeasureDelay(pins[0], fvalue[0]); // set per segment
    VI.SetMeasureDelay(pins[pdxLast], fvalue[pdxLast]); // set per segment
    DumpDebug1ML("GetMeasureDelay");
    CHECK_EQUAL(fvalueM1Dexp, VI.GetMeasureDelay(pins));
    VI.SetMeasureDelay(pinsDps1, DPS1_MEASURE_SAMPLE_PERIOD_DEF); // set per segment
    VI.SetMeasureDelay(pinsDps16Compa, DPS16_MEASURE_SAMPLE_PERIOD_DEF); // set per segment
    CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1));
    CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa));

    // Test each measure filter selection (starts from default filter state, leaves the filter in a non-default state)
    DumpDebug1ML("SetMeasureFilter");
    CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
    CHECK_CLOSE(DPS1_MEASURE_FILTER_FREQ_DEF, VI.GetMeasureFilterFrequency(pins), DPS1_MEASURE_FILTER_FREQ_TOLERANCE);

    for (int idx(0); idx < num_tmf; ++idx) {
      //  std::cout << "  Test " << tmf_test[idx] << std::endl;
      VI.SetMeasureFilter(pins, tmf[tmf_test[idx]].set_type, tmf[tmf_test[idx]].set_freq);
      CHECK_EQUAL(tmf[tmf_test[idx]].expect_type, VI.GetMeasureFilterType(pins));
      CHECK_CLOSE(tmf[tmf_test[idx]].expect_freq, VI.GetMeasureFilterFrequency(pins), DPS1_MEASURE_FILTER_FREQ_TOLERANCE);
    }

    DumpDebug1ML("Start Measurement DPS16 pins");
    VI.StartMeasure(pinsDps16Compa, VI_MEASURE_I, VI_MEASURE_AVERAGE);

    DumpDebug1ML("ClearMeasurements");
    VI.ClearMeasurements(pins);

    DumpDebug1ML("InitializeMeasure");
    // Setup up an armed measurement that uses non-default measurement attributes
    VI.SetInvalidMeasureValue(pins, -9999.9);
    VI.SetMeasureDelay(pins, 20.0e-6); // set per segment
    //VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco);  // inherited state from prior test
    VI.SetMeasureIRange(pins, 100.0e-3 * gangMultiplier);
    VI.SetMeasureMethod(MEASURE_SERIAL); // set per segment
    VI.SetMeasureSamples(pins, 20); // set per segment
    VI.SetMeasureVRange(pins, 3.0);
    VI.SetSamplesAverageCount(pins, 10); // set per segment
    VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_STEP, "Sync1"); // set per segment
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

    VI.InitializeMeasure(pins);
    CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
    CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1));
    CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa));
    CHECK_EQUAL(DPS1_MEASURE_FILTER_FREQ_DEF, VI.GetMeasureFilterFrequency(pins));
    CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_EQUAL(DPS1_MEASURE_VRANGE_DEF, VI.GetMeasureVRange(pins));
    CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pins));

    // Now clear the external trigger measurement setup
    VI.DisconnectMeasureTrigger(pinsDps1, VI_TRIGGER_STEP);
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_STEP));

    {
    DumpDebug1ML("StartMeasure Iaverage cpu trigger & abort");
    FloatM mirange(200 uA * gangMultiplier);  // this needs to be either the 2mA or 200uA range for improving GCOV results
    UnsignedM samples(DPS1_MEASURE_AVGCOUNT_MAX);
    FloatM period(DPS16_MEASURE_SAMPLE_PERIOD_MAX);
    VI.StartMeasure(pinsDps16Compa, VI_MEASURE_I, VI_MEASURE_AVERAGE, mirange, samples, period);  // non-atomic version for measure current with current range for improving GCOV results
    VI.InitializeMeasure(pinsDps16Compa);
    }
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start HH_VI_Seq_MeasureTest");
  SEQ.Start("HH_VI_Seq_MeasureTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("HH_VI_Seq_MeasureTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

#if Test_Compensation
TEST(Compensation)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Compensation");
    return;
  } else {
    DumpDebug0("Compensation");
  }

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");

  DumpDebug1ML("SetBandwidthV");
  DumpDebug1("Min VCLoad");
  VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, HH_VCLOAD_MIN);
  DumpDebug1ML("GetCompensationVType");
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins[0]));  // GCOV test PinM form
  DumpDebug1ML("GetCompensationVCload");
  CHECK_EQUAL(HH_VCLOAD_MIN, VI.GetCompensationVCload(pins));
  CHECK_EQUAL(HH_VCLOAD_DEF * gangMultiplier, VI.GetCompensationVCload(pins[0]));  // GCOV test PinM form

  DumpDebug1("Max VCLoad(DPS16)");
  VI.SetBandwidthV(pinsDps16Compa, VI_COMP_MIN_OVERSHOOT, DPS16_VCLOAD_MAX);
  CHECK_EQUAL(DPS16_VCLOAD_MAX, VI.GetCompensationVCload(pinsDps16Compa));
  DumpDebug1("Max VCLoad(DPS1)");
  VI.SetBandwidthV(pinsDps1, VI_COMP_MIN_OVERSHOOT, DPS1_VCLOAD_MAX);
  CHECK_EQUAL(DPS1_VCLOAD_MAX, VI.GetCompensationVCload(pinsDps1));

#if 0
  // TODO - Should SetDefaultBandwidth() change the VCLoad values back to their defaults?
  DumpDebug1ML("SetDefaultBandwidth");
  VI.SetDefaultBandwidth(pins);
  CHECK_EQUAL(HH_VCLOAD_DEF * gangMultiplier, VI.GetCompensationVCload(pins));
#endif

  // Restore compensation values back to defaults
  VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, HH_VCLOAD_DEF);
  CHECK_EQUAL(HH_VCLOAD_DEF * gangMultiplier, VI.GetCompensationVCload(pins));

#ifdef ENABLE_SEQ_TESTING
  // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
  // - Same as above
  DumpDebug1("SEQ recording Compensation API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_CompensationTest");
  {
    DumpDebug1ML("SetBandwidthV");
    DumpDebug1("Min VCLoad");
    VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, HH_VCLOAD_MIN);
    DumpDebug1ML("GetCompensationVType");
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins[0]));
    DumpDebug1ML("GetCompensationVCload");
    CHECK_EQUAL(HH_VCLOAD_MIN, VI.GetCompensationVCload(pins));
    CHECK_EQUAL(HH_VCLOAD_DEF * gangMultiplier, VI.GetCompensationVCload(pins[0]));

    DumpDebug1("Max VCLoad(DPS16)");
    VI.SetBandwidthV(pinsDps16Compa, VI_COMP_MIN_OVERSHOOT, DPS16_VCLOAD_MAX);
    CHECK_EQUAL(DPS16_VCLOAD_MAX, VI.GetCompensationVCload(pinsDps16Compa));
    DumpDebug1("Max VCLoad(DPS1)");
    VI.SetBandwidthV(pinsDps1, VI_COMP_MIN_OVERSHOOT, DPS1_VCLOAD_MAX);
    CHECK_EQUAL(DPS1_VCLOAD_MAX, VI.GetCompensationVCload(pinsDps1));

    // Restore compensation values back to defaults
    VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, HH_VCLOAD_DEF);
    CHECK_EQUAL(HH_VCLOAD_DEF * gangMultiplier, VI.GetCompensationVCload(pins));
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start HH_VI_Seq_CompensationTest");
  SEQ.Start("HH_VI_Seq_CompensationTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("HH_VI_Seq_CompensationTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

#if Test_Miscellaneous
TEST(Miscellaneous)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Miscellaneous");
    return;
  } else {
    DumpDebug0("Miscellaneous");
  }
  SITE firstSite = ActiveSites.Begin().GetValue();    
  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");

  DumpDebug1ML("Wait");
  CHECK_EQUAL(false, VI.Wait(pins));
  DumpDebug1ML("ReadAlarms");
  IntS alarmsToClear;
  CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins, alarmsToClear));
  alarmsToClear = ~alarmsToClear;
  CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins, alarmsToClear));
  DumpDebug1ML("ReadDutyCycleCredit");
  CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
  CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins[0]));
  DumpDebug1("Timeout Max");
  VI.SetTimeout(DPS1_TIMEOUT_MAX);
  CHECK_EQUAL(DPS1_TIMEOUT_MAX, VI.GetTimeout());
  DumpDebug1("Timeout Min");
  VI.SetTimeout(DPS1_TIMEOUT_MIN);
  CHECK_EQUAL(DPS1_TIMEOUT_MIN, VI.GetTimeout());
  // restore timeout value to its default
  VI.SetTimeout(DPS1_TIMEOUT_DEF);
  CHECK_EQUAL(DPS1_TIMEOUT_DEF, VI.GetTimeout());
  DumpDebug1ML("SetKelvinAlarmThreshold DPS16Compa");
  BoolM1D success;
  // Check all forms of SetKelvinAlarmThreshold() and GetKelvinAlarmThreshold()
  // Dps16Compa pins should report false for SetXxx (without an error report) and the default(Max) value from GetXxx
  success = VI.SetKelvinAlarmThreshold(pinsDps16Compa, DPS1_KELVIN_ALARM_THRESHOLD_MIN);
  CHECK_EQUAL(false, success);
  CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_DEF, VI.GetKelvinAlarmThreshold(pinsDps16Compa));
  DumpDebug1M("SetKelvinAlarmThreshold FloatM Min", pinsDps1[0]);
  FloatM expectM(DPS1_KELVIN_ALARM_THRESHOLD_MIN);
  FloatM thresholdM(DPS1_KELVIN_ALARM_THRESHOLD_MIN);
  BoolM thresholdChangedM = VI.SetKelvinAlarmThreshold(pinsDps1[0], thresholdM);
  CHECK_EQUAL(true, thresholdChangedM);
  CHECK_EQUAL(expectM, VI.GetKelvinAlarmThreshold(pinsDps1[0]));
  DumpDebug1ML("SetKelvinAlarmThreshold FloatM Mid");
  thresholdM = DPS1_KELVIN_ALARM_THRESHOLD_MAX / 2.0;
  //FloatM1D expectM1D(thresholdM);
  success = VI.SetKelvinAlarmThreshold(pinsDps1, thresholdM);
  CHECK_EQUAL(true, success);
  //CHECK_EQUAL(expectM1D, VI.GetKelvinAlarmThreshold(pinsDps1));
  CHECK_EQUAL(thresholdM, VI.GetKelvinAlarmThreshold(pinsDps1));
  DumpDebug1ML("SetKelvinAlarmThreshold Min");
  success = VI.SetKelvinAlarmThreshold(pinsDps1, DPS1_KELVIN_ALARM_THRESHOLD_MIN);
  CHECK_EQUAL(true, success);
  CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_MIN, VI.GetKelvinAlarmThreshold(pinsDps1));
  DumpDebug1ML("SetKelvinAlarmThreshold Max");
  FloatM1D thresholdM1D(pinsDps1.GetNumPins(), DPS1_KELVIN_ALARM_THRESHOLD_MAX * 2);
  thresholdM1D[firstSite][0] = DPS1_KELVIN_ALARM_THRESHOLD_MAX - DPS1_DOUBLE_LSB;
  thresholdM1D[firstSite][1] = DPS1_KELVIN_ALARM_THRESHOLD_MAX + DPS1_DOUBLE_LSB;
  thresholdM1D[(SITE)(firstSite+1)][0] = DPS1_KELVIN_ALARM_THRESHOLD_MAX;
  FloatM1D expectM1D(pinsDps1.GetNumPins(), DPS1_KELVIN_ALARM_THRESHOLD_MAX);
  expectM1D[firstSite][0] = thresholdM1D[firstSite][0];
  success = VI.SetKelvinAlarmThreshold(pinsDps1, thresholdM1D);
  CHECK_EQUAL(true, success);
  CHECK_EQUAL(expectM1D, VI.GetKelvinAlarmThreshold(pinsDps1));

#ifdef ENABLE_SEQ_TESTING
  // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
  // - Same as above except ReadAlarms
  DumpDebug1("SEQ recording Miscellaneous API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("HH_VI_Seq_MiscellaneousTest");
  {
    DumpDebug1ML("Wait");
    CHECK_EQUAL(false, VI.Wait(pins));
    DumpDebug1ML("ReadDutyCycleCredit");
    CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
    DumpDebug1("Timeout Max");
    VI.SetTimeout(DPS1_TIMEOUT_MAX);
    CHECK_EQUAL(DPS1_TIMEOUT_MAX, VI.GetTimeout());
    DumpDebug1("Timeout Min");
    VI.SetTimeout(DPS1_TIMEOUT_MIN);
    CHECK_EQUAL(DPS1_TIMEOUT_MIN, VI.GetTimeout());
    // restore timeout value to its default
    VI.SetTimeout(DPS1_TIMEOUT_DEF);
    CHECK_EQUAL(DPS1_TIMEOUT_DEF, VI.GetTimeout());
    DumpDebug1ML("SetKelvinAlarmThreshold DPS16Compa");
    BoolM1D success;
    // Check all forms of SetKelvinAlarmThreshold() and GetKelvinAlarmThreshold()
    // Dps16Compa pins should report false for SetXxx (without an error report) and the default(Max) value from GetXxx
    success = VI.SetKelvinAlarmThreshold(pinsDps16Compa, DPS1_KELVIN_ALARM_THRESHOLD_MIN);
    CHECK_EQUAL(false, success);
    CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_DEF, VI.GetKelvinAlarmThreshold(pinsDps16Compa));
    DumpDebug1M("SetKelvinAlarmThreshold FloatM Min", pinsDps1[0]);
    FloatM expectM(DPS1_KELVIN_ALARM_THRESHOLD_MIN);
    FloatM thresholdM(DPS1_KELVIN_ALARM_THRESHOLD_MIN);
    BoolM thresholdChangedM = VI.SetKelvinAlarmThreshold(pinsDps1[0], thresholdM);
    CHECK_EQUAL(true, thresholdChangedM);
    CHECK_EQUAL(expectM, VI.GetKelvinAlarmThreshold(pinsDps1[0]));
    DumpDebug1ML("SetKelvinAlarmThreshold FloatM Mid");
    thresholdM = DPS1_KELVIN_ALARM_THRESHOLD_MAX / 2.0;
    //FloatM1D expectM1D(thresholdM);
    success = VI.SetKelvinAlarmThreshold(pinsDps1, thresholdM);
    CHECK_EQUAL(true, success);
    //CHECK_EQUAL(expectM1D, VI.GetKelvinAlarmThreshold(pinsDps1));
    CHECK_EQUAL(thresholdM, VI.GetKelvinAlarmThreshold(pinsDps1));
    DumpDebug1ML("SetKelvinAlarmThreshold Min");
    success = VI.SetKelvinAlarmThreshold(pinsDps1, DPS1_KELVIN_ALARM_THRESHOLD_MIN);
    CHECK_EQUAL(true, success);
    CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_MIN, VI.GetKelvinAlarmThreshold(pinsDps1));
    DumpDebug1ML("SetKelvinAlarmThreshold Max");
    FloatM1D thresholdM1D(pinsDps1.GetNumPins(), DPS1_KELVIN_ALARM_THRESHOLD_MAX * 2);
    thresholdM1D[firstSite][0] = DPS1_KELVIN_ALARM_THRESHOLD_MAX - DPS1_DOUBLE_LSB;
    thresholdM1D[firstSite][1] = DPS1_KELVIN_ALARM_THRESHOLD_MAX + DPS1_DOUBLE_LSB;
    thresholdM1D[(SITE)(firstSite+1)][0] = DPS1_KELVIN_ALARM_THRESHOLD_MAX;
    FloatM1D expectM1D(pinsDps1.GetNumPins(), DPS1_KELVIN_ALARM_THRESHOLD_MAX);
    expectM1D[firstSite][0] = thresholdM1D[firstSite][0];
    success = VI.SetKelvinAlarmThreshold(pinsDps1, thresholdM1D);
    CHECK_EQUAL(true, success);
    CHECK_EQUAL(expectM1D, VI.GetKelvinAlarmThreshold(pinsDps1));
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start HH_VI_Seq_MiscellaneousTest");
  SEQ.Start("HH_VI_Seq_MiscellaneousTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("HH_VI_Seq_MiscellaneousTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

#if Test_Config
// Test Config API's after all the other API's that are needed for testing the config API's have been tested
//
// TODO - Test Force VRange value based on voltage constraint of DPS1 pins
//
TEST(Config)
{
  // run on simulator EUT only
  if ( !isSim() || (SYS.GetProgramFileName().Length() != 0) || (1 < gangMultiplier) ) {
    DumpDebug0("Skipping Config");
    return;
  } else {
    DumpDebug0("Config");
  }

  PinML pinsDps1Gang1("pgDps1Gang1");
  PinML pinsDps1Gang2("pgDps1Gang2");
  PinML pinsDps1Gang4("pgDps1Gang4");
  PinML pinsDps1Gang8("pgDps1Gang8");
  CHECK(pinsDps1Gang1.Valid());
  CHECK(pinsDps1Gang2.Valid());
  CHECK(pinsDps1Gang4.Valid());
  CHECK(pinsDps1Gang8.Valid());

  FloatM vmin(DPS1_FORCEV_MIN), vnom(DPS1_FORCEV_MAX_HI), vmax(DPS1_FORCEV_MAX);
  FloatM imin(DPS1_CLAMPI_SRC_MIN), inom(100.0e-3), inomRange(200.0e-3), imaxNoGang(DPS16_CLAMPI_SRC_MAX_USER), imax(DPS16_CONFIGI_MAX);  // inom should match pintype current constraint
  FloatM imaxGang1(DPS1_CLAMPI_SRC_MAX_USER * 1.0), imaxGang2(DPS1_CLAMPI_SRC_MAX_USER * 2.0), imaxGang4(DPS1_CLAMPI_SRC_MAX_USER * 4.0), imaxGang8(DPS1_CLAMPI_SRC_MAX_USER * 8.0);
  BoolM1D success;

  // Test switching between all ganging configurations
  // Test side effects of a ganging config (values of Config V & I, Force V Range, Src & Sink Clamps, Measure I Range, CompensationVCLoad)
  // Test that a pin already in the desired gang config is not changed by a request for a compatible gang config
  // Test that Force V Range is correct based on the change in gang/unganged state
  {
    // Starting condition of the dynamic gangable pins is unganged (aka independent aka GangBy1) and in their default state
    // Any gang request (SetConfig or SetConfigIndependent) that would result in no ganging change will behave as a No-Op
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang1[0]));  // GCOV test PinM form
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDps1Gang1[0]));  // GCOV test PinM form

    // Test with min voltage & current requested
    int gangFactor(1);
    DumpDebug1("Min");
    VI.SetConfig(pinsDps1Gang1, vmin, imin);
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang1));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangFactor, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangFactor, VI.GetClampImax(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangFactor, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(HH_VCLOAD_DEF * gangFactor, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang1));
    // Set non-standard values as precondition to testing no-op behavior of a request for a compatible gang config
    VI.ForceV(pinsDps1Gang1, 0.0, DPS1_FORCEV_MAX_HI);
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang1));
    VI.SetMeasureIRange(pinsDps1Gang1, inom * gangFactor);
    CHECK_EQUAL(inomRange * gangFactor, VI.GetMeasureIRange(pinsDps1Gang1));
    VI.SetClampsI(pinsDps1Gang1, DPS1_CLAMPI_SRC_MAX_USER * gangFactor);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang1)); // warning: returns user value, not hw promoted value
    VI.SetBandwidthV(pinsDps1Gang1, VI_COMP_MIN_OVERSHOOT, DPS1_VCLOAD_MAX * gangFactor);
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang1));
    DumpDebug1("Vmax & ImaxNoGang");
    VI.SetConfig(pinsDps1Gang1, vmax, imaxNoGang);
    // Confirm no-op behavior of the compatible gang config request
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang1));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangFactor, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang1));
    CHECK_EQUAL(inomRange * gangFactor, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang1));
    VI.SetConfig(pinsDps1Gang1, vmin, imin);
    // Confirm no-op behavior of the compatible gang config request
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang1));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangFactor, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang1)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(inomRange * gangFactor, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang1));

    VI.SetConfigIndependent(pinsDps1Gang1);  // This should act as a No-Op
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang1));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangFactor, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang1)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(inomRange * gangFactor, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang1));

    DumpDebug1("GangBy1");
    VI.SetConfig(pinsDps1Gang1, vnom, imaxGang1);  // This should act as a No-Op
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang1));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangFactor, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang1)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(inomRange * gangFactor, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang1));

    VI.SetConfigIndependent(pinsDps1Gang1);  // This should act as a No-Op
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang1));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang1)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(inomRange * gangFactor, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang1));

    // Test No-Op behavior of SetConfigIndependent() when pins are already independent
    VI.SetConfigIndependent(pinsDps1Gang1);  // This should act as a No-Op
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang1));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang1)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(inomRange * gangFactor, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang1));

    // Test switching between all ganging configurations
    DumpDebug1("GangBy2");
    gangFactor = 2;
    VI.ForceV(pinsDps1Gang2, 0.0, DPS1_FORCEV_MAX);
    VI.SetConfig(pinsDps1Gang2, vnom, imaxGang2);
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDps1Gang2));
    CHECK_EQUAL(imaxGang2, VI.GetConfigI(pinsDps1Gang2));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangFactor, VI.GetClampImin(pinsDps1Gang2));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangFactor, VI.GetClampImax(pinsDps1Gang2));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangFactor, VI.GetMeasureIRange(pinsDps1Gang2));
    CHECK_EQUAL(HH_VCLOAD_DEF * gangFactor, VI.GetCompensationVCload(pinsDps1Gang2));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang2));
    // Set non-standard values as precondition to testing no-op behavior of a request for a compatible gang config
    VI.ForceV(pinsDps1Gang2, 0.0, DPS1_FORCEV_MAX);
    VI.SetMeasureIRange(pinsDps1Gang2, DPS1_MEASURE_IRANGE_MAX * gangFactor);
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangFactor, VI.GetMeasureIRange(pinsDps1Gang2));
    VI.SetClampsI(pinsDps1Gang2, DPS1_CLAMPI_SRC_MAX_USER * gangFactor);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang2)); // warning: returns user value, not hw promoted value
    VI.SetBandwidthV(pinsDps1Gang2, VI_COMP_MIN_OVERSHOOT, DPS1_VCLOAD_MAX * gangFactor);
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang2));
    VI.SetConfig(pinsDps1Gang2, vnom, imaxGang2);  // This should act as a No-Op
    // Confirm no-op behavior of the compatible gang config request
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangFactor, VI.GetMeasureIRange(pinsDps1Gang2));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang2)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang2));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang2));

    VI.SetConfigIndependent(pinsDps1Gang2);
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang2));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang2));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF, VI.GetClampImax(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(HH_VCLOAD_DEF, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang2));

    DumpDebug1("GangBy4");
    gangFactor = 4;
    VI.SetConfig(pinsDps1Gang4, vnom, imaxGang4);
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDps1Gang4));
    CHECK_EQUAL(imaxGang4, VI.GetConfigI(pinsDps1Gang4));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangFactor, VI.GetClampImin(pinsDps1Gang4));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangFactor, VI.GetClampImax(pinsDps1Gang4));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangFactor, VI.GetMeasureIRange(pinsDps1Gang4));
    CHECK_EQUAL(HH_VCLOAD_DEF * gangFactor, VI.GetCompensationVCload(pinsDps1Gang4));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang4));
    // Set non-standard values as precondition to testing no-op behavior of a request for a compatible gang config
    VI.ForceV(pinsDps1Gang4, 0.0, DPS1_FORCEV_MAX);
    VI.SetMeasureIRange(pinsDps1Gang4, DPS1_MEASURE_IRANGE_MAX * gangFactor);
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangFactor, VI.GetMeasureIRange(pinsDps1Gang4));
    VI.SetClampsI(pinsDps1Gang4, DPS1_CLAMPI_SRC_MAX_USER * gangFactor);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang4)); // warning: returns user value, not hw promoted value
    VI.SetBandwidthV(pinsDps1Gang4, VI_COMP_MIN_OVERSHOOT, DPS1_VCLOAD_MAX * gangFactor);
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang4));
    VI.SetConfig(pinsDps1Gang4, vnom, imaxGang4);
    // Confirm no-op behavior of the compatible gang config request
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangFactor, VI.GetMeasureIRange(pinsDps1Gang4));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang4)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang4));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang4));

    VI.SetConfigIndependent(pinsDps1Gang4);
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang4));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang4));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF, VI.GetClampImax(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(HH_VCLOAD_DEF, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang4));

    DumpDebug1("GangBy8");
    gangFactor = 8;
    VI.SetConfig(pinsDps1Gang8, vnom, imaxGang8);
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDps1Gang8));
    CHECK_EQUAL(imaxGang8, VI.GetConfigI(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangFactor, VI.GetClampImin(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangFactor, VI.GetClampImax(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangFactor, VI.GetMeasureIRange(pinsDps1Gang8));
    CHECK_EQUAL(HH_VCLOAD_DEF * gangFactor, VI.GetCompensationVCload(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1Gang8));
    // Set non-standard values as precondition to testing no-op behavior of a request for a compatible gang config
    VI.ForceV(pinsDps1Gang8, 0.0, DPS1_FORCEV_MAX);
    VI.SetMeasureIRange(pinsDps1Gang8, DPS1_MEASURE_IRANGE_MAX * gangFactor);
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangFactor, VI.GetMeasureIRange(pinsDps1Gang8));
    VI.SetClampsI(pinsDps1Gang8, DPS1_CLAMPI_SRC_MAX_USER * gangFactor);
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang8)); // warning: returns user value, not hw promoted value
    VI.SetBandwidthV(pinsDps1Gang8, VI_COMP_MIN_OVERSHOOT, DPS1_VCLOAD_MAX * gangFactor);
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang8));
    VI.SetConfig(pinsDps1Gang8, vnom, imaxGang8);
    // Confirm no-op behavior of the compatible gang config request
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_MAX * gangFactor, VI.GetMeasureIRange(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetClampImax(pinsDps1Gang8)); // warning: returns user value, not hw promoted value
    CHECK_EQUAL(DPS1_VCLOAD_MAX * gangFactor, VI.GetCompensationVCload(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang8));

    VI.SetConfigIndependent(pinsDps1Gang8);
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang8));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF, VI.GetClampImax(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(HH_VCLOAD_DEF, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang8));

    // Test with max voltage & current requested
    DumpDebug1("Max");
    VI.ForceV(pinsDps1Gang8, 0.0, DPS1_FORCEV_MAX_HI);
    VI.SetConfig(pinsDps1Gang8, vmax, imax);
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang8));
    CHECK_EQUAL(imax, VI.GetConfigI(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF * gangFactor, VI.GetClampImin(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangFactor, VI.GetClampImax(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangFactor, VI.GetMeasureIRange(pinsDps1Gang8));
    CHECK_EQUAL(HH_VCLOAD_DEF * gangFactor, VI.GetCompensationVCload(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang8));

    VI.SetConfigIndependent(pinsDps1Gang8);
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1Gang8));
    CHECK_EQUAL(inom, VI.GetConfigI(pinsDps1Gang8));
    CHECK_EQUAL(DPS1_CLAMPI_SINK_DEF, VI.GetClampImin(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF, VI.GetClampImax(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF, VI.GetMeasureIRange(pinsDps1Gang1));
    CHECK_EQUAL(HH_VCLOAD_DEF, VI.GetCompensationVCload(pinsDps1Gang1));
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang1));
  }
  // Test that Initialize does not change the dynamic ganging and that gang dependent properties get initialized to the correct state.
  // Note: This test covers dynamically defined ganging not changed by Initialize.  TEST(Initialize) covers Adapterboard defined ganging not changed by Initialize.
  {
    int const numScenarios(3);
    PinML pins[numScenarios] = { "pgDps1Gang2", "pgDps1Gang4", "pgDps1Gang8" };
    FloatM imax[numScenarios] = { imaxGang2, imaxGang4, imaxGang8 };

    for ( int ii(0), gangFactor(2); ii < numScenarios; ++ii, gangFactor <<= 1 ) {
      std::ostringstream testing;
      testing << "Initialize of Dynamically Ganged By " << gangFactor << " Pins";
      DumpDebug1(testing.str());

      VI.SetConfig(pins[ii], vnom, imax[ii]);

      VI.SetMeasureIRange(pins[ii], 200.0e-3);
      success = VI.SetClampsI(pins[ii], 100.0e-3);
      CHECK_EQUAL(UTL_VOID, success);
      VI.SetBandwidthV(pins[ii], VI_COMP_MIN_SETTLING_TIME, 5.0e-6);
      VI.ForceV(pins[ii], 1.0);

      DumpDebug1ML("Initialize");
      VI.Initialize(pins[ii]);

      CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins[ii]));
      CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pins[ii]));
      CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangFactor, VI.GetConfigI(pins[ii]));
      CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangFactor, VI.GetClampImax(pins[ii]));
      CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins[ii]));
      CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pins[ii]));
      CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangFactor, VI.GetMeasureIRange(pins[ii]));
      CHECK_EQUAL(HH_VCLOAD_DEF * gangFactor, VI.GetCompensationVCload(pins[ii]));

      VI.SetConfigIndependent(pins[ii]);
    }
  }
  {
    // Test fixing of SPR 164101
    DumpDebug1("Dps1 Ganging Not Enabled");
    // Test dynamic ganging works when the specified pin(s) are not enabled for (adapterboard/static) ganging
    PinML Dps1PinML = "pin3";
    VI.SetConfig(Dps1PinML, 1.5, 16.0);
    VI.SetConfigIndependent(Dps1PinML);
  }

  // TODO
  // - Test site enable/disable state does not influence what gets ganged/unganged, ref SPR +158484
  // - Test cache gets updated for pinB in scenario of pinA dynamically ganged includes pinB. Initial susceptible APIs (due to usage of UTL_SERIALIZER_PHX_ITER)
  //   - Gate()
  //   - ForceV()
  //   - SetClampsI()
  //   - SetMeasureFilter()
  //   - SetMeasureIRange()
  //   - SetMeasureVRange()

  // Cleanup from Config testing
  VI.Initialize(pinsDps1Gang1);
}
#endif

#if Test_GrossFVMV_Samples
TEST(GrossFVMV_Samples)
{
  // run only as HUT but runs both on simulator and tester (excludes running for GangCpuTrigger & Gang2HUT)
  StringS name = SYS.GetProgramFileName();
  if ( (name.Find("HUT", 0) < 0) || (0 < name.Find("Gang", 0)) ) {
    DumpDebug0("Skipping GrossFVMV_Samples");
    return;
  } else {
    DumpDebug0("GrossFVMV_Samples");
  }

  PinML pins("pgDps1");

#if defined(TEST_WITHOUT_LOADBOARD)
  //VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
#endif

  // Assume using the default values for sample rate and average count
  unsigned isamples(10), iavg(1);
  double finterval(4e-6);
  VI.SetTimeout(2 * (isamples * iavg * finterval));

  // Test that READ_MEASURE_SAMPLES obtains the correct data for each channel
  FloatM1D vForce(pins.GetNumPins(), 0.0);
  double settleTime(0.002);
  FloatM2D fresult2D(pins.GetNumPins(), isamples, -1000.0);
  FloatM2D fresult2Dexp(pins.GetNumPins(), isamples, 0.0);
  double resolution(0.25);
  SITE firstSite = ActiveSites.Begin().GetValue();    

  for ( int i(0); i < pins.GetNumPins(); ++i ) {
    vForce[firstSite][i] = (0 == (i & 1)) ? (i *  0.375) : (3.0 + ((i-1) * 0.375));  // 0.0, 3.0, 0.75, 3.75, 1.5, 4.5, 2.25, 5.25
    vForce[(SITE)(firstSite+1)][i] = vForce[firstSite][i] + 0.5;
    fresult2Dexp[firstSite][i] = vForce[firstSite][i];
    fresult2Dexp[(SITE)(firstSite+1)][i] = vForce[(SITE)(firstSite+1)][i];
  }

  VI.SetMeasureSamples(pins, isamples);
  VI.SetMeasureVRange(pins, vForce);

  VI.Gate(pins, VI_GATE_ON);
  DumpDebug1ML("ForceV");
  VI.ForceV(pins, vForce);
  TIME.Wait(settleTime);  // wait for the voltage & current to stabilize

  DumpDebug1ML("MeasureVSamples");
  VI.MeasureVSamples(pins, fresult2D, fresult2Dexp);
  CHECK_CLOSE(fresult2Dexp, fresult2D, resolution);
  DumpSamplesM2D(fresult2D);
  if ( fresult2D.AnyLess(fresult2Dexp-resolution) || fresult2D.AnyGreater(fresult2Dexp+resolution) )
    Breakpoint("MeasSampleErr");

  // restore to default setup
  DumpDebug1ML("Initialize");
  VI.Initialize(pins);
}
#endif

#if Test_GrossFVMI
TEST(GrossFVMI)
{
  // run only as HUT but runs both on simulator and tester (excludes running for GangCpuTrigger & Gang2HUT)
  StringS name = SYS.GetProgramFileName();
  if ( (name.Find("HUT", 0) < 0) || (0 < name.Find("Gang", 0)) ) {
    DumpDebug0("Skipping GrossFVMI");
    return;
  } else {
    DumpDebug0("GrossFVMI");
  }

  // Because this test does not depend on a loadboard, the resultant use of a cal resistor as the load for this test limits us to testing one pin/site at a time.
  // Triggers are only valid for DPS1 pins
  PinML pins("pin2");
  PinML pinsTrig("trigOutShared");

  LTXC::Core::HWContext hwc;
  LTXC::Core::Register &reg(hwc.getRegister());

  unsigned const regData_CAL_CONNECT(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN_WE);
  unsigned const regData_CAL_SW_CSR(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN_WE | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_PROG);

  unsigned long long const SENSEP_BUS_TO_2A_CAL_HS_CONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS_WE)    |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS);
  unsigned long long const SENSEN_BUS_TO_2A_CAL_LS_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS_WE)   |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS)) << 32;
  unsigned long long const P5V0_TO_2A_FET_ON_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON_WE)         |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON)) << 32;

  unsigned long long const calResistorConnect(SENSEP_BUS_TO_2A_CAL_HS_CONNECT | SENSEN_BUS_TO_2A_CAL_LS_CONNECT | P5V0_TO_2A_FET_ON_CONNECT);  // 3 Ohm

  unsigned long long const SENSEP_BUS_TO_2A_CAL_HS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS_WE);
  unsigned long long const SENSEN_BUS_TO_2A_CAL_LS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS_WE) << 32;
  unsigned long long const P5V0_TO_2A_FET_ON_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON_WE) << 32;

  unsigned long long const calResistorDisconnect(SENSEP_BUS_TO_2A_CAL_HS_DISCONNECT | SENSEN_BUS_TO_2A_CAL_LS_DISCONNECT | P5V0_TO_2A_FET_ON_DISCONNECT);  // 3 Ohm

  double const calSwitchTime(1.0e-3); // 1ms

  // Presume starting from initialized state (roughly Vf=0, Isrc=10mA, Imeas range = 2A)
  double const resistorVal(3.0);
  double const imeasBelowIsrc(200.0e-3);  // 200mA
  double settleTime(0.002);

#if defined(TEST_WITHOUT_LOADBOARD)
  //VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
#endif

  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef(pinsTrig, "Sync1");

  Sites SaveSites = ActiveSites;
  for ( PinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1 ) {
      RunTime.SetActiveSites(*s1);
      utl_IPinML ipins(UTL_GetInternalPinML(*pinItr));
      ipins.DisableInvalidPins();
      for ( utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter ) {
        LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
#if 0
        int site = (*ipinIter).GetSite();
        int slot = (*ipinIter).GetBoardSlot();
        int chan = (*ipinIter).GetBoardChannel();
        std::cout << "This is " << *pinItr << ", Site " << site << std::endl;
        std::cout << "    Which is IPin name " << ipinIter->GetPinName() << ", Slot " << slot << ", Chan " << chan << std::endl;
        std::cout << "    Resource=" << rsrc << std::endl;
#endif
        // Connect 3 Ohm cal resistor and the channel being used to the HC cal bus
        // This will probably cause overcurrent alarm due to forcing uncalibrated 0V into a small resistance with default 10mA current clamp
        reg.setResource(rsrc);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorConnect & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorConnect >> 32) & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT | LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR  | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN);
        TIME.Wait(calSwitchTime);

        double vForce(0.9);
        double current_per_chan(vForce / resistorVal);  // 300mA
        double clampIsrc(current_per_chan * 1.1);

        IntS expectAlarms(isSim() ? VI_ALARM_NONE : (VI_ALARM_CLAMP|VI_ALARM_CLAMP_MAX));
        //CHECK_EQUAL(expectAlarms, VI.ReadAlarms(pins, VI_ALARM_NONE));

        unsigned isamples(10), iavg(100);
        double finterval(10e-6);
        VI.SetTimeout(2 * (isamples * iavg * finterval));
        DumpDebug1ML("SetClampsI");
        VI.SetClampsI(pins, clampIsrc);
        VI.SetMeasureIRange(pins, imeasBelowIsrc);

        double expectedVal(isSim() ? 0.0 : (imeasBelowIsrc + 80.0e-3));  // nominal offset of the current clamp is 80mA
        double resolution(expectedVal * 0.1); // 10% of expected value
        //int expectedMeasureCount(isSim() ? 0 : ((VI_MEASURE_AVERAGE == measMode) ? 1 : isamples));
        UnsignedM1D iresult1D(pins.GetNumPins(), 0);
        FloatM1D fresult1D(pins.GetNumPins(), -1.0);
        FloatM1D fresult1Dexp(pins.GetNumPins(), expectedVal);
        FloatM2D fresult2D(pins.GetNumPins(), isamples, -1000.0);
        FloatM2D fresult2Dexp(pins.GetNumPins(), isamples, expectedVal);

        VI.Gate(pins, VI_GATE_ON);
        DumpDebug1ML("ForceV");
        VI.ForceV(pins, vForce);
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize

        // Ipotential=current_per_chan(300mA), IMeasRange=200mA hence Iclamp=200mA rather than 330mA,
        CHECK_EQUAL(expectAlarms, VI.ReadAlarms(*pinItr, VI_ALARM_ALLBITS));  // at this point channel should be clamped and the overcurrent should not clear
        CHECK_EQUAL(expectAlarms, VI.ReadAlarms(*pinItr, VI_ALARM_NONE));

        DumpDebug1ML("StartMeasure MIrange clamped samples cpu trigger");
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, imeasBelowIsrc, isamples, finterval);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, iresult1D, isamples);
        CHECK_EQUAL(isamples, iresult1D);
        VI.ReadMeasureSamples(pins, fresult2D, fresult2Dexp);
        CHECK_CLOSE(fresult2Dexp, fresult2D, resolution);
        DumpSamplesM2D(fresult2D);

        // IClamps were set to more than the Irange so the clamps were trimmed to the Irange prior to the InitializeMeasure()
        // and then after the InitializeMeasure() confirm via a current measurement that the clamps went to the requested value.
#if 1
        DumpDebug1ML("InitializeMeasure");
        VI.InitializeMeasure(pins);  // This should automatically increase the IClamp value to the point where the channel should no longer be clamped
        VI.SetMeasureSamples(pins, isamples);
        VI.SetMeasureDelay(pins, finterval);
#else
        DumpDebug1ML("SetMeasureIRange");
        VI.SetMeasureIRange(pins, current_per_chan);  // This should automatically increase the IClamp value to the point where the channel should no longer be clamped
#endif
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        CHECK_EQUAL(expectAlarms, VI.ReadAlarms(*pinItr, VI_ALARM_ALLBITS));  // channel should report it was clamped and the overcurrent should clear
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr, VI_ALARM_NONE));  // no alarms expected at this point
        if ( !isSim() ) {
          fresult1Dexp = current_per_chan;
          fresult2Dexp = current_per_chan;
          resolution = current_per_chan * 0.1; // 10% of expected value
        }

        DumpDebug1ML("StartMeasure samples cpu trigger");
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, iresult1D, isamples);
        CHECK_EQUAL(isamples, iresult1D);
        VI.ReadMeasureSamples(pins, fresult2D, fresult2Dexp);
        CHECK_CLOSE(fresult2Dexp, fresult2D, resolution);
        DumpSamplesM2D(fresult2D);

        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");

        // Test Measure Busy Timeout handling
        DumpDebug1ML("StartMeasure average trigger start & timeout");
        VI.SetTimeout(DPS1_MEASURE_SAMPLE_PERIOD_MAX);
        unsigned forceSwAvgCount(DPS1_MEASURE_AVGCOUNT_MAX+1);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, current_per_chan, forceSwAvgCount, DPS1_MEASURE_SAMPLE_PERIOD_MAX);
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        SYS.GenerateTrigger(pinsTrig);
        Breakpoint("MeasTimeout");
        CHECK_EQUAL(!isSim(), VI.Wait(pins));
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
          reg.setResource(rsrc);
          std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
          std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                   <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                   <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                   <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
          std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
        }
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr));  // no alarms expected at this point
        VI.ReadMeasureCount(pins, iresult1D, static_cast<UnsignedM>(UTL_VOID));
        VI.ReadMeasureAverage(pins, fresult1D, UTL_FAIL_VALUE);
        CHECK_CLOSE(UTL_FAIL_VALUE, fresult1D, resolution);
        DumpSamplesM1D(fresult1D);
        if ( iresult1D < forceSwAvgCount ) {
          VI.ClearMeasurements(pins);
          // Confirm ClearMeasurements() reset the captured sample count to zero
          VI.ReadMeasureCount(pins, iresult1D, static_cast<UnsignedM>(UTL_VOID));
          CHECK_EQUAL(0, iresult1D);
        }

        // Test measure samples that times out and confirms correct content of results buffer
        DumpDebug1ML("StartMeasure samples trigger start & timeout");
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, current_per_chan, forceSwAvgCount, DPS1_MEASURE_SAMPLE_PERIOD_MAX);
        SYS.GenerateTrigger(pinsTrig);
        Breakpoint("MeasTimeout");
        CHECK_EQUAL(!isSim(), VI.Wait(pins));
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
          reg.setResource(rsrc);
          std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
          std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                   <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                   <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                   <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
          std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
        }
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr));  // no alarms expected at this point
        VI.ReadMeasureCount(pins, iresult1D, static_cast<UnsignedM>(UTL_VOID));
        CHECK(iresult1D < forceSwAvgCount);
        VI.ReadMeasureSamples(pins, fresult2D, UTL_FAIL_VALUE);
        CHECK_CLOSE(UTL_FAIL_VALUE, fresult2D, resolution);
        DumpSamplesM2D(fresult2D);
        if ( iresult1D < forceSwAvgCount ) {
          VI.ClearMeasurements(pins);
        }

        VI.SetTimeout(2 * (isamples * iavg * finterval));

        DumpDebug1ML("StartMeasure average trigger start");
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, current_per_chan, isamples, finterval);
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        SYS.GenerateTrigger(pinsTrig);
        Breakpoint("MeasAvgTrigStart");
        CHECK_EQUAL(false, VI.Wait(pins));
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
          reg.setResource(rsrc);
          std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
          std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                   <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                   <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                   <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
          std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
        }
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr));  // no alarms expected at this point
        VI.ReadMeasureCount(pins, iresult1D, 1);
        CHECK_EQUAL(1, iresult1D);
        VI.ReadMeasureAverage(pins, fresult1D, fresult1Dexp);
        CHECK_CLOSE(fresult1Dexp, fresult1D, resolution);
        DumpSamplesM1D(fresult1D);

        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");

        //VI.SetMeasureTriggerDelay(pins, 1e-6);  // Not supported by DPS1
        DumpDebug1ML("StartMeasure average trigger step");
        // In step trigger mode, the sample period (time between triggers) must be greater than the acquisition time of iavg readings
        double samplePeriod(((iavg+1) * DPS1_MEASURE_SAMPLE_PERIOD_DEF) * 1.25);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, current_per_chan, isamples, DPS1_MEASURE_SAMPLE_PERIOD_DEF, iavg);
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        for (int idx(0); idx < isamples; ++idx) {
          SYS.GenerateTrigger(pinsTrig);
          TIME.Wait(samplePeriod);  // if faster than (iavg * DPS1_MEASURE_SAMPLE_PERIOD_DEF) a trigger error will occur
        }
        Breakpoint("MeasAvgTrigStep");
        CHECK_EQUAL(false, VI.Wait(pins));
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
          reg.setResource(rsrc);
          std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
          std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                   <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                   <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                   <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
          std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
        }
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr));  // no alarms expected at this point
        VI.ReadMeasureCount(pins, iresult1D, isamples);
        CHECK_EQUAL(isamples, iresult1D);
        VI.ReadMeasureAverage(pins, fresult1D, fresult1Dexp);
        CHECK_CLOSE(fresult1Dexp, fresult1D, resolution);
        DumpSamplesM1D(fresult1D);

        DumpDebug1ML("StartMeasure samples trigger step");
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, current_per_chan, isamples, finterval, iavg);
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        for (int idx(0); idx < isamples; ++idx) {
          SYS.GenerateTrigger(pinsTrig);
          TIME.Wait(samplePeriod);  // if faster than (iavg * DPS1_MEASURE_SAMPLE_PERIOD_DEF) a trigger error will occur
        }
        Breakpoint("MeasSamplesTrigStep");
        CHECK_EQUAL(false, VI.Wait(pins));
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
          reg.setResource(rsrc);
          std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
          std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                   <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                   <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                   <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
          std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
        }
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr));  // no alarms expected at this point
        VI.ReadMeasureCount(pins, iresult1D, isamples);
        CHECK_EQUAL(isamples, iresult1D);
        VI.ReadMeasureSamples(pins, fresult2D, fresult2Dexp);
        CHECK_CLOSE(fresult2Dexp, fresult2D, resolution);
        DumpSamplesM2D(fresult2D);

        // Force a Trigger Error (triggers less than iavg * DPS1_MEASURE_SAMPLE_PERIOD_DEF apart)
        DumpDebug1ML("StartMeasure average step trigger error");
        expectAlarms = isSim() ? VI_ALARM_NONE : VI_ALARM_TRIGGER;
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        for (int idx(0); idx < isamples; ++idx) {
          SYS.GenerateTrigger(pinsTrig);  // if faster than (iavg * DPS1_MEASURE_SAMPLE_PERIOD_DEF) a trigger error will occur
        }
        Breakpoint("TriggerError");
        CHECK_EQUAL(!isSim(), VI.Wait(pins));
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
          reg.setResource(rsrc);
          std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
          std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                   <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                   <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                   <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
          std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
        }
        CHECK_EQUAL(expectAlarms, VI.ReadAlarms(pins, VI_ALARM_TRIGGER));
        VI.ReadMeasureCount(pins, iresult1D, static_cast<UnsignedM>(UTL_VOID));
        if ( iresult1D < isamples ) {
          VI.ClearMeasurements(pins);
          CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));  // no alarms expected at this point
        }

#if defined(TEST_MEASURE_OVERLOW)
        // SPR 167253 causes inability to generate Measure Overflow unless capture address handling is changed to allow starting a capture from a location other than 0
        // Force a Measure Overflow error (more than max samples triggers)
        DumpDebug1ML("StartMeasure samples step measure overflow error");
        expectAlarms = isSim() ? VI_ALARM_NONE : VI_ALARM_MEASURE_OVERFLOW;
        samplePeriod = ((DPS1_MEASURE_AVGCOUNT_MIN + 1) * DPS1_MEASURE_SAMPLE_PERIOD_DEF) * 1.25;
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, current_per_chan, DPS1_MEASURE_SAMPLES_MAX, DPS1_MEASURE_SAMPLE_PERIOD_DEF, DPS1_MEASURE_AVGCOUNT_MIN);
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        for (int idx(0); idx <= DPS1_MEASURE_SAMPLES_MAX; ++idx) {
          SYS.GenerateTrigger(pinsTrig);  // if faster than (DPS1_MEASURE_AVGCOUNT_MIN * DPS1_MEASURE_SAMPLE_PERIOD_DEF) a trigger error will occur
          TIME.Wait(samplePeriod);
        }
        Breakpoint("MeasOverflow");
        CHECK_EQUAL(false, VI.Wait(pins));
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
          reg.setResource(rsrc);
          std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
          std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                   <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                   <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                   <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
          std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
        }
        CHECK_EQUAL(expectAlarms, VI.ReadAlarms(pins, VI_ALARM_MEASURE_OVERFLOW));
        VI.ClearMeasurements(pins);
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));  // no alarms expected at this point
#else
        // SPR 167253 - Confirm no Measure Overflow error (when max samples triggers)
        DumpDebug1ML("StartMeasure max samples step without measure overflow error");
        expectAlarms = VI_ALARM_NONE;
        samplePeriod = ((DPS1_MEASURE_AVGCOUNT_MIN + 1) * DPS1_MEASURE_SAMPLE_PERIOD_DEF) * 1.25;
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, current_per_chan, DPS1_MEASURE_SAMPLES_MAX, DPS1_MEASURE_SAMPLE_PERIOD_DEF, DPS1_MEASURE_AVGCOUNT_MIN);
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        LTXC::Core::Resource thcRsrc("IMA0_THC");
        for (int idx(0); idx < DPS1_MEASURE_SAMPLES_MAX; ++idx) {
          SYS.GenerateTrigger(pinsTrig);  // if faster than (DPS1_MEASURE_AVGCOUNT_MIN * DPS1_MEASURE_SAMPLE_PERIOD_DEF) a trigger error will occur
          reg.setResource(thcRsrc);
          reg.waitForTag(reg.getTag(0));
          TIME.Wait(samplePeriod);
        }
        Breakpoint("MaxNsNoMeasOverflow");
        CHECK_EQUAL(false, VI.Wait(pins));
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
          reg.setResource(rsrc);
          std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
          std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                   <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                   <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                   <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
          std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
        }
        VI.ReadMeasureCount(pins, iresult1D, static_cast<UnsignedM>(UTL_VOID));
        CHECK_EQUAL(isSim() ? 0 : DPS1_MEASURE_SAMPLES_MAX, iresult1D);
        CHECK_EQUAL(expectAlarms, VI.ReadAlarms(pins, VI_ALARM_MEASURE_OVERFLOW));  // no alarms expected at this point
        VI.ClearMeasurements(pins);
#endif

        // Test max sample count via MeasureXxx, which should use CPU trigger, while step trigger is configured.
        // Also, test higher current via unganged channel as precursor to ganged testing with higher currents (ref GangVFIMCpuTrigger & Sequencer)
        DumpDebug1("Measure MaxNs CpuTrig");
        vForce = 5.1;
        expectedVal = (vForce / resistorVal);  // 1.7A
        clampIsrc = (expectedVal * 1.1);
        fresult2D.Resize(pins.GetNumPins(), DPS1_MEASURE_SAMPLES_MAX);
        fresult2Dexp.Resize(pins.GetNumPins(), DPS1_MEASURE_SAMPLES_MAX);
        fresult2Dexp = expectedVal;
        resolution = expectedVal * 0.1; // 10% of expected value
        double acqTime(DPS1_MEASURE_SAMPLES_MAX * ((DPS1_MEASURE_AVGCOUNT_MIN+1) * DPS1_MEASURE_SAMPLE_PERIOD_DEF));
        VI.SetTimeout(acqTime * 1.1);

        //VI.SetMeasureSamples(pins, DPS1_MEASURE_SAMPLES_MAX);
        //VI.SetSamplesAverageCount(pins, DPS1_MEASURE_AVGCOUNT_MIN);
        //VI.SetMeasureDelay(pins, DPS1_MEASURE_SAMPLE_PERIOD_DEF);

        DumpDebug1ML("SetMeasureIRange");
        VI.SetMeasureIRange(pins, clampIsrc);  // Let the driver choose the MI range that will accommodate the current clamp

        DumpDebug1ML("SetClampsI");
        VI.SetClampsI(pins, clampIsrc);

        DumpDebug1ML("ForceV");
        VI.ForceV(pins, vForce);
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize

        DumpDebug1ML("MeasureISamples");
        VI.MeasureISamples(pins, fresult2D, fresult2Dexp);
        CHECK_CLOSE(fresult2Dexp, fresult2D, resolution);
        DumpSamplesM2D(fresult2D);
        if ( fresult2D.AnyLess(expectedVal-resolution) || fresult2D.AnyGreater(expectedVal+resolution) )
          Breakpoint("MeasSampleErr");

        // Check that a subsequent step trigger still works correctly (driver does some manipulation going between step & cpu triggers)
        DumpDebug1ML("StartMeasure samples step MaxAvgCount");
        samplePeriod = (DPS1_MEASURE_AVGCOUNT_MAX + 1) * DPS1_MEASURE_SAMPLE_PERIOD_DEF;
        acqTime = DPS1_MEASURE_SAMPLES_MIN * samplePeriod;
        VI.SetTimeout(acqTime * 1.25);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, current_per_chan, DPS1_MEASURE_SAMPLES_MIN, DPS1_MEASURE_SAMPLE_PERIOD_DEF, DPS1_MEASURE_AVGCOUNT_MAX);
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        for (int idx(0); idx <= DPS1_MEASURE_SAMPLES_MIN; ++idx) {
          SYS.GenerateTrigger(pinsTrig);  // if faster than (DPS1_MEASURE_AVGCOUNT_MAX * DPS1_MEASURE_SAMPLE_PERIOD_DEF) a trigger error will occur
          TIME.Wait(samplePeriod);
        }
        Breakpoint("MeasMaxAvgCount");
        CHECK_EQUAL(false, VI.Wait(pins));
        if (isDebugTrig()) {
          LTXC::Core::TesterBusIf().displayEvents(std::cout);
          reg.setResource(rsrc);
          std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
          std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                   <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                   <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                   <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
          std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
        }
        fresult2D.Resize(pins.GetNumPins(), DPS1_MEASURE_SAMPLES_MIN);
        fresult2Dexp.Resize(pins.GetNumPins(), DPS1_MEASURE_SAMPLES_MIN);
        fresult2Dexp = expectedVal;
        VI.ReadMeasureCount(pins, iresult1D, DPS1_MEASURE_SAMPLES_MIN);
        CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, iresult1D);
        VI.ReadMeasureSamples(pins, fresult2D, fresult2Dexp);
        CHECK_CLOSE(fresult2Dexp, fresult2D, resolution);
        DumpSamplesM2D(fresult2D);
        if ( fresult2D.AnyLess(expectedVal-resolution) || fresult2D.AnyGreater(expectedVal+resolution) )
          Breakpoint("MeasSampleErr");

        // restore to default setup
        DumpDebug1ML("Initialize");
        VI.Initialize(pins);
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF, VI.GetMeasureIRange(pins));
        CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), DPS1_DOUBLE_LSB);
        //CHECK_EQUAL(DPS1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
        CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
        CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF, VI.GetClampImax(pins));
        CHECK_EQUAL(1.0, VI.GetTimeout());

        // Disconnect the cal resistor and the channel that was used from HC cal bus
        reg.setResource(rsrc);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorDisconnect & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorDisconnect >> 32) & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR);
        TIME.Wait(calSwitchTime);
      }
    }
  }
  if ( 0 < SaveSites.GetNumSites() )
    RunTime.SetActiveSites(SaveSites);
  SYS.DisconnectSyncRef(pinsTrig);
}
#endif

#if Test_GrossMV
// test GrossMV to measure 0V after GrossFVMI to ensure that forcev are reset to 0V
TEST(GrossMV)
{
  // run both on simulator and tester (exclude running for GangCpuTrigger & Gang2HUT)
  StringS name = SYS.GetProgramFileName();
  if ( !((name.Find("GangCpuTriggerHUT", 0) < 0) && (name.Find("Gang2HUT", 0) < 0) && (name.Find("Gang2SeqHUT", 0) < 0)) ) {
    DumpDebug0("Skipping GrossMV");
    return;
  } else {
    DumpDebug0("GrossMV");
  }

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsTrig("trigOutShared");
  PinML pinsDps16Compa("pinDps16Compa");

  // If this is the viDPS1xHUT and pinsDps16Compa is not the Null pin type
  if ( (0 <= name.Find("viDPS1xHUT", 0)) && !pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN) )
    pins += pinsDps16Compa;

  unsigned isamples(10), iavg(20);
  double finterval(10e-6);
  UnsignedM1D iresult1D(pinsDps1.GetNumPins(), 0);
  FloatM1D fresult1D(pins.GetNumPins(), -1.0);
  FloatM1D fresult1Dexp(pins.GetNumPins(), 0.0);
  FloatM2D fresult2D(pins.GetNumPins(), isamples, -1.0);
  FloatM2D fresult2Dexp(pins.GetNumPins(), isamples, 0.0);
  VI.SetMeasureSamples(pins, isamples);

#if defined(TEST_WITHOUT_LOADBOARD)
  //VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
#else
  // connect to DUT at default 0.0V (appropriate load board should be present)
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
#endif

  DumpDebug1("Test Max Sample Period");
  VI.SetMeasureDelay(pinsDps1, DPS1_MEASURE_SAMPLE_PERIOD_MAX);
  if (!pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN))
    VI.SetMeasureDelay(pinsDps16Compa, DPS16_MEASURE_SAMPLE_PERIOD_MAX);

  DumpDebug1ML("MeasureVAverage");
  VI.MeasureVAverage(pins, fresult1D, fresult1Dexp);
  CHECK_CLOSE(fresult1Dexp, fresult1D, 0.25);

  DumpDebug1ML("MeasureVSamples");
  VI.MeasureVSamples(pins, fresult2D, fresult2Dexp);
  CHECK_CLOSE(fresult2Dexp, fresult2D, 0.25);

  // Triggers are only valid for DPS1 pins
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef(pinsTrig, "Sync1");
  VI.SetTimeout(2.0);

  DumpDebug1ML("StartMeasure samples trigger start");
  VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_START, "Sync1");
  VI.StartMeasure(pinsDps1, VI_MEASURE_V, VI_MEASURE_SAMPLES, DPS1_FORCEV_MAX, isamples, finterval, iavg);
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }
  SYS.GenerateTrigger(pinsTrig);
  Breakpoint("TriggeredGrossMV");
  CHECK_EQUAL(false, VI.Wait(pinsDps1));
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    utl_IPinML ipins(UTL_GetInternalPinML(pinsDps1));
    ipins.DisableInvalidPins();
    LTXC::Core::HWContext hwc;
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setResource(ipins.Begin()->GetTesterBusResourceItem());
    std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
    std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
             <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
             <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
             <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
    std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
  }
  VI.ReadMeasureCount(pinsDps1, iresult1D, isamples);
  CHECK_EQUAL(isamples, iresult1D);
  VI.ReadMeasureSamples(pinsDps1, fresult2D, fresult2Dexp);
  CHECK_CLOSE(fresult2Dexp, fresult2D, 0.25);
  DumpSamplesM2D(fresult2D);

  // restore to default setup
  SYS.DisconnectSyncRef(pinsTrig);
  VI.DisconnectMeasureTrigger(pinsDps1, VI_TRIGGER_START);
  VI.Disconnect(pins);
  DumpDebug1ML("InitializeMeasure");
  VI.InitializeMeasure(pins);
  VI.SetTimeout(1.0);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
  CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1), DPS1_DOUBLE_LSB);
  if (!pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN))
    CHECK_CLOSE(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa), DPS1_DOUBLE_LSB);
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
}
#endif

#if Test_FVMV_DCtest
TEST(FVMV_DCtest)
{
  // run both on simulator and tester (exclude running for GangCpuTrigger & Gang2HUT)
  StringS name = SYS.GetProgramFileName();
  if ( !((name.Find("GangCpuTriggerHUT", 0) < 0) && (name.Find("Gang2HUT", 0) < 0) && (name.Find("Gang2SeqHUT", 0) < 0)) ) {
    DumpDebug0("Skipping FVMV_DCtest");
    return;
  } else {
    DumpDebug0("FVMV_DCtest");
  }

  PinML pins("pgAll");
  //PinML pinsDps1("pgDps1");
  //PinML pinsDps16Compa("pinDps16Compa");

  int   num_pins = pins.GetNumPins();
  FloatM1D measurements;

  // For FV settling time analysis, use no load, no settling delay, mirange as small as the instrument supports, iclamp as high as possible
  double mirange(20 uA * gangMultiplier);
  double iclamp(10 mA * gangMultiplier);
  double settling_delay(0 sec);
  double sample_period(20 usec);
  unsigned sampleAvgCount(1);
  enum { fvmv_scenarios = 2 };
  double vforce[fvmv_scenarios] = { DPS1_FORCEV_MAX_LI, DPS1_FORCEV_MAX_HI };  // ordered to exercise DPS1 driver code for improved GCOV results
  double fvrange[fvmv_scenarios] = { DPS1_FORCEV_MAX_LI, DPS1_FORCEV_MAX_HI };
  double mvrange[fvmv_scenarios] = { DPS1_MEASURE_VRANGE_MAX, DPS1_MEASURE_VRANGE_4V };

  // Setup an initial condition
#if defined(TEST_WITHOUT_LOADBOARD)
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
#else
  VI.ForceV (pins, 0 V);
  VI.Disconnect (pins);
#endif
  VI.SetMeasureIRange (pins, mirange); // Set the measure current range so it will not impact the current clamp max value
  VI.Gate (pins, VI_GATE_ON);

  for ( int scenario = 0; scenario < fvmv_scenarios; ++scenario ) {
    std::ostringstream testing;
    testing << "Testing FVMV_DCtest : scenario[" << scenario << "]";
    DumpDebug1(testing.str());

    double hi_limit(vforce[scenario] * (1 + ACC1));
    double lo_limit(vforce[scenario] * (1 - ACC1));
    double simValue(vforce[scenario]);

    DumpDebug1ML("DCTEST.Setup");
    DCTEST.Setup (pins, VI_FORCE_V, vforce[scenario], fvrange[scenario],
        VI_MEASURE_V, mvrange[scenario], iclamp, UTL_VOID, hi_limit, lo_limit);

    Breakpoint("FVMV.DCTEST.Setup");

    // Test parallel:
    DumpDebug1ML("DCTEST.Measure Parallel");
    DCTEST.Measure (pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
        settling_delay, UTL_VOID, sampleAvgCount, measurements, simValue);

    if ( isDebug() ) {
      IO.Print(IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(vforce[scenario]), measurements);
      //DumpSamplesM1D(measurements);
    }

    CHECK((DCTEST.GetLowLimits(pins) < measurements) && (measurements < DCTEST.GetHighLimits(pins)));

    Breakpoint("FVMV.DCTEST.PMeas");

    // Test serial:
    DumpDebug1ML("DCTEST.Measure Serial");
    DCTEST.Measure (pins, MEASURE_SERIAL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,
        settling_delay, UTL_VOID, sampleAvgCount, measurements, simValue);

    if ( isDebug() ) {
      IO.Print(IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(vforce[scenario]), measurements);
      //DumpSamplesM1D(measurements);
    }

    CHECK((DCTEST.GetLowLimits(pins) < measurements) && (measurements < DCTEST.GetHighLimits(pins)));

    Breakpoint("FVMV.DCTEST.SMeas");

    // Test the info structure parameters:
    DumpDebug1ML("DCTEST.GetInfo");
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(vforce[scenario], info.ForceValues, 1 uV);
    CHECK_CLOSE(fvrange[scenario], info.ForceRanges, 1 uV);
    CHECK_CLOSE(mvrange[scenario], info.MeasureRanges, 1 uV);
    CHECK_CLOSE(iclamp, info.ClampMaxValues, 1 uA);
    CHECK_CLOSE(-iclamp, info.ClampMinValues, 1 uA);
    CHECK_CLOSE(settling_delay, info.SettlingDelay, 1 usec);
    CHECK(info.MeasureDelays >= 0);
  }

  // Restore initial condition
  VI.Initialize (pins);
}
#endif

#if Test_FVMI_DCtest
TEST(FVMI_DCtest)
{
  // run both on simulator and tester (exclude running for GangCpuTrigger & Ganged Pins)
  StringS name = SYS.GetProgramFileName();
  if ( (1 < gangMultiplier) || (0 < name.Find("GangCpuTrigger", 0)) ) {
    DumpDebug0("Skipping FVMI_DCtest");
    return;
  } else {
    DumpDebug0("FVMI_DCtest");
  }

  // Because this test does not depend on a loadboard, the resultant use of a cal resistor as the load for this test limits us to testing one pin/site at a time.
  PinML pins("pin1");

  int   num_pins = pins.GetNumPins();
  FloatM1D measurements;

  LTXC::Core::HWContext hwc;
  LTXC::Core::Register &reg(hwc.getRegister());

  unsigned const regData_CAL_CONNECT(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN_WE);
  unsigned const regData_CAL_SW_CSR(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN_WE | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_PROG);

  unsigned long long const SENSEP_BUS_TO_2A_CAL_HS_CONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS_WE)    |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS);
  unsigned long long const SENSEN_BUS_TO_2A_CAL_LS_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS_WE)   |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS)) << 32;
  unsigned long long const P5V0_TO_2A_FET_ON_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON_WE)         |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON)) << 32;

  unsigned long long const calResistorConnect(SENSEP_BUS_TO_2A_CAL_HS_CONNECT | SENSEN_BUS_TO_2A_CAL_LS_CONNECT | P5V0_TO_2A_FET_ON_CONNECT);  // 3 Ohm

  unsigned long long const SENSEP_BUS_TO_2A_CAL_HS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS_WE);
  unsigned long long const SENSEN_BUS_TO_2A_CAL_LS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS_WE) << 32;
  unsigned long long const P5V0_TO_2A_FET_ON_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON_WE) << 32;

  unsigned long long const calResistorDisconnect(SENSEP_BUS_TO_2A_CAL_HS_DISCONNECT | SENSEN_BUS_TO_2A_CAL_LS_DISCONNECT | P5V0_TO_2A_FET_ON_DISCONNECT);  // 3 Ohm

  double const calSwitchTime(1.0e-3); // 1ms

  // Presume starting from initialized state (roughly Vf=0, Isrc=10mA, Imeas range = 2A)
  double const resistorVal(3.0);
  double settleTime(0.002);
  double mirange(2 A);
  double iclamp(2 A);
  double vforce(6 V);
  double fvrange(6 V);
  double current_per_chan(vforce / resistorVal);  // 2A
  double hi_limit(current_per_chan * (1 + ACC1));
  double lo_limit(current_per_chan * (1 - ACC1));
  double sample_period(20 usec);
  unsigned sampleAvgCount(1);
  double simValue(current_per_chan);

  // Setup an initial condition
#if defined(TEST_WITHOUT_LOADBOARD)
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
#else
  VI.Disconnect(pins);
#endif

  Sites SaveSites = ActiveSites;
  for ( PinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1 ) {
      RunTime.SetActiveSites(*s1);
      utl_IPinML ipins(UTL_GetInternalPinML(*pinItr));
      ipins.DisableInvalidPins();
      for ( utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter ) {
        LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
#if 0
        int site = (*ipinIter).GetSite();
        int slot = (*ipinIter).GetBoardSlot();
        int chan = (*ipinIter).GetBoardChannel();
        std::cout << "This is " << *pinItr << ", Site " << site << std::endl;
        std::cout << "    Which is IPin name " << ipinIter->GetPinName() << ", Slot " << slot << ", Chan " << chan << std::endl;
        std::cout << "    Resource=" << rsrc << std::endl;
#endif
        // Connect 3 Ohm cal resistor and the channel being used to the HC cal bus
        // This will probably cause overcurrent alarm due to forcing uncalibrated 0V into a small resistance with default 10mA current clamp
        reg.setResource(rsrc);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorConnect & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorConnect >> 32) & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT | LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR  | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN);
        TIME.Wait(calSwitchTime);

        VI.Gate (pins, VI_GATE_ON);
        IntM Alarms = VI.ReadAlarms(pins[0]);
        if ( isDebug() )
          std::cout << "Pre-Setup Alarms = " << Alarms << std::endl;

        DumpDebug1ML("DCTEST.Setup");
        DCTEST.Setup (pins, VI_FORCE_V,
            vforce, fvrange,
            VI_MEASURE_I, mirange,
            iclamp, UTL_VOID,
            hi_limit, lo_limit);

        Breakpoint("FVMI.DCTEST.Setup");  // No alarms expected at this point

        // Test parallel:
        DumpDebug1ML("DCTEST.Measure Parallel");
        DCTEST.Measure (pins, MEASURE_PARALLEL,
            OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
            settleTime, UTL_VOID, sampleAvgCount, measurements, simValue);

        if ( isDebug() ) {
          IO.Print(IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(current_per_chan), measurements);
          //DumpSamplesM1D(measurements);
        }

        CHECK((measurements > DCTEST.GetLowLimits(pins)) &&
              (measurements < DCTEST.GetHighLimits(pins)));

        Breakpoint("FVMI.DCTEST.PMeas");  // Clamp alarm expected at this point

        // Test serial:
        DumpDebug1ML("DCTEST.Measure Serial");
        DCTEST.Measure (pins, MEASURE_SERIAL,
            OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,
            settleTime, UTL_VOID, sampleAvgCount, measurements, simValue);

        if ( isDebug() ) {
          IO.Print(IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(current_per_chan), measurements);
          //DumpSamplesM1D(measurements);
        }

        CHECK((measurements > DCTEST.GetLowLimits(pins)) &&
              (measurements < DCTEST.GetHighLimits(pins)));

        Breakpoint("FVMI.DCTEST.SMeas");

        VI.Gate (pins, VI_GATE_OFF_LOZ);
        // No need to disconnect since DCTEST.Measure() used VI_NO_BREAK behavior which leaves DUT connections unchanged
        //VI.Disconnect (pins);

        // Disconnect the cal resistor and the channel that was used from HC cal bus
        reg.setResource(rsrc);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorDisconnect & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorDisconnect >> 32) & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR);
        TIME.Wait(calSwitchTime);
      }
    }
  }

  if ( 0 < SaveSites.GetNumSites() )
    RunTime.SetActiveSites(SaveSites);

  // Test the info structure parameters:
  DumpDebug1ML("DCTEST.GetInfo");
  DCTESTInfoStruct info = DCTEST.GetInfo (pins);
  CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
  CHECK(info.ForceTypes == VI_FORCE_V);
  CHECK(info.MeasureTypes == VI_MEASURE_I);
  CHECK(info.Sequence == VI_NO_BREAK);
  CHECK_CLOSE(vforce, info.ForceValues, 1 uV);
  CHECK_CLOSE(fvrange, info.ForceRanges, 1 uV);
  CHECK_CLOSE(mirange, info.MeasureRanges, 1 uA);
  CHECK_CLOSE(iclamp, info.ClampMaxValues, 1 uA);
  CHECK_CLOSE(-iclamp, info.ClampMinValues, 1 uA);
  CHECK_CLOSE(settleTime, info.SettlingDelay, 1 usec);
  CHECK(info.MeasureDelays >= 0);

  // Restore initial condition
  VI.Initialize (pins);

  IntM Alarms = VI.ReadAlarms(pins[0], VI_ALARM_NONE);  // No alarms expected at this point
  if ( isDebug() )
    std::cout << "Post-Initialize Alarms = " << Alarms << std::endl;
}
#endif

#if Test_GDT_Support_Properties
TEST(GDT_Support_Properties)
{
  // run both on simulator and tester (exclude running for GangCpuTrigger & Gang2HUT)
  // N.B. Board Power Used expected value calculation needs to be changed in order for this test to work with Gang2HUT's
  StringS name = SYS.GetProgramFileName();
  if ( !((name.Find("GangCpuTriggerHUT", 0) < 0) && (name.Find("Gang2HUT", 0) < 0) && (name.Find("Gang2SeqHUT", 0) < 0)) ) {
    DumpDebug0("Skipping GDT_Support_Properties");
    return;
  } else {
    DumpDebug0("GDT_Support_Properties");
  }

  PinML pins("pgDps1");
  int   num_pins = pins.GetNumPins();
  int const boardNumRsrcUsed((name.Find("HUT", 0) < 0) ? (num_pins * gangMultiplier) : (num_pins * gangMultiplier * ActiveSites.GetNumSites()));

  { // Test ability to get the board temperature
    double const expectedVal(isSim() ? -273.15 : 40.0);
    double const resolution(isSim() ? 0.5 : 25.0);
    FloatM1D boardTemperature(num_pins);
    DumpDebug1("Testing VI_PR_READ_TEMPERATURE");
    Breakpoint("ReadTemperature");
    propMgr->ReadProperty(VI_PR_READ_TEMPERATURE, pins, boardTemperature, UTL_VOID);
    DumpSamplesM1D(boardTemperature);
    CHECK_CLOSE(expectedVal, boardTemperature, resolution);
  }

  // Notes regarding testing of power information
  // 1. In simulation we can test both disconnected and connected states.
  // 2. On tester, not simulation, we should only test disconnected state unless override flag was specified.
  //    This is because loadboard (content) is unknown; connecting & forcing energy to the loadboard could cause damage to its content.

  VI.Disconnect(pins);

  double const v1p5Lsb(DPS1_DAC_V_REF_1P5V_LSB);   // should be 1 LSB above 0v in the 1.5v range
  // Note: The unusual numbers for vForce & Isrc come from solution of equations for channel power using LSB aligned values
  // Vf = (Pc/(Ic+Iq)) - (Rp*Ic) - Voh; used when value of Ic is being constrained based on the desired test scenario
  // Ic = solution of quadratic equation; 0 = (Rp*(Ic*Ic)) + (((Rp*Iq)+(Vf+Voh))*Ic) + ((Iq*(Vf+Voh))-Pc); used when value of Vf is being constrained based on the desired test scenario
  struct testcase {
    double const vForce;
    double const vfRange;
    double const Isrc;     // per channel values
    double const imRange;  // per channel values
    double const Pres;
  } tc[] = {
  //      FV      FVR      Isrc      MIrange  Pres
    {    v1p5Lsb, 1.5,     10.0e-3,  20.0e-6, DPS1_PRES_LT2A },  // 0  DPS1(min power above 0)
    {        6.0, 6.0, 0.588998365,      2.0, DPS1_PRES_2A   },  // 1  DPS1(medium power @ maxV in 2A range)
    {   1.398069, 6.0,         2.0,      2.0, DPS1_PRES_2A   },  // 2  DPS1(medium power @ maxI in 2A range)
    {        1.5, 1.5, 2.089876064,      8.0, DPS1_PRES_8A   },  // 3  DPS1(medium power @ maxV in 8A range)
    {        1.2, 1.5, 2.415564694,      8.0, DPS1_PRES_8A   },  // 4  Spec Values
    {        6.0, 6.0, 1.400046062,      2.0, DPS1_PRES_2A   },  // 5  DPS1(max power @ maxV in 2A range)
    {   4.014345, 6.0,         2.0,      2.0, DPS1_PRES_2A   },  // 6  DPS1(max power @ maxI in 2A range)
    {        1.5, 1.5, 4.417060485,      8.0, DPS1_PRES_8A   },  // 7  DPS1(max power @ maxV in 8A range)
    { 0.34872675, 1.5,         8.0,      8.0, DPS1_PRES_8A   },  // 8  DPS1(max power @ maxI in 8A range)
    {        6.0, 6.0, 0.199954264, 200.0e-3, DPS1_PRES_LT2A },  // 9  DPS1(low power @ maxV with clamped current in 200mA range)
    {        1.5, 1.5,     10.0e-3,  20.0e-6, DPS1_PRES_LT2A },  // 10 max power in 20uA range
    {        0.0, 6.0,     10.0e-3,  20.0e-6, DPS1_PRES_LT2A },  // 11 min power in 20uA range
    {        3.0, 6.0,     10.0e-3,  20.0e-6, DPS1_PRES_LT2A },  // 12
    {        6.0, 6.0,     10.0e-3,  20.0e-6, DPS1_PRES_LT2A },  // 13 max power in 20uA range
    {    v1p5Lsb, 1.5,     10.0e-3, 200.0e-3, DPS1_PRES_LT2A },  // 14 min power above 0 in 200mA range, result should match case 0
    {    v1p5Lsb, 1.5,    200.0e-3, 200.0e-3, DPS1_PRES_LT2A },  // 15
    {    v1p5Lsb, 1.5,         2.0, 200.0e-3, DPS1_PRES_LT2A },  // 16 check isrc limit by mirange, result should match case 15
    {        1.5, 1.5,     10.0e-3, 200.0e-3, DPS1_PRES_LT2A },  // 17 result should match case 10
    {        1.5, 1.5,    200.0e-3, 200.0e-3, DPS1_PRES_LT2A },  // 18 max power in 200mA range
    {        1.5, 1.5,         8.0, 200.0e-3, DPS1_PRES_LT2A },  // 19 check isrc limit by mirange, result should match case 18
    {        0.0, 6.0,    200.0e-3, 200.0e-3, DPS1_PRES_LT2A },  // 20
    {        0.0, 6.0,         2.0, 200.0e-3, DPS1_PRES_LT2A },  // 21 check isrc limit by mirange, result should match case 20
    {        3.0, 6.0,    200.0e-3, 200.0e-3, DPS1_PRES_LT2A },  // 22
    {        3.0, 6.0,         2.0, 200.0e-3, DPS1_PRES_LT2A },  // 23 check isrc limit by mirange, result should match case 22
    {        6.0, 6.0,    200.0e-3, 200.0e-3, DPS1_PRES_LT2A },  // 24 check isrc rounding, result should match case 9
    {        6.0, 6.0,         8.0, 200.0e-3, DPS1_PRES_LT2A },  // 25 check isrc limit by mirange, result should match case 24
    {    v1p5Lsb, 1.5,     10.0e-3,      2.0, DPS1_PRES_2A   },  // 26 min power above 0 in 2A range
    {    v1p5Lsb, 1.5,         2.0,      2.0, DPS1_PRES_2A   },  // 27
    {        1.5, 1.5,     10.0e-3,      2.0, DPS1_PRES_2A   },  // 28
    {        1.5, 1.5,         2.0,      2.0, DPS1_PRES_2A   },  // 29 max power in 2A range
    {        1.5, 1.5,         8.0,      2.0, DPS1_PRES_2A   },  // 30 check isrc limit by mirange, result should match case 29
    {        0.0, 6.0,     10.0e-3,      2.0, DPS1_PRES_2A   },  // 31 min power in 2A range
    {        0.0, 6.0,         2.0,      2.0, DPS1_PRES_2A   },  // 32
    {        0.0, 6.0,         8.0,      2.0, DPS1_PRES_2A   },  // 33 check isrc limit by fvr & mirange, result should match case 32
    {        3.0, 6.0,     10.0e-3,      2.0, DPS1_PRES_2A   },  // 34
    {        6.0, 6.0,     10.0e-3,      2.0, DPS1_PRES_2A   },  // 35
    {   1.398069, 6.0,         8.0,      2.0, DPS1_PRES_2A   },  // 36 check isrc limit by fvr & mirange, result should match case 2
    {    v1p5Lsb, 1.5,     10.0e-3,      8.0, DPS1_PRES_8A   },  // 37 min power in 8A range
    {    v1p5Lsb, 1.5,         8.0,      8.0, DPS1_PRES_8A   },  // 38
    {        1.2, 1.5, 5.032914734,      8.0, DPS1_PRES_8A   },  // 39 Spec values
    {        0.0, 6.0,         8.0,      8.0, DPS1_PRES_8A   },  // 40 check isrc limit by fvr
    {   4.214295, 6.0,         8.0,      8.0, DPS1_PRES_8A   },  // 41 check isrc limit by fvr
  };
  enum { powerCalcSize = sizeof(tc) / sizeof(struct testcase) };

  for ( int scenario = 0; scenario < powerCalcSize; ++scenario ) {
    std::ostringstream testing;
    testing << "Testing VI_PR_READ_POWER : scenario[" << scenario << "]";
    DumpDebug1(testing.str());

    // Setup test conditions for power calculations (voltage, clamps, imeasure range)
    if ( (0 < scenario) && (DPS1_FORCEV_MAX_HI < tc[scenario].vForce) && (DPS16_MEASURE_IRANGE_MAX < tc[scenario-1].imRange) ) {
      DumpDebug1ML("SetMeasureIRange");
      VI.SetMeasureIRange(pins, tc[scenario].imRange * gangMultiplier);
      DumpDebug1ML("Force");
      VI.Force(pins, VI_FORCE_V, tc[scenario].vForce, tc[scenario].vfRange, tc[scenario].Isrc * gangMultiplier);
    } else {
      DumpDebug1ML("Force");
      VI.Force(pins, VI_FORCE_V, tc[scenario].vForce, tc[scenario].vfRange, tc[scenario].Isrc * gangMultiplier);
      DumpDebug1ML("SetMeasureIRange");
      VI.SetMeasureIRange(pins, tc[scenario].imRange * gangMultiplier);
    }

    // convert Isrc & vForce to their LSB integral values, and handle Isrc clamped by MIrange & FVRange
    double vforceLsb((tc[scenario].vfRange <= DPS1_FORCEV_MAX_HI) ? DPS1_DAC_V_REF_1P5V_LSB : DPS1_DAC_V_REF_6V_LSB);
    double vforce0LsbAdjusted(static_cast<uint32_t>((0.0 / vforceLsb) + 0.5) * vforceLsb);
    double vforceLsbAdjusted(static_cast<uint32_t>((tc[scenario].vForce / vforceLsb) + 0.5) * vforceLsb);
    double iClamp(min(max(tc[scenario].imRange, DPS1_CLAMPI_SRC_DEF), max(tc[scenario].Isrc, DPS1_CLAMPI_SRC_DEF)));
    if ( (DPS16_CLAMPI_SRC_MAX_USER < iClamp) && (DPS1_FORCEV_MAX_HI < tc[scenario].vfRange) )
      iClamp = DPS16_CLAMPI_SRC_MAX_USER;
    double iClampLsbAdjusted(static_cast<uint32_t>((iClamp / DPS1_DAC_I_REF_LSB) + 0.5) * DPS1_DAC_I_REF_LSB);
    double iTotalLsbAdjusted(iClampLsbAdjusted + DPS1_IQ);
    double const expectedVal_fv0_chanPowerUsed(iTotalLsbAdjusted * ((tc[scenario].Pres * iClampLsbAdjusted) + DPS1_VOH + vforce0LsbAdjusted));  // when disconnected & gate off LoZ
    double const chan_fv0_resolution(expectedVal_fv0_chanPowerUsed * 0.00018);
    double const expectedVal_chanPowerUsed(iTotalLsbAdjusted * ((tc[scenario].Pres * iClampLsbAdjusted) + DPS1_VOH + vforceLsbAdjusted));  // when connected & gate on
    double const chan_resolution(2.1e-3);

    { // Test ability to get power information for channels when disconnected & gate off LoZ
      DumpDebug1("Testing : CHAN_INFO, Disconnected, Gate Off LoZ");
      FloatM1D chanPowerUsed(num_pins);
      UTL_VI_READ_POWER_STRUCT chanPowerInfo(UTL_VI_READ_POWER_CHAN_INFO_TASK, chanPowerUsed);
      Breakpoint("ReadChanPower");
      propMgr->ReadProperty(VI_PR_READ_POWER, pins, chanPowerInfo);
      DumpSamplesM1D(chanPowerUsed);
      // When disconnected, FW reports calculated power (PWR_CH and PWR_CALCULATED) = 0.
      // Reference SPR187661.
      double expectedVal(isSim() ? expectedVal_fv0_chanPowerUsed : 0.0);
      CHECK_CLOSE(expectedVal, chanPowerUsed, chan_fv0_resolution);
    }

    if ( isSim() || enableOnlineConnectTests ) { // Test ability to get power information for channels when connected & gate on
      DumpDebug1("Testing : CHAN_INFO, Connected, Gate On");
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);
      FloatM1D chanPowerUsed(num_pins);
      UTL_VI_READ_POWER_STRUCT chanPowerInfo(UTL_VI_READ_POWER_CHAN_INFO_TASK, chanPowerUsed);
      Breakpoint("ReadChanPower");
      propMgr->ReadProperty(VI_PR_READ_POWER, pins, chanPowerInfo);
      DumpSamplesM1D(chanPowerUsed);
      CHECK_CLOSE(expectedVal_chanPowerUsed, chanPowerUsed, chan_resolution);
      VI.Disconnect(pins);
      VI.Gate(pins, VI_GATE_OFF_LOZ);
    }

    { // Test ability to get power information for boards when disconnected & gate off LoZ
      DumpDebug1("Testing : BOARD_INFO, Disconnected, Gate Off LoZ");
      double const expectedVal_PowerUsed(expectedVal_fv0_chanPowerUsed * boardNumRsrcUsed);
      double const resolution_PowerUsed(chan_fv0_resolution * boardNumRsrcUsed);
      double const expectedVal_PowerLimit(DPS1_POWER_LIMIT);
      double const resolution_PowerLimit(DPS1_POWER_LSB);
      FloatM1D boardPowerUsed(num_pins);
      FloatM1D boardPowerLimit(num_pins);
      UTL_VI_READ_POWER_STRUCT boardPowerInfo(UTL_VI_READ_POWER_BOARD_INFO_TASK, boardPowerUsed, boardPowerLimit);
      Breakpoint("ReadBoardPower");
      propMgr->ReadProperty(VI_PR_READ_POWER, pins, boardPowerInfo);
      DumpSamplesM1D(boardPowerUsed);
      // When disconnected, FW reports calculated power (PWR_CH and PWR_CALCULATED) = 0.
      // Reference SPR187661.
      double expectedVal(isSim() ? expectedVal_PowerUsed : 0.0);
      CHECK_CLOSE(expectedVal, boardPowerUsed, resolution_PowerUsed);
      DumpSamplesM1D(boardPowerLimit);
      CHECK_CLOSE(expectedVal_PowerLimit, boardPowerLimit, resolution_PowerLimit);
    }

    if ( isSim() || enableOnlineConnectTests ) { // Test ability to get power information for boards when connected & gate on
      DumpDebug1("Testing : BOARD_INFO, Connected, Gate On");
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);
      double const expectedVal_PowerUsed(expectedVal_chanPowerUsed * boardNumRsrcUsed);
      double const resolution_PowerUsed(chan_resolution * boardNumRsrcUsed);  // connected & gate on chan resolution * max_num channels
      double const expectedVal_PowerLimit(DPS1_POWER_LIMIT);
      double const resolution_PowerLimit(DPS1_POWER_LSB);
      FloatM1D boardPowerUsed(num_pins);
      FloatM1D boardPowerLimit(num_pins);
      UTL_VI_READ_POWER_STRUCT boardPowerInfo(UTL_VI_READ_POWER_BOARD_INFO_TASK, boardPowerUsed, boardPowerLimit);
      Breakpoint("ReadBoardPower");
      propMgr->ReadProperty(VI_PR_READ_POWER, pins, boardPowerInfo);
      DumpSamplesM1D(boardPowerUsed);
      CHECK_CLOSE(expectedVal_PowerUsed, boardPowerUsed, resolution_PowerUsed);
      DumpSamplesM1D(boardPowerLimit);
      CHECK_CLOSE(expectedVal_PowerLimit, boardPowerLimit, resolution_PowerLimit);
      VI.Disconnect(pins);
      VI.Gate(pins, VI_GATE_OFF_LOZ);
    }
  }

  // Restore state back to initialized condition
  VI.Initialize(pins);
}
#endif

#if Test_Post_Sequence_Sync  // Confirm Power Monitor values are correct after executing a SEQ Recording
TEST(Post_Sequence_Sync)
{
  // run both on simulator and tester (exclude running for GangCpuTrigger & Gang2HUT)
  StringS name = SYS.GetProgramFileName();
  if ( !((name.Find("GangCpuTriggerHUT", 0) < 0) && (name.Find("Gang2HUT", 0) < 0) && (name.Find("Gang2SeqHUT", 0) < 0)) ) {
    DumpDebug0("Skipping Post_Sequence_Sync");
    return;
  } else {
    DumpDebug0("Post_Sequence_Sync");
  }

#ifdef ENABLE_SEQ_TESTING
  PinML pins("pgDps1");
  int   num_pins = pins.GetNumPins();
  FloatM1D boardPowerUsed_PreRecording(num_pins);
  FloatM1D boardPowerUsed_PostRecording(num_pins);
  FloatM1D boardPowerUsed_PrePlayback(num_pins);
  FloatM1D boardPowerUsed_PostPlayback(num_pins);

  FloatM1D boardPowerUsed(num_pins);
  FloatM1D boardPowerLimit(num_pins);
  UTL_VI_READ_POWER_STRUCT boardPowerInfo(UTL_VI_READ_POWER_BOARD_INFO_TASK, boardPowerUsed, boardPowerLimit);

  if ( isSim() || enableOnlineConnectTests ) {
    std::ostringstream description;
    description << "Post_Sequence_Sync";
    double mirange(200.0e-3 * gangMultiplier);
    VI.SetMeasureIRange(pins, mirange);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);

    DumpDebug1("PreRecording");
    Breakpoint("ReadBoardPower_PreRecording");  // 200mA MIrange, Min V & Min Isrc
    propMgr->ReadProperty(VI_PR_READ_POWER, pins, boardPowerInfo);
    DumpSamplesM1D(boardPowerUsed);  // should be around 2.315721
    boardPowerUsed_PreRecording = boardPowerUsed;

    double vForce(6.0);
    double vfRange(6.0);

    BoolS seqTimeout(false);
    SEQ.DeleteAll();
    SEQ.BeginRecording(description.str().c_str());
    VI.ForceV(pins, vForce, vfRange);  // 200mA MIRange, Max V & Min Isrc; resultant boardPowerUsed should be around 20.562062
    SEQ.EndRecording();  // This should restore the cache values changed during the recording back to their pre-recording state

    DumpDebug1("PostRecording");
    Breakpoint("ReadBoardPower_PostRecording");
    propMgr->ReadProperty(VI_PR_READ_POWER, pins, boardPowerInfo);
    DumpSamplesM1D(boardPowerUsed);
    boardPowerUsed_PostRecording = boardPowerUsed;
    CHECK_CLOSE(boardPowerUsed_PreRecording, boardPowerUsed_PostRecording, DPS1_POWER_LSB);

    // Change the state to be different than when the recording was initiated
    VI.SetClampsI(pins, mirange);  // 200mA MIRange, Min V & Max Isrc; resultant boardPowerUsed should be around 5.946335

    DumpDebug1("PrePlayback(valid)");
    Breakpoint("ReadBoardPower_PrePlayback");
    propMgr->ReadProperty(VI_PR_READ_POWER, pins, boardPowerInfo);
    DumpSamplesM1D(boardPowerUsed);
    boardPowerUsed_PrePlayback = boardPowerUsed;
    CHECK_CLOSE(5.946335, boardPowerUsed_PrePlayback, 1.0e-6);

    // The same sites active at the time of the SEQ recording should be active at the time of the SEQ playback or discrepancies will result.
//    Sites SaveSites = ActiveSites;
//    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1 ) {
//      RunTime.SetActiveSites(*s1);

      SEQ.Start(description.str().c_str());
      seqTimeout = SEQ.Wait();
      CHECK_EQUAL(false, seqTimeout);
      if ( seqTimeout ) {
        DumpSeqTimeout(description.str());
        Breakpoint("SeqTimedOut");
        SEQ.Stop();
      }

      DumpDebug1("PostPlayback(valid)");
      Breakpoint("ReadBoardPower_PostPlayback");
      propMgr->ReadProperty(VI_PR_READ_POWER, pins, boardPowerInfo);
      DumpSamplesM1D(boardPowerUsed);  // 200mA MIRange, Max V & Max Isrc; resultant boardPowerUsed should be around 42.427295
      boardPowerUsed_PostPlayback = boardPowerUsed;
      CHECK_CLOSE(42.427295, boardPowerUsed_PostPlayback, 1.0e-6);

      // Change the state to be different than when the recording was initiated but such that
      // playback of the recording will cause a power limit violation

      BoolS expectSeqTimeout(!isSim());
      for ( int i(0); i < 2; ++i ) {
        dvrMgr->SetExtendedValidation((0 == i) ? true : false);
        const char *preMessage((0 == i) ? "PrePlayback{invalid, ExtendedValidation}" : "PrePlayback{invalid, !ExtendedValidation}");
        const char *postMessage((0 == i) ? "PostPlayback{invalid, ExtendedValidation}" : "PostPlayback{invalid, !ExtendedValidation}");

        vForce = 0.0;
        VI.ForceV(pins, vForce, vfRange);
        mirange = 2.0 * gangMultiplier;
        VI.SetMeasureIRange(pins, mirange);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.SetClampsI(pins, mirange);  // 2A MIRange, Min V & Max Isrc; resultant boardPowerUsed should be around 35.236003

        DumpDebug1(preMessage);
        Breakpoint("ReadBoardPower_PrePlayback");
        propMgr->ReadProperty(VI_PR_READ_POWER, pins, boardPowerInfo);
        DumpSamplesM1D(boardPowerUsed);
        boardPowerUsed_PrePlayback = boardPowerUsed;
        CHECK_CLOSE(35.236003, boardPowerUsed_PrePlayback, 1.0e-6);

        if ( expectSeqTimeout && isDebug() )
          std::cout << "Expect error message about an abnormal power condition during execution of SEQ recording." << std::endl;
        Breakpoint("SeqStartOverPower");
        SEQ.Start(description.str().c_str());  // 2A MIRange, Max V & Max Isrc; resultant boardPowerUsed should be around 244.523977
        seqTimeout = SEQ.Wait();
        CHECK_EQUAL(expectSeqTimeout, seqTimeout);
        if ( seqTimeout ) {
          if ( !expectSeqTimeout )
            DumpSeqTimeout(description.str());
          Breakpoint("SeqTimedOut");
          SEQ.Stop();
          // Overpower limit handling in the driver should result in boardPowerUsed of 2.28461 (since disconnected, gate off and clamps at min)
        }

        DumpDebug1(postMessage);
        Breakpoint("ReadBoardPower_PostPlayback");
        propMgr->ReadProperty(VI_PR_READ_POWER, pins, boardPowerInfo);
        DumpSamplesM1D(boardPowerUsed);
        boardPowerUsed_PostPlayback = boardPowerUsed;
        CHECK_CLOSE(2.28461, boardPowerUsed_PostPlayback, 1.0e-6);
      }
//    }

//    if ( 0 < SaveSites.GetNumSites() )
//      RunTime.SetActiveSites(SaveSites);

    // Restore state back to initialized condition
    SEQ.DeleteAll();
    VI.Initialize(pins);
  }
#endif
}
#endif

#if Test_EOT_State
// TODO - test extended validation behaviors using UTL_DRIVER_MANAGER::SetExtendedValidation(true);
TEST(EOT_State)
{
  // run portion that is not using dynamic ganging on both simulator and tester (exclude running for GangCpuTrigger & Gang2HUT)
  StringS name = SYS.GetProgramFileName();
  if ( !((name.Find("GangCpuTriggerHUT", 0) < 0) && (name.Find("Gang2HUT", 0) < 0) && (name.Find("Gang2SeqHUT", 0) < 0)) ) {
    DumpDebug0("Skipping EOT_State");
    return;
  } else {
    DumpDebug0("EOT_State");
  }

  BoolM1D success;

  PinML pins("pgAll");
  PinML pinsDps1("pgDps1");
  PinML pinsDps16Compa("pinDps16Compa");

  // If this is the viDPS1xHUT and pinsDps16Compa is not the Null pin type
  if ( (0 <= name.Find("viDPS1xHUT", 0)) && !pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN) )
    pins += pinsDps16Compa;

  // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  { // From condition of VI in non-default state, check EOT doesn't change its state in unexpected ways
    DumpDebug1("Testing EOT from Non-Default state");
    VI.SetTimeout(1.5);
    success = VI.SetKelvinAlarmThreshold(pinsDps1, DPS1_KELVIN_ALARM_THRESHOLD_MIN);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    success = VI.SetClampsI(pins, 100.0e-3);
    VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, 5.0e-6);
    VI.ForceV(pins, 1.0);
    VI.SetMeasureMethod(MEASURE_SERIAL);
    VI.SetMeasureIRange(pins, 200.0e-3);
    VI.SetMeasureVRange(pins, 1.0);
    VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_START, "Sync1");
  //  VI.SetMeasureTriggerDelay(pins, 1e-6);  // Not supported by DPS1 or DPS16
    VI.SetMeasureSamples(pins, 1024);
    VI.SetSamplesAverageCount(pins, 100);
    VI.SetMeasureDelay(pins, 100e-6);
    VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 20.0e3);
    VI.SetInvalidMeasureValue(pins, -9999.9);
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

    if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
      // running on tester or HUT - Kelvin Alarm might be active depending on load board
      if ( dvrMgr->IsExtendedValidation() )
        std::cout << "Expect MEAS_ARM, ISINK and possibly KELVIN status to be active." << std::endl;
    }
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

    // Config
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
    if ( gangMultiplier < 2 ) {
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1));
    } else {
      CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDps1));
    }
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps1));
    if (!pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN)) {
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps16Compa));
      CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps16Compa));
    }
    if ( (0 == name.Length()) && (gangMultiplier < 2) ) {
      PinML pinsAltDps16("pinAltDps16");
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsAltDps16));
      CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER, VI.GetConfigI(pinsAltDps16));
    }

    // Connect
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

    // Trigger
    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
    CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_STEP));
    //CHECK_EQUAL(DPS1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));  // Not supported by DPS1 or DPS16

    // Clamps
    CHECK_EQUAL(100.0e-3, VI.GetClampImax(pins));

    // Force
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_CLOSE(1.0, VI.GetForceV(pins), DPS1_DOUBLE_LSB);
    CHECK_CLOSE(1.5, VI.GetForceVRange(pinsDps1), DPS1_DOUBLE_LSB);
    if (!pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN))
      CHECK_CLOSE(6.0, VI.GetForceVRange(pinsDps16Compa), DPS1_DOUBLE_LSB);

    // Measure
    CHECK_CLOSE(-9999.9, VI.GetInvalidMeasureValue(pins), 1e-10);
    CHECK_CLOSE(4.0, VI.GetMeasureVRange(pins), DPS1_DOUBLE_LSB);
    CHECK_CLOSE(200.0e-3 * gangMultiplier, VI.GetMeasureIRange(pins), DPS1_DOUBLE_LSB);
    CHECK_EQUAL(1024, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(100, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(100.0e-6, VI.GetMeasureDelay(pins), DPS1_DOUBLE_LSB);
    CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
    CHECK_CLOSE(DPS1_MED_FILTER_Fco, VI.GetMeasureFilterFrequency(pins), DPS1_MEASURE_FILTER_FREQ_TOLERANCE);
    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
    CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());

    // Ammeter & Load Compensation
    CHECK_EQUAL(5.0e-6, VI.GetCompensationVCload(pins));
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));

    // Misc
    CHECK_EQUAL(1.5, VI.GetTimeout());
    CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
    CHECK_EQUAL(false, VI.WaitForCharge(pins));
    IntM1D Alarms = VI.ReadAlarms(pins);
    if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
      // running on tester or HUT - Kelvin Alarm might be active depending on load board
      if ( Alarms.AnyGreater(VI_ALARM_NONE) )
        Breakpoint("EOT_Alarm");
      IntM1D ignore_alarm_mask(pins.GetNumPins(), ~(VI_ALARM_KELVIN_HIGH|VI_ALARM_KELVIN_LOW));
      Alarms &= ignore_alarm_mask;
    }
    CHECK_EQUAL(VI_ALARM_NONE, Alarms);
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins));
    CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins));
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_MIN, VI.GetKelvinAlarmThreshold(pinsDps1));
  }
  { // From condition of VI in its default state, check EOT doesn't change its state
    DumpDebug1("Testing EOT from Default state");
    DumpDebug1ML("Initialize");
    VI.Initialize(pins);

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

    // Config
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
    if ( gangMultiplier < 2 ) {
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps1));
    } else {
      CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDps1));
    }
    CHECK_EQUAL(DPS1_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps1));
    if (!pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN)) {
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsDps16Compa));
      CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER * gangMultiplier, VI.GetConfigI(pinsDps16Compa));
    }
    if ( (0 == name.Length()) && (gangMultiplier < 2) ) {
      PinML pinsAltDps16("pinAltDps16");
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetConfigV(pinsAltDps16));
      CHECK_EQUAL(DPS16_CLAMPI_SRC_MAX_USER, VI.GetConfigI(pinsAltDps16));
    }

    // Connect
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));

    // Trigger
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_STEP));
    //CHECK_EQUAL(DPS1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));  // Not supported by DPS1 or DPS16

    // Clamps
    CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangMultiplier, VI.GetClampImax(pins));

    // Force
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
    if (!pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN))
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps16Compa));
    if ( gangMultiplier < 2 )
      CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1));
    else
      CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetForceVRange(pinsDps1));

    // Measure
    CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
    CHECK_EQUAL(DPS1_MEASURE_VRANGE_DEF, VI.GetMeasureVRange(pins));
    CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));
    CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1), DPS1_DOUBLE_LSB);
    if (!pinsDps16Compa.VerifyBasicTypes(PINTYPE_NULL_PIN))
      CHECK_CLOSE(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa), DPS1_DOUBLE_LSB);
    CHECK_CLOSE(DPS1_MEASURE_FILTER_FREQ_DEF, VI.GetMeasureFilterFrequency(pins), DPS1_MEASURE_FILTER_FREQ_TOLERANCE);
    CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());

    // Ammeter & Load Compensation
    CHECK_EQUAL(HH_VCLOAD_DEF, VI.GetCompensationVCload(pins));
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));

    // Misc
    CHECK_EQUAL(1.0, VI.GetTimeout());
    CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
    CHECK_EQUAL(false, VI.WaitForCharge(pins));
    IntM1D Alarms = VI.ReadAlarms(pins);
    if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
      // running on tester or HUT - Kelvin Alarm might be active depending on load board
      if ( Alarms.AnyGreater(VI_ALARM_NONE) )
        Breakpoint("EOT_Alarm");
      IntM1D ignore_alarm_mask(pins.GetNumPins(), ~(VI_ALARM_KELVIN_HIGH|VI_ALARM_KELVIN_LOW));
      Alarms &= ignore_alarm_mask;
    }
    CHECK_EQUAL(VI_ALARM_NONE, Alarms);
    CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetRailVmax(pins));
    CHECK_EQUAL(DPS1_FORCEV_MIN, VI.GetRailVmin(pins));
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    CHECK_EQUAL(DPS1_KELVIN_ALARM_THRESHOLD_DEF, VI.GetKelvinAlarmThreshold(pins));
  }

  // run portion of the test that uses dynamic ganging on simulator EUT only
  if ( !isSim() || (SYS.GetProgramFileName().Length() != 0) || (1 < gangMultiplier) )
    return;

  PinML pinsDps1Gang1("pgDps1Gang1");
  PinML pinsDps1Gang2("pgDps1Gang2");
  PinML pinsDps1Gang4("pgDps1Gang4");
  PinML pinsDps1Gang8("pgDps1Gang8");
  CHECK(pinsDps1Gang1.Valid());
  CHECK(pinsDps1Gang2.Valid());
  CHECK(pinsDps1Gang4.Valid());
  CHECK(pinsDps1Gang8.Valid());

  if ( !pinsDps1Gang1.Valid() || !pinsDps1Gang2.Valid() || !pinsDps1Gang4.Valid() || !pinsDps1Gang8.Valid() )
    return;

  // Starting condition of the dynamic gangable pins is unganged (aka independent aka GangBy1) and in their default state
  CHECK_EQUAL(DPS1_FORCEV_MAX, VI.GetForceVRange(pinsDps1Gang1));

  // Test that EOT does not change the ganging or state of gang dependent properties of dynamically ganged items
  int const numScenarios(3);
  PinML pinsDG[numScenarios] = { "pgDps1Gang2", "pgDps1Gang4", "pgDps1Gang8" };

  for ( int ii(0), gangFactor(2); ii < numScenarios; ++ii, gangFactor <<= 1 ) {
    std::ostringstream testing;
    testing << "Testing EOT for Dynamically Ganged By " << gangFactor << " Pins in non-default state";
    DumpDebug1(testing.str());

    FloatM imax(DPS1_CLAMPI_SRC_MAX_USER * gangFactor);
    VI.SetConfig(pinsDG[ii], DPS1_FORCEV_MAX_HI, imax);

    FloatM irange(4.0 * gangFactor);  // 4.0=point between 2A and 8A ranges to cause selection of 8A range
    VI.SetMeasureIRange(pinsDG[ii], irange);
    CHECK_EQUAL(imax, VI.GetMeasureIRange(pinsDG[ii]));

    FloatM isrc(irange / 2);
    success = VI.SetClampsI(pinsDG[ii], isrc);
    CHECK_EQUAL(UTL_VOID, success);

    FloatM vCload(100e-6 * gangFactor);
    VI.SetBandwidthV(pinsDG[ii], VI_COMP_MIN_SETTLING_TIME, vCload);

    FloatM vForce(1.0);
    VI.ForceV(pinsDG[ii], vForce);

    FloatM1D vRange(VI.GetForceVRange(pinsDG[ii]));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, vRange);

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDG[ii]));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDG[ii]));
    CHECK_EQUAL(imax, VI.GetConfigI(pinsDG[ii]));
    CHECK_EQUAL(isrc, VI.GetClampImax(pinsDG[ii]));
    CHECK_EQUAL(vForce, VI.GetForceV(pinsDG[ii]));
    CHECK_EQUAL(vRange, VI.GetForceVRange(pinsDG[ii]));
    CHECK_EQUAL(imax, VI.GetMeasureIRange(pinsDG[ii]));
    CHECK_EQUAL(vCload, VI.GetCompensationVCload(pinsDG[ii]));

    VI.SetConfigIndependent(pinsDG[ii]);
  }

  // Cleanup from EOT Testing of pins in non-default state
  VI.Initialize(pinsDps1Gang1);

  for ( int ii(0), gangFactor(2); ii < numScenarios; ++ii, gangFactor <<= 1 ) {
    std::ostringstream testing;
    testing << "Testing EOT for Dynamically Ganged By " << gangFactor << " Pins in default state";
    DumpDebug1(testing.str());

    FloatM iMax(DPS1_CLAMPI_SRC_MAX_USER * gangFactor);
    VI.SetConfig(pinsDG[ii], DPS1_FORCEV_MAX_HI, iMax);

    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDG[ii]));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDG[ii]));
    CHECK_EQUAL(iMax, VI.GetConfigI(pinsDG[ii]));

    FloatM iSrc(DPS1_CLAMPI_SRC_DEF * gangFactor);
    CHECK_EQUAL(iSrc, VI.GetClampImax(pinsDG[ii]));

    FloatM vForce(DPS1_FORCEV_DEF);
    CHECK_EQUAL(vForce, VI.GetForceV(pinsDG[ii]));

    FloatM vRange(DPS1_FORCEV_MAX_HI);
    CHECK_EQUAL(vRange, VI.GetForceVRange(pinsDG[ii]));

    FloatM iRange(DPS1_MEASURE_IRANGE_DEF * gangFactor);
    CHECK_EQUAL(iRange, VI.GetMeasureIRange(pinsDG[ii]));

    FloatM vCload(HH_VCLOAD_DEF * gangFactor);
    CHECK_EQUAL(vCload, VI.GetCompensationVCload(pinsDG[ii]));

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinsDG[ii]));
    CHECK_EQUAL(DPS1_FORCEV_MAX_HI, VI.GetConfigV(pinsDG[ii]));
    CHECK_EQUAL(iMax, VI.GetConfigI(pinsDG[ii]));
    CHECK_EQUAL(iSrc, VI.GetClampImax(pinsDG[ii]));
    CHECK_EQUAL(vForce, VI.GetForceV(pinsDG[ii]));
    CHECK_EQUAL(vRange, VI.GetForceVRange(pinsDG[ii]));
    CHECK_EQUAL(iRange, VI.GetMeasureIRange(pinsDG[ii]));
    CHECK_EQUAL(vCload, VI.GetCompensationVCload(pinsDG[ii]));

    VI.SetConfigIndependent(pinsDG[ii]);
  }

  // Cleanup from EOT Testing
  VI.Initialize(pinsDps1Gang1);
}
#endif

#if Test_OnlineNegTest_MeasureAndTriggerSetup
// Test that Measure and Trigger setup requests fail when the measure engine is not idle
// - note in simulation mode, the measure engine (a firmware concept) is always in idle state. So all these measure & trigger requests will succeed.
//   however, the golden error file for the HUT (viDPS1xLIB.err) expects to see errors so the test will pass but report Mismatched Errors.
TEST(OnlineNegTest_MeasureAndTriggerSetup)
{
  // run only as HUT but runs both on simulator and tester (excludes running for GangCpuTrigger & Gang2HUT)
  StringS name = SYS.GetProgramFileName();
  if ( !enableOnlineNegativeTests || (name.Find("HUT", 0) < 0) || (0 < name.Find("Gang", 0)) ) {
    DumpDebug0("Skipping OnlineNegTest_MeasureAndTriggerSetup");
    return;
  } else {
    DumpDebug0("OnlineNegTest_MeasureAndTriggerSetup");
  }

  PinML pinsDps1("pgDps1");
  PinML pinsTrig("trigOutShared");

  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef(pinsTrig, "Sync1");

  // Setup a measurement using (default attributes) with step triggering so the measure engine is in armed state
  DumpDebug1ML("ConnectMeasureTrigger[Step]");
  VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_STEP, "Sync1");
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
  VI.StartMeasure(pinsDps1, VI_MEASURE_I, VI_MEASURE_AVERAGE);

  //  Report an error if the measure engine is not idle and a measure setup change (type, mode, period, samples, samplesAverageCount, range, filter) was requested
#if 0
  // note: SetInvalidMeasureValue & SetMeasureMethod are cache only properties (without validation). Hence no error generated if measure engine is not idle.
  DumpDebug1ML("SetInvalidMeasureValue");
  DumpDebug1ML("SetMeasureMethod");
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  VI.SetMeasureMethod(MEASURE_SERIAL);
  CHECK_EQUAL((isSim() ? MEASURE_SERIAL : MEASURE_PARALLEL), VI.GetMeasureMethod());
#endif

  DumpDebug1ML("StartMeasure");
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  VI.StartMeasure(pinsDps1, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  CHECK_EQUAL((isSim() ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE), VI.GetMeasureMode(pinsDps1));
  CHECK_EQUAL((isSim() ? VI_MEASURE_V : VI_MEASURE_I), VI.GetMeasureType(pinsDps1));

  DumpDebug1ML("SetMeasureDelay");
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  double const samplePeriod(DPS1_MEASURE_SAMPLE_PERIOD_DEF * 2);
  VI.SetMeasureDelay(pinsDps1, samplePeriod);
  CHECK_CLOSE((isSim() ? samplePeriod : DPS1_MEASURE_SAMPLE_PERIOD_DEF), VI.GetMeasureDelay(pinsDps1), DPS1_DOUBLE_LSB);

  DumpDebug1ML("SetMeasureSamples");
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  unsigned const sampleCount(DPS1_MEASURE_SAMPLES_MAX);
  VI.SetMeasureSamples(pinsDps1, sampleCount);
  CHECK_EQUAL((isSim() ? sampleCount : DPS1_MEASURE_SAMPLES_MIN), VI.GetMeasureSamples(pinsDps1));

  DumpDebug1ML("SetSamplesAverageCount");
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  unsigned const avgCount(DPS1_MEASURE_AVGCOUNT_MAX);
  VI.SetSamplesAverageCount(pinsDps1, avgCount);
  CHECK_EQUAL((isSim() ? avgCount : DPS1_MEASURE_AVGCOUNT_MIN), VI.GetSamplesAverageCount(pinsDps1));

  DumpDebug1ML("SetMeasureIRange");
  double mirange(200.0e-3);
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  VI.SetMeasureIRange(pinsDps1, mirange);
  CHECK_EQUAL((isSim() ? mirange : DPS1_MEASURE_IRANGE_DEF), VI.GetMeasureIRange(pinsDps1));

  DumpDebug1ML("SetMeasureVRange");
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  double const mVrange(DPS1_MEASURE_VRANGE_4V);
  VI.SetMeasureVRange(pinsDps1, mVrange);
  CHECK_EQUAL((isSim() ? mVrange : DPS1_MEASURE_VRANGE_DEF), VI.GetMeasureVRange(pinsDps1));

  DumpDebug1ML("SetMeasureFilter");
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  VI.SetMeasureFilter(pinsDps1, VI_FILTER_LOW_PASS, DPS1_SLOW_FILTER_Fco);
  CHECK_EQUAL((isSim() ? DPS1_SLOW_FILTER_Fco : DPS1_MEASURE_FILTER_FREQ_DEF), VI.GetMeasureFilterFrequency(pinsDps1));

  //  Report an error if the measure engine is not idle and a trigger setup change was requested
  DumpDebug1ML("DisconnectMeasureTrigger[Step]");
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  VI.DisconnectMeasureTrigger(pinsDps1, VI_TRIGGER_STEP);  // This should generate an error message and no change in trigger setup should occur
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL((isSim() ? CONNECT_OFF : CONNECT_ON), VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));

  DumpDebug1ML("ConnectMeasureTrigger[Start]");
  if ( !isSim() && isDebug() )
    std::cout << "Expect an error to be reported." << std::endl;
  VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_START, "Sync1");  // This should generate an error message and no change in trigger setup should occur
  CHECK_EQUAL((isSim() ? CONNECT_ON : CONNECT_OFF), VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL((isSim() ? CONNECT_OFF : CONNECT_ON), VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));

  // Restore state back to initialized condition
  DumpDebug1ML("ClearMeasurements");
  VI.ClearMeasurements(pinsDps1);
  if ( isSim() )
    VI.DisconnectMeasureTrigger(pinsDps1, VI_TRIGGER_START);
  DumpDebug1ML("DisconnectMeasureTrigger[Step]");
  VI.DisconnectMeasureTrigger(pinsDps1, VI_TRIGGER_STEP);
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_STEP));
  SYS.DisconnectSyncRef(pinsTrig);
  if ( isSim() )
    VI.InitializeMeasure(pinsDps1);
}
#endif

#if Test_NegativeTestsDPS16CompatiblityAndGang
// Because this test will activate invalid adapterboard definitions, it needs
// to be the last EUT test that is executed since Unison recovery from
// activation of invalid adapterboards in unit tests is flawed.
TEST(NegativeTestsDPS16CompatiblityAndGang)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping NegativeTestsDPS16CompatiblityAndGang");
    return;
  } else {
    DumpDebug0("NegativeTestsDPS16CompatiblityAndGang");
  }

  if ( gangMultiplier < 2 ) {
    DumpDebug1("Dps1 VI API to slaved master pin");
    // Test when the specified pin is not an active master pin (e.g. pinA dynamically ganged includes pinB, connect A, disconnect B)
    // N.B. Other API's should also be reporting errors for the similar scenario on pinB.
    PinML Dps1MasterPinML = "pin5Gangable";
    PinML Dps1SlavePinML = "pin6Slave";
    VI.SetConfig(Dps1MasterPinML, 1.5, 16.0);
    VI.Connect(Dps1MasterPinML, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(Dps1MasterPinML));
    //CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(Dps1SlavePinML));  // TODO - Fix needed in driver(slave status not being updated), this is failing
    VI.Disconnect(Dps1SlavePinML);  // This should fail
    //CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(Dps1SlavePinML));  // TODO - Once driver is fixed, this should pass
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(Dps1MasterPinML));
    VI.Disconnect(Dps1MasterPinML);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(Dps1MasterPinML));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(Dps1SlavePinML));
    VI.SetConfigIndependent(Dps1MasterPinML);

    DumpDebug1("Dps1 Pin already dynamically ganged");
    // Test when the specified pin is already dynamically ganged
    VI.SetConfig(Dps1MasterPinML, 1.5, 16.0);
    VI.SetConfig(Dps1MasterPinML, 1.5, 32.0);  // this should fail
    VI.SetConfigIndependent(Dps1MasterPinML);

    DumpDebug1("Dps1 Slave already dynamically ganged");
    // Test when dynamic ganging for the specified pin wants to use resources that were already dynamically ganged by some other pin
    PinML Dps1PinML = "pin7Gangable";
    VI.SetConfig(Dps1PinML, 1.5, 16.0);
    VI.SetConfig(Dps1MasterPinML, 1.5, 32.0);  // this should fail

    DumpDebug1("Dps1 SetConfigIndependent dynamically ganged incorrect state");
    // Test SetConfigIndependent() when the pins are connected & gated on
    VI.Connect(Dps1PinML, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(Dps1PinML, VI_GATE_ON);
    VI.SetConfigIndependent(Dps1PinML);  // this should fail
    VI.Gate(Dps1PinML, VI_GATE_OFF_LOZ);
    VI.Disconnect(Dps1PinML);
    VI.SetConfigIndependent(Dps1PinML);  // this should pass

    // Check errors generated for actions to potential master pins that are currently acting as a slave due to dynamic ganging
    VI.SetConfig(Dps1MasterPinML, 1.5, 32.0);  // No error expected for this request of a dynamic gang by 4 configuration
    VI.Connect(Dps1MasterPinML, VI_TO_DUT, VI_MODE_REMOTE);  // No error expected for this request which should connect master and it slaves

    // Test when the specified potential master pin is already acting as a slave to an active master
    DumpDebug1ML("Connect");
    VI.Connect(Dps1PinML, VI_TO_DUT, VI_MODE_REMOTE);  // error expected for this request to connect a pin currently slaved to a master
    DumpDebug1ML("Disconnect");
    VI.Disconnect(Dps1PinML);  // error expected for this request to disconnect a pin currently slaved to a master

    // TODO - Trigger, Clamps, Force, Gate, Measure, Compensation, Miscellaneous

    // Cleanup from Dynamic Ganging related tests
    VI.Disconnect(Dps1MasterPinML);  // no error expected for this request to disconnect master and its slaves
    VI.SetConfigIndependent(Dps1MasterPinML);  // no error expected for this request to disolve the dynamically ganged pins

    // Test error scenarios from SPR 167684 (DPS1x Use Model inconsistency w.r.t. DPS16 compatibility)
    DumpDebug1("Bad Adapter Board (DPS1,DPS16)");
    SetActiveAdapterboard("bad_lb_dps1_dps16");

    DumpDebug1("Bad Adapter Board (DPS16,DPS1)");
    SetActiveAdapterboard("bad_lb_dps16_dps1");

    DumpDebug1("Bad Adapter Board (DPS1d,DPS16)");
    SetActiveAdapterboard("bad_lb_dps1d_dps16");

    DumpDebug1("Bad Adapter Board (DPS1d,DPS1)");
    SetActiveAdapterboard("bad_lb_dps1d_dps1");

    DumpDebug1("Bad Adapter Board (DPS1,DPS1d)");
    SetActiveAdapterboard("bad_lb_dps1dps1d_dps16");

    DumpDebug1("Bad Adapter Board (DPS1,DPS1d,DPS16,DPS1)");
    SetActiveAdapterboard("bad_lb_dps1_dps1d_dps16_dps1");
  }

  DumpDebug1("Bad Adapter Board");
  SetActiveAdapterboard("bad_lb");
}
#endif

#if Test_GangVFVMCpuTrigger
// Test the Measure Routines on ganged pins: force voltage and measure voltage with CPU trigger
TEST(GangVFVMCpuTrigger)
{
  // run only as GangCpuTriggerHUT but runs both on simulator and tester
  StringS name = SYS.GetProgramFileName();
  if ( name.Find("GangCpuTriggerHUT", 0) < 0 ) {
    DumpDebug0("Skipping GangVFVMCpuTrigger");
    return;
  } else {
    DumpDebug0("GangVFVMCpuTrigger");
  }
  SITE firstSite = ActiveSites.Begin().GetValue();    
  int const gangFactor(2);
//  int numImas(SYS.GetNumberOfIMAModules());
  StringS needAdapterboard("my_gangBy2_lb"); // (numImas > 1) ? "my_gangBy2_lb_Mima" : "my_gangBy2_lb");
  StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
  Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard);
  CHECK(desiredAdapterboard.Valid());
  if ( !desiredAdapterboard.Valid() ) {
    std::cout << "Aborting - Can't find valid required Adapterboard " << needAdapterboard << std::endl;
    return;
  }
  if ( activeAdapterboard != desiredAdapterboard.GetName() ) {
    SetActiveAdapterboard(needAdapterboard);
    activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
    if ( activeAdapterboard != desiredAdapterboard.GetName() ) {
      std::cout << "Aborting - Failed to activate required Adapterboard " << needAdapterboard << std::endl;
      return;
    }
  }

  enum { vforceSize = 3, measModeSize = 2, measMethodSize = 2 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  const char* measMethodName[measMethodSize] = { "MEASURE_SERIAL", "MEASURE_PARALLEL" };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  double vForces[vforceSize]  = { 1.2,    4.0,    5.8 };
  double vfRanges[vforceSize] = { 1.5,    6.0,    6.0 };
  double vmRanges[vforceSize] = { 4.0,    4.0,    8.0 };
  double measRate[vforceSize] = { 4.0e-6, 7.0e-6, 10.0e-6 };
  int measSamples[vforceSize] = { 1,      4,      DPS1_MEASURE_AVGCOUNT_MAX+1 };

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  PinML pins("pgDps1Gang2_6v");
  int const numPins(pins.GetNumPins());

  FloatM1D utlVoidM1D(numPins);
  utlVoidM1D = UTL_VOID;
  FloatM2D utlVoidM2D(numPins);
  utlVoidM2D = UTL_VOID;
  FloatM1D Results;
  FloatM MResults;
  UnsignedM1D UnsignedResults;

  // Presume starting from initialized state
  VI.Gate(pins, VI_GATE_ON);

  for ( int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx ) {
    DumpDebug1(measMethodName[methodIdx]);
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

    for ( int modeIdx = 0; modeIdx < measModeSize; ++modeIdx ) {
      for ( int forceIdx = 0; forceIdx < vforceSize; ++forceIdx ) {
        // Clamp/Force setup
        DumpDebug1ML("Force");
        VI.Force(pins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], DPS1_MEASURE_IRANGE_DEF * gangFactor);
        TIME.Wait(0.002);  // wait for voltage to stabilize
        double const expectedVal(isSim() ? 0.0 : vForces[forceIdx]);
        //double const resolutionVal(expectedVal * 0.1); // 10% of expected value
        double const resolutionVal(0.1); // from Checker: uses 100mV

        DumpDebug1ML("StartMeasure");
        // start measure
        VI.StartMeasure(
            pins,
            VI_MEASURE_V,
            measModes[modeIdx],
            vmRanges[forceIdx],
            measSamples[forceIdx],
            measRate[forceIdx]);

        CHECK_EQUAL(vfRanges[forceIdx], VI.GetForceVRange(pins));
        CHECK_EQUAL(false, VI.Wait(pins));

        // read measurement results
        int expectedMeasureCount(isSim() ? 0 : (((VI_MEASURE_AVERAGE == measModes[modeIdx]) && (measSamples[forceIdx] <= DPS1_MEASURE_AVGCOUNT_MAX)) ? 1 : measSamples[forceIdx]));
        DumpDebug1ML("ReadMeasureCount");
        VI.ReadMeasureCount(pins, UnsignedResults, static_cast<UnsignedM>(UTL_VOID));
        CHECK_EQUAL(expectedMeasureCount, UnsignedResults);

        if ( VI_MEASURE_AVERAGE == measModes[modeIdx] ) {
          DumpDebug1ML("ReadMeasureAverage");
          VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
          DumpSamplesM1D(Results);
          CHECK_CLOSE(expectedVal, Results, resolutionVal);

          DumpDebug1ML("ReadMeasureSamples");
          FloatM2D ExpResults(numPins, measSamples[forceIdx], UTL_FAIL_VALUE);
          for ( int pdx(0); pdx < numPins; ++pdx ) {
            ExpResults[firstSite][pdx][0] = Results[firstSite][pdx];
            ExpResults[(SITE)(firstSite+1)][pdx][0] = Results[(SITE)(firstSite+1)][pdx];
          }
          FloatM2D M2DResults(numPins, measSamples[forceIdx]);
          // N.B. For VI_MEASURE_AVERAGE scenarios, if the number of samples captured is more than DPS1_MEASURE_AVGCOUNT_MAX and the
          //      number of samples requested to be read in ReadMeasureSamples() is less than that, then the average value reported via
          //      ReadMeasureSamples() might be different than the average reported via ReadMeasureAverage(). This is because the
          //      ReadMeasureSamples() will only process the number of samples it was requested to read.
          VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
          DumpSamplesM2D(M2DResults);  // The first M2DResults element should be the average value, others should be the MeasureInvalid value
          CHECK_CLOSE(ExpResults, M2DResults, DPS1_DOUBLE_LSB);
        } else {
          DumpDebug1ML("ReadMeasureSamples");
          FloatM2D M2DResults;
          VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
          DumpSamplesM2D(M2DResults);
          CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);

          DumpDebug1ML("ReadMeasureAverage");
          FloatM1D ExpResults(numPins, 0.0);
          for ( int pdx(0); pdx < numPins; ++pdx ) {
            for ( int sample(0); sample < measSamples[forceIdx]; ++sample ) {
              ExpResults[firstSite][pdx] += M2DResults[firstSite][pdx][sample];
              ExpResults[(SITE)(firstSite+1)][pdx] += M2DResults[(SITE)(firstSite+1)][pdx][sample];
            }
            ExpResults[firstSite][pdx] /= measSamples[forceIdx];
            ExpResults[(SITE)(firstSite+1)][pdx] /= measSamples[forceIdx];
          }
          VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
          DumpSamplesM1D(Results);  // each Results element should be the average value of the measured samples
          CHECK_CLOSE(ExpResults, Results, DPS1_DOUBLE_LSB);
        }

        DumpDebug1ML("Atomic StartMeasure");
        // start auto measure
        VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
        CHECK_EQUAL(false, VI.Wait(pins));

        // read measurement
        if ( VI_MEASURE_AVERAGE == measModes[modeIdx] ) {
          DumpDebug1ML("ReadMeasureAverage");
          VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
          DumpSamplesM1D(Results);
          CHECK_CLOSE(expectedVal, Results , resolutionVal);
        } else {
          DumpDebug1ML("ReadMeasureSamples");
          FloatM2D M2DResults;
          VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
          DumpSamplesM2D(M2DResults);
          CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
        }

        // start and read measurement
        if ( VI_MEASURE_AVERAGE == measModes[modeIdx] ) {
          DumpDebug1ML("MeasureVAverage");
          VI.MeasureVAverage(pins, Results, utlVoidM1D);
          DumpSamplesM1D(Results);
          CHECK_CLOSE(expectedVal, Results, resolutionVal);
        } else {
          DumpDebug1ML("MeasureVSamples");
          FloatM2D M2DResults;
          VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
          DumpSamplesM2D(M2DResults);
          CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
        }
      }
    }
  }
  VI.Initialize(pins);
}
#endif

#if Test_GangVFIMCpuTrigger
// Test the Measure Routines on ganged pins: force voltage and measure current with CPU trigger
// N.B. This test is highly specialized for gang by 2 adapter board pin definitions.
// Note: This test also covers automatic IClamp management relative to Vforce range, Imeas range and IClamp alarm circuitry
TEST(GangVFIMCpuTrigger)
{
  // run only as GangCpuTriggerHUT but runs both on simulator and tester
  StringS name = SYS.GetProgramFileName();
  if ( name.Find("GangCpuTriggerHUT", 0) < 0 ) {
    DumpDebug0("Skipping GangVFIMCpuTrigger");
    return;
  } else {
    DumpDebug0("GangVFIMCpuTrigger");
  }

  int const gangFactor(2);
//  int numImas(SYS.GetNumberOfIMAModules());
  StringS needAdapterboard("my_gangBy2_lb"); // (numImas > 1) ? "my_gangBy2_lb_Mima" : "my_gangBy2_lb");
  StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
  Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard);
  CHECK(desiredAdapterboard.Valid());
  if ( !desiredAdapterboard.Valid() ) {
    std::cout << "Aborting - Can't find valid required Adapterboard " << needAdapterboard << std::endl;
    return;
  }
  if ( activeAdapterboard != needAdapterboard ) {
    SetActiveAdapterboard(needAdapterboard);
    activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
    if ( activeAdapterboard != desiredAdapterboard.GetName() ) {
      std::cout << "Aborting - Failed to activate required Adapterboard " << needAdapterboard << std::endl;
      return;
    }
  }

  enum { vforceSize = 4, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  const char* measMethodName[measMethodSize] = { "MEASURE_SERIAL", "MEASURE_PARALLEL" };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  double const resistorVal(0.2);
  double vForces[vforceSize]  = { 1.4,    1.5,    1.0,    0.6 };
  double vfRanges[vforceSize] = { 1.5,    6.0,    1.5,    6.0 };
  double imRanges[vforceSize] = { 8.0,    8.0,    8.0,    2.0 };
  double measRate[vforceSize] = { 4.0e-6, 6.5e-6, 7.0e-6, 10.0e-6 };  // 6.5e-6 should result in 7us period being used
  int measSamples[measSampleSize] = { 1, 4 };

  LTXC::Core::HWContext hwc;
  LTXC::Core::Register &reg(hwc.getRegister());

  // Because this test does not depend on a loadboard, the resultant use of a cal resistor as the load for this test limits us to testing one ganged pin at a time.
  // Because this is a HUT, we only need to test a single ganged pin, whereas the checker would need to serially test each ganged pin.
  PinML pins("pin1");  // pgDps1Gang2

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM1D Results;
  FloatM FloatMResults;
  UnsignedM1D UnsignedResults;

  unsigned const regData_CAL_CONNECT(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN_WE);
  unsigned const regData_CAL_SW_CSR(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN_WE | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_PROG);

  unsigned long long const SENSEP_BUS_TO_8A_CAL_HS_CONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS_WE)    |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS);
  unsigned long long const SENSEN_BUS_TO_8A_CAL_LS_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS_WE)   |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS)) << 32;
  unsigned long long const P5V0_TO_8A_FET_ON_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON_WE)         |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON)) << 32;

  unsigned long long const calResistorConnect(SENSEP_BUS_TO_8A_CAL_HS_CONNECT | SENSEN_BUS_TO_8A_CAL_LS_CONNECT | P5V0_TO_8A_FET_ON_CONNECT);  // 200 mOhm

  unsigned long long const SENSEP_BUS_TO_8A_CAL_HS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS_WE);
  unsigned long long const SENSEN_BUS_TO_8A_CAL_LS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS_WE) << 32;
  unsigned long long const P5V0_TO_8A_FET_ON_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON_WE) << 32;

  unsigned long long const calResistorDisconnect(SENSEP_BUS_TO_8A_CAL_HS_DISCONNECT | SENSEN_BUS_TO_8A_CAL_LS_DISCONNECT | P5V0_TO_8A_FET_ON_DISCONNECT);  // 200m Ohm

  double const calSwitchTime(1.0e-3); // 1ms

  // Presume starting from initialized state (Imeas range = 2A)
  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));  // no alarms expected at this point

  Sites SaveSites = ActiveSites;
  for ( PinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1 ) {
      RunTime.SetActiveSites(*s1);
      utl_IPinML ipins(UTL_GetInternalPinML(*pinItr));
      ipins.DisableInvalidPins();
      for ( utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter ) {
        int slot = (*ipinIter).GetBoardSlot();
        int chan = (*ipinIter).GetBoardChannel();
        std::ostringstream slave;
        slave << "Slot" << slot << ".VI_" << (chan+2);
        const LTXC::Core::Resource slaveRsrc(slave.str());
        LTXC::Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());
        groupRsrc += slaveRsrc;
#if 0
        int site = (*ipinIter).GetSite();
        std::cout << "This is " << *pinItr << ", Site " << site << std::endl;
        std::cout << "    Which is IPin name " << ipinIter->GetPinName() << ", Slot " << slot << ", Chan " << chan << std::endl;
        std::cout << "    Resource=" << groupRsrc << std::endl;
#endif
        // Connect .2 Ohm cal resistor and the ganged channels being used to the HC cal bus
        // This will cause overcurrent alarm due to forcing uncalibrated 0V into a small resistance with default 10mA current clamp
        reg.setResource(groupRsrc);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorConnect & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorConnect >> 32) & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT | LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR  | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN);
        TIME.Wait(calSwitchTime);

        VI.Gate(*pinItr, VI_GATE_ON);

        for ( int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx ) {
          DumpDebug1(measMethodName[methodIdx]);
          VI.SetMeasureMethod(measMethods[methodIdx]);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

          for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
            // Clamp/Force setup
            double const vForce(vForces[forceIdx]);
            double const current_per_chan((vForce / resistorVal) / gangFactor);
            double const imGanged(current_per_chan * gangFactor);
            double const clampIsrc(imGanged * 1.1);
            double expectedVal(isSim() ? 0.0 : imGanged);
            //double const resolution(expectedVal * 0.1); // 10% of expected value
            double const resolution(imRanges[forceIdx] * 0.1); // from Checker: 10% of MI range

            DumpDebug1ML("Force");
            VI.Force(*pinItr, VI_FORCE_V, vForce, vfRanges[forceIdx], clampIsrc);
            TIME.Wait(0.002);  // wait for the voltage & current to stabilize

            // forceIdx 0, 1 : at this point both channels should be clamped and the overcurrent should not clear
            // forceIdx 2    : both channels should report they were clamped and the overcurrent should clear
            // forceIdx 3    : SPR 166367 - due to esoteric H/W behavior both channels intermittently report they were clamped and the overcurrent should clear
            IntS expectAlarms(((3 == forceIdx) || isSim()) ? VI_ALARM_NONE : (VI_ALARM_CLAMP|VI_ALARM_CLAMP_MAX));
            if ( 3 == forceIdx ) {
              IntM Alarms = VI.ReadAlarms(*pinItr, VI_ALARM_CLAMP|VI_ALARM_CLAMP_MAX);
              if ( Alarms.AnyGreater(VI_ALARM_NONE) ) {
                Breakpoint("forceIdx3.AlarmFound");
              }
            } else {
              CHECK_EQUAL(expectAlarms, VI.ReadAlarms(*pinItr, VI_ALARM_ALLBITS));
              if ( forceIdx < 2 ) {
                CHECK_EQUAL(expectAlarms, VI.ReadAlarms(*pinItr, VI_ALARM_NONE));
                if ( 0 == forceIdx ) {
                  DumpDebug1ML("SetMeasureIRange");
                  VI.SetMeasureIRange(*pinItr, imGanged);  // This should automatically increase the IClamp value to the point where the channels should no longer be clamped
                  TIME.Wait(0.002);  // wait for the voltage & current to stabilize
                  CHECK_EQUAL(expectAlarms, VI.ReadAlarms(*pinItr, VI_ALARM_ALLBITS));  // both channels should report they were clamped and the overcurrent should clear
                } else if ( 1 == forceIdx ) {
                  DumpDebug1("Current limited by FVRange");
                  // current clamp is limited in the driver to 2A per channel when FV range = 6v is being used
                  expectedVal = isSim() ? 0.0 : min(current_per_chan, 2.0) * gangFactor;
                }
              }
            }
            if ( 0 == (forceIdx & 1) )
              CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr));  // no alarms expected at this point

            for ( int modeIdx = 0; modeIdx < measModeSize; ++modeIdx ) {
              for ( int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx ) {
                DumpDebug1ML("StartMeasure");
                // start measure
                VI.StartMeasure(
                    *pinItr,
                    VI_MEASURE_I,
                    measModes[modeIdx],
                    imGanged,
                    measSamples[sampleIdx],
                    measRate[forceIdx]);

                CHECK_EQUAL(false, VI.Wait(*pinItr));

                // read measurement results
                int expectedMeasureCount(isSim() ? 0 : ((VI_MEASURE_AVERAGE == measModes[modeIdx]) ? 1 : measSamples[sampleIdx]));
                DumpDebug1ML("ReadMeasureCount");
                VI.ReadMeasureCount(*pinItr, UnsignedResults, static_cast<UnsignedM>(UTL_VOID));
                CHECK_EQUAL(expectedMeasureCount, UnsignedResults);

                if ( VI_MEASURE_AVERAGE == measModes[modeIdx] ) {
                  DumpDebug1ML("ReadMeasureAverage");
                  VI.ReadMeasureAverage(*pinItr, Results, utlVoidM1D);
                  DumpSamplesM1D(Results);
                  CHECK_CLOSE(expectedVal, Results, resolution);
                } else {
                  DumpDebug1ML("ReadMeasureSamples");
                  FloatM2D M2DResults;
                  VI.ReadMeasureSamples(*pinItr, M2DResults, utlVoidM2D);
                  DumpSamplesM2D(M2DResults);
                  CHECK_CLOSE(expectedVal, M2DResults, resolution);
                }

                DumpDebug1ML("Atomic StartMeasure");
                // start auto measure
                VI.StartMeasure(*pinItr, VI_MEASURE_I, measModes[modeIdx]);
                CHECK_EQUAL(false, VI.Wait(*pinItr));

                // read measure
                if ( VI_MEASURE_AVERAGE == measModes[modeIdx] ) {
                  DumpDebug1ML("ReadMeasureAverage");
                  VI.ReadMeasureAverage(*pinItr, Results,  utlVoidM1D);
                  DumpSamplesM1D(Results);
                  CHECK_CLOSE(expectedVal, Results , resolution);
                } else {
                  DumpDebug1ML("ReadMeasureSamples");
                  FloatM2D M2DResults;
                  VI.ReadMeasureSamples(*pinItr, M2DResults, utlVoidM2D);
                  DumpSamplesM2D(M2DResults);
                  CHECK_CLOSE(expectedVal, M2DResults, resolution);
                }

                // start and read measure
                if ( VI_MEASURE_AVERAGE == measModes[modeIdx] ) {
                  DumpDebug1ML("MeasureIAverage");
                  VI.MeasureIAverage(*pinItr, Results, utlVoidM1D);
                  DumpSamplesM1D(Results);
                  CHECK_CLOSE(expectedVal, Results, resolution);
                } else {
                  DumpDebug1ML("MeasureISamples");
                  FloatM2D M2DResults;
                  VI.MeasureISamples(*pinItr, M2DResults, utlVoidM2D);
                  DumpSamplesM2D(M2DResults);
                  CHECK_CLOSE(expectedVal, M2DResults , resolution);
                }
              }
            }
          }
        }
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr));  // no alarms expected at this point
        VI.Initialize(*pinItr);
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr));  // no alarms expected at this point

        // Disconnect the cal resistor and the ganged channels that were used from HC cal bus
        reg.setResource(groupRsrc);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorDisconnect & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorDisconnect >> 32) & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR);
        TIME.Wait(calSwitchTime);
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(*pinItr));  // no alarms expected at this point
      }
    }
  }
  if ( 0 < SaveSites.GetNumSites() )
    RunTime.SetActiveSites(SaveSites);
}
#endif

#if Test_ForceIclamp
// TODO - Add a HUT test of the 27 various transitions of FV, FVR and Isrc to confirm driver clamp alarm reduction behavior
#endif

#if Test_Sequencer
// Test order dependency occurs here.
// This test is expected to be the first viDPS1xGang2HUT test executed (it cares about the hardware state from the program load phase)
TEST(Sequencer)
{
  // run only as Gang2HUT but runs both on simulator and tester
  StringS name = SYS.GetProgramFileName();
  if ( (name.Find("Gang2HUT", 0) < 0) && (name.Find("Gang2SeqHUT", 0) < 0) ) {
    DumpDebug0("Skipping Sequencer");
    return;
  } else {
    DumpDebug0("Sequencer");
  }

//  int numImas(SYS.GetNumberOfIMAModules());
  StringS needAdapterboard("my_gangBy2_lb"); // (numImas > 1) ? "my_gangBy2_lb_Mima" : "my_gangBy2_lb");
  StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
  Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard);
  CHECK(desiredAdapterboard.Valid());
  if ( !desiredAdapterboard.Valid() ) {
    std::cout << "Aborting - Can't find valid required Adapterboard " << needAdapterboard << std::endl;
    return;
  }
  // As per Mark Deome, needed to create the Gang2HUT that has the needAdapterboard as the default because Unison had trouble in UnitTestSetupObjects
  // if the active Adapterboard was dynamically changed by the unit test. It complained that the source pins were either Invalid or Missing.
  if ( activeAdapterboard != needAdapterboard ) {
    std::cout << "Aborting - Incorrect Adapterboard is active '" << activeAdapterboard << "'. Default Adapterboard should be " << needAdapterboard << std::endl;
    return;
  }
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << activeAdapterboard << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;

  if ( !avoidSEQ ) SEQ.DeleteAll();

  // Because this test does not depend on a loadboard, the resultant use of a cal resistor as the load for this test limits us to testing one pin/site at a time.
  // Triggers are only valid for DPS1 pins
  // Because this is a HUT, we only need to test a single ganged pin, whereas the checker would need to serially test each ganged pin.
  PinML pins("pin1");  // pgDps1Gang2
  PinML pinsTrig("trigOutShared");

  int   num_pins = pins.GetNumPins();

  LTXC::Core::HWContext hwc;
  LTXC::Core::Register &reg(hwc.getRegister());
  LTXC::Core::Resource thcRsrc("IMA0_THC"); // for later waitForTag of step trigger loops

  unsigned const regData_CAL_CONNECT(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN_WE);
  unsigned const regData_CAL_SW_CSR(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN_WE | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_PROG);

  unsigned long long const SENSEP_BUS_TO_2A_CAL_HS_CONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS_WE)    |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS);
  unsigned long long const SENSEN_BUS_TO_2A_CAL_LS_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS_WE)   |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS)) << 32;
  unsigned long long const P5V0_TO_2A_FET_ON_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON_WE)         |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON)) << 32;

  unsigned long long const calResistorConnect(SENSEP_BUS_TO_2A_CAL_HS_CONNECT | SENSEN_BUS_TO_2A_CAL_LS_CONNECT | P5V0_TO_2A_FET_ON_CONNECT);  // 3 Ohm

  unsigned long long const SENSEP_BUS_TO_2A_CAL_HS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS_WE);
  unsigned long long const SENSEN_BUS_TO_2A_CAL_LS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS_WE) << 32;
  unsigned long long const P5V0_TO_2A_FET_ON_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON_WE) << 32;

  unsigned long long const calResistorDisconnect(SENSEP_BUS_TO_2A_CAL_HS_DISCONNECT | SENSEN_BUS_TO_2A_CAL_LS_DISCONNECT | P5V0_TO_2A_FET_ON_DISCONNECT);  // 3 Ohm

  double const resistorVal(3.0);  // 3 Ohm
  double const calSwitchTime(1.0e-3); // 1ms

  // Presume starting from initialized/default state (VI and SEQ)
  DumpDebug1ML("SEQ.GetTimeout");
  FloatS SeqTimeout = SEQ.GetTimeout();
  CHECK_EQUAL(120.0, SeqTimeout);

  // Check that the board initialization from the program load phase resulted in no alarms being active.
  // If there are any alarms at this point, report the failure but don't try to clear them at this time.
  DumpDebug1ML("ReadAlarms");
  IntM1D Alarms = VI.ReadAlarms(pins, VI_ALARM_NONE);
  if ( Alarms.AnyGreater(VI_ALARM_NONE) ) {
    Breakpoint("InitAlarmsFound");
  }
  CHECK_EQUAL(VI_ALARM_NONE, Alarms);

  unsigned const forceSwAvgCount(DPS1_MEASURE_AVGCOUNT_MAX+1);  // measSamples greater than or equal to this value will cause the S/W to perform the sum of the samples
  enum { trigSrcSize = 3, vforceSize = 2, measTypeSize = 2, measModeSize = 2, measRateSize = 2, measSampleSize = 2, measAvgCountSize = 2 };
  VI_TRIGGER_TYPE const trigSrc[trigSrcSize] =    { VI_TRIGGER_GATE, VI_TRIGGER_START, VI_TRIGGER_STEP };  // VI_TRIGGER_GATE flags that CPU trigger should be used
  const char* trigSrcStr[trigSrcSize] =           { "Tcpu", "Tstart", "Tstep" };
  VI_MEASURE_TYPE const measType[measTypeSize] =  { VI_MEASURE_V, VI_MEASURE_I };
  const char* measTypeStr[measTypeSize] =         { "MV", "MI" };
  VI_MEASURE_MODE const measMode[measModeSize] =  { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  const char* measModeStr[measModeSize] =         { "avg", "samples" };
  double const vForce[vforceSize]  =              { 0.3,    5.1 };
  double const vfRange[vforceSize] =              { 1.5,    6.0 };
  double const vmRange[vforceSize] =              { 4.0,    8.0 };
  double const iExpect[vforceSize] =              { 0.1,    1.7 };  // = vForce[i] / resistorVal
  double const imRange[vforceSize] =              { 0.2,    2.0 };
  double const settleTime[vforceSize] =           { 6.0e-3, 8.0e-3 };  // originally 2ms, checker uses 5.3ms for low, 7.56ms for high
  double const measRate[measRateSize] =           { 4.0e-6, 10.0e-6 };
  const char* measRateStr[measRateSize] =         { "4us",  "10us" };
  unsigned const measSamples[measSampleSize] =    { 10, forceSwAvgCount };
  unsigned const measAvgCount[measAvgCountSize] = { 1, 10 };

#if defined(TEST_WITHOUT_LOADBOARD)
  //VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
#endif

  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef(pinsTrig, "Sync1");

  std::ostringstream testing;
  Sites SaveSites = ActiveSites;
  for ( PinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1 ) {
      RunTime.SetActiveSites(*s1);
      utl_IPinML ipins(UTL_GetInternalPinML(*pinItr));
      ipins.DisableInvalidPins();
      for ( utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter ) {
        LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
        LTXC::Core::Resource groupRsrc(rsrc);

        int site = (*ipinIter).GetSite();
        int slot = (*ipinIter).GetBoardSlot();
        int chan = (*ipinIter).GetBoardChannel();
        std::ostringstream slave;
        slave << "Slot" << slot << ".VI_" << (chan+2);
        const LTXC::Core::Resource slaveRsrc(slave.str());
        groupRsrc += slaveRsrc;
#if 0
        std::cout << "This is " << *pinItr << ", Site " << site << std::endl;
        std::cout << "    Which is IPin name " << ipinIter->GetPinName() << ", Slot " << slot << ", Chan " << chan << std::endl;
        std::cout << "    Resource=" << groupRsrc << std::endl;
#endif
        // Connect 3 Ohm cal resistor and the channel(s) being used to the HC cal bus
        // This will probably cause overcurrent alarm due to forcing uncalibrated 0V into a small resistance with default 10mA current clamp
        reg.setResource(groupRsrc);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorConnect & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorConnect >> 32) & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT | LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR  | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN);
        TIME.Wait(calSwitchTime);

        unsigned scenario(0);

        for ( int trigSrcIdx = 0; trigSrcIdx < trigSrcSize; ++ trigSrcIdx ) {
#if 1
          double const trigErrGuardband((VI_TRIGGER_STEP == trigSrc[trigSrcIdx]) ? DPS1_WAIT_ADC_READY_TIME : 0.0);
#else
          double const trigErrGuardband(0.0);
#endif
          if ( VI_TRIGGER_GATE != trigSrc[trigSrcIdx] ) {
            DumpDebug1ML("ConnectMeasureTrigger");
            VI.ConnectMeasureTrigger(pins, trigSrc[trigSrcIdx], "Sync1");
          }
          for ( int measTypeIdx = 0; measTypeIdx < measTypeSize; ++measTypeIdx ) {
            for ( int measModeIdx = 0; measModeIdx < measModeSize; ++measModeIdx ) {
              for ( int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx ) {
                unsigned const expectedMeasureCount(((VI_TRIGGER_STEP != trigSrc[trigSrcIdx]) &&
                                                     (VI_MEASURE_AVERAGE == measMode[measModeIdx]) &&
                                                     (measSamples[sampleIdx] <= DPS1_MEASURE_AVGCOUNT_MAX)) ? 1 : measSamples[sampleIdx]);
                for ( int rateIdx = 0; rateIdx < measRateSize; ++rateIdx ) {
                  for ( int avgCountIdx = 0; avgCountIdx < measAvgCountSize; ++avgCountIdx ) {
                    unsigned const nTrigNeeded((VI_TRIGGER_STEP == trigSrc[trigSrcIdx]) ? measSamples[sampleIdx] : 1);
                    double const Fs((VI_TRIGGER_STEP == trigSrc[trigSrcIdx]) ? ((1 == measAvgCount[avgCountIdx]) ? measRate[rateIdx] : DPS1_MEASURE_SAMPLE_PERIOD_MIN)
                                                                             : ((VI_MEASURE_AVERAGE == measMode[measModeIdx]) && (measSamples[sampleIdx] <= DPS1_MEASURE_AVGCOUNT_MAX))
                                                                               ? DPS1_MEASURE_SAMPLE_PERIOD_MIN : measRate[rateIdx]);
                    // For VI_TRIGGER_STEP - if triggers occur faster than (measAvgCount[avgCountIdx] * DPS1_MEASURE_SAMPLE_PERIOD_MIN) a trigger error will occur.
                    // Note: on DxV systems or CentOS 7 and optimized builds, when avoidSEQ is true and without trigErrGuardband, trigger errors get reported for various scenarios.
                    //       Investigation of the TIME.Wait(samplePeriod) indicated it did not return prematurely. This could indicate a latent firmware problem.
                    double const samplePeriod((VI_TRIGGER_STEP == trigSrc[trigSrcIdx]) ? (trigErrGuardband + (measAvgCount[avgCountIdx] * Fs)) : Fs);
                    double const acqTime(samplePeriod * measSamples[sampleIdx]);  // used for CPU and Start Trigger types
                    for ( int forceIdx = 0; forceIdx < vforceSize; ++forceIdx ) {
                      if ( skipSeqScenario(++scenario) )
                        continue;
                      double const current_per_chan((vForce[forceIdx] / resistorVal) / gangMultiplier);
                      double const clampIsrc((current_per_chan * gangMultiplier) * 1.1);
                      double const expectedVal((VI_MEASURE_V == measType[measTypeIdx]) ? vForce[forceIdx] : (current_per_chan * gangMultiplier));
                      // Uncalibrated tolerance(from checker): MV = 100mV, MI = 10% of MI range
                      double const resolution((VI_MEASURE_V == measType[measTypeIdx]) ? 0.1 : (imRange[forceIdx] * 0.1));
                      UnsignedM1D iresult1D(num_pins, 0);
                      FloatM1D fresult1D(num_pins, -10.0);
                      FloatM1D fresult1Dexp(num_pins, expectedVal);
                      FloatM2D fresult2D(num_pins, measSamples[sampleIdx], -20.0);
                      FloatM2D fresult2Dexp(num_pins, measSamples[sampleIdx], expectedVal);
                      std::ostringstream description;
                      description << "HH_VI_Seq" << scenario << "=" << trigSrcStr[trigSrcIdx] << "," << measTypeStr[measTypeIdx] << measModeStr[measModeIdx]
                                  << ",Ns=" << measSamples[sampleIdx] << ",P=" << measRateStr[rateIdx] << ",AC=" << measAvgCount[avgCountIdx] << ",FV=" << vForce[forceIdx];
#if 0
                      description << "; [Fs=" << setprecision(9) << Fs << ",SP=" << setprecision(9) << samplePeriod << ",AT=" << setprecision(9) << acqTime << "]" << setprecision(0);
#endif

#ifdef ENABLE_SEQ_TESTING
                      BoolS seqTimeout(false);
                      BoolM viTimeout(false);

                      if ( !avoidSEQ ) {
                        testing.str("");
                        testing << "SEQ Recording " << description.str();
                        DumpDebug1(testing.str());
                        SEQ.BeginRecording(description.str().c_str());
                      } else {
                        DumpDebug1(description.str());
                      }

                      DumpDebug1ML("SetMeasureIRange");
                      VI.SetMeasureIRange(pins, clampIsrc);  // Let the driver choose the MI range that will accommodate the current clamp

                      DumpDebug1ML("SetClampsI");
                      //VI.SetClampsI(pins, clampIsrc);
                      VI.SetClampsI(pins, imRange[forceIdx]);  // Try setting the clamp to the max possible for the expected current range

                      DumpDebug1ML("ForceV");
                      VI.ForceV(pins, vForce[forceIdx]);

                      DumpDebug1ML("Gate On");
                      VI.Gate(pins, VI_GATE_ON);

                      // wait for the voltage & current to stabilize
                      if ( !avoidSEQ ) {
                        SEQ.Wait(settleTime[forceIdx]);
                      } else {
                        TIME.Wait(settleTime[forceIdx]);
                        Breakpoint("StartMeas");
                      }

                      DumpDebug1ML("StartMeasure");
                      VI.StartMeasure(pins, measType[measTypeIdx], measMode[measModeIdx], expectedVal, measSamples[sampleIdx], measRate[rateIdx], measAvgCount[avgCountIdx]);
                      if ( VI_TRIGGER_GATE == trigSrc[trigSrcIdx] ) {
                        // wait for the CPU triggered measurement to complete
                        if ( !avoidSEQ ) {
                          SEQ.Wait(acqTime);
                        } else {
                          TIME.Wait(acqTime);
                        }
                      } else {
                        // Using Start or Step trigger
                        if ( avoidSEQ && isDebugTrig() ) {
                          LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
                          LTXC::Core::TesterBusIf().displayEvents(std::cout);
                        }
                        // Issue the number of triggers needed to complete the measurement at a rate that will not cause a trigger error
                        for ( unsigned idx(0); idx < nTrigNeeded; ++idx ) {
                          SYS.GenerateTrigger(pinsTrig);
                          if ( VI_TRIGGER_STEP == trigSrc[trigSrcIdx] ) {
                            if ( !avoidSEQ ) {
                              SEQ.Wait(samplePeriod);
                            } else {
                              reg.setResource(thcRsrc);
                              reg.waitForTag(reg.getTag(0));
                              TIME.Wait(samplePeriod);
                            }
                          }
                        }
                        if ( VI_TRIGGER_START == trigSrc[trigSrcIdx] ) {
                          // wait for the measurement to complete
                          if ( !avoidSEQ ) {
                            SEQ.Wait(acqTime);
                          } else {
                            TIME.Wait(acqTime);
                          }
                        }
                        if ( avoidSEQ ) {
                          Breakpoint("MeasDone");
                          if ( isDebugTrig() ) {
                            LTXC::Core::TesterBusIf().displayEvents(std::cout);
                            reg.setResource(rsrc);
                            std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
                            std::cout<<"SAMP_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_SIZE)
                                     <<" AVG_SIZE="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::AVG_SIZE)
                                     <<" SAMP_INT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_INT)
                                     <<"\tSAMP_CNT="<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::SAMP_CNT)<<std::endl;
                            std::cout<<"MEAS_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_DPS1::SEG1::HHOG::MEAS_CSR)<<std::dec<<std::endl;
                          }
                        }
                      }

                      DumpDebug1ML("Gate Off");
                      VI.Gate(pins, VI_GATE_OFF_LOZ);

                      // NOTE: Performing multiple measurements without an intervening read of the prior measurement results will cause the prior measurement results to be lost.
                      //       Measurement results are only available for the last measurement performed.

                      if ( !avoidSEQ ) {
                        SEQ.EndRecording();
                        testing.str("");
                        testing << "> SEQ.Start " << description.str();
                        DumpDebug1(testing.str());
                        Breakpoint("SeqStart");
                        SEQ.Start(description.str().c_str());
                        DumpDebug1ML("SEQ.Wait");
                        seqTimeout = SEQ.Wait();
                        CHECK_EQUAL(false, seqTimeout);
                        if ( seqTimeout ) {
                          DumpSeqTimeout(description.str());
//                          LTXC::Core::Register &reg2(hwc.getRegister());
//                          std::cout << reg2.getRegisterBusName() << std::endl;
//                          LTXC::Core::DataSeqCoordinator *dscptr(dynamic_cast<LTXC::Core::DataSeqCoordinator *>(&reg2));
//                          if(dscptr != NULL)
//                            dscptr->display(hwc);
                          Breakpoint("SeqTimedOut");
                          SEQ.Stop();
                        }
                      } else {
                        DumpDebug1ML("VI.Wait");
                        viTimeout = VI.Wait(*pinItr);
                        CHECK_EQUAL(false, viTimeout);
                      }
#endif
                      // Read Back the results and check them for correctness
                      DumpDebug1ML("ReadAlarms");
                      IntM Alarms = VI.ReadAlarms(*pinItr, (VI_ALARM_CLAMP|VI_ALARM_CLAMP_MAX));
                      Alarms = VI.ReadAlarms(*pinItr, VI_ALARM_NONE);
                      CHECK_EQUAL(VI_ALARM_NONE, Alarms);
                      if ( Alarms.AnyGreater(VI_ALARM_NONE) )
                        Breakpoint("Alarm");

                      DumpDebug1ML("ReadMeasureCount");
                      VI.ReadMeasureCount(pins, iresult1D, expectedMeasureCount);
                      CHECK_EQUAL(expectedMeasureCount, iresult1D);
                      if ( iresult1D.AnyLess(expectedMeasureCount) || iresult1D.AnyGreater(expectedMeasureCount) )
                        Breakpoint("MeasCountErr");

                      if ( VI_MEASURE_AVERAGE == measMode[measModeIdx] ) {
                        DumpDebug1ML("ReadMeasureAverage");
                        VI.ReadMeasureAverage(pins, fresult1D, fresult1Dexp);
                        CHECK_CLOSE(fresult1Dexp, fresult1D, resolution);
                        DumpSamplesM1D(fresult1D);
                        if ( fresult1D.AnyLess(expectedVal-resolution) || fresult1D.AnyGreater(expectedVal+resolution) )
                          Breakpoint("MeasAvgErr");
                      } else {
                        DumpDebug1ML("ReadMeasureSamples");
                        VI.ReadMeasureSamples(pins, fresult2D, fresult2Dexp);
                        CHECK_CLOSE(fresult2Dexp, fresult2D, resolution);
                        DumpSamplesM2D(fresult2D);
                        if ( fresult2D.AnyLess(expectedVal-resolution) || fresult2D.AnyGreater(expectedVal+resolution) )
                          Breakpoint("MeasSampleErr");
                      }
                      Breakpoint("ReadResults");
                    } // forceIdx
                  } // avgCountIdx
                } // rateIdx
              } // sampleIdx
            } // measModeIdx
          } // measTypeIdx
          if ( VI_TRIGGER_GATE != trigSrc[trigSrcIdx] ) {
            DumpDebug1ML("DisconnectMeasureTrigger");
            VI.DisconnectMeasureTrigger(pins, trigSrc[trigSrcIdx]);
          }
        } // trigSrcIdx

        // restore to default setup
        DumpDebug1ML("Initialize");
        VI.Initialize(pins);
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        CHECK_EQUAL(DPS1_MEASURE_IRANGE_DEF * gangMultiplier, VI.GetMeasureIRange(pins));
        CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(DPS1_MEASURE_AVGCOUNT_MIN, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), DPS1_DOUBLE_LSB);
        //CHECK_EQUAL(DPS1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
        CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
        CHECK_EQUAL(DPS1_CLAMPI_SRC_DEF * gangMultiplier, VI.GetClampImax(pins));
        CHECK_EQUAL(1.0, VI.GetTimeout());

        // Disconnect the cal resistor and the channels that were used from HC cal bus
        reg.setResource(groupRsrc);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorDisconnect & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorDisconnect >> 32) & 0xFFFFFFFF));
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT);
        reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR);
        TIME.Wait(calSwitchTime);
      }
    }
  }
  if ( 0 < SaveSites.GetNumSites() )
    RunTime.SetActiveSites(SaveSites);
  if ( !avoidSEQ ) SEQ.DeleteAll();
  SYS.DisconnectSyncRef(pinsTrig);
}
#endif

#if Test_MSITE_MI
// This test is not a standard HUT test. It requires a load to be present for the pins (ganged channels) connected to the DUT
TEST(MSITE_MI)
{
  // run only as Gang8HUT but runs both on simulator and tester
  StringS name = SYS.GetProgramFileName();
  if ( name.Find("Gang8HUT", 0) < 0 ) {
    DumpDebug0("Skipping MSITE_MI");
    return;
  } else {
    DumpDebug0("MSITE_MI");
  }

  StringS needAdapterboard("my_gangBy8_lb");
  StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
  Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard);
  CHECK(desiredAdapterboard.Valid());
  if ( !desiredAdapterboard.Valid() ) {
    std::cout << "Aborting - Can't find valid required Adapterboard " << needAdapterboard << std::endl;
    return;
  }

  PinML TestPins("pin1");  // pgAll, pgDps1, pgDps1Gang8

#if 1  // Apps equivalant algorithm
  double iMax(64.0);
#if defined(TEST_WITHOUT_LOADBOARD)
  double fvMax(1.0);
  double rLoad(0.2);
#else
  double fvMax(2.0);
  double rLoad(1.0);
#endif
  double expectCurr(fvMax / rLoad);
  //VI.SetConfig(TestPins, fvMax, iMax);  // Gang by 8 should result from this call

  FloatM v_avgResult;
  FloatM i_avgResult;
  FloatM simulatedValue(UTL_VOID);

  FloatM2D v_samples;
  FloatM2D i_samples;

  // Delay, Samples, AvgCount, Period, Filter, Vrange, Irange
  double delay(1.0e-3);
  UnsignedM samples(100);    // 1 - 4096
  UnsignedM avgCount(1);    // 1 - 256
  FloatM period(5e-6);     // 4us - 2mS
  FloatM filterFreq(396e3);  // 16kHz[3], 83kHz[0], 250kHz[2], 397kHz[1]=Bypass
  FloatM mvrange(4.0);      // 4.0[0], 8.0[1]
  FloatM mirange(2.0);      // 20uA[6], 200uA[5], 2mA[4], 20mA[3], 200mA[2], 2A[1], 8A[0]

  VI.SetMeasureSamples(TestPins, samples);
  VI.SetSamplesAverageCount(TestPins, avgCount);
  VI.SetMeasureDelay(TestPins, period);
  VI.SetMeasureFilter(TestPins, VI_FILTER_LOW_PASS, filterFreq);
  VI.SetMeasureVRange(TestPins, mvrange);
  VI.SetMeasureIRange(TestPins, mirange);

#if defined(TEST_WITHOUT_LOADBOARD)
// This is a dual site program with each site connected to the same load (1 load shared by both sites)
  double expectSiteCurr(expectCurr / 2.0);

  // Connect all the channels to the Calbus and a Cal Load Resistor
  LTXC::Core::HWContext hwc;
  LTXC::Core::Register &reg(hwc.getRegister());
  utl_IPinML ipins(UTL_GetInternalPinML(TestPins));
  ipins.DisableInvalidPins();
  LTXC::Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

  unsigned const regData_CAL_CONNECT(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN_WE);
  unsigned const regData_CAL_SW_CSR(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN_WE | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_PROG);

  unsigned long long const SENSEP_BUS_TO_8A_CAL_HS_CONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS_WE)    |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS);
  unsigned long long const SENSEN_BUS_TO_8A_CAL_LS_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS_WE)   |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS)) << 32;
  unsigned long long const P5V0_TO_8A_FET_ON_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON_WE)         |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON)) << 32;

  unsigned long long const calResistorConnect(SENSEP_BUS_TO_8A_CAL_HS_CONNECT | SENSEN_BUS_TO_8A_CAL_LS_CONNECT | P5V0_TO_8A_FET_ON_CONNECT);  // 200 mOhm

  unsigned long long const SENSEP_BUS_TO_8A_CAL_HS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS_WE);
  unsigned long long const SENSEN_BUS_TO_8A_CAL_LS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS_WE) << 32;
  unsigned long long const P5V0_TO_8A_FET_ON_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON_WE) << 32;

  unsigned long long const calResistorDisconnect(SENSEP_BUS_TO_8A_CAL_HS_DISCONNECT | SENSEN_BUS_TO_8A_CAL_LS_DISCONNECT | P5V0_TO_8A_FET_ON_DISCONNECT);  // 200m Ohm

  double const calSwitchTime(1.0e-3); // 1ms

  // Connect .2 Ohm cal resistor and the ganged channels being used to the HC cal bus
  // This will probably cause overcurrent alarm due to forcing uncalibrated 0V into a small resistance with default 10mA current clamp
  reg.setResource(groupRsrc);
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorConnect & 0xFFFFFFFF));
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorConnect >> 32) & 0xFFFFFFFF));
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT | LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN);
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR  | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN);
  TIME.Wait(calSwitchTime);
#else
// This is a dual site program with each site connected to their own load
  double expectSiteCurr(expectCurr);
  VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);
  TIME.Wait(10.0e-3);
#endif

  double expectChanCurr(expectSiteCurr / 8.0);
  double iclamp(expectSiteCurr);

  VI.Force(TestPins, VI_FORCE_V, fvMax, fvMax, iclamp);
  VI.Gate(TestPins, VI_GATE_ON);
  TIME.Wait(delay);

  //DumpDebug1("MeasureVSamples");
  //VI.MeasureVSamples(TestPins[0], v_samples, simulatedValue);
  //DumpCapture(v_samples);

  DumpDebug1("MeasureVAverage");
  //VI.MeasureVAverage(TestPins[0], v_avgResult, simulatedValue);
  //std::cout << "      The MV average of " << samples << " sample(s) for a STARVED stimulus of " << fvMax << " V = " << v_avgResult << std::endl;

  //iclamp = expectSiteCurr * 1.5;
  //VI.SetClampsI(TestPins, iclamp);
  //TIME.Wait(delay);

  VI.MeasureVAverage(TestPins[0], v_avgResult, simulatedValue);
  std::cout << "      The MV average of " << samples << " sample(s) for a stimulus of " << fvMax << " V = " << v_avgResult << std::endl;

  DumpDebug1("MeasureIAverage");
  VI.MeasureIAverage(TestPins[0], i_avgResult, simulatedValue);
  std::cout << "      The MI average of " << samples << " sample(s) = " << i_avgResult << std::endl;

  //DumpDebug1("MeasureISamples");
  //VI.MeasureISamples(TestPins[0], i_samples, simulatedValue);
  //DumpCapture(i_samples);

  BoolM1D ClampFlags;
  IntM1D Alarms;
  IntM1D momentaryAlarms;

  momentaryAlarms = VI.ReadAlarms(TestPins);  // clear any momentary alarms
  Alarms = VI.ReadAlarms(TestPins);  // check for any remaining alarms
  if ( (Alarms & VI_ALARM_CLAMP).AnyEqual(VI_ALARM_CLAMP) )
    std::cout << "    => @" << iclamp << "A, Alarms = " << Alarms << std::endl;

  VI.Gate(TestPins, VI_GATE_OFF_LOZ);
  VI.SetClampsI(TestPins, 10.0e-3);
  TIME.Wait(10.0e-3);

#if defined(TEST_WITHOUT_LOADBOARD)
  // Disconnect the cal resistor and the ganged channels that were used from HC cal bus
  reg.setResource(groupRsrc);
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorDisconnect & 0xFFFFFFFF));
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorDisconnect >> 32) & 0xFFFFFFFF));
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT);
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR);
  TIME.Wait(calSwitchTime);
#else
  VI.Disconnect(TestPins);
  TIME.Wait(10.0e-3);
#endif
  //VI.SetConfigIndependent(TestPins);
#else  // original proof of concept algorithm
  double iMax(64.0);
#if defined(TEST_WITHOUT_LOADBOARD)
  double fvMax(1.0);
  double rLoad(0.2);
#else
  double fvMax(0.8);
  double rLoad(1.0);
#endif
  double expectCurr(fvMax / rLoad);
  //VI.SetConfig(TestPins, fvMax, iMax);  // Gang by 8 should result from this call

  FloatM v_avgResult;
  FloatM i_avgResult;
  FloatM simulatedValue(UTL_VOID);

  FloatM2D v_samples;
  FloatM2D i_samples;

  // Delay, Samples, AvgCount, Period, Filter, Vrange, Irange
  double delay(1.0e-3);
  UnsignedM samples(10);    // 1 - 4096
  UnsignedM avgCount(8);    // 1 - 256
  FloatM period(10e-6);     // 4us - 2mS
  FloatM filterFreq(82e3);  // 16kHz[3], 83kHz[0], 250kHz[2], 397kHz[1]=Bypass
  FloatM mvrange(4.0);      // 4.0[0], 8.0[1]
  FloatM mirange(2.0);      // 20uA[6], 200uA[5], 2mA[4], 20mA[3], 200mA[2], 2A[1], 8A[0]

  VI.SetMeasureSamples(TestPins, samples);
  VI.SetSamplesAverageCount(TestPins, avgCount);
  VI.SetMeasureDelay(TestPins, period);
  VI.SetMeasureFilter(TestPins, VI_FILTER_LOW_PASS, filterFreq);
  //VI.SetMeasureVRange(TestPins, mvrange);
  //VI.SetMeasureIRange(TestPins, mirange);

#if defined(TEST_WITHOUT_LOADBOARD)
// This is a dual site program with each site connected to the same load (1 load shared by both sites)
  double expectSiteCurr(expectCurr / 2.0);

  // Connect all the channels to the Calbus and a Cal Load Resistor
  LTXC::Core::HWContext hwc;
  LTXC::Core::Register &reg(hwc.getRegister());
  utl_IPinML ipins(UTL_GetInternalPinML(TestPins));
  ipins.DisableInvalidPins();
  LTXC::Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

  unsigned const regData_CAL_CONNECT(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN_WE);
  unsigned const regData_CAL_SW_CSR(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN_WE | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_PROG);

  unsigned long long const SENSEP_BUS_TO_8A_CAL_HS_CONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS_WE)    |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS);
  unsigned long long const SENSEN_BUS_TO_8A_CAL_LS_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS_WE)   |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS)) << 32;
  unsigned long long const P5V0_TO_8A_FET_ON_CONNECT =
    static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON_WE)         |
      (LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON)) << 32;

  unsigned long long const calResistorConnect(SENSEP_BUS_TO_8A_CAL_HS_CONNECT | SENSEN_BUS_TO_8A_CAL_LS_CONNECT | P5V0_TO_8A_FET_ON_CONNECT);  // 200 mOhm

  unsigned long long const SENSEP_BUS_TO_8A_CAL_HS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS_WE);
  unsigned long long const SENSEN_BUS_TO_8A_CAL_LS_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS_WE) << 32;
  unsigned long long const P5V0_TO_8A_FET_ON_DISCONNECT =
    static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON_WE) << 32;

  unsigned long long const calResistorDisconnect(SENSEP_BUS_TO_8A_CAL_HS_DISCONNECT | SENSEN_BUS_TO_8A_CAL_LS_DISCONNECT | P5V0_TO_8A_FET_ON_DISCONNECT);  // 200m Ohm

  double const calSwitchTime(1.0e-3); // 1ms

  // Connect .2 Ohm cal resistor and the ganged channels being used to the HC cal bus
  // This will probably cause overcurrent alarm due to forcing uncalibrated 0V into a small resistance with default 10mA current clamp
  reg.setResource(groupRsrc);
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorConnect & 0xFFFFFFFF));
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorConnect >> 32) & 0xFFFFFFFF));
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT | LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT_EN);
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR  | LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR_HIGH_EN);
  TIME.Wait(calSwitchTime);
#else
// This is a dual site program with each site connected to their own load
  double expectSiteCurr(expectCurr);
  VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);
  TIME.Wait(10.0e-3);
#endif

  double expectChanCurr(expectSiteCurr / 8.0);
  double iclamp(expectSiteCurr * 0.5);  // expect measured voltage to be less than requested if some channel did not connect correctly

  VI.Force(TestPins, VI_FORCE_V, fvMax, fvMax, iclamp);
  VI.Gate(TestPins, VI_GATE_ON);
  TIME.Wait(delay);

  //DumpDebug1("MeasureVSamples");
  //VI.MeasureVSamples(TestPins[0], v_samples, simulatedValue);
  //DumpCapture(v_samples);

  DumpDebug1("MeasureVAverage");
  VI.MeasureVAverage(TestPins[0], v_avgResult, simulatedValue);
  std::cout << "      The MV average of " << samples << " sample(s) for a STARVED stimulus of " << fvMax << " V = " << v_avgResult << std::endl;

  iclamp = expectSiteCurr * 1.5;
  VI.SetClampsI(TestPins, iclamp);
  TIME.Wait(delay);

  VI.MeasureVAverage(TestPins[0], v_avgResult, simulatedValue);
  std::cout << "      The MV average of " << samples << " sample(s) for a stimulus of " << fvMax << " V = " << v_avgResult << std::endl;

  //DumpDebug1("MeasureIAverage");
  //VI.MeasureIAverage(TestPins[0], i_avgResult, simulatedValue);
  //std::cout << "      The average of " << samples << " sample(s) = " << i_avgResult << std::endl;

  DumpDebug1("MeasureISamples");
  VI.MeasureISamples(TestPins[0], i_samples, simulatedValue);
  DumpCapture(i_samples);

  BoolM1D ClampFlags;
  IntM1D Alarms;
  IntM1D momentaryAlarms;

  momentaryAlarms = VI.ReadAlarms(TestPins);  // clear any momentary alarms
  Alarms = VI.ReadAlarms(TestPins);  // check for any remaining alarms
  if ( (Alarms & VI_ALARM_CLAMP).AnyEqual(VI_ALARM_CLAMP) )
    std::cout << "    => @" << iclamp << "A, Alarms = " << Alarms << std::endl;

  VI.Gate(TestPins, VI_GATE_OFF_LOZ);
  VI.SetClampsI(TestPins, 10.0e-3);
  TIME.Wait(10.0e-3);

#if defined(TEST_WITHOUT_LOADBOARD)
  // Disconnect the cal resistor and the ganged channels that were used from HC cal bus
  reg.setResource(groupRsrc);
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO, (calResistorDisconnect & 0xFFFFFFFF));
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI, ((calResistorDisconnect >> 32) & 0xFFFFFFFF));
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_CONNECT, regData_CAL_CONNECT);
  reg.write(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_CSR,  regData_CAL_SW_CSR);
  TIME.Wait(calSwitchTime);
#else
  VI.Disconnect(TestPins);
  TIME.Wait(10.0e-3);
#endif
  //VI.SetConfigIndependent(TestPins);
#endif
}
#endif

