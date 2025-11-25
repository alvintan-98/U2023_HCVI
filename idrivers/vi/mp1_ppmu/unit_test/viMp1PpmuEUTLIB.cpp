//-----------------------------------------------------------------------------
// viMp1PpmuEUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the mp1_ppmu driver.
// 
// This is a 2 site program.
//
//   Pins                                 Unison Channels          Resistors
//   --------------------------------------------------------------------------------
//   pin1-2,pin7-8,pin31-32               0-3,12-15,60-63          50 Ohm to 0V
//   pin3,pin9,pin33                      4-5,16-17,64-65          500 Ohm to 0V
//   pin4,pin10,pin34                     6-7,18-19,66-67          5 KOhm to 0V
//   pin5,pin11,pin35                     8-9,20-21,68-69          50 KOhm to 0V
//   pin6,pin12,pin36                     10-11,22-23,70-71        500 KOhm to 0V
//   pin13-14,pin19-20,pin25-26,pin37-38  24-27,36-39,48-51,72-75  50 Ohm to 3.3V
//   pin15,pin21,pin27,pin39              28-29,40-41,52-53,76-77  500 Ohm to 3.3V
//   pin16,pin22,pin28,pin40              30-31,42-43,54-55,78-79  5 KOhm to 3.3V
//   pin17,pin23,pin29,pin41              32-33,44-45,56-57,80-81  50 KOhm to 3.3V
//   pin18,pin24,pin30,pin42              34-35,46-47,58-59,82-83  500 KOhm to 3.3V
//
//   PinGroups         Pins
//   --------------------------------------------------------------------------------
//   pgAll             "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+
//                     pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+
//                     pin25+pin26+pin27+pin28+pin29+pin30+pin31+pin32+pin33+pin34+pin35+pin36+
//                     pin37+pin38+pin39+pin40+pin41+pin42"
//   pgAllPos          "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+
//                     pin31+pin32+pin33+pin34+pin35+pin36"
//   pgAllNeg          "pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+
//                     pin25+pin26+pin27+pin28+pin29+pin30+pin37+pin38+pin39+pin40+pin41+pin42"
//   pgOdd             "pin1"
//   pgEven            "pin2"
//   pgRange40mA       "pin1+pin2+pin7+pin8+pin13+pin14+pin19+pin20+pin25+pin26+pin31+pin32+pin37+pin38"
//   pgRange4mA        "pin3+pin9+pin15+pin21+pin27+pin33+pin39"
//   pgRange400uA      "pin4+pin10+pin16+pin22+pin28+pin34+pin40"
//   pgRange40uA       "pin5+pin11+pin17+pin23+pin29+pin35+pin41"
//   pgRange4uA        "pin6+pin12+pin18+pin24+pin30+pin36+pin42"
//   pgRange40mAPos    "pin1+pin2+pin7+pin8+pin31+pin32"
//   pgRange40mANeg    "pin13+pin14+pin19+pin20+pin25+pin26+pin37+pin38"
//   pgRange4mAPos     "pin3+pin9+pin33"
//   pgRange4mANeg     "pin15+pin21+pin27+pin39"
//   pgRange400uAPos   "pin4+pin10+pin34"
//   pgRange400uANeg   "pin16+pin22+pin28+pin40"
//   pgRange40uAPos    "pin5+pin11+pin35"
//   pgRange40uANeg    "pin17+pin23+pin29+pin41"
//   pgRange4uAPos     "pin6+pin12+pin36"
//   pgRange4uANeg     "pin18+pin24+pin30+pin42"
// 
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <unit_test/LtxUtso.h>

#include "../mp1_ppmu.h"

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

  // setenv DEBUG_BITS <dec>
  typedef enum {
    DBG_VM        = 0x0001, // dec = 1
    DBG_LB        = 0x0002, // dec = 2
    DBG_ICLAMP    = 0x0004, // dec = 4
    DBG_VCLAMP    = 0x0008, // dec = 8
    DBG_VFVM      = 0x0010, // dec = 16
    DBG_IFVM      = 0x0020, // dec = 32
    DBG_VFIM      = 0x0040, // dec = 64
    DBG_IFIM      = 0x0080, // dec = 128
    DBG_DC        = 0x0100, // dec = 256
    DBG_IFR_IMR_IC= 0x0200, // dec = 512
    DBG_ALL       = DBG_VM     | // dec = 1023
                    DBG_LB     |
                    DBG_ICLAMP |
                    DBG_VCLAMP |
                    DBG_VFVM   |
                    DBG_IFVM   |
                    DBG_VFIM   |
                    DBG_IFIM   |
                    DBG_DC     |
                    DBG_IFR_IMR_IC
  } DBG_FIELDS;

  int getDebugBits() {
    static char * debugStr(::getenv("DEBUG_BITS"));
    static int debug(debugStr == NULL ? 0 : atoi(debugStr));
    return debug;
  }

  bool isSkipNegTest() {
    static bool skipNegTest = !!::getenv("SKIP_NEGATIVE_TEST");
    return skipNegTest;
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

  double getIClampFromIRange(double iRange)
  {
    double iClamp(0.0);
    if (iRange <= IRANGE_4p096uA)
      iClamp = ICLAMP_4uA;
    else if (iRange <= IRANGE_40p96uA)
      iClamp = ICLAMP_40uA;
    else if (iRange <= IRANGE_409p6uA)
      iClamp = ICLAMP_400uA;
    else if (iRange <= IRANGE_4p096mA)
      iClamp = ICLAMP_4mA;
    else if (iRange <= IRANGE_40p96mA)
      iClamp = ICLAMP_40mA; 
    return iClamp;
  }

  const int SOURCE_SIZE(2);
  const int RANGE_SIZE(5);

  const double percent(0.15); // 15% of expected value
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
TEST(Defaults)
{
  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("pgAll");
  CHECK(pins.Valid());

  // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
  for (int cnt = 0; cnt < 3; ++cnt) {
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

    // Clamp/Force
    CHECK_CLOSE(DEFAULT_ICLAMP, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-DEFAULT_ICLAMP, VI.GetClampImin(pins), 1e-10);
    CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins));
    CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(DEFAULT_VOLTAGE, VI.GetForceV(pins));
    CHECK_EQUAL(DEFAULT_CURRENT, VI.GetForceI(pins));
    CHECK_EQUAL(DEFAULT_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);

    // Measure
    CHECK_CLOSE(DEFAULT_INVALID_MEASURE_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);
    CHECK_EQUAL(DEFAULT_VMEAS_RANGE, VI.GetMeasureVRange(pins));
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
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
    CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

    // test again after sot
    if (cnt == 0)
      dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START); 
    else
      dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

  PinML pins("pgAll");

  // Config

  VI.SetConfig(pins, 0.0, 0.0);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_CURRENT, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfig(pins, 3.0, 0.01, VI_CONFIG_PULSED);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_IRANGE, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfigIndependent(pins);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_IRANGE, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  // Connect

  // not support a remote connection; the connection made is the same as
  // VI_MODE_LOCAL
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  VI.ConnectDZ(pins, VI_MODE_REMOTE); 
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
  VI.Gate(pins, VI_GATE_ON);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

  // Force/Clamps - none

  // Measure

  VI.SetSamplesAverageCount(pins, 10);
  CHECK_EQUAL(DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT, VI.GetSamplesAverageCount(pins));
  VI.SetMeasureDelay(pins, 1.0);
  CHECK_CLOSE(MEASURE_DELAY, VI.GetMeasureDelay(pins), 1e-10);

  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 1.0);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));

  VI.ClearMeasurements(pins);

  // Ripple - none

  // Waveform - none

  // Compensation

  VI.SetDefaultBandwidth(pins);

  // Miscellaneous

  VI.SetRailsV(pins, 1.0, -1.0);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
  CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_POSITIVE);
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_NEGATIVE);
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_BALANCED);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
  CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  CHECK_EQUAL(false, VI.WaitForCharge(pins));
  CHECK_EQUAL(1, VI.ReadDutyCycleCredit(pins));
}


// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
TEST(Constraints)
{
  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("pgAll");

  FloatS1D fmin, fmax;
  UnsignedS1D umin, umax;

  // Config/Connect

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
  CHECK_EQUAL(MAX_VOLTAGE, fmax);
  CHECK_EQUAL(MIN_VOLTAGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK_EQUAL(MAX_IRANGE, fmax);
  CHECK_EQUAL(MIN_IRANGE, fmin);

  // Clamp/Force

  VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
  CHECK_EQUAL(MAX_VCLAMP/*MAX_VFORCE_RANGE*/, fmax);
  CHECK_EQUAL(MIN_VCLAMP/*MIN_VFORCE_RANGE*/, fmin);

  VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
  CHECK_EQUAL(MAX_IRANGE, fmax);
  CHECK_EQUAL(MIN_IRANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(MAX_ICLAMP, fmax);
  CHECK_EQUAL(DEFAULT_CURRENT, fmin);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(-DEFAULT_CURRENT, fmax);
  CHECK_EQUAL(MIN_ICLAMP, fmin);

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(MAX_VCLAMP, fmax);
  CHECK_EQUAL(0.0, fmin);

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(0.0, fmax);
  CHECK_EQUAL(MIN_VCLAMP, fmin);

  // Measure

  VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
  CHECK_EQUAL(MAX_VMEAS_RANGE, fmax);
  CHECK_EQUAL(MIN_VMEAS_RANGE, fmin);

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
// to generate viTMp1PpmuEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viMp1PpmuEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
  // run on simulator only
  if (!isSim())
    return;

  if (isSkipNegTest())
    return;

  PinML pins("pgAll");
  PinML oddPins("pgOdd");
  PinML evenPins("pgEven");
  PinM  pin("pin1");

  // Config - none

  // Connect

  enum { VIConnectHsModeSize = 2, VIConnectMsModeSize = 3, VIGateModeSize = 3, VITriggerTypeSize = 3, VIGuardModeSize = 2};
  VI_CONNECT_MODE hsModes[VIConnectHsModeSize] = { VI_MODE_REMOTE_HIZ, VI_MODE_THROUGH };
  for (int hdx = 0; hdx < VIConnectHsModeSize; ++hdx)
    VI.Connect(pins, VI_TO_DUT, hsModes[hdx]);
  VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL);

  VI.ConnectMS(pins);
  VI.DisconnectMS(pins);
  ConnectStateM1D csv = VI.GetMSState(pins);
  CHECK(csv == (int)UTL_VOID_VALUE);

  VI_CONNECT_MS_MODE msModes[VIConnectMsModeSize] = { VI_CONNECT_MS_LS, VI_CONNECT_MS_HS, VI_CONNECT_MS_BOTH };
  for (int mdx = 0; mdx < VIConnectMsModeSize; ++mdx) {
    VI.ConnectMS(pins, msModes[mdx]);
    VIConnectMSModeM1D cmsv = VI.GetConnectMSMode(pins);
    CHECK(cmsv == (int)UTL_VOID_VALUE);
  }

  VI.Gate(pins, VI_GATE_OFF_HIZ);
  
  VI_GATE_MODE gateModes[VIGateModeSize] = {VI_GATE_NO_AUTO_OFF, VI_GATE_AUTO_OFF, VI_GATE_TRIGGERED};
  for (int gdx = 0; gdx < VIGateModeSize; ++gdx)
    VI.SetGateMode(pins, gateModes[gdx]);
  VIGateModeM1D gmv = VI.GetGateMode(pins);
  CHECK(gmv == (int)UTL_VOID_VALUE);
  VI.SetGateTime(pins, 1.0);
  FloatM1D fv = VI.GetGateTime(pins);
  CHECK(fv == UTL_VOID_VALUE);

  VI_GUARD_MODE guardModes[VIGuardModeSize] = {VI_GUARD_FLOATING, VI_GUARD_GROUNDED};
  for (int gdx = 0; gdx < VIGuardModeSize; ++gdx)
    VI.SetGuardDisconnectMode(pins, guardModes[gdx]);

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

  // Clamp/Force

  VI.ForceV(pins, 4.0);
  VI.ForceV(pins, 2.0, -0.9); // must comply with force <= range, imitate user constraints test
  {
    FloatM1D value(pins.GetNumPins(), 1.0);
    value[SITE_1][1] = 2.0;
    VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), 1.9)); // must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(0.0, VI.GetForceV(pins));
  }
  VI.ForceV(pins, 2.0, 4.5);
  VI.ForceV(pins, 2.0, 3.6);
  VI.ForceV(pins, 4.5, 3.0);
  VI.ForceV(pins, -4.5, 3.0);

  VI.ForceI(pins, 45e-3);
  VI.ForceI(pins, 2e-3, 45e-3);
  VI.ForceI(pins, 5e-3, 4e-3);
  VI.ForceI(pins, -6e-3, 4e-3);

  VI.ForceI(pins, 40.961e-3);
  VI.ForceI(pins, 40.9587e-3, 40.961e-3);

  VI.Force(pins, VI_FORCE_I, IMIN_40p96mA, 40e-3, -1.5);
  VI.Force(pins, VI_FORCE_I, IMIN_40p96mA, 40e-3, -2.0, 0.3);
  VI.Force(pins, VI_FORCE_I, IMIN_40p96mA, 40e-3, 3.90, -1.0);
  VI.Force(pins, VI_FORCE_I, -IMIN_40p96mA, 40e-3, 1.6, -1.6);
  VI.Force(pins, VI_FORCE_I, IMIN_40p96mA, 40e-3, 3.0, 2.01);
  VI.Force(pins, VI_FORCE_I, IMIN_40p96mA, 40e-3, -0.5, -0.2);
  VI.Force(pins, VI_FORCE_I, IMIN_40p96mA, 45e-3, 3.0, 3.0);
  VI.Force(pins, VI_FORCE_I, 45e-3, 40e-3, 3.0, 3.0);
  VI.Force(pins, VI_FORCE_I, 4.5e-3, 4e-3, 3.0, 3.0);
  VI.Force(pins, VI_FORCE_I, IMIN_40p96mA, 40e-3, -0.7, UTL_VOID);
  VI.Force(pins, VI_FORCE_I, IMIN_40p96mA, 40e-3, UTL_VOID, 0.8);


  VI.Force(pins, VI_FORCE_V, 0.0, 4.75,35e-3, -35e-3);
  VI.Force(pins, VI_FORCE_V, 4.7, 3.5, 35e-3, -35e-3);

  VI.SetClampsV(pins, -3.3, 1.0);
  VI.SetClampsV(pins, 3.80, -1.0);
  VI.SetClampsV(pins, 3.55, -1.6);
  VI.SetClampsV(pins, 3.0, 2.0);
  VI.SetClampsV(pins, -0.5, -0.2);
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;
  FloatM1D vClampMaxM1D(pins.GetNumPins());
  vClampMaxM1D = -3.1;
  FloatM1D vClampMinM1D(pins.GetNumPins());
  vClampMinM1D = 1.1;
  VI.SetClampsV(pins, vClampMaxM1D, utlVoidM1D);
  VI.SetClampsV(pins, utlVoidM1D, vClampMinM1D);

  VI.SetClampsI(pins, 40.81e-3, -40.8e-3);
  VI.SetClampsI(pins, 40.8e-3, -40.81e-3);

  FloatM1D vforceM1D(pins.GetNumPins());
  FloatM1D iforceM1D(pins.GetNumPins());
  FloatM1D vrangeM1D(pins.GetNumPins());
  FloatM1D irangeM1D(pins.GetNumPins());
  FloatM1D vclampM1D(pins.GetNumPins());
  FloatM1D iclampM1D(pins.GetNumPins());
  vforceM1D[SITE_1] = 1.5;
  vforceM1D[SITE_2] = 4.5;
  VI.ForceV(pins, vforceM1D);

  vforceM1D[SITE_1] = 2.0;
  vforceM1D[SITE_2] = 2.5;
  vrangeM1D[SITE_1] = 3.0;
  vrangeM1D[SITE_2] = 4.7;
  VI.ForceV(pins, vforceM1D, vrangeM1D);

  vforceM1D[SITE_1] = 1.0;
  vforceM1D[SITE_2] = 1.5;
  vrangeM1D[SITE_1] = 2.0;
  vrangeM1D[SITE_2] = 3.75;
  iclampM1D[SITE_1] = 45e-3;
  iclampM1D[SITE_2] = 41e-3;
  VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);

  iforceM1D[SITE_1] = 40e-3;
  iforceM1D[SITE_2] = 50e-3;
  VI.ForceI(pins, iforceM1D);

  iforceM1D[SITE_1] = 40e-3;
  iforceM1D[SITE_2] = 30e-3;
  irangeM1D[SITE_1] = 45e-3;
  irangeM1D[SITE_2] = 40e-3;
  VI.ForceI(pins, iforceM1D, irangeM1D);

  iforceM1D[SITE_1] = 40e-3;
  iforceM1D[SITE_2] = 30e-3;
  irangeM1D[SITE_1] = 40e-3;
  irangeM1D[SITE_2] = 40e-3;
  vclampM1D[SITE_1] = 3.9;
  vclampM1D[SITE_2] = -1.8;
  VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

  VI.Connect(pins, VI_TO_DUT, VI_MODE_VM); 
  VI.ForceV(pins, 2.0);
  VI.ForceI(pins, 3e-3);
  VI.Disconnect(pins);

  // Measure

  FloatM1D vdiffM1D;
  VI.MeasureVdiffAverage(oddPins, evenPins, vdiffM1D, utlVoidM1D);
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM2D vsampleM2D;
  VI.MeasureVSamples(pins, vsampleM2D, utlVoidM2D);
  FloatM2D vdiffM2D;
  VI.MeasureVdiffSamples(oddPins, evenPins, vdiffM2D, utlVoidM2D);
  FloatM2D isampleM2D;
  VI.MeasureISamples(pins, isampleM2D, utlVoidM2D);
  FloatM2D sampleM2D;
  VI.MeasureISamples(pins, sampleM2D, utlVoidM2D);
  enum { VIMeasTypeSize = 8 };
  VI_MEASURE_TYPE measTypes[VIMeasTypeSize] = {
    VI_MEASURE_RAIL_MAX,
    VI_MEASURE_RAIL_MIN,
    VI_MEASURE_MS_HS,
    VI_MEASURE_MS_LS,
    VI_MEASURE_MS_DIFF,
    VI_MEASURE_V_I,
    VI_MEASURE_GROUND,
    VI_MEASURE_THEVENIN};
  for (int mdx = 0; mdx < VIMeasTypeSize; ++mdx)
    VI.StartMeasure(pins, measTypes[mdx], VI_MEASURE_AVERAGE, 3.0, 1, 1.0);
  VI.StartMeasureDiff(oddPins, evenPins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
  VI.StartMeasureDiff(oddPins, evenPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.0, 4, 1.0);
  VI.GetMeasureRefPins();
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 3.0, 4, 1.0);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 45e-3, 4, 1.0);
  VI.SetMeasureSamples(pins, MAX_MEASURE_SAMPLES + 1); 
  VI.SetMeasureIRange(pins, 40.9588e-3); 

  // Ripple

  VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_INVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS, VI_RIPPLE_INVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_INVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_INVERTED);
  VI.DisconnectRipple(pins);
  VIRippleConnectPathM1D rcpv = VI.GetRippleConnectPath(pins);
  CHECK(rcpv == (int)UTL_VOID_VALUE);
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
  VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, 1.0e-9);
  VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, 1.0e-9);
  VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 1.0e-9);
  int numPins(pins.GetNumPins());
  FloatM1D time1(numPins);
  FloatM1D time2(numPins);
  FloatM1D gain(numPins);
  VI.GetBandwidthFactors(pins, time1, time2, gain);
  CHECK(time1 == UTL_VOID_VALUE);
  CHECK(time2 == UTL_VOID_VALUE);
  CHECK(gain == UTL_VOID_VALUE);

  // Miscellaneous

  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  VI.EnableAutomaticRails(pins);
  VI.SetSource(pins, VI_SOURCE_VIS);
  VISourceM1D srcv = VI.GetSource(pins);
  CHECK(srcv == (int)UTL_VOID_VALUE);
}

