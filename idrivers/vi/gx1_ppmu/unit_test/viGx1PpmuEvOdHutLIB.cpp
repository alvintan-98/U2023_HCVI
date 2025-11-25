//-----------------------------------------------------------------------------
// viGx1PpmuEvOddHutLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests Remote sense mode of the gx1 ppmu driver.
//
// This is a 3 site program.
//
// Even-Odd load board should be used
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
//#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include "dev/UnisonDriver.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include <unit_test/LtxUtso.h>

// Set the environment variable viGx1PpmuEvOdHUT_DEBUG before executing the test. (e.g., $ setenv viGx1PpmuEvOdHUT_DEBUG 0x1; viGx1PpmuEvOdHUT.ut)
// BIT_0  = 0x00000001 - To enable ENABLE_GXSystemCheckTest
// BIT_1  = 0x00000002 - To enable ENABLE_RemoteSense_EvenRes_FV_MI
// BIT_2  = 0x00000004 - To enable ENABLE_TermLoadResistMode_OddRes
// BIT_3  = 0x00000008 - To enable ENABLE_TermLoadResistMode_EvenRes
// BIT_4  = 0x00000010 - To enable ENABLE_Mode_LOCAL_VM
// BIT_5  = 0x00000020 - No used
// ...
// BIT_31 = 0x80000000 - Not used

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  #include "gx1_ppmu_const.h"

  bool betaSpears(false);
  unsigned int hut_debug_code = 0;
  const unsigned int ENABLE_GXSystemCheckTest          = 0x00000001;
  const unsigned int ENABLE_RemoteSense_EvenRes_FV_MI  = 0x00000002;
  const unsigned int ENABLE_TermLoadResistMode_OddRes  = 0x00000004;
  const unsigned int ENABLE_TermLoadResistMode_EvenRes = 0x00000008;
  const unsigned int ENABLE_Mode_LOCAL_VM              = 0x00000010;
  const unsigned int ENABLE_VmMode_DcMeasure           = 0x00000012;

  unsigned int htoi(const char* s)
  {
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;
    return (code);
  }

  bool systemFail = false;

  TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2)
  {
    TMResultM test_result = TM_PASS;
    TMResultM local_result = TM_PASS;

    DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
    if (saved_dlog_filter == DATALOG_FILTER_OFF) {
      TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
    }
    if (FI1 == UTL_VOID)
      FI1 = 1 mA;
    if (FI2 == UTL_VOID)
      FI2 = 25 mA;
    std::stringstream forceCurrentInfo;
    forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
    DLOG.DebugText(forceCurrentInfo.str().c_str());

    // Set all pins to VTT mode (0V)
    DIGITAL.SetInstrumentMode(FromPins + ToPins, "GX1:PWRMODE:HISPEED");
    DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetLoadMode (FromPins + ToPins, DIGITAL_LD_MODE_VTT);
    DIGITAL.SetVref(FromPins + ToPins, 0 V);

    // Initialize all the pins, before the measurement
    VI.InitializeMeasure(FromPins + ToPins);
    // Connect the VI
    VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

    // Set the measurement parameters
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetMeasureSamples(FromPins + ToPins, 16);

    // Set up for ToPins
    // Force 0V on 50 mA range. Do not measure
    VI.ForceV(ToPins, 0.0);
    VI.SetMeasureIRange(ToPins, 50e-3);

    // Setup for FromPins (1st measurement)
    // Force FI1 (1 mA) on 50 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
    VI.Force(FromPins, VI_FORCE_I, FI1, 50 mA, 5.7 V, -1 V);
    TIME.Wait(200e-3);
    VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
    FloatM1D ResultsAtFI1;
    FloatM simValue1(2.5*FI1); // 2.5*1 mA = 2.5 mV
    VI.ReadMeasureAverage(FromPins, ResultsAtFI1, simValue1);
    FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.5);
    FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.5);
    local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, 1000, ER_PASS, false);
    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
      DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, -11001, ER_PASS, true);
    }
    test_result = DLOG.AccumulateResults(test_result, local_result);
    if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
      StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
      RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI1");
    }

    // Setup for FromPins (2nd measurement)
    // Force FI2 (25 mA) on 50 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
    VI.Force(FromPins, VI_FORCE_I, FI2, 50 mA, 5.7 V, -1 V);
    TIME.Wait(200e-3);
    VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
    FloatM1D ResultsAtFI2;
    FloatM simValue2(2.5*FI2); // 2.5*25 mA=62.5 mV
    VI.ReadMeasureAverage(FromPins, ResultsAtFI2, simValue2);
    FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.5);
    FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.5);
    local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, 2000, ER_PASS, false);
    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
      DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, -12001, ER_PASS, true);
    }
    test_result = DLOG.AccumulateResults(test_result, local_result);
    if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
      StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
      RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI2");
    }

    // Compute the resitance
    FloatM1D Resistance(FromPins.GetNumPins(), 0);
    Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
    FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
    FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
    local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, 3000, ER_PASS, false);
    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
      DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, -13001, ER_PASS, true);
    }
    test_result = DLOG.AccumulateResults(test_result, local_result);
    if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
      StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
      RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
    }

    // Disconnect the VI
    VI.Disconnect(FromPins + ToPins);

    // Disconnect the DIGITAL
    DIGITAL.Disconnect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
    TestProg.SetDatalogFilter(saved_dlog_filter);

    return (test_result);
  }
}

extern void EV_BreakPoint(const char *);

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

