//-----------------------------------------------------------------------------
// viMwPpmuLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the awgmw driver.
// Requires a tester with at least 1 multiwave board, in order to pass.
// The viAwgmwPpmuEUT.uno/viAwgmwPpmuHUT.uno or viDigmwPpmuEUT.uno/viDigmwPpmuHUT.uno
// file must be adjusted to match the multiwave board in the particular tester.
// 
// This is a 2 site program.
//
//   Pins              Unison Channels
//   ------------------------------------------------
//   pin1P             1P, 3P
//   pin2P             2P, 4P
//   pin1N             1N, 3N
//   pin2N             2N, 4N
//   digPin1P          1P, 3P
//   digPin2P          2P, 4P
//   digPin1N          1N, 3N
//   digPin2N          2N, 4N
//
//   PinGroups         Pins
//   ------------------------------------------------
//   pinGroupOddP      pin1P
//   pinGroupEvenP     pin2P
//   pinGroupOddN      pin1N
//   pinGroupEvenN     pin2N
//   pinGroupP         pin1P, pin2P
//   pinGroupN         pin1N, pin2N
//   pinGroupPN        pin1P, pin1N, pin2P, pin2N
//   digPinGroupOddP   digPin1P
//   digPinGroupEvenP  digPin2P
//   digPinGroupOddN   digPin1N
//   digPinGroupEvenN  digPin2N
//   digPinGroupP      digPin1P, digPin2P
//   digPinGroupN      digPin1N, digPin2N
//   digPinGroupPN     digPin1P, digPin1N, digPin2P, digPin2N
// 
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include "testerbus/manager/TesterBusIf.h"

#include <unit_test/LtxUtso.h>
#include "unit_test/UnitTestDebug.h"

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

  const double MAX_VOLTAGE(15.0);                  // +15.0 V
  const double MIN_VOLTAGE(-5.0);                  // -5.0 V
  const double MAX_CURRENT(0.025);                 // +25 mA
  const double MIN_CURRENT(-0.025);                // -25 mA
  const double MAX_VRANGE(14.4);                   // +14.4 V
  const double MIN_VRANGE(-4.4);                   // -4.4 V
  const double MAX_IRANGE(MAX_CURRENT);            // +25 mA
  const double MIN_IRANGE(MIN_CURRENT);            // -25 mA
  const double MAX_VCLAMP_POS(MAX_VOLTAGE);        // +15.0 V
  const double MIN_VCLAMP_POS(0.0);                // 0 V
  const double MAX_VCLAMP_NEG(0.0);                // 0 V
  const double MIN_VCLAMP_NEG(MIN_VOLTAGE);        // -5.0 V
  const double MAX_ICLAMP(MAX_CURRENT);            // +25 mA
  const double MIN_ICLAMP(MIN_CURRENT);            // -25 mA
  const double DEFAULT_VCLAMP_POS(MAX_VCLAMP_POS); // +15.0 V
  const double DEFAULT_VCLAMP_NEG(MIN_VCLAMP_NEG); // -5.0 V
  const double DEFAULT_ICLAMP(MAX_ICLAMP);         // +25 mA
  const double DEFAULT_VOLTAGE(0.0);               // 0 V
  const double DEFAULT_CURRENT(0.0);               // 0 mA
  const double DEFAULT_VRANGE(MAX_VRANGE);         // +14.4 V
  const double DEFAULT_IRANGE(MAX_IRANGE);         // +25 mA

  const unsigned int MAX_MEASURE_SAMPLES(65535); // TBD:
  const unsigned int MIN_MEASURE_SAMPLES(1);  // min average sample count
  const double DEFAULT_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE);
  const double DEFAULT_FILTER_FREQUENCY(0.0); // TBD: need to figure out the value
  const double MEASURE_DELAY(5e-6); // TBD: delay between raw samples

  const double DEFAULT_TIMEOUT(1.0);
  const double DEFAULT_DUTY_CYCLE_CREDIT(1.0);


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

}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

