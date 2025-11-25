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
#include <unit_test/LtxUtso.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  bool isDebug() {
    static bool debug = !!::getenv("LOADBOARD_DEBUG");
    return debug;
  }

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
  const double DEFAULT_INVALID_MEASURE_VALUE(2e33);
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
  const unsigned int MIN_WAVEFORM_LOOP_COUNT(1);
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
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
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
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-testTEST(Defaults)
TEST(Defaults)
{
  // run on simulator only
  if (!isSim())
    return;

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
      CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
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
      CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

      // test again after sot
      dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    }

    // no need to test using single pin to test get default values
    // test using single pin performed when testing get API's
  }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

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
    // test VI_MODE_REMOTE for LSMode
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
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

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
TEST(Constraints)
{
  // run on simulator only
  if (!isSim())
    return;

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
    CHECK_EQUAL(DEFAULT_VOLTAGE, fmin);

    VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(-DEFAULT_VOLTAGE, fmax);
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

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate viHdviEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viHdviEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
  // run on simulator only
  if (!isSim())
    return;

  enum { gangSize = 4, VIConnectModeSize = 1, VIGateModeSize = 3 };
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_REMOTE_HIZ };

  for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
    PinML const pins(pinGroups[gangIdx]);

    // Config - none

    // Connect

    VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL); 
    for (int mdx = 0; mdx < VIConnectModeSize; ++mdx)
      VI.Connect(pins, VI_TO_DUT, modes[mdx]);

    VI.ConnectMS(pins);
    VI.GetMSState(pins);
    VI.DisconnectMS(pins);
    VI_GATE_MODE gateModes[VIGateModeSize] = {VI_GATE_NO_AUTO_OFF, VI_GATE_AUTO_OFF, VI_GATE_TRIGGERED};
    for (int gdx = 0; gdx < VIGateModeSize; ++gdx)
      VI.SetGateMode(pins, gateModes[gdx]);
    VI.GetGateMode(pins);
    VI.SetGateTime(pins, 1.0);
    VI.GetGateTime(pins);
    VI.ConnectSourceTrigger(pins, VI_TRIGGER_GATE, "TestingSync");
    VI.DisconnectSourceTrigger(pins, VI_TRIGGER_GATE);
    VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_GATE);

    // Clamp/Force - none
 
    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
    VI.ForceV(pins, 0.1);
    VI.ForceI(pins, 0.01);
    VI.Disconnect(pins);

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
    VI.GetRippleGain(pins);

    // Compensation

    VI.SetBandwidth(pins, 1.0);
    VI.SetAmmeterCompensation(pins, true);
    VI.SetBandwidthFactors(pins, 1.0, 1.0, 1.0);
    VI.GetBandwidth(pins);
    VI.GetAmmeterCompensationState(pins);
    int numPins(pins.GetNumPins());
    FloatM1D time1(numPins);
    FloatM1D time2(numPins);
    FloatM1D gain(numPins);
    VI.GetBandwidthFactors(pins, time1, time2, gain);

    // Miscellaneous

    VI.EnableAutomaticRails(pins);

    // Waveform

    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
    double const startLevel(0.0);
    double const stopLevel(3.4);
    unsigned int const samples(100);
    VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
    VI.LoadWaveform("RampWaveform");
    VI.SelectWaveform("RampWaveform", pins);
    VI.PrepareWaveform();
    VI.StartWaveform(pins);
    VI.StopWaveform(pins);
    VI.DeleteWaveform("RampWaveform");
    VI.Disconnect(pins);
  } 
}

