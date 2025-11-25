//-----------------------------------------------------------------------------
// dspDigmwLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the awgmw driver.
// Requires a tester with at least 1 multiwave board, in order to pass.
// The Test.uno file must be adjusted to match the multiwave board in the
// particular tester.
//
// This is a 2 site program.
// digPin1P and awgPin1P are channels 1P and 2P.
// digPin2P and awgPin2P are channels 3P and 4P.
// digPin1N and awgPin1N are channels 1N and 2N.
// digPin2N and awgPin2N are channels 3N and 4N.
// pinGroupP = pin1P+pin2P
// pinGroupN = pin1N+pin2N
// pinGroup1 = pin1P+pin1N
// pinGroup2 = pin2P+pin2N
// awgPinGroupP = awgPin1P+awgPin2P
// digPinGroupP = pinGroupP
// pinGroupPN = pin1P+pin1N+pin2P+pin2N
//
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"

using namespace std;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
#define BREAKPOINT(name) {\
  static char const BPName[] = name;\
  if (RunTime.BreakpointActive(BPName))\
    RunTime.Breakpoint(BPName, BPName);\
}

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true if on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  double convertRange(bool isHR, double range) {
    if (range < 0.0)
      range = -range;
    return (isHR) ?
      ((range <= 1.25) ? 1.25 : (range <= 2.5) ? 2.5 : (range <= 5.0) ? 5.0 : (range <= 10.0) ? 10.0 : range) :
      ((range <= 0.5) ? 0.5 : (range <=  1.0) ?  1.0 :  (range <=  3.33) ?3.33 : range);
  }

  // Tolerance must be unsigned value
  FloatM getTolerance(FloatM toleranceM /* make copy here */, double def) {
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
      FloatSRef tolerance(toleranceM[*str]);
      if      (tolerance <  0.0)
        tolerance = -tolerance;
      else if (tolerance == 0.0)
        tolerance = def;
    }
    return toleranceM;
  }
  // Multiwave DMD driver register dump helper to debug on tester
  // setenv DMD_DEBUG
  // dspDigmwEUT.ut |& tee awgmw<tester>.log
  // perl /u/dlam/bin/cleanmwlog.pl awgmw<tester>.log > awgmw<tester>c.log
  // view readable debug file awgmw<tester>c.log
  bool isDebug() {
    static bool debug = !!::getenv("DMD_DEBUG") || !!::getenv("MW_DEBUG");
    return debug;
  }
  bool isLoopback() {
    static bool loopback = !::getenv("MW_DEBUG_2DUT");
    return loopback;
  }

  bool isWaitHold() {
    static bool hold = !!::getenv("HOLD_DEBUG");
    return hold;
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

  bool PrepSyncTable(const char *Name) {
    bool ret = false;
    BaseSymbol *symb = TR_FindSymbol(Name);
    if (symb)
      ret = ((EVO_SyncReference *) symb)->Execute();
    return ret;
  }

  bool cmpStringS1Ds(const StringS1D& str1, const StringS1D& str2)
  {
	  int size = str1.GetSize();
	  if (size != str2.GetSize())
		  return false;

	  for (int i = 0; i < size; i++) {
		  if(!str2.AnyEqual(str1[i]))
			  return false;
	  }
	  return true;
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
  char const pinname[] = "pinGroupPN";
  char const IUname[] = "multiwave_dig";
  char const drivername[] = "digmw";

  PinML pins(pinname);
  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);  
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(Defaults)
{
  DumpDebug0("Defaults");
  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("pinGroupPN");
  CHECK(pins.Valid());

  for (int cnt = 3; --cnt;) {
    // Connect
    CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_DUT));
    CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_LOOPBACK));
    CHECK_EQUAL(DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_DUT));
    CHECK_EQUAL(DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_LOOPBACK));
    CHECK_EQUAL(DSP_DZ_LOCAL, DSP.GetConnectDZMode(pins));
    CHECK_EQUAL(DSP_RESOLUTION_HS, DSP.GetResolution(pins));
    CHECK_EQUAL(50.0, DSP.GetDUTImpedance(pins));
    CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));

    // Offset
    CHECK_EQUAL(DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins));

    // Sample Clock
    CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(pins));
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pins));

    // conversion
    CHECK_EQUAL(1, DSP.GetDecimationRatio(pins));

    // clock divider
    CHECK_EQUAL(1, DSP.GetPointClockDivider(pins));

    // Trigger
    CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL(DSP_TRIGGER_HIGH, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(DSP_TRIGGER_ANY_EDGE, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));

    // Miscellaneous
    CHECK_EQUAL(1.0, DSP.GetTimeout()); // TODO should be 0 but DMD def is 1.0?
    CHECK_EQUAL(false, DSP.GetMeasureInvertFlag(pins));
    CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(pins));

    // Waveform
    // no defaults for GetSampleRate, GetRange, GetBandRejectFilter, FilterFrequency
    // because UTL_VOID is returned if waveform is not prepared,
    // They will be checked at first prepared waveform in TEST(Waveform)
    // no defaults for GetPoints, Getfilter
    // because it only returns value from generic Waveform object, no properties involved

    // test again after sot
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  }

  // no need to test using single pin to test get default values
  // test using single pin performed when testing get apis
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  DumpDebug0("NoOp");
  // run on simulator only
  if (!isSim())
    return;

  PinML pins("pinGroupPN");

  // Connect
  DSP.SetConfiguration(pins, DSP_CONFIG_DIRECT);
  CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));
  DSP.SetConfiguration(pins, DSP_CONFIG_NULL);
  CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));

  // no Offset

  // Sample Clock
  DSP.SetClockSource(pins, DSP_CLOCK_INTERNAL);
  CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(pins));

  // no Interpolation

  // conversion
  CHECK_EQUAL(1, DSP.GetDecimationRatio(pins));

  // Sampling
  DSP.EnableLowPrecisionMode(pins);
  CHECK_EQUAL(false, DSP.GetLowPrecisionMode(pins));
  DSP.DisableLowPrecisionMode(pins);
  CHECK_EQUAL(false, DSP.GetLowPrecisionMode(pins));
  DSP.EnableLowSamplingMode(pins);
  CHECK_EQUAL(false, DSP.GetLowSamplingMode(pins));
  DSP.DisableLowSamplingMode(pins);
  CHECK_EQUAL(false, DSP.GetLowSamplingMode(pins));

  // Trigger
  DSP.SetTriggerDelay(pins, 1.0);
  CHECK_EQUAL(0.0, DSP.GetTriggerDelay(pins));

  // Miscellaneous
  DSP.SetFunction(pins, DSP_FUNCTION_DC);
  CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(pins));

  // Waveform
  DSP.DefineWaveform("arbi", pins);
  DSP.SetPoints("arbi", 1024);
  DSP.SetSampleRate("arbi", 1e6);
  DSP.SetRange("arbi", 0.0);
  DSP.SetFilter("arbi", DSP_FILTER_BANDPASS, 1.0);
  DSP.Select("arbi", pins);
  DSP.Prepare();
  CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetBandRejectFilter("arbi", pins));
  CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetFilter("arbi", pins));
  CHECK_EQUAL(DBL_MAX, DSP.GetFilterFrequency("arbi", pins));
  DSP.SetFilter("arbi", DSP_FILTER_NOISE, 1.0);
  DSP.Select("arbi", pins, 0, 1024);
  DSP.Prepare();
  CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetFilter("arbi", pins));
  CHECK_EQUAL(DBL_MAX, DSP.GetFilterFrequency("arbi", pins));
  // following has no effect in physical driver (only stored in wf)
  CHECK_EQUAL(1, DSP.GetSamplesPerPoint("arbi"));
  CHECK_EQUAL(DSP_MEASURE_AVERAGE, DSP.GetMeasureMode("arbi"));
  DSP.SetSamplesPerPoint("arbi", 5, DSP_MEASURE_SAMPLES);
  CHECK_EQUAL(5, DSP.GetSamplesPerPoint("arbi"));

  // Execution
  // DSP.Select(Waveform, PinML, Offset, Points); noop tested above
  DSP.DeleteAllWaveforms();
}

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
  DumpDebug0("Constraints");
  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("pinGroupPN");
  FloatS1D fmin, fmax;

  // TODO no constraints test for enums?
  // TODO use constants from .h

  // Connect
  DSP.GetConstraints(pins, DSP_CONSTR_DUT_IMPEDANCE, fmax, fmin);
  CHECK_EQUAL(    0.0, fmin);
  CHECK_EQUAL(DBL_MAX, fmax);

  // Sample Clock: none
  // Miscellaneous: none

  // constraints below depend on the current resolution
  // no direct constraints for points (constraints in Prepare validate)
  DSP.SetResolution(pins, DSP_RESOLUTION_HR); // revert to default resolution
  DSP.GetConstraints(pins, DSP_CONSTR_SAMPLE_RATE, fmax, fmin);
  CHECK_EQUAL( 48e3, fmin);
  CHECK_EQUAL(2.5e6, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_RANGE, fmax, fmin);
  CHECK_EQUAL(-10.0, fmin);
  CHECK_EQUAL( 10.0, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_FILTER_FREQUENCY, fmax, fmin);
  CHECK_EQUAL(    0, fmin);
  CHECK_EQUAL(DBL_MAX, fmax);

  DSP.SetResolution(pins, DSP_RESOLUTION_HS);
  DSP.GetConstraints(pins, DSP_CONSTR_SAMPLE_RATE, fmax, fmin);
  CHECK_EQUAL(  1e6, fmin);
  CHECK_EQUAL(130e6, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_RANGE, fmax, fmin);
  CHECK_EQUAL(-3.3, fmin);
  CHECK_EQUAL( 3.3, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_FILTER_FREQUENCY, fmax, fmin);
  CHECK_EQUAL(   0, fmin);
  CHECK_EQUAL(DBL_MAX, fmax);
}