TEST(InitBeforeRunnig)
{
  cout << endl << "Start of TEST(InitBeforeRunnig)" << endl;

  // This must be the first test
  hut_debug_code = 0;
  const char *HUT_DEBUG_STRING = getenv("viGx1PpmuEvOdHUT_DEBUG");
  if (HUT_DEBUG_STRING != NULL) {
    // If environment variable is set, use it to define the debug setting
    hut_debug_code = htoi(HUT_DEBUG_STRING);
    std::cout << "    viGx1PpmuEvOdHUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
  }
  else {
    // If environment variable is NOT set, use the OperatorVariable setting
    struct opvar_hut_debug_struct {
      const char* OpVarName;
      unsigned int HutDebugValue;
    } opvar_hut_debug_array[] = {
      { "ENABLE_GXSystemCheckTest",          ENABLE_GXSystemCheckTest          },
      { "ENABLE_RemoteSense_EvenRes_FV_MI",  ENABLE_RemoteSense_EvenRes_FV_MI  },
      { "ENABLE_TermLoadResistMode_OddRes",  ENABLE_TermLoadResistMode_OddRes  },
      { "ENABLE_TermLoadResistMode_EvenRes", ENABLE_TermLoadResistMode_EvenRes },
      { "ENABLE_Mode_LOCAL_VM",              ENABLE_Mode_LOCAL_VM              },
      { "ENABLE_VmMode_DcMeasure",           ENABLE_VmMode_DcMeasure           }
    };

    const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
    for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
      OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
      if (OpVar.Valid()) {
        const Expression expr = OpVar.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
          hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
        }
      }
      else {
        std::cout << "    WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
      }
    } // for (int ii = 0; ...)
    std::cout << "    HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
  }

  OpVar OpVar = OpVar::Find("exec16pins");
  if (OpVar.Valid()) {
    const Expression expr = OpVar.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
      RunTime.SetActiveSites(SITE_1);
    }
    else {
      RunTime.SetActiveSites(SITE_1+SITE_2+SITE_3);
    }
  }
  else {
    std::cout << "WARNING: OpVar: " << "exec16pins " << " is NOT defined, but used." << std::endl;
  }

  betaSpears = false;
  // 1.1: Check betaSpears OpVar to identify whether to run with Beta Spear limits / checks or not
  OpVar = OpVar::Find("betaSpears");
  if (OpVar.Valid()) {
    const Expression expr = OpVar.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
      betaSpears = true;
    }
    else {
      betaSpears = false;
    }
  }
  // 1.2: Check environemnt variable to identify whether to run with Beta Spear limits / checks or not
  static bool gx1_beta_spears = !!::getenv("GX1_BETA_SPEARS");
  betaSpears |= gx1_beta_spears;
  // 1.3: Check board revision information to identify whether to run with Beta Spear limits / checks or not
  PinML const pinsAll("PMUOdPins_All+PMUEvPins_All");
  utl_IPinML ipins = UTL_GetInternalPinML(pinsAll);
  ipins.SetFilter(GX::GXDigitalSupport::GetGXHWAttrFilter());
  const LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
  for (LTXC::Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
    int slot = slotItr.getSlotId();
    BoolS SlotValid(false);
    BoardInfoStruct SlotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
    if ((SlotValid) && ((strcmp(SlotInfo.PartName, "PHX_GX1") == 0) || (strcmp(SlotInfo.PartName, "PHX_GX1_256") == 0))) {
      if ((SlotInfo.Variation < 2) || ((SlotInfo.Variation >= 10) && (SlotInfo.Variation < 12))) {
        betaSpears |= true;
      }
    }
  }
  std::cout << "    betaSpears: " << betaSpears << std::endl;
  cout << "End of TEST(InitBeforeRunnig)" << endl << endl;
}

TEST(GXSystemCheckTest)
{
  systemFail = false;
  DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

  if (!(hut_debug_code & ENABLE_GXSystemCheckTest)) {
    cout << endl << "Skipping TEST(GXSystemCheckTest)" << endl;
    return;
  }
  cout << endl << "Start of TEST(GXSystemCheckTest)" << endl;

  EV_CURTP -> SetMajorId(0);
  EV_CURTP -> SetMinorId(0);

  FloatM LoLimit(1), HiLimit(6);
  FloatS FI1(1 mA), FI2(25 mA);
  TMResultM CheckEven = CheckConnectionResistance ("AllEvenPins", "AllOddPins", LoLimit, HiLimit, FI1, FI2);
  CHECK(CheckEven == TM_PASS);
  TMResultM CheckOdd = CheckConnectionResistance ("AllOddPins", "AllEvenPins", LoLimit, HiLimit, FI1, FI2);
  CHECK(CheckOdd == TM_PASS);
  if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS)) {
    systemFail = true;
  }
  ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed

  cout << "End of TEST(GXSystemCheckTest)" << endl;
}

