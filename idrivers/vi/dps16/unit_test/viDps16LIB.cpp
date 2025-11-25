//-----------------------------------------------------------------------------
// viDps16LIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the dps16 driver.
// Requires a tester with at least 1 dps16 board, in order to pass.
// The viDps16EUT.uno/viDps16HUT.una file must be adjusted to match the dps16 board in the
// particular tester.
//
// This is a 4 sites program.
//
//   Diamond     Unison    Gang by     Resistor
//   Channels    Channels  1 2 4 8     Values
//   ------------------------------------------
//   0           1         x x x x     None
//   1           2         x           None
//   2           3         x x         None
//   3           4         x           None
//   4           5           x x x     None
//   6           7           x         None
//   8           9         x x x x     None
//   9           10        x           None
//   10          11        x x x       None
//   11          12        x           None
//   12          13          x x x     None
//   14          15          x         None
//
//   Pins        Unison    Gang by 1
//               Channels  (no gang)
//   ------------------------------------------
//   pin1        1, 9      x
//   pin2        2, 10     x
//   pin3        3, 11     x
//   pin4        4, 12     x
//
//   Pins        Unison    Gang by
//               Channels    2 4 8
//   ------------------------------------------
//   pin1        1, 9        x x x
//   pin2        3, 11       x
//   pin3        5, 13       x x
//   pin4        7, 15       x
//
//   PinGroups   Pins
//   ------------------------------------------
//   pinGroup1   pin1, pin2, pin3, pin4 (Gang by 1 = no gang)
//   pinGroup1   pin1, pin2, pin3, pin4 (Gang by 2)
//   pinGroup1   pin1, pin2             (Gang by 4)
//   pinGroup1   pin1                   (Gang by 8)
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include "testerbus/manager/TesterBusIf.h"

#include "DPS16.h"

#include <unit_test/LtxUtso.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *getDriverManager() {
    static UTL_DRIVER_MANAGER *dMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    return dMgr;
  }
  double gangMultiplier = 1.0;

  // return true is on simulator
  bool isSim() {
    UTL_DRIVER_MANAGER *dvrMgr = getDriverManager();
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("PHX_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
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
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  DumpDebug0("ExtendedValidation");
  char const pinname[] = "pinGroup1";
  char const IUname[] = "dps16";
  char const drivername[] = "dps16";

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);
  UTL_DRIVER_MANAGER *dvrMgr = getDriverManager();
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);

  // retrieve gangMultiplier
  Expression expr("GangMultiplier");
  gangMultiplier = expr.GetFloatValue().GetScalarValue();
  std::cout << "Testing in ";
  if (gangMultiplier < 2)
    std::cout << "non-ganged";
  else
    std::cout << "gang by " << static_cast<int>(gangMultiplier);
  std::cout << " mode."<<std::endl;
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-testTEST(Defaults)
TEST(Defaults)
{
  DumpDebug0("Defaults");
  // run both on simulator amd tester

  PinML pins("pinGroup1");
  CHECK(pins.Valid());

  // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
  for (int cnt = 0; cnt < 2; ++cnt) {
    // Config
    CHECK_EQUAL(DPS16_VFORCE_MAX, VI.GetConfigV(pins));
    CHECK_EQUAL(DPS16_IRANGE_2A * gangMultiplier, VI.GetConfigI(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    // Connect
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));

    // Force / Clamps
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(0.0, VI.GetForceV(pins));
    CHECK_EQUAL(DPS16_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(DPS16_ICLAMP_MIN * gangMultiplier, VI.GetClampImax(pins));
    CHECK_EQUAL(0.0, VI.GetClampImin(pins));

    // Measure
    CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);
    CHECK_EQUAL(DPS16_MEAS_8V_RANGE, VI.GetMeasureVRange(pins));
    CHECK_CLOSE(DPS16_IRANGE_2MA * gangMultiplier, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_EQUAL(DPS16_SAMPLES_MIN, VI.GetMeasureSamples(pins));
    CHECK_CLOSE(DPS16_SAMPLE_INTERVAL_MIN, VI.GetMeasureDelay(pins), 1e-10);
    CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(1990.0, VI.GetMeasureFilterFrequency(pins));
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());

    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

    // Compensation
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));

    // Misc
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
    CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
    CHECK_EQUAL(6.0, VI.GetRailVmax(pins));
    CHECK_EQUAL(0.0, VI.GetRailVmin(pins));
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

    // test again after sot
    UTL_DRIVER_MANAGER *dvrMgr = getDriverManager();
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  }
}  // TEST(Defaults)

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  DumpDebug0("NoOp");
  // run on simulator only
  if (!isSim())
    return;

  PinML pins("pinGroup1");

  // Config

  VI.SetConfig(pins, 0.0, 0.0);
  CHECK_EQUAL(DPS16_VFORCE_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(DPS16_IRANGE_2A * gangMultiplier, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfig(pins, 3.0, 0.01, VI_CONFIG_PULSED);
  CHECK_EQUAL(DPS16_VFORCE_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(DPS16_IRANGE_2A * gangMultiplier, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfigIndependent(pins);
  CHECK_EQUAL(DPS16_VFORCE_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(DPS16_IRANGE_2A * gangMultiplier, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  // Connect
  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));

  enum { VIMeasureTriggerTypeSize = 2, VISourceTriggerTypeSize = 3 };
  VI_TRIGGER_TYPE triggerTypes[VISourceTriggerTypeSize] = {VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
  for (int mtdx = 0; mtdx < VIMeasureTriggerTypeSize; ++mtdx)
  {
    VI.DisconnectMeasureTrigger(pins, triggerTypes[mtdx]);
  }
  for (int stdx = 0; stdx < VISourceTriggerTypeSize; ++stdx)
  {
    VI.DisconnectSourceTrigger(pins, triggerTypes[stdx]);
  }
  // Measure
  VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, 1990.0);
  CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
  VI.SetSamplesAverageCount(pins, 1);
  VI.ClearMeasurements(pins);

  // Compensation
  VI.SetDefaultBandwidth(pins);
  // Test VI_COMPENSATION_TYPE
  VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, 10e-9);
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
  VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, 0.0);
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));

  // Miscellaneous
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(false, VI.WaitForCharge(pins));
  CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
  VI.SetRailsV(pins, 4.0, 1.0);
  CHECK_EQUAL(6.0, VI.GetRailVmax(pins));
  CHECK_EQUAL(0.0, VI.GetRailVmin(pins));
  VI.SetRailsV(pins, 1.0, 2.0, VI_RAILS_POSITIVE);
  CHECK_EQUAL(6.0, VI.GetRailVmax(pins));
  CHECK_EQUAL(0.0, VI.GetRailVmin(pins));
  VI.SetRailsV(pins, 6.0, 0.0, VI_RAILS_NEGATIVE);
  VI.SetRailsV(pins, 6.0, 0.0, VI_RAILS_BALANCED);
  VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
}

