/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the pd1 vi driver.
// HUT requires a tester with at least 1 PD1 board.

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/phx_pd1/PD1CalData.h"

namespace {
  double const PD1_MEASURE_TRIGGER_DELAY_MIN = 0.0;
  double const PD1_MEASURE_TRIGGER_DELAY_MAX = 81.91e-6;
  double const PD1_MEASURE_TRIGGER_DELAY_DEF = PD1_MEASURE_TRIGGER_DELAY_MIN;
  double const PD1_CLAMPV_MIN = -12.0;
  double const PD1_CLAMPV_MAX = 12.0;
  double const PD1_FORCEV_MIN = -10.0;
  double const PD1_FORCEV_MAX = 10.0;
  double const PD1_FORCEV_DEF = 0.0;
  unsigned int const PD1_MEASURE_SAMPLES_MIN = 1;
  unsigned int const PD1_MEASURE_SAMPLES_MAX = 131072;
  unsigned int const SAMPLE_INT_VAL_DEF(819); // 8.19us, not the same as hw default SAMPLE_INT_VAL_RESET of 10us
  unsigned int const SAMPLE_INT_VAL_DEF_160CHANNEL_MODE(412);
  double const PD1_MEASURE_SAMPLE_PERIOD_LSB = 10.0e-9;
  double const PD1_MEASURE_SAMPLE_PERIOD_MIN = SAMPLE_INT_VAL_DEF_160CHANNEL_MODE * PD1_MEASURE_SAMPLE_PERIOD_LSB;
  double const PD1_MEASURE_SAMPLE_PERIOD_320CHAN_MODE_MIN = SAMPLE_INT_VAL_DEF * PD1_MEASURE_SAMPLE_PERIOD_LSB;
  double const PD1_MEASURE_SAMPLE_PERIOD_MAX = 128.0e-6;
  double const PD1_MEASURE_SAMPLE_PERIOD_DEF = PD1_MEASURE_SAMPLE_PERIOD_320CHAN_MODE_MIN;
  double const PD1_RESISTANCE_CONTINUITY = 1000.0;
  double const PD1_RESISTANCE_LEAKAGE = 499000.0;
  double const PD1_MEASURE_MIN_DELAY_MIN = 4.12e-6;
  double const PD1_MEASURE_MIN_DELAY_MAX = 8.19e-6;
  double const PD1_MEASURE_MIN_DELAY_DEF = PD1_MEASURE_MIN_DELAY_MAX;
  double const PD1_MEASURE_SAMPLE_LSB = 312.5e-6;  
  static bool deepMemTestEnable = false;
  static bool readPerformanceTestEnable = false;
  
  bool getBoolVariable(const char* name)
  {
      BoolM result(false);
      OpVar OpVar = OpVar::Find(name);
      if (OpVar.Valid())
      {
          const Expression expr = OpVar.GetContent();
          if (expr.GetType() == SV_BOOL)
          {
              result = expr.GetBoolValue();
          }
      }
      return result == true;
  }
  
  //------------------------------------------------------------------------------
  bool isSim()
  {
      static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
      return isSim;
  }  

  int isDebug() {
    static int debug = !!::getenv("PD1_DEBUG");
    return debug;
  }

  bool isDebugTrig() {
    static bool debugTrig = !!::getenv("PD1_DEBUG_TRIG");
    //return debugTrig;
    return false;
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
  void DumpSamplesM1D(PinML &pin, FloatM1D const &fresult1D) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
        std::cout<<pin[pdx]<<": ("<<fresult1D[pdx]<<")"<<std::endl;
  }

  void DumpSamplesM2D(FloatM2D const &fresult2D) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
        std::cout<<"pin"<<std::setw(2)<<pdx+1<<": ";
        for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
          std::cout<<"("<<fresult2D[pdx][idx]<<")";
        std::cout<<std::endl;
      }
  }
  void DumpSamplesM2D(PinML &pin, FloatM2D const &fresult2D) {
    if (isDebug() > 1) {
        for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
          std::cout<<pin[pdx] <<": ";
          for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
            std::cout<<"("<<fresult2D[pdx][idx]<<")";
          std::cout<<std::endl;
        }
    }
  }
  
  void DumpCapture(FloatM2D const &fresult2D, FloatM2D const &fresult2Dexp) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
        std::cout<<"pin"<<pdx+1<<std::endl;
        for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
          std::cout<<" "<<idx<<":"<<fresult2D[pdx][idx]<<" vs exp "<<fresult2Dexp[pdx][idx]<<std::endl;
      }
  }
  
  unsigned int convertDouble2Int(double fval, double rangeLsb) {
    return static_cast<unsigned int>(static_cast<int>(fval / rangeLsb + 0.5));
  }
  double convertInt2Double(int ival, double rangeLsb) {
    return (ival * rangeLsb);
  }  
  
    //nans have odd behavior - nans is not equal to anything, including themselfs
    bool isNan(double x)
    {
        return x!=x;
    }

  
    ////////////////////////////////////////////////////////////////////////////////
    //
    int32_t verboseLevel()
    {
        static int32_t verboseLevel = 0;
        static char *tmp = getenv("VERBOSE");
        if (tmp)
            verboseLevel = max(verboseLevel, (int32_t) strtol(tmp, 0, 10));
        return verboseLevel;
    }
  
  
    ////////////////////////////////////////////////////////////////////////////////
    //
    void dprintf(const char* format, ...)
    {
        if (verboseLevel() >= 0)
        {
            va_list arglist;
            va_start(arglist, format);
            vprintf(format, arglist);
            va_end(arglist);
        }
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    //
    #define dout if (verboseLevel()>=1) cout
    #define derr if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
    #define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
    #define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "
    #define VERBOSE_CHECK(text) \
    do \
        {\
            if (verboseLevel() >= 1) \
                dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            CHECK(text);\
        } while (0)
    ////////////////////////////////////////////////////////////////////////////////
    //
    string getResourceName(PinM pin, SITE siteNo)
    {
        return (const char*) UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0).GetResourceName();
    }
    ////////////////////////////////////////////////////////////////////////////////
    //
    bool checkClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
    {
        bool pass = true;
        uint32_t numPins = pins.GetNumPins();
    
        if (numPins)
        {
            ////////////////////////////////////////////////////////////////////////////
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();
    
                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        double val = actual[siteNo][pinNo];
                        double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                        double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);
    
                        if (!isNan(lo) || !isNan(val))
                            pass = pass && (lo <= val) && (val <= hi);
                    }
                }
            }
    
            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 2)
            {
                dprintf("    %-12s%-15s%6s%14s%14s%10s%6s\n", "pin", "resource", "site", "actual", "expected", "+/-", "P/F");
                dprintf("    %-12s%-15s%6s%14s%14s%10s%6s\n", "----------", "--------------", "----", "--------", "--------", "--------", "----");
    
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
    
                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            double val = actual[siteNo][pinNo];
                            double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                            double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);
    
                            const char* passFail[] = { "*F*", " P " };
                            bool result = true;
    
                            if (!isNan(lo) || !isNan(val))
                                result = (lo <= val) && (val <= hi);
                            const char* textResult = passFail[result];
    
                            dprintf("    %-12s%-15s%6d%14.6g%14.6g%10.2e%6s\n", (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, val, expected[siteNo][pinNo], tolerance[siteNo][pinNo], textResult);
                        }
    
                    }
                    if (numPins > 1) dprintf("\n");
                }
                if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
            }
        }
        return pass;
    }
    
    //------------------------------------------------------------------------------
    bool checkClose(PinML pins, FloatM1D expected, FloatM1D measure, double tolerance)
    {
        return checkClose(pins, expected, measure, FloatM1D(pins.GetNumPins(), tolerance));
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    //
    bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
    {
        bool pass = true;
        uint32_t numPins = pins.GetNumPins();
        int numSamples = actual.GetSize(1);
    
        if (numPins)
        {
            ////////////////////////////////////////////////////////////////////////////
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();
    
                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            double val = actual[siteNo][pinNo][sampleNo];
                            double lo = expected[siteNo][pinNo][sampleNo] - fabs(tolerance[siteNo][pinNo][sampleNo]);
                            double hi = expected[siteNo][pinNo][sampleNo] + fabs(tolerance[siteNo][pinNo][sampleNo]);
    
                            if (!isNan(lo) || !isNan(val))
                                pass = pass && (lo <= val) && (val <= hi);
                        }
                    }
                }
            }
    
            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 2)
            {
                dprintf("    %-12s%-15s%6s%6s%14s%14s%10s%6s\n", "pin", "resource", "site", "sample", "actual", "expected", "+/-", "P/F");
                dprintf("    %-12s%-15s%6s%6s%14s%14s%10s%6s\n", "----------", "--------------", "----", "----", "--------", "--------", "--------", "----");
    
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
    
                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                double val = actual[siteNo][pinNo][sampleNo];
                                double lo = expected[siteNo][pinNo][sampleNo] - fabs(tolerance[siteNo][pinNo][sampleNo]);
                                double hi = expected[siteNo][pinNo][sampleNo] + fabs(tolerance[siteNo][pinNo][sampleNo]);
    
                                const char* passFail[] = { "*F*", " P " };
                                int result = true;
                                if (!isNan(lo) || !isNan(val))
                                    result = (lo <= val) && (val <= hi);
    
                                const char* textResult = passFail[result];
    
                                dprintf("    %-12s%-15s%6d%6d%14.6g%14.6g%10.2e%6s\n", (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, sampleNo, val, expected[siteNo][pinNo][sampleNo],
                                        tolerance[siteNo][pinNo][sampleNo],
                                        textResult);
                            }
                            if (numSamples > 1) dprintf("\n");
                        }
                    }
                    if (numPins > 1) dprintf("\n");
                }
                if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
            }
        }
        return pass;
    }
    //------------------------------------------------------------------------------
    bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, double tolerance)
    {
        int numSamples = actual.GetSize(1);
        return checkClose(pins, expected, actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
    }    
  
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded

TEST(Defaults)
{
  if (getBoolVariable("ENABLE_DEEP_MEM_TEST"))
      deepMemTestEnable = true;
  std::cout << "ENABLE_DEEP_MEM_TEST = " << deepMemTestEnable << std::endl;
  if (getBoolVariable("ENABLE_READ_PERFORMANCE"))
      readPerformanceTestEnable = true;
  std::cout << "ENABLE_READ_PERFORMANCE = " << readPerformanceTestEnable << std::endl;
  
  DumpDebug0("Defaults");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  // test using pinlist
  PinML pins("pgAll");
  CHECK(pins.Valid());

  // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
  UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  for (int cnt = 0; cnt < 3; ++cnt) {
    // Config
    CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetConfigV(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    // Connect
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

    // Trigger
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
    CHECK_EQUAL(PD1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));

    // Clamp
    CHECK_EQUAL(PD1_CLAMPV_MAX, VI.GetClampVmax(pins));
    CHECK_EQUAL(PD1_CLAMPV_MIN, VI.GetClampVmin(pins));

    // Force
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(PD1_FORCEV_DEF, VI.GetForceV(pins));
    CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetForceVRange(pins));

    // Measure
    CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
    CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetMeasureVRange(pins));
    CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
    CHECK_CLOSE(PD1_MEASURE_MIN_DELAY_MAX, VI.GetMeasureDelay(pins, true), 1e-10);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

    // Misc
    CHECK_EQUAL(1.0, VI.GetTimeout());
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
    CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetRailVmax(pins));
    CHECK_EQUAL(PD1_FORCEV_MIN, VI.GetRailVmin(pins));
    CHECK_EQUAL(VI_SOURCE_LOAD_CONTINUITY, VI.GetSource(pins));
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    CHECK_EQUAL(PD1_RESISTANCE_CONTINUITY, VI.ReadOutputResistance(pins));

    // test again after sot
    dvrMgr->ProcessEvent((!cnt) ? UTL_DRIVER_EVENT_PROGRAM_START : UTL_DRIVER_EVENT_END_OF_TEST);
  }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  DumpDebug0("NoOp");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");

  // Config
  DumpDebug1ML("Config");
  VI.SetConfig(pins, 0.0, 0.0);
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfig(pins, 3.0, 0.01, VI_CONFIG_PULSED);
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfigIndependent(pins);
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  // Connect
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins)); // constant

  // Trigger none
  // Clamps
  CHECK_EQUAL(PD1_CLAMPV_MAX, VI.GetClampVmax(pins)); // constant
  CHECK_EQUAL(PD1_CLAMPV_MIN, VI.GetClampVmin(pins)); // constant

  // Force
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins)); // constant
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetForceVRange(pins)); // constant

  // Measure
  DumpDebug1ML("Measure");
  VI.ClearMeasurements(pins);
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins)); // constant
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetMeasureVRange(pins)); // constant
  CHECK_EQUAL(UTL_VOID, VI.GetMeasureRefPins()); // always supported
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins)); // constant
  FloatM resultM;
  VI.ReadMeasureGanged(pins, resultM, UTL_VOID); // internally calls readMeasureAverage thus no error

  // Ripple none
  // Ammeter and Load Compensation none
  // Waveform none

  // Miscellaneous
  CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins)); // constant
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetRailVmax(pins)); // constant
  CHECK_EQUAL(PD1_FORCEV_MIN, VI.GetRailVmin(pins)); // constant
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins)); // constant
}


// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
  DumpDebug0("Constraints");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  // test using pinlist
  PinML pins("pgAll");

  FloatS1D fmin, fmax;
  UnsignedS1D umin, umax;

  // Config none
  // Connect none

  // Trigger
  DumpDebug1ML("Trigger");
  VI.GetConstraints(pins, VI_CONSTR_MEASURE_TRIGGER_DELAY, fmax, fmin);
  CHECK_EQUAL(PD1_MEASURE_TRIGGER_DELAY_MIN, fmin);
  CHECK_EQUAL(PD1_MEASURE_TRIGGER_DELAY_MAX, fmax);

  // Clamps none

  // Force
  DumpDebug1ML("Force");
  VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
  CHECK_EQUAL(PD1_FORCEV_MIN, fmin);
  CHECK_EQUAL(PD1_FORCEV_MAX, fmax);

  // Measure
  DumpDebug1ML("Measure");
  VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
  CHECK_EQUAL(PD1_FORCEV_MIN, fmin);
  CHECK_EQUAL(PD1_FORCEV_MAX, fmax);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, umin);
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MAX, umax);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK_EQUAL(PD1_MEASURE_SAMPLE_PERIOD_320CHAN_MODE_MIN, fmin);
  CHECK_EQUAL(PD1_MEASURE_SAMPLE_PERIOD_MAX, fmax);

  // Ripple none
  // Ammeter and Load Compensation none
  // Waveform none
  // Miscellaneous none
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate viPD1EUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viPD1EUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
  DumpDebug0("NegativeTests");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");

  // Initialize
  // no negtest for dac/switch busy during init since unlikely scenario on hw

  // Config
  DumpDebug1ML("Config");
  FloatM1D fv = VI.GetConfigI(pins);
  CHECK(fv == UTL_VOID_VALUE);

  // Connect
  DumpDebug1ML("Connect");
  { std::vector<VI_CONNECT_MODE> const values{VI_MODE_REMOTE, VI_MODE_REMOTE_HIZ};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.Connect(pins, VI_TO_DUT, *itr);
  }
  VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));
  { // invalid setup or param
    VIConnectPathM1D path(pins.GetNumPins(), VI_TO_DUT);
    VIConnectModeM1D value(pins.GetNumPins(), VI_MODE_VM);
    value[SITE_1][1] = VI_MODE_LOCAL;
    value[SITE_1][2] = VI_MODE_THROUGH;
    VI.Connect(pins, path, value); // must be same value per instr
    VI.Connect(pins, path, value = VI_MODE_VM); // must be same value per instr
  }

  { std::vector<VI_CONNECT_MODE> const values{VI_MODE_LOCAL, VI_MODE_REMOTE};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.ConnectDZ(pins, *itr);
  }
  VI.GetConnectDZMode(pins);
  VI.ConnectMS(pins);
  { std::vector<VI_CONNECT_MS_MODE> const values{VI_CONNECT_MS_HS, VI_CONNECT_MS_LS, VI_CONNECT_MS_BOTH};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.ConnectMS(pins, *itr);
  }
  VIConnectMSModeM1D cmsv = VI.GetConnectMSMode(pins);
  CHECK(cmsv == (int)UTL_VOID_VALUE);
  ConnectStateM1D csv = VI.GetMSState(pins);
  CHECK(csv == (int)UTL_VOID_VALUE);
  VI.DisconnectMS(pins);
  { std::vector<VI_GATE_STATE> const values{VI_GATE_ON, VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.Gate(pins, *itr);
  }
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
  { std::vector<VI_GATE_MODE> const values{VI_GATE_AUTO_OFF, VI_GATE_NO_AUTO_OFF, VI_GATE_TRIGGERED};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetGateMode(pins, *itr);
  }
  VIGateModeM1D gmv = VI.GetGateMode(pins);
  CHECK(gmv == (int)UTL_VOID_VALUE);
  VI.SetGateTime(pins, 0.0);
  fv = VI.GetGateTime(pins);
  CHECK(fv == UTL_VOID_VALUE);
  { std::vector<VI_GUARD_MODE> const values{VI_GUARD_FLOATING, VI_GUARD_GROUNDED, VI_GUARD_DRIVEN};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetGuardDisconnectMode(pins, *itr);
  }
  VIGuardModeM1D grv = VI.GetGuardDisconnectMode(pins);
  CHECK(grv == (int)UTL_VOID_VALUE);
  { std::vector<VI_SWITCH_MODE> const values{VI_SWITCH_AUTO, VI_SWITCH_HOT};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetSwitchMode(pins, *itr);
  }
  VISwitchModeM1D smv = VI.GetSwitchMode(pins);
  CHECK(smv == (int)UTL_VOID_VALUE);

  // Trigger
  DumpDebug1ML("Trigger");
  { std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
      VI.ConnectSourceTrigger(pins, *itr, "");
      VI.DisconnectSourceTrigger(pins, *itr);
      csv = VI.GetSourceTriggerConnectState(pins, *itr);
      CHECK(csv == (int)UTL_VOID_VALUE);
      StringS1D sv = VI.GetSourceTriggerSyncRef(pins, *itr);
      CHECK(sv == "");
    }
  }
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_GATE, "Sync1");
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "");
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "");
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_GATE);
  VI.SetMeasureTriggerDelay(pins, -1.0);
  VI.SetMeasureTriggerDelay(pins, 82.0e-6);
  { // invalid setup or param
    FloatM1D value(pins.GetNumPins(), PD1_MEASURE_TRIGGER_DELAY_DEF);
    value[SITE_1][1] = 10.0e-9;
    VI.SetMeasureTriggerDelay(pins, value); // must be same value per instr
    CHECK_EQUAL(PD1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));
  }

  // Clamps
  DumpDebug1ML("Clamps");
  VI.SetClampsI(pins, 0.0);
  VI.SetClampsI(pins, 0.0, 0.0);
  fv = VI.GetClampImin(pins);
  CHECK(fv == UTL_VOID_VALUE);
  fv = VI.GetClampImax(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VI.SetClampsV(pins, 0.0, 0.0);

  // Force
  DumpDebug1ML("Force");
  // unsupported apis
  { std::vector<VI_FORCE_TYPE> const ivalues{VI_FORCE_V, VI_FORCE_I};
    std::vector<VIForceControlS> const jvalues{VI_FORCE_APPLY, VI_FORCE_CONNECT, VI_FORCE_ENABLE, VI_FORCE_REMOVE, UTL_VOID};
    for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr) {
      VI.Force(pins, *itr, 0.0, 0.0, 0.0);
      VI.Force(pins, *itr, 0.0, 0.0, 0.0, 0.0);
      if (*itr != VI_FORCE_I) // Warning: cannot test force(VI_FORCE_I) taking unsupported measrange or vclamps
        for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr)
          VI.Force(pins, *itr, 0.0, 0.0, 0.0, 0.0, 0.0, *jtr);
    }
  }
  VI.ForceI(pins, 0.0);
  VI.ForceI(pins, 0.0, 0.0);
  fv = VI.GetForceI(pins);
  CHECK(fv == UTL_VOID_VALUE);
  fv = VI.GetForceIRange(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VI.ForceV(pins, 2.0, -1.9); // must comply with force <= range, imitate user constraints test
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetForceVRange(pins));
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  { // invalid setup or param
    FloatM1D value(pins.GetNumPins(), 1.0);
    value[SITE_1][1] = 2.0;
    VI.ForceV(pins, value); // must be same value per load
    VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), -1.9)); // must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(PD1_FORCEV_DEF, VI.GetForceV(pins)[SITE_1]); // passing segment may have been updated, do not test it due to MT call
    VI.ForceV(pins, PD1_FORCEV_DEF); // restore
    CHECK_EQUAL(PD1_FORCEV_DEF, VI.GetForceV(pins));
  }

  // Measure
  DumpDebug1ML("Measure");
  { std::vector<VI_MEASURE_TYPE> const ivalues{VI_MEASURE_I, VI_MEASURE_VDIFF, VI_MEASURE_V_I, VI_MEASURE_RAIL_MAX, VI_MEASURE_RAIL_MIN, VI_MEASURE_MS_HS, VI_MEASURE_MS_LS, VI_MEASURE_VCHARGE, VI_MEASURE_GROUND, VI_MEASURE_THEVENIN, VI_MEASURE_MS_DIFF};
    std::vector<VI_MEASURE_MODE> const jvalues{VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr)
      for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr) {
        VI.StartMeasure(pins, *itr, *jtr);
        VI.StartMeasure(pins, *itr, *jtr, 0.0, 0, 0.0);
        VI.StartMeasure(pins, *itr, *jtr, 0.0, 0, 0.0, 0);
        VI.StartMeasureDiff(pins, UTL_VOID, *itr, *jtr);
      }
  }
  VI.StartMeasure(pins, VI_MEASURE_V, static_cast<VI_MEASURE_MODE>(-1));
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DBL_MAX, PD1_MEASURE_SAMPLES_MIN, PD1_MEASURE_SAMPLE_PERIOD_DEF);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, -1, PD1_MEASURE_SAMPLE_PERIOD_DEF);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, PD1_MEASURE_SAMPLES_MIN, -1);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, PD1_MEASURE_SAMPLES_MIN, PD1_MEASURE_SAMPLE_PERIOD_DEF, -1);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, PD1_MEASURE_SAMPLES_MIN, 3.5e-6, 1);
  FloatM1D resultM1D;
  VI.MeasureIAverage(pins, resultM1D, 0.0);
  FloatM2D resultM2D;
  VI.MeasureISamples(pins, resultM2D, resultM2D);
  VI.MeasureVdiffAverage(pins, UTL_VOID, resultM1D, resultM1D);
  VI.MeasureVdiffSamples(pins, UTL_VOID, resultM2D, resultM2D);
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetMeasureVRange(pins));
  VI.SetMeasureIRange(pins, 0.0);
  fv = VI.GetMeasureIRange(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, -1.0);
  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, -1.0);
  fv = VI.GetMeasureFilterFrequency(pins);
  CHECK(fv == UTL_VOID_VALUE);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  { std::vector<MEASURE_METHOD> const values{MEASURE_SERIAL, MEASURE_PARALLEL};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetMeasureMethod(*itr); // TODO why no error?
  }
  CHECK_EQUAL((int)UTL_VOID_VALUE, VI.GetMeasureMethod()); 
  { // invalid setup or param
    UnsignedM1D ivalue(pins.GetNumPins(), PD1_MEASURE_SAMPLES_MIN);
    ivalue[SITE_1][1] = 2;
    VI.SetMeasureSamples(pins, ivalue); // must be same value per instr                                                          
    VI.SetSamplesAverageCount(pins, ivalue); // must be same value per instr
    CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetSamplesAverageCount(pins));
    FloatM1D fvalue(pins.GetNumPins(), 4.12e-6);
    Sites savedSites = ActiveSites;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        RunTime.SetActiveSites(siteItr.GetValue());
        VI.SetMeasureDelay(pins, fvalue); // minimum sample delay is too low < 8.19us for Low Sample mode
        RunTime.SetActiveSites(savedSites);
    }
    FloatM1D rvalue(pins.GetNumPins(), 8.2e-6);
    VI.SetMeasureDelay(pins, rvalue); // ok
    CHECK_CLOSE(rvalue, VI.GetMeasureDelay(pins, false), 1e-10);
    fvalue[SITE_1][1] = 8.2e-6;
    VI.SetMeasureDelay(pins, fvalue, 4.12e-6); // must be same sample delay value per instr
    VI.SetMeasureDelay(pins, rvalue); // ok
    VI.SetMeasureDelay(pins, rvalue, 4.12e-6);  // should be ok delay 8.2e-6, minDelay 160-chans
    CHECK_CLOSE(rvalue, VI.GetMeasureDelay(pins, false), 1e-10);
    CHECK_CLOSE(PD1_MEASURE_MIN_DELAY_MIN, VI.GetMeasureDelay(pins, true), 1e-10);
    FloatM1D minDelay(pins.GetNumPins(), 8.2e-6 );
    minDelay[SITE_1][1] = 4.17e-6;
    VI.SetMeasureDelay(pins, rvalue, minDelay); // must be same minDelay value per instr
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        RunTime.SetActiveSites(siteItr.GetValue());
        VI.SetMeasureDelay(pins, 100e-6, 4.2e-6);   // invalid pin for hi sample rate
        RunTime.SetActiveSites(savedSites);
    }
  }
  // TODO check DAC/SWITCH busy when calling MeasureVSamples/MeasureVAverage?

  // Ripple
  DumpDebug1ML("Ripple");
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
  DumpDebug1ML("Ammeter and Load Compensation");
  VI.SetAmmeterCompensation(pins, false);
  BoolM1D bv = VI.GetAmmeterCompensationState(pins);
  CHECK(bv == (int)UTL_VOID_VALUE);
  VI.SetBandwidth(pins, 0.0);
  VI.SetDefaultBandwidth(pins);
  fv = VI.GetBandwidth(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VI.SetBandwidthFactors(pins, 0.0, 0.0, 0.0);
  FloatM1D t1, t2, gain;
  VI.GetBandwidthFactors(pins, t1, t2, gain);
  CHECK(t1 == UTL_VOID_VALUE);
  CHECK(t2 == UTL_VOID_VALUE);
  CHECK(gain == UTL_VOID_VALUE);
  { std::vector<VI_COMPENSATION_TYPE> const values{VI_COMP_MIN_RISE_TIME, VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT, VI_COMP_MIN_RESISTANCE};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetBandwidthV(pins, *itr, 0.0);
  }
  fv = VI.GetCompensationVCload(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VICompensationTypeM1D ctv = VI.GetCompensationVType(pins);
  CHECK(ctv == (int)UTL_VOID_VALUE);

  // Waveform
  DumpDebug1ML("Waveform");
  VI.DefineWaveform("dummy", pins);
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
  DumpDebug1ML("LoadWaveform");
  VI.LoadWaveform("");
  VI.LoadWaveform("", FloatM1D());
  DumpDebug1ML("SelectWaveform");
  VI.SelectWaveform("", pins);
  VI.SelectWaveform("", pins, 0, 0);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.StopWaveform(pins);
  VI.GetWaveformNames(pins[0]);
  VI.DeleteWaveform("");
  VI.DeleteAllWaveforms();

  // Miscellaneous
  DumpDebug1ML("Miscellaneous");
  VI.EnableAutomaticRails(pins);
  bv = VI.GetAutoRailsState(pins);
  CHECK(bv == (int)UTL_VOID_VALUE);
  VI.ReadDutyCycleCredit(pins);
  VI.WaitForCharge(pins);
  VI.SetChargeWaitThreshold(pins, 0.0);
  fv = VI.GetChargeWaitThreshold(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VIRailsModeM1D rlmv = VI.GetRailsMode(pins);
  CHECK(rlmv == (int)UTL_VOID_VALUE);
  VI.SetRailsV(pins, 1000.0, -1000.0);
  { std::vector<VI_RAILS_MODE> const values{VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, VI_RAILS_BALANCED};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetRailsV(pins, 1000.0, -1000.0, *itr);
  }
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetRailVmax(pins));
  CHECK_EQUAL(PD1_FORCEV_MIN, VI.GetRailVmin(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  { std::vector<VI_SOURCE_TYPE> const values{VI_SOURCE_VIS, VI_SOURCE_PAS};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
      VI.SetSource(pins, *itr);
  }
  CHECK_EQUAL(VI_SOURCE_LOAD_CONTINUITY, VI.GetSource(pins));
}

TEST(Initialize)
{
  DumpDebug0("Initialize");
  // run both on simulator and tester

  PinML pins("pgAll");
  PinML pinCont("pgCont");
  PinML pinLeak("pgLeak");

  // change values per site/pin
  FloatM fvalueM(5.0);
  fvalueM[SITE_1] = 2.5;
  // not point changing SetConfig since return values are static
  VI.SetSource(pinCont, VI_SOURCE_LOAD_CONTINUITY); // must be same for all sites
  VI.SetSource(pinLeak, VI_SOURCE_LOAD_LEAKAGE); // must be same for all sites
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
  VI.SetMeasureTriggerDelay(pins, 1e-6);
  VI.ForceV(pinCont, 5.0);
  VI.ForceV(pinLeak, 2.0);
  VI.SetMeasureSamples(pins, 20); // set per segment
  VI.SetSamplesAverageCount(pins, 10); // set per segment
  VI.SetMeasureDelay(pins, 10e-6);
  VI.SetInvalidMeasureValue(pins, -9999.9);

  DumpDebug1ML("Initialize");
  VI.Initialize(pins);
  // Config
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  // Connect
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

  // Trigger
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
  CHECK_EQUAL(PD1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));

  // Clamp
  CHECK_EQUAL(PD1_CLAMPV_MAX, VI.GetClampVmax(pins));
  CHECK_EQUAL(PD1_CLAMPV_MIN, VI.GetClampVmin(pins));

  // Force
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(PD1_FORCEV_DEF, VI.GetForceV(pins));
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetForceVRange(pins));

  // Measure
  CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetMeasureVRange(pins));
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

  // Misc
  CHECK_EQUAL(1.0, VI.GetTimeout());
  CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetRailVmax(pins));
  CHECK_EQUAL(PD1_FORCEV_MIN, VI.GetRailVmin(pins));
  CHECK_EQUAL(VI_SOURCE_LOAD_CONTINUITY, VI.GetSource(pins));
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  CHECK_EQUAL(PD1_RESISTANCE_CONTINUITY, VI.ReadOutputResistance(pins));
}

