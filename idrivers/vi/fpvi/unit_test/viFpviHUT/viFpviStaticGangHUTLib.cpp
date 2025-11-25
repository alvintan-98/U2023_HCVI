/*************************************************************************\
* (c) Copyright 2023-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include "vi/fpvi/unit_test/viFpviUT.h" // shared by EUT and HUT
#include "unit_test/UnitTestDebug.h"
#include <sys/utsname.h>

using namespace LTXC;
using namespace LTXC::UT_DEBUG;

namespace {
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above   <-  should be the default
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above + trigger debug
     5 - expected vs actual + all of above
  */
  double constexpr PRECISION(0.25);
  const PinML allViPins("allPins");
  const int gangMultiplier(allViPins.Valid() ? VI.GetConfigI(allViPins)[SITE_1][0] / FPVI_CURRENT_MAX : 1);
  const int stackMultiplier(allViPins.Valid()? VI.GetConfigV(allViPins)[SITE_1][0] / FPVI_VOLTAGE_MAX : 1);

  int loopNo(0); // shall be modified only in TEST(InitializeAdapterBoard) which cannot be skipped
}

//------------------------------------------------------------------------------
// Check Loadboard, Must be first test and cannot be by-passed
//------------------------------------------------------------------------------
TEST(LoadBoardCheck)
{
  PrintTestName();

  // TODO: Validate the Loadboard
  // CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100) // Osprey

  UT_LoadBoardInfo(); // display load board info; no pass/fail needed
}

//------------------------------------------------------------------------------
// Must be second test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(InitializeAdapterBoard)
{
  PrintTestName();
  loopNo += 1;
  std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
  if (1 == loopNo) {
    time_t tm(time(NULL));
    struct utsname uts;
    uname(&uts);
    char hostName[HOST_NAME_MAX] = "Unknown";
    char userName[LOGIN_NAME_MAX] = "Unknown";
    gethostname(hostName, HOST_NAME_MAX);
    getlogin_r(userName, LOGIN_NAME_MAX);
    std::cout <<   "Date          = " << asctime(localtime(&tm))
              <<   "Build         = " << getenv("TARGET_NAME")
              << "\nSystem        = " << uts.sysname << " " << uts.release
              << "\nHost          = " << hostName
              << "\nUser          = " << userName
              << "\nSimulator     = " << ((isSim()) ? "true" : "false") << std::endl;

    StringS adapterBoardS("my_lb");
    Adapterboard adapterBoard(adapterBoardS);
    if (!adapterBoard.Valid()) {
      std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
      CHECK(adapterBoard.Valid());
      return;
    }

    BaseSymbol *symb = TR_FindSymbol(static_cast<char const *>(adapterBoardS));
    if (symb == NULL) {
      std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
      CHECK(symb != NULL);
      return;
    }

    EV_CURTP->SetActiveLoadboard(symb);
    std::cout << "Adapterboard set to " << adapterBoardS << std::endl;
    UT_DEBUG::displayPins(adapterBoard.GetPinList());    
  }
}