// Test the Constraints routines
TEST(Constraints)
{
  DumpDebug0("Constraints");
  // run on simulator only
  if (!isSim())
    return;

  PinML pins("pinGroup1");
/*
  VI_CONSTR_CLOAD,        // load capacitance (FloatS1D)
*/
  // Config

  // Connect

  // Force
  FloatS1D fmin, fmax;
  UnsignedS1D minUnsigned, maxUnsigned;

  VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
  CHECK_EQUAL(DPS16_VFORCE_MAX, fmax);
  CHECK_EQUAL(DPS16_VFORCE_MIN, fmin);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(DPS16_ICLAMP_MAX * gangMultiplier, fmax);
  CHECK_EQUAL(0.0, fmin);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(0.0, fmax);
  CHECK_EQUAL((SYS.GetProgramFileName().Length() != 0) ? 0 : -std::numeric_limits<float>::max(), fmin);

  VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
  CHECK_EQUAL(DPS16_MEAS_8V_RANGE, fmax);
  CHECK_EQUAL(0.0, fmin);

  VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
  CHECK_EQUAL(DPS16_IRANGE_2A * gangMultiplier, fmax);
  CHECK_EQUAL(0.0, fmin);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, maxUnsigned, minUnsigned);
  CHECK_EQUAL(DPS16_SAMPLES_MAX, maxUnsigned);
  CHECK_EQUAL(DPS16_SAMPLES_MIN, minUnsigned);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK_EQUAL(DPS16_SAMPLE_INTERVAL_MAX, fmax);
  CHECK_EQUAL(DPS16_SAMPLE_INTERVAL_MIN, fmin);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
  CHECK_EQUAL(DPS16_VFORCE_MAX, fmax);
  CHECK_EQUAL(0.0, fmin);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK_EQUAL(DPS16_IRANGE_2A * gangMultiplier, fmax);
  CHECK_EQUAL(0.0, fmin);
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate viDps16EUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viDps16EUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
  DumpDebug0("NegativeTests");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroup1");

  // Config - none

  // Connect

  enum { VIConnectModeSize = 4, VIGateModeSize = 3, VIMeasureTriggerTypeSize = 2, VISourceTriggerTypeSize = 3 };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE_HIZ, VI_MODE_VM, VI_MODE_THROUGH };

  VI.Connect(pins, VI_LOOPBACK, VI_MODE_REMOTE);
  for (int mdx = 0; mdx < VIConnectModeSize; ++mdx)
    VI.Connect(pins, VI_TO_DUT, modes[mdx]);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);

  VI.ConnectMS(pins);
  VI.DisconnectMS(pins);
  ConnectStateM1D csv = VI.GetMSState(pins);
  CHECK(csv == (int)UTL_VOID_VALUE);
  VI.Gate(pins, VI_GATE_OFF_HIZ);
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
  DIGITAL.ConnectSyncRefTrigger("Sync1", "mixPin", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

  VI_TRIGGER_TYPE triggerTypes[VISourceTriggerTypeSize] = {VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
  for (int mtdx = 0; mtdx < VIMeasureTriggerTypeSize; ++mtdx)
  {
    VI.ConnectMeasureTrigger(pins, triggerTypes[mtdx], "Sync1");
    csv = VI.GetMeasureTriggerConnectState(pins, triggerTypes[mtdx]);
    CHECK(csv == (int)UTL_VOID_VALUE);
    StringS1D sv = VI.GetMeasureTriggerSyncRef(pins, triggerTypes[mtdx]);
    CHECK(sv == "");
  }
  for (int stdx = 0; stdx < VISourceTriggerTypeSize; ++stdx)
  {
    VI.ConnectSourceTrigger(pins, triggerTypes[stdx], "Sync1");
    csv = VI.GetSourceTriggerConnectState(pins, triggerTypes[stdx]);
    CHECK(csv == (int)UTL_VOID_VALUE);
    StringS1D sv = VI.GetSourceTriggerSyncRef(pins, triggerTypes[stdx]);
    CHECK(sv == "");
  }
  DIGITAL.DisconnectSyncRef("Sync1");

  // Clamp/Force - none
  VI.ForceI(pins, 0.1);
  VI.ForceI(pins, 0.2, 2.0);
  fv = VI.GetForceIRange(pins);
  CHECK(fv == UTL_VOID_VALUE);
  fv = VI.GetForceIRange(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VI.ForceV(pins, 2.0, 1.9); // must comply with force <= range, imitate user constraints test
  {
    FloatM1D value(pins.GetNumPins(), 1.0);
    value[SITE_1][0] = 2.0;
    VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), 1.9)); // must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(0.0, VI.GetForceV(pins));
  }
  VI.Force(pins,VI_FORCE_I, 0.1, 2.0, 3.0);

  VI.Force(pins,VI_FORCE_V, 1.0, 2.0, 2.0, 0.0, 1.0, UTL_VOID);

    // FAIL under extended validation:  
    ////////////////////////////////////////////////////////////////////////////////
    UTL_DRIVER_MANAGER::SetExtendedValidation(true);
    EV_CURTP->SetExtendedValidationMode(true);
    VI.Force(pins,VI_FORCE_V, 1.0, 2.0, 2.0, 0.0, 1.0, UTL_VOID);
    UTL_DRIVER_MANAGER::SetExtendedValidation(false);
    EV_CURTP->SetExtendedValidationMode(false);

  // Measure
  FloatM1D ResultsM1D;
  FloatM2D ResultsM2D;
  VI.MeasureVdiffAverage(pins, pins, ResultsM1D, 3.0);
  VI.MeasureVdiffSamples(pins, pins, ResultsM2D, 3.0);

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
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 7.0, 1, 1.0);
  VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
  VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);
  VI.GetMeasureRefPins();


  // Ripple

  enum { VIRippleConnectPathSize = 5 };
  VI_RIPPLE_CONNECT_PATH  rippleConnPaths[VIRippleConnectPathSize] = {
    VI_RIPPLE_TO_DUT,
    VI_RIPPLE_TO_DUT_DIFF,
    VI_RIPPLE_TO_ABUS,
    VI_RIPPLE_TO_ABUS_DIFF,
    VI_RIPPLE_SOURCE };
  for (int rdx = 0; rdx < VIRippleConnectPathSize; ++rdx) {
    VI.ConnectRipple(pins, rippleConnPaths[rdx], VI_RIPPLE_NONINVERTED);
  }
  VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_INVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);
  VI.DisconnectRipple(pins);
  VIRippleConnectPathM1D rcpv = VI.GetRippleConnectPath(pins);
  CHECK(rcpv == (int)UTL_VOID_VALUE);
  VIRippleModeM1D rmv = VI.GetRippleMode(pins);
  CHECK(rmv == (int)UTL_VOID_VALUE);
  fv = VI.GetRippleGain(pins);
  CHECK(fv == UTL_VOID_VALUE);

  VI.SetRippleGain(pins, 1.0);

  // Waveform
  FloatM1D utlVoidM1D( pins.GetNumPins());
  utlVoidM1D = UTL_VOID;
  enum { VIForceTypeSize = 2 };
  VI_FORCE_TYPE forceType[VIForceTypeSize] = { VI_FORCE_V, VI_FORCE_I };
  for ( int fdx = 0; fdx < VIForceTypeSize; ++fdx)
  {
    VI.DefineWaveform("WaveForm", pins, forceType[fdx]);
    VI.DefineSineWaveform("SineWaveform", pins, 1.3 V, 1.4 V, 1 kHz, 0.15, 16, forceType[fdx]);
    VI.DefineRampWaveform("RampWaveform", pins, 0 V, 3.4 V, 100, forceType[fdx]);
    VI.DefineTriangleWaveform("TriangleWaveform", pins, 0 V, 3.2 V, 100, forceType[fdx]);
  }
  VI.GetWaveformType("WaveForm");
  VI.GetWaveformForceType("WaveForm");
  VI.GetWaveformSamples("WaveForm");
  VI.SetWaveformSampleRate("WaveForm", 10000.0);
  VI.GetWaveformSampleRate("WaveForm", pins);
  VI.SetWaveformRange("WaveForm", 0.01);
  VI.GetWaveformRange("WaveForm", pins);
  VI.SetWaveformLoopCount("WaveForm", 10);
  VI.GetWaveformLoopCount("WaveForm");
  VI.GetSineWaveformAmplitude("SineWaveform");
  VI.GetSineWaveformOffset("SineWaveform");
  VI.GetSineWaveformPhase("SineWaveform");
  VI.GetSineWaveformFrequency("SineWaveform");
  VI.GetRampWaveformStartLevel("RampWaveform");
  VI.GetRampWaveformStopLevel("RampWaveform");
  VI.GetTriangleWaveformStartLevel("TriangleWaveform");
  VI.GetTriangleWaveformPeakLevel("TriangleWaveform");
  VI.LoadWaveform("WaveForm", utlVoidM1D);
  VI.SelectWaveform("WaveForm", pins, 1, 15);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.StopWaveform(pins);
  VI.DeleteWaveform("WaveForm");
  VI.DeleteAllWaveforms();

  // Compensation

  VI.SetBandwidth(pins, 1.0);
  fv = VI.GetBandwidth(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VI.SetAmmeterCompensation(pins, true);
  BoolM1D bv = VI.GetAmmeterCompensationState(pins);
  CHECK(bv == (int)UTL_VOID_VALUE);
  VI.SetBandwidthFactors(pins, 1.0, 1.0, 1.0);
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
  VI.SetSource(pins, VI_SOURCE_VIS);
  VI.SetSource(pins, VI_SOURCE_PAS);
  VISourceM1D srcv = VI.GetSource(pins);
  CHECK(srcv == (int)UTL_VOID_VALUE);

}