// Negative tests of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   dspDigmwEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTestsConnect)
{
  DumpDebug0("NegativeTestsConnect");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  enum { DSPPathSize = 5 };
  DSP_CONNECT_PATH paths[DSPPathSize] = {DSP_TO_ABUS, DSP_TO_COAX1, DSP_TO_COAX2, DSP_TO_COAX3, DSP_ABUS_TO_DUT};
  for (int pdx = 0; pdx < DSPPathSize; ++pdx) {
    DSP.Connect(pins, paths[pdx], DSP_MODE_SE);
    ConnectStateM1D st = DSP.GetConnectState(pins, paths[pdx]);
    CHECK(st == (int)UTL_VOID_VALUE);
    DSPConnectModeM1D md = DSP.GetConnectMode(pins, paths[pdx]);
    CHECK(md == (int)UTL_VOID_VALUE);
  }
  DSP.SetResolution(pins, DSP_RESOLUTION_HR);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE_REMOTE);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE_SHORTED);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF_SHORTED);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF_AC);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);
  ConnectMethodS method(CONNECT_ADD);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE, method);
  DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_DIFF_AC);
  DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_SE_REMOTE);
  DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_SE_SHORTED);
  DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE);
  DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_DIFF_SHORTED);
  DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_DIFF_AC);
  DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_PSEUDO_DIFF);
  DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_SE, method);
  DSP.SetResolution(pins, DSP_RESOLUTION_HS);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE_REMOTE);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
}

TEST(NegativeTestsOffsetGain)
{
  DumpDebug0("NegativeTestsOffsetGain");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  DSP.SetOffsetMode(pins, DSP_OFFSET_DUT);
  DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL);
  DSP.SetCommonModeOffset(pins, 0.0);
  FloatM1D cmo = DSP.GetCommonModeOffset(pins);
  CHECK(cmo == UTL_VOID_VALUE);
  DSP.SetGain(pins, 0.0);
  FloatM1D gain = DSP.GetGain(pins, DSP_ANALOG_GAIN);
  CHECK(gain == UTL_VOID_VALUE);
  gain = DSP.GetGain(pins, DSP_DIGITAL_GAIN);
  CHECK(gain == UTL_VOID_VALUE);
}

TEST(NegativeTestsSampleClock)
{
  DumpDebug0("NegativeTestsSampleClock");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");
  CHECK(PrepSyncTable("SyncTable1"));

  DSP.SetClockSource(pins, DSP_CLOCK_DUT);
  DSP.SetClockSource(pins, DSP_CLOCK_EXTERNAL);
  DSP.SetClockSource(pins, DSP_CLOCK_SYNCBUS);
  DSP.SetClockSource(pins, DSP_CLOCK_AWG);
  DSP.SetClockSourceSyncRef(pins, "mySyncRef");
  StringS sref = DSP.GetClockSourceSyncRef(pins);
  CHECK(sref == "");
}

// This syntax no longer exists in DSP.  See CLOCK.Set()
//
// TEST(NegativeTestsOutputClock)
// {
//   DumpDebug0("NegativeTestsOutputClock");
//   // run on simulator EUT only
//   if (!isSim() || SYS.GetProgramFileName().Length() != 0)
//     return;

//   PinML pins("pinGroupPN");

//   DSP.SetOutputClock(pins, DSP_CLOCK_MODE_OFF, UTL_VOID);
//   DSP.SetOutputClock(pins, DSP_CLOCK_MODE_SINE, UTL_VOID);
//   DSP.SetOutputClock(pins, DSP_CLOCK_MODE_SQUARE, UTL_VOID);
//   DSP.GetOutputClockMode(pins);
//   DSP.GetOutputClockFrequency(pins);
// }

TEST(NegativeTestsInterpolation)
{
  DumpDebug0("NegativeTestsInterpolation");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

///////  DSP.SetInterpolationRatio(pins, 0);
  UnsignedM1D ir = DSP.GetInterpolationRatio(pins);
  CHECK(ir == (unsigned)UTL_VOID_VALUE);
  DSP.EnableInterpolationMode(pins);
  DSP.DisableInterpolationMode(pins);
  BoolM1D imod = DSP.GetInterpolationMode(pins);
  CHECK(imod == (int)UTL_VOID_VALUE);
}

TEST(NegativeTestsConversion)
{
  DumpDebug0("NegativeTestsConversion");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  DSP.EnableUpconversionMode(pins, 0.0, DSP_Q_NORMAL);
  DSP.DisableUpconversionMode(pins);
  BoolM1D ucmod = DSP.GetUpconversionMode(pins);
  CHECK(ucmod == (int)UTL_VOID_VALUE);
  DSPQInversionM1D qinv = DSP.GetQInversion(pins);
  CHECK(qinv == (int)UTL_VOID_VALUE);
  DSP.EnableDownconversionMode(pins, 0.0, 0.0);
  DSP.DisableDownconversionMode(pins);
  BoolM1D dcmod = DSP.GetDownconversionMode(pins);
  CHECK(dcmod == (int)UTL_VOID_VALUE);
  FloatM1D carr = DSP.GetCarrier(pins);
  CHECK(carr == UTL_VOID_VALUE);
  FloatM1D lo = DSP.GetLOFrequency(pins); // issues 2 exceptions: Carrier and IF
  CHECK(lo == 0);
  FloatM1D iffreq = DSP.GetIF(pins);
  CHECK(iffreq == UTL_VOID_VALUE);
}

TEST(NegativeTestsSampling)
{
  DumpDebug0("NegativeTestsSampling");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");
}

TEST(NegativeTestsTrigger)
{
  DumpDebug0("NegativeTestsTrigger");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");
  CHECK(PrepSyncTable("SyncTable1"));

  enum { DSPTriggerTypeSize = 5, DSPTriggerEventSize = 5 };
  for (int tdx = 0; tdx < DSPTriggerTypeSize; ++tdx) {
    DSP_TRIGGER_TYPE type = static_cast<DSP_TRIGGER_TYPE>(tdx);
    if (type == DSP_TRIGGER_STEP)//SPR129165 
      continue;//SPR129165 

    DSP.ConnectTrigger(pins, type, 0, 0.0);
    // TBD: temporary comment out until SPR138884
    DSP.ConnectTrigger(pins, type, "invalidSyncRef", DSP_TRIGGER_ANY_EDGE); // thrown from generic

    if (type == DSP_TRIGGER_STEP) {
      DSP.ConnectTrigger(pins, type, "mySyncRef", DSP_TRIGGER_HIGH);
      DSP.ConnectTrigger(pins, type, "mySyncRef", DSP_TRIGGER_LOW);
      DSP.ConnectDUTTrigger(pins, type, DSP_TRIGGER_HIGH);
      DSP.ConnectDUTTrigger(pins, type, DSP_TRIGGER_LOW);
    }
    if (type != DSP_TRIGGER_START && type != DSP_TRIGGER_STEP) {
      for (int edx = 0; edx < DSPTriggerEventSize; ++edx) {
        DSP_TRIGGER_EVENT event = static_cast<DSP_TRIGGER_EVENT>(edx);
        DSP.ConnectTrigger(pins, type, "mySyncRef", event);
      }
      ConnectStateM1D cst = DSP.GetTriggerConnectState(pins, type);
      CHECK(cst == (int)UTL_VOID_VALUE);
      DSPTriggerSourceM1D tsrc = DSP.GetTriggerSource(pins, type);
      CHECK(tsrc == (int)UTL_VOID_VALUE);
      DSPTriggerEventM1D tev = DSP.GetTriggerEvent(pins, type);
      CHECK(tev == (int)UTL_VOID_VALUE);
      StringM1D sref = DSP.GetTriggerSyncRef(pins, type);
      CHECK(sref == "");

      DSP.DisconnectTrigger(pins, type);
    }
  }

  DSP.SetTriggerDelay(pins, 0.0);
  DSP.GetTriggerDelay(pins);
  DSP.GenerateInternalTriggers(pins);
}

TEST(NegativeTestsMiscellaneous)
{
  DumpDebug0("NegativeTestsMiscellaneous");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  enum { DSPSequencerFlagSize = 9 };
  for (int sdx = 0; sdx < DSPSequencerFlagSize; ++sdx) {
    DSP_SEQUENCER_FLAG seq = static_cast<DSP_SEQUENCER_FLAG>(sdx);
    DSP.SetSequencerFlag(pins, seq, UTL_VOID);
    DSP.WaitForSequencerFlag(pins, seq, UTL_VOID); // issues 2 exceptions: Wait and Flag
  }
  DSP.ReadSequencerFlag(pins, UTL_VOID);
  DSP.ReadAllSequencerFlags(pins);
  DSP.SetStaticDCOutput(pins, 0.0);
}

/*TEST(NegativeTestsWaveform)
{
  DumpDebug0("NegativeTestsWaveform");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  //DSP.DefineSequence("noSequence"); // no exception thrown
  //DSPSequenceSetupStruct settings;
  //settings.WaveformName = "arbiComplex";
  //DSP.AddWavelet("noSequence", settings); // no exception thrown
  //DSP.GetWaveletCount("noSequence"); // no exception thrown
  //DSP.GetWaveletSettings("noSequence", 0); // no exception thrown
  //DSP.DeleteSequence("noSequence"); // no exception thrown
  //DSP.DeleteAllSequences(); // no exception thrown
  //DSP.GetSequenceNames(pins[0]); // no exception thrown

  // following never throw exception, except for generic no waveform found
  //DSP.SetSamplesPerPoint(wavename, 0, DSP_MEASURE_SAMPLES);
}*/