TEST(Config)
{
  DumpDebug0("Config");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");
  DumpDebug1ML("SetConfig");
  FloatM fvalueM(5.0);
  fvalueM[SITE_1] = 2.5;
  VI.SetConfig(pins, fvalueM, 0.0);
  DumpDebug1ML("GetConfigV");
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetConfigV(pins));
  DumpDebug1ML("GetConfigMode");
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
  VI.SetConfig(pins, 1.0, 0.0, VI_CONFIG_PULSED);
  CHECK_EQUAL(PD1_FORCEV_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {1, 161}, {2, 162} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "PD1 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "PD1 GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {0, 160, 1, 161};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "PD1 GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}

TEST(Connect)
{
  DumpDebug0("Connect");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");

  // Also test SetSource and GetSource since it's used here
  DumpDebug1ML("Connect");
  // have to test connect before disconnect, because of cached defaults
  std::vector<VI_SOURCE_TYPE> const sources{VI_SOURCE_LOAD_LEAKAGE, VI_SOURCE_LOAD_CONTINUITY};
  std::vector<VI_CONNECT_MODE> const modes{VI_MODE_THROUGH, VI_MODE_LOCAL, VI_MODE_VM};
  for (auto str(sources.begin()), sEnd(sources.end()); str != sEnd; ++str) {
    VI.SetSource(pins, *str);
    CHECK_EQUAL(*str, VI.GetSource(pins));
    for (auto mtr(modes.begin()), mEnd(modes.end()); mtr != mEnd; ++mtr) {
      VI.Connect(pins, VI_TO_DUT, *mtr);
      CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
      CHECK_EQUAL(*mtr, VI.GetConnectMode(pins));
    }
  }

  // test using single pin and site
  // VI_MODE_THROUGH, VI_MODE_LOCAL are per slot but are per pin for conect
  // VI_MODE_VM is per pin
  VIConnectPathM1D pathM1D(pins.GetNumPins(), VI_TO_DUT);
  VIConnectModeM1D modeM1D(pins.GetNumPins(), VI_MODE_VM);
  modeM1D[SITE_1][1] = VI_MODE_THROUGH;
  modeM1D[SITE_2][2] = VI_MODE_LOCAL;
  VI.Connect(pins, pathM1D, modeM1D);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(modeM1D, VI.GetConnectMode(pins));
  for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
    CHECK_EQUAL(modeM1D[idx], VI.GetConnectMode(pins[idx]));
  }

  modeM1D[SITE_1][1] = VI_MODE_VM;
  modeM1D[SITE_1][2] = VI_MODE_LOCAL;
  modeM1D[SITE_2][2] = VI_MODE_VM;
  VI.Connect(pins, pathM1D, modeM1D);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(modeM1D, VI.GetConnectMode(pins));

  // test Disconnect and restore the pin's setup to default
  DumpDebug1ML("Disconnect");
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));
  //GetGateState is tested in noop
}

TEST(Trigger)
{
  DumpDebug0("Trigger");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");

  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP};
  for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
    DumpDebug1ML("ConnectMeasureTrigger");
    VI.ConnectMeasureTrigger(pins, *itr, "Sync1");
    auto jtr(itr);
    if (++jtr == iEnd)
      jtr = values.begin();
    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, *itr));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, *jtr));
    CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pins, *itr));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, *jtr));

    DumpDebug1ML("DisconnectMeasureTrigger");
    VI.DisconnectMeasureTrigger(pins, *itr);
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, *itr));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, *jtr));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, *itr));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, *jtr));
  }

  DumpDebug1ML("SetMeasureTriggerDelay");
  VI.SetMeasureTriggerDelay(pins, 1e-6);
  CHECK_EQUAL(1e-6, VI.GetMeasureTriggerDelay(pins));
  VI.SetMeasureTriggerDelay(pins, FloatS(UTL_VOID));
  CHECK_EQUAL(PD1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));
}

TEST(Force)
{
  DumpDebug0("Force");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");
  PinML pinCont("pgCont");
  PinML pinLeak("pgLeak");
/* pd1 pins config: x: PgCont,  o: PgLeak
  1x  2x  3x  4x  5x  6x  7x  8x
    9o 10x 11o 12x 13o 14x 15o
 16x 17x 18x 19x 20x 21x 22x 23x
   24o 25x 26o 27x 28o 29x 30o
 31x 32x 33x 34x 35x 36x 37x 38x
   39o 40x 41o 42x
*/

  DumpDebug1ML("SetSource");
  // different force values per load per instrument
  VI.SetSource(pinCont, VI_SOURCE_LOAD_CONTINUITY); // must be same for all sites
  VI.SetSource(pinLeak, VI_SOURCE_LOAD_LEAKAGE); // must be same for all sites
  VISourceM1D sourceM1D(pins.GetNumPins(), VI_SOURCE_LOAD_CONTINUITY);
  double const FORCEV_CONT(2), FORCEV_LEAK(1);
  FloatM1D forceM1D(pins.GetNumPins(), FORCEV_CONT);
	LTXC::Cosmos::BitMask pinLeakIndex("8,10..14, 23,25..29, 38, 40"); // 0 based
  for (auto itr(pinLeakIndex.begin()); !itr.atEnd(); ++itr) {
    sourceM1D.SetValue(*itr, VI_SOURCE_LOAD_LEAKAGE);
    forceM1D.SetValue(*itr, FORCEV_LEAK);
  }
  CHECK_EQUAL(sourceM1D, VI.GetSource(pins));

  DumpDebug1ML("ForceV");
  PinML pinForce(pinLeak[1]);
  pinForce += pinCont[1];
  FloatM1D force(pinForce.GetNumPins(), FORCEV_CONT);
  force.SetValue(0, FORCEV_LEAK);
  VI.ForceV(pinForce, force); // all cont pins will have same force value
  CHECK_EQUAL(forceM1D, VI.GetForceV(pins));

  // restore
  VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
  CHECK_EQUAL(VI_SOURCE_LOAD_CONTINUITY, VI.GetSource(pins));
  VI.ForceV(pins, PD1_FORCEV_DEF, PD1_FORCEV_MAX);
  CHECK_EQUAL(PD1_FORCEV_DEF, VI.GetForceV(pins));
}