// Test the Miscellaneous routines
TEST(Miscellaneous)
{
  DumpDebug0("Miscellaneous");
  PinML pins("pinGroup1");

  DumpDebug1ML("SetTimeout");
  VI.SetTimeout(2.3);
  DumpDebug1ML("GetTimeout");
  CHECK_EQUAL(2.3, VI.GetTimeout());
}

TEST(InitializeDPS16)
{
  DumpDebug0("InitializeDPS16");
  PinML pins   = "pinGroup1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively.

  DumpDebug1ML("Initialize");
  VI.Initialize(pins);

  // Initial values
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(0.0, VI.GetForceV(pins));
  CHECK_EQUAL(DPS16_VFORCE_RANGE, VI.GetForceVRange(pins));
  CHECK_EQUAL(DPS16_ICLAMP_MIN * gangMultiplier, VI.GetClampImax(pins));
  CHECK_EQUAL(0.0, VI.GetClampImin(pins));

  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));

  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));

  //CHECK_EQUAL(1.0, VI.GetTimeout());

  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
  //CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod(pins));

  CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
  CHECK_EQUAL(DPS16_MEAS_8V_RANGE, VI.GetMeasureVRange(pins));
  CHECK_EQUAL(DPS16_IRANGE_2MA * gangMultiplier, VI.GetMeasureIRange(pins));
  CHECK_EQUAL(DPS16_SAMPLE_INTERVAL_MIN, VI.GetMeasureDelay(pins));
  CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
}