// Below are test blocks categorized as in the syntax document
// Test the Config routines
TEST(Config)
{
  // run both on simulator and tester
  // test using pinlist
  PinML pins("pgAll");

  VI.SetConfig(pins, MAX_VOLTAGE, MAX_IRANGE, VI_CONFIG_CONTINUOUS);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_IRANGE, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
}

#if 1
// Digital pins are one-based
TEST(DigitalPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {0, 1}, {2, 3} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "MP1 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "MP1 GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {0, 1, 2, 3};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "MP1 GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}
#endif

#if 1
// Below are test blocks categorized as in the syntax document
// Test the Connect routines
TEST(Connect)
{
  // run both on simulator and tester
  // test using pinlist
  PinML pins("pgAll");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 4 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM, VI_MODE_LOCAL };
  VI_CONNECT_MODE expModes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_LOCAL, VI_MODE_VM, VI_MODE_LOCAL };

  VI.Initialize(pins);

  for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
    for (int mdx = 0; mdx < VIConnectModeSize; ++mdx) {
      // test VI.Connect(PinML, path, mode)
      Breakpoint("Before_Connect");
      VI.Connect(pins, paths[pdx], modes[mdx]);
      Breakpoint("After_Connect");
      CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
      CHECK_EQUAL(expModes[mdx], VI.GetConnectMode(pins));
      // test VI.ConnectDZ(PinML, mode)
      if (modes[mdx] != VI_MODE_VM) {
        VI.ConnectDZ(pins, modes[mdx]);
        CHECK_EQUAL(expModes[mdx], VI.GetConnectDZMode(pins));
      }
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
  VIConnectModeM1D expModeM1D(pins.GetNumPins());
  pathM1D[SITE_1] = VI_TO_DUT;
  pathM1D[SITE_2] = VI_TO_DUT;
  modeM1D[SITE_1] = VI_MODE_LOCAL;
  modeM1D[SITE_2] = VI_MODE_REMOTE;
  expModeM1D[SITE_1] = VI_MODE_LOCAL;
  expModeM1D[SITE_2] = VI_MODE_LOCAL;

  // test VI.Connect(PinM, path, mode) for multiple site values
  VI.Connect(pins, pathM1D, modeM1D);
  // test VI.ConnectDZ(PinM, mode) for multiple site values
  VI.ConnectDZ(pins, modeM1D);
  CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectMode(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectDZMode(pins));

  modeM1D[SITE_1] = VI_MODE_LOCAL;
  modeM1D[SITE_2] = VI_MODE_VM;
  expModeM1D[SITE_1] = VI_MODE_LOCAL;
  expModeM1D[SITE_2] = VI_MODE_VM;

  // test VI.Connect(PinM, path, mode) for multiple site values
  VI.Connect(pins, pathM1D, modeM1D);
  CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectMode(pins));

  // test Disconnect to restore the pin's setup to default
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Disconnect(pins);
  Breakpoint("After_Disconnect");
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
}
#endif