// Enable extended validation for a pin/pingroup
// TBD: cannot test extended validation test since this file is shared in
// both AWG and DIG directories. We cannot pass in the driver name to this
// function from different directories.
#if 0
TEST(ExtendedValidation)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  char const pinname[] = "pinGroupPN";
  char const IUname[] = "multiwave_awg"; // IU_NAME of awgmw driver: AddHardwareType(hwType, IU_NAME)
  char const drivername[] = "awgmw_ppmu";

  PinML pins(pinname);
  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);  
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}
#endif

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
TEST(Defaults)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("pinGroupPN");
  CHECK(pins.Valid());

  // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
  for (int cnt = 0; cnt < 2; ++cnt) {
    // Config
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
    CHECK_CLOSE(MAX_CURRENT, VI.GetConfigI(pins), 1e-10);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    // Connect
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
    CHECK_EQUAL((int)UTL_VOID_VALUE, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));

    // Clamp/Force
    CHECK_CLOSE(DEFAULT_ICLAMP, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-DEFAULT_ICLAMP, VI.GetClampImin(pins), 1e-10);
    CHECK_EQUAL(DEFAULT_VCLAMP_POS, VI.GetClampVmax(pins));
    CHECK_EQUAL(DEFAULT_VCLAMP_NEG, VI.GetClampVmin(pins));
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(DEFAULT_VOLTAGE, VI.GetForceV(pins));
    CHECK_EQUAL(DEFAULT_CURRENT, VI.GetForceI(pins));
    CHECK_EQUAL(DEFAULT_VRANGE, VI.GetForceVRange(pins));
    CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);

    // Measure
    CHECK_CLOSE(DEFAULT_INVALID_MEASURE_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);
    CHECK_EQUAL(DEFAULT_VRANGE, VI.GetMeasureVRange(pins));
    CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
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
    CHECK_EQUAL(MAX_VRANGE, VI.GetRailVmax(pins));
    CHECK_EQUAL(MIN_VRANGE, VI.GetRailVmin(pins));
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

    // test again after sot
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START); 
  }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run on simulator only
  if (!isSim())
    return;

  PinML pins("pinGroupPN");

  // Config

  VI.SetConfig(pins, 0.0, 0.0);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_CURRENT, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfig(pins, 3.0, 0.01, VI_CONFIG_PULSED);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_CURRENT, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfigIndependent(pins);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_CURRENT, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  // Connect

  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
  VI.Gate(pins, VI_GATE_ON);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

  // Clamp/Force

  VI.SetClampsI(pins, 0.02);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(MIN_ICLAMP, VI.GetClampImin(pins));

  VI.SetClampsI(pins, 0.02, -0.02);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(MIN_ICLAMP, VI.GetClampImin(pins));

  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VRANGE, 0.02);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(MIN_ICLAMP, VI.GetClampImin(pins));

  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VRANGE, 0.02, -0.02);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(MIN_ICLAMP, VI.GetClampImin(pins));

  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_IRANGE, 0.02, -0.02, VI_FORCE_REMOVE);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));


  CHECK_EQUAL(MIN_ICLAMP, VI.GetClampImin(pins));

  // Measure

  VI.SetMeasureDelay(pins, 1.0);
  CHECK_CLOSE(MEASURE_DELAY, VI.GetMeasureDelay(pins), 1e-10);

  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 1.0);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));

  VI.ClearMeasurements(pins);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7.0, 4, 1.0);

  // Ripple - none

  // Waveform - none

  // Compensation

  VI.SetDefaultBandwidth(pins);

  // Miscellaneous

  VI.WaitForCharge(pins);
  VI.SetRailsV(pins, 1.0, -1.0);
  CHECK_EQUAL(MAX_VRANGE, VI.GetRailVmax(pins));
  CHECK_EQUAL(MIN_VRANGE, VI.GetRailVmin(pins));
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_POSITIVE);
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_NEGATIVE);
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_BALANCED);
  CHECK_EQUAL(MAX_VRANGE, VI.GetRailVmax(pins));
  CHECK_EQUAL(MIN_VRANGE, VI.GetRailVmin(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
}

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
TEST(Constraints)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("pinGroupPN");

  FloatS1D fmin, fmax;
  UnsignedS1D umin, umax;

  // Config/Connect

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
  CHECK_EQUAL(MAX_VOLTAGE, fmax);
  CHECK_EQUAL(MIN_VOLTAGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK_EQUAL(MAX_CURRENT, fmax);
  CHECK_EQUAL(MIN_CURRENT, fmin);

  // Clamp/Force

  VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
  CHECK_EQUAL(MAX_VOLTAGE, fmax);
  CHECK_EQUAL(MIN_VOLTAGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
  CHECK_EQUAL(MAX_IRANGE, fmax);
  CHECK_EQUAL(MIN_IRANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(MAX_ICLAMP, fmax);
  CHECK_EQUAL(DEFAULT_CURRENT, fmin);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(DEFAULT_CURRENT, fmax);
  CHECK_EQUAL(MIN_ICLAMP, fmin);

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(MAX_VCLAMP_POS, fmax);
  CHECK_EQUAL(MIN_VCLAMP_POS, fmin);

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(MAX_VCLAMP_NEG, fmax);
  CHECK_EQUAL(MIN_VCLAMP_NEG, fmin);

  // Measure

  VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
  CHECK_EQUAL(MAX_VRANGE, fmax);
  CHECK_EQUAL(MIN_VRANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
  CHECK_EQUAL(MAX_IRANGE, fmax);
  CHECK_EQUAL(MIN_IRANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
  CHECK_EQUAL(MAX_MEASURE_SAMPLES, umax);
  CHECK_EQUAL(MIN_MEASURE_SAMPLES, umin);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK_EQUAL(MEASURE_DELAY, fmax);
  CHECK_EQUAL(MEASURE_DELAY, fmin);

  // Ripple - none
  // Waveform - none
  // Compensation - none
  // Miscellaneous - none
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate viAwgmwPpmuEUT.err or viDigmwPpmuEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viAwgmwPpmuEUT.ut or viDigmwPpmuEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run on simulator only
  if (!isSim())
    return;

  PinML pins("pinGroupPN");
  PinML oddPinsP("pinGroupOddP");
  PinML evenPinsP("pinGroupEvenP");
  PinM  pin("pin1P");

  // Config - none

  // Connect

  enum { VIConnectHsModeSize = 3, VIGateModeSize = 3, VITriggerTypeSize = 3};
  VI_CONNECT_MODE hsModes[VIConnectHsModeSize] = { VI_MODE_REMOTE_HIZ, VI_MODE_VM, VI_MODE_THROUGH };
  for (int mdx = 0; mdx < VIConnectHsModeSize; ++mdx)
    VI.Connect(pins, VI_TO_DUT, hsModes[mdx]);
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

  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
  csv = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START);
  CHECK(csv == (int)UTL_VOID_VALUE);
  StringS1D sv = VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START);
  CHECK(sv == "");
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
  csv = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP);
  CHECK(csv == (int)UTL_VOID_VALUE);
  sv = VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP);
  CHECK(sv == "");
  VI_TRIGGER_TYPE trigTypes[VITriggerTypeSize] = {VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
  for (int tdx = 0; tdx < VITriggerTypeSize; ++tdx) {
    VI.ConnectSourceTrigger(pins, trigTypes[tdx], "Sync1");
    csv = VI.GetSourceTriggerConnectState(pins, trigTypes[tdx]);
    CHECK(csv == (int)UTL_VOID_VALUE);
    sv = VI.GetSourceTriggerSyncRef(pins, trigTypes[tdx]);
    CHECK(sv == "");
    VI.DisconnectSourceTrigger(pins, trigTypes[tdx]);
  }

  DIGITAL.DisconnectSyncRef("Sync1");
  // Clamp - none

  // Force
  VI.ForceV(pins, 2.0, -1.9); // must comply with force <= range, imitate user constraints test
  {
    FloatM1D value(pins.GetNumPins(), 1.0);
    value[SITE_1][1] = 2.0;
    VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), -1.9)); // must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(0.0, VI.GetForceV(pins));
  }

  // Measure

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM1D vdiffM1D;
  VI.MeasureVdiffAverage(oddPinsP, evenPinsP, vdiffM1D, utlVoidM1D);
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM2D vdiffM2D;
  VI.MeasureVdiffSamples(oddPinsP, evenPinsP, vdiffM2D, utlVoidM2D);
  enum { VIMeasTypeSize = 5 };
  VI_MEASURE_TYPE measTypes[VIMeasTypeSize] = {
    VI_MEASURE_RAIL_MAX,
    VI_MEASURE_RAIL_MIN,
    VI_MEASURE_MS_HS,
    VI_MEASURE_MS_LS,
    VI_MEASURE_VCHARGE };
  for (int mdx = 0; mdx < VIMeasTypeSize; ++mdx)
    VI.StartMeasure(pins, measTypes[mdx], VI_MEASURE_AVERAGE, 7.0, 1, 1.0);
  VI.StartMeasureDiff(oddPinsP, evenPinsP, VI_MEASURE_I, VI_MEASURE_SAMPLES);
  VI.StartMeasureDiff(oddPinsP, evenPinsP, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7.0, 4, 1.0);
  VI.GetMeasureRefPins();

  // Ripple

  VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED);
  VI.DisconnectRipple(pins);
  VIRippleConnectPathM1D rcv = VI.GetRippleConnectPath(pins);
  CHECK(rcv == (int)UTL_VOID_VALUE);
  VIRippleModeM1D rmv = VI.GetRippleMode(pins);
  CHECK(rmv == (int)UTL_VOID_VALUE);
  VI.SetRippleGain(pins, 1.0);
  fv = VI.GetRippleGain(pins);
  CHECK(fv == UTL_VOID_VALUE);

  // Waveform

  VI.DefineWaveform("ArbitraryWaveform", pins);
  VI.DefineWaveform("ArbitraryWaveform", pins, VI_FORCE_V);
  CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("ArbitraryWaveform"));

  VI.DefineSineWaveform("SineWaveform", pins, 1.3 V, 1.4 V, 1 kHz, 0.15, 16);
  VI.DefineSineWaveform("SineWaveform", pins, 1.3 V, 1.4 V, 1 kHz, 0.15, 16, VI_FORCE_V);
  CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
  CHECK_EQUAL(1.3, VI.GetSineWaveformAmplitude("SineWaveform"));
  CHECK_EQUAL(1.4, VI.GetSineWaveformOffset("SineWaveform"));
  CHECK_EQUAL(0.15, VI.GetSineWaveformPhase("SineWaveform"));
  CHECK_EQUAL(1 kHz, VI.GetSineWaveformFrequency("SineWaveform"));
  VI.LoadWaveform("SineWaveform");
  VI.SelectWaveform("SineWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.StopWaveform(pins);
  VI.DeleteWaveform("SineWaveform");

  VI.DefineRampWaveform("RampWaveform", pins, 0 V, 3.4 V, 16);
  VI.DefineRampWaveform("RampWaveform", pins, 0 V, 3.4 V, 16, VI_FORCE_V);
  CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
  CHECK_EQUAL(0, VI.GetRampWaveformStartLevel("RampWaveform"));
  CHECK_EQUAL(3.4, VI.GetRampWaveformStopLevel("RampWaveform"));
  VI.LoadWaveform("RampWaveform");
  VI.SelectWaveform("RampWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.StopWaveform(pins);

  VI.DefineTriangleWaveform("TriangleWaveform", pins, 0.2 V, 2.7 V, 16);
  VI.DefineTriangleWaveform("TriangleWaveform", pins, 0.2 V, 2.7 V, 16, VI_FORCE_V);
  CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
  CHECK_EQUAL(0.2, VI.GetTriangleWaveformStartLevel("TriangleWaveform"));
  CHECK_EQUAL(2.7, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"));
  CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
  CHECK_EQUAL(16, VI.GetWaveformSamples("TriangleWaveform"));
  VI.SetWaveformSampleRate("TriangleWaveform", 1000);
  VI.GetWaveformSampleRate("TriangleWaveform", pins);
  VI.SetWaveformRange("TriangleWaveform", 3.0);
  VI.GetWaveformRange ("TriangleWaveform", pins);
  VI.SetWaveformLoopCount("TriangleWaveform", 1);
  CHECK_EQUAL(1, VI.GetWaveformLoopCount("TriangleWaveform"));
  VI.LoadWaveform("TriangleWaveform");
  VI.SelectWaveform("TriangleWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.StopWaveform(pins);
  VI.GetWaveformNames(pin);
  VI.DeleteAllWaveforms();

  // Compensation

  VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, 1.0e-6);
  VICompensationTypeM1D ctv = VI.GetCompensationVType(pins);
  CHECK(ctv == (int)UTL_VOID_VALUE);
  fv = VI.GetCompensationVCload(pins);
  CHECK(fv == UTL_VOID_VALUE);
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
  VI.SetSource(pins, VI_SOURCE_VIS);
  VISourceM1D srcv = VI.GetSource(pins);
  CHECK(srcv == (int)UTL_VOID_VALUE);
}

// Below are test blocks categorized as in the syntax document
// Test the Config routines
TEST(Config)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester
  // test using pinlist
  PinML pins("pinGroupPN");

  VI.SetConfig(pins, MAX_VOLTAGE, MAX_CURRENT, VI_CONFIG_CONTINUOUS);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_CURRENT, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  int pinIdx(0);
  int adapterChanExpect[2][2] = { {1, 3}, {2, 4} };
  PinM pin("pin1P");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "AWG/DIG MW GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1P+pin2P");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "AWG/DIG MW GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }
}

