//-----------------------------------------------------------------------------
// viHdviLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the hdvi driver.
// Requires a tester with at least 1 hdvi board, in order to pass.
// The viHdviEUT.uno/viHdviHUT.una file must be adjusted to match the hdvi board in the
// particular tester.
// 
// This is a 2 site program.
// 
//   Diamond     Unison       Resistor
//   Channels    Channels     Values
//   ----------------------------------
//   0-1         1-2          1 M Ohms
//   2-3         3-4          1 M Ohms, 0.1 uF
//   4-7         5-8          40 Ohms
//   8-11        9-12         392 Ohms
//   12-15       13-16        3920 Ohms
//   16-19       17-20        8 Ohms (ganged by 2)
//   20-23       21-24        8 Ohms (ganged by 2)
//   24-31       25-32        4 Ohms (ganged by 4)
//   32-39       33-40        4 Ohms (ganged by 4)
//   40-55       41-56        2 Ohms (ganged by 8)
//   56-71       57-72        2 Ohms (ganged by 8)
//
//   Pins        Unison Channels
//   ----------------------------------
//   Pin1        1, 3
//   Pin2        2, 4
//   Pin3        5, 7
//   Pin4        6, 8
//   Pin5        9, 11
//   Pin6        10, 12
//   Pin7        13, 15
//   Pin8        14, 16
//   Pin9        17, 21
//   Pin10       19, 23
//   Pin11       25, 33
//   Pin12       29, 37
//   Pin13       41, 57
//   Pin14       49, 65
//
//   PinGroups   Pins
//   ----------------------------------
//   Odd1        Pin1, Pin3
//   Even1       Pin2, Pin4
//   All1        Pin1, Pin2, Pin3, Pin4
//   Odd2        Pin5, Pin7
//   Even2       Pin6, Pin8
//   All2        Pin5, Pin6, Pin7, Pin8
//   Odd3        Pin7
//   Even3       Pin8
//   All3        Pin7, Pin8
//   Odd4        Pin1
//   Even4       Pin2
//   All4        Pin1, Pin2
//   Odd5        Pin3
//   Even5       Pin4
//   All5        Pin3, Pin4
//   GangBy2     Pin9,  Pin10
//   GangBy4     Pin11, Pin12
//   GangBy8     Pin13, Pin14
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "CSCHDVIRegDef.h"
#include <cmath>
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "unit_test/UnitTestDebug.h"
#include <stdlib.h>
#include <iomanip>
#include <numeric>
#include <algorithm>
#include "testerbus/manager/TesterBusIf.h"
#include "TestProg.hxx"

#define REPORT_TEST_TIME
//#define REPORT_MEASUREMENT_RESULT  // enable this to confirm CFM measurements match non-CFM measurements

#define Test_LoadBoardCheck                 1
#define Test_ExtendedValidation             1
#define Test_Defaults                       1
#define Test_NoOp                           1
#define Test_Constraints                    1
#define Test_NegativeTests                  1
#define Test_Config                         1
#define Test_AnalogPinBase                  1
#define Test_Connect                        1
#define Test_Force                          1
#define Test_Loadboard                      1
#define Test_IFVMWithForceControl           1
#define Test_VFVMCpuTrigger                 1
#define Test_VFVMDiffCpuTrigger             1
#define Test_VFIMCpuTrigger                 1
#define Test_IFIMCpuTrigger                 1
#define Test_IFVMCpuTrigger                 1
#define Test_Waveform                       1
#define Test_Compensation                   1
#define Test_Miscellaneous                  1
#define Test_Ripple                         1
#define Test_WaveformWithScope              1
#define Test_PasWaveformWithOddEvenChannelsAcrossSites  1
#define Test_VFIMSiteSequence               1
#define Test_PasWaveformOddEvenChans        1
#define Test_MeasureVIAveragePTE            1
#define Test_IFIM_SPR162568                 1
#define Test_IFVM_SPR161696                 1
#define Test_VCLAMP_SPR165821               1
#define Test_SYSConnectHDVItoDVM            1
#define Test_ConnectState_SPR169204         1
#define Test_CFM_NegativeTests              1
#define Test_CFM_EUT                        1
#define Test_CFM_Benchmark_Setup            1  // This should be enabled if any subsequent benchmark test is enabled
#define Test_CFM_HUT_MeasureVIAveragePTE    1
#define Test_CFM_HUT_IFIM_SPR162568         1
#define Test_CFM_HUT_IFVM_SPR161696         1
#define Test_CFM_Benchmark                  1
#define Test_VI_OPT_FVMV                    1
#define Test_VI_OPT_FVMI_NonGanged          1
#define Test_VI_OPT_FVMI_Ganged             1
#define Test_VI_OPT_FIMI_NonGanged          1
#define Test_VI_OPT_FIMI_Ganged             1
#define Test_VI_OPT_FIMV_NonGanged          1
#define Test_VI_OPT_FIMV_Ganged             1
#define Test_VI_OPT_CheckAverage            1
#define Test_FORCE_SPR191036                1

using namespace LTXC;
using namespace UT_DEBUG;

////////////////////////////////////////////////////////////////////
//
#define DOUT_1(v1) \
            do \
            { \
                dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = " << v1 << endl; \
            } while (0)

#define DOUT_2(v1,v2) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<< endl; \
            } while (0)

#define DOUT_3(v1,v2,v3) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<< endl; \
            } while (0)

#define DOUT_4(v1,v2,v3,v4) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<< endl; \
            } while (0)

#define DOUT_5(v1,v2,v3,v4,v5) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<< endl; \
            } while (0)

#define DOUT_6(v1,v2,v3,v4,v5,v6) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<<", "<<  #v6 <<" = "<< v6 << endl; \
            } while (0)

#define DOUT_7(v1,v2,v3,v4,v5,v6,v7) \
            do \
            { \
               dout<< __FILE__<<" "<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<<", "<<  #v6 <<" = "<< v6<<", "<<  #v7 <<" = "<< v7 << endl; \
            } while (0)

#define DOUT_(_1, _2, _3, _4, _5, _6, _7,  N, ...) N
#define DOUT(...) DOUT_(__VA_ARGS__,DOUT_7,DOUT_6,DOUT_5,DOUT_4,DOUT_3,DOUT_2,DOUT_1)(__VA_ARGS__)

#define DTRACE() if (1) dout<< __FILE__<<":"<<__LINE__<<": "<<"info: "<<__FUNCTION__<<endl;

///////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, bool expected, BoolM1D (*fn)(const PinML&))
{
    return checkEqual(pins, expected, fn(pins));
}

///////////////////////////////////////////////////////////////////////////////
//
template<class T>
bool checkEqual(PinML pins, T expected, EnumM1D<T> (*fn)(const PinML&))
{
    return checkEqual(pins, expected, fn(pins));
}

///////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, double expected, FloatM1D (*fn)(const PinML&), double t)
{
    return checkClose(pins, expected, fn(pins), t);
}

///////////////////////////////////////////////////////////////////////////////
//
void dump(PinML pins, FloatM1D (*fn)(const PinML&))
{
    return dump(pins, fn(pins));
}

///////////////////////////////////////////////////////////////////////////////
//
template<class T>
void dump(PinML pins, EnumM1D<T> (*fn)(const PinML&))
{
    dump(pins, fn(pins));
}


using namespace LTXC;
using namespace UT_DEBUG;

////////////////////////////////////////////////////////////////////
//
#define DOUT_1(v1) \
            do \
            { \
                dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = " << v1 << endl; \
            } while (0)

#define DOUT_2(v1,v2) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<< endl; \
            } while (0)

#define DOUT_3(v1,v2,v3) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<< endl; \
            } while (0)

#define DOUT_4(v1,v2,v3,v4) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<< endl; \
            } while (0)

#define DOUT_5(v1,v2,v3,v4,v5) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<< endl; \
            } while (0)

#define DOUT_6(v1,v2,v3,v4,v5,v6) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<<", "<<  #v6 <<" = "<< v6 << endl; \
            } while (0)

#define DOUT_7(v1,v2,v3,v4,v5,v6,v7) \
            do \
            { \
               dout<< __FILE__<<" "<<__LINE__<<": " <<"info: "<< #v1<<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<<", "<<  #v6 <<" = "<< v6<<", "<<  #v7 <<" = "<< v7 << endl; \
            } while (0)

#define DOUT_(_1, _2, _3, _4, _5, _6, _7,  N, ...) N
#define DOUT(...) DOUT_(__VA_ARGS__,DOUT_7,DOUT_6,DOUT_5,DOUT_4,DOUT_3,DOUT_2,DOUT_1)(__VA_ARGS__)

#define DTRACE() if (1) dout<< __FILE__<<":"<<__LINE__<<": "<<"info: "<<__FUNCTION__<<endl;

///////////////////////////////////////////////////////////////////////////////
//
// bool checkEqual(PinML pins, bool expected, BoolM1D (*fn)(const PinML&))
// {
//     return checkEqual(pins, expected, fn(pins));
// }

// ///////////////////////////////////////////////////////////////////////////////
// //
// template<class T>
// bool checkEqual(PinML pins, T expected, EnumM1D<T> (*fn)(const PinML&))
// {
//     return checkEqual(pins, expected, fn(pins));
// }

// ///////////////////////////////////////////////////////////////////////////////
// //
// bool checkClose(PinML pins, double expected, FloatM1D (*fn)(const PinML&), double t)
// {
//     return checkClose(pins, expected, fn(pins), t);
// }

// ///////////////////////////////////////////////////////////////////////////////
// //
// void dump(PinML pins, FloatM1D (*fn)(const PinML&))
// {
//     return dump(pins, fn(pins));
// }

// ///////////////////////////////////////////////////////////////////////////////
// //
// template<class T>
// void dump(PinML pins, EnumM1D<T> (*fn)(const PinML&))
// {
//     dump(pins, fn(pins));
// }


//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  bool isPHX = (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix

  PinML allMappedHdviPins;

  bool isDebug() {
    static bool debug = !!::getenv("LOADBOARD_DEBUG");
    return debug;
  }

  bool isWaitHold() {
    static bool hold = !!::getenv("HOLD_DEBUG");
    return hold;
  }

  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) 
    {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

#ifdef REPORT_TEST_TIME
  unsigned int numCFMBenchmarkedTests(0);
  double MeasureVIAverageOldTime(0.0);
  double FIMIOldTime(0.0);
  double FIMVOldTime(0.0);
  double MeasureVIAverageNewTime(0.0);
  double FIMINewTime(0.0);
  double FIMVNewTime(0.0);
  const double PERFORMANCE_IMPROVEMENT_PASS_THRESHOLD(0.25);  // 25% average performance improvement from atomic to CFM
#endif
  const double MAX_VOLTAGE(CSCHDVI::VIS_VRANGE_7V);      // +7.0 V
  const double MIN_VOLTAGE(-CSCHDVI::VIS_VRANGE_7V);     // -7.0 V
  const double MAX_VOLTAGE_PAS(CSCHDVI::PAS_VRANGE_6V);  // +6.0 V
  const double MIN_VOLTAGE_PAS(-CSCHDVI::PAS_VRANGE_6V); // -6.0 V
  const double MAX_CURRENT(CSCHDVI::VIS_IRANGE_256mA);   // +256 mA
  const double MIN_CURRENT(-CSCHDVI::VIS_IRANGE_256mA);  // -256 mA
  const double MAX_IRANGE(CSCHDVI::VIS_IRANGE_256mA);    // max current range for none ganged mode
  const double MIN_IRANGE(-CSCHDVI::VIS_IRANGE_256mA);   // mix current range for none ganged mode
  const double MAX_VRANGE(CSCHDVI::VIS_VRANGE_7V);       // +7.0 V
  const double MIN_VRANGE(-CSCHDVI::VIS_VRANGE_7V);      // -7.0 V
  const double MAX_VRANGE_PAS(CSCHDVI::PAS_VRANGE_6V);   // +6.0 V
  const double MIN_VRANGE_PAS(-CSCHDVI::PAS_VRANGE_6V);  // -6.0 V
  const double MAX_VCLAMP(CSCHDVI::VIS_VRANGE_7V);       // +7.0 V
  const double MIN_VCLAMP(-CSCHDVI::VIS_VRANGE_7V);      // -7.0 V
  const double MAX_ICLAMP(CSCHDVI::VIS_IRANGE_256mA);    // +256 mA
  const double MIN_ICLAMP(-CSCHDVI::VIS_IRANGE_256mA);   // -256 mA
  const double DEFAULT_VCLAMP(CSCHDVI::VIS_VRANGE_7V);   // +7.0 V
  const double DEFAULT_ICLAMP(CSCHDVI::DEFAULT_USR_ICLAMP_VALUE_SRC); // 200 mA
  const double DEFAULT_VOLTAGE(0.0);
  const double DEFAULT_CURRENT(0.0);
  const double MAX_INIT(0.0);
  const double MIN_INIT(0.0);
  const double DEFAULT_VRANGE(CSCHDVI::VIS_VRANGE_7V);     // 7.0 V
  const double DEFAULT_VRANGE_PAS(CSCHDVI::PAS_VRANGE_6V); // 6.0 V
  const double DEFAULT_IRANGE(CSCHDVI::VIS_IRANGE_256mA);  // 256 mA
  const double DEFAULT_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE);
  const double DEFAULT_FILTER_FREQUENCY(0.0);              // TBD: need to figure out the value
  const double MEASURE_DELAY(5e-6); // delay between raw samples is 5 us
  const unsigned int MAX_MEASURE_AVG_SAMPLES(CSCHDVI::MAX_AVG_COUNT); // max average sample count: 32768 
  const unsigned int MAX_MEASURE_SAMPLES(CSCHDVI::VIS_CAPTURE_SIZE);  // max capture memory: 1024
  const unsigned int MIN_MEASURE_SAMPLES(1); // min average sample count
  const unsigned int DEFAULT_MEASURE_SAMPLES(1); // default average sample count

  const unsigned int MIN_WAVEFORM_SIZE_VIS(1);
  const unsigned int MAX_WAVEFORM_SIZE_VIS(CSCHDVI::VIS_WAVEFORM_SIZE);
  const unsigned int MIN_WAVEFORM_SIZE_PAS(1);
  const unsigned int MAX_WAVEFORM_SIZE_PAS(CSCHDVI::PAS_WAVEFORM_SIZE);
  const unsigned int MIN_WAVEFORM_LOOP_COUNT(0);
  const unsigned int MAX_WAVEFORM_LOOP_COUNT(1);
  const double       MIN_SAMPLE_RATE_PAS(CSCHDVI::PAS_MIN_FREQUENCY);
  const double       MAX_SAMPLE_RATE_PAS(CSCHDVI::PAS_MAX_FREQUENCY);
  const int          INVALID_SYNCREF_LINE(-1);
  const double       CLOAD_50uF(50.0e-6); // 50 uF
  const double       CLOAD_1uF(1.0e-6);   // 1 uF
  const double       CLOAD_20nF(20.0e-9); // 20 nF
  const double       DEFAULT_CLOAD(CLOAD_20nF); // for CSC::DMD::COMP_NORMAL 
  const VI_COMPENSATION_TYPE DEFAULT_COMP_TYPE(VI_COMP_MIN_SETTLING_TIME); // for CSC::DMD::SLEW_NORMAL
  const double       DEFAULT_TIMEOUT(1.0);
  const double       DEFAULT_DUTY_CYCLE_CREDIT(1.0);

  //--------------------------------------------------------------------------
  std::string TestName(const std::string& prettyFunction)
  {
      size_t colons = prettyFunction.find("::");
      if (colons == std::string::npos)
          return "::";
      size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
      size_t end = colons - begin;
      return prettyFunction.substr(begin, end);
  }

  //--------------------------------------------------------------------------
  class TestMsg 
  {
  private:
      const std::string _test;
      const LTXC::Cosmos::CpuTickTime startTime;

  public:
      TestMsg(const std::string &prettyFunction) : _test(TestName(prettyFunction)) {
          std::cout << "-----------------------------" << std::endl;
          std::cout << "Entering TEST(" << _test << ")" << std::endl;
      }

      ~TestMsg() {
          std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
          std::cout << "Elapsed time = " << LTXC::Cosmos::CpuTickTime().time(startTime) << std::endl;
          std::cout << "-----------------------------" << std::endl;
      }
  };

  //--------------------------------------------------------------------------
  class CoutPrecision
  {
  private:
      std::streamsize oldPrec;
  public:

      CoutPrecision(int newPrec)
      {
          oldPrec = std::cout.precision(); // Save precision
          std::cout.precision(newPrec);
      }

      ~CoutPrecision()
      {
          std::cout.precision(oldPrec);
      }
  };

  //--------------------------------------------------------------------------
  class VI_OPT
  {
  private:
      // Class controls these private members
      LTXC::Cosmos::CpuTickTime StartTime;
      std::vector<FloatM1D> M1DResults;
      std::vector<double> ElapsedTimes;
      unsigned int Count;
      bool isDebug;

  public:
      // Public definitions
      enum VI_OPT_TEST  { 
          VI_OPT_TEST_NONE, 
          VI_OPT_TEST_ATOMIC, 
          VI_OPT_TEST_DCTEST_SCALAR, 
          VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP,
          VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP
      };

      std::vector<std::string> VI_OPT_TEST_NAMES = { 
          "VI_OPT_TEST_NONE", 
          "VI_OPT_TEST_ATOMIC", 
          "VI_OPT_TEST_DCTEST_SCALAR",
          "VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP",
          "VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP"
      };

      typedef std::pair<VI_OPT_TEST, double> TestTime;

      // Caller TEST(TestName) sets these public members
      std::string         TestName;
      PinML               Pins;
      VI_OPT_TEST         TestType;
      VI_FORCE_TYPE       ForceType;
      double              ForceValue;
      double              ForceRange;
      double              ClampMaxValue;
      double              ClampMinValue;
      VI_MEASURE_TYPE     MeasureType;
      double              MeasureRange;
      unsigned int        Samples;
      double              SettlingDelay;
      double              ExpectedValue;
      double              Tolerance;
      VI_CONNECT_SEQUENCE Sequence;

      // Class sets these public members
      unsigned int        LoopCount;
      unsigned int        ThrowAwayCount;

      //----------------------------------------------------------------------
      // The following are called by TEST(TestName)
      //----------------------------------------------------------------------

      // Constructor
      VI_OPT(std::string testName, PinML pins, 
             VI_FORCE_TYPE forceType, double forceValue, double forceRange, double clampMaxValue, double clampMinValue, 
             VI_MEASURE_TYPE measureType,double measureRange, unsigned samples, double settlingDelay, 
             double expectedValue, double tolerance, VI_CONNECT_SEQUENCE sequence) 
          :
          TestName(testName), Pins(pins), TestType(VI_OPT_TEST_NONE),
          ForceType(forceType), ForceValue(forceValue), ForceRange(forceRange),
          ClampMaxValue(clampMaxValue), ClampMinValue(clampMinValue), MeasureType(measureType),
          MeasureRange(measureRange), Samples(samples), SettlingDelay(settlingDelay), 
          ExpectedValue(expectedValue), Tolerance(tolerance), Sequence(sequence),
          Count(0), LoopCount(9), ThrowAwayCount(2)
      {
          isDebug = !!::getenv("VI_OPT_DEBUG");
          M1DResults.resize(LoopCount);
          ElapsedTimes.resize(LoopCount);
      }

      // Destructor
      ~VI_OPT() {}

      // Get a reference to test result container
      FloatM1D &GetResultsContainer(unsigned int count)
      {
          assert(count < LoopCount);
          return M1DResults[count];
      }

      // Start timer after untimed test initialization
      void StartTimer()
      {
          LTXC::Cosmos::CpuTickTime startTime;
          StartTime = startTime;
      }

      // Stop timer after timed test execution
      void StopTimer()
      {
          assert(Count < LoopCount);
          ElapsedTimes[Count] = LTXC::Cosmos::CpuTickTime().time(StartTime);
          ++Count;
      }

      //----------------------------------------------------------------------
      // The following are called by VI_OPT_Checker
      //----------------------------------------------------------------------

      // Clear results between VI_OPT_TEST calls
      void Clear()
      {
          M1DResults.clear();
          M1DResults.resize(LoopCount);
          ElapsedTimes.clear();
          ElapsedTimes.resize(LoopCount);
          Count = 0;
      }

      // 1. Compute adjusted elapsed times after throwing away ThrowAwayCount measurements
      // 2. Compute average and standard deviation of the non-thrown-away adjusted elapsed times (for debug only)
      // 3. Compute median of the non-thrown-away adjusted elapsed times as testTime return value
      void Check(TestTime &testTime )
      {
          assert(TestType != VI_OPT_TEST_NONE);

          if(isDebug) std::cout << "  VI_OPT::Check() TestName \"" << TestName << "\" TestType " << VI_OPT_TEST_NAMES[TestType] << std::endl;

          double AdjustedElapsedTimesAverage, AdjustedElapsedTimesMedian, AdjustedElapsedTimesStDev;
          std::vector<double> AdjustedElapsedTimes;

          CoutPrecision sp(3);
          for(int i(0); i < Count; ++i) {
              bool throwAway(i < ThrowAwayCount);
              double AdjustedElapsedTime = ElapsedTimes[i] - SettlingDelay;
              if(isDebug) {
                  std::cout << "    Loop " << i
                            << std::scientific
                            << " ElapsedTime = " << ElapsedTimes[i]
                            << " AdjustedElapsedTime = " << AdjustedElapsedTime
                            << (throwAway ? " Throwing away results" : " Using results        ")
                            << " M1DResults = " << M1DResults[i]
                            << std::fixed
                            << std::endl;
              }

              if(throwAway)
                  continue;

              AdjustedElapsedTimes.push_back(AdjustedElapsedTime);
          }
          assert(AdjustedElapsedTimes.size() > 1);

          double sum = std::accumulate(AdjustedElapsedTimes.begin(), AdjustedElapsedTimes.end(), 0.0);
          AdjustedElapsedTimesAverage = sum / AdjustedElapsedTimes.size();
          std::vector<double> diff(AdjustedElapsedTimes.size());
          std::transform(AdjustedElapsedTimes.begin(), AdjustedElapsedTimes.end(), diff.begin(), std::bind2nd(std::minus<double>(), AdjustedElapsedTimesAverage));
          double sq_sum = std::inner_product(diff.begin(), diff.end(), diff.begin(), 0.0);
          AdjustedElapsedTimesStDev = std::sqrt(sq_sum / (AdjustedElapsedTimes.size()-1)); // Uses Bessel's correction (denominator = (n-1) instead of n) to match Excel StDev
          AdjustedElapsedTimesMedian = FindMedian(AdjustedElapsedTimes);

          if(isDebug) {
              std::cout << std::scientific 
                        << "    " << TestName << " AdjustedElapsedTimesAverage = " << AdjustedElapsedTimesAverage << std::endl
                        << "    " << TestName << " AdjustedElapsedTimesMedian  = " << AdjustedElapsedTimesMedian << std::endl
                        << "    " << TestName << " AdjustedElapsedTimesStDev   = " << AdjustedElapsedTimesStDev << std::endl
                        << std::fixed 
                        << std::endl;
          }

          testTime.first  = TestType;
          testTime.second = AdjustedElapsedTimesMedian;
      }

  private:

      double FindMedian(std::vector<double> v) // pass by value to leave original vector unmodified
      {
          const auto b = v.begin();
          const auto e = v.end();

          // Find the two middle positions (they will be the same if size is odd)
          const auto i1 = b + (v.size()-1) / 2;
          const auto i2 = b +  v.size()    / 2;

          // Partial sort to place the correct elements at those indexes (it's okay to modify the vector,
          // as we've been given a copy; otherwise, we could use std::partial_sort_copy to populate a
          // temporary vector).
          std::nth_element(b, i1, e);
          std::nth_element(i1, i2, e);
          
          return 0.5 * (*i1 + *i2);
      }
  };

  //--------------------------------------------------------------------------
  class VI_OPT_Checker
  {
  private:
      std::vector<VI_OPT> VI_OPTs;

      struct NamedTestResult
      {
          std::string TestName;
          double PerCentImprovement;

          NamedTestResult(std::string testName, double perCentImprovement)
              : TestName(testName), PerCentImprovement(perCentImprovement)
          {}
      };
      std::vector<NamedTestResult> NamedTestResults;

  public:
      VI_OPT_Checker() {}

      void AddAndClear(VI_OPT &vo)
      {
          VI_OPTs.push_back(vo); // Save copy
          vo.Clear();
      }
      
      void CheckAndClear()
      {
          // Check
          assert(VI_OPTs.size() == 4);

          std::string testName(VI_OPTs.begin()->TestName);
          double AtomicElapsedTime(-1.0), DCTestElapsedTime(-1.0)/*, DCTestNonScalarWithSetupElapsedTime(-1), DCTestNonScalarWithoutSetupElapsedTime(-1)*/;

          for(auto itr(VI_OPTs.begin()), etr(VI_OPTs.end()); itr != etr; ++itr) {
              VI_OPT::TestTime testTime;
              itr->Check(testTime);
              switch(testTime.first) {
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC :
                  AtomicElapsedTime = testTime.second;
                  break;
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR :
                  DCTestElapsedTime = testTime.second;
                  break;
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP :
                  //DCTestNonScalarWithSetupElapsedTime = testTime.second;
                  break;
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP :
                  //DCTestNonScalarWithoutSetupElapsedTime = testTime.second;
                  break;
              default :
                  assert(false);
              }
          }
          assert(AtomicElapsedTime > 0.0);
          assert(DCTestElapsedTime > 0.0);
          //assert(DCTestNonScalarWithSetupElapsedTime > 0.0);
          //assert(DCTestNonScalarWithoutSetupElapsedTime > 0.0);

          double perCentImprovement = 100.0*(AtomicElapsedTime-DCTestElapsedTime)/AtomicElapsedTime;
          std::cout << "Elapsed time improvement = " << perCentImprovement << "%" << std::endl;

          NamedTestResults.push_back(NamedTestResult(testName, perCentImprovement)); 

          // Clear
          VI_OPTs.clear();
      }

      void CheckAverage()
      {
          IMPORT_UT_CONTEXT();
          assert(NamedTestResults.size() > 0);

          int numTests(NamedTestResults.size());

          std::stringstream tests;
          double perCentImprovementAverage(0.0);
          for(auto itr(NamedTestResults.begin()), etr(NamedTestResults.end()); itr != etr; ++itr) {
              tests  << "  " << itr->TestName << " (" << itr->PerCentImprovement << "%)" << std::endl;
              perCentImprovementAverage += itr->PerCentImprovement;
          }
          perCentImprovementAverage /= numTests;

          std::stringstream ss;
          std::cout << "Average test time improvement of the following " << numTests << " tests is " << perCentImprovementAverage << "%" << std::endl
                    << tests.str()
                    << std::endl;
          
          if(!isSim())
              CHECK(perCentImprovementAverage >= 25.0);

          NamedTestResults.clear();
          VI_OPTs.clear();
      }
  };

  VI_OPT_Checker g_vo_checker;

}; // namespace