#if 1
// Test the Clamp/Force routines
TEST(Force)
{
  // run both on simulator and tester

  // test using pinlist
  PinML pins("pgAll");

  int const forceControlLen(6);
  VIForceControlS forceControls[forceControlLen] = {
    VI_FORCE_APPLY,
    VI_FORCE_CONNECT,
    VI_FORCE_ENABLE,
    VI_FORCE_REMOVE,
    VI_FORCE_DISABLE,
    UTL_VOID};

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;

  // Test forcing voltage for scalar values
  {
    int const vrangeLen = 3;
    double vforces[vrangeLen] =   {-1.0, 0.0,  3.0 };
    double vrangeshw[vrangeLen] = { 3.5, 3.5,  3.5 };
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

      if (force > 0 && force <= 1.5) {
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
      if (force > 0 && force <= 1.5) {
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
    VI.SetMeasureIRange(pins, MAX_IRANGE);
    double iClamp(getIClampFromIRange(MAX_IRANGE));
    VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 45e-3, -40e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 40e-3, -45e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 35e-3, -25e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 35e-3, 35e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    VI.Force(pins, VI_FORCE_V, 0.0, 3.5, -35e-3, -35e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

    VI.SetClampsI(pins, 45e-3, -40e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    VI.SetClampsI(pins, 40e-3, -45e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    VI.SetClampsI(pins, 35e-3, -25e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    VI.SetClampsI(pins, 35e-3, 35e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    VI.SetClampsI(pins, -35e-3, -35e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    VI.SetClampsI(pins, -40e-3, 40e-3);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  }

  // Test forcing voltage for multisite values
  {
    FloatM1D vforceM1D(pins.GetNumPins());
    FloatM1D vrangeM1D(pins.GetNumPins());
    FloatM1D irangeM1D(pins.GetNumPins());
    FloatM1D iclampM1D(pins.GetNumPins());
    vforceM1D[SITE_1] = 1.5;
    vforceM1D[SITE_2] = 3.5;
    vrangeM1D[SITE_1] = 3.4;
    vrangeM1D[SITE_2] = 3.5;
    irangeM1D[SITE_1] = 0.024;
    irangeM1D[SITE_2] = 0.025;
    iclampM1D[SITE_1] = 0.025;
    iclampM1D[SITE_2] = 0.024;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceV(PinML, FloatM1D)
    VI.SetClampsI(pins, iclampM1D);
    VI.ForceV(pins, vforceM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));
    VI.ForceV(pins, DEFAULT_VOLTAGE); 

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VI.ForceV(pins, vforceM1D, vrangeM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));
    VI.ForceV(pins, DEFAULT_VOLTAGE, DEFAULT_VFORCE_RANGE);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));
    VI.Force(pins, VI_FORCE_V, DEFAULT_VOLTAGE, DEFAULT_VFORCE_RANGE, DEFAULT_ICLAMP);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D, -iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));
    VI.Force(pins, VI_FORCE_V, DEFAULT_VOLTAGE, DEFAULT_VFORCE_RANGE, DEFAULT_ICLAMP);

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
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));
  }

  // Test forcing current for scalar values
  {
    int const irangeLen = 5;
    double iforces[irangeLen] =   {2e-6,     22e-6,    240e-6,   3e-3,     30e-3};
    double irangeshw[irangeLen] = {4.096e-6, 40.96e-6, 409.6e-6, 4.096e-3, MAX_IRANGE};
    double expectForces[irangeLen] = {IMIN_4p096mA, IMIN_4p096mA, 240e-6,   3e-3,     30e-3};
    double expectRanges[irangeLen] = {4.096e-3,     4.096e-3,     4.096e-3, 4.096e-3, MAX_IRANGE};
    for (int idx = 0; idx < irangeLen; ++idx) {
      double force = iforces[idx];
      double rangehw = irangeshw[idx];
      double expectForce = expectForces[idx];
      double expectRange = expectRanges[idx];

      // Test SetClampsV and ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, DEFAULT_MAX_VCLAMP, DEFAULT_MIN_VCLAMP);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, 2.5, UTL_VOID);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, UTL_VOID, -1.1);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, utlVoidM1D, utlVoidM1D);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      if (force) { // no need to test -0, it is the same as 0
        VI.ForceI(pins, -force);
        CHECK_EQUAL(-expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      }
      for (int vdx = 1; --vdx >= 0;) { // inverse: no clampV restore
        int jdx = (vdx == 0 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
        force = iforces[jdx];
        rangehw = irangeshw[jdx];
        double expectForce = expectForces[jdx];
        double expectRange = expectRanges[jdx];

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 1.0);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(1.0, VI.GetClampVmax(pins));
        CHECK_EQUAL(-1.0, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 0.9, -0.9);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.9, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 0.5, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, UTL_VOID, -0.6);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, UTL_VOID, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        for (int kdx = 0; kdx < forceControlLen; ++kdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(
            pins,
            VI_FORCE_I,
            force,
            force + 10e-9, // current force range
            3.5,           // voltage measure range
            3.4,
            UTL_VOID,
            forceControls[kdx]);

          CHECK_EQUAL(expectForce, VI.GetForceI(pins));
          CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
          CHECK_EQUAL(3.4, VI.GetClampVmax(pins));
          CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));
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
    FloatM1D vclampM1D(numOfPins);
    iforceM1D[SITE_1] = 2.2e-6;
    iforceM1D[SITE_2] = 25e-3;
    irangeM1D[SITE_1] = 4.096e-6;
    irangeM1D[SITE_2] = MAX_IRANGE;
    vrangeM1D[SITE_1] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_2] = MAX_VFORCE_RANGE;
    vclampM1D[SITE_1] = 1.06;
    vclampM1D[SITE_2] = 1.09;
    FloatM1D iExpectForceM1D(numOfPins);
    FloatM1D iExpectRangeM1D(numOfPins);
    iExpectForceM1D[SITE_1] = IMIN_4p096mA;
    iExpectForceM1D[SITE_2] = 25e-3;
    iExpectRangeM1D[SITE_1] = IRANGE_4p096mA;
    iExpectRangeM1D[SITE_2] = MAX_IRANGE;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.SetClampsV(pins, vclampM1D, -vclampM1D);
    VI.ForceI(pins, iforceM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));
    VI.ForceI(pins, DEFAULT_CURRENT);
    VI.SetClampsV(pins, vclampM1D, -vclampM1D);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.ForceI(pins, iforceM1D, irangeM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    VI.ForceI(pins, DEFAULT_CURRENT, DEFAULT_IRANGE);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    // Cannot test this VI statement since the vclamp is not symetrical
    //VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D, -vclampM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VI.Force(
      pins,
      VI_FORCE_I,
      iforceM1D,
      irangeM1D, // voltage force range
      vrangeM1D, // current measure range
      vclampM1D,
      -vclampM1D,
      forceControl);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));
  }

  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
TEST(ForceNearZeroAmp)
{
  // test using pinlist
  PinML pins("pgAll");

  int const irangeLen = 5;
  int const iforcePerRangeLen = 7; 
  double irangeshw[irangeLen] = {
     4.096e-6,
     40.96e-6,
     409.6e-6,
     4.096e-3,
     MAX_IRANGE};
  double iExpectRanges[irangeLen] = {
     4.096e-3,
     4.096e-3,
     4.096e-3,
     4.096e-3,
     MAX_IRANGE};
  double iforces[irangeLen][iforcePerRangeLen] = {
    {-2e-6,   -102.4e-9, -10.24e-9,  0.0,      10.24e-9,  102.4e-9, 2e-6  },
    {-22e-6,  -1.024e-6, -0.1024e-6, 0.0,      0.1024e-6, 1.024e-6, 22e-6 },
    {-240e-6, -10.24e-6, -1.024e-6,  0.0,      1.024e-6,  10.24e-6, 240e-6},
    {-3e-3,   -102.4e-6, -10.24e-6,  0.0,      10.24e-6,  102.4e-6, 3e-3  },
    {-30e-3,  -1.024e-3, -0.1024e-3, 0.0,      0.1024e-3, 1.024e-3, 30e-3 }};
  double iexpects[irangeLen][iforcePerRangeLen] = {
    {-102.4e-6, -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 102.4e-6 },
    {-102.4e-6, -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 102.4e-6 },
    {-240e-6,   -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 240e-6   },
    {-3e-3,   -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 3e-3  },
    {-30e-3,  -1.024e-3, -1.024e-3,  1.024e-3, 1.024e-3,  1.024e-3, 30e-3 }};

  for (int rangeIdx = 0; rangeIdx < irangeLen; ++rangeIdx) {
    double rangehw = irangeshw[rangeIdx];
    double expectRange = iExpectRanges[rangeIdx];
    for (int forceIdx = 0; forceIdx < iforcePerRangeLen; ++forceIdx) {
      double force = iforces[rangeIdx][forceIdx];
      double expect = iexpects[rangeIdx][forceIdx];

      // Test ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, MAX_VCLAMP, MIN_VCLAMP);
      VI.ForceI(pins, force, rangehw);
      CHECK_CLOSE(expect, VI.GetForceI(pins), 1e-10);
      CHECK_CLOSE(expectRange, VI.GetForceIRange(pins), 1e-10);
    }
  }
}
#endif

#if 1
// Test the Measure Rountines: voltage meter with CPU trigger
FloatM1D vmResults[SOURCE_SIZE][RANGE_SIZE];
TEST(VMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 1, measModeSize = 1, measSampleSize = 1, measMethodSize = 1 };
  double vExpects[sourceSize][vforceSize] =  {
    { 0.0  },
    { 3.3  } };
  double resistors[rangeSize] = {
     50,
     500,
     5000,
     50000,
     500000 };
  double vmRanges[vforceSize] = 
    { 3.5   };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };

  int measSamples[measSampleSize] = { 512 };
  int measSamplesChange[measSampleSize] = { 256 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL };

  PinML const pins("pgAll");

  VI.SetTimeout(1.0); // 1 sec

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID; 
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  bool isFirst(true);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {

        // use for debugging
        if (getDebugBits() & DBG_VM) {
          std::cout << "\nVMTest: measPins = " << measPins
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }

        double const expectedVal(isSim() ? 0.0 : vExpects[sourceIdx][forceIdx]);
        double const resolutionVal(fabs(expectedVal) * percent);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                measModes[modeIdx],
                vmRanges[forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D & Results(vmResults[sourceIdx][rangeIdx]);     
              FloatM ResultsM;
              UnsignedM1D UnsignedResults;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults );
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                //VI.ReadMeasureAverage(measPins, vmResults[sourceIdx][rangeIdx], utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_VM) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i] 
                      << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
                  }
                }

                CHECK_CLOSE(expectedVal, Results, resolutionVal);
              } else {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults );
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }

              if (isFirst) {
                // testing for timeout with 1 uS
                VI.SetTimeout(1e-6);
                VI.StartMeasure(
                  measPins,
                  VI_MEASURE_V,
                  measModes[modeIdx],
                  vmRanges[forceIdx],
                  measSamples[sampleIdx],
                  10e-6);
                BoolM1D waitStatus(VI.Wait(measPins));
                CHECK_EQUAL(isSim() ? false : true, waitStatus);
                VI.SetTimeout(1.0); // set back to 1 sec
                isFirst = false;
              }
            }
          }
        }
      }
    }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