TEST(NegativeTestsWaveformArbiComplex)
{
  DumpDebug0("NegativeTestsWaveformArbiComplex");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");
  FloatM1D samples(1024, 0.0);

  DSP.DefineComplexWaveform("arbiComplex", pins); // no exception thrown
  DSP.LoadWaveform("arbiComplex"); // exception thrown here
  DSP.LoadWaveform("arbiComplex", BoolS(false)); // exception thrown here
  DSP.LoadWaveform("arbiComplex", samples); // exception thrown here
  DSP.LoadWaveform("arbiComplex", samples, false); // exception thrown here
  DSP.Select("arbiComplex", pins); // no exception thrown
  DSP.Prepare(); // not real arbi exception thrown here
  DSP.DeleteAllWaveforms();
}

/*TEST(NegativeTestsWaveformNullSine)
{
  DumpDebug0("NegativeTestsWaveformNullSine");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  //DSP.DefineNullSineWaveform("sineNull1", pins, 0.0); // not in generic dsp
  //DSP.Select("sineNull1", pins);
  //DSP.Prepare();
  //DSP.DefineNullSineWaveform("sineNull2", pins, 0.0, 0); // not in generic dsp
  //DSP.Select("sineNull2", pins);
  //DSP.Prepare();
  //DSP.DeleteAllWaveforms();
}*/

TEST(NegativeTestsWaveformSine)
{
  DumpDebug0("NegativeTestsWaveformSine");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");
  FloatM1D samples(1024, 0.0);

  DSP.SetResolution(pins, DSP_RESOLUTION_HR);
  DSP.DefineSineWaveform("sinehr", pins, 100.0, 0.3, -1.0, 100.0, 1024);
  DSP.LoadWaveform("sinehr"); // exception thrown here
  DSP.LoadWaveform("sinehr", BoolS(false)); // exception thrown here
  DSP.LoadWaveform("sinehr", samples); // exception thrown here
  DSP.LoadWaveform("sinehr", samples, false); // exception thrown here
  DSP.Select("sinehr", pins);
  DSP.Prepare(); // not real arbi exception thrown here
  // retest with other resolution
  DSP.SetResolution(pins, DSP_RESOLUTION_HS);
  DSP.DefineSineWaveform("sinehs", pins, 100.0, 0.3, -1.0, 100.0, 1024);
  DSP.LoadWaveform("sinehs"); // exception thrown here
  DSP.Select("sinehs", pins);
  DSP.Prepare(); // not real arbi exception thrown here
  DSP.DeleteAllWaveforms();
}

TEST(NegativeTestsWaveformRamp)
{
  DumpDebug0("NegativeTestsWaveformRamp");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");
  FloatM1D samples(1024, 0.0);

  DSP.DefineRampWaveform("ramp", pins, -103.5, 100.25, (1 << 21) + 1);
  DSP.LoadWaveform("ramp"); // exception thrown here
  DSP.LoadWaveform("ramp", BoolS(false)); // exception thrown here
  DSP.LoadWaveform("ramp", samples); // exception thrown here
  DSP.LoadWaveform("ramp", samples, false); // exception thrown here
  DSP.Select("ramp", pins);
  DSP.Prepare(); // not real arbi exception thrown here
  DSP.DeleteAllWaveforms();
}

TEST(NegativeTestsWaveformTriangle)
{
  DumpDebug0("NegativeTestsWaveformTriangle");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");
  FloatM1D samples(1024, 0.0);

  DSP.DefineTriangleWaveform("triangle", pins, -103.5, 100.25, 10);
  DSP.LoadWaveform("triangle"); // exception thrown here
  DSP.LoadWaveform("triangle", BoolS(false)); // exception thrown here
  DSP.LoadWaveform("triangle", samples); // exception thrown here
  DSP.LoadWaveform("triangle", samples, false); // exception thrown here
  DSP.Select("triangle", pins);
  DSP.Prepare(); // not real arbi exception thrown here
  DSP.DeleteAllWaveforms();
}

TEST(NegativeTestsWaveformArbi)
{
  DumpDebug0("NegativeTestsWaveformArbi");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");
  FloatM1D samples(1024, 0.0);

  DSP.DefineWaveform("arbi", pins);
  DSP.LoadWaveform("arbi"); // exception thrown here
  DSP.LoadWaveform("arbi", BoolS(false)); // exception thrown here
  DSP.LoadWaveform("arbi", samples); // exception thrown here
  DSP.LoadWaveform("arbi", samples, false); // exception thrown here
  DSP.SetPoints("arbi", (1 << 21) + 2);
  DSP.SetRange("arbi", 100.0);
  DSP.SetSampleRate("arbi", 100e9);
  DSP.SetFilter("arbi", DSP_FILTER_BAND_REJECT, -1.0);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // invalid points, samplerate, filter type, filter freq, range
  DSP.SetPoints("arbi", 1024);
  DSP.SetRange("arbi", 2.5);
  DSP.SetFilter("arbi", DSP_FILTER_LOW_PASS, 1e6);
  FloatM noLcmRates(100e6);
  noLcmRates[SITE_2] /= 3;
  DSP.SetSampleRate("arbi", noLcmRates);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // no common dds clock for dig samplerates
  DSP.SetSampleRate("arbi", 100e6);
  DSP.SetUTPAveraging("arbi", 4096);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // invalid points
  DSP.SetUTPAveraging("arbi", 1);
  DSP.SetBandRejectFilter("arbi", DSP_FILTER_BAND_REJECT);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // Rand Reject cannot be used with High Speed
  DSP.SetBandRejectFilter("arbi", DSP_FILTER_BYPASS);

  // check common dds for awg and dig sample rates
  DSP.DefineRampWaveform("awgramp", "awgPinGroupP", 0.0, 1.0, 2);
  DSP.SetSampleRate("awgramp", 100e6 / 3);
  DSP.SetRange("awgramp", 1.0);
  DSP.LoadWaveform("awgramp");
  DSP.Select("awgramp", "awgPinGroupP");
  DSP.Select("arbi", pins);
  DSP.Prepare(); // no common dds clock for awg and dig samplerates
  DSP.DeleteWaveform("awgramp");

  enum { BRFilterSize = 3};
  DSP_FILTER_TYPE BRFilter[BRFilterSize] = {DSP_FILTER_LOW_PASS, DSP_FILTER_BANDPASS, DSP_FILTER_NOISE};
  for (int idx = 0; idx < BRFilterSize; ++idx) {
    DSP.SetBandRejectFilter("arbi", BRFilter[idx]);
    DSP.Select("arbi", pins);
    DSP.Prepare(); // band reject filter exception thrown here
  }
  DSP.SetBandRejectFilter("arbi", DSP_FILTER_BYPASS);

  {
    FloatM1D data(1,1);
    DSP.ReadWaveform("noWave", "digPin1P", data, FloatM1D(UTL_VOID)); // no waveform
    DSP.ReadWaveform("arbi", "digPin1P", 1000, 25, data, UTL_VOID); // invalid offset+count uninitialized data
    FloatM1D dataGood(1024); //data.Resize(1024); cannot use bcoz bug
    DSP.ReadWaveform("arbi", "digPin1P", 0, 1026, dataGood, UTL_VOID); // 2 invalid count initialized data
    DSP.ReadWaveform("arbi", "digPin1P", 1000, 25, dataGood, UTL_VOID); // 2 invalid offest+count initialized data
    FloatM1D dataTooSmall(500); //data.Resize(500); cannot use bcoz bug
    DSP.ReadWaveform("arbi", "digPin1P", dataTooSmall, FloatM1D(UTL_VOID)); // 2 invalid data size
  }
  {
    int const numPins(pins.GetNumPins());
    FloatM2D data(numPins,1);
    DSP.ReadWaveform("noWave", pins, data, FloatM1D(UTL_VOID)); // no waveform
    DSP.ReadWaveform("arbi", pins, UnsignedM1D(numPins, 1000), UnsignedM1D(numPins, 25), data, FloatM2D(UTL_VOID)); // 2 invalid offset+count uninitialized data
    FloatM2D dataGood(numPins, 1024); //data.Resize(numPins, 1024); cannot use bcoz bug
    DSP.ReadWaveform("arbi", pins, UnsignedM1D(numPins, 0), UnsignedM1D(numPins, 1026), dataGood, FloatM2D(UTL_VOID)); // 8 invalid count initialized data
    DSP.ReadWaveform("arbi", pins, UnsignedM1D(numPins, 1000), UnsignedM1D(numPins, 25), dataGood, FloatM2D(UTL_VOID)); // 8 invalid offest+count initialized data
    FloatM2D dataTooSmall(numPins, 500); //data.Resize(numPins, 500); cannot use bcoz bug
    DSP.ReadWaveform("arbi", pins, dataTooSmall, FloatM1D(UTL_VOID)); // 8 invalid data size
  }
  {
    DSP.DefineSequence("seq2", pins);
    FloatM2D data2(pins.GetNumPins(), 100, 1.23);
    FloatM2D sim_data2(pins.GetNumPins(), 100, 1.23);
    DSP.ReadWaveform("seq2", pins, data2, sim_data2);
    DSP.DeleteSequence("seq2");
  }
  DSP.SetPoints("arbi", 9);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // invalid odd points in HS
  // retest with other resolution
  DSP.SetResolution(pins, DSP_RESOLUTION_HR);
  DSP.SetPoints("arbi", (1 << 20) + 1);
  DSP.SetRange("arbi", 100.0);
  DSP.SetFilter("arbi", DSP_FILTER_BAND_REJECT, -1.0);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // invalid points, samplerate, filter type, filter freq, range
  DSP.SetPoints("arbi", 1025);
  DSP.SetUTPAveraging("arbi", 1024);
  DSP.SetSampleRate("arbi", 1e6);
  DSP.SetRange("arbi", 1.0);
  DSP.SetFilter("arbi", DSP_FILTER_BYPASS, 0.0);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // invalid points
  DSP.SetResolution(pins, DSP_RESOLUTION_HS);
  DSP.DeleteAllWaveforms();
}