//----------------------------------------------------------------------------
// This must be the first test
#if Test_LoadBoardCheck
TEST(LoadBoardCheck)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey    
    const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
    int numImas(SYS.GetNumberOfIMAModules());
    std::string adapterName((numImas > 1) ? (isVtap ? "my_lb_Mima_DxV" : "my_lb_Mima") : "my_lb");
    BaseSymbol *lbrdSym(TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD));
  
    if (lbrdSym) {
        std::cout << "Selecting Loadboard: "<< adapterName << std::endl;
        EV_CURTP->SetActiveLoadboard(lbrdSym);
    }        
}
#endif

// Enable extended validation for a pin/pingroup
#if Test_ExtendedValidation
TEST(ExtendedValidation)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  char const IUname[] = "hdvi";
  char const driverName[] = "hdvi";

  enum {gangSize = 4};
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};

  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
   std::string const pinName(pinGroups[gangIdx]);

    PinML pins(pinName.c_str());
    int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
    UTL_AddValidationTypes(pinName.c_str(), &hwType, 1);  
    dvrMgr->GetDriver(driverName)->GetPropertyManager()->SetExtendedValidation(true);
  }

  // N.B. As the adapter board set of defined pins changes, this list needs to be kept in sync
  allMappedHdviPins = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+pin13+pin14";
}
#endif

// Test the default status values
// Defaults are tested after test program load and again after start-of-test
#if Test_Defaults
TEST(Defaults)
{
  // run on simulator only
  if (!isSim())
    return;

  TestMsg tm(__PRETTY_FUNCTION__);

  enum {gangSize = 4};
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

    CHECK(pins.Valid());

    // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
    for (int cnt = 0; cnt < 2; ++cnt) {
      // Config
      CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
      CHECK_CLOSE(MAX_CURRENT * gangMultiplier, VI.GetConfigI(pins), 1e-10);
      CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

      // Connect
      CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
      CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
      CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
      CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
      CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
      CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
      CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
      CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START));
      CHECK_EQUAL(CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP));
      CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START));
      CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_STEP));

      // Clamp/Force
      CHECK_CLOSE(DEFAULT_ICLAMP * gangMultiplier, VI.GetClampImax(pins), 1e-10);
      CHECK_CLOSE(-DEFAULT_ICLAMP * gangMultiplier, VI.GetClampImin(pins), 1e-10);
      CHECK_EQUAL(DEFAULT_VCLAMP, VI.GetClampVmax(pins));
      CHECK_EQUAL(-DEFAULT_VCLAMP, VI.GetClampVmin(pins));
      CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
      CHECK_EQUAL(DEFAULT_VOLTAGE, VI.GetForceV(pins));
      CHECK_EQUAL(DEFAULT_CURRENT, VI.GetForceI(pins));
      CHECK_EQUAL(DEFAULT_VRANGE, VI.GetForceVRange(pins));
      CHECK_CLOSE(DEFAULT_IRANGE * gangMultiplier, VI.GetForceIRange(pins), 1e-10);
 
      // Measure
      CHECK_CLOSE(DEFAULT_INVALID_MEASURE_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);
      CHECK_EQUAL(DEFAULT_VRANGE, VI.GetMeasureVRange(pins));
      CHECK_CLOSE(DEFAULT_IRANGE * gangMultiplier, VI.GetMeasureIRange(pins), 1e-10);
      CHECK_EQUAL(DEFAULT_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
      CHECK_CLOSE(MEASURE_DELAY, VI.GetMeasureDelay(pins), 1e-10);
      CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
      CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
      CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    
      CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
      CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

      // Misc
      CHECK_EQUAL(DEFAULT_TIMEOUT, VI.GetTimeout());
      CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
      CHECK_EQUAL(DEFAULT_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));
      CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
      CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
      CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));
      CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));

      // test again after sot
      dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    }

    // no need to test using single pin to test get default values
    // test using single pin performed when testing get API's
  }
}
#endif

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
#if Test_NoOp
TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

  TestMsg tm(__PRETTY_FUNCTION__);

  PinML const odd1Pins("pinGroupOdd1");
  PinML const even1Pins("pinGroupEven1");
  enum {gangSize = 4};
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

    // Config

    VI.SetConfig(pins, 0.0, 0.0);
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
    CHECK_EQUAL(MAX_CURRENT * gangMultiplier, VI.GetConfigI(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    VI.SetConfig (pins, 3.0, 0.01, VI_CONFIG_PULSED);
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
    CHECK_EQUAL(MAX_CURRENT * gangMultiplier, VI.GetConfigI(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    VI.SetConfigIndependent(pins);
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
    CHECK_EQUAL(MAX_CURRENT * gangMultiplier, VI.GetConfigI(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    // Connect
    // test VI_MODE_LOCAL for LSMode
    VI.ConnectDZ(pins, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
    // test VI_MODE_REMOTE for LSMode
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
    VI.Disconnect(pins);

    VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));

    // Measure
    VI.SetMeasureDelay(pins, 1.0);
    VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, 1.0);
    VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 1.0);
    VI.ClearMeasurements(pins);
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7.0, 4, 1.0);
    if (gangIdx == 0)
      VI.StartMeasureDiff(odd1Pins, even1Pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7.0, 4, 1.0);

    // Ripple
  
    VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);
    VI.DisconnectRipple(pins);

    // Miscellaneous

    VI.WaitForCharge(pins);
    VI.SetRailsV(pins, MAX_VOLTAGE, MIN_VOLTAGE);
    VI.SetRailsV(pins, MAX_VOLTAGE, MIN_VOLTAGE, VI_RAILS_POSITIVE);
    VI.SetRailsV(pins, MAX_VOLTAGE, MIN_VOLTAGE, VI_RAILS_NEGATIVE);
    VI.SetRailsV(pins, MAX_VOLTAGE, MIN_VOLTAGE, VI_RAILS_BALANCED);
  }
}
#endif

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
#if Test_Constraints
TEST(Constraints)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  enum {gangSize = 4};
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

    FloatS1D fmin, fmax;
    UnsignedS1D umin, umax;

    // TODO no constraints test for enums?

    // Config/Connect

    VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
    CHECK_EQUAL(MAX_VOLTAGE, fmax);
    CHECK_EQUAL(MIN_VOLTAGE, fmin);

    VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
    CHECK_EQUAL(MAX_CURRENT * gangMultiplier, fmax);
    CHECK_EQUAL(MIN_CURRENT * gangMultiplier, fmin);

    // Clamp/Force

    VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
    CHECK_EQUAL(MAX_VRANGE, fmax);
    CHECK_EQUAL(MIN_VRANGE, fmin);

    VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
    CHECK_EQUAL(MAX_IRANGE * gangMultiplier, fmax);
    CHECK_EQUAL(MIN_IRANGE * gangMultiplier, fmin);

    VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
    CHECK_EQUAL(MAX_ICLAMP * gangMultiplier, fmax);
    CHECK_EQUAL(DEFAULT_CURRENT, fmin);

    VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(-DEFAULT_CURRENT, fmax);
    CHECK_EQUAL(MIN_ICLAMP * gangMultiplier, fmin);

    VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
    CHECK_EQUAL(MAX_VCLAMP, fmax);
    CHECK_EQUAL(MIN_VCLAMP, fmin);

    VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(MAX_VCLAMP, fmax);
    CHECK_EQUAL(MIN_VCLAMP, fmin);

    // Measure

    VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
    CHECK_EQUAL(MAX_VRANGE, fmax);
    CHECK_EQUAL(MIN_VRANGE, fmin);

    VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
    CHECK_EQUAL(MAX_IRANGE * gangMultiplier, fmax);
    CHECK_EQUAL(MIN_IRANGE * gangMultiplier, fmin);

    VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
    CHECK_EQUAL(MAX_MEASURE_SAMPLES, umax);
    CHECK_EQUAL(MIN_MEASURE_SAMPLES, umin);

    VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
    CHECK_EQUAL(MEASURE_DELAY, fmax);
    CHECK_EQUAL(MEASURE_DELAY, fmin);

    // Waveform

    VI.SetSource(pins, VI_SOURCE_PAS);
    CHECK_EQUAL(VI_SOURCE_PAS, VI.GetSource(pins));
    VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLES, umax, umin);
    CHECK_EQUAL(MAX_WAVEFORM_SIZE_PAS, umax);
    CHECK_EQUAL(MIN_WAVEFORM_SIZE_PAS, umin);
    VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLE_RATE, fmax, fmin);
    CHECK_EQUAL(MAX_SAMPLE_RATE_PAS, fmax);
    CHECK_EQUAL(MIN_SAMPLE_RATE_PAS, fmin);

    VI.SetSource(pins, VI_SOURCE_VIS);
    VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLES, umax, umin);
    CHECK_EQUAL(MAX_WAVEFORM_SIZE_VIS, umax);
    CHECK_EQUAL(MIN_WAVEFORM_SIZE_VIS, umin);
    VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_LOOP_COUNT, umax, umin);
    CHECK_EQUAL(MAX_WAVEFORM_LOOP_COUNT, umax);
    CHECK_EQUAL(MIN_WAVEFORM_LOOP_COUNT, umin);
  }
}
#endif

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate viHdviEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viHdviEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
#if Test_NegativeTests
TEST(NegativeTests)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  TestMsg tm(__PRETTY_FUNCTION__);

  enum { gangSize = 4, VIConnectModeSize = 1, VIGateModeSize = 3 };
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_REMOTE_HIZ };

  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
  SiteIter siteItr = ActiveSites.Begin();
  int startSite(*siteItr);   
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

    // Config - none

    // Connect

    VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL); 
    for (int mdx = 0; mdx < VIConnectModeSize; ++mdx)
      VI.Connect(pins, VI_TO_DUT, modes[mdx]);

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.ConnectMS(pins);
    ConnectStateM1D csv = VI.GetMSState(pins);
    CHECK(csv == (int)UTL_VOID_VALUE);
    VI.DisconnectMS(pins);
    VI_GATE_MODE gateModes[VIGateModeSize] = {VI_GATE_NO_AUTO_OFF, VI_GATE_AUTO_OFF, VI_GATE_TRIGGERED};
    for (int gdx = 0; gdx < VIGateModeSize; ++gdx)
      VI.SetGateMode(pins, gateModes[gdx]);
    VIGateModeM1D gmv = VI.GetGateMode(pins);
    CHECK(gmv == (int)UTL_VOID_VALUE);
    VI.SetGateTime(pins, 1.0);
    FloatM1D fv = VI.GetGateTime(pins);
    CHECK(fv == UTL_VOID_VALUE);

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    DIGITAL.ConnectSyncRefTrigger(
      "Sync1",
      "P30",
      DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/,
      DIGITAL_TRIGGER_PULSE);

    VI.ConnectSourceTrigger(pins, VI_TRIGGER_GATE, "Sync1");
    VI.DisconnectSourceTrigger(pins, VI_TRIGGER_GATE);
    csv = VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_GATE);
    CHECK(csv == (int)UTL_VOID_VALUE);

    DIGITAL.DisconnectSyncRef("Sync1");

    // Clamp - none

    // Force
#if 0  // Enable this test and update .err files once fetching of pin type constraints works correctly for EUT's
    if ( 0 == gangIdx ) {
        PinM pin("pinConstrained");
        VI.ForceV(pin, 1.6);
        VI.ForceI(pin, 0.2);
    }