TEST(Measure)
{
  DumpDebug0("Measure");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");
  PinML pinsTrig("trigOut");

  DumpDebug1ML("SetMeasureSamples");
  UnsignedM1D ivalue(pins.GetNumPins(), 16);
  ivalue[SITE_1] = 32;
  VI.SetMeasureSamples(pins[0], ivalue[0]); // set per segment
  CHECK_EQUAL(ivalue, VI.GetMeasureSamples(pins));

  DumpDebug1ML("SetSamplesAverageCount");
  VI.SetSamplesAverageCount(pins[0], ivalue[0]); // set per segment
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

  DumpDebug1ML("SetMeasureDelay");
  VI.SetMeasureDelay(pins, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
  CHECK_CLOSE(PD1_MEASURE_MIN_DELAY_DEF, VI.GetMeasureDelay(pins, true), 1e-10);
  VI.SetMeasureDelay(pins, static_cast<FloatM>(UTL_VOID), static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
  CHECK_CLOSE(PD1_MEASURE_MIN_DELAY_DEF, VI.GetMeasureDelay(pins, true), 1e-10);

  FloatM1D fvalue(pins.GetNumPins(), 10e-6);
  fvalue[SITE_1] = 20e-6;
  VI.SetMeasureDelay(pins[0], fvalue[0]); // set per segment
  CHECK_CLOSE(fvalue, VI.GetMeasureDelay(pins), 1e-10);
  VI.SetMeasureDelay(pins, PD1_MEASURE_SAMPLE_PERIOD_DEF, PD1_MEASURE_MIN_DELAY_MAX); // set per segment
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);

  // Test SetInvalidMeasureValue here to validate effects on results from ReadXxx
  DumpDebug1ML("SetInvalidMeasureValue");
  FloatM1D finvalid(pins.GetNumPins(), UTL_FAIL_VALUE);
  finvalid[SITE_1][0]= -9999.9;
  VI.SetInvalidMeasureValue(pins, finvalid);
  DumpDebug1ML("GetInvalidMeasureValue");
  CHECK_CLOSE(finvalid, VI.GetInvalidMeasureValue(pins), 1e-10);

  // Testing Measure action following valid VI Measure models
  UnsignedM isamples(200); // hw sampling, sw avg
  isamples[SITE_1] = 10; // hw avg
  DumpDebug1ML("MeasureVAverage");
  VI.SetMeasureSamples(pins, isamples);
  FloatM1D fresult1D(pins.GetNumPins(), -1.0);
  VI.MeasureVAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

  DumpDebug1ML("MeasureVSamples");
  // retrieve 12 samples, with numsamples (SITE1 10, SITE2 200) from previous test
  FloatM2D fresult2D(pins.GetNumPins(), 12, -1.0);
  VI.MeasureVSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
  FloatM2D fresult2Dexp(pins.GetNumPins(), 12, 0.0);
  FloatM fresultPadded(0.0);
  fresultPadded[SITE_1] = UTL_FAIL_VALUE; // SITE1 padded, SITE2 non-padded
  for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
    fresult2Dexp.SetValue(pdx, 10, fresultPadded);
    fresult2Dexp.SetValue(pdx, 11, fresultPadded);
  }
  fresultPadded[SITE_1] = finvalid[SITE_1][0]; // SITE1 padded, SITE2 non-padded
  fresult2Dexp.SetValue(0, 10, fresultPadded);
  fresult2Dexp.SetValue(0, 11, fresultPadded);
//  DumpCapture(fresult2D, fresult2Dexp);
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

  DumpDebug1ML("StartMeasure average atomic no trigger");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
  DumpDebug1ML("ReadMeasureCount");
  UnsignedM1D iresult1D(pins.GetNumPins(), 0);
  VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : 1, iresult1D);
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);

  DumpDebug1ML("StartMeasure samples atomic no trigger");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : isamples, iresult1D);
  DumpDebug1ML("ReadMeasureSamples");
  VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);

  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
  SYS.ConnectSyncRef(pinsTrig, "Sync1");
  DumpDebug1ML("StartMeasure average trigger start");
  VI.SetMeasureSamples(pins, PD1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  FloatM fdelay(20e-6);
  fdelay[SITE_1] = 10e-6;
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, PD1_FORCEV_MAX, isamples, fdelay);
  SYS.GenerateTrigger(pinsTrig);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : 1, iresult1D);
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

  DumpDebug1ML("StartMeasure samples trigger start");
  VI.SetMeasureSamples(pins, PD1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  VI.SetMeasureDelay(pins, PD1_MEASURE_SAMPLE_PERIOD_DEF, PD1_MEASURE_MIN_DELAY_MAX);
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, isamples, fdelay);
  SYS.GenerateTrigger(pinsTrig);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : isamples, iresult1D);
  DumpDebug1ML("ReadMeasureSamples");
  VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  DumpDebug1ML("ReadMeasureAverage");
  DumpCapture(fresult2D, fresult2Dexp);
  VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");
  DumpDebug1ML("StartMeasure average trigger step");
  VI.SetMeasureSamples(pins, PD1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  VI.SetSamplesAverageCount(pins, PD1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetSamplesAverageCount(pins));
  VI.SetMeasureDelay(pins, PD1_MEASURE_SAMPLE_PERIOD_DEF, PD1_MEASURE_MIN_DELAY_MAX );
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
  CHECK_CLOSE(PD1_MEASURE_MIN_DELAY_MAX, VI.GetMeasureDelay(pins, true), 1e-10);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, PD1_FORCEV_MAX, isamples, fdelay, ivalue[0]);
  for (int idx(0); idx < isamples[SITE_2]; ++idx)
    SYS.GenerateTrigger(pinsTrig);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : 1, iresult1D);
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(0.0, fresult1D);
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

  DumpDebug1ML("StartMeasure samples trigger step");
  VI.SetMeasureSamples(pins, PD1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  VI.SetSamplesAverageCount(pins, PD1_MEASURE_SAMPLES_MIN); // set per segment
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetSamplesAverageCount(pins));
  VI.SetMeasureDelay(pins, PD1_MEASURE_SAMPLE_PERIOD_DEF, PD1_MEASURE_MIN_DELAY_MAX);
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, isamples, fdelay, ivalue[0]);
  for (int idx(0); idx < isamples[SITE_2]; ++idx)
    SYS.GenerateTrigger(pinsTrig);
  DumpDebug1ML("ReadMeasureCount");
  VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : isamples, iresult1D);
  DumpDebug1ML("ReadMeasureSamples");
  VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
  CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
  SYS.DisconnectSyncRef(pinsTrig);
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));

  DumpDebug1ML("InitializeMeasure");
  VI.InitializeMeasure(pins);
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
  CHECK_EQUAL(PD1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));
}

TEST(Miscellaneous)
{
  DumpDebug0("Miscellaneous");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");

  // SetInvalidMeasureValue tested in Measure to validate effects on results from ReadXxx

  DumpDebug1ML("Wait");
  CHECK_EQUAL(false, VI.Wait(pins));
  DumpDebug1ML("SetTimeout");
  VI.SetTimeout(2.0);
  DumpDebug1ML("GetTimeout");
  CHECK_EQUAL(2.0, VI.GetTimeout());
  VI.SetTimeout(1.0);
  CHECK_EQUAL(1.0, VI.GetTimeout());
  DumpDebug1ML("ReadOutputResistance");
  VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);
  CHECK_EQUAL(PD1_RESISTANCE_LEAKAGE, VI.ReadOutputResistance(pins));
  VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
  CHECK_EQUAL(PD1_RESISTANCE_CONTINUITY, VI.ReadOutputResistance(pins));
}