// Test loadboard: force voltage and measure current to test each resistor
TEST(Loadboard)
{
  // run both on simulator and tester

  enum { size = 42 };
  const char * pinNames[size] = {
    "pin1",  "pin2",  "pin3",  "pin4",  "pin5",  "pin6",  
    "pin7",  "pin8",  "pin9",  "pin10", "pin11", "pin12",
    "pin13", "pin14", "pin15", "pin16", "pin17", "pin18",
    "pin19", "pin20", "pin21", "pin22", "pin23", "pin24",
    "pin25", "pin26", "pin27", "pin28", "pin29", "pin30",
    "pin31", "pin32", "pin33", "pin34", "pin35", "pin36",
    "pin37", "pin38", "pin39", "pin40", "pin41", "pin42"
  };
  const char * chans[size] = {
    "0,1",   "2,3",   "4,5",   "6,7",   "8,9",   "10,11",
    "12,13", "14,15", "16,17", "18,19", "20,21", "22,23",
    "24,25", "26,27", "28,29", "30,31", "32,33", "34,35",
    "36,37", "38,39", "40,41", "42,43", "44,45", "46,47",
    "48,49", "50,51", "52,53", "54,55", "56,57", "58,59",
    "60,61", "62,63", "64,65", "66,67", "68,69", "70,71",
    "72,73", "74,75", "76,77", "78,79", "80,81", "82,83"
  };
  const char * portNames[size] = {
    "pe-0",  "pe-0",  "pe-0",  "pe-0",  "pe-0",  "pe-0",
    "pe-1",  "pe-1",  "pe-1",  "pe-1",  "pe-1",  "pe-1",
    "pe-2",  "pe-2",  "pe-2",  "pe-2",  "pe-2",  "pe-2", 
    "pe-3",  "pe-3",  "pe-3",  "pe-3",  "pe-3",  "pe-3",
    "pe-4",  "pe-4",  "pe-4",  "pe-4",  "pe-4",  "pe-4", 
    "pe-5",  "pe-5",  "pe-5",  "pe-5",  "pe-5",  "pe-5",
    "pe-6",  "pe-6",  "pe-6",  "pe-6",  "pe-6",  "pe-6"
  };
  int const signs[size]     = {
     1,       1,       1,       1,       1,       1,
     1,       1,       1,       1,       1,       1,
    -1,      -1,      -1,      -1,      -1,      -1,
    -1,      -1,      -1,      -1,      -1,      -1,
    -1,      -1,      -1,      -1,      -1,      -1,
     1,       1,       1,       1,       1,       1,
    -1,      -1,      -1,      -1,      -1,      -1 
  };
  double const resVals[size]  = {
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,     
    50,      50,      500,     5000,    50000,   500000
  };
  double const vForces[size]  = {
    1.65,    1.65,    1.70,    1.75,    1.80,    1.85,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.85,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.85,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.85,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.85,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.85,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.85
  };
  double const imRanges[size] = {
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6
  };
  int const samples[size]     = {
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024 
  };
  const char * resNames[size] = {
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K"
  };
  double const vfRange = 3.5;

  VI_MEASURE_MODE const measMode(VI_MEASURE_AVERAGE);
  MEASURE_METHOD const measMethod(MEASURE_SERIAL);

  VI.SetTimeout(1.0); // 1 sec

  // test using pinlist
  for (int idx = 0; idx < size; ++idx) {
    PinM const pin(pinNames[idx]);
    double const vForce(vForces[idx]);
    double const imRange(imRanges[idx]);
    double const resistorVal(resVals[idx]);
    int const measSample(samples[idx]);
    double const expectedVal(isSim() ? 0.0 : (vForce / resistorVal));
    double const resolution(expectedVal * 0.20); // 20 % resolution

    if (getDebugBits() & DBG_LB)
      std::cout << "pin= " << pinNames[idx]
        << ", port= " << portNames[idx]
        << ", chan= " << chans[idx]
        << ", vForce= " << vForce 
        << " V, ResistorName= " << resNames[idx] 
        << ", ResistorVal= " << resistorVal 
        << " Ohm, expectedVal= " << expectedVal 
        << " A , vfRange= " << vfRange 
        << " V, imRange= " << imRange
        << " A" << std::endl;
  
    VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pin, VI_GATE_ON);

    VI.InitializeMeasure(pin);

    VI.SetMeasureMethod(measMethod);

    // Clamp/Force setup
    VI.Force(pin, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP, MIN_ICLAMP);
      
    Breakpoint("After_ForceV");
      
    // start measure
    VI.StartMeasure(
      pin,
      VI_MEASURE_I,
      measMode,
      imRange,
      measSample,
      10e-6);
    CHECK_EQUAL(false, VI.Wait(pin));

    // read measure count and average
    FloatM1D utlVoidM1D(1);
    utlVoidM1D = UTL_VOID; 
    FloatM1D Results;
    UnsignedM1D UnsignedResults;
    VI.ReadMeasureCount(pin, UnsignedResults, utlVoidM1D);
    CHECK_EQUAL(1, UnsignedResults);
    VI.ReadMeasureAverage(pin, Results, utlVoidM1D);
    CHECK_CLOSE(expectedVal, signs[idx] * Results, resolution);

    VI.Disconnect(pin);
    VI.Gate(pin, VI_GATE_OFF_LOZ); // include force 0V
  }
}
#endif