#endif
    VI.ForceV(pins, 2.0, -1.9); // must comply with force <= range, imitate user constraints test
    {
      FloatM1D value(pins.GetNumPins(), 1.0);
      value[(SITE)(startSite)][0] = 2.0;
      VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), -1.9)); // must comply with force <= range, imitate user constraints test
      CHECK_EQUAL(0.0, VI.GetForceV(pins));
    }
 
    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);  // setup precondition for next 2 error checks (can't force in VM mode)
    VI.ForceV(pins, 0.1);
    VI.ForceI(pins, 0.01);
    VI.Disconnect(pins);  // cleanup from VM mode error checks

    // Measure
    
    // non-sync negative test
    enum { modeSize = 2 };
    VI_MEASURE_MODE measModes[modeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    for (int modeIdx = 0; modeIdx < modeSize; ++modeIdx) {
      VI_MEASURE_MODE const measMode(measModes[modeIdx]);
      VI.StartMeasure(
        pins,
        VI_MEASURE_V,
        measMode,
        7.0,
        1,
        10e-6,
        4);

      VI.SetSamplesAverageCount(pins, 4);
      if (measMode == VI_MEASURE_AVERAGE) {
        FloatM2D M2DResults;
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID;
        VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
      } else {
        FloatM1D Results;
        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID; 
        VI.MeasureVAverage(pins, Results, utlVoidM1D);
      }
    }
    VI.SetSamplesAverageCount(pins, 1);

    // rail and other negative test
    enum { VIMeasTypeSize = 5 };
    VI_MEASURE_TYPE measTypes[VIMeasTypeSize] = {
      VI_MEASURE_RAIL_MAX,
      VI_MEASURE_RAIL_MIN,
      VI_MEASURE_MS_HS,
      VI_MEASURE_MS_LS,
      VI_MEASURE_VCHARGE };
    for (int tdx = 0; tdx < VIMeasTypeSize; ++tdx) {
      VI.StartMeasure(pins, measTypes[tdx], VI_MEASURE_AVERAGE, 7.0, 1, 1.0);
    }

    // Ripple

    enum { VIRippleConnectPathSize = 4 };
    VI_RIPPLE_CONNECT_PATH  rippleConnPaths[VIRippleConnectPathSize] = {
      VI_RIPPLE_TO_DUT,
      VI_RIPPLE_TO_DUT_DIFF,
      VI_RIPPLE_TO_ABUS,
      VI_RIPPLE_TO_ABUS_DIFF };
    for (int rdx = 0; rdx < VIRippleConnectPathSize; ++rdx) {
      VI.ConnectRipple(pins, rippleConnPaths[rdx], VI_RIPPLE_NONINVERTED);
    }
    VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_INVERTED);
    VI.SetRippleGain(pins, 1.0);
    fv = VI.GetRippleGain(pins);
    CHECK(fv == UTL_VOID_VALUE);

    // Compensation

    VI.SetBandwidth(pins, 1.0);
    VI.SetAmmeterCompensation(pins, true);
    VI.SetBandwidthFactors(pins, 1.0, 1.0, 1.0);
    fv = VI.GetBandwidth(pins);
    CHECK(fv == UTL_VOID_VALUE);
    BoolM1D bv = VI.GetAmmeterCompensationState(pins);
    CHECK(bv == (int)UTL_VOID_VALUE);
    int numPins(pins.GetNumPins());
    FloatM1D time1(numPins);
    FloatM1D time2(numPins);
    FloatM1D gain(numPins);
    VI.GetBandwidthFactors(pins, time1, time2, gain);
    CHECK(time1 == UTL_VOID_VALUE);
    CHECK(time2 == UTL_VOID_VALUE);
    CHECK(gain == UTL_VOID_VALUE);

    // Miscellaneous

    VI.EnableAutomaticRails(pins);

    // Waveform

    //-------------------------------------------
    // Test waveform errors for the scalar values
    //-------------------------------------------
    {
      // Test errors:
      // - "Waveform data is out of the user provided range (HDVI/WAVEFORM_LOAD)."
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      double const startLevel(0.0);
      double const stopLevel(125e-3 * gangMultiplier);
      unsigned int const samples(100);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      // waveform range is less than the waveform data
      VI.SetWaveformRange("RampWaveform", 8e-3 * gangMultiplier);
      VI.LoadWaveform("RampWaveform");
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Waveform force type is different from the pin force type (HDVI/WAVEFORM_LOAD)."
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      double const startLevel(0.0);
      double const stopLevel(125e-3); // set stop level to 125mA to get waveform force range to 128mA
      unsigned int const samples(100);
      VI.ForceV(pins, 0.0, 7.0); // set the hardware force type to voltage
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      VI.LoadWaveform("RampWaveform");
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Waveform force range is larger than the pin force range (HDVI/WAVEFORM_LOAD)."
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      double const startLevel(0.0);
      double const stopLevel(250e-3 * gangMultiplier); // set stop level to 250mA to get waveform force range to 256mA
      unsigned int const samples(100);
      VI.ForceI(pins, 0.0, 128e-3 * gangMultiplier); // set the hardware vforce range to 128mA
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      // if the waveform force range is not set, the peak of the waveform data is used for waveform force range (256mA)
      // error since the pin force range (128mA) is less than the waveform force range (256mA)
      VI.LoadWaveform("RampWaveform");
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Waveform prepare is not supported if connect mode is in Voltmeter mode (HDVI/WAVEFORM_PREPARE)."
      // - "To start a waveform, it must be prepared first"
      VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
      VI.ForceV(pins, 0.0, 3.6);
      double const startLevel(0.0);
      double const stopLevel(3.4);
      unsigned int const samples(100);
      VI.DefineRampWaveform("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_V);
      VI.SetWaveformRange("RampWaveform", 3.6);
      VI.LoadWaveform("RampWaveform");
      VI.SelectWaveform("RampWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Loaded waveform force type is different from the pin force type (HDVI/WAVEFORM_PREPARE)."
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      double const startLevel(0.0);
      double const stopLevel(125e-3);
      unsigned int const samples(100);
      VI.ForceI(pins, 0.0, 128e-3);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      VI.LoadWaveform("RampWaveform");
      VI.SelectWaveform("RampWaveform", pins);
      VI.ForceV(pins, 0.0, 7.0); // set the hardware force type to voltage
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Loaded waveform force range is different from the pin force range (HDVI/WAVEFORM_PREPARE)."
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      double const startLevel(0.0);
      double const stopLevel(125e-3 * gangMultiplier); // set stop level to 125mA to get waveform force range to 128mA
      unsigned int const samples(100);
      VI.ForceI(pins, 0.0, 256e-3 * gangMultiplier);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      VI.SetWaveformRange("RampWaveform", 256e-3 * gangMultiplier);
      VI.LoadWaveform("RampWaveform");
      VI.SelectWaveform("RampWaveform", pins);
      VI.ForceI(pins, 0.0, 128e-3 * gangMultiplier); // set the hardware force range less than waveform range
      // error since the pin force range (128mA) is not equal to the waveform force range (256mA)
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Waveform sample rate is out range for the PAS mode (HDVI/WAVEFORM_PREPARE)."
      VI.SetSource(pins, VI_SOURCE_PAS);
      double const startLevel(0.0);
      double const stopLevel(3.4);
      unsigned int const samples(100);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
      VI.SetWaveformSampleRate("RampWaveform", 101e3); // max limit is 100 KHz
      VI.LoadWaveform("RampWaveform");
      VI.SelectWaveform("RampWaveform", pins);
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform");
      VI.SetSource(pins, VI_SOURCE_VIS);
    }
    {
      // Test errors:
      // - "CSCERROR: There is no space left in the waveform memory to put the waveform RampWaveform2. Unload a waveform to create space"
      // Note: two VIS waveforms loaded to memory and total memory size is larger than 4K (4096)
      // - "To prepare a waveform, it must be loaded first."
      double const startLevel(0.100 * gangMultiplier);
      double const stopLevel(0.125 * gangMultiplier);
      unsigned int const sample1(4096);
      unsigned int const sample2(128);
      VI.ForceI(pins, 0.0, 0.125 * gangMultiplier);
      VI.DefineRampWaveform("RampWaveform1", pins, startLevel, stopLevel, sample1, VI_FORCE_I);
      VI.DefineRampWaveform("RampWaveform2", pins, startLevel, stopLevel, sample2, VI_FORCE_I);
      VI.LoadWaveform("RampWaveform1");
      VI.LoadWaveform("RampWaveform2");
      VI.SelectWaveform("RampWaveform1", pins);
      VI.SelectWaveform("RampWaveform2", pins);
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform1");
      VI.DeleteWaveform("RampWaveform2");
    }
    {
      // Test errors:
      // - "Value out of range"
      // Note: size of VIS waveform is larger than 4k (4096)
      // - "To prepare a waveform, it must be loaded first."
      double const startLevel(0.100 * gangMultiplier);
      double const stopLevel(0.125 * gangMultiplier);
      unsigned int const samples(4098);
      VI.DefineRampWaveform("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      VI.LoadWaveform("RampWaveform");
      VI.ForceI(pins, 0.0, 0.125 * gangMultiplier);
      VI.SelectWaveform("RampWaveform", pins);
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform");
    }
    //--------------------------------------------
    // Test waveform errors for the per pin values
    //--------------------------------------------
    SiteIter siteItr = ActiveSites.Begin();
    int startSite(*siteItr);       
    {
      // Test errors:
      // - "Waveform data is out of the user provided range (HDVI/WAVEFORM_LOAD)."
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      double const startLevel(0.0);
      double const stopLevel(125e-3 * gangMultiplier);
      unsigned int const samples(100);
      FloatM waveformRangeM(128e-3 * gangMultiplier);
      waveformRangeM[(SITE)(startSite)] = 8e-3 * gangMultiplier;
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      // waveform range is less than the waveform data
      VI.SetWaveformRange("RampWaveform", waveformRangeM);
      VI.LoadWaveform("RampWaveform");
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Waveform force type is different from the pin force type (HDVI/WAVEFORM_LOAD)."
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      PinML const pin0(pins[0]);
      double const startLevel(0.0);
      double const stopLevel(125e-3); // set stop level to 125mA to get waveform force range to 128mA
      unsigned int const samples(100);
      VI.ForceV(pins, 0.0, 7.0); // set the hardware force type to voltage
      VI.ForceI(pin0, 0.0, 128e-3); 
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      VI.LoadWaveform("RampWaveform");
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Waveform force range is larger than the pin force range (HDVI/WAVEFORM_LOAD)."     
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      double const startLevel(0.0);
      FloatM stopLevelM(125e-3 * gangMultiplier);
      stopLevelM[(SITE)(startSite+1)] = 250e-3 * gangMultiplier; // set stop level to 250mA to get waveform force range to 256mA
      unsigned int const samples(100);

      VI.ForceI(pins, 0.0, 128e-3 * gangMultiplier); // set the hardware vforce range to 128mA
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevelM, samples, VI_FORCE_I);
      // if the waveform force range is not set, the peak of the waveform data is used for waveform force range (256mA)
      // error since the pin force range (128mA) is less than the waveform force range (256mA)
      VI.LoadWaveform("RampWaveform");
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Waveform prepare is not supported if connect mode is in Voltmeter mode (HDVI/WAVEFORM_PREPARE)."
      PinML const pin0(pins[0]);
      VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
      VI.Connect(pin0, VI_TO_DUT, VI_MODE_LOCAL);
      VI.ForceV(pins, 0.0, 3.6);
      double const startLevel(0.0);
      double const stopLevel(3.4);
      unsigned int const samples(100);
      VI.DefineRampWaveform("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_V);
      VI.SetWaveformRange("RampWaveform", 3.6);
      VI.LoadWaveform("RampWaveform");
      VI.SelectWaveform("RampWaveform", pins);
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Loaded waveform force type is different from the pin force type (HDVI/WAVEFORM_PREPARE)."
      PinML const pin0(pins[0]);
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      double const startLevel(0.0);
      double const stopLevel(125e-3);
      unsigned int const samples(100);
      VI.ForceI(pins, 0.0, 128e-3);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      VI.LoadWaveform("RampWaveform");
      VI.SelectWaveform("RampWaveform", pins);
      VI.ForceV(pins, 0.0, 7.0); // set the hardware force type to voltage
      VI.ForceI(pin0, 0.0, 128e-3);
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Loaded waveform force range is different from the pin force range (HDVI/WAVEFORM_PREPARE)."
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      double const startLevel(0.0);
      double const stopLevel(125e-3 * gangMultiplier); // set stop level to 125mA to get waveform force range to 128mA
      unsigned int const samples(100);
      VI.ForceI(pins, 0.0, 256e-3 * gangMultiplier);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      VI.SetWaveformRange("RampWaveform", 256e-3 * gangMultiplier);
      VI.LoadWaveform("RampWaveform");
      VI.SelectWaveform("RampWaveform", pins);
      FloatM forceRangeM(256e-3);
      forceRangeM[(SITE)(startSite+1)] = 128e-3;
      VI.ForceI(pins, 0.0, forceRangeM * gangMultiplier); // set the hardware force range less than waveform range
      // error since the site 2 pin force range 128mA) is not equal to the waveform force range (256mA)
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform");
      VI.Disconnect(pins);
    }
    {
      // Test errors:
      // - "Waveform sample rate is out range for the PAS mode (HDVI/WAVEFORM_PREPARE)."
      PinML const pin0(pins[0]);
      VI.SetSource(pin0, VI_SOURCE_PAS);
      double const startLevel(0.0);
      double const stopLevel(3.4);
      unsigned int const samples(100);
      VI.DefineRampWaveform ("RampWaveform", pin0, startLevel, stopLevel, samples);
      FloatM sampleRateM(100e-3);
      sampleRateM[(SITE)(startSite)] = 101e3;
      VI.SetWaveformSampleRate("RampWaveform", sampleRateM); // max limit is 100 KHz
      VI.LoadWaveform("RampWaveform");
      VI.SelectWaveform("RampWaveform", pin0);
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform");
      VI.SetSource(pin0, VI_SOURCE_VIS);
    }
    {
      // Test errors:
      // - "CSCERROR: There is no space left in the waveform memory to put the waveform RampWaveform2. Unload a waveform to create space"
      // Note: two VIS waveforms loaded to memory and total memory size is larger than 4K (4096)
      // - "To prepare a waveform, it must be loaded first."
      double const startLevel(0.100 * gangMultiplier);
      FloatM stopLevelM(0.125 * gangMultiplier);
      stopLevelM[(SITE)(startSite)] = 0.126 * gangMultiplier;
      unsigned int const sample1(4090);
      unsigned int const sample2(128);
      VI.ForceI(pins, 0.0, 0.125 * gangMultiplier);
      VI.DefineRampWaveform("RampWaveform1", pins, startLevel, stopLevelM, sample1, VI_FORCE_I);
      VI.DefineRampWaveform("RampWaveform2", pins, startLevel, stopLevelM, sample2, VI_FORCE_I);
      VI.LoadWaveform("RampWaveform1");
      VI.LoadWaveform("RampWaveform2");
      VI.SelectWaveform("RampWaveform1", pins);
      VI.SelectWaveform("RampWaveform2", pins);
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform1");
      VI.DeleteWaveform("RampWaveform2");
    }
    {
      // Test errors:
      // - "Value out of range"
      // Note: size of VIS waveform is larger than 4k (4096)
      // - "To prepare a waveform, it must be loaded first."
      double const startLevel(0.100 * gangMultiplier);
      FloatM stopLevelM(0.125 * gangMultiplier);
      stopLevelM[(SITE)(startSite)] = 0.126 * gangMultiplier;
      IntM samplesM(4098);
      samplesM[(SITE)(startSite)] = 4098;
      VI.DefineRampWaveform("RampWaveform", pins, startLevel, stopLevelM, samplesM, VI_FORCE_I);
      VI.LoadWaveform("RampWaveform");
      VI.ForceI(pins, 0.0, 0.125 * gangMultiplier);
      VI.SelectWaveform("RampWaveform", pins);
      VI.PrepareWaveform();
      VI.DeleteWaveform("RampWaveform");
    }
  }

  PinML const pinConstrained("pinConstrained");
  PinML const pin9("pin9");

#if 0  // Enable this test and update .err files once fetching of pin type constraints works correctly for EUT's SPR163549  
  VI.ForceV(pinConstrained, 1.51);
#endif
  
  // HDVI_PR_FORCEV_SETUP::validateVForce
  VI.SetSource(pinConstrained, VI_SOURCE_PAS);
  VI.ForceV(pinConstrained, 6.1);
  VI.ForceV(pinConstrained, -6.1);
  
  VI.SetSource(pinConstrained, VI_SOURCE_VIS);
  VI.ForceV(pinConstrained, 7.1);
  VI.ForceV(pinConstrained, -7.1);
  
  // HDVI_PR_FORCEV_SETUP::validateVForceVRange
  VI.SetSource(pinConstrained, VI_SOURCE_PAS); // PAS Limit 6V
  VI.ForceV(pinConstrained, 6.1, -1.9); // wrong vForce right vRange, Validate() uses VIS limit (7V) for all VI_SOURCE_TYPEs, this is why this can get to validateVForceVRange
  VI.ForceV(pinConstrained, -6.1, -1.9); // wrong vForce right vRange, Validate() uses VIS limit (7V) for all VI_SOURCE_TYPEs, this is why this can get to validateVForceVRange
  VI.ForceV(pinConstrained, 2.0, 6.1); // right vForce wrong vRange, Validate() uses VIS limit (7V) for all VI_SOURCE_TYPEs, this is why this can get to validateVForceVRange
  VI.ForceV(pinConstrained, 2.0, -6.1); // right vForce wrong vRange, Validate() uses VIS limit (7V) for all VI_SOURCE_TYPEs, this is why this can get to validateVForceVRange
  VI.ForceV(pinConstrained, 4.0, -1.9); // "Force voltage value out of range"
  
  VI.ForceV(pinConstrained, 7.1, -1.9); // Error reported by HDVI_PR_FORCEV_SETUP::Validate(), will never reach to validateVForceVRange()
  VI.ForceV(pinConstrained, 2.0, -7.1); // Error reported by HDVI_PR_FORCEV_SETUP::Validate(), will never reach to validateVForceVRange()

  VI.SetSource(pinConstrained, VI_SOURCE_VIS); // VIS Limit 7V
  VI.ForceV(pinConstrained, 7.1, -1.9); // Error reported by HDVI_PR_FORCEV_SETUP::Validate(), will never reach to validateVForceVRange()
  VI.ForceV(pinConstrained, -7.1, -1.9); // Error reported by HDVI_PR_FORCEV_SETUP::Validate(), will never reach to validateVForceVRange()
  VI.ForceV(pinConstrained, 2.0, 7.1);   // Error reported by HDVI_PR_FORCEV_SETUP::Validate(), will never reach to validateVForceVRange()
  VI.ForceV(pinConstrained, 2.0, -7.1); // right vForce wrong vRange, Validate() uses VIS limit (7V) for all VI_SOURCE_TYPEs, this is why this can get to validateVForceVRange  
  VI.ForceV(pinConstrained, 4.0, -1.9); // "Force voltage value out of range"
  
  // HDVI_PR_FORCEV_SETUP::validateVForceVRangeIClamps
  VI.SetSource(pinConstrained, VI_SOURCE_PAS);
  
  VI.Force(pinConstrained, VI_FORCE_V, 6.1, 0.5, 0.01); // invalid vforce
  VI.Force(pinConstrained, VI_FORCE_V, -6.1, 0.5, 0.01); // invalid vforce
  VI.Force(pinConstrained, VI_FORCE_V, 0.0, 6.1, 0.01); // invalid vrange
  VI.Force(pinConstrained, VI_FORCE_V, 0.0, -6.1, 0.01); // invalid vrange
  VI.Force(pinConstrained, VI_FORCE_V, 4.0, -1.9, 0.01); // "Force voltage value out of range"
  VI.Force(pinConstrained, VI_FORCE_V, 1.0, 1.9, 0.01, 0.02); //MaxIClamp < MinIClamp
  
  // HDVI_PR_FORCEI_SETUP::validateIForceIRangeVClamps
  VI.Force(pin9, VI_FORCE_I, 0.5, 0.0, 7.0); // "Force current value out of range"
  VI.Force(pin9, VI_FORCE_I, 0.1, 0.5, 7.1); // Clamp value out of range
  VI.Force(pin9, VI_FORCE_I, 0.1, 0.5, 4.0, 6.0); // MaxVClamp < MinVClamp
  {
    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML pin1_2("pin1+pin2");
    
    VI.SetSource(pin9, VI_SOURCE_VIS);
    //promoteMeasRange()
    //This measure current range is not supported in the HDVI VIS mode
    VI.SetMeasureIRange(pin9, 9.0);
    
    VI.SetSource(pin9, VI_SOURCE_PAS);
    //promoteMeasRange()
    // This measure current range is not supported in the HDVI PAS mode
    VI.SetMeasureIRange(pin9, 9.0);
    
    VI.SetSource(pin9, VI_SOURCE_PAS);
    //promoteForceRange()
    //Setting a force current range is not supported in the HDVI PAS mode
    VI.Force(pin9, VI_FORCE_I, 0.5, 0.0, 7.0);    
    
    VI.SetSource(pin9, VI_SOURCE_VIS);
    VI.Force(pin9, VI_FORCE_I, 0.1, 0.5, 4.0);
    VI.SetSwitchMode(pin9, VI_SWITCH_HOT);
    VI.Gate(pin9, VI_GATE_ON);
    //HDVI_PR_CONNECT_SETUP::Write
    //Connect to a VM mode while gate is on and a force is 0.1A
    VI.Connect(pin9, VI_TO_DUT, VI_MODE_VM);    
    
    //HDVI_PR_TRIGGER_CONNECT::Validate
    //Unsupported Trigger Type (HDVI/TRIGGER_CONNECT)
    VI.ConnectMeasureTrigger(pin9, VI_TRIGGER_GATE, "Sync1");
    //HDVI_PR_TRIGGER_CONNECT::Validate
    //Unsupported Trigger Type (HDVI/TRIGGER_CONNECT)
    VI.DisconnectMeasureTrigger(pin9, VI_TRIGGER_GATE);
    
    //setForceVWithRange
    //Cannot force non-zero voltage if connect mode is in Voltmeter mode (HDVI/FORCEV_SETUP)
    VI.ForceV(pin9, 3, 3);
    VI.Force(pin9, VI_FORCE_V, 3, 3, 0.1);
    VI.Disconnect(pin9);
    
    //validateVForceVRangeIClamps
    //Force voltage value out of constrained range
    VI.Force(pin9, VI_FORCE_V, 2.1, -1.9, 0.1);  
    
    //validateIForceIRange
    //Force current value out of range
    VI.ForceI(pin9, 0.5, -0.1);  
     
    //validateIForceIRange
    //Force current value out of constrained range 
    VI.ForceI(pin9, 0.2, -0.1);
    
    //validateIForceIRangeVClamps
    //Force current value out of constrained range 
    VI.Force(pin9, VI_FORCE_I, 0.2, -0.1, 5);
    
    //HDVI_PR_FORCEI_SETUP::validateVClamps
    //VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.
    VI.SetSource(pin9, VI_SOURCE_VIS);
    VI.SetClampsV(pin9, 3.0, 5.0);
    //VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.
    FloatM1D vMax(2, 5.0);
    vMax.SetValue(1, 4.0);
    FloatM1D vMin(2, 3.0);
    vMin.SetValue(1, 2.0);
    VI.SetClampsV(pin1_2, vMin, vMax);
    
    FloatM1D result(pin9.GetNumPins(), 0.0);
    CHECK_EQUAL(0.0, result);
    FloatM1D utlVoidM1D(pin9.GetNumPins());
    utlVoidM1D = UTL_VOID;
    FloatM2D utlVoidM2D(pin9.GetNumPins());
    utlVoidM2D = UTL_VOID;  
    FloatM2D M2DResults;
    VI.SetSource(pin9, VI_SOURCE_VIS);
    //HDVI_PR_READ_MEASURE_SAMPLES::Read
    //Measure mode must be VI_MEASURE_SAMPLES when calling VI.ReadMeasureSamples
    VI.ClearMeasurements(pin9);
    VI.StartMeasure(pin9, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureAverage(pin9, result, utlVoidM1D);
    
    //HDVI_PR_READ_MEASURE_AVERAGE::Read
    //Measure mode must be VI_MEASURE_AVERAGE when calling VI.ReadMeasureAverage
    VI.ClearMeasurements(pin9);
    VI.StartMeasure(pin9, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureSamples(pin9, M2DResults, utlVoidM2D);
    
    //HDVI_PR_MEASURE_INITIALIZE::Write
    //Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_INITIALIZE)
    VI.ClearMeasurements(pin9);
    VI.Force(pin9, VI_FORCE_V, 0, 1, 0.1);
    VI.SetSource(pin9, VI_SOURCE_PAS);
    VI.InitializeMeasure(pin9);
   
    //HDVI_PR_MEASURE_SETUP::startMeasure
    //Measure range is out of force range
    VI.SetSource(pin9, VI_SOURCE_VIS);
    VI.ClearMeasurements(pin9);
    VI.ForceV(pin9, 0);
    VI.StartMeasure(pin9, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6, 10, 10);
    VI.ReadMeasureAverage(pin9, result, utlVoidM1D);

    //HDVI_PR_MEASURE_SETUP::startMeasure
    //Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on
    VI.ConnectMeasureTrigger(pin9, VI_TRIGGER_START, "Sync1");    
    VI.ClearMeasurements(pin9);
    VI.ForceV(pin9, 5);
    VI.StartMeasure(pin9, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5, 10, 10);
    VI.ReadMeasureAverage(pin9, result, utlVoidM1D);
    VI.DisconnectMeasureTrigger(pin9, VI_TRIGGER_START);
    
    VI.SetSource(pin1_2, VI_SOURCE_VIS);
    VIMeasureModeM1D measureModes(2, VI_MEASURE_AVERAGE);
    measureModes[(SITE)(startSite)][0] = VI_MEASURE_AVERAGE;
    measureModes[(SITE)(startSite)][1] = VI_MEASURE_SAMPLES;
    measureModes[(SITE)(startSite+1)][0] = VI_MEASURE_SAMPLES;
    measureModes[(SITE)(startSite+1)][1] = VI_MEASURE_AVERAGE;
    VI.SetClampsV(pin1_2, 5, 0);
    VI.SetSource(pin1_2, VI_SOURCE_VIS);
    VI.ForceV(pin1, 0, 1);
    VI.ForceV(pin2, 0, 1);
    //startMeasure SERIAL_GROUP
    //Measure range is out of force range
    VI.StartMeasure(pin1_2, VI_MEASURE_V, measureModes, FloatM1D(2, 5), UnsignedM1D(2, 10), FloatM1D(2, 10));
    
    //startMeasure SERIAL_GROUP
    //Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on
    VI.ConnectMeasureTrigger(pin1_2, VI_TRIGGER_START, "Sync1");
    VI.StartMeasure(pin1_2, VI_MEASURE_V, measureModes, FloatM1D(2, 0), UnsignedM1D(2, 10), FloatM1D(2, 10));
    VI.DisconnectMeasureTrigger(pin1_2, VI_TRIGGER_START);
    
    //HDVI_PR_BANDWIDTHV_SETUP::Write
    //Setting bandwidth is not supported in the HDVI PAS mode
    VI.SetSource(pin9, VI_SOURCE_PAS);
    VI.SetBandwidthV(pin9, VI_COMP_MIN_OVERSHOOT, 100);
    //isSameSource == false
    VI.SetSource(pin1, VI_SOURCE_PAS);
    VI.SetSource(pin2, VI_SOURCE_VIS);    
    VI.SetBandwidthV(pin1_2, VI_COMP_MIN_OVERSHOOT, 100);

    //setMeasureSamples
    //Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)
    VI.SetSource(pin9, VI_SOURCE_PAS);
    VI.SetMeasureSamples(pin9, 10);
    //isSameSource == false
    VI.SetSource(pin1, VI_SOURCE_VIS);
    VI.SetSource(pin2, VI_SOURCE_PAS);
    VI.SetMeasureSamples(pin1_2, 10);
    
    //setMeasureSamplesAverageCount
    //Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)
    VI.SetSource(pin9, VI_SOURCE_PAS);
    VI.SetSamplesAverageCount(pin9, 10);
    
    
    //should report errors, because voltage limit is +1.5V/-1.5V by user pinType constraints
    //but validatePTConstraints() not work in EUT, spr 163549
    //VI.ForceV(pinConstrained, 3);
    //VI.ForceV(pinConstrained, 3, 5);
  }
  
}
#endif

// Test the Config routines
#if Test_Config
TEST(Config)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  // TBD: To make the EUT work for HDVI, the two calls are needed.
  // Need to investigate this.
  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  enum {gangSize = 4};
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

    VI.SetConfig(pins, 6.0, 0.200, VI_CONFIG_CONTINUOUS);
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
    CHECK_EQUAL(MAX_CURRENT * gangMultiplier, VI.GetConfigI(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
  }
}
#endif

// Analog pins are one-based
#if Test_AnalogPinBase
TEST(AnalogPinBase)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  int pinIdx(0);
  int adapterChanExpect[2][2] = { {1, 3}, {2, 4} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  SiteIter siteItr = ActiveSites.Begin();
  int startSite(*siteItr);   
  
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[(SITE)startSite]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[(SITE)(startSite + 1)]);
  //std::cout << "HDVI GetSlotChannel, PinM: chans: " << chans[(SITE)(startSite)] << ", " << chans[(SITE)(startSite+1)] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[(SITE)startSite]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[(SITE)(startSite+1)]);
    //std::cout << "HDVI GetSlotChannel, PinML: chans: " << chans[(SITE)(startSite)] << ", " << chans[(SITE)(startSite+1)] << std::endl;
  }

  int chanExpects[4] = {0, 2, 1, 3};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "HDVI GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}
#endif

// Test the Connect routines
#if Test_Connect
TEST(Connect)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { VIConnectPathSize = 1, VIConnectHsModeSize = 4, gangSize = 4 };
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE hsModes[VIConnectHsModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM, VI_MODE_THROUGH };
  SiteIter siteItr = ActiveSites.Begin();
  int startSite(*siteItr);   
  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);

    VI.Initialize(pins);

    // have to test connect before disconnect, because of cached defaults
    // testing pin iteration
    for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr) {
      PinM pin(*pItr);
      VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
      CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin));
      CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin));
    }

    for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
      for (int mdx = 0; mdx < VIConnectHsModeSize; ++mdx) {
        // test VI.Connect(PinML, path, mode)
        // test VI.ConnectDZ(PinML, mode)
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        VI.Connect(pins, paths[pdx], hsModes[mdx]);
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        VI.SetSwitchMode(pins, VI_SWITCH_HOT);
        VI.Gate(pins, VI_GATE_ON);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
        CHECK_EQUAL(hsModes[mdx], VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
        CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
      }
    }

    // test Disconnect
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

    // Test multiple site values
    VIConnectPathM1D pathM1D(pins.GetNumPins());
    VIConnectModeM1D hsModeM1D(pins.GetNumPins());
    VIConnectModeM1D lsModeM1D(pins.GetNumPins());
    pathM1D[(SITE)startSite] = VI_TO_DUT;
    pathM1D[(SITE)(startSite+1)] = VI_TO_DUT;
    hsModeM1D[(SITE)startSite] = VI_MODE_LOCAL;
    hsModeM1D[(SITE)(startSite+1)] = VI_MODE_THROUGH;
    lsModeM1D[(SITE)startSite] = VI_MODE_LOCAL;
    lsModeM1D[(SITE)(startSite+1)] = VI_MODE_REMOTE;


    // test VI.Connect(PinM, path, mode)
    VI.Connect(pins, pathM1D, hsModeM1D);
    CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
    CHECK_EQUAL(hsModeM1D, VI.GetConnectMode(pins));

    // test VI.ConnectDZ(PinM, path, mode)
    VI.ConnectDZ(pins, lsModeM1D);
    CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

    // test Disconnect to restore the pin's setup to default
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
  }
}
#endif

// Test the Clamp/Force routines
#if Test_Force
TEST(Force)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum {gangSize = 4};
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

    int const forceControlLen(6);
    VIForceControlS forceControls[forceControlLen] = {
      VI_FORCE_APPLY,
      VI_FORCE_CONNECT,
      VI_FORCE_ENABLE,
      VI_FORCE_DISABLE,
      UTL_VOID,
      VI_FORCE_REMOVE};

    // test forcing voltage for VIS mode
    {
      int const vrangeLen(4);
      double const vforces[vrangeLen] =   {0.0,   2.0,   4.0,   0.0  };
      double const vrangeshw[vrangeLen] = {1.8,   3.6,   7.0,   1.8  };
      double const iclamps[vrangeLen] =   {0.001, 0.128, 0.256, 0.256}; 
      double const imRange(MAX_CURRENT * gangMultiplier);

      for (int vdx = 0; vdx < vrangeLen; ++vdx) {
        double force = vforces[vdx];
        double const range(fabs(force) + 0.5);
        double rangehw = vrangeshw[vdx];
        double iclamp(iclamps[vdx] * gangMultiplier);
        VI.SetClampsI (pins, iclamp);
        VI.ForceV(pins, force);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        CHECK_CLOSE(iclamp, VI.GetClampImax(pins), 1e-10);
        CHECK_CLOSE(-iclamp, VI.GetClampImin(pins), 1e-10);

        if (force) { // no need to test -0 since -0 is 0
          VI.ForceV(pins, -force);
          CHECK_CLOSE(-force, VI.GetForceV(pins), 1e-10);
          CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        }

        // Test ForceV(PinML, FloatM1D, FloatM1D)
        VI.SetClampsI (pins, iclamp, -iclamp);
        VI.ForceV(pins, force, range);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        CHECK_CLOSE(iclamp, VI.GetClampImax(pins), 1e-10);
        CHECK_CLOSE(-iclamp, VI.GetClampImin(pins), 1e-10);

        if (force) { // no need to test -0 since -0 is 0
          VI.ForceV(pins, -force, -range);
          CHECK_CLOSE(-force, VI.GetForceV(pins), 1e-10);
          CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        }

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, range, iclamp);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        CHECK_CLOSE(iclamp, VI.GetClampImax(pins), 1e-10);
        CHECK_CLOSE(-iclamp, VI.GetClampImin(pins), 1e-10);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, range, iclamp, -iclamp);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        CHECK_CLOSE(iclamp, VI.GetClampImax(pins), 1e-10);
        CHECK_CLOSE(-iclamp, VI.GetClampImin(pins), 1e-10);

        for (int kdx = 0; kdx < forceControlLen; ++kdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(
            pins,
            VI_FORCE_V,
            force,
            range, // voltage force range
            imRange, // current measure range
            iclamp,
            -iclamp,
            forceControls[kdx]);

          CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
          CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
          CHECK_CLOSE(iclamp, VI.GetClampImax(pins), 1e-10);
          CHECK_CLOSE(-iclamp, VI.GetClampImin(pins), 1e-10);
        }
      }
    }

    // test forcing current for VIS mode
    {
      int const irangeLen(4);
      double const iforces[irangeLen] =   {0.0 , 100e-3, 200e-3, 0.0};
      double const irangeshw[irangeLen] = {8e-3, 128e-3, 256e-3, 8e-3};
      double const vclamp(MAX_VOLTAGE);
      double const vclamphw(MAX_VOLTAGE);
      for (int idx = 0; idx < irangeLen - 1; ++idx) {
        double const force(iforces[idx] * gangMultiplier);
        double const rangehw(irangeshw[idx] * gangMultiplier);

        // Test ForceI(PinML, FloatM1D)
        VI.SetClampsV(pins, vclamp, -vclamp);
        VI.ForceI(pins, force);
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
        CHECK_CLOSE(vclamp, VI.GetClampVmax(pins), 1e-10);
        CHECK_CLOSE(-vclamp, VI.GetClampVmin(pins), 1e-10);

        if (force) { // no need to test -0 since -0 is 0
          VI.ForceI(pins, -force);
          CHECK_CLOSE(-force, VI.GetForceI(pins), 1e-10);
          CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
        }

        // Test ForceI(PinML, FloatM1D, FloatM1D)
        VI.ForceI(pins, force, force + 10e-9);
        CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);

        if (force) { // no need to test -0 since -0 is 0
          VI.ForceI(pins, -force, -force - 10e-9);
          CHECK_CLOSE(-force, VI.GetForceI(pins), 1e-10);
          CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
        }

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamp);
        CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
        CHECK_CLOSE(vclamphw, VI.GetClampVmax(pins), 1e-10);
        CHECK_CLOSE(-vclamphw, VI.GetClampVmin(pins), 1e-10);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamp, -vclamp);
        CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
        CHECK_CLOSE(vclamphw, VI.GetClampVmax(pins), 1e-10);
        CHECK_CLOSE(-vclamphw, VI.GetClampVmin(pins), 1e-10);

        for (int kdx = 0; kdx < forceControlLen; ++kdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(
            pins,
            VI_FORCE_I,
            force,
            force + 10e-9, // current force range
            3.6,           // voltage measure range
            vclamp,
            -vclamp,
            forceControls[kdx]);

          CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);
          CHECK_CLOSE(rangehw, VI.GetForceIRange(pins), 1e-10);
          CHECK_CLOSE(vclamphw, VI.GetClampVmax(pins), 1e-10);
          CHECK_CLOSE(-vclamphw, VI.GetClampVmin(pins), 1e-10);
        }
      }
    }

    // test forcing voltage for PAS mode
    // TBD: need to remove "if (!isSim())" when PAS is supported in simulator
    if (!isSim()) {
      VI.SetSource(pins, VI_SOURCE_PAS);
      CHECK_EQUAL(VI_SOURCE_PAS, VI.GetSource(pins));

      int const vrangeLen = 3;
      double vforces[vrangeLen] =   {0.0, 4.0, 0.0};
      double vrangeshw[vrangeLen] = {3.0, 6.0, 3.0};
      for (int vdx = 0; vdx < vrangeLen; ++vdx) {
        double force = vforces[vdx];
        double const range(fabs(force) + 0.5);
        double rangehw = vrangeshw[vdx];
        VI.ForceV(pins, force);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);

        // Test ForceV(PinML, FloatM1D, FloatM1D)
        VI.ForceV(pins, force, range);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
      }
      VI.SetSource(pins, VI_SOURCE_VIS);
      CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));
    }
  }
}
#endif