// Below are test blocks categorized as in the syntax document
// Test the Connect routines
TEST(Connect)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester
  // test using pinlist
  PinML pins("pinGroupPN");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 2, VIConnectModeSize = 3 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT, VI_LOOPBACK };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE };

  VI.Initialize(pins);

  for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
    for (int mdx = 0; mdx < VIConnectModeSize; ++mdx) {
      // test VI.Connect(PinML, path, mode)
      VI.Connect(pins, paths[pdx], modes[mdx]);
      // test VI.ConnectDZ(PinML, mode)
      VI.ConnectDZ(pins, modes[mdx]);
      CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
      CHECK_EQUAL(modes[mdx], VI.GetConnectMode(pins));
      CHECK_EQUAL(modes[mdx], VI.GetConnectDZMode(pins));
    }
  }

  // test Disconnect
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

  // Test multiple site values
  VIConnectPathM1D pathM1D(pins.GetNumPins());
  VIConnectModeM1D modeM1D(pins.GetNumPins());
  pathM1D[SITE_1] = VI_TO_DUT;
  pathM1D[SITE_2] = VI_LOOPBACK;
  modeM1D[SITE_1] = VI_MODE_LOCAL;
  modeM1D[SITE_2] = VI_MODE_REMOTE;

  // test VI.Connect(PinM, path, mode) for multiple site values
  VI.Connect(pins, pathM1D, modeM1D);
  // test VI.ConnectDZ(PinM, mode) for multiple site values
  VI.ConnectDZ(pins, modeM1D);
  CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
  CHECK_EQUAL(modeM1D, VI.GetConnectMode(pins));
  CHECK_EQUAL(modeM1D, VI.GetConnectDZMode(pins));

  // test Disconnect to restore the pin's setup to default
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
}