TEST(NegativeTestsExecution)
{
  DumpDebug0("NegativeTestsExecution");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  DSP.Prepare(); // no wf selected
  DSP.Start(pins); // no wf
  DSP.DefineWaveform("capture", pins);
  DSP.SetSampleRate("capture", 1e6);
  DSP.SetPoints("capture", 1024);
  DSP.SetRange("capture", 1.0);
  DSP.Select("capture", pins);
  DSP.Start(pins); // no wf prepared
  DSP.ReadOverrangeFlag(pins);
}

TEST(NegativeTestsMarker)
{
  DumpDebug0("NegativeTestsMarker");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  enum { DSPMarkerSize = 3 };
  DSP.DefineRampWaveform("ramp", pins, -103.5, 100.25, 2048);
  for (int mdx = 0; mdx < DSPMarkerSize; ++mdx) {
    DSP_MARKER marker = static_cast<DSP_MARKER>(mdx);
    DSP.EnableMarker(pins, marker);
    DSP.DisableMarker(pins, marker);
    BoolM1D mst = DSP.GetMarkerState(pins, marker); // issues 2 exceptions: marker and state
    CHECK(mst == (int)UTL_VOID_VALUE);
    DSP.LoadMarkers("ramp", pins, marker, UTL_VOID);
    UnsignedM2D data;
    DSP.ReadMarkers("ramp", pins, marker, data, UTL_VOID); // issues 2 exceptions: marker and data
  }
  DSP.DeleteAllWaveforms();
}

// Below are test blocks categorized as in the syntax document
// Test the Connect routines
TEST(Connect)
{
  DumpDebug0("Connect");
  // run both on simulator and tester

  // test using pinlist
  PinML pins("pinGroupPN"), pinsP("pinGroupP");
  int const numPins(pins.GetNumPins()), numPinsP(pinsP.GetNumPins());

  DumpDebug1ML("Connect");
  // have to test connect before disconnect, because of cached defaults
  enum { DSPResolutionSize = 2, DSPConnectPathSize = 2, DSPConnectModeSize = 2, DSPConnectDzSize = 2, DSPConnectImpSize = 4 };
  DSP_RESOLUTION ress[DSPResolutionSize] = { DSP_RESOLUTION_HR, DSP_RESOLUTION_HS };
  DSP_CONNECT_PATH paths[DSPConnectPathSize] = { DSP_TO_DUT, DSP_LOOPBACK };
  DSP_CONNECT_MODE modes[DSPConnectModeSize] = { DSP_MODE_SE, DSP_MODE_DIFF };

  for (int rdx = 0; rdx < DSPResolutionSize; ++rdx) {
    // test DSP.SetResolution(PinML, resolution)
    DSP.SetResolution(pins, ress[rdx]);
    CHECK_EQUAL(ress[rdx], DSP.GetResolution(pins));

    for (int pdx = 0; pdx < DSPConnectPathSize; ++pdx)
      for (int mdx = 0; mdx < DSPConnectModeSize; ++mdx) {
        // test DSP.Connect(PinML, path, mode)
        // test DSP.Connect(PinML, path, mode, method), called by previous
        DSP.Connect(pins, paths[pdx], modes[mdx]);
        CHECK_EQUAL(CONNECT_ON, DSP.GetConnectState(pins, paths[pdx]));
        CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, paths[(pdx + 1) % 2]));
        CHECK_EQUAL(modes[mdx], DSP.GetConnectMode(pins, paths[pdx]));
        //CHECK_EQUAL(DSP_MODE_SE, DSP.GetConnectMode(pins, paths[(pdx + 1) % 2]));
      }

    // test DSP.Disconnect(PinML, path)
    DumpDebug1ML("Disconnect");
    // need to test modes?
    DSP.Disconnect(pins, DSP_TO_DUT);
    CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_DUT));
    DSP.Disconnect(pins, DSP_LOOPBACK);
    CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_LOOPBACK));

    // test using single pin
    /*int idx = 0;
    for (PinMLIter pItr = pinsP.Begin(); !pItr.End(); ++pItr, ++idx) {
      PinM pin(*pItr);*/
    for (int idx = 0; idx < numPinsP; ++idx) {
      PinM pin(pinsP[idx]);
      DumpDebug1M("Connect", pin);
      for (int pdx = 0; pdx < DSPConnectPathSize; ++pdx)
        for (int mdx = 0; mdx < DSPConnectModeSize; ++mdx) {
          // test DSP.Connect(PinM, path, mode)
          // test DSP.Connect(PinML, path, mode, method), called by previous
          DSP.Connect(pin, paths[pdx], modes[mdx]);
          ConnectStateM1D state(numPinsP, CONNECT_OFF);
          DSPConnectModeM1D mode(numPinsP, DSP_MODE_SE);
          state[SITE_1][idx] = CONNECT_ON;
          state[SITE_2][idx] = CONNECT_ON;
          mode[SITE_1][idx] = modes[mdx];
          mode[SITE_2][idx] = modes[mdx];
          CHECK_EQUAL(state, DSP.GetConnectState(pinsP, paths[pdx]));
          CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pinsP, paths[(pdx + 1) % 2]));
          CHECK_EQUAL(mode, DSP.GetConnectMode(pinsP, paths[pdx]));
          //CHECK_EQUAL(DSP_MODE_SE, DSP.GetConnectMode(pinsP, paths[(pdx + 1) % 2]));

          // test by site ?
        }

      // test DSP.Disconnect(PinML, path) to restore the pin's setup to default
      DumpDebug1M("Disconnect", pin);
      DSP.Disconnect(pin, DSP_TO_DUT);
      CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pin, DSP_TO_DUT));
      DSP.Disconnect(pin, DSP_LOOPBACK);
      CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pin, DSP_LOOPBACK));
    }
  }

  DumpDebug1ML("ConnectDZ");
  DSP_CONNECT_DZ_MODE dzs[DSPConnectDzSize] = { DSP_DZ_REMOTE, DSP_DZ_LOCAL };
  for (int mdx = 0; mdx < DSPConnectDzSize; ++mdx) {
    // test DSP.ConnectDZ(PinML, mode)
    DSP.ConnectDZ(pins, dzs[mdx]);
    CHECK_EQUAL(dzs[mdx], DSP.GetConnectDZMode(pins));
  }

  DumpDebug1ML("DUTImpedance");
  double imps[DSPConnectImpSize] = { 100.0, 500.0, 50.0, 1.0 };
  for (int mdx = 0; mdx < DSPConnectImpSize; ++mdx) {
    // test DSP.SetDUTImpedance(PinML, impedance)
    // test DSP.GetDUTImpedance(PinML)
    DSP.SetDUTImpedance(pins, imps[mdx]);
    CHECK_EQUAL((imps[mdx] != 50.0 && imps[mdx] != 100.0) ? DBL_MAX : imps[mdx], DSP.GetDUTImpedance(pins));
  }
  
  // test multisite
  FloatM1D impM1D(numPins, DBL_MAX);
  impM1D[SITE_1][0] = 100.0; // 1P 
  impM1D[SITE_1][1] = 100.0; // 1N
  impM1D[SITE_1][2] = 50.0;  // 2P
  impM1D[SITE_1][3] = 50.0;  // 2N
  impM1D[SITE_2][2] = 100.0; // 4P
  impM1D[SITE_2][3] = 100.0; // 4N
  DSP.SetDUTImpedance(pins, impM1D);
  CHECK_EQUAL(impM1D, DSP.GetDUTImpedance(pins));
  CHECK_EQUAL(impM1D[0], DSP.GetDUTImpedance(pins[0]));
  DSP.SetDUTImpedance(pins, 50.0);

  // test combination of DSP.Connect and DSP.SetDUTImpedance
  {
    enum { ImpSize = 3, ModeSize = 2 };
    double const impedances[ImpSize] = { 0.0, 50.0, 100.0 };
    DSP_CONNECT_MODE const modes[ModeSize] = { DSP_MODE_SE, DSP_MODE_DIFF };
    int idx, mdx;
    // call DSP.Connect before DSP.SetDUTImpedance
    for (mdx = 0; mdx < ModeSize; ++mdx) {
      DSP.Connect(pins, DSP_LOOPBACK, modes[mdx]);
      for (idx = 0; idx < ImpSize; ++idx) {
        double const imp(impedances[idx]);
        DSP.SetDUTImpedance(pins, impedances[idx]);
        CHECK_EQUAL((imp != 50.0 && imp != 100.0) ? DBL_MAX : imp, DSP.GetDUTImpedance(pins));
        CHECK_EQUAL(modes[mdx], DSP.GetConnectMode(pins, DSP_LOOPBACK));
      }
    }
    // call DSP.SetDUTImpedance before DSP.Connect
    for (idx = 0; idx < ImpSize; ++idx) {
      double const imp(impedances[idx]);
      DSP.SetDUTImpedance(pins, imp);
      for (mdx = 0; mdx < ModeSize; ++mdx) {
        DSP.Connect(pins, DSP_LOOPBACK, modes[mdx]);  
        CHECK_EQUAL((imp != 50.0 && imp != 100.0) ? DBL_MAX : imp, DSP.GetDUTImpedance(pins));
        CHECK_EQUAL(modes[mdx], DSP.GetConnectMode(pins, DSP_LOOPBACK));
      }
    }
    DSP.Disconnect(pins, DSP_TO_DUT);
    CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_DUT));
    DSP.Disconnect(pins, DSP_LOOPBACK);
    CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_LOOPBACK));
  }
}