TEST(GrossFVMV)
{
  DumpDebug0("GrossFVMV");
  // run both on simulator and tester

  PinML pins("pgAll");
  PinML pinCont("pgCont");
  PinML pinLeak("pgLeak");
  PinML pinsTrig("trigOutShared");

/* pd1 pins config: x: PgCont,  o: PgLeak
  1x  2x  3x  4x  5x  6x  7x  8x
    9o 10x 11o 12x 13o 14x 15o
 16x 17x 18x 19x 20x 21x 22x 23x
   24o 25x 26o 27x 28o 29x 30o
 31x 32x 33x 34x 35x 36x 37x 38x
   39o 40x 41o 42x
*/

  DumpDebug1ML("SetSource");
  VI.SetSource(pinCont, VI_SOURCE_LOAD_CONTINUITY); // must be same for all sites
  VI.SetSource(pinLeak, VI_SOURCE_LOAD_LEAKAGE); // must be same for all sites
  CHECK_EQUAL(VI_SOURCE_LOAD_CONTINUITY, VI.GetSource(pinCont));
  CHECK_EQUAL(VI_SOURCE_LOAD_LEAKAGE, VI.GetSource(pinLeak));

  DumpDebug1ML("ForceV");
  double const FORCEV_CONT(-1.5), FORCEV_LEAK(4.5);
  VI.ForceV(pinCont, FORCEV_CONT); // all cont pins will have same force value
  VI.ForceV(pinLeak, FORCEV_LEAK); // all leak pins will have same force value
  CHECK_EQUAL(FORCEV_CONT, VI.GetForceV(pinCont));
  CHECK_EQUAL(FORCEV_LEAK, VI.GetForceV(pinLeak));

  DumpDebug1ML("Connect");
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));

  unsigned isamples, iavg;
  if (deepMemTestEnable) {
     VI.SetTimeout(120.0);
     isamples = 100000; 
     iavg = 1;  
  } else {
     VI.SetTimeout(10.0);
     isamples = 2048;
     iavg = 10;   
  }
  double finterval(10e-6);
  UnsignedM1D iresult1D(pins.GetNumPins(), 0);
  FloatM1D fresult1D(pins.GetNumPins(), -1.0);
  FloatM1D fresult1Dexp(pins.GetNumPins(), FORCEV_CONT);
  FloatM2D fresult2D(pins.GetNumPins(), isamples, -1000.0);
  FloatM2D fresult2Dexp(pins.GetNumPins(), isamples, FORCEV_CONT);
	LTXC::Cosmos::BitMask pinLeakIndex("8,10..14, 23,25..29, 38, 40"); // 0 based
  FloatM1D fleak1D(isamples, FORCEV_LEAK);
  for (auto itr(pinLeakIndex.begin()); !itr.atEnd(); ++itr) {
    fresult1Dexp.SetValue(*itr, FORCEV_LEAK);
    fresult2Dexp.SetValue(*itr, fleak1D);
  }

  DumpDebug1ML("StartMeasure samples no trigger");
  if (RunTime.BreakpointActive("BeforeMeasure"))
      RunTime.Breakpoint("BeforeMeasure", StringS(
         "Before StartMeasure()"));
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, isamples, finterval);
  CHECK_EQUAL(false, VI.Wait(pins));
  VI.ReadMeasureCount(pins, iresult1D, isamples);
  CHECK_EQUAL(isamples, iresult1D);
  CHECK_EQUAL(false, VI.Wait(pins));
  VI.ReadMeasureSamples(pins, fresult2D, fresult2Dexp);
  CHECK_CLOSE(fresult2Dexp, fresult2D, 0.25);
  DumpSamplesM2D(fresult2D);

  DumpDebug1ML("StartMeasure samples no trigger with sample average count being ignored");
  for (int sampleAveCnt = 1; sampleAveCnt < 3; sampleAveCnt++)
  {
      VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, isamples, finterval, sampleAveCnt);
      DumpDebug1ML("ReadMeasureCount");
      CHECK_EQUAL(false, VI.Wait(pins));
      VI.ReadMeasureCount(pins, iresult1D, isamples);
      CHECK_EQUAL(isamples, iresult1D);
      DumpDebug1ML("ReadMeasureSamples");
      CHECK_EQUAL(false, VI.Wait(pins));
      VI.ReadMeasureSamples(pins, fresult2D, fresult2Dexp);
      CHECK_CLOSE(fresult2Dexp, fresult2D, 0.25);
  }

  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef(pinsTrig, "Sync2");

  DumpDebug1ML("StartMeasure average trigger start");
  VI.ForceV(pinCont, FORCEV_CONT); // all cont pins will have same force value
  VI.ForceV(pinLeak, FORCEV_LEAK); // all leak pins will have same force value
  CHECK_EQUAL(FORCEV_CONT, VI.GetForceV(pinCont));
  CHECK_EQUAL(FORCEV_LEAK, VI.GetForceV(pinLeak));

  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync2");
  if (RunTime.BreakpointActive("BeforeMeasure"))
     RunTime.Breakpoint("BeforeMeasure", StringS(
             "Before StartMeasure()"));
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }
  SYS.GenerateTrigger(pinsTrig);
  if (isDebug())
    Breakpoint("GrossFVMV: StartMeasure average trigger start");
  CHECK_EQUAL(false, VI.Wait(pins));
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.DisableInvalidPins();
    LTXC::Core::HWContext hwc;
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setResource(ipins.Begin()->GetTesterBusResourceItem());
    std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_PD1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
    std::cout<<"TRIG_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::TRIG_SIZE)
             <<" AVG_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::AVG_SIZE)
             <<" MEAS_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_SIZE)
             <<"\tTRIG_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::TRIG_CNT)
             <<" AVG_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::AVG_CNT)
             <<" MEAS_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_CNT)<<std::endl;
    std::cout<<"MEASURE_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_CSR)<<std::dec<<std::endl;
  }
  VI.ReadMeasureCount(pins, iresult1D, isamples);
  CHECK_EQUAL(isamples, iresult1D);
  CHECK_EQUAL(false, VI.Wait(pins));
  VI.ReadMeasureAverage(pins, fresult1D, fresult1Dexp);
  CHECK_CLOSE(fresult1Dexp, fresult1D, 0.25);
  DumpSamplesM1D(pins, fresult1D);

  VI.ForceV(pinCont, FORCEV_CONT); // all cont pins will have same force value
  VI.ForceV(pinLeak, FORCEV_LEAK); // all leak pins will have same force value
  CHECK_EQUAL(FORCEV_CONT, VI.GetForceV(pinCont));
  CHECK_EQUAL(FORCEV_LEAK, VI.GetForceV(pinLeak));

  VI.SetMeasureTriggerDelay(pins, 1e-6);
  DumpDebug1ML("StartMeasure average trigger step");
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync2");

  if (RunTime.BreakpointActive("BeforeMeasure"))
     RunTime.Breakpoint("BeforeMeasure", StringS(
             "Before StartMeasure()"));
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, PD1_FORCEV_MAX, isamples, finterval, iavg);
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }
  for (int idx(0); idx < isamples; ++idx) {
    SYS.GenerateTrigger(pinsTrig);
    if (deepMemTestEnable)
        TIME.Wait(10.0e-3);
    else
        TIME.Wait(1e-3);
  }
  if (isDebug())
    Breakpoint("GrossFVMV: StartMeasure average trigger step");
  CHECK_EQUAL(false, VI.Wait(pins));
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.DisableInvalidPins();
    LTXC::Core::HWContext hwc;
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setResource(ipins.Begin()->GetTesterBusResourceItem());
    std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_PD1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
    std::cout<<"TRIG_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::TRIG_SIZE)
             <<" AVG_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::AVG_SIZE)
             <<" MEAS_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_SIZE)
             <<"\tTRIG_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::TRIG_CNT)
             <<" AVG_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::AVG_CNT)
             <<" MEAS_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_CNT)<<std::endl;
    std::cout<<"MEASURE_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_CSR)<<std::dec<<std::endl;
  }
  VI.ReadMeasureCount(pins, iresult1D, isamples);
  CHECK_EQUAL(isamples, iresult1D);
  CHECK_EQUAL(false, VI.Wait(pins));
  VI.ReadMeasureAverage(pins, fresult1D, fresult1Dexp);
  CHECK_CLOSE(fresult1Dexp, fresult1D, 0.25);
  DumpSamplesM1D(pins, fresult1D);
  //for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
  //  std::cout<<"pin"<<std::setw(2)<<pdx+1<<": ("<<fresult1D[pdx]<<")"<<std::endl;

  VI.SetMeasureTriggerDelay(pins, 1e-6);
  DumpDebug1ML("StartMeasure samples trigger step");
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync2");

  if (RunTime.BreakpointActive("BeforeMeasure"))
     RunTime.Breakpoint("BeforeMeasure", StringS(
             "Before StartMeasure()"));
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, isamples, finterval, iavg);
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }
  for (int idx(0); idx < isamples; ++idx) {
    SYS.GenerateTrigger(pinsTrig);
    if (deepMemTestEnable)
        TIME.Wait(10.0e-3);
    else
        TIME.Wait(1e-3);
  }
  if (isDebug())
    Breakpoint("GrossFVMV: StartMeasure average trigger step");
  CHECK_EQUAL(false, VI.Wait(pins));
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.DisableInvalidPins();
    LTXC::Core::HWContext hwc;
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setResource(ipins.Begin()->GetTesterBusResourceItem());
    std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_PD1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
    std::cout<<"TRIG_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::TRIG_SIZE)
             <<" AVG_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::AVG_SIZE)
             <<" MEAS_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_SIZE)
             <<"\tTRIG_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::TRIG_CNT)
             <<" AVG_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::AVG_CNT)
             <<" MEAS_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_CNT)<<std::endl;
    std::cout<<"MEASURE_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_CSR)<<std::dec<<std::endl;
  }
  VI.ReadMeasureCount(pins, iresult1D, isamples);
  CHECK_EQUAL(isamples, iresult1D);
  CHECK_EQUAL(false, VI.Wait(pins));
  VI.ReadMeasureSamples(pins,fresult2D, fresult2Dexp);

  SYS.DisconnectSyncRef(pinsTrig);
  DumpDebug1ML("Initialize");
  VI.Initialize(pins);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
  CHECK_EQUAL(PD1_MEASURE_TRIGGER_DELAY_DEF, VI.GetMeasureTriggerDelay(pins));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
  CHECK_EQUAL(VI_SOURCE_LOAD_CONTINUITY, VI.GetSource(pins));
  CHECK_EQUAL(PD1_FORCEV_DEF, VI.GetForceV(pins));
  CHECK_EQUAL(1.0, VI.GetTimeout());
}

// test GrossMV to measure 0V after GrossFVMV to ensure that forcev are reset to 0V
TEST(GrossMV)
{
  DumpDebug0("GrossMV");
  // run both on simulator and tester

  PinML pins("pgAll");
  PinML pinsTrig("trigOut");

  // Connection assumed to be defaulted to VI_MODE_VM
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));

  unsigned isamples(10), iavg(20);
  double finterval(10e-6);
  UnsignedM1D iresult1D(pins.GetNumPins(), 0);
  FloatM1D fresult1D(pins.GetNumPins(), -1.0);
  FloatM1D fresult1Dexp(pins.GetNumPins(), 0.0);
  FloatM2D fresult2D(pins.GetNumPins(), isamples, -1.0);
  FloatM2D fresult2Dexp(pins.GetNumPins(), isamples, 0.0);
  VI.SetMeasureSamples(pins, isamples);

  // cannot use default VI_MODE_VM as DUT pin would be floating, thus connect to DAC at default 0.0V
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

  DumpDebug1ML("MeasureVAverage");

  if (RunTime.BreakpointActive("BeforeMeasure"))
     RunTime.Breakpoint("BeforeMeasure", StringS(
             "Before MesureVAverage"));
  VI.MeasureVAverage(pins, fresult1D, fresult1Dexp);
  CHECK_CLOSE(fresult1Dexp, fresult1D, 0.25);
  DumpSamplesM1D(pins,fresult1D);
  DumpDebug1ML("MeasureVSamples");

  if (RunTime.BreakpointActive("BeforeMeasure"))
     RunTime.Breakpoint("BeforeMeasure", StringS(
             "Before MeasureVSamples()"));
  VI.MeasureVSamples(pins, fresult2D, fresult2Dexp);
  CHECK_CLOSE(fresult2Dexp, fresult2D, 0.25);
  DumpSamplesM2D(fresult2D);
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  SYS.ConnectSyncRef(pinsTrig, "Sync1");
  VI.SetTimeout(2.0);

  DumpDebug1ML("StartMeasure samples trigger start");
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");

  if (RunTime.BreakpointActive("BeforeMeasure"))
     RunTime.Breakpoint("BeforeMeasure", StringS(
             "Before StartMeasure()"));
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, PD1_FORCEV_MAX, isamples, finterval, iavg);
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }
  SYS.GenerateTrigger(pinsTrig);
  if (isDebug())
    Breakpoint("GrossMV: StartMeasure samples trigger start");
  CHECK_EQUAL(false, VI.Wait(pins));
  if (isDebugTrig()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.DisableInvalidPins();
    LTXC::Core::HWContext hwc;
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setResource(ipins.Begin()->GetTesterBusResourceItem());
    std::cout<<"EVRDBG=0x"<<std::hex<<reg.read(LTXC::PHX_PD1::SEG1::CPIN::EVRDBG)<<std::dec<<std::endl;
    std::cout<<"TRIG_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::TRIG_SIZE)
             <<" AVG_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::AVG_SIZE)
             <<" MEAS_SIZE="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_SIZE)
             <<"\tTRIG_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::TRIG_CNT)
             <<" AVG_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::AVG_CNT)
             <<" MEAS_CNT="<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_CNT)<<std::endl;
    std::cout<<"MEASURE_CSR=0x"<<std::hex<<reg.read(LTXC::PHX_PD1::SEG1::PDIG::MEASURE_CSR)<<std::dec<<std::endl;
  }
  VI.ReadMeasureCount(pins, iresult1D, isamples);
  CHECK_EQUAL(isamples, iresult1D);
  VI.ReadMeasureSamples(pins, fresult2D, fresult2Dexp);
  CHECK_CLOSE(fresult2Dexp, fresult2D, 0.25);
  DumpSamplesM2D(fresult2D);

  // restore to default setup
  SYS.DisconnectSyncRef(pinsTrig);
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
  VI.Disconnect(pins);
  DumpDebug1ML("InitializeMeasure");
  VI.InitializeMeasure(pins);
  VI.SetTimeout(1.0);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(PD1_MEASURE_SAMPLES_MIN, VI.GetSamplesAverageCount(pins));
  CHECK_CLOSE(PD1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins), 1e-10);
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
}

// test continuity measurement performance improvement
TEST(ContinuityPerformanceMeasurementTest)
{
  DumpDebug0("ContinuityPerformanceMeasurement");
  // run both on simulator and tester

  PinML pins("pgAll");

  unsigned testPointHi(5.0);
  unsigned testPointLo(2.0);
  int numActiveSites = ActiveSites.GetNumSites();
  UnsignedM1D iresult1D(pins.GetNumPins(), 0);
  unsigned isamples;
  double measDelay(10e-6);
  double finterval(10e-6);
  FloatM1D fresult1D(pins.GetNumPins(), -1.0);
  FloatM1D fresult1Dexplo(pins.GetNumPins(), 2.0);
  FloatM1D fresult1Dexphi(pins.GetNumPins(), 5.0);

  // loop 1: pin on Continuity DAC,
  // loop 2: pin channels on Leakage DAC, 
  // Measure average mode
  char tmpStr[100];
  for (int test = 0; test < 2; ++test)  // 1st test hw average, 2nd test sw average
  {
      isamples = (test == 0) ? 100 : 1000;  // test hw average (isamples < 128) and sw average (isample >= 128)
      for (int idx = 0; idx < 2; ++idx) {
          snprintf(tmpStr, sizeof(tmpStr), "StartMeasure(%s, VI_MEASURE_AVERAGE, numSamples = %d) using %s start", (idx == 0) ? "VI_MEASURE_V_SEQUENTIAL_CONTINUITY" : "VI_MEASURE_V_SEQUENTIAL_LEAKAGE", isamples, (test == 0) ? "HW_AVG" : "SW_AVG");
          DumpDebug1(tmpStr);
          VI.SetSource(pins, (idx == 0) ? VI_SOURCE_LOAD_CONTINUITY : VI_SOURCE_LOAD_LEAKAGE);  // idx = 0, presetup continutiy level, idx =1, presetup leakage level
          VI.ForceV(pins, (idx == 0) ? testPointLo : testPointHi);
          VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
          VI.SetMeasureDelay(pins, measDelay);
          VI.StartMeasure(pins, (idx == 0) ? VI_MEASURE_V_SEQUENTIAL_CONTINUITY : VI_MEASURE_V_SEQUENTIAL_LEAKAGE, VI_MEASURE_AVERAGE, 10.0, isamples, 10e-6);
          VI.ReadMeasureAverage(pins, fresult1D, -1.443);
          if (!isSim()) {
              VERBOSE_CHECK(checkClose(pins, (idx == 0) ? fresult1Dexplo : fresult1Dexphi, fresult1D, 0.25));
          }
          VI.ForceV(pins, 0.0);
          VI.Disconnect(pins);
      }
  }


  // loop 1: pin on Continuity DAC,
  // loop 2: pin channels on Leakage DAC, 
  // Measure samples mode

  for (int idx = 0; idx < 2 ; ++idx) {
      isamples = (idx == 0) ? 100 : 1000;
      snprintf(tmpStr, sizeof(tmpStr), "StartMeasure(%s, VI_MEASURE_SAMPLES, numSamples = %d) using %s start", (idx == 0) ? "VI_MEASURE_V_SEQUENTIAL_CONTINUITY" : "VI_MEASURE_V_SEQUENTIAL_LEAKAGE", isamples, (idx == 0) ? "HW_AVG" : "SW_AVG");
      DumpDebug1(tmpStr);
      FloatM2D fresult2D(pins.GetNumPins(), isamples , -1.0);
      FloatM2D fresult2Dexplo(pins.GetNumPins(), isamples, 2.0);
      FloatM2D fresult2Dexphi(pins.GetNumPins(), isamples, 5.0);
      VI.SetSource(pins, (idx == 0) ? VI_SOURCE_LOAD_CONTINUITY : VI_SOURCE_LOAD_LEAKAGE);  // idx = 0, presetup continutiy level, idx =1, presetup leakage level
      VI.ForceV(pins, (idx == 0) ? testPointLo : testPointHi);           
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.SetMeasureDelay(pins, measDelay);
      VI.StartMeasure(pins, (idx == 0) ? VI_MEASURE_V_SEQUENTIAL_CONTINUITY : VI_MEASURE_V_SEQUENTIAL_LEAKAGE, VI_MEASURE_SAMPLES, 10.0, isamples, 10e-6);
      VI.ReadMeasureSamples(pins, fresult2D, -1.443);
      if (!isSim()) {
          VERBOSE_CHECK(checkClose(pins, (idx == 0) ? fresult2Dexplo : fresult2Dexphi, fresult2D, 0.25));
      }
      VI.ForceV(pins, 0.0);
      VI.Disconnect(pins);
   }
}


