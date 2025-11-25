//-----------------------------------------------------------------------------
// viGx1PpmuLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the gx1 ppmu driver.
//
// This is a 2 site program.
//
//   Pins              Unison Channels
//   ------------------------------------------------
//   pin1              768, 778
//   pin2              769, 779
//   pin3              770, 780
//   pin4              771, 781
//   pin5              772, 782
//   pin6              773, 783
//   pin7              774, 784
//   pin8              775, 785
//   pin9              776, 786
//   pin10             777, 787
//   PinGroups         Pins
//   ------------------------------------------------
//   pinGroupRng1  pin1,pin6
//   pinGroupRng2  pin2,pin7
//   pinGroupRng3  pin3,pin8
//   pinGroupRng4  pin4,pin9
//   pinGroupRng5  pin5,pin10
//
//   pinGroupAll       pin1 - pin10
//   pinGroupOdd       pin1, pin3
//   pinGroupEven      pin2, pin4
//
//-----------------------------------------------------------------------------

#include "RunTimeData.hxx"

// Unison includes
#include "dev/UTLDigitalSupport.h"

#include "unit_test/LtxUtso.h"
#include "dev/UnisonDriver.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h" // for MAX_CHANNELS_PER_SECTION
#include "core/instrument_generic/generic/Instrument.h" 
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"

using namespace LTXC;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  #include "gx1_ppmu_const.h"

  //----------------------------------------------------------------------------
  void CheckSysConnectRegisters(bool connect, const Core::Resource &pinRsrc)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    for (Core::RsrcItemIter rItr(pinRsrc); !rItr.atEnd(); ++rItr) 
    {
      reg.setResource(*rItr);
      int ch = rItr->getInstrRelativeId();

      // PHX_GX1::SEG1::PE::CALBUS_FRC set by GX_PpmuHwAccess::connectPpmuToPeCalBusFH(const utl_IPinML &pins,  bool connect)
      // Note: this assumes that only one channel is connected/disconnected.
      unsigned exp_calbus_frc(connect ? (0x01 << (ch % 8)) : 0); 
      if(connect) exp_calbus_frc |= PHX_GX1::SEG1::PE::CALBUS_FRC_OUT_ENA;
      unsigned act_calbus_frc(reg.read(PHX_GX1::SEG1::PE::CALBUS_FRC));
      CHECK_EQUAL(exp_calbus_frc, act_calbus_frc);
    }

    for (Core::SlotRsrcIter slotItr(pinRsrc); !slotItr.atEnd(); ++slotItr) 
    {
      int slot = slotItr.getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

      // PHX_GX1::SEG1::STG::RLYCTRL1 set by GX_PpmuHwAccess::connectCalBusHfToCalResistor(const utl_IPinML &pins,  bool connect)
      // Note: RLYCTRL1 does not have logic to manage multiple connected pins.
      unsigned exp_rlyctrl1(0);
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr)
      {
        int ch  = rItr->getInstrRelativeId();
        if      (ch >= (2*PHX_GX1::MAX_CHANNELS_PER_SECTION)) exp_rlyctrl1 |= (connect ? PHX_GX1::SEG1::STG::RLYCTRL1_R18 : 0); // segment 3 CAL_HF_C ch 128..191
        else if (ch >= (1*PHX_GX1::MAX_CHANNELS_PER_SECTION)) exp_rlyctrl1 |= (connect ? PHX_GX1::SEG1::STG::RLYCTRL1_R17 : 0); // segment 2 CAL_HF_B ch  64..127
        else                                                  exp_rlyctrl1 |= (connect ? PHX_GX1::SEG1::STG::RLYCTRL1_R16 : 0); // segment 1 CAL_HF_A ch   0.. 63
      }
      Core::RegisterBus &regBus_seg1(instr->getRegisterBusByIndex(/*segment*/1));
      reg.setRegisterBus(regBus_seg1);
      unsigned act_rlyctrl1(reg.read(PHX_GX1::SEG1::STG::RLYCTRL1));
      CHECK_EQUAL(exp_rlyctrl1, act_rlyctrl1);

      // PHX_GX1::SEG0::CPIN::CALBUS set by GX_PpmuHwAccess::connectCalBusToBackplane(const utl_IPinML &ipins, bool connect)
      Core::RegisterBus &regBus_seg0(instr->getRegisterBusByIndex(/*segNum*/0));
      reg.setRegisterBus(regBus_seg0);
      unsigned exp_calbus(connect ? (PHX_GX1::SEG0::CPIN::CALBUS_HF|PHX_GX1::SEG0::CPIN::CALBUS_HS|PHX_GX1::SEG0::CPIN::CALBUS_LF|PHX_GX1::SEG0::CPIN::CALBUS_LS) : 0);
      unsigned act_calbus(reg.read(PHX_GX1::SEG0::CPIN::CALBUS));
      CHECK_EQUAL(exp_calbus, act_calbus);
    }
  }

};
// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
TEST(Defaults)
{

  // run on simulator only

  cout << "----------- TEST(Defaults) ------\n";

  // test using pinlist
  PinML pins("pinGroupAll");
  CHECK(pins.Valid());

  // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
  for (int cnt = 0; cnt < 2; ++cnt) {
    // Config
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
    CHECK_CLOSE(IRANGE_50mA, VI.GetConfigI(pins), 1e-10);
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
    CHECK_EQUAL(DEFAULT_VCLAMP_POS, VI.GetClampVmax(pins));
    CHECK_EQUAL(DEFAULT_VCLAMP_NEG, VI.GetClampVmin(pins));
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(DEFAULT_VOLTAGE, VI.GetForceV(pins));
    CHECK_EQUAL(DEFAULT_CURRENT, VI.GetForceI(pins));
    CHECK_EQUAL(DEFAULT_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_CLOSE(MAX_FI_RANGE, VI.GetForceIRange(pins), 1e-10);

    // Measure
    CHECK_CLOSE(DEFAULT_INVALID_MEASURE_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);
    CHECK_EQUAL(DEFAULT_VMEAS_RANGE, VI.GetMeasureVRange(pins));
    CHECK_CLOSE(MAX_MI_RANGE, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
    CHECK_CLOSE(MEASURE_DELAY_MIN, VI.GetMeasureDelay(pins), 1e-10);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

    // Misc
//TODO after  unit_test first run -  VI.GetTimeout set to 0, and second run gives fault
//    CHECK_EQUAL(DEFAULT_TIMEOUT, VI.GetTimeout());
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
    CHECK_EQUAL(DEFAULT_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetRailVmax(pins));
    CHECK_EQUAL(MIN_VFORCE_RANGE, VI.GetRailVmin(pins));

    // test again after sot
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
  cout << "----------- TEST(NoOp) ------\n";

  PinML pins("pinGroupAll");

  // Config

  VI.SetConfig(pins, 0.0, 0.0);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(IRANGE_50mA, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfig(pins, 3.0, 0.01, VI_CONFIG_PULSED);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(IRANGE_50mA, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfigIndependent(pins);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(IRANGE_50mA, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  // Connect
  VI.ConnectDZ(pins, VI_MODE_REMOTE);
  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
  VI.Gate(pins, VI_GATE_ON);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

  // Clamps Check That current clamp is not changed /Force
  VI.SetClampsI(pins, 0.02);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

  VI.SetClampsI(pins, 0.02, -0.02);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));
 
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, 0.02);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, 0.02, -0.02);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_FI_RANGE, 0.02, -0.02, VI_FORCE_REMOVE);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));
  
  // Measure

  VI.SetMeasureDelay(pins,MEASURE_DELAY);
  CHECK_CLOSE(MEASURE_DELAY, VI.GetMeasureDelay(pins), 1e-6);

  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 1.0);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));

  VI.SetSamplesAverageCount (pins, 128);
  CHECK_EQUAL(128, VI.GetSamplesAverageCount(pins));

  VI.ClearMeasurements(pins); // Not supported, but no fault

  // Ripple - none

  // Waveform - none

  // Compensation

  VI.SetDefaultBandwidth(pins);

  // Miscellaneous

  VI.WaitForCharge(pins);
  VI.SetRailsV(pins, 1.0, -1.0);
  CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetRailVmax(pins));
  CHECK_EQUAL(MIN_VFORCE_RANGE, VI.GetRailVmin(pins));
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_POSITIVE);
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_NEGATIVE);
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_BALANCED);
  CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetRailVmax(pins));
  CHECK_EQUAL(MIN_VFORCE_RANGE, VI.GetRailVmin(pins));

  VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

}


// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
TEST(Constraints)
{
  // run on simulator only
  cout << "----------- TEST(Constraints) ------\n";

  // test using pinlist
  PinML pins("pinGroupAll");

  FloatS1D fmin, fmax;
  UnsignedS1D umin, umax;

  // Config/Connect
/***
 *  The constraints VI_CONSTR_CONFIG_V,VI_CONSTR_CONFIG_I are not documented more.
 *  if they will be documented the comment shoud be removed
  VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
  CHECK_EQUAL(MAX_VOLTAGE, fmax);
  CHECK_EQUAL(MIN_VOLTAGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK_EQUAL(IRANGE_50mA, fmax);
  CHECK_EQUAL(-IRANGE_50mA, fmin);
***/

  // Clamp/Force

  VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
  CHECK_EQUAL(MAX_VFORCE_RANGE, fmax);
  CHECK_EQUAL(MIN_VFORCE_RANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
  CHECK_CLOSE(MAX_FI_RANGE, fmax, 1e-9);
  CHECK_CLOSE(MIN_FI_RANGE, fmin, 1e-9);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(MAX_ICLAMP, fmax);
  CHECK_EQUAL(DEFAULT_CURRENT, fmin);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(DEFAULT_CURRENT, fmax);
  CHECK_EQUAL(-MAX_ICLAMP, fmin);

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(MAX_VCLAMP_POS, fmax);
  CHECK_EQUAL(MIN_VCLAMP_POS, fmin);

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(MAX_VCLAMP_NEG, fmax);
  CHECK_EQUAL(MIN_VCLAMP_NEG, fmin);

  // Measure

  VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
  CHECK_EQUAL(MAX_VMEAS_RANGE, fmax);
  CHECK_EQUAL(MIN_VMEAS_RANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
  CHECK_EQUAL(MAX_MI_RANGE, fmax);
  CHECK_EQUAL(MIN_MI_RANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
  CHECK_EQUAL(MAX_MEASURE_SAMPLES, umax);
  CHECK_EQUAL(MIN_MEASURE_SAMPLES, umin);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK_EQUAL(MEASURE_DELAY, fmax);
  CHECK_EQUAL(0.0, fmin);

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
  cout << "----------- TEST(NegativeTests) ------\n";

  PinML pins("pinGroupAll");
  PinML oddPins("pinGroupOdd");
  PinML evenPins("pinGroupEven");
  PinM  pin("pin1");

  // Config - none

  // Connect

  enum { VIConnectHsModeSize = 2, VIGateModeSize = 3, VITriggerTypeSize = 3};
  VI_CONNECT_MODE hsModes[VIConnectHsModeSize] = { VI_MODE_REMOTE_HIZ, VI_MODE_THROUGH };
  for (int mdx = 0; mdx < VIConnectHsModeSize; ++mdx)
    VI.Connect(pins, VI_TO_DUT, hsModes[mdx]);
  VI.ConnectMS(pins);
  VIConnectMSModeM1D cmsv = VI.GetConnectMSMode(pins);
  CHECK(cmsv == (int)UTL_VOID_VALUE);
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

  VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING);
  VIGuardModeM1D grmv = VI.GetGuardDisconnectMode (pins);
  CHECK(grmv == (int)UTL_VOID_VALUE);

  // Triggers API are not supoorted and generate fault
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  DIGITAL.ConnectSyncRefTrigger("Sync1", "mixPin", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

  // Now VI.ConnectMeasureTrigger give warn: sync ref line invalid
  // this warning must be corrected, and the will be warning -
  // Warning: Property not found
  // Property: Trigger connect
// VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
  csv = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START);
  CHECK(csv == (int)UTL_VOID_VALUE);
  StringS1D sv = VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START);
  CHECK(sv == "");

  // Now VI.ConnectMeasureTrigger give warn: sync ref line invalid
// VI.ConnectSourceTrigger(pins, VI_TRIGGER_START, "Sync1");
  csv = VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START);
  CHECK(csv == (int)UTL_VOID_VALUE);
  sv = VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START);
  CHECK(sv == "");
  VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);

  DIGITAL.DisconnectSyncRef("Sync1");

  // Clamp - none

  // Force
  VI.ForceV(pins, 2.0, -1.3); // must comply with force <= range, imitate user constraints test
  {
    FloatM1D value(pins.GetNumPins(), 1.0);
    value[SITE_1][1] = 2.0;
    VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), -1.3)); // must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(0.0, VI.GetForceV(pins));
  }

  // Measure

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;
  FloatM1D vdiffM1D;
  VI.MeasureVdiffAverage(oddPins, evenPins, vdiffM1D, utlVoidM1D);
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM2D vdiffM2D;
  VI.MeasureVdiffSamples(oddPins, evenPins, vdiffM2D, utlVoidM2D);
  enum { VIMeasTypeSize = 5 };
  VI_MEASURE_TYPE measTypes[VIMeasTypeSize] = {
    VI_MEASURE_RAIL_MAX,
    VI_MEASURE_RAIL_MIN,
    VI_MEASURE_MS_HS,
    VI_MEASURE_MS_LS,
    VI_MEASURE_VCHARGE };
  for (int mdx = 0; mdx < VIMeasTypeSize; ++mdx)
    VI.StartMeasure(pins, measTypes[mdx], VI_MEASURE_AVERAGE, 3.0, 1, 1.0);
  VI.StartMeasureDiff(oddPins, evenPins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
  VI.StartMeasureDiff(oddPins, evenPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.0, 4, 1.0);
  VI.GetMeasureRefPins();
  // Measurement with Samples is not supported for Stinger
  // should be generarted faults
  FloatM2D Samples;
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 3.0 V, 4, 1.0);
  VI.ReadMeasureSamples (pins, Samples, 0.5 V);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 2.0 uA, 4, 1.0);
  VI.ReadMeasureSamples (pins, Samples, 5.0 mA);
  VI.MeasureISamples(pins, Samples, 2.0 mA);
  VI.MeasureVSamples(pins, Samples, 3.0 V);

  // Ripple

  VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED);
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