TEST(TestGanging)
{
  PrintTestName();
  if (gangMultiplier == 1) {
    std::cout << "The pins are not ganged at all, skip ganging test...\n";
    return;
  }

  std::ostringstream stm;
  constexpr double RELAY_WAIT(10e-3); // 10ms
  const double resistor(10.0); // 10 ohms

  subTestHeader("Force V measure V/I with ganging configuration tests");
  {
    struct FVMVIGangTest {
      double valFV;
      double rngMI;
      bool isMeasAvg;
    };
    
    std::vector<FVMVIGangTest> FVMVIGangTests {
      // valFV   rngMI   isMeasAvg
      {   3.0,    0.3,        true },
      {   6.0,    0.6,       false },
      {   9.0,    0.9,       false },
      {  12.0,    1.2,        true },
    };
                                                      
    for (auto const &testCase : FVMVIGangTests) {
      stm.str(""); stm.clear();
      stm << "pins, " << allViPins.GetName()
          << ", valFV, " << testCase.valFV
          << ", rngMI, " << testCase.rngMI
          << ", gang multiplier, " << gangMultiplier;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.Connect(allViPins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(TIME.Wait(RELAY_WAIT));

      VERBOSE(VI.SetMeasureSamples(allViPins, 10));
      VERBOSE(VI.SetMeasureVRange(allViPins, testCase.valFV));
      VERBOSE(VI.SetMeasureIRange(allViPins, testCase.rngMI));
      VERBOSE(VI.SetClampsI(allViPins, testCase.rngMI, -testCase.rngMI));

      VERBOSE(VI.ForceV(allViPins, testCase.valFV));
      VERBOSE(VI.Gate(allViPins, VI_GATE_ON));

      if (testCase.isMeasAvg) {
        const double expI(testCase.valFV / resistor);
        FloatM1D iResultM1D, vResultM1D;
        VERBOSE(VI.MeasureIAverage(allViPins, iResultM1D, expI));
        VERBOSE(VI.MeasureVAverage(allViPins, vResultM1D, testCase.valFV));

        VERBOSE_CHECK_CLOSE(allViPins, expI, iResultM1D, expI * PRECISION);
        VERBOSE_CHECK_CLOSE(allViPins, testCase.valFV, vResultM1D, testCase.valFV * PRECISION);
      }
      else {
        const double expI(testCase.valFV / resistor);
        FloatM2D iResultM2D, vResultM2D;
        VERBOSE(VI.MeasureISamples(allViPins, iResultM2D, expI));
        VERBOSE(VI.MeasureVSamples(allViPins, vResultM2D, testCase.valFV));

        VERBOSE_CHECK_CLOSE(allViPins, expI, iResultM2D, expI * PRECISION);
        VERBOSE_CHECK_CLOSE(allViPins, testCase.valFV, vResultM2D, testCase.valFV * PRECISION);
      }

      VERBOSE(VI.ForceV(allViPins, 0.0));
      VERBOSE(VI.ClearMeasurements(allViPins));
      VERBOSE(VI.Gate(allViPins, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Disconnect(allViPins));
      VERBOSE(TIME.Wait(1e-3));
    }
  }

  subTestHeader("DCTEST Ganging with Setup (SV)");
  {
    struct DCTest {
      VIForceTypeS const forceType;
      double const forceValue;
      double const forceRange;
      VIMeasureTypeS const measureType;
      double const expResult;
      double const measRange;
      double const clampMax;
      double const clampMin;
      double const hiLim;
      double const loLim;
      MeasureMethodS const measMethod;
      OptimizationMethodS const optMethod;
      VIConnectSequenceS const sequence;
      double const settleDly;
      double const measDly;
      unsigned const numAvgSamp;
    };

    std::vector<DCTest> const testsDCTest {
      //forceType, forceValue, forceRange, measureType,  expResult, measRange, clampMax, clampMin, hiLim, loLim, measMethod,       optMethod,             sequence,    settleDly, measDly, numAvgSamp
      {VI_FORCE_V,   3.0,        3.0,      VI_MEASURE_V,   3.0,     3.0,       1.0,      -1.0,     1.0,   -1.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20}, // FVMV
      {VI_FORCE_V,   9.0,        9.0,      VI_MEASURE_I,   9.0,     0.9,       1.0,      -1.0,     1.0,   -1.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20}, // FVMI
      {VI_FORCE_I,  10e-3,      10e-3,     VI_MEASURE_V,  10e-3,    0.1,       5.0,      -5.0,     5.0,   -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20}, // FIMV
      {VI_FORCE_I, 100e-3,     100e-3,     VI_MEASURE_I, 100e-3,    0.1,       5.0,      -5.0,     5.0,   -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20}, // FIMI
    };

    for (auto const &testCase : testsDCTest) {
      double expResultGanged(testCase.expResult);
      if (testCase.forceType == VI_FORCE_V && testCase.measureType == VI_MEASURE_I) expResultGanged = testCase.expResult / resistor;
      else if (testCase.forceType == VI_FORCE_I && testCase.measureType == VI_MEASURE_V) expResultGanged = testCase.expResult * resistor;
      stm.str(""); stm.clear();
      stm<<"pins,"<<allViPins.GetName()<<", gang multiplier,"<<gangMultiplier<<", forceType,"<<testCase.forceType<< ", forceValue,"<<testCase.forceValue<<", forceRange,"<<testCase.forceRange
      <<", measureType,"<<testCase.measureType<<", expResult,"<<expResultGanged<<", measRange,"<<testCase.measRange<<", clampMax,"<<testCase.clampMax<<", clampMin,"<<testCase.clampMin;
      subTestHeader(stm.str(), 3);

      // config, connect, and gate on
      VERBOSE(VI.Wait(allViPins));
      if (testCase.forceType == VI_FORCE_V)
        VERBOSE(VI.ForceV(allViPins, FPVI_FV_DEF));
      else {
        VERBOSE(VI.SetClampsV(allViPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        VERBOSE(VI.ForceI(allViPins, FPVI_FI_DEF));
      }
      VERBOSE(VI.Connect(allViPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(allViPins, VI_GATE_ON));

      // setup and start measure
      FloatM1D const simValueM1D(allViPins.GetNumPins(), expResultGanged);
      FloatM1D resultM1D;
      VERBOSE(DCTEST.Setup(allViPins, testCase.forceType, testCase.forceValue, testCase.forceRange, testCase.measureType, testCase.measRange, testCase.clampMax, testCase.clampMin, testCase.hiLim, testCase.loLim));
      VERBOSE(DCTEST.Measure(allViPins, testCase.measMethod, testCase.optMethod, testCase.sequence, testCase.settleDly, testCase.measDly, testCase.numAvgSamp, resultM1D, simValueM1D));

      // check meas results
      VERBOSE_CHECK_CLOSE(allViPins, expResultGanged, resultM1D, expResultGanged * PRECISION);

      // reset to default
      if (testCase.forceType == VI_FORCE_I)
        VERBOSE(VI.ForceI(allViPins, FPVI_FI_DEF));
      VERBOSE(VI.ForceV(allViPins, FPVI_FV_DEF));
      VERBOSE(VI.Gate(allViPins, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Disconnect(allViPins));
      VERBOSE(VI.InitializeMeasure(allViPins));
    }
  }

  subTestHeader("SetTransientLimits and ReadAlarms");
  {
    unsigned const ALARM_MASK(VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP + VI_ALARM_DUTY_CYCLE + VI_ALARM_GATE +
                              VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT + VI_ALARM_NONE);

    struct TransientLimitsTest {
      bool const isForceV;
      VITransientStatusS const limMode;
      double const highLim;
      double const lowLim;
      double const forceInit;
      double const forceHighLim;
      double const forceLowLim;
      double const forceRange;
      double const clampMax;
      double const clampMin;
    };

    // loadboard uses 10 Ohm resistor for ganging, choose small voltages
    std::vector<TransientLimitsTest> const testsTransientLimits {
      //isForceV  limMode                  highLim    lowLim   forceInit  forceHighLim  forceLowLim  forceRange  clampMax  clampMin
      {true,     VI_TRANSIENT_TRIP_BOTH,      1.5,      -6.5,      -3.5,          1.8,        -7.0,       10.0,      5.0,     -5.0},
      {true,     VI_TRANSIENT_TRIP_BOTH,      5.0,       2.0,       3.5,          6.0,         1.5,       10.0,      5.0,     -5.0},
      {false,    VI_TRANSIENT_TRIP_BOTH, 100.0e-6, -100.0e-6,       0.0,     110.0e-6,   -110.0e-6,   500.0e-6,     25.0,    -25.0},
      {false,    VI_TRANSIENT_TRIP_BOTH, 400.0e-6,    5.0e-6,  202.5e-6,     440.0e-6,         0.0,   500.0e-6,     60.0,      0.0},
    };

    // Set up connection
    VERBOSE(VI.ForceV(allViPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(allViPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(allViPins, VI_GATE_ON));

    for (auto const &test : testsTransientLimits) {
      stm.str(""); stm.clear();
      stm<<"pins,"<<allViPins.GetName()<<", gangMultiplier,"<<gangMultiplier<<", isForceV,"<<test.isForceV<< ", highLim,"<<test.highLim<<", lowLim,"<<test.lowLim<<", forceInit,"<<test.forceInit<<", forceHighLim,"<<test.forceHighLim<<", forceLowLim,"<<test.forceLowLim<<", forceRange,"<<test.forceRange;
      subTestHeader(stm.str(), 3);

      bool const isForceVoltage(test.isForceV);
      // Set up transient limits and ensure alarms are clear
      VERBOSE(VI.Force(allViPins, ((isForceVoltage) ? VI_FORCE_V : VI_FORCE_I), test.forceInit, test.forceRange, test.clampMax, test.clampMin));
      VERBOSE(VI.SetTransientLimits(allViPins, ((isForceVoltage) ? VI_MEASURE_V : VI_MEASURE_I), test.limMode, test.highLim, test.lowLim));
      VERBOSE(TIME.Wait(10e-3));
      VERBOSE(VI.ReadAlarms(allViPins));
      VERBOSE_CHECK_EQUAL(allViPins, VI_ALARM_NONE, (ALARM_MASK & VI.ReadAlarms(allViPins, 0)));

      // Force above VI_ALARM_TRANSIENT_HIGHLIMIT and ensure high alarm set
      VERBOSE(VI.Force(allViPins, ((isForceVoltage) ? VI_FORCE_V : VI_FORCE_I), test.forceHighLim, test.forceRange, test.clampMax, test.clampMin));
      VERBOSE(TIME.Wait(10e-3));
      VERBOSE(VI.ReadAlarms(allViPins));
      VERBOSE_CHECK_EQUAL(allViPins, ((test.limMode == VI_TRANSIENT_TRIP_LOW || test.limMode == VI_TRANSIENT_TRIP_NONE) ? VI_ALARM_NONE : VI_ALARM_TRANSIENT_HIGHLIMIT), (ALARM_MASK & VI.ReadAlarms(allViPins, 0)));

      // Force below VI_ALARM_TRANSIENT_LOWLIMIT and ensure low alarm set
      VERBOSE(VI.Force(allViPins, ((isForceVoltage) ? VI_FORCE_V : VI_FORCE_I), test.forceLowLim, test.forceRange, test.clampMax, test.clampMin));
      VERBOSE(TIME.Wait(10e-3));
      VERBOSE(VI.ReadAlarms(allViPins));
      VERBOSE_CHECK_EQUAL(allViPins, ((test.limMode == VI_TRANSIENT_TRIP_HIGH || test.limMode == VI_TRANSIENT_TRIP_NONE) ? VI_ALARM_NONE : VI_ALARM_TRANSIENT_LOWLIMIT), (ALARM_MASK & VI.ReadAlarms(allViPins, 0)));

      // Restore default conditions
      VERBOSE(VI.SetTransientLimits(allViPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
      VERBOSE(VI.DisableTransientDetect(allViPins));
      if (isForceVoltage) VERBOSE(VI.Force(allViPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF));
      else VERBOSE(VI.Force(allViPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      VERBOSE(VI.Wait(allViPins));
    }
    
    // Restore to default caches and hw state
    VERBOSE(VI.Force(allViPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(allViPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    VERBOSE(VI.Gate(allViPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(allViPins));
  }
}

TEST(TestStacking)
{
  PrintTestName();
  if (stackMultiplier == 1) {
    std::cout << "The pins are not stacked at all, skip stacking test...\n";
    return;
  }
  std::ostringstream stm;
  constexpr double RELAY_WAIT(10e-3); // 10ms
  const double rngFV(stackMultiplier * FPVI_VOLTAGE_MAX);

  struct TestStacking {
    double valFV;
    double rngMI;
    double resistor;
    int stackMultiplier;
    bool isMeasAvg;
  };

  std::vector<TestStacking> testStackings {
    //valFV, rngMI, resistor, stackMultiplier, isMeasAvg
    { 100.0, 50e-3,      4e3,               4,      true },
    {  60.0, 50e-3,      3e3,               3,     false },
    {  40.0, 50e-3,      2e3,               2,      true },
  };

  const unsigned measSamples(10);
    
  for (auto const &testCase : testStackings) {
    if (stackMultiplier != testCase.stackMultiplier) continue;
    stm.str(""); stm.clear();
    stm << "pins, " << allViPins.GetName()
        << ", valFV, " << testCase.valFV
        << ", rngMV, " << rngFV
        << ", rngMI, " << testCase.rngMI
        << ", resistor, " << testCase.resistor
        << ", stack multiplier, " << stackMultiplier;
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.Connect(allViPins, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(TIME.Wait(RELAY_WAIT));

    VERBOSE(VI.Gate(allViPins, VI_GATE_ON));
    VERBOSE(VI.ForceV(allViPins, testCase.valFV, rngFV));

    VERBOSE(VI.SetMeasureSamples(allViPins, measSamples));
    VERBOSE(VI.SetMeasureVRange(allViPins, rngFV));
    VERBOSE(VI.SetMeasureIRange(allViPins, testCase.rngMI));
    VERBOSE(VI.SetClampsI(allViPins, testCase.rngMI, -testCase.rngMI));

    if (testCase.isMeasAvg) {
      const double expMi(testCase.valFV / testCase.resistor);
      FloatM1D vResultM1D, iResultM1D;
      VERBOSE(VI.MeasureVAverage(allViPins, vResultM1D, testCase.valFV));
      VERBOSE(VI.MeasureIAverage(allViPins, iResultM1D, expMi));

      VERBOSE_CHECK_CLOSE(allViPins, testCase.valFV, vResultM1D, testCase.valFV * PRECISION);
      VERBOSE_CHECK_CLOSE(allViPins, expMi, iResultM1D, expMi * PRECISION);
    }
    else {
      const double expMi(testCase.valFV / testCase.resistor);
      FloatM2D vResultM2D, iResultM2D;
      VERBOSE(VI.MeasureVSamples(allViPins, vResultM2D, testCase.valFV));
      VERBOSE(VI.MeasureISamples(allViPins, iResultM2D, expMi));
      
      VERBOSE_CHECK_CLOSE(allViPins, testCase.valFV, vResultM2D, testCase.valFV * PRECISION);
      VERBOSE_CHECK_CLOSE(allViPins, expMi, iResultM2D, expMi * PRECISION);
    }

    if (stackMultiplier == 3) {
      const PinML alonePin("pin4ch");
      const double aloneValFV(testCase.valFV / stackMultiplier);
      VERBOSE(VI.Connect(alonePin, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.ForceV(alonePin, aloneValFV));
      VERBOSE(VI.Gate(alonePin, VI_GATE_ON));

      const double aloneResistor(60.0);
      const double expAloneMi(aloneValFV / aloneResistor);
      VERBOSE(VI.SetMeasureSamples(alonePin, measSamples));
      VERBOSE(VI.SetMeasureVRange(alonePin, rngFV / stackMultiplier));
      VERBOSE(VI.SetMeasureIRange(alonePin, expAloneMi));
      VERBOSE(VI.SetClampsI(alonePin, expAloneMi, -expAloneMi));

      if (testCase.isMeasAvg) {
        FloatM1D vResultM1DAlone, iResultM1DAlone;
        VERBOSE(VI.MeasureVAverage(alonePin, vResultM1DAlone, aloneValFV));
        VERBOSE(VI.MeasureIAverage(alonePin, iResultM1DAlone, expAloneMi));

        VERBOSE_CHECK_CLOSE(alonePin, aloneValFV, vResultM1DAlone, aloneValFV * PRECISION);
        VERBOSE_CHECK_CLOSE(alonePin, expAloneMi, iResultM1DAlone, expAloneMi * PRECISION);
      }
      else {
        FloatM2D vResultM2DAlone, iResultM2DAlone;
        VERBOSE(VI.MeasureVSamples(alonePin, vResultM2DAlone, aloneValFV));
        VERBOSE(VI.MeasureISamples(alonePin, iResultM2DAlone, expAloneMi));

        VERBOSE_CHECK_CLOSE(alonePin, aloneValFV, vResultM2DAlone, aloneValFV * PRECISION);
        VERBOSE_CHECK_CLOSE(alonePin, expAloneMi, iResultM2DAlone, expAloneMi * PRECISION);
      }

      VERBOSE(VI.ForceV(alonePin, 0.0));
      VERBOSE(VI.Gate(alonePin, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Disconnect(alonePin));
    }

    VERBOSE(VI.ForceV(allViPins, 0.0));
    VERBOSE(VI.Gate(allViPins, VI_GATE_OFF_HIZ));
    VERBOSE(VI.Disconnect(allViPins));
    VERBOSE(TIME.Wait(RELAY_WAIT));
  }

  subTestHeader("DCTEST Stacking with Setup (SV)");
  {
    struct DCTest {
      VIForceTypeS const forceType;
      double const forceValue;
      double const forceRange;
      VIMeasureTypeS const measureType;
      double const expResult;
      double const measRange;
      double const clampMax;
      double const clampMin;
      double const hiLim;
      double const loLim;
      MeasureMethodS const measMethod;
      OptimizationMethodS const optMethod;
      VIConnectSequenceS const sequence;
      double const settleDly;
      double const measDly;
      unsigned const numAvgSamp;
    };

    std::vector<DCTest> const testsDCTest {
      //forceType, forceValue, forceRange, measureType,  expResult, measRange, clampMax, clampMin, hiLim, loLim, measMethod,       optMethod,             sequence,    settleDly, measDly, numAvgSamp
      {VI_FORCE_V,   3.0,        3.0,      VI_MEASURE_V,   3.0,     3.0,       1.0,      -1.0,     1.0,   -1.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20}, // FVMV
      {VI_FORCE_V,   9.0,        9.0,      VI_MEASURE_I,   9.0,     3e-3,      1.0,      -1.0,     1.0,   -1.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20}, // FVMI
      {VI_FORCE_I, 100e-6,     100e-6,     VI_MEASURE_V, 100e-6,    0.4,       5.0,      -5.0,     5.0,   -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20}, // FIMV
      {VI_FORCE_I,   1e-3,       1e-3,     VI_MEASURE_I,   1e-3,   10e-3,     20.0,     -20.0,    20.0,  -20.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20}, // FIMI
    };

    struct StackInfo {
      int const stackMultiplier; // voltage
      double const resistance;
    };

    std::vector<StackInfo> const testStackInfo {
      {2, 2e3},
      {3, 3e3},
      {4, 4e3}
    };

    for (auto const &testStack : testStackInfo) {
      if (stackMultiplier != testStack.stackMultiplier) continue;
      for (auto const &testCase : testsDCTest) {
        double expResultStacked(testCase.expResult);
        if (testCase.forceType == VI_FORCE_V && testCase.measureType == VI_MEASURE_I) expResultStacked = testCase.expResult / testStack.resistance;
        else if (testCase.forceType == VI_FORCE_I && testCase.measureType == VI_MEASURE_V) expResultStacked = testCase.expResult * testStack.resistance;
        stm.str(""); stm.clear();
        stm<<"pins,"<<allViPins.GetName()<<", stack multiplier,"<<stackMultiplier<<", forceType,"<<testCase.forceType<< ", forceValue,"<<testCase.forceValue<<", forceRange,"<<testCase.forceRange
        <<", measureType,"<<testCase.measureType<<", expResult,"<<expResultStacked<<", measRange,"<<testCase.measRange<<", clampMax,"<<testCase.clampMax<<", clampMin,"<<testCase.clampMin;
        subTestHeader(stm.str(), 3);

        // config, connect, and gate on
        VERBOSE(VI.Wait(allViPins));
        if (testCase.forceType == VI_FORCE_V)
          VERBOSE(VI.ForceV(allViPins, FPVI_FV_DEF));
        else {
          VERBOSE(VI.SetClampsV(allViPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
          VERBOSE(VI.ForceI(allViPins, FPVI_FI_DEF));
        }
        VERBOSE(VI.Connect(allViPins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.Gate(allViPins, VI_GATE_ON));

        // setup and start measure
        FloatM1D const simValueM1D(allViPins.GetNumPins(), expResultStacked);
        FloatM1D resultM1D;
        VERBOSE(DCTEST.Setup(allViPins, testCase.forceType, testCase.forceValue, testCase.forceRange, testCase.measureType, testCase.measRange, testCase.clampMax, testCase.clampMin, testCase.hiLim, testCase.loLim));
        VERBOSE(DCTEST.Measure(allViPins, testCase.measMethod, testCase.optMethod, testCase.sequence, testCase.settleDly, testCase.measDly, testCase.numAvgSamp, resultM1D, simValueM1D));

        // check meas results
        VERBOSE_CHECK_CLOSE(allViPins, expResultStacked, resultM1D, expResultStacked * PRECISION);

        // reset to default
        if (testCase.forceType == VI_FORCE_I)
          VERBOSE(VI.ForceI(allViPins, FPVI_FI_DEF));
        VERBOSE(VI.ForceV(allViPins, FPVI_FV_DEF)); // need to reset to VI_FORCE_V
        VERBOSE(VI.Gate(allViPins, VI_GATE_OFF_HIZ));
        VERBOSE(VI.Disconnect(allViPins));
        VERBOSE(VI.InitializeMeasure(allViPins));
      }
    }
  }

  subTestHeader("SetTransientLimits and ReadAlarms");
  {
    unsigned const ALARM_MASK(VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP + VI_ALARM_DUTY_CYCLE + VI_ALARM_GATE +
                              VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT + VI_ALARM_NONE);

    struct TransientLimitsTest {
      bool const isForceV;
      VITransientStatusS const limMode;
      double const highLim;
      double const lowLim;
      double const forceInit;
      double const forceHighLim;
      double const forceLowLim;
      double const forceRange;
      double const clampMax;
      double const clampMin;
    };

    // loadboard uses 2k,3k,4k Ohm resistors for stack by 2,3,4, respectively, choose small currents
    std::vector<TransientLimitsTest> const testsTransientLimits {
      //isForceV  limMode                  highLim    lowLim   forceInit  forceHighLim  forceLowLim  forceRange  clampMax  clampMin
      {true,     VI_TRANSIENT_TRIP_BOTH,     10.0,     -10.0,       0.0,         11.0,       -11.0,       60.0,      5.0,     -5.0},
      {true,     VI_TRANSIENT_TRIP_BOTH,     30.0,     -50.0,     -10.0,         33.0,       -55.0,       60.0,      5.0,     -5.0},
      {false,    VI_TRANSIENT_TRIP_BOTH, 100.0e-6, -100.0e-6,       0.0,     110.0e-6,   -110.0e-6,   500.0e-6,     25.0,    -25.0},
      {false,    VI_TRANSIENT_TRIP_BOTH, 400.0e-6, -200.0e-6,  100.0e-6,     500.0e-6,   -300.0e-6,   500.0e-6,     25.0,    -25.0},
    };

    struct StackInfo {
      int const stackMultiplier; // voltage
    };

    int testStackMultipliers[] = {2, 3, 4};

    // Set up connection
    VERBOSE(VI.ForceV(allViPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(allViPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(allViPins, VI_GATE_ON));

    for (int const stackMultiplierTD : testStackMultipliers) {
      if (stackMultiplier != stackMultiplierTD) continue;
      for (auto const &test : testsTransientLimits) {
        stm.str(""); stm.clear();
        stm<<"pins,"<<allViPins.GetName()<<", stackMultiplier,"<<stackMultiplier<<", isForceV,"<<test.isForceV<< ", highLim,"<<test.highLim<<", lowLim,"<<test.lowLim<<", forceInit,"<<test.forceInit<<", forceHighLim,"<<test.forceHighLim<<", forceLowLim,"<<test.forceLowLim<<", forceRange,"<<test.forceRange;
        subTestHeader(stm.str(), 3);

        bool const isForceVoltage(test.isForceV);
        // Set up transient limits and ensure alarms are clear
        VERBOSE(VI.Force(allViPins, ((isForceVoltage) ? VI_FORCE_V : VI_FORCE_I), test.forceInit, test.forceRange, test.clampMax, test.clampMin));
        VERBOSE(VI.SetTransientLimits(allViPins, ((isForceVoltage) ? VI_MEASURE_V : VI_MEASURE_I), test.limMode, test.highLim, test.lowLim));
        VERBOSE(TIME.Wait(10e-3));
        VERBOSE(VI.ReadAlarms(allViPins));
        VERBOSE_CHECK_EQUAL(allViPins, VI_ALARM_NONE, (ALARM_MASK & VI.ReadAlarms(allViPins, 0)));

        // Force above VI_ALARM_TRANSIENT_HIGHLIMIT and ensure high alarm set
        VERBOSE(VI.Force(allViPins, ((isForceVoltage) ? VI_FORCE_V : VI_FORCE_I), test.forceHighLim, test.forceRange, test.clampMax, test.clampMin));
        VERBOSE(TIME.Wait(10e-3));
        VERBOSE(VI.ReadAlarms(allViPins));
        VERBOSE_CHECK_EQUAL(allViPins, ((test.limMode == VI_TRANSIENT_TRIP_LOW || test.limMode == VI_TRANSIENT_TRIP_NONE) ? VI_ALARM_NONE : VI_ALARM_TRANSIENT_HIGHLIMIT), (ALARM_MASK & VI.ReadAlarms(allViPins, 0)));

        // Force below VI_ALARM_TRANSIENT_LOWLIMIT and ensure low alarm set
        VERBOSE(VI.Force(allViPins, ((isForceVoltage) ? VI_FORCE_V : VI_FORCE_I), test.forceLowLim, test.forceRange, test.clampMax, test.clampMin));
        VERBOSE(TIME.Wait(10e-3));
        VERBOSE(VI.ReadAlarms(allViPins));
        VERBOSE_CHECK_EQUAL(allViPins, ((test.limMode == VI_TRANSIENT_TRIP_HIGH || test.limMode == VI_TRANSIENT_TRIP_NONE) ? VI_ALARM_NONE : VI_ALARM_TRANSIENT_LOWLIMIT), (ALARM_MASK & VI.ReadAlarms(allViPins, 0)));

        // Restore default conditions
        VERBOSE(VI.SetTransientLimits(allViPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
        VERBOSE(VI.DisableTransientDetect(allViPins));
        if (isForceVoltage) VERBOSE(VI.Force(allViPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF));
        else VERBOSE(VI.Force(allViPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        VERBOSE(VI.Wait(allViPins));
      }
    }

    // Restore to default caches and hw state
    VERBOSE(VI.Force(allViPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(allViPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    VERBOSE(VI.Gate(allViPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(allViPins));
  }
}

TEST(TestSpr191611)
{
  PrintTestName();
  if (gangMultiplier != 4) {
    std::cout << "Only run this case on static Gangby4 HUT, skip other tests...\n";
    return;
  }
  subTestHeader("SPR 191611 test case, setRails on pin1 which are static gangby4 and pin5 which are dynamic stackby4");

  const PinML pin1("pin1Bh"); // 10Ohm static gangby4
  VERBOSE(VI.SetRailsV(pin1, 25, -25));

  const PinML pin5("pin5Ah"); // 4KOhm
  const PinML pin6("pin6Ah"); // 4KOhm
  const PinML pin7("pin7Ah"); // 4KOhm
  const PinML pin8("pin8Ah"); // 4KOhm
  const double resistor(4e3);
  const unsigned samples(10);
  const double miRange(50e-3);

  VERBOSE(VI.SetConfigIndependent(pin5));
  VERBOSE(VI.SetRailsV(pin5+pin6+pin7+pin8, 60, -1, VI_RAILS_POSITIVE));

  VERBOSE(VI.SetConfig(pin5, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX));
  VERBOSE(VI.SetRailsV(pin5, FPVI_VOLTAGE_MAX * 4, -1));
  VERBOSE(VI.SetMeasureSamples(pin5, samples));
  VERBOSE(VI.SetMeasureDelay(pin5, 5.0e-6));
  VERBOSE(VI.Connect(pin5, VI_TO_DUT, VI_MODE_REMOTE));
  VERBOSE(VI.Gate(pin5, VI_GATE_ON));
  VERBOSE(VI.SetMeasureVRange(pin5, FPVI_VOLTAGE_MAX * 4));

  {
    const double forceV(60.0);
    const double expMi(forceV / resistor);
    VI.Force(pin5, VI_FORCE_V, forceV, 240_V, miRange, miRange, -miRange, UTL_VOID);
    FloatM1D vResultM1D, iResultM1D;
    VERBOSE(VI.MeasureVAverage(pin5, vResultM1D, forceV));
    VERBOSE(VI.MeasureIAverage(pin5, iResultM1D, expMi));

    VERBOSE_CHECK_CLOSE(pin5, forceV, vResultM1D, forceV * PRECISION);
    VERBOSE_CHECK_CLOSE(pin5, expMi, iResultM1D, expMi * PRECISION);
  }
  {
    const double forceV(120.0);
    const double expMi(forceV / resistor);
    VI.Force(pin5, VI_FORCE_V, forceV, 240_V, miRange, miRange, -miRange, UTL_VOID);
    FloatM1D vResultM1D, iResultM1D;
    VERBOSE(VI.MeasureVAverage(pin5, vResultM1D, forceV));
    VERBOSE(VI.MeasureIAverage(pin5, iResultM1D, expMi));

    VERBOSE_CHECK_CLOSE(pin5, forceV, vResultM1D, forceV * PRECISION);
    VERBOSE_CHECK_CLOSE(pin5, expMi, iResultM1D, expMi * PRECISION);
  }
  {
    const double forceV(180.0);
    const double expMi(forceV / resistor);
    VI.Force(pin5, VI_FORCE_V, forceV, 240_V, miRange, miRange, -miRange, UTL_VOID);
    FloatM1D vResultM1D(1), iResultM1D;
    VERBOSE(VI.MeasureVAverage(pin5, vResultM1D, forceV));
    VERBOSE(VI.MeasureIAverage(pin5, iResultM1D, expMi));

    VERBOSE_CHECK_CLOSE(pin5, forceV, vResultM1D, forceV * PRECISION);
    VERBOSE_CHECK_CLOSE(pin5, expMi, iResultM1D, expMi * PRECISION);
  }
  
  VERBOSE(VI.Force(pin5, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, miRange, miRange, -miRange, UTL_VOID));
  VERBOSE(TIME.Wait(5_ms));
  VERBOSE(VI.Gate(pin5, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(pin5));
    
  VERBOSE(VI.SetMeasureVRange(pin5, FPVI_FVRANGE_DEF)); 
  VERBOSE(VI.SetConfigIndependent(pin5));

  // just follow how test case does
  VERBOSE(VI.Force(pin5+pin6+pin7+pin8, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, miRange, miRange, -miRange, UTL_VOID));
  VERBOSE(TIME.Wait(5_ms));
  VERBOSE(VI.Gate(pin5+pin6+pin7+pin8, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(pin5+pin6+pin7+pin8));
}