// Test the Measure Routines: force voltage and measure current to test each resistor
#if Test_Loadboard
TEST(Loadboard)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { size = 14 };
  const char * pinNames[size] = {"pin1", "pin2", "pin3", "pin4", "pin5", "pin6",  "pin7",  "pin8",  "pin9",  "pin10", "pin11", "pin12", "pin13", "pin14" };
  const char * dmdChans[size] = {"0,2",  "1,3",  "4,6",  "5,7",  "8,10", "9,11",  "12,14", "13,15", "16,20", "18,22", "24,32", "28,36", "40,56", "48,64" };
  double const resVals[size]  = {1e6,    1e6,    40.0,   40.0,   392.0,  392.0,   3920.0,  3920.0,  8.0,     8.0,     4.0,     4.0,     2.0,     2.0     };
  double const vForces[size]  = {6.8,    6.8,    5.0,    5.0,    3.0,    3.0,     3.5,     3.5,     4.0,     4.0,     3.5,     3.5,     3.5,     3.5     };
  double const vfRanges[size] = {7.0,    7.0,    7.0,    7.0,    3.6,    3.6,     3.6,     3.6,     7.0,     7.0,     3.6,     3.6,     3.6,     3.6     };
  double const imRanges[size] = {15e-6,  15e-6,  0.128,  0.128,  8e-3,   8e-3,    1e-3,    1e-3,    0.256,   0.256,   0.256,   0.256,   0.256,   0.256   };
  int const samples[size]     = {1024,   1024,   4,      4,      16,     16,      64,      64,      4,       4,       4,       4,       4,       4       };
  int const gangs[size]       = {1,      1,      1,      1,      1,      1,       1,       1,       2,       2,       4,       4,       8,       8       };
  const char * resNames[size] = {"R1,3", "R2,4", "R5,7", "R6,8", "R9,11","R10,12","R13,14","R15,16","R17,19","R18,20","R21,23","R22,24","R25,27","R26,28"};

  VI_MEASURE_MODE const measMode(VI_MEASURE_AVERAGE);
  MEASURE_METHOD const measMethod(MEASURE_SERIAL);

  VI.SetTimeout(0.002); // 2 msec
  SiteIter siteItr = ActiveSites.Begin();
  int startSite(*siteItr);      

  // test using pinlist
  for (int idx = 0; idx < size; ++idx) {
    std::string const pinName(pinNames[idx]);
    PinM const pin(pinNames[idx]);
    unsigned int const gangMultiplier(gangs[idx]);
    double const vForce(vForces[idx]);
    double const vfRange(vfRanges[idx]);
    double const imRange(imRanges[idx] * gangMultiplier);
    double const resistorVal(resVals[idx]);
    int const measSample(samples[idx]);
    int const samplesAverageCount(1);
    double const expectedVal(isSim() ? 0.0 : (vForce/resistorVal));
    double const resolution(expectedVal * 0.1); // 10% of expected value

    if (isDebug())
      std::cout << "pin= " << pinNames[idx] 
        << ", dmdChan= " << dmdChans[idx]
        << ", vForce= " << vForce 
        << " V, ResistorName= " << resNames[idx] 
        << ", ResistorVal= " << resistorVal 
        << " Ohm, expectedVal= " << expectedVal 
        << " A, ganging= " << gangMultiplier 
        << ", vfRange= " << vfRange 
        << " V, imRange= " << imRange << " A" << std::endl;
  
    VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pin, VI_GATE_ON);

    VI.InitializeMeasure(pin);

    VI.SetMeasureMethod(measMethod);

    // Clamp/Force setup
    VI.Force(pin, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP * gangMultiplier);
      
    // start measure
    VI.StartMeasure(
      pin,
      VI_MEASURE_I,
      measMode,
      imRange,
      measSample,
      10e-6,
      samplesAverageCount);
    CHECK_EQUAL(false, VI.Wait(pin));

    // read measure count and average
    FloatM1D utlVoidM1D(1);
    utlVoidM1D = UTL_VOID; 
    FloatM1D Results;
    UnsignedM1D UnsignedResults;
    VI.ReadMeasureCount(pin, UnsignedResults, utlVoidM1D);
    CHECK_EQUAL(1, UnsignedResults);
    VI.ReadMeasureAverage(pin, Results, utlVoidM1D);
    if (pinName == "pin1" || pinName == "pin2") {
      CHECK_CLOSE(expectedVal, Results[(SITE)(startSite)], resolution);
      // need 20 % resolution since capacitance is on site 2 for these pins
      CHECK_CLOSE(expectedVal, Results[(SITE)(startSite+1)], resolution * 2);
    } else {
      CHECK_CLOSE(expectedVal, Results, resolution);
    }

    VI.Gate(pin, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pin);
  }
}
#endif

#if Test_IFVMWithForceControl
TEST(IFVMWithForceControl)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  PinML pins("pinGroupOdd1+pinGroupEven1");
  FloatM1D results;
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;

  VI.Force(pins, VI_FORCE_V, 0.0, 5.0, 1e-3, 1e-3, -1e-3, VI_FORCE_APPLY);
  CHECK_CLOSE(1e-3, VI.GetMeasureIRange(pins), 1e-10);
  for (PinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
    PinM pin(*pinIter);
    VI.Force(pin, VI_FORCE_I, -100e-6, 1e-3, 2.0, 2.0, -2.0, VI_FORCE_ENABLE);
    CHECK_CLOSE(8e-3, VI.GetForceIRange(pin), 1e-10);
    CHECK_CLOSE(8e-3, VI.GetMeasureIRange(pin), 1e-10);
    TIME.Wait(10e-3);
    VI.MeasureVAverage(pin, results, utlVoidM1D);
    VI.ForceV(pin, 0.0, 5.0);
  }
}
#endif

// Test the Measure Routines: force voltage and measure voltage with CPU trigger
#if Test_VFVMCpuTrigger
TEST(VFVMCpuTrigger)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { vforceSize = 4, measMethodSize = 2, gangSize = 4, measTypeSize = 2 };
  double vForces[vforceSize]  =       { 1.0, 1.2, 3.1, 4.0 };
  double vfRanges[vforceSize] =       { 1.8, 1.8, 3.6, 7.0 };
  double vmRanges[vforceSize] =       { 1.2, 1.2, 3.6, 7.0 };
  double vmRangesChange[vforceSize] = { 1.2, 1.8, 1.8, 3.6 };
  VI_MEASURE_MODE measModes[vforceSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES, VI_MEASURE_SAMPLES };
  int measSamples[vforceSize] = { 100, 100, 400, 400 };
  int measSamplesChange[vforceSize] = { 100, 100, 600, 600 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  VI_MEASURE_TYPE measTypes[measTypeSize] = { VI_MEASURE_V, VI_MEASURE_VDIFF };
  const char* pinGroups[gangSize] = {"pinGroupAll2", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

    // Measure Trigger setup
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
    // Invalid measure value
    VI.SetInvalidMeasureValue(pins, 2e32);
    CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(pins.GetNumPins());
    utlVoidM2D = UTL_VOID; 
    FloatM1D Results;
    FloatM MResults;
    UnsignedM1D UnsignedResults;
   
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);

    VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      MEASURE_METHOD const measMethod(measMethods[methodIdx]);
      VI.SetMeasureMethod(measMethod);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        // Clamp/Force setup
        VI.Force(pins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], MAX_ICLAMP * gangMultiplier);
        double const expectedVal(isSim() ? 0.0 : vForces[forceIdx]);
        double const resolutionVal(expectedVal * 0.1); // 10% of expected value
        double const expectedGangVal(expectedVal * 4); // 4 pins per site
        double const resolutionGangVal(resolutionVal * 4); // 4 pins per site
        if (forceIdx == 0)
          VI.InitializeMeasure(pins);

        for (int measTypeIdx = 0; measTypeIdx < measTypeSize; ++measTypeIdx) {
          // start measure
          VI.StartMeasure(
            pins,
            measTypes[measTypeIdx],
            measModes[forceIdx],
            vmRanges[forceIdx],
            measSamples[forceIdx],
            10e-6);
          CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
          CHECK_EQUAL(vfRanges[forceIdx], VI.GetForceVRange(pins));
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[forceIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, UnsignedResults);
            VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          } else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            VI.ReadMeasureCount(pins, UnsignedResults,  utlVoidM1D);
            CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
            FloatM2D M2DResults;
            VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
          }

          // start atomic measure
          VI.StartMeasure(pins, measTypes[measTypeIdx], measModes[forceIdx]);
          CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[forceIdx] == VI_MEASURE_AVERAGE) {
            VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results , resolutionVal);
          }
          else {
            FloatM2D M2DResults;
            VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
          }
        
          // start atomic measure
          if (gangIdx == 0 && measModes[forceIdx] == VI_MEASURE_AVERAGE) {
            VI.StartMeasure(pins, measTypes[measTypeIdx], measModes[forceIdx]);
            VI.ReadMeasureGanged(pins, MResults, expectedVal);
            CHECK_CLOSE(expectedGangVal, MResults , resolutionGangVal);
          }

          // change measure range 
          VI.SetMeasureVRange(pins, vmRangesChange[forceIdx]);
          CHECK_EQUAL(vfRanges[forceIdx], VI.GetMeasureVRange(pins));

          VI.SetMeasureSamples(pins, measSamplesChange[forceIdx]);
          CHECK_EQUAL(measSamplesChange[forceIdx], VI.GetMeasureSamples(pins));

          // change measure range (negative voltage range) 
          VI.SetMeasureVRange(pins, -vmRangesChange[forceIdx]);
          CHECK_EQUAL(vfRanges[forceIdx], VI.GetMeasureVRange(pins));

          VI.SetMeasureSamples(pins, measSamplesChange[forceIdx]);
          CHECK_EQUAL(measSamplesChange[forceIdx], VI.GetMeasureSamples(pins));
         
          // start and read measure
          if (measModes[forceIdx] == VI_MEASURE_AVERAGE){
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            VI.MeasureVAverage(pins, Results, utlVoidM1D);
            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResults;
            VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
            CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
          }
        }
      }
    }
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
  }
}
#endif

// Test the Measure Routines: force voltage and measure diff voltage with CPU trigger
// Note: since odd and even channels are connected together on the loadboard, 
//       the measured diff voltage is zero.
#if Test_VFVMDiffCpuTrigger
TEST(VFVMDiffCpuTrigger)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  // test using pinlist
  PinML odd1Pins("pinGroupOdd1");
  PinML even1Pins("pinGroupEven1");
  PinML all1Pins("pinGroupAll1");

  enum { vforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, measTypeSize = 2 };
  double vForces[vforceSize]  =       { 1.2, 3.1, 6.5 };
  double vRefForces[vforceSize] =     { 1.5,-0.5, 2.5 }; 
  double vfRanges[vforceSize] =       { 1.8, 3.6, 7.0 };
  double vmRanges[vforceSize] =       { 1.8, 3.6, 7.0 };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  VI_MEASURE_TYPE measTypes[measTypeSize] = { VI_MEASURE_V, VI_MEASURE_VDIFF };
  FloatM1D utlVoidM1D(all1Pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(all1Pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM1D Results;
  FloatM MResults;
  UnsignedM1D UnsignedResults;

  // Inialize to enforce the current measure type to test the fix in StartMeasureDiff
  VI.Initialize(all1Pins);
  
  VI.Gate(all1Pins, VI_GATE_OFF_LOZ);
  VI.Connect(all1Pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(all1Pins, VI_GATE_ON);

  VI.InitializeMeasure(all1Pins);

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  VI.SetBandwidthV(all1Pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

  SiteIter siteItr = ActiveSites.Begin();
  int startSite(*siteItr); 
  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      FloatM vfRangeM(vfRanges[forceIdx]);
      FloatM vmRangeM(vmRanges[forceIdx]);
      // test different force/measure ranges per site for the first forceIdx
      // site 1 = 1.8V, site 2 = 3.6V
      if (forceIdx == 0) {
        vfRangeM[(SITE)startSite] = 3.6;
        vmRangeM[(SITE)startSite] = 3.6;
      }
      double const expectedVal(isSim() ? 0.0 : (vForces[forceIdx] - vRefForces[forceIdx]));
      double const resolutionVal(fabs(expectedVal) * 0.1); // 10% of the expected value
      // Clamp/Force setup
      VI.Force(odd1Pins, VI_FORCE_V, vForces[forceIdx], vfRangeM, 0.256);
      VI.Force(even1Pins, VI_FORCE_V, vRefForces[forceIdx], vfRangeM, 0.256);

      for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          for (int measTypeIdx = 0; measTypeIdx < measTypeSize; ++measTypeIdx) {
            Breakpoint("VFVMDiffCpuTrigger: before VI.StartMeasureDiff");
            // start measure diff
            VI.StartMeasureDiff(
              odd1Pins,
              even1Pins,
              measTypes[measTypeIdx],
              measModes[modeIdx],
              vmRangeM,
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(even1Pins, VI.GetMeasureRefPins());
            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(odd1Pins+even1Pins));
            CHECK_EQUAL(false, VI.Wait(odd1Pins));
            Breakpoint("VFVMDiffCpuTrigger: after VI.StartMeasureDiff");

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(odd1Pins));
              VI.ReadMeasureAverage(odd1Pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(odd1Pins));
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(odd1Pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
            }

            // start atomic measure diff
            VI.StartMeasureDiff(odd1Pins, even1Pins, measTypes[measTypeIdx], measModes[modeIdx]);
            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(odd1Pins+even1Pins));
            CHECK_EQUAL(false, VI.Wait(odd1Pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(odd1Pins));
              VI.ReadMeasureAverage(odd1Pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(odd1Pins));
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(odd1Pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
            }

            // start and read measure diff
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureVdiffAverage(odd1Pins, even1Pins, Results, utlVoidM1D);
              CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(odd1Pins+even1Pins));
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              FloatM2D M2DResults;
              VI.MeasureVdiffSamples(odd1Pins, even1Pins, M2DResults, utlVoidM2D);
              CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(odd1Pins+even1Pins));
              CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
            }
          }
        }
      }
    }
  }
  VI.Gate(all1Pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(all1Pins);
}
#endif

double promoteMeasRange(double range, unsigned int gangMultiplier, bool dynamicGangingEnable)
{
    if (dynamicGangingEnable or gangMultiplier == 1)
    {
        if (range <= 15_uA) return 15_uA * gangMultiplier;
        else if (range <= 125_uA) return 125_uA * gangMultiplier;
        else if (range <= 1_mA) return 1_mA * gangMultiplier;
        else if (range <= 8_mA * gangMultiplier) return 8_mA * gangMultiplier;
        else if (range <= 128_mA * gangMultiplier) return 128_mA * gangMultiplier;
        else if (range <= 256_mA * gangMultiplier) return 256_mA * gangMultiplier;
    }
    else
    {
      if (range <= 8_mA * gangMultiplier) return 8_mA * gangMultiplier;
      else if (range <= 128_mA * gangMultiplier) return 128_mA * gangMultiplier;
      else if (range <= 256_mA * gangMultiplier) return 256_mA * gangMultiplier;
    }
    return range;
}

// Test the Measure Routines: force voltage and measure current with CPU trigger
#if Test_VFIMCpuTrigger
TEST(VFIMCpuTrigger)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { vforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, gangSize = 4, dgeSize = 2 };
  double vForces[vforceSize]  =           { 0.45,   3.4,    6.8   };
  double vfRanges[vforceSize] =           { 1.8,    3.6,    7.0   }; // use the same range for non-gang and gang
  double imRanges[vforceSize] =           { 125e-6, 0.001,  0.008 };
  double imRangesChange[vforceSize] =     { 125e-6, 0.008,  0.008 };

  double vGangForces[vforceSize]  =       { 0.0158, 2.0,    3.8   };
  double imGangRanges[vforceSize] =       { 0.001,  0.128,  0.256 };
  double imGangRangesChange[vforceSize] = { 0.001,  0.256,  0.256 };

  bool   dynamicGangingEnables[dgeSize] = { false, true };
  int const dynamicGangingMeasSample(512);

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  const char* pinGroups[gangSize] = {"pinGroupOdd3", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
  double const resistorVals[gangSize] = {3920.0, 8.0, 4.0, 2.0};

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());
  SiteIter siteItr = ActiveSites.Begin();
  int startSite(*siteItr);   

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
    double const resistorVal(resistorVals[gangIdx]);

    for (int dgeIdx (0); dgeIdx < dgeSize; ++dgeIdx) {
      bool const dynamicGangingEnable(dynamicGangingEnables[dgeIdx]);
      if (gangMultiplier >= 2) {
        if (dynamicGangingEnable)
          VI.EnableDynamicGanging(pins);
        else
          VI.DisableDynamicGanging(pins);
      }

      if (gangMultiplier >= 2) {
        BoolM1D dynamicGangingEnableM1D(VI.GetDynamicGangingEnable(pins));
#if 0
        // keep this code for debugging the dynamic ganging enable tests
        int numPins(pins.GetNumPins());
        for (int i = 0; i < numPins; ++i) {
          std::cout << "before, dynamicGangingEnable = " << dynamicGangingEnable
            << ", S1 dynamicGangingEnable = " <<  dynamicGangingEnableM1D[(SITE)startSite][i] 
            << ", S2 dynamicGangingEnable = " <<  dynamicGangingEnableM1D[(SITE)(startSite+1)][i] << std::endl;
        }
#endif
        CHECK_EQUAL(dynamicGangingEnable, dynamicGangingEnableM1D);
      }

      FloatM1D utlVoidM1D(pins.GetNumPins());
      utlVoidM1D = UTL_VOID; 
      FloatM2D utlVoidM2D(pins.GetNumPins());
      utlVoidM2D = UTL_VOID;
      FloatM1D Results;
      FloatM FloatMResults;
      UnsignedM1D UnsignedResults;
  
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);

      VI.InitializeMeasure(pins);

      VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        VI.SetMeasureMethod(measMethods[methodIdx]);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          if (forceIdx == 0 && (gangMultiplier == 4 || gangMultiplier == 8))
            continue; // skip the lowest range on ganged by 4 or 8 due to inaccurate resistors
          // Clamp/Force setup
          double const vForce(gangIdx == 0 ? vForces[forceIdx] : vGangForces[forceIdx]);
          double const iClamp((gangIdx == 0 ? imRanges[forceIdx] : imGangRanges[forceIdx]) * gangMultiplier);
          VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], iClamp);
          double const expectedVal(isSim() ? 0.0 : (vForce/resistorVal));
          double resolution(expectedVal);
          if  (forceIdx == 0 && gangMultiplier >= 2) {
            if (dynamicGangingEnable)
              resolution *= 0.60; // 60% of expected value
            else
              resolution *= 1.50; // 150% of expected value
          } else {
            resolution *= 0.15;   // 15% of expected value
          }
      
          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              double const imRange((gangIdx == 0 ? imRanges[forceIdx] : imGangRanges[forceIdx]) * gangMultiplier);
              double const imRangeExpect = promoteMeasRange(imRange,gangMultiplier,dynamicGangingEnable);
              double const imRangeChange((gangIdx == 0 ? imRangesChange[forceIdx] : imGangRangesChange[forceIdx]) * gangMultiplier);
              double const imRangeChangeExpect = promoteMeasRange(imRangeChange,gangMultiplier,dynamicGangingEnable);
              int const measSample(forceIdx == 0 && gangMultiplier >= 2 ? dynamicGangingMeasSample : measSamples[sampleIdx]);
              int const measSampleChange(forceIdx == 0 && gangMultiplier >= 2 ? dynamicGangingMeasSample : measSamplesChange[sampleIdx]);

#if 0
              // keep this code for debugging the dynamic ganging enable tests
              std::cout << "gangMultiplier=" << gangMultiplier
                << ", vForce=" << vForce
                << ", vfRange=" << vfRanges[forceIdx]
                << ", imRnage=" << imRange
                << ", imRangeChange=" << imRangeChange
                << ", iClamp=" << iClamp
                << ", resistorVal=" << resistorVal
                << ", expectedVal=" << expectedVal
                << std::endl;
#endif

              // start measure
              VI.StartMeasure(
                pins,
                VI_MEASURE_I,
                measModes[modeIdx],
                imRange,
                measSample,
                10e-6);
              CHECK_EQUAL(false, VI.Wait(pins));
              
              VERBOSE_CHECK_CLOSE(pins, imRangeExpect, VI.GetMeasureIRange, 1e-12);

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                VI.ReadMeasureAverage(pins, Results, utlVoidM1D);

                // keep this code for debugging the dynamic ganging enable tests
                double const loLimit(expectedVal - resolution);
                double const hiLimit(expectedVal + resolution);
                BoolM1D dynamicGangingEnableM1D(VI.GetDynamicGangingEnable(pins));
                int const numPins(pins.GetNumPins());
                for (int i = 0; i < numPins; ++i) {
                  double const s1Meas(Results[(SITE)startSite][i]);
                  double const s2Meas(Results[(SITE)(startSite+1)][i]);
                  if (s1Meas < loLimit || s1Meas > hiLimit || s2Meas < loLimit || s2Meas > hiLimit) {
                    std::cout << "gangMultiplier=" << gangMultiplier
                      << ", S1 dgeState = " <<  dynamicGangingEnableM1D[(SITE)(startSite)][i] 
                      << ", S2 dgeState = " <<  dynamicGangingEnableM1D[(SITE)(startSite+1)][i]
                      << ", expect = " << expectedVal
                      << ", loLimit=" << loLimit
                      << ", S1 meas = " << s1Meas 
                      << ", S2 meas = " << s2Meas
                      << ", hiLimit=" << hiLimit
                      << std::endl;
                  }
                }
                CHECK_CLOSE(expectedVal, Results, resolution);
              }
              else {
                CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                FloatM2D M2DResults;
                VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
                CHECK_CLOSE(expectedVal, M2DResults, resolution);
              }

              // start atomic measure
              VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
              CHECK_EQUAL(false, VI.Wait(pins));

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
                VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results , resolution);
              }
              else {
                CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
                FloatM2D M2DResults;
                VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
                CHECK_CLOSE(expectedVal, M2DResults, resolution);
              }

              // change measure range
              VI.SetMeasureIRange(pins, imRangeChange);
              VERBOSE_CHECK_CLOSE(pins, imRangeChangeExpect, VI.GetMeasureIRange, 1e-12);

              // change measure samples
              VI.SetMeasureSamples(pins, measSampleChange);
              CHECK_EQUAL(measSampleChange, VI.GetMeasureSamples(pins));

              // start and read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.MeasureIAverage(pins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results, resolution);
              }
              else {
                FloatM2D M2DResults;
                VI.MeasureISamples(pins, M2DResults, utlVoidM2D);
                CHECK_CLOSE(expectedVal, M2DResults , resolution);
              }
            }
          }
        }
      }

      if (gangMultiplier >= 2) {
        BoolM1D dynamicGangingEnableM1D(VI.GetDynamicGangingEnable(pins));
#if 0
      // keep this code for debugging the dynamic ganging enable tests
        int numPins(pins.GetNumPins());
        for (int i = 0; i < numPins; ++i) {
          std::cout << "after, dynamicGangingEnable = " << dynamicGangingEnable
            << ", S1 dynamicGangingEnable = " <<  dynamicGangingEnableM1D[(SITE)(startSite)][i] 
            << ", S2 dynamicGangingEnable = " <<  dynamicGangingEnableM1D[(SITE)(startSite+1)][i] << std::endl;
        }
#endif
        CHECK_EQUAL(dynamicGangingEnable, dynamicGangingEnableM1D);
      }

      VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(pins);
    }
  }
}
#endif

// Test the Measure Routines: force current and measure current with CPU trigger
#if Test_IFIMCpuTrigger
TEST(IFIMCpuTrigger)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, gangSize = 4 };
  double iForces[iforceSize]  =       { 0.007, 0.125, 0.175 };
  double iGangForces[iforceSize]  =   { 0.007, 0.125, 0.250 };
  double ifRanges[iforceSize] =       { 0.008, 0.128, 0.256 };
  double imRanges[iforceSize] =       { 0.008, 0.128, 0.256 };
  double imRangesChange[iforceSize] = { 0.001, 0.008, 0.128 };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  const char* pinGroups[gangSize] = {"pinGroupOdd5", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8_IFIM"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
  double const resistorVals[gangSize] = {40.0, 8.0, 4.0, 2.0};

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
    double const resistorVal(resistorVals[gangIdx]);

    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(pins.GetNumPins());
    utlVoidM2D = UTL_VOID;
    FloatM1D Results;
    FloatM FloatMResults;
    UnsignedM1D UnsignedResults;
  
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);

    VI.InitializeMeasure(pins);

    VI.SetClampsI(pins, MAX_CURRENT * gangMultiplier);

    VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
      VI.SetMeasureMethod(measMethods[methodIdx]);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
        double const iForce((gangIdx == 0 ? iForces[forceIdx] : iGangForces[forceIdx]) * gangMultiplier);
        double const ifRange(ifRanges[forceIdx] * gangMultiplier);
        double const imRange(imRanges[forceIdx] * gangMultiplier);
        double const imRangeChange(imRangesChange[forceIdx] * gangMultiplier);
        // Clamp/Force setup
        VI.Force(pins, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        double const expectedVal(isSim() ? 0.0 : iForce);
        double const resolution(expectedVal * 0.1); // 10% of expected value
      
        for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              pins,
              VI_MEASURE_I,
              measModes[modeIdx],
              imRange,
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(false, VI.Wait(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // start atomic measure
            VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolution);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // change measure range
            VI.SetMeasureIRange(pins, imRangeChange);
            CHECK_EQUAL(ifRange, VI.GetMeasureIRange(pins));

            // change measure samples
            VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

            // change measure range (negative current range)
            VI.SetMeasureIRange(pins, -imRangeChange);
            CHECK_EQUAL(ifRange, VI.GetMeasureIRange(pins));

            // change measure samples
            VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
              VI.MeasureIAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
              FloatM2D M2DResults;
              VI.MeasureISamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults , resolution);
            }
          }
        }
      }
    }
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0 V 
    VI.Disconnect(pins);
  }
}
#endif