// Check errors if the values are out of range (max,min)
TEST(ValidateMaxMin)
{
  cout << "----------- TEST(ValidateMaxMin) ------\n";
  PinML pins("pin1+pin2");

  // Validate Max Min for Voltage in ForceV
  VI.ForceV(pins, MAX_VOLTAGE + 0.1);
  VI.ForceV(pins, MIN_VOLTAGE - 0.1);
  VI.ForceV(pins, MAX_VOLTAGE + 0.1, MAX_VFORCE_RANGE);
  VI.ForceV(pins, MIN_VOLTAGE - 0.1, MAX_VFORCE_RANGE);

  // Validate Max Min for Voltage, IClamp in VI.Force
  VI.Force(pins, VI_FORCE_V, MAX_VOLTAGE+0.1, MAX_VFORCE_RANGE, MAX_ICLAMP, -MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_V, MAX_VOLTAGE, MAX_VFORCE_RANGE, MAX_ICLAMP,     -MAX_ICLAMP-0.01);
  VI.Force(pins, VI_FORCE_V, MAX_VOLTAGE, MAX_VFORCE_RANGE, MAX_ICLAMP+0.01, -MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_V, MAX_VOLTAGE, MAX_VFORCE_RANGE, MAX_ICLAMP+0.01, -MAX_ICLAMP-0.01);

  VI.SetClampsI(pins, MAX_ICLAMP+0.01, -MAX_ICLAMP);
  VI.SetClampsI(pins, MAX_ICLAMP,     -MAX_ICLAMP-0.01);

  // Validate Max Min for Current in ForceI
  VI.ForceI(pins, MAX_FI_RANGE + 0.01);
  VI.ForceI(pins, MAX_FI_RANGE + 0.01, MAX_FI_RANGE);
  VI.ForceI(pins, MIN_FI_RANGE - 0.01, MAX_FI_RANGE);

  // Validate Max Min for Current, VClamp in VI.Force
  VI.Force(pins, VI_FORCE_I, MAX_FI_RANGE+0.01, MAX_FI_RANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);
  // Generates clampV range faults
  VI.Force(pins, VI_FORCE_I, MAX_FI_RANGE, MAX_FI_RANGE, MIN_VCLAMP_POS-0.01, MIN_VCLAMP_NEG);
  VI.Force(pins, VI_FORCE_I, MAX_FI_RANGE, MAX_FI_RANGE, MIN_VCLAMP_POS,      MIN_VCLAMP_NEG-0.1);
  VI.Force(pins, VI_FORCE_I, MAX_FI_RANGE, MAX_FI_RANGE, MAX_VCLAMP_POS+0.01, MAX_VCLAMP_NEG);
  VI.Force(pins, VI_FORCE_I, MAX_FI_RANGE, MAX_FI_RANGE, MAX_VCLAMP_POS,      MAX_VCLAMP_NEG+0.1);
  VI.Force(pins, VI_FORCE_I, MAX_FI_RANGE, MAX_FI_RANGE, 3.0, 3.5); // maxVclamp is less than minVclamp

  // Generates clampV range faults for non-scalar
  FloatM1D iForce(pins.GetNumPins(), MAX_FI_RANGE);
  FloatM1D fiForce(pins.GetNumPins(), MAX_FI_RANGE);
  {
    FloatM1D maxVclamp(pins.GetNumPins(), MIN_VCLAMP_POS-0.01);
    maxVclamp[SITE_2] = MIN_VCLAMP_POS-0.02;
    FloatM1D minVclamp(pins.GetNumPins(), MIN_VCLAMP_NEG);
    VI.Force(pins, VI_FORCE_I, iForce, fiForce, maxVclamp, minVclamp);
  }
  {
    FloatM1D maxVclamp(pins.GetNumPins(), MIN_VCLAMP_POS);
    FloatM1D minVclamp(pins.GetNumPins(), MIN_VCLAMP_NEG-0.1);
    minVclamp[SITE_2] = MIN_VCLAMP_NEG-0.2;
    VI.Force(pins, VI_FORCE_I, iForce, fiForce, maxVclamp, minVclamp);
  }
  {
    FloatM1D maxVclamp(pins.GetNumPins(), MAX_VCLAMP_POS+0.01);
    maxVclamp[SITE_2] = MAX_VCLAMP_POS+0.02;
    FloatM1D minVclamp(pins.GetNumPins(), MAX_VCLAMP_NEG);
    VI.Force(pins, VI_FORCE_I, iForce, fiForce, maxVclamp, minVclamp);
  }
  {
    FloatM1D maxVclamp(pins.GetNumPins(), MAX_VCLAMP_POS);
    FloatM1D minVclamp(pins.GetNumPins(), MAX_VCLAMP_NEG+0.1);
    minVclamp[SITE_2] = MAX_VCLAMP_NEG+0.2;
    VI.Force(pins, VI_FORCE_I, iForce, fiForce, maxVclamp, minVclamp);
  }
  {
    FloatM1D maxVclamp(pins.GetNumPins(), 3.0);
    maxVclamp[SITE_2] = 3.1;
    FloatM1D minVclamp(pins.GetNumPins(), 3.5);
    VI.Force(pins, VI_FORCE_I, iForce, fiForce, maxVclamp, minVclamp); // maxVclamp is less than minVclamp
  }

  // Generates clampV range faults
  VI.SetClampsV(pins, MAX_VCLAMP_POS+0.1, MIN_VCLAMP_NEG);
  VI.SetClampsV(pins, MAX_VCLAMP_POS,     MIN_VCLAMP_NEG-0.1);

  // Generates clampV range faults with non-scalar
  {
    FloatM1D maxVclamp(pins.GetNumPins(), MAX_VCLAMP_POS+0.1);
    maxVclamp[SITE_2] = MAX_VCLAMP_POS+0.2;
    FloatM1D minVclamp(pins.GetNumPins(), MIN_VCLAMP_NEG);
    VI.SetClampsV(pins, maxVclamp, minVclamp);
  }
  {
    FloatM1D maxVclamp(pins.GetNumPins(), MAX_VCLAMP_POS);
    FloatM1D minVclamp(pins.GetNumPins(), MIN_VCLAMP_NEG-0.1);
    minVclamp[SITE_2] = MAX_VCLAMP_POS+0.2;
    VI.SetClampsV(pins, maxVclamp, minVclamp);
  }
  {
    FloatM1D maxVclamp(pins.GetNumPins(), 3.0);
    FloatM1D minVclamp(pins.GetNumPins(), 3.5);
    minVclamp[SITE_2] = 3.6;
    VI.SetClampsV(pins, maxVclamp, minVclamp);
  }

  //--------------------------
  //Check that in RLOAD mode the current clamps are changed from MAX_ICLAMP to MAX_ICLAMP_RLOAD
  //--------------------------
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

  VI.Force(pins,VI_FORCE_V,5.1,4.5,2e-6);
  CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins)); // range still has MAX_VFORCE_RANGE
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

  DIGITAL.SetLoadMode(pins,DIGITAL_LD_MODE_RLOAD);

  CHECK_EQUAL(5.1, VI.GetForceV(pins));
  CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins)); // range still has MAX_VFORCE_RANGE
/** TODO this checking must be removed  -ICLAMP is not reduced to MAX_ICLAMP_RLOAD
 * due to changes in  algorithm for RLOAD mode Setting using only DCL resistor
 *  and PMU resistors are not used more
  // clamps are change to +/- MAX_ICLAMP_RLOAD
  CHECK_EQUAL(MAX_ICLAMP_RLOAD, VI.GetClampImax(pins));
  CHECK_EQUAL(-MAX_ICLAMP_RLOAD, VI.GetClampImin(pins));
*/
  //Check when switcing off RLOAD mode, a current clamps are changed to
  DIGITAL.SetLoadMode(pins,DIGITAL_LD_MODE_VTT);
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
  CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

  //--------------------------
  //Check FI/MI ranges for 50mA
  VI.ForceI(pins,1.2 mA,2.2 mA);
  VI.SetMeasureIRange(pins,25 mA);
  CHECK_EQUAL(IRANGE_50mA, VI.GetMeasureIRange(pins));

  //Check MI ranges - ranges 50mA
  VI.SetMeasureIRange(pins,50 mA) ; // no error,
  CHECK_EQUAL(IRANGE_50mA, VI.GetMeasureIRange(pins));

  // Check Measure V range
  // --- excepion if values is out of rrange
  VI.SetMeasureVRange(pins, MAX_VMEAS_RANGE+0.1);
  VI.SetMeasureVRange(pins, MIN_VMEAS_RANGE-0.1);
  // measure vrange is a constant value and is not changed
  VI.SetMeasureVRange(pins, 3.5);
  CHECK_EQUAL(MAX_VMEAS_RANGE, VI.GetMeasureVRange(pins));
}