// Test the Config routines
TEST(Config)
{
  // run both on simulator and tester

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

// Test the Connect routines
TEST(Connect)
{
  // run both on simulator and tester

  enum { VIConnectPathSize = 1, VIConnectHsModeSize = 4, gangSize = 4 };
  const char* pinGroups[gangSize] = {"pinGroupAll1", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE hsModes[VIConnectHsModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM, VI_MODE_THROUGH };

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

    //// check VI_GATE_OFF_HIZ - begin
    for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
      for (int mdx = 0; mdx < VIConnectHsModeSize; ++mdx) {
        // test VI.Connect(PinML, path, mode)
        // test VI.ConnectDZ(PinML, mode)
        VI.Gate(pins, VI_GATE_OFF_HIZ); 
        CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins));
        VI.Connect(pins, paths[pdx], hsModes[mdx]);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.SetSwitchMode(pins, VI_SWITCH_HOT);
        VI.Gate(pins, VI_GATE_ON);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
        CHECK_EQUAL(hsModes[mdx], VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
        CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
      }
    }

    // test Disconnect
    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
    //// check VI_GATE_OFF_HIZ - end

    for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
      for (int mdx = 0; mdx < VIConnectHsModeSize; ++mdx) {
        // test VI.Connect(PinML, path, mode)
        // test VI.ConnectDZ(PinML, mode)
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        VI.Connect(pins, paths[pdx], hsModes[mdx]);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.SetSwitchMode(pins, VI_SWITCH_HOT);
        VI.Gate(pins, VI_GATE_ON);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
        CHECK_EQUAL(hsModes[mdx], VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
        CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
      }
    }

    // test Disconnect
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

    // Test multiple site values
    VIConnectPathM1D pathM1D(pins.GetNumPins());
    VIConnectModeM1D hsModeM1D(pins.GetNumPins());
    VIConnectModeM1D lsModeM1D(pins.GetNumPins());
    pathM1D[SITE_1] = VI_TO_DUT;
    pathM1D[SITE_2] = VI_TO_DUT;
    hsModeM1D[SITE_1] = VI_MODE_LOCAL;
    hsModeM1D[SITE_2] = VI_MODE_THROUGH;
    lsModeM1D[SITE_1] = VI_MODE_LOCAL;
    lsModeM1D[SITE_2] = VI_MODE_REMOTE;


    // test VI.Connect(PinM, path, mode)
    VI.Connect(pins, pathM1D, hsModeM1D);
    CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
    CHECK_EQUAL(hsModeM1D, VI.GetConnectMode(pins));

    // test VI.ConnectDZ(PinM, path, mode)
    VI.ConnectDZ(pins, lsModeM1D);
    CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

    // test Disconnect to restore the pin's setup to default
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
  }
}

// Test the Clamp/Force routines
TEST(Force)
{
  // run both on simulator and tester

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
      double const vforces[vrangeLen] =   {0.0, 2.0, 4.0, 0.0};
      double const vrangeshw[vrangeLen] = {1.8, 3.6, 7.0, 1.8};
      double const iclamp(MAX_CURRENT * gangMultiplier);
      double const iclamphw(MAX_CURRENT * gangMultiplier);
      double const imRange(MAX_CURRENT * gangMultiplier);

      for (int vdx = 0; vdx < vrangeLen; ++vdx) {
        double force = vforces[vdx];
        double rangehw = vrangeshw[vdx];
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
        VI.ForceV(pins, force, force + 0.5);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        CHECK_CLOSE(iclamp, VI.GetClampImax(pins), 1e-10);
        CHECK_CLOSE(-iclamp, VI.GetClampImin(pins), 1e-10);

        if (force) { // no need to test -0 since -0 is 0
          VI.ForceV(pins, -force, -force - 0.5);
          CHECK_CLOSE(-force, VI.GetForceV(pins), 1e-10);
          CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        }

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamp);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        CHECK_CLOSE(iclamphw, VI.GetClampImax(pins), 1e-10);
        CHECK_CLOSE(-iclamphw, VI.GetClampImin(pins), 1e-10);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamp, -iclamp);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
        CHECK_CLOSE(iclamphw, VI.GetClampImax(pins), 1e-10);
        CHECK_CLOSE(-iclamphw, VI.GetClampImin(pins), 1e-10);

        for (int kdx = 0; kdx < forceControlLen; ++kdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(
            pins,
            VI_FORCE_V,
            force,
            force + 0.5, // voltage force range
            imRange, // current measure range
            iclamp,
            -iclamp,
            forceControls[kdx]);

          CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
          CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
          CHECK_CLOSE(iclamphw, VI.GetClampImax(pins), 1e-10);
          CHECK_CLOSE(-iclamphw, VI.GetClampImin(pins), 1e-10);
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
        double rangehw = vrangeshw[vdx];
        VI.ForceV(pins, force);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);

        // Test ForceV(PinML, FloatM1D, FloatM1D)
        VI.ForceV(pins, force, force + 0.5);
        CHECK_CLOSE(force, VI.GetForceV(pins), 1e-10);
        CHECK_CLOSE(rangehw, VI.GetForceVRange(pins), 1e-10);
      }
      VI.SetSource(pins, VI_SOURCE_VIS);
      CHECK_EQUAL(VI_SOURCE_VIS, VI.GetSource(pins));
    }
  }
}