// test Sample Rate Range or Measure Min Delay
TEST(TestSampleRateRange)
{
    DumpDebug0("SampleRateRangeTest");
    // run both on simulator and tester
    PinML pins("pgAll-pin41-pin42");             
    PinML highSampleRatePins("pgHiSampleRate");
    PinML loSampleRatePins("pgLoSampleRate");
    double spec(0.0);
    double specLo(-1.5);
    double specHi(1.5);
    double loSampleRateForce(5.0);
    double hiSampleRateForce(2.0);
    double measDelay(100e-6);
    int measSamples(1);
    float minDelay(4.12e-6);
    FloatM1D results(pins.GetNumPins(), -1.0);
    FloatM1D hiSampleRateResults(highSampleRatePins.GetNumPins(), -1.0);
    FloatM1D loSampleRateResults(loSampleRatePins.GetNumPins(), -1.0);
    FloatM1D utlSimM1D(pins.GetNumPins());
    FloatM1D utlHiSampleRateSimM1D(highSampleRatePins.GetNumPins(), hiSampleRateForce);
    FloatM1D utlLoSampleRateSimM1D(loSampleRatePins.GetNumPins(), loSampleRateForce);
    utlSimM1D = loSampleRateForce;

    for ( int i = 0; i < pins.GetNumPins(); i++) {
        if (i%8 < 4) 
            utlSimM1D[SITE_1][i] = utlSimM1D[SITE_2][i] = hiSampleRateForce;
        else 
            utlSimM1D[SITE_1][i] = utlSimM1D[SITE_2][i] = loSampleRateForce;
    }
    DumpDebug1("Low Sample Rate Range Test");
    VI.SetSource(loSampleRatePins, VI_SOURCE_LOAD_LEAKAGE);                                                                                                                              
    VI.ForceV(loSampleRatePins, loSampleRateForce);

    VI.SetSource(highSampleRatePins, VI_SOURCE_LOAD_CONTINUITY);
    VI.ForceV(highSampleRatePins, hiSampleRateForce);

    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.SetMeasureSamples(pins, measSamples);
    VI.SetMeasureDelay(pins, measDelay);
    VI.MeasureVAverage(pins, results, utlSimM1D);
    if (isSim())
       results = utlSimM1D;
    VERBOSE_CHECK(checkClose(pins, utlSimM1D, results, 0.25));
    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint("AfterTest", StringS(
           "After SetMeasureDelay(lo), MeasureVAverage()"));

    DumpDebug1("High Sample Rate Range Test");

    VI.SetMeasureDelay(highSampleRatePins, measDelay, minDelay);                
    VI.MeasureVAverage(highSampleRatePins, hiSampleRateResults, utlHiSampleRateSimM1D);
    if (isSim())
       hiSampleRateResults = hiSampleRateForce;
    CHECK_CLOSE(hiSampleRateForce, hiSampleRateResults, 0.25);

    FloatM1D getMinDelay = VI.GetMeasureDelay(highSampleRatePins, true);
    CHECK_CLOSE(getMinDelay, 4.12e-6, 1e-10);
    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint("AfterTest", StringS(
           "After SetMeasureDelay(hi), MeasureVAverage()"));

    DumpDebug1("Low Sample Rate Range Test");
    VI.SetMeasureDelay(pins, measDelay);                
    VI.MeasureVAverage(pins, results, utlSimM1D);
    if (isSim())
       results = utlSimM1D;
    VERBOSE_CHECK(checkClose(pins, utlSimM1D, results, 0.25));

    getMinDelay = VI.GetMeasureDelay(pins, true);
    CHECK_CLOSE(getMinDelay, 8.19e-6, 1e-10);

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint("AfterTest", StringS(
           "After SetMeasureDelay(lo), MeasureVAverage()"));

      DumpDebug1("High Sample Rate Range Test");

    VI.SetMeasureDelay(highSampleRatePins, measDelay, minDelay);                
    VI.MeasureVAverage(highSampleRatePins, hiSampleRateResults, utlHiSampleRateSimM1D);
    if (isSim())
       hiSampleRateResults = hiSampleRateForce;
    CHECK_CLOSE(hiSampleRateForce, hiSampleRateResults, 0.25);
    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint("AfterTest", StringS(
           "After SetMeasureDelay(hi), MeasureVAverage()"));

    DumpDebug1("Low Sample Rate Range Test");
    VI.SetMeasureDelay(pins, measDelay);                
    VI.MeasureVAverage(pins, results, utlSimM1D);
    if (isSim())
       results = utlSimM1D;
    VERBOSE_CHECK(checkClose(pins, utlSimM1D, results, 0.25));

    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint("AfterTest", StringS(
           "After SetMeasureDelay(lo), MeasureVAverage()"));

    // restore back the default state
    VI.ForceV(pins, 0.0);
    VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
    VI.Disconnect(pins);
}


TEST(TestHighVoltageDac)
{
    DumpDebug0("HighVoltageDac Test");
    double testPointLo(-10.0);
    double testPointHi(10.0);
    int numTestPoints(11);
    double measDelay(10e-6);
    int measSamples;

    PinML pins("pgAll");             
    FloatM1D results;
    FloatM1D utlSimM1D(pins.GetNumPins(), -10);
    double const testPointStep((testPointHi - testPointLo) / (numTestPoints-1));
    for (int testLoop = 0; testLoop < 4; testLoop++) {
        VI.SetSource(pins, (testLoop % 2) ? VI_SOURCE_LOAD_LEAKAGE : VI_SOURCE_LOAD_CONTINUITY);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        measSamples = (testLoop < 2) ? 100 : 1000;  // the first 2 test perform hw average, later use sw average
        VI.SetMeasureSamples(pins, measSamples);
        VI.SetMeasureDelay(pins, measDelay);
        char tmpStr[1000];
        for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
            double const testPoint(testPointLo + testPointIdx * testPointStep);
            sprintf(tmpStr, "ForceV() in ascending value with source = %s VForce = %fV at VRange = PD_VRANGE_10V Start", (testLoop % 2) ? "VI_SOURCE_LOAD_LEAKAGE" : "VI_SOURCE_LOAD_CONTINUITY", testPoint);  
            DumpDebug1(tmpStr);
            VI.ForceV(pins, testPoint);
            VI.MeasureVAverage(pins, results, utlSimM1D);
            if (isSim())
               results = testPoint;
            CHECK_CLOSE(testPoint, results, 0.75);
            if (!isSim()) {
                DumpSamplesM1D(pins, results);
            }

            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", StringS(
                        "AfterForceV(), MeasureVAverage()"));
        }

        for (int testPointIdx = 0; testPointIdx < numTestPoints; ++testPointIdx) {
            double const testPoint(testPointHi - testPointIdx * testPointStep);
            sprintf(tmpStr, "ForceV() in descending value with source = %s VForce = %fV at VRange = PD_VRANGE_10V Start", (testLoop % 2) ? "VI_SOURCE_LOAD_LEAKAGE" : "VI_SOURCE_LOAD_CONTINUITY", testPoint);  
            DumpDebug1(tmpStr);
            VI.ForceV(pins, testPoint);
            VI.MeasureVAverage(pins, results, utlSimM1D);
            if (isSim())
               results = testPoint;
            CHECK_CLOSE(testPoint, results, 0.75);
            if (!isSim()) {
                DumpSamplesM1D(pins, results);

            }

            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", StringS(
                        "AfterForceV(), MeasureVAverage()"));
        }
    }

    // restore back the default state
    VI.ForceV(pins, 0.0);
    VI.SetSource(pins, VI_SOURCE_LOAD_CONTINUITY);
    VI.Disconnect(pins);
}

namespace {
    class TransitionTable {
    public:
        class Item {
        public:
            int site;
            int pIdx;
            std::vector<int>  edges;
        };
        std::vector<Item> items;
    };

    bool findTransitions(const std::string &name, double measTime, double readTime,
                         FloatM2D mRslts, UnsignedM1D sCount, int trigCount, int expCount) {
        LTXC::Cosmos::CpuTickTime sTag;
        int maxNumT(0);
        int minNumT(0x7fffffff);
		Sites savedSites(ActiveSites);
		int nvals(mRslts.GetSize(1));
		int npins(mRslts.GetSize(2));

        bool err = false;
        int mCount = -1;
		for(int pin(0); pin < npins; ++pin)
			for(SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
				SITE csite(sItr.GetValue());
                bool pfail(false);

                int sCnt = sCount[pin][csite];
                if (mCount < 0) mCount = sCnt;
                if ((expCount > 0) && (sCnt != expCount)) pfail = true;
                if (sCnt != mCount) pfail = true; // All channels must match the same sample count.
                if (sCnt > nvals) {
                    pfail = true;
                    sCnt = nvals;
                }
                err |= pfail;

                int tcnt(0);
                /*double pval(mRslts[pin][0][csite]);
				for(int i(1); i<sCnt; ++i) {
                    double dval(mRslts[pin][i][csite]);
                    double delta(dval - pval);
                    if (delta < 0) delta = -delta;
                    if (delta > 5.0) {
                        pval = dval;
                        tcnt++;
                    }
                }
                */
                if (tcnt > maxNumT) maxNumT = tcnt;
                if (tcnt < minNumT) minNumT = tcnt;
            }
        LTXC::Cosmos::CpuTickTime eTag;
        if (err) std::cout<<"****";
        std::cout <<"TrigTest: "<<name<<" #Samp=";
        if (expCount != trigCount) {
            std::cout<<trigCount<<"/"<<mCount;
            if ((expCount > 0) && (expCount != mCount)) std::cout<<"x"<<expCount;
        }
        else std::cout<<expCount;
        std::cout <<" Meas/ReadTime ="<<LTXC::Cosmos::SecondsValue(measTime)
                  <<" / "<<LTXC::Cosmos::SecondsValue(readTime)
                  <<" / "<<LTXC::Cosmos::SecondsValue(eTag.time(sTag))
                  //<<" NumTrans= "<<maxNumT<<" / "<<minNumT
                  <<", MeasInfo: ["<<mRslts.GetSize(0)
                  <<"]["<<mRslts.GetSize(1)
                  <<"]["<<mRslts.GetSize(2)
                  <<"] : "<<mRslts[0][0]
                  <<std::endl;
        if (err) std::cout<<"**** SampleCountFailure:"<<sCount<<std::endl;

        return err;
    }