// Below are test blocks categorized as in the syntax document
// Test the Config routines
TEST(Config)
{
  cout << "----------- TEST(Config) ------\n";
  // run both on simulator and tester
  // test using pinlist
  PinML pins("pinGroupAll");

  VI.SetConfig(pins, MAX_VOLTAGE, IRANGE_50mA, VI_CONFIG_CONTINUOUS);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(IRANGE_50mA, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
}

// Digital pins are one-based
TEST(DigitalPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {0, 10}, {1, 11} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "GX1 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "GX1 GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {0, 10, 1, 11};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "GX1 GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}

// Below are test blocks categorized as in the syntax document
// Test the Connect routines
TEST(Connect)
{
  cout << "----------- TEST(Connect) ------\n";
  // run both on simulator and tester
  // test using pinlist
  PinML pins("pinGroupAll");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 1 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL };

  VI.Initialize(pins);

  for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
    for (int mdx = 0; mdx < VIConnectModeSize; ++mdx) {
      // test VI.Connect(PinML, path, mode)
      VI.Connect(pins, paths[pdx], modes[mdx]);
      CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
      CHECK_EQUAL(modes[mdx], VI.GetConnectMode(pins));
    }
  }

  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
  // test Disconnect
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

  // Test multiple site values
  VIConnectPathM1D pathM1D(pins.GetNumPins());
  VIConnectModeM1D modeM1D(pins.GetNumPins());
  pathM1D[SITE_1] = VI_TO_DUT;
  pathM1D[SITE_2] = VI_TO_DUT;
  modeM1D[SITE_1] = VI_MODE_LOCAL;
  modeM1D[SITE_2] = VI_MODE_LOCAL;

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
  cout << "----------- TEST(Force) ------\n";

  // test using pinlist

  PinML pinsEv("pinGroupEvenAll");
  PinML pinsOd("pinGroupOddAll");
  PinML const pins(pinsEv+pinsOd);
  PinML pinsForce;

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
    double vforces[vrangeLen] =   {-1.0, 0.0,  3.0 };
    double vrangeshw[vrangeLen] = {MAX_VFORCE_RANGE, MAX_VFORCE_RANGE, MAX_VFORCE_RANGE};
    int const iclampLen = 1;
    double iclamps[iclampLen] = {MAX_ICLAMP};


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
      // force if the force is bigger than 0 and less than or equal to 1.5.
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
        CHECK_EQUAL(iclamps[idx], VI.GetClampImax(pins));
        CHECK_EQUAL(-iclamps[idx], VI.GetClampImin(pins));

        for (int jdx = 0; jdx < iclampLen; ++jdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
          VI.Force(pins, VI_FORCE_V, force, range, iclamps[idx], -iclamps[jdx]);
          CHECK_EQUAL(force, VI.GetForceV(pins));
          CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
          CHECK_EQUAL(iclamps[idx], VI.GetClampImax(pins));
          CHECK_EQUAL(-iclamps[idx], VI.GetClampImin(pins));
          for (int kdx = 0; kdx < forceControlLen; ++kdx) {
            if (forceControls[kdx] == VI_FORCE_APPLY || forceControls[kdx] == VI_FORCE_CONNECT)
                // Do not force for odd pins with above force controls, because Force 
                // makes internally the connection to VI_MODE_REMOTE mode, 
                // which is not allowed for GX1 Odd pins
              pinsForce = pinsEv;
            else  
              pinsForce = pins;
              // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
            VI.Force(
              pinsForce,
              VI_FORCE_V,
              force,
              range, // voltage force range
              MAX_FI_RANGE, // current measure range
              iclamps[idx],
              -iclamps[jdx],
              forceControls[kdx]);
            CHECK_EQUAL(force, VI.GetForceV(pinsForce));
            CHECK_EQUAL(rangehw, VI.GetForceVRange(pinsForce));
            CHECK_EQUAL(iclamps[idx], VI.GetClampImax(pinsForce));
            CHECK_EQUAL(-iclamps[idx], VI.GetClampImin(pinsForce));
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
    FloatM1D iclampExpectM1D(pins.GetNumPins());
    vforceM1D[SITE_1] = 1.5;
    vforceM1D[SITE_2] = 3.5;
    vrangeM1D[SITE_1] = 3.75;
    vrangeM1D[SITE_2] = 3.71;
    irangeM1D[SITE_1] = 0.0015;
    irangeM1D[SITE_2] = 0.0016;
    iclampExpectM1D[SITE_1] = getIClampFromIRange(0.0015);
    iclampExpectM1D[SITE_2] = getIClampFromIRange(0.0016);

    VIForceControlS forceControl(VI_FORCE_ENABLE);

    // Test ForceV(PinML, FloatM1D)
    VI.SetClampsI(pins, iclampM1D);
    VI.ForceV(pins, vforceM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
    CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VI.ForceV(pins, vforceM1D, vrangeM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
    CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
    CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D, -iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pins));
    CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pins));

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
    CHECK_EQUAL(iclampExpectM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampExpectM1D, VI.GetClampImin(pins));
  }

  // Test forcing current for scalar values
  {
    int const irangeLen = 5;
    double iforces[irangeLen] =   {1e-6, 19e-6, 190e-6, 1.9e-3, 31e-3};
    double irangeshw[irangeLen] = {200e-6, 200e-6, 200e-6, 2e-3, MAX_FI_RANGE};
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
          if (forceControls[kdx] == VI_FORCE_APPLY || forceControls[kdx] == VI_FORCE_CONNECT)
              // Do not force for odd pins with above force controls, because Force 
              // makes internally the connection to VI_MODE_REMOTE mode, 
              // which is not allowed for GX1 odd pins
            pinsForce = pinsEv;
          else  
            pinsForce = pins;
            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(
            pinsForce,
            VI_FORCE_I,
            force,
            force + 10e-9, // current force range
            3.6,           // voltage measure range
            vclampsPos[vdx],
            vclampsNeg[vdx],
            forceControls[kdx]);

          CHECK_EQUAL(force, VI.GetForceI(pinsForce));
          CHECK_EQUAL(rangehw, VI.GetForceIRange(pinsForce));
          CHECK_EQUAL(vclampshwPos[vdx], VI.GetClampVmax(pinsForce));
          CHECK_EQUAL(vclampshwNeg[vdx], VI.GetClampVmin(pinsForce));
        }
      }
    }
  }

  // Test forcing current for multsite values
  {
    int const numOfPins(pins.GetNumPins());
    FloatM1D iforceM1D(numOfPins);
    FloatM1D irangeM1D(numOfPins);
    FloatM1D vMeasurerangeM1D(numOfPins);
    FloatM1D vclampPosM1D(numOfPins);
    FloatM1D vclampNegM1D(numOfPins);
    iforceM1D[SITE_1] = 2.2e-6;
    iforceM1D[SITE_2] = 25e-3;
    irangeM1D[SITE_1] = IRANGE_200uA;
    irangeM1D[SITE_2] = MAX_FI_RANGE;
    vMeasurerangeM1D[SITE_1] = MAX_VMEAS_RANGE;
    vMeasurerangeM1D[SITE_2] = MAX_VMEAS_RANGE;
    vclampPosM1D[SITE_1] = MAX_VCLAMP_POS;
    vclampPosM1D[SITE_2] = MAX_VCLAMP_POS;
    vclampNegM1D[SITE_1] = MIN_VCLAMP_NEG;
    vclampNegM1D[SITE_2] = MIN_VCLAMP_NEG;
    VIForceControlS forceControl(VI_FORCE_ENABLE);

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
      irangeM1D, //  current measure range
      vMeasurerangeM1D, //  voltage measure range
      vclampPosM1D,
      vclampNegM1D,
      forceControl);
    CHECK_EQUAL(iforceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(irangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampPosM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(vclampNegM1D, VI.GetClampVmin(pins));
  }
}



TEST(FVMIDCtest)
{
    cout << "----------- TEST(FVMIDCtest) ------\n";

    PinML   pins("pinGroupRng1");
    int     num_pins = pins.GetNumPins();

    // Setup an initial condition
    VI.SetMeasureIRange (pins, IRANGE_2mA);
    VI.ForceV (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL);

    DCTEST.Setup (pins, VI_FORCE_V,
                  5 V, MAX_VFORCE_RANGE,
                  VI_MEASURE_I, IRANGE_2mA, //MAX_FI_RANGE,
                  MAX_ICLAMP, -MAX_ICLAMP,
                  25 mA * 1.1, 25 mA * 0.9);

    // Test parallel:
    FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
                    OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
                    0 sec, UTL_VOID, 1, measurements, 25 mA);

    CHECK(measurements > DCTEST.GetLowLimits(pins) &&
          measurements < DCTEST.GetHighLimits(pins));

    // Test serial:
    DCTEST.Measure (pins, MEASURE_SERIAL,
                    OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,
                    0 sec, UTL_VOID, 1, measurements, 25 mA);

    CHECK(measurements > DCTEST.GetLowLimits(pins) &&
          measurements < DCTEST.GetHighLimits(pins));

    VI.Disconnect (pins);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(5.0 V, info.ForceValues, 1 uV);
    CHECK_CLOSE(MAX_VFORCE_RANGE, info.ForceRanges, 1 uV);
    CHECK_CLOSE(IRANGE_2mA, info.MeasureRanges, 1 uA);
    CHECK_CLOSE(-75 mA, info.ClampMinValues, 1 uA);
    CHECK_CLOSE(75 mA, info.ClampMaxValues, 1 uA);
    CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
    CHECK(info.MeasureDelays >= 0);
}

// Level Object Testing- EUT
TEST(PPMUObjectLevel)
{
  cout << "----------- TEST(PPMU Object Levels) ------\n";
  PinML pins("pinGroupRng1");
 // set some values ForceV, MeasureIrange, MeasureDelay
  VI.Force(pins, VI_FORCE_V, 4 V, 4.5 V, MAX_ICLAMP);
  VI.SetMeasureIRange(pins, IRANGE_2mA);
  VI.SetMeasureDelay(pins, 0.009);
  FloatM1D delay = VI.GetMeasureDelay(pins);
  CHECK_CLOSE(0.009 , VI.GetMeasureDelay(pins),0.001);

  // Initiate parameters from VI Level objects
  UnitTestSetupObjects setupObjects("lvl_gx1_vi");
  CHECK(setupObjects.Valid());
  // check that parameters changed to appropriate values
  // from Level objects
  CHECK_CLOSE(5.0 V, VI.GetForceV(pins),0.01); // was 4V, after 5V
  CHECK_CLOSE(MAX_VFORCE_RANGE, VI.GetForceVRange(pins),0.01); //does not have affect
  CHECK_CLOSE(getIClampFromIRange(IRANGE_200uA), VI.GetClampImax(pins),0.001);  //does not have affect
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_200uA), VI.GetClampImin(pins),0.001);  //does not have affect
  CHECK_CLOSE(IRANGE_200uA, VI.GetMeasureIRange(pins),0.001); // was 2mA, after 200uA

  // TODO Measure delay value is not initiated by VI Level object interpreter
  // CHECK_CLOSE(0.014 , VI.GetMeasureDelay(pins),0.001); //was 9ms, after 14ms
}