#if 1
TEST(IFRangeIMRangeIClampDependency)
{
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  PinML const pins("pgRange40mAPos");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  
  VI.SetTimeout(1.0); // 1 sec
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(MAX_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(MAX_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_ICLAMP, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(IMIN_40p96mA, VI.GetForceI(pins), 1e-10);

  double force = 3e-3;
  double frange = IRANGE_4p096mA;
  double iClamp(getIClampFromIRange(frange));
  double clamp = 1.85;
  double mrange = 3.5;
  double resistor = 50.0;
  unsigned int samples = 512;
  double expectedVal(isSim() ? 0.0 : force * resistor);
  double resolutionVal(fabs(expectedVal) * percent);
  FloatM1D Results;
  int numPins(pins.GetNumPins());

  // Clamp/Force setup
  VI.Force(
    pins,
    VI_FORCE_I,
    force,
    frange,
    clamp,
    UTL_VOID);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.StartMeasure(
    pins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFR_IMR_IC) {
    std::cout << "IFRangeIMRangeIClampDependency:" << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "  expect = " << expectedVal
        << "V, S1 meas = " <<  Results[SITE_1][i] 
        << "V, S2 meas = " <<  Results[SITE_2][i] 
        << "V" << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  VI.SetMeasureIRange(pins, IRANGE_4p096uA);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  mrange = IRANGE_40p96mA;
  VI.StartMeasure(
    pins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  force = 1.75;
  frange = 3.0;
  clamp = 40e-3;
  expectedVal = (isSim() ? 0.0 : force / resistor);
  resolutionVal = (fabs(expectedVal) * percent);
  
  VI.Force(
    pins,
    VI_FORCE_V,
    force,
    frange,
    clamp,
    -clamp);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-10);

  mrange = IRANGE_40p96mA;
  iClamp = getIClampFromIRange(mrange);
  VI.StartMeasure(
    pins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(mrange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-10);

  VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFR_IMR_IC) {
    std::cout << "IFRangeIMRangeIClampDependency:" << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal
        << "V, S1 meas = " <<  Results[SITE_1][i] 
        << "V, S2 meas = " <<  Results[SITE_2][i]
        << "V" << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  iClamp = getIClampFromIRange(IRANGE_409p6uA);
  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(DEFAULT_IRANGE);
  VI.Initialize(pins);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(DEFAULT_IRANGE);
  VI.Force(
    pins,
    VI_FORCE_V,
    force,
    frange,
    clamp,
    -clamp);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(IRANGE_409p6uA);
  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(DEFAULT_IRANGE);
  VI.InitializeMeasure(pins);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  force = 3.5e-3;
  frange = IRANGE_4p096mA;
  mrange = 3.5;
  expectedVal = isSim() ? 0.0 : force * resistor;
  resolutionVal = fabs(expectedVal) * percent;

  iClamp = getIClampFromIRange(frange);
  VI.Force(
    pins,
    VI_FORCE_I,
    force,
    frange,
    2.0,
    -1.2);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(frange);
  VI.StartMeasure(
    pins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFR_IMR_IC) {
    std::cout << "IFRangeIMRangeIClampDependency:" << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal
        << "A, S1 meas = " <<  Results[SITE_1][i] 
        << "A, S2 meas = " <<  Results[SITE_2][i]
        << "A" << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  iClamp = getIClampFromIRange(frange);
  VI.SetMeasureIRange(pins, IRANGE_40p96mA);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(IRANGE_4p096uA);
  VI.ForceV(pins, 0.0);
  VI.SetMeasureIRange(pins, IRANGE_4p096uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  iClamp = getIClampFromIRange(IRANGE_40p96uA);
  VI.SetMeasureIRange(pins, IRANGE_40p96uA);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  iClamp = getIClampFromIRange(IRANGE_409p6uA);
  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  iClamp = getIClampFromIRange(IRANGE_4p096mA);
  VI.SetMeasureIRange(pins, IRANGE_4p096mA);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  iClamp = getIClampFromIRange(IRANGE_40p96mA);
  VI.SetMeasureIRange(pins, IRANGE_40p96mA);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
// Test the Measure Rountines: force voltage and measure current to test current clamps
TEST(CurrentClamps)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // test using pinlist
  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 6, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double vForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { 0.6,     1.0,     1.4,     1.8,    -0.6,    -1.0 },
    { 0.8,     1.0,     1.4,     1.8,    -0.8,    -1.0 },
    { 0.8,     1.0,     1.4,     1.8,    -0.8,    -1.0 },
    { 0.8,     1.0,     1.4,     1.8,    -0.8,    -1.0 },
    { 1.4,     1.5,     1.6,     1.8,    -0.9,    -1.0 }},
    {
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 },
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 },
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 },
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 },
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 }}
    };
  double imRanges[sourceSize][rangeSize][vforceSize] = {
    {
    { 40e-3,   40e-3,   40e-3,   40e-3,   40e-3,   40e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3,    4e-3   },
    { 400e-6,  400e-6,  400e-6,  400e-6,  400e-6,  400e-6 },
    { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6,   40e-6  },
    { 4e-6,    4e-6,    4e-6,    4e-6,    4e-6,    4e-6   }},
    {
    { 40e-3,   40e-3,   40e-3,   40e-3,   40e-3,   40e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3,    4e-3   },
    { 400e-6,  400e-6,  400e-6,  400e-6,  400e-6,  400e-6 },
    { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6,   40e-6  },
    { 4e-6,    4e-6,    4e-6,    4e-6,    4e-6,    4e-6   }}
    };
  double iClamps[sourceSize][rangeSize][vforceSize] = {
    {
    { 6e-3,    10e-3,   14e-3,   18e-3,   6e-3,    10e-3  },
    { 8e-4,    10e-4,   14e-4,   18e-4,   8e-4,    10e-4  },
    { 8e-5,    10e-5,   14e-5,   18e-5,   8e-5,    10e-5  },
    { 8e-6,    10e-6,   14e-6,   18e-6,   8e-6,    10e-6  },
    { 14e-7,   15e-7,   16e-7,   18e-7,   9e-7,    10e-7  }},
    {
    { 5.5e-3,  6e-3,    6.5e-3,  7e-3,    9e-3,    10e-3   },
    { 5.5e-4,  6e-4,    6.5e-4,  7e-4,    9e-4,    10e-4   },
    { 5.5e-5,  6e-5,    6.5e-5,  7e-5,    9e-5,    10e-5   },
    { 5.5e-6,  6e-6,    6.5e-6,  7e-6,    9e-6,    10e-6   },
    { 5.5e-7,  6e-7,    6.5e-7,  7e-7,    9e-7,    10e-7   }}
    };
  double expectedVals[sourceSize][rangeSize][vforceSize] = {
    {
    { 6e-3,    10e-3,   14e-3,   18e-3,  -6e-3,   -10e-3  },
    { 8e-4,    10e-4,   14e-4,   18e-4,  -8e-4,   -10e-4  },
    { 8e-5,    10e-5,   14e-5,   18e-5,  -8e-5,   -10e-5  },
    { 8e-6,    10e-6,   14e-6,   18e-6,  -8e-6,   -10e-6  },
    { 14e-7,   15e-7,   16e-7,   18e-7,  -9e-7,   -10e-7  }},
    {
    {-5.5e-3, -6e-3,   -6.5e-3, -7e-3,   -9e-3,   -10e-3  },
    {-5.5e-4, -6e-4,   -6.5e-4, -7e-4,   -9e-4,   -10e-4  },
    {-5.5e-5, -6e-5,   -6.5e-5, -7e-5,   -9e-5,   -10e-5  },
    {-5.5e-6, -6e-6,   -6.5e-6, -7e-6,   -9e-6,   -10e-6  },
    {-5.5e-7, -6e-7,   -6.5e-7, -7e-7,   -9e-7,   -10e-7  }}
    };
  int signs[sourceSize][rangeSize][vforceSize] = {
    {
    { 1,       1,       1,       1,      -1,      -1  },
    { 1,       1,       1,       1,      -1,      -1  },
    { 1,       1,       1,       1,      -1,      -1  },
    { 1,       1,       1,       1,      -1,      -1  },
    { 1,       1,       1,       1,      -1,      -1  }},
    {
    {-1,      -1,      -1,      -1,      -1,      -1  },
    {-1,      -1,      -1,      -1,      -1,      -1  },
    {-1,      -1,      -1,      -1,      -1,      -1  },
    {-1,      -1,      -1,      -1,      -1,      -1  },
    {-1,      -1,      -1,      -1,      -1,      -1  }}
    };
  double resistors[rangeSize] = {
    50,
    500,
    5000,
    50000,
    500000 };
  double vfRanges[vforceSize] =
    { 2.4,     2.4,     2.4,     2.4,     2.4,     2.4  };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE  };
  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
 
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          double const vForce(vForces[sourceIdx][rangeIdx][forceIdx]);
          double const imRange(imRanges[sourceIdx][rangeIdx][forceIdx]);
          double const iClamp(iClamps[sourceIdx][rangeIdx][forceIdx]);
          int sign(signs[sourceIdx][rangeIdx][forceIdx]);
          if (vForce <= -1.0 && imRanges[sourceIdx][rangeIdx][forceIdx] >= 40e-3)
            continue;

          // use for debugging
          if (getDebugBits() & DBG_ICLAMP) {
            std::cout << "CurrentClamps: measPins = " << measPins
              << ", vForce = " << vForce
              << ", imRange = " << imRange
              << ", iClamp = " << iClamp
              << ", source = " << source
              << ", resistor = " << resistors[rangeIdx] << std::endl;
          }

          // Clamp/Force setup
          VI.Force(
            measPins,
            VI_FORCE_V,
            vForce,
            vfRanges[forceIdx],
            iClamp,
            -iClamp);
          delayMgr.Wait(0.001);
          double expectedVal(isSim() ? 0.0 : (expectedVals[sourceIdx][rangeIdx][forceIdx]));
          double resolutionVal(fabs(expectedVal) * percent);

          VI.InitializeMeasure(measPins);

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_I,
                measModes[modeIdx],
                imRanges[sourceIdx][rangeIdx][forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(measPins));
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D ResultsUnsigned;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(measPins));
                VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
                CHECK_EQUAL(1, ResultsUnsigned);
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_ICLAMP) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i] 
                      << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
                  }
                }
                CHECK_CLOSE(
                  fabs(expectedVal),
                  sign * Results,
                  resolutionVal);
              } else {
                CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(measPins));
                VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
                CHECK_EQUAL(measSamples[sampleIdx], ResultsUnsigned);
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }
            }
          }
        }
      }
    }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
