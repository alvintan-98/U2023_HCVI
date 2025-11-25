//-----------------------------------------------------------------------------
// viDps16LIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the dps16 driver.
// Requires a tester with at least 1 dps16 board, in order to pass.
// The viDps16EUT.uno/viDps16HUT.una file must be adjusted to match the dps16 board in the
// particular tester.
//
// This is a 2 site program.
//
//   Diamond     Unison       Resistor
//   Channels    Channels     Values
//   ----------------------------------
//   0-3         1-4          TBD
//   8-11        9-12         TBD
//   TBD         TBD          TBD (2 channels are tied together for ganged by 2)
//   TBD         TBD          TBD (4 channels are tied together for ganged by 4)
//   TBD         TBD          TBD (8 channels are tied together for ganged by 8)
//
//   Pins        Unison Channels
//   ----------------------------------
//   pin1        1, 9
//   pin2        2, 10
//   pin3        5, 11
//   pin4        6, 12
//
//   PinGroups   Pins
//   ----------------------------------
//   pinGroup1   pin1, pin2, pin3, pin4
//-----------------------------------------------------------------------------

#include "DPS16.h"
#include "UnisonDriver.h"
#include "UTLDriverManager.h"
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
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  char const pinname[] = "pinGroup1";
  char const IUname[] = "dps16";
  char const drivername[] = "dps16";

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-testTEST(Defaults)
TEST(Defaults)
{
  // run both on simulator amd tester

  PinML pins("pinGroup1");
  CHECK(pins.Valid());

  // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
  for (int cnt = 0; cnt < 2; ++cnt) {
      // Config
	  CHECK_EQUAL(DPS16_VFORCE_MAX, VI.GetConfigV(pins));
	  CHECK_EQUAL(DPS16_IRANGE_2A, VI.GetConfigI(pins));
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
	  CHECK_EQUAL(DPS16_ICLAMP_MIN, VI.GetClampImax(pins));
	  CHECK_EQUAL(0.0, VI.GetClampImin(pins));

	  // Measure
	  CHECK_CLOSE(2e33, VI.GetInvalidMeasureValue(pins), 1e-10);
	  CHECK_EQUAL(DPS16_MEAS_8V_RANGE, VI.GetMeasureVRange(pins));
	  CHECK_CLOSE(DPS16_IRANGE_2MA, VI.GetMeasureIRange(pins), 1e-10);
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
	  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  }

}  // TEST(Defaults)

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

  PinML pins("pinGroup1");

  // Config

  VI.SetConfig(pins, 0.0, 0.0);
  CHECK_EQUAL(DPS16_VFORCE_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(DPS16_IRANGE_2A, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfig (pins, 3.0, 0.01, VI_CONFIG_PULSED);
  CHECK_EQUAL(DPS16_VFORCE_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(DPS16_IRANGE_2A, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfigIndependent(pins);
  CHECK_EQUAL(DPS16_VFORCE_MAX, VI.GetConfigV(pins));
  CHECK_EQUAL(DPS16_IRANGE_2A, VI.GetConfigI(pins));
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
  CHECK(fmax ==  DPS16_VFORCE_MAX);
  CHECK(fmin ==  DPS16_VFORCE_MIN);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK(fmax ==  DPS16_ICLAMP_MAX);
  CHECK(fmin ==  0.0);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK(fmax ==  0.0);
  CHECK(fmin ==  -std::numeric_limits<float>::max());

  VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
  CHECK(fmax ==  DPS16_MEAS_8V_RANGE);
  CHECK(fmin ==  0.0);

  VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
  CHECK(fmax ==  DPS16_IRANGE_2A);
  CHECK(fmin ==  0.0);

  VI.GetConstraints (pins, VI_CONSTR_MEASURE_SAMPLES, maxUnsigned, minUnsigned);
  CHECK (maxUnsigned == DPS16_SAMPLES_MAX);
  CHECK (minUnsigned == DPS16_SAMPLES_MIN);

  VI.GetConstraints (pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK (fmax == DPS16_SAMPLE_INTERVAL_MAX);
  CHECK (fmin == DPS16_SAMPLE_INTERVAL_MIN);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
  CHECK(fmax ==  DPS16_VFORCE_MAX);
  CHECK(fmin ==  0.0);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK(fmax ==  DPS16_IRANGE_2A);
  CHECK(fmin ==  0.0);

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
  // run on simulator only
  if (!isSim())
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
  VI.GetMSState(pins);
  VI.Gate(pins, VI_GATE_OFF_HIZ);
  VI_GATE_MODE gateModes[VIGateModeSize] = {VI_GATE_NO_AUTO_OFF, VI_GATE_AUTO_OFF, VI_GATE_TRIGGERED};
  for (int gdx = 0; gdx < VIGateModeSize; ++gdx)
    VI.SetGateMode(pins, gateModes[gdx]);
  VI.GetGateMode(pins);
  VI.SetGateTime(pins, 1.0);
  VI.GetGateTime(pins);

  VI_TRIGGER_TYPE triggerTypes[VISourceTriggerTypeSize] = {VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
  for (int mtdx = 0; mtdx < VIMeasureTriggerTypeSize; ++mtdx)
  {
	  VI.ConnectMeasureTrigger(pins, triggerTypes[mtdx], "TestingSync");
	  VI.GetMeasureTriggerConnectState(pins, triggerTypes[mtdx]);
	  VI.GetMeasureTriggerSyncRef(pins, triggerTypes[mtdx]);
  }
  for (int stdx = 0; stdx < VISourceTriggerTypeSize; ++stdx)
  {
	  VI.ConnectSourceTrigger(pins, triggerTypes[stdx], "TestingSync");
	  VI.GetSourceTriggerConnectState(pins, triggerTypes[stdx]);
	  VI.GetSourceTriggerSyncRef(pins, triggerTypes[stdx]);
  }

  // Clamp/Force - none
  VI.ForceI(pins, 0.1);
  VI.ForceI(pins, 0.2, 2.0);
  VI.GetForceIRange(pins);
  VI.GetForceIRange(pins);
  VI.Force(pins,VI_FORCE_I, 0.1, 2.0, 3.0);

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
  VI.GetRippleConnectPath(pins);
  VI.GetRippleMode(pins);
  VI.GetRippleGain(pins);

  VI.SetRippleGain(pins, 1.0);

  // Waveform
  FloatM1D utlVoidM1D( pins.GetNumPins());
  utlVoidM1D = UTL_VOID;
  enum { VIForceTypeSize = 2 };
  VI_FORCE_TYPE forceType[ VIForceTypeSize ] = { VI_FORCE_V, VI_FORCE_I };
  for( int fdx = 0; fdx < VIForceTypeSize; fdx ++ )
  {
    VI.DefineWaveform("WaveForm", pins, forceType[ fdx ]);
    VI.DefineSineWaveform("SineWaveform", pins, 1.3 V, 1.4 V, 1 kHz, 0.15, 16, forceType[ fdx ]);
    VI.DefineRampWaveform("RampWaveform", pins, 0 V, 3.4 V, 100, forceType[ fdx ]);
    VI.DefineTriangleWaveform("TriangleWaveform", pins, 0 V, 3.2 V, 100, forceType[ fdx ]);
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
  VI.GetBandwidth(pins);
  VI.SetAmmeterCompensation(pins, true);
  VI.GetAmmeterCompensationState(pins);
  VI.SetBandwidthFactors(pins, 1.0, 1.0, 1.0);
  int numPins(pins.GetNumPins());
  FloatM1D time1(numPins);
  FloatM1D time2(numPins);
  FloatM1D gain(numPins);
  VI.GetBandwidthFactors(pins, time1, time2, gain);

  // Miscellaneous

  VI.EnableAutomaticRails(pins);
  VI.SetSource(pins, VI_SOURCE_VIS);
  VI.SetSource(pins, VI_SOURCE_PAS);
  VI.GetSource(pins);

}

// Test the Miscellaneous routines
TEST(Miscellaneous)
{
	PinML pins("pinGroup1");

	VI.SetTimeout(2.3);
	FloatS timeout = VI.GetTimeout();
	CHECK(timeout == 2.3);
}

TEST(InitializeDPS16)
{
    PinML pins   = "pinGroup1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively.

    VI.Initialize (pins);

    VIForceTypeM1D  forceType       = VI.GetForceType(pins);
    FloatM1D        forceV          = VI.GetForceV(pins);
    FloatM1D        forceVR         = VI.GetForceVRange(pins);
    FloatM1D        clampIMax       = VI.GetClampImax(pins);
    FloatM1D        clampIMin       = VI.GetClampImin(pins);

    VISwitchModeM1D switchMode      = VI.GetSwitchMode(pins);
    VIGateStateM1D  gateState       = VI.GetGateState(pins);

//    FloatS          timeout         = VI.GetTimeout();

    VIConnectPathM1D connectPath    = VI.GetConnectPath(pins);
    VIConnectModeM1D connectModeHS  = VI.GetConnectMode(pins);
    VIConnectModeM1D connectModeLS  = VI.GetConnectDZMode(pins);

    //VIMeasureMethodS measureMethod = VI.GetMeasureMethod();

    FloatM1D        measureInvalid  = VI.GetInvalidMeasureValue(pins);
    FloatM1D        measureVoltage  = VI.GetMeasureVRange(pins);
    FloatM1D        measureCurrent  = VI.GetMeasureIRange(pins);
    FloatM1D        measureDelay    = VI.GetMeasureDelay(pins);
    UnsignedM1D     measureSamples  = VI.GetMeasureSamples(pins);

    // Initial values
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV    == 0.0);
    CHECK (forceVR   == DPS16_VFORCE_RANGE);
    CHECK (clampIMax == DPS16_ICLAMP_MIN);
    CHECK (clampIMin == 0.0);

    CHECK (switchMode == VI_SWITCH_HOT);
    //CHECK (syncTrig == "");

    CHECK (gateState == VI_GATE_OFF_LOZ);

//    CHECK (timeout    == 1.0);

    CHECK (connectPath == UTL::VI_DISCONNECTED);
    CHECK (connectModeHS == VI_MODE_REMOTE);
    CHECK (connectModeLS == VI_MODE_REMOTE);

    CHECK (measureInvalid   ==  2e33);
    CHECK (measureVoltage   ==  DPS16_MEAS_8V_RANGE);
    CHECK (measureCurrent   ==  DPS16_IRANGE_2MA);
    CHECK (measureDelay     ==  DPS16_SAMPLE_INTERVAL_MIN);
    CHECK (measureSamples   ==  1);
}

// Test the Config routines
TEST(Config)
{
	PinML pins("pinGroup1");

	VI.SetConfig(pins, 5.0, 2.0);
	VI.SetConfig(pins, 3.0, 2.0, VI_CONFIG_PULSED);
	VI.SetConfigIndependent(pins);

	FloatM1D vConfig = VI.GetConfigV(pins);
	FloatM1D iConfig = VI.GetConfigI(pins);
	VIConfigModeM1D modeConfig = VI.GetConfigMode(pins);

	CHECK (vConfig    == DPS16_VFORCE_MAX);
	CHECK (iConfig    == 2.0);
	CHECK (modeConfig == VI_CONFIG_CONTINUOUS);
}

// Test the Connect routines
TEST(Connect)
{

  PinML pins("pinGroup1");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 2 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE };
  VIConnectPathM1D path;
  VIConnectModeM1D modehs;
  VIConnectModeM1D models;

  // test VI.Connect(PinML, path, mode)
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.ConnectDZ(pins, VI_MODE_REMOTE);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_TO_DUT && modehs == VI_MODE_REMOTE && models == VI_MODE_REMOTE);

  VI.SetSwitchMode(pins, VI_SWITCH_HOT);
  VISwitchModeM1D value = VI.GetSwitchMode(pins);
  CHECK(value == VI_SWITCH_HOT);
  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  value = VI.GetSwitchMode(pins);
  CHECK(value == VI_SWITCH_HOT);

  // test Disconnect
  VI.Disconnect(pins);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_DISCONNECTED && modehs == VI_MODE_REMOTE && models == VI_MODE_REMOTE);

  // test using single pin
//  int idx = 0;
//  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++idx) {
//    PinM pin(*pItr);
  for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
    PinM pin(pins[idx]);
    VIConnectPathM1D path;
    VIConnectModeM1D modehs;
    VIConnectModeM1D models;

	// test VI.Connect(PinM, path, mode)
	VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
	VI.ConnectDZ(pin, VI_MODE_REMOTE);
	path = VI.GetConnectPath(pins);
	modehs = VI.GetConnectMode(pins);
	models = VI.GetConnectDZMode(pins);
	VIConnectPathM1D setPath(pins.GetNumPins(), VI_DISCONNECTED);
	VIConnectModeM1D setMode(pins.GetNumPins(), VI_MODE_REMOTE);
	setPath[SITE_1][idx] = VI_TO_DUT;
	setPath[SITE_2][idx] = VI_TO_DUT;
	setMode[SITE_1][idx] = VI_MODE_REMOTE;
	setMode[SITE_2][idx] = VI_MODE_REMOTE;
	CHECK(path == setPath && modehs == setMode && models == setMode);

    // test Disconnect to restore the pin's setup to default
    VI.Disconnect(pin);
    path = VI.GetConnectPath(pins);
    modehs = VI.GetConnectMode(pins);
    models = VI.GetConnectDZMode(pins);
    CHECK(path == VI_DISCONNECTED && modehs == VI_MODE_REMOTE && models == VI_MODE_REMOTE);
  }
  VI.Disconnect(pins);
}

// Test the Compensation routines
TEST(Compensation)
{
	PinML pins("pinGroup1");

	VI.SetDefaultBandwidth(pins);

	FloatM1D cLoad(4);
	double cl[8] = {1.5e-6, 1.7e-6, 2.5e-6, 2.7e-6, 3.5e-6, 3.7e-6, 4.5e-6, 4.7e-6};
	cLoad[SITE_1][0] = cl[0];
	cLoad[SITE_2][0] = cl[1];
	cLoad[SITE_1][1] = cl[2];
	cLoad[SITE_2][1] = cl[3];
	cLoad[SITE_1][2] = cl[4];
	cLoad[SITE_2][2] = cl[5];
	cLoad[SITE_1][3] = cl[6];
	cLoad[SITE_2][3] = cl[7];

	VICompensationTypeM1D cType(pins.GetNumPins(), VI_COMP_MIN_RISE_TIME);
	VI.SetBandwidthV(pins, cType, cLoad);
	VICompensationTypeM1D compType = VI.GetCompensationVType(pins);
	FloatM1D cLoadres = VI.GetCompensationVCload(pins);
	CHECK(compType == VI_COMP_MIN_OVERSHOOT);
	CHECK(cLoadres == cLoad);

}

// Test the Force routines
TEST(Force)
{
  PinML pins("pinGroup1");
  int const vForceLen = 5;
  double vforces[vForceLen] = {0.0, 1.0, 2.0, 3.0, 5.0};

  int const iclampLen = 7;
  double iclamps[iclampLen] = {0.005, 0.05, 0.1, 0.5, 1.0, 1.5, 2.0};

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
    FloatM1D vforce = VI.GetForceV(pins);
    CHECK(vforce == force);

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VI.ForceV(pins, vforce1, vforce1 + 0.5);
    vforce = VI.GetForceV(pins);
    CHECK(vforce == force);

    for (int idx = 0; idx < iclampLen; ++idx) {

      // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
      VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx]);
      vforce = VI.GetForceV(pins);
      FloatM1D iclampmax = VI.GetClampImax(pins);
      FloatM1D forceVR   = VI.GetForceVRange(pins);
	  VIForceTypeM1D forceType = VI.GetForceType(pins);
      CHECK(forceVR == DPS16_VFORCE_RANGE);
	  CHECK(forceType == VI_FORCE_V);
      CHECK(vforce == force);
      if (iclamps[idx] < DPS16_ICLAMP_MIN)
          CHECK(iclampmax == DPS16_ICLAMP_MIN);
      else
          CHECK(iclampmax == iclamps[idx]);

      for (int jdx = 0; jdx < iclampLen; ++jdx) {
        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], -iclamps[jdx]);
        vforce = VI.GetForceV(pins);
        forceVR   = VI.GetForceVRange(pins);
  	    forceType = VI.GetForceType(pins);
        FloatM1D iclampmax = VI.GetClampImax(pins);
        CHECK(forceVR == DPS16_VFORCE_RANGE);
  	    CHECK(forceType == VI_FORCE_V);
        CHECK(vforce == force);
        if (iclamps[idx] < DPS16_ICLAMP_MIN)
            CHECK(iclampmax == DPS16_ICLAMP_MIN);
        else
            CHECK(iclampmax == iclamps[idx]);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
      }
    }
  }

  // reset