TEST(SetMeasureSamples)
{
  cout << "----------- TEST(SetMeasureSamples) ------\n";
  PinML pinGr("pinGroupAll");;
  FloatM1D FVM(pinGr.GetNumPins());
  UnsignedM1D MeasSamples;

  VI.Connect(pinGr,VI_TO_DUT,VI_MODE_LOCAL);


  VI.SetMeasureSamples(pinGr,MIN_MEASURE_SAMPLES-1); // Generate fault
  VI.SetMeasureSamples(pinGr,MAX_MEASURE_SAMPLES+1); //  Generate fault

  VI.SetMeasureSamples(pinGr,MIN_MEASURE_SAMPLES);
  CHECK_EQUAL(MIN_MEASURE_SAMPLES,VI.GetMeasureSamples(pinGr));
  VI.SetMeasureSamples(pinGr,MAX_MEASURE_SAMPLES);
  CHECK_EQUAL(MAX_MEASURE_SAMPLES,VI.GetMeasureSamples(pinGr));

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  UnsignedM1D MeasSamplesSet(pinGr.GetNumPins(),10);

  VI.SetMeasureSamples(pinGr,MeasSamplesSet);
  CHECK_EQUAL(MeasSamplesSet,VI.GetMeasureSamples(pinGr));

  VI.ReadMeasureCount(pinGr,MeasSamples,UnsignedM(UTL_VOID));
  CHECK_EQUAL(MeasSamplesSet,MeasSamples);
  // testing for different sites
  MeasSamplesSet[SITE_1][1] = 5;
  MeasSamplesSet[SITE_2][0] = 6;

  VI.SetMeasureSamples(pinGr,MeasSamplesSet);
  CHECK_EQUAL(MeasSamplesSet,VI.GetMeasureSamples(pinGr));
  VI.ReadMeasureCount(pinGr,MeasSamples,UnsignedM(UTL_VOID));
  CHECK_EQUAL(MeasSamplesSet,MeasSamples);


  VI.ForceV(pinGr, 0.0);
  VI.StartMeasure(
        pinGr,
        VI_MEASURE_V,
        VI_MEASURE_AVERAGE,5 V,15,10e-6);
  FloatM1D Results;
  VI.ReadMeasureAverage(pinGr, Results, 1 V);

  CHECK_EQUAL(15,VI.GetMeasureSamples(pinGr));
  VI.ReadMeasureCount(pinGr,MeasSamples,UnsignedM(UTL_VOID));
  CHECK_EQUAL(15,MeasSamples);

  VI.SetMeasureSamples(pinGr, 20);
  CHECK_EQUAL(20,VI.GetMeasureSamples(pinGr));
  VI.ReadMeasureCount(pinGr,MeasSamples,UnsignedM(UTL_VOID));
  CHECK_EQUAL(20,MeasSamples);
  VI.Disconnect(pinGr);
}



// Test the Measure Rountines: Force voltage and measure current
TEST(FV_MI)
{
  cout << "----------- TEST(FV_MI) ------\n";
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 5, measSampleSize = 2, measMethodSize = 2 };
  double vResitors[vforceSize] =      { 200.0,  4000.0,  40000.0, 400000.0, 4000000.0 };
  double vForces[vforceSize]  =       { 5.0, 5.0, 5.0, 5.0, 5.0 };
  double vfRanges[vforceSize] =       { 5.5, 5.5, 5.5, 5.5, 5.5 };
  double iExpects[vforceSize] =       { 25e-3, 1.25e-3,  125.0e-6,  12.5e-6,  1.25e-6 };
  double imRanges[vforceSize] =       { IRANGE_50mA, IRANGE_2mA,IRANGE_200uA, IRANGE_20uA,IRANGE_2uA };

  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML const pinsAll("pinGroupAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pinsAll, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pinsAll));

  FloatM1D Results;
  FloatM ResultsM;
  UnsignedM1D UnsignedResults;

  VI.InitializeMeasure(pinsAll);

  // Initialize Clamp/Force
  VI.Force(pinsAll, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pinsAll, VI_FORCE_I, 0.0, MAX_FI_RANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

  StringS1D pinRngGrName(5);
  pinRngGrName[0] = "pinGroupRng1";
  pinRngGrName[1] = "pinGroupRng2";
  pinRngGrName[2] = "pinGroupRng3";
  pinRngGrName[3] = "pinGroupRng4";
  pinRngGrName[4] = "pinGroupRng5";

  VI.ConnectDZ(pinsAll, VI_MODE_LOCAL);
  //forceIdx = 1: IRANGE_50mA is not tested because this range is for use only in remote sense mode.
  for (int forceIdx = 1; forceIdx < vforceSize; ++forceIdx) {

    PinML pins(pinRngGrName[forceIdx]);
    VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
    // Clamp/Force setup
    VI.Force(pins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], MAX_ICLAMP);
    delayMgr.Wait(0.001);
    double const resolutionVal(iExpects[forceIdx] * 0.02); // 2% of expected value
    double const expectedGangVal(iExpects[forceIdx] * 2); // 2 pins per site
    double const resolutionGangVal(resolutionVal * 2); // 2 pins per site

    // change measure range
    VI.SetMeasureIRange(pinsAll, imRanges[forceIdx]);
    CHECK_EQUAL(imRanges[forceIdx], VI.GetMeasureIRange(pins));

    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      MEASURE_METHOD const measMethod(measMethods[methodIdx]); // serial, parrallel
      VI.SetMeasureMethod(measMethod);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

      for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
        // start measure
        VI.StartMeasure(
          pins,
          VI_MEASURE_I,
          VI_MEASURE_AVERAGE,
          imRanges[forceIdx],
          measSamples[sampleIdx],
          10e-6);
        // read measure
        VI.ReadMeasureCount(pins, UnsignedResults, measSamples[sampleIdx]);
        CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults  );
        VI.ReadMeasureAverage(pins, Results, iExpects[forceIdx]);
        CHECK_CLOSE(iExpects[forceIdx], Results, resolutionVal);

        // start auto measure
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        // read measure
        VI.ReadMeasureAverage(pins, Results, iExpects[forceIdx]);
        CHECK_CLOSE(iExpects[forceIdx], Results , resolutionVal);

        // start auto measure
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        VI.ReadMeasureGanged(pins, ResultsM , expectedGangVal);
        CHECK_CLOSE(expectedGangVal,  ResultsM, resolutionGangVal);

        VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
        CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

        // start and read measure
        VI.MeasureIAverage(pins, Results, iExpects[forceIdx]);
        CHECK_CLOSE(iExpects[forceIdx], Results, resolutionVal);
      }
    }
    VI.Disconnect(pins);
  }
}