// Test the Clamp/Force routines
TEST(Force)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester

  // test using pinlist
  PinML pins("pinGroupPN");

  int const forceControlLen(6);
  VIForceControlS forceControls[forceControlLen] = {
    VI_FORCE_APPLY,
    VI_FORCE_CONNECT,
    VI_FORCE_ENABLE,
    VI_FORCE_REMOVE,
    VI_FORCE_DISABLE,
    UTL_VOID};

  // Test forcing voltage for scalar values
  {
    int const vrangeLen = 3;
    double vforces[vrangeLen] =   {-4.0, 0.0,  10.0};
    double vrangeshw[vrangeLen] = {14.4, 14.4, 14.4};
    int const iclampLen = 1;
    double iclamps[iclampLen] = {MAX_ICLAMP};
    double iclampshw[iclampLen] = {MAX_ICLAMP};

    for (int vdx = 0; vdx < vrangeLen; ++vdx) {
      double force = vforces[vdx];
      double const range(fabs(force) + 0.4);
      double rangehw = vrangeshw[vdx];
      VI.SetClampsI (pins, iclamps[0]);
      VI.ForceV(pins, force);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclamps[0], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclamps[0], VI.GetClampImin(pins));

      if (force > 0 && force <= 4.4) {
        VI.ForceV(pins, -force);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      }

      // Test ForceV(PinML, FloatM1D, FloatM1D)
      VI.SetClampsI (pins, iclamps[0], -iclamps[0]);
      VI.ForceV(pins, force, range);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclamps[0], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclamps[0], VI.GetClampImin(pins));

      // since the force range is not symetrical, we only can test a negative
      // force if the force is bigger than 0 and less than or equal to 4.4.
      if (force > 0 && force <= 4.4) {
        VI.ForceV(pins, -force, -force - 0.4);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      }

      for (int idx = 0; idx < iclampLen; ++idx) {
        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, range, iclamps[idx]);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampshw[idx], VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampshw[idx], VI.GetClampImin(pins));

        for (int jdx = 0; jdx < iclampLen; ++jdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
          VI.Force(pins, VI_FORCE_V, force, range, iclamps[idx], -iclamps[jdx]);
          CHECK_EQUAL(force, VI.GetForceV(pins));
          CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
          CHECK_EQUAL(iclampshw[idx], VI.GetClampImax(pins));
          CHECK_EQUAL(-iclampshw[idx], VI.GetClampImin(pins));

          for (int kdx = 0; kdx < forceControlLen; ++kdx) {
            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
            VI.Force(
              pins,
              VI_FORCE_V,
              force,
              range, // voltage force range
              MAX_IRANGE, // current measure range
              iclamps[idx],
              -iclamps[jdx],
              forceControls[kdx]);
            CHECK_EQUAL(force, VI.GetForceV(pins));
            CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
            CHECK_EQUAL(iclampshw[idx], VI.GetClampImax(pins));
            CHECK_EQUAL(-iclampshw[idx], VI.GetClampImin(pins));
          }
        }
      }
    }
  }

  // Test forcing voltage for multisite values
  {
    FloatM1D vforceM1D(pins.GetNumPins());
    FloatM1D vrangeM1D(pins.GetNumPins());
    FloatM1D irangeM1D(pins.GetNumPins());
    FloatM1D iclampM1D(pins.GetNumPins());
    vforceM1D[SITE_1] = 2.5;
    vforceM1D[SITE_2] = 4.5;
    vrangeM1D[SITE_1] = 14;
    vrangeM1D[SITE_2] = 14.1;
    irangeM1D[SITE_1] = 0.024;
    irangeM1D[SITE_2] = 0.025;
    iclampM1D[SITE_1] = 0.025;
    iclampM1D[SITE_2] = 0.024;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceV(PinML, FloatM1D)
    VI.SetClampsI(pins, iclampM1D);
    VI.ForceV(pins, vforceM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(14.4, VI.GetForceVRange(pins));
    CHECK_EQUAL(0.025, VI.GetClampImax(pins));
    CHECK_EQUAL(-0.025, VI.GetClampImin(pins));

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VI.ForceV(pins, vforceM1D, vrangeM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(14.4, VI.GetForceVRange(pins));
    CHECK_EQUAL(0.025, VI.GetClampImax(pins));
    CHECK_EQUAL(-0.025, VI.GetClampImin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(14.4, VI.GetForceVRange(pins));
    CHECK_EQUAL(0.025, VI.GetClampImax(pins));
    CHECK_EQUAL(-0.025, VI.GetClampImin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D, -iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(14.4, VI.GetForceVRange(pins));
    CHECK_EQUAL(0.025, VI.GetClampImax(pins));
    CHECK_EQUAL(-0.025, VI.GetClampImin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VI.Force(
      pins,
      VI_FORCE_V,
      vforceM1D,
      vrangeM1D, // voltage force range
      irangeM1D, // current measure range
      iclampM1D,
      -iclampM1D,
      forceControl);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(14.4, VI.GetForceVRange(pins));
    CHECK_EQUAL(0.025, VI.GetClampImax(pins));
    CHECK_EQUAL(-0.025, VI.GetClampImin(pins));
  }

  // Test forcing current for scalar values
  {
    int const irangeLen = 5;
    double iforces[irangeLen] =   {1e-6, 19e-6, 190e-6, 1.5e-3, 23e-3};
    double irangeshw[irangeLen] = {2e-6, 20e-6, 200e-6, 2e-3  , 25e-3};
    int const vclampLen = 1;
    double vclampsPos[vclampLen] = {MAX_VCLAMP_POS};
    double vclampshwPos[vclampLen] = {MAX_VCLAMP_POS};
    double vclampsNeg[vclampLen] = {MIN_VCLAMP_NEG};
    double vclampshwNeg[vclampLen] = {MIN_VCLAMP_NEG};
    for (int idx = 0; idx < irangeLen - 1; ++idx) {
      double force = iforces[idx];
      double rangehw = irangeshw[idx];

      // Test ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, vclampsPos[0], vclampsNeg[0]);
      VI.ForceI(pins, force);
      CHECK_EQUAL(force, VI.GetForceI(pins));
      CHECK_EQUAL(rangehw, VI.GetForceIRange(pins));
      CHECK_EQUAL(vclampsPos[0], VI.GetClampVmax(pins));
      CHECK_EQUAL(vclampsNeg[0], VI.GetClampVmin(pins));

      if (force) { // no need to test -0, it is the same as 0
        VI.ForceI(pins, -force);
        CHECK_EQUAL(-force, VI.GetForceI(pins));
        CHECK_EQUAL(rangehw, VI.GetForceIRange(pins));
      }
      for (int vdx = vclampLen; --vdx >= 0;) { // inverse: no clampV restore
        int jdx = (vdx == vclampLen - 1 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
        force = iforces[jdx];
        rangehw = irangeshw[jdx];

        // since current clamp is not symetrical, cannot test this statement
        //VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclampsPos[vdx]);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclampsPos[vdx], vclampsNeg[vdx]);
        CHECK_EQUAL(force, VI.GetForceI(pins));
        CHECK_EQUAL(rangehw, VI.GetForceIRange(pins));
        CHECK_EQUAL(vclampshwPos[vdx], VI.GetClampVmax(pins));
        CHECK_EQUAL(vclampshwNeg[vdx], VI.GetClampVmin(pins));

        for (int kdx = 0; kdx < forceControlLen; ++kdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(
            pins,
            VI_FORCE_I,
            force,
            force + 10e-9, // current force range
            3.6,           // voltage measure range
            vclampsPos[vdx],
            vclampsNeg[vdx],
            forceControls[kdx]);

          CHECK_EQUAL(force, VI.GetForceI(pins));
          CHECK_EQUAL(rangehw, VI.GetForceIRange(pins));
          CHECK_EQUAL(vclampshwPos[vdx], VI.GetClampVmax(pins));
          CHECK_EQUAL(vclampshwNeg[vdx], VI.GetClampVmin(pins));
        }
      }
    }
  }

  // Test forcing current for multsite values
  {
    int const numOfPins(pins.GetNumPins());
    FloatM1D iforceM1D(numOfPins);
    FloatM1D irangeM1D(numOfPins);
    FloatM1D vrangeM1D(numOfPins);
    FloatM1D vclampPosM1D(numOfPins);
    FloatM1D vclampNegM1D(numOfPins);
    iforceM1D[SITE_1] = 1.2e-6;
    iforceM1D[SITE_2] = 2.5e-3;
    irangeM1D[SITE_1] = 2e-6;
    irangeM1D[SITE_2] = 25e-3;
    vrangeM1D[SITE_1] = MAX_VRANGE;
    vrangeM1D[SITE_2] = MAX_VRANGE;
    vclampPosM1D[SITE_1] = MAX_VCLAMP_POS;
    vclampPosM1D[SITE_2] = MAX_VCLAMP_POS;
    vclampNegM1D[SITE_1] = MIN_VCLAMP_NEG;
    vclampNegM1D[SITE_2] = MIN_VCLAMP_NEG;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.SetClampsV(pins, vclampPosM1D, vclampNegM1D);
    VI.ForceI(pins, iforceM1D);
    CHECK_EQUAL(iforceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(irangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampPosM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(vclampNegM1D, VI.GetClampVmin(pins));

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.ForceI(pins, iforceM1D, irangeM1D);
    CHECK_EQUAL(iforceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(irangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampPosM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(vclampNegM1D, VI.GetClampVmin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    // Cannot test this VI statement since the vclamp is not symetrical
    //VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampPosM1D, vclampNegM1D);
    CHECK_EQUAL(iforceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(irangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampPosM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(vclampNegM1D, VI.GetClampVmin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VI.Force(
      pins,
      VI_FORCE_I,
      iforceM1D,
      irangeM1D, // voltage force range
      vrangeM1D, // current measure range
      vclampPosM1D,
      vclampNegM1D,
      forceControl);
    CHECK_EQUAL(iforceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(irangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampPosM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(vclampNegM1D, VI.GetClampVmin(pins));
  }
}

// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(VFVMCpuTrigger)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // test using pinlist
  PinML const pins("pinGroupPN");

  // Measure Trigger setup
  //VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double vForces[vforceSize]  =       { 1.2, 3.5  };
  double vfRanges[vforceSize] =       { 2.4, 10.0 };
  double vmRanges[vforceSize] =       { 2.4, 10.0 };
  double vmRangesChange[vforceSize] = { 4.0, 14.4 };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM1D Results;     
  FloatM ResultsM;
  
  UnsignedM1D ResultsUnsigned;
 
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetTimeout(0.01); // 10 msec
  CHECK_EQUAL(0.01, VI.GetTimeout());

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    MEASURE_METHOD const measMethod(measMethods[methodIdx]);
    VI.SetMeasureMethod(measMethod);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], MAX_ICLAMP);
      delayMgr.Wait(0.001);
      double const expectedVal(isSim() ? 0.0 : vForces[forceIdx]);
      double const resolutionVal(expectedVal * 0.1); // 10% of expected value
      double const expectedGangVal(expectedVal * 4); // 4 pins per site
      double const resolutionGangVal(resolutionVal * 4); // 4 pins per site
      VI.InitializeMeasure(pins);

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
          CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            VI.ReadMeasureCount(pins, ResultsUnsigned, utlVoidM1D);
            CHECK_EQUAL(1, ResultsUnsigned);
            VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          } else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            VI.ReadMeasureCount(pins, ResultsUnsigned, utlVoidM1D);
            CHECK_EQUAL(measSamples[sampleIdx], ResultsUnsigned);
            FloatM2D ResultsM2D;
            VI.ReadMeasureSamples(pins, ResultsM2D, utlVoidM2D);
            CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
          }

          // start auto measure
          VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(pins));
          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
          else {
            FloatM2D ResultsM2D;
            VI.ReadMeasureSamples(pins, ResultsM2D, utlVoidM2D);
            CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
          }

          // start auto measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
            VI.ReadMeasureGanged(pins, ResultsM, expectedVal);
            CHECK_CLOSE(expectedGangVal, ResultsM, resolutionGangVal);
          }

          // change measure range 
          VI.SetMeasureVRange(pins, vmRangesChange[forceIdx]);
          CHECK_EQUAL(14.4, VI.GetMeasureVRange(pins));

          VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
          CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));
         
          // start and read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.MeasureVAverage(pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
          else {
            FloatM2D ResultsM2D;
            VI.MeasureVSamples(pins, ResultsM2D, utlVoidM2D);
            CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
          }
        }
      }
    }
  }

  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}

// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
// ForceV value larger than the voltage clamps set doing ForceI before
TEST(SPR191797)
{
  TestMsg tm(__PRETTY_FUNCTION__);
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // test using pinlist
  PinML const pins("pinGroupPN");

  // Measure Trigger setup
  //VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  enum { vforceSize = 1, measModeSize = 1, measSampleSize = 1, measMethodSize = 1 };
  double vForces[vforceSize]  =       { 2.0  };
  double vfRanges[vforceSize] =       { 2.4 };
  double vmRanges[vforceSize] =       { 2.4 };
  double vmRangesChange[vforceSize] = { 4.0 };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };
  int measSamples[measSampleSize] = { 2 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_PARALLEL };
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM1D Results;     
  FloatM ResultsM;
  
  UnsignedM1D ResultsUnsigned;
 
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetTimeout(0.01); // 10 msec
  CHECK_EQUAL(0.01, VI.GetTimeout());

  // Setting the VClamp to smaller (1V) than the VForce (2V) for measurement to make sure VoltageClamps are moved out for VForce operation
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, 1_V, -1_V);
  delayMgr.Wait(0.001);

  int methodIdx = 0;
  {
    MEASURE_METHOD const measMethod(measMethods[0]);
    VI.SetMeasureMethod(measMethod);
    CHECK_EQUAL(measMethod, VI.GetMeasureMethod()); 

    int forceIdx = 0;
    {
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], MAX_ICLAMP);
      delayMgr.Wait(0.001);
      double const expectedVal(isSim() ? 0.0 : vForces[forceIdx]);
      double const resolutionVal(expectedVal * 0.1); // 10% of expected value
      double const expectedGangVal(expectedVal * 4); // 4 pins per site
      double const resolutionGangVal(resolutionVal * 4); // 4 pins per site
      VI.InitializeMeasure(pins);

      int modeIdx = 0;
      {
        int sampleIdx = 0;
        {
          // std::ostringstream buffer;
          // buffer << "    measMethod: " << measMethod
          //        << ", vForces: " << vForces[forceIdx]
          //        << ", vfRanges: " << vfRanges[forceIdx]
          //        << ", measModes: " << measModes[modeIdx]
          //        << ", measSamples: " << measSamples[sampleIdx]
          //        << std::endl;
          // LTXC::UT_DEBUG::subTestHeader(buffer.str());

          VI.SetMeasureSamples(pins, measSamples[sampleIdx]);
          CHECK_EQUAL(measSamples[sampleIdx], VI.GetMeasureSamples(pins));
         
          // start and read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.MeasureVAverage(pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
            UT_DEBUG::checkClose(pins, expectedVal, Results, resolutionVal);
          }
        }
      }
    }
  }

  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}

