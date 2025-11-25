//-----------------------------------------------------------------------------
// dspAwgmwLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the awgmw driver.
// Requires a tester with at least 1 multiwave board, in order to pass.
// The Test.uno file must be adjusted to match the multiwave board in the
// particular tester.
//
// This is a 2 site program.
// pin1P are channels 1P and 3P.
// pin2P are channels 2P and 4P.
// pin1N are channels 1N and 3N.
// pin2N are channels 2N and 4N.
// pin3P are channels 1P and 3P on second multiwave board (used for NullPin PinType test)
// pinGroupP = pin1P+pin2P
// pinGroupN = pin1N+pin2N
// pinGroupPN = pin1P+pin1N+pin2P+pin2N
// pinGroupNullPins = pin3P
//
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"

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

  double convertFilter(bool isHR, double filter) {
    return (filter <= 0.0) ? DBL_MAX :
      (isHR) ? ((filter <= 1.4e3) ? 1.4e3 : (filter <=   5e3) ?   5e3 :
                (filter <=  10e3) ?  10e3 : (filter <=  25e3) ?  25e3 :
                (filter <= 110e3) ? 110e3 : DBL_MAX) :
               ((filter <= 1.2e6) ? 1.2e6 : (filter <=  12e6) ?  12e6 :
                (filter <=  50e6) ?  50e6 : DBL_MAX);
  }

  // Multiwave DMD driver register dump helper to debug on tester
  // setenv DMD_DEBUG
  // dspAwgmwEUT.ut |& tee awgmw<tester>.log
  // perl /u/dlam/bin/cleanmwlog.pl awgmw<tester>.log > awgmw<tester>c.log
  // view readable debug file awgmw<tester>c.log
  bool isDebug() {
    static bool debug = !!::getenv("DMD_DEBUG") || !!::getenv("MW_DEBUG");
    return debug;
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
    bool isVtap(false);
    if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP")
        isVtap = true;

    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
    int numImas(SYS.GetNumberOfIMAModules());
    std::string adapterName((numImas > 1) ? (isVtap ? "my-bd_Mima_DxV" : "my_bd_Mima") : "my_bd");
    BaseSymbol *lbrdSym(TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD));
  
    if (lbrdSym) {
        std::cout << "Selecting Loadboard: "<< adapterName << std::endl;
        EV_CURTP->SetActiveLoadboard(lbrdSym);
    }        
        
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  DumpDebug0("ExtendedValidation");
  char const pinname[] = "pinGroupPN";
  char const IUname[] = "multiwave_awg";
  char const drivername[] = "awgmw";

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
    CHECK_EQUAL(DBL_MAX, DSP.GetDUTImpedance(pins));
    CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));

    // Gain/Offset
    CHECK_EQUAL(DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins));
    CHECK_EQUAL(0.0, DSP.GetCommonModeOffset(pins));
    CHECK_EQUAL(1.0, DSP.GetGain(pins, DSP_DIGITAL_GAIN));

    // Sample Clock
    CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(pins));
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pins));

    // Interpolation
    CHECK_EQUAL(1, DSP.GetInterpolationRatio(pins));
    CHECK_EQUAL(false, DSP.GetInterpolationMode(pins));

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
    CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(pins));

    // Waveform
    // no defaults for GetSampleRate, GetRange, GetBandRejectFilter, FilterFrequency
    // because UTL_VOID is returned if waveform is not prepared,
    // They will be checked at first prepared waveform in TEST(Waveform)
    // no defaults for GetPoints, Getfilter, GetLoopCount,
    // GetSineAmplitude, GetSineOffset, GetSineFrequency, GetSinePhase,
    // GetRampStartLevel, GetRampStopLevel,
    // GetTriangleStartLevel, GetTrianglePeakLevel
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
  PinML nullPins("pinGroupNullPins");

  // Connect
  DSP.SetConfiguration(pins, DSP_CONFIG_DIRECT);
  CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));
  DSP.SetConfiguration(pins, DSP_CONFIG_NULL);
  CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));

  // Offset

  // Sample Clock
  DSP.SetClockSource(pins, DSP_CLOCK_INTERNAL);
  CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(pins));

  // Interpolation
//  DSP.SetInterpolationRatio(pins, 0);
  CHECK_EQUAL(1, DSP.GetInterpolationRatio(pins));
  DSP.EnableInterpolationMode(pins);
  CHECK_EQUAL(false, DSP.GetInterpolationMode(pins));
  DSP.DisableInterpolationMode(pins);
  CHECK_EQUAL(false, DSP.GetInterpolationMode(pins));

  // Sampling
  DSP.EnableLowSamplingMode(pins);
  CHECK_EQUAL(false, DSP.GetLowSamplingMode(pins));
  DSP.DisableLowSamplingMode(pins);
  CHECK_EQUAL(false, DSP.GetLowSamplingMode(pins));

  // Trigger

  // Miscellaneous
  DSP.SetFunction(pins, DSP_FUNCTION_DC);
  CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(pins));

  // Waveform
  DSP.DefineSineWaveform("sine", pins, 1.0, 0.0, 100e3, 0.0, 1024);
  DSP.SetRange("sine", 1.0);
  DSP.LoadWaveform("sine");
  DSP.SetBandRejectFilter("sine", DSP_FILTER_BAND_REJECT);
  DSP.SetFilter("sine", DSP_FILTER_BANDPASS, 1.0);
  DSP.Select("sine", pins);
  DSP.Prepare();
  CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetBandRejectFilter("sine", pins));
  CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetFilter("sine", pins));
  CHECK_CLOSE(DBL_MAX, DSP.GetFilterFrequency("sine", pins), 1e-10);
  DSP.SetFilter("sine", DSP_FILTER_NOISE, 1.0);
  DSP.Select("sine", pins, 0, 1024);
  DSP.Prepare();
  CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetFilter("sine", pins));
  CHECK_CLOSE(DBL_MAX, DSP.GetFilterFrequency("sine", pins), 1e-10);

  // NullPin PinType test
  DSP.DefineSineWaveform("sineNullPin", nullPins, 1.0, 0.0, 100e3, 0.0, 1024);
  DSP.LoadWaveform("sineNullPin");
  DSP.Select("sineNullPin", nullPins);
  DSP.Prepare();
  DSP.Start(nullPins);
  DSP.Stop(nullPins);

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
  // no direct constraints for loop count (max unsigned long)
  DSP.SetResolution(pins, DSP_RESOLUTION_HR); // revert to default resolution
  DSP.GetConstraints(pins, DSP_CONSTR_SAMPLE_RATE, fmax, fmin);
  CHECK_EQUAL( 16e3, fmin);
  CHECK_EQUAL(768e3, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_RANGE, fmax, fmin);
  CHECK_EQUAL(-10.0, fmin);
  CHECK_EQUAL( 10.0, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_FILTER_FREQUENCY, fmax, fmin);
  CHECK_EQUAL(    0, fmin);
  CHECK_EQUAL(DBL_MAX, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_OFFSET, fmax, fmin);
  CHECK_EQUAL(-10.0, fmin);
  CHECK_EQUAL( 10.0, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_STATIC_DC_OUTPUT, fmax, fmin);
  CHECK_EQUAL(-10.0, fmin);
  CHECK_EQUAL( 10.0, fmax);

  DSP.SetResolution(pins, DSP_RESOLUTION_HS);
  DSP.GetConstraints(pins, DSP_CONSTR_SAMPLE_RATE, fmax, fmin);
  CHECK_EQUAL(  0.0, fmin);
  CHECK_EQUAL(250e6, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_RANGE, fmax, fmin);
  CHECK_EQUAL(-3.3, fmin);
  CHECK_EQUAL( 3.3, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_FILTER_FREQUENCY, fmax, fmin);
  CHECK_EQUAL(   0, fmin);
  CHECK_EQUAL(DBL_MAX, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_OFFSET, fmax, fmin);
  CHECK_EQUAL(-3.4, fmin);
  CHECK_EQUAL( 3.4, fmax);
  DSP.GetConstraints(pins, DSP_CONSTR_STATIC_DC_OUTPUT, fmax, fmin);
  CHECK_EQUAL(-3.4, fmin);
  CHECK_EQUAL( 3.4, fmax);
}

// Negative tests of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   dspAwgmwEUT.ut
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
    DSPConnectModeM1D cmod = DSP.GetConnectMode(pins, paths[pdx]);
    CHECK(cmod == (int)UTL_VOID_VALUE);
  }
  DSP.SetResolution(pins, DSP_RESOLUTION_HR);
  DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE_SHORTED);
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

  DSP.SetResolution(pins, DSP_RESOLUTION_HR);
  DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND);
  DSP.SetCommonModeOffset(pins, 1.0); // invalid CMM-Mode
  DSP.SetOffsetMode(pins, DSP_OFFSET_DUT);
  DSP.SetCommonModeOffset(pins, 1.0); // invalid CMM-Mode
  DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL);
  DSP.SetCommonModeOffset(pins, 11.0); // invalid CMM
  DSP.SetOffsetMode(pins, DSP_OFFSET_DUT_REF);
  DSP.SetCommonModeOffset(pins, 11.0); // invalid CMM
  DSP.SetStaticDCOutput(pins, 10.0);
  DSP.SetCommonModeOffset(pins, 2.0); // invalid CMM-DC
  DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL);
  DSP.SetCommonModeOffset(pins, 2.0); // invalid CMM-DC
  // No test against DUTImpedance in HR

  DSP.SetResolution(pins, DSP_RESOLUTION_HS);
  DSP.SetOffsetMode(pins, DSP_OFFSET_DUT);
  DSP.SetCommonModeOffset(pins, 1.0); // invalid CMM-Mode
  DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL);
  DSP.SetStaticDCOutput(pins, 0.0);
  DSP.SetDUTImpedance(pins, 50.0);
  DSP.SetCommonModeOffset(pins, 2.0); // invalid CMM-DC-TERM
  DSP.SetOffsetMode(pins, DSP_OFFSET_DUT_REF);
  DSP.SetCommonModeOffset(pins, 2.0); // invalid CMM-DC-TERM
  DSP.SetDUTImpedance(pins, DBL_MAX); // restore
  DSP.SetStaticDCOutput(pins, 3.0);
  DSP.SetCommonModeOffset(pins, 2.0); // invalid CMM-DC
  DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL);
  DSP.SetCommonModeOffset(pins, 2.0); // invalid CMM-DC
  DSP.SetStaticDCOutput(pins, 0.0); // restore
  DSP.SetCommonModeOffset(pins, -3.5); // invalid CMM
  DSP.SetOffsetMode(pins, DSP_OFFSET_DUT_REF);
  DSP.SetCommonModeOffset(pins, -3.5); // invalid CMM
  DSP.SetCommonModeOffset(pins, 0.0); // restore
  DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND);
  DSP.SetCommonModeOffset(pins, 1.0); // invalid CMM-Mode
  DSP.SetGain(pins, 0.0, DSP_ANALOG_GAIN);
  FloatM1D gain = DSP.GetGain(pins, DSP_ANALOG_GAIN);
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