    bool doTrigTest(PinML &pins, const std::string &seq, double tDly, double sDly, int mCnt, int aCnt, int exp) {
        bool seqErr(false);
        VI.SetMeasureTriggerDelay(pins, 0.0);
        LTXC::Cosmos::CpuTickTime sTag;
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 10.0, mCnt, sDly, aCnt);
        if (!seq.empty()) {
            SEQ.Start(seq.c_str());
            if (SEQ.Wait()) {
                seqErr = true;
                SEQ.Stop();
            }
        }
        BoolM1D mErrs(VI.Wait(pins));
        LTXC::Cosmos::CpuTickTime mTag;
        UnsignedM1D sCount;
        FloatM2D mRslts;
        VI.ReadMeasureCount  (pins, sCount, exp);
        VI.ReadMeasureSamples(pins, mRslts, -1.442);
        LTXC::Cosmos::CpuTickTime rTag;
        std::stringstream sstr;
        if (!seq.empty()) sstr<<seq;
        else sstr<<"CpuInitiated";
        if (tDly > 1e-9) sstr<<",TrigDly";
        if (aCnt > 1) sstr<<",Avg"<<aCnt;
        bool testErr(findTransitions(sstr.str(), mTag.time(sTag), rTag.time(mTag), mRslts, sCount, mCnt, exp));
        if (seqErr || mErrs.AnyEqual(true)) {
            testErr = true;
            std::cout<<"**** SeqErr="<<seqErr<<", MeasErr="<<mErrs<<std::endl;
        }
        if (!seq.empty() && isDebugTrig()) {
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
            std::cout<<"====================================="<<std::endl;
        }

        // Remove when SPR166727 fixed.
        static bool enSpr(LTXC::Cosmos::EnvAccess::getInt("SPR166727_ENABLE", 0));
        if (!enSpr && ((sCount[0][SITE_1] != mCnt) || testErr && !seq.empty())) {
            SEQ.Start(seq.c_str()); // Generate more triggers to clear out error condition.
            if (SEQ.Wait())
                SEQ.Stop();
        }
        return !testErr;
    }
}