// Test HUT for AWG offset on real tester
// Must be the first test ad legacy DMD allows only one call to _PRE_LOAD
// If multiple calls, legacy DMD Multiwave internal data are corrupted.
TEST(AWGMWBaselineOffsetAtLoad)
{
  DumpDebug0("AWGMWBaselineOffsetAtLoad");
  static bool isFirstRun = true;
  if (!isFirstRun)
    return;
  isFirstRun = false;

  // check all HR and HS DACs forcing 0V after PRE_LOAD
  PinML awgP("awgPinGroupP");
  PinML digN("pinGroupN");
  //PinML awgP("awgDigPinGroupP");
  PinML allP;
  allP += awgP;
  allP += digN;
  StringS const capture("capture0VatLoad");
  int points(16);

  DSP.Connect(awgP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);
  DSP.Connect(digN, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE);

  DSP.DefineWaveform(capture, digN);
  DSP.SetSampleRate(capture, 1e6);
  DSP.SetPoints(capture, points);
  DSP.SetRange(capture, 0.5 V);
  DSP.Select(capture, digN);
  DSP.Prepare();
  if (!isSim() && isWaitHold()) {
    std::cout << "\nView DC 0V on scope at load:\n"
              << "Hit Enter to continue" << std::endl;
    getchar();
  }

  DSP.Start(digN);
  CHECK_EQUAL(false, DSP.Wait(digN));
  DSP.Stop(digN);
  //DSP.Disconnect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
  DSP.Disconnect("awgPinGroupP", (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
  DSP.Disconnect(digN, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);

  int const numPins(digN.GetNumPins());
  FloatM2D datas(numPins, points), datasim(numPins, points, 0.0);
  DSP.ReadWaveform(capture, digN, datas, datasim);
  CHECK_CLOSE(0.0, datas, 1e-2);

  // test DSP.GetMeasureInvertFlag(PinML) DSP.GetMeasureInvertFlag(PinM)
  // can only be tested with ReadWaveform with N side pin
  CHECK_EQUAL(!isSim(), DSP.GetMeasureInvertFlag(digN[0]));
  CHECK_EQUAL(!isSim(), DSP.GetMeasureInvertFlag(digN));
  DSP.ReadWaveform(capture, digN, datas, FloatM2D(UTL_VOID)); // force read
  CHECK_EQUAL(true, DSP.GetMeasureInvertFlag(digN[0]));
  CHECK_EQUAL(true, DSP.GetMeasureInvertFlag(digN));
  DSP.Connect(digN, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);
  DSP.ReadWaveform(capture, digN, datas, FloatM2D(UTL_VOID)); // force read
  CHECK_EQUAL(false, DSP.GetMeasureInvertFlag(digN[0]));
  CHECK_EQUAL(false, DSP.GetMeasureInvertFlag(digN));
  // test code example provided with API
  BoolM1D IsMeasureInvertedM1D = DSP.GetMeasureInvertFlag(digN);
  if (IsMeasureInvertedM1D.AnyEqual(true)) { // there is at least one inverted capture
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      for (int pinIndex = 0, numPins = digN.GetNumPins(); pinIndex < numPins; ++pinIndex) {
        if (IsMeasureInvertedM1D[*siter][pinIndex] == true) {
          FloatS1DRef captures(datas[*siter][pinIndex]);
          captures *= -1.0; // invert captured samples
        }
      }
    }
  }

  DSP.DeleteAllWaveforms();
}

// Test the Offset routines
TEST(Offset)
{
  DumpDebug0("Offset");
  // run both on simulator and tester

  PinML pins("pinGroupPN");
  DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND); // noop
  CHECK_EQUAL(DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins));
}

// Test the sample clock routines
TEST(SampleClock)
{
  DumpDebug0("SampleClock");
  // run both on simulator and tester

  // test using UnsignedM
  PinML pins("pinGroupPN");

  enum { DSPClockRefSize = 3 };
  for (int rdx = 0; rdx < DSPClockRefSize; ++rdx) {
    DSP_CLOCK_REF ref = static_cast<DSP_CLOCK_REF>(rdx);
    // test DSP.SetClockReference(PinML, mode)
    DSP.SetClockReference(pins, ref);
    CHECK_EQUAL(ref, DSP.GetClockReference(pins));
  }
  DSP.SetClockReference(pins, DSP_CLOCK_REF_AUTO);
}

// Test the trigger routines
TEST(Trigger)
{
  DumpDebug0("Trigger");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  // test using UnsignedM
  PinML pins("pinGroupPN");
  CHECK(PrepSyncTable("SyncTable1"));

  enum { DSPTriggerTypeSize = 5, DSPTriggerEventSize = 5 };
  DSP_TRIGGER_EVENT event;
  for (int edx = 0; edx < DSPTriggerEventSize; ++edx) {
    event = static_cast<DSP_TRIGGER_EVENT>(edx);
    // test DSP.ConnectTrigger(PinML, type, syncRef, event)
    // test DSP.GetTriggerConnectState(PinML, type)
    // test DSP.GetTriggerSource(PinML, type)
    // test DSP.GetTriggerEvent(PinML, type)
    // test DSP.GetTriggerSyncRef(PinML, type)

    DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "mySyncRef", event);
    CHECK_EQUAL(CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL(DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL(event, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(DSP_TRIGGER_ANY_EDGE, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP))
    CHECK_EQUAL("mySyncRef", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));

    DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "mySyncRef", event);
    CHECK_EQUAL(CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL(DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL(event, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(DSP_TRIGGER_ANY_EDGE, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL("mySyncRef", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));

    /*SPR129165 if (event != DSP_TRIGGER_HIGH && event != DSP_TRIGGER_LOW) {
      DSP.ConnectTrigger(pins, DSP_TRIGGER_STEP, "mySyncRef", event);
      CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
      CHECK_EQUAL(CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
      CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
      CHECK_EQUAL(DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
      CHECK_EQUAL(DSP_TRIGGER_HIGH, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
      CHECK_EQUAL(event, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
      CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
      CHECK_EQUAL("mySyncRef", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));
    }*/

    // test DSP.ConnectDUTTrigger(PinML, type, event)
    DSP.ConnectDUTTrigger(pins, DSP_TRIGGER_START, event);
    CHECK_EQUAL(CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL(DSP_TRIGGER_DUT, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL(event, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL(DSP_TRIGGER_ANY_EDGE, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
    CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
    //SPR129165 CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));

    /*SPR129165 if (event != DSP_TRIGGER_HIGH && event != DSP_TRIGGER_LOW) {
      DSP.ConnectDUTTrigger(pins, DSP_TRIGGER_STEP, event);
      CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
      CHECK_EQUAL(CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
      CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
      CHECK_EQUAL(DSP_TRIGGER_DUT, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
      CHECK_EQUAL(DSP_TRIGGER_HIGH, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
      CHECK_EQUAL(event, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
      CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
      CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));
    }*/
  }

  // test DSP.DisconnectTrigger(PinML, type)
  DSP.DisconnectTrigger(pins, DSP_TRIGGER_START);
  CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL(CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL(DSP_TRIGGER_DUT, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL(DSP_TRIGGER_HIGH, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL(event, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));

  /*SPR129165 DSP.DisconnectTrigger(pins, DSP_TRIGGER_STEP);
  CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
  CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL(DSP_TRIGGER_HIGH, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
  CHECK_EQUAL(DSP_TRIGGER_ANY_EDGE, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
  CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));*/
}

// Test the miscellaneous routines
TEST(Miscellaneous)
{
  DumpDebug0("Miscellaneous");
  // run both on simulator and tester

  // test using UnsignedM
  PinML pins("pinGroupPN");

  // test DSP.Initialize(PinML)
  DSP.Initialize(pins);
  // Connect
  CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_DUT));
  CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_LOOPBACK));
  CHECK_EQUAL(DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_DUT));
  CHECK_EQUAL(DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_LOOPBACK));
  CHECK_EQUAL(DSP_DZ_LOCAL, DSP.GetConnectDZMode(pins));
  CHECK_EQUAL(DSP_RESOLUTION_HS, DSP.GetResolution(pins));
  CHECK_EQUAL(50.0, DSP.GetDUTImpedance(pins));
  CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));
  // no Offset
  // Sample Clock
  CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(pins));
  CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pins));
  // no Interpolation
  // Conversion
  CHECK_EQUAL(1, DSP.GetDecimationRatio(pins));
  // Sampling
  CHECK_EQUAL(false, DSP.GetLowSamplingMode(pins));
  // Trigger
  // no trig, syncref undef, 0s delay
  CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL(DSP_TRIGGER_HIGH, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL(DSP_TRIGGER_ANY_EDGE, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));
  // Miscellaneous
  CHECK_EQUAL(1.0, DSP.GetTimeout()); // TODO should be 0 but DMD def is 1.0?
  CHECK_EQUAL(false, DSP.GetMeasureInvertFlag(pins));
  // test DSP.GetMeasureInvertFlag(PinML) can only be tested with ReadWaveform with N side pin, tested in AWGMWBaselineOffsetAtLoad
  CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(pins));
  // Waveform
  // cannot test max rate, bypass filters, max range, clear wf mem because they are either waveform dependant or there are no Get

  // test DSP.SetTimeout(timeout)
  // test DSP.GetTimeout()
  enum { DSPMiscTimeoutSize = 2 };
  double timeouts[DSPMiscTimeoutSize] = { 0.0, 2.0 }; // TODO should be 0 but DMD def is 2.0?
  for (int tdx = 0; tdx < DSPMiscTimeoutSize; ++tdx) {
    DSP.SetTimeout(timeouts[tdx]);
    CHECK_EQUAL(timeouts[tdx], DSP.GetTimeout());
  }

  // test DSP.Wait() can only be fully tested in a HUT see TEST(GrossTestxxx)
  if (isSim())
    CHECK_EQUAL(false, DSP.Wait(pins));

  // test DSP.SetInvalidMeasureValue(PinML, value)
  // test DSP.SetInvalidMeasureValue(PinML)
  DSP.SetInvalidMeasureValue(pins, 0.0);
  CHECK_EQUAL(0.0, DSP.GetInvalidMeasureValue(pins));
  DSP.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE);

  // test DSP.SetFunction(PinML, DSP_FUNCTION_AC);
  DSP.SetFunction(pins, DSP_FUNCTION_AC);
  CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(pins));
}