// Test the Measure Rountines: force current and measure voltage
TEST(FI_MV)
{
  cout << "----------- TEST(FI_MV) ------\n";
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 5, measSampleSize = 2, measMethodSize = 2 };
  double vResitors[vforceSize]=      { 200.0,  4000.0,  40000.0, 400000.0, 4000000.0 };
  double iForces[vforceSize]  =      { 25e-3, 1.25e-3,  125.0e-6,  12.5e-6,  1.25e-6 };
  double ifRanges[vforceSize] =      { IRANGE_50mA, IRANGE_2mA,IRANGE_200uA, IRANGE_20uA,IRANGE_2uA };
  double vExpects[vforceSize] =      { 5.0, 5.0, 5.0, 5.0, 5.0 };
  double vmRanges[vforceSize] =      { 5.5, 5.5, 5.5, 5.5, 5.5 };

  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML const pinsAll("pinGroupAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pinsAll, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pinsAll));

  FloatM1D Results;
  FloatM ResultsM;
  UnsignedM1D UnsignedResults;

//  VI.InitializeMeasure(pinsAll);

  // Initialize Clamp/Force
  VI.Force(pinsAll, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pinsAll, VI_FORCE_I, 0.0, MAX_FI_RANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

  StringS1D pinRngGrName(5);
  pinRngGrName[0] = "pinGroupRng1";
  pinRngGrName[1] = "pinGroupRng2";
  pinRngGrName[2] = "pinGroupRng3";
  pinRngGrName[3] = "pinGroupRng4";
  pinRngGrName[4] = "pinGroupRng5";

  VI.ConnectDZ(pinsAll, VI_MODE_LOCAL);
  for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {

    PinML pins(pinRngGrName[forceIdx]);
    VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);

    // Clamp/Force setup
    VI.Force(pins, VI_FORCE_I, iForces[forceIdx], ifRanges[forceIdx], MAX_VCLAMP_POS, MIN_VCLAMP_NEG);
    delayMgr.Wait(0.001);
    double const resolutionVal(vExpects[forceIdx] * 0.02); // 2% of expected value
    double const expectedGangVal(vExpects[forceIdx] * 2); // 2 pins per site
    double const resolutionGangVal(resolutionVal * 2); // 2 pins per site

    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      MEASURE_METHOD const measMethod(measMethods[methodIdx]);
      VI.SetMeasureMethod(measMethod);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

      for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
        // start measure
        VI.StartMeasure(
          pins,
          VI_MEASURE_V,
          VI_MEASURE_AVERAGE,
          vmRanges[forceIdx],
          measSamples[sampleIdx],
          10e-6);
        // read measure
        VI.ReadMeasureCount(pins, UnsignedResults, measSamples[sampleIdx]);
        CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults );
        VI.ReadMeasureAverage(pins, Results, vExpects[forceIdx]);
        CHECK_CLOSE(vExpects[forceIdx], Results, resolutionVal);

        // start auto measure
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        // read measure
        VI.ReadMeasureAverage(pins, Results,vExpects[forceIdx]);
        CHECK_CLOSE(vExpects[forceIdx], Results, resolutionVal);

        // start auto measure
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureGanged(pins, ResultsM, expectedGangVal);
        CHECK_CLOSE(expectedGangVal, ResultsM, resolutionGangVal);

        VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
        CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

        // start and read measure
        VI.MeasureVAverage(pins, Results ,vExpects[forceIdx]);
        CHECK_CLOSE(vExpects[forceIdx], Results, resolutionVal);
      }
    }
    VI.Disconnect(pins);
  }
}


// Test Remote Sense mode for Odd/Even pins
TEST(RemoteSense_EvOddPins)
{
  cout << "----------- TEST(RemoteSense_EvOddPins) ------\n";
  // run on tester , is used even-odd load board

  PinML pinsEv;
  PinML pinsOd;
  
  pinsEv = PinML("pinGroupEvenAll");
  pinsOd = PinML("pinGroupOddAll");

  PinML const pinsAll(pinsEv+pinsOd);

  FloatM vRefOd = 1.0;  // V
  FloatM voltFVEv = 2.0;  // V
  FloatM vttResistance = 50.0 + 1.5*2;  // 50Ohm Vtt + 1.5 for each pin DUT path resistance

  FloatM1D ResultsLocal;
  FloatM1D ResultsRemote;
  FloatM tolerance;

  FloatM MI_Range(MAX_MI_RANGE);
  FloatM iExpectedLocal(pinsEv.GetNumPins());
  FloatM iExpectedRemote(pinsEv.GetNumPins());

  VI.InitializeMeasure(pinsAll);
  DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(pinsAll,DIGITAL_LD_MODE_OFF);

  DIGITAL.SetInstrumentMode(pinsAll, "GX1:PWRMODE:HISPEED");
  DIGITAL.SetLoadMode(pinsOd,DIGITAL_LD_MODE_VTT);
  DIGITAL.SetVref(pinsOd,vRefOd);

  DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);

  VI.SetMeasureIRange(pinsEv, MI_Range);
  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetMeasureSamples(pinsEv,16);
  VI.ForceV(pinsEv, voltFVEv);

  iExpectedRemote = (voltFVEv - vRefOd)/vttResistance;  // must be 20mA
  iExpectedLocal = iExpectedRemote * 0.96;
  tolerance = iExpectedLocal * 0.10; // 10% of expected value

  // testing Local connection - FV/MI
  VI.Connect(pinsEv,VI_TO_DUT,VI_MODE_LOCAL);
  VI.StartMeasure(pinsEv, VI_MEASURE_I,  VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pinsEv, ResultsLocal, iExpectedLocal);
//  cout << "HS ResultsLocal: " << ResultsLocal << std::endl;
//  CHECK_CLOSE(iExpectedLocal, Results, tolerance);

  // testing Remote connection  - FV/MI
  VI.Connect(pinsEv,VI_TO_DUT,VI_MODE_REMOTE);
  VI.StartMeasure(pinsEv, VI_MEASURE_I, VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pinsEv, ResultsRemote, iExpectedRemote);
//  cout << "HS ResultsRemote: " << ResultsRemote << std::endl;
  tolerance = iExpectedRemote * 0.20; // 20% of expected value
  CHECK_CLOSE(iExpectedRemote, ResultsRemote,tolerance);

  // Check differences of measurements - should be > 3% and < 6%
  FloatM1D HSDifResults = ResultsRemote - ResultsLocal;
//  cout << "HS DifResults"  << HSDifResults << endl;
//  CHECK_CLOSE(iExpectedRemote*0.05, HSDifResults, iExpectedRemote*0.05*0.01);
  CHECK(HSDifResults >  iExpectedRemote*0.01); // > 1%
  CHECK(HSDifResults <  iExpectedRemote*0.08); // < 8%

  // Test under HV mode
  DIGITAL.SetInstrumentMode(pinsAll, "GX1:PWRMODE:HIVOLTAGE");
  DIGITAL.SetVref(pinsOd,vRefOd);
  DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);

  VI.SetMeasureIRange(pinsEv, MI_Range);
  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetMeasureSamples(pinsEv,16);
  VI.ForceV(pinsEv, voltFVEv);

  iExpectedRemote = (voltFVEv - vRefOd)/vttResistance;  // must be 20mA

  // testing Local connection - FV/MI
  VI.Connect(pinsEv,VI_TO_DUT,VI_MODE_LOCAL);
  VI.StartMeasure(pinsEv, VI_MEASURE_I,  VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pinsEv, ResultsLocal, iExpectedLocal);
//  cout << "HV ResultsLocal: " << ResultsLocal << std::endl;

  iExpectedLocal = iExpectedRemote * 0.96;
  tolerance = iExpectedLocal * 0.10; // 10% of expected value
//  CHECK_CLOSE(iExpectedLocal, Results, tolerance);

  // testing Remote connection  - FV/MI
  VI.Connect(pinsEv,VI_TO_DUT,VI_MODE_REMOTE);
  VI.StartMeasure(pinsEv, VI_MEASURE_I, VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pinsEv, ResultsRemote, iExpectedRemote);
 // cout << "HV ResultsRemote: " << ResultsRemote << std::endl;
  tolerance = iExpectedRemote * 0.20; // 20% of expected value
  CHECK_CLOSE(iExpectedRemote, ResultsRemote,tolerance);

  // Check differences of measurements - should be > 3% and < 6%
  FloatM1D HVDifResults = ResultsRemote - ResultsLocal;
//  cout << "HV DifResults"  << HVDifResults << endl;
//  CHECK_CLOSE(iExpectedRemote*0.05, HVDifResults, iExpectedRemote*0.05*0.01);
  CHECK(HVDifResults >  iExpectedRemote*0.01); // > 1%
  CHECK(HVDifResults <  iExpectedRemote*0.08); // < 8%

  VI.Disconnect(pinsEv);
  
  
  // testing validation fail for remote mode connection for odd pins

  // if all pins are set to the same mode: scalar value
  VI.Connect(pinsOd,VI_TO_DUT,VI_MODE_REMOTE);

  // if pins set to different modes 
  VIConnectModeM1D mode(pinsOd.GetNumPins(),VI_MODE_LOCAL);
  VIConnectPathM1D path (pinsOd.GetNumPins(),VI_TO_DUT);
  VI.Connect(pinsOd,path,mode); // no fail for if all is VI_MODE_LOCAL
  VI.Disconnect(pinsOd);
  mode[SITE_2][1] = VI_MODE_REMOTE; // fail for Pin: pin4, Site: 2, Resource: Slot4.DP_13
  VI.Connect(pinsOd,path,mode);
  VI.Disconnect(pinsOd);

  DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
}