//  dvrMgr->GetDriver("dps16")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

}  //TEST(Force)

// Test the Measure routines
TEST(Measure)
{
	PinML pins("pinGroup1");

	// test VI.InitializeMeasure()
	VI.InitializeMeasure    (pins);
    CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
    CHECK_CLOSE(2e33, VI.GetInvalidMeasureValue(pins), 1e-12);
    CHECK_CLOSE(DPS16_SAMPLE_INTERVAL_MIN, VI.GetMeasureDelay(pins), 1e-12 );
    CHECK_CLOSE(DPS16_IRANGE_2A, VI.GetMeasureIRange(pins), 1e-12 );
    CHECK_CLOSE(DPS16_MEAS_8V_RANGE, VI.GetMeasureVRange(pins), 1e-12 );
	CHECK_CLOSE(1990.0, VI.GetMeasureFilterFrequency(pins), 1e-12);

	// test VI.SetMeasureIRange() and VI.GetMeasureIRange()
    const int iRangesSize = 4;
    double iRanges[iRangesSize] = {DPS16_IRANGE_200UA, DPS16_IRANGE_200MA, DPS16_IRANGE_2A, DPS16_IRANGE_2MA};
    double iRangesSet[iRangesSize] = {150.0e-6, 10e-3, 1.6, 250.0e-6};

    for (int rngIdx = 0; rngIdx < iRangesSize; rngIdx++)
    {
    	VI.SetMeasureIRange(pins, iRangesSet[rngIdx]);
        FloatM1D iRange  = VI.GetMeasureIRange(pins);
        CHECK(iRange == iRanges[rngIdx]);
    }
	VI.SetInvalidMeasureValue (pins, 123456789.0);
	VI.SetMeasureVRange     (pins, 6.0);
//	VI.SetMeasureIRange     (pins, 2.0);
//	VI.SetMeasureSamples    (pins, 1);
//	VI.SetMeasureDelay      (pins, 0.0007);
//	const FloatM filterFreq = 1990.0;
//	VI.SetMeasureFilter (pins, VI_FILTER_LOW_PASS, filterFreq);

	FloatM1D    invalid = VI.GetInvalidMeasureValue (pins);
    FloatM1D    vRange  = VI.GetMeasureVRange    (pins);
    FloatM1D    iRange  = VI.GetMeasureIRange    (pins);
    UnsignedM1D samples = VI.GetMeasureSamples   (pins);
    FloatM1D    delay   = VI.GetMeasureDelay     (pins);

	FloatM1D vforceRange(pins.GetNumPins(), 6.0);
	FloatM1D vforce(pins.GetNumPins());
	FloatM1D vtolerance(pins.GetNumPins());

    VIFilterTypeM1D fType = VI.GetMeasureFilterType (pins);
    VIMeasureTypeM1D mType = VI.GetMeasureType (pins);
    VIMeasureModeM1D mMode = VI.GetMeasureMode (pins);

    CHECK(invalid == 123456789.0);

    CHECK(vRange  == DPS16_MEAS_8V_RANGE);

    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
	VIGateStateM1D gateValue = VI.GetGateState(pins);
	CHECK(gateValue == VI_GATE_OFF_LOZ);

//    VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, 10600.0);
    VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, 589.0);
    vforce = 2.5;
    vtolerance = vforce * 0.002 + 0.006;
    VI.ForceV       (pins, vforce);

    VIFilterTypeM1D filterType = VI.GetMeasureFilterType(pins);