// Test the Config routines
TEST(Config)
{
  DumpDebug0("Config");
  PinML pins("pinGroup1");

  DumpDebug1ML("SetConfig");
  VI.SetConfig(pins, 5.0, 2.0);
  VI.SetConfig(pins, 3.0, 2.0, VI_CONFIG_PULSED);
  VI.SetConfigIndependent(pins);

  CHECK_EQUAL(DPS16_VFORCE_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(DPS16_IRANGE_2A * gangMultiplier, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  int pinIdx(0), sdx(0);
  int adapterChanExpect[1][4] = { {1, 9, 1, 9} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str, ++sdx)
    CHECK_EQUAL(adapterChanExpect[pinIdx][sdx], chans[*str]);

  PinML pins("pin1");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    sdx = 0;
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str, ++sdx)
      CHECK_EQUAL(adapterChanExpect[pinIdx][sdx], chans[*str]);
  }
}

// Test the Connect routines
TEST(Connect)
{
  DumpDebug0("Connect");
  PinML pins("pinGroup1");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 2 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE };

  // test VI.Connect(PinML, path, mode)
  DumpDebug1ML("Connect");
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  DumpDebug1ML("ConnectDZ");
  VI.ConnectDZ(pins, VI_MODE_REMOTE);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

  DumpDebug1ML("SetSwitchMode");
  VI.SetSwitchMode(pins, VI_SWITCH_HOT);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));

  // test Disconnect
  DumpDebug1ML("Disconnect");
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

  // test using single pin
  int const numPins(pins.GetNumPins());
  for (int pdx = 0; pdx < numPins; ++pdx) {
    PinM pin(pins[pdx]);

    // test VI.Connect(PinM, path, mode)
    DumpDebug1M("Connect", pin);
    VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
    DumpDebug1M("ConnectDZ", pin);
    VI.ConnectDZ(pin, VI_MODE_REMOTE);
    VIConnectPathM1D setPath(numPins, VI_DISCONNECTED);
    VIConnectModeM1D setMode(numPins, VI_MODE_REMOTE);
    setPath.SetValue(pdx, VI_TO_DUT);
    setMode.SetValue(pdx, VI_MODE_REMOTE);
    CHECK_EQUAL(setPath, VI.GetConnectPath(pins));
    CHECK_EQUAL(setMode, VI.GetConnectMode(pins));
    CHECK_EQUAL(setMode, VI.GetConnectDZMode(pins));

    // test Disconnect to restore the pin's setup to default
    DumpDebug1M("Disconnect", pin);
    VI.Disconnect(pin);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
  }
  VI.Disconnect(pins);
}