// Test the Measure Routines: force current and measure voltage with CPU trigger
#if Test_IFVMCpuTrigger
TEST(IFVMCpuTrigger)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, gangSize = 4 };
  double iForces[iforceSize]  =       { 0.007, 0.085, 0.175 };
  double iGangForces[iforceSize]  =   { 0.007, 0.125, 0.250 };
  double ifRanges[iforceSize] =       { 0.008, 0.128, 0.256 };
  double vmRanges[iforceSize] =       { 1.8,   3.6,   7.0   };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  const char* pinGroups[gangSize] = {"pinGroupOdd5", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
  double const resistorVals[gangSize] = {40.0, 8.0, 4.0, 2.0};

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
    double const resistorVal(resistorVals[gangIdx]);

    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(pins.GetNumPins());
    utlVoidM2D = UTL_VOID;
    FloatM1D Results;
    FloatM FloatMResults;
    UnsignedM1D UnsignedResults;

    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);

    // Initialize Clamp/Force
    //VI.Force(pins, VI_FORCE_V, 0.0, 7.0, 0.256);
    //VI.Force(pPins, VI_FORCE_I, 0.0, 0.256, 7);

    VI.InitializeMeasure(pins);

    VI.SetClampsI(pins, MAX_CURRENT * gangMultiplier);

    VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_20nF);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      VI.SetMeasureMethod(measMethods[methodIdx]);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
        double const iForce((gangIdx == 0 ? iForces[forceIdx] : iGangForces[forceIdx]) * gangMultiplier);
        double const ifRange(ifRanges[forceIdx] * gangMultiplier);
        // Clamp/Force setup
        VI.Force(pins, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        double const expectedVal(isSim() ? 0.0 : iForce * resistorVal); // resistor based non-gang/gang
        double const resolution(expectedVal * 0.1); // 10% of expected value
      
        for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              pins,
              VI_MEASURE_V,
              measModes[modeIdx],
              vmRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(false, VI.Wait(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // start atomic measure
            VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolution);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // change measure samples
            VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
              VI.MeasureVAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
              FloatM2D M2DResults;
              VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults , resolution);
            }
          }
        }
      }
    }
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0 V 
    VI.Disconnect(pins);
  }
}
#endif

// Test the Waveform routines
#if Test_Waveform
TEST(Waveform)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { gangSize = 4 };
  const char* pinGroups[gangSize] = {"pinGroupOdd3", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  const char* pinNames[gangSize] = {"pin7", "pin9", "pin11", "pin13"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
  double const resistorVals[gangSize] = {3920.0, 8.0, 4.0, 2.0};

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    PinM const pin(pinNames[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
    double const resistorVal(resistorVals[gangIdx]);

    //// Test the Waveform routines with VI_FORCE_I - start

    double const iForce(0.0); // 0 A
    double const ifRange(8e-3 * gangMultiplier); // 8 mA for non-gang
    double const vClamp(6.0);
    VI.Force(pins, VI_FORCE_I, iForce, ifRange, vClamp);

    //// Test Sine waveform with VI_FORCE_I - start
    {
      double const amplitude(0.0017 * gangMultiplier); // 1.7 mA
      double const offset(0.0);
      double const freq(1000); // 1 KHz
      double const phase(0.5); 
      unsigned int const samples(1024);
      VI.DefineSineWaveform("SineWaveform1", pins, amplitude, offset, freq, phase, samples, VI_FORCE_I);
      CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform1"));
      CHECK_EQUAL(VI_FORCE_I, VI.GetWaveformForceType("SineWaveform1"));
      CHECK_EQUAL(amplitude, VI.GetSineWaveformAmplitude("SineWaveform1"));
      CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform1"));
      CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform1"));
      CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform1"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform1"));
      // Purposely not setting the waveform range to allow driver to promote to the hardware
      // force range (set with a Force() call).
      //VI.SetWaveformRange("SineWaveform1", ifRange);
      VI.LoadWaveform("SineWaveform1");
      CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
      VI.SelectWaveform("SineWaveform1", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      CHECK_EQUAL(VI_RIPPLE_SOURCE, VI.GetRippleConnectPath(pins));
      VI.StopWaveform(pins);
      CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
      VI.DeleteWaveform("SineWaveform1");
    }
    //// Test Sine waveform with VI_FORCE_I - end
 
    //// Test Ramp waveform with VI_Force_I - start
    {
      double const startLevel(0.0);
      double const stopLevel(0.0017 * gangMultiplier);
      unsigned int samples(100);
      VI.DefineRampWaveform ("RampWaveform1", pins, startLevel, stopLevel, samples, VI_FORCE_I);
      CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform1"));
      CHECK_EQUAL(VI_FORCE_I, VI.GetWaveformForceType("RampWaveform1"));
      CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform1"));
      CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform1"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform1"));
      // Purposely setting the waveform range to a value less than hardware force range
      // to allow driver to promote to the hardware force range (set with a Force() call).
      VI.SetWaveformRange("RampWaveform1", ifRange / 2.0);
      VI.LoadWaveform("RampWaveform1");
      VI.SelectWaveform("RampWaveform1", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
    }
    //// Test Ramp waveform with VI_Force_I - end

    //// Test Triangle waveform with VI_Force_I - start
    {
      double const startLevel(0.0);
      double const peakLevel(0.0017); // 1.7 mA
      unsigned int const samples(100); 
      VI.DefineTriangleWaveform ("TriangleWaveform1", pins, startLevel, peakLevel, samples, VI_FORCE_I);
      CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform1"));
      CHECK_EQUAL(VI_FORCE_I, VI.GetWaveformForceType("TriangleWaveform1"));
      CHECK_EQUAL(startLevel, VI.GetTriangleWaveformStartLevel("TriangleWaveform1"));
      CHECK_EQUAL(peakLevel, VI.GetTriangleWaveformPeakLevel("TriangleWaveform1"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("TriangleWaveform1"));
      // Set the waveform range to be the same as the hardware force range (set with a Force() call).
      VI.SetWaveformRange("TriangleWaveform1", ifRange);
      VI.LoadWaveform("TriangleWaveform1");
      VI.SelectWaveform("TriangleWaveform1", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
    }
    //// Test Triangle waveform with VI_Force_I - end

    //// Test Arbitrary waveform - with VI_FORCE_I - start
    {
      double const iForce(0.0);
      double const ifRange(0.008);
      VI.ForceI(pins, iForce, ifRange);
      VI.DefineWaveform ("ArbitraryWaveform1", pins, VI_FORCE_I);
      CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("ArbitraryWaveform1")); 
      CHECK_EQUAL(VI_FORCE_I, VI.GetWaveformForceType("ArbitraryWaveform1")); //// check force type
      unsigned int const samples(16);
      FloatS1D dataS1D(samples);
      RWFloatS1DIter dataS1DItr(dataS1D.Begin());
      for (unsigned int i = 0; i < samples; ++i, ++dataS1DItr) {
        (*dataS1DItr) = -0.0017 + i * (0.0018/samples);
      }
      FloatM1D dataM1D(dataS1D);
      // Set the waveform range to be the same as the hardware force range (set with a Force() call).
      VI.SetWaveformRange("ArbitraryWaveform1", ifRange);
      VI.LoadWaveform("ArbitraryWaveform1", dataM1D);
      CHECK_CLOSE(ifRange, VI.GetWaveformRange("ArbitraryWaveform1", pins), 0.000001);
      VI.SelectWaveform("ArbitraryWaveform1", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
    }
  
    VI.DeleteAllWaveforms();
    //// Test Arbitrary waveform - with VI_FORCE_I - end

    //// Test the Waveform routines with VI_FORCE_I - end

    //// Test the VIS Waveform routines with VI_FORCE_V - begin

    double const vForce(0.0);
    double const vfRange(3.6);
    double const iClamp(0.2 * gangMultiplier);
    VI.Force(pins, VI_FORCE_V, vForce, vfRange, iClamp);
    SiteIter siteItr = ActiveSites.Begin();
    int startSite(*siteItr);   

    // Test Sine waveform
    {
      FloatM amplitudeM;
      amplitudeM[(SITE)(startSite)] = 2.3;
      amplitudeM[(SITE)(startSite+1)] = 2.6;
      double const offset(0.5);
      double const freq(1000);
      double const phase(0.15);
      unsigned int samples(1024);
      VI.DefineSineWaveform("SineWaveform", pins, amplitudeM, offset, freq, phase, samples, VI_FORCE_V);
      CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("SineWaveform"));
      CHECK_EQUAL(amplitudeM, VI.GetSineWaveformAmplitude("SineWaveform"));
      CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform"));
      CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform"));
      CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform"));
      // Set the waveform range to be the same as the hardware force range (set with a Force() call).
      VI.SetWaveformRange("SineWaveform", vfRange);
      VI.LoadWaveform("SineWaveform");
      CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
      VI.SelectWaveform("SineWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      CHECK_EQUAL(VI_RIPPLE_SOURCE, VI.GetRippleConnectPath(pins));
      VI.StopWaveform(pins);
      CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
      VI.DeleteWaveform("SineWaveform");
    }

    std::vector<std::string> waveformNames;
  
    // Test Ramp waveform
    {
      double const startLevel(0.0);
      double const stopLevel(3.4);
      unsigned int const samples(100);
      waveformNames.push_back("RampWaveform");
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
      CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform"));
      CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform"));
      // Purposely not setting the waveform range to allow driver to promote to the hardware
      // force range (set with a Force() call).
      //VI.SetWaveformRange("RampWaveform", vfRange);
      VI.LoadWaveform("RampWaveform");
      VI.SelectWaveform("RampWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
    }

    // Test Triangle waveform
    {
      double const startLevel(0.0);
      double const peakLevel(3.2);
      unsigned int samples(100);
      waveformNames.push_back("TriangleWaveform");
      VI.DefineTriangleWaveform ("TriangleWaveform", pins, startLevel, peakLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
      CHECK_EQUAL(startLevel, VI.GetTriangleWaveformStartLevel("TriangleWaveform"));
      CHECK_EQUAL(peakLevel, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("TriangleWaveform"));
      // Purposely setting the waveform range to peakLevel that is less than hardware force
      // range to allow driver to promote to the hardware force range (set with a Force() call).
      VI.SetWaveformRange("TriangleWaveform", peakLevel);
      VI.LoadWaveform("TriangleWaveform");
      VI.SelectWaveform("TriangleWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
    }

    // Test Arbitrary waveform
    {
      waveformNames.push_back("ArbitraryWaveform");
      const double vfRange(7.0);
      VI.ForceV(pins, 0.0, vfRange);
      VI.DefineWaveform ("ArbitraryWaveform", pins);
      CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("ArbitraryWaveform"));
      unsigned int const samples(16);
      FloatS1D dataS1D(samples);
      RWFloatS1DIter dataS1DItr(dataS1D.Begin());
      for (unsigned int i = 0; i < samples; ++i, ++dataS1DItr) {
        (*dataS1DItr) = -7 + i * (14.0/samples);
      }
      FloatM1D dataM1D(dataS1D);
      // Purposely not setting the waveform range to allow driver to promote to the hardware
      // force range (set with a Force() call).
      //VI.SetWaveformRange("ArbitraryWaveform", vfRange);
      VI.LoadWaveform("ArbitraryWaveform", dataM1D);
      CHECK_EQUAL(7.0, VI.GetWaveformRange("ArbitraryWaveform", pins));
      VI.SelectWaveform("ArbitraryWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
    }
    StringS1D outputWaveformNames = VI.GetWaveformNames(pin);
    for (int idx = 0; idx < 3; ++idx) {
	  std::string const waveformName(outputWaveformNames.AnyEqual(waveformNames[idx].c_str()) ? waveformNames[idx] : "Undefined");
      CHECK_EQUAL(waveformNames[idx], waveformName);
    }
    VI.DeleteAllWaveforms();

    //// Test the VIS Waveform routines with VI_FORCE_V - end

    //// Test the PAS Waveform routines with VI_FORCE_V - begin

    // Test Sine waveform in PAS mode
    // TBD: need to remove "if (!isSim())" when PAS is supported in simulator
    if (!isSim()) {
      VI.SetSource(pins, VI_SOURCE_PAS);
      CHECK_EQUAL(VI_SOURCE_PAS, VI.GetSource(pins));

      { // sine waveform
        double const amplitude(1.3);
        double const offset(1.4);
        double const freq(1000);
        double const phase(0.15);
        unsigned int const samples(16);
        double const vfRange(3.0);
        double const waveformSampleRate(freq * samples);
        VI.DefineSineWaveform("SineWaveform", pins, amplitude, offset, freq, phase, samples, VI_FORCE_V);
        CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
        CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("SineWaveform"));
        CHECK_EQUAL(amplitude, VI.GetSineWaveformAmplitude("SineWaveform"));
        CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform"));
        CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform"));
        CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform"));
        CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform"));
        VI.Force(pins, VI_FORCE_V, vForce, vfRange, iClamp);
        VI.SetWaveformRange("SineWaveform", vfRange);
        VI.LoadWaveform("SineWaveform");
        CHECK_EQUAL(vfRange, VI.GetWaveformRange("SineWaveform", pins));
        VI.SetWaveformLoopCount("SineWaveform", 0);
        CHECK_EQUAL(0, VI.GetWaveformLoopCount("SineWaveform"));
        CHECK_EQUAL(waveformSampleRate, VI.GetWaveformSampleRate("SineWaveform", pins));
      }

      { // ramp waveform
        double const startLevel(0.0);
        double const stopLevel(3.4);
        unsigned int const samples(16);
        double const vfRange(6.0); 
        double const waveformSampleRate(10000.0);
        VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
        CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
        CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
        CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform"));
        CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform"));
        CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform"));
        VI.Force(pins, VI_FORCE_V, vForce, vfRange, iClamp);
        // Purposely not setting the waveform range to allow driver to promote to the hardware
        // force range (set with a Force() call).
        //VI.SetWaveformRange("RampWaveform", vfRange);
        VI.LoadWaveform("RampWaveform");
        CHECK_EQUAL(stopLevel, VI.GetWaveformRange("RampWaveform", pins));
        VI.SetWaveformLoopCount("RampWaveform", 0);
        CHECK_EQUAL(0, VI.GetWaveformLoopCount("RampWaveform"));
        VI.SetWaveformSampleRate("RampWaveform", waveformSampleRate);
        CHECK_EQUAL(waveformSampleRate, VI.GetWaveformSampleRate("RampWaveform", pins));
      }

      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);

      VI.SelectWaveform("SineWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);

      VI.Force(pins, VI_FORCE_V, 0.0, 6.0, iClamp);

      VI.SelectWaveform("RampWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);

      VI.DeleteAllWaveforms();

      VI.SetSource(pins, VI_SOURCE_VIS);
      CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));
    }
  }
}
#endif

// Test the Compensation routines
#if Test_Compensation
TEST(Compensation)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { gangSize = 4 };
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);

    VI.SetDefaultBandwidth(pins);
    CHECK_EQUAL(DEFAULT_COMP_TYPE, VI.GetCompensationVType(pins));
    CHECK_EQUAL(DEFAULT_CLOAD, VI.GetCompensationVCload(pins));

    VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, CLOAD_50uF);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
    CHECK_EQUAL(CLOAD_50uF, VI.GetCompensationVCload(pins));

    VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, CLOAD_1uF);
    CHECK_EQUAL(VI_COMP_MIN_RISE_TIME, VI.GetCompensationVType(pins));
    CHECK_EQUAL(CLOAD_1uF, VI.GetCompensationVCload(pins));

    VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, CLOAD_50uF);
    CHECK_EQUAL(VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pins));
    CHECK_EQUAL(CLOAD_50uF, VI.GetCompensationVCload(pins));

    VI.SetDefaultBandwidth(pins);
    CHECK_EQUAL(DEFAULT_COMP_TYPE, VI.GetCompensationVType(pins));
    CHECK_EQUAL(DEFAULT_CLOAD, VI.GetCompensationVCload(pins));
  }
}
#endif

// Test the miscellaneous routines
#if Test_Miscellaneous
TEST(Miscellaneous)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { gangSize = 4 };
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};

  // test using UnsignedM
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);

    // Set with different values per pin and site

    VI.SetTimeout(0.001);
    CHECK_EQUAL(0.001, VI.GetTimeout());
    VI.Wait(pins);
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
    CHECK_EQUAL(DEFAULT_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
    CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
    VI.Gate(pins, VI_GATE_ON);
    VI.SetSource(pins, VI_SOURCE_PAS);
    CHECK_EQUAL(VI_SOURCE_PAS, VI.GetSource(pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
    VI.Gate(pins, VI_GATE_ON);
    VI.SetSource(pins, VI_SOURCE_VIS);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
    CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));

    // turn on the gate to allow forcing voltage/current
    VI.Gate(pins, VI_GATE_ON);

    // when the accuracy mode is set to low, all ForceI, ForceV, SetMeasureVRange should not change the accuracy mode
    VI.SetAccuracy(pins, VI_ACCURACY_LOW);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.ForceI(pins, 4e-6, 8e-6);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.ForceI(pins, 0.0);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.ForceV(pins, 1.0, 1.8);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.ForceV(pins, 2.0, 3.6);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.ForceV(pins, 4.0, 7.0);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.ForceV(pins, 0.0, DEFAULT_VRANGE);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.SetMeasureVRange(pins, 1.8);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.SetMeasureVRange(pins, 3.6);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.SetMeasureVRange(pins, 7.0);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.SetMeasureVRange(pins, DEFAULT_VRANGE);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));

    // when the accuracy mode is set to high, ForceI will change the accuracy mode to low
    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VI.ForceI(pins, 4e-6, 8e-6); // only support low accuracy in FI mode
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.ForceI(pins, DEFAULT_CURRENT, DEFAULT_IRANGE);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.ForceV(pins, 1.0, 1.8);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));

    // when the accuracy mode is set to high, all ForceV, SetMeasureVRange should not change the accuracy mode
    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VI.ForceV(pins, 2.0, 3.6);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VI.ForceV(pins, 4.0, 7.0);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VI.ForceV(pins, 0.0, DEFAULT_VRANGE);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VI.SetMeasureVRange(pins, 1.8);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VI.SetMeasureVRange(pins, 3.6);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VI.SetMeasureVRange(pins, 7.0);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VI.SetMeasureVRange(pins, DEFAULT_VRANGE);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

    // turn off the gate
    VI.Gate(pins, VI_GATE_OFF_LOZ);
  }
}
#endif

// Test the ripple routines
#if Test_Ripple
TEST(Ripple)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { gangSize = 4 };
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};

  // test using UnsignedM
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);

    // no-op for HDVI on ConnectRipple and DisconnectRipple
    VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);
    CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleMode(pins));

    VI.DisconnectRipple(pins);
    CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleMode(pins));
  }
}
#endif

// Use scope to look at waveforms since the external trigger is not supported yet
#if Test_WaveformWithScope
TEST(WaveformWithScope)
{
  // run both on simulator and tester
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { gangSize = 4 };
  const char* pinGroups[gangSize] = {"pinGroupOdd3", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

  // test using pinlist
  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

    double const iClamp(DEFAULT_ICLAMP * gangMultiplier);
    { // Test Sine waveform in VIS mode
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);
      VI.SetMeasureVRange(pins, 3.6);

      const double vfRange(3.6);
      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);
      TIME.Wait(0.001); // needed to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
#endif

      double const amplitude(2.7);
      double const offset(0.3);
      double const freq(1000);
      double const phase(0.15);
      unsigned int samples(16);
      VI.DefineSineWaveform("SineWaveform", pins, amplitude, offset, freq, phase, samples, VI_FORCE_V);
      CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("SineWaveform"));
      CHECK_EQUAL(amplitude, VI.GetSineWaveformAmplitude("SineWaveform"));
      CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform"));
      CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform"));
      CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform"));
      VI.SetWaveformRange("SineWaveform", vfRange);
      VI.LoadWaveform("SineWaveform");
      VI.SetWaveformLoopCount("SineWaveform", 0);
      CHECK_EQUAL(0, VI.GetWaveformLoopCount("SineWaveform"));
      VI.SelectWaveform("SineWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      VI.StopWaveform(pins);

      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);
      TIME.Wait(0.001); // need to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
#endif

      VI.DeleteWaveform("SineWaveform");
    
      VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(pins);
    }

    // Test Sine waveform in PAS mode
    // TBD: need to remove "if (!isSim())" when PAS is supported in simulator
    if (!isSim()) {
      VI.SetSource(pins, VI_SOURCE_PAS);
      CHECK_EQUAL(VI_SOURCE_PAS, VI.GetSource(pins));

      VI.Gate(pins, VI_GATE_OFF_LOZ);
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);

      const double vfRange(3.0);
      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);
      TIME.Wait(0.001); // needed to make rectangle waveform
#if 0 // need uncomment out for debugging waveform    
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.0, 3.0, iClamp);
      TIME.Wait(0.001);
#endif

      double const amplitude(1.3);
      double const offset(1.4);
      double const freq(1000);
      double const phase(0.15);
      unsigned int samples(16);
      VI.DefineSineWaveform("SineWaveform", pins, amplitude, offset, freq, phase, samples, VI_FORCE_V);
      CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("SineWaveform"));
      CHECK_EQUAL(amplitude, VI.GetSineWaveformAmplitude("SineWaveform"));
      CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform"));
      CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform"));
      CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform"));
      VI.SetWaveformRange("SineWaveform", vfRange);
      VI.LoadWaveform("SineWaveform");
      CHECK_EQUAL(vfRange, VI.GetWaveformRange("SineWaveform", pins));
      VI.SetWaveformLoopCount("SineWaveform", 0);
      CHECK_EQUAL(0, VI.GetWaveformLoopCount("SineWaveform"));
      VI.SelectWaveform("SineWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      VI.StopWaveform(pins);

      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);
      TIME.Wait(0.001); // needed to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