//    FloatM1D filterFrequency = VI.GetMeasureFilterFrequency(pins);
    CHECK(filterType == VI_FILTER_LOW_PASS);

	// Test UTL_VI_MEASURE_START_TASK
    VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.0, 1, 0.00003);
    FloatM1D result;
	VI.ReadMeasureAverage  (pins, result, FloatM1D (pins.GetNumPins(), 0.0));

    CHECK_CLOSE(0, result, 0.006); // 2 * 3mV

    VI.Gate(pins, VI_GATE_ON);
	gateValue = VI.GetGateState(pins);
	CHECK(gateValue == VI_GATE_ON);
    VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
    vRange  = VI.GetMeasureVRange(pins);
    CHECK(vRange  == DPS16_MEAS_8V_RANGE);
    VI.ReadMeasureAverage  (pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

    VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 10600.0);
    VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
    VI.ReadMeasureAverage  (pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

    vforce = 3.5;
    vtolerance = vforce * 0.002 + 0.006;
    VIForceTypeS forceType = VI_FORCE_V;
	FloatM1D iClamp(pins.GetNumPins(), 0.1);
    VI.Force(pins, forceType, vforce, vforceRange, iClamp);
    VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
    VI.ReadMeasureAverage  (pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

    vforce = 2.5;
    vtolerance = vforce * 0.002 + 0.006;
    VI.Force(pins, forceType, vforce, vforceRange, iClamp);
    VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
    VI.ReadMeasureAverage  (pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

    PinM pin1("pin1");
	PinM pin2("pin2");
	PinM pin3("pin3");
	PinM pin4("pin4");

	vforce[SITE_1][0] = 1.0;
	vforce[SITE_2][0] = 1.0;
	vforce[SITE_1][1] = 2.0;
	vforce[SITE_2][1] = 2.0;
	vforce[SITE_1][2] = 3.0;
	vforce[SITE_2][2] = 3.0;
	vforce[SITE_1][3] = 4.0;
	vforce[SITE_2][3] = 4.0;

    vtolerance = vforce * 0.002 + 0.006;

    VI.ForceV       (pins, vforce);
    VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
//     VI.ReadMeasureAverage  (pins, result, FloatM1D (pins.GetNumPins(), UTL_VOID));
    VI.ReadMeasureAverage  (pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);
//    CHECK_CLOSE(1.0, result[0], 0.01);
//    CHECK_CLOSE(2.0, result[1], 0.01);
//    CHECK_CLOSE(3.0, result[2], 0.01);
//    CHECK_CLOSE(4.0, result[3], 0.01);

	double vf[8] = {1.5, 1.7, 2.5, 2.7, 3.5, 3.7, 4.5, 4.7};
	vforce[SITE_1][0] = vf[0];
	vforce[SITE_2][0] = vf[1];
	vforce[SITE_1][1] = vf[2];
	vforce[SITE_2][1] = vf[3];
	vforce[SITE_1][2] = vf[4];
	vforce[SITE_2][2] = vf[5];
	vforce[SITE_1][3] = vf[6];
	vforce[SITE_2][3] = vf[7];

    vtolerance = vforce * 0.002 + 0.006;

    VI.ForceV       (pins, vforce);

	VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, 1, 0.00003);
    VI.ReadMeasureAverage  (pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    int measSamples = 160;
	VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, measSamples, 0.00003);
    VI.ReadMeasureAverage  (pins, result, FloatM1D (pins.GetNumPins(), 0.0));
    CHECK_CLOSE(0, result, 0.006); // 2 * 3mV

    VI.Gate(pins, VI_GATE_ON);
    measSamples = 10;
	VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 6.0, measSamples, 0.00003);
    VI.ReadMeasureAverage  (pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

    FloatM2D simM2D(pins.GetNumPins(), measSamples, 0.0);
    for (int i=0; i<measSamples; i++)
    {
    	simM2D[SITE_1][0][i] = vf[0];
    	simM2D[SITE_2][0][i] = vf[1];
    	simM2D[SITE_1][1][i] = vf[2];
    	simM2D[SITE_2][1][i] = vf[3];
    	simM2D[SITE_1][2][i] = vf[4];
    	simM2D[SITE_2][2][i] = vf[5];
    	simM2D[SITE_1][3][i] = vf[6];
    	simM2D[SITE_2][3][i] = vf[7];
    }
    FloatM2D resultM2D;
	VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 6.0, measSamples, 0.00003);
    VI.ReadMeasureSamples  (pins, resultM2D, simM2D);
    CHECK_CLOSE(simM2D, resultM2D, simM2D*0.002 + 0.006);

    // Test UTL_VI_ATOMIC_MEASURE_START_TASK
	VI.Gate(pins, VI_GATE_OFF_LOZ);
	VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage  (pins, result, FloatM1D (pins.GetNumPins(), 0.0));
    CHECK_CLOSE(0, result, 0.006); // 2 * 3mV

	VI.ClearMeasurements(pins);
    VI.Gate(pins, VI_GATE_ON);
	VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage  (pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

	VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples  (pins, resultM2D, simM2D);
    CHECK_CLOSE(simM2D, resultM2D, simM2D*0.002 + 0.006);

    vforce -= 0.5;
    vtolerance = vforce * 0.002 + 0.006;
	VI.ForceV       (pins, vforce);

	VI.MeasureVAverage(pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

	vforce -= 0.5;
    vtolerance = vforce * 0.002 + 0.006;
	VI.ForceV       (pins, vforce);

	VI.MeasureVAverage(pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

    vforce += 1.0;
    vtolerance = vforce * 0.002 + 0.006;
	VI.ForceV       (pins, vforce);

	VI.MeasureVAverage(pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

    VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage  (pins, result, vforce);
    CHECK_CLOSE(vforce, result, vtolerance);

    // test MeasureVSamples()
    vforce -= 0.5;
    vtolerance = vforce * 0.002 + 0.006;
	VI.ForceV       (pins, vforce);
    FloatM2D vRef(pins.GetNumPins(), measSamples);
    FloatM2D vTol(pins.GetNumPins(), measSamples);
	for (int pIdx = 0; pIdx < pins.GetNumPins(); pIdx++)
	{
		vRef.SetValue(pIdx, FloatM1D(measSamples, vforce[pIdx]));
		vTol.SetValue(pIdx, FloatM1D(measSamples, vtolerance[pIdx]));
	}
	VI.SetMeasureMethod(MEASURE_SERIAL);
	FloatM2D ResultsSamples;
	VI.MeasureVSamples(pins, ResultsSamples, vRef);
	CHECK_CLOSE(vRef, ResultsSamples, vTol);
	UnsignedM1D ResultsCount;
	VI.ReadMeasureCount(pins, ResultsCount, measSamples);
    CHECK_EQUAL(measSamples, ResultsCount);

    vforce += 0.5;
    vtolerance = vforce * 0.002 + 0.006;
	VI.ForceV       (pins, vforce);
	for (int pIdx = 0; pIdx < pins.GetNumPins(); pIdx++)
	{
			vRef.SetValue(pIdx, FloatM1D(measSamples, vforce[pIdx]));
			vTol.SetValue(pIdx, FloatM1D(measSamples, vtolerance[pIdx]));
	}
	VI.SetMeasureMethod(MEASURE_PARALLEL);
        CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod() );
	VI.MeasureVSamples(pins, ResultsSamples, vRef);
	CHECK_CLOSE(vRef,ResultsSamples , vTol);
	 
	VI.ReadMeasureCount(pins, ResultsCount, measSamples);
    CHECK_EQUAL(measSamples, ResultsCount);

    // test current measurements
    if (isSim())
    {
    	// test current measurements
    	FloatM1D iforce(pins.GetNumPins(), 0.0);
    	iforce = vforce / 1000;    // load 1000 Ohm
    	VI.SetClampsI(pins, 0.1, 0.0);
    	VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, DPS16_IRANGE_200MA, 10, 0.00003);
    	VI.ReadMeasureAverage  (pins, result, iforce);
    	CHECK_CLOSE(iforce, result, 0.0001);

    	// test atomic current measurements
    	vforce -= 0.5;
    	VI.ForceV       (pins, vforce);
    	iforce = vforce / 1000;    // load 1000 Ohm
    	VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    	VI.ReadMeasureAverage  (pins, result, iforce);
    	CHECK_CLOSE(iforce, result, 0.0001);

        vforce += 0.5;
    	VI.ForceV       (pins, vforce);
    	iforce = vforce / 1000;    // load 1000 Ohm
    	VI.MeasureIAverage(pins, result, iforce);
        CHECK_CLOSE(iforce, result, 0.0001);
    }

    VI.Initialize (pins);
    VIConnectModeM1D connectModeHS  = VI.GetConnectMode   (pins);
    VIConnectModeM1D connectModeLS  = VI.GetConnectDZMode   (pins);
}