// Test the Measure Rountines: force current and measure voltage with CPU trigger
TEST(IFVMCpuTrigger)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double iForces[vforceSize]  =       { 1.9e-3, 24e-3 };
  double ifRanges[vforceSize] =       { 2e-3  , 25e-3 };
  double vExpects[vforceSize] =       { 9.5e-2, 1.2   };
  double vmRanges[vforceSize] =       { 14.4  , 14.4  };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  for (int pinTypeIdx = 0; pinTypeIdx < 2; ++pinTypeIdx) { // test P and N sides
    PinML const pins(pinTypeIdx == 0 ? "pinGroupP" : "pinGroupN");
    PinML const digPins(pinTypeIdx == 0 ? "digPinGroupP" : "digPinGroupN");

    // Measure Trigger setup
    //VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
    // Invalid measure value
    VI.SetInvalidMeasureValue(pins, 2e32);
    CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(pins.GetNumPins());
    utlVoidM2D = UTL_VOID; 
    FloatM1D Results;     
    FloatM ResultsM;
    UnsignedM1D UnsignedResults;
  
    // Initialize Clamp/Force
    VI.Force(pins, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

    VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
    VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL);
    VI.ConnectDZ(pins, VI_MODE_LOCAL);
    DSP.SetResolution(digPins, DSP_RESOLUTION_HS);
    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_SE);
    DSP.SetDUTImpedance(digPins, 50); // connect to an internal 50 Ohms resistor
    VI.Gate(pins, VI_GATE_ON);

    VI.InitializeMeasure(pins);

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_I, iForces[forceIdx], ifRanges[forceIdx], MAX_VCLAMP_POS, MIN_VCLAMP_NEG);
      delayMgr.Wait(0.001);
      double const expectedVal(isSim() ? 0.0 : vExpects[forceIdx]);
      double const resolutionVal(expectedVal * 0.1); // 10% of expected value
      double const expectedGangVal(expectedVal * 2); // 2 pins per site
      double const resolutionGangVal(resolutionVal * 2); // 2 pins per site
      //VI.InitializeMeasure(pins);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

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

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(1, UnsignedResults );
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults );
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(pins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(pins, Results,utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(pins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
              VI.ReadMeasureGanged(pins, ResultsM, expectedVal);
              CHECK_CLOSE(expectedGangVal, ResultsM, resolutionGangVal);
            }

            VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));
         
            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureVAverage(pins, Results ,utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.MeasureVSamples(pins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }
          }
        }
      }
    }
    DSP.SetDUTImpedance(digPins, 0);
    DSP.Disconnect(digPins, DSP_LOOPBACK);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  }
}