// Test the Measure Rountines: force voltage and measure current to test each resistor
TEST(Loadboard)
{
  // run both on simulator and tester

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

  // test using pinlist
  for (int idx = 0; idx < size; ++idx) {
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
  
    VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);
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
    CHECK_CLOSE(expectedVal, Results, resolution);

    VI.Gate(pin, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pin);
  }
}

// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(VFVMCpuTrigger)
{
  // run both on simulator and tester

  enum { vforceSize = 4, measMethodSize = 2, gangSize = 4 };
  double vForces[vforceSize]  =       { 1.0, 1.2, 3.1, 4.0 };
  double vfRanges[vforceSize] =       { 1.8, 1.8, 3.6, 7.0 };
  double vmRanges[vforceSize] =       { 1.2, 1.2, 3.6, 7.0 };
  double vmRangesChange[vforceSize] = { 1.2, 1.8, 1.8, 3.6 };
  VI_MEASURE_MODE measModes[vforceSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES, VI_MEASURE_SAMPLES };
  int measSamples[vforceSize] = { 1, 1, 4, 4 };
  int measSamplesChange[vforceSize] = { 1, 1, 6, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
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
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);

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

        // start measure
        VI.StartMeasure(
          pins,
          VI_MEASURE_V,
          measModes[forceIdx],
          vmRanges[forceIdx],
          measSamples[forceIdx],
          10e-6);
        CHECK_EQUAL(vfRanges[forceIdx], VI.GetForceVRange(pins));
        CHECK_EQUAL(false, VI.Wait(pins));

        // read measure
        if (measModes[forceIdx] == VI_MEASURE_AVERAGE) {
          VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(1, UnsignedResults);
          VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
          CHECK_CLOSE(expectedVal, Results, resolutionVal);
        } else {
          VI.ReadMeasureCount(pins, UnsignedResults,  utlVoidM1D);
          CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
          FloatM2D M2DResults;
          VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
          CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
        }

        // start auto measure
        VI.StartMeasure(pins, VI_MEASURE_V, measModes[forceIdx]);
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

        // start auto measure
        if (gangIdx == 0 && measModes[forceIdx] == VI_MEASURE_AVERAGE) {
          VI.StartMeasure(pins, VI_MEASURE_V, measModes[forceIdx]);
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
          VI.MeasureVAverage(pins, Results, utlVoidM1D);
          CHECK_CLOSE(expectedVal, Results, resolutionVal);
        }
        else {
          FloatM2D M2DResults;
          VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
          CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
        }
      }
    }
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
  }
}