// Test the Measure Rountines: Remote Sense Force voltage amd Measure current
TEST(RemoteSense_EvenRes_FV_MI)
{
  if ((!(hut_debug_code & ENABLE_RemoteSense_EvenRes_FV_MI)) || (systemFail)) {
    cout << endl << "Skipping TEST(RemoteSense_EvenRes_FV_MI)" << endl;
    return;
  }
  cout << endl << "Start of TEST(RemoteSense_EvenRes_FV_MI)" << endl;

  PinML pinsOd;
  PinML pinsEv;

  OpVar OpVar = OpVar::Find("exec16pins");
  if (OpVar.Valid()) {
    const Expression expr = OpVar.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
      pinsOd = PinML("PMUOdPins");
      pinsEv = PinML("PMUEvPins");
    }
    else {
      pinsOd = PinML("PMUOdPins_All");
      pinsEv = PinML("PMUEvPins_All");
    }
  }

  PinML const pinsAll(pinsEv+pinsOd);

  FloatM vRefOd = 1.0;  // V
  FloatM voltFVEvHS = 2.0;  // V
  FloatM voltFVEvHV = 3.0;  // V
  FloatM vttResistance = 50.0 + 1.5*2;  // 50Ohm Vtt + 1.5 for each pin DUT path resistance

  FloatM1D ResultsLocal;
  FloatM1D ResultsRemote;
  FloatM tolerance;

  FloatM MI_Range(MAX_MI_RANGE);
  FloatM iExpectedLocal;
  FloatM iLimitRemote = 200e-6; // very small (close to zero)
  FloatM vExpectedLocal;
  FloatM vExpectedRemote;

  VI.InitializeMeasure(pinsAll);
  DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(pinsAll,DIGITAL_LD_MODE_OFF);

  // Test under HS mode
  {
    std::cout << "    Testing GX1:PWRMODE:HISPEED" << std::endl;
    DIGITAL.SetInstrumentMode(pinsAll, "GX1:PWRMODE:HISPEED");
    DIGITAL.SetLoadMode(pinsOd,DIGITAL_LD_MODE_VTT);
    DIGITAL.SetVref(pinsOd,vRefOd);
    DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);

    VI.SetMeasureIRange(pinsEv, MI_Range);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetMeasureSamples(pinsEv,16);
    VI.ForceV(pinsEv, voltFVEvHS);

    // Local mode testing
    VI.Connect(pinsEv,VI_TO_DUT,VI_MODE_LOCAL);

    // testing Local connection - FV/MI
    {
      EV_CURTP -> SetMajorId(100000 + 00000);
      EV_CURTP -> SetMinorId(0);
      iExpectedLocal = (voltFVEvHS - vRefOd)/vttResistance;  // must be approx. 20mA
      tolerance = iExpectedLocal * 0.30; // 30% of expected value
      VI.StartMeasure(pinsEv, VI_MEASURE_I, VI_MEASURE_AVERAGE, iExpectedLocal + tolerance, 16, 10e-6);
      VI.ReadMeasureAverage(pinsEv, ResultsLocal, iExpectedLocal);
      FloatM1D HSResultsLocalLowLimit(pinsEv.GetNumPins(), (iExpectedLocal - tolerance));
      FloatM1D HSResultsLocalHighLimit(pinsEv.GetNumPins(), (iExpectedLocal + tolerance));
      TMResultM HSTMResultLocal = DLOG.Value(pinsEv, ResultsLocal, HSResultsLocalLowLimit, HSResultsLocalHighLimit, "A", "TEST(RemoteSense_EvenRes_FV_MI) - HS ResultsLocal", UTL_VOID, UTL_VOID, -1);
      CHECK_EQUAL(TM_PASS, HSTMResultLocal);
      if ((RunTime.BreakpointActive("OnFail") && (HSTMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
        EV_BreakPoint("TEST(RemoteSense_EvenRes_FV_MI) - HS ResultsLocal");
    }

    // testing Local connection  - FV/MV
    {
      EV_CURTP -> SetMajorId(100000 + 10000);
      EV_CURTP -> SetMinorId(0);
      vExpectedLocal = voltFVEvHS * 0.96;
      tolerance = vExpectedLocal * 0.10; // 10% of expected value
      VI.StartMeasure(pinsEv, VI_MEASURE_V, VI_MEASURE_AVERAGE, vExpectedLocal + tolerance, 16, 10e-6);
      VI.ReadMeasureAverage(pinsEv, ResultsLocal, vExpectedLocal);
      FloatM1D HSResultsLocalVLowLimit(pinsEv.GetNumPins(), (vExpectedLocal - tolerance));
      FloatM1D HSResultsLocalVHighLimit(pinsEv.GetNumPins(), (vExpectedLocal + tolerance));
      TMResultM HSTMResultVLocal = DLOG.Value(pinsEv, ResultsLocal, HSResultsLocalVLowLimit, HSResultsLocalVHighLimit, "V", "TEST(RemoteSense_EvenRes_FV_MV) - HS ResultsLocal", UTL_VOID, UTL_VOID, -1);
      CHECK_EQUAL(TM_PASS, HSTMResultVLocal);
      if ((RunTime.BreakpointActive("OnFail") && (HSTMResultVLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
        EV_BreakPoint("TEST(RemoteSense_EvenRes_FV_MV) - HS ResultsLocal");
    }

    // Remote mode testing
    VI.Connect(pinsEv,VI_TO_DUT,VI_MODE_REMOTE);

    // testing Remote connection  - FV/MI
    {
      EV_CURTP -> SetMajorId(100000 + 20000);
      EV_CURTP -> SetMinorId(0);
      VI.StartMeasure(pinsEv, VI_MEASURE_I, VI_MEASURE_AVERAGE, iLimitRemote, 16, 10e-6);
      VI.ReadMeasureAverage(pinsEv, ResultsRemote, iLimitRemote);
      FloatM1D HSResultsRemoteLowLimit(pinsEv.GetNumPins(), -iLimitRemote);
      FloatM1D HSResultsRemoteHighLimit(pinsEv.GetNumPins(), iLimitRemote);
      TMResultM HSTMResultRemote = DLOG.Value(pinsEv, ResultsRemote, HSResultsRemoteLowLimit, HSResultsRemoteHighLimit, "A", "TEST(RemoteSense_EvenRes_FV_MI) - HS ResultsRemote", UTL_VOID, UTL_VOID, -1);
      CHECK_EQUAL(TM_PASS, HSTMResultRemote);
      if ((RunTime.BreakpointActive("OnFail") && (HSTMResultRemote != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
        EV_BreakPoint("TEST(RemoteSense_EvenRes_FV_MI) - HS ResultsRemote");
    }

    // testing Remote connection  - FV/MV
    {
      EV_CURTP -> SetMajorId(100000 + 30000);
      EV_CURTP -> SetMinorId(0);
      vExpectedRemote = voltFVEvHS * 0.96;
      tolerance = vExpectedRemote * 0.10; // 10% of expected value
      VI.StartMeasure(pinsEv, VI_MEASURE_V, VI_MEASURE_AVERAGE, vExpectedRemote + tolerance, 16, 10e-6);
      VI.ReadMeasureAverage(pinsEv, ResultsRemote, vExpectedRemote);
      FloatM1D HSResultsRemoteLowVLimit(pinsEv.GetNumPins(), (vExpectedRemote - tolerance));
      FloatM1D HSResultsRemoteHighVLimit(pinsEv.GetNumPins(), (vExpectedRemote + tolerance));
      TMResultM HSTMResultVRemote = DLOG.Value(pinsEv, ResultsRemote, HSResultsRemoteLowVLimit, HSResultsRemoteHighVLimit, "V", "TEST(RemoteSense_EvenRes_FV_MV) - HS ResultsRemote", UTL_VOID, UTL_VOID, -1);
      CHECK_EQUAL(TM_PASS, HSTMResultVRemote);
      if ((RunTime.BreakpointActive("OnFail") && (HSTMResultVRemote != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
        EV_BreakPoint("TEST(RemoteSense_EvenRes_FV_MV) - HS ResultsRemote");
    }
  }

  // Test under HV mode
  {
    std::cout << "    Testing GX1:PWRMODE:HIVOLTAGE" << std::endl;
    DIGITAL.SetInstrumentMode(pinsAll, "GX1:PWRMODE:HIVOLTAGE");
    DIGITAL.SetLoadMode(pinsOd,DIGITAL_LD_MODE_VTT);
    DIGITAL.SetVref(pinsOd,vRefOd);
    DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);

    VI.SetMeasureIRange(pinsEv, MI_Range);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetMeasureSamples(pinsEv,16);
    VI.ForceV(pinsEv, voltFVEvHV);

    // Local mode testing
    VI.Connect(pinsEv,VI_TO_DUT,VI_MODE_LOCAL);

    // testing Local connection - FV/MI
    {
      EV_CURTP -> SetMajorId(100000 + 40000);
      EV_CURTP -> SetMinorId(0);
      iExpectedLocal = (voltFVEvHV - vRefOd)/vttResistance;  // must be approx. 40mA
      tolerance = iExpectedLocal * 0.30; // 30% of expected value (TODO: Rout Spec is 30% instead of 20%)
      VI.StartMeasure(pinsEv, VI_MEASURE_I, VI_MEASURE_AVERAGE, iExpectedLocal + tolerance, 16, 10e-6);
      VI.ReadMeasureAverage(pinsEv, ResultsLocal, iExpectedLocal);
      FloatM1D HVResultsLocalLowLimit(pinsEv.GetNumPins(), (iExpectedLocal - tolerance));
      FloatM1D HVResultsLocalHighLimit(pinsEv.GetNumPins(), (iExpectedLocal + tolerance));
      TMResultM HVTMResultLocal = DLOG.Value(pinsEv, ResultsLocal, HVResultsLocalLowLimit, HVResultsLocalHighLimit, "A", "TEST(RemoteSense_EvenRes_FV_MI) - HV ResultsLocal", UTL_VOID, UTL_VOID, -1);
      CHECK_EQUAL(TM_PASS, HVTMResultLocal);
      if ((RunTime.BreakpointActive("OnFail") && (HVTMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
        EV_BreakPoint("TEST(RemoteSense_EvenRes_FV_MI) - HV ResultsLocal");
    }

    // testing Local connection  - FV/MV
    {
      EV_CURTP -> SetMajorId(100000 + 50000);
      EV_CURTP -> SetMinorId(0);
      vExpectedLocal = voltFVEvHV * 0.96;
      tolerance = vExpectedLocal * 0.10; // 10% of expected value
      VI.StartMeasure(pinsEv, VI_MEASURE_V, VI_MEASURE_AVERAGE, vExpectedLocal + tolerance, 16, 10e-6);
      VI.ReadMeasureAverage(pinsEv, ResultsLocal, vExpectedLocal);
      FloatM1D HVResultsLocalVLowLimit(pinsEv.GetNumPins(), (vExpectedLocal - tolerance));
      FloatM1D HVResultsLocalVHighLimit(pinsEv.GetNumPins(), (vExpectedLocal + tolerance));
      TMResultM HVTMResultVLocal = DLOG.Value(pinsEv, ResultsLocal, HVResultsLocalVLowLimit, HVResultsLocalVHighLimit, "V", "TEST(RemoteSense_EvenRes_FV_MV) - HV ResultsLocal", UTL_VOID, UTL_VOID, -1);
      CHECK_EQUAL(TM_PASS, HVTMResultVLocal);
      if ((RunTime.BreakpointActive("OnFail") && (HVTMResultVLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
        EV_BreakPoint("TEST(RemoteSense_EvenRes_FV_MV) - HV ResultsLocal");
    }

    // Remote mode testing
    VI.Connect(pinsEv,VI_TO_DUT,VI_MODE_REMOTE);

    // testing Remote connection  - FV/MI
    {
      EV_CURTP -> SetMajorId(100000 + 60000);
      EV_CURTP -> SetMinorId(0);
      VI.StartMeasure(pinsEv, VI_MEASURE_I, VI_MEASURE_AVERAGE, iLimitRemote, 16, 10e-6);
      VI.ReadMeasureAverage(pinsEv, ResultsRemote, iLimitRemote);
      FloatM1D HVResultsRemoteLowLimit(pinsEv.GetNumPins(), -iLimitRemote);
      FloatM1D HVResultsRemoteHighLimit(pinsEv.GetNumPins(), iLimitRemote);
      TMResultM HVTMResultRemote = DLOG.Value(pinsEv, ResultsRemote, HVResultsRemoteLowLimit, HVResultsRemoteHighLimit, "A", "TEST(RemoteSense_EvenRes_FV_MI) - HV ResultsRemote", UTL_VOID, UTL_VOID, -1);
      CHECK_EQUAL(TM_PASS, HVTMResultRemote);
      if ((RunTime.BreakpointActive("OnFail") && (HVTMResultRemote != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
        EV_BreakPoint("TEST(RemoteSense_EvenRes_FV_MI) - HV ResultsRemote");
    }

    // testing Remote connection  - FV/MV
    {
      EV_CURTP -> SetMajorId(100000 + 70000);
      EV_CURTP -> SetMinorId(0);
      vExpectedRemote = voltFVEvHV * 0.96;
      tolerance = vExpectedRemote * 0.10; // 10% of expected value
      VI.StartMeasure(pinsEv, VI_MEASURE_V, VI_MEASURE_AVERAGE, vExpectedRemote + tolerance, 16, 10e-6);
      VI.ReadMeasureAverage(pinsEv, ResultsRemote, vExpectedRemote);
      FloatM1D HVResultsRemoteLowVLimit(pinsEv.GetNumPins(), (vExpectedRemote - tolerance));
      FloatM1D HVResultsRemoteHighVLimit(pinsEv.GetNumPins(), (vExpectedRemote + tolerance));
      TMResultM HVTMResultVRemote = DLOG.Value(pinsEv, ResultsRemote, HVResultsRemoteLowVLimit, HVResultsRemoteHighVLimit, "V", "TEST(RemoteSense_EvenRes_FV_MV) - HV ResultsRemote", UTL_VOID, UTL_VOID, -1);
      CHECK_EQUAL(TM_PASS, HVTMResultVRemote);
      if ((RunTime.BreakpointActive("OnFail") && (HVTMResultVRemote != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
        EV_BreakPoint("TEST(RemoteSense_EvenRes_FV_MV) - HV ResultsRemote");
    }
  }

  VI.Disconnect(pinsEv);
  DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
  cout << "End of TEST(RemoteSense_EvenRes_FV_MI)" << endl << endl;
}

// Test Measurement in Termination/Load Resistive Mode
// Even pins work in FV/MI mode
// Odd pins work in DIGITAL_LD_MODE_RLOAD
// run on the tester, is used even-odd load board
TEST(TermLoadResistMode_OddRes)
{
  if ((!(hut_debug_code & ENABLE_TermLoadResistMode_OddRes)) || (systemFail)) {
    cout << endl << "Skipping TEST(TermLoadResistMode_OddRes)" << endl;
    return;
  }
  cout << endl << "Start of TEST(TermLoadResistMode_OddRes)" << endl;

  EV_CURTP -> SetMajorId(200000);
  EV_CURTP -> SetMinorId(0);

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  PinML pinsOd;
  PinML pinsEv;

  OpVar OpVar = OpVar::Find("exec16pins");
  if (OpVar.Valid()) {
    const Expression expr = OpVar.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
      pinsOd = PinML("PMUOdPins");
      pinsEv = PinML("PMUEvPins");
    }
    else {
      pinsOd = PinML("PMUOdPins_All");
      pinsEv = PinML("PMUEvPins_All");
    }
  }

  PinML const pinsAll(pinsEv+pinsOd);

  enum { termResSize = 3, termInvalid = 3 }; // Reduced to 3 to use valid  RLOAD register values
  double termResitors [termResSize+termInvalid] = {      680.0,     1000.0,     4200.0,     100.0,     220.0,     390.0 };
  double voltFVEv     [termResSize+termInvalid] = {        2.5,        2.5,        5.5,       2.5,       2.5,       3.5 };
  double MI_Ranges    [termResSize+termInvalid] = {       2e-3,       2e-3,       2e-3,     50e-3,     50e-3,     50e-3 };
  double tol_AmoutBeta[termResSize+termInvalid] = { 15+1+14+10, 15+1+20+10, 15+1+21+10, 10+1+2+10, 10+1+5+10, 10+1+4+10 };
  double tol_Amout    [termResSize+termInvalid] = {  15+1+0+10,  15+1+0+10,  15+1+0+10, 10+1+0+10, 10+1+0+10, 10+1+0+10 };
  //                                   expected         1.47mA         1mA      0.95mA       10mA     4.54mA      5.1mA
  //                                    A+B+C+D where A=Resistor Tolerance, B=IMeasure Tolerance, C=200uA leakage Tolerance and D=10% measurement margin
  FloatM vttOd = 1.5;  // V

  FloatM1D Results;
  FloatM tolerance;

  FloatM MI_Range(2.0 mA);
  FloatM iExpected;

  VI.InitializeMeasure(pinsAll);
  DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(pinsAll,DIGITAL_LD_MODE_OFF);

  DIGITAL.SetInstrumentMode(pinsAll, "GX1:PWRMODE:HISPEED");
  //-Programming Odd pin to work in PMU termination/load resistive mode
  DIGITAL.SetLoadMode(pinsOd,DIGITAL_LD_MODE_RLOAD);
  DIGITAL.SetVref(pinsOd,vttOd);

  DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);

  // VI.SetMeasureIRange(pinsEv, MI_Range);
  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetMeasureSamples(pinsEv,5);

  VI.Connect(pinsEv,VI_TO_DUT,VI_MODE_LOCAL);

  for (int termResIdx = 0; termResIdx < termResSize; ++termResIdx) {

    EV_CURTP -> SetMajorId(200000 + termResIdx*10000);
    EV_CURTP -> SetMinorId(0);
    std::cout << "    Testing for termResitors: " << termResitors[termResIdx] << std::endl;
    iExpected = (voltFVEv[termResIdx] - vttOd)/termResitors[termResIdx];

    //-------Odd pin: set value of Termination Load Resistor
    DIGITAL.SetRlv(pinsOd,termResitors[termResIdx]);

    TIME.Wait(200e-3);

    VI.SetMeasureIRange(pinsEv, MI_Ranges[termResIdx]);
    VI.ForceV(pinsEv, voltFVEv[termResIdx]);

    TIME.Wait(200e-3);

    VI.StartMeasure(pinsEv, VI_MEASURE_I,  VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(pinsEv, Results, iExpected);

    tolerance = iExpected * ((betaSpears == true) ? tol_AmoutBeta[termResIdx] : tol_Amout[termResIdx])/100;
    // std::cout << "      FV: "  << voltFVEv[termResIdx] << ",  SetRlv: " << termResitors[termResIdx] << ", MI expected: " << iExpected << ", tolerance: " << tolerance << std::endl;

    FloatM1D ResultsLowLimit(pinsEv.GetNumPins(), (iExpected - tolerance));
    FloatM1D ResultsHighLimit(pinsEv.GetNumPins(), (iExpected + tolerance));
    std::ostringstream ostr;
    ostr << "TermLoadResistMode_OddRes (Term: " << termResitors[termResIdx] << ")";
    TMResultM TMResult = DLOG.Value(pinsEv, Results, ResultsLowLimit, ResultsHighLimit, "A", ostr.str().c_str(), UTL_VOID, UTL_VOID, -1);
    CHECK_EQUAL(TM_PASS, TMResult);
    if ((RunTime.BreakpointActive("OnFail") && (TMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
      EV_BreakPoint("TEST(TermLoadResistMode_OddRes) - (TMResult != TM_PASS)");

  }
  VI.Disconnect(pinsEv);
  DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
  cout << "End of TEST(TermLoadResistMode_OddRes)" << endl << endl;
}

// Test Measurement in Termination/Load Resistive Mode
// Odd pins work in FV/MI mode
// Even pins work in DIGITAL_LD_MODE_RLOAD
// run on the tester, is used even-odd load board
TEST(TermLoadResistMode_EvenRes)
{
  if ((!(hut_debug_code & ENABLE_TermLoadResistMode_EvenRes)) || (systemFail)) {
    cout << endl << "Skipping TEST(TermLoadResistMode_EvenRes)" << endl;
    return;
  }
  cout << endl << "Start of TEST(TermLoadResistMode_EvenRes)" << endl;

  EV_CURTP -> SetMajorId(300000);
  EV_CURTP -> SetMinorId(0);

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  PinML pinsOd;
  PinML pinsEv;

  OpVar OpVar = OpVar::Find("exec16pins");
  if (OpVar.Valid()) {
    const Expression expr = OpVar.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
      pinsOd = PinML("PMUOdPins");
      pinsEv = PinML("PMUEvPins");
    }
    else {
      pinsOd = PinML("PMUOdPins_All");
      pinsEv = PinML("PMUEvPins_All");
    }
  }

  PinML const pinsAll(pinsEv+pinsOd);

  enum { termResSize = 3, termInvalid = 3 };
  double termResitors [termResSize+termInvalid] = {      680.0,     1000.0,     4200.0,     100.0,     220.0,     390.0 };
  double voltFVOd     [termResSize+termInvalid] = {        2.5,        2.5,        5.5,       2.5,       2.5,       3.5 };
  double MI_Ranges    [termResSize+termInvalid] = {       2e-3,       2e-3,       2e-3,     50e-3,     50e-3,     50e-3 };
  double tol_AmoutBeta[termResSize+termInvalid] = { 15+1+14+10, 15+1+20+10, 15+1+21+10, 10+1+2+10, 10+1+5+10, 10+1+4+10 };
  double tol_Amout    [termResSize+termInvalid] = {  15+1+0+10,  15+1+0+10,  15+1+0+10, 10+1+0+10, 10+1+0+10, 10+1+0+10 };
  //                                   expected         1.47mA         1mA      0.95mA       10mA     4.54mA      5.1mA
  //                                    A+B+C+D where A=Resistor Tolerance, B=IMeasure Tolerance, C=200uA leakage Tolerance and D=10% measurement margin
  FloatM vttEv = 1.5;  // V

  FloatM1D Results;
  FloatM tolerance;

  FloatM MI_Range(2.0 mA);
  FloatM iExpected;

  VI.InitializeMeasure(pinsAll);
  DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(pinsAll,DIGITAL_LD_MODE_OFF);

  DIGITAL.SetInstrumentMode(pinsAll, "GX1:PWRMODE:HISPEED");
  //-Programming Even pin to work in PMU termination/load resistive mode
  DIGITAL.SetLoadMode(pinsEv,DIGITAL_LD_MODE_RLOAD);
  DIGITAL.SetVref(pinsEv,vttEv);

  DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);

  // VI.SetMeasureIRange(pinsOd, MI_Range);
  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetMeasureSamples(pinsOd,5);

  VI.Connect(pinsOd,VI_TO_DUT,VI_MODE_LOCAL);

  for (int termResIdx = 0; termResIdx < termResSize; ++termResIdx) {

    EV_CURTP -> SetMajorId(300000 + termResIdx*10000);
    EV_CURTP -> SetMinorId(0);
    std::cout << "    Testing for termResitors: " << termResitors[termResIdx] << std::endl;
    iExpected = (voltFVOd[termResIdx] - vttEv)/termResitors[termResIdx];

    //-------Even pin: set value of Termination Load Resistor
    DIGITAL.SetRlv(pinsEv,termResitors[termResIdx]);

    VI.SetMeasureIRange(pinsOd, MI_Ranges[termResIdx]);
    VI.ForceV(pinsOd, voltFVOd[termResIdx]);

    VI.StartMeasure(pinsOd, VI_MEASURE_I,  VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(pinsOd, Results, iExpected);

    tolerance = iExpected * ((betaSpears == true) ? tol_AmoutBeta[termResIdx] : tol_Amout[termResIdx])/100;
    // std::cout << "        FV: "  << voltFVOd[termResIdx] << ",  SetRlv: " << termResitors[termResIdx] << ", MIexpected: " << iExpected << ", tolerance: " << tolerance << std::endl;

    FloatM1D ResultsLowLimit(pinsOd.GetNumPins(), (iExpected - tolerance));
    FloatM1D ResultsHighLimit(pinsOd.GetNumPins(), (iExpected + tolerance));
    std::ostringstream ostr;
    ostr << "TermLoadResistMode_EvenRes (Term: " << termResitors[termResIdx] << ")";
    TMResultM TMResult = DLOG.Value(pinsEv, Results, ResultsLowLimit, ResultsHighLimit, "A", ostr.str().c_str(), UTL_VOID, UTL_VOID, -1);
    CHECK_EQUAL(TM_PASS, TMResult);
    if ((RunTime.BreakpointActive("OnFail") && (TMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
      EV_BreakPoint("TEST(TermLoadResistMode_EvenRes) - (TMResult != TM_PASS)");

  }
  VI.Disconnect(pinsOd);
  DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
  cout << "End of TEST(TermLoadResistMode_EvenRes)" << endl << endl;
}

TEST(Mode_LOCAL_VM)
{
  if ((!(hut_debug_code & ENABLE_Mode_LOCAL_VM)) || (systemFail)) {
    cout << endl << "Skipping TEST(Mode_LOCAL_VM)" << endl;
    return;
  }
  cout << endl << "Start of TEST(Mode_LOCAL_VM)" << endl;

  EV_CURTP -> SetMajorId(400000);
  EV_CURTP -> SetMinorId(0);

  FloatM vRef = 1.5;  // V
  FloatM voltFV = 2.0;  // V

  FloatM1D Results;
  FloatM tolerance;
  FloatM vExpected;

  PinML pinsVRev;
  PinML pinsFV;

  OpVar OpVar = OpVar::Find("exec16pins");
  if (OpVar.Valid()) {
    const Expression expr = OpVar.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
      pinsVRev = PinML("PMUOdPins");
      pinsFV = PinML("PMUEvPins");
    }
    else {
      pinsVRev = PinML("PMUOdPins_All");
      pinsFV = PinML("PMUEvPins_All");
    }
  }

  PinML const pinsAll(pinsFV+pinsVRev);

  VI.InitializeMeasure(pinsAll);
  DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(pinsAll,DIGITAL_LD_MODE_OFF);

  DIGITAL.SetLoadMode(pinsVRev,DIGITAL_LD_MODE_VTT);
  DIGITAL.SetVref(pinsVRev,vRef);

  DIGITAL.Connect(pinsVRev, DIGITAL_DCL_TO_DUT);

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetMeasureSamples(pinsFV,2);
  VI.ForceV(pinsFV, voltFV);

  std::cout << "    Testing for EvenPins mode: LOCAL" << std::endl;
  // testing MV for LOCAL mode connection
  VI.Connect(pinsFV,VI_TO_DUT,VI_MODE_LOCAL);
  VI.StartMeasure(pinsFV, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pinsFV, Results, voltFV );

  vExpected = voltFV;
  tolerance = voltFV * 0.10; // 10% of expected value
  FloatM1D EvenResultsLocalLowLimit(pinsFV.GetNumPins(), (vExpected - tolerance));
  FloatM1D EvenResultsLocalHighLimit(pinsFV.GetNumPins(), (vExpected + tolerance));
  TMResultM EvenLocalTMResult = DLOG.Value(pinsFV, Results, EvenResultsLocalLowLimit, EvenResultsLocalHighLimit, "V", "TEST(Mode_LOCAL_VM) - Even Pins, LOCAL Mode", UTL_VOID, UTL_VOID, -1);
  CHECK_EQUAL(TM_PASS, EvenLocalTMResult);
  if ((RunTime.BreakpointActive("OnFail") && (EvenLocalTMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
    EV_BreakPoint("TEST(Mode_LOCAL_VM) - Even Pins, LOCAL Mode");

  std::cout << "    Testing for EvenPins mode: VM" << std::endl;
  // testing MV for VM mode connection
  // PPMU is diconnected and measured a voltage = VRef from pinsVRef
  VI.Connect(pinsFV,VI_TO_DUT,VI_MODE_VM);
  VI.StartMeasure(pinsFV, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pinsFV, Results, vRef);

  EV_CURTP -> SetMajorId(400000 + 10000);
  EV_CURTP -> SetMinorId(0);
  vExpected = vRef;
  tolerance = vRef * 0.10; // 10% of expected value
  FloatM1D EvenResultsVMLowLimit(pinsFV.GetNumPins(), (vExpected - tolerance));
  FloatM1D EvenResultsVMHighLimit(pinsFV.GetNumPins(), (vExpected + tolerance));
  TMResultM EvenVMTMResult = DLOG.Value(pinsFV, Results, EvenResultsVMLowLimit, EvenResultsVMHighLimit, "V", "TEST(Mode_LOCAL_VM) - Even Pins, VM Mode", UTL_VOID, UTL_VOID, -1);
  CHECK_EQUAL(TM_PASS, EvenVMTMResult);
  if ((RunTime.BreakpointActive("OnFail") && (EvenLocalTMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
    EV_BreakPoint("TEST(Mode_LOCAL_VM) - Even Pins, VM Mode");

  VI.Disconnect(pinsFV);
  DIGITAL.Disconnect(pinsVRev, DIGITAL_DCL_TO_DUT);

  // swaping pin groups for testing
  PinML pinsTmp (pinsFV);
  pinsFV = pinsVRev;  // pinsFV now is Odd pins
  pinsVRev = pinsTmp;  // pinVRef now is Even pins

  VI.InitializeMeasure(pinsAll);
  DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(pinsAll,DIGITAL_LD_MODE_OFF);

  DIGITAL.SetLoadMode(pinsVRev,DIGITAL_LD_MODE_VTT);
  DIGITAL.SetVref(pinsVRev,vRef);

  DIGITAL.Connect(pinsVRev, DIGITAL_DCL_TO_DUT);

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetMeasureSamples(pinsFV,2);
  VI.ForceV(pinsFV, voltFV);

  std::cout << "    Testing for OddPins mode: LOCAL" << std::endl;
  // testing MV for LOCAL mode connection
  VI.Connect(pinsFV,VI_TO_DUT,VI_MODE_LOCAL);
  VI.StartMeasure(pinsFV, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pinsFV, Results, voltFV );

  EV_CURTP -> SetMajorId(400000 + 20000);
  EV_CURTP -> SetMinorId(0);
  vExpected = voltFV;
  tolerance = voltFV * 0.10; // 10% of expected value
  FloatM1D OddResultsLocalLowLimit(pinsFV.GetNumPins(), (vExpected - tolerance));
  FloatM1D OddResultsLocalHighLimit(pinsFV.GetNumPins(), (vExpected + tolerance));
  TMResultM OddLocalTMResult = DLOG.Value(pinsFV, Results, OddResultsLocalLowLimit, OddResultsLocalHighLimit, "V", "TEST(Mode_LOCAL_VM) - Odd Pins, LOCAL Mode", UTL_VOID, UTL_VOID, -1);
  CHECK_EQUAL(TM_PASS, OddLocalTMResult);
  if ((RunTime.BreakpointActive("OnFail") && (OddLocalTMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
    EV_BreakPoint("TEST(Mode_LOCAL_VM) - Odd Pins, LOCAL Mode");

  std::cout << "    Testing for OddPins mode: VM" << std::endl;
  // testing MV for VM mode connection
  // PPMU is diconnected and measured a voltage = VRef from pinsVRef
  VI.Connect(pinsFV,VI_TO_DUT,VI_MODE_VM);
  VI.StartMeasure(pinsFV, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
  VI.ReadMeasureAverage(pinsFV, Results, vRef);

  EV_CURTP -> SetMajorId(400000 + 30000);
  EV_CURTP -> SetMinorId(0);
  vExpected = vRef;
  tolerance = vRef * 0.10; // 10% of expected value
  FloatM1D OddResultsVMLowLimit(pinsFV.GetNumPins(), (vExpected - tolerance));
  FloatM1D OddResultsVMHighLimit(pinsFV.GetNumPins(), (vExpected + tolerance));
  TMResultM OddVMTMResult = DLOG.Value(pinsFV, Results, OddResultsVMLowLimit, OddResultsVMHighLimit, "V", "TEST(Mode_LOCAL_VM) - Odd Pins, VM Mode", UTL_VOID, UTL_VOID, -1);
  CHECK_EQUAL(TM_PASS, OddVMTMResult);
  if ((RunTime.BreakpointActive("OnFail") && (OddVMTMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
    EV_BreakPoint("TEST(Mode_LOCAL_VM) - Odd Pins, VM Mode");

  VI.Disconnect(pinsFV);
  DIGITAL.Disconnect(pinsVRev, DIGITAL_DCL_TO_DUT);
  cout << "End of TEST(Mode_LOCAL_VM)" << endl << endl;
}

// The test checks  implemantation of UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK and  UTL_VI_RESTORE_SAVED_STATE_TASK tasks of  VI_PR_CONNECT_SETUP property
// The UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task is supposed to connect dsiconnected pins in VI_MODE_VM
// The UTL_VI_RESTORE_SAVED_STATE_TASK is supposed to dsiconnected pins that have been connected in VI_MODE_VM mode by UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task.
TEST(VmMode_DcMeasure)
{
  if ((!(hut_debug_code & ENABLE_VmMode_DcMeasure)) || (systemFail)) {
    cout << endl << "Skipping TEST(VmMode_DCMeasure)" << endl;
    return;
  } 
  cout << endl << "Start of TEST(VmMode_DCMeasure)" << endl;

  EV_CURTP -> SetMajorId(500000);
  EV_CURTP -> SetMinorId(0);
  FloatM voltFV1 = 2.5;  // V
  FloatM voltFV2 = 0.5;  // V

  FloatM1D Results;
  FloatM tolerance;
  FloatM vExpected;
  FloatM iExpected = 0.0;

  PinML pinsOdd;
  PinML pinsEven;

  OpVar OpVar = OpVar::Find("exec16pins");
  if (OpVar.Valid()) {
    const Expression expr = OpVar.GetContent();
    if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
      pinsOdd = PinML("PMUOdPins");
      pinsEven = PinML("PMUEvPins");
    }
    else {
      pinsOdd = PinML("PMUOdPins_All");
      pinsEven = PinML("PMUEvPins_All");
    }
  }
  
  UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");

  PinML const pinsAll(pinsOdd+pinsEven);
  PinML const subPinsEven("P000+P002+P004+P006");

  VI.InitializeMeasure(pinsAll);
  DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);

  VI.Disconnect(pinsEven);
  VI.Connect(pinsOdd, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Force(pinsOdd, VI_FORCE_V, voltFV1, voltFV1, 1_mA);

  pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pinsAll, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, UTL_VOID, UTL_VOID));

  FloatM GX1xSimulatedValue(voltFV1);
  VI.SetMeasureVRange(pinsEven, voltFV1);
  VI.SetMeasureSamples(pinsAll, 100);
  VI.MeasureVAverage(pinsEven, Results, GX1xSimulatedValue);

  {
    EV_CURTP -> SetMajorId(500000 + 10000);
    EV_CURTP -> SetMinorId(0);
    vExpected = voltFV1;
    tolerance = voltFV1 * 0.10; // 10% of expected value
    FloatM1D EvenResultsLocalLowLimit(pinsEven.GetNumPins(), (vExpected - tolerance));
    FloatM1D EvenResultsLocalHighLimit(pinsEven.GetNumPins(), (vExpected + tolerance));
    TMResultM EvenLocalTMResult = DLOG.Value(pinsEven, Results, EvenResultsLocalLowLimit, EvenResultsLocalHighLimit, "V", "TEST(VmMode_DcMeasure) - All pins disconnected", UTL_VOID, UTL_VOID, -1);
    CHECK_EQUAL(TM_PASS, EvenLocalTMResult);
    if ((RunTime.BreakpointActive("OnFail") && (EvenLocalTMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
      EV_BreakPoint("TEST(VmMode_DcMeasure) - All pins disconnected");
  }
  
  {
    EV_CURTP -> SetMajorId(500000 + 20000);
    EV_CURTP -> SetMinorId(0);
    FloatM1D GX1xIResult;
    tolerance = 10e-6;
    VI.SetMeasureIRange(pinsOdd, 1e-3);
    VI.SetMeasureSamples(pinsOdd, 100);
    VI.MeasureIAverage(pinsOdd, GX1xIResult, 0.0);
    FloatM1D EvenResultsLocalLowLimit(pinsOdd.GetNumPins(), (iExpected - tolerance));
    FloatM1D EvenResultsLocalHighLimit(pinsOdd.GetNumPins(), (iExpected + tolerance));
    TMResultM EvenLocalTMResult = DLOG.Value(pinsOdd, GX1xIResult, EvenResultsLocalLowLimit, EvenResultsLocalHighLimit, "A", "TEST(VmMode_DcMeasure) - All pins disconnected, Drive pins", UTL_VOID, UTL_VOID, -1);
    CHECK_EQUAL(TM_PASS, EvenLocalTMResult);
    if ((RunTime.BreakpointActive("OnFail") && (EvenLocalTMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
      EV_BreakPoint("TEST(VmMode_DcMeasure) - TEST(VmMode_DcMeasure) - TEST(VmMode_DcMeasure) - All pins disconnected, Drive pins");
  }

  pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pinsAll, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));

  VI.InitializeMeasure(pinsEven);
  VI.Disconnect(pinsEven);
  VI.Connect(subPinsEven, VI_TO_DUT, VI_MODE_VM);
  VI.SetMeasureVRange(pinsEven, voltFV2);
  VI.Force(pinsOdd, VI_FORCE_V, voltFV2, voltFV2, 1_mA);

  pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pinsAll, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, UTL_VOID, UTL_VOID));

  GX1xSimulatedValue = voltFV2;
  VI.MeasureVAverage(pinsEven, Results, GX1xSimulatedValue);

  {
    EV_CURTP -> SetMajorId(500000 + 30000);
    EV_CURTP -> SetMinorId(0);
    vExpected = voltFV2;
    tolerance = voltFV2 * 0.10; // 10% of expected value
    FloatM1D EvenResultsLocalLowLimit(pinsEven.GetNumPins(), (vExpected - tolerance));
    FloatM1D EvenResultsLocalHighLimit(pinsEven.GetNumPins(), (vExpected + tolerance));
    TMResultM EvenLocalTMResult = DLOG.Value(pinsEven, Results, EvenResultsLocalLowLimit, EvenResultsLocalHighLimit, "V", "TEST(VmMode_DcMeasure) - Mixed connected and disconnected pins", UTL_VOID, UTL_VOID, -1);
    CHECK_EQUAL(TM_PASS, EvenLocalTMResult);
    if ((RunTime.BreakpointActive("OnFail") && (EvenLocalTMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
      EV_BreakPoint("TEST(VmMode_DcMeasure) - Mixed connected and disconnected pins");
  }
  
  {
    EV_CURTP -> SetMajorId(500000 + 40000);
    EV_CURTP -> SetMinorId(0);
    FloatM1D GX1xIResult;
    tolerance = 10e-6;
    VI.SetMeasureIRange(pinsOdd, 1e-3);
    VI.SetMeasureSamples(pinsOdd, 100);
    VI.MeasureIAverage(pinsOdd, GX1xIResult, 0.0);
    FloatM1D EvenResultsLocalLowLimit(pinsOdd.GetNumPins(), (iExpected - tolerance));
    FloatM1D EvenResultsLocalHighLimit(pinsOdd.GetNumPins(), (iExpected + tolerance));
    TMResultM EvenLocalTMResult = DLOG.Value(pinsOdd, GX1xIResult, EvenResultsLocalLowLimit, EvenResultsLocalHighLimit, "A", "TEST(VmMode_DcMeasure) - Mixed connected and disconnected pins, Drive pins", UTL_VOID, UTL_VOID, -1);
    CHECK_EQUAL(TM_PASS, EvenLocalTMResult);
    if ((RunTime.BreakpointActive("OnFail") && (EvenLocalTMResult != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
      EV_BreakPoint("TEST(VmMode_DcMeasure) - TEST(VmMode_DcMeasure) - Mixed connected and disconnected pins, Drive pins");  
  }

  pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pinsAll, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));
  VI.Disconnect(pinsAll);
  cout << "End of TEST(VmMode_DcMeasure)" << endl << endl;
}