// Test the Measure Rountines: force voltage and measure current with CPU trigger on P/N sides
TEST(VFIMCpuTrigger)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double vForces[vforceSize]  =       { 7.5e-2 , 9.5e-2, 1.2   };
  double vfRanges[vforceSize] =       { 14.4 ,   14.4  , 14.4  };
  double iExpects[vforceSize] =       { 1.5e-3 , 1.9e-3, 24e-3 };
  double imRanges[vforceSize] =       { 2e-3 ,   2e-3  , 25e-3 };
  double imRangesChange[vforceSize] = { 2e-3 ,   25e-3 , 25e-3 };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  for (int pinTypeIdx = 0; pinTypeIdx < 2; ++pinTypeIdx) { // test P and N sides
    PinML const pins(pinTypeIdx == 0 ? "pinGroupP" : "pinGroupN");
    PinML const digPins(pinTypeIdx == 0 ? "digPinGroupP" : "digPinGroupN");

    // Measure Trigger setup
    //VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
    // Invalid measure value
    VI.SetInvalidMeasureValue(pins, 2e32);
    CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(pins.GetNumPins());
    utlVoidM2D = UTL_VOID; 
    FloatM1D Results;     
    FloatM ResultsM;
    UnsignedM1D UnsignedResults;

    // Initialize Clamp/Force
    VI.Force(pins, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

    VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
    VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL);
    VI.ConnectDZ(pins, VI_MODE_LOCAL);
    DSP.SetResolution(digPins, DSP_RESOLUTION_HS);
    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_SE);
    DSP.SetDUTImpedance(digPins, 50); // connect to an internal 50 Ohms resistor
    VI.Gate(pins, VI_GATE_ON);

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], MAX_ICLAMP);
      delayMgr.Wait(0.001);
      double const expectedVal(isSim() ? 0.0 : iExpects[forceIdx]);
      double const resolutionVal(expectedVal * 0.28); // 28% of expected value
      double const expectedGangVal(expectedVal * 2); // 2 pins per site
      double const resolutionGangVal(resolutionVal * 2); // 2 pins per site
      VI.InitializeMeasure(pins);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

        for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              pins,
              VI_MEASURE_I,
              measModes[modeIdx],
              imRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(1, UnsignedResults  );
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults );
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(pins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(pins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
              VI.ReadMeasureGanged(pins, ResultsM , expectedVal);
              CHECK_CLOSE(expectedGangVal,  ResultsM, resolutionGangVal);
            }

            // change measure range 
            VI.SetMeasureIRange(pins, imRangesChange[forceIdx]);
            CHECK_EQUAL(imRangesChange[forceIdx], VI.GetMeasureIRange(pins));

            VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));
         
            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureIAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.MeasureISamples(pins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }
          }
        }
      }
    }
    DSP.SetDUTImpedance(digPins, 0);
    DSP.Disconnect(digPins, DSP_LOOPBACK);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  }
}