// Test the Measure Rountines: force voltage and measure diff voltage with CPU trigger
// Note: since odd and even channels are connected together on the loadboard, 
//       the measured diff voltage is zero.
TEST(VFVMDiffCpuTrigger)
{
  // run both on simulator and tester

  // test using pinlist
  PinML odd1Pins("pinGroupOdd1");
  PinML even1Pins("pinGroupEven1");
  PinML all1Pins("pinGroupAll1");

  enum { vforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double vForces[vforceSize]  =       { 1.2, 3.1, 6.5 };
  double vRefForces[vforceSize] =     { 0.5, 0.5, 0.5 }; 
  double vfRanges[vforceSize] =       { 1.8, 3.6, 7.0 };
  double vmRanges[vforceSize] =       { 1.8, 3.6, 7.0 };
  double vmRangesChange[vforceSize] = { 1.2, 1.8, 3.6 };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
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
  VI.Connect(all1Pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(all1Pins, VI_GATE_ON);

  VI.InitializeMeasure(all1Pins);

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      double const expectedVal(isSim() ? 0.0 : (vForces[forceIdx] - vRefForces[forceIdx]));
      double const resolutionVal(expectedVal * 0.1); // 10% of the expected value
      // Clamp/Force setup
      VI.Force(odd1Pins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], 0.256);
      VI.Force(even1Pins, VI_FORCE_V, vRefForces[forceIdx], vfRanges[forceIdx], 0.256);

      for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          // start measure diff
          VI.StartMeasureDiff(
            odd1Pins,
            even1Pins,
            VI_MEASURE_V,
            measModes[modeIdx],
            vmRanges[forceIdx],
            measSamples[sampleIdx],
            10e-6);

          CHECK_EQUAL(even1Pins, VI.GetMeasureRefPins());
          CHECK_EQUAL(false, VI.Wait(odd1Pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.ReadMeasureAverage(odd1Pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
          else {		  
            FloatM2D M2DResults;
            VI.ReadMeasureSamples(odd1Pins, M2DResults, utlVoidM2D);
            CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
          }

          // start auto measure diff
          VI.StartMeasureDiff(odd1Pins, even1Pins, VI_MEASURE_V, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(odd1Pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.ReadMeasureAverage(odd1Pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
          else {
            FloatM2D M2DResults;
            VI.ReadMeasureSamples(odd1Pins, M2DResults, utlVoidM2D);
            CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
          }

          // start and read measure diff
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.MeasureVdiffAverage(odd1Pins, even1Pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
          else {
            FloatM2D M2DResults;
            VI.MeasureVdiffSamples(odd1Pins, even1Pins, M2DResults, utlVoidM2D);
            CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
          }
        }
      }
    }
  }
  VI.Gate(all1Pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(all1Pins);
}

// Test the Measure Rountines: force voltage and measure current with CPU trigger
TEST(VFIMCpuTrigger)
{
  // run both on simulator and tester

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
  
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);

    VI.InitializeMeasure(pins);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      VI.SetMeasureMethod(measMethods[methodIdx]);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        // Clamp/Force setup
        double const vForce(gangIdx == 0 ? vForces[forceIdx] : vGangForces[forceIdx]);
        VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], MAX_ICLAMP * gangMultiplier);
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
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // start auto measure
            VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolution);
            }
            else {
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
}

// Test the Measure Rountines: force current and measure current with CPU trigger
TEST(IFIMCpuTrigger)
{
  // run both on simulator and tester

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
  
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);

    VI.InitializeMeasure(pins);

    VI.SetClampsI(pins, MAX_CURRENT * gangMultiplier);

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
        TIME.Wait(0.001);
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
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // start auto measure
            VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolution);
            }
            else {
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
    VI.Gate(pins, VI_GATE_OFF_HIZ); // include force 0 A
    VI.Disconnect(pins);
  }
}

// Test the Measure Rountines: force current and measure voltage with CPU trigger
TEST(IFVMCpuTrigger)
{
  // run both on simulator and tester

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

    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);

    // Initialize Clamp/Force
    //VI.Force(pins, VI_FORCE_V, 0.0, 7.0, 0.256);
    //VI.Force(pPins, VI_FORCE_I, 0.0, 0.256, 7);

    VI.InitializeMeasure(pins);

    VI.SetClampsI(pins, MAX_CURRENT * gangMultiplier);

    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      VI.SetMeasureMethod(measMethods[methodIdx]);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
        double const iForce((gangIdx == 0 ? iForces[forceIdx] : iGangForces[forceIdx]) * gangMultiplier);
        double const ifRange(ifRanges[forceIdx] * gangMultiplier);
        // Clamp/Force setup
        VI.Force(pins, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
        TIME.Wait(0.001);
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
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // start auto measure
            VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolution);
            }
            else {
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults, resolution);
            }

            // change measure samples
            VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureVAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolution);
            }
            else {
              FloatM2D M2DResults;
              VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults , resolution);
            }
          }
        }
      }
    }
    VI.Gate(pins, VI_GATE_OFF_HIZ); // include force 0 A
    VI.Disconnect(pins);
  }
}