// Test the waveform routines
TEST(Waveform)
{
  DumpDebug0("Waveform");
  // run both on simulator and tester

  // test using pinlist
  PinML pins("pinGroupPN");

  DSP.DeleteAllWaveforms(); // in case of previous exceptions

  // for each waveform type, test the following when appropriate
  // test DSP.GetWaveformType(wave)
  // test DSP.SetPoints(wave);
  // test DSP.SetSampleRate(wave, rate);
  // test DSP.SetBandRejectFilter(wave, filterType);
  // test DSP.SetFilter(wave, filterType, frequency);
  // test DSP.SetRange(wave, range);
  // test DSP.SetUTPAveraging(wavename, points);
  // test DSP.Select(wave, PinML)
  // DSP.Prepare()
  // test DSP.GetPoints(wave);
  // test DSP.GetSampleRate(wave, PinML);
  // test DSP.GetBandRejectFilter(wave);
  // test DSP.GetFilter(wave, PinML);
  // test DSP.GetFilterFrequency(wave, PinML);
  // test DSP.GetRange(wave, PinML);
  // test DSP.GetUTPAveraging(wavename);

  // test DSP.DefineWaveform(wave, PinML)
  DumpDebug1ML("Arbi");
  struct ArbiParams {
    bool isHR;
    char const *const name;
    double srate;
    double range;
    unsigned points;
    unsigned utpAverages;
    unsigned decimation;
    double filter;
    double filterExp;
    double digFilterExp;
    FloatM1D samples;
  };
  enum { numLoops = 6};
  ArbiParams arbi[numLoops] = {
    {false, "arbiHSFilterSwitch", 100e6, 1.5, 1024, 2,   1,  51e6, DBL_MAX, DBL_MAX, FloatM1D(1024, 0.0)},
    {false, "arbiHS",             100e6, 1.5, 1024, 2,   1,  49e6, DBL_MAX,    50e6, FloatM1D(1024, 0.0)},
    {true,  "arbiHR",              51e3, 9.5, 1024, 3, 256,  25e3,  20.4e3,  20.4e3, FloatM1D(1024, 0.0)},
    {true,  "arbiHROdd",          100e3, 9.5, 1023, 4, 128,  25e3,    40e3,    25e3, FloatM1D(1023, 0.0)},
    {true,  "arbiHRDigital",      100e3, 9.5, 1024, 3, 128, 100e3,    40e3,    40e3, FloatM1D(1024, 0.0)},
    {true,  "arbiHROddDigital",   100e3, 9.5, 1023, 4, 128, 100e3,    40e3,    40e3, FloatM1D(1023, 0.0)}};
  for (int idx = 0; idx < numLoops; ++idx) {
    DSP.SetResolution(pins, (arbi[idx].isHR) ? DSP_RESOLUTION_HR : DSP_RESOLUTION_HS);

    DSP.DefineWaveform(arbi[idx].name, pins);
    CHECK_EQUAL(DSP_WAVEFORM_REAL, DSP.GetWaveformType(arbi[idx].name));
    // There are no defaults for the following, so they must be set
    DSP.SetPoints(arbi[idx].name, arbi[idx].points);
    DSP.SetRange(arbi[idx].name, arbi[idx].range);
    DSP.SetSampleRate(arbi[idx].name, arbi[idx].srate);
    DSP.SetUTPAveraging(arbi[idx].name, arbi[idx].utpAverages);
    DSP.Select(arbi[idx].name, pins);
    DSP.Prepare();
    // defaults
    //CHECK_EQUAL(arbi[idx].points, DSP.GetPoints(arbi[idx].name));
    CHECK_CLOSE(arbi[idx].srate, DSP.GetSampleRate(arbi[idx].name, pins), 1e-6);
    CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetBandRejectFilter(arbi[idx].name, pins));
    CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetFilter(arbi[idx].name, pins));
    CHECK_CLOSE(arbi[idx].filterExp, DSP.GetFilterFrequency(arbi[idx].name, pins), 1e-10);
    CHECK_CLOSE(convertRange(arbi[idx].isHR, arbi[idx].range), DSP.GetRange(arbi[idx].name, pins), 1e-10);
    CHECK_EQUAL(arbi[idx].utpAverages, DSP.GetUTPAveraging(arbi[idx].name));
    CHECK_EQUAL(arbi[idx].decimation, DSP.GetDecimationRatio(pins));

    DSP.SetFilter(arbi[idx].name, DSP_FILTER_LOW_PASS, arbi[idx].filter);
    DSP.Select(arbi[idx].name, pins);
    DSP.Prepare();
    CHECK_EQUAL(!idx ? DSP_FILTER_BYPASS : DSP_FILTER_LOW_PASS, DSP.GetFilter(arbi[idx].name, pins));
    CHECK_CLOSE(arbi[idx].digFilterExp, DSP.GetFilterFrequency(arbi[idx].name, pins), 1e-10);
    if (arbi[idx].isHR) {
      DSP.SetBandRejectFilter(arbi[idx].name, DSP_FILTER_BAND_REJECT);
      DSP.Select(arbi[idx].name, pins);
      DSP.Prepare();
      CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetFilter(arbi[idx].name, pins));
      CHECK_EQUAL(DSP_FILTER_BAND_REJECT, DSP.GetBandRejectFilter(arbi[idx].name, pins));
      DSP.SetBandRejectFilter(arbi[idx].name, DSP_FILTER_BYPASS);
      DSP.Select(arbi[idx].name, pins);
      DSP.Prepare();
      CHECK_EQUAL(!idx ? DSP_FILTER_BYPASS : DSP_FILTER_LOW_PASS, DSP.GetFilter(arbi[idx].name, pins));
      CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetBandRejectFilter(arbi[idx].name, pins));
    }
    DSP.Start(pins);
    DSP.Stop(pins);
  }

  // test DSP.GetWaveformNames(pinM);
  DumpDebug1ML("GetWaveformNames");
  StringS1D waveNames(numLoops);
  int idx = -1;
  waveNames[++idx] = "arbiHRDigital";
  waveNames[++idx] = "arbiHR";
  waveNames[++idx] = "arbiHS";
  waveNames[++idx] = "arbiHROddDigital";
  waveNames[++idx] = "arbiHSFilterSwitch";
  waveNames[++idx] = "arbiHROdd";
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr)
    if(!cmpStringS1Ds(waveNames, DSP.GetWaveformNames(*pItr))) 
	  CHECK_EQUAL(waveNames, DSP.GetWaveformNames(*pItr));

  // test DSP.DeleteWaveform(wave);
  // SPR167735: DefineWaveform deletes wf without notifying idrivers, resulting in invalid read in DeleteWaveform(wf)
  DSP.DefineWaveform(arbi[numLoops-1].name, pins); // test SPR167735: create fail condition
  DSP.DeleteWaveform(waveNames[idx]); // test SPR167735: no more IR in valgrind
  waveNames.Resize(numLoops - 1);
  if(!cmpStringS1Ds(waveNames, DSP.GetWaveformNames(*(pins.Begin())))) 
    CHECK_EQUAL(waveNames, DSP.GetWaveformNames(*(pins.Begin())));
  // test DSP.DeleteAllWaveforms();
  DSP.DeleteAllWaveforms();
  waveNames.Resize(0);
  CHECK_EQUAL(waveNames, DSP.GetWaveformNames(*(pins.Begin())));
}

// Test the execution routines
TEST(Execution)
{
  DumpDebug0("Execution");
  // run both on simulator and tester

  // test using pinlist
  PinML pins("pinGroupPN");

  // test DSP.Select(wave, PinML), tested in TEST(Waveform)
  // test DSP.Select(wave, PinML, offset, points) // noop for offset, points, tested in TEST(Noop)
  // DSP.Prepare() is tested in TEST(Waveform)
  // test DSP.Stop(PinML), also tested in TEST(Waveform)
  DSP.Stop(pins);
}

// Test the default status values at eot
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(DefaultAtEndOfTest)
{
  DumpDebug0("DefaultAtEndOfTest");
  // run both on simulator amd tester

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

  // test using pinlist
  PinML pins("pinGroupPN");

  // Connect
  CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_DUT));
  CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, DSP_LOOPBACK));
  CHECK_EQUAL(DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_DUT));
  CHECK_EQUAL(DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_LOOPBACK));
  CHECK_EQUAL(DSP_DZ_LOCAL, DSP.GetConnectDZMode(pins));
  CHECK_EQUAL(DSP_RESOLUTION_HS, DSP.GetResolution(pins));
  CHECK_EQUAL(50.0, DSP.GetDUTImpedance(pins));
  CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));

  // Offset
  CHECK_EQUAL(DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins));

  // Sample Clock
  CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(pins));
  CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pins));
  CHECK_EQUAL(1, DSP.GetDecimationRatio(pins));
  CHECK_EQUAL(1, DSP.GetPointClockDivider(pins));

  // Trigger
  CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL(DSP_TRIGGER_HIGH, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL(DSP_TRIGGER_ANY_EDGE, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
  CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
  //SPR129165 CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));

  // Miscellaneous
  CHECK_EQUAL(2.0, DSP.GetTimeout()); // TODO should be 0 but DMD def is 2.0?
  CHECK_EQUAL(false, DSP.GetMeasureInvertFlag(pins));
  CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(pins));

  // Waveform
  // no defaults for GetSampleRate, GetRange, GetBandRejectFilter, FilterFrequency
  // because UTL_VOID is returned if waveform is not prepared,
  // They will be checked at first prepared waveform in TEST(Waveform)
  // no defaults for GetPoints, Getfilter
  // because it only returns value from generic Waveform object, no properties involved
}