// Test the Measure Rountines: force current and measure current with CPU trigger on P/N sides
TEST(IFIMCpuTrigger)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 5, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double iForces[vforceSize]  =       { 1.5e-6, 15e-6, 150e-6, 1.5e-3, 15e-3 };
  double ifRanges[vforceSize] =       { 2e-6  , 20e-6, 200e-6, 2e-3  , 25e-3 };
  double iExpects[vforceSize] =       { 1.5e-6, 15e-6, 150e-6, 1.5e-3, 15e-3 };
  double imRanges[vforceSize] =       { 2e-6  , 20e-6, 200e-6, 2e-3  , 25e-3 };
  double imRangesChange[vforceSize] = { 1.6e-6, 16e-6, 160e-6, 1.6e-3, 16e-3 };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  for (int pinTypeIdx = 0; pinTypeIdx < 2; ++pinTypeIdx) { // test P and N sides
    PinML const pins(pinTypeIdx == 0 ? "pinGroupP" : "pinGroupN");
    PinML const digPins(pinTypeIdx == 0 ? "digPinGroupP" : "digPinGroupN");

    // Measure Trigger setup
    //VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
    // Invalid measure value
    VI.SetInvalidMeasureValue(pins, 2e32);
    CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(pins.GetNumPins());
    utlVoidM2D = UTL_VOID; 
    FloatM1D Results;     
    FloatM ResultsM;
    UnsignedM1D UnsignedResults;

    // Initialize Clamp/Force
    // Clamp/Force setup
    VI.Force(pins, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Force(pins, VI_FORCE_I, 0.0, MAX_CURRENT, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

    VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
    VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL);
    VI.ConnectDZ(pins, VI_MODE_LOCAL);
    DSP.SetResolution(digPins, DSP_RESOLUTION_HS);
    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_SE);
    DSP.SetDUTImpedance(digPins, 50);
    VI.Gate(pins, VI_GATE_ON);

    VI.InitializeMeasure(pins);

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_I, iForces[forceIdx], ifRanges[forceIdx], MAX_VCLAMP_POS, MIN_VCLAMP_NEG);
      CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
      delayMgr.Wait(0.001);
      double const expectedVal(isSim() ? 0.0 : iExpects[forceIdx]);
      double const resolutionVal(expectedVal * 0.1); // 10% of expected value
      double const expectedGangVal(expectedVal * 2); // 2 pins per site
      double const resolutionGangVal(resolutionVal * 2); // 2 pins per site
      //VI.InitializeMeasure(pins);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              pins,
              VI_MEASURE_I,
              measModes[modeIdx],
              imRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
             VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(1, UnsignedResults);
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults);
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(pins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(pins, ResultsM2D,utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
              VI.ReadMeasureGanged(pins, ResultsM, expectedVal);
              CHECK_CLOSE(expectedGangVal, ResultsM, resolutionGangVal);
            }

            // change measure range 
            VI.SetMeasureIRange(pins, imRangesChange[forceIdx]);
            CHECK_EQUAL(ifRanges[forceIdx], VI.GetMeasureIRange(pins));

            VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));
         
            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureIAverage(pins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal,Results , resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.MeasureISamples(pins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }
          }
        }
      }
    }
    DSP.SetDUTImpedance(digPins, 0);
    DSP.Disconnect(digPins, DSP_LOOPBACK);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  }
}