//     This syntax no longer exists.  See CLOCK.Set etc.    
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
  DSPQInversionM1D inv = DSP.GetQInversion(pins);
  CHECK(inv == (int)UTL_VOID_VALUE);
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
  UnsignedM1D dec = DSP.GetDecimationRatio(pins);
  CHECK(dec == (unsigned)UTL_VOID_VALUE);
}

TEST(NegativeTestsSampling)
{
  DumpDebug0("NegativeTestsSampling");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  DSP.EnableLowPrecisionMode(pins);
  DSP.DisableLowPrecisionMode(pins);
  BoolM1D mod = DSP.GetLowPrecisionMode(pins);
  CHECK(mod == (int)UTL_VOID_VALUE);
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
      ConnectStateM1D st = DSP.GetTriggerConnectState(pins, type);
      CHECK(st == (int)UTL_VOID_VALUE);
      DSPTriggerSourceM1D src = DSP.GetTriggerSource(pins, type);
      CHECK(src == (int)UTL_VOID_VALUE);
      DSPTriggerEventM1D ev = DSP.GetTriggerEvent(pins, type);
      CHECK(ev == (int)UTL_VOID_VALUE);
      StringM1D sref = DSP.GetTriggerSyncRef(pins, type);
      CHECK(sref == "");

      DSP.DisconnectTrigger(pins, type);
    }
  }

  DSP.SetTriggerDelay(pins, 0.0);
  FloatM1D del = DSP.GetTriggerDelay(pins);
  CHECK(del == UTL_VOID_VALUE);
  DSP.GenerateInternalTriggers(pins);
}

TEST(NegativeTestsMiscellaneous)
{
  DumpDebug0("NegativeTestsMiscellaneous");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  DSP.Wait(pins);

  enum { DSPSequencerFlagSize = 9 };
  for (int sdx = 0; sdx < DSPSequencerFlagSize; ++sdx) {
    DSP_SEQUENCER_FLAG seq = static_cast<DSP_SEQUENCER_FLAG>(sdx);
    DSP.SetSequencerFlag(pins, seq, UTL_VOID);
    DSP.WaitForSequencerFlag(pins, seq, UTL_VOID); // issues 2 exceptions: Wait and Flag
  }
  DSP.ReadSequencerFlag(pins, UTL_VOID);
  DSP.ReadAllSequencerFlags(pins);
  DSP.SetInvalidMeasureValue(pins, 0.0);
  FloatM1D val = DSP.GetInvalidMeasureValue(pins);
  CHECK(val == UTL_VOID_VALUE);

  DSP.SetResolution(pins, DSP_RESOLUTION_HR);
  DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL);
  DSP.SetStaticDCOutput(pins, 11.0); // invalid DC
  DSP.SetCommonModeOffset(pins, 5.0);
  DSP.SetStaticDCOutput(pins, 8.0); // invalid CMM-DC
  // No test against DUTImpedance in HR
  DSP.SetResolution(pins, DSP_RESOLUTION_HS);
  DSP.SetCommonModeOffset(pins, 0.0);
  DSP.SetDUTImpedance(pins, 50.0);
  DSP.SetStaticDCOutput(pins, 2.0); // invalid CMM-DC-TERM
  DSP.SetDUTImpedance(pins, DBL_MAX); // restore
  DSP.SetCommonModeOffset(pins, 3.0);
  DSP.SetStaticDCOutput(pins, 2.0); // invalid CMM-DC
  DSP.SetCommonModeOffset(pins, 0.0); // restore
  DSP.SetStaticDCOutput(pins, -3.5); // invalid DC
  DSP.SetStaticDCOutput(pins, 0.0); // restore
  DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND);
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
  //DSP.GetWaveformType(wavename);
  //DSP.SetSamplesPerPoint(wavename, 0, DSP_MEASURE_SAMPLES);
  //DSP.GetSamplesPerPoint(wavename);
  //DSP.GetMeasureMode(wavename);
  //DSP.SetUTPAveraging(wavename, 0);
  //DSP.GetUTPAveraging(wavename);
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
  DSP.LoadNormalizedWaveform("arbiComplex", samples); // exception thrown here
  DSP.LoadNormalizedWaveform("arbiComplex", samples, false); // exception thrown here
  DSP.Select("arbiComplex", pins); // no exception thrown
  DSP.Prepare(); // exception thrown here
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

  DSP.DefineSineWaveform("sineHsOddPoints", pins, 1.0, -0.5, 100e3, 0.0, 9);
  DSP.LoadWaveform("sineHsOddPoints"); // invalid odd points

  DSP.SetResolution(pins, DSP_RESOLUTION_HR);
  DSP.DefineSineWaveform("sineUsingArbi", pins, -100.0, -50.0, 1e12, 0.25, (1 << 21) + 1);
  DSP.LoadWaveform("sineUsingArbi", samples); // exception thrown here
  DSP.LoadWaveform("sineUsingArbi", samples, false); // exception thrown here
  DSP.LoadNormalizedWaveform("sineUsingArbi", samples); // exception thrown here
  DSP.LoadNormalizedWaveform("sineUsingArbi", samples, false); // exception thrown here
  DSP.SetSampleRate("sineUsingArbi", 100e3);
  DSP.Select("sineUsingArbi", pins); // no exception thrown
  DSP.Prepare(); // no load exception thrown here
  DSP.LoadWaveform("sineUsingArbi"); // invalid amplidute, frequency, nb pts exceptions, dc offset
  // rest (range, samplerate, filters...) tested with arbi and sine
  DSP.DeleteAllWaveforms();

  DSP.DefineSineWaveform("sinehr", pins, 100.0, -50.0, -1.0, 100.0, 1024);
  DSP.LoadWaveform("sinehr", samples); // exception thrown here
  DSP.LoadWaveform("sinehr", samples, false); // exception thrown here
  DSP.LoadNormalizedWaveform("sinehr", samples); // exception thrown here
  DSP.LoadNormalizedWaveform("sinehr", samples, false); // exception thrown here
  DSP.Select("sinehr", pins);
  DSP.Prepare(); // no load exception thrown here
  DSP.LoadWaveform("sinehr"); // invalid sample rate = freq * nbpts, range = max(ampli), dc offset
  // rest (filters...) tested with arbi
  // retest with other resolution
  DSP.SetResolution(pins, DSP_RESOLUTION_HS);
  DSP.DefineSineWaveform("sinehs", pins, 100.0, -50.0, -1.0, 100.0, 1024);
  DSP.Select("sinehs", pins);
  DSP.Prepare(); // no load exception thrown here
  DSP.LoadWaveform("sinehs"); // invalid sample rate = freq * nbpts, range = max(ampli), dc offset
  // rest (filters...) tested with arbi

  DSP.SetResolution(pins, DSP_RESOLUTION_HR);
  DSP.DefineSineWaveform("sineHrSinglePoint", pins, 1.0, -0.5, 100e3, 0.0, 1);
  DSP.LoadWaveform("sineHrSinglePoint"); // reports error since there is only one point in the waveform
  DSP.SetResolution(pins, DSP_RESOLUTION_HS); // need to revert back to high-speed for the remainder of the tests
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

  DSP.DefineRampWaveform("ramp", pins, -103.5, 100.25, (1 << 21) + 2);
  DSP.LoadWaveform("ramp", samples); // exception thrown here
  DSP.LoadWaveform("ramp", samples, false); // exception thrown here
  DSP.LoadNormalizedWaveform("ramp", samples); // exception thrown here
  DSP.LoadNormalizedWaveform("ramp", samples, false); // exception thrown here
  DSP.Select("ramp", pins);
  DSP.Prepare(); // no load exception thrown here
  DSP.LoadWaveform("ramp"); // invalid range: start/stop levels

  DSP.DefineRampWaveform("rampHsOddPoints", pins, -1.0, 0.5, 9);
  DSP.LoadWaveform("rampHsOddPoints"); // invalid odd points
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

  DSP.DefineTriangleWaveform("triangleOddPoints", pins, -103.5, 100.25, 1); // throw points not even exception
  DSP.DefineTriangleWaveform("triangle", pins, -103.5, 100.25, 10);
  DSP.LoadWaveform("triangle", samples); // exception thrown here
  DSP.LoadWaveform("triangle", samples, false); // exception thrown here
  DSP.LoadNormalizedWaveform("triangle", samples); // exception thrown here
  DSP.LoadNormalizedWaveform("triangle", samples, false); // exception thrown here
  DSP.Select("triangle", pins);
  DSP.Prepare(); // no load exception thrown here
  DSP.LoadWaveform("triangle"); // invalid range: start/peak levels
  DSP.DeleteAllWaveforms();
}