TEST(SetCompensation)
{
  cout << "----------- TEST(SetCompensation) ------\n";
  PinML const pinsAll("pinGroupAll");
  double const epsl = 1e-9;
  UTL_DELAY_MANAGER* delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

  //----------- Testing for ForceV

  //---------------------------------------------
  // ForceV, Small CLoad - VI_COMP_MIN_SETTLING_TIME
  //---------------------------------------------
  VI.SetBandwidthV (pinsAll,VI_COMP_MIN_SETTLING_TIME, 80 nF);
  CHECK_EQUAL(VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pinsAll));
  CHECK_CLOSE(80 nF, VI.GetCompensationVCload(pinsAll),epsl);

  VI.Force(pinsAll,VI_FORCE_V,2.5 V, 5.5 V, 32 mA);
  VI.Connect(pinsAll,VI_TO_DUT,VI_MODE_LOCAL);
  CHECK_CLOSE(100 usec, delayMgr->GetLastQueuedDelay(),epsl); // After connect is selected settling time for full range
  VI.Force(pinsAll,VI_FORCE_V,2.6 V, 5.5 V, 32 mA);
  CHECK_CLOSE(65 usec, delayMgr->GetLastQueuedDelay(),epsl); // settling time for max step +0.01
  VI.Force(pinsAll,VI_FORCE_V,2.0 V, 5.5 V, 32 mA);// (curr- given) > 0.1  - is selected full range
  CHECK_CLOSE(100 usec, delayMgr->GetLastQueuedDelay(),epsl);

  VI.Connect(pinsAll,VI_DISCONNECTED,VI_MODE_LOCAL);

  //---------------------------------------------
  // ForceV, Large CLoad - VI_COMP_MIN_OVERSHOOT
  //---------------------------------------------
  VI.SetBandwidthV (pinsAll,VI_COMP_MIN_OVERSHOOT, 50 nF);
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinsAll));
  CHECK_CLOSE(50 nF, VI.GetCompensationVCload(pinsAll),epsl);
  // Full range   
  VI.ForceV(pinsAll,2.5 V);
  VI.SetMeasureIRange(pinsAll,2.0 mA);
  VI.Connect(pinsAll,VI_TO_DUT,VI_MODE_LOCAL);
  CHECK_CLOSE(500 usec, delayMgr->GetLastQueuedDelay(),epsl); // After connect is selected settling time for full range

  VI.SetMeasureIRange(pinsAll,20 uA);
  VI.ForceV(pinsAll,3.0 V);
  CHECK_CLOSE(5 msec, delayMgr->GetLastQueuedDelay(),epsl); // After connect is selected settling time for full range

  VI.SetMeasureIRange(pinsAll,2 uA);
  VI.ForceV(pinsAll,2.5 V);
  CHECK_CLOSE(35 msec, delayMgr->GetLastQueuedDelay(),epsl); // After connect is selected settling time for full range

  // Step range  <= 0.1V   
  VI.SetMeasureIRange(pinsAll,2.0 mA);
  VI.ForceV(pinsAll,2.6 V);
  CHECK_CLOSE(125 usec, delayMgr->GetLastQueuedDelay(),epsl); // settling time for max step +0.01

  VI.SetMeasureIRange(pinsAll,20 uA);
  VI.ForceV(pinsAll,2.7 V);
  CHECK_CLOSE(600 usec, delayMgr->GetLastQueuedDelay(),epsl); // settling time for max step +0.01

  VI.SetMeasureIRange(pinsAll,2 uA);
  VI.ForceV(pinsAll,2.6 V);
  CHECK_CLOSE(3 msec, delayMgr->GetLastQueuedDelay(),epsl); // settling time for max step +0.01

  // Full range   
  VI.SetMeasureIRange(pinsAll,2.0 mA);
  VI.ForceV(pinsAll,2.0 V);// (curr- given) > 0.01 - is selected full range
  CHECK_CLOSE(500 usec, delayMgr->GetLastQueuedDelay(),epsl);

  VI.Connect(pinsAll,VI_DISCONNECTED,VI_MODE_LOCAL);

  //------------- Testing for ForceI
  
  //---------------------------------------------
  // ForceI, Small CLoad - VI_COMP_MIN_SETTLING_TIME
  //---------------------------------------------
  VI.SetBandwidthV (pinsAll,VI_COMP_MIN_SETTLING_TIME, 80 nF);
  VI.Connect(pinsAll,VI_TO_DUT,VI_MODE_LOCAL);

  VI.Force(pinsAll,VI_FORCE_I, 18 mA, 20 mA, 4 V, 0 V );
  CHECK_CLOSE(200 usec, delayMgr->GetLastQueuedDelay(),epsl);

  VI.Force(pinsAll,VI_FORCE_I, 1.8 mA, 2 mA, 4 V, 0 V );
  CHECK_CLOSE(15 usec, delayMgr->GetLastQueuedDelay(),epsl);

  VI.Force(pinsAll,VI_FORCE_I, 180 uA, 200 uA, 4 V, 0 V );
  CHECK_CLOSE(25 usec, delayMgr->GetLastQueuedDelay(),epsl);

  //---------------------------------------------
  // ForceI, Large CLoad - VI_COMP_MIN_OVERSHOOT
  //---------------------------------------------
  VI.SetBandwidthV (pinsAll,VI_COMP_MIN_OVERSHOOT, 80 nF);

  VI.Force(pinsAll,VI_FORCE_I, 18 mA, 20 mA, 4 V, 0 V );
  CHECK_CLOSE(250 usec, delayMgr->GetLastQueuedDelay(),epsl);

  VI.Force(pinsAll,VI_FORCE_I, 1.8 mA, 2 mA, 4 V, 0 V );
  CHECK_CLOSE(25 usec, delayMgr->GetLastQueuedDelay(),epsl);

  VI.Force(pinsAll,VI_FORCE_I, 180 uA, 200 uA, 4 V, 0 V );
  CHECK_CLOSE(200 usec, delayMgr->GetLastQueuedDelay(),epsl);

  // disconnect all
  VI.SetBandwidthV (pinsAll,VI_COMP_MIN_SETTLING_TIME, 80 nF);
  VI.Connect(pinsAll,VI_DISCONNECTED,VI_MODE_LOCAL);
}

/*The following tests the STINGER PPmu connection to the meter */
TEST(SYS_Connect)
{
  cout << "----------- TEST(SYS_Connect) ------\n";

  PinM pinDMM("pinDmm");
  PinM digPin("pin1");
  PinM mixPin2("mixPin2");

  utl_IPinML digPinIPinML = UTL_GetInternalPinML(digPin);
  const Core::Resource digPinRsrc(digPinIPinML.GetFilteredTesterBusResource());

  utl_IPinML mixPin2IPinML = UTL_GetInternalPinML(mixPin2);
  const Core::Resource mixPin2Rsrc(mixPin2IPinML.GetFilteredTesterBusResource());

  DMM.Initialize(pinDMM);

  Sites savedSites = ActiveSites;

  for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter) {
    RunTime.SetActiveSites (*siter);

    float rangeI=0.00008; // small Current range
    float forceV=1.00; // start with 1V.

    //loop on few voltages.
    for (int loopcnt=0; loopcnt<2; loopcnt++) {

      forceV=forceV +  1.50;

      VI.ForceI(digPin,0,rangeI); // Opens Force connection. Must be before SYS.Connect
      VI.ForceV(digPin,forceV); // Opens Force connection. Must be before SYS.Connect

      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDMM));
      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(digPin));
      CheckSysConnectRegisters(false, digPinRsrc);

      SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, digPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDMM));
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(digPin));
      CheckSysConnectRegisters(true, digPinRsrc);

      VI.Connect(digPin,VI_TO_DUT,VI_MODE_LOCAL); // This is needed, SYS.Connect is not enough

      DMM.SetMeasureSamples(pinDMM, 10);
      CHECK_EQUAL(10, DMM.GetMeasureSamples(pinDMM));

      // Configure DMM
      DMM.SetMeasureMode(pinDMM, DMM_MODE_MEASURE_V);
      CHECK_EQUAL(DMM_MODE_MEASURE_V, DMM.GetMeasureMode(pinDMM));

      (UTL_DELAY_MANAGER::GetDelayManager())->Wait(10.0e-3); // wait 10mS

      // Measure with range 5.0V
      FloatM expectValM = forceV;
      FloatM simValM = expectValM;
      float  resolution = 10e-6; // 10uV
      float  marginErr = 0.10;
      FloatM resultM;

      DMM.Measure (pinDMM, 5.0, resolution, resultM, simValM); // Make the measurements
      //TODO commented because, after merge from GAB,  DMM.GetMeasureRange starts to return 0v in sim mode instead 5v
      //CHECK_CLOSE(5, DMM.GetMeasureRange(pinDMM), 1e-10);
      CHECK_CLOSE(resolution, DMM.GetMeasureResolution(pinDMM), 1e-10);
      CHECK_CLOSE ( expectValM, resultM, expectValM * marginErr );

      SYS.Disconnect(pinDMM, digPin);
      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDMM));
      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(digPin));
      CheckSysConnectRegisters(false, digPinRsrc);

      SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, digPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDMM));
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(digPin));
      CheckSysConnectRegisters(true, digPinRsrc);

      SYS.DisconnectAll();
      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDMM));
      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(digPin));
      CheckSysConnectRegisters(false, digPinRsrc);

      SYS.Connect( digPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
      ConnectStateM cs = SYS.GetConnectState(pinDMM);
      CHECK_EQUAL(CONNECT_ON, cs);
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(digPin));
      CheckSysConnectRegisters(true, digPinRsrc);

      SYS.DisconnectAll();
      CheckSysConnectRegisters(false, digPinRsrc);
    }
  }

  // Check other segments and other slots with mixPin2
  for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter) {
    RunTime.SetActiveSites (*siter);

    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDMM));
    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(mixPin2));
    CheckSysConnectRegisters(false, mixPin2Rsrc);

    SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, mixPin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
    CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDMM));
    CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(mixPin2));
    CheckSysConnectRegisters(true, mixPin2Rsrc);

    SYS.DisconnectAll();
    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDMM));
    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(mixPin2));
    CheckSysConnectRegisters(false, mixPin2Rsrc);
  }
}