// Test HUT for AWG and DIG on real tester
TEST(GrossTestBaselineOffset)
{
  DumpDebug0("GrossTestBaselineOffset");
  PinML awgP("awgPinGroupP");
  PinML digP("digPinGroupP");
  //PinML awgP("awgDigPinGroupP");
  PinML allP;
  allP += awgP;
  allP += digP;
  enum { pointsSize = 4 };
  int pointsArray[pointsSize] = {425984, 96, 64, 16};
  int const numPins(digP.GetNumPins());

  for (int i = 0; i < pointsSize; ++i) {
    int points(pointsArray[i]);

    // check all HR and HS DACs forcing 0V after Initialize
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    DumpDebug1ML("DSP.Initialize(allP)");
    DSP.Initialize(allP);
    DSP.SetDUTImpedance(allP, 50.0);
    DSP.Connect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE);

    StringS const capture("captureBaselineOffset");
    DSP.DefineWaveform(capture, digP);
    DSP.SetSampleRate(capture, 1e6);
    DSP.SetPoints(capture, points);
    DSP.SetRange(capture, 0.5 V);
    DSP.Select(capture, digP);
    DSP.Prepare();
    if (!isSim() && isWaitHold()) {
      std::cout << "\nView DC 0V on scope at DSP.Initialize:\n"
                << "Hit Enter to continue" << std::endl;
      getchar();
    }
    BREAKPOINT("GrossTestBaselineOffset: DC 0V at DSP.Initialize");

    DSP.Start(digP);
    CHECK_EQUAL(false, DSP.Wait(digP));
    DSP.Stop(digP);
    FloatM2D datas(numPins, points), datasim(numPins, points, 0.0);
    DSP.ReadWaveform(capture, digP, datas, datasim);
    CHECK_CLOSE(0.0, datas, 1e-2);

    // test AWGMW offsets
    DumpDebug1ML("DSP.SetCommonModeOffset(awgP, offsetCmm)");
    DSP.Initialize(digP); // TODO somehow needs this or we get spikes, why?
    // must be SE because CMM is not measurable in DIFF
    DSP.Connect(digP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE);
    DSP.SetOffsetMode(awgP, DSP_OFFSET_INTERNAL);
    FloatM offsetCmm(-0.5 V);
    DSP.SetCommonModeOffset(awgP, offsetCmm);
    DSP.SetRange(capture, 3.3 V);
    DSP.Select(capture, digP);
    DSP.Prepare();
    if (!isSim() && isWaitHold()) {
      std::cout << "\nView CMM DC -0.5V on scope:\n"
                << "Hit Enter to continue" << std::endl;
      getchar();
    }
    BREAKPOINT("GrossTestBaselineOffset: CMM DC -0.5V");

    DSP.Start(digP);
    CHECK_EQUAL(false, DSP.Wait(digP));
    DSP.Stop(digP);
    datas = 0.0;
    datasim = offsetCmm;
    DSP.ReadWaveform(capture, digP, datas, datasim);
    CHECK_CLOSE(datasim, datas, getTolerance(datasim[0][0] * 0.2, 1e-3));

    // Static DC Output
    DumpDebug1ML("DSP.SetStaticDCOutput(awgP, offsetDc)");
    DSP.Initialize(digP); // TODO somehow needs this or we get spikes, why?
    // must be SE because CMM is not measurable in DIFF and voltage is doubled
    DSP.Connect(digP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE);
    DSP.SetOffsetMode(awgP, DSP_OFFSET_INTERNAL);
    FloatM offsetDc1(1.0 V), offsetDc2(-1.0 V);
    DSP.SetCommonModeOffset(awgP, offsetCmm);
    DSP.SetStaticDCOutput(awgP[0], offsetDc1);
    DSP.SetStaticDCOutput(awgP[1], offsetDc2);
    DSP.Select(capture, digP);
    DSP.Prepare();
    if (!isSim() && isWaitHold()) {
      std::cout << "\nView CMM -0.5V + Static DC 1.0V/-1.0V on scope:\n"
                << "Hit Enter to continue" << std::endl;
      getchar();
    }
    BREAKPOINT("GrossTestBaselineOffset: CMM -0.5V + Static DC 1.0V/-1.0V");

    DSP.Start(digP);
    CHECK_EQUAL(false, DSP.Wait(digP));
    DSP.Stop(digP);
    datas = 0.0;
    datasim.SetValue(0, FloatM1D(points, (offsetCmm + offsetDc1)));
    datasim.SetValue(1, FloatM1D(points, (offsetCmm + offsetDc2)));
    DSP.ReadWaveform(capture, digP, datas, datasim);
    CHECK_CLOSE(datasim, datas, getTolerance(datasim[0][0] * 0.2, 1e-3));

    // DUT Impedance
    FloatM impedance(DBL_MAX);
    impedance[SITE_2] = 50.0;
    DSP.Initialize(digP); // TODO somehow needs this or we get spikes, why?
    // must be SE because CMM is not measurable in DIFF and voltage is doubled
    // Note that DIGWMxxN without impedance is grounded DutImpedanceN
    DSP.SetDUTImpedance(allP, impedance);
    DSP.Connect(digP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE);
    DSP.Select(capture, digP);
    DSP.Prepare();
    if (!isSim() && isWaitHold()) {
      std::cout << "\nView CMM -0.5V + Static DC 1.0V/-1.0V with DUTImpedance on scope:\n"
                << "Hit Enter to continue" << std::endl;
      getchar();
    }
    BREAKPOINT("GrossTestBaselineOffset: CMM -0.5V + Static DC 1.0V/-1.0V with DUTImpedance");

    DSP.Start(digP);
    CHECK_EQUAL(false, DSP.Wait(digP));
    DSP.Stop(digP);
    datas = 0.0;
    DSP.ReadWaveform(capture, digP, datas, datasim);
    CHECK_CLOSE(datasim, datas, getTolerance(datasim[0][0] * 0.2, 1e-3));

    // check all HR and HS DACs forcing last voltage after EOT
    // valid only if there are residual voltage on DACs, not on baseline
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

    DumpDebug1ML("EOT");
    DSP.Initialize(digP); // TODO somehow needs this or we get spikes, why?
    DSP.Connect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE);
    DSP.SetRange(capture, 0.5 V);
    DSP.Select(capture, digP);
    DSP.Prepare();
    if (!isSim() && isWaitHold()) {
      std::cout << "\nView DC 0.0V on scope:\n"
                << "Hit Enter to continue" << std::endl;
      getchar();
    }
    BREAKPOINT("GrossTestBaselineOffset: DC 0.0V");

    DSP.Start(digP);
    CHECK_EQUAL(false, DSP.Wait(digP));
    DSP.Stop(digP);
    datas = 0.0;
    datasim = 0.0;
    DSP.ReadWaveform(capture, digP, datas, datasim);
    CHECK_CLOSE(datasim, datas, getTolerance(datasim[0][0] * 0.2, 1e-2));
    DSP.Disconnect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    DSP.DeleteAllWaveforms();
  }
}

// Test HUT for AWG and DIG on real tester
TEST(GrossTestSineDiff)
{
  DumpDebug0("GrossTestSineDiff");

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML awg1("awgPin1P");
  PinML dig1("digPin1P");
  PinML allP;
  allP += awg1;
  allP += dig1;

  // Init all to default
  DumpDebug1ML("DSP.Initialize(allP)");
  DSP.Initialize(allP);

  DSP.SetResolution(allP, DSP_RESOLUTION_HS); // must always be set 1st
  DumpDebug1ML("DSP.SetDUTImpedance(dig1, 0.0)");
  DSP.SetDUTImpedance(dig1, 0.0);

  // Connect
  DumpDebug1ML("DSP.Connect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF)");
  DSP.Connect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

  FloatM const range(2.0 V);
  FloatM frequency(100 kHz);

  // setup AWG
  StringS const sinehf("sinehf");
  FloatM amplitude(1.0 V);
  FloatM offsetDc(0.0 V);
  FloatM phase(0.0);
  FloatM points(1024.0);
  DSP.DefineSineWaveform(sinehf, awg1, amplitude, offsetDc, frequency, phase, points);
  DSP.SetRange(sinehf, range);
  DSP.SetLoopCount(sinehf, 0);
  DumpDebug1ML("DSP.LoadWaveform(sinehf)");
  DSP.LoadWaveform(sinehf);
  DSP.SetFilter(sinehf, DSP_FILTER_BYPASS, 0.0);

  // setup DIG
  StringS const capturehf("capturehf1");
  FloatM const rate(points * frequency / 100); // 100 cycles
  int const utpAverages(10);
  DSP.DefineWaveform(capturehf, dig1);
  DSP.SetSampleRate(capturehf, rate);
  DSP.SetPoints(capturehf, points);
  DSP.SetRange(capturehf, range);
  DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);
  DSP.SetUTPAveraging(capturehf, utpAverages);

  // prepare
  DumpDebug1ML("DSP.Prepare()");
  DSP.Select(sinehf, awg1);
  DSP.Select(capturehf, dig1);
  DSP.Prepare();

  CHECK_EQUAL(1, DSP.GetDecimationRatio(dig1));

  // start and trigger
  DumpDebug1ML("DSP.Start(awg1)");
  DSP.Start(awg1);
  if (!isSim() && isWaitHold()) {
    std::cout << "\nView DIFF sinwave on scope:\n"
              << "Hit Enter to continue" << std::endl;
    getchar();
  }

  DumpDebug1ML("DSP.Start(dig1)");
  DSP.Start(dig1);

  // wait
  DumpDebug1ML("DSP.Wait(dig1)");
  // timeout of 20% beyond expected sampling duration
  FloatS timeout(1.2 * points[SITE_1]);
  timeout /= (rate[SITE_1] > rate[SITE_2]) ? rate[SITE_2] : rate[SITE_1];
  timeout *= utpAverages;
  DSP.SetTimeout(timeout);
  CHECK_EQUAL(false, DSP.Wait(dig1));

  // stop
  DumpDebug1ML("DSP.Stop(allP)");
  DSP.Stop(allP);

  // Disconnect
  DumpDebug1ML("DSP.Disconnect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT)");
  DSP.Disconnect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);

  if (!isSim()) {
    int const numPins(dig1.GetNumPins());
    offsetDc *= 2; // DIFF
    amplitude *= 2; // DIFF
    IntS numHarms = 5;
    // read captured samples
    DumpDebug1ML("DSP.ReadWaveform(capturehf1, dig1, UTL_VOID)");
    int length(points[SITE_1] + 20); // add 20 invalidMeasValues
    FloatM2D datas(numPins, length);
    DSP.ReadWaveform(capturehf, dig1, datas, FloatM2D(UTL_VOID));

    if (isDebug())
      std::cout << "captured data: capturehf1 " << datas << std::endl;
    CHECK_EQUAL(numPins * length, datas.GetSize(0));
    CHECK_EQUAL(length, datas.GetSize(1));
    double const invalidMeasValue(DSP.GetInvalidMeasureValue(dig1)[0][SITE_1]);
    // fft processing
    //for (PinMLIter pItr = dig1.Begin()), int idx = 0; !pItr.End(); ++pItr, ++idx) {
    for (int idx = 0; idx < numPins; ++idx) {
      FloatM1D data(datas[idx]);
      CHECK_EQUAL(invalidMeasValue, data.Slice(points[SITE_1], length - 1));
      //data.Resize(points[SITE_1]); //TODO use Slice until Resize bug fixed
      data = datas[idx].Slice(0, points[SITE_1] - 1);
      FloatM1D resultfft = MATH.DFTHarmonics(data, frequency, rate, numHarms);
      FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));

      if (isDebug() || snr < 50.0) {
        std::cout << "fft results: pin " << dig1
                  << "\n  DC       = " << resultfft[2]
                  << "\n  RMS      = " << resultfft[0]
                  << "\n  noise    = " << resultfft[1]
                  << "\n  SNR (dB) = " << snr;
        for (int idx = 1; idx <= numHarms; ++idx)
          cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
        cout << std::endl;
      }

      CHECK_CLOSE(offsetDc, resultfft[2], getTolerance(offsetDc * 0.2, 1e-2)); // 20%
      CHECK_CLOSE(amplitude, resultfft[0], getTolerance(amplitude * 0.2, 1e-2)); // 20%
      CHECK(snr >= 50.0);
      for (int idx = numHarms; idx >= 2; --idx)
        CHECK(resultfft[idx * 3] <= resultfft[1]);
      if (isDebug())
        cout << std::endl;
    }
  }

  DSP.DeleteAllWaveforms();
  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