TEST(NegativeTestsWaveformArbi)
{
  DumpDebug0("NegativeTestsWaveformArbi");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pinGroupPN");

  DSP.DefineWaveform("arbi", pins);
  DSP.LoadWaveform("arbi"); // exception thrown here
  DSP.LoadWaveform("arbi", BoolS(false)); // exception thrown here
  DSP.SetRange("arbi", 100.0);
  FloatM1D badSamplesHS((1 << 21) + 2, 1e5);
  DSP.LoadWaveform("arbi", badSamplesHS); // invalid pts, range, range of data
  DSP.LoadNormalizedWaveform("arbi", badSamplesHS); // invalid pts, range, range of data
  FloatM1D OddNumSamplesHS(0, 0.0);
  DSP.LoadWaveform("arbi", OddNumSamplesHS); // invalid pts, range, range of data, odd points
  DSP.Select("arbi", pins);
  DSP.Prepare(); // no load exception thrown here
  DSP.SetRange("arbi", 2.5);
  FloatM1D samples(1024, 0.0);
  DSP.LoadWaveform("arbi", samples); // properly load wf
  DSP.SetSampleRate("arbi", 100e9);
  DSP.SetFilter("arbi", DSP_FILTER_BAND_REJECT, -1.0);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // invalid samplerate, filter type, filter freq
  DSP.SetFilter("arbi", DSP_FILTER_LOW_PASS, 1e6);
  FloatM noLcmRates(100e6);
  SITE firstSite = ActiveSites.Begin().GetValue();    
  
  noLcmRates[(SITE)(firstSite+1)] /= 3;
  DSP.SetSampleRate("arbi", noLcmRates);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // no common dds clock -> invalid samplerates
  DSP.SetSampleRate("arbi", 100e6);
  enum { BRFilterSize = 3};
  DSP_FILTER_TYPE BRFilter[BRFilterSize] = {DSP_FILTER_LOW_PASS, DSP_FILTER_BANDPASS, DSP_FILTER_NOISE};
  for (int idx = 0; idx < BRFilterSize; ++idx) {
    DSP.SetBandRejectFilter("arbi", BRFilter[idx]);
    DSP.Select("arbi", pins);
    DSP.Prepare(); // band reject filter exception thrown here
  }
  DSP.SetBandRejectFilter("arbi", DSP_FILTER_BYPASS);
  DSP.SetDUTImpedance(pins, 100.0);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // cannot change dutimp between load & prepare
  DSP.SetDUTImpedance(pins, DBL_MAX);
  // retest with other resolution
  DSP.SetResolution(pins, DSP_RESOLUTION_HR);
  DSP.SetPoints("arbi", (1 << 21) + 1);
  DSP.SetRange("arbi", 100.0);
  DSP.SetLoopCount("arbi", 50);
  DSP.Select("arbi", pins);
  DSP.Prepare(); // cannot change res, pts, range, loop between load & prepare
  FloatM1D badSamplesHR((1 << 20) + 1, 1e5);
  DSP.LoadWaveform("arbi", badSamplesHR); // invalid pts, range, range of data
  DSP.LoadNormalizedWaveform("arbi", badSamplesHR); // invalid pts, range, range of data
  DSP.SetRange("arbi", 2.5);
  DSP.LoadWaveform("arbi", samples); // properly load wf
  DSP.Select("arbi", pins);
  DSP.Prepare(); // invalid samplerate, filter freq exception thrown here

  // cannot test samplesPerPoints nor measureMode as codes are only in gen dsp

  FloatM2D data;
  DSP.ReadWaveform("arbi", pins, data, FloatM2D(UTL_VOID)); // throws 2 exceptions read and data
  DSP.ReadWaveform("arbi", pins, UTL_VOID, UTL_VOID, data, FloatM2D(UTL_VOID)); // throws 2 exceptions read and pin/data size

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
  DSP.DefineSineWaveform("sine", pins, 1.0, 0.0, 100e3, 0.0, 1024);
  DSP.SetRange("sine", 1.0);
  DSP.LoadWaveform("sine");
  DSP.Select("sine", pins);
  DSP.Start(pins); // no wf prepared
  DSP.DeleteAllWaveforms();
  DSP.ReadOverrangeFlag(pins);

  dvrMgr->SetExtendedValidation(true);
  EV_CURTP->SetExtendedValidationMode(true);

  DSP.DefineSineWaveform("mysine", pins, 1.0, 1.0, 100e3, 0.0, 1024);
  DSP.SetRange("mysine", 1.0);
  DSP.LoadWaveform("mysine");
  DSP.Select("mysine", pins);
  DSP.Prepare();
  DSP.Select("mysine", pins);
  DSP.Prepare(); // extended validation warning

  DSP.DefineSineWaveform("mysine2", pins, 1.0, 1.0, 100e3, 0.0, 1024);
  DSP.SetRange("mysine2", 1.0);
  DSP.LoadWaveform("mysine2");
  DSP.Select("mysine2", pins);
  DSP.Prepare(); // extended validation warning
  DSP.DeleteWaveform("mysine"); // clears the prepared/started resources

  DSP.Select("mysine2", pins);
  DSP.Prepare();
  DSP.Start(pins);
  DSP.Select("mysine2", pins);
  DSP.Prepare();
  DSP.Select("mysine2", pins);
  DSP.Prepare(); // extended validation warning
  DSP.DeleteWaveform("mysine2");

  dvrMgr->SetExtendedValidation(false);
  EV_CURTP->SetExtendedValidationMode(false);

  DSP.Initialize(pins);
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
    DSP.GetMarkerState(pins, marker); // issues 2 exceptions: marker and state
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
  enum { DSPResolutionSize = 2, DSPConnectPathSize = 2, DSPConnectModeSize = 4, DSPConnectDzSize = 2, DSPConnectImpSize = 4 };
  DSP_RESOLUTION ress[DSPResolutionSize] = { DSP_RESOLUTION_HR, DSP_RESOLUTION_HS };
  DSP_CONNECT_PATH paths[DSPConnectPathSize] = { DSP_TO_DUT, DSP_LOOPBACK };
  DSP_CONNECT_MODE modes[DSPConnectModeSize] = { DSP_MODE_SE, DSP_MODE_SE_REMOTE, DSP_MODE_DIFF, DSP_MODE_DIFF_REMOTE };

  for (int rdx = 0; rdx < DSPResolutionSize; ++rdx) {
    // test DSP.SetResolution(PinML, resolution)
    DSP.SetResolution(pins, ress[rdx]);
    CHECK_EQUAL(ress[rdx], DSP.GetResolution(pins));

    for (int pdx = 0; pdx < DSPConnectPathSize; ++pdx)
      for (int mdx = 0; mdx < DSPConnectModeSize; ++mdx) {
        if ((modes[mdx] == DSP_MODE_SE_REMOTE || modes[mdx] == DSP_MODE_DIFF_REMOTE) &&
            (ress[rdx] == DSP_RESOLUTION_HS || paths[pdx] == DSP_LOOPBACK))
          continue; // not supported: tested in NegativeTests
        // test DSP.Connect(PinML, path, mode)
        // test DSP.Connect(PinML, path, mode, method), called by previous
        DSP.Connect(pins, paths[pdx], modes[mdx]);
        CHECK_EQUAL(CONNECT_ON, DSP.GetConnectState(pins, paths[pdx]));
        CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, paths[(pdx + 1) % 2]));
        CHECK_EQUAL(modes[mdx], DSP.GetConnectMode(pins, paths[pdx]));
        //CHECK_EQUAL(DSP_MODE_SE, DSP.GetConnectMode(pins, paths[(pdx + 1) % 2]));

        if ((modes[mdx] == DSP_MODE_SE_REMOTE || modes[mdx] == DSP_MODE_DIFF_REMOTE) &&
            ress[rdx] == DSP_RESOLUTION_HR && paths[pdx] == DSP_TO_DUT) {
          DSP.SetResolution(pins, DSP_RESOLUTION_HS);
          CHECK_EQUAL(CONNECT_ON, DSP.GetConnectState(pins, paths[pdx]));
          CHECK_EQUAL(CONNECT_OFF, DSP.GetConnectState(pins, paths[(pdx + 1) % 2]));
          CHECK_EQUAL(modes[mdx - 1], DSP.GetConnectMode(pins, paths[pdx]));
          DSP.SetResolution(pins, ress[rdx]);
        }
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
    SITE firstSite = ActiveSites.Begin().GetValue();          
    for (int idx = 0; idx < numPinsP; ++idx) {
      PinM pin(pinsP[idx]);
      DumpDebug1M("Connect", pin);
      for (int pdx = 0; pdx < DSPConnectPathSize; ++pdx)
        for (int mdx = 0; mdx < DSPConnectModeSize; ++mdx) {
          if ((modes[mdx] == DSP_MODE_SE_REMOTE || modes[mdx] == DSP_MODE_DIFF_REMOTE) &&
              (ress[rdx] == DSP_RESOLUTION_HS || paths[pdx] == DSP_LOOPBACK))
            continue; // not supported: tested in NegativeTests
          // test DSP.Connect(PinM, path, mode)
          // test DSP.Connect(PinML, path, mode, method), called by previous
          DSP.Connect(pin, paths[pdx], modes[mdx]);
          ConnectStateM1D state(numPinsP, CONNECT_OFF);
          DSPConnectModeM1D mode(numPinsP, DSP_MODE_SE);
          state[firstSite][idx] = CONNECT_ON;
          state[(SITE)(firstSite+1)][idx] = CONNECT_ON;
          mode[firstSite][idx] = modes[mdx];
          mode[(SITE)(firstSite+1)][idx] = modes[mdx];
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
    CHECK_EQUAL(imps[mdx], DSP.GetDUTImpedance(pins));
  }
  SITE firstSite = ActiveSites.Begin().GetValue();      
  // test multisite
  FloatM1D impM1D(numPins, DBL_MAX); // P and N must match
  impM1D[firstSite][0] = 100.0; // 1P 
  impM1D[firstSite][1] = 100.0; // 1N
  impM1D[firstSite][2] = 50.0;  // 2P
  impM1D[firstSite][3] = 50.0;  // 2N
  impM1D[(SITE)(firstSite+1)][2] = 100.0; // 4P
  impM1D[(SITE)(firstSite+1)][3] = 100.0; // 4N
  DSP.SetDUTImpedance(pins, impM1D);
  CHECK_EQUAL(impM1D, DSP.GetDUTImpedance(pins));
  CHECK_EQUAL(impM1D[0], DSP.GetDUTImpedance(pins[0]));
  DSP.SetDUTImpedance(pins, DBL_MAX);
}

// Test the Offset routines
TEST(Offset)
{
  DumpDebug0("Offset");
  // run both on simulator and tester

  PinML pins("pinGroupPN");

  // resolution must be preset/set prior to SetOffsetMode, SetCommonModeOffsetcalls
  // whenever resolution changes, SetOffsetMode must be called
  enum { DSPResolutionSize = 2, DSPOffsetModeSize = 4, DSPGainSize = 3 };
  DSP_RESOLUTION ress[DSPResolutionSize] = { DSP_RESOLUTION_HR, DSP_RESOLUTION_HS };
  DSP_OFFSET_MODE modes[DSPOffsetModeSize] = { DSP_OFFSET_GROUND, DSP_OFFSET_DUT, DSP_OFFSET_DUT_REF, DSP_OFFSET_INTERNAL };
  double gains[DSPGainSize] = { 0.5, 0.75, 1.0 }; 
  SITE firstSite = ActiveSites.Begin().GetValue();    

  for (int rdx = 0; rdx < DSPResolutionSize; ++rdx) {
    DSP.SetResolution(pins, ress[rdx]);

    DumpDebug1ML("OffsetMode");
    for (int mdx = 0; mdx < DSPOffsetModeSize; ++mdx) {
      // test DSP.SetOffsetMode(PinML, mode)
      DSP.SetOffsetMode(pins, modes[mdx]);
      CHECK_EQUAL(modes[mdx], DSP.GetOffsetMode(pins));
    }

    DumpDebug1ML("CommonModeOffset");
    // test DSP.SetCommonModeOffset(PinML, offset);
    DSP.SetOffsetMode(pins, DSP_OFFSET_DUT_REF);
    DSP.SetCommonModeOffset(pins, 0.5);
    CHECK_CLOSE(0.5, DSP.GetCommonModeOffset(pins), 1e-10);
    DSP.SetOffsetMode(pins, DSP_OFFSET_DUT);
    CHECK_EQUAL(0.0, DSP.GetCommonModeOffset(pins));
    DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(pins, 0.5);
    CHECK_CLOSE(0.5, DSP.GetCommonModeOffset(pins), 1e-10);
    DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND);
    CHECK_EQUAL(0.0, DSP.GetCommonModeOffset(pins));

    // test using single pin
    FloatM offsetM(-0.1);
    offsetM[firstSite] = 1.2;
    /*int idx = 0;
    for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++(++pItr), idx += 2)
      PinM pin(*pItr);*/
    for (int idx = 0; idx < pins.GetNumPins(); idx += 2) {
      PinM pin(pins[idx]);

      DumpDebug1M("OffsetMode", pin);
      for (int mdx = 0; mdx < DSPOffsetModeSize; ++mdx) {
        // test DSP.SetOffsetMode(PinM, mode)
        DSP.SetOffsetMode(pin, modes[mdx]);
        DSPOffsetModeM1D mode(pins.GetNumPins(), DSP_OFFSET_GROUND);
        mode[firstSite][idx] = modes[mdx]; // P side
        mode[firstSite][idx + 1] = modes[mdx]; // N side
        mode[(SITE)(firstSite+1)][idx] = modes[mdx]; // P side
        mode[(SITE)(firstSite+1)][idx + 1] = modes[mdx]; // N side
        CHECK_EQUAL(mode, DSP.GetOffsetMode(pins));

        // test by site ?
        DSP.SetOffsetMode(pin, DSP_OFFSET_GROUND);
      }

      // test DSP.SetCommonModeOffset(PinM, offset);
      DumpDebug1M("CommonModeOffset", pin);
      FloatM1D offsetM1D(pins.GetNumPins(), 0.0);
      offsetM1D[firstSite][idx] = offsetM[firstSite];
      offsetM1D[firstSite][idx + 1] = offsetM[firstSite];
      offsetM1D[(SITE)(firstSite+1)][idx] = offsetM[(SITE)(firstSite+1)];
      offsetM1D[(SITE)(firstSite+1)][idx + 1] = offsetM[(SITE)(firstSite+1)];
      DSP.SetOffsetMode(pin, DSP_OFFSET_INTERNAL);
      DSP.SetCommonModeOffset(pin, offsetM);
      CHECK_CLOSE(offsetM1D, DSP.GetCommonModeOffset(pins), 1e-10);
      DSP.SetOffsetMode(pin, DSP_OFFSET_GROUND);
    }
  }

  int gainIdx(0);
  for ( ; gainIdx < DSPGainSize; ++gainIdx) {
    DSP.SetGain(pins, gains[gainIdx]);
    CHECK_EQUAL(gains[gainIdx], DSP.GetGain(pins, DSP_DIGITAL_GAIN)); 
  } 
  for (gainIdx = 0; gainIdx < DSPGainSize; ++gainIdx) {
    DSP.SetGain(pins, gains[gainIdx], DSP_DIGITAL_GAIN);
    CHECK_EQUAL(gains[gainIdx], DSP.GetGain(pins, DSP_DIGITAL_GAIN)); 
  }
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
  // run on simulator only
  if (!isSim())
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

    /*if (event != DSP_TRIGGER_HIGH && event != DSP_TRIGGER_LOW) {
      DSP.ConnectDUTTrigger(pins, DSP_TRIGGER_STEP, event);
      CHECK_EQUAL(CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
      SPR129165 CHECK_EQUAL(CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_STEP));
      CHECK_EQUAL(DSP_TRIGGER_INTERNAL, DSP.GetTriggerSource(pins, DSP_TRIGGER_START));
      SPR129165 CHECK_EQUAL(DSP_TRIGGER_DUT, DSP.GetTriggerSource(pins, DSP_TRIGGER_STEP));
      CHECK_EQUAL(DSP_TRIGGER_HIGH, DSP.GetTriggerEvent(pins, DSP_TRIGGER_START));
      SPR129165 CHECK_EQUAL(event, DSP.GetTriggerEvent(pins, DSP_TRIGGER_STEP));
      CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
      SPR129165 CHECK_EQUAL("", DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_STEP));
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

  // Set with different values per pin and site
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
  CHECK_EQUAL(DBL_MAX, DSP.GetDUTImpedance(pins));
  CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));
  // Offset
  CHECK_EQUAL(DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins));
  CHECK_CLOSE(0.0, DSP.GetCommonModeOffset(pins), 1e-10);
  // Sample Clock
  CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(pins));
  CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pins));
  // Interpolation
  CHECK_EQUAL(1, DSP.GetInterpolationRatio(pins));
  CHECK_EQUAL(false, DSP.GetInterpolationMode(pins));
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
  // no timeout
  CHECK_EQUAL(1.0, DSP.GetTimeout()); // DMD def is 1.0
  CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(pins));
  // Waveform
  // cannot test max rate, bypass filters, max range, loop infinite (0), clear wf mem because they are either waveform dependant or there are no Get

  // test DSP.SetTimeout(timeout)
  // test DSP.GetTimeout()
  enum { DSPMiscTimeoutSize = 3 };
  double timeouts[DSPMiscTimeoutSize] = { 0.0, 2.0, 1.0 };
  for (int tdx = 0; tdx < DSPMiscTimeoutSize; ++tdx) {
    DSP.SetTimeout(timeouts[tdx]);
    CHECK_EQUAL(timeouts[tdx], DSP.GetTimeout());
  }

  // resolution must be preset/set prior to SetStaticDCOutput
  enum { DSPResolutionSize = 2 };
  DSP_RESOLUTION ress[DSPResolutionSize] = { DSP_RESOLUTION_HR, DSP_RESOLUTION_HS };
  for (int rdx = 0; rdx < DSPResolutionSize; ++rdx) {
    DSP.SetResolution(pins, ress[rdx]);

    DumpDebug1ML("StaticDCOutput");
    // test DSP.SetStaticDCOutput(PinML, staticDc);
    DSP.SetStaticDCOutput(pins, 0.5);
    // no get to check
  }
  DSP.SetStaticDCOutput(pins, 0.0);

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
  // test DSP.LoadWaveform(wave);
  // test DSP.SetSampleRate(wave, rate);
  // test DSP.LoadWaveform(wave);
  // test DSP.LoadWaveform(wave, scaling); // noop for scaling, same as previous
  // test DSP.LoadWaveform(wave, data);
  // test DSP.LoadWaveform(wave, data, scaling); // noop for scaling, same as previous
  // test DSP.LoadNormalizedWaveform(wave, data);
  // test DSP.LoadNormalizedWaveform(wave, data, scaling); // noop for scaling, same as previous
  // test DSP.SetBandRejectFilter(wave, filterType);
  // test DSP.SetFilter(wave, filterType, frequency);
  // test DSP.SetRange(wave, range);
  // test DSP.SetLoopCount(wave, count);
  // test DSP.Select(wave, PinML)
  // DSP.Prepare()
  // test DSP.GetPoints(wave);
  // test DSP.GetSampleRate(wave, PinML);
  // test DSP.GetBandRejectFilter(wave);
  // test DSP.GetFilter(wave, PinML);
  // test DSP.GetFilterFrequency(wave, PinML);
  // test DSP.GetRange(wave, PinML);
  // test DSP.GetLoopCount(wave);

  // test DSP.DefineWaveform(wave, PinML)
  DumpDebug1ML("Arbi");
  FloatM1D samples(1024, 1.0);
  samples.SetValue(0, -1.0);
  struct ArbiParams {
    bool isHR;
    char const *const name;
    double srate;
    double range;
    unsigned points;
    double filter;
    unsigned loop;
    FloatM1D samples;
  };
  ArbiParams normArbi[] = {
    {false, "arbiHSFilterSwitch", 100e6, 1.5, 1024, 51e6, 10, samples},
    {false, "arbiHS",             100e6, 0.5, 1024, 49e6, 10, samples},
    {true,  "arbiHR",             100e3, 9.5, 1024, 100e3, 3, samples},
    {true,  "arbiHROdd",          100e3, 0.5, 1023, 100e3, 3, samples.Slice(0, 1022)}};
  for (int idx = 0; idx < 4; ++idx) {
    DSP.SetResolution(pins, (normArbi[idx].isHR) ? DSP_RESOLUTION_HR : DSP_RESOLUTION_HS);

    DSP.DefineWaveform(normArbi[idx].name, pins);
    CHECK_EQUAL(DSP_WAVEFORM_REAL, DSP.GetWaveformType(normArbi[idx].name));
    // There are no defaults for the following, so they must be set
    DSP.SetRange(normArbi[idx].name, normArbi[idx].range);
    DSP.LoadNormalizedWaveform(normArbi[idx].name, normArbi[idx].samples);
    DSP.SetSampleRate(normArbi[idx].name, normArbi[idx].srate);
    DSP.Select(normArbi[idx].name, pins);
    DSP.Prepare();
    // defaults
    CHECK_EQUAL(normArbi[idx].points, DSP.GetPoints(normArbi[idx].name));
    CHECK_CLOSE(normArbi[idx].srate, DSP.GetSampleRate(normArbi[idx].name, pins), 1e-6);
    CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetBandRejectFilter(normArbi[idx].name, pins));
    CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetFilter(normArbi[idx].name, pins));
    CHECK_CLOSE(DBL_MAX, DSP.GetFilterFrequency(normArbi[idx].name, pins), 1e-10);
    CHECK_CLOSE(normArbi[idx].range, DSP.GetRange(normArbi[idx].name, pins), 1e-10);
    CHECK_EQUAL(0, DSP.GetLoopCount(normArbi[idx].name));
  }

  ArbiParams arbi[] = {
    {false, "arbiHSFilterSwitch", 100e6, 1.5, 1024, 51e6, 10, samples},
    {false, "arbiHS",             100e6, 1.5, 1024, 49e6, 10, samples},
    {true,  "arbiHR",             100e3, 9.5, 1024, 100e3, 3, samples},
    {true,  "arbiHROdd",          100e3, 9.5, 1023, 100e3, 3, samples.Slice(0, 1022)}};
  for (int idx = 0; idx < 4; ++idx) {
    DSP.SetResolution(pins, (arbi[idx].isHR) ? DSP_RESOLUTION_HR : DSP_RESOLUTION_HS);

    DSP.DefineWaveform(arbi[idx].name, pins);
    CHECK_EQUAL(DSP_WAVEFORM_REAL, DSP.GetWaveformType(arbi[idx].name));
    // There are no defaults for the following, so they must be set
    DSP.SetRange(arbi[idx].name, arbi[idx].range);
    DSP.SetFilter(arbi[idx].name, DSP_FILTER_LOW_PASS, arbi[idx].filter);
    DSP.SetLoopCount(arbi[idx].name, arbi[idx].loop);
    DSP.LoadWaveform(arbi[idx].name, arbi[idx].samples);
    DSP.SetSampleRate(arbi[idx].name, arbi[idx].srate);
    DSP.Select(arbi[idx].name, pins);
    DSP.Prepare();
    // defaults
    CHECK_EQUAL(arbi[idx].points, DSP.GetPoints(arbi[idx].name));
    CHECK_CLOSE(arbi[idx].srate, DSP.GetSampleRate(arbi[idx].name, pins), 1e-6);
    CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetBandRejectFilter(arbi[idx].name, pins));
    CHECK_CLOSE(arbi[idx].range, DSP.GetRange(arbi[idx].name, pins), 1e-10);

    CHECK_EQUAL(!idx ? DSP_FILTER_BYPASS : DSP_FILTER_LOW_PASS, DSP.GetFilter(arbi[idx].name, pins));
    CHECK_CLOSE(convertFilter(arbi[idx].isHR, arbi[idx].filter), DSP.GetFilterFrequency(arbi[idx].name, pins), 1e-10);
    CHECK_EQUAL(arbi[idx].loop, DSP.GetLoopCount(arbi[idx].name));
    DSP.Start(pins);
    DSP.Stop(pins);
  }

  // test DSP.DefineSineWaveform(wave, PinML, amplitude, offset, frequency, phase, points)
  // test DSP.GetSineAmplitude(wave);
  // test DSP.GetSineOffset(wave);
  // test DSP.GetSineFrequency(wave);
  // test DSP.GetSinePhase(wave);
  DumpDebug1ML("Sine");
  struct SineParams {
    bool isHR;
    char const *const name;
    double ampl;
    FloatM offset;
    double freq;
    double phase;
    unsigned points;
    double filter;
    unsigned loop;
  };
  SineParams sine[] = {
    {true,  "sineHR",        -4.9,  FloatM(1.0), 100.0, 0.25, 1024, 10e3, 10},
    {false, "sineHS",        -0.9, FloatM(-0.2),   1e3, 0.25, 1024, 49e6,  3},
    {true,  "sineHRArbi",    -4.9,  FloatM(1.0), 100.0, 0.25,  512, 10e3, 10},
    {true,  "sineHRArbiOdd", -4.9,  FloatM(1.0), 100.0, 0.25,  511, 10e3, 10}};
  for (int idx = 0; idx < 4; ++idx) {
    DSP.SetResolution(pins, (sine[idx].isHR) ? DSP_RESOLUTION_HR : DSP_RESOLUTION_HS);

    DSP.DefineSineWaveform(sine[idx].name, pins, FloatM(sine[idx].ampl), sine[idx].offset, FloatM(sine[idx].freq), FloatM(sine[idx].phase), UnsignedM(sine[idx].points));
    CHECK_EQUAL(DSP_WAVEFORM_SINEWAVE, DSP.GetWaveformType(sine[idx].name));
    DSP.SetRange(sine[idx].name, sine[idx].ampl);
    DSP.LoadWaveform(sine[idx].name);
    DSP.Select(sine[idx].name, pins);
    DSP.Prepare();
    // defaults
    CHECK_EQUAL(sine[idx].points, DSP.GetPoints(sine[idx].name));
    CHECK_CLOSE(sine[idx].freq * sine[idx].points, DSP.GetSampleRate(sine[idx].name, pins), 1e-6);
    CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetBandRejectFilter(sine[idx].name, pins));
    CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetFilter(sine[idx].name, pins));
    CHECK_CLOSE(DBL_MAX, DSP.GetFilterFrequency(sine[idx].name, pins), 1e-10);
    CHECK_CLOSE(((sine[idx].ampl < 0) ? -sine[idx].ampl : sine[idx].ampl), DSP.GetRange(sine[idx].name, pins), 1e-10);
    CHECK_EQUAL(0, DSP.GetLoopCount(sine[idx].name));
    CHECK_EQUAL(sine[idx].ampl, DSP.GetSineAmplitude(sine[idx].name));
    CHECK_EQUAL(sine[idx].offset, DSP.GetSineOffset(sine[idx].name));
    CHECK_EQUAL(sine[idx].freq, DSP.GetSineFrequency(sine[idx].name));
    CHECK_EQUAL(sine[idx].phase, DSP.GetSinePhase(sine[idx].name));

    DSP.SetFilter(sine[idx].name, DSP_FILTER_LOW_PASS, sine[idx].filter);
    DSP.SetLoopCount(sine[idx].name, sine[idx].loop);
    DSP.LoadWaveform(sine[idx].name);
    DSP.Select(sine[idx].name, pins);
    DSP.Prepare();
    CHECK_EQUAL(DSP_FILTER_LOW_PASS, DSP.GetFilter(sine[idx].name, pins));
    CHECK_CLOSE(convertFilter(sine[idx].isHR, sine[idx].filter), DSP.GetFilterFrequency(sine[idx].name, pins), 1e-10);
    CHECK_EQUAL(sine[idx].loop, DSP.GetLoopCount(sine[idx].name));
    DSP.Start(pins);
    DSP.Stop(pins);
  }

  // test DSP.DefineRampWaveform(wave, PinML, start, stop, points)
  // test DSP.GetRampStartLevel(wave);
  // test DSP.GetRampStopLevel(wave);
  // test DSP.DefineTriangleWaveform(wave, PinML, start, peak, points)
  // test DSP.GetTriangleStartLevel(wave);
  // test DSP.GetTrianglePeakLevel(wave);
  DumpDebug1ML("Ramp and Triangle");
  struct TriangleParams {
    bool isHR;
    bool isTriangle;
    char const *const name;
    double vmin;
    double vmax;
    double srate;
    double range;
    unsigned points;
    double filter;
    unsigned loop;
  };
  TriangleParams triangle[] = {
    {false, false, "rampHS",     -1.5,  1.2,  30e6, 2.9, 2048,  40e6, 10},
    {true,  false, "rampHR",      3.5, -1.2, 100e3, 5.1, 2048, 109e3,  3},
    {true,  false, "rampHROdd",   3.5, -1.2, 100e3, 5.1, 2047, 109e3,  3},
    {true,  true,  "triangleHR", -3.5,  7.2,  90e3, 9.9,  512,  99e3,  4},
    {false, true,  "triangleHS",  1.2, -1.1,  25e6, 2.4,  512,  35e6,  9}};
  for (int idx = 0; idx < 5; ++idx) {
    DSP.SetResolution(pins, (triangle[idx].isHR) ? DSP_RESOLUTION_HR : DSP_RESOLUTION_HS);

    if (triangle[idx].isTriangle)
      DSP.DefineTriangleWaveform(triangle[idx].name, pins, triangle[idx].vmin, triangle[idx].vmax, triangle[idx].points);
    else
      DSP.DefineRampWaveform(triangle[idx].name, pins, triangle[idx].vmin, triangle[idx].vmax, triangle[idx].points);
    CHECK_EQUAL((triangle[idx].isTriangle) ? DSP_WAVEFORM_TRIANGLE : DSP_WAVEFORM_RAMP, DSP.GetWaveformType(triangle[idx].name));
    // There are no defaults for the following, so they must be set
    DSP.SetSampleRate(triangle[idx].name, triangle[idx].srate);
    DSP.SetRange(triangle[idx].name, triangle[idx].range);
    DSP.LoadWaveform(triangle[idx].name);
    DSP.Select(triangle[idx].name, pins);
    DSP.Prepare();
    // defaults
    CHECK_EQUAL(triangle[idx].points, DSP.GetPoints(triangle[idx].name));
    CHECK_CLOSE(triangle[idx].srate, DSP.GetSampleRate(triangle[idx].name, pins), 1e-6);
    CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetBandRejectFilter(triangle[idx].name, pins));
    CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetFilter(triangle[idx].name, pins));
    CHECK_CLOSE(DBL_MAX, DSP.GetFilterFrequency(triangle[idx].name, pins), 1e-10);
    CHECK_CLOSE(triangle[idx].range, DSP.GetRange(triangle[idx].name, pins), 1e-10);
    CHECK_EQUAL(0, DSP.GetLoopCount(triangle[idx].name));
    CHECK_EQUAL(triangle[idx].vmin, (triangle[idx].isTriangle) ? DSP.GetTriangleStartLevel(triangle[idx].name) : DSP.GetRampStartLevel(triangle[idx].name));
    CHECK_EQUAL(triangle[idx].vmax, (triangle[idx].isTriangle) ? DSP.GetTrianglePeakLevel(triangle[idx].name) : DSP.GetRampStopLevel(triangle[idx].name));

    DSP.SetFilter(triangle[idx].name, DSP_FILTER_LOW_PASS, triangle[idx].filter);
    DSP.SetLoopCount(triangle[idx].name, triangle[idx].loop);
    DSP.LoadWaveform(triangle[idx].name);
    DSP.Select(triangle[idx].name, pins);
    DSP.Prepare();
    CHECK_EQUAL(triangle[idx].points, DSP.GetPoints(triangle[idx].name));
    CHECK_EQUAL(DSP_FILTER_LOW_PASS, DSP.GetFilter(triangle[idx].name, pins));
    CHECK_CLOSE(convertFilter(triangle[idx].isHR, triangle[idx].filter), DSP.GetFilterFrequency(triangle[idx].name, pins), 1e-10);
    CHECK_EQUAL(triangle[idx].loop, DSP.GetLoopCount(triangle[idx].name));
    DSP.Start(pins);
    DSP.Stop(pins);
  }

  // test DSP.GetWaveformNames(pinM);
  DumpDebug1ML("GetWaveformNames");
  StringS1D waveNames(13);
  int idx = -1;
  waveNames[++idx] = "triangleHR";
  waveNames[++idx] = "triangleHS";
  waveNames[++idx] = "arbiHR";
  waveNames[++idx] = "arbiHS";
  waveNames[++idx] = "rampHR";
  waveNames[++idx] = "rampHS";
  waveNames[++idx] = "sineHRArbi";
  waveNames[++idx] = "sineHRArbiOdd";
  waveNames[++idx] = "arbiHSFilterSwitch";
  waveNames[++idx] = "arbiHROdd";
  waveNames[++idx] = "sineHR";
  waveNames[++idx] = "sineHS";
  waveNames[++idx] = "rampHROdd";
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr)
	  if(!cmpStringS1Ds(waveNames, DSP.GetWaveformNames(*pItr))) 
			CHECK_EQUAL(waveNames, DSP.GetWaveformNames(*pItr));

  // test DSP.DeleteWaveform(wave);
  DSP.DeleteWaveform(waveNames[idx]);
  DSP.DeleteWaveform(waveNames[--idx]);
  waveNames.Resize(11);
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
  CHECK_EQUAL(DBL_MAX, DSP.GetDUTImpedance(pins));
  CHECK_EQUAL(DSP_CONFIG_DIRECT, DSP.GetConfiguration(pins));

  // Offset
  CHECK_EQUAL(DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins));
  CHECK_EQUAL(0.0, DSP.GetCommonModeOffset(pins));

  // Sample Clock
  CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(pins));
  CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pins));

  // Interpolation
  CHECK_EQUAL(1, DSP.GetInterpolationRatio(pins));
  CHECK_EQUAL(false, DSP.GetInterpolationMode(pins));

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
  CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(pins));

  // Waveform
  // no defaults for GetSampleRate, GetRange, GetBandRejectFilter, FilterFrequency
  // because UTL_VOID is returned if waveform is not prepared,
  // They will be checked at first prepared waveform in TEST(Waveform)
  // no defaults for GetPoints, Getfilter, GetLoopCount,
  // GetSineAmplitude, GetSineOffset, GetSineFrequency, GetSinePhase,
  // GetRampStartLevel, GetRampStopLevel,
  // GetTriangleStartLevel, GetTrianglePeakLevel
  // because it only returns value from generic Waveform object, no properties involved
}

// Test HUT for AWG on real tester
TEST(GrossTestBaselineOffset)
{
  DumpDebug0("GrossTestBaselineOffset");
  // run both on simulator and tester

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  // everything is duplicated for hf and lf to use scalar driver codes
  PinML awg1("pin1P");
  PinML awg2("pin2P");
  PinML allP;
  allP += awg1;
  allP += awg2;

  // Init all to default
  DumpDebug1ML("DSP.Initialize(allP)");
  DSP.Initialize(allP);

  DSP.SetResolution(awg1, DSP_RESOLUTION_HS); // must always be set 1st
  DSP.SetResolution(awg2, DSP_RESOLUTION_HR); // must always be set 1st

  // Connect
  DumpDebug1ML("DSP.Connect(allP, DSP_TO_DUT, DSP_MODE_DIFF)");
  DSP.Connect(allP, DSP_TO_DUT, DSP_MODE_DIFF);

  DumpDebug1ML("DSP.SetCommonModeOffset(allP, -0.5)");
  DSP.SetOffsetMode(allP, DSP_OFFSET_INTERNAL);
  FloatM offsetCmm(-0.5 V);
  DSP.SetCommonModeOffset(allP, offsetCmm);

  if (!isSim()) {
    std::cout << "\nView Static DC Output on scope for 10 seconds:"
              << "\n  DIFF pins 1, 3 = " << awg1 << ", offsetP = offsetN = " << offsetCmm << " V"
              << "\n  DIFF pins 2, 4 = " << awg2 << ", offsetP = offsetN = " << offsetCmm << " V" << std::endl;

    // run for 10 seconds
    if (isWaitHold()) {
      std::cout << "Hit Enter to continue" << std::endl;
      getchar();
    }
    else
      TIME.Wait(10);
  }

  // Static DC Output
  FloatM offsetDc1(1.0 V), offsetDc2(-1.0 V);
  DumpDebug1ML("DSP.SetStaticDCOutput(awg1,  1.0)");
  DSP.SetStaticDCOutput(awg1, offsetDc1);
  DumpDebug1ML("DSP.SetStaticDCOutput(awg2, -1.0)");
  DSP.SetStaticDCOutput(awg2, offsetDc2);

  if (!isSim()) {
    std::cout << "\nView Static DC Output on scope for 10 seconds:"
              << "\n  DIFF pins 1, 3 = " << awg1 << ", offsetP = " << (offsetCmm + offsetDc1) << "V, offsetN = " << (offsetCmm - offsetDc1) << " V"
              << "\n  DIFF pins 2, 4 = " << awg2 << ", offsetP = " << (offsetCmm + offsetDc2) << "V, offsetN = " << (offsetCmm - offsetDc2) << " V" << std::endl;

    // run for 10 seconds
    if (isWaitHold()) {
      std::cout << "Hit Enter to continue" << std::endl;
      getchar();
    }
    else
      TIME.Wait(10);
  }

  // DUT Impedance
  FloatM impedance(DBL_MAX);
  SITE firstSite = ActiveSites.Begin().GetValue();    
  
  impedance[(SITE)(firstSite+1)] = 50.0;
  DumpDebug1ML("DSP.SetDUTImpedance(allP, (0, 50))");
  DSP.SetDUTImpedance(allP, impedance);

  if (!isSim()) {
    std::cout << "\nView Static DC Output on scope for 10 seconds:"
              << "\n  DIFF pins 1, 3 = " << awg1 << ", no load: offsetP = " << ((offsetCmm + offsetDc1) * (1 + 50 / impedance)) << "V, offsetN = " << ((offsetCmm - offsetDc1) * (1 + 50 / impedance)) << " V"
              << "\n  DIFF pins 2, 4 = " << awg2 << ", any load, offsetP = " << (offsetCmm + offsetDc2) << "V, offsetN = " << (offsetCmm - offsetDc2) << " V" << std::endl;

    // run for 10 seconds
    if (isWaitHold()) {
      std::cout << "Hit Enter to continue" << std::endl;
      getchar();
    }
    else
      TIME.Wait(10);
  }
  DSP.SetOffsetMode(allP, DSP_OFFSET_GROUND);

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

TEST(GrossTestSine)
{
  DumpDebug0("GrossTestSine");
  // run both on simulator and tester

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  // everything is duplicated for hf and lf to use scalar driver codes
  PinML awg1("pin1P");
  PinML awg2("pin2P");

  // Init all to default
  DumpDebug1ML("DSP.Initialize(awg)");
  DSP.Initialize(awg1);
  DSP.Initialize(awg2);

  DSP.SetResolution(awg1, DSP_RESOLUTION_HS); // must always be set 1st
  DSP.SetResolution(awg2, DSP_RESOLUTION_HR); // must always be set 1st

  DSP.SetOffsetMode(awg1, DSP_OFFSET_INTERNAL);
  DSP.SetOffsetMode(awg2, DSP_OFFSET_INTERNAL);
  FloatM offset(-0.5 V);
  DSP.SetCommonModeOffset(awg1, offset);
  DSP.SetCommonModeOffset(awg2, offset);

  // Connect
  DumpDebug1ML("DSP.Connect(awg, DSP_TO_DUT, DSP_MODE_DIFF)");
  DSP.Connect(awg1, DSP_TO_DUT, DSP_MODE_DIFF);
  DSP.Connect(awg2, DSP_TO_DUT, DSP_MODE_DIFF);

  // Static DC Output
  DumpDebug1ML("DSP.SetStaticDCOutput(awg1,  1.0)");
  DSP.SetStaticDCOutput(awg1, 1.0);
  DumpDebug1ML("DSP.SetStaticDCOutput(awg2, -1.0)");
  DSP.SetStaticDCOutput(awg2, -1.0);

  // setup AWG
  FloatM frequency(600 Hz);
  FloatM amplitude(1.5 V);
  FloatM offsetDc(1.0 V);
  FloatM phase(0.0);
  UnsignedM points(1024);
  FloatM const range(2.0 V);
  StringS const sinehf("sinehf");
  StringS const sinelf("sinelf");
  DSP.DefineSineWaveform(sinehf, awg1, amplitude, offsetDc, frequency, phase, points);
  DSP.DefineSineWaveform(sinelf, awg2, amplitude, offsetDc, frequency, phase, points);
  DSP.SetRange(sinehf, range);
  DSP.SetRange(sinelf, range);
  DSP.SetLoopCount(sinehf, 0);
  DSP.SetLoopCount(sinelf, 0);

  DumpDebug1ML("DSP.LoadWaveform(sinehf)");
  DSP.LoadWaveform(sinehf);
  DumpDebug1ML("DSP.LoadWaveform(sinelf)");
  DSP.LoadWaveform(sinelf);

  DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);
  DSP.SetFilter(sinelf, DSP_FILTER_LOW_PASS, frequency * 2);

  // prepare
  DSP.Select(sinehf, awg1);
  DSP.Select(sinelf, awg2);
  DumpDebug1ML("DSP.Prepare()");
  DSP.Prepare();

  if (!isSim())
    std::cout << "\nView Sinewave on scope for 10 seconds:"
              << "\n  DIFF pins 1, 3 = " << awg1 << ", HS"
              << "\n  DIFF pins 2, 4 = " << awg2 << ", HR"
              << "\n  points         = " << points
              << "\n  frequency (Hz) = " << frequency
              << "\n  amplitude (V)  = " << amplitude
              << "\n  DC offset (V)  = " << offsetDc
              << "\n  CMM offset (V) = " << offset
              << "\n  Vmin P/N (V)   = " << (-amplitude + offset + offsetDc) << "/" << (-amplitude + offset - offsetDc)
              << "\n  Vmax P/N (V)   = " << ( amplitude + offset + offsetDc) << "/" << ( amplitude + offset - offsetDc) << std::endl;

  // start and trigger
  DumpDebug1ML("DSP.Start(awg1)");
  DSP.Start(awg1);
  DumpDebug1ML("DSP.Start(awg2)");
  DSP.Start(awg2);

  // run for 10 seconds
  if (!isSim())
    if (isWaitHold()) {
    std::cout << "Hit Enter to continue" << std::endl;
      getchar();
    }
    else
      TIME.Wait(10);

  // stop
  DumpDebug1ML("DSP.Stop(awg1)");
  DSP.Stop(awg1);
  DumpDebug1ML("DSP.Stop(awg2)");
  DSP.Stop(awg2);

  // Disconnect
  DumpDebug1ML("DSP.Disconnect(awg1, DSP_TO_DUT)");
  DSP.Disconnect(awg1, DSP_TO_DUT);
  DumpDebug1ML("DSP.Disconnect(awg2, DSP_TO_DUT)");
  DSP.Disconnect(awg2, DSP_TO_DUT);
  DSP.SetOffsetMode(awg1, DSP_OFFSET_GROUND);
  DSP.SetOffsetMode(awg2, DSP_OFFSET_GROUND);
  DSP.DeleteAllWaveforms();

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

// Test HUT for AWG on real tester
TEST(GrossTestRamp)
{
  DumpDebug0("GrossTestRamp");
  // run both on simulator and tester

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  // everything is duplicated for hf and lf to use scalar driver codes
  PinML awg1("pin1P");
  PinML awg2("pin2P");

  // Init all to default
  DumpDebug1ML("DSP.Initialize(awg1)");
  DSP.Initialize(awg1);
  DumpDebug1ML("DSP.Initialize(awg2)");
  DSP.Initialize(awg2);

  // Connect
  DSP.SetResolution(awg1, DSP_RESOLUTION_HS); // must always be set 1st
  DSP.SetResolution(awg2, DSP_RESOLUTION_HR); // must always be set 1st
  DumpDebug1ML("DSP.Connect(awg1, DSP_TO_DUT, DSP_MODE_SE)");
  DSP.Connect(awg1, DSP_TO_DUT, DSP_MODE_SE);
  DumpDebug1ML("DSP.Connect(awg2, DSP_TO_DUT, DSP_MODE_SE)");
  DSP.Connect(awg2, DSP_TO_DUT, DSP_MODE_SE);

  // setup AWG
  FloatM Vmin(-0.5 V);
  FloatM Vmax(1.5 V);
  UnsignedM pointshf(6);
  UnsignedM pointslf(5);
  StringS const ramphf("ramphf");
  StringS const ramplf("ramplf");
  DSP.DefineRampWaveform(ramphf, awg1, Vmin, Vmax, pointshf);
  DSP.DefineRampWaveform(ramplf, awg2, Vmin, Vmax, pointslf);
  double dfreq(40 kHz);
  FloatM sratehf(dfreq * pointshf);
  FloatM sratelf(dfreq * pointslf);
  DSP.SetSampleRate(ramphf, sratehf);
  DSP.SetSampleRate(ramplf, sratelf);
  FloatM const range(2.0 V);
  DSP.SetRange(ramphf, range);
  DSP.SetRange(ramplf, range);
  DSP.SetLoopCount(ramphf, 0);
  DSP.SetLoopCount(ramplf, 0);

  DumpDebug1ML("DSP.LoadWaveform(ramphf)");
  DSP.LoadWaveform(ramphf);
  DumpDebug1ML("DSP.LoadWaveform(ramplf)");
  DSP.LoadWaveform(ramplf);

  DSP.SetOffsetMode(awg1, DSP_OFFSET_INTERNAL);
  DSP.SetOffsetMode(awg2, DSP_OFFSET_INTERNAL);
  FloatM offset(-1.0 V);
  DSP.SetCommonModeOffset(awg1, offset);
  DSP.SetCommonModeOffset(awg2, offset);

  // prepare
  DSP.Select(ramphf, awg1);
  DSP.Select(ramplf, awg2);
  DumpDebug1ML("DSP.Prepare()");
  DSP.Prepare();

  if (!isSim())
    std::cout << "\nView Ramp on scope for 10 seconds:"
              << "\n  SE pins 1P, 3P = " << awg1 << ", HS, points = " << pointshf<< " srate = " << sratehf
              << "\n  SE pins 2P, 4P = " << awg2 << ", HR, points = " << pointslf<< " srate = " << sratelf
              << "\n  frequency (Hz) = " << dfreq
              << "\n  Vmin (V)       = " << (Vmin + offset)
              << "\n  Vmax (V)       = " << (Vmax + offset) << std::endl;

  // start and trigger
  DumpDebug1ML("DSP.Start(awg1)");
  DSP.Start(awg1);
  DumpDebug1ML("DSP.Start(awg2)");
  DSP.Start(awg2);

  // run for 10 seconds
  if (!isSim())
    if (isWaitHold()) {
    std::cout << "Hit Enter to continue" << std::endl;
      getchar();
    }
    else
      TIME.Wait(10);

  // stop
  DumpDebug1ML("DSP.Stop(awg1)");
  DSP.Stop(awg1);
  DumpDebug1ML("DSP.Stop(awg2)");
  DSP.Stop(awg2);

  // Disconnect
  DumpDebug1ML("DSP.Disconnect(awg1, DSP_TO_DUT)");
  DSP.Disconnect(awg1, DSP_TO_DUT);
  DumpDebug1ML("DSP.Disconnect(awg2, DSP_TO_DUT)");
  DSP.Disconnect(awg2, DSP_TO_DUT);
  DSP.SetOffsetMode(awg1, DSP_OFFSET_GROUND);
  DSP.SetOffsetMode(awg2, DSP_OFFSET_GROUND);
  DSP.DeleteAllWaveforms();

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

// Test HUT for AWG on real tester
TEST(GrossTestTriangle)
{
  DumpDebug0("GrossTestTriangle");
  // run both on simulator and tester

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  // Combine whenever possible by using awgAll to use non scalar driver codes
  PinML awg1("pin1P");
  PinML awg2("pin2P");
  PinML awgAll("pinGroupP");

  // Init all to default
  DumpDebug1ML("DSP.Initialize(awgAll)");
  //DSP.Initialize(awgAll);
  DSP.Initialize(awg1);
  DSP.Initialize(awg2);

  // Connect
  DSP.SetResolution(awg1, DSP_RESOLUTION_HS); // must always be set 1st
  DSP.SetResolution(awg2, DSP_RESOLUTION_HR); // must always be set 1st
  DumpDebug1ML("DSP.Connect(awgAll, DSP_TO_DUT, DSP_MODE_DIFF)");
  DSP.Connect(awgAll, DSP_TO_DUT, DSP_MODE_DIFF);

  // setup AWG
  StringS const triangle("triangle");
  FloatM Vstart(-0.5 V);
  FloatM Vpeak(1.5 V);
  UnsignedM points(8);
  DSP.DefineTriangleWaveform(triangle, awgAll, Vstart, Vpeak, points);
  double dfreq(20 kHz);
  FloatM srate(dfreq * points);
  DSP.SetSampleRate(triangle, srate);
  FloatM const range(2.0 V);
  DSP.SetRange(triangle, range);
  DSP.SetLoopCount(triangle, 0);
  DumpDebug1ML("DSP.LoadWaveform(triangle)");
  DSP.LoadWaveform(triangle);

  DSP.SetOffsetMode(awgAll, DSP_OFFSET_INTERNAL);
  FloatM offset(-1.0 V);
  DSP.SetCommonModeOffset(awgAll, offset);

  // prepare
  DSP.Select(triangle, awgAll);
  DumpDebug1ML("DSP.Prepare()");
  DSP.Prepare();

  if (!isSim())
    std::cout << "\nView Triangle on scope for 10 seconds:"
              << "\n  DIFF pins 1, 3 = " << awg1 << ", HS"
              << "\n  DIFF pins 2, 4 = " << awg2 << ", HR"
              << "\n  points         = " << points
              << "\n  frequency (Hz) = " << dfreq << " srate = " << srate
              << "\n  Vstart (V)     = " << (Vstart + offset)
              << "\n  Vpeak (V)      = " << (Vpeak + offset) << std::endl;

  // start and trigger
  DumpDebug1ML("DSP.Start(awgAll)");
  //DSP.Start(awgAll);
  DSP.Start(awg1);
  DSP.Start(awg2);

  // run for 10 seconds
  if (!isSim())
    if (isWaitHold()) {
    std::cout << "Hit Enter to continue" << std::endl;
      getchar();
    }
    else
      TIME.Wait(10);

  // stop
  DumpDebug1ML("DSP.Stop(awgAll)");
  //DSP.Stop(awgAll);
  DSP.Stop(awg1);
  DSP.Stop(awg2);

  // Disconnect
  DumpDebug1ML("DSP.Disconnect(awgAll, DSP_TO_DUT)");
  //DSP.Disconnect(awgAll, DSP_TO_DUT);
  DSP.Disconnect(awg1, DSP_TO_DUT);
  DSP.Disconnect(awg2, DSP_TO_DUT);
  DSP.SetOffsetMode(awgAll, DSP_OFFSET_GROUND);
  DSP.DeleteAllWaveforms();

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

// Test HUT for AWG on real tester
TEST(GrossTestSineUsingArbi)
{
  DumpDebug0("GrossTestSineUsingArbi");
  // run both on simulator and tester

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  // Combine whenever possible by using awgAll to use non scalar driver codes
  PinML awg1("pin1P");
  PinML awg2("pin2P");
  PinML awgAll("pinGroupP");

  // Init all to default
  DumpDebug1ML("DSP.Initialize(awgAll)");
  //DSP.Initialize(awgAll);
  DSP.Initialize(awg1);
  DSP.Initialize(awg2);

  // Connect
  DSP.SetResolution(awg1, DSP_RESOLUTION_HS); // must always be set 1st
  DSP.SetResolution(awg2, DSP_RESOLUTION_HR); // must always be set 1st
  DumpDebug1ML("DSP.Connect(awgAll, DSP_TO_DUT, DSP_MODE_SE)");
  DSP.Connect(awgAll, DSP_TO_DUT, DSP_MODE_SE);

  // setup AWG
  StringS const sine("sineUsingArbi");
  FloatM frequency(20 kHz);
  FloatM amplitude(-1.5 V);
  FloatM phase(0.0);
  UnsignedM points(12);
  DSP.DefineSineWaveform(sine, awgAll, amplitude, FloatM(0.0), frequency, phase, points);
  FloatM const range(2.0 V);
  DSP.SetRange(sine, range);
  DSP.SetLoopCount(sine, 0);
  DumpDebug1ML("DSP.LoadWaveform(sineUsingArbi)");
  DSP.LoadWaveform(sine);

  DSP.SetOffsetMode(awgAll, DSP_OFFSET_INTERNAL);
  FloatM offset(0.5 V);
  DSP.SetCommonModeOffset(awgAll, offset);

  // prepare
  DSP.Select(sine, awgAll);
  DumpDebug1ML("DSP.Prepare()");
  DSP.Prepare();

  if (!isSim())
    std::cout << "\nView Sinewave using arbi on scope for 10 seconds:"
              << "\n  SE pins 1P, 3P = " << awg1 << ", HS"
              << "\n  SE pins 2P, 4P = " << awg2 << ", HR"
              << "\n  points         = " << points
              << "\n  frequency (Hz) = " << frequency
              << "\n  amplitude (V)  = " << amplitude
              << "\n  CMM offset (V) = " << offset
              << "\n  Vmin (V)       = " << (((amplitude < 0.0) ?  amplitude : -amplitude) + offset)
              << "\n  Vmax (V)       = " << (((amplitude < 0.0) ? -amplitude :  amplitude) + offset) << std::endl;

  // start and trigger
  DumpDebug1ML("DSP.Start(awgAll)");
  //DSP.Start(awgAll);
  DSP.Start(awg1);
  DSP.Start(awg2);

  // run for 10 seconds
  if (!isSim())
    if (isWaitHold()) {
    std::cout << "Hit Enter to continue" << std::endl;
      getchar();
    }
    else
      TIME.Wait(10);

  // stop
  DumpDebug1ML("DSP.Stop(awgAll)");
  //DSP.Stop(awgAll);
  DSP.Stop(awg1);
  DSP.Stop(awg2);

  // Disconnect
  DumpDebug1ML("DSP.Disconnect(awgAll, DSP_TO_DUT)");
  //DSP.Disconnect(awgAll, DSP_TO_DUT);
  DSP.Disconnect(awg1, DSP_TO_DUT);
  DSP.Disconnect(awg2, DSP_TO_DUT);
  DSP.SetOffsetMode(awgAll, DSP_OFFSET_GROUND);
  DSP.DeleteAllWaveforms();

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

// Test HUT for AWG on real tester
TEST(GrossTestArbi)
{
  DumpDebug0("GrossTestArbi");
  // run both on simulator and tester

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML awg1("pin1P");

  // Init all to default
  DumpDebug1ML("DSP.Initialize(awg1)");
  DSP.Initialize(awg1);

  // Connect
  DSP.SetResolution(awg1, DSP_RESOLUTION_HS); // must always be set 1st
  DumpDebug1ML("DSP.Connect(awg1, DSP_TO_DUT, DSP_MODE_DIFF)");
  DSP.Connect(awg1, DSP_TO_DUT, DSP_MODE_DIFF);

  // setup AWG
  // create arbi site1: sine, ramp, triangle; site2: ramp, sine, triangle
  StringS const arbi("arbi");
  DSP.DefineWaveform(arbi, awg1);
  FloatM const range(2.5 V);
  DSP.SetRange(arbi, range);
  DSP.SetLoopCount(arbi, 0);

  DumpDebug1ML("DSP.LoadWaveform(arbi)");
  int sineSize = 32, rampSize = 15, triangleSize = 16;
  FloatM1D sine(UTL_DSP_SINE_WAVEFORM("sine", awg1, FloatM(1.0 V), FloatM(1.0 V), FloatM(200 kHz), FloatM(0.0), UnsignedM(sineSize)).GenerateData());
  FloatM1D ramp(UTL_DSP_RAMP_WAVEFORM("ramp", awg1, FloatM(0.5 V), FloatM(-1.5 V), UnsignedM(rampSize)).GenerateData());
  FloatM1D triangle(UTL_DSP_TRIANGLE_WAVEFORM("triangle", awg1, FloatM(-0.5 V), FloatM(1.5 V), UnsignedM(triangleSize)).GenerateData());
  int dpoints = ++sineSize + ++rampSize + ++triangleSize;
  FloatM1D samples(dpoints);
  SITE firstSite = ActiveSites.Begin().GetValue();    
  
  for (int idx = sineSize; --idx >= 0;) {
    double data((idx == sineSize - 1) ? sine[firstSite][0] : sine[firstSite][idx]);
    samples[firstSite][idx] = data;
    samples[(SITE)(firstSite+1)][idx + rampSize] = data;
  }
  for (int idx = rampSize; --idx >= 0;) {
    double data((idx == rampSize - 1) ? ramp[firstSite][0] : ramp[firstSite][idx]);
    samples[firstSite][idx + sineSize] = data;
    samples[(SITE)(firstSite+1)][idx] = data;
  }
  for (int idx = triangleSize; --idx >= 0;) {
    double data((idx == triangleSize - 1) ? triangle[firstSite][0] : triangle[firstSite][idx]);
    int offset(sineSize + rampSize);
    samples[firstSite][idx + offset] = data;
    samples[(SITE)(firstSite+1)][idx + offset] = data;
  }
  DSP.LoadWaveform(arbi, samples);

  double dfreq(200 kHz);
  FloatM srate(dfreq * dpoints);
  DSP.SetSampleRate(arbi, srate);

  DSP.SetOffsetMode(awg1, DSP_OFFSET_INTERNAL);
  FloatM offset(1.2 V);
  DSP.SetCommonModeOffset(awg1, offset);

  CHECK_EQUAL(1.0, DSP.GetGain(awg1, DSP_DIGITAL_GAIN));

  // prepare
  DSP.Select(arbi, awg1);
  DumpDebug1ML("DSP.Prepare()");
  DSP.Prepare();

  if (!isSim())
    std::cout << "\nView Arbitrary waveform on scope for 10 seconds:"
              << "\n  DIFF pins 1, 3 = " << awg1
              << "\n  points         = " << dpoints
              << "\n  frequency (Hz) = " << dfreq << " srate = " << srate
              << "\n  CMM offset (V) = " << offset
              << "\n  arbi site1: sine, ramp, triangle"
              << "\n       site2: ramp, sine, triangle"
              << "\n   sine    : " << sineSize << " points, 1.0 V amplitude, (" << (1.0 + 1.0 + offset) << ") Vmax, (" << (-1.0 + 1.0 + offset) << ") Vmin"
              << "\n   ramp    : " << rampSize << " points, (" << (0.5 + offset) << ") V start, (" << (-1.5 + offset) << ") V end"
              << "\n   triangle: " << triangleSize << " points, (" << (-0.5 + offset) << ") V start, (" << (1.5 + offset) << ") V peak" << std::endl;

  // start and trigger
  DumpDebug1ML("DSP.Start(awg1)");
  DSP.Start(awg1);

  DSP.SetGain(awg1, 0.5, DSP_DIGITAL_GAIN);
  CHECK_EQUAL(0.5, DSP.GetGain(awg1, DSP_DIGITAL_GAIN));
  
  // start and trigger
  DumpDebug1ML("DSP.Start(awg1)");
  DSP.Start(awg1);

  DSP.SetGain(awg1, 0.75);
  CHECK_EQUAL(0.75, DSP.GetGain(awg1, DSP_DIGITAL_GAIN));
  
  // start and trigger
  DumpDebug1ML("DSP.Start(awg1)");
  DSP.Start(awg1);

  // run for 10 seconds
  if (!isSim())
    if (isWaitHold()) {
    std::cout << "Hit Enter to continue" << std::endl;
      getchar();
    }
    else
      TIME.Wait(10);

  // stop
  DumpDebug1ML("DSP.Stop(awg1)");
  DSP.Stop(awg1);
  DSP.SetGain(awg1, 1.0);

  // Disconnect
  DumpDebug1ML("DSP.Disconnect(awg1, DSP_TO_DUT)");
  DSP.Disconnect(awg1, DSP_TO_DUT);
  DSP.SetOffsetMode(awg1, DSP_OFFSET_GROUND);
  DSP.DeleteAllWaveforms();

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

// see SPR188765
// The following Test is mimics customer case.
// Test has to have at least 3 Waveforms.
// On each loop (test run) waveforms are not deleted but redefined with the same names as before.
// After a few loops RunTimeError occurs.
TEST(DefineWaveformError)
{
    if (isSim())
    {
        DumpDebug0("DeleteWaveform");
        UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("awgmw")->GetPropertyManager()->SetExtendedValidation(false);
        PinML Pins("pin1P+pin2P");
        DSP.DeleteAllWaveforms();
        for (int loop =0; loop <10; loop ++)
        {
            StringS MyWavA("A");
            {
                FloatS SampleRate = 200 MHz;
                UnsignedS TotalAmountOfDataPoints = 5000;
                FloatS Slope = 0.045 V;
                FloatS StartValue = 0.0 V;
                FloatS EndValue = 0.675 V;

                UnsignedS NumSamples = MATH.Round((EndValue/Slope)*(1 usec/(1.0/SampleRate))) +1;
                FloatM1D ramp_45mV_us_POS = MATH.GenerateRamp(NumSamples,StartValue,EndValue );

                DSP.SetResolution (Pins, DSP_RESOLUTION_HS);

                DSP.DefineWaveform ( MyWavA, Pins );
                DSP.SetSampleRate ( MyWavA, SampleRate);
                DSP.SetRange ( MyWavA, 1.5 V );
                DSP.SetFilter ( MyWavA, DSP_FILTER_LOW_PASS, 100 kHz );
                DSP.SetLoopCount ( MyWavA, 0);

                ramp_45mV_us_POS.Resize(NumSamples+(TotalAmountOfDataPoints-NumSamples), StartValue);

                DSP.LoadWaveform ( MyWavA, ramp_45mV_us_POS );
            }
            StringS MyWavB("B");
            {
                FloatS SampleRate = 200 MHz;
                UnsignedS TotalAmountOfDataPoints = 5000;
                FloatS Slope = 0.045 V;
                FloatS StartValue = 0.0 V;
                FloatS EndValue = 0.675 V;

                UnsignedS NumSamples = MATH.Round((EndValue/Slope)*(1 usec/(1.0/SampleRate))) +1;
                FloatM1D ramp_45mV_us_NEG = MATH.GenerateRamp(NumSamples,StartValue,EndValue );

                DSP.SetResolution (Pins, DSP_RESOLUTION_HS);
                DSP.DefineWaveform ( MyWavB, Pins );
                DSP.SetSampleRate ( MyWavB, SampleRate);
                DSP.SetRange ( MyWavB, 1.5 V );
                DSP.SetFilter ( MyWavB, DSP_FILTER_LOW_PASS, 100 kHz );
                DSP.SetLoopCount ( MyWavB, 0);

                ramp_45mV_us_NEG.Resize(NumSamples+(TotalAmountOfDataPoints-NumSamples), StartValue);

                DSP.LoadWaveform ( MyWavB, ramp_45mV_us_NEG );
            }

            StringS MyWavC("C");
            {
                FloatS SampleRate = 200 MHz;
                UnsignedS TotalAmountOfDataPoints = 5000;
                FloatS Slope = 0.045 V;
                FloatS StartValue = 0.0 V;
                FloatS EndValue = 0.675 V;

                UnsignedS NumSamples = MATH.Round((EndValue / Slope) * (1 usec/ (1.0 / SampleRate))) + 1;
                FloatM1D ramp_45mV_us_NEG = MATH.GenerateRamp(NumSamples, StartValue, EndValue);

                DSP.SetResolution(Pins, DSP_RESOLUTION_HS);

                DSP.DefineWaveform(MyWavC, Pins);
                DSP.SetSampleRate(MyWavC, SampleRate);
                DSP.SetRange(MyWavC, 1.5 V);
                DSP.SetFilter(MyWavC, DSP_FILTER_LOW_PASS, 100 kHz);
                DSP.SetLoopCount(MyWavC, 0);

                ramp_45mV_us_NEG.Resize(NumSamples + (TotalAmountOfDataPoints - NumSamples), StartValue);

                DSP.LoadWaveform(MyWavC, ramp_45mV_us_NEG);
            }

            DSP.SetResolution (Pins, DSP_RESOLUTION_HS);
            DSP.SetGain(Pins, 1.0);

            DSP.Select("A", Pins);
            DSP.Prepare();
            DSP.Start(Pins);
            DSP.Stop(Pins);
            DSP.Select("B", Pins);
            DSP.Prepare();
            DSP.Start(Pins);
            DSP.Stop(Pins);
        }
        DSP.DeleteAllWaveforms();
        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    }
}