// Test the Measure Rountines: force current and measure voltage to test voltage clamps
TEST(VoltageClamps)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 5, measModeSize = 1, measSampleSize = 1, measMethodSize = 1 };
  double iForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { 35e-3,   20e-3,   10e-3,  -10e-3,  -15e-3  },
    { 3.5e-3,  2e-3,    1e-3,   -1e-3,   -1.5e-3 },
    { 350e-6,  200e-6,  100e-6, -100e-6, -150e-6 },
    { 35e-6,   20e-6,   10e-6,  -10e-6,  -15e-6  },
    { 3.5e-6,  2e-6,    1e-6,   -1e-6,   -1.5e-6 }},
    {
    {-35e-3,  -20e-3,  -10e-3,   2e-4,    4e-4  },
    {-3.5e-3, -2e-3,   -1e-3,    2e-5,    4e-5  },
    {-350e-6, -200e-6, -100e-6,  2e-6,    4e-6  },
    {-35e-6,  -20e-6,  -10e-6,   2e-7,    4e-7  },
    {-3.5e-6, -2e-6,   -1e-6,    2e-8,    4e-8  }}
    };
  double ifRanges[rangeSize][vforceSize] = {
    { 40e-3,   40e-3,   40e-3,   40e-3,   40e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3   },
    { 400e-6,  400e-6,  400e-6,  400e-6,  400e-6 },
    { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6  },
    { 4e-6,    4e-6,    4e-6,    4e-6,    4e-6   }};
  double maxVClamps[sourceSize][vforceSize] = {
    { 1.0,     0.6,     0.3,     0.3,     0.45   },
    { 2.0,     3.2,     2.8,     3.0,     3.0    }};
  double minVClamps[sourceSize][vforceSize] = {
    {-1.0,    -0.6,    -0.3,    -0.3,    -0.45   },
    {-1.5,    -1.5,    -1.5,    -1.5,    -1.5    }};
  double vExpects[sourceSize][vforceSize] = {
    { 1.0,     0.6,     0.3,    -0.3,    -0.45   },
    { 2.0,     3.2,     2.8,    3.0,     3.0    }};
  double resistors[rangeSize] = {
     50,
     500,
     5000,
     50000,
     500000 };
  double vmRanges[vforceSize] = 
    { 3.5,    3.5,     3.5,     3.5,     3.5    };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };
  int measSamples[measSampleSize] = { 51 };
  int measSamplesChange[measSampleSize] = { 256 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL };

  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID; 
  
  VI.SetTimeout(1.0); // 1 sec
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[sourceIdx][rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);
        double const maxVClamp(maxVClamps[sourceIdx][forceIdx]);
        double const minVClamp(minVClamps[sourceIdx][forceIdx]);
        double const vExpect(vExpects[sourceIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_VCLAMP) {
          std::cout << "\nVoltageClamps: measPins = " << measPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << maxVClamp
            << ", minVClamp = " << minVClamp
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }

        // Clamp/Force setup
        VI.Force(
          measPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          maxVClamp,
          minVClamp);
        delayMgr.Wait(0.01);

        Breakpoint("After_ForceI");

        double const expectedVal(isSim() ? 0.0 : vExpect);
        double const resolutionVal(fabs(expectedVal) * percent);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              //Breakpoint("Before_StartMeasure");

              VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                measModes[modeIdx],
                vmRanges[forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D UnsignedResults;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults );
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_VCLAMP) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i] 
                      << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
                  }
                }
                CHECK_CLOSE(fabs(expectedVal), Results, resolutionVal);
              } else {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults );
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }
            }
          }
        }
      }
    }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(VFVMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // test using pinlist
  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  enum { sourceSize = 2, vforceSize = 5, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double vForces[sourceSize][vforceSize]  = {
    { 1.75, 1.0, 0.5, -0.5, -1.0  },
    { 1.75, 1.0, 0.5, -0.5, -1.0  } };
  double vfRanges[vforceSize] = 
    { 2.4,  2.4, 2.4,  3.4,  3.44 };
  double vmRanges[vforceSize] = 
    { 2.4,  2.4, 2.4,  3.4,  3.5  };
  double vmRangesChange[vforceSize] =
    { 3.4,  3.4, 3.5,  3.5,  3.5  };
  const char* measPinGroups[sourceSize] = {
    "pgAllPos",
    "pgAllNeg"};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };
  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
 
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    PinML const measPins(measPinGroups[sourceIdx]);
    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      MEASURE_METHOD const measMethod(measMethods[methodIdx]);
      VI.SetMeasureMethod(measMethod);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        const double vForce(vForces[sourceIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_VFVM) {
          std::cout << "\nVFVMTest: measPins = " << measPins
            << ", vForce = " << vForce
            << ", vmRange = " << vmRanges[forceIdx] 
            << ", source = " << source
            << std::endl;
        }

        // Clamp/Force setup
        VI.Force(measPins, VI_FORCE_V, vForce, vfRanges[forceIdx], MAX_ICLAMP);
        delayMgr.Wait(0.001);
        double const expectedVal(isSim() ? 0.0 : vForce);
        double const resolutionVal(fabs(expectedVal) * percent);
        VI.InitializeMeasure(measPins);

        for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              measModes[modeIdx],
              vmRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(measPins));
            CHECK_EQUAL(false, VI.Wait(measPins));

            FloatM1D Results;     
            FloatM ResultsM;
            UnsignedM1D ResultsUnsigned;

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(measPins));
              VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
              CHECK_EQUAL(1, ResultsUnsigned);
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              if (getDebugBits() & DBG_VFVM) {
                int numPins(measPins.GetNumPins());
                for (int i = 0; i < numPins; ++i) {
                  std::cout << "expect = " << expectedVal
                    << ", S1 meas = " <<  Results[SITE_1][i] 
                    << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
                }
              }
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(measPins));
              VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
              CHECK_EQUAL(measSamples[sampleIdx], ResultsUnsigned);
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_V, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(measPins));
            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // change measure range 
            VI.SetMeasureVRange(measPins, vmRangesChange[forceIdx]);
            CHECK_EQUAL(MAX_VMEAS_RANGE, VI.GetMeasureVRange(measPins));

            VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));

            UnsignedM1D sampleM1D(measPins.GetNumPins());
            sampleM1D[SITE_1] = measSamplesChange[sampleIdx];
            sampleM1D[SITE_2] = measSamplesChange[sampleIdx] / 2;
            VI.SetMeasureSamples(measPins, sampleM1D);
            CHECK_EQUAL(sampleM1D, VI.GetMeasureSamples(measPins));
         
            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureVAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              FloatM2D ResultsM2D;
              VI.MeasureVSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }
          }
        }
        VI.Force(measPins, VI_FORCE_V, 0.0, vfRanges[forceIdx], MAX_ICLAMP);
      }
    }
  }

  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
// Test the Measure Rountines: force current and measure voltage with CPU trigger
TEST(IFVMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 5, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double iForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { 35e-3,  20e-3,  10e-3,  -10e-3,  -15e-3 },
    { 3.5e-3, 2e-3,   1e-3,   -1e-3,   -1.5e-3},
    { 350e-6, 200e-6, 100e-6, -100e-6, -150e-6},
    { 35e-6,  20e-6,  10e-6,  -10e-6,  -15e-6 },
    { 3.5e-6, 2e-6,   1e-6,   -1e-6,   -1.5e-6}},
    {
    {-35e-3, -20e-3, -10e-3,   2e-4,    4e-4 },
    {-3.5e-3,-2e-3,  -1e-3,    2e-5,    4e-5},
    {-350e-6,-200e-6,-100e-6,  2e-6,    4e-6},
    {-35e-6, -20e-6, -10e-6,   2e-7,    4e-7 },
    {-3.5e-6,-2e-6,  -1e-6,    2e-8,    4e-8}}
    };
  double ifRanges[rangeSize][vforceSize] = {
    { 40e-3,  40e-3,  40e-3,   40e-3,  40e-3  },
    { 4e-3,   4e-3,   4e-3,    4e-3,   4e-3   },
    { 400e-6, 400e-6, 400e-6,  400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,   40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,    4e-6,   4e-6   }};
  double vExpects[sourceSize][vforceSize] =  {
    { 1.75,   1,      0.5,    -0.5,   -0.75   },
    { 1.55,   2.3,    2.8,     3.31,   3.32    } };
  double resistors[rangeSize] = {
     50,
     500,
     5000,
     50000,
     500000 };
  double vmRanges[vforceSize] = 
    { 3.5,    3.5,    3.5,     3.5,    3.5    };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };
  int measSamples[measSampleSize] = { 512, 1024 };
  int measSamplesChange[measSampleSize] = { 256, 128 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID; 
  
  VI.SetTimeout(1.0); // 1 sec
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[sourceIdx][rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_IFVM) {
          std::cout << "\nIFVMTest: measPins = " << measPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << MAX_VCLAMP
            << ", minVClamp = " << MIN_VCLAMP
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }

        // Clamp/Force setup
        VI.Force(
          measPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          MAX_VCLAMP,
          MIN_VCLAMP);
        delayMgr.Wait(0.001);
        double const expectedVal(isSim() ? 0.0 : vExpects[sourceIdx][forceIdx]);
        double const resolutionVal(fabs(expectedVal) * percent);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                measModes[modeIdx],
                vmRanges[forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D UnsignedResults;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults );
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_IFVM) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i] 
                      << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
                  }
              }

              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults );
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_V, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(measPins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(measPins, Results,utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureVAverage(measPins, Results ,utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.MeasureVSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }
          }
        }
      }
      VI.Force(
        measPins,
        VI_FORCE_I,
        0.0,
        ifRanges[rangeIdx][forceIdx],
        MAX_VCLAMP,
        MIN_VCLAMP);
    }
  }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