TEST(GrossTestSineSE)
{
  DumpDebug0("GrossTestSineSE");

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML awgP("awgPinGroupP");
  PinML awg1("awgPin1P");
  PinML dig1("digPin1P");
  PinML dig2("digPin2P");
  PinML digP("digPinGroupP");
  PinML all1;
  all1 += awg1;
  all1 += dig1;
  PinML allP;
  allP += awgP;
  allP += digP;

  // Init all to default
  DumpDebug1ML("DSP.Initialize(allP)");
  DSP.Initialize(allP);

  DSP.SetResolution(allP, DSP_RESOLUTION_HS); // must always be set 1st
  DSP.SetResolution(dig2, DSP_RESOLUTION_HR); // must always be set 1st
  DSP.SetDUTImpedance(allP, 0.0);

  // Connect
  DumpDebug1ML("DSP.Connect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE)");
  DSP.Connect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE);
  DumpDebug1ML("DSP.SetDUTImpedance(all1, 50.0)");
  DSP.SetDUTImpedance(all1, 50.0);
  DumpDebug1ML("DSP.SetDUTImpedance(dig2, 0.0)");
  DSP.SetDUTImpedance(dig2, 0.0);

  FloatM const range(1.5 V);
  FloatM frequency(10 kHz);
  frequency[SITE_2] = 7.5 kHz;

  // setup AWG
  StringS const sinehf("sinehf");
  FloatM amplitude(1.0 V);
  amplitude[SITE_2] = 0.5 V;
  FloatM offsetDc(-0.5 V);
  offsetDc[SITE_2] = 0.3 V;
  FloatM phase(0.0);
  //phase[SITE_2] = 45 Deg;
  FloatM points(1024.0);
  DSP.DefineSineWaveform(sinehf, awgP, amplitude, offsetDc, frequency, phase, points);
  DSP.SetRange(sinehf, range);
  DSP.SetLoopCount(sinehf, 0);
  DumpDebug1ML("DSP.LoadWaveform(sinehf)");
  DSP.LoadWaveform(sinehf);
  DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

  // setup DIG
  struct Captures {
    StringS const name;
    PinML pin;
    FloatM const rate;
    bool isHr;
  };
  points = 2048;
  enum { NumCaptures = 2 };
  Captures capture[NumCaptures] = {
    {"capturehf", dig1, points * frequency / 10, false}, // HF: 10 periods
    {"capturelf", dig2, points * frequency / 20, true}}; // HA: 20 periods
  for (int cdx = 0; cdx < NumCaptures; ++cdx) {
    DSP.DefineWaveform(capture[cdx].name, capture[cdx].pin);
    DSP.SetSampleRate(capture[cdx].name, capture[cdx].rate);
    DSP.SetPoints(capture[cdx].name, points);
    DSP.SetRange(capture[cdx].name, range);
    DSP.SetFilter(capture[cdx].name, DSP_FILTER_LOW_PASS, frequency[SITE_1] * 2);
  }

  enum { NumGains = 3 };
  double gains[NumGains] = { 1.0, 0.5, 0.75 };

  UnsignedM1D decimation(digP.GetNumPins());
  decimation[SITE_1][0] = 1;
  decimation[SITE_1][1] = 16;
  decimation[SITE_2][0] = 1;
  decimation[SITE_2][1] = 16;

  for (int gainIdx = 0; gainIdx < NumGains; ++gainIdx) {
    double const gain(gains[gainIdx]);
    // set gain before prepare if gain is 0.75
    if (gain == 0.75) {
      DSP.SetGain(awgP, gain);
      CHECK_EQUAL(gain, DSP.GetGain(awgP, DSP_DIGITAL_GAIN));
    }

    // prepare
    DumpDebug1ML("DSP.Prepare()");
    DSP.Select(sinehf, awgP);
    for (int cdx = 0; cdx < NumCaptures; ++cdx)
      DSP.Select(capture[cdx].name, capture[cdx].pin);
    DSP.Prepare();

    CHECK_EQUAL(decimation, DSP.GetDecimationRatio(digP));

    // set gain after prepare if gain is 0.5
    if (gain == 0.5) {
      DSP.SetGain(awgP, gain);
      CHECK_EQUAL(gain, DSP.GetGain(awgP, DSP_DIGITAL_GAIN));
    }

    // start and trigger
    //DSP.Start(allP);
    DumpDebug1ML("DSP.Start(awgP)");
    DSP.Start(awgP);

    if (!isSim() && isWaitHold()) {
      std::cout << "\nView SE sinwave on scope:\n"
                << "Hit Enter to continue" << std::endl;
      getchar();
    }

    // need a 10 msec delay to work around the issue in digitizer on capturing garbage 
    // at the first start.
    TIME.Wait(0.01);

    DumpDebug1ML("DSP.Start(digP)");
    DSP.Start(digP);

    // wait
    DumpDebug1ML("DSP.Wait(digP)");
    DSP.SetTimeout(5.0);
    CHECK_EQUAL(false, DSP.Wait(digP));

    // stop
    DumpDebug1ML("DSP.Stop(allP)");
    DSP.Stop(allP);

    if (!isSim()) {
      IntS numHarms = 5;
      // read captured samples
      for (int cdx = 0; cdx < NumCaptures; ++cdx) {
        std::string msg("DSP.ReadWaveform(");
        msg += capture[cdx].name + ", " + capture[cdx].pin + ", UTL_VOID)";
        DumpDebug1ML(msg);
        FloatM2D datas;
        DSP.ReadWaveform(capture[cdx].name, capture[cdx].pin, datas, FloatM2D(UTL_VOID));

        if (isDebug())
          std::cout << "captured data: " << capture[cdx].name << " " << datas << std::endl;
        int const numPins(capture[cdx].pin.GetNumPins());
        CHECK_EQUAL(numPins * points[SITE_1], datas.GetSize(0));
        CHECK_EQUAL(points[SITE_1], datas.GetSize(1));

        // fft processing
        //for (PinMLIter pItr = capture[cdx].pin.Begin()), int idx = 0; !pItr.End(); ++pItr, ++idx)
        for (int idx = 0; idx < numPins; ++idx) {
          FloatM1D resultfft = MATH.DFTHarmonics(datas[idx], frequency, capture[cdx].rate, numHarms);
          FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
          double minSnr(capture[cdx].isHr ? 55.0 : 45.0);
          FloatM minSnrM(minSnr);

          if (isDebug() || snr < minSnrM) {
            std::cout << "fft results: capture " << capture[cdx].name << ", pin " << capture[cdx].pin[idx]
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr
                      << "\n  MinSNR (dB) = " << minSnrM;
            for (int idx = numHarms; idx >= 2; --idx)
              cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            cout << std::endl;
          }

          CHECK_CLOSE(offsetDc, resultfft[2], getTolerance(offsetDc * 0.2, 1e-2)); // 20%
          FloatM rmsExp(amplitude);
          rmsExp *= gain;
          CHECK_CLOSE(rmsExp, resultfft[0], getTolerance(amplitude * 0.2, 1e-2)); // 20%
          CHECK(snr >= minSnrM);
          for (int idx = numHarms; idx >= 2; --idx)
            CHECK(resultfft[idx * 3] <= (rmsExp * 1e-3)); // RMS/1000
          if (isDebug())
            cout << std::endl;
        }
      }
    }
  }

  // Disconnect
  DumpDebug1ML("DSP.Disconnect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT)");
  DSP.Disconnect(allP, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);

  DSP.DeleteAllWaveforms();
  DSP.SetTimeout(1.0);
  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}