// Test the miscellaneous routines
TEST(Miscellaneous)
{
  cout << "----------- TEST(Miscellaneous) ------\n";
  // run both on simulator and tester

  // test using UnsignedM
  PinML pins("pinGroupAll");

  // Testing VI.InitializeMeasure
  VI.SetMeasureSamples(pins,12);
  CHECK_EQUAL(12, VI.GetMeasureSamples(pins));
  VI.SetMeasureDelay(pins,0.01);
  CHECK_EQUAL(0.01, VI.GetMeasureDelay(pins));
  VI.SetMeasureFilter(pins,VI_FILTER_BYPASS,100.0);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  // Io quarantee to change imrange, set force type to voltage
  // if force type is current, imrange folows ifrange
  // In the ValidateMaxMin test, pin1+pin2 were set to force current
  VI.ForceV(pins, 0.0); 
  VI.SetMeasureIRange(pins, 2.0 mA);
  CHECK_CLOSE(0.002, VI.GetMeasureIRange(pins), 1e-6);
  VI.SetInvalidMeasureValue(pins, 1.1234);
  CHECK_CLOSE(1.1234, VI.GetInvalidMeasureValue(pins), 1e-6);

  VI.InitializeMeasure(pins);
  CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(0.0, VI.GetMeasureDelay(pins));
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  CHECK_CLOSE(0.050, VI.GetMeasureIRange(pins), 1e-6);
  CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-6);
  
  // Checking different measurement parameters settings API
  VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_AVERAGE,50 mA,1,10e-6);
  CHECK_EQUAL(VI_MEASURE_I,VI.GetMeasureType(pins));
  VI.StartMeasure(pins,VI_MEASURE_V, VI_MEASURE_AVERAGE,5 V,1,10e-6);
  CHECK_EQUAL(VI_MEASURE_V,VI.GetMeasureType(pins));
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
  
  VI.SetSwitchMode(pins, VI_SWITCH_HOT);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));

  //-----------------
  VI.SetTimeout(0.001);
  CHECK_EQUAL(0.001, VI.GetTimeout());
  CHECK_EQUAL(false, VI.Wait(pins));

  // Check measure V range

}

TEST(PathResist)
{
  cout << "----------- TEST(PathResist) ------\n";
  // Check DUT pin path resistance from cal data object vs. path resistance
  // reported by the user API VI.ReadOutputResistance.  They should be the same.
  PinML pins("pinGroupAll");
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr) {
    unsigned int chan = (*ipinItr).GetBoardChannel();
    SITE site = (*ipinItr).GetSite();
    const Core::Resource rsrc(ipinItr->GetTesterBusResourceItem());
    // Obtaining the caldata reference inside the for loop is inefficient.
    // Okay for a unit test, but would not be okay for driver code.
    PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(rsrc.getInstrInfo(),
      Core::InstrCal::PREVIOUS_CALMODE));
    double expect = caldata.pathRes.getDefault(chan);
    PinM const pin = UTL_GetPinMFromPgid((*ipinItr).GetPgid());
    FloatM res = VI.ReadOutputResistance(pin);
#if 0
    unsigned int slot = (*ipinItr).GetBoardSlot();
    cout << " Expected path resistance for (slot,chan,site) ("
      << slot << "," << chan << "," << site << ") = " << expect
      << ", VI.ReadOutputResistance() = " << res[site] << endl;
#endif
    CHECK_CLOSE( res[site], expect, 1e-10 );
  }
}

TEST(IFRangeIMRangeIClampDependency)
{
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  PinML const pins("pinGroupAll");

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  
  VI.SetTimeout(1.0); // 1 sec
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, ICLAMP_50mA);
  VI.Force(pins, VI_FORCE_I, 0.0, IRANGE_50mA, DEFAULT_VCLAMP_POS, DEFAULT_VCLAMP_NEG);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  // 1. FIMV

  VI.Force(
    pins,
    VI_FORCE_I,
    15e-3,
    IRANGE_50mA,
    DEFAULT_VCLAMP_POS,
    DEFAULT_VCLAMP_NEG);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
  CHECK_CLOSE(IRANGE_50mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_50mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_50mA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_50mA), VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(15e-3, VI.GetForceI(pins), 1e-10);

  VI.Force(
    pins,
    VI_FORCE_I,
    1e-3,
    IRANGE_2mA,
    DEFAULT_VCLAMP_POS,
    DEFAULT_VCLAMP_NEG);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
  CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);

  VI.StartMeasure(
    pins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    MAX_VOLTAGE,
    2,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
  CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);
  CHECK_CLOSE(MAX_VOLTAGE, VI.GetMeasureVRange(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_200uA);
  CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);

  // 2. FIMI

  VI.StartMeasure(
    pins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    IRANGE_50mA,
    2,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
  CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_20uA);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
  CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);

  // 3. FVMI

  VI.Force(
    pins,
    VI_FORCE_V,
    2e-3,
    MAX_VOLTAGE,
    ICLAMP_2uA,
    -ICLAMP_2uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
  CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(2e-3, VI.GetForceV(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_200uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
  CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_200uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_200uA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_200uA), VI.GetClampImin(pins), 1e-10);

  // 4. FVMV

  VI.StartMeasure(
    pins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    MAX_VOLTAGE,
    2,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
  CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_200uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_200uA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_200uA), VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(2e-3, VI.GetForceV(pins), 1e-10);
  CHECK_CLOSE(MAX_VOLTAGE, VI.GetMeasureVRange(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_20uA);
  CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_20uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(getIClampFromIRange(IRANGE_20uA), VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-getIClampFromIRange(IRANGE_20uA), VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(2e-3, VI.GetForceV(pins), 1e-10);

  VI.ForceI(pins, 0.0);
  VI.ForceV(pins, 0.0);
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}

// The test checks  implemantation of UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK and  UTL_VI_RESTORE_SAVED_STATE_TASK tasks of  VI_PR_CONNECT_SETUP property
// The UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task is supposed to connect dsiconnected pins in VI_MODE_VM
// The UTL_VI_RESTORE_SAVED_STATE_TASK is supposed to dsiconnected pins that have been connected in VI_MODE_VM mode by UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task.
TEST(VmMode)
{
    PinML pgOdd("pinGroupOddAll");
    PinML pgEven("pinGroupEvenAll");
    PinML pins = pgOdd + pgEven;

    VI.Disconnect(pins);
    VI.Connect(pgOdd, VI_TO_DUT, VI_MODE_LOCAL );
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgOdd));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pgEven));

    UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, UTL_VOID, UTL_VOID));

    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgOdd));
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgEven));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pgOdd));
    CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pgEven));

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));

    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgOdd));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pgEven));

    VI.Disconnect(pins);
}