#endif

      VI.DeleteWaveform("SineWaveform");

      VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(pins);

      VI.SetSource(pins, VI_SOURCE_VIS);
      CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));
    }

    // Test Ramp waveform in VIS mode
    {
      VI.Gate(pins, VI_GATE_OFF_LOZ);
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);
      VI.SetMeasureVRange(pins, 3.6);

      const double vfRange(3.6);
      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);

      double const startLevel(1.0);
      double const stopLevel(2.6);
      unsigned int const samples(16);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
      CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform"));
      CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform"));
      VI.SetWaveformRange("RampWaveform", vfRange);
      VI.LoadWaveform("RampWaveform");
      CHECK_EQUAL(vfRange, VI.GetWaveformRange("RampWaveform", pins));
      VI.SetWaveformLoopCount("RampWaveform", 0);
      CHECK_EQUAL(0, VI.GetWaveformLoopCount("RampWaveform"));
      VI.SelectWaveform("RampWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      VI.StopWaveform(pins);

      VI.Force(pins, VI_FORCE_V, 0.1, 3.6, iClamp);
      TIME.Wait(0.001);

      VI.DeleteWaveform("RampWaveform");

      VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(pins);
    }

    // Test Ramp waveform in PAS mode
    // TBD: need to remove "if (!isSim())" when PAS is supported in simulator
    if (!isSim()) {
      VI.SetSource(pins, VI_SOURCE_PAS);
      CHECK_EQUAL(VI_SOURCE_PAS, VI.GetSource(pins));

      VI.Gate(pins, VI_GATE_OFF_LOZ);
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);

      const double vfRange(6.0);
      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);

      double const startLevel(0.0);
      double const stopLevel(3.4);
      unsigned int const samples(16);
      double const waveformSampleRate(10000.0);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
      CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform"));
      CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform"));
      VI.SetWaveformRange("RampWaveform", vfRange);
      VI.LoadWaveform("RampWaveform");
      CHECK_EQUAL(vfRange, VI.GetWaveformRange("RampWaveform", pins));
      VI.SetWaveformLoopCount("RampWaveform", 0);
      CHECK_EQUAL(0, VI.GetWaveformLoopCount("RampWaveform"));
      VI.SetWaveformSampleRate("RampWaveform", waveformSampleRate);
      CHECK_EQUAL(waveformSampleRate, VI.GetWaveformSampleRate("RampWaveform", pins));
      VI.SelectWaveform("RampWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      VI.StopWaveform(pins);

      VI.Force(pins, VI_FORCE_V, 0.05, 6.0, iClamp);

      VI.DeleteWaveform("RampWaveform");

      VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(pins);
    
      VI.SetSource(pins, VI_SOURCE_VIS);
      CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));
    }

    // Test Triangle waveform in VIS mode
    {
      VI.Gate(pins, VI_GATE_OFF_LOZ);
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);

      const double vfRange(3.6);
      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);

      double const startLevel(0.2);
      double const peakLevel(2.7);
      unsigned int const samples(16);
      VI.DefineTriangleWaveform ("TriangleWaveform", pins, startLevel, peakLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
      CHECK_EQUAL(startLevel, VI.GetTriangleWaveformStartLevel("TriangleWaveform"));
      CHECK_EQUAL(peakLevel, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("TriangleWaveform"));
      VI.SetWaveformRange("TriangleWaveform", vfRange);
      VI.LoadWaveform("TriangleWaveform");
      CHECK_EQUAL(vfRange, VI.GetWaveformRange("TriangleWaveform", pins));
      VI.SetWaveformLoopCount("TriangleWaveform", 0);
      CHECK_EQUAL(0, VI.GetWaveformLoopCount("TriangleWaveform"));
      VI.SelectWaveform("TriangleWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      VI.StopWaveform(pins);

      VI.Force(pins, VI_FORCE_V, 0.1, 3.6, iClamp);

      VI.DeleteWaveform("TriangleWaveform");

      VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(pins);
    }

    // Test Triangle waveform in PAS mode
    // TBD: need to remove "if (!isSim())" when PAS is supported in simulator
    if (!isSim()) {
      VI.SetSource(pins, VI_SOURCE_PAS);
      CHECK_EQUAL(VI_SOURCE_PAS, VI.GetSource(pins));

      VI.Gate(pins, VI_GATE_OFF_LOZ);
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);

      const double vfRange(6.0);
      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);

      double const startLevel(0.0);
      double const peakLevel(3.2);
      unsigned int const samples(16);
      double const waveformSampleRate(10000.0);
      VI.DefineTriangleWaveform ("TriangleWaveform", pins, startLevel, peakLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
      CHECK_EQUAL(startLevel, VI.GetTriangleWaveformStartLevel("TriangleWaveform"));
      CHECK_EQUAL(peakLevel, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("TriangleWaveform"));
      VI.SetWaveformRange("TriangleWaveform", vfRange);
      VI.LoadWaveform("TriangleWaveform");
      CHECK_EQUAL(vfRange, VI.GetWaveformRange("TriangleWaveform", pins));
      VI.SetWaveformLoopCount("TriangleWaveform", 0);
      CHECK_EQUAL(0, VI.GetWaveformLoopCount("TriangleWaveform"));
      VI.SetWaveformSampleRate("TriangleWaveform", waveformSampleRate);
      CHECK_EQUAL(waveformSampleRate, VI.GetWaveformSampleRate("TriangleWaveform", pins));
      VI.SelectWaveform("TriangleWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      VI.StopWaveform(pins);

      VI.Force(pins, VI_FORCE_V, 0.1, 6.0, iClamp);

      VI.DeleteWaveform("TriangleWaveform");

      VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(pins);

      VI.SetSource(pins, VI_SOURCE_VIS);
      CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));
    }

    // Test Arbitrary waveform in VIS mode
    {
      VI.Gate(pins, VI_GATE_OFF_LOZ);
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);
      VI.SetMeasureVRange(pins, 3.6);

      const double vfRange(3.6);
      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);
      TIME.Wait(0.001); // needed it to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
#endif

      VI.DefineWaveform ("ArbitraryWaveformVis", pins);
      CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("ArbitraryWaveformVis"));
      VI.SetWaveformRange("ArbitraryWaveformVis", vfRange);
      unsigned int const samples(16);
      FloatS1D dataS1D(samples);
      RWFloatS1DIter dataS1DItr(dataS1D.Begin());
      for (unsigned int i = 0; i < samples; ++i, ++dataS1DItr) {
        if (i == 0)
          (*dataS1DItr) = -1.0;
        else if (i == 1)
          (*dataS1DItr) = 2.0;
        else if (i == 14)
          (*dataS1DItr) = 0.0;
        else if (i == 15)
          (*dataS1DItr) = -2.0;
        else
          (*dataS1DItr) = -3 + i * (3.0/samples);
        //std::cout << "VIS data: " << (*dataS1DItr) << std::endl;
      }
      VI.LoadWaveform("ArbitraryWaveformVis", dataS1D);
      CHECK_EQUAL(vfRange, VI.GetWaveformRange("ArbitraryWaveformVis", pins));
      VI.SetWaveformLoopCount("ArbitraryWaveformVis", 0);
      CHECK_EQUAL(0, VI.GetWaveformLoopCount("ArbitraryWaveformVis"));

      VI.SelectWaveform("ArbitraryWaveformVis", pins, 1, 15);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      TIME.Wait(0.100);

      VI.StopWaveform(pins);

      TIME.Wait(0.005);

      VI.Force(pins, VI_FORCE_V, 0.0, vfRange, iClamp);
      TIME.Wait(0.001); // needed it to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.6, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
      //TIME.Wait(0.001);
#endif

      VI.DeleteWaveform("ArbitraryWaveformVis");

      VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(pins);
    }

    // Test Arbitrary waveform in PAS mode
    // TBD: need to remove "if (!isSim())" when PAS is supported in simulator
    if (!isSim()) {
      VI.SetSource(pins, VI_SOURCE_PAS);
      CHECK_EQUAL(VI_SOURCE_PAS, VI.GetSource(pins));

      VI.Gate(pins, VI_GATE_OFF_LOZ);
      VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(pins, VI_GATE_ON);

      unsigned int const samples(16);
      FloatS1D dataS1D(samples);
      RWFloatS1DIter dataS1DItr(dataS1D.Begin());
      for (unsigned int i = 0; i < samples; ++i, ++dataS1DItr) {
        if (i == 0)
          (*dataS1DItr) = 1.0;
        //else if (i == 15)
        //  (*dataS1DItr) = 0.0;
        else
          (*dataS1DItr) = i * (3.0/samples);
        //std::cout << "PAS data: " << (*dataS1DItr) << std::endl;
      }
      double const vfRange(3.0);
      double const waveformSampleRate(10000.0);

      VI.ForceV(pins, 0.0, vfRange);
      VI.DefineWaveform ("PasArbitraryWaveform", pins);
      CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("PasArbitraryWaveform"));
      VI.SetWaveformRange("PasArbitraryWaveform", vfRange);

      VI.LoadWaveform("PasArbitraryWaveform", dataS1D);
      CHECK_EQUAL(vfRange, VI.GetWaveformRange("PasArbitraryWaveform", pins));
      VI.SetWaveformLoopCount("PasArbitraryWaveform", 0);
      CHECK_EQUAL(0, VI.GetWaveformLoopCount("PasArbitraryWaveform"));
      VI.SetWaveformSampleRate("PasArbitraryWaveform", waveformSampleRate);
      CHECK_EQUAL(waveformSampleRate, VI.GetWaveformSampleRate("PasArbitraryWaveform", pins));

      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001); // needed it to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.0, 3.0, iClamp);
      TIME.Wait(0.001);
#endif

      VI.SelectWaveform("PasArbitraryWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      VI.StopWaveform(pins);

      TIME.Wait(0.005);

      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001); // needed to make rectangle waveform
#if 0 // need uncomment out for debugging waveform
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 2.5, 3.0, iClamp);
      TIME.Wait(0.001);
      VI.Force(pins, VI_FORCE_V, 0.0, 3.0, iClamp);
      TIME.Wait(0.001);
#endif
    
      VI.DeleteWaveform("PasArbitraryWaveform");

      VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(pins);

      VI.SetSource(pins, VI_SOURCE_VIS);
      CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));
    }
  }
}
#endif

// Use scope to look at waveforms since the external trigger is not supported yet
#if Test_PasWaveformWithOddEvenChannelsAcrossSites
TEST(PasWaveformWithOddEvenChannelsAcrossSites)
{
  if (!isSim()) {

    TestMsg tm(__PRETTY_FUNCTION__);
    SiteIter siteItr = ActiveSites.Begin();
    int startSite(*siteItr);      

    PinML const pins("pinGroupAll3");
    VI.SetSource(pins, VI_SOURCE_PAS);

    FloatM1D vForce(pins.GetNumPins());
    vForce[(SITE)(startSite)] = 0.0;
    vForce[(SITE)(startSite+1)] = 0.0;
    FloatM1D vfRange(pins.GetNumPins());
    vfRange[(SITE)(startSite)] = 3.0;
    vfRange[(SITE)(startSite+1)] = 6.0;
    FloatM1D ifClamp(pins.GetNumPins());
    ifClamp[(SITE)(startSite)] = DEFAULT_ICLAMP;
    ifClamp[(SITE)(startSite+1)] = DEFAULT_ICLAMP;
    FloatM waveformRange;
    waveformRange[(SITE)(startSite)] = 3.0; // must be the same as vfRange[(SITE)(startSite)]
    waveformRange[(SITE)(startSite+1)] = 6.0; // must be the same as vfRange[(SITE)(startSite+1)]

    VI.Force(pins, VI_FORCE_V, vForce, vfRange, ifClamp);

    double const amplitude(1.3);
    double const offset(1.4);
    double const freq(1000);
    double const phase(0.15);
    unsigned int samples(16);
    VI.DefineSineWaveform("SineWaveform", pins, amplitude, offset, freq, phase, samples, VI_FORCE_V);
    CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
    CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("SineWaveform"));
    CHECK_EQUAL(amplitude, VI.GetSineWaveformAmplitude("SineWaveform"));
    CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform"));
    CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform"));
    CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform"));
    CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform"));
    VI.SetWaveformRange("SineWaveform", waveformRange);
    VI.LoadWaveform("SineWaveform");
    CHECK_EQUAL(waveformRange, VI.GetWaveformRange("SineWaveform", pins));
    VI.SetWaveformLoopCount("SineWaveform", 0);
    CHECK_EQUAL(0, VI.GetWaveformLoopCount("SineWaveform"));
    VI.SelectWaveform("SineWaveform", pins);
    VI.PrepareWaveform();
    VI.StartWaveform(pins);

    VI.StopWaveform(pins);

    VI.Force(pins, VI_FORCE_V, 0.0, 3.0, DEFAULT_ICLAMP);

    VI.DeleteWaveform("SineWaveform");

    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);

    VI.SetSource(pins, VI_SOURCE_VIS);
    CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));
  }
}
#endif

// Site sequencing test 
#if Test_VFIMSiteSequence
TEST(VFIMSiteSequence)
{
  if (isSim())
  	return;

  TestMsg tm(__PRETTY_FUNCTION__);

  enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, gangSize = 4 };
  double vForces[vforceSize]  =           { 3.4,   6.8   };
  double vfRanges[vforceSize] =           { 3.6,   7.0   }; // use the same range for non-gang and gang
  double imRanges[vforceSize] =           { 0.001, 0.008 };
  double imRangesChange[vforceSize] =     { 0.008, 0.008 };

  double vGangForces[vforceSize]  =       { 2.0,   3.8   };
  double imGangRanges[vforceSize] =       { 0.128, 0.256 };
  double imGangRangesChange[vforceSize] = { 0.256, 0.256 };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  const char* pinGroups[gangSize] = {"pinGroupOdd3", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
  double const resistorVals[gangSize] = {3920.0, 8.0, 4.0, 2.0};

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  // test using pinlist
  Sites saved_sites = ActiveSites; 
  int gangIdx = 3;
  for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
  {
    RunTime.SetActiveSites (*siter);
    PinML const pins("pin14dupe");
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
    double const resistorVal(resistorVals[gangIdx]);

    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(pins.GetNumPins());
    utlVoidM2D = UTL_VOID;
    FloatM1D Results;
    FloatM FloatMResults;
    UnsignedM1D UnsignedResults;
  
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);

    VI.InitializeMeasure(pins);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      VI.SetMeasureMethod(measMethods[methodIdx]);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        // Clamp/Force setup
        double const vForce(gangIdx == 0 ? vForces[forceIdx] : vGangForces[forceIdx]);
        double const iClamp((gangIdx == 0 ? imRanges[forceIdx] : imGangRanges[forceIdx]) * gangMultiplier);
        VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], iClamp);
        double const expectedVal(isSim() ? 0.0 : (vForce/resistorVal));
        double const resolution(expectedVal * 0.1); // 10% of expected value
      
        for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            double const imRange((gangIdx == 0 ? imRanges[forceIdx] : imGangRanges[forceIdx]) * gangMultiplier);
            double const imRangeChange((gangIdx == 0 ? imRangesChange[forceIdx] : imGangRangesChange[forceIdx]) * gangMultiplier);
            // start measure
            VI.StartMeasure(
              pins,
              VI_MEASURE_I,
              measModes[modeIdx],
              imRange,
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(false, VI.Wait(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // start atomic measure
            VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolution);
            }
            else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // change measure range
            VI.SetMeasureIRange(pins, imRangeChange);
            CHECK_EQUAL(imRangeChange, VI.GetMeasureIRange(pins));

            // change measure samples
            VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureIAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              FloatM2D M2DResults;
              VI.MeasureISamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults , resolution);
            }
          }
        }
      }
    }
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
  } 
  RunTime.SetActiveSites (saved_sites);    
}
#endif

#if Test_PasWaveformOddEvenChans
TEST(PasWaveformOddEvenChans)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  FloatS Amplitude = 2.0;
  FloatS Offset = 0.0;
  FloatM Frequency = 10000; //10KHz;
  FloatM Phase = 0;
  IntS Samples = 500;
  FloatM1D Measurements;
  FloatM Simvalue = 0;
  FloatS Timeout = 5.0;
  FloatM Voh = 1.0;
  FloatM Vol = 1.0;
  FloatM SampleRate = 1000.0; //1KHz;

  FloatS1D MyWaveform(Samples) ;
  for (IntS i = 0;i<Samples;++i) {
    if (float(i)/2.0 == float(round(float(i)/2.0))) {
      MyWaveform[i] = Offset;
    } else {           
      MyWaveform[i] = Offset + Amplitude;
    }
  }

  enum {groupSize = 3};
  const char* pinGroups[groupSize] =         {"pin5", "pin6", "pin7"};
  const unsigned int site1Chans[groupSize] = {8,      9,      12};
  const unsigned int site2Chans[groupSize] = {10,     11,     13};
  for (int groupIdx = 0; groupIdx < groupSize; ++groupIdx) {
    PinML const pins(pinGroups[groupIdx]);
    double const vfRange(6.0);

    VI.Initialize(pins);
    VI.SetSource(pins, VI_SOURCE_PAS);
    VI.ForceV(pins, 0.0, vfRange);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate(pins, VI_GATE_ON);

    TIME.Wait(0.005);

    VI.DefineWaveform("MyWaveform", pins);

    VI.SetWaveformSampleRate("MyWaveform", SampleRate);
    VI.SetWaveformRange("MyWaveform", vfRange);
    
    VI.SetWaveformLoopCount("MyWaveform", 0);

    VI.LoadWaveform("MyWaveform",MyWaveform);
    VI.SelectWaveform("MyWaveform", pins);
    VI.PrepareWaveform();

    if (isWaitHold()) {
      std::cout << "Scope on channels: (" << site1Chans[groupIdx] 
        << ", " << site2Chans[groupIdx]
        << "), and hit Next Breakpoint" << std::endl; 
      Breakpoint("Scope");
    }

    VI.StartWaveform(pins);
    if (isWaitHold()) {
      std::cout << "Hit Next Breakpoint to continue" << std::endl;
      Breakpoint("Scope");
    }
    VI.StopWaveform(pins);

    if (isWaitHold()) {
      std::cout << "Hit Next Breakpoint to restart waveform" << std::endl; 
      Breakpoint("Scope");
    }

    VI.StartWaveform(pins);
    if (isWaitHold()) {
      std::cout << "Hit Next Breakpoint to continue" << std::endl;
      Breakpoint("Scope");
    }
    VI.StopWaveform(pins);

    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);

    VI.DeleteAllWaveforms();
    VI.SetSource(pins, VI_SOURCE_VIS);
  }
}
#endif

#if Test_MeasureVIAveragePTE
TEST(MeasureVIAveragePTE)
{
  TestMsg tm(__PRETTY_FUNCTION__);

#ifdef REPORT_TEST_TIME
//  PinML pinsUsed = "pin7+pin8";
//  VI.Initialize(pinsUsed);

  double elapsedTime(0.0);
  TIME.StartTimer();
#endif

  double const force(1.8);
  double const resistor(3920.0);
  double const expectedVal(isSim() ? 0.0 : (force/resistor));
  double const resolution(expectedVal * 0.1); // 10% of expected value
  
  PinML pins = "pin7";
  VI.Connect( pins, VI_TO_DUT, VI_MODE_REMOTE );
  VI.ForceI( pins, -400e-6 );
  VI.SetClampsV( pins, 2.0, -1.0 );
  VI.SetMeasureVRange( pins, 2.0 );
  VI.Gate( pins, VI_GATE_ON );    
  VI.SetMeasureDelay( pins, FloatM(UTL_VOID) );
  // ~~~~~~~~~~~~~~~~~~~~~~
  VI.SetMeasureSamples( pins, 10 ); // ...OR... COMMENT THIS LINE TO FIX
  // ~~~~~~~~~~~~~~~~~~~~~~

  VI.SetMeasureMethod( MEASURE_PARALLEL );
  TIME.Wait(5e-3);
  FloatM1D Meas(2);
  VI.MeasureVAverage( pins, Meas, FloatM(0.0));

  pins = "pin7+pin8";
  VI.Gate( pins, VI_GATE_OFF_LOZ );

  // ~~~~~~~~~~~~~~~~~~~~~~
  VI.ForceV( pins, 0.0 ); // ...OR... COMMENT THIS LINE TO FIX
  // ~~~~~~~~~~~~~~~~~~~~~~

  VI.SetMeasureIRange( pins, 1e-3);
  VI.SetClampsI( pins, 50e-3 ); 
  VI.Connect( pins, VI_TO_DUT, VI_MODE_REMOTE );
  VI.ForceV(pins, force, force);
  VI.Gate( pins, VI_GATE_ON );

  TIME.Wait(1e-3);
  pins = "pin7+pin8";
  // ~~~~~~~~~~~~~~~~~~~~~~
  //VI.SetMeasureSamples( "pin2", 10 ); // ...OR... UNCOMMENT THIS LINE TO FIX
  // ~~~~~~~~~~~~~~~~~~~~~~
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM1D Measures;
  VI.MeasureIAverage( pins, Measures, utlVoidM1D );
  CHECK_CLOSE(expectedVal, Measures, resolution);

#ifdef REPORT_TEST_TIME
  elapsedTime = TIME.StopTimer();
  std::cout << "Test time for MeasureVIAveragePTE:\t" << elapsedTime << std::endl;
  MeasureVIAverageOldTime = elapsedTime - (5e-3 + 1e-3);  // exclude user wait times
#endif
#ifdef REPORT_MEASUREMENT_RESULT
  if ( !isSim() ) {
      std::cout << "=>  MeasureVAverage(pin7) = " << Meas << std::endl;
      std::cout << "=>  MeasureIAverage(pin7+pin8) = " << Measures << std::endl;
  }
#endif
}
#endif

#if Test_IFIM_SPR162568
TEST(IFIM_SPR162568)
{
  TestMsg tm(__PRETTY_FUNCTION__);

#ifdef REPORT_TEST_TIME
// This test depends on residual values from preceding tests
//  PinML pinsUsed = "pin5+pin6+pin9+pin10";
//  VI.Initialize(pinsUsed);

  double elapsedTime(0.0);
  TIME.StartTimer();
#endif

  double const resistance(392.0);
  double const iforce(10e-3);
  double const ifrange(128e-3);
  double const vmrange(7.0);
  double const expect(iforce * resistance);

  FloatM result;
  PinML nongangPins("pin5 + pin6");
  PinM measPin("pin5");
  
  PinML gangPins("pin9 + pin10");
  VI.ClearMeasurements(gangPins);
    
  VI.Connect(nongangPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(nongangPins, VI_GATE_ON);
  VI.ForceI(nongangPins, iforce, ifrange);
    
  TIME.Wait(500e-3);    
  VI.ClearMeasurements(nongangPins);
  VI.StartMeasure(nongangPins, VI_MEASURE_V, VI_MEASURE_AVERAGE,  vmrange, 32, 10e-6);

  VI.ReadMeasureAverage(measPin, result, expect);
#if 0
  cout << "*********************************\n";
  cout << "result[" << (SITE)(startSite) << "] = " << result[(SITE)(startSite)]
       << ", result[" << (SITE)(startSite+1) << "] = " << result[(SITE)(startSite+1)] << std::endl;
  cout << "*********************************\n";     
#endif
  CHECK_CLOSE(expect, result, 0.15 * expect); // 15 % of expect
    
  VI.Disconnect(nongangPins);

#ifdef REPORT_TEST_TIME
  elapsedTime = TIME.StopTimer();
  std::cout << "Test time for IFIM_SPR162568:\t" << elapsedTime << std::endl;
  FIMIOldTime = elapsedTime - 500e-3;  // exclude user wait time
#endif
#ifdef REPORT_MEASUREMENT_RESULT
  if ( !isSim() ) {
      std::cout << "=>  MeasureVAverage(pin5) = " << result << std::endl;
  }
#endif
}
#endif

#if Test_IFVM_SPR161696
TEST(IFVM_SPR161696)
{
  TestMsg tm(__PRETTY_FUNCTION__);

#ifdef REPORT_TEST_TIME
  double elapsedTime(0.0);
  TIME.StartTimer();
#endif

  PinM singlePin("pin1");
  PinM gang2Pin("pin9");
  PinM gang4Pin("pin11");
  PinM gang8Pin("pin13");
  PinML pins("pin1+pin9+pin11+pin13");
  PinML gangPins(gang2Pin+gang4Pin+gang8Pin);
  int const numTests(3);
  int const measSamples(1000);

  FloatM singleMeas;
#if !defined(REPORT_MEASUREMENT_RESULT)
  FloatM gangMeas;
#else
  FloatM gang2Meas;
  FloatM gang4Meas;
  FloatM gang8Meas;
#endif
  FloatM simVal(-1.0);
  double singleTime(0.0);
  double gangTime(0.0);

  VI.Initialize(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);
  VI.Force(pins, VI_FORCE_V, 0.0, 7.0, 16e-3, 2.5e-3, -2.5e-3, UTL_VOID);
  VI.Force(gangPins, VI_FORCE_V, 0.0, 7.0, 200e-3, 2.5e-3, -2.5e-3, UTL_VOID);
    
  VI.Connect(pins,VI_TO_DUT,VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetSamplesAverageCount(pins, 1);
  VI.SetMeasureSamples(pins, measSamples);

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Force(pins, VI_FORCE_I, 100e-3, 256e-3, 7.0, 2.0, -2.0, UTL_VOID); 
  VI.Force(gangPins,VI_FORCE_I, 200e-3, 200e-3, 7.0, 2.0, -2.0, UTL_VOID);
  VI.Gate(pins, VI_GATE_ON);
   
#ifndef REPORT_TEST_TIME
  TIME.StartTimer();
#endif
  VI.MeasureVAverage(singlePin, singleMeas, simVal);
#ifndef REPORT_TEST_TIME
  singleTime = TIME.StopTimer();
#endif
  double const resolution(singleTime * 0.3); // 30% of expected value
  //std::cout << "resolution=" << resolution << std::endl;
  
  //printf("\nTest time for VI.MeasureVAverage of single chan:: \t%f\n",  singleTime);

#ifndef REPORT_TEST_TIME
  TIME.StartTimer();
#endif
#if !defined(REPORT_MEASUREMENT_RESULT)
  VI.MeasureVAverage(gang2Pin, gangMeas, simVal);
#else
  VI.MeasureVAverage(gang2Pin, gang2Meas, simVal);
#endif
#ifndef REPORT_TEST_TIME
  gangTime = TIME.StopTimer();
#endif
    
  //printf("\nTest time for VI.MeasureVAverage of ganged 2 chans: \t%f", gangTime);    
  //printf("\n================================================================\n\n" );
  if (!isSim())
    CHECK_CLOSE(singleTime, gangTime, resolution);

#ifndef REPORT_TEST_TIME
  TIME.StartTimer();
#endif
#if !defined(REPORT_MEASUREMENT_RESULT)
  VI.MeasureVAverage(gang4Pin, gangMeas, simVal);
#else
  VI.MeasureVAverage(gang4Pin, gang4Meas, simVal);
#endif
#ifndef REPORT_TEST_TIME
  gangTime = TIME.StopTimer();
#endif
    
  //printf("\nTest time for VI.MeasureVAverage of ganged 4 chans: \t%f", gangTime);    
  //printf("\n================================================================\n\n" );
  if (!isSim())
    CHECK_CLOSE(singleTime, gangTime, resolution);

#ifndef REPORT_TEST_TIME
  TIME.StartTimer();
#endif
#if !defined(REPORT_MEASUREMENT_RESULT)
  VI.MeasureVAverage(gang8Pin, gangMeas, simVal);
#else
  VI.MeasureVAverage(gang8Pin, gang8Meas, simVal);
#endif
#ifndef REPORT_TEST_TIME
  gangTime = TIME.StopTimer();
#endif
    
  //printf("\nTest time for VI.MeasureVAverage of ganged 8 chans: \t%f", gangTime);    
  //printf("\n================================================================\n\n" );
  if (!isSim())
    CHECK_CLOSE(singleTime, gangTime, resolution);

  VI.Force(pins, VI_FORCE_V, 0.0, 7.0, 16e-3, 2.5e-3, -2.5e-3, UTL_VOID);
  VI.Force(gangPins, VI_FORCE_V, 0.0, 7.0, 200e-3, 2.5e-3, -2.5e-3, UTL_VOID);

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);

#ifdef REPORT_TEST_TIME
  elapsedTime = TIME.StopTimer();
  std::cout << "Test time for IFVM_SPR161696:\t" << elapsedTime << std::endl;
  FIMVOldTime = elapsedTime;
#endif
#ifdef REPORT_MEASUREMENT_RESULT
  if ( !isSim() ) {
      std::cout << "=>  MeasureVAverage(singlePin) = " << singleMeas << std::endl;
      std::cout << "=>  MeasureVAverage(gang2Pin)  = " << gang2Meas << std::endl;
      std::cout << "=>  MeasureVAverage(gang4Pin)  = " << gang4Meas << std::endl;
      std::cout << "=>  MeasureVAverage(gang8Pin)  = " << gang8Meas << std::endl;
  }
#endif
}
#endif

#if Test_VCLAMP_SPR165821
TEST(VCLAMP_SPR165821)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { vClampSize = 7 };
  double vClampMaxs[vClampSize] = {  6.0, 6.0,  2.0,  2.0,  2.0,  2.0,  2.0 };
  double vClampMins[vClampSize] = { -6.0, 0.0, -2.0, -3.0, -4.0, -5.0, -6.0 };

  PinML pins("pinGroupAll3");
  double const iForce(1e-3);
  double const iRange(8e-3);
  double const vRange(6.0);
  double const samples(10);
  double const resistance(3920.0);
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;

  VI.SetSamplesAverageCount(pins, samples);
  VI.SetMeasureSamples(pins, samples);
  VI.SetMeasureVRange(pins, vRange);

  for (int idx = 0; idx < vClampSize; ++idx) {
    double const vClampMax(vClampMaxs[idx]);
    double const vClampMin(vClampMins[idx]);
    double expect(0.0);
    double resolution(0.0);
    if (vClampMax > iForce * resistance) {
      expect = iForce * resistance;
    } else {
      expect = (vClampMax*0.8 + vClampMax*1.1) / 2;
    }
    resolution = expect * 0.30; // 30% of the expected value since clamp voltage is not accurate
    VI.Force(pins, VI_FORCE_I, iForce, iRange, vRange, vClampMax, vClampMin, UTL_VOID);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins , VI_GATE_ON);
    TIME.Wait(0.200);

    FloatM1D vMeas;
    VI.MeasureVAverage(pins, vMeas, expect);
    VI.ForceI(pins, 0.0);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
#if 0 // for debug
    int numPins(pins.GetNumPins());
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expect
        << ", resolution = " << resolution
        << ", S1 meas = " <<  vMeas[(SITE)(startSite)][i] 
        << ", S2 meas = " <<  vMeas[(SITE)(startSite+1)][i]
        << ", iForce = " << iForce
        << ", res = " << resistance
        << ", iRange = " << iRange
        << ", vRange = " << vRange
        << ", vClampMin = " << vClampMin
        << ", vClampMax = " << vClampMax
        << std::endl;
    }