// Test the Compensation routines
TEST(Compensation)
{
  DumpDebug0("Compensation");
  PinML pins("pinGroup1");

  DumpDebug1ML("SetDefaultBandwidth");
  VI.SetDefaultBandwidth(pins);

  double cl[8] = {1.5e-6, 1.7e-6, 2.5e-6, 2.7e-6, 3.5e-6, 3.7e-6, 4.5e-6, 4.7e-6};
  int const numPins(pins.GetNumPins());
  FloatM1D cLoad(numPins);
  for (int pdx(0), jdx(-1); pdx < numPins; ++pdx)
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
      cLoad[*str][pdx] = cl[++jdx];
      if (jdx >= 7)
        jdx = -1;
    }

  DumpDebug1ML("SetBandwidthV");
  VICompensationTypeM1D cType(numPins, VI_COMP_MIN_RISE_TIME);
  VI.SetBandwidthV(pins, cType, cLoad);
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
  CHECK_EQUAL(cLoad, VI.GetCompensationVCload(pins));
}

// Test the Force routines
TEST(Force)
{
  DumpDebug0("Force");
  PinML pins("pinGroup1");
  int const vForceLen = 5;
  double vforces[vForceLen] = {0.0, 1.0, 2.0, 3.0, 5.0};

  int const iclampLen = 7;
  double iclamps[iclampLen] = {0.005, 0.05, 0.1, 0.5, 1.0, 1.5, 2.0};
  if (gangMultiplier > 2.0)
    iclamps[0] = 0.01;

  DumpDebug1ML("ForceV");
  for (int vdx = 0; vdx < vForceLen; ++vdx) {
    double force = vforces[vdx];
    FloatM1D vforce1(pins.GetNumPins());
    vforce1 = force;

//    VIGateStateM1D gateStates(pins.GetNumPins());
//    gateStates = VI_GATE_ON;
//    VI.Gate(pins, gateStates);
//    VIGateStateM1D gtStates = VI.GetGateState(pins);

    // Test ForceV(PinML, FloatM1D)
    VI.ForceV(pins, vforce1);
    CHECK_EQUAL(force, VI.GetForceV(pins));

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VI.ForceV(pins, vforce1, vforce1 + 0.5);
    CHECK_EQUAL(force, VI.GetForceV(pins));

    for (int idx = 0; idx < iclampLen; ++idx) {
      double const iclamp(iclamps[idx] * gangMultiplier);
      // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
      VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamp);
      CHECK_EQUAL(DPS16_VFORCE_RANGE, VI.GetForceVRange(pins));
      CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL((iclamp < DPS16_ICLAMP_MIN) ? DPS16_ICLAMP_MIN : iclamp, VI.GetClampImax(pins));

      for (int jdx = 0; jdx < iclampLen; ++jdx) {
        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamp, -iclamp);
        CHECK_EQUAL(DPS16_VFORCE_RANGE, VI.GetForceVRange(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(force, VI.GetForceV(pins));
        CHECK_EQUAL((iclamp < DPS16_ICLAMP_MIN) ? DPS16_ICLAMP_MIN : iclamp, VI.GetClampImax(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
      }
    }
  }
//  UTL_DRIVER_MANAGER *dvrMgr = getDriverManager();
}  //TEST(Force)

// Test the Measure routines
TEST(Measure)
{
  DumpDebug0("Measure");
  PinML pins("pinGroup1");

  // test VI.InitializeMeasure()
  DumpDebug1ML("InitializeMeasure");
  VI.InitializeMeasure(pins);
  CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
  CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-12);
  CHECK_CLOSE(DPS16_SAMPLE_INTERVAL_MIN, VI.GetMeasureDelay(pins), 1e-12);
  CHECK_CLOSE(DPS16_IRANGE_2A * gangMultiplier, VI.GetMeasureIRange(pins), 1e-12);
  CHECK_CLOSE(DPS16_MEAS_8V_RANGE, VI.GetMeasureVRange(pins), 1e-12);
  CHECK_CLOSE(1990.0, VI.GetMeasureFilterFrequency(pins), 1e-12);

  // test VI.SetMeasureIRange() and VI.GetMeasureIRange()
  DumpDebug1ML("SetMeasureIRange");
  const int iRangesSize = 4;
  double iRanges[iRangesSize] = {DPS16_IRANGE_200UA, DPS16_IRANGE_200MA, DPS16_IRANGE_2A, DPS16_IRANGE_2MA};
  double iRangesSet[iRangesSize] = {150.0e-6, 10e-3, 1.6, 250.0e-6};

  for (int rngIdx = 0; rngIdx < iRangesSize; ++rngIdx)
  {
    VI.SetMeasureIRange(pins, iRangesSet[rngIdx] * gangMultiplier);
    // need to settle after the current range changes 
    TIME.Wait(0.1);
    CHECK_EQUAL(iRanges[rngIdx] * gangMultiplier, VI.GetMeasureIRange(pins));
  }
  DumpDebug1ML("SetInvalidMeasureValue");
  VI.SetInvalidMeasureValue(pins, 123456789.0);
  DumpDebug1ML("SetMeasureVRange");
  VI.SetMeasureVRange(pins, 6.0);
//  VI.SetMeasureIRange(pins, 2.0);
//  VI.SetMeasureSamples(pins, 1);
//  VI.SetMeasureDelay(pins, 0.0007);
//  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 1990.0);

  FloatM1D iRange = VI.GetMeasureIRange(pins);
  UnsignedM1D samples = VI.GetMeasureSamples(pins);
  FloatM1D delay = VI.GetMeasureDelay(pins);
  VIFilterTypeM1D fType = VI.GetMeasureFilterType(pins);
  VIMeasureTypeM1D mType = VI.GetMeasureType(pins);
  VIMeasureModeM1D mMode = VI.GetMeasureMode(pins);

  CHECK_EQUAL(123456789.0, VI.GetInvalidMeasureValue(pins));

  CHECK_EQUAL(DPS16_MEAS_8V_RANGE, VI.GetMeasureVRange(pins));

  int const numPins(pins.GetNumPins());
  FloatM1D vforceRange(numPins, 6.0);
  FloatM1D vforce(numPins);
  FloatM1D vtolerance(numPins);

  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  DumpDebug1ML("Gate");
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));

  DumpDebug1ML("SetMeasureFilter");
  VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, 589.0);
  vforce = 2.5;
  vtolerance = vforce * 0.002 + 0.006;
  VI.ForceV(pins, vforce);