// Test the Measure routines
TEST(Waveform)
{
  // run both on simulator and tester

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

    //// Test the Measure routines with VI_FORCE_I - start

    //// Test Sine waveform with VI_FORCE_I - start
    {
      double const amplitude(0.0017 * gangMultiplier); // 1.7 mA
      double const offset(0.0);
      double const freq(1000); // 1 KHz
      double const phase(0.5); 
      unsigned int const samples(1024);
      double const iForce(0.0); // 0 A
      double const ifRange(8e-3 * gangMultiplier); // 8 mA for non-gang
      double const iClamp(256e-3 * gangMultiplier); // 256 mA for non-gang
      VI.DefineSineWaveform("SineWaveform1", pins, amplitude, offset, freq, phase, samples, VI_FORCE_I);
      CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform1"));
      CHECK_EQUAL(VI_FORCE_I, VI.GetWaveformForceType("SineWaveform1"));
      CHECK_EQUAL(amplitude, VI.GetSineWaveformAmplitude("SineWaveform1"));
      CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform1"));
      CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform1"));
      CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform1"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform1"));
      // set the force range to match the waveform range before starting waveform
      VI.Force(pins, VI_FORCE_I, iForce, ifRange, iClamp);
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
      VI.SetWaveformRange("ArbitraryWaveform1", ifRange);
      unsigned int const samples(16);
      FloatS1D dataS1D(samples);
      RWFloatS1DIter dataS1DItr(dataS1D.Begin());
      for (unsigned int i = 0; i < samples; ++i, ++dataS1DItr) {
        (*dataS1DItr) = -0.0017 + i * (0.0018/samples);
      }
      FloatM1D dataM1D(dataS1D);
      VI.LoadWaveform("ArbitraryWaveform1", dataM1D);
      CHECK_CLOSE(ifRange, VI.GetWaveformRange("ArbitraryWaveform1", pins), 0.000001);
      VI.SelectWaveform("ArbitraryWaveform1", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
    }
  
    VI.DeleteAllWaveforms();
    //// Test Arbitrary waveform - with VI_FORCE_I - end

    //// Test the Measure routines with VI_FORCE_I - end

    // Test Sine waveform
    {
      FloatM amplitudeM;
      amplitudeM[SITE_1] = 2.3;
      amplitudeM[SITE_2] = 2.6;
      double const offset(0.5);
      double const freq(1000);
      double const phase(0.15);
      unsigned int samples(1024);
      double const vForce(0.0);
      double const vfRange(3.6);
      double const iClamp(0.2 * gangMultiplier);
      VI.DefineSineWaveform("SineWaveform", pins, amplitudeM, offset, freq, phase, samples, VI_FORCE_V);
      CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("SineWaveform"));
      CHECK_EQUAL(amplitudeM, VI.GetSineWaveformAmplitude("SineWaveform"));
      CHECK_EQUAL(offset, VI.GetSineWaveformOffset("SineWaveform"));
      CHECK_EQUAL(phase, VI.GetSineWaveformPhase("SineWaveform"));
      CHECK_EQUAL(freq, VI.GetSineWaveformFrequency("SineWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("SineWaveform"));
      // set the force range to match the waveform range before starting waveform
      VI.Force(pins, VI_FORCE_V, vForce, vfRange, iClamp);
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
      VI.LoadWaveform("TriangleWaveform");
      VI.SelectWaveform("TriangleWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
    }

    // Test Arbitrary waveform
    {
      waveformNames.push_back("ArbitraryWaveform");
      VI.ForceV(pins, 0.0, 7.0);
      VI.DefineWaveform ("ArbitraryWaveform", pins);
      CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("ArbitraryWaveform"));
      VI.SetWaveformRange("ArbitraryWaveform", 7.0);
      unsigned int const samples(16);
      FloatS1D dataS1D(samples);
      RWFloatS1DIter dataS1DItr(dataS1D.Begin());
      for (unsigned int i = 0; i < samples; ++i, ++dataS1DItr) {
        (*dataS1DItr) = -7 + i * (14.0/samples);
      }
      FloatM1D dataM1D(dataS1D);
      VI.LoadWaveform("ArbitraryWaveform", dataM1D);
      CHECK_EQUAL(7.0, VI.GetWaveformRange("ArbitraryWaveform", pins));
      VI.SelectWaveform("ArbitraryWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);
      VI.StopWaveform(pins);
    }
    StringS1D outputWaveformNames = VI.GetWaveformNames(pin);
    for (int idx = 0; idx < 3; ++idx) {
      std::string const waveformName(outputWaveformNames[idx]);
      CHECK_EQUAL(waveformNames[idx], waveformName);
    }
    VI.DeleteAllWaveforms();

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
        double const waveformRange(3.0);
        double const waveformSampleRate(freq * samples);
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
        VI.SetWaveformLoopCount("SineWaveform", 1);
        CHECK_EQUAL(1, VI.GetWaveformLoopCount("SineWaveform"));
        CHECK_EQUAL(waveformSampleRate, VI.GetWaveformSampleRate("SineWaveform", pins));
      }

      { // ramp waveform
        double const startLevel(0.0);
        double const stopLevel(3.4);
        unsigned int const samples(16);
        double const waveformRange(6.0); 
        double const waveformSampleRate(10000.0);
        VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
        CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
        CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
        CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform"));
        CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform"));
        CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform"));
        VI.SetWaveformRange("RampWaveform", waveformRange);
        VI.LoadWaveform("RampWaveform");
        CHECK_EQUAL(waveformRange, VI.GetWaveformRange("RampWaveform", pins));
        VI.SetWaveformLoopCount("RampWaveform", 1);
        CHECK_EQUAL(1, VI.GetWaveformLoopCount("RampWaveform"));
        VI.SetWaveformSampleRate("RampWaveform", waveformSampleRate);
        CHECK_EQUAL(waveformSampleRate, VI.GetWaveformSampleRate("RampWaveform", pins));
      }

      double const iClamp(0.2 * gangMultiplier);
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


// Test the Measure routines
TEST(Compensation)
{
  // run both on simulator and tester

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

// Test the miscellaneous routines
TEST(Miscellaneous)
{
  // run both on simulator and tester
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
    VI.SetAccuracy(pins, VI_ACCURACY_LOW);
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  }
}

// Test the ripple routines
TEST(Ripple)
{
  // run both on simulator and tester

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

// Use scope to look at waveforms since the external trigger is not supported yet
TEST(WaveformWithScope)
{
  // run both on simulator and tester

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

      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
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
      VI.LoadWaveform("SineWaveform");
      VI.SetWaveformLoopCount("SineWaveform", 1);
      CHECK_EQUAL(1, VI.GetWaveformLoopCount("SineWaveform"));
      VI.SelectWaveform("SineWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      VI.StopWaveform(pins);

      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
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
      VI.Force(pins, VI_FORCE_V, 2.0, 3.0, iClamp);
      TIME.Wait(0.001);
#endif

      double const amplitude(1.3);
      double const offset(1.4);
      double const freq(1000);
      double const phase(0.15);
      unsigned int samples(16);
      double const waveformRange(3.0);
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
      VI.SetWaveformLoopCount("SineWaveform", 1);
      CHECK_EQUAL(1, VI.GetWaveformLoopCount("SineWaveform"));
      VI.SelectWaveform("SineWaveform", pins);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      VI.StopWaveform(pins);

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

      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);

      double const startLevel(1.0);
      double const stopLevel(2.6);
      unsigned int const samples(16);
      double const waveformRange(3.6);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
      CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform"));
      CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform"));
      VI.SetWaveformRange("RampWaveform", waveformRange);
      VI.LoadWaveform("RampWaveform");
      CHECK_EQUAL(waveformRange, VI.GetWaveformRange("RampWaveform", pins));
      VI.SetWaveformLoopCount("RampWaveform", 1);
      CHECK_EQUAL(1, VI.GetWaveformLoopCount("RampWaveform"));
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

      VI.Force(pins, VI_FORCE_V, 0.0, 6.0, iClamp);

      double const startLevel(0.0);
      double const stopLevel(3.4);
      unsigned int const samples(16);
      double const waveformRange(6.0);
      double const waveformSampleRate(10000.0);
      VI.DefineRampWaveform ("RampWaveform", pins, startLevel, stopLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
      CHECK_EQUAL(startLevel, VI.GetRampWaveformStartLevel("RampWaveform"));
      CHECK_EQUAL(stopLevel, VI.GetRampWaveformStopLevel("RampWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("RampWaveform"));
      VI.SetWaveformRange("RampWaveform", waveformRange);
      VI.LoadWaveform("RampWaveform");
      CHECK_EQUAL(waveformRange, VI.GetWaveformRange("RampWaveform", pins));
      VI.SetWaveformLoopCount("RampWaveform", 1);
      CHECK_EQUAL(1, VI.GetWaveformLoopCount("RampWaveform"));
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

      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);

      double const startLevel(0.2);
      double const peakLevel(2.7);
      unsigned int const samples(16);
      double const waveformRange(3.6);
      VI.DefineTriangleWaveform ("TriangleWaveform", pins, startLevel, peakLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
      CHECK_EQUAL(startLevel, VI.GetTriangleWaveformStartLevel("TriangleWaveform"));
      CHECK_EQUAL(peakLevel, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("TriangleWaveform"));
      VI.SetWaveformRange("TriangleWaveform", waveformRange);
      VI.LoadWaveform("TriangleWaveform");
      CHECK_EQUAL(waveformRange, VI.GetWaveformRange("TriangleWaveform", pins));
      VI.SetWaveformLoopCount("TriangleWaveform", 1);
      CHECK_EQUAL(1, VI.GetWaveformLoopCount("TriangleWaveform"));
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

      VI.Force(pins, VI_FORCE_V, 0.0, 6.0, iClamp);

      double const startLevel(0.0);
      double const peakLevel(3.2);
      unsigned int const samples(16);
      double const waveformRange(6.0);
      double const waveformSampleRate(10000.0);
      VI.DefineTriangleWaveform ("TriangleWaveform", pins, startLevel, peakLevel, samples);
      CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
      CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
      CHECK_EQUAL(startLevel, VI.GetTriangleWaveformStartLevel("TriangleWaveform"));
      CHECK_EQUAL(peakLevel, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"));
      CHECK_EQUAL(samples, VI.GetWaveformSamples("TriangleWaveform"));
      VI.SetWaveformRange("TriangleWaveform", waveformRange);
      VI.LoadWaveform("TriangleWaveform");
      CHECK_EQUAL(waveformRange, VI.GetWaveformRange("TriangleWaveform", pins));
      VI.SetWaveformLoopCount("TriangleWaveform", 1);
      CHECK_EQUAL(1, VI.GetWaveformLoopCount("TriangleWaveform"));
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

      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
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

      double const waveformRange(3.6);

      VI.DefineWaveform ("ArbitraryWaveformVis", pins);
      CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("ArbitraryWaveformVis"));
      VI.SetWaveformRange("ArbitraryWaveformVis", waveformRange);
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
      CHECK_EQUAL(waveformRange, VI.GetWaveformRange("ArbitraryWaveformVis", pins));
      VI.SetWaveformLoopCount("ArbitraryWaveformVis", 1);
      CHECK_EQUAL(1, VI.GetWaveformLoopCount("ArbitraryWaveformVis"));

      VI.SelectWaveform("ArbitraryWaveformVis", pins, 1, 15);
      VI.PrepareWaveform();
      VI.StartWaveform(pins);

      TIME.Wait(0.100);

      VI.StopWaveform(pins);

      TIME.Wait(0.005);

      VI.Force(pins, VI_FORCE_V, 0.0, 3.6, iClamp);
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
      double const waveformRange(3.0);
      double const waveformSampleRate(10000.0);

      VI.DefineWaveform ("PasArbitraryWaveform", pins);
      CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("PasArbitraryWaveform"));
      VI.SetWaveformRange("PasArbitraryWaveform", waveformRange);

      VI.LoadWaveform("PasArbitraryWaveform", dataS1D);
      CHECK_EQUAL(waveformRange, VI.GetWaveformRange("PasArbitraryWaveform", pins));
      VI.SetWaveformLoopCount("PasArbitraryWaveform", 1);
      CHECK_EQUAL(1, VI.GetWaveformLoopCount("PasArbitraryWaveform"));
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

// Use scope to look at waveforms since the external trigger is not supported yet
TEST(PasWaveformWithOddEvenChannelsAcrossSites)
{
  if (!isSim()) {

    PinML const pins("pinGroupAll3");
    VI.SetSource(pins, VI_SOURCE_PAS);

    FloatM1D vForce(pins.GetNumPins());
    vForce[SITE_1] = 0.0;
    vForce[SITE_2] = 0.0;
    FloatM1D vfRange(pins.GetNumPins());
    vfRange[SITE_1] = 3.0;
    vfRange[SITE_2] = 6.0;
    FloatM1D ifClamp(pins.GetNumPins());
    ifClamp[SITE_1] = DEFAULT_ICLAMP;
    ifClamp[SITE_2] = DEFAULT_ICLAMP;
    FloatM waveformRange;
    waveformRange[SITE_1] = 3.0;
    waveformRange[SITE_2] = 6.0;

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
    VI.SetWaveformLoopCount("SineWaveform", 1);
    CHECK_EQUAL(1, VI.GetWaveformLoopCount("SineWaveform"));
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