// Force 0.01A and measure average current on P-side in parallel strategy
TEST(Measure_IfAiPsideParallel)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester

  // test using pinlist
  PinML const pinsP("pinGroupP");
  PinML const digPinsP("digPinGroupP");

  // Measure Trigger setup
  //VI.DisconnectMeasureTrigger(pinsP, VI_TRIGGER_START);

  // Clamp/Force setup
  VI.Force(pinsP, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
  VI.Force(pinsP, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

  VI.Gate(pinsP, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pinsP, VI_LOOPBACK, VI_MODE_LOCAL);
  VI.ConnectDZ(pinsP, VI_MODE_LOCAL);
  DSP.SetResolution(digPinsP, DSP_RESOLUTION_HS);
  DSP.Connect(digPinsP, DSP_LOOPBACK, DSP_MODE_SE);
  DSP.SetDUTImpedance(digPinsP, 50);
  VI.Gate(pinsP, VI_GATE_ON);

  VI.InitializeMeasure (pinsP);

  // Clamp/Force setup
  VI.SetClampsV(pinsP, 4.4, -4.4);
  VI.Force(pinsP, VI_FORCE_I, 0.01, MAX_IRANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);
  // start measure
  VI.StartMeasure (pinsP, VI_MEASURE_I, VI_MEASURE_AVERAGE, MAX_IRANGE, 5, 10e-6);
  // read measure
  //FloatM1D Result1 = VI.ReadMeasureAverage (pinsP, 0.01);
  FloatM1D utlVoid(pinsP.GetNumPins());
  utlVoid = UTL_VOID; 
  FloatM1D Result1;
  VI.ReadMeasureAverage (pinsP, Result1, utlVoid);
  double const expectedVal(isSim() ? 0.0 : 0.01);
  double const resolutionVal(expectedVal * 0.1); // 10% of expected value
  CHECK_CLOSE(expectedVal, Result1, resolutionVal);

  // start and read measure
  //FloatM1D Result2 = VI.MeasureIAverage (pinsP, 0.01);
  FloatM1D Result2;
  VI.MeasureIAverage (pinsP, Result2, utlVoid);
  CHECK_CLOSE(expectedVal, Result2, resolutionVal);

  DSP.SetDUTImpedance(digPinsP, 0);
  DSP.Disconnect(digPinsP, DSP_LOOPBACK);
  VI.Disconnect(pinsP);
  VI.Gate(pinsP, VI_GATE_OFF_LOZ); // include force 0V
}

// Force 0.01A and measure average current on N-side in parallel strategy
TEST(Measure_IfAiNsideParallel)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester

  // test using pinlist
  PinML const pinsN("pinGroupN");
  PinML const digPinsN("digPinGroupN");

  // Measure Trigger setup
  //VI.DisconnectMeasureTrigger(pinsN, VI_TRIGGER_START);

  // Clamp/Force setup
  VI.Force(pinsN, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
  VI.Force(pinsN, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

  VI.Gate(pinsN, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pinsN, VI_LOOPBACK, VI_MODE_LOCAL);
  VI.ConnectDZ(pinsN, VI_MODE_LOCAL);
  DSP.SetResolution(digPinsN, DSP_RESOLUTION_HS);
  DSP.Connect(digPinsN, DSP_LOOPBACK, DSP_MODE_SE);
  DSP.SetDUTImpedance(digPinsN, 50);
  VI.Gate(pinsN, VI_GATE_ON);

  VI.InitializeMeasure (pinsN);

  // Clamp/Force setup
  VI.SetClampsV(pinsN, 4.4, -4.4);
  VI.Force(pinsN, VI_FORCE_I, 0.01, MAX_IRANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);
  // start measure
  VI.StartMeasure (pinsN, VI_MEASURE_I, VI_MEASURE_AVERAGE, MAX_IRANGE, 5, 10e-6);
  // read measure
  //FloatM1D Result1 = VI.ReadMeasureAverage (pinsN, 0.01);
  FloatM1D utlVoid(pinsN.GetNumPins());
  utlVoid = UTL_VOID; 
  FloatM1D Result1;
  VI.ReadMeasureAverage (pinsN, Result1, utlVoid);
  double const expectedVal(isSim() ? 0.0 : 0.01);
  double const resolutionVal(expectedVal * 0.1); // 10% of expected value
  CHECK_CLOSE(expectedVal, Result1, resolutionVal);

  // start and read measure
  //FloatM1D Result2 = VI.MeasureIAverage (pinsN, 0.01);
  FloatM1D Result2;
  VI.MeasureIAverage (pinsN, Result2, utlVoid);
  CHECK_CLOSE(expectedVal, Result2, resolutionVal);

  DSP.SetDUTImpedance(digPinsN, 0);
  DSP.Disconnect(digPinsN, DSP_LOOPBACK);
  VI.Disconnect(pinsN);
  VI.Gate(pinsN, VI_GATE_OFF_LOZ); // include force 0V
}

// Test the Measure Rountines: measure 1 sample when measure mode change from VFIM to VFVM
// to verify the delay is properly applied for board variation 50+
TEST(SPR192164)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // test using pinlist
  PinML const pins("pinGroupPN");

  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetMeasureVRange(pins, 0.5);
  // setting to VFIM
  VI.Force(pins, VI_FORCE_V, 0.1_V, 0.5_V, DEFAULT_IRANGE, MAX_ICLAMP, MIN_ICLAMP, VI_FORCE_ENABLE);
  delayMgr.Wait(0.001);

  double const expectedVal(isSim() ? 0.0 : 0.1);
  double const resolutionVal(expectedVal * 0.1); // 10% of expected value
  FloatM1D results;
  VI.SetMeasureSamples(pins, 1);
  // switching to VFVM which triggers a PMU start delay wait
  VI.MeasureVAverage(pins, results, expectedVal);
  CHECK_CLOSE(expectedVal, results, resolutionVal);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}

// Test the miscellaneous routines
TEST(Miscellaneous)
{
  TestMsg tm(__PRETTY_FUNCTION__);

  // run both on simulator and tester

  // test using UnsignedM
  PinML pins("pinGroupPN");

  VI.SetTimeout(0.001);
  CHECK_EQUAL(0.001, VI.GetTimeout());
  CHECK_EQUAL(false, VI.Wait(pins));

  VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
}