//  FloatM1D filterFrequency = VI.GetMeasureFilterFrequency(pins);
  CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));

  // Test UTL_VI_MEASURE_START_TASK
  DumpDebug1ML("StartMeasure");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.0, 1, 0.00003);
  FloatM1D result;
  VI.ReadMeasureAverage(pins, result, FloatM1D(numPins, 0.0));
#if 0
  // keep this code for a debug purpose
  int pinIdx(0);
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    std::cout << "S1 meas=" << result[SITE_1][pinIdx]
      << ", S2 meas=" << result[SITE_2][pinIdx]
      << ", S3 meas=" << result[SITE_3][pinIdx]
      << ", S4 meas=" << result[SITE_4][pinIdx]
      << ", gangMultiplier=" << gangMultiplier
      << ", lo limit=" << (-0.006)
      << ", hi limit=" << (0.006)
      << std::endl;
  }
#endif
  // loosen the limit to prevent intermittent failure from SQA runs
  CHECK_CLOSE(0, result, 0.018); // 6 * 3mV

  VI.Gate(pins, VI_GATE_ON);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.1, 1, 0.00003);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
  CHECK_EQUAL(DPS16_MEAS_8V_RANGE, VI.GetMeasureVRange(pins));
  DumpDebug1ML("ReadMeasureAverage");
  VI.ReadMeasureAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  DumpDebug1ML("SetMeasureFilter");
  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 10600.0);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.1, 1, 0.00003);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
  VI.ReadMeasureAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  vforce = 3.5;
  vtolerance = vforce * 0.002 + 0.006;
  VIForceTypeS forceType = VI_FORCE_V;
  FloatM1D iClamp(numPins, 0.1);
  VI.Force(pins, forceType, vforce, vforceRange, iClamp);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.1, 1, 0.00003);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
  VI.ReadMeasureAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  vforce = 2.5;
  vtolerance = vforce * 0.002 + 0.006;
  VI.Force(pins, forceType, vforce, vforceRange, iClamp);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.1, 1, 0.00003);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
  VI.ReadMeasureAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  double value(1.0);
  for (int pdx(0); pdx < numPins; ++pdx, value += 1.0)
    vforce.SetValue(pdx, value);

  vtolerance = vforce * 0.002 + 0.006;

  VI.ForceV(pins, vforce);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.1, 1, 0.00003);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
  VI.ReadMeasureAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  double vf[8] = {1.5, 1.7, 2.5, 2.7, 3.5, 3.7, 4.5, 4.7};
  for (int pdx(0), jdx(-1); pdx < numPins; ++pdx)
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
      vforce[*str][pdx] = vf[++jdx];
      if (jdx >= 7)
        jdx = -1;
    }

  vtolerance = vforce * 0.002 + 0.006;

  VI.ForceV(pins, vforce);

  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.1, 1, 0.00003);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
  VI.ReadMeasureAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  int measSamples = 160;
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.1, 1, 0.00003);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, measSamples, 0.00003);
  VI.ReadMeasureAverage(pins, result, FloatM1D(numPins, 0.0));
  CHECK_CLOSE(0, result, 0.006); // 2 * 3mV

  VI.Gate(pins, VI_GATE_ON);
  measSamples = 10;
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.1, 1, 0.00003);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, measSamples, 0.00003);
  VI.ReadMeasureAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  FloatM2D simM2D(numPins, measSamples, 0.0);
  for (int mdx(0); mdx < measSamples; ++mdx)
    for (int pdx(0), jdx(-1); pdx < numPins; ++pdx)
      for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
        simM2D[*str][pdx][mdx] = vf[++jdx];
        if (jdx >= 7)
          jdx = -1;
      }
  FloatM2D resultM2D;
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 6.0, measSamples, 0.00003);
  VI.ReadMeasureSamples(pins, resultM2D, simM2D);
  CHECK_CLOSE(simM2D, resultM2D, simM2D*0.002 + 0.006);

  // Test UTL_VI_ATOMIC_MEASURE_START_TASK
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins, result, FloatM1D(numPins, 0.0));
  CHECK_CLOSE(0, result, 0.006); // 2 * 3mV

  DumpDebug1ML("ClearMeasurements");
  VI.ClearMeasurements(pins);
  VI.Gate(pins, VI_GATE_ON);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  VI.ReadMeasureSamples(pins, resultM2D, simM2D);
  CHECK_CLOSE(simM2D, resultM2D, simM2D*0.002 + 0.006);

  vforce -= 0.5;
  vtolerance = vforce * 0.002 + 0.006;
  VI.ForceV(pins, vforce);

  DumpDebug1ML("MeasureVAverage");
  VI.MeasureVAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  vforce -= 0.5;
  vtolerance = vforce * 0.002 + 0.006;
  VI.ForceV(pins, vforce);

  VI.MeasureVAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  vforce += 1.0;
  vtolerance = vforce * 0.002 + 0.006;
  VI.ForceV(pins, vforce);

  VI.MeasureVAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pins, result, vforce);
  CHECK_CLOSE(vforce, result, vtolerance);

  // test MeasureVSamples()
  vforce -= 0.5;
  vtolerance = vforce * 0.002 + 0.006;
  VI.ForceV(pins, vforce);
  FloatM2D vRef(numPins, measSamples);
  FloatM2D vTol(numPins, measSamples);
  for (int pdx = 0; pdx < numPins; ++pdx)
  {
    vRef.SetValue(pdx, FloatM1D(measSamples, vforce[pdx]));
    vTol.SetValue(pdx, FloatM1D(measSamples, vtolerance[pdx]));
  }
  DumpDebug1ML("SetMeasureMethod");
  VI.SetMeasureMethod(MEASURE_SERIAL);
  DumpDebug1ML("MeasureVSamples");
  FloatM2D ResultsSamples;
  VI.MeasureVSamples(pins, ResultsSamples, vRef);
  CHECK_CLOSE(vRef, ResultsSamples, vTol);
  DumpDebug1ML("ReadMeasureCount");
  UnsignedM1D ResultsCount;
  VI.ReadMeasureCount(pins, ResultsCount, measSamples);
  CHECK_EQUAL(measSamples, ResultsCount);

  vforce += 0.5;
  vtolerance = vforce * 0.002 + 0.006;
  VI.ForceV(pins, vforce);
  for (int pdx = 0; pdx < numPins; ++pdx)
  {
    vRef.SetValue(pdx, FloatM1D(measSamples, vforce[pdx]));
    vTol.SetValue(pdx, FloatM1D(measSamples, vtolerance[pdx]));
  }
  VI.SetMeasureMethod(MEASURE_PARALLEL);
  CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
  VI.MeasureVSamples(pins, ResultsSamples, vRef);
  CHECK_CLOSE(vRef, ResultsSamples, vTol);

  VI.ReadMeasureCount(pins, ResultsCount, measSamples);
  CHECK_EQUAL(measSamples, ResultsCount);

  // test current measurements
  if (isSim())
  {
    // test current measurements
    FloatM1D iforce(numPins, 0.0);
    iforce = vforce / 1000;    // load 1000 Ohm
    DumpDebug1ML("SetClampsI");
    VI.SetClampsI(pins, 0.1, 0.0);
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, DPS16_IRANGE_200MA, 10, 0.00003);
    VI.ReadMeasureAverage(pins, result, iforce);
    CHECK_CLOSE(iforce, result, 0.0001);

    // test atomic current measurements
    vforce -= 0.5;
    VI.ForceV(pins, vforce);
    iforce = vforce / 1000;    // load 1000 Ohm
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(pins, result, iforce);
    CHECK_CLOSE(iforce, result, 0.0001);

    vforce += 0.5;
    VI.ForceV(pins, vforce);
    iforce = vforce / 1000;    // load 1000 Ohm
    VI.MeasureIAverage(pins, result, iforce);
    CHECK_CLOSE(iforce, result, 0.0001);
  }

  VI.Initialize(pins);
  VIConnectModeM1D connectModeHS = VI.GetConnectMode(pins);
  VIConnectModeM1D connectModeLS = VI.GetConnectDZMode(pins);
}

// The test checks  implemantation of UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK and  UTL_VI_RESTORE_SAVED_STATE_TASK tasks of  VI_PR_CONNECT_SETUP property
// The UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK will error on unconnected DPS16 pins. 
// The UTL_VI_RESTORE_SAVED_STATE_TASK is no op on DPS16 pins.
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