#endif
    CHECK_CLOSE(expect, vMeas, resolution);
  }
  VI.ForceV(pins, 0.0);
}
#endif

#if Test_SYSConnectHDVItoDVM
TEST(SYSConnectHDVItoDVM)
{
	// run on tester
	if (isSim())
		return;

	if (!isPHX)
		return;

	TestMsg tm(__PRETTY_FUNCTION__);

	printf ("\n--- VI connect to DVM using SYS.Connect API ...\n");

	PinML Pin1 ("pin1");
	CHECK(Pin1.Valid());

	PinM dvmPin ("dvmPin");
	CHECK(dvmPin.Valid());

	VIConnectPathM1D connect_path;
	VIConnectModeM1D connect_mode;
	ConnectStateM1D connect_state;
	FloatS forceVal;
	FloatM simVal, measuredVal;

	VI.Initialize (Pin1);

	// making sure to disconnect from the DUT
	// do not want to fry anything out at DUT
	VI.Disconnect(Pin1);

	// Configure DMM
	DMM.Initialize        (dvmPin);
	DMM.SetMeasureMode    (dvmPin, DMM_MODE_MEASURE_V);
	DMM.SetMeasureSamples (dvmPin, 5); // 10

	CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(Pin1));
	VI.Force(Pin1, VI_FORCE_V, 0.0, 1.8, 0.2, -0.2);
	VI.SetMeasureVRange(Pin1, 1.8);
	VI.Gate (Pin1, VI_GATE_ON);

	double testVal[] = { 5.0, 4.0, 3.0, 2.0, 0.31415926, 1.0 };

	Sites saved_sites = ActiveSites;
	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
	{
		RunTime.SetActiveSites (*siter);
//		std::cout << "  Site = " << *siter << std::endl;

		// connect hdvi and dvm via cal bus
		SYS.Connect(Pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
		          dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
		TIME.Wait(0.1);

		connect_path = VI.GetConnectPath (Pin1);
		CHECK_EQUAL(VI_TO_ABUS, connect_path);
		connect_mode = VI.GetConnectMode (Pin1);
		CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
		connect_state = SYS.GetConnectState(Pin1);
		CHECK_EQUAL(CONNECT_ON, connect_state);

		for (int idx = 0; idx <= 5; idx++)
		{
			forceVal = testVal[idx];
			VI.ForceV (Pin1, forceVal, 6.0);
			TIME.Wait(0.1);
			simVal = forceVal;
			measuredVal = 0.0;

			// Measure with range 5.0V
			DMM.Measure (dvmPin, FloatS(5.0), FloatS(0.0001), measuredVal, simVal);
			CHECK_CLOSE (simVal, measuredVal, simVal*0.03);
//			IO.Print (IO.Stdout, "  V Exp: %10.6f V, Meas: %10.6f V\n", simVal, measuredVal);
		}

		SYS.Disconnect(Pin1, dvmPin);
		connect_path = VI.GetConnectPath (Pin1);
		CHECK_EQUAL(VI_DISCONNECTED, connect_path);
		connect_mode = VI.GetConnectDZMode (Pin1);
		CHECK_EQUAL(VI_MODE_REMOTE, connect_mode);
		connect_state = SYS.GetConnectState(Pin1);
		CHECK_EQUAL(CONNECT_OFF, connect_state);

		TIME.Wait(0.01);

		// Measure after disconnect
//		DMM.Measure (dvmPin, FloatS(5.0), FloatS(0.0001), measuredVal, 0.0);
//		CHECK_CLOSE (0.0, measuredVal, 0.3);
	}
	RunTime.SetActiveSites (saved_sites);
	VI.Gate (Pin1, VI_GATE_OFF_LOZ);
	VI.Disconnect(Pin1);
}
#endif

#if Test_ConnectState_SPR169204
TEST(ConnectState_SPR169204)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  enum { gangSize = 4 };
  const char* pinGroups[gangSize] = {"pinGroupAll2", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};

  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);
    unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

    // connect 
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));

    // should be disconnected after sot since no options.cfg file in the directory
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));

    // disconnect
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));

    // connect 
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));

    // should be disconnected after eot since no options.cfg in the directory
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));

    // disconnect
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));

    // should be disconnected after eot since the previous state was disconnected
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  }
}
#endif

#if Test_CFM_NegativeTests
// Test CFM things that were not tested in the DCTEST Generic layer unit test
TEST(CFM_NegativeTests)
{
    // run if EUT in simulation
    if ( !LtxSoftwareUnitTest || !isSim() ) {
        return;
    }

    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    enum { groupCount = 4 };
    PinML supportedPins("pin1 + pinGroupGangBy2 + pinGroupGangBy4 + pinGroupGangBy8");
    PinML unsupportedPin("P30");
    PinML constrainedPin("pinConstrained");

    double forceVal(0.0);
    double forceRange(0.0);
    double clampMaxVal(0.0);
    double clampMinVal(0.0);
    VI_MEASURE_TYPE measType(VI_MEASURE_I);
    double measRange(0.0);
    unsigned samples(1);
    double settlingDelay(0.0);
    VI_CONNECT_SEQUENCE sequence(VI_CONNECT_AND_DISCONNECT);
    FloatM1D result;
    FloatM   simVal(UTL_VOID);

    double const vLsb(4.0 / 65535.0);
    double const iLsb(8.0e-3 * (vLsb / 2.0));

    // Invalid context: Not supported in a bus sequence
    // - expect 1 error message per active site
    SEQ.DeleteAll();
    SEQ.BeginRecording("DCTEST_CFM_Seq_NegTest");
    {
        DCTEST.Measure(supportedPins[0], VI_FORCE_V, forceVal, forceRange, clampMaxVal, clampMinVal,
                       measType, measRange, samples, settlingDelay, sequence, result, simVal);
    }
    SEQ.EndRecording();
    SEQ.DeleteAll();

    VI.SetSource(supportedPins, VI_SOURCE_PAS);  // No error expected for this line
    // Invalid context: Not supported for pins in PAS mode
    // - expect 1 error message per pin
    DCTEST.Measure(supportedPins[0], VI_FORCE_V, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);
    VI.SetSource(supportedPins, VI_SOURCE_VIS);  // No error expected for this line

    // Invalid parameter: vForce < Min
    // - expect 1 error message
    double fMin(MIN_VOLTAGE - vLsb);
    DCTEST.Measure(supportedPins[0], VI_FORCE_V, fMin, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid parameter: Max < vForce
    // - expect 1 error message
    double fMax(MAX_VOLTAGE + vLsb);
    DCTEST.Measure(supportedPins[0], VI_FORCE_V, fMax, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid parameter: vRange < Min
    // - expect 1 error message
    DCTEST.Measure(supportedPins[0], VI_FORCE_V, forceVal, fMin, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid parameter: Max < vRange
    // - expect 1 error message
    DCTEST.Measure(supportedPins[0], VI_FORCE_V, forceVal, fMax, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid parameter: Promoted_vRange < vForce
    // - expect 1 error message
    double frange(1.8);
    double fval(frange + vLsb);
    DCTEST.Measure(supportedPins[0], VI_FORCE_V, fval, frange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid parameter: vRange < vForce
    // - expect 1 error message
    frange = 1.7;
    fval = frange + (vLsb * 2.0);
    DCTEST.Measure(supportedPins[0], VI_FORCE_V, fval, frange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid parameter: iClampMax < iClampMin
    // - expect 1 error message
    DCTEST.Measure(supportedPins[0], VI_FORCE_V, forceVal, forceRange, clampMaxVal, iLsb,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid FVMV parameter: fRange < mRange
    // - expect 1 error message
    frange = 1.9;
    double mrange(frange * 2.5);
    DCTEST.Measure(supportedPins[0], VI_FORCE_V, forceVal, frange, clampMaxVal, clampMinVal,
            VI_MEASURE_V, mrange, samples, settlingDelay, sequence, result, simVal);

    // Invalid FIMI parameter: fRange < mRange
    // - expect 1 error message
    frange = 5.0e-3;
    mrange = frange * 2.5;
    DCTEST.Measure(supportedPins[0], VI_FORCE_I, forceVal, frange, clampMaxVal, clampMinVal,
            measType, mrange, samples, settlingDelay, sequence, result, simVal);

    // Invalid FIMV parameter: Max < mRange
    // - expect 1 error message
    DCTEST.Measure(supportedPins[0], VI_FORCE_I, forceVal, forceRange, clampMaxVal, clampMinVal,
            VI_MEASURE_V, fMax, samples, settlingDelay, sequence, result, simVal);

    ///// Now test verification of remaining FI related values

    // Invalid parameter: Promoted_iRange < iForce (for unganged pin)
    // Invalid parameter: iRange < iForce (for ganged pins)
    // - expect 1 error message per pin
    frange = 8.0e-3;
    fval = frange + iLsb;
    for ( int i(0); i < groupCount; ++i )
        DCTEST.Measure(supportedPins[i], VI_FORCE_I, fval, frange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid parameter: vClampMax < vClampMin
    // - expect 1 error message per pin
    DCTEST.Measure(supportedPins[0], VI_FORCE_I, forceVal, forceRange, clampMaxVal, vLsb,
             measType, measRange, samples, settlingDelay, sequence, result, simVal);

#if 0  // Enable this test and update .err files once fetching of pin type constraints works correctly for EUT's SPR163549
    // Invalid parameter: ForceV exceeds pin type voltage constraint
    // - expect 1 error message
    fval = 1.6;
    frange = 1.7;
    DCTEST.Measure(constrainedPin, VI_FORCE_V, fval, frange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid parameter: ForceI exceeds pin type current constraint
    // - expect 1 error message
    fval = 0.2;
    frange = 0.256;
    DCTEST.Measure(constrainedPin, VI_FORCE_I, fval, frange, clampMaxVal, clampMinVal,
            VI_MEASURE_V, measRange, samples, settlingDelay, sequence, result, simVal);
#endif
}
#endif

#if Test_CFM_EUT
TEST(CFM_EUT)
{
    // run if EUT in simulation
    if ( !LtxSoftwareUnitTest || !isSim() ) {
        return;
    }

    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    enum { numPinGroups = 4 };  // pin1 is unganged; remaining are self-descriptive
    const char* pinGroups[numPinGroups] = { "pin1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8" };
    PinML supportedPins("pin1 + pinGroupGangBy2 + pinGroupGangBy4 + pinGroupGangBy8");

    VI_FORCE_TYPE forceType(VI_FORCE_V);
    double forceVal(0.0);
    double forceRange(0.0);
    double clampMaxVal(0.0);
    double clampMinVal(0.0);
    VI_MEASURE_TYPE measType(VI_MEASURE_I);
    double measRange(0.0);
    double measRangeIganged(0.010);
    unsigned samples(1);
    double settlingDelay(0.0);
    VI_CONNECT_SEQUENCE sequence(VI_CONNECT_AND_DISCONNECT);
    FloatM1D result;
    FloatM   simVal(UTL_VOID);

    VI.Initialize(supportedPins);

    // The following call should result in:
    // No broadcast scenario (full serialization style of execution)
    DCTEST.Measure(supportedPins, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRangeIganged, samples, settlingDelay, sequence, result, simVal);
    
    DCTEST.Measure(supportedPins, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            VI_MEASURE_V, measRangeIganged, samples, settlingDelay, sequence, result, simVal);//Add this to cover the VI_MEASURE_V case
    
    VI.Initialize(supportedPins);
    Sites saved_sites = ActiveSites;
    SiteIter siteItr = ActiveSites.Begin();
    int startSite(*siteItr);      

    for ( int idx(0); idx < numPinGroups; ++idx ) {
      PinML const pin(pinGroups[idx]);

      // The following call should result in
      // broadcast style (parallel style of execution) for each pinGroup index
      DCTEST.Measure(pin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
              measType, measRange, samples, settlingDelay, sequence, result, simVal);

      RunTime.SetActiveSites ((SITE)(startSite+1));  // UTL_SiteInfo::GetFirstActiveSite()
      VI.Gate(pin, VI_GATE_OFF_LOZ);
      RunTime.SetActiveSites (saved_sites);

      // The following call should result in
      // broadcast style (parallel style of execution) for each pinGroup index
      DCTEST.Measure(pin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
              measType, measRange, samples, settlingDelay, sequence, result, simVal);
    }

    VI.Initialize(supportedPins);
}
#endif

#if Test_CFM_Benchmark_Setup
TEST(CFM_Benchmark_Setup)
{
    if (!isPHX)
        return;

    // run in simulation and on tester
    TestMsg tm(__PRETTY_FUNCTION__);

    char const driverName[] = "hdvi";
    dvrMgr->GetDriver(driverName)->GetPropertyManager()->SetExtendedValidation(false);

    VI.Initialize(allMappedHdviPins);

#ifdef REPORT_TEST_TIME
    double elapsedTime(0.0);
    TIME.StartTimer();
    elapsedTime = TIME.StopTimer();
    std::cout << "Timer Overhead:\t" << elapsedTime << std::endl;

    numCFMBenchmarkedTests = 0;
#endif
}
#endif


// Note this test's performance has a strong dependancy on previous tests.
#if Test_CFM_HUT_MeasureVIAveragePTE
TEST(CFM_HUT_MeasureVIAveragePTE)
{
    if (!isPHX)
        return;

    // run in simulation and on tester
    TestMsg tm(__PRETTY_FUNCTION__);

    double const force(1.8);
    double const resistor(3920.0);
    double const expectedVal(isSim() ? 0.0 : (force/resistor));
    double const resolution(expectedVal * 0.1); // 10% of expected value

#ifdef REPORT_TEST_TIME
    double elapsedTime(0.0);
    TIME.StartTimer();
#endif

    PinML pins = "pin7";
    FloatM1D Meas(2);

    DCTEST.Measure(pins, VI_FORCE_I, -400e-6, -400e-6, 2.0, -1.0,
            VI_MEASURE_V, 2.0, 10, 5e-3, VI_CONNECT_BEFORE, Meas, FloatM(0.0));

    pins = "pin7+pin8";
    FloatM1D Measures;

    VI.Gate( pins, VI_GATE_OFF_LOZ );

    FloatM utlVoidM(UTL_VOID);
    DCTEST.Measure(pins, VI_FORCE_V, force, force, 50e-3, -50e-3,
            VI_MEASURE_I, 1e-3, 10, 1e-3, VI_CONNECT_BEFORE, Measures, utlVoidM);

    CHECK_CLOSE(expectedVal, Measures, resolution);

#ifdef REPORT_TEST_TIME
    elapsedTime = TIME.StopTimer();
    std::cout << "Test time for CFM_HUT_MeasureVIAveragePTE:\t" << elapsedTime << std::endl;
    MeasureVIAverageNewTime = elapsedTime - (5e-3 + 1e-3);  // exclude user wait time
    ++numCFMBenchmarkedTests;
#endif
#ifdef REPORT_MEASUREMENT_RESULT
  if ( !isSim() ) {
      std::cout << "=>  MeasureVAverage(pin7) = " << Meas << std::endl;
      std::cout << "=>  MeasureIAverage(pin7+pin8) = " << Measures << std::endl;
  }
#endif
}
#endif

#if Test_CFM_HUT_IFIM_SPR162568
TEST(CFM_HUT_IFIM_SPR162568)
{
    if (!isPHX)
        return;

    // run in simulation and on tester
    TestMsg tm(__PRETTY_FUNCTION__);

    double const resistance(392.0);
    double const iforce(10e-3);
    double const ifrange(128e-3);
    double const vmrange(7.0);
    double const expect(iforce * resistance);

    // This test depends on residual values from preceding tests
    PinM vClampPin("pin5");
    FloatM vClampMax = VI.GetClampVmax(vClampPin);
    FloatM vClampMin = VI.GetClampVmin(vClampPin);

#ifdef REPORT_TEST_TIME
//  PinML pinsUsed = "pin5+pin6+pin9+pin10";
//  VI.Initialize(pinsUsed);

    double elapsedTime(0.0);
    TIME.StartTimer();
#endif

    PinML nongangPins("pin5 + pin6");
    VI.ClearMeasurements(nongangPins);

    PinML gangPins("pin9 + pin10");
    VI.ClearMeasurements(gangPins);

    FloatM1D result;
    DCTEST.Measure(nongangPins, VI_FORCE_I, iforce, ifrange, MAX_VCLAMP, MIN_VCLAMP,
            VI_MEASURE_V, vmrange, 32, 500e-3, VI_CONNECT_AND_DISCONNECT, result, FloatM(expect));

#if 0
    cout << "*********************************\n";
    cout << "result[" << (SITE)(startSite) << "] = " << result[(SITE)(startSite)]
         << ", result[" << (SITE)(startSite+1) << "] = " << result[(SITE)(startSite+1)] << std::endl;
    cout << "*********************************\n";
#endif

    CHECK_CLOSE(expect, result, 0.15 * expect); // 15 % of expect

#ifdef REPORT_TEST_TIME
    elapsedTime = TIME.StopTimer();
    std::cout << "Test time for CFM_HUT_IFIM_SPR162568:\t" << elapsedTime << std::endl;
    FIMINewTime = elapsedTime - 500e-3;  // exclude user wait time
    ++numCFMBenchmarkedTests;
#endif
#ifdef REPORT_MEASUREMENT_RESULT
  if ( !isSim() ) {
      std::cout << "=>  MeasureVAverage(pin5) = " << result << std::endl;
  }
#endif
}
#endif

#if Test_CFM_HUT_IFVM_SPR161696
TEST(CFM_HUT_IFVM_SPR161696)
{
    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    // run in simulation and on tester
#ifdef REPORT_TEST_TIME
    double elapsedTime(0.0);
    TIME.StartTimer();
#endif

    PinML singlePin("pin1");
    PinML gang2Pin("pin9");             // pin9; pinGroupGangBy2
    PinML gang4Pin("pin11");            // pin11; pinGroupGangBy4
    PinML gang8Pin("pinGroupGangBy8");  // pin13; pinGroupGangBy8

    PinML gangPins("pin9+pin11+pin13");
    PinML pins("pin1+pin9+pin11+pin13");
    int const numTests(3);
    int const measSamples(1000);

    FloatM1D singleMeas;
#if !defined(REPORT_MEASUREMENT_RESULT)
    FloatM1D gangMeas;
#else
    FloatM1D gang2Meas;
    FloatM1D gang4Meas;
    FloatM1D gang8Meas;
#endif
    FloatM simVal(-1.0);
    double singleTime(0.0);
    double gangTime(0.0);
    double const settlingDelay(0.0);

    VI.Initialize(pins);
    VI.Force(pins, VI_FORCE_V, 0.0, 7.0, 16e-3, 2.5e-3, -2.5e-3, UTL_VOID);
    VI.Force(gangPins, VI_FORCE_V, 0.0, 7.0, 200e-3, 2.5e-3, -2.5e-3, UTL_VOID);

    DCTEST.Measure(singlePin, VI_FORCE_I, 100e-3, 256e-3, 2.0, -2.0,
            VI_MEASURE_V, 7.0, measSamples, settlingDelay, VI_CONNECT_AND_DISCONNECT, singleMeas, simVal);

    double const resolution(singleTime * 0.3); // 30% of expected value

#if !defined(REPORT_MEASUREMENT_RESULT)
    DCTEST.Measure(gang2Pin, VI_FORCE_I, 200e-3, 200e-3, 2.0, -2.0,
            VI_MEASURE_V, 7.0, measSamples, settlingDelay, VI_CONNECT_AND_DISCONNECT, gangMeas, simVal);
#else
    DCTEST.Measure(gang2Pin, VI_FORCE_I, 200e-3, 200e-3, 2.0, -2.0,
            VI_MEASURE_V, 7.0, measSamples, settlingDelay, VI_CONNECT_AND_DISCONNECT, gang2Meas, simVal);
#endif

    if (!isSim())
        CHECK_CLOSE(singleTime, gangTime, resolution);

#if !defined(REPORT_MEASUREMENT_RESULT)
    DCTEST.Measure(gang4Pin, VI_FORCE_I, 200e-3, 200e-3, 2.0, -2.0,
            VI_MEASURE_V, 7.0, measSamples, settlingDelay, VI_CONNECT_AND_DISCONNECT, gangMeas, simVal);
#else
    DCTEST.Measure(gang4Pin, VI_FORCE_I, 200e-3, 200e-3, 2.0, -2.0,
            VI_MEASURE_V, 7.0, measSamples, settlingDelay, VI_CONNECT_AND_DISCONNECT, gang4Meas, simVal);
#endif

    if (!isSim())
        CHECK_CLOSE(singleTime, gangTime, resolution);

#if !defined(REPORT_MEASUREMENT_RESULT)
    DCTEST.Measure(gang8Pin, VI_FORCE_I, 200e-3, 200e-3, 2.0, -2.0,
            VI_MEASURE_V, 7.0, measSamples, settlingDelay, VI_CONNECT_AND_DISCONNECT, gangMeas, simVal);
#else
    DCTEST.Measure(gang8Pin, VI_FORCE_I, 200e-3, 200e-3, 2.0, -2.0,
            VI_MEASURE_V, 7.0, measSamples, settlingDelay, VI_CONNECT_AND_DISCONNECT, gang8Meas, simVal);
#endif

    if (!isSim())
        CHECK_CLOSE(singleTime, gangTime, resolution);

    VI.Force(pins, VI_FORCE_V, 0.0, 7.0, 16e-3, 2.5e-3, -2.5e-3, UTL_VOID);
    VI.Force(gangPins, VI_FORCE_V, 0.0, 7.0, 200e-3, 2.5e-3, -2.5e-3, UTL_VOID);

#ifdef REPORT_TEST_TIME
    elapsedTime = TIME.StopTimer();
    std::cout << "Test time for CFM_HUT_IFVM_SPR161696:\t" << elapsedTime << std::endl;
    FIMVNewTime = elapsedTime;
    ++numCFMBenchmarkedTests;
#endif
#ifdef REPORT_MEASUREMENT_RESULT
  if ( !isSim() ) {
      std::cout << "=>  MeasureVAverage(singlePin) = " << singleMeas << std::endl;
      std::cout << "=>  MeasureVAverage(gang2Pin)  = " << gang2Meas << std::endl;
      std::cout << "=>  MeasureVAverage(gang4Pin)  = " << gang4Meas << std::endl;
      std::cout << "=>  MeasureVAverage(gang8Pin)  = " << gang8Meas << std::endl;
  }
#endif
}
#endif

#ifdef REPORT_TEST_TIME
#if Test_CFM_Benchmark
TEST(CFM_Benchmark)
{
  if (!isPHX)
    return;

  if ( 0 != numCFMBenchmarkedTests ) {

    TestMsg tm(__PRETTY_FUNCTION__);

    std::streamsize savedPrecision = std::cout.precision();

    double averagePerformanceDelta(0.0);

    std::cout << "Execution Time Improvement (CFM vs Atomic) | Percent | Time(seconds)" << std::endl;

#if Test_CFM_HUT_MeasureVIAveragePTE
    double performanceDelta_MeasureVIAveragePTE(MeasureVIAverageOldTime - MeasureVIAverageNewTime);
    double percentPerformanceDelta_MeasureVIAveragePTE(1.0 - (MeasureVIAverageNewTime / MeasureVIAverageOldTime));
    std::cout << std::setfill(' ') << std::setw(42) << "MeasureVIAverage" << " | ";
    std::cout.precision(4);
    std::cout << std::setw(7) << std::showpos << (percentPerformanceDelta_MeasureVIAveragePTE * 100.0) << " | ";
    std::cout.precision(savedPrecision);
    std::cout << performanceDelta_MeasureVIAveragePTE
              << std::endl;
    averagePerformanceDelta += percentPerformanceDelta_MeasureVIAveragePTE;
#endif

#if Test_CFM_HUT_IFIM_SPR162568
    double performanceDelta_IFIM_SPR162568(FIMIOldTime - FIMINewTime);
    double percentPerformanceDelta_IFIM_SPR162568(1.0 - (FIMINewTime / FIMIOldTime));
    std::cout << std::setfill(' ') << std::setw(42) << "IFIM_SPR162568" << " | ";
    std::cout.precision(4);
    std::cout << std::setw(7) << std::showpos << (percentPerformanceDelta_IFIM_SPR162568 * 100.0) << " | ";
    std::cout.precision(savedPrecision);
    std::cout << performanceDelta_IFIM_SPR162568
              << std::endl;
    averagePerformanceDelta += percentPerformanceDelta_IFIM_SPR162568;
#endif

#if Test_CFM_HUT_IFVM_SPR161696
    double performanceDelta_IFVM_SPR161696(FIMVOldTime - FIMVNewTime);
    double percentPerformanceDelta_IFVM_SPR161696(1.0 - (FIMVNewTime / FIMVOldTime));
    std::cout << std::setfill(' ') << std::setw(42) << "IFVM_SPR161696" << " | ";
    std::cout.precision(4);
    std::cout << std::setw(7) << std::showpos << (percentPerformanceDelta_IFVM_SPR161696 * 100.0) << " | ";
    std::cout.precision(savedPrecision);
    std::cout << performanceDelta_IFVM_SPR161696
              << std::endl;
    averagePerformanceDelta += percentPerformanceDelta_IFVM_SPR161696;
#endif

    averagePerformanceDelta /= numCFMBenchmarkedTests;
    std::cout << std::setfill(' ') << std::setw(42) << "=> Overall Average" << " | ";
    std::cout.precision(4);
    std::cout << std::setw(7) << std::showpos << (averagePerformanceDelta * 100.0)
              << std::noshowpos << std::endl;
    std::cout.precision(savedPrecision);

    // SPR173825 Disabled CHECK
    // if ( !isEut() ) {
    //   CHECK(PERFORMANCE_IMPROVEMENT_PASS_THRESHOLD <= averagePerformanceDelta);  // at least 25% better  
    // }
  }
}
#endif
#endif

#if Test_VI_OPT_FVMV
TEST(VI_OPT_FVMV)
{
    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin5 + pin6");

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_V,                 // ForceType
              2.0,                        // ForceValue
              7.0,                        // ForceRange
              0.128,                      // ClampMaxValue
              -0.128,                     // ClampMinValue
              VI_MEASURE_V,               // MeasureType
              7.0,                        // MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              2.0,                        // ExpectedValue
              0.2,                        // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    FloatM SimulatedValueM(UTL_VOID);
    FloatM1D SimulatedValueM1D(vo.Pins.GetNumPins(), SimulatedValueM);

    // Use these for DCTEST NONSCALAR APIs
    //
    // void Setup(const PinML          &Pins, 
    //            const VIForceTypeS   &ForceType, 
    //            const FloatM1D       &ForceValue, 
    //            const FloatM1D       &ForceRange, 
    //            const VIMeasureTypeS &MeasureType,  
    //            const FloatM1D       &MeasureRange,  
    //            const FloatM1D       &ClampMaxValue,  
    //            const FloatM1D       &ClampMinValue)
    //
    // static void Measure(const PinML               &Pins, 
    //                     const MeasureMethodS      &MeasureMethod,      <- MEASURE_PARALLEL 
    //                     const OptimizationMethodS &OptimizationMethod, <- OPTIMIZE_FOR_SPEED Not applicable, but no fault will be set.
    //                     const VIConnectSequenceS  &Sequence,           <- VI_NO_BREAK
    //                     const FloatS              &SettlingDelay,  
    //                     const FloatM1D            &MeasureDelay,       <- 0.0
    //                     const UnsignedM1D         &Average,            <- same as Samples
    //                     FloatM1D                  &Result,  
    //                     const FloatM1D            &SimulatedValue)

    VIForceTypeS        ForceType          (vo.ForceType);
    FloatM1D            ForceValue         (vo.Pins.GetNumPins(), vo.ForceValue);
    FloatM1D            ForceRange         (vo.Pins.GetNumPins(), vo.ForceRange);
    VIMeasureTypeS      MeasureType        (vo.MeasureType);
    FloatM1D            MeasureRange       (vo.Pins.GetNumPins(), vo.MeasureRange);
    FloatM1D            ClampMaxValue      (vo.Pins.GetNumPins(), vo.ClampMaxValue);
    FloatM1D            ClampMinValue      (vo.Pins.GetNumPins(), vo.ClampMinValue);
    MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
    OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
    VIConnectSequenceS  Sequence           (VI_NO_BREAK);
    FloatS              SettlingDelay      (vo.SettlingDelay);
    FloatM1D            MeasureDelay       (vo.Pins.GetNumPins(), 0.0);
    UnsignedM1D         Average            (vo.Pins.GetNumPins(), vo.Samples);

    // Test atomic commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.SetMeasureSamples(vo.Pins, vo.Samples );
        if(vo.MeasureType == VI_MEASURE_V)
            VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
        else
            VI.SetMeasureIRange(vo.Pins, vo.MeasureRange);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        TIME.Wait(vo.SettlingDelay);

        // Timed Force
        VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);

        // Timed Measure
        if(vo.MeasureType == VI_MEASURE_V)
            VI.MeasureVAverage(vo.Pins, M1DResults, SimulatedValueM);
        else
            VI.MeasureIAverage(vo.Pins, M1DResults, SimulatedValueM);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test CFM commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.ClearMeasurements(vo.Pins);

        // Timed CFM
        DCTEST.Measure (vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
                        vo.MeasureType, vo.MeasureRange, vo.Samples, vo.SettlingDelay, vo.Sequence, M1DResults, SimulatedValueM);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR with timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR without timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins); // called internally by DCTEST.Measure

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);
    g_vo_checker.CheckAndClear();
}
#endif

#if Test_VI_OPT_FVMI_NonGanged
TEST(VI_OPT_FVMI_NonGanged)
{
    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin7");
    double resistance(3920.0);
    double vForce(0.45);
    double expectedValue(vForce/resistance);
    double tolerance(expectedValue * 0.15);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_V,                 // ForceType
              vForce,                     // ForceValue
              1.8,                        // ForceRange
              0.001,                      // ClampMaxValue
              -0.001,                     // ClampMinValue
              VI_MEASURE_I,               // MeasureType
              125e-6,                     // MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValue,              // ExpectedValue
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    FloatM SimulatedValueM(UTL_VOID);
    FloatM1D SimulatedValueM1D(vo.Pins.GetNumPins(), SimulatedValueM);

    VIForceTypeS        ForceType          (vo.ForceType);
    FloatM1D            ForceValue         (vo.Pins.GetNumPins(), vo.ForceValue);
    FloatM1D            ForceRange         (vo.Pins.GetNumPins(), vo.ForceRange);
    VIMeasureTypeS      MeasureType        (vo.MeasureType);
    FloatM1D            MeasureRange       (vo.Pins.GetNumPins(), vo.MeasureRange);
    FloatM1D            ClampMaxValue      (vo.Pins.GetNumPins(), vo.ClampMaxValue);
    FloatM1D            ClampMinValue      (vo.Pins.GetNumPins(), vo.ClampMinValue);
    MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
    OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
    VIConnectSequenceS  Sequence           (VI_NO_BREAK);
    FloatS              SettlingDelay      (vo.SettlingDelay);
    FloatM1D            MeasureDelay       (vo.Pins.GetNumPins(), 0.0);
    UnsignedM1D         Average            (vo.Pins.GetNumPins(), vo.Samples);

    // Test atomic commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.SetMeasureSamples(vo.Pins, vo.Samples );
        if(vo.MeasureType == VI_MEASURE_V)
            VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
        else
            VI.SetMeasureIRange(vo.Pins, vo.MeasureRange);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        TIME.Wait(vo.SettlingDelay);

        // Timed Force
        VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);

        // Timed Measure
        if(vo.MeasureType == VI_MEASURE_V)
            VI.MeasureVAverage(vo.Pins, M1DResults, SimulatedValueM);
        else
            VI.MeasureIAverage(vo.Pins, M1DResults, SimulatedValueM);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test CFM commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.ClearMeasurements(vo.Pins);

        // Timed CFM
        DCTEST.Measure (vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
                        vo.MeasureType, vo.MeasureRange, vo.Samples, vo.SettlingDelay, vo.Sequence, M1DResults, SimulatedValueM);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR with timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR without timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins); // called internally by DCTEST.Measure

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);
    g_vo_checker.CheckAndClear();
}
#endif

#if Test_VI_OPT_FVMI_Ganged
TEST(VI_OPT_FVMI_Ganged)
{
    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin11");
    double resistance(4);
    double vForce(2);
    double expectedValue(vForce/resistance);
    double tolerance(expectedValue * 0.15);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_V,                 // ForceType
              vForce,                     // ForceValue
              3.6,                        // ForceRange
              0.512,                      // ClampMaxValue
              -0.512,                     // ClampMinValue
              VI_MEASURE_I,               // MeasureType
              0.512,                      // MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValue,              // ExpectedValue
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    FloatM SimulatedValueM(UTL_VOID);
    FloatM1D SimulatedValueM1D(vo.Pins.GetNumPins(), SimulatedValueM);

    VIForceTypeS        ForceType          (vo.ForceType);
    FloatM1D            ForceValue         (vo.Pins.GetNumPins(), vo.ForceValue);
    FloatM1D            ForceRange         (vo.Pins.GetNumPins(), vo.ForceRange);
    VIMeasureTypeS      MeasureType        (vo.MeasureType);
    FloatM1D            MeasureRange       (vo.Pins.GetNumPins(), vo.MeasureRange);
    FloatM1D            ClampMaxValue      (vo.Pins.GetNumPins(), vo.ClampMaxValue);
    FloatM1D            ClampMinValue      (vo.Pins.GetNumPins(), vo.ClampMinValue);
    MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
    OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
    VIConnectSequenceS  Sequence           (VI_NO_BREAK);
    FloatS              SettlingDelay      (vo.SettlingDelay);
    FloatM1D            MeasureDelay       (vo.Pins.GetNumPins(), 0.0);
    UnsignedM1D         Average            (vo.Pins.GetNumPins(), vo.Samples);

    // Test atomic commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.SetMeasureSamples(vo.Pins, vo.Samples );
        if(vo.MeasureType == VI_MEASURE_V)
            VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
        else
            VI.SetMeasureIRange(vo.Pins, vo.MeasureRange);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        TIME.Wait(vo.SettlingDelay);

        // Timed Force
        VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);

        // Timed Measure
        if(vo.MeasureType == VI_MEASURE_V)
            VI.MeasureVAverage(vo.Pins, M1DResults, SimulatedValueM);
        else
            VI.MeasureIAverage(vo.Pins, M1DResults, SimulatedValueM);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test CFM commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.ClearMeasurements(vo.Pins);

        // Timed CFM
        DCTEST.Measure (vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
                        vo.MeasureType, vo.MeasureRange, vo.Samples, vo.SettlingDelay, vo.Sequence, M1DResults, SimulatedValueM);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }


    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR with timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR without timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins); // called internally by DCTEST.Measure

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);
    g_vo_checker.CheckAndClear();
}
#endif