// test Pixel trigger functionality in the HW.
TEST(TriggerHwCheck1)
{
  DumpDebug0("SystemTriggerCheck1");
  // run both on simulator and tester

  PinML pins("pgAll");
  PinML trigPin("trigOutShared");

  // Connection assumed to be defaulted to VI_MODE_VM
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));

  FloatS VForceRng(10);
  FloatS VMeasRng(VForceRng);
  FloatS TFastRate(8.2e-6);// Set to fastest speed.
  FloatS TSlowRate(50.0e-6);// Slow sample speed.

  FloatS VStepP( 7.5);
  FloatS VStepZ( 0.0);
  FloatS VStepN(-7.5);

  // Connect to the leakage Dac.
  VI.SetSource(pins, VI_SOURCE_LOAD_LEAKAGE);
  VI.Connect  (pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ForceV   (pins, VStepZ, VForceRng);

  SYS.ConnectSyncRef(trigPin, "Sync2"); // Use Sequence to generate trigger stream
  SEQ.BeginRecording("FastTrig249");
  for(int i(249); --i >= 0; ) { // Trigger as fast as possible.
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  SEQ.BeginRecording("FastTrig250");
  for(int i(250); --i >= 0; ) { // Trigger as fast as possible.
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  SEQ.BeginRecording("FastTrig251");
  for(int i(251); --i >= 0; ) { // Trigger as fast as possible.
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  SEQ.BeginRecording("FastTrig500");
  for(int i(500); --i >= 0; ) { // Trigger as fast as possible.
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  SEQ.BeginRecording("FastTrig1023");
  for(int i(1023); --i >= 0; ) { // Trigger as fast as possible.
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  SEQ.BeginRecording("FastTrig2047");
  for(int i(2047); --i >= 0; ) { // Trigger as fast as possible.
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  SEQ.BeginRecording("FastTrig2500");
  for(int i(2500); --i >= 0; ) { // Trigger as fast as possible.
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  SEQ.BeginRecording("SlowTrig249");
  for(int i(249); --i >= 0; ) {
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TSlowRate+TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  SEQ.BeginRecording("SlowTrig250");
  for(int i(250); --i >= 0; ) {
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TSlowRate+TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  SEQ.BeginRecording("SlowTrig500");
  for(int i(500); --i >= 0; ) {
      if ((i & 0x7f) == 0)
          VI.ForceV(pins, ((i & 0x80) ? VStepP : VStepN), VForceRng);
      SEQ.Wait(TSlowRate+TFastRate);
      SYS.GenerateTrigger(trigPin);
  }
  SEQ.EndRecording();

  if (isDebugTrig()) {
    std::cout<<"====================================="<<std::endl;
    std::cout<<"Pre-rerun info:"<<std::dec<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    std::cout<<"====================================="<<std::endl;
  }
  if (RunTime.BreakpointActive("BeforeMeasure"))
     RunTime.Breakpoint("BeforeMeasure", StringS("Before CpuTrigLoop1"));

  VI.ForceV (pins, VStepZ, VForceRng);

  // Verify cpu initiated sample measurements function properly.
  CHECK(doTrigTest(pins, "", 0.0, TFastRate, 250,  1, 250));
  CHECK(doTrigTest(pins, "", 0.0, TFastRate, 500,  1, 500));
  CHECK(doTrigTest(pins, "", 0.0, TFastRate, 2500, 1, 2500));
  CHECK(doTrigTest(pins, "", 0.0, TSlowRate, 100,  1, 100));
  CHECK(doTrigTest(pins, "", 0.0, TFastRate, 100, 32, 100));

  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync2");
  if (isDebugTrig()) {
    std::cout<<"====================================="<<std::endl;
    std::cout<<"MultiSample no trig."<<std::dec<<std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    std::cout<<"====================================="<<std::endl;
  }

  // Check trigger based measurements function properly.
  CHECK(doTrigTest(pins,  "FastTrig249", 0.0, TFastRate,  249,  1,  249));
  CHECK(doTrigTest(pins,  "FastTrig250", 0.0, TFastRate,  250,  1,  250));
  CHECK(doTrigTest(pins,  "FastTrig251", 0.0, TFastRate,  251,  1,  251));
  CHECK(doTrigTest(pins,  "FastTrig500", 0.0, TFastRate,  500,  1,  500));
  CHECK(doTrigTest(pins, "FastTrig1023", 0.0, TFastRate, 1023,  1, 1023));
  CHECK(doTrigTest(pins, "FastTrig2047", 0.0, TFastRate, 2047,  1, 2047));
  CHECK(doTrigTest(pins, "FastTrig2500", 0.0, TFastRate, 2500,  1, 2500));

  CHECK(doTrigTest(pins,  "SlowTrig250", 0.0, TFastRate,  250,  1,  250));
  CHECK(doTrigTest(pins,  "SlowTrig500", 0.0, TFastRate,  500,  1,  500));
  CHECK(doTrigTest(pins,  "SlowTrig250", 0.0, TSlowRate,  250,  1,  250));
  CHECK(doTrigTest(pins,  "SlowTrig500", 0.0, TSlowRate,  500,  1,  500));

  // Check that FPGA ignores triggers that occur while measuring.
  CHECK(doTrigTest(pins,  "SlowTrig250", 0.0, TSlowRate,  250,  3,  -1)); // Less than 250 samples expected
  CHECK(doTrigTest(pins,  "SlowTrig500", 0.0, TSlowRate,  500,  3,  -1)); // Less than 500 samples expected

  CHECK(doTrigTest(pins,  "SlowTrig250", 0.0, TFastRate,  250,  7,  250)); // Full 250 expected.
  CHECK(doTrigTest(pins,  "SlowTrig250", 0.0, TFastRate,  250,  8,  -1));  // Less than 250 possible.
  CHECK(doTrigTest(pins,  "SlowTrig250", 0.0, TFastRate,  250, 10,  -1));  // Less than 250 expected.
  CHECK(doTrigTest(pins,  "SlowTrig250", 0.0, TFastRate,  250, 12,  126)); // Half the triggers should be skipped

  CHECK(doTrigTest(pins,  "FastTrig249", TFastRate, TFastRate,  249,  1,  249)); // Trig delay should not cause any misses.
  CHECK(doTrigTest(pins,  "FastTrig250", TFastRate, TFastRate,  250,  1,  250));

  // Do an expected passing condition as last test to clear errors from prior tests
  CHECK(doTrigTest(pins,  "FastTrig2500", 0.0, TFastRate,  250,  1,  250));

  // restore to default setup
  SYS.DisconnectSyncRef(trigPin);
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
  VI.Disconnect(pins);
  SEQ.DeleteAll(); // Delete all sequenced.
}


////////////////////////////////////////////////////////////////////////////////
//
TEST(ValidateMeasurementSamplesMem)
{
    if (!readPerformanceTestEnable) {
        std::cout << "Skipping ValidateMeasurementSamplesMemTest" << std::endl;
        return;
    }
    
    PinML leakPin1("pgLeak1");
    PinML leakPin2("pgLeak2");
    PinML leakPin4("pgLeak4");
    PinML leakPin8("pgLeak8");
    PinML leakPin16("pgLeak16");
    PinML leakPin20("pgLeak20");
    PinML contPin1("pgCont1");
    PinML contPin2("pgCont2");
    PinML contPin4("pgCont4");
    PinML contPin8("pgCont8");
    PinML contPin16("pgCont16");
    PinML contPin20("pgCont20");
    
    
    UTL::ArrayOfPinML leakPinMLArray(6);
    UTL::ArrayOfPinML contPinMLArray(6);
 
    leakPinMLArray[0] = leakPin1;
    leakPinMLArray[1] = leakPin2;
    leakPinMLArray[2] = leakPin4;
    leakPinMLArray[3] = leakPin8;
    leakPinMLArray[4] = leakPin16;
    leakPinMLArray[5] = leakPin20;
    contPinMLArray[0] = contPin1;
    contPinMLArray[1] = contPin2;
    contPinMLArray[2] = contPin4;
    contPinMLArray[3] = contPin8;
    contPinMLArray[4] = contPin16;
    contPinMLArray[5] = contPin20; 

    Sites savedSites = ActiveSites;
    PinML pgAll("pgAll");
    double contForce = 7.0;
    double leakForce = 2.0;    
    vector<int>  numSamples = {1, 10, 100, 1000, 10000};   //  , 100000};
    double finterval = 10e-6;

    // Test ForceVMeasureV then perform read sample
    for (vector<int>::iterator isamples = numSamples.begin(); isamples != numSamples.end(); ++isamples)
    {
        std::cout << "**** ReadMeasureSample() by forceV - numSamples = " << *isamples << std::endl;     
        for (int pinLoop = 0; pinLoop < 6; ++pinLoop)
        {
        
            PinML pins = contPinMLArray[pinLoop] + leakPinMLArray[pinLoop];  
            int numPins = pins.GetNumPins();
            FloatM2D simResults(numPins, (*isamples), 0.0);
            FloatM2D results;
            for ( int i = 0; i < numPins; i++) {
                if (i%numPins  < numPins/2) 
                    simResults[SITE_1][i] = simResults[SITE_2][i] = contForce;
                else 
                    simResults[SITE_1][i] = simResults[SITE_2][i] = leakForce;
            }
        
            VI.SetSource(contPinMLArray[pinLoop],  VI_SOURCE_LOAD_CONTINUITY);
            VI.ForceV(contPinMLArray[pinLoop], contForce);            
            VI.SetSource(leakPinMLArray[pinLoop],  VI_SOURCE_LOAD_LEAKAGE);
            VI.ForceV(leakPinMLArray[pinLoop], leakForce);        
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 10.0, (*isamples), finterval);
            VI.Wait(pins);
            
            UnsignedM1D count(numPins, (*isamples));            
            VI.ReadMeasureCount(pins, count, (*isamples));
            if (!isSim()) CHECK_EQUAL(count, (*isamples));
            
            VI.ReadMeasureSamples(pins, results, simResults);
            DumpSamplesM2D(pins, results);
            DumpSamplesM2D(pins, simResults);               
            CHECK_CLOSE(simResults, results, 0.25);
            VI.Disconnect(pins, VI_TO_DUT);
        }
    }

    LTXC::Cosmos::BitMask useDefaultsSave[2];   // max 2 brd;
    int brdCnt = 0;
    utl_IPinML ipgAll(UTL_GetInternalPinML(pgAll));
    ipgAll.DisableInvalidPins();    
    // retrieve useDefault cal flag from calData struct then store it, and update with use defaults (no cal)
    for (LTXC::Core::SegmentRsrcIter segItr(ipgAll.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        LTXC::PD::PDCalData &calData(LTXC::PD::PDCalData::reference(segItr.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        //cout << "original useDefault = " << calData.useDefaults << endl;
        useDefaultsSave[brdCnt++] = calData.useDefaults;
        calData.useDefaults = (1 << LTXC::PD::PDCalData::PPMU_MV);
        //cout << "updated useDefault = " << calData.useDefaults << endl;
    }
    
    // Test ForceVMeasureV then override the sample memory and readback
    std::cout << "**** ReadMeasureSamples() by generating samples data ****" << std::endl;
    for (vector<int>::iterator isamples = numSamples.begin(); isamples != numSamples.end(); ++isamples)
    {
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d\n", *isamples);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");              
        for (int pinLoop = 0; pinLoop < 6; ++pinLoop)
        {
            PinML pins = contPinMLArray[pinLoop] + leakPinMLArray[pinLoop];
            int numPins = pins.GetNumPins();
            Sites sites;
            printf("%20d,", numPins);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.SetSource(contPinMLArray[pinLoop],  VI_SOURCE_LOAD_CONTINUITY);
                VI.ForceV(contPinMLArray[pinLoop], contForce);
                VI.SetSource(leakPinMLArray[pinLoop],  VI_SOURCE_LOAD_LEAKAGE);
                VI.ForceV(leakPinMLArray[pinLoop], leakForce);        
                PinML pins = contPinMLArray[pinLoop] + leakPinMLArray[pinLoop];
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                int numPins = pins.GetNumPins();
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 10.0, (*isamples), finterval);
                VI.Wait(pins);
                UnsignedM1D count(numPins, (*isamples));
                VI.ReadMeasureCount(pins, count, (*isamples));
                if (!isSim()) CHECK_EQUAL(count, (*isamples));
                
                FloatM2D results;
                FloatM2D newSimResults(numPins, (*isamples), 0.0); 
                // Modify the capture memory
                utl_IPinML ipins(UTL_GetInternalPinML(pins));
                ipins.DisableInvalidPins();
                LTXC::Cosmos::ArrayOfInt dataArr;
                dataArr.resize((*isamples) * 320);
                double startVal = 0.0;
                unsigned hwRawSize((*isamples) * 320);
                LTXC::Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);
                
                // Override the DDRDAT memory values 
                for (LTXC::Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
                {
                    utl_IPinML segPins(ipins);
                    segPins.FilterToTesterBusRsrc(*segItr);
                    // fil up the datal                
                    for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
                    {
                        int pi = pinIter->GetBoardChannel();
                        int piIdx = pinIter->GetPinIndex();
                        for (int samp = 0; samp < (*isamples); ++samp) {
                            double mydat = (rand() % 10 )- 5; //Gives a number between -5 and 5
                            rawData[pi*(*isamples) + samp] = convertDouble2Int(mydat, PD1_MEASURE_SAMPLE_LSB);
                            newSimResults[pinIter->GetSite()][piIdx][samp] = mydat;
                        }  
                    }
                                
                    if (isDebug())
                        for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
                        {
                            int pi = pinIter->GetBoardChannel();
                            int piIdx = pinIter->GetPinIndex();
                            cout << "piIdx = " << piIdx << " pi = " << pi << " (";
                            for (int samp = 0; samp < (*isamples); ++samp) {
                                cout << convertInt2Double(rawData[pi*(*isamples) + samp], PD1_MEASURE_SAMPLE_LSB) << ", ";
                            }
                            cout << ")" << endl;                        
                        }
                    
                    LTXC::Core::HWContext hwc;
                    LTXC::Core::Register &reg(hwc.getRegister());
                    for (LTXC::Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
                    {
                         reg.setResource(*rItr);
                         reg.write(LTXC::PHX_PD1::SEG1::PDIG::DDRDAT_P, PD1_MEASURE_SAMPLES_MAX * rItr.getInstrRelativeId());
                         LTXC::Cosmos::ArrayOfInt chanData(&rawData[(*isamples) * rItr.getInstrRelativeId()], (*isamples), false);
                         reg.dmaWrite(LTXC::PHX_PD1::SEG1::PDIG::DDRDAT, chanData);
                    }
                }
                double time = 0;
                int maxLoops = 32;
    
                TIME.WaitForAllDelays();
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    VI.ReadMeasureSamples(pins, results, newSimResults);
                    time += TIME.StopTimer();
                }                                
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
                CHECK_CLOSE(newSimResults, results, 0.25);
                DumpSamplesM2D(pins, newSimResults);
                DumpSamplesM2D(pins, results);   
            }
            printf("\n");
        }
    }
    printf("\n\n\n");           
       
    RunTime.SetActiveSites(savedSites);
    VI.ForceV(pgAll, 0.0);
    VI.Disconnect(pgAll, VI_TO_DUT);
    brdCnt = 0;
    // Restore cal flag back
    for (LTXC::Core::SegmentRsrcIter segItr(ipgAll.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        LTXC::PD::PDCalData &calData(LTXC::PD::PDCalData::reference(segItr.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        calData.useDefaults = useDefaultsSave[brdCnt++];
    }
    
}



TEST(ValidateAverageMeasurementSamplesMem)
{
    if (!readPerformanceTestEnable) {
        std::cout << "Skipping ValidateAverageMeasurementSamplesMemTest" << std::endl;
        return;
    }
    
    PinML leakPin1("pgLeak1");
    PinML leakPin2("pgLeak2");
    PinML leakPin4("pgLeak4");
    PinML leakPin8("pgLeak8");
    PinML leakPin16("pgLeak16");
    PinML leakPin20("pgLeak20");
    PinML contPin1("pgCont1");
    PinML contPin2("pgCont2");
    PinML contPin4("pgCont4");
    PinML contPin8("pgCont8");
    PinML contPin16("pgCont16");
    PinML contPin20("pgCont20");
    
    
    UTL::ArrayOfPinML leakPinMLArray(6);
    UTL::ArrayOfPinML contPinMLArray(6);
 
    leakPinMLArray[0] = leakPin1;
    leakPinMLArray[1] = leakPin2;
    leakPinMLArray[2] = leakPin4;
    leakPinMLArray[3] = leakPin8;
    leakPinMLArray[4] = leakPin16;
    leakPinMLArray[5] = leakPin20;
    contPinMLArray[0] = contPin1;
    contPinMLArray[1] = contPin2;
    contPinMLArray[2] = contPin4;
    contPinMLArray[3] = contPin8;
    contPinMLArray[4] = contPin16;
    contPinMLArray[5] = contPin20; 

    Sites savedSites = ActiveSites;
    PinML pgAll("pgAll");
    double contForce = 7.0;
    
    vector<int>  numSamples = {200, 500, 1000, 10000};   
    double finterval = 10e-6;
    LTXC::Cosmos::BitMask useDefaultsSave[2];   // max 2 brd;
    int brdCnt = 0;
    utl_IPinML ipgAll(UTL_GetInternalPinML(pgAll));
    ipgAll.DisableInvalidPins();
 
    // Test ForceVMeasureV then perform read average
    for (vector<int>::iterator isamples = numSamples.begin(); isamples != numSamples.end(); ++isamples)
    {
        std::cout << "**** ReadMeasureAverage() by forceV - numSamples = " << *isamples << std::endl;
        PinML pins("pgAll");
        int numPins = pins.GetNumPins();
        FloatM1D simResults(numPins, contForce);
        FloatM1D results;
    
        VI.SetSource(pins,  VI_SOURCE_LOAD_CONTINUITY);
        VI.ForceV(pins, contForce);            
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 10.0, (*isamples), finterval);
        VI.Wait(pins);
        
        VI.ReadMeasureAverage(pins, results, simResults);
        DumpSamplesM1D(pins, results);
        DumpSamplesM1D(pins, simResults);               
        CHECK_CLOSE(simResults, results, 0.25);
        VI.Disconnect(pins, VI_TO_DUT);
    }
    // retrieve useDefault cal flag from calData struct then store it, and update with use defaults (no cal)    
    for (LTXC::Core::SegmentRsrcIter segItr(ipgAll.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        LTXC::PD::PDCalData &calData(LTXC::PD::PDCalData::reference(segItr.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        //cout << "original useDefault = " << calData.useDefaults << endl;
        useDefaultsSave[brdCnt++] = calData.useDefaults;
        calData.useDefaults = (1 << LTXC::PD::PDCalData::PPMU_MV);
        //cout << "updated useDefault = " << calData.useDefaults << endl;
    }
    // Test ForceVMeasureV then override the sample memory and readback average
    std::cout << "**** ReadMeasureAverage() using generated samples data **** " << std::endl;    
    for (vector<int>::iterator isamples = numSamples.begin(); isamples != numSamples.end(); ++isamples)
    {
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d\n", *isamples);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");              
        for (int pinLoop = 0; pinLoop < 6; ++pinLoop)
        {
            PinML pins = contPinMLArray[pinLoop] + leakPinMLArray[pinLoop];
            int numPins = pins.GetNumPins();
            Sites sites;
            printf("%20d,", numPins);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.SetSource(pgAll,  VI_SOURCE_LOAD_CONTINUITY);
                VI.ForceV(pgAll, contForce);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);               
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 10.0, (*isamples), finterval);
                VI.Wait(pins);
                
                FloatM1D results;
                FloatM1D newSimResults(pins.GetNumPins(), 0.0); 
                // Modify the capture memory
                utl_IPinML ipins(UTL_GetInternalPinML(pins));
                ipins.DisableInvalidPins();
                LTXC::Cosmos::ArrayOfInt dataArr;
                dataArr.resize((*isamples) * 320);
                double startVal = 0.0;
                unsigned hwRawSize((*isamples) * 320);
                LTXC::Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);
                UnsignedM1D accumM1D(pins.GetNumPins(), 0);
                // Override the DDRDAT memory values 
                for (LTXC::Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
                {
                    utl_IPinML segPins(ipins);
                    segPins.FilterToTesterBusRsrc(*segItr);
                    // fil up the datal                
                    for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
                    {
                        int pi = pinIter->GetBoardChannel();
                        int piIdx = pinIter->GetPinIndex();
                        unsigned int accum = 0;
                        for (int samp = 0; samp < (*isamples); ++samp) {
                            double mydat = (rand() % 10 )- 5; //Gives a number between -5 and 5
                            rawData[pi*(*isamples) + samp] = convertDouble2Int(mydat, PD1_MEASURE_SAMPLE_LSB);
                            accum += convertDouble2Int(mydat, PD1_MEASURE_SAMPLE_LSB);
                        }
                        newSimResults[pinIter->GetSite()][piIdx] = convertInt2Double(accum, PD1_MEASURE_SAMPLE_LSB)/(*isamples);
                    }
                                
                    if (isDebug())
                        for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
                        {
                            int pi = pinIter->GetBoardChannel();
                            int piIdx = pinIter->GetPinIndex();
                            cout << "piIdx = " << piIdx << " pi = " << pi << " (";
                            for (int samp = 0; samp < (*isamples); ++samp) {
                                cout << convertInt2Double(rawData[pi*(*isamples) + samp], PD1_MEASURE_SAMPLE_LSB) << ", ";
                            }
                            cout << ")" << endl;                        
                        }
                    
                    LTXC::Core::HWContext hwc;
                    LTXC::Core::Register &reg(hwc.getRegister());
                    for (LTXC::Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
                    {
                         reg.setResource(*rItr);
                         reg.write(LTXC::PHX_PD1::SEG1::PDIG::DDRDAT_P, PD1_MEASURE_SAMPLES_MAX * rItr.getInstrRelativeId());
                         LTXC::Cosmos::ArrayOfInt chanData(&rawData[(*isamples) * rItr.getInstrRelativeId()], (*isamples), false);
                         reg.dmaWrite(LTXC::PHX_PD1::SEG1::PDIG::DDRDAT, chanData);
                    }
                }
   
                double time = 0;
                int maxLoops = 32;
        
                TIME.WaitForAllDelays();
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    VI.ReadMeasureAverage(pins, results, newSimResults);
                    time += TIME.StopTimer();
                }                                
                printf("%20g,", time / maxLoops * 1e3);
                VI.Disconnect(pins, VI_TO_DUT);            
                CHECK_CLOSE(newSimResults, results, 0.25);
                DumpSamplesM1D(pins, results);
                DumpSamplesM1D(pins, newSimResults);

            }
            printf("\n");
        }
    }
    printf("\n\n\n");     
       
    RunTime.SetActiveSites(savedSites);
    VI.ForceV(pgAll, 0.0);
    VI.Disconnect(pgAll, VI_TO_DUT);
    brdCnt = 0;
    // Restore cal flag back
    for (LTXC::Core::SegmentRsrcIter segItr(ipgAll.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        LTXC::PD::PDCalData &calData(LTXC::PD::PDCalData::reference(segItr.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        calData.useDefaults = useDefaultsSave[brdCnt++];
    }
    
}