// Test the Measure Rountines: force voltage and measure current with CPU trigger
TEST(VFIMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // test using pinlist
  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 8, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double vForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 }},
    {
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 }}
    };
  double imRanges[rangeSize][vforceSize] = {
    { 40e-3,  40e-3,  40e-3,  40e-3,  40e-3,  40e-3,  40e-3,  40e-3  },
    { 4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3   },
    { 400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,  40e-6,  40e-6,  40e-6,  40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,   4e-6,   4e-6,   4e-6,   4e-6,   4e-6   }};
  double resistors[rangeSize] = {
    50,
    500,
    5000,
    50000,
    500000 };
  double vfRanges[vforceSize] =
    { 2.4,    2.4,    2.4,    2.4,    2.4,    2.4,    2.4,    2.4 };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE  };
  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
 
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          double const vForce(vForces[sourceIdx][rangeIdx][forceIdx]);
          double const imRange(imRanges[rangeIdx][forceIdx]);
          if (vForce <= -1.0 && imRanges[rangeIdx][forceIdx] >= 40e-3)
            continue;

          // use for debugging
          if (getDebugBits() & DBG_VFIM) {
            std::cout << "\nVFIMTest: measPins = " << measPins
              << ", vForce = " << vForce
              << ", imRange = " << imRange
              << ", source = " << source
              << ", resistor = " << resistors[rangeIdx] << std::endl;
          }

          // Clamp/Force setup
          VI.Force(measPins, VI_FORCE_V, vForce, vfRanges[forceIdx], MAX_ICLAMP, MIN_ICLAMP);
          delayMgr.Wait(0.001);
          double const expectedVal(isSim() ? 0.0 : (vForce/resistors[rangeIdx]));
          double const resolutionVal(fabs(expectedVal) * percent);
          VI.InitializeMeasure(measPins);

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_I,
                measModes[modeIdx],
                imRanges[rangeIdx][forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(measPins));
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D ResultsUnsigned;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(measPins));
                VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
                CHECK_EQUAL(1, ResultsUnsigned);
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

                // use for debugging
              if (getDebugBits() & DBG_VFIM) {
                int numPins(measPins.GetNumPins());
                for (int i = 0; i < numPins; ++i) {
                  std::cout << "expect = " << expectedVal
                    << ", S1 meas = " <<  Results[SITE_1][i] 
                    << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
                }
              }
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(measPins));
              VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
              CHECK_EQUAL(measSamples[sampleIdx], ResultsUnsigned);
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_I, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(measPins));
            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // change measure samples
            VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureIAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              FloatM2D ResultsM2D;
              VI.MeasureISamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }
          }
        }
        VI.Force(measPins, VI_FORCE_V, 0.0, vfRanges[forceIdx], MAX_ICLAMP);
      }
    }
  }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
// Test the Measure Rountines: force current and measure current with CPU trigger on P/N sides
TEST(IFIMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 5, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double iForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { 35e-3,  20e-3,  10e-3,   -10e-3,  -20e-3  },
    { 3.5e-3, 2e-3,   1e-3,    -1e-3,   -2e-3   },
    { 350e-6, 200e-6, 100e-6,  -100e-6, -200e-6 },
    { 35e-6,  20e-6,  10e-6,   -10e-6,  -20e-6  },
    { 3.5e-6, 2e-6,   1e-6,    -1e-6,   -2e-6   }},
    {
    { 35e-3,  20e-3,  10e-3,   -10e-3,  -20e-3  },
    { 3.5e-3, 2e-3,   1e-3,    -1e-3,   -2e-3   },
    { 350e-6, 200e-6, 100e-6,  -100e-6, -200e-6 },
    { 35e-6,  20e-6,  10e-6,   -10e-6,  -20e-6  },
    { 3.5e-6, 2e-6,   1e-6,    -1e-6,   -2e-6   }}
    };
  double ifRanges[rangeSize][vforceSize] = {
    { 40e-3,  40e-3,  40e-3,   40e-3,  40e-3  },
    { 4e-3,   4e-3,   4e-3,    4e-3,   4e-3   },
    { 400e-6, 400e-6, 400e-6,  400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,   40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,    4e-6,   4e-6   }};
  double imRanges[rangeSize][vforceSize] = {
    { 40e-3,  40e-3,  40e-3,  40e-3,  40e-3  },
    { 4e-3,   4e-3,   4e-3,   4e-3,   4e-3   },
    { 400e-6, 400e-6, 400e-6, 400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,  40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,   4e-6,   4e-6   }};
  double resistors[rangeSize] = {
     50,
     500,
     5000,
     50000,
     500000 };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };
  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID; 
	
  VI.SetTimeout(1.0); // 1 sec
	
  // Initialize Clamp/Force
  // Clamp/Force setup
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[sourceIdx][rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_IFIM) {
          std::cout << "\nIFIMTest: measPins = " << measPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << MAX_VCLAMP
            << ", minVClamp = " << MIN_VCLAMP
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }
        // Clamp/Force setup
        VI.Force(
          measPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          MAX_VCLAMP,
          MIN_VCLAMP);
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(measPins));
        delayMgr.Wait(0.001);
        double const expectedVal(isSim() ? 0.0 : iForce);
        double const resolutionVal(fabs(expectedVal) * percent);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_I,
                measModes[modeIdx],
                imRanges[rangeIdx][forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(measPins));
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D UnsignedResults;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults);
                VI.ReadMeasureAverage(measPins, Results,  utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_IFIM) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i] 
                      << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
                  }
                }
                CHECK_CLOSE(expectedVal, Results, resolutionVal);
              } else {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults);
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }

              // start auto measure
              VI.StartMeasure(measPins, VI_MEASURE_I, measModes[modeIdx]);
              CHECK_EQUAL(false, VI.Wait(measPins));

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results, resolutionVal);
              } else {
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D,utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }

              VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
              CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
              // start and read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.MeasureIAverage(measPins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal,Results , resolutionVal);
              } else {
                FloatM2D ResultsM2D;
                VI.MeasureISamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }
            }
          }
        }
        VI.Force(
          measPins,
          VI_FORCE_I,
          0.0,
          ifRanges[rangeIdx][forceIdx],
          MAX_VCLAMP,
          MIN_VCLAMP);
      }
    }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
// Test the miscellaneous routines
TEST(Miscellaneous)
{
  // run both on simulator and tester

  // test using UnsignedM
  PinML pins("pgAll");

  VI.SetTimeout(0.001);
  CHECK_EQUAL(0.001, VI.GetTimeout());
  CHECK_EQUAL(false, VI.Wait(pins));

  VI.SetTimeout(DEFAULT_TIMEOUT);
  CHECK_EQUAL(DEFAULT_TIMEOUT, VI.GetTimeout());
}
#endif

#if 1
TEST(VFVMDCTest) 
{
  if (getDebugBits() & DBG_DC)
    printf ("\nVFVM DC Test...\n");

  PinML pins("pin1+pin2");
  int   numPins = pins.GetNumPins();
    
  // Setup an initial condition
  VI.SetMeasureIRange (pins, 40e-3);
  VI.ForceV (pins, 0.0);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate (pins, VI_GATE_ON);

  double const vForce(1.75 V);
  double const highLimit(vForce + vForce * percent);
  double const lowLimit(vForce - vForce * percent);

  // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, 
  //             ClampMaxValue, ClampMinValue, HighLimit, LowLimit
  DCTEST.Setup (
    pins,
    VI_FORCE_V, 
    vForce,
    3 V, 
    VI_MEASURE_V,
    3 V,
    40 mA,
    -40 mA, 
    highLimit,
    lowLimit);

  // Test parallel:
  // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, 
  //             MeasureDelay, Average, Results, SimulatedValue
  FloatM1D measurements;
  DCTEST.Measure (
    pins,
    MEASURE_PARALLEL,
    OPTIMIZE_FOR_SPEED,
    VI_NO_BREAK, 
    0 sec,
    UTL_VOID,
    512,
    measurements,
    vForce);                  

  if (getDebugBits() & DBG_DC)
    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.75 V), measurements);
  CHECK(measurements > DCTEST.GetLowLimits(pins) && 
  measurements < DCTEST.GetHighLimits(pins));

  // Test serial: 
  DCTEST.Measure (
    pins,
    MEASURE_SERIAL,
    OPTIMIZE_FOR_ACCURACY,
    VI_NO_BREAK, 
    0 sec,
    UTL_VOID,
    512,
    measurements,
    vForce);                  
	
  if (getDebugBits() & DBG_DC)
    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.75 V), measurements);
  CHECK(measurements > DCTEST.GetLowLimits(pins) && 
        measurements < DCTEST.GetHighLimits(pins));

  VI.Gate (pins, VI_GATE_OFF_LOZ);

  VI.Disconnect (pins);
  // Test the info structure parameters:
  DCTESTInfoStruct info = DCTEST.GetInfo (pins);
  CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
  CHECK(info.ForceTypes == VI_FORCE_V);
  CHECK(info.MeasureTypes == VI_MEASURE_V);
  CHECK(info.Sequence == VI_NO_BREAK);
  CHECK_CLOSE(1.75 V, info.ForceValues, 1 uV);
  CHECK_CLOSE(3 V, info.ForceRanges, 1 uV);
  CHECK_CLOSE(3 V, info.MeasureRanges, 1 uV);
  CHECK_CLOSE(-40 mA, info.ClampMinValues, 1 uA);
  CHECK_CLOSE(40 mA, info.ClampMaxValues, 1 uA);
  CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
  CHECK(info.MeasureDelays >= 0);
}
#endif