#if Test_VI_OPT_FIMI_NonGanged
TEST(VI_OPT_FIMI_NonGanged)
{
    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin3");

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_I,                 // ForceType
              0.125,                      // ForceValue
              0.128,                      // ForceRange
              7.0,                        // ClampMaxValue
              -7.0,                       // ClampMinValue
              VI_MEASURE_I,               // MeasureType
              0.128,                      // MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              0.125,                      // ExpectedValue
              0.0125,                     // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    FloatM SimulatedValueM(UTL_VOID);
    FloatM1D SimulatedValueM1D(vo.Pins.GetNumPins(), SimulatedValueM);

    VIForceTypeS        ForceType          (vo.ForceType);
    FloatM1D            ForceValue         (vo.Pins.GetNumPins(), vo.ForceValue);
    FloatM1D            ForceRange         (vo.Pins.GetNumPins(), vo.ForceRange);
    VIMeasureTypeS      MeasureType        (vo.MeasureType);
    FloatM1D            MeasureRange       (vo.Pins.GetNumPins(), vo.MeasureRange);
    FloatM1D            ClampMaxValue      (vo.Pins.GetNumPins(), vo.ClampMaxValue);
    FloatM1D            ClampMinValue      (vo.Pins.GetNumPins(), vo.ClampMinValue);
    MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
    OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
    VIConnectSequenceS  Sequence           (VI_NO_BREAK);
    FloatS              SettlingDelay      (vo.SettlingDelay);
    FloatM1D            MeasureDelay       (vo.Pins.GetNumPins(), 0.0);
    UnsignedM1D         Average            (vo.Pins.GetNumPins(), vo.Samples);

    // Test atomic commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.SetMeasureSamples(vo.Pins, vo.Samples );
        if(vo.MeasureType == VI_MEASURE_V)
            VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
        else
            VI.SetMeasureIRange(vo.Pins, vo.MeasureRange);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        TIME.Wait(vo.SettlingDelay);

        // Timed Force
        VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);

        // Timed Measure
        if(vo.MeasureType == VI_MEASURE_V)
            VI.MeasureVAverage(vo.Pins, M1DResults, SimulatedValueM);
        else
            VI.MeasureIAverage(vo.Pins, M1DResults, SimulatedValueM);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test CFM commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.ClearMeasurements(vo.Pins);

        // Timed CFM
        DCTEST.Measure (vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
                        vo.MeasureType, vo.MeasureRange, vo.Samples, vo.SettlingDelay, vo.Sequence, M1DResults, SimulatedValueM);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR with timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR without timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins); // called internally by DCTEST.Measure

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);
    g_vo_checker.CheckAndClear();
}
#endif

#if Test_VI_OPT_FIMI_Ganged
TEST(VI_OPT_FIMI_Ganged)
{
    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin13+pin14");

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_I,                 // ForceType
              0.056,                      // ForceValue
              0.064,                      // ForceRange
              7.0,                        // ClampMaxValue
              -7.0,                       // ClampMinValue
              VI_MEASURE_I,               // MeasureType
              0.064,                      // MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              0.056,                      // ExpectedValue
              0.0056,                     // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    FloatM SimulatedValueM(UTL_VOID);
    FloatM1D SimulatedValueM1D(vo.Pins.GetNumPins(), SimulatedValueM);

    VIForceTypeS        ForceType          (vo.ForceType);
    FloatM1D            ForceValue         (vo.Pins.GetNumPins(), vo.ForceValue);
    FloatM1D            ForceRange         (vo.Pins.GetNumPins(), vo.ForceRange);
    VIMeasureTypeS      MeasureType        (vo.MeasureType);
    FloatM1D            MeasureRange       (vo.Pins.GetNumPins(), vo.MeasureRange);
    FloatM1D            ClampMaxValue      (vo.Pins.GetNumPins(), vo.ClampMaxValue);
    FloatM1D            ClampMinValue      (vo.Pins.GetNumPins(), vo.ClampMinValue);
    MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
    OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
    VIConnectSequenceS  Sequence           (VI_NO_BREAK);
    FloatS              SettlingDelay      (vo.SettlingDelay);
    FloatM1D            MeasureDelay       (vo.Pins.GetNumPins(), 0.0);
    UnsignedM1D         Average            (vo.Pins.GetNumPins(), vo.Samples);

    // Test atomic commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.SetMeasureSamples(vo.Pins, vo.Samples );
        if(vo.MeasureType == VI_MEASURE_V)
            VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
        else
            VI.SetMeasureIRange(vo.Pins, vo.MeasureRange);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        TIME.Wait(vo.SettlingDelay);

        // Timed Force
        VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);

        // Timed Measure
        if(vo.MeasureType == VI_MEASURE_V)
            VI.MeasureVAverage(vo.Pins, M1DResults, SimulatedValueM);
        else
            VI.MeasureIAverage(vo.Pins, M1DResults, SimulatedValueM);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test CFM commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.ClearMeasurements(vo.Pins);

        // Timed CFM
        DCTEST.Measure (vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
                        vo.MeasureType, vo.MeasureRange, vo.Samples, vo.SettlingDelay, vo.Sequence, M1DResults, SimulatedValueM);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR with timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR without timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins); // called internally by DCTEST.Measure

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);
    g_vo_checker.CheckAndClear();
}
#endif

#if Test_VI_OPT_FIMV_NonGanged
TEST(VI_OPT_FIMV_NonGanged)
{
    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin3");
    double resistance(40.0);
    double iForce(0.007);
    double expectedValue(iForce * resistance);
    double tolerance(expectedValue * 0.1);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_I,                 // ForceType
              iForce,                     // ForceValue
              0.008,                      // ForceRange
              7.0,                        // ClampMaxValue
              -7.0,                       // ClampMinValue
              VI_MEASURE_V,               // MeasureType
              1.8,                        // MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValue,              // ExpectedValue
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    FloatM SimulatedValueM(UTL_VOID);
    FloatM1D SimulatedValueM1D(vo.Pins.GetNumPins(), SimulatedValueM);

    VIForceTypeS        ForceType          (vo.ForceType);
    FloatM1D            ForceValue         (vo.Pins.GetNumPins(), vo.ForceValue);
    FloatM1D            ForceRange         (vo.Pins.GetNumPins(), vo.ForceRange);
    VIMeasureTypeS      MeasureType        (vo.MeasureType);
    FloatM1D            MeasureRange       (vo.Pins.GetNumPins(), vo.MeasureRange);
    FloatM1D            ClampMaxValue      (vo.Pins.GetNumPins(), vo.ClampMaxValue);
    FloatM1D            ClampMinValue      (vo.Pins.GetNumPins(), vo.ClampMinValue);
    MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
    OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
    VIConnectSequenceS  Sequence           (VI_NO_BREAK);
    FloatS              SettlingDelay      (vo.SettlingDelay);
    FloatM1D            MeasureDelay       (vo.Pins.GetNumPins(), 0.0);
    UnsignedM1D         Average            (vo.Pins.GetNumPins(), vo.Samples);

    // Test atomic commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.SetMeasureSamples(vo.Pins, vo.Samples );
        if(vo.MeasureType == VI_MEASURE_V)
            VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
        else
            VI.SetMeasureIRange(vo.Pins, vo.MeasureRange);
        
        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        TIME.Wait(vo.SettlingDelay);

        // Timed Force
        VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);

        // Timed Measure
        if(vo.MeasureType == VI_MEASURE_V)
            VI.MeasureVAverage(vo.Pins, M1DResults, SimulatedValueM);
        else
            VI.MeasureIAverage(vo.Pins, M1DResults, SimulatedValueM);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test CFM commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.ClearMeasurements(vo.Pins);

        // Timed CFM
        DCTEST.Measure (vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
                        vo.MeasureType, vo.MeasureRange, vo.Samples, vo.SettlingDelay, vo.Sequence, M1DResults, SimulatedValueM);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR with timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR without timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins); // called internally by DCTEST.Measure

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);
    g_vo_checker.CheckAndClear();
}
#endif

#if Test_VI_OPT_FIMV_Ganged
TEST(VI_OPT_FIMV_Ganged)
{
    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);

    // Shared variables
    PinML pins("pin13");
    double resistance(2.0);
    double iForce(1.0);
    double expectedValue(iForce * resistance);
    double tolerance(expectedValue * 0.1);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_I,                 // ForceType
              iForce,                     // ForceValue
              1.024,                      // ForceRange
              7.0,                        // ClampMaxValue
              -7.0,                       // ClampMinValue
              VI_MEASURE_V,               // MeasureType
              3.6,                        // MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValue,              // ExpectedValue
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    FloatM SimulatedValueM(UTL_VOID);
    FloatM1D SimulatedValueM1D(vo.Pins.GetNumPins(), SimulatedValueM);

    VIForceTypeS        ForceType          (vo.ForceType);
    FloatM1D            ForceValue         (vo.Pins.GetNumPins(), vo.ForceValue);
    FloatM1D            ForceRange         (vo.Pins.GetNumPins(), vo.ForceRange);
    VIMeasureTypeS      MeasureType        (vo.MeasureType);
    FloatM1D            MeasureRange       (vo.Pins.GetNumPins(), vo.MeasureRange);
    FloatM1D            ClampMaxValue      (vo.Pins.GetNumPins(), vo.ClampMaxValue);
    FloatM1D            ClampMinValue      (vo.Pins.GetNumPins(), vo.ClampMinValue);
    MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
    OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
    VIConnectSequenceS  Sequence           (VI_NO_BREAK);
    FloatS              SettlingDelay      (vo.SettlingDelay);
    FloatM1D            MeasureDelay       (vo.Pins.GetNumPins(), 0.0);
    UnsignedM1D         Average            (vo.Pins.GetNumPins(), vo.Samples);

    // Test atomic commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.SetMeasureSamples(vo.Pins, vo.Samples );
        if(vo.MeasureType == VI_MEASURE_V)
            VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
        else
            VI.SetMeasureIRange(vo.Pins, vo.MeasureRange);
        
        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        TIME.Wait(vo.SettlingDelay);

        // Timed Force
        VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);

        // Timed Measure
        if(vo.MeasureType == VI_MEASURE_V)
            VI.MeasureVAverage(vo.Pins, M1DResults, SimulatedValueM);
        else
            VI.MeasureIAverage(vo.Pins, M1DResults, SimulatedValueM);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test CFM commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        VI.ClearMeasurements(vo.Pins);

        // Timed CFM
        DCTEST.Measure (vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
                        vo.MeasureType, vo.MeasureRange, vo.Samples, vo.SettlingDelay, vo.Sequence, M1DResults, SimulatedValueM);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR with timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITH_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);

    // Test DCTEST NONSCALAR without timed setup commands
    vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR_WITHOUT_SETUP;
    for(int count(0); count < vo.LoopCount; ++count) {

        // Untimed Initialization
        if(!isSim()) VI.Initialize(vo.Pins);
        VI.InitializeMeasure(vo.Pins);
        DCTEST.Setup (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

        FloatM1D &M1DResults(vo.GetResultsContainer(count));

        vo.StartTimer();

        // Timed initialization
        // VI.ClearMeasurements(vo.Pins); // called internally by DCTEST.Measure

        // Timed Connection
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(vo.Pins, VI_GATE_ON);
        // TIME.Wait(vo.SettlingDelay); // FIXME

        // Timed CFM non-scalar
        DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

        // Timed Disconnect
        VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(vo.Pins);

        vo.StopTimer();

        if(count < vo.ThrowAwayCount)
            continue;

        // Check measurement result
        if(!isSim()) CHECK_CLOSE(vo.ExpectedValue, M1DResults, vo.Tolerance);
    }

    g_vo_checker.AddAndClear(vo);
    g_vo_checker.CheckAndClear();
}
#endif

#if Test_VI_OPT_CheckAverage
TEST(VI_OPT_CheckAverage)
{
    if (!isPHX)
        return;

    TestMsg tm(__PRETTY_FUNCTION__);
    g_vo_checker.CheckAverage();
}
#endif

#if Test_FORCE_SPR191036
TEST(FORCE_SPR191036)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // only run in simulation and dmdx
    if (!isSim() || !isPHX)
        return;

    PinM pin1("pin1");
    PinM pin2("pin2");
    PinM pin3("pin3");
    PinM pin4("pin4");

    VI.ForceI (pin1+pin2+pin3+pin4, 0_A);
    VI.Connect(pin1+pin2+pin3+pin4, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate   (pin1+pin2+pin3+pin4, VI_GATE_ON);
    VI.ForceI (          pin3+pin4, -1_uA);
    // Before spr191036 is fixed,
    // the following call will report the error: "Warning: CSCERROR: This function is only available when the signal in VF mode. Use select to set the correct signal mode."
    Breakpoint("FORCE_SPR191036: before VI.ForceV()");
    VI.ForceV (pin1+pin2          , 5_V);
    Breakpoint("FORCE_SPR191036: after VI.ForceV(), should without errors");
    // After spr191036 is fixed, the following CHECK_EQUAL should be passed.
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1+pin2));
    CHECK_EQUAL(5         , VI.GetForceV   (pin1+pin2));

    // Reset to default conditions
    VI.Disconnect(pin1+pin2+pin3+pin4);
    VI.Gate      (pin1+pin2+pin3+pin4, VI_GATE_OFF_LOZ);
    VI.ForceV    (pin1+pin2+pin3+pin4, 0_V);
}
#endif