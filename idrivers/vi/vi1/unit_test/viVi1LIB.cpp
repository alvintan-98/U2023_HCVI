//-----------------------------------------------------------------------------
// viVi1LIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the vi1 driver.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.
// Requires a config with at least 1 vi1 board, in order to pass.
// The viVi1EUT.uno/viVi1HUT.una file may need to be adjusted to match the vi1 board in the
// particular tester (when the config has multiple vi1 boards and the test jig is located on a slot
// other than the slot containing the first vi1 board).
// Note that the VIS16 Jig, handwired and with questionable guard and sense connections, is going to
// cause test differences with respect to the comparable VI1x test that use the VI1x SQA Sharkfin,
// a better loadboard solution.
// Unless the HUT is explicitly doing negative testing, the viVi1LIB.err file should be empty. This
// means running the HUT in simulation should produce the same pass/fail results as running on the tester H/W.
//
// This is a 2 site program.
//
//     Diamond     Unison       Resistor
//     Channels    Channels     Values
//     ----------------------------------
//     0, 1           1, 2        50  Ohms (2 channels are tied together for ganged by 2)
//     2              3         3.92M Ohms
//     3              4
//     4              5           22M Ohms
//     5              6
//     6              7
//     7              8             2 Ohms
//     8              9           500 Ohms
//     9             10
//     10            11            5K Ohms
//     11            12
//     12            13          511K Ohms
//     13            14
//     14            15            1M Ohms
//     15            16           10  Ohms
//
//     Pins        Unison Channels
//     -------------------------------
//                 VI1 pins  //  EUT and HUT
//     pin1         3,  5
//     pin2        12, 14
//     pin3        11, 13
//     pin4         4,  6
//     pin5         1,  9
//     pin6         7,  8 (NoOp in simulator only to test NullPin PinType)
//     pin6a       16, 16
//
//                 VIS16 pins  //  EUT only
//     pin7         3,  5
//     pin8        12, 14
//     pin9        11, 13
//     pin10        4,  6
//     pin11        1,  9
//
//     PinGroups   Pins
//     -------------------------------
//     pinGroup1        pin1, pin2, pin3, pin4,          //  EUT and HUT
//                      pin7, pin8, pin9, pin10  //  EUT only
//     pinGroupOdd1     pin1, pin3,                      //  EUT and HUT
//                      pin7, pin9               //  EUT only
//     pinGroupEven1    pin2, pin4,                      //  EUT and HUT
//                      pin8, pin10              //  EUT only
//     pinGroupGangBy2  pin5,                            //  EUT and HUT
//                      pin11                    //  EUT only
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <cmath>
#include <numeric>
// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

#include "WFFid.hxx"

// debug tool
#include "unit_test/LtxUtso.h"

extern  void    EV_BreakPoint (const char *name);

#define ENABLE_SEQ_TESTING
//#define DEBUGGING
//#define DEBUG_MEASURE_CURRENT_SCALAR

using namespace std;
using namespace LTXC;
using namespace Core;

#define TEST_LoadBoardCheck
// TODO - Add more comprehensive testing of Current Clamps via Force, SetClampsI, SetMeasureIRange and ReadAlarms.
#define TEST_SYS
#define TEST_ExtendedValidation
#define TEST_Defaults
#define TEST_NoOp
#define TEST_Constraints
#define TEST_NegativeTests
#define TEST_Config
#define TEST_AnalogPinBase
#define TEST_Connect
#define TEST_Triggers
#define TEST_Force
#define TEST_Force2
#define TEST_Force3
#define TEST_Compensation
#define TEST_Misc
#define TEST_Force_Measure_Ranges
#define TEST_MEASURE_V
#define TEST_MEASURE_I
#define TEST_MeasureInit
#define TEST_Measure_API
#define TEST_Measure
#define TEST_MeasureVAverage
#define TEST_MeasureVSample
#define TEST_MeasureIAverage
#define TEST_MeasureISample
#define TEST_MeasureIAverage_Matrix
#define TEST_MeasureGangedFVMI
#define TEST_MeasureGangedFVMIMatrix
#define TEST_MeasureGangedFVWithClampsMI
#define TEST_MeasureGangedFIMI
#define TEST_Measure_Diff
#define TEST_MeasureVdiffAverage
#define TEST_MeasureVdiffSamples
#define TEST_RIPPLE
#define TEST_Waveforms
#define TEST_WaveformsI
#define TEST_WaveformsIgang
#define TEST_FVMVTriggerStep
#define TEST_FVMVAverageTriggerStep
#define TEST_FVMVSequence_01
#define TEST_FVMVSequence_02
#define TEST_SYSConnectVi1toDVM
#define TEST_CALBUSConnection
#define TEST_SPR_167738
#define TEST_GATE_MixedGroup
#define TEST_Initialize
#define TEST_FVMI_SPR175421
#define TEST_FVMI_LevelObject_SPR175421
#define TEST_CFM_NEGATIVE 1
#define TEST_VI_OPT_FVMV 1
#define TEST_VI_OPT_FVMI_NONGANGED 1
#define TEST_VI_OPT_FVMI_GANGED 1
#define TEST_VI_OPT_FIMI_NONGANGED 1
#define TEST_VI_OPT_FIMI_GANGED 1
#define TEST_VI_OPT_FIMV_NONGANGED 1
#define TEST_VI_OPT_FIMV_GANGED 1
#define TEST_VI_OPT_CHECK_AVERAGE 1
#define TEST_CFM_CONNECT 1
#define TEST_CFM_MeasureGangedFVMI
#define TEST_CFM_MeasureGangedFVWithClampsMI
#define TEST_CFM_MeasureGangedFIMI
#define TEST_SPR185273
#define TEST_SetMeasureRange_SPR188535
#define TEST_VmMode_DcMeasure

#define TEST_VmMode 1
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

extern bool LtxSoftwareUnitTest;

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  const int MAX_GANGED_CHANNELS(2);
  const double VI1_DEFAULT_TIMEOUT   = 1.0;
  const UTL::VI_FORCE_TYPE VI1_DEFAULT_FORCETYPE = VI_FORCE_V;
  const double VI1_DEFAULT_FORCE_VAL = 0.0;
  double const VI1_DEFAULT_VRANGE = 20.0;
  double const VI1_DEFAULT_IRANGE = 300e-6;
  double const VI1_DEFAULT_ICLAMP = 300e-3;
  double const VI1_DEFAULT_VCLAMP = VI1_DEFAULT_VRANGE;
  const double VI1_MAX_MEASURE_BANDWIDTH = 250E3; // in Hz
  const double VI1_DEFAULT_FILTER_SETTING = 5E3;  // in Hz
  const double VI1_MIN_MEASURE_DELAY = 1.0 / VI1_MAX_MEASURE_BANDWIDTH; // in Sec
  double const VI1_DEFAULT_MI_RANGE = VI1_DEFAULT_ICLAMP;
  double const VI1_DEFAULT_MV_RANGE = VI1_DEFAULT_VRANGE;
  const unsigned int VI1_MIN_MEASURE_SAMPLES = 1;
  double const VI1_DEFAULT_GANGED_IRANGE(MAX_GANGED_CHANNELS * VI1_DEFAULT_IRANGE);
  double const VI1_DEFAULT_GANGED_ICLAMP(MAX_GANGED_CHANNELS * VI1_DEFAULT_ICLAMP);
  double const VI1_DEFAULT_GANGED_MI_RANGE(VI1_DEFAULT_GANGED_ICLAMP);

#ifdef TEST_SPR185273
  struct ConnectPathTestStruct {
    const char* description;
    const PinML& viConnectPins;
    const PinML& matrixConnectPins;
    const PinML& matrixDisconnectPins;
    const PinML& viDisconnectPins;
    const PinML& connectedExpect;
    const PinML& disconnectedExpect;
  };
#endif

  // return true is on simulator
  bool isSim() {
    static bool isSim(LTXC::Core::TesterBusIf().isSimMode());
    return isSim;
  }
  bool isEut() {
    static bool isEut(isSim() && SYS.GetProgramFileName().Length() == 0);
    return isEut;
  }
  const bool isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP");  // VTAP is the internal name for DxV systems
  const bool isPHX(!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix

  int isDebug() {
    static int debug(0);
    static bool first(true);
    if ( first ) {
      first = false;
      char *tmp = getenv("VI1_DEBUG");
      if ( NULL != tmp ) {
        debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
      }
    }
    return debug;
  }

  void TestHeader(std::string const &str) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n    " << padding << " " << str << " " << padding << std::endl;
  }
  void SubTestHeader(std::string const &str) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
  }
  void DumpDebug1(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }

  void DumpSeqTimeout(std::string const &str) {
    static char const padding[] = "#####";
    std::cout << padding << " ERROR: " << str << " Execution Timeout " << padding << "\n" << std::endl;
  }

  //----------------------------------------------------------------------------
  void processEvent(UTL_DRIVER_EVENT event) {
    //static UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    dvrMgr->GetDriver("system_phx")->ProcessEvent(event);
    dvrMgr->GetDriver("vi1_mtx")->ProcessEvent(event);
    dvrMgr->GetDriver("vi1")->ProcessEvent(event);
    if (isEut())
      dvrMgr->GetDriver("vis16")->ProcessEvent(event);
  }

bool vi1_measure_volt_scalar( PinML  &pins,
                                double vForce,
                                double vForceRange,
                                double iClamp,
                                double iClampRange,
                                unsigned int measSample,
                                double measDelay,
                                bool exact_check = false)
{
  IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
  bool status(true);

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);
  double max_tolerance = (exact_check) ? 1.02 : 1.3 ;
  double min_tolerance = (exact_check) ? 0.98 : 0.7 ;

  FloatM1D vForceM1D      (pins.GetNumPins(),  vForce     );
  FloatM1D vForceRangeM1D (pins.GetNumPins(),  vForceRange);
  VI.ForceV( pins, vForceM1D, vForceRangeM1D );
  VI.SetMeasureIRange(pins, iClampRange);
  VI.SetClampsI(pins, iClamp);

  FloatM1D iClampM1D (pins.GetNumPins(), iClamp     );
  FloatM1D iRangeM1D (pins.GetNumPins(), iClampRange);
  FloatM1D vClampMaxM1D (pins.GetNumPins(), vForceRange );
  FloatM1D vClampMinM1D (pins.GetNumPins(), -vForceRange );
//  VI.ForceI( pins, iClampM1D, iRangeM1D     );
//  VI.SetClampsV(pins, vClampMaxM1D, vClampMinM1D);

  VIConnectPathM1D setPathM1D ( pins.GetNumPins(), VI_TO_DUT      );
  VIConnectModeM1D setModeM1D ( pins.GetNumPins(), VI_MODE_REMOTE );
  VI.Connect(pins, setPathM1D ,  setModeM1D );

  VIGateStateM1D gateState ( pins.GetNumPins(), VI_GATE_ON );
  VI.Gate( pins, gateState );

  FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);
  UnsignedM1D measSampleM1D (pins.GetNumPins(), measSample);
  FloatM1D    measDelayM1D  (pins.GetNumPins(), measDelay );

  VI.SetMeasureSamples( pins, measSampleM1D );
  VI.SetMeasureDelay  ( pins, measDelayM1D );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, filterNumM1D );
  VI.SetMeasureVRange ( pins, vForceRangeM1D );

  VIMeasureTypeS   viMeasureType ( VI_MEASURE_V );
  VIMeasureModeM1D viMeasureMode ( pins.GetNumPins(), VI_MEASURE_AVERAGE );

// Add delay for Phoenix system with D2P adaptor
  delayMgr.Wait(0.005);

  VI.ClearMeasurements(pins);
  VI.StartMeasure( pins, viMeasureType, viMeasureMode, vForceRangeM1D, measSampleM1D, measDelayM1D );

  FloatM1D simMeasAverageValue  (pins.GetNumPins(), vForce);
  FloatM1D measAverageValue  (pins.GetNumPins(),  vForce);
  VI.ReadMeasureAverage( pins, measAverageValue, simMeasAverageValue);

#if 0
  std::cout << "\t       average : " << measAverageValue << std::endl;
  if ( vForceRange > 24 ) EV_BreakPoint( " After Measure Average " );
#endif

  if( vForce > 0.01 ) {
    if( (measAverageValue > (vForce * max_tolerance ) ) || (measAverageValue < (vForce * min_tolerance) ) ){
      cout << "Warning measure average = " << measAverageValue << "\t expect= " << vForce << endl;
      cout << "average = " << measAverageValue << endl;
      status = false;
    }
  } else  if ( vForce < -0.01 ) {
    if( (measAverageValue < (vForce * max_tolerance ) ) || (measAverageValue > (vForce * min_tolerance) ) ){
      cout << "Warning measure average = " << measAverageValue << "\t expect= " << vForce << endl;
      cout << "average = " << measAverageValue << endl;
      status = false;
    }
  } else {
    // 0 voltage expect
    if( (measAverageValue > 0.25 ) || (measAverageValue <  -0.25 ) ){
      cout << "Warning measure average = " << measAverageValue << "\t expect= " << vForce << endl;
      cout << "average = " << measAverageValue << endl;
      status = false;
    }
  }

  VI.ClearMeasurements(pins);
  viMeasureMode = VI_MEASURE_SAMPLES;
  VI.StartMeasure( pins, viMeasureType, viMeasureMode, vForceRangeM1D, measSampleM1D, measDelayM1D );
  FloatM2D simulateSamp( pins.GetNumPins(), 10, vForce );
  FloatM2D sampData( pins.GetNumPins(), 10, vForce );
  VI.ReadMeasureSamples( pins, sampData, simulateSamp );

#if 0
  std::cout << "\t       samples : " << sampData << std::endl;
  if ( vForceRange > 24 ) EV_BreakPoint( " After Measure Sample " );
#endif

  if( vForce > 0.01 ) {
    if( (sampData > (vForce * max_tolerance) ) || ( sampData < (vForce * min_tolerance) ) ) {
      cout << "Error: sampData = " << sampData << endl;
      cout << "expect sampData = " << vForce << endl;
      status = false;
    }
  } else if( vForce < -0.01 ) {
    if( (sampData < (vForce * max_tolerance) ) || ( sampData > (vForce * min_tolerance) ) ) {
      cout << "Error: sampData = " << sampData << endl;
      cout << "expect sampData = " << vForce << endl;
      status = false;
    }
  } else {
    if( (sampData < -0.25 ) || ( sampData >  0.25 ) ){
      cout << "Error: sampData = " << sampData << endl;
      cout << "expect sampData = " << vForce << endl;
      status = false;
    }
  }

  UnsignedM1D simulateSampCount (pins.GetNumPins(), measSample);
  UnsignedM1D sampCountM1D(pins.GetNumPins() );
  VI.ReadMeasureCount( pins, sampCountM1D, simulateSampCount );

#if 0
  std::cout << "\t       count   : " << sampCountM1D << std::endl;
  if ( vForceRange > 24 ) EV_BreakPoint( " After Measure Count " );
#endif

  if( sampCountM1D !=  measSample ) {
    cout << "Error at sampleCount " << endl;
    cout << "sampCount= " << sampCountM1D << endl;
    status = false;
  }

  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins );

  return status;
}

bool vi1_measure_current_scalar( PinML  &pins,
                                 double rLoad,
                                 double vForce,
                                 double vForceRange,
                                 double gangFactor,
                                 double iClamp,
                                 double miRange,
                                 unsigned int measSample,
                                 double measDelay         )
{
  IMPORT_UT_CONTEXT(); // This allows the use of CHECK macros
  bool status(true);

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  double iExpect(vForce / rLoad);
  double tolerance(0.045);  // worst case rLoad error is +-4%
  double delta(iExpect * tolerance);
  double limitHi(iExpect * (1.0 + tolerance));
  double limitLo(iExpect * (1.0 - tolerance));

#ifdef DEBUG_MEASURE_CURRENT_SCALAR
  std::streamsize savedPrecision = std::cout.precision();
  std::cout.precision(2);

  std::cout << "\nvi1_measure_current_scalar: Pin["
            << pins << "] "
            << std::scientific 
            << std::setw(2)
            << "vForce " << vForce
            << ", vForceRange " << vForceRange
            << ", gangFactor " << gangFactor
            << ", iClamp " << iClamp
            << ", miRange " << miRange
            << std::fixed
            << ", measSample " << measSample
            << std::scientific 
            << ", measDelay " << measDelay
            << ", rLoad " << rLoad
            << ", iExpect " << iExpect
            << ", limitHi " << limitHi
            << ", limitLo " << limitLo
            << std::endl;

  std::cout << std::fixed;
  std::cout.precision(savedPrecision);
#endif

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-4 );

  FloatM1D vForceM1D      (pins.GetNumPins(),  vForce     );
  FloatM1D vForceRangeM1D (pins.GetNumPins(),  vForceRange);
  VI.ForceV( pins, vForceM1D, vForceRangeM1D );

  FloatM1D vClampMaxM1D (pins.GetNumPins(), vForce);
  FloatM1D vClampMinM1D (pins.GetNumPins(), -vForce );
  FloatM1D iClampM1D (pins.GetNumPins(), (iClamp * gangFactor));
  FloatM1D iRangeM1D (pins.GetNumPins(), (miRange * gangFactor));
  VI.ForceI( pins, iClampM1D, iRangeM1D );
  VI.SetClampsV(pins, vClampMaxM1D, vClampMinM1D);

  VIConnectPathM1D setPathM1D ( pins.GetNumPins(), VI_TO_DUT      );
  VIConnectModeM1D setModeM1D ( pins.GetNumPins(), (iExpect < 10e-3) ? VI_MODE_LOCAL : VI_MODE_REMOTE );
  VI.Connect(pins, setPathM1D,  setModeM1D );

  VIGateStateM1D gateState ( pins.GetNumPins(), VI_GATE_ON );
  VI.Gate( pins, gateState );

  FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);
  UnsignedM1D measSampleM1D (pins.GetNumPins(), measSample);
  FloatM1D    measDelayM1D  (pins.GetNumPins(), measDelay );

  VI.SetMeasureSamples( pins, measSampleM1D );
  VI.SetMeasureDelay  ( pins, measDelayM1D );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, filterNumM1D );
  VI.SetMeasureIRange ( pins, iRangeM1D);

  VIMeasureTypeS   viMeasureType ( VI_MEASURE_I );
  VIMeasureModeM1D viMeasureMode ( pins.GetNumPins(), VI_MEASURE_SAMPLES );

  // Need min 5ms delay for Phoenix system with D2P adaptor
  // Need ~10ms delay for longer settling time with low current range tests
  delayMgr.Wait(0.01);

#ifdef DEBUG_MEASURE_CURRENT_SCALAR
  {
    FloatM1D simMeasAverageValue  (pins.GetNumPins(), vForce);
    FloatM1D measAverageValue     (pins.GetNumPins(), 0.0);

    VI.SetMeasureVRange (pins, vForceRangeM1D);
    VI.ClearMeasurements(pins);
    VI.MeasureVAverage( pins, measAverageValue, simMeasAverageValue );
    DumpCaptureM1D(__LINE__, measAverageValue);
  }
#endif

  {
    // work-around for bad first sample (Ref. SPR 172261)
    unsigned int const numBadFirstSamples(4);
    VI.SetMeasureSamples( pins, numBadFirstSamples );
    VI.StartMeasure( pins, viMeasureType, viMeasureMode );
    delayMgr.Wait((numBadFirstSamples+1) * measDelay);  // wait for aquisition to complete
  }

  VI.ClearMeasurements(pins);
  VI.StartMeasure( pins, viMeasureType, viMeasureMode, iRangeM1D, measSampleM1D, measDelayM1D );

  FloatM1D simMeasAverageValue  (pins.GetNumPins(), iExpect);
  FloatM1D measAverageValue     (pins.GetNumPins(),  0.0);
  VI.ReadMeasureAverage( pins, measAverageValue, simMeasAverageValue);

#ifdef DEBUG_MEASURE_CURRENT_SCALAR
  DumpCaptureM1D(__LINE__, measAverageValue);
#endif
  CHECK_CLOSE(iExpect, measAverageValue, delta);
  if ( (measAverageValue < limitLo) || (limitHi < measAverageValue) )
     status = false;

  FloatM2D simulateSamp ( pins.GetNumPins(), measSample, iExpect );
  FloatM2D sampData     ( pins.GetNumPins(), measSample, 0.0 );
  VI.ReadMeasureSamples( pins, sampData, simulateSamp );

#ifdef DEBUG_MEASURE_CURRENT_SCALAR
  DumpCaptureM2D(__LINE__, sampData);
#endif
  CHECK_CLOSE(iExpect, sampData, delta);
  if ( (sampData < limitLo) || (limitHi < sampData) )
     status = false;

  UnsignedM1D simulateSampCount (pins.GetNumPins(), measSample);
  UnsignedM1D sampCountM1D(pins.GetNumPins());
  VI.ReadMeasureCount( pins, sampCountM1D, simulateSampCount );
  CHECK_EQUAL(measSample, sampCountM1D);
  if ( sampCountM1D != measSample )
     status = false;

  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins );

  return status;
}

//----------------------------------------------------------------------------------------
//            Initialization M/M1D type Structural Variables
//      where:
// SV1  - type of Value, must be M/M1D (FloatS1D, IntS1D, UnsignedS1D, StringS1D/...)
// DT1  - type of val_init array (int, unsigned, double, char*, ...)
//
// value - input value for checking function, initialization by values from val_init array
// val_init[] - array what contain input values for checking function
// init_size - size of array val_init
//----------------------------------------------------------------------------------------
template <class SV1, class DT1>
void Init_SV_M(SV1& value, const DT1 val_init[], int init_size)
{
  int i_val = 0;

  for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    value[*si1] = val_init[i_val];
    i_val = (i_val+1) % init_size;
  }
}

template <class SV1, class DT1>
void Init_SV_M1D(SV1& value, const DT1 val_init[], int init_size)
{
  int asize = value.GetSize();
  int i_val = 0, iloop;

  for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    for (iloop = 0; iloop < asize; iloop++) {
      value[*si1][iloop] = val_init[i_val];
      i_val = (i_val+1) % init_size;
    }
}

#ifdef TEST_SYS
struct Test_SysInfo {
//  public:
//    Test_SysInfo(IntS slot, IntS prefix, IntS partNumber, IntS variation) :
//      slot(slot), prefix(prefix), partNumber(partNumber), variation(variation) {}
//    ~Test_SysInfo() {}

    int  slot;
    int  prefix;
    int  partNumber;
    int  variation;
};
#endif
}  // namespace

#ifdef TEST_LoadBoardCheck
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
  if ( isVTAP )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1706, 0, 100))); // SQA DxV fixture
  else if ( isPHX )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1505, 0, 100))); // CCTest load board
  else
    UT_LoadBoardInfo();  // print installed load board
}
#endif

//--------------------------------------------------------------------------------------

#ifdef TEST_SYS
// Test the SYS API's that return information specific to this instrument

TEST(SYS)
{
  // run on simulator EUT only
  if (!isSim() || (SYS.GetProgramFileName().Length() != 0)) {
    TestHeader("Skipping SYS");
    return;
  } else {
    TestHeader("SYS");
  }

  // Test_SysInfo[] needs to match the unison_config PHX_VI1x content
  std::vector<Test_SysInfo> const values {
    {  3, 979, 1708, 0, }
  };

  DumpDebug1("SYS.GetHardwareType");
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    StringS1D Info = SYS.GetHardwareType(tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      CHECK_EQUAL(1, Info.GetSize());
      bool found_VI1(false);
      for ( RStringS1DIter instr = Info.Begin(); ! instr.End(); ++instr ) {
        if ( isDebug() ) {
          std::cout << "Slot: " << std::setw(2) << tsi.slot << ", Instrument: " << *instr << std::endl;
        }
        if (*instr == "VI1") {
          found_VI1 = true;
        }
      }
      CHECK_EQUAL(true, found_VI1);
    }
  }

  DumpDebug1("SYS.TesterBoardInfo");
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    BoardInfoStruct Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      if ( isDebug() ) {
        std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << Info.PartName
                  << " " << std::setw(3) << Info.Prefix << "-" << std::setw(4) << Info.PartNumber << "-" << std::setw(2) << std::setfill('0') << Info.Variation << " Rev(" << Info.Revision
                  << "), Serial# : " << std::setw(8) << Info.SerialNumber << ", EEPROM Last Updated : \'" << Info.Date << "\'"
                  << std::endl;
      }
      CHECK_EQUAL("PHX_VI1x", Info.PartName);
      CHECK_EQUAL(tsi.prefix, Info.Prefix);
      CHECK_EQUAL(tsi.partNumber, Info.PartNumber);
      CHECK_EQUAL(tsi.variation, Info.Variation);
      // Skip checking of Info.Revision, it isn't available in simulation mode
      //CHECK(Info.SerialNumber == "0");
      CHECK_EQUAL("0", Info.SerialNumber );
      // Skip checking of Info.Date, it isn't available in simulation mode
    }
  }
}
#endif

//--------------------------------------------------------------------------------------

#ifdef TEST_ExtendedValidation
// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  // run both on simulator and tester
  TestHeader("ExtendedValidation");

  char const pinname[] = "pinGroup1";
  char const IUname[] = "vi1";
  char const drivername[] = "vi1";

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}
#endif

//--------------------------------------------------------------------------------------

#ifdef TEST_Defaults
// Test the default property values
// Defaults are tested after test program load and again after start-of-test
// No need to test using single pin to test get default values;
// test using single pin performed when testing get apis
TEST(Defaults)
{
  // run both on simulator and tester
  // run on tester to exercise init/sot/eot code accessing hw
  TestHeader("Defaults");

  processEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD); // gcov

  PinML pins("pinGroup1");
  PinM gangedPin("pin5");

  for (int cnt(0); cnt < 3; ++cnt) {
    switch (cnt) {
    case 0: processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD); break;
    case 1: processEvent(UTL_DRIVER_EVENT_PROGRAM_START); break;
    case 2: processEvent(UTL_DRIVER_EVENT_END_OF_TEST); break;
    default: break;
    }
    if (isSim()) {
    // Connect
    {
      // Analog/Cal Bus Check
      ConnectStateM1D connect_state;
      connect_state = SYS.GetConnectState(pins);
      CHECK_EQUAL( CONNECT_OFF, connect_state );

      CHECK_EQUAL( VI_DISCONNECTED,     VI.GetConnectPath( pins ));
      CHECK_EQUAL( VI_MODE_LOCAL,       VI.GetConnectMode( pins ));
      CHECK_EQUAL( VI_MODE_LOCAL,       VI.GetConnectDZMode( pins ));
      CHECK_EQUAL( VI_SWITCH_HOT,       VI.GetSwitchMode( pins  ));
      CHECK_EQUAL( VI_GATE_OFF_LOZ,     VI.GetGateState( pins   ));

      CHECK_EQUAL( "", VI.GetSourceTriggerSyncRef( pins,  VI_TRIGGER_START));
      CHECK_EQUAL( "", VI.GetSourceTriggerSyncRef( pins,  VI_TRIGGER_STEP ));

      CHECK_EQUAL( CONNECT_OFF,  VI.GetSourceTriggerConnectState( pins, VI_TRIGGER_START));
      CHECK_EQUAL( CONNECT_OFF,  VI.GetSourceTriggerConnectState( pins, VI_TRIGGER_STEP));

      CHECK_EQUAL( CONNECT_OFF,  VI.GetMeasureTriggerConnectState( pins, VI_TRIGGER_START));
      CHECK_EQUAL( CONNECT_OFF,  VI.GetMeasureTriggerConnectState( pins, VI_TRIGGER_STEP ));

      CHECK_EQUAL( "",  VI.GetMeasureTriggerSyncRef( pins,  VI_TRIGGER_START));
      CHECK_EQUAL( "",  VI.GetMeasureTriggerSyncRef( pins,  VI_TRIGGER_STEP ));
    }

    // Config
    {
      CHECK_CLOSE( 60.0,      VI.GetConfigV(pins),      1.0E-9 );
      CHECK_CLOSE(  0.3,      VI.GetConfigI(pins),      1.0E-9 );
      CHECK_CLOSE(  0.6,      VI.GetConfigI(gangedPin), 1.0E-9 );
      CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins) );
    }

    // Force
    {
      CHECK_EQUAL( VI_FORCE_V,    VI.GetForceType(pins)         );
      CHECK_CLOSE(        0.0,    VI.GetForceV(pins),      1E-9 );
      CHECK_CLOSE(        0.0,    VI.GetForceI(pins),      1E-9 );
      CHECK_CLOSE(       20.0,    VI.GetForceVRange(pins), 1E-9 );
      CHECK_CLOSE(     300E-6,    VI.GetForceIRange(pins), 1E-9 );
      CHECK_CLOSE(     600E-6,    VI.GetForceIRange(gangedPin), 1E-9 );
      CHECK_CLOSE(        0.0,    VI.GetClampImax(pins),   1E-9 );
      CHECK_CLOSE(        0.0,    VI.GetClampImin(pins),   1E-9 );
      CHECK_CLOSE(        0.0,    VI.GetClampImax(gangedPin),   1E-9 );
      CHECK_CLOSE(        0.0,    VI.GetClampImin(gangedPin),   1E-9 );
      CHECK_CLOSE(       20.0,    VI.GetClampVmax(pins),   1E-9 );
      CHECK_CLOSE(      -20.0,    VI.GetClampVmin(pins),   1E-9 );
    }

    // Measure
    {
      CHECK_EQUAL( MEASURE_PARALLEL         , VI.GetMeasureMethod() );
      CHECK_EQUAL( VI_MEASURE_V             , VI.GetMeasureType(pins) );
      CHECK_EQUAL( VI_MEASURE_AVERAGE       , VI.GetMeasureMode(pins) );
      CHECK_EQUAL( 1                        , VI.GetMeasureSamples(pins) );
      CHECK_EQUAL( 1                        , VI.GetSamplesAverageCount(pins) );
      CHECK_EQUAL( VI_FILTER_BYPASS         , VI.GetMeasureFilterType(pins) );
      CHECK_CLOSE( VI1_MAX_MEASURE_BANDWIDTH, VI.GetMeasureFilterFrequency(pins), 1E-9 );
      CHECK_CLOSE( VI1_MIN_MEASURE_DELAY    , VI.GetMeasureDelay(pins), 1E-9 );
      CHECK_EQUAL( UTL_FAIL_VALUE           , VI.GetInvalidMeasureValue(pins) );
      CHECK_CLOSE(  300E-6                  , VI.GetMeasureIRange(pins), 1E-9 );
      CHECK_CLOSE(  600E-6                  , VI.GetMeasureIRange(gangedPin), 1E-9 );
      CHECK_CLOSE( 20.0                     , VI.GetMeasureVRange(pins), 1E-9 );
    }

    // Compensation
    {
      CHECK_EQUAL( VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pins) );  // TODO - should the value be VI_COMP_MIN_OVERSHOOT
      CHECK_CLOSE( 1.0E-11              , VI.GetCompensationVCload(pins), 1E-12 );  // TODO - should the value be 0.0  // TODO - add check of a ganged pin
      CHECK_CLOSE( 6.0E3                , VI.GetBandwidth(pins), 1E-9 );
    }

    // Waveforms
    {
      StringS1D names(0);
      CHECK_EQUAL(names, VI.GetWaveformNames(pins[0]));
      PinM vis16pin("pin7");
      CHECK_EQUAL(names, VI.GetWaveformNames(vis16pin));
    }

    // Ripple
    {
      CHECK_EQUAL( VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath( pins ));
      CHECK_EQUAL( VI_RIPPLE_NONINVERTED,  VI.GetRippleMode( pins));
    }

    // Misc
    {
      CHECK_CLOSE(   1.0, VI.GetTimeout(),                1.0E-12);
      CHECK_CLOSE(   1.0, VI.ReadDutyCycleCredit( pins ), 1.0E-12);
      CHECK_EQUAL(     0, VI.ReadAlarms( pins )                  );
      CHECK_CLOSE(  60.0, VI.GetRailVmax( pins ),         1.0E-12);
      CHECK_CLOSE( -60.0, VI.GetRailVmin( pins ),         1.0E-12);

      CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );
      CHECK_EQUAL( false, VI.WaitForCharge( pins ) );
    }
    }
  }
  // perform all tests in sot state 
  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
}
#endif

//--------------------------------------------------------------------------------------

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
#ifdef TEST_NoOp
TEST(NoOp)
{
  // run on simulator only
  if (!isSim()) {
    TestHeader("Skipping NoOp");
    return;
  } else {
    TestHeader("NoOp");
  }

  PinML pins("pinGroup1");
  PinML nullPins("pinGroupNullPin");

  // Config
  VI.SetConfig(pins, 0.0, 0.0);
  CHECK_EQUAL(60.0, VI.GetConfigV(pins));
  CHECK_EQUAL(0.3, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfig (pins, 3.0, 0.01, VI_CONFIG_PULSED);
  CHECK_EQUAL(60.0, VI.GetConfigV(pins));
  CHECK_EQUAL(0.3, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfigIndependent(pins);
  CHECK_EQUAL(60.0, VI.GetConfigV(pins));
  CHECK_EQUAL(0.3, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  // Connect
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_REMOTE);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
  VI.Disconnect(pins);

  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));

  // Measure
  VI.ClearMeasurements(pins);

  // Waveform
  VI.StopWaveform(pins);

  // Null Pins
  VI.DefineSineWaveform (
    "SineWaveform",
    nullPins,       // PinML structure
    3.5,            // voltage or current sine wave amplitude
    -2.0,           // voltage or current sine wave offset
    200.0,          // Sine wave frequency in Hz
    0.0,            // Sine wave phase in radians
    128,            // number of samples in the waveform
    VI_FORCE_V );
  VI.SetWaveformRange("SineWaveform", 6.0);
  VI.SetWaveformLoopCount("SineWaveform", 2);
  VI.LoadWaveform("SineWaveform");
  VI.SelectWaveform("SineWaveform", nullPins);
  VI.PrepareWaveform();
  VI.StartWaveform(nullPins);
  VI.StopWaveform(nullPins);
  VI.DeleteWaveform("SineWaveform");

  // Miscellaneous

  VI.WaitForCharge(pins);
  VI.SetRailsV(pins, 60.0, -60.0);
  VI.SetRailsV(pins, 60.0, -60.0, VI_RAILS_POSITIVE);
  VI.SetRailsV(pins, 60.0, -60.0, VI_RAILS_NEGATIVE);
  VI.SetRailsV(pins, 60.0, -60.0, VI_RAILS_BALANCED);
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
  DumpDebug1("SEQ recording NoOP API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("VI1_VI_Seq_NoOpTest");
  {
    // Config
    VI.SetConfig(pins, 0.0, 0.0);
    CHECK_EQUAL(60.0, VI.GetConfigV(pins));
    CHECK_EQUAL(0.3, VI.GetConfigI(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    VI.SetConfig (pins, 3.0, 0.01, VI_CONFIG_PULSED);
    CHECK_EQUAL(60.0, VI.GetConfigV(pins));
    CHECK_EQUAL(0.3, VI.GetConfigI(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    VI.SetConfigIndependent(pins);
    CHECK_EQUAL(60.0, VI.GetConfigV(pins));
    CHECK_EQUAL(0.3, VI.GetConfigI(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    // Connect - Connect/Disconnect not allowed in data sequence recordings for VI1x

    VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));

    // Measure
    VI.ClearMeasurements(pins);

    // Waveform
    VI.StopWaveform(pins);

    // Null Pins
    VI.DefineSineWaveform (
      "SineWaveform",
      nullPins,       // PinML structure
      3.5,            // voltage or current sine wave amplitude
      -2.0,           // voltage or current sine wave offset
      200.0,          // Sine wave frequency in Hz
      0.0,            // Sine wave phase in radians
      128,            // number of samples in the waveform
      VI_FORCE_V );
    VI.SetWaveformRange("SineWaveform", 6.0);
    VI.SetWaveformLoopCount("SineWaveform", 2);
    VI.LoadWaveform("SineWaveform");
    VI.SelectWaveform("SineWaveform", nullPins);
    VI.PrepareWaveform();
    VI.StartWaveform(nullPins);
    VI.StopWaveform(nullPins);
    VI.DeleteWaveform("SineWaveform");

      // Miscellaneous

    VI.WaitForCharge(pins);
    VI.SetRailsV(pins, 60.0, -60.0);
    VI.SetRailsV(pins, 60.0, -60.0, VI_RAILS_POSITIVE);
    VI.SetRailsV(pins, 60.0, -60.0, VI_RAILS_NEGATIVE);
    VI.SetRailsV(pins, 60.0, -60.0, VI_RAILS_BALANCED);
    VI.SetAccuracy(pins, VI_ACCURACY_LOW);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  }
  SEQ.EndRecording();
  DumpDebug1("SEQ.Start VI1_VI_Seq_NoOpTest");
  SEQ.Start("VI1_VI_Seq_NoOpTest");
  if (SEQ.Wait()) {
    DumpSeqTimeout("VI1_VI_Seq_NoOpTest");
    SEQ.Stop();
  }
  SEQ.DeleteAll();
#endif
}
#endif

//--------------------------------------------------------------------------------------

// Test the Constraints routines
#ifdef TEST_Constraints
TEST(Constraints)
{
  // run on simulator only
  if (!isSim()) {
    TestHeader("Skipping Constraints");
    return;
  } else {
    TestHeader("Constraints");
  }

  // test using pinlist
  PinML pins("pinGroup1");
  FloatS1D fmin, fmax;
  IntS1D   iMin, iMax;
  UnsignedS1D uMin, uMax;

  // Config
  VI.GetConstraints(pins, VI_CONSTR_CONFIG_V,  fmax, fmin );
  CHECK_CLOSE( 60.0,        fmax,   1.0E-9);
  CHECK_CLOSE(-60.0,        fmin,   1.0E-9);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_I,  fmax, fmin );
  CHECK_CLOSE(  0.3,        fmax,   1.0E-9);
  CHECK_CLOSE( -0.3,        fmin,   1.0E-9);

  // Force
  VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
  CHECK_CLOSE(  60.0,       fmax,   1.0E-9);
  CHECK_CLOSE( -60.0,       fmin,   1.0E-9);

  VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
  CHECK_CLOSE(   0.3,       fmax,   1.0E-9);
  CHECK_CLOSE(  -0.3,       fmin,   1.0E-9);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK_CLOSE(   0.3,       fmax,   1.0E-9);
  CHECK_CLOSE(   0.0,       fmin,   1.0E-9);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK_CLOSE(   0.0,       fmax,   1.0E-9);
  CHECK_CLOSE(  -0.3,       fmin,   1.0E-9 );

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
  CHECK_CLOSE(   60.0,      fmax,   1.0E-9 );
  CHECK_CLOSE(  -60.0,      fmin,   1.0E-9 );

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
  CHECK_CLOSE(   60.0,      fmax,   1.0E-9);
  CHECK_CLOSE(  -60.0,      fmin,   1.0E-9);

  VI.GetConstraints(pins, VI_CONSTR_CLOAD, fmax, fmin);
  CHECK_CLOSE( 1.0E-4 ,     fmax,   1.0E-6);
  CHECK_CLOSE( 1.0E-11,     fmin,   1.0E-6);

  // Measure
  VI.GetConstraints(pins, VI_CONSTR_VMEASURE,  fmax, fmin );
  CHECK_CLOSE(   60.0,      fmax,   1.0E-9 );
  CHECK_CLOSE(  -60.0,      fmin,   1.0E-9 );

  VI.GetConstraints(pins, VI_CONSTR_IMEASURE,  fmax, fmin );
  CHECK_CLOSE(  0.3,        fmax,   1.0E-9);
  CHECK_CLOSE( -0.3,        fmin,   1.0E-9);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, iMax, iMin );
  CHECK_EQUAL(  7168,    iMax   );
  CHECK_EQUAL(     1,    iMin   );

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin );
  CHECK_CLOSE(      1.0,    fmax,   1.0E-12 );
  CHECK_CLOSE((1/250E3),    fmin,   1.0E-12 );

  // Compensation
  VI.GetConstraints(pins, VI_CONSTR_CLOAD,  fmax, fmin );
  CHECK_CLOSE( 1.0E-4,      fmax,   1.0E-12 );
  CHECK_CLOSE( 1.0E-11,     fmin,   1.0E-12 );

  // Waveform
  VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLE_RATE, fmax, fmin );
  CHECK_CLOSE(     1.0,   fmin,     1.0E-12 );
  CHECK_CLOSE(   625E3* 1024,   fmax,     1.0E-12 );

  VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_LOOP_COUNT, iMax, iMin);
  CHECK_EQUAL(      0,    iMin );
  CHECK_EQUAL(      UINT_MAX / 6144,    iMax );

  VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLES, uMax, uMin );
  CHECK_EQUAL(      1,    uMin  ); 
  CHECK_EQUAL(   6144,    uMax  );

    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Constraint API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_ConstraintTest");
    {
      // Config
      VI.GetConstraints(pins, VI_CONSTR_CONFIG_V,  fmax, fmin );
      CHECK_CLOSE( 60.0,        fmax,   1.0E-9);
      CHECK_CLOSE(-60.0,        fmin,   1.0E-9);

      VI.GetConstraints(pins, VI_CONSTR_CONFIG_I,  fmax, fmin );
      CHECK_CLOSE(  0.3,        fmax,   1.0E-9);
      CHECK_CLOSE( -0.3,        fmin,   1.0E-9);

      // Force
      VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
      CHECK_CLOSE(  60.0,       fmax,   1.0E-9);
      CHECK_CLOSE( -60.0,       fmin,   1.0E-9);

      VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
      CHECK_CLOSE(   0.3,       fmax,   1.0E-9);
      CHECK_CLOSE(  -0.3,       fmin,   1.0E-9);

      VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
      CHECK_CLOSE(   0.3,       fmax,   1.0E-9);
      CHECK_CLOSE(   0.0,       fmin,   1.0E-9);

      VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
      CHECK_CLOSE(   0.0,       fmax,   1.0E-9);
      CHECK_CLOSE(  -0.3,       fmin,   1.0E-9 );

      VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
      CHECK_CLOSE(   60.0,      fmax,   1.0E-9 );
      CHECK_CLOSE(  -60.0,      fmin,   1.0E-9 );

      VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
      CHECK_CLOSE(   60.0,      fmax,   1.0E-9);
      CHECK_CLOSE(  -60.0,      fmin,   1.0E-9);

      VI.GetConstraints(pins, VI_CONSTR_CLOAD, fmax, fmin);
      CHECK_CLOSE( 1.0E-4 ,     fmax,   1.0E-6);
      CHECK_CLOSE( 1.0E-11,     fmin,   1.0E-6);

      // Measure
      VI.GetConstraints(pins, VI_CONSTR_VMEASURE,  fmax, fmin );
      CHECK_CLOSE(   60.0,      fmax,   1.0E-9 );
      CHECK_CLOSE(  -60.0,      fmin,   1.0E-9 );

      VI.GetConstraints(pins, VI_CONSTR_IMEASURE,  fmax, fmin );
      CHECK_CLOSE(  0.3,        fmax,   1.0E-9);
      CHECK_CLOSE( -0.3,        fmin,   1.0E-9);

      VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, iMax, iMin );
      CHECK_EQUAL(  7168,    iMax   );
      CHECK_EQUAL(     1,    iMin   );

      VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin );
      CHECK_CLOSE(      1.0,    fmax,   1.0E-12 );
      CHECK_CLOSE((1/250E3),    fmin,   1.0E-12 );

      // Compensation
      VI.GetConstraints(pins, VI_CONSTR_CLOAD,  fmax, fmin );
      CHECK_CLOSE( 1.0E-4,      fmax,   1.0E-12 );
      CHECK_CLOSE( 1.0E-11,     fmin,   1.0E-12 );

      // Waveform
      VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLE_RATE, fmax, fmin );
      CHECK_CLOSE(     1.0,   fmin,     1.0E-12 );
      CHECK_CLOSE(   625E3* 1024,   fmax,     1.0E-12 );

      VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_LOOP_COUNT, iMax, iMin);
      CHECK_EQUAL(      0,    iMin );
      CHECK_EQUAL(      UINT_MAX / 6144,    iMax );

      VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLES, uMax, uMin );
      CHECK_EQUAL(      1,    uMin  ); 
      CHECK_EQUAL(   6144,    uMax  );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_ConstraintTest");
    SEQ.Start("VI1_VI_Seq_ConstraintTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_ConstraintTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
}
#endif

//--------------------------------------------------------------------------------------

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate vivi1EUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   vivi1EUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
#ifdef TEST_NegativeTests
TEST(NegativeTests)
{
  // run on EUT only
  if ( !LtxSoftwareUnitTest ) {
    TestHeader("Skipping NegativeTests");
    return;
  }
  TestHeader("NegativeTests");

  DumpDebug1("Bad Adapter Board");
  SetActiveAdapterboard("bad_Vconstraints_lb");
  SetActiveAdapterboard("bad_nogang_lb");
  SetActiveAdapterboard("bad_gang_lb");
  SetActiveAdapterboard("bad_pins_lb");
  SetActiveAdapterboard("bad_instruments_lb");

  SetActiveAdapterboard("my_lb_full");

  PinML pin1("pin1");
  PinML pins("pinGroup1");
  PinML pin3ab("pin3");
  pin3ab+= "pin3a";

  // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  StringS syncRefName("Sync1");

  // Config
  VI.SetConfig(pin1, 100.0, 1.0);
  VI.SetConfig(pin1, -100.0, -1.0, static_cast<VI_CONFIG_MODE>(-1));

  // Connect
  VI.Connect( pins, VI_TO_DUT, VI_MODE_REMOTE_HIZ );
  VI.Connect( pins, VI_TO_DUT, VI_MODE_VM );
  VI.Connect( pins, VI_TO_DUT, VI_MODE_THROUGH);
  VI.Connect(pin3ab, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, static_cast<VI_CONNECT_MODE>(-1));
  VI.ConnectMS( pins );
  VI.DisconnectMS( pins );
  CHECK_EQUAL((int)UTL_VOID_VALUE, VI.GetMSState(pins));

  // Gate
  VI.Gate       (pins, VI_GATE_OFF_HIZ);
  VI.SetGateMode(pins, VI_GATE_NO_AUTO_OFF);
  CHECK_EQUAL((int)UTL_VOID_VALUE, VI.GetGateMode(pins));
  VI.SetGateTime(pins, 0.0);
  CHECK_EQUAL((double)UTL_VOID_VALUE, VI.GetGateTime(pins));

  // Clamps
  VI.SetClampsI(pins, 1.0);      // iclamp > max
  VI.SetClampsI(pins, 0, -1.0);  // iclmap < min  
  VI.SetClampsV(pins, 100.0, -100.0);
  {
    PinML pin6a("pin6a");
    VI.ForceI(pin6a, VI1_DEFAULT_FORCE_VAL, 300e-3);
    VI.SetClampsV(pin6a, 21.0, -20.0);
    VI.SetClampsV(pin6a, 20.0, -22.0);
    FloatM clampH(20.0), clampL(-20.0);
    clampH[SITE_2] = 23.0;
    VI.SetClampsV(pin6a, clampH, clampL);
    clampH[SITE_2] = 20.0;
    clampL[SITE_2] = -24.0;
    VI.SetClampsV(pin6a, clampH, clampL);
    VI.ForceI(pin6a, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE);
  }

  // Force
  VI.ForceV(pins, 2.0, -1.9); // must comply with force <= range, imitate user constraints test
  VI.ForceV(pins, 100.0); // must comply with force <= hwrange
  VI.ForceV(pins, 2.1, 2.0); // must comply with force <= range
  VI.ForceV(pins, 100.0, 61.0); // must comply with force <= hwrange
  VI.Force(pins, VI_FORCE_V, 100.0, 61.0, 1.0); // must comply with force <= hwrange
  VI.ForceI(pins, 1.0); // must comply with force <= hwrange
  {
    VI.SetClampsV(pins, 60.0, -60.0);
    VI.ForceI(pins, 101e-3); // must comply with force FI/CV
    VI.ForceI(pins, -101e-3); // must comply with force FI/CV
    FloatM iforce(0.1), irange(1e-6);
    iforce[SITE_2] += 1.0e-12;
    VI.ForceI(pins, iforce); // must comply with force FI/CV
    iforce[SITE_2] = -iforce[SITE_2];
    VI.ForceI(pins, iforce); // must comply with force FI/CV
    iforce[SITE_1] = 1.0e-6;
    iforce[SITE_2] = 3.0e-6 + 1.0e-12;
    VI.ForceI(pins, iforce, irange); // must comply with force <= hwrange
    iforce[SITE_1] = 10.0e-6;
    iforce[SITE_2] = 11.0e-6;
    irange = 10.0e-6;
    VI.ForceI(pins, iforce, irange); // must comply with force <= range
    iforce[SITE_1] = 99.0e-3;
    iforce[SITE_2] = 100.0e-3;
    irange[SITE_1] = 100.0e-3;
    irange[SITE_2] = 100.0e-3 + 1.0e-12;
    VI.ForceI(pins, iforce, irange); // must comply with FI/CV
    iforce[SITE_2] = -100.0e-3;
    VI.ForceI(pins, iforce, irange); // must comply with FI/CV
    VI.ForceI(pins, 100.0e-3, 100.0e-3 + 1.0e-12); // must comply with FI/CV
    VI.ForceI(pins, -100.0e-3, 100.0e-3 + 1.0e-12); // must comply with FI/CV
    VI.SetClampsV(pins, 20.0, -20.0);
  }
  VI.ForceI(pins, 1.1, 2.0); // must comply with force/range <= hwrange
  VI.ForceI(pins, 1e-3, 1e-6); // must comply with force <= range
  VI.Force(pins, VI_FORCE_I, 100.0, 61.0, 1.0); // must comply with force <= hwrange
  VI.SetMeasureIRange(pins, 0.3); // no error expected from this statement
  VI.ForceV(pins, 21.0); // must comply with V/I ranges
  VI.ForceV(pins, 21.0, 60.0); // must comply with V/I ranges
  VI.Force(pin1, VI_FORCE_V, 3.0, 3.0, 1.0); // must comply with max CI limit
  VI.SetMeasureIRange(pin1, 0.01); // no error expected from this statement
  VI.Force(pin1, VI_FORCE_V, 2.0, 22.0, 0.01, (0.1+1.0e-12), (-0.1), UTL_VOID); // must comply with FV/CI
  VI.Force(pin1, VI_FORCE_V, 2.0, 22.0, 0.01, (0.1), (-0.1-1.0e-12), UTL_VOID); // must comply with FV/CI
  VI.ForceI(pin1, 3.0e-3+1.0e-12, 1.0e-3); // must comply with force <= hwrange
  VI.ForceI(pin1, 11e-3, 10e-3); // must comply with force <= range
  VI.Force(pin1, VI_FORCE_I, 3.0e-6+1.0e-12, 1.0e-6, 2.0, 2.0, -2.0, UTL_VOID); // must comply with force <= hwrange
  VI.Force(pin1, VI_FORCE_I, 3.0e-3, 0.1+1.0e-12, 22.0, 20.0+1.0e-12, -20.0, UTL_VOID); // must comply with FI/CV
  VI.Force(pin1, VI_FORCE_I, -3.0e-3, -0.1-1.0e-12, 22.0, 20.0, -20.0-1.0e-12, UTL_VOID); // must comply with FI/CV
//  VI.Force(pins, VI_FORCE_V, 2.0, 21.0, 1e-3, 1.0); // must comply with FV/CI
  {
    FloatM value(1.0), range(-1.9), mrange(20.0);
    value[SITE_1] = 2.0;
    VI.ForceV(pins, value, range); // must comply with force <= range, imitate user constraints test
    value[SITE_1] = 21.0;
    range = 60.0;
    VI.ForceV(pins, value); // must comply with V/I ranges
    VI.ForceV(pins, value, range); // must comply with force <= range
    value[SITE_1] = 2.1;
    range = 2.0;
    VI.ForceV(pins, value, range); // must comply with force <= range
    value[SITE_1] = 2.0;
    range[SITE_1] = 21.0;
    range[SITE_2] = 22.0;
    FloatM clampH(0.1), clampL(-0.1);
    clampH[SITE_2] += 1.0e-12;
    VI.Force(pin1, VI_FORCE_V, value, range, 0.01, clampH, clampL, UTL_VOID); // must comply with FV/CI
    clampH[SITE_2] = 0.1;
    clampL[SITE_2] -= 1.0e-12;
    VI.Force(pin1, VI_FORCE_V, value, range, 0.01, clampH, clampL, UTL_VOID); // must comply with FV/CI
    CHECK_EQUAL(0.0, VI.GetForceV(pins));
    value[SITE_1] = 3.0e-3;
    value[SITE_2] = 3.0e-3 + 1.0e-12;
    range[SITE_1] = 1.0e-3;
    range[SITE_2] = 2.0e-3;
    clampH = 2.0;
    clampL = -2.0;
    VI.Force(pin1, VI_FORCE_I, value, range, mrange, clampH, clampL, UTL_VOID); // must comply with force <= hwrange
    value[SITE_1] = 40.0e-3;
    value[SITE_2] = 50.0e-3;
    range[SITE_1] = 100.0e-3;
    range[SITE_2] = 100.0e-3 + 1.0e-12;
    mrange = 22.0;
    clampH[SITE_2] = 20.0 + 1.0e-12;
    clampL = -20.0;
    VI.Force(pin1, VI_FORCE_I, value, range, mrange, clampH, clampL, UTL_VOID); // must comply with FI/CV
    value = -value;
    clampH[SITE_2] = 20.0;
    clampL[SITE_2] -= 1.0e-12;
    VI.Force(pin1, VI_FORCE_I, value, range, mrange, clampH, clampL, UTL_VOID); // must comply with FI/CV
  }
  // Validations in StartMeasure
  {
    // FIMV
    VI.Force(pins, VI_FORCE_I, 0.08, 0.1, 20.0, 20.0, -20.0, UTL_VOID);
    VI.SetClampsV(pins, 21.0, -21.0);
    VI.StartMeasure(pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE, 18.0, 1, 4.0e-6);
    VI.StartMeasure(pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE, -18.0, 1, 4.0e-6);
    
    // FIMI
    VI.Force(pins, VI_FORCE_I, 0.08, 0.1, 20.0, 20.0, -20.0, UTL_VOID);
    VI.SetClampsI(pins, 0.3, -0.3);
    VI.StartMeasure(pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.3, 1, 4.0e-6);
    VI.StartMeasure(pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, -0.3, 1, 4.0e-6);
    
    // FVMV
    VI.Force(pins, VI_FORCE_V, 10.0, 20.0, 0.3, 0.3, -0.3, UTL_VOID);
    VI.StartMeasure(pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE, 22.0, 1, 4.0e-6);
    VI.StartMeasure(pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE, -22.0, 1, 4.0e-6);
    
    // restore pins back to their defaults
    VI.ForceI(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE);
    VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  }
  // Validations in StartMeasureDiff
  {
    PinML pinOdd1("pinGroupOdd1");
    PinML pinEven1("pinGroupEven1");
    
    // FIMV
    VI.Force(pins, VI_FORCE_I, 0.08, 0.1, 20.0, 20.0, -20.0, UTL_VOID);
    VI.SetClampsV(pins, 20.0, -20.0);
    VI.StartMeasureDiff(pinOdd1, pinEven1, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 4.0, 1, 4.0e-6);
    VI.StartMeasureDiff(pinOdd1, pinEven1, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -4.0, 1, 4.0e-6);
    
    // FVMV
    VI.Force(pins, VI_FORCE_V, 1.0, 2.0, 0.3, 0.3, -0.3, UTL_VOID);
    VI.StartMeasureDiff(pinOdd1, pinEven1, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 5.0, 1, 4.0e-6);
    VI.StartMeasureDiff(pinOdd1, pinEven1, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -5.0, 1, 4.0e-6);
    
    // restore pins back to their defaults
    VI.ForceI(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE);
    VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
    
    // Multiple sites
    FloatM vclampH(20.0), vclampL(-20.0);
    vclampH[SITE_2] = 19.2;
    vclampL[SITE_2] = -19.2;
    
    // FIMV
    VI.Force(pins, VI_FORCE_I, 0.08, 0.1, 20.0, 20.0, -20.0, UTL_VOID);
    VI.SetClampsV(pins, vclampH, vclampL);
    VI.StartMeasureDiff(pinOdd1, pinEven1, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 4.0, 1, 4.0e-6);
    VI.StartMeasureDiff(pinOdd1, pinEven1, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -4.0, 1, 4.0e-6);
  
    // FVMV
    VI.Force(pins, VI_FORCE_V, 1.0, 2.0, 0.3, 0.3, -0.3, UTL_VOID);
    VI.StartMeasureDiff(pinOdd1, pinEven1, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 5.0, 1, 4.0e-6);
    VI.StartMeasureDiff(pinOdd1, pinEven1, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -5.0, 1, 4.0e-6);
    
    // restore pins back to their defaults
    VI.SetClampsV(pins, 20.0, -20.0);
    VI.ForceI(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE);
    VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  }

  // Measure
  VI.StartMeasure( pins, VI_MEASURE_RAIL_MAX, VI_MEASURE_AVERAGE );
  VI.StartMeasure( pins, VI_MEASURE_RAIL_MIN, VI_MEASURE_AVERAGE );
  VI.StartMeasure( pins, VI_MEASURE_MS_HS,    VI_MEASURE_AVERAGE );
  VI.StartMeasure( pins, VI_MEASURE_MS_LS,    VI_MEASURE_AVERAGE );
  VI.StartMeasure( pins, VI_MEASURE_VCHARGE,  VI_MEASURE_AVERAGE );
  VI.SetMeasureIRange(pin1, 0.3 + 1.0e-12);
  VI.SetMeasureVRange(pin1, 60.0 + 1.0e-12);
  VI.SetMeasureSamples(pin1, 0);
  VI.SetMeasureSamples(pin1, (7 * 1024)+1);
  VI.SetSamplesAverageCount(pin1, 0);
  VI.SetSamplesAverageCount(pin1, (64 * 1024)+1);
  VI.SetMeasureDelay(pin1, (1.0/250e3) - 1.0e-12);
  VI.SetMeasureDelay(pin1, 1.0 + 1.0e-12);
  VI.StartMeasure( pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.0, 0, 4.0e-6 );
  VI.StartMeasure( pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.0, 1, -4.0e-6 );
  VI.StartMeasure( pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE, 60.0 + 1.0e-12, 1, 4.0e-6 );
  VI.StartMeasure( pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.3 + 1.0e-12, 1, 4.0e-6 );
  {
    PinML pinA1("pinGroupOdd1");
    PinML pinA2("pinGroupEven1");
    VI.StartMeasureDiff( pinA1,                 // pins 
                         pinA2,                 // ref pins 
                         VI_MEASURE_VDIFF,      // measure type
                         VI_MEASURE_AVERAGE,    // measure mode
                         20.0e-3,               // range
                         0,                     // samples
                         4e-6);                 // delay
    VI.StartMeasureDiff( pinA1,                 // pins 
                         pinA2,                 // ref pins 
                         VI_MEASURE_VDIFF,      // measure type
                         VI_MEASURE_AVERAGE,    // measure mode
                         200.0e-3,              // range
                         1,                     // samples
                         4e-6 - 1.0e-12);       // delay
    VI.StartMeasureDiff( pinA1,                 // pins 
                         pinA2,                 // ref pins 
                         VI_MEASURE_VDIFF,      // measure type
                         VI_MEASURE_AVERAGE,    // measure mode
                         20.0e-3,               // range
                         1,                     // samples
                         4e-6,                  // delay
                         (64 * 1024)+1);        // samples average count
    VI.StartMeasureDiff( pinA1,                 // pins 
                         pinA2,                 // ref pins 
                         VI_MEASURE_VDIFF,      // measure type
                         VI_MEASURE_SAMPLES,    // measure mode
                         200.0e-3,              // range
                         1,                     // samples
                         4e-6,                  // delay
                         ( 7 * 1024)+1);        // samples average count
    VI.ConnectMeasureTrigger(pin1,  VI_TRIGGER_START, syncRefName);
    PinML refpin("pin4");
    VI.StartMeasureDiff( pin1,                  // pins 
                         refpin,                // ref pins 
                         VI_MEASURE_VDIFF,      // measure type
                         VI_MEASURE_SAMPLES,    // measure mode
                         20.0e-3,               // range
                         1,                     // samples
                         4e-6,                  // delay
                         (64 * 1024)+1);        // samples average count
    VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
  }
  {
    VI.StartMeasure( pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.0, 1, 4.0e-6, (64 * 1024)+1 );
    VI.StartMeasure( pin1, VI_MEASURE_V, VI_MEASURE_SAMPLES, 2.0, 1, 4.0e-6, ( 7 * 1024)+1 );
    VI.ConnectMeasureTrigger(pin1,  VI_TRIGGER_START, syncRefName);
    VI.StartMeasure( pin1, VI_MEASURE_V, VI_MEASURE_SAMPLES, 2.0, 1, 4.0e-6, (64 * 1024)+1 );
    VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
  }
  // restore pins cached (invalid) samples average count back to their defaults
  // otherwise future calls to make measurements may report an error about the samples average count
  VI.SetSamplesAverageCount(pins, VI1_MIN_MEASURE_SAMPLES);

  // Ripple
  VI.ConnectRipple( pins, VI_RIPPLE_TO_DUT,       VI_RIPPLE_NONINVERTED );
  VI.ConnectRipple( pins, VI_RIPPLE_TO_DUT_DIFF,  VI_RIPPLE_NONINVERTED );
  VI.ConnectRipple( pins, VI_RIPPLE_TO_ABUS,      VI_RIPPLE_NONINVERTED );
  VI.ConnectRipple( pins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_NONINVERTED );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE,       VI_RIPPLE_INVERTED );
  VI.SetRippleGain( pins, 1.0 );
  FloatM1D fv = VI.GetRippleGain( pins );
  CHECK(fv == UTL_VOID_VALUE);

  // Compensation
  VI.SetAmmeterCompensation( pins, true  );
  VI.SetAmmeterCompensation( pins, false );
  BoolM1D bv = VI.GetAmmeterCompensationState( pins    );
  CHECK(bv == (int)UTL_VOID_VALUE);
  VI.SetBandwidthFactors (pins, 1.5E-3, 2.0E-3, 2.0);

  FloatM1D T1  ( pins.GetNumPins(), 0.0 );
  FloatM1D T2  ( pins.GetNumPins(), 0.0 );
  FloatM1D Gain( pins.GetNumPins(), 0.0 );
  VI.GetBandwidthFactors (pins, T1, T2, Gain);
  CHECK(T1 == UTL_VOID_VALUE);
  CHECK(T2 == UTL_VOID_VALUE);
  CHECK(Gain == UTL_VOID_VALUE);
  VI.SetBandwidthV ( pins, VI_COMP_MIN_RESISTANCE, 0.0 );

  // Waveform
  {
    VI.DefineWaveform("arbiI", pins, VI_FORCE_I);
    VI.SetWaveformSampleRate("arbiI", -1.0);
    VI.SetWaveformLoopCount("arbiI", 699051);
    VI.SelectWaveform("arbiI", pins);
    VI.PrepareWaveform(); // exception: bad rate, loop count
    VI.SetWaveformSampleRate("arbiI", 1e3);
    VI.SetWaveformLoopCount("arbiI", 1);
    VI.SelectWaveform("arbiI", pins);
    VI.PrepareWaveform(); // exception: not loaded
    VI.LoadWaveform("arbiI", FloatM1D(-1, 0.301)); // exception: bad range, pts
    VI.LoadWaveform("arbiI", FloatM1D(10, 1e-6));
    VI.SelectWaveform("arbiI", pins, 1, 2);
    VI.PrepareWaveform(); // exception: force type
    
    VI.DeleteWaveform("arbiI");
    VI.DefineWaveform("arbiII", pins, VI_FORCE_V);
    VI.SetWaveformSampleRate("arbiII", 1e3);  
    VI.LoadWaveform("arbiII", FloatM1D(6145, 10)); // exception: bad range, bigger than VIS16_MAX_WAVEFORM_SIZE
    VI.LoadWaveform("arbiII", FloatM1D(10, 20));
    VI.SelectWaveform("arbiII", pins, 1, 10);
    VI.PrepareWaveform(); // exception: stop address bigger than max samples
    VI.SelectWaveform("arbiII", pins, 1, 9);
    VI.PrepareWaveform(); // exception: stop address equal to max samples
    VI.SelectWaveform("arbiII", pins, 10, 11);
    VI.PrepareWaveform(); // exception: start address bigger than max samples
    VI.SelectWaveform("arbiII", pins, 9, 10);
    VI.PrepareWaveform(); // exception: start address equal to max samples
    VI.SelectWaveform("arbiII", pins, 5, 0);
    VI.PrepareWaveform(); // exception: stop address bigger than start address
  }
  {
    FloatM rampWfStartValue(2.0);
    FloatM rampWfStopValue(32.0);
    UnsignedM wfSamples(31);
    double wfSampleRate(2000.0);

    VI.DefineRampWaveform ("RampWaveform", pin1, rampWfStartValue, rampWfStopValue, wfSamples, VI_FORCE_V);
    VI.SetWaveformRange("RampWaveform", 1.0);
    VI.LoadWaveform("RampWaveform");
    VI.SetWaveformRange("RampWaveform", 32.0);
    VI.LoadWaveform("RampWaveform");
    VI.DeleteWaveform("RampWaveform");

    rampWfStopValue = 6.0;
    VI.DefineRampWaveform ("RampWaveform", pin1, rampWfStartValue, rampWfStopValue, wfSamples, VI_FORCE_V);
    VI.SetWaveformSampleRate("RampWaveform", wfSampleRate);
    VI.LoadWaveform("RampWaveform");
    VI.SelectWaveform("RampWaveform", pin1);
    VI.PrepareWaveform();
    VI.DeleteWaveform("RampWaveform");
  }
  // Validation of waveform force type for sine waveform
  {
    const StringS waveformName("SineWaveform");
    const double amplitude(0.2);
    const double offset(0.014);
    const double phase(0.15);
    const double waveformRange(0.3);
    const double waveformSampleRate(1000.0);
    const unsigned int numWaveformSamples(16);
    VI.DefineSineWaveform(waveformName,
                          pin1,
                          amplitude,
                          offset,
                          waveformSampleRate/numWaveformSamples,
                          phase,
                          numWaveformSamples,
                          VI_FORCE_I);
    VI.SetWaveformRange(waveformName, waveformRange);
    VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
    VI.SetWaveformLoopCount(waveformName, 1);
    VI.LoadWaveform(waveformName);
    VI.SelectWaveform(waveformName, pin1);
    VI.PrepareWaveform(); // exception: force type
    VI.DeleteWaveform(waveformName);
  }
  // Validation of sample memory and measurement memory
  {
    const StringS waveformName("SineWaveform");
    const double amplitude(2);
    const double offset(0.1);
    const double phase(0.15);
    const double waveformRange(20);
    const double waveformSampleRate(1000.0);
    const unsigned int numWaveformSamples(6 * 1024); // 6k
    FloatM1D resultM1D;
    FloatM   simValM(UTL_VOID);
    VI.DefineSineWaveform(waveformName,
                          pin1,
                          amplitude,
                          offset,
                          waveformSampleRate/numWaveformSamples,
                          phase,
                          numWaveformSamples,
                          VI_FORCE_V);
    VI.SetWaveformRange(waveformName, waveformRange);
    VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
    VI.SetWaveformLoopCount(waveformName, 1);

    VI.LoadWaveform(waveformName);
    VI.SelectWaveform(waveformName, pin1);
    VI.PrepareWaveform();
    VI.ConnectMeasureTrigger(pin1, VI_TRIGGER_STEP, syncRefName);
    VI.StartMeasure(pin1, VI_MEASURE_V, VI_MEASURE_SAMPLES, 20.0, 2 * 1024 + 513, 4.0e-6, 2 * 1024);
    VI.ReadMeasureSamples(pin1[0], resultM1D, simValM);
    VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_STEP);
    VI.ClearMeasurements(pin1);
    VI.StopWaveform(pin1);
    
    VI.LoadWaveform(waveformName);
    VI.SelectWaveform(waveformName, pin1);
    VI.PrepareWaveform();
    VI.StartMeasure(pin1, VI_MEASURE_V, VI_MEASURE_SAMPLES, 20.0, 6 * 1024 + 1, 4.0e-6);
    VI.ReadMeasureSamples(pin1[0], resultM1D, simValM);
    VI.ClearMeasurements(pin1);
    VI.StopWaveform(pin1);
    
    VI.DeleteWaveform(waveformName);
  }
  
  //TODO test load triangle, sine

  // Miscellaneous
  VI.EnableAutomaticRails( pins );
  VI.SetSource(pins, VI_SOURCE_VIS);
  VI.SetSource(pins, VI_SOURCE_PAS);
  VISourceM1D srcv = VI.GetSource(pins);
  CHECK(srcv == (int)UTL_VOID_VALUE);

  // Define items that will be needed by the API's being called in the SEQ recording
  FloatM   amplitudeM(3.5);
  amplitudeM[SITE_1] = 3.4;
  FloatM   resultM;
  FloatM1D resultM1D;
  FloatM   simValM(UTL_VOID);
  FloatM1D simValM1D(pins.GetNumPins(), UTL_VOID);
  UnsignedM1D uValM1D;
  UnsignedM1D uSimValM1D(pins.GetNumPins(), UTL_VOID);
  VI.ForceI(pins, 300e-9, 300e-9);
  VI.MeasureVAverage(pins, resultM1D, simValM1D);  // put the pins into FIMV state
  VI.DefineSineWaveform (  // Define a waveform for LoadWaveform testing
    "SineWaveform",
    pins,           // PinML structure
    amplitudeM,     // voltage or current sine wave amplitude
    -2.0,           // voltage or current sine wave offset
    200.0,          // Sine wave frequency in Hz
    0.0,            // Sine wave phase in radians
    128,            // number of samples in the waveform
    VI_FORCE_V );

  // Confirm these API's do result in an error being reported if they are used in a SEQ recording
  DumpDebug1("SEQ recording incompatible API's");
  SEQ.DeleteAll();
  SEQ.BeginRecording("VI1_VI_Seq_NegTest");
  {
      VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.ConnectDZ(pins, VI_MODE_LOCAL);
      VI.ConnectMeasureTrigger(pins[0],  VI_TRIGGER_START, syncRefName);
      VI.ConnectSourceTrigger(pins[0], VI_TRIGGER_START, syncRefName);
      VI.DisconnectMeasureTrigger(pins[0], VI_TRIGGER_START);
      VI.DisconnectSourceTrigger(pins[0], VI_TRIGGER_START);
      VI.Disconnect(pins);
      VI.LoadWaveform("SineWaveform");
      VI.SetMeasureVRange(pins, 5.0);  // calling this in a SEQ recording when not in FIMV mode causes a Fatal error @ hwaccess/DataSequencer.cpp:776
      VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5.0, 1, 10e-6);
      VI.Wait(pins);
      VI.ReadMeasureCount(pins, uValM1D, uSimValM1D);
      VI.MeasureIAverage(pins, resultM1D, simValM1D);
      VI.MeasureVAverage(pins, resultM1D, simValM1D);
      VI.MeasureVdiffAverage(pins[0], pins[1], resultM, simValM);
      VI.MeasureISamples(pins[0], resultM1D, simValM1D);
      VI.MeasureVSamples(pins[0], resultM1D, simValM1D);
      VI.MeasureVdiffSamples(pins[0], pins[1], resultM1D, simValM);
      VI.ReadMeasureAverage(pins[0], resultM1D, simValM1D);
      VI.ReadMeasureGanged(pins, resultM, simValM);
      VI.ReadMeasureSamples(pins[0], resultM1D, simValM);
      VI.ForceI(pins, 0.0, 30.0e-3 );
      VI.SetMeasureVRange(pins, 10.0);
      // Force Control values APPLY, REMOVE and CONNECT are not allowed in data sequences for VI1x
      VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, VI_FORCE_APPLY);
      VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, VI_FORCE_CONNECT);
      VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, VI_FORCE_REMOVE);
      VI.Initialize(pins[0]);
      VI.ReadAlarms(pins[0]);
  }
  SEQ.EndRecording();
  SEQ.DeleteAll();
  VI.DeleteAllWaveforms();

  // restore pins back to their defaults
  VI.ForceI(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE);
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);

  // Triggers
  VI.ConnectSourceTrigger(pin1, VI_TRIGGER_GATE, "Sync1");
  VI.DisconnectSourceTrigger(pin1, VI_TRIGGER_GATE);
  VI.ConnectMeasureTrigger(pin1, VI_TRIGGER_GATE, "Sync1");
  VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_GATE);

  // SPR170870 confirm the PrepareWaveform result in error being reported if the step size of ramp waveform using STEP trigger is out of range.
  struct RampStepTriggerTest
  {
      VI_FORCE_TYPE forceType;
      double clamp;
      double range;
      unsigned int samples;
      double startLevel;
      double stopLevel;
  };
  
  RampStepTriggerTest tests[] = {
    // ForceType    Clamp   Range    Samples     StartLevel      StopLevel
    {  VI_FORCE_V,  0.1,    2.0,     16,         1.0,            1.29    },
    {  VI_FORCE_V,  0.1,    6.0,     16,         1.0,            1.79    },
    {  VI_FORCE_V,  0.1,    20.0,    16,         1.0,            3.6     },
    {  VI_FORCE_V,  0.1,    60.0,    16,         1.0,            8.9     },
    {  VI_FORCE_I,  2,      300e-9,  16,         100e-9,         150e-9  },
    {  VI_FORCE_I,  2,      3e-6,    16,         100e-9,         600e-9  },
    {  VI_FORCE_I,  6,      300e-6,  16,         100e-6,         150e-6  },
    {  VI_FORCE_I,  20,     3e-3,    16,         1e-3,           1.5e-3  },
    {  VI_FORCE_I,  60,     30e-3,   16,         10e-3,          15e-3   },
    {  VI_FORCE_I,  6,      100e-3,  16,         30e-3,          80e-3   },
    {  VI_FORCE_I,  2,      300e-3,  16,         100e-3,         150e-3  },
    {  VI_FORCE_V,  0.1,    2.0,     16,         1.0,            1.0     },
    {  VI_FORCE_I,  2,      300e-3,  16,         100e-3,         100e-3  },
  };

  StringS const waveformName("RampWaveform");
  PinML testPins("pin1+pin4");

  for (int i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
      VI_TRIGGER_TYPE trigType = VI_TRIGGER_STEP;
      VI.SetMeasureIRange(testPins, 0.1);
      VI.Force(testPins, tests[i].forceType, 0.0, tests[i].range, tests[i].clamp);

      // Connect sync triggers
      SYS.ConnectSyncRef("sysTrigOut12", "Sync1");
      VI.ConnectSourceTrigger(testPins, trigType, "Sync1");

      double const startLevel(tests[i].startLevel);
      double const stopLevel(tests[i].stopLevel);
      double const waveformRange(tests[i].range);
      double const waveformSampleRate(1000.0);

      VI.DefineRampWaveform(waveformName, testPins, startLevel, stopLevel, tests[i].samples, tests[i].forceType);
      VI.SetWaveformRange(waveformName, waveformRange);
      VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
      VI.SetWaveformLoopCount(waveformName, 1);
      VI.LoadWaveform(waveformName);
      VI.SelectWaveform(waveformName, testPins);
      VI.PrepareWaveform();
      VI.DeleteWaveform(waveformName);
  }
}
#endif

//--------------------------------------------------------------------------------------

// Test the Config routines
#ifdef TEST_Config
TEST(Config)
{
  // run both on simulator and tester
  TestHeader("Config");

  // test using pinlist
  PinML pins("pinGroup1");
  VI.SetConfig( pins,   60.0,   0.3,    VI_CONFIG_CONTINUOUS );

  // Not supported, but no fault will be set 
  VI.SetConfig( pins,   60.0,   0.3,    VI_CONFIG_PULSED );
  VI.SetConfigIndependent( pins );

  CHECK_CLOSE(  60.0,   VI.GetConfigV( pins ),      1.0E-9 );
  CHECK_CLOSE(   0.3,   VI.GetConfigI( pins ),      1.0E-9 );
  CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );
}
#endif

//--------------------------------------------------------------------------------------

// Analog pins are one-based
#ifdef TEST_AnalogPinBase
TEST(AnalogPinBase)
{
  // run both on simulator and tester
  TestHeader("AnalogPinBase");

  int pinIdx(0);
  int adapterChanExpect[2][2] = { {3, 5}, {12, 14} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "vi1 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "vi1 GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {2, 4, 11, 13};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "vi1 GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}
#endif

//--------------------------------------------------------------------------------------

// Test the Connect routines
#ifdef TEST_Connect
TEST(Connect)
{
  // run both on simulator and tester
  TestHeader("Connect");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  // test using pinlist
  PinML pins("pinGroup1");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 2 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE };

  // basic connect for scalar
  // Remove GetConnectDZMode check to TEST(SPR185273_Supplement)
  {
    for (int pdx = 0; pdx < VIConnectPathSize; pdx++) {
      for (int mdx = 0; mdx < VIConnectModeSize; mdx++) {

        VIConnectPathM1D setPathM1D (pins.GetNumPins(), paths[pdx] );
        VIConnectModeM1D setModeM1D (pins.GetNumPins(), modes[mdx] );

        VI.Connect(pins, setPathM1D, setModeM1D );
        VI.ConnectDZ(pins, setModeM1D );
        VIConnectPathM1D pathM1D   = VI.GetConnectPath(pins);
        VIConnectModeM1D modehsM1D = VI.GetConnectMode(pins);
        //VIConnectModeM1D modelsM1D = VI.GetConnectDZMode(pins);
        CHECK_EQUAL( paths[pdx], pathM1D   );
        CHECK_EQUAL( modes[mdx], modehsM1D );
        //CHECK_EQUAL( modes[mdx], modelsM1D );

        CHECK_EQUAL( paths[pdx], VI.GetConnectPath(pins) );
        CHECK_EQUAL( modes[mdx], VI.GetConnectMode(pins) );
        //CHECK_EQUAL( modes[mdx], VI.GetConnectDZMode(pins) );

        CHECK((pathM1D == paths[pdx]) && (modehsM1D == modes[mdx]) /*&& (modelsM1D == modes[mdx])*/);
      }
    }
  }

  // Test Disconnect API
  { 
    for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
      for (int mdx = 0; mdx < VIConnectPathSize; ++mdx) {

        VI.Connect(pins, paths[pdx], modes[mdx]);
        VI.Disconnect(pins);
        CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath( pins ));
        CHECK_EQUAL( VI_MODE_LOCAL,   VI.GetConnectMode( pins ));
        CHECK_EQUAL( VI_MODE_LOCAL,   VI.GetConnectDZMode( pins ));

        VI.Connect(pins, paths[pdx], modes[mdx]);
        CHECK_EQUAL( paths[pdx], VI.GetConnectPath( pins ));
        CHECK_EQUAL( modes[mdx],   VI.GetConnectMode( pins ));
        CHECK_EQUAL( modes[mdx],   VI.GetConnectDZMode( pins ));
      }
    } 
  }

  // Test disconnect prior matrix paths
  // TODO : test still not working (not hitting the lines desired for GCOV),
  //        need to determine if this is a test issue or a driver issue
  VI.Connect("pin3a", VI_TO_DUT, VI_MODE_REMOTE);
  VIConnectModeM modeM(VI_MODE_REMOTE);
  modeM[SITE_1] = VI_MODE_LOCAL;
  PinM pin3("pin3");
  VI.Connect(pin3, VI_TO_DUT, modeM);
  VI.Connect("pin3a", VI_TO_DUT, VI_MODE_REMOTE);
  VI.Disconnect("pin3a");

  // switch mode
  {
    CHECK_EQUAL( VI_SWITCH_HOT, VI.GetSwitchMode ( pins )  );

    // Not supported, but no fault will be set 
    VI.SetSwitchMode ( pins, VI_SWITCH_AUTO );
    CHECK_EQUAL(  VI_SWITCH_HOT, VI.GetSwitchMode ( pins )  ); 
  }

  // Gate
  {
    enum {VIGateStateSize = 2}; 
    VI_GATE_STATE gate_states[VIGateStateSize] = { VI_GATE_ON, VI_GATE_OFF_LOZ};
    for( int sdx = 0; sdx < VIGateStateSize; sdx++ ) {
      VI.Gate(        pins, gate_states[sdx] );
      CHECK_EQUAL( gate_states[sdx], VI.GetGateState(pins) ); 
    }

    // per pin/site tests
    VIGateStateM stateM(VI_GATE_ON);
    stateM[SITE_1] = VI_GATE_OFF_LOZ;
    VI.Gate(pins, stateM);
    CHECK_EQUAL(stateM, VI.GetGateState(pins)); 
  }

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
  // restore pins back to their defaults
  VI.Disconnect(pins);
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Connection API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_ConnectionTest");
    {
      //  Connect, ConnectDZ and Disconnect are not allowed in data sequences
      VIConnectPathM1D pathM1D   = VI.GetConnectPath(pins);
      VIConnectModeM1D modehsM1D = VI.GetConnectMode(pins);
      VIConnectModeM1D modelsM1D = VI.GetConnectDZMode(pins);

      // switch mode
      {
        CHECK_EQUAL( VI_SWITCH_HOT, VI.GetSwitchMode ( pins )  );

        // Not supported, but no fault will be set 
        VI.SetSwitchMode ( pins, VI_SWITCH_AUTO );
        CHECK_EQUAL(  VI_SWITCH_HOT, VI.GetSwitchMode ( pins )  ); 
      }

      // Gate
      {
        enum {VIGateStateSize = 2}; 
        VI_GATE_STATE gate_states[VIGateStateSize] = { VI_GATE_ON, VI_GATE_OFF_LOZ};
        for( int sdx = 0; sdx < VIGateStateSize; sdx++ ) {
          VI.Gate(        pins, gate_states[sdx] );
          CHECK_EQUAL( gate_states[sdx], VI.GetGateState(pins) ); 
        }
      }
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_ConnectionTest");
    SEQ.Start("VI1_VI_Seq_ConnectionTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_ConnectionTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif
  // Test: Different connectMode values across sites
  if ( LtxSoftwareUnitTest ) {
      VIConnectPathM1D ConnectPathValue(pins.GetNumPins(), VI_TO_DUT);
      VIConnectModeM1D ConnectModeValue(pins.GetNumPins(), VI_MODE_REMOTE);

      // set site 1 to be local mode
      ConnectModeValue[SITE_1] = VI_MODE_LOCAL;
      VI.Connect(pins, ConnectPathValue, ConnectModeValue);

      Sites storedSites = ActiveSites;
      // Verify SITE_1
      RunTime.SetActiveSites(SITE_1);
      CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));

      // Verify Other Sites
      RunTime.SetActiveSites(storedSites-SITE_1);
      CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));

      RunTime.SetActiveSites(storedSites);
  }

  // restore pins back to their defaults
  VI.Disconnect(pins);
}
#endif

#ifdef TEST_Triggers
TEST(Triggers)
{
  // run both on simulator and tester
  TestHeader("Triggers");
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  PinML pin1("pin1");
  std::vector<VI_TRIGGER_TYPE> const values {VI_TRIGGER_START, VI_TRIGGER_STEP};
  for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
    VI.ConnectSourceTrigger(pin1, *itr, "Sync1");
    VI.ConnectMeasureTrigger(pin1, *itr, "Sync1");
    VI.DisconnectSourceTrigger(pin1, *itr);
    VI.DisconnectMeasureTrigger(pin1, *itr);
  }
}
#endif

// Test the Force routines
#ifdef TEST_Force
TEST(Force)
{
  // run both on simulator and tester
  TestHeader("Force");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  // test using pinlist
  PinML pins("pinGroup1");
  int const vrangeLen = 5;
  double vforces[vrangeLen] = {0.0, 1.0, 4.0, 10.0, 40.0};
  double vrangeshw[vrangeLen] = {2.0, 2.0, 6.0, 20.0, 60.0};
  int const iclampLen = 8;
  // commented until rebase of DMD in UOD
  //double iclamps[iclampLen] = {0.0, 100e-9, 1e-6, 100e-6, 1e-3, 10e-3, 100e-3, 50e-3};
  double iclamps[iclampLen] = {300e-9, 300e-9, 3e-6, 300e-6, 3e-3, 30e-3, 300e-3, 100e-3};
  double iclampshw[iclampLen] = {300e-9, 300e-9, 3e-6, 300e-6, 3e-3, 30e-3, 300e-3, 100e-3};
  // commented until rebase of DMD in UOD
  for (int vdx = 0; vdx < vrangeLen; ++vdx) {
    VI.ForceI(pins, 300e-9, 300e-9);
    VI.SetMeasureIRange(pins, 300e-9);
    double force = vforces[vdx];
    double rangehw = vrangeshw[vdx];
    VI.ForceV(pins, force);
    FloatM1D vforceM1D = VI.GetForceV(pins);
    FloatM1D vrangeM1D = VI.GetForceVRange(pins);
    CHECK(vforceM1D == force);
    CHECK(vrangeM1D == rangehw);

    if (force) {
      VI.ForceV(pins, -force);
      vforceM1D = VI.GetForceV(pins);
      vrangeM1D = VI.GetForceVRange(pins);
      CHECK(vforceM1D == -force);
      CHECK(vrangeM1D == -rangehw);
    }

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VI.ForceV(pins, force, force + 0.5);
    vforceM1D = VI.GetForceV(pins);
    vrangeM1D = VI.GetForceVRange(pins);
    CHECK(vforceM1D == force);
    CHECK(vrangeM1D == rangehw);

    if (force) {
      VI.ForceV(pins, -force, -force - 0.5);
      vforceM1D = VI.GetForceV(pins);
      vrangeM1D = VI.GetForceVRange(pins);
      CHECK(vforceM1D == -force);
      CHECK(vrangeM1D == -rangehw);
    }

    for (int idx = 0; idx < iclampLen - 1; ++idx) {
      if ((vdx == vrangeLen - 1) && (idx == iclampLen - 2))
        ++idx;

      // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
      VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx]);
      vforceM1D = VI.GetForceV(pins);
      vrangeM1D = VI.GetForceVRange(pins);
      FloatM1D iclampmax = VI.GetClampImax(pins);
      FloatM1D iclampmin = VI.GetClampImin(pins);
      CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
            (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[idx]));

      for (int jdx = 0; jdx < iclampLen; ++jdx) {
        if ((vdx == vrangeLen - 1) && (jdx == iclampLen - 2))
          ++jdx;
        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], -iclamps[jdx]);
        vforceM1D = VI.GetForceV(pins);
        vrangeM1D = VI.GetForceVRange(pins);
        FloatM1D iclampmax = VI.GetClampImax(pins);
        FloatM1D iclampmin = VI.GetClampImin(pins);
        CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
              (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_APPLY);
        vforceM1D = VI.GetForceV(pins);
        vrangeM1D = VI.GetForceVRange(pins);
        iclampmax = VI.GetClampImax(pins);
        iclampmin = VI.GetClampImin(pins);
        CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
              (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
              (VI.GetGateState(pins) == VI_GATE_ON) && (VI.GetConnectPath(pins) == VI_TO_DUT));

        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_REMOVE);
        vforceM1D = VI.GetForceV(pins);
        vrangeM1D = VI.GetForceVRange(pins);
        iclampmax = VI.GetClampImax(pins);
        iclampmin = VI.GetClampImin(pins);
        CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
              (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
              (VI.GetGateState(pins) == VI_GATE_OFF_LOZ) && (VI.GetConnectPath(pins) == VI_DISCONNECTED));

        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_CONNECT);
        vforceM1D = VI.GetForceV(pins);
        vrangeM1D = VI.GetForceVRange(pins);
        iclampmax = VI.GetClampImax(pins);
        iclampmin = VI.GetClampImin(pins);
        CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
              (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
              (VI.GetGateState(pins) == VI_GATE_OFF_LOZ) && (VI.GetConnectPath(pins) == VI_TO_DUT));

        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_ENABLE);
        vforceM1D = VI.GetForceV(pins);
        vrangeM1D = VI.GetForceVRange(pins);
        iclampmax = VI.GetClampImax(pins);
        iclampmin = VI.GetClampImin(pins);
        CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
              (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
              (VI.GetGateState(pins) == VI_GATE_ON) && (VI.GetConnectPath(pins) == VI_TO_DUT));

        VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_DISABLE);
        vforceM1D = VI.GetForceV(pins);
        vrangeM1D = VI.GetForceVRange(pins);
        iclampmax = VI.GetClampImax(pins);
        iclampmin = VI.GetClampImin(pins);
        CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
              (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
              (VI.GetGateState(pins) == VI_GATE_OFF_LOZ) && (VI.GetConnectPath(pins) == VI_TO_DUT));

        // restore pins back to their default disconnect state
        VI.Disconnect(pins);
      }
    }
    for (int idx = 0; idx < iclampLen - 1; ++idx) {
      if ((vdx == vrangeLen - 1) && (idx == iclampLen - 2))
        ++idx;

      // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
      VI.SetClampsI(pins, iclamps[idx]);
      VI.ForceV(pins, force, force + 0.5);
      vforceM1D = VI.GetForceV(pins);
      vrangeM1D = VI.GetForceVRange(pins);
      FloatM1D iclampmax = VI.GetClampImax(pins);
      FloatM1D iclampmin = VI.GetClampImin(pins);
      CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
            (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[idx]));

      for (int jdx = 0; jdx < iclampLen; ++jdx) {
        if ((vdx == vrangeLen - 1) && (jdx == iclampLen - 2))
          ++jdx;
        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.SetClampsI(pins, iclamps[idx], -iclamps[jdx]);
        VI.ForceV(pins, force, force + 0.5);
        vforceM1D = VI.GetForceV(pins);
        vrangeM1D = VI.GetForceVRange(pins);
        FloatM1D iclampmax = VI.GetClampImax(pins);
        FloatM1D iclampmin = VI.GetClampImin(pins);
        CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
              (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]));
      }
    }
  }
  // Set with different values per pin and site

  // test using single pin
  for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
    PinM pin(pins[idx]);
  }

  // reset
//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  int const irangeLen = 8;
  double iforces[irangeLen] = {0.0, 100e-9, 1e-6, 100e-6, 1e-3, 10e-3, 110e-3, 50e-3};
  double irangeshw[irangeLen] = {300e-9, 300e-9, 3e-6, 300e-6, 3e-3, 30e-3, 300e-3, 100e-3};
  int const vclampLen = 5;
  // commented until rebase of DMD in UOD
  //double vclamps[vclampLen] = {0.0, 1.0, 4.0, 10.0, 40.0};
  double vclamps[vclampLen] = {2.0, 2.0, 6.0, 20.0, 60.0};
  double vclampshw[vclampLen] = {2.0, 2.0, 6.0, 20.0, 60.0};
  for (int idx = 0; idx < irangeLen; ++idx) {
    double force = iforces[idx];
    double rangehw = irangeshw[idx];

    // Test ForceI(PinML, FloatM1D)
    VI.ForceI(pins, force);
    FloatM1D iforce = VI.GetForceI(pins);
    FloatM1D irange = VI.GetForceIRange(pins);
    CHECK((iforce == force) && (irange == rangehw));

    if (force) {
      VI.ForceI(pins, -force);
      iforce = VI.GetForceI(pins);
      irange = VI.GetForceIRange(pins);
      CHECK((iforce == -force) && (irange == -rangehw));
    }

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.ForceI(pins, force, force + 10e-9);
    iforce = VI.GetForceI(pins);
    irange = VI.GetForceIRange(pins);
    CHECK((iforce == force) && (irange == rangehw));

    if (force) {
      VI.ForceI(pins, -force, -force - 10e-9);
      iforce = VI.GetForceI(pins);
      irange = VI.GetForceIRange(pins);
      CHECK((iforce == -force) && (irange == -rangehw));
    }
  }

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Force API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_ForceTest");
    {
      // commented until rebase of DMD in UOD
      for (int vdx = 0; vdx < vrangeLen; ++vdx) {
        VI.ForceI(pins, 300e-9, 300e-9);
        VI.SetMeasureIRange(pins, 300e-9);
        double force = vforces[vdx];
        double rangehw = vrangeshw[vdx];
        VI.ForceV(pins, force);
        FloatM1D vforceM1D = VI.GetForceV(pins);
        FloatM1D vrangeM1D = VI.GetForceVRange(pins);
        CHECK((vforceM1D == force) && (vrangeM1D == rangehw));

        if (force) {
          VI.ForceV(pins, -force);
          vforceM1D = VI.GetForceV(pins);
          vrangeM1D = VI.GetForceVRange(pins);
          CHECK((vforceM1D == -force) && (vrangeM1D == -rangehw));
        }

        // Test ForceV(PinML, FloatM1D, FloatM1D)
        VI.ForceV(pins, force, force + 0.5);
        vforceM1D = VI.GetForceV(pins);
        vrangeM1D = VI.GetForceVRange(pins);
        CHECK((vforceM1D == force) && (vrangeM1D == rangehw));

        if (force) {
          VI.ForceV(pins, -force, -force - 0.5);
          vforceM1D = VI.GetForceV(pins);
          vrangeM1D = VI.GetForceVRange(pins);
          CHECK((vforceM1D == -force) && (vrangeM1D == -rangehw));
        }

        for (int idx = 0; idx < iclampLen - 1; ++idx) {
          if ((vdx == vrangeLen - 1) && (idx == iclampLen - 2))
            ++idx;

          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
          VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx]);
          vforceM1D = VI.GetForceV(pins);
          vrangeM1D = VI.GetForceVRange(pins);
          FloatM1D iclampmax = VI.GetClampImax(pins);
          FloatM1D iclampmin = VI.GetClampImin(pins);
          CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
            (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[idx]));

          for (int jdx = 0; jdx < iclampLen; ++jdx) {
            if ((vdx == vrangeLen - 1) && (jdx == iclampLen - 2))
              ++jdx;
            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
            VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], -iclamps[jdx]);
            vforceM1D = VI.GetForceV(pins);
            vrangeM1D = VI.GetForceVRange(pins);
            FloatM1D iclampmax = VI.GetClampImax(pins);
            FloatM1D iclampmin = VI.GetClampImin(pins);
            CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
                (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]));

            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
#if 0  // APPLY, REMOVE and CONNECT are not allowed in data sequences for VI1x
            VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_APPLY);
            vforceM1D = VI.GetForceV(pins);
            vrangeM1D = VI.GetForceVRange(pins);
            iclampmax = VI.GetClampImax(pins);
            iclampmin = VI.GetClampImin(pins);
            CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
                (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
                (VI.GetGateState(pins) == VI_GATE_ON) && (VI.GetConnectPath(pins) == VI_TO_DUT));

            VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_REMOVE);
            vforceM1D = VI.GetForceV(pins);
            vrangeM1D = VI.GetForceVRange(pins);
            iclampmax = VI.GetClampImax(pins);
            iclampmin = VI.GetClampImin(pins);
            CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
                (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
                (VI.GetGateState(pins) == VI_GATE_OFF_LOZ) && (VI.GetConnectPath(pins) == VI_DISCONNECTED));

            VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_CONNECT);
            vforceM1D = VI.GetForceV(pins);
            vrangeM1D = VI.GetForceVRange(pins);
            iclampmax = VI.GetClampImax(pins);
            iclampmin = VI.GetClampImin(pins);
            CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
                (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
                (VI.GetGateState(pins) == VI_GATE_OFF_LOZ) && (VI.GetConnectPath(pins) == VI_TO_DUT));
#endif

            VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_ENABLE);
            vforceM1D = VI.GetForceV(pins);
            vrangeM1D = VI.GetForceVRange(pins);
            iclampmax = VI.GetClampImax(pins);
            iclampmin = VI.GetClampImin(pins);
            CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
                (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
                (VI.GetGateState(pins) == VI_GATE_ON) && (VI.GetConnectPath(pins) == VI_DISCONNECTED));

            VI.Force(pins, VI_FORCE_V, force, force + 0.5, iclamps[idx], iclamps[idx], -iclamps[jdx], VI_FORCE_DISABLE);
            vforceM1D = VI.GetForceV(pins);
            vrangeM1D = VI.GetForceVRange(pins);
            iclampmax = VI.GetClampImax(pins);
            iclampmin = VI.GetClampImin(pins);
            CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
                (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]) &&
                (VI.GetGateState(pins) == VI_GATE_OFF_LOZ) && (VI.GetConnectPath(pins) == VI_DISCONNECTED));

#if 0  // Disconnect is not allowed in data sequences for VI1x
            // restore pins back to their default disconnect state
            VI.Disconnect(pins);
#endif
          }
        }
        for (int idx = 0; idx < iclampLen - 1; ++idx) {
          if ((vdx == vrangeLen - 1) && (idx == iclampLen - 2))
            ++idx;

          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
          VI.SetClampsI(pins, iclamps[idx]);
          VI.ForceV(pins, force, force + 0.5);
          vforceM1D = VI.GetForceV(pins);
          vrangeM1D = VI.GetForceVRange(pins);
          FloatM1D iclampmax = VI.GetClampImax(pins);
          FloatM1D iclampmin = VI.GetClampImin(pins);
          CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
            (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[idx]));

          for (int jdx = 0; jdx < iclampLen; ++jdx) {
            if ((vdx == vrangeLen - 1) && (jdx == iclampLen - 2))
              ++jdx;
            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
            VI.SetClampsI(pins, iclamps[idx], -iclamps[jdx]);
            VI.ForceV(pins, force, force + 0.5);
            vforceM1D = VI.GetForceV(pins);
            vrangeM1D = VI.GetForceVRange(pins);
            FloatM1D iclampmax = VI.GetClampImax(pins);
            FloatM1D iclampmin = VI.GetClampImin(pins);
            CHECK((vforceM1D == force) && (vrangeM1D == rangehw) &&
                (iclampmax == iclampshw[idx]) && (iclampmin == -iclampshw[jdx]));
          }
        }
      }
      // Set with different values per pin and site

      // test using single pin
      for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
        PinM pin(pins[idx]);
      }

      // reset
      //  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

      for (int idx = 0; idx < irangeLen; ++idx) {
        double force = iforces[idx];
        double rangehw = irangeshw[idx];

        // Test ForceI(PinML, FloatM1D)
        VI.ForceI(pins, force);
        FloatM1D iforce = VI.GetForceI(pins);
        FloatM1D irange = VI.GetForceIRange(pins);
        CHECK((iforce == force) && (irange == rangehw));

        if (force) {
          VI.ForceI(pins, -force);
          iforce = VI.GetForceI(pins);
          irange = VI.GetForceIRange(pins);
          CHECK((iforce == -force) && (irange == -rangehw));
        }

        // Test ForceI(PinML, FloatM1D, FloatM1D)
        VI.ForceI(pins, force, force + 10e-9);
        iforce = VI.GetForceI(pins);
        irange = VI.GetForceIRange(pins);
        CHECK((iforce == force) && (irange == rangehw));

        if (force) {
          VI.ForceI(pins, -force, -force - 10e-9);
          iforce = VI.GetForceI(pins);
          irange = VI.GetForceIRange(pins);
          CHECK((iforce == -force) && (irange == -rangehw));
        }
      }

    //  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_ForceTest");
    SEQ.Start("VI1_VI_Seq_ForceTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_ForceTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif
  // restore pins back to their defaults
  VI.ForceI(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE);
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, VI_FORCE_REMOVE);
}
#endif

//--------------------------------------------------------------------------------------

// Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
#ifdef TEST_Force2
TEST(Force2)
{
  // run both on simulator and tester
  TestHeader("Force2");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroup1");
  int const irangeLen = 8;
  double iforces[irangeLen]   = {   0.0, 100e-9, 1e-6, 100e-6, 1e-3, 10e-3, 100e-3, 50e-3};
  double irangeshw[irangeLen] = {300e-9, 300e-9, 3e-6, 300e-6, 3e-3, 30e-3, 300e-3, 100e-3};
  int const vclampLen = 5;
  // commented until rebase of DMD in UOD
  //double vclamps[vclampLen] = {0.0, 1.0, 4.0, 10.0, 40.0};
  double vclamps[vclampLen]   = {2.0, 2.0, 6.0, 20.0, 60.0};
  double vclampshw[vclampLen] = {2.0, 2.0, 6.0, 20.0, 60.0};

  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);

  for (int idx = 0; idx < irangeLen - 3; ++idx) {
    double force   = iforces[idx];
    double rangehw = irangeshw[idx];
    for (int vdx = vclampLen; --vdx >= 0;) { // inverse: no clampV restore
      int jdx = (vdx == vclampLen - 1 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
      force   = iforces  [jdx];
      rangehw = irangeshw[jdx];

      //cout << "clamp = " << vclamps[vdx] << "\t force = " << force << endl;
      // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
      VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx]);
      FloatM1D iforce    = VI.GetForceI(pins);
      FloatM1D irange    = VI.GetForceIRange(pins);
      FloatM1D vclampmax = VI.GetClampVmax(pins);
      FloatM1D vclampmin = VI.GetClampVmin(pins);
      CHECK(iforce == force);
      CHECK(irange == rangehw);
      CHECK(vclampmax == vclampshw[vdx]);
      CHECK(vclampmin == -vclampshw[vdx]);

      // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
      VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], VI_FORCE_DISABLE);
      iforce    = VI.GetForceI(pins);
      irange    = VI.GetForceIRange(pins);
      vclampmax = VI.GetClampVmax(pins);
      vclampmin = VI.GetClampVmin(pins);
      CHECK(iforce == force);
      CHECK(irange == rangehw);
      CHECK(vclampmax == vclampshw[vdx]);
      CHECK(vclampmin == -vclampshw[vdx]);
      CHECK(VI.GetGateState(pins) == VI_GATE_OFF_LOZ);
      CHECK(VI.GetConnectPath(pins) == VI_TO_DUT);

      VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], VI_FORCE_REMOVE);
      iforce    = VI.GetForceI(pins);
      irange    = VI.GetForceIRange(pins);
      vclampmax = VI.GetClampVmax(pins);
      vclampmin = VI.GetClampVmin(pins);
      CHECK(iforce == force);
      CHECK(irange == rangehw);
      CHECK(vclampmax == vclampshw[vdx]);
      CHECK(vclampmin == -vclampshw[vdx]);
      CHECK(VI.GetGateState(pins) == VI_GATE_OFF_LOZ);
      CHECK(VI.GetConnectPath(pins) == VI_DISCONNECTED);

      VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], VI_FORCE_CONNECT);
      iforce    = VI.GetForceI(pins);
      irange    = VI.GetForceIRange(pins);
      vclampmax = VI.GetClampVmax(pins);
      vclampmin = VI.GetClampVmin(pins);
      CHECK(iforce == force && irange == rangehw &&
            vclampmax == vclampshw[vdx] && vclampmin == -vclampshw[vdx] &&
            VI.GetGateState(pins) == VI_GATE_OFF_LOZ && VI.GetConnectPath(pins) == VI_TO_DUT);

      VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], VI_FORCE_ENABLE);
      iforce    = VI.GetForceI(pins);
      irange    = VI.GetForceIRange(pins);
      vclampmax = VI.GetClampVmax(pins);
      vclampmin = VI.GetClampVmin(pins);
      CHECK(iforce == force && irange == rangehw &&
            vclampmax == vclampshw[vdx] && vclampmin == -vclampshw[vdx] &&
            VI.GetGateState(pins) == VI_GATE_ON && VI.GetConnectPath(pins) == VI_TO_DUT);

      VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], VI_FORCE_APPLY);
      iforce    = VI.GetForceI(pins);
      irange    = VI.GetForceIRange(pins);
      vclampmax = VI.GetClampVmax(pins);
      vclampmin = VI.GetClampVmin(pins);
      CHECK(iforce == force && irange == rangehw &&
            vclampmax == vclampshw[vdx] && vclampmin == -vclampshw[vdx] &&
            VI.GetGateState(pins) == VI_GATE_ON && VI.GetConnectPath(pins) == VI_TO_DUT);
    }
  }

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Force2 API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_Force2Test");
    {
      for (int idx = 0; idx < irangeLen - 3; ++idx) {
        double force   = iforces[idx];
        double rangehw = irangeshw[idx];
        for (int vdx = vclampLen; --vdx >= 0;) { // inverse: no clampV restore
          int jdx = (vdx == vclampLen - 1 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
          force   = iforces  [jdx];
          rangehw = irangeshw[jdx];

          //cout << "clamp = " << vclamps[vdx] << "\t force = " << force << endl;
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
          VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx]);
          FloatM1D iforce    = VI.GetForceI(pins);
          FloatM1D irange    = VI.GetForceIRange(pins);
          FloatM1D vclampmax = VI.GetClampVmax(pins);
          FloatM1D vclampmin = VI.GetClampVmin(pins);
          CHECK(iforce == force && irange == rangehw &&
            vclampmax == vclampshw[vdx] && vclampmin == -vclampshw[vdx]);

          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], -vclamps[vdx] );
          iforce    = VI.GetForceI(pins);
          irange    = VI.GetForceIRange(pins);
          vclampmax = VI.GetClampVmax(pins);
          vclampmin = VI.GetClampVmin(pins);
          CHECK(iforce == force && irange == rangehw &&
            vclampmax == vclampshw[vdx] && vclampmin == -vclampshw[vdx] );

          //    Following not allowed in a data sequence with ForceI as there is a SetMeasureVRange contained
          ////  VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], UTL_VOID);
          ////  VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], VI_FORCE_REMOVE);
          ////  VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], VI_FORCE_CONNECT);
          ////  VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], VI_FORCE_ENABLE);
          ////  VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx], -vclamps[vdx], VI_FORCE_APPLY);
        }
      }
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_Force2Test");
    SEQ.Start("VI1_VI_Seq_Force2Test");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_Force2Test");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif
  // restore pins back to their defaults
  VI.Force(pins, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE, VI1_DEFAULT_MV_RANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP, VI_FORCE_REMOVE);
  VI.ForceV(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
}
#endif

//--------------------------------------------------------------------------------------

// Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
#ifdef TEST_Force3
TEST(Force3)
{
  // run both on simulator and tester
  TestHeader("Force3");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  PinML pins("pinGroup1");
  int const irangeLen = 8;
  double iforces[irangeLen]   = {   0.0, 100e-9, 1e-6, 100e-6, 1e-3, 10e-3, 100e-3, 50e-3};
  double irangeshw[irangeLen] = {300e-9, 300e-9, 3e-6, 300e-6, 3e-3, 30e-3, 300e-3, 100e-3};
  int const vclampLen = 5;
  double vclamps[vclampLen]   = {2.0, 2.0, 6.0, 20.0, 60.0};
  double vclampshw[vclampLen] = {2.0, 2.0, 6.0, 20.0, 60.0};

  for (int idx = 0; idx < irangeLen - 3; ++idx) {
    double force = iforces[idx];
    double rangehw = irangeshw[idx];
    for (int vdx = vclampLen; --vdx >= 0;) { // inverse: no clampV restore
      int jdx = (vdx == vclampLen - 1 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
      force = iforces[jdx];
      rangehw = irangeshw[jdx];

      // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
      //cout << "clamp = " << vclamps[vdx] << "\t force = " << force << endl;
      VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], -vclamps[vdx]);
      FloatM1D iforce    = VI.GetForceI(pins);
      FloatM1D irange    = VI.GetForceIRange(pins);
      FloatM1D vclampmax = VI.GetClampVmax(pins);
      FloatM1D vclampmin = VI.GetClampVmin(pins);
      CHECK_EQUAL( VI_FORCE_I, VI.GetForceType(pins) );
      CHECK(iforce == force);
      CHECK(irange == rangehw);
      CHECK(vclampmax == vclampshw[vdx]);
      CHECK(vclampmin == -vclampshw[vdx]);
    }
  } 

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Force3 API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_Force3Test");
    {
      for (int idx = 0; idx < irangeLen - 3; ++idx) {
        double force = iforces[idx];
        double rangehw = irangeshw[idx];
        for (int vdx = vclampLen; --vdx >= 0;) { // inverse: no clampV restore
          int jdx = (vdx == vclampLen - 1 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
          force = iforces[jdx];
          rangehw = irangeshw[jdx];

          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
          //cout << "clamp = " << vclamps[vdx] << "\t force = " << force << endl;
          VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], -vclamps[vdx]);
          FloatM1D iforce    = VI.GetForceI(pins);
          FloatM1D irange    = VI.GetForceIRange(pins);
          FloatM1D vclampmax = VI.GetClampVmax(pins);
          FloatM1D vclampmin = VI.GetClampVmin(pins);
          CHECK_EQUAL( VI_FORCE_I, VI.GetForceType(pins) );
          CHECK(iforce == force);
          CHECK(irange == rangehw);
          CHECK(vclampmax == vclampshw[vdx]);
          CHECK(vclampmin == -vclampshw[vdx]);
        }
      } 
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_Force3Test");
    SEQ.Start("VI1_VI_Seq_Force3Test");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_Force3Test");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif
  // restore pins back to their defaults
  VI.Force(pins, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP);
  VI.ForceV(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
}
#endif

//--------------------------------------------------------------------------------------

#ifdef TEST_Compensation
TEST(Compensation)
{
  // run both on simulator and tester
  TestHeader("Compensation");

  PinML pins("pinGroup1");

//  VI.SetMeasureIRange ( pins, 300e-6 );
//  VI.SetClampsI(pins, 200e-6, -200e-6);
  VI.SetDefaultBandwidth( pins );
  CHECK_EQUAL( VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType( pins ));
  CHECK_CLOSE( 1.0E-11, VI.GetCompensationVCload(pins),  1E-12 );

  //////////////////////////
  // 2 V, 300nA
  //////////////////////////
  VI.ForceV( pins, 0.0, 2.0 V );
  VI.ForceI( pins, 0.0, 299 nA );

  // Test SetBandwidth on the edges for 2V
  VI.SetBandwidth( pins, 1984.0 );
  VI.SetBandwidth( pins, 1986.0 );
  VI.SetBandwidth( pins, 2448.0 );
  VI.SetBandwidth( pins, 2450.0 );
  VI.SetBandwidth( pins, 3008.0 );
  VI.SetBandwidth( pins, 3010.0 );
  CHECK_CLOSE( 3010.0, VI.GetBandwidth(pins),  1E-12 );

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5E-9 );
  CHECK_EQUAL( VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType( pins) );
  CHECK_CLOSE( 5E-9, VI.GetCompensationVCload(pins),  1E-12 );

  VI.SetBandwidthV( pins, VI_COMP_MIN_RISE_TIME, 5E-9 );
  CHECK_EQUAL( VI_COMP_MIN_RISE_TIME, VI.GetCompensationVType( pins) );
  CHECK_CLOSE( 5E-9, VI.GetCompensationVCload(pins),  1E-12 );

  VI.SetBandwidthV( pins, VI_COMP_MIN_OVERSHOOT, 5E-9 );
  CHECK_EQUAL( VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType( pins) );
  CHECK_CLOSE( 5E-9, VI.GetCompensationVCload(pins),  1E-12 );

  // Expect Vry Fast 
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-10 );

  // Expect Vry Slow 
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.5E-11 );

  //////////////////////////
  // 2 V, 3uA
  //////////////////////////
  VI.ForceV( pins, 0.0, 1.99 V );
  VI.ForceI( pins, 0.0, 2.99 uA );

  // Expect Vry Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 2.5E-9 );

  // Expect Vry Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-9 );

  //////////////////////////
  // 2 V, 300uA
  //////////////////////////
  VI.ForceV( pins, 0.0, 1.99 V );
  VI.ForceI( pins, 0.0, 299.99 uA );

  // Expect Very Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.6E-7 );

  //////////////////////////
  // 2 V, 3 mA
  //////////////////////////
  VI.ForceV( pins, 0.0, 1.99 V );
  VI.ForceI( pins, 0.0, 2.99 mA );

  // Expect Vry Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.6E-6 );

  //////////////////////////
  // 2 V, 30 mA
  //////////////////////////
  VI.ForceV( pins, 0.0, 2.0 V );
  VI.ForceI( pins, 0.0, 30.0 mA );

  // Expect Vry Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-5 );

  //////////////////////////
  // 2 V, 300 mA
  //////////////////////////
  VI.ForceV( pins, 0.0, 2.0 V );
  VI.ForceI( pins, 0.0, 30.0 mA );

  // Expect Vry Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-4 );

  //////////////////////////
  // 6 V, 300 nA
  //////////////////////////
  VI.ForceV( pins, 0.0, 6.0 V );
  VI.ForceI( pins, 0.0, 299.99 nA );

  // Test SetBandwidth on the edges for 6V
  VI.SetBandwidth( pins, 1297.0 );
  VI.SetBandwidth( pins, 1299.0 );
  VI.SetBandwidth( pins, 2043.0 );
  VI.SetBandwidth( pins, 2045.0 );
  VI.SetBandwidth( pins, 3763.0 );
  VI.SetBandwidth( pins, 3765.0 );
  CHECK_CLOSE( 3765.0, VI.GetBandwidth(pins),  1E-12 );

  // Expect Vry Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.5E-11 );

  //////////////////////////
  // 60 V, 3mA
  //////////////////////////
  VI.ForceV( pins, 0.0, 60.0 V );
  VI.ForceI( pins, 0.0,  3 mA );

  // Test SetBandwidth on the edges for 60V
  VI.SetBandwidth( pins, 178.0 );
  VI.SetBandwidth( pins, 180.0 );
  VI.SetBandwidth( pins, 358.0 );
  VI.SetBandwidth( pins, 360.0 );
  VI.SetBandwidth( pins, 1783.0 );
  VI.SetBandwidth( pins, 1785.0 );
  CHECK_CLOSE( 1785.0, VI.GetBandwidth(pins),  1E-12 );

  // Expect Vy Fast 
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5E-5 );

  // Expect Vy Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-6  );

  // Expect Vy Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.0E-7  );

  // Expect Vy Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.0E-8  );

  ////////////////////
  // 60 V, 30 mA
  ///////////////////
  VI.ForceV( pins, 0.0, 60.0 V );
  VI.ForceI( pins, 0.0, 30.0 mA );

  // Expect Vy Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-6  );

  // Expect Vy Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-5  );

  // Expect Vy slow 
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-7  );

  // Expect Vy slow 
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-8  );

  ////////////////////
  // 60 V, 300 uA
  ///////////////////
  VI.ForceV( pins, 0.0, 60.0    V );
  VI.ForceI( pins, 0.0, 299.99 uA );

  // Expect Vy Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-9  );

  // Expect Vy Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-8  );

  // Expect Vy Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-7  );

  ////////////////////
  // 60 V, 300 nA
  ///////////////////
  VI.ForceV( pins, 0.0, 60.0  V );
  VI.ForceI( pins, 0.0, 299.0 nA );

  // Expect Fast/Normal
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.5E-11  );

  ////////////////////
  // 20 V, 3 uA
  ///////////////////
  VI.ForceV( pins, 0.0, 19.99  V );
  VI.ForceI( pins, 0.0, 2.99  uA );

  // Test SetBandwidth on the edges for 20V
  VI.SetBandwidth( pins, 540.0 );
  VI.SetBandwidth( pins, 542.0 );
  VI.SetBandwidth( pins, 1082.0 );
  VI.SetBandwidth( pins, 1084.0 );
  VI.SetBandwidth( pins, 5386.0 );
  VI.SetBandwidth( pins, 5388.0 );
  CHECK_CLOSE( 5388.0, VI.GetBandwidth(pins),  1E-12 );

  // Expect Vy Fast
  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-10  );

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Compensation API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_CompensationTest");
    {
    //  VI.SetMeasureIRange ( pins, 300e-6 );
    //  VI.SetClampsI(pins, 200e-6, -200e-6);
      VI.SetDefaultBandwidth( pins );
      CHECK_EQUAL( VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType( pins ));
      CHECK_CLOSE( 1.0E-11, VI.GetCompensationVCload(pins),  1E-12 );

      //////////////////////////
      // 2 V, 300nA
      //////////////////////////
      VI.ForceV( pins, 0.0, 2.0 V );
      VI.ForceI( pins, 0.0, 299 nA );

      // Test SetBandwidth on the edges for 2V
      VI.SetBandwidth( pins, 1984.0 );
      VI.SetBandwidth( pins, 1986.0 );
      VI.SetBandwidth( pins, 2448.0 );
      VI.SetBandwidth( pins, 2450.0 );
      VI.SetBandwidth( pins, 3008.0 );
      VI.SetBandwidth( pins, 3010.0 );
      CHECK_CLOSE( 3010.0, VI.GetBandwidth(pins),  1E-12 );

      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5E-9 );
      CHECK_EQUAL( VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType( pins) );
      CHECK_CLOSE( 5E-9, VI.GetCompensationVCload(pins),  1E-12 );

      VI.SetBandwidthV( pins, VI_COMP_MIN_RISE_TIME, 5E-9 );
      CHECK_EQUAL( VI_COMP_MIN_RISE_TIME, VI.GetCompensationVType( pins) );
      CHECK_CLOSE( 5E-9, VI.GetCompensationVCload(pins),  1E-12 );

      VI.SetBandwidthV( pins, VI_COMP_MIN_OVERSHOOT, 5E-9 );
      CHECK_EQUAL( VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType( pins) );
      CHECK_CLOSE( 5E-9, VI.GetCompensationVCload(pins),  1E-12 );

      // Expect Very Fast 
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-10 );

      // Expect Vry Slow 
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.5E-11 );

      //////////////////////////
      // 2 V, 3uA
      //////////////////////////
      VI.ForceV( pins, 0.0, 1.99 V );
      VI.ForceI( pins, 0.0, 2.99 uA );

      // Expect Vry Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 2.5E-9 );

      // Expect Vry Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-9 );

      //////////////////////////
      // 2 V, 300uA
      //////////////////////////
      VI.ForceV( pins, 0.0, 1.99 V );
      VI.ForceI( pins, 0.0, 299.99 uA );

      // Expect Very Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.6E-7 );

      //////////////////////////
      // 2 V, 3 mA
      //////////////////////////
      VI.ForceV( pins, 0.0, 1.99 V );
      VI.ForceI( pins, 0.0, 2.99 mA );

      // Expect Vry Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.6E-6 );

      //////////////////////////
      // 2 V, 30 mA
      //////////////////////////
      VI.ForceV( pins, 0.0, 2.0 V );
      VI.ForceI( pins, 0.0, 30.0 mA );

      // Expect Vry Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-5 );

      //////////////////////////
      // 2 V, 300 mA
      //////////////////////////
      VI.ForceV( pins, 0.0, 2.0 V );
      VI.ForceI( pins, 0.0, 30.0 mA );

      // Expect Vry Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-4 );

      //////////////////////////
      // 6 V, 300 nA
      //////////////////////////
      VI.ForceV( pins, 0.0, 6.0 V );
      VI.ForceI( pins, 0.0, 299.99 nA );

      // Test SetBandwidth on the edges for 6V
      VI.SetBandwidth( pins, 1297.0 );
      VI.SetBandwidth( pins, 1299.0 );
      VI.SetBandwidth( pins, 2043.0 );
      VI.SetBandwidth( pins, 2045.0 );
      VI.SetBandwidth( pins, 3763.0 );
      VI.SetBandwidth( pins, 3765.0 );
      CHECK_CLOSE( 3765.0, VI.GetBandwidth(pins),  1E-12 );

      // Expect Vry Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.5E-11 );

      //////////////////////////
      // 60 V, 3mA
      //////////////////////////
      VI.ForceV( pins, 0.0, 60.0 V );
      VI.ForceI( pins, 0.0,  3 mA );

      // Test SetBandwidth on the edges for 60V
      VI.SetBandwidth( pins, 178.0 );
      VI.SetBandwidth( pins, 180.0 );
      VI.SetBandwidth( pins, 358.0 );
      VI.SetBandwidth( pins, 360.0 );
      VI.SetBandwidth( pins, 1783.0 );
      VI.SetBandwidth( pins, 1785.0 );
      CHECK_CLOSE( 1785.0, VI.GetBandwidth(pins),  1E-12 );

      // Expect Vy Fast 
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5E-5 );

      // Expect Vy Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-6  );

      // Expect Vy Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.0E-7  );

      // Expect Vy Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.0E-8  );

      ////////////////////
      // 60 V, 30 mA
      ///////////////////
      VI.ForceV( pins, 0.0, 60.0 V );
      VI.ForceI( pins, 0.0, 30.0 mA );

      // Expect Vy Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-6  );

      // Expect Vy Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-5  );

      // Expect Vy slow 
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-7  );

      // Expect Vy slow 
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-8  );

      ////////////////////
      // 60 V, 300 uA
      ///////////////////
      VI.ForceV( pins, 0.0, 60.0    V );
      VI.ForceI( pins, 0.0, 299.99 uA );

      // Expect Vy Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-9  );

      // Expect Vy Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-8  );

      // Expect Vy Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-7  );

      ////////////////////
      // 60 V, 300 nA
      ///////////////////
      VI.ForceV( pins, 0.0, 60.0  V );
      VI.ForceI( pins, 0.0, 299.0 nA );

      // Expect Fast/Normal
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 5.5E-11  );

      ////////////////////
      // 20 V, 3 uA
      ///////////////////
      VI.ForceV( pins, 0.0, 19.99  V );
      VI.ForceI( pins, 0.0, 2.99  uA );

      // Test SetBandwidth on the edges for 20V
      VI.SetBandwidth( pins, 540.0 );
      VI.SetBandwidth( pins, 542.0 );
      VI.SetBandwidth( pins, 1082.0 );
      VI.SetBandwidth( pins, 1084.0 );
      VI.SetBandwidth( pins, 5386.0 );
      VI.SetBandwidth( pins, 5388.0 );
      CHECK_CLOSE( 5388.0, VI.GetBandwidth(pins),  1E-12 );

      // Expect Vy Fast
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.5E-10  );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_CompensationTest");
    SEQ.Start("VI1_VI_Seq_CompensationTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_CompensationTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif

  // Test: Different frequency values across sites
  if ( LtxSoftwareUnitTest ) {
      FloatM1D frequency(pins.GetNumPins(), 540.0);

      // set site 1 to be 542.0
      frequency[SITE_1] = 542.0;
      VI.SetBandwidth(pins, frequency);

      Sites storedSites = ActiveSites;
      // Verify SITE_1
      RunTime.SetActiveSites(SITE_1);
      CHECK_EQUAL(542.0, VI.GetBandwidth(pins));

      // Verify Other Sites
      RunTime.SetActiveSites(storedSites-SITE_1);
      CHECK_EQUAL(540.0, VI.GetBandwidth(pins));

      RunTime.SetActiveSites(storedSites);
  }

  // restore pins back to their defaults
  VI.ForceI(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE);
  VI.ForceV(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetDefaultBandwidth( pins );
}
#endif

//--------------------------------------------------------------------------------------

// Test the miscellaneous routines
#ifdef TEST_Misc
TEST(Misc)
{
  // run both on simulator and tester
  TestHeader("Misc");

  // test using UnsignedM
  PinML pins("pinGroup1");

  VI.SetTimeout( 1E-3 );
  VI.Wait( pins );
  sleep( 1 );
  CHECK_CLOSE( 1E-3, VI.GetTimeout() , 1.0E-12 );

  VI.SetTimeout( 2.5E-3 );
  CHECK_CLOSE( 2.5E-3, VI.GetTimeout(),                1.0E-12);
  CHECK_CLOSE(    1.0, VI.ReadDutyCycleCredit( pins ), 1.0E-12);

  // vi1 no op, but no fault will be set
  VI.SetRailsV( pins, 20.0, -20.0 );
  CHECK_CLOSE( 60.0, VI.GetRailVmax( pins ), 1.0E-9 );
  CHECK_CLOSE(-60.0, VI.GetRailVmin( pins ), 1.0E-9 );

  VI.SetRailsV( pins, 10.0, -10.0, VI_RAILS_POSITIVE );
  VI.SetRailsV( pins, 10.0, -10.0, VI_RAILS_NEGATIVE );
  VI.SetRailsV( pins, 10.0, -10.0, VI_RAILS_BALANCED );

  // vi1 no op, but no fault will be set
  VI.WaitForCharge( pins );

  VI.SetAccuracy(  pins, VI_ACCURACY_HIGH );
  CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );

  // vi1 no op, but no fault will be set
  VI.WaitForCharge( pins ); 
 // Set with different values per pin and site

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Misc API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_MiscTest");
    {
      CHECK_CLOSE(    1.0, VI.ReadDutyCycleCredit( pins ), 1.0E-12);

      // vi1 no op, but no fault will be set
      VI.SetRailsV( pins, 20.0, -20.0 );
      CHECK_CLOSE( 60.0, VI.GetRailVmax( pins ), 1.0E-9 );
      CHECK_CLOSE(-60.0, VI.GetRailVmin( pins ), 1.0E-9 );

      VI.SetRailsV( pins, 10.0, -10.0, VI_RAILS_POSITIVE );
      VI.SetRailsV( pins, 10.0, -10.0, VI_RAILS_NEGATIVE );
      VI.SetRailsV( pins, 10.0, -10.0, VI_RAILS_BALANCED );

      // vi1 no op, but no fault will be set
      VI.WaitForCharge( pins );

      VI.SetAccuracy(  pins, VI_ACCURACY_HIGH );
      CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );

      // vi1 no op, but no fault will be set
      VI.WaitForCharge( pins ); 
     // Set with different values per pin and site
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_MiscTest");
    SEQ.Start("VI1_VI_Seq_MiscTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_MiscTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif
  // restore defaults
  VI.SetTimeout( VI1_DEFAULT_TIMEOUT );
}
#endif

//------------------------------------------------------------
// Test of the equality force and measure ranges for V and I
//------------------------------------------------------------
#define V_RANGE_1           2.0
#define V_RANGE_2           6.0
#define V_RANGE_3           20.0
#define V_RANGE_4           60.0

#define I_RANGE_1           300e-9
#define I_RANGE_2           3e-6
#define I_RANGE_3           300e-6
#define I_RANGE_4           3e-3
#define I_RANGE_5           30e-3
#define I_RANGE_6           100e-3
#define I_RANGE_7           300e-3

#define ERROR_LIMIT         1e-12

//-------------------------------
//       Data arrays
//-------------------------------
const double V_FRange_Data [3] = {V_RANGE_2, -V_RANGE_1, V_RANGE_3};
const double V_MRange_Data [3] = {V_RANGE_2, V_RANGE_1, V_RANGE_3};
const double V_Force_Data [3] = {V_RANGE_2 - 1.1, -(V_RANGE_1 - 0.3), V_RANGE_3 - 13.0};
const double V_ClampMax_Data [3] = {V_RANGE_2 - 1.1, V_RANGE_1 - 0.3, V_RANGE_3 - 13.0};
const double V_ClampMin_Data [3] = {-(V_RANGE_2 - 2.1), -(V_RANGE_1 - 0.1), -(V_RANGE_3 - 10.0)};
#define V_RANGE_SIZE 3

const double I_FRange_Data [5] = {I_RANGE_5, -I_RANGE_3, I_RANGE_6, -I_RANGE_4, I_RANGE_2};
const double I_MRange_Data [5] = {I_RANGE_5, I_RANGE_3, I_RANGE_6, I_RANGE_4, I_RANGE_2};
const double I_Force_Data [5] = {I_RANGE_5 - 10e-3, -(I_RANGE_3 - 111e-6), I_RANGE_6 - 25e-3, -(I_RANGE_4 - 0.5e-3), I_RANGE_2 - 1e-6};
const double I_ClampMax_Data [5] = {I_RANGE_5 - 10e-3, I_RANGE_3 - 111e-6, I_RANGE_6 - 25e-3, I_RANGE_4 - 0.5e-3, I_RANGE_2 - 1e-6};
const double I_ClampMin_Data [5] = {-(I_RANGE_5 - 10e-3), -(I_RANGE_3 - 120e-6), -(I_RANGE_6 - 15e-3), -(I_RANGE_4 - 0.2e-3), -(I_RANGE_2 - 1.5e-6)};
const double I_VFRange_Data [5] = {V_RANGE_2, -V_RANGE_1, V_RANGE_2, -V_RANGE_1, V_RANGE_2};
const double I_VMRange_Data [5] = {V_RANGE_2, V_RANGE_1, V_RANGE_2, V_RANGE_1, V_RANGE_2};
const double I_VFRange2_Data [5] = {V_RANGE_1, -V_RANGE_3, V_RANGE_1, -V_RANGE_3, V_RANGE_1};
const double I_VMRange2_Data [5] = {V_RANGE_1, V_RANGE_3, V_RANGE_1, V_RANGE_3, V_RANGE_1};
#define I_RANGE_SIZE 5

#ifdef TEST_Force_Measure_Ranges
TEST(Force_Measure_Ranges)
{
  // run both on simulator and tester
  TestHeader("Force_Measure_Ranges");

  // processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroup1");

  int n_pins = pins.GetNumPins();
  FloatM1D vForce (n_pins);
  FloatM1D vForceRange (n_pins);
  FloatM1D vMeasRange (n_pins);
  FloatM1D vClampMax (n_pins);
  FloatM1D vClampMin (n_pins);
  FloatM1D iForce (n_pins);
  FloatM1D iForceRange (n_pins);
  FloatM1D iMeasRange (n_pins);
  FloatM1D iClampMax (n_pins);
  FloatM1D iClampMin (n_pins);

  // Initialize ranges, forces and clamps
  VI.Force(pins, VI_FORCE_V, V_RANGE_2 - 0.1, V_RANGE_2, I_RANGE_4 - 0.5e-3);
  VI.SetMeasureVRange(pins, V_RANGE_2);
  VI.Force(pins, VI_FORCE_I, I_RANGE_4 - 1e-3, I_RANGE_4, V_RANGE_2 - 1.0);
  VI.SetMeasureIRange(pins, I_RANGE_4);
  CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);

  // VI.ForceV
  VI.ForceV(pins, V_RANGE_1);
  CHECK_CLOSE(V_RANGE_1, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_1, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  VI.ForceV(pins, -(V_RANGE_2 - 1.0));
  CHECK_CLOSE(-V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(-I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  VI.ForceV(pins, V_RANGE_4);
  CHECK_CLOSE(V_RANGE_4, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_4, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);

  Init_SV_M1D(vForce, V_Force_Data, V_RANGE_SIZE);
  Init_SV_M1D(vForceRange, V_FRange_Data, V_RANGE_SIZE);
  Init_SV_M1D(vMeasRange, V_MRange_Data, V_RANGE_SIZE);
  VI.ForceV(pins, vForce, vForceRange);
  CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

  // VI.Force for VI_FORCE_V
  VI.Force(pins, VI_FORCE_V, V_RANGE_1 - 0.1, V_RANGE_1, I_RANGE_3);
  CHECK_CLOSE(V_RANGE_1, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_1, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  VI.Force(pins, VI_FORCE_V, -(V_RANGE_2 - 1.0), -V_RANGE_2, I_RANGE_3);
  CHECK_CLOSE(-V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(-I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  VI.Force(pins, VI_FORCE_V, V_RANGE_4 - 20.0, V_RANGE_4, I_RANGE_4);
  CHECK_CLOSE(V_RANGE_4, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_4, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);

  Init_SV_M1D(iClampMax, I_ClampMax_Data, I_RANGE_SIZE);
  Init_SV_M1D(iClampMin, I_ClampMin_Data, I_RANGE_SIZE);
  VI.Force(pins, VI_FORCE_V, vForce, vForceRange, iClampMax, iClampMin);
  CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

  // VI.SetClampsV
  VI.SetClampsV(pins, V_RANGE_2 - 2.0, -(V_RANGE_1 - 0.5));
  CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

  // VI.ForceI
  VI.ForceI(pins, I_RANGE_3);
  CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_3, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  VI.ForceI(pins, -(I_RANGE_5 - 10e-3));
  CHECK_CLOSE(-I_RANGE_5, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_5, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(-V_RANGE_1, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_1, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  VI.ForceI(pins, I_RANGE_1);
  CHECK_CLOSE(I_RANGE_1, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);

  Init_SV_M1D(iForce, I_Force_Data, I_RANGE_SIZE);
  Init_SV_M1D(iForceRange, I_FRange_Data, I_RANGE_SIZE);
  Init_SV_M1D(iMeasRange, I_MRange_Data, I_RANGE_SIZE);
  Init_SV_M1D(vForceRange, I_VFRange_Data, I_RANGE_SIZE);
  Init_SV_M1D(vMeasRange, I_VMRange_Data, I_RANGE_SIZE);
  VI.ForceI(pins, iForce, iForceRange);
  CHECK_ARRAY_CLOSE(iForceRange, VI.GetForceIRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

  // VI.SetClampsV
  Init_SV_M1D(vForceRange, I_VFRange2_Data, I_RANGE_SIZE);
  Init_SV_M1D(vMeasRange, I_VMRange2_Data, I_RANGE_SIZE);
  VI.SetClampsV(pins, V_RANGE_1 - 1.3, -(V_RANGE_3 - 12.0));
  CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

  // VI.Force for VI_FORCE_I
  VI.Force(pins, VI_FORCE_I, I_RANGE_3 - 10e-6, I_RANGE_3, V_RANGE_2 - 3.3);
  CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_3, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  VI.Force(pins, VI_FORCE_I, -(I_RANGE_5 - 10e-3), -I_RANGE_5, V_RANGE_1, -V_RANGE_4);
  CHECK_CLOSE(-I_RANGE_5, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_5, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(-V_RANGE_4, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_4, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  VI.Force(pins, VI_FORCE_I, I_RANGE_1, I_RANGE_1, V_RANGE_3 - 7.0);
  CHECK_CLOSE(I_RANGE_1, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_3, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_3, VI.GetMeasureVRange(pins), ERROR_LIMIT);

  Init_SV_M1D(vForceRange, I_VFRange_Data, I_RANGE_SIZE);
  Init_SV_M1D(vMeasRange, I_VMRange_Data, I_RANGE_SIZE);
  vClampMax = V_RANGE_2 - 2.0;
  vClampMin = -(V_RANGE_1 - 0.5);
  VI.Force(pins, VI_FORCE_I, iForce, iForceRange, vClampMax, vClampMin);
  CHECK_ARRAY_CLOSE(iForceRange, VI.GetForceIRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

  // VI.SetMeasureVRange
  VI.SetClampsV(pins, V_RANGE_2 - 2.0, -(V_RANGE_3 - 5.0));
  VI.ForceI(pins, -I_RANGE_2);
  VI.SetMeasureVRange(pins, V_RANGE_3 - 10.0);
  CHECK_CLOSE(-V_RANGE_3, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_3, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  VI.ForceI(pins, I_RANGE_3);
  VI.SetMeasureVRange(pins, -V_RANGE_2);
  CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  VI.SetMeasureVRange(pins, V_RANGE_1);
  CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);

  VI.SetClampsV(pins, V_RANGE_1 - 0.1, -(V_RANGE_1 - 0.5));
  Init_SV_M1D(vForceRange, V_FRange_Data, V_RANGE_SIZE);
  Init_SV_M1D(vMeasRange, V_MRange_Data, V_RANGE_SIZE);
  VI.SetMeasureVRange(pins, vForceRange);
  CHECK_ARRAY_CLOSE(vMeasRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

  VI.ForceV(pins, V_RANGE_3);
  VI.SetMeasureVRange(pins, V_RANGE_2);
  CHECK_CLOSE(V_RANGE_3, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_3, VI.GetMeasureVRange(pins), ERROR_LIMIT);
  VI.SetMeasureVRange(pins, V_RANGE_4);
  CHECK_CLOSE(V_RANGE_3, VI.GetForceVRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(V_RANGE_3, VI.GetMeasureVRange(pins), ERROR_LIMIT);

  // VI.SetMeasureIRange
  VI.SetMeasureIRange(pins, I_RANGE_4 + 0.1e-3);
  CHECK_CLOSE(I_RANGE_5, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_5, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  VI.SetMeasureIRange(pins, -I_RANGE_1);
  CHECK_CLOSE(I_RANGE_1, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  VI.ForceV(pins, -V_RANGE_2);
  CHECK_CLOSE(-I_RANGE_1, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  VI.SetMeasureIRange(pins, I_RANGE_2);
  CHECK_CLOSE(-I_RANGE_2, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_2, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  VI.ForceV(pins, V_RANGE_2);

  Init_SV_M1D(iForceRange, I_FRange_Data, V_RANGE_SIZE);
  Init_SV_M1D(iMeasRange, I_MRange_Data, V_RANGE_SIZE);
  VI.SetMeasureIRange(pins, iForceRange);
  CHECK_ARRAY_CLOSE(iMeasRange, VI.GetForceIRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);

  VI.ForceI(pins, I_RANGE_3);
  VI.SetMeasureIRange(pins, -I_RANGE_4);
  CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
  VI.SetMeasureIRange(pins, I_RANGE_1);
  CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);

  VI.SetMeasureIRange(pins, iMeasRange);
  CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);
  VI.ForceV(pins, 0);
  CHECK_ARRAY_CLOSE(iMeasRange, VI.GetForceIRange(pins), n_pins, ERROR_LIMIT);
  CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);
  VI.SetMeasureIRange(pins, I_RANGE_3);

  //  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Force_Measure_Ranges API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_Force_Measure_RangesTest");
    {
      // Initialize ranges, forces and clamps
      VI.Force(pins, VI_FORCE_V, V_RANGE_2 - 0.1, V_RANGE_2, I_RANGE_4 - 0.5e-3);
      VI.SetMeasureVRange(pins, V_RANGE_2);
      VI.Force(pins, VI_FORCE_I, I_RANGE_4 - 1e-3, I_RANGE_4, V_RANGE_2 - 1.0);
      VI.SetMeasureIRange(pins, I_RANGE_4);
      CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);

      // VI.ForceV
      VI.ForceV(pins, V_RANGE_1);
      CHECK_CLOSE(V_RANGE_1, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_1, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      VI.ForceV(pins, -(V_RANGE_2 - 1.0));
      CHECK_CLOSE(-V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(-I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      VI.ForceV(pins, V_RANGE_4);
      CHECK_CLOSE(V_RANGE_4, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_4, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);

      Init_SV_M1D(vForce, V_Force_Data, V_RANGE_SIZE);
      Init_SV_M1D(vForceRange, V_FRange_Data, V_RANGE_SIZE);
      Init_SV_M1D(vMeasRange, V_MRange_Data, V_RANGE_SIZE);
      VI.ForceV(pins, vForce, vForceRange);
      CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

      // VI.Force for VI_FORCE_V
      VI.Force(pins, VI_FORCE_V, V_RANGE_1 - 0.1, V_RANGE_1, I_RANGE_3);
      CHECK_CLOSE(V_RANGE_1, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_1, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      VI.Force(pins, VI_FORCE_V, -(V_RANGE_2 - 1.0), -V_RANGE_2, I_RANGE_3);
      CHECK_CLOSE(-V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(-I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      VI.Force(pins, VI_FORCE_V, V_RANGE_4 - 20.0, V_RANGE_4, I_RANGE_4);
      CHECK_CLOSE(V_RANGE_4, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_4, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);

      Init_SV_M1D(iClampMax, I_ClampMax_Data, I_RANGE_SIZE);
      Init_SV_M1D(iClampMin, I_ClampMin_Data, I_RANGE_SIZE);
      VI.Force(pins, VI_FORCE_V, vForce, vForceRange, iClampMax, iClampMin);
      CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

      // VI.SetClampsV
      VI.SetClampsV(pins, V_RANGE_2 - 2.0, -(V_RANGE_1 - 0.5));
      CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

      // VI.ForceI
      VI.ForceI(pins, I_RANGE_3);
      CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_3, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      VI.ForceI(pins, -(I_RANGE_5 - 10e-3));
      CHECK_CLOSE(-I_RANGE_5, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_5, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(-V_RANGE_1, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_1, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      VI.ForceI(pins, I_RANGE_1);
      CHECK_CLOSE(I_RANGE_1, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);

      Init_SV_M1D(iForce, I_Force_Data, I_RANGE_SIZE);
      Init_SV_M1D(iForceRange, I_FRange_Data, I_RANGE_SIZE);
      Init_SV_M1D(iMeasRange, I_MRange_Data, I_RANGE_SIZE);
      Init_SV_M1D(vForceRange, I_VFRange_Data, I_RANGE_SIZE);
      Init_SV_M1D(vMeasRange, I_VMRange_Data, I_RANGE_SIZE);
      VI.ForceI(pins, iForce, iForceRange);
      CHECK_ARRAY_CLOSE(iForceRange, VI.GetForceIRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

      // VI.SetClampsV
      Init_SV_M1D(vForceRange, I_VFRange2_Data, I_RANGE_SIZE);
      Init_SV_M1D(vMeasRange, I_VMRange2_Data, I_RANGE_SIZE);
      VI.SetClampsV(pins, V_RANGE_1 - 1.3, -(V_RANGE_3 - 12.0));
      CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

      // VI.Force for VI_FORCE_I
      VI.Force(pins, VI_FORCE_I, I_RANGE_3 - 10e-6, I_RANGE_3, V_RANGE_2 - 3.3);
      CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_3, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      VI.Force(pins, VI_FORCE_I, -(I_RANGE_5 - 10e-3), -I_RANGE_5, V_RANGE_1, -V_RANGE_4);
      CHECK_CLOSE(-I_RANGE_5, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_5, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(-V_RANGE_4, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_4, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      VI.Force(pins, VI_FORCE_I, I_RANGE_1, I_RANGE_1, V_RANGE_3 - 7.0);
      CHECK_CLOSE(I_RANGE_1, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_3, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_3, VI.GetMeasureVRange(pins), ERROR_LIMIT);

      Init_SV_M1D(vForceRange, I_VFRange_Data, I_RANGE_SIZE);
      Init_SV_M1D(vMeasRange, I_VMRange_Data, I_RANGE_SIZE);
      vClampMax = V_RANGE_2 - 2.0;
      vClampMin = -(V_RANGE_1 - 0.5);
      VI.Force(pins, VI_FORCE_I, iForce, iForceRange, vClampMax, vClampMin);
      CHECK_ARRAY_CLOSE(iForceRange, VI.GetForceIRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(vForceRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);

      // VI.SetMeasureVRange - not allowed in a data sequence with ForceI
      VI.SetClampsV(pins, V_RANGE_2 - 2.0, -(V_RANGE_3 - 5.0));
      VI.ForceI(pins, -I_RANGE_2);
      //  VI.SetMeasureVRange(pins, V_RANGE_3 - 10.0);
      CHECK_CLOSE(-V_RANGE_3, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_3, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      VI.ForceI(pins, I_RANGE_3);
      //  VI.SetMeasureVRange(pins, -V_RANGE_2);
      CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      //  VI.SetMeasureVRange(pins, V_RANGE_1);
      CHECK_CLOSE(V_RANGE_2, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_2, VI.GetMeasureVRange(pins), ERROR_LIMIT);

      VI.SetClampsV(pins, V_RANGE_1 - 0.1, -(V_RANGE_1 - 0.5));
      Init_SV_M1D(vForceRange, V_FRange_Data, V_RANGE_SIZE);
      Init_SV_M1D(vMeasRange, V_MRange_Data, V_RANGE_SIZE);
#if 0
      //  VI.SetMeasureVRange(pins, vForceRange);
      CHECK_ARRAY_CLOSE(vMeasRange, VI.GetForceVRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(vMeasRange, VI.GetMeasureVRange(pins), n_pins, ERROR_LIMIT);
#endif

      VI.ForceV(pins, V_RANGE_3);
      VI.SetMeasureVRange(pins, V_RANGE_2);
      CHECK_CLOSE(V_RANGE_3, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_3, VI.GetMeasureVRange(pins), ERROR_LIMIT);
      VI.SetMeasureVRange(pins, V_RANGE_4);
      CHECK_CLOSE(V_RANGE_3, VI.GetForceVRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(V_RANGE_3, VI.GetMeasureVRange(pins), ERROR_LIMIT);

      // VI.SetMeasureIRange
      VI.SetMeasureIRange(pins, I_RANGE_4 + 0.1e-3);
      CHECK_CLOSE(I_RANGE_5, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_5, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      VI.SetMeasureIRange(pins, -I_RANGE_1);
      CHECK_CLOSE(I_RANGE_1, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      VI.ForceV(pins, -V_RANGE_2);
      CHECK_CLOSE(-I_RANGE_1, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      VI.SetMeasureIRange(pins, I_RANGE_2);
      CHECK_CLOSE(-I_RANGE_2, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_2, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      VI.ForceV(pins, V_RANGE_2);

      Init_SV_M1D(iForceRange, I_FRange_Data, V_RANGE_SIZE);
      Init_SV_M1D(iMeasRange, I_MRange_Data, V_RANGE_SIZE);
      VI.SetMeasureIRange(pins, iForceRange);
      CHECK_ARRAY_CLOSE(iMeasRange, VI.GetForceIRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);

      VI.ForceI(pins, I_RANGE_3);
      VI.SetMeasureIRange(pins, -I_RANGE_4);
      CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_4, VI.GetMeasureIRange(pins), ERROR_LIMIT);
      VI.SetMeasureIRange(pins, I_RANGE_1);
      CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_CLOSE(I_RANGE_1, VI.GetMeasureIRange(pins), ERROR_LIMIT);

      VI.SetMeasureIRange(pins, iMeasRange);
      CHECK_CLOSE(I_RANGE_3, VI.GetForceIRange(pins), ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);
      VI.ForceV(pins, 0);
      CHECK_ARRAY_CLOSE(iMeasRange, VI.GetForceIRange(pins), n_pins, ERROR_LIMIT);
      CHECK_ARRAY_CLOSE(iMeasRange, VI.GetMeasureIRange(pins), n_pins, ERROR_LIMIT);
      VI.SetMeasureIRange(pins, I_RANGE_3);
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_Force_Measure_RangesTest");
    SEQ.Start("VI1_VI_Seq_Force_Measure_RangesTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_Force_Measure_RangesTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif
  // restore pins back to their defaults
  VI.Force(pins, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE, VI1_DEFAULT_MV_RANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP, UTL_VOID);
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
}
#endif

//////////////////////////////////
//  MeasureV and MeasureI tests
//////////////////////////////////

#ifdef TEST_MEASURE_V
TEST(MEASURE_V)
{
  // run both on simulator and tester
  TestHeader("MEASURE_V");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  PinML pins("pinGroup1");
  PinML pinsEven("pinGroupEven1");

  double vForce      = 1.0;
  double vForceRange = 2.0;
  double iClamp      = 100e-3;
  double iClampRange = 100e-3;
  unsigned int measSample = 10;

  bool testResult = false;
  bool rangeFail  = false;
  vForceRange = 2.0;
  for( vForce = -2.0; vForce <= 2.0;  vForce += 0.5 ) {
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-4  );
      testResult= vi1_measure_volt_scalar( pins,
                                      vForce,
                                      vForceRange,
                                      iClamp,
                                      iClampRange,
                                      measSample,
                                      (1/20e3)        );
      if ( !testResult ) {
          cout << "Error at range 2.0V force voltage = " << vForce << endl; 
          rangeFail = true;
      }
      CHECK_EQUAL( true, testResult );
  }
  if ( rangeFail )
    cout << "\t Range  2.0V FAILS " << endl; 
  else if (isDebug()) {
    cout << "\t Range  2.0V passes " << endl; 
  }
  rangeFail = false;

  vForceRange = 6.0;
  for( vForce = -6.0; vForce <= 6.0;  vForce += 2.0 ) {
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-4  );
      testResult= vi1_measure_volt_scalar( pins,
                                      vForce,
                                      vForceRange,
                                      iClamp,
                                      iClampRange,
                                      measSample,
                                      (1/20e3)        );
      if ( !testResult ) {
          cout << "Error at range 6.0V force voltage = " << vForce << endl; 
          rangeFail = true;
      }
      CHECK_EQUAL( true, testResult );
  }
  if ( rangeFail )
    cout << "\t Range  6.0V FAILS " << endl; 
  else if (isDebug()) {
    cout << "\t Range  6.0V passes " << endl; 
  }
  rangeFail = false;

  vForceRange = 20.0;
  for( vForce = -20.0; vForce <= 20.0;  vForce += 4.0 ) {
      VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-4 );
      testResult= vi1_measure_volt_scalar( pins,
                                      vForce,
                                      vForceRange,
                                      iClamp,
                                      iClampRange,
                                      measSample,
                                      (1/20e3)        );
      if ( !testResult ) {
          cout << "Error at range 20.0V force voltage = " << vForce << endl; 
          rangeFail = true;
      }
      CHECK_EQUAL( true, testResult );
  }
  if ( rangeFail )
    cout << "\t Range 20.0V FAILS " << endl; 
  else if (isDebug()) {
    cout << "\t Range 20.0V passes " << endl; 
  }
  rangeFail = false;

  vForceRange = 60.0;
  for( vForce = -60.0; vForce <= 60.0;  vForce += 5.0 ) {
      VI.SetBandwidthV( pinsEven, VI_COMP_MIN_SETTLING_TIME, 1.0E-4 );
      testResult= vi1_measure_volt_scalar( pinsEven,
                                      vForce,
                                      vForceRange,
                                      iClamp,
                                      iClampRange,
                                      measSample,
                                      (1/20e3), true );
      if ( !testResult ) {
          cout << "Error at range 60.0V force voltage = " << vForce << endl;
          rangeFail = true;
      }
      CHECK_EQUAL( true, testResult );
  }
  if ( rangeFail )
    cout << "\t Range 60.0V FAILS " << endl; 
  else if (isDebug()) {
    cout << "\t Range 60.0V passes " << endl; 
  }
  rangeFail = false;
  
  // Test the fix for SPR174944:
  // Test the range switch from 20V@300mA to 60V@100mA
  VI.ForceV(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE); // setup condition
  VI.Force(pins, VI_FORCE_V, 20, 20, 0.3, 0.3, -0.3, UTL_VOID); // setup condition
  VI.Force(pins, VI_FORCE_V, 25, 60, 0.1, 0.1, -0.1, UTL_VOID); // test the switch
  // Test the range switch from 60V@100mA to 20V@300mA
  VI.Force(pins, VI_FORCE_V, 45, 60, 0.1, 0.1, -0.1, UTL_VOID); // setup condition
  VI.Force(pins, VI_FORCE_V, 12, 20, 0.3, 0.3, -0.3, UTL_VOID); // test the switch

  // processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  // Test the fix for SPR172618 (without calling VI.ForceV before VI.Force)
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureVRange(pins, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetDefaultBandwidth( pins );
}
#endif

#ifdef TEST_MEASURE_I
struct Test_MeasureCurrentInfo {
//  public:
//    Test_MeasureCurrentInfo (char* pin, SITE site, double rLoad, double vForce, double vForceRange,
//                             double iClamp, double miRange, double Ps, unsigned int Ns) :
//      pin(pin), site(site), rLoad(rLoad), vForce(vForce), vForceRange(vForceRange),
//      iClamp(iClamp), miRange(miRange), Ps(Ps), Ns(Ns) {}
//    ~Test_MeasureCurrentInfo () {}

  const char* pin;
  SITE  site;
  double rLoad;
  double vForce;
  double vForceRange;
  double gangFactor;
  double iClamp;
  double miRange;
  double Ps;        // measure delay between samples
  unsigned int Ns;  // number of samples
};

TEST(MEASURE_I)
{
  // run both on simulator and tester
  TestHeader("MEASURE_I");

  std::vector<Test_MeasureCurrentInfo> const values {
//      pin,     site,    rLoad,  vForce, vForceRange,  gangFactor, iClamp, miRange,           Ps, Ns
      { "pin6a", SITE_2,  10.0,      2.0,    6.0,       1.0,        250e-3,  300e-3, (1.0 / 20e3), 10 },  // VI_16_A
//      
// N.B. "pin5" which is mapped to VI_9_A (which has a 500 Ohm load) is defined as a gang by 2 pin type even
//      though the loadboard is not actually wired to gang channels 9 & 10 (10 is a no connect). As a
//      consequence of this pin type definition the iclamp and mirange values need to be doubled.
//      
      { "pin5",  SITE_2, 500.0,     10.0,   20.0,       2.0,         25e-3,   30e-3, (1.0 / 20e3), 10 },  // VI_9_A
      { "pin5",  SITE_2, 500.0,      1.0,    2.0,       2.0,        2.5e-3,    3e-3, (1.0 / 20e3), 10 },  // VI_9_A
      { "pin3",  SITE_1,   5.0e3,    1.0,    2.0,       1.0,        250e-6,  300e-6, (1.0 / 20e3), 10 },  // VI_11_A
      { "pin3",  SITE_2, 511.0e3,    1.0,    2.0,       1.0,        2.5e-6,    3e-6, (1.0 / 20e3), 10 },  // VI_13_A
      { "pin1",  SITE_2,  22.0e6,    4.0,    6.0,       1.0,        250e-9,  300e-9, (1.0 / 20e3), 10 }   // VI_5_A
  };

  PinML restorePins;
  Sites savedSites = ActiveSites;

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  bool testResult = false; 
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    Test_MeasureCurrentInfo const &ti(*itr);
    PinML pin = ti.pin;
    RunTime.SetActiveSites(ti.site);
    restorePins += pin;
    testResult = vi1_measure_current_scalar ( pin, ti.rLoad, ti.vForce, ti.vForceRange, ti.gangFactor, ti.iClamp, ti.miRange, ti.Ns, ti.Ps );
    if ( !testResult ) {
      std::streamsize savedPrecision = std::cout.precision();
      std::cout.precision(2);

      cout << "MEASURE_I failed for range "
           << std::scientific 
           << std::setw(2)
           << ti.miRange
           << std::fixed 
           << endl;

      //std::cout << std::fixed;
      std::cout.precision(savedPrecision);
    }
  }

  RunTime.SetActiveSites(savedSites);
//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(restorePins, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE, VI1_DEFAULT_MV_RANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP, UTL_VOID);
  VI.ForceV(restorePins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetMeasureIRange(restorePins, VI1_DEFAULT_MI_RANGE);
  VI.SetMeasureSamples(restorePins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (restorePins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (restorePins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetDefaultBandwidth( restorePins );
}
#endif

#ifdef TEST_MeasureInit
TEST(MeasureInit)
{
  // run both on simulator and tester
  TestHeader("MeasureInit");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroup1");

  for( int i = 0 ; i < 3; i ++) {
#ifdef DEBUGGING
      cout << "Loop[ " << i << " ]" << endl;
#endif
      if( i== 0 )
        VI.SetMeasureVRange( pins,  5.0 );
      else if( i== 1 )
        VI.SetMeasureIRange( pins,  1.0E-6 );

      VI.InitializeMeasure(pins );
      CHECK_EQUAL(                  1,   VI.GetMeasureSamples(pins));
      CHECK_EQUAL(VI_FILTER_BYPASS   ,   VI.GetMeasureFilterType(pins) );

      CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1E-12);
      CHECK_CLOSE( (1/250E3),   VI.GetMeasureDelay(pins),        1E-12 );

      if( i== 0 ) {
          CHECK_CLOSE(   300E-3, VI.GetMeasureIRange(pins), 1E-12 );      
      } else if ( i == 1 ) {
          CHECK_CLOSE(     20.0, VI.GetMeasureVRange(pins), 1E-12 );
      }

      VI.SetMeasureMethod( MEASURE_PARALLEL );
      CHECK_EQUAL(MEASURE_PARALLEL,   VI.GetMeasureMethod() );
      VI.SetMeasureFilter( pins, VI_FILTER_LOW_PASS, 25E3 );
      VI.SetInvalidMeasureValue( pins, 100.0 );
  }

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording MeasureInit API's");
    SEQ.DeleteAll();
    VI.InitializeMeasure(pins );      //  can not be in the sequence
    SEQ.BeginRecording("VI1_VI_Seq_MeasureInitTest");
    {
      for( int i = 0 ; i < 3; i ++) {
        if( i== 0 )
          VI.SetMeasureVRange( pins,  5.0 );
        else if( i== 1 )
          VI.SetMeasureIRange( pins,  1.0E-6 );

        CHECK_EQUAL(                  1,   VI.GetMeasureSamples(pins));
        VI.SetMeasureFilter( pins, VI_FILTER_BYPASS, 1.5E3 );
        VI.SetInvalidMeasureValue( pins, UTL_FAIL_VALUE );
        CHECK_EQUAL(VI_FILTER_BYPASS   ,   VI.GetMeasureFilterType(pins) );
        CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1E-12);
        CHECK_CLOSE( (1/250E3),   VI.GetMeasureDelay(pins),        1E-12 );

        if( i== 0 ) {
          CHECK_CLOSE(   300E-3, VI.GetMeasureIRange(pins), 1E-12 );      
        } else if ( i == 1 ) {
          CHECK_CLOSE(     20.0, VI.GetMeasureVRange(pins), 1E-12 );
        }

        CHECK_EQUAL(MEASURE_PARALLEL,   VI.GetMeasureMethod() );
        VI.SetMeasureFilter( pins, VI_FILTER_LOW_PASS, 25E3 );
        VI.SetInvalidMeasureValue( pins, 100.0 );
        CHECK_EQUAL(VI_FILTER_LOW_PASS,   VI.GetMeasureFilterType(pins) );
      }
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_MeasureInitTest");
    SEQ.Start("VI1_VI_Seq_MeasureInitTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_MeasureInitTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif
  // restore pins back to their defaults
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetInvalidMeasureValue( pins, UTL_FAIL_VALUE );
}
#endif

#ifdef TEST_Measure_API
TEST(Measure_API)
{
  // run both on simulator and tester
  TestHeader("Measure_API");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinM  pinS1("pin1");
  PinM  pinS2("pin2");
  PinML pinA1("pinGroupOdd1");
  PinML pinA2("pinGroupEven1");

  {
    //FloatM      VI.GetInvalidMeasureValue ( pinS1 );
    //FloatM1D    VI.GetInvalidMeasureValue ( pinA1 );
    //VI.SetInvalidMeasureValue (const PinML& pins, const FloatM&   value);
    //VI.SetInvalidMeasureValue (const PinML& pins, const FloatM1D& value);
    VI.SetInvalidMeasureValue ( pinS1,  123.5 );
    CHECK_CLOSE(  123.5, VI.GetInvalidMeasureValue ( pinS1 ), 1E-12 );
    VI.SetInvalidMeasureValue ( pinA1,  456.7 );
    CHECK_CLOSE(  456.7, VI.GetInvalidMeasureValue ( pinA1 ), 1E-12 );

    VI.SetInvalidMeasureValue ( pinS1, UTL_FAIL_VALUE );
    CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue ( pinS1 ), 1E-12 );
    VI.SetInvalidMeasureValue ( pinA1, UTL_FAIL_VALUE );
    CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue ( pinA1 ), 1E-12 );

    UnsignedM samplesAverageCountM(60000);
    samplesAverageCountM[SITE_1] = 30000;
    VI.SetSamplesAverageCount(pinA1, samplesAverageCountM);
    CHECK_EQUAL(samplesAverageCountM, VI.GetSamplesAverageCount(pinA1));
    VI.SetSamplesAverageCount(pinA1, 1);
  }

  {
    // static  void    SetMeasureVRange    (const PinML& pins, const FloatM&   range);
    // static  void    SetMeasureVRange    (const PinML& pins, const FloatM1D& range);
    // static  FloatM      GetMeasureVRange    (const PinM&  pin);
    // static  FloatM1D    GetMeasureVRange    (const PinML& pins);

    VI.Force(pinA1, VI_FORCE_I, 1E-3, 3E-3, 1.0);
    VI.SetMeasureVRange( pinA1, 1.99);
    CHECK_CLOSE( 2.0,   VI.GetMeasureVRange( pinS1),    1E-12);
    FloatM1D vRange( pinA1.GetNumPins(), 5.99 );
    VI.SetMeasureVRange( pinA1, vRange);
    CHECK_CLOSE( 6.0,   VI.GetMeasureVRange( pinA1),    1E-12);
  }

  {
    // static  void    SetMeasureIRange    (const PinML& pins, const FloatM&   range);
    // static  void    SetMeasureIRange    (const PinML& pins, const FloatM1D& range);
    // static  FloatM      GetMeasureIRange    (const PinM&  pin);
    // static  FloatM1D    GetMeasureIRange    (const PinML& pins);
    VI.ForceV(pinA1, 1.0);
    VI.SetMeasureIRange( pinA1, 300E-6 ); 
    CHECK_CLOSE( 300E-6, VI.GetMeasureIRange( pinS1 ), 1E-12 );

    FloatM1D iRange( pinA1.GetNumPins(), 2.9E-3 );
    VI.SetMeasureIRange( pinA1, iRange );
    CHECK_CLOSE( 3.0E-3, VI.GetMeasureIRange( pinA1 ), 1E-12 );
  }

  {
    // static  void    SetMeasureSamples   (const PinML& pins, const UnsignedM&   samples);
    // static  void    SetMeasureSamples   (const PinML& pins, const UnsignedM1D& samples);
    // static  UnsignedM   GetMeasureSamples   (const PinM&  pin);
    // static  UnsignedM1D GetMeasureSamples   (const PinML& pins);

    VI.SetMeasureSamples( pinA1, 100 );
    CHECK_EQUAL( 100, VI.GetMeasureSamples( pinA1) );
    UnsignedM measSampM(20);
    measSampM[SITE_1] = 40;
    VI.SetMeasureSamples(pinA1,  measSampM);
    CHECK_EQUAL(measSampM, VI.GetMeasureSamples(pinA1));
  }

  {
    // static  void    SetMeasureDelay     (const PinML& pins, const FloatM&   delay);
    // static  void    SetMeasureDelay     (const PinML& pins, const FloatM1D& delay);
    // static  FloatM      GetMeasureDelay     (const PinM&  pin);
    // static  FloatM1D    GetMeasureDelay     (const PinML& pins);
    VI.SetMeasureDelay( pinA1, 100e-6 );
    CHECK_CLOSE( 100e-6, VI.GetMeasureDelay( pinS1 ), 1E-12 );
    FloatM fDelayM(100e-6);
    fDelayM[SITE_1] = 200e-6;
    VI.SetMeasureDelay(pinA1, fDelayM);
    CHECK_CLOSE(fDelayM, VI.GetMeasureDelay(pinA1), 1E-12);
  }

  {
    // static  void    SetMeasureFilter (const PinML& pins, const VIFilterTypeS& type,const FloatM& frequency);
    // static  void    SetMeasureFilter (const PinML& pins, const VIFilterTypeS& type,const FloatM1D& frequency );
    // static  VIFilterTypeM    GetMeasureFilterType (const PinM& pin);
    // static  VIFilterTypeM1D  GetMeasureFilterType (const PinML& pins);
    // static  FloatM   GetMeasureFilterFrequency (const PinM& pin);
    // static  FloatM1D GetMeasureFilterFrequency (const PinML& pins);

    VI.SetMeasureFilter( pinA1, VI_FILTER_BYPASS, 1.5E3 );
    CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pinS1 ) );
    CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pinA1 ) );
    CHECK_CLOSE( 1.5E3, VI.GetMeasureFilterFrequency( pinS1 ),  1.0E-9 );
    CHECK_CLOSE( 1.5E3, VI.GetMeasureFilterFrequency( pinA1 ),  1.0E-9 );

    VI.SetMeasureFilter( pinA1, VI_FILTER_LOW_PASS, 2.5E3 );
    CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pinS1 ) );
    CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pinA1 ) );
    CHECK_CLOSE( 2.5E3, VI.GetMeasureFilterFrequency( pinS1 ),  1.0E-9 );
    CHECK_CLOSE( 2.5E3, VI.GetMeasureFilterFrequency( pinA1 ),  1.0E-9 );

    FloatM1D freq( pinA1.GetNumPins(), 1.7E3 );

    VI.SetMeasureFilter( pinA1, VI_FILTER_BYPASS, freq );
    CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pinS1 ) );
    CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pinA1 ) );
    CHECK_CLOSE( 1.7E3, VI.GetMeasureFilterFrequency( pinS1 ),  1.0E-9 );
    CHECK_CLOSE( 1.7E3, VI.GetMeasureFilterFrequency( pinA1 ),  1.0E-9 );

    FloatM1D freq2 ( pinA1.GetNumPins(), 2.0E3 );
    VI.SetMeasureFilter( pinA1, VI_FILTER_LOW_PASS, freq2 );
    CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pinS1 ) );
    CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pinA1 ) );
    CHECK_CLOSE( 2.0E3, VI.GetMeasureFilterFrequency( pinS1 ),  1.0E-9 );
    CHECK_CLOSE( 2.0E3, VI.GetMeasureFilterFrequency( pinA1 ),  1.0E-9 );
  }

  {
    MeasureMethodS  ser_method( MEASURE_SERIAL);
    MeasureMethodS  par_method( MEASURE_PARALLEL);
    VI.SetMeasureMethod( ser_method);
    CHECK_EQUAL( MEASURE_SERIAL, VI.GetMeasureMethod() );

    VI.SetMeasureMethod( par_method);
    CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );
  }

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Measure_API API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_Measure_APITest");
    {
      {
        VI.SetInvalidMeasureValue ( pinS1,  123.5 );
        CHECK_CLOSE(  123.5, VI.GetInvalidMeasureValue ( pinS1 ), 1E-12 );
        VI.SetInvalidMeasureValue ( pinA1,  456.7 );
        CHECK_CLOSE(  456.7, VI.GetInvalidMeasureValue ( pinA1 ), 1E-12 );

        VI.SetInvalidMeasureValue ( pinS1, UTL_FAIL_VALUE );
        CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue ( pinS1 ), 1E-12 );
        VI.SetInvalidMeasureValue ( pinA1, UTL_FAIL_VALUE );
        CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue ( pinA1 ), 1E-12 );

        int samplesAverageCount = 60000;

        VI.SetSamplesAverageCount(pinA1, samplesAverageCount);
        CHECK_EQUAL(samplesAverageCount, VI.GetSamplesAverageCount(pinA1));
        VI.SetSamplesAverageCount(pinA1, 1);
      }

      {
        VI.Force(pinA1, VI_FORCE_I, 1E-3, 3E-3, 1.0);
        ////  VI.SetMeasureVRange( pinA1, 1.99);
        ////  CHECK_CLOSE( 2.0,   VI.GetMeasureVRange( pinS1),    1E-12);
        ////  FloatM1D vRange( pinA1.GetNumPins(), 5.99 );
        ////  VI.SetMeasureVRange( pinA1, vRange);
        ////  CHECK_CLOSE( 6.0,   VI.GetMeasureVRange( pinA1),    1E-12);
      }

      {
        VI.ForceV(pinA1, 1.0);
        VI.SetMeasureIRange( pinA1, 300E-6 ); 
        CHECK_CLOSE( 300E-6, VI.GetMeasureIRange( pinS1 ), 1E-12 );

        FloatM1D iRange( pinA1.GetNumPins(), 2.9E-3 );
        VI.SetMeasureIRange( pinA1, iRange );
        CHECK_CLOSE( 3.0E-3, VI.GetMeasureIRange( pinA1 ), 1E-12 );
      }

      {
        VI.SetMeasureSamples( pinA1, 100 );
        CHECK_EQUAL( 100, VI.GetMeasureSamples( pinA1) );
        UnsignedM1D measSamp( pinA1.GetNumPins(), 20 );
        VI.SetMeasureSamples( pinA1,  measSamp );
        CHECK_EQUAL( 20, VI.GetMeasureSamples( pinA1) );
      }

      {
        VI.SetMeasureDelay( pinA1, 100e-6 );
        CHECK_CLOSE( 100e-6, VI.GetMeasureDelay( pinS1 ), 1E-12 );
        FloatM1D fDelay(  pinA1.GetNumPins(), 200e-6 );
        VI.SetMeasureDelay( pinA1, fDelay );
        CHECK_CLOSE(200e-6, VI.GetMeasureDelay( pinA1 ), 1E-12 );
      }

      {
        VI.SetMeasureFilter( pinA1, VI_FILTER_BYPASS, 1.5E3 );
        CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pinS1 ) );
        CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pinA1 ) );
        CHECK_CLOSE( 1.5E3, VI.GetMeasureFilterFrequency( pinS1 ),  1.0E-9 );
        CHECK_CLOSE( 1.5E3, VI.GetMeasureFilterFrequency( pinA1 ),  1.0E-9 );

        VI.SetMeasureFilter( pinA1, VI_FILTER_LOW_PASS, 2.5E3 );
        CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pinS1 ) );
        CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pinA1 ) );
        CHECK_CLOSE( 2.5E3, VI.GetMeasureFilterFrequency( pinS1 ),  1.0E-9 );
        CHECK_CLOSE( 2.5E3, VI.GetMeasureFilterFrequency( pinA1 ),  1.0E-9 );

        FloatM1D freq( pinA1.GetNumPins(), 1.7E3 );

        VI.SetMeasureFilter( pinA1, VI_FILTER_BYPASS, freq );
        CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pinS1 ) );
        CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pinA1 ) );
        CHECK_CLOSE( 1.7E3, VI.GetMeasureFilterFrequency( pinS1 ),  1.0E-9 );
        CHECK_CLOSE( 1.7E3, VI.GetMeasureFilterFrequency( pinA1 ),  1.0E-9 );

        FloatM1D freq2 ( pinA1.GetNumPins(), 2.0E3 );
        VI.SetMeasureFilter( pinA1, VI_FILTER_LOW_PASS, freq2 );
        CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pinS1 ) );
        CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pinA1 ) );
        CHECK_CLOSE( 2.0E3, VI.GetMeasureFilterFrequency( pinS1 ),  1.0E-9 );
        CHECK_CLOSE( 2.0E3, VI.GetMeasureFilterFrequency( pinA1 ),  1.0E-9 );
      }

#if 0
      {
        MeasureMethodS  ser_method( MEASURE_SERIAL);
        MeasureMethodS  par_method( MEASURE_PARALLEL);
        VI.SetMeasureMethod( ser_method);
        CHECK_EQUAL( MEASURE_SERIAL, VI.GetMeasureMethod() );

        VI.SetMeasureMethod( par_method);
        CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );
      }
#endif
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_Measure_APITest");
    SEQ.Start("VI1_VI_Seq_Measure_APITest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_Measure_APITest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif
  // restore pins back to their defaults
  VI.Force(pinA1, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE, VI1_DEFAULT_MV_RANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP, UTL_VOID);
  VI.ForceV(pinA1, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetMeasureIRange(pinA1, VI1_DEFAULT_MI_RANGE);
  VI.SetMeasureFilter (pinA1, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureSamples(pinA1, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pinA1, VI1_MIN_MEASURE_DELAY);
}
#endif

#ifdef TEST_Measure
TEST(Measure)
{
  // run both on simulator and tester
  TestHeader("Measure");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroup1");

  FloatM1D vForce      (pins.GetNumPins(),  1.0);
  FloatM1D vForceRange (pins.GetNumPins(),  2.0);
  VI.ForceV( pins, vForce, vForceRange );
  FloatM1D iClamp (pins.GetNumPins(), 100e-3);
  FloatM1D iRange (pins.GetNumPins(), 100e-3);
  FloatM1D vClampMaxM1D (pins.GetNumPins(), 2.0 );
  FloatM1D vClampMinM1D (pins.GetNumPins(), -2.0 );
  VI.ForceI( pins, iClamp, iRange      );
  VI.SetClampsV(pins, vClampMaxM1D, vClampMinM1D);

  VIConnectPathM1D setPathM1D ( pins.GetNumPins(), VI_TO_DUT      );
  VIConnectModeM1D setModeM1D ( pins.GetNumPins(), VI_MODE_REMOTE );
  VI.Connect(pins, setPathM1D ,  setModeM1D );

  VIGateStateM1D gateState ( pins.GetNumPins(), VI_GATE_ON );
  VI.Gate( pins, gateState );

  FloatM1D    filterNum  (pins.GetNumPins(), 5000.0);
  UnsignedM1D measSample (pins.GetNumPins(), 10    );
  FloatM1D    measDelay  (pins.GetNumPins(), (1/20000.0) );

  VI.SetMeasureSamples( pins, measSample );
  CHECK_EQUAL( measSample, VI.GetMeasureSamples( pins ) );

  VI.SetMeasureDelay  ( pins, measDelay );
  CHECK_CLOSE( measDelay, VI.GetMeasureDelay( pins ), 1E-9 );

  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, filterNum );
  CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pins ));
  CHECK_CLOSE( filterNum,          VI.GetMeasureFilterFrequency( pins ), 1E-9 );

  for( int i =0; i < 2; i++ ) {
      if( i== 0 ) 
          VI.SetMeasureMethod( MEASURE_PARALLEL );
      else if( i == 1 )  
          VI.SetMeasureMethod( MEASURE_SERIAL   );

      VI.SetMeasureVRange ( pins, vForceRange );

      VIMeasureTypeS   viMeasureType    ( VI_MEASURE_V );
      VIMeasureModeM1D viMeasureModeM1D ( pins.GetNumPins(), VI_MEASURE_SAMPLES );
      VI.StartMeasure( pins,               // pinML
                       viMeasureType,      // VIMeasureTypeS
                       viMeasureModeM1D,   // VIMeasureModeM1D 
                       vForceRange,        // FloatM1D 
                       measSample,         // UnsignedM1D
                       measDelay           // FloatM1D
                     );

      CHECK_EQUAL(VI_MEASURE_V,       VI.GetMeasureType(pins));
      CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));

      FloatM1D simulatedNum (pins.GetNumPins(), 0.5);
      FloatM1D measAve      (pins.GetNumPins(), 0.0);
      VI.ReadMeasureAverage( pins, measAve, simulatedNum );
      FloatM2D simulateSamp( pins.GetNumPins(), 10, 0.5 );
      FloatM2D sampData( pins.GetNumPins(), 10, 0.0 );
      VI.ReadMeasureSamples( pins, sampData, simulateSamp );

      UnsignedM1D sampCount(pins.GetNumPins() );
      VI.ReadMeasureCount(pins, sampCount, UnsignedM(UTL_VOID));

      double measRange = 2.0;

      VI.SetMeasureVRange ( pins, measRange );
      VI.SetMeasureSamples( pins, 10        );
      VI.SetMeasureDelay  ( pins, 100e-6    );
      VI.StartMeasure( pins,                // const PinML& pins, 
                       viMeasureType,       // const VIMeasureTypeS& type,
                       VI_MEASURE_SAMPLES   // const VIMeasureModeM& mode);
                     );

      VI.SetMeasureVRange ( pins, measRange );
      VI.SetMeasureSamples( pins, 10        );
      VI.SetMeasureDelay  ( pins, 100e-6    );
      VI.StartMeasure( pins,                // const PinML& pins, 
                       viMeasureType,       // const VIMeasureTypeS& type,
                       viMeasureModeM1D     // const VIMeasureModeM1D& mode
                     );
  }

  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins );

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
  {
    VIConnectPathM1D setPathM1D ( pins.GetNumPins(), VI_TO_DUT      );
    VIConnectModeM1D setModeM1D ( pins.GetNumPins(), VI_MODE_REMOTE );
    VI.Connect(pins, setPathM1D ,  setModeM1D );
    DumpDebug1("SEQ recording Measure API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_MeasureTest");
    {
      FloatM1D vForce      (pins.GetNumPins(),  1.0);
      FloatM1D vForceRange (pins.GetNumPins(),  2.0);
      VI.ForceV( pins, vForce, vForceRange );
      FloatM1D iClamp (pins.GetNumPins(), 100e-3);
      FloatM1D iRange (pins.GetNumPins(), 100e-3);
      FloatM1D vClampMaxM1D (pins.GetNumPins(), 2.0 );
      FloatM1D vClampMinM1D (pins.GetNumPins(), -2.0 );
      VI.ForceI( pins, iClamp, iRange      );
      VI.SetClampsV(pins, vClampMaxM1D, vClampMinM1D);

      VIGateStateM1D gateState ( pins.GetNumPins(), VI_GATE_ON );
      VI.Gate( pins, gateState );

      FloatM1D    filterNum  (pins.GetNumPins(), 5000.0);
      UnsignedM1D measSample (pins.GetNumPins(), 10    );
      FloatM1D    measDelay  (pins.GetNumPins(), (1/20000.0) );

      VI.SetMeasureSamples( pins, measSample );
      CHECK_EQUAL( measSample, VI.GetMeasureSamples( pins ) );

      VI.SetMeasureDelay  ( pins, measDelay );
      CHECK_CLOSE( measDelay, VI.GetMeasureDelay( pins ), 1E-9 );

      VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, filterNum );
      CHECK_EQUAL( VI_FILTER_LOW_PASS, VI.GetMeasureFilterType( pins ));
      CHECK_CLOSE( filterNum,          VI.GetMeasureFilterFrequency( pins ), 1E-9 );

      for( int i =0; i < 2; i++ ) {
#if 0
        if( i== 0 ) 
          VI.SetMeasureMethod( MEASURE_PARALLEL );
        else if( i == 1 )  
          VI.SetMeasureMethod( MEASURE_SERIAL   );
#endif

        //  VI.SetMeasureVRange ( pins, vForceRange );

        VIMeasureTypeS   viMeasureType    ( VI_MEASURE_V );
        VIMeasureModeM1D viMeasureModeM1D ( pins.GetNumPins(), VI_MEASURE_SAMPLES );
        VI.SetMeasureSamples( pins, measSample );
        VI.SetMeasureDelay  ( pins, measDelay  );
        VI.StartMeasure( pins,                // const PinML& pins, 
                       viMeasureType,       // const VIMeasureTypeS& type,
                       viMeasureModeM1D   // const VIMeasureModeM& mode);
                     );
        CHECK_EQUAL(VI_MEASURE_V,       VI.GetMeasureType(pins));
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));

        double measRange = 2.0;

        //  VI.SetMeasureVRange ( pins, measRange );
        VI.SetMeasureSamples( pins, 10        );
        VI.SetMeasureDelay  ( pins, 100e-6    );
        VI.StartMeasure( pins,                // const PinML& pins, 
                       viMeasureType,       // const VIMeasureTypeS& type,
                       VI_MEASURE_SAMPLES   // const VIMeasureModeM& mode);
                     );

        //  VI.SetMeasureVRange ( pins, measRange );
        VI.SetMeasureSamples( pins, 10        );
        VI.SetMeasureDelay  ( pins, 100e-6    );
        VI.StartMeasure( pins,                // const PinML& pins, 
                       viMeasureType,       // const VIMeasureTypeS& type,
                       viMeasureModeM1D     // const VIMeasureModeM1D& mode
                     );
      }

      VI.Gate(pins, VI_GATE_OFF_LOZ);
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_MeasureTest");
    SEQ.Start("VI1_VI_Seq_MeasureTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_MeasureTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
    VI.Disconnect( pins );
  }
#endif
  // restore pins back to their defaults
  VI.Force(pins, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE, VI1_DEFAULT_MV_RANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP, UTL_VOID);
  VI.ForceV(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_MeasureVAverage
TEST(MeasureVAverage)
{
  // run both on simulator and tester
  TestHeader("MeasureVAverage");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinM  pinS1("pin1");

  PinML pinOdd("pinGroupOdd1");
  PinML pinGrp("pinGroup1");

  VI.InitializeMeasure( pinOdd );
  VI.SetBandwidthV(pinOdd, VI_COMP_MIN_SETTLING_TIME, 1.0E-4  );

  double vForce      = 1.5;
  double vForceRange = 2.0;
  double measVRange = 2.0;
  FloatM1D iClamp (pinOdd.GetNumPins(), 100e-3);
  FloatM1D iRange (pinOdd.GetNumPins(), 100e-3);
  FloatM1D vClampMaxM1D (pinOdd.GetNumPins(), measVRange );
  FloatM1D vClampMinM1D (pinOdd.GetNumPins(), -measVRange );

  VI.SetClampsI(pinOdd, iClamp);
  VI.ForceV( pinOdd, vForce, vForceRange );

  VI.SetBandwidthV(pinOdd, VI_COMP_MIN_SETTLING_TIME, 1.0E-8  );

  VI.Connect(pinOdd, VI_TO_DUT,  VI_MODE_REMOTE);
  VI.Gate( pinOdd, VI_GATE_ON);

  VI.ClearMeasurements( pinOdd );

  VI.SetMeasureVRange ( pinOdd, 2.0 );
  VI.SetMeasureSamples( pinOdd, 8   );
  VI.SetMeasureDelay  ( pinOdd, 100e-6 );

  double   simVal   = 1.5;
  double   guardband = 0.2;
  FloatM1D simValM1D ( pinOdd.GetNumPins(), 1.5 );

  for( int i =0; i < 2; i++ ) {
      if( i== 0 ) 
          VI.SetMeasureMethod( MEASURE_PARALLEL );
      else if( i == 1 )  
          VI.SetMeasureMethod( MEASURE_SERIAL   );

      VI.SetMeasureVRange ( pinOdd,  measVRange);
      VI.SetMeasureSamples( pinOdd,  10        );
      VI.SetMeasureDelay  ( pinOdd,  100e-6    );
      FloatM1D  result1;
      VI.MeasureVAverage( pinOdd,     result1, 
                                               simVal     //  const FloatM&   simValue);
                                            );
      CHECK_CLOSE( simVal, result1, guardband );

      VI.SetMeasureVRange ( pinOdd,  measVRange);
      VI.SetMeasureSamples( pinOdd,  10        );
      VI.SetMeasureDelay  ( pinOdd,  100e-6    );
      FloatM1D  result2;
      VI.MeasureVAverage( pinOdd,    result2, 
                                              simValM1D  //  const FloatM1D& simValue);
                                            );
      CHECK_CLOSE( simVal, result2, guardband );

      FloatM    result3;
      VI.MeasureVAverage( pinS1,     result3,  
                                              simVal     //  const FloatM&   simValue);
                                            );
      CHECK_CLOSE( simVal, result3, guardband );
  }

  VI.Gate(pinOdd, VI_GATE_OFF_LOZ );
  VI.Disconnect( pinOdd );

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pinOdd, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureVRange (pinOdd, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(pinOdd, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pinOdd, VI1_MIN_MEASURE_DELAY);
  VI.SetDefaultBandwidth( pinOdd );
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_MeasureVSample
TEST(MeasureVSample)
{
  // run both on simulator and tester
  TestHeader("MeasureVSample");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  PinM  pinS1("pin2");
  PinML pinEven("pinGroupEven1");

  VI.DeleteAllWaveforms();
  VI.InitializeMeasure( pinEven );

  double vForce      = 1.5;
  double vForceRange = 2.0;
  FloatM1D iClamp (pinEven.GetNumPins(), 100e-3);
  FloatM1D iRange (pinEven.GetNumPins(), 100e-3);
  FloatM1D vClampMaxM1D (pinEven.GetNumPins(), vForceRange );
  FloatM1D vClampMinM1D (pinEven.GetNumPins(), -vForceRange );
  VI.SetClampsI(pinEven, iClamp);
  VI.ForceV( pinEven, vForce, vForceRange );

  VI.SetBandwidthV(pinEven, VI_COMP_MIN_SETTLING_TIME, 1.0E-4  );

  VI.Connect(pinEven, VI_TO_DUT,  VI_MODE_REMOTE);
  VI.Gate( pinEven, VI_GATE_ON);

  VI.ClearMeasurements( pinEven );

  VI.SetMeasureVRange ( pinEven, 2.0 );
  VI.SetMeasureSamples( pinEven, 8   );
  VI.SetMeasureDelay  ( pinEven, 100e-6 );

  // set the timeout large enough for the worst case acquisition time in this test
  // MEASURE_SERIAL 2000 samples @ 100e-6 for 2 pins, 2 sites
  VI.SetTimeout( 850e-3 );

  // Add delay for Phoenix system with D2P adaptor
  delayMgr.Wait(0.005);

  double   simVal   = 1.5;
  double   guardband = 0.2;

  // SPR151559: This VI.MeasureVAverage() and then changing samples number to 2000 added to test vi1 memory relocation for Samples measurements
  FloatM1D  result;
  VI.MeasureVAverage( pinEven, result, simVal );     //  const FloatM&   simValue);

  FloatM1D simValM1D ( pinEven.GetNumPins(), 1.5 );
  for( int i =0; i < 2; i++ ) {
      if( i== 0 ) {
          VI.SetMeasureMethod( MEASURE_PARALLEL );
      }
      else if( i == 1 ) {
          VI.SetMeasureMethod( MEASURE_SERIAL   );
      }

    // SPR151559: The following 5 lines added to test vi1 memory relocation for Samples measurements
    //  do not bother with the VIS16 pins
    FloatM2D  result;
    VI.SetMeasureSamples( pinEven, 2000   );
    VI.MeasureVSamples  ( pinEven, result, simVal );     //  const FloatM;
    CHECK_CLOSE( simVal, result, guardband );

    FloatM2D  result0;
    VI.SetMeasureSamples( pinEven, 8 );
    VI.MeasureVSamples( pinEven,    result0, simVal );     //  const FloatM;
    CHECK_CLOSE( simVal, result0, guardband );
    UnsignedM1D sampCountM1D;
    VI.ReadMeasureCount( pinEven, sampCountM1D,  8 );
    CHECK_EQUAL(      8, sampCountM1D);

    FloatM1D  result1;
    VI.MeasureVSamples( pinS1,     result1,  
                                              simVal    //  const FloatM&   simValue);
                                            );
    CHECK_CLOSE( simVal, result1, guardband );

    FloatM1D  result2;
    VI.MeasureVSamples( pinS1,     result2,  
                                              simValM1D  //  
                                            );
    CHECK_CLOSE( simVal, result2, guardband );

    FloatM2D  result3;
    VI.MeasureVSamples( pinEven,    result3,
                                              simVal     //  const FloatM;
                                            );
    CHECK_CLOSE( simVal, result3, guardband );
  }

  vForce = 1.8;
  VI.ForceV( pinEven, vForce, vForceRange );
  VIMeasureTypeS   viMeasureType    ( VI_MEASURE_V );
  VIMeasureModeM1D viMeasureModeM1D ( pinEven.GetNumPins(), VI_MEASURE_SAMPLES );
  UnsignedM1D sampCountM1D(pinEven.GetNumPins(), 5000);
  FloatM1D delayM1D(pinEven.GetNumPins(), 0.00003 );
  FloatM1D voltageRangeM1D(pinEven.GetNumPins(), 2.0);

  // Add delay for Phoenix system with D2P adaptor
  delayMgr.Wait(0.005);

  VI.StartMeasure( pinEven,
          viMeasureType,
          viMeasureModeM1D,
          voltageRangeM1D,
          sampCountM1D,
          delayM1D           // 30 uSec
          );

  FloatM2D sampData( pinEven.GetNumPins(), 10, 0.0 );
  VI.ReadMeasureSamples( pinEven, sampData, vForce );
  CHECK_CLOSE( vForce, sampData, guardband );

  UnsignedM1D sampCount(pinEven.GetNumPins() );
  CHECK_EQUAL( false, VI.Wait( pinEven ) );
  VI.ReadMeasureCount( pinEven, sampCount, 5000 );
  CHECK_EQUAL(5000, sampCount);

  VI.Gate(pinEven, VI_GATE_OFF_LOZ );
  VI.Disconnect( pinEven );

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pinEven, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureVRange(pinEven, VI1_DEFAULT_MI_RANGE);
  VI.SetMeasureSamples(pinEven, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pinEven, VI1_MIN_MEASURE_DELAY);
  VI.SetDefaultBandwidth( pinEven );
  VI.SetMeasureMethod( MEASURE_PARALLEL );
  VI.SetTimeout( VI1_DEFAULT_TIMEOUT );
}
#endif

#ifdef TEST_MeasureIAverage
TEST(MeasureIAverage)
{
  // run both on simulator and tester
  TestHeader("MeasureIAverage");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroupOdd1a");
  CHECK( pins.Valid());
  PinM  pinS1("pin3a");
  CHECK( pinS1.Valid());

  double vForce = 1.0;
  double vRange = 2.0;
  FloatM1D iForceM1D(pins.GetNumPins());
  FloatM1D iLoadM1D(pins.GetNumPins());
  FloatM1D iClampsM1D(pins.GetNumPins());
  FloatM1D iExpectedM1D(pins.GetNumPins());
  FloatM1D iResolutionM1D(pins.GetNumPins());
  FloatM1D filterNumM1D(pins.GetNumPins(), 5000.0);
  FloatM iExpGangedVal;
  FloatM iExpGangedValRes;
  iForceM1D = vForce;
  iLoadM1D[SITE_1][0] =   3.9e6; // pin1
  iLoadM1D[SITE_2][0] =  22.0e6; // pin1
  iLoadM1D[SITE_1][1] =   1.0e6; // pin3a
  iLoadM1D[SITE_2][1] = 510.0e3; // pin3
  if ( LtxSoftwareUnitTest )
  {
    iLoadM1D[SITE_1][2] =   3.9e6; // pin7
    iLoadM1D[SITE_2][2] =  22.0e6; // pin7
    iLoadM1D[SITE_1][3] =   1.0e6; // pin9
    iLoadM1D[SITE_2][3] = 510.0e3; // pin9
  }
  iExpectedM1D = iForceM1D / iLoadM1D;
  iResolutionM1D = iExpectedM1D * 0.15;
  iClampsM1D = iExpectedM1D * 1.3;
  iExpGangedVal[SITE_1] = iExpectedM1D[SITE_1][0] + iExpectedM1D[SITE_1][1];
  iExpGangedVal[SITE_2] = iExpectedM1D[SITE_2][0] + iExpectedM1D[SITE_2][1];
  iExpGangedValRes = iExpGangedVal * 0.1;

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);

  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);
  VI.SetClampsI(pins, iClampsM1D);
  VI.ForceV(pins, vForce, vRange);
  VI.SetMeasureSamples( pins, 20   );
  VI.SetMeasureDelay  ( pins, 100e-6 );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange ( pins, iClampsM1D );

  FloatM simValM = iExpectedM1D[1];
  FloatM resM    = iResolutionM1D[1];

  for( int i =0; i < 2; i++ ) {
    TIME.Wait( 100 usec );
    if( i== 0 )
          VI.SetMeasureMethod( MEASURE_PARALLEL );
    else if( i == 1 )
          VI.SetMeasureMethod( MEASURE_SERIAL   );

    FloatM    result1;
    VI.MeasureIAverage( pinS1, result1, simValM);
    CHECK_CLOSE(simValM[SITE_1], result1[SITE_1], resM[SITE_1]);
    CHECK_CLOSE(simValM[SITE_2], result1[SITE_2], resM[SITE_2]);
    if ( isDebug() )
    {
      std::cout << "\t  Load[ SITE_1 ] : " << vForce / result1[ SITE_1 ] << std::endl;
      std::cout << "\t      [ SITE_2 ] : " << vForce / result1[ SITE_2 ] << std::endl;
    }

    FloatM1D  result2;
    VI.MeasureIAverage( pins, result2, iExpectedM1D);
    CHECK_CLOSE(iExpectedM1D[SITE_1][ 0 ], result2[SITE_1][ 0 ], iResolutionM1D[SITE_1][ 0 ]);
    CHECK_CLOSE(iExpectedM1D[SITE_2][ 0 ], result2[SITE_2][ 0 ], iResolutionM1D[SITE_2][ 0 ]);
    CHECK_CLOSE(iExpectedM1D[SITE_1][ 1 ], result2[SITE_1][ 1 ], iResolutionM1D[SITE_1][ 1 ]);
    CHECK_CLOSE(iExpectedM1D[SITE_2][ 1 ], result2[SITE_2][ 1 ], iResolutionM1D[SITE_2][ 1 ]);
    CHECK_EQUAL(VI_MEASURE_I,       VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    if ( isDebug() )
    {
      std::cout << "\t  Load[ SITE_1 ][ 0 ] : " << vForce / result2[ SITE_1 ][ 0 ] << std::endl;
      std::cout << "\t      [ SITE_2 ][ 0 ] : " << vForce / result2[ SITE_2 ][ 0 ] << std::endl;
      std::cout << "\t      [ SITE_1 ][ 1 ] : " << vForce / result2[ SITE_1 ][ 1 ] << std::endl;
      std::cout << "\t      [ SITE_2 ][ 1 ] : " << vForce / result2[ SITE_2 ][ 1 ] << std::endl;
    }

    FloatM resGanged;
    VI.ReadMeasureGanged(pins, resGanged, iExpGangedVal);
    CHECK_CLOSE(iExpGangedVal[SITE_1], resGanged[SITE_1], iExpGangedVal[SITE_1]);
    CHECK_CLOSE(iExpGangedVal[SITE_2], resGanged[SITE_2], iExpGangedVal[SITE_2]);
  }

  VI.ForceV(pins, 0.0, 2.0);
  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins);

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_MeasureISample
TEST(MeasureISample)
{
  // run both on simulator and tester
  TestHeader("MeasureISample");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroupOdd1a");
  CHECK( pins.Valid());
  PinM  pinS1("pin3a");
  CHECK( pinS1.Valid());

  double vForce = 1.0;
  double vRange = 2.0;
  FloatM1D iForceM1D(pins.GetNumPins());
  FloatM1D iLoadM1D(pins.GetNumPins());
  FloatM1D iClampsM1D(pins.GetNumPins());
  FloatM1D iExpectedM1D(pins.GetNumPins());
  FloatM1D iResolutionM1D(pins.GetNumPins());
  iForceM1D = vForce;
  iLoadM1D[SITE_1][0] =   3.9e6; // pin1
  iLoadM1D[SITE_2][0] =  22.0e6; // pin1
  iLoadM1D[SITE_1][1] =   1.0e6; // pin3
  iLoadM1D[SITE_2][1] = 510.0e3; // pin3
  if ( LtxSoftwareUnitTest )
  {
    iLoadM1D[SITE_1][2] =   3.9e6; // pin7
    iLoadM1D[SITE_2][2] =  22.0e6; // pin7
    iLoadM1D[SITE_1][3] =   1.0e6; // pin9
    iLoadM1D[SITE_2][3] = 510.0e3; // pin9
  }
  iExpectedM1D = iForceM1D / iLoadM1D;
  iResolutionM1D = iExpectedM1D * 0.2;
  iClampsM1D = iExpectedM1D * 1.3;

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetClampsI(pins, iClampsM1D);
  VI.ForceV(pins, vForce, vRange);

  FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);
  unsigned int samples = 8;
  VI.SetMeasureSamples( pins, samples   );
  // Extend 10 times longer delay time to compensate the extra capacitance from D2P board.
  VI.SetMeasureDelay  ( pins, 100e-6 * 100 );

  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange ( pins, iClampsM1D );

  FloatM1D  result1;
  FloatM1D simValM1D(samples, iExpectedM1D[1]);
  FloatM1D resM1D(samples, iResolutionM1D[1]);

  FloatM2D  result2;
  FloatM2D iExpectedM2D(pins.GetNumPins(), samples);
  FloatM2D iResolutionM2D(pins.GetNumPins(), samples);
  for (int pIdx = 0; pIdx < pins.GetNumPins(); pIdx++)
  {
    iExpectedM2D.SetValue(pIdx, FloatM1D(8, iExpectedM1D[pIdx]));
    iResolutionM2D.SetValue(pIdx, FloatM1D(8, iResolutionM1D[pIdx]));

#if (0)  // Debug statements
    SiteIter siter;
    for (siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      cout << "Expect:  " << iExpectedM1D[*siter][pIdx] << endl;
    }
#endif
  }

  for( int i =0; i < 2; i++ ) {
    if( i== 0 ) {
      VI.SetMeasureMethod( MEASURE_PARALLEL );
    }
    else if( i == 1 ) {
      VI.SetMeasureMethod( MEASURE_SERIAL   );
    }

    // Add delay for Phoenix system with D2P adaptor
    delayMgr.Wait(0.005);

    VI.MeasureISamples( pinS1, result1, simValM1D );
#if (0)   // Debug statements
    for (int pIdx = 0; pIdx < pins.GetNumPins(); pIdx++) {
      cout << "Result1:  " << result1[pIdx] << endl;
      cout << "Min    :  " << simValM1D[pIdx] - resM1D[pIdx] << endl;
      cout << "Max    :  " << simValM1D[pIdx] + resM1D[pIdx] << endl;
    }
#endif
    CHECK_CLOSE(simValM1D[SITE_1], result1[SITE_1], resM1D[SITE_1]);
    CHECK_CLOSE(simValM1D[SITE_2], result1[SITE_2], resM1D[SITE_2]);

    VI.MeasureISamples( pins, result2, iExpectedM2D );
#if (0)   // Debug statements
    for (int pIdx = 0; pIdx < pins.GetNumPins(); pIdx++) {
      cout << "Result2:  " << result2[pIdx] << endl;
    }
#endif
    CHECK_CLOSE(iExpectedM2D[SITE_1][ 0 ], result2[SITE_1][ 0 ], iResolutionM2D[SITE_1][ 0 ]);
    CHECK_CLOSE(iExpectedM2D[SITE_2][ 0 ], result2[SITE_2][ 0 ], iResolutionM2D[SITE_2][ 0 ]);
    CHECK_CLOSE(iExpectedM2D[SITE_1][ 1 ], result2[SITE_1][ 1 ], iResolutionM2D[SITE_1][ 1 ]);
    CHECK_CLOSE(iExpectedM2D[SITE_2][ 1 ], result2[SITE_2][ 1 ], iResolutionM2D[SITE_2][ 1 ]);
  }

  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins );

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_MeasureIAverage_Matrix
TEST(MeasureIAverageMatrix)
{
  // run on tester only
  if ( LtxSoftwareUnitTest || isSim()) {
    TestHeader("Skipping MeasureIAverageMatrix");
    return;
  } else {
    TestHeader("MeasureIAverageMatrix");
  }

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins10("pinGroup10");
  CHECK( pins10.Valid() );
  PinML pins510("pin510b");
  CHECK( pins510.Valid() );
  PinML pins1M("pinGroup1M");
  CHECK( pins1M.Valid() );

  PinML restorePins;
  PinML    pinList[]   = { pins10, pins510, pins1M };
  double  force[]   = {    1.0,     3.0,   15.0 };
  double  range[]   = {    2.0,     6.0,   20.0 };
  double  load[]     = {   10.0,   510.0,  1.0e6 };
  double  delay[]   = { 1.0 msec, 2.0 msec, 10.0 msec };
  if ( isDebug() )
    std::cout << std::endl;
  VI.Initialize( pins10+pins510+pins1M );
  for ( int  pass = 0; pass < 3; ++pass )
  {
    PinML pins   = pinList[ pass ];
    CHECK( pins.Valid() );
    restorePins += pins;
    int  numPins = pins.GetNumPins();
    int  onePin  = numPins > 1 ? 1 : 0;
    PinM  pinS1(pins[onePin]);
    CHECK( pinS1.Valid() );

    FloatM1D   vForceM1D  (numPins);
    FloatM1D   rLoadM1D  (numPins);
    FloatM1D   iClampsM1D  (numPins);
    FloatM1D   iExpectedM1D(numPins);
    FloatM1D   iResolutionM1D(numPins);

    double   vForce         = force[ pass ];
    double   vRange         = range[ pass ];
             vForceM1D      = vForce;
             rLoadM1D       = load[ pass ];
             iExpectedM1D   = vForceM1D / rLoadM1D;
             iResolutionM1D = iExpectedM1D * 0.20;
             iClampsM1D     = iExpectedM1D * 1.3;

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetClampsI(pins, iClampsM1D);
    VI.ForceV(pins, vForce, vRange);
    VI.SetMeasureSamples( pins, 20   );
    VI.SetMeasureDelay  ( pins, delay[ pass ] );
    VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
    VI.SetMeasureIRange ( pins, iClampsM1D );
    TIME.Wait( 5.0 msec );

    FloatM simValM = iExpectedM1D[0];
    FloatM resM    = iResolutionM1D[0];
    VI.SetMeasureMethod( MEASURE_PARALLEL );

    FloatM    result1;
    VI.MeasureIAverage( pinS1, result1, simValM);
    if ( isDebug() )
    {
      std::cout << "\t PinS1    = " << pinS1 << std::endl;
      std::cout << "\t VForce     = " << vForceM1D[0] << std::endl;
      std::cout << "\t IExpected  = " << iExpectedM1D[0] << std::endl;
      std::cout << "\t Iaverage   = " << result1 << std::endl;
      std::cout << "\t LExpected  = " << rLoadM1D[0] << std::endl;
      std::cout << "\t Load       = " << vForceM1D[0] / result1 << std::endl;
      std::cout << std::endl;
    }
    CHECK_CLOSE(simValM, result1, resM);

    FloatM1D  result2;
    VI.MeasureIAverage( pins, result2, iExpectedM1D);
    if ( isDebug() )
    {
      std::cout << "\t Pins       = " << pins << std::endl;
      std::cout << "\t VForce     = " << vForceM1D << std::endl;
      std::cout << "\t IExpected  = " << iExpectedM1D << std::endl;
      std::cout << "\t Iaverage   = " << result2 << std::endl;
      std::cout << "\t LExpected  = " << rLoadM1D << std::endl;
      std::cout << "\t Load       = " << vForceM1D / result2 << std::endl;
      std::cout << std::endl;
    }
    CHECK_CLOSE(iExpectedM1D, result2, iResolutionM1D);
    CHECK_EQUAL(VI_MEASURE_I,       VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

    VI.ForceV(pins, 0.0, 2.0);
    VI.Gate(pins, VI_GATE_OFF_LOZ );
    TIME.Wait( 10.0 msec );
    VI.Disconnect( pins);
    TIME.Wait( 100.0 msec );
  }

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(restorePins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureSamples(restorePins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (restorePins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (restorePins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
}
#endif

#ifdef TEST_MeasureGangedFVMI
TEST(MeasureGangedFVMI)
{
  // run both on simulator and tester
  TestHeader("MeasureGangedFVMI");

  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroupGangBy2");

  double vForce = 19.0;
  double vRange = 20.0;
  FloatM1D iForceM1D(pins.GetNumPins());
  FloatM1D iLoadM1D(pins.GetNumPins());
  FloatM1D iClampsM1D(pins.GetNumPins());
  FloatM1D iExpectedM1D(pins.GetNumPins());
  FloatM1D iResolutionM1D(pins.GetNumPins());
  iForceM1D = vForce;
  iLoadM1D[SITE_1][0] = 50;  // pin5  CH_0   50 Ohms
  iLoadM1D[SITE_2][0] = 500; // pin5  CH_8  500 Ohms
  if ( LtxSoftwareUnitTest )
  {
    iLoadM1D[SITE_1][1] = 50;   // pin11  CH_0   50 Ohms
    iLoadM1D[SITE_2][1] = 500;   // pin11  CH_8  500 Ohms
  }
  iExpectedM1D    = iForceM1D / iLoadM1D;
  iResolutionM1D = iExpectedM1D * 0.1;
  iClampsM1D = iExpectedM1D * 1.3;

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetClampsI(pins, iClampsM1D);
//  VI.SetClampsI(pins, 0.0003);
  VI.ForceV(pins, vForce, vRange);

  FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);

  VI.SetMeasureSamples( pins, 8   );
  VI.SetMeasureDelay  ( pins, 100e-6  + 1.0e-3);
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange ( pins, iClampsM1D );

  for( int i =0; i < 2; i++ ) {
      if( i== 0 )
          VI.SetMeasureMethod( MEASURE_PARALLEL );
      else if( i == 1 )
          VI.SetMeasureMethod( MEASURE_SERIAL   );

      VI.ClearMeasurements( pins );

      FloatM1D  result2;
      VI.MeasureIAverage( pins, result2, iExpectedM1D);
//      VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
//      VI.ReadMeasureAverage(pins, result2, iExpectedM1D);
      CHECK_CLOSE(iExpectedM1D[SITE_1], result2[SITE_1], iResolutionM1D[SITE_1]);

      FloatM2D  result2D;
      VI.MeasureISamples( pins, result2D, iExpectedM1D[SITE_1][0]);
      // We check only SITE_1 (channel 1) because on the loadboard
      // only channel 1 and 2 are tied together for gang mode testing.
      CHECK_CLOSE(iExpectedM1D[SITE_1][0], result2D[SITE_1], iResolutionM1D[SITE_1][0]);
  }

  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins);

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_GANGED_MI_RANGE, VI1_DEFAULT_GANGED_ICLAMP, -VI1_DEFAULT_GANGED_ICLAMP, UTL_VOID);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_MeasureGangedFVMIMatrix
TEST(MeasureGangedFVMIMatrix)
{
  // run on tester only
  if ( LtxSoftwareUnitTest ) // || isSim()) 
  {
    TestHeader("Skipping MeasureGangedFVMIMatrix");
    return;
  } else {
    TestHeader("MeasureGangedFVMIMatrix");
  }

  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins1("gangPin1");      //  100 ohms
  CHECK( pins1.Valid() );
  PinML pins2("gangPin2");      //   50 ohms
  CHECK( pins2.Valid() );
  PinML pins3("gangPin3");      //   50 ohms
  CHECK( pins3.Valid() );
  PinML  allPins( pins1 + pins2 + pins3 );

  PinML    pinList[]   = { pins1, pins2, pins3 };
  double  load[]     = { 100.0,   50.0,  50.0 };
  double   vForce     = 19.0;
  double   vRange     = 20.0;
  for ( int  pass = 0; pass < 3; ++pass )
  {
    PinML pins   = pinList[ pass ];
    CHECK( pins.Valid() );

    FloatM  vForceM     ( vForce );
    FloatM  rLoadM    ( load[ pass ] );
    FloatM  iExpectedM  ( vForceM / rLoadM );
    FloatM  iClampsM    ( iExpectedM * 1.3 );
    FloatM  iResolutionM( iExpectedM * 0.1 );

    VI.Gate    (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.Connect  (pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate    (pins, VI_GATE_ON);

    VI.SetClampsI  (pins, iClampsM);
    VI.ForceV    (pins, vForce, vRange);

    VI.SetMeasureSamples( pins, 8   );
    VI.SetMeasureDelay  ( pins, 100e-6  + 1.0e-3);
    VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
    VI.SetMeasureIRange ( pins, iClampsM );

    for( int idx = 0; idx < 2; idx++ ) 
    {
      if( idx == 0 )
        VI.SetMeasureMethod( MEASURE_PARALLEL );
      else if( idx == 1 )
        VI.SetMeasureMethod( MEASURE_SERIAL   );
      VI.ClearMeasurements( pins );

      FloatM1D  result2;
      VI.MeasureIAverage( pins, result2, iExpectedM);
      CHECK_CLOSE( iExpectedM, result2, iResolutionM );

      if ( isDebug() )
      {
        std::cout << "\t Pins         = " << pins << std::endl;
        std::cout << "\t VForce       = " << vForceM << std::endl;
        std::cout << "\t Iaverage     = " << result2 << "\t expected  = " << iExpectedM << std::endl;
        std::cout << "\t Load average = " << vForceM / result2 << "\t expected  = " << rLoadM << std::endl;
      }

      FloatM2D  result2D;
      VI.MeasureISamples( pins, result2D, iExpectedM );
      CHECK_CLOSE(iExpectedM, result2D, iResolutionM);

      if ( isDebug() )
      {
        std::cout << "\t Isample     = " << result2D << "\t expected  = " << iExpectedM << std::endl;
        std::cout << "\t Load sample = " << vForceM / result2D << "\t expected  = " << rLoadM << std::endl;
        std::cout << std::endl;
      }
    }
    VI.ForceV(pins, 0.0, vRange);
    VI.Gate(pins, VI_GATE_OFF_LOZ );
    VI.Disconnect( pins);
  }

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(allPins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureSamples(allPins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (allPins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (allPins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_MeasureGangedFVWithClampsMI
TEST(MeasureGangedFVWithClampsMI)
{
  // run both on simulator and tester
  TestHeader("MeasureGangedFVWithClampsMI");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroupGangBy2");

  double vForce = 20.0;
  double vRange = 20.0;
  FloatM1D iForceM1D(pins.GetNumPins());
  FloatM1D iLoadM1D(pins.GetNumPins());
  FloatM1D iClampsM1D(pins.GetNumPins());
  FloatM1D iExpectedM1D(pins.GetNumPins());
  FloatM1D iResolutionM1D(pins.GetNumPins());
  iForceM1D = vForce;
  iLoadM1D[SITE_1][0] = 50;  // pin5
  iLoadM1D[SITE_2][0] = 500; // pin5
  if ( LtxSoftwareUnitTest )
  {
    iLoadM1D[SITE_1][1] = 50;   // pin11
    iLoadM1D[SITE_2][1] = 500;   // pin11
  }
  iExpectedM1D = iForceM1D / iLoadM1D;
  iClampsM1D = iExpectedM1D * 0.8;  // current will never exceed iClampsM1D
  iResolutionM1D = iClampsM1D * 0.1;

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetClampsI(pins, iClampsM1D);
//  VI.SetClampsI(pins, 0.0003);
  VI.ForceV(pins, vForce, vRange);

  FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);

  VI.SetMeasureSamples( pins, 8   );
  VI.SetMeasureDelay  ( pins, 100e-6 );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange ( pins, iClampsM1D );

  for( int i =0; i < 2; i++ ) {
      if( i== 0 )
          VI.SetMeasureMethod( MEASURE_PARALLEL );
      else if( i == 1 )
          VI.SetMeasureMethod( MEASURE_SERIAL   );

      VI.ClearMeasurements( pins );

      FloatM1D  result2;
      VI.MeasureIAverage( pins, result2, iClampsM1D);
//      VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
//      VI.ReadMeasureAverage(pins, result2, iExpectedM1D);
      CHECK_CLOSE(iClampsM1D[SITE_1], result2[SITE_1], iResolutionM1D[SITE_1]);
  }

  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins);

#ifdef ENABLE_SEQ_TESTING
  {
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    DumpDebug1("SEQ recording MeasureGangedFVWithClampsMI API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_MeasureGangedFVWithClampsMITest");
    {
      VI.Gate(pins, VI_GATE_ON);

      VI.SetClampsI(pins, iClampsM1D);
    //  VI.SetClampsI(pins, 0.0003);
      VI.ForceV(pins, vForce, vRange);

      FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);

      VI.SetMeasureSamples( pins, 8   );
      VI.SetMeasureDelay  ( pins, 100e-6 );
      VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
      VI.SetMeasureIRange ( pins, iClampsM1D );
      VI.ClearMeasurements( pins );
      VI.Gate(pins, VI_GATE_OFF_LOZ );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_MeasureGangedFVWithClampsMITest");
    SEQ.Start("VI1_VI_Seq_MeasureGangedFVWithClampsMITest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_MeasureGangedFVWithClampsMITest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
    VI.Disconnect( pins);
  }
#endif

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_GANGED_MI_RANGE, VI1_DEFAULT_GANGED_ICLAMP, -VI1_DEFAULT_GANGED_ICLAMP, UTL_VOID);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_MeasureGangedFIMI
TEST(MeasureGangedFIMI)
{
  // run both on simulator and tester
  TestHeader("MeasureGangedFIMI");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroupGangBy2");

  double iForce = 0.37;
  double iRange = 0.6;
  FloatM1D vClampsM1D(pins.GetNumPins());
  FloatM1D iExpectedM1D(pins.GetNumPins());
  FloatM1D iResolutionM1D(pins.GetNumPins());
  iExpectedM1D = iForce;
  iResolutionM1D = iExpectedM1D * 0.1;
  vClampsM1D = 19.5;

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetClampsV(pins, 19.5, -19.5);
//  VI.SetClampsI(pins, 0.0003);
  VI.ForceI(pins, iForce, iRange);

  FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);

  VI.SetMeasureSamples( pins, 8   );
  VI.SetMeasureDelay  ( pins, 100e-6 );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange ( pins, 0.6 );

  for( int i =0; i < 2; i++ ) {
      if( i== 0 )
          VI.SetMeasureMethod( MEASURE_PARALLEL );
      else if( i == 1 )
          VI.SetMeasureMethod( MEASURE_SERIAL   );

      VI.ClearMeasurements( pins );

      FloatM1D  result2;
      VI.MeasureIAverage( pins, result2, iExpectedM1D);
//      VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
//      VI.ReadMeasureAverage(pins, result2, iExpectedM1D);
      CHECK_CLOSE(iExpectedM1D[SITE_1], result2[SITE_1], iResolutionM1D[SITE_1]);
  }

  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins);

#ifdef ENABLE_SEQ_TESTING
  {
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    DumpDebug1("SEQ recording MeasureGangedFIMI API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_MeasureGangedFIMITest");
    {
      VI.Gate(pins, VI_GATE_ON);

      VI.SetClampsV(pins, 19.5, -19.5);
    //  VI.SetClampsI(pins, 0.0003);
      VI.ForceI(pins, iForce, iRange);

      FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);

      VI.SetMeasureSamples( pins, 8   );
      VI.SetMeasureDelay  ( pins, 100e-6 );
      VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
      VI.SetMeasureIRange ( pins, 0.6 );
      VI.ClearMeasurements( pins );

      VI.Gate(pins, VI_GATE_OFF_LOZ );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_MeasureGangedFIMITest");
    SEQ.Start("VI1_VI_Seq_MeasureGangedFIMITest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_MeasureGangedFIMITest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
    VI.Disconnect( pins);
  }
#endif

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pins, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_GANGED_IRANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP);
  VI.ForceV(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetMeasureIRange (pins, VI1_DEFAULT_GANGED_MI_RANGE);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_Measure_Diff
TEST(Measure_Diff)
{
  // run both on simulator and tester
  TestHeader("Measure_Diff");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinM  pinS1("pin1");
  PinM  pinS2("pin2");

  PinML pinA1("pinGroupOdd1");
  PinML pinA2("pinGroupEven1");
  PinML pinAll(pinA1+pinA2);

  VI.SetDefaultBandwidth(pinA1);
  VI.SetDefaultBandwidth(pinA2);

  FloatM1D vForce1     (pinA1.GetNumPins(),  1.0);
  FloatM1D vForceRange (pinA1.GetNumPins(),  2.0);
//  VI.ForceV( pinA1, vForce1, vForceRange );

  FloatM1D vForce2( pinA2.GetNumPins(),  1.5);
//  VI.ForceV( pinA2, vForce2, vForceRange );

  double expDiffValue = -0.5;
  double guardBand   =   0.2;

  FloatM1D iClamp (pinA1.GetNumPins(), 100e-3);
  FloatM1D iRange (pinA1.GetNumPins(), 100e-3);
//  VI.ForceI( pinA1, iClamp, iRange      );
//  VI.ForceI( pinA2, iClamp, iRange      );

  VI.Connect(pinA1, VI_TO_DUT,  VI_MODE_REMOTE);
  VI.Connect(pinA2, VI_TO_DUT,  VI_MODE_REMOTE);

  VI.Gate( pinA1, VI_GATE_ON);
  VI.Gate( pinA2, VI_GATE_ON);
  VI.SetClampsI(pinA1, iClamp);
  VI.SetClampsI(pinA2, iClamp);
  VI.ForceV( pinA1, vForce1, vForceRange );
  VI.ForceV( pinA2, vForce2, vForceRange );
  VI.SetMeasureIRange(pinA1, iRange);
  VI.SetMeasureIRange(pinA2, iRange);

  VI.ClearMeasurements( pinA1 );

  for( int i =0; i < 2; i++ ) {
      if( i== 0 ) 
          VI.SetMeasureMethod( MEASURE_PARALLEL );
      else if( i == 1 )  
          VI.SetMeasureMethod( MEASURE_SERIAL   );

      VI.StartMeasureDiff( pinA1,                 // pins 
                           pinA2,                 // ref pins 
                           VI_MEASURE_VDIFF,      // measure type
                           VI_MEASURE_AVERAGE,    // measure mode
                           2.0,                   // range
                           10,                    // samples
                           100e-6);             // delay
      CHECK_EQUAL(VI_MEASURE_VDIFF, VI.GetMeasureType(pinA1));

      FloatM1D simAverage (pinA1.GetNumPins(), -0.5);
      FloatM1D result;
      VI.ReadMeasureAverage( pinA1, result, simAverage );
      CHECK_CLOSE( expDiffValue, result, guardBand );

      VI.StartMeasureDiff( pinA1,                 // pins 
                           pinA2,                 // ref pins 
                           VI_MEASURE_VDIFF,      // measure type
                           VI_MEASURE_AVERAGE    // measure mode
                         );

      FloatM1D result2;
      VI.ReadMeasureAverage( pinA1, result2, simAverage );
      CHECK_CLOSE( expDiffValue, result2, guardBand );
      CHECK_EQUAL( pinA2,        VI.GetMeasureRefPins());

      VIMeasureModeM1D measModeM1D ( pinA1.GetNumPins(), VI_MEASURE_AVERAGE ); 
      FloatM1D         measRangeM1D( pinA1.GetNumPins(), 2.0 );
      UnsignedM1D      samplesM1D  ( pinA1.GetNumPins(), 10  );
      FloatM1D         delayM1D    ( pinA1.GetNumPins(), 0.1 );
      samplesM1D[SITE_1] = 20; // Test the fix for SPR172657 (to test code in the condition of non-scalar parameters)
      delayM1D[SITE_1] = 0.11; // Test the fix for SPR172657 (to test code in the condition of non-scalar parameters)

      VI.SetSamplesAverageCount(pinA1, 123); // This will be over-written by VI.StartMeasureDiff below
      CHECK_EQUAL(123, VI.GetSamplesAverageCount(pinA1)); // Read the cached value

      unsigned int samplesAverageCount = 2000;
      UnsignedM1D      samplesAverageCountM1D  ( pinA1.GetNumPins(), samplesAverageCount  );

      VI.StartMeasureDiff( pinA1,
                           pinA2,
                           VI_MEASURE_VDIFF,
                           measModeM1D,
                           measRangeM1D,
                           samplesM1D,
                           delayM1D,
                           samplesAverageCountM1D); // samplesAverageCountM1D is unused but still over-writes the cache

      // The cached value changed from 123 to 2000
      // SPR171061. A decision was made to not change this behavior
      CHECK_EQUAL(samplesAverageCount, VI.GetSamplesAverageCount(pinA1));

      FloatM1D result3;
      VI.ReadMeasureAverage( pinA1, result3, simAverage );
      CHECK_CLOSE( expDiffValue, result3, guardBand );
      CHECK_EQUAL( pinA2,        VI.GetMeasureRefPins());

      VI.StartMeasureDiff( pinA1,
                           pinA2,
                           VI_MEASURE_VDIFF,
                           measModeM1D      );
      FloatM1D result4;
      VI.ReadMeasureAverage( pinA1, result4, simAverage );
      CHECK_CLOSE( expDiffValue, result4, guardBand );
      CHECK_EQUAL( pinA2,        VI.GetMeasureRefPins());
  } // for i

  VI.Gate(pinA1, VI_GATE_OFF_LOZ );
  VI.Gate(pinA2, VI_GATE_OFF_LOZ );
  VI.Disconnect( pinA1 );
  VI.Disconnect( pinA2 );

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    VI.Connect(pinA1, VI_TO_DUT,  VI_MODE_REMOTE);
    VI.Connect(pinA2, VI_TO_DUT,  VI_MODE_REMOTE);
    DumpDebug1("SEQ recording Measure_Diff API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_Measure_DiffTest");
    {
      VI.SetDefaultBandwidth(pinA1);
      VI.SetDefaultBandwidth(pinA2);

      FloatM1D vForce1     (pinA1.GetNumPins(),  1.0);
      FloatM1D vForceRange (pinA1.GetNumPins(),  2.0);
    //  VI.ForceV( pinA1, vForce1, vForceRange );

      FloatM1D vForce2( pinA2.GetNumPins(),  1.5);
    //  VI.ForceV( pinA2, vForce2, vForceRange );

      double expDiffValue = -0.5;
      double guardBand   =   0.2;

      FloatM1D iClamp (pinA1.GetNumPins(), 100e-3);
      FloatM1D iRange (pinA1.GetNumPins(), 100e-3);
    //  VI.ForceI( pinA1, iClamp, iRange      );
    //  VI.ForceI( pinA2, iClamp, iRange      );

      VI.Gate( pinA1, VI_GATE_ON);
      VI.Gate( pinA2, VI_GATE_ON);
      VI.SetClampsI(pinA1, iClamp);
      VI.SetClampsI(pinA2, iClamp);
      VI.ForceV( pinA1, vForce1, vForceRange );
      VI.ForceV( pinA2, vForce2, vForceRange );
      VI.SetMeasureIRange(pinA1, iRange);
      VI.SetMeasureIRange(pinA2, iRange);

      VI.ClearMeasurements( pinA1 );
      for( int i =0; i < 2; i++ ) {
#if 0
        if( i== 0 ) 
          VI.SetMeasureMethod( MEASURE_PARALLEL );
        else if( i == 1 )  
          VI.SetMeasureMethod( MEASURE_SERIAL   );
#endif
        VI.StartMeasureDiff( pinA1,                 // pins 
                           pinA2,                 // ref pins 
                           VI_MEASURE_VDIFF,      // measure type
                           VI_MEASURE_AVERAGE,    // measure mode
                           2.0,                   // range
                           10,                    // samples
                           100e-6);             // delay
        CHECK_EQUAL(VI_MEASURE_VDIFF, VI.GetMeasureType(pinA1));

        VI.StartMeasureDiff( pinA1,                 // pins 
                           pinA2,                 // ref pins 
                           VI_MEASURE_VDIFF,      // measure type
                           VI_MEASURE_AVERAGE    // measure mode
                         );

        VIMeasureModeM1D measModeM1D ( pinA1.GetNumPins(), VI_MEASURE_AVERAGE ); 
        FloatM1D         measRangeM1D( pinA1.GetNumPins(), 2.0 );
        UnsignedM1D      samplesM1D  ( pinA1.GetNumPins(), 10  );
        FloatM1D         delayM1D    ( pinA1.GetNumPins(), 0.1 );

        unsigned int samplesAverageCount = 2000;
        UnsignedM1D      samplesAverageCountM1D  ( pinA1.GetNumPins(), samplesAverageCount  );
        VI.StartMeasureDiff( pinA1,
                           pinA2,
                           VI_MEASURE_VDIFF,
                           measModeM1D,
                           measRangeM1D,
                           samplesM1D,
                           delayM1D,
                           samplesAverageCountM1D);
        CHECK_EQUAL(samplesAverageCount, VI.GetSamplesAverageCount(pinA1));

        VI.StartMeasureDiff( pinA1, pinA2, VI_MEASURE_VDIFF, measModeM1D      );
      }

      VI.Gate(pinA1, VI_GATE_OFF_LOZ );
      VI.Gate(pinA2, VI_GATE_OFF_LOZ );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_Measure_DiffTest");
    SEQ.Start("VI1_VI_Seq_Measure_DiffTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_Measure_DiffTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
    VI.Disconnect( pinA1 );
    VI.Disconnect( pinA2 );
#endif
  // restore pins back to their defaults
  VI.Force(pinAll, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureVRange (pinAll, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(pinAll, VI1_MIN_MEASURE_SAMPLES);
  VI.SetSamplesAverageCount(pinAll, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pinAll, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pinAll, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_MeasureVdiffAverage
TEST(MeasureVdiffAverage)
{
  // run both on simulator and tester
  TestHeader("MeasureVdiffAverage");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinM  pinS1("pin1");
  PinM  pinS2("pin2");

  PinML pinA1("pinGroupOdd1");
  PinML pinA2("pinGroupEven1");
  PinML pinAll(pinA1+pinA2);

  FloatM1D vForce1     (pinA1.GetNumPins(),  1.0);
  FloatM1D vForceRange (pinA1.GetNumPins(),  2.0);
  VI.ForceV( pinA1, vForce1, vForceRange );

  FloatM1D vForce2( pinA2.GetNumPins(),  1.5);
  VI.ForceV( pinA2, vForce2, vForceRange );

  double expDiffValue = -0.5;
  double guardBand   =   0.2;

  FloatM1D iClamp (pinA1.GetNumPins(), 100e-3);
  FloatM1D iRange (pinA1.GetNumPins(), 100e-3);
  VI.ForceI( pinA1, iClamp, iRange      );
  VI.ForceI( pinA2, iClamp, iRange      );

  VI.Connect(pinA1, VI_TO_DUT,  VI_MODE_REMOTE);
  VI.Connect(pinA2, VI_TO_DUT,  VI_MODE_REMOTE);

  VI.Gate( pinA1, VI_GATE_ON);
  VI.Gate( pinA2, VI_GATE_ON);

  VI.ForceV( pinA1, vForce1, vForceRange );
  VI.ForceV( pinA2, vForce2, vForceRange );
  VI.ClearMeasurements( pinA1 );

  VI.SetMeasureVRange ( pinA1, 2.0 );
  VI.SetMeasureSamples( pinA1, 10  );
  VI.SetMeasureDelay  ( pinA1, 100e-6 );
  FloatM   simAverageFloatM(-0.5);
  FloatM1D simAverageFloatM1D  ( pinA1.GetNumPins(), -0.5 );

  for( int i =0; i < 2; i++ ) {
      if( i== 0 ) 
          VI.SetMeasureMethod( MEASURE_PARALLEL );
      else if( i == 1 )  
          VI.SetMeasureMethod( MEASURE_SERIAL   );

      FloatM result5;
      VI.MeasureVdiffAverage ( pinS1, pinS2, result5, simAverageFloatM );
      CHECK_CLOSE( expDiffValue, result5, guardBand );

      FloatM1D  result6;
      VI.MeasureVdiffAverage ( pinA1, pinA2, result6, simAverageFloatM );
      CHECK_CLOSE( expDiffValue, result6, guardBand );
      CHECK_EQUAL( pinA2,        VI.GetMeasureRefPins());

      FloatM1D  result7;
      VI.MeasureVdiffAverage ( pinA1, pinA2, result7, simAverageFloatM1D );
      CHECK_CLOSE( expDiffValue, result7, guardBand );
      CHECK_EQUAL( pinA2,        VI.GetMeasureRefPins());
  }

  /////////////////////////////////////////////////////////////////
  //coverage of differential measurement in the range of 2V to 5V
  FloatM1D result8;
  FloatM   simAverage(2.5);

  VI.InitializeMeasure(pinA1);
  VI.ForceV( pinA1, 4.6, 4.6 ); //actual range will be 6V
  VI.ForceV( pinA2, 2.1, 2.1 ); //actual range will be 6V

  VI.SetMeasureVRange( pinA1, 2.5 ); //actual range: for diff measurement 5V, for single ended measurement 6V
  TIME.Wait(1e-3);

  VI.MeasureVdiffAverage( pinS1, pinS2, result8, simAverage);
  CHECK_CLOSE( 2.5, result8, guardBand );
  /////////////////////////////////////////////////////////////////

  VI.Gate(pinA1, VI_GATE_OFF_LOZ );
  VI.Gate(pinA2, VI_GATE_OFF_LOZ );
  VI.Disconnect( pinA1 );
  VI.Disconnect( pinA2 );

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    VI.Connect(pinA1, VI_TO_DUT,  VI_MODE_REMOTE);
    VI.Connect(pinA2, VI_TO_DUT,  VI_MODE_REMOTE);
    DumpDebug1("SEQ recording MeasureVdiffAverage API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_MeasureVdiffAverageTest");
    {
      VI.ForceV( pinA1, vForce1, vForceRange );

      FloatM1D vForce2( pinA2.GetNumPins(),  1.5);
      VI.ForceV( pinA2, vForce2, vForceRange );

      double expDiffValue = -0.5;
      double guardBand   =   0.2;

      FloatM1D iClamp (pinA1.GetNumPins(), 100e-3);
      FloatM1D iRange (pinA1.GetNumPins(), 100e-3);
      VI.ForceI( pinA1, iClamp, iRange      );
      VI.ForceI( pinA2, iClamp, iRange      );

      VI.Gate( pinA1, VI_GATE_ON);
      VI.Gate( pinA2, VI_GATE_ON);

      VI.ForceV( pinA1, vForce1, vForceRange );
      VI.ForceV( pinA2, vForce2, vForceRange );
      VI.ClearMeasurements( pinA1 );

      VI.SetMeasureVRange ( pinA1, 2.0 );
      VI.SetMeasureSamples( pinA1, 10  );
      VI.SetMeasureDelay  ( pinA1, 100e-6 );
      FloatM   simAverageFloatM(-0.5);
      FloatM1D simAverageFloatM1D  ( pinA1.GetNumPins(), -0.5 );

      /////////////////////////////////////////////////////////////////
      //coverage of differential measurement in the range of 2V to 5V
      FloatM1D result8;
      FloatM   simAverage(2.5);

#if 0
      VI.InitializeMeasure(pinA1);
#endif
      VI.ForceV( pinA1, 4.6, 4.6 ); //actual range will be 6V
      VI.ForceV( pinA2, 2.1, 2.1 ); //actual range will be 6V

      VI.SetMeasureVRange( pinA1, 2.5 ); //actual range: for diff measurement 5V, for single ended measurement 6V
      TIME.Wait(1e-3);

      /////////////////////////////////////////////////////////////////

      VI.Gate(pinA1, VI_GATE_OFF_LOZ );
      VI.Gate(pinA2, VI_GATE_OFF_LOZ );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_MeasureVdiffAverageTest");
    SEQ.Start("VI1_VI_Seq_MeasureVdiffAverageTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_MeasureVdiffAverageTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
    VI.Disconnect( pinA1 );
    VI.Disconnect( pinA2 );
#endif
  // restore pins back to their defaults
  VI.ForceI(pinAll, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE);
  VI.ForceV(pinAll, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetMeasureVRange (pinAll, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(pinAll, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pinAll, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_MeasureVdiffSamples
TEST(MeasureVdiffSamples )
{
  // run both on simulator and tester
  TestHeader("MeasureVdiffSamples");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinM  pinS1("pin1");
  PinM  pinS2("pin2");

  PinML pinA1("pinGroupOdd1");
  PinML pinA2("pinGroupEven1");
  PinML pinAll(pinA1+pinA2);

  FloatM1D vForce1     (pinA1.GetNumPins(),  1.0);
  FloatM1D vForceRange (pinA1.GetNumPins(),  2.0);
  VI.ForceV( pinA1, vForce1, vForceRange );

  FloatM1D vForce2( pinA2.GetNumPins(),  1.5);
  VI.ForceV( pinA2, vForce2, vForceRange );

  double expDiffValue = -0.5;
  double guardBand   =   0.2;

  FloatM1D iClamp (pinA1.GetNumPins(), 100e-3);
  FloatM1D iRange (pinA1.GetNumPins(), 100e-3);
  VI.ForceI( pinA1, iClamp, iRange      );
  VI.ForceI( pinA2, iClamp, iRange      );

  VI.Connect(pinA1, VI_TO_DUT,  VI_MODE_REMOTE);
  VI.Connect(pinA2, VI_TO_DUT,  VI_MODE_REMOTE);

  VI.Gate( pinA1, VI_GATE_ON);
  VI.Gate( pinA2, VI_GATE_ON);

  VI.ForceV( pinA1, vForce1, vForceRange );
  VI.ForceV( pinA2, vForce2, vForceRange );
  VI.ClearMeasurements( pinA1 );

  FloatM     simAverageFloatM(-0.5);
  FloatM1D  simAverageFloatM1D  ( pinA1.GetNumPins(), -0.5 );
  FloatM2D  simAverageFloatM2D(1,1, -0.5);
  VI.SetMeasureVRange ( pinA1, 2.0 );
  VI.SetMeasureSamples( pinA1, 10  );
  VI.SetMeasureDelay  ( pinA1, 100e-6 );

  // SPR151559: This VI.MeasureVAverage() and then changing samples number to 2000 added to test vi1 memory relocation for Samples measurements
  // This test should be ran after MeasureVSample for testing memory relocation from 2048 to 4096.
  FloatM1D  result;
  VI.MeasureVdiffAverage ( pinA1, pinA2, result, simAverageFloatM );

  for( int i =0; i < 2; i++ ) {
    if( i== 0 ) {
      VI.SetMeasureMethod( MEASURE_PARALLEL );
    }
    else if( i == 1 ) {
      VI.SetMeasureMethod( MEASURE_SERIAL   );
    }

    // SPR151559: The following 5 lines added to test vi1 memory relocation for Samples measurements
    //  do not bother with VIS16 pins
    FloatM2D result;
    VI.SetMeasureSamples   ( pinA1, 4000 );
    VI.MeasureVdiffSamples ( pinA1, pinA2, result, simAverageFloatM );
    CHECK_CLOSE( expDiffValue, result, guardBand );

    FloatM2D result1;
    VI.SetMeasureSamples( pinA1, 10 );
    VI.MeasureVdiffSamples ( pinA1, pinA2, result1, simAverageFloatM );
    CHECK_CLOSE( expDiffValue, result1, guardBand );

    FloatM1D result2;
    VI.MeasureVdiffSamples ( pinS1,  pinS2, result2, simAverageFloatM );
    CHECK_CLOSE( expDiffValue, result2, guardBand );

    FloatM2D result3;
    VI.MeasureVdiffSamples ( pinS1,  pinS2, result3, simAverageFloatM2D );
    CHECK_CLOSE( expDiffValue, result3, guardBand );

    FloatM2D result4;
    VI.MeasureVdiffSamples ( pinA1, pinA2, result4, simAverageFloatM );
    CHECK_CLOSE( expDiffValue, result4, guardBand );

    FloatM2D result5;
    VI.MeasureVdiffSamples ( pinA1,  pinA2,  result5, simAverageFloatM2D );
    CHECK_CLOSE( expDiffValue, result5, guardBand );
    CHECK_EQUAL( pinA2,        VI.GetMeasureRefPins());

    FloatM2D simAverageFloatM2D ( pinA1.GetNumPins(), 2, -0.5 );
    FloatM2D result6;
    VI.MeasureVdiffSamples ( pinA1, pinA2, result6, simAverageFloatM2D );

    CHECK_CLOSE( expDiffValue, result6, guardBand );
    CHECK_EQUAL( pinA2,        VI.GetMeasureRefPins());
  }

  VI.Gate(pinA1, VI_GATE_OFF_LOZ );
  VI.Gate(pinA2, VI_GATE_OFF_LOZ );
  VI.Disconnect( pinA1 );
  VI.Disconnect( pinA2 );

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.ForceI(pinAll, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE);
  VI.ForceV(pinAll, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetMeasureVRange (pinAll, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(pinAll, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pinAll, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_RIPPLE
TEST(RIPPLE)
{
  // run both on simulator and tester
  TestHeader("RIPPLE");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroup1");
  VIRippleConnectPathM1D connectPath( pins.GetNumPins(), VI_RIPPLE_SOURCE );
  VIRippleModeM1D        connectMode( pins.GetNumPins(), VI_RIPPLE_NONINVERTED );

  VI.ConnectRipple( pins, connectPath, connectMode );
  VIRippleConnectPathM1D currConnectPath = VI.GetRippleConnectPath( pins );
  VIRippleModeM1D        currMode        = VI.GetRippleMode( pins );

  VI.DisconnectRipple( pins );
  VIRippleConnectPathM1D disConnectPath = VI.GetRippleConnectPath( pins );
  VIRippleModeM1D        disConnectMode = VI.GetRippleMode( pins );

  CHECK_EQUAL( VI_RIPPLE_DISCONNECTED, disConnectPath );

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

#ifdef ENABLE_SEQ_TESTING
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording RIPPLE API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VI1_VI_Seq_RIPPLETest");
    {
      VIRippleConnectPathM1D connectPath( pins.GetNumPins(), VI_RIPPLE_SOURCE );
      VIRippleModeM1D        connectMode( pins.GetNumPins(), VI_RIPPLE_NONINVERTED );

      VI.ConnectRipple( pins, connectPath, connectMode );
      VIRippleConnectPathM1D currConnectPath = VI.GetRippleConnectPath( pins );
      VIRippleModeM1D        currMode        = VI.GetRippleMode( pins );

      VI.DisconnectRipple( pins );
      VIRippleConnectPathM1D disConnectPath = VI.GetRippleConnectPath( pins );
      VIRippleModeM1D        disConnectMode = VI.GetRippleMode( pins );
      CHECK_EQUAL( VI_RIPPLE_DISCONNECTED, disConnectPath );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VI1_VI_Seq_RIPPLETest");
    SEQ.Start("VI1_VI_Seq_RIPPLETest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VI1_VI_Seq_RIPPLETest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
#endif
}
#endif

#ifdef TEST_Waveforms
TEST(Waveforms)
{
    // run both on simulator and tester
  TestHeader("Waveforms");

  PinML pins("pinGroupEven1");

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-5  );
  VI.ForceV( pins, 2.0, 6.0 );
  VI.ForceI( pins, 100e-3, 100e-3     );
  VI.SetClampsV(pins, 6.0, -6.0);
  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  VI.Gate( pins, VI_GATE_ON );

  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  delayMgr.Wait(0.005);
  VI.Force(pins, VI_FORCE_V, 2.5, 6.0, 0.2);
  delayMgr.Wait(0.005);
  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  delayMgr.Wait(0.005);

  int pinCount = pins.GetNumPins();
  SiteIter siter;

/*------------------- Sine Waveform -------------------- */

  double       measDelay(20e-6);
  double       measVRange(6.0);
  double       wfAmplitude(3.5);
  double       wfOffset(-2.0);
  double       wfFrequency(200.0);
  unsigned int wfSamples(128);
  FloatM       wfPhase(0);
  if (isSim())
    wfPhase[SITE_1] = 0.1;
  unsigned int wfLoopCount(2);
  unsigned int measSamples((unsigned int)((1 / wfFrequency) / measDelay));

  VI.ClearMeasurements( pins );

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetMeasureSamples( pins, measSamples );
  VI.SetMeasureDelay  ( pins, measDelay );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureVRange ( pins, measVRange );

  VI.DefineSineWaveform ( "SineWaveform",
      pins,              // PinML structure
      wfAmplitude,     // voltage or current sine wave amplitude
      wfOffset,        // voltage or current sine wave offset
      wfFrequency,          // Sine wave frequency in Hz
      wfPhase,         // Sine wave phase in radians
      wfSamples,        // number of samples in the waveform
      VI_FORCE_V );
  VI.SetWaveformRange("SineWaveform", measVRange);
  VI.SetWaveformLoopCount("SineWaveform", wfLoopCount);
  VI.LoadWaveform("SineWaveform");

  CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
  CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("SineWaveform"));
  CHECK_CLOSE(measVRange, VI.GetWaveformRange("SineWaveform", pins), 1e-9);
  CHECK_EQUAL(wfSamples, VI.GetWaveformSamples("SineWaveform"));
  CHECK_EQUAL(wfLoopCount, VI.GetWaveformLoopCount("SineWaveform"));
  CHECK_CLOSE(wfAmplitude, VI.GetSineWaveformAmplitude("SineWaveform"), 1e-9);
  CHECK_CLOSE(wfOffset, VI.GetSineWaveformOffset("SineWaveform"), 1e-9);
  CHECK_CLOSE(wfPhase, VI.GetSineWaveformPhase("SineWaveform"), 1e-9);
  CHECK_CLOSE(wfFrequency, VI.GetSineWaveformFrequency("SineWaveform"), 1e-9);

  VI.SelectWaveform("SineWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  double average(wfAmplitude * 0.636);
  double guardband(0.1 * average);

  FloatM2D  result;
//  VI.MeasureVSamples( pins, result, average + wfOffset);
  VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  VI.ReadMeasureSamples(pins, result, average + wfOffset);

  for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
  {
    for (int pIdx=0; pIdx<pinCount; pIdx++)
    {
      double sAvg = 0;
      for (int i=0; i<measSamples; i++)
      {
        sAvg += fabs(result[*siter][pIdx][i] - wfOffset);
      }
      sAvg /= measSamples;
      CHECK_CLOSE(average, sAvg, guardband);
    }
  }

//  FloatM2D  result3;
//  VI.MeasureVSamples( pinOdd, result3, simVal);

  delayMgr.Wait(0.005);
//  VI.StopWaveform(pins);
  VIRippleConnectPathM1D currConnectPath = VI.GetRippleConnectPath( pins );
  CHECK_EQUAL( VI_RIPPLE_SOURCE, currConnectPath );
  VI.DisconnectRipple( pins );
  currConnectPath = VI.GetRippleConnectPath( pins );
  CHECK_EQUAL( VI_RIPPLE_DISCONNECTED, currConnectPath );
  VI.DeleteWaveform("SineWaveform");

  //  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  //  VI.Disconnect(pins);

  /*------------------- Ramp Waveform -------------------- */
  //  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  //  VI.Gate( pins, VI_GATE_ON );

  measDelay    = 80e-6;
  measVRange   = 6.0;
  wfSamples    = 50;
  double wfStartValue(-3.5);
  double wfStopValue(3.5);
  double wfSampleRate(2000.0);
  wfLoopCount = 2;
  measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
  average = fabs(wfStopValue - wfStartValue) / 2;
  guardband = 0.1 * average;
//    double slewRate = (wfStopValue - wfStartValue) * wfSampleRate / wfSamples;

  VI.ClearMeasurements( pins );

  VI.SetMeasureSamples( pins, measSamples );
  VI.SetMeasureDelay  ( pins, measDelay );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureVRange ( pins, measVRange );

// Check LoadWaveform in case of StartLevel = StopLevel (SPR 161757)
  double rampWfStartValue(0);
  double rampWfStopValue(0);
  double MeasureIRange(0.003);

  VI.DefineRampWaveform ("RampWaveform", pins, rampWfStartValue, rampWfStopValue, wfSamples, VI_FORCE_I);
  VI.SetWaveformRange("RampWaveform", MeasureIRange);
  VI.SetWaveformSampleRate("RampWaveform", wfSampleRate);
  VI.SetWaveformLoopCount("RampWaveform", wfLoopCount);
  VI.LoadWaveform("RampWaveform");
  VI.DeleteWaveform("RampWaveform");
//---------

  VI.DefineRampWaveform ("RampWaveform", pins, wfStartValue, wfStopValue, wfSamples);
  VI.SetWaveformRange("RampWaveform", measVRange);
  VI.SetWaveformSampleRate("RampWaveform", wfSampleRate);
  VI.SetWaveformLoopCount("RampWaveform", wfLoopCount);
  VI.LoadWaveform("RampWaveform");

  CHECK_EQUAL(wfSamples, VI.GetWaveformSamples("RampWaveform"));
  CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
  CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("RampWaveform"));
  CHECK_CLOSE(measVRange, VI.GetWaveformRange("RampWaveform", pins), 1e-9);
  CHECK_EQUAL(wfLoopCount, VI.GetWaveformLoopCount("RampWaveform"));
  CHECK_CLOSE(wfStartValue, VI.GetRampWaveformStartLevel("RampWaveform"), 1e-9);
  CHECK_CLOSE(wfStopValue, VI.GetRampWaveformStopLevel("RampWaveform"), 1e-9);

  VI.SelectWaveform("RampWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  FloatM2D  result1;
//  VI.MeasureVSamples( pins, result1, average);
  VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  VI.ReadMeasureSamples(pins, result1, average + wfStartValue);

  for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
  {
    for (int pIdx=0; pIdx<pinCount; pIdx++)
    {
      double sAvg = 0;
      for (int i=0; i<measSamples; i++)
      {
        sAvg += fabs(result1[*siter][pIdx][i] - wfStartValue);
      }
      sAvg /= measSamples;
      CHECK_CLOSE(average, sAvg, guardband);
    }
  }

  delayMgr.Wait(0.15);
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );
  VI.DeleteWaveform("RampWaveform");
  //  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  //  VI.Disconnect(pins);

  /*------------------- Triangle Waveform -------------------- */
  //  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  //  VI.Gate( pins, VI_GATE_ON );

  measDelay    = 800e-6;
  measVRange   = 6.0;
  wfSamples    = 6000;
  wfSampleRate = 30000.0;
  wfStartValue = -2.4;
  wfStopValue  = 2.4;
  wfLoopCount = 2;
  measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
  average = fabs(wfStopValue - wfStartValue) / 2;
  guardband = 0.1 * average;

  VI.ClearMeasurements( pins );

  VI.SetMeasureSamples( pins, measSamples );
  VI.SetMeasureDelay  ( pins, measDelay );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureVRange ( pins, measVRange );

  VI.DefineTriangleWaveform ("TriangleWaveform", pins, wfStartValue, wfStopValue, wfSamples, VI_FORCE_V);
  VI.SetWaveformRange("TriangleWaveform", measVRange);
  VI.SetWaveformSampleRate( "TriangleWaveform", wfSampleRate );
  VI.SetWaveformLoopCount("TriangleWaveform", wfLoopCount);
  VI.LoadWaveform("TriangleWaveform");

  CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
  CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
  CHECK_EQUAL(wfSamples, VI.GetWaveformSamples("TriangleWaveform"));
  CHECK_CLOSE(measVRange, VI.GetWaveformRange("TriangleWaveform", pins), 1e-9);
  CHECK_CLOSE(wfSampleRate, VI.GetWaveformSampleRate("TriangleWaveform", pins), 1e-9);
  CHECK_EQUAL(wfLoopCount, VI.GetWaveformLoopCount("TriangleWaveform"));
  CHECK_CLOSE(wfStartValue, VI.GetTriangleWaveformStartLevel("TriangleWaveform"), 1e-9);
  CHECK_CLOSE(wfStopValue, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"), 1e-9);

  VI.SelectWaveform("TriangleWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  FloatM2D  result2;
//  VI.MeasureVSamples( pins, result2, average);
  VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  VI.ReadMeasureSamples(pins, result2, average + wfStartValue);

  for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
  {
    for (int pIdx=0; pIdx<pinCount; pIdx++)
    {
      double sAvg = 0;
      for (int i=0; i<measSamples; i++)
      {
        sAvg += fabs(result2[*siter][pIdx][i] - wfStartValue);
      }
      sAvg /= measSamples;
      CHECK_CLOSE(average, sAvg, guardband);
    }
  }

  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );
  VI.DeleteWaveform("TriangleWaveform");
//  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
//  VI.Disconnect(pins);

  /*------------------- Arbitrary Waveform -------------------- */
  measDelay    = 400e-6;
  measVRange   = 6.0;
  wfSamples    = 4500;
  wfSampleRate = 30000.0;
  wfLoopCount = 2;
  measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);

  VI.ClearMeasurements( pins );

  VI.SetMeasureSamples( pins, measSamples );
  VI.SetMeasureDelay  ( pins, measDelay );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureVRange ( pins, measVRange );

//  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
//  VI.Gate( pins, VI_GATE_ON );

  VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
  VI.SetWaveformRange( "MyArbWave", measVRange );
  VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
  VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

  FloatS1D dataS1D(wfSamples);
  RWFloatS1DIter dataS1DItr(dataS1D.Begin());
  double dOffset = 0.0;
  double dAmpl = 4.0;
  double dStep = dAmpl/(wfSamples/3);
  for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
    if( ii < wfSamples/3 ) {
      (*dataS1DItr) = dOffset + ii*dStep ;
    }
    else if( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) {
      (*dataS1DItr) = dOffset + dAmpl;
    }
    else {
      (*dataS1DItr) = dOffset + dAmpl - (ii - wfSamples/3 - 1)*dStep;
    }
  }

  average = 2 * dAmpl / 3;
  guardband = 0.1 * average;

  FloatM1D dataM1D(dataS1D);
  VI.LoadWaveform( "MyArbWave", dataM1D);

  CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("MyArbWave"));
  CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("MyArbWave"));
  CHECK_EQUAL(wfSamples, VI.GetWaveformSamples("MyArbWave"));
  CHECK_CLOSE(measVRange, VI.GetWaveformRange("MyArbWave", pins), 1e-9);
  CHECK_CLOSE(wfSampleRate, VI.GetWaveformSampleRate("MyArbWave", pins), 1e-9);
  CHECK_EQUAL(wfLoopCount, VI.GetWaveformLoopCount("MyArbWave"));

  VI.SelectWaveform("MyArbWave", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins );
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  FloatM2D  result3;
  VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  VI.ReadMeasureSamples(pins, result3, average);
//  VI.MeasureVSamples( pins, result2, average);

  for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
  {
    for (int pIdx=0; pIdx<pinCount; pIdx++)
    {
      double sAvg = 0;
      for (int i=0; i<measSamples; i++)
      {
        sAvg += fabs(result3[*siter][pIdx][i] - dOffset);
      }
      sAvg /= measSamples;
      CHECK_CLOSE(average, sAvg, guardband);
    }
  }
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );
//  VI.DeleteWaveform("MyArbWave");
  VI.DeleteAllWaveforms();

  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
  
  // SPR170870 Verify the increment boundary of ramp waveform using STEP_TRIGGER and START_TRIGGER, which shall not report error.    
  struct RampStepTriggerTest
  {
      VI_FORCE_TYPE forceType;
      double clamp;
      double range;
      unsigned int samples;
      double startLevel;
      double stopLevel;
      VI_TRIGGER_TYPE triggerType;
  };
  
  RampStepTriggerTest tests[] = {
    // ForceType    Clamp   Range    Samples     StartLevel      StopLevel      TriggerType         
    {  VI_FORCE_V,  0.1,    2.0,     16,         1.0,            1.29,          VI_TRIGGER_START,},
    {  VI_FORCE_V,  0.1,    6.0,     16,         1.0,            1.79,          VI_TRIGGER_START,},
    {  VI_FORCE_V,  0.1,    20.0,    16,         1.0,            3.6,           VI_TRIGGER_START,},
    {  VI_FORCE_V,  0.1,    60.0,    16,         1.0,            8.9,           VI_TRIGGER_START,},
    {  VI_FORCE_I,  2,      300e-9,  16,         100e-9,         150e-9,        VI_TRIGGER_START,},
    {  VI_FORCE_I,  2,      3e-6,    16,         100e-9,         600e-9,        VI_TRIGGER_START,},
    {  VI_FORCE_I,  6,      300e-6,  16,         100e-6,         150e-6,        VI_TRIGGER_START,},
    {  VI_FORCE_I,  20,     3e-3,    16,         1e-3,           1.5e-3,        VI_TRIGGER_START,},
    {  VI_FORCE_I,  60,     30e-3,   16,         10e-3,          15e-3,         VI_TRIGGER_START,},
    {  VI_FORCE_I,  6,      100e-3,  16,         30e-3,          80e-3,         VI_TRIGGER_START,},
    {  VI_FORCE_I,  2,      300e-3,  16,         100e-3,         150e-3,        VI_TRIGGER_START,},
    {  VI_FORCE_V,  0.1,    2.0,     16,         1.0,            1.25,          VI_TRIGGER_STEP, },
    {  VI_FORCE_V,  0.1,    6.0,     16,         1.0,            1.76,          VI_TRIGGER_STEP, },
    {  VI_FORCE_V,  0.1,    20.0,    16,         1.0,            3.39,          VI_TRIGGER_STEP, },
    {  VI_FORCE_V,  0.1,    60.0,    16,         1.0,            8.6,           VI_TRIGGER_STEP, },
    {  VI_FORCE_I,  2,      300e-9,  16,         100e-9,         136e-9,        VI_TRIGGER_STEP, },
    {  VI_FORCE_I,  2,      3e-6,    16,         100e-9,         430e-9,        VI_TRIGGER_STEP, },
    {  VI_FORCE_I,  6,      300e-6,  16,         100e-6,         136e-6,        VI_TRIGGER_STEP, },
    {  VI_FORCE_I,  20,     3e-3,    16,         1e-3,           1.36e-3,       VI_TRIGGER_STEP, },
    {  VI_FORCE_I,  60,     30e-3,   16,         10e-3,          13.6e-3,       VI_TRIGGER_STEP, },
    {  VI_FORCE_I,  6,      100e-3,  16,         30e-3,          66e-3,         VI_TRIGGER_STEP, },
    {  VI_FORCE_I,  2,      300e-3,  16,         100e-3,         136e-3,        VI_TRIGGER_STEP, },
  };

  StringS const waveformName("RampWaveform");
  PinML testPins("pin1+pin4");

  for (int i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
      VI_TRIGGER_TYPE trigType = tests[i].triggerType;
      VI.SetMeasureIRange(testPins, 0.1);
      VI.Force(testPins, tests[i].forceType, 0.0, tests[i].range, tests[i].clamp);

      // Connect sync triggers
      SYS.ConnectSyncRef("sysTrigOut12", "Sync1");
      VI.ConnectSourceTrigger(testPins, trigType, "Sync1");

      double const startLevel(tests[i].startLevel);
      double const stopLevel(tests[i].stopLevel);
      double const waveformRange(tests[i].range);
      double const waveformSampleRate(1000.0);

      VI.DefineRampWaveform(waveformName, testPins, startLevel, stopLevel, tests[i].samples, tests[i].forceType);
      VI.SetWaveformRange(waveformName, waveformRange);
      VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
      VI.SetWaveformLoopCount(waveformName, 1);
      VI.LoadWaveform(waveformName);
      VI.SelectWaveform(waveformName, testPins);
      VI.PrepareWaveform();
      VI.DeleteWaveform(waveformName);
  }
  // SPR170870 End

  // restore pins back to their defaults
  VI.Force(pins, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE, VI1_DEFAULT_MV_RANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP, UTL_VOID);
  VI.ForceV(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetMeasureIRange(pins, VI1_DEFAULT_MI_RANGE);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetDefaultBandwidth( pins );
}
#endif

#ifdef TEST_WaveformsI
TEST(WaveformsI)
{
  // run on tester
  if (isSim()) {
    TestHeader("Skipping WaveformsI");
    return;
  } else {
    TestHeader("WaveformsI");
  }

  PinM pins("pin3");

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-8  );
  VI.ForceV( pins, 2.0, 6.0 );
  VI.ForceI( pins, 0.0, 3.0e-3 );
  VI.SetClampsV(pins, 6.0, -6.0);
  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  VI.Gate( pins, VI_GATE_ON );

  unsigned int measSamples;
  double       measDelay;
  double       measIRange;
  double       wfAmplitude;
  double       wfOffset;
  double       wfFrequency;
  unsigned int wfSamples;
  double       wfStartValue;
  double       wfStopValue;
  double       wfSampleRate;
  double       average;
  double       guardband = 0.1;

  VI.Force(pins, VI_FORCE_I, 0.0, 3.0e-3, 6.0);
  delayMgr.Wait(0.005);
  VI.Force(pins, VI_FORCE_I, -1.0e-3, 3.0e-3, 6.0);
  delayMgr.Wait(0.005);
  VI.Force(pins, VI_FORCE_I, 0.0, 3.0e-3, 6.0);
  delayMgr.Wait(0.005);

  double sAvg = 0;

/*------------------- Sine Waveform -------------------- */

  measIRange  = 3.0e-3;
  wfAmplitude = 0.5e-3;
  wfOffset    = 0.5e-3;
  wfFrequency = 200.0;
  wfSamples   = 128;
  measSamples = 10*wfSamples;
  measDelay   = (1/wfFrequency)/wfSamples;

  VI.ClearMeasurements( pins );

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetMeasureSamples( pins, measSamples );
  VI.SetMeasureDelay  ( pins, measDelay );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange ( pins, measIRange );

  VI.DefineSineWaveform ( "SineWaveform",
      pins,              // PinML structure
      wfAmplitude,     // voltage or current sine wave amplitude
      wfOffset,        // voltage or current sine wave offset
      wfFrequency,          // Sine wave frequency in Hz
      0.0,         // Sine wave phase in radians
      wfSamples,        // number of samples in the waveform
      VI_FORCE_I );
  VI.SetWaveformRange("SineWaveform", measIRange);
  VI.SetWaveformLoopCount("SineWaveform", 0);
  VI.LoadWaveform("SineWaveform");

  CHECK_EQUAL(VI_FORCE_I, VI.GetWaveformForceType("SineWaveform"));

  VI.SelectWaveform("SineWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  average = wfOffset;
  guardband = 0.1 * average;

  FloatM1D  result;
  VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
  VI.ReadMeasureSamples(pins, result, wfOffset);

  // check for 5K Ohms resistor load, connected to SITE_1
  sAvg = 0;
  for (int i=0; i<measSamples; i++)
  {
    sAvg += fabs(result[SITE_1][i]);
  }
  sAvg /= measSamples;
  CHECK_CLOSE(average, sAvg, guardband);

//  FloatM2D  result3;
//  VI.MeasureVSamples( pinOdd, result3, simVal);

  delayMgr.Wait(0.005);
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );
  VI.DeleteWaveform("SineWaveform");

  //  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  //  VI.Disconnect(pins);

  /*------------------- Ramp Waveform -------------------- */
  //  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  //  VI.Gate( pins, VI_GATE_ON );

  measDelay    = 80e-6;
  measIRange  = 3.0e-3;
  wfSamples    = 50;
  wfStartValue = 0.0e-3;
  wfStopValue  = +2.0e-3;  // actualy +1.0e-3
  wfSampleRate = 2000.0;
  measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
  average = fabs(wfStopValue - wfStartValue) / 2 / 2;
  guardband = 0.1 * average;
//    double slewRate = (wfStopValue - wfStartValue) * wfSampleRate / wfSamples;

  VI.ClearMeasurements( pins );

  VI.SetMeasureSamples( pins, measSamples );
  VI.SetMeasureDelay  ( pins, measDelay );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange ( pins, measIRange );

  VI.DefineRampWaveform ("RampWaveform", pins, wfStartValue, wfStopValue, wfSamples, VI_FORCE_I);
  VI.SetWaveformRange("RampWaveform", measIRange);
  VI.SetWaveformSampleRate("RampWaveform", wfSampleRate);
  VI.SetWaveformLoopCount("RampWaveform", 2);
  VI.LoadWaveform("RampWaveform");
  VI.SelectWaveform("RampWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  FloatM1D  result1;
  VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
  VI.ReadMeasureSamples(pins, result1, average + wfStartValue);

  sAvg = 0;
  for (int i=0; i<measSamples; i++)
  {
    sAvg += fabs(result1[SITE_1][i] - wfStartValue);
  }
  sAvg /= measSamples;
  CHECK_CLOSE(average, sAvg, guardband);

  delayMgr.Wait(0.15);
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );
  VI.DeleteWaveform("RampWaveform");
  //  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  //  VI.Disconnect(pins);

  /*------------------- Triangle Waveform -------------------- */
  //  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  //  VI.Gate( pins, VI_GATE_ON );

  measDelay    = 40e-6;
  measIRange  = 3.0e-3;
  wfSamples    = 20;
  wfSampleRate = 2000.0;
  wfStartValue = 0.0e-3;
  wfStopValue  = +2.0e-3;  // actually +1.0-e-3
  measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
  average = fabs(wfStopValue - wfStartValue) / 2 / 2;
  guardband = 0.1 * average;

  VI.ClearMeasurements( pins );

  VI.SetMeasureSamples( pins, measSamples );
  VI.SetMeasureDelay  ( pins, measDelay );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange ( pins, measIRange );

  VI.DefineTriangleWaveform ("TriangleWaveform", pins, wfStartValue, wfStopValue, wfSamples, VI_FORCE_I);
  VI.SetWaveformRange("TriangleWaveform", measIRange);
  VI.SetWaveformSampleRate( "TriangleWaveform", wfSampleRate );
  VI.SetWaveformLoopCount("TriangleWaveform", 2);
  VI.LoadWaveform("TriangleWaveform");
  VI.SelectWaveform("TriangleWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  FloatM1D  result2;
  VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
  VI.ReadMeasureSamples(pins, result2, average + wfStartValue);

  sAvg = 0;
  for (int i=0; i<measSamples; i++)
  {
    sAvg += fabs(result2[SITE_1][i] - wfStartValue);
  }
  sAvg /= measSamples;
  CHECK_CLOSE(average, sAvg, guardband);

  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );
  VI.DeleteWaveform("TriangleWaveform");
//  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
//  VI.Disconnect(pins);

  /*------------------- Arbitrary Waveform -------------------- */
  measDelay    = 40e-6;
  measIRange  = 3.0e-3;
  wfSamples    = 30;
  wfSampleRate = 2000.0;
  measDelay    = (1/wfSampleRate);
  measSamples  = 10*wfSamples;

  VI.ClearMeasurements( pins );

  VI.SetMeasureSamples( pins, measSamples );
  VI.SetMeasureDelay  ( pins, measDelay );
  VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange ( pins, measIRange );

//  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
//  VI.Gate( pins, VI_GATE_ON );

  VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_I );
  VI.SetWaveformRange( "MyArbWave", measIRange );
  VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
  VI.SetWaveformLoopCount( "MyArbWave", 0 );

  FloatS1D dataS1D(wfSamples);
  RWFloatS1DIter dataS1DItr(dataS1D.Begin());
  double dOffset = 0.0;
  for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
    if( ii < 10 ) {
      (*dataS1DItr) = dOffset + ii * 1.0e-4 ;
    }
    else if( (ii >= 10)  && (ii < 20 ) ) {
      (*dataS1DItr) = dOffset + 1.0e-3;
    }
    else {
      (*dataS1DItr) = dOffset + 1.0e-3 + (ii - 19) * 1.0e-4;
    }
  }

  average = MATH.Average(dataS1D) / 2.0;
  guardband = 0.1 * average;

  FloatM1D dataM1D(dataS1D);
  VI.LoadWaveform( "MyArbWave", dataM1D);
  VI.SelectWaveform("MyArbWave", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins );
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  FloatM1D  result3;
  VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
  VI.ReadMeasureSamples(pins, result3, average);

  sAvg = 0;
  for (int i=0; i<measSamples; i++)
  {
    sAvg += fabs(result3[SITE_1][i]);
  }
  sAvg /= measSamples;
  CHECK_CLOSE(average, sAvg, guardband);
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );
//  VI.DeleteWaveform("MyArbWave");
  VI.DeleteAllWaveforms();

  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);

  // restore pins back to their defaults
  VI.Force(pins, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE, VI1_DEFAULT_MV_RANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP, UTL_VOID);
  VI.ForceV(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetMeasureIRange(pins, VI1_DEFAULT_MI_RANGE);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetDefaultBandwidth( pins );
}
#endif

#ifdef TEST_WaveformsIgang
TEST(WaveformsIgang)
{
    // run on simulator and tester
    TestHeader("WaveformsIgang");

    //-----------------------------
    // Test constants
    //-----------------------------
    PinM  ungangedPin("pin4");
    PinM  gangedPin  ("pin5"); // SITE_1 = VI_1 = 50 ohms. Ignore SITE_2 = VI_9 500 ohms not ganged
    PinML allPins(ungangedPin + gangedPin);

    unsigned int wfLoopCount(0);
    unsigned int wfSamples(100);
    double wfSampleRate(2000.0);

    unsigned int measSamples(1000);
    double measDelay = 1.0/wfSampleRate;
    double forceVRange(6.0);
    double forceIRange(600.0e-3);
    double measIRange(forceIRange);
    double measVRange(forceVRange);

    StringS wfName_unganged("ungangedRampWf");
    enum { Ramp, Triangle, Sine, Arb, numWfTypes };
    StringS wfName_ganged[numWfTypes] = { "gangedRampWf", "gangedTriangleWf", "gangedSineWf", "gangedArbWf" };

    //-----------------------------
    // Test shared variables
    //-----------------------------

    // Levels
    double wfAmplitude;  // must be within forceIRange
    double wfOffset;     // Amplitude+Offset must be within forceIRange
    double wfStartValue; // must be within forceIRange
    double wfPeakValue;  // must be within forceIRange
    double wfStopValue;  // must be within forceIRange
    FloatM1D arbWfDataM1D;

    // Timing
    double wfFrequency;

    // Measurements
    double simVal(0);
    FloatM2D gangedResultM2D, ungangedResultM2D;

    //-----------------------------
    // Test setup
    //-----------------------------

    VI.SetMeasureMethod ( MEASURE_PARALLEL);
    VI.SetMeasureSamples( allPins, measSamples );
    VI.SetMeasureFilter ( allPins, VI_FILTER_LOW_PASS, 5000.0 );
    VI.SetMeasureDelay  ( allPins, measDelay );

    VI.SetMeasureVRange ( ungangedPin, measVRange );
    VI.SetMeasureIRange ( gangedPin,   measIRange ); // Measure ranges set by VI.SetMeasureIRange are ignored in FI mode in order to prevent glitches in the forced current.

    VI.Gate   (allPins, VI_GATE_OFF_LOZ);
    VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate   (allPins, VI_GATE_ON);

    //-----------------------------
    // Test execution
    //-----------------------------

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(SITE_1);

    // Setup a FV waveform on the unganged pin and then check each type of FI waveform can be setup on the ganged pin
    // User must set a range (6V) that the waveform fab(max(StartLevel, StopLevel)) (3V) will exactly be promoted to (6V)
    VI.Force(ungangedPin, VI_FORCE_V, 0.0, forceVRange, 0.2); // calls PRforceIrange->SetCache(0.3)
    TIME.Wait(0.002);

    VI.DefineRampWaveform   (wfName_unganged, ungangedPin, 2.0, 3.0, wfSamples, VI_FORCE_V);
    VI.SetWaveformRange     (wfName_unganged, forceVRange);
    VI.SetWaveformSampleRate(wfName_unganged, wfSampleRate);
    VI.SetWaveformLoopCount (wfName_unganged, wfLoopCount);
    VI.LoadWaveform         (wfName_unganged);
    VI.SelectWaveform       (wfName_unganged, ungangedPin);

    // Check ability to setup each type of waveform on the ganged pin
    VI.ForceI( gangedPin, 0, forceIRange );
    TIME.Wait(0.002);

    // Maximum power to 50 ohm load = I^2*R = VI
    // The V ranges are 2, 6, 20, and 60
    //
    // The current limit for 0 to 20V is 300 mA per channel == 600mA for ganged channels
    // With a 20V limit and 50 ohm load, max current = 20V/50 = 400mA which is less than the 600mA limit
    // The measurement is "voltage limited" to 20V
    // 400mA^2 * 50 = 8 watts <-- use this one for this test
    //
    // The current limit for 20V to 60V is 100 mA per channel == 200mA for ganged channels
    // With a 60v limit with 50 ohms, max current = 60V/50 = 1.2A which exceeds the 200mA limit
    // The measurement is "current limited" at 200mA
    // 200mA^2 * 50 = 2 watts <- don't use this one

    // FIXME why do ramp and arbitrary require negative values and sine and triangle require positive values?

    for ( int i(0); i < numWfTypes; ++i ) {
        if( i == Ramp) {

//             wfStopValue  = -601e-3; // Warning: Waveform data is out of the user provided range  0.601

//             wfStartValue = -200e-3; // measured 100mA = -1*requesteed/2 
//             wfStopValue  = -300e-3; // measured 150mA = -1*requesteed/2 with 20 ramps instead of 10

//             wfStartValue = 0;       // measured 0
//             wfStopValue  = -300e-3; // measured 150 with 20 ramps instead of 10

//             wfStartValue = -100e-3; // measured 50
//             wfStopValue  = -200e-3; // measured 100 with 20 ramps instead of 10

//             wfStartValue = -200e-3; // measured 100
//             wfStopValue  = -100e-3; // measured 50  with 20 ramps instead of 10

//             wfStartValue = 0;       // measured 10mA
//             wfStopValue  = +600e-3; // measured 10mA no ramps

            wfStartValue = 0;       // measured 0
            wfStopValue  = -600e-3; // measured 300mA = -1*requesteed/2 with 20 ramps instead of 10

            VI.DefineRampWaveform (wfName_ganged[i], gangedPin, wfStartValue, wfStopValue, wfSamples, VI_FORCE_I);
        }
        else if(i == Triangle) {

//             wfPeakValue  = 601e-3; // Warning: Waveform data is out of the user provided range Value: 0.601

//             wfStartValue = 300e-3; // measured 300
//             wfPeakValue  = 600e-3; // measured just above 0

//             wfStartValue = 305e-3; // measured 300 with spike to 0
//             wfPeakValue  = 600e-3; // measured just above 0

            wfStartValue = 306e-3; // measured 306 without spike
            wfPeakValue  = 600e-3; // measured just above 0

            VI.DefineTriangleWaveform (wfName_ganged[i], gangedPin, wfStartValue, wfPeakValue, wfSamples, VI_FORCE_I);
        }
        else if(i == Sine) {

//             wfAmplitude = 401e-3;
//             wfOffset    = 200e-3; // Warning: Waveform data is out of the user provided range Site: 1 Value: 0.601

//             wfAmplitude = 200e-3; // measure 50 to 405 flat top
//             wfOffset    = 250e-3; 

//             wfAmplitude = 200e-3; // measure 0 to 350 flat bottom
//             wfOffset    = 150e-3; 

            wfAmplitude = 200e-3;
            wfOffset    = 200e-3; // measures 0 to 400

            double wfFrequency = 20.0;
            double wfPhaseRadians = 0.15;
            VI.DefineSineWaveform(wfName_ganged[i], gangedPin, wfAmplitude, wfOffset, wfFrequency,wfPhaseRadians, wfSamples, VI_FORCE_I );
        }
        else if(i == Arb) {
            FloatS1D dataS1D(wfSamples);
            RWFloatS1DIter dataS1DItr(dataS1D.Begin());

            int ii(0);
            for( ; ii < 20; ++ii, ++dataS1DItr)
                (*dataS1DItr) = -5e-3; // -5e-3 measures +5mA, any positive value measures 0mA

            for( ; ii < 40; ++ii, ++dataS1DItr)
                (*dataS1DItr) = -100e-3;

            for( ; ii < 60; ++ii, ++dataS1DItr)
                (*dataS1DItr) = -200e-3;

            for( ; ii < 80; ++ii, ++dataS1DItr)
                (*dataS1DItr) = -250e-3;

            for( ; ii < 100; ++ii, ++dataS1DItr)
                (*dataS1DItr) = -305e-3; 

            // -305e-3 measures +305mA, 
            // -306e-3 measures 0mA, 
            // -601e-3 Warning: Waveform data is out of the user provided range Site: 1 Value: 0.601

            arbWfDataM1D = dataS1D;
            VI.DefineWaveform( wfName_ganged[i], gangedPin, VI_FORCE_I );
        }

        if ( isDebug() )
            std::cout << " > Begin Wf setup : " << wfName_ganged[i] << std::endl;
        VI.SetWaveformRange     (wfName_ganged[i], forceIRange );
        VI.SetWaveformSampleRate(wfName_ganged[i], wfSampleRate);
        VI.SetWaveformLoopCount (wfName_ganged[i], wfLoopCount);
        if ( Arb == i )
            VI.LoadWaveform( wfName_ganged[i], arbWfDataM1D);
        else
            VI.LoadWaveform( wfName_ganged[i] );
        VI.SelectWaveform( wfName_ganged[i], gangedPin );
        if ( isDebug() )
            std::cout << " > End Wf setup" << std::endl;

        VI.PrepareWaveform();
        VI.StartWaveform(allPins);

        // Capture waveform
        VI.ClearMeasurements( allPins );
        VI.StartMeasure (gangedPin,   VI_MEASURE_I, VI_MEASURE_SAMPLES);
        VI.StartMeasure (ungangedPin, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        VI.ReadMeasureSamples(ungangedPin, ungangedResultM2D, simVal);
        VI.ReadMeasureSamples(gangedPin,   gangedResultM2D,   simVal);

        // FIXME 
        // Once the waveform behavior is corrected then add CHECKs

#if 0 
        // Debug code
        std::stringstream wfName_unganged_dump;
        wfName_unganged_dump << wfName_unganged << "_" << i;
        DumpCaptureM2D(StringS(wfName_unganged_dump.str().c_str()), ungangedResultM2D);
        DumpCaptureM2D(wfName_ganged[i], gangedResultM2D);
#endif

        VI.StopWaveform(allPins);
        VI.DeleteWaveform(wfName_ganged[i]);
    }

    //-----------------------------
    // Test cleanup
    //-----------------------------
    RunTime.SetActiveSites(savedSites);

    VI.Gate(allPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(allPins);
    VI.DeleteAllWaveforms();

  // restore pins back to their defaults
  VI.ForceI(gangedPin, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_GANGED_IRANGE);
  VI.SetMeasureIRange(gangedPin, VI1_DEFAULT_GANGED_MI_RANGE);
  VI.Force(ungangedPin, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureVRange(ungangedPin, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(allPins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (allPins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (allPins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
}
#endif

#ifdef TEST_FVMVTriggerStep
TEST(FVMVTriggerStep) 
{
  // run both on simulator and tester
  TestHeader("FVMVTriggerStep");

  // This test is based on /vobs/idrivers/vi/vi16/unit_test/VI16HUTLib.cpp
  // This test runs DISCONNECTED.
  // This test should have no settling delays, i.e should rely on the built-in
  // delay. It varies the current ranges because the posted delays depend on that.  
  PinML pin1("pin1");
  PinML trigpin("sysTrigOut12");

  double  fstart     = 1.0 V;
  double  fincr      = 0.5 V;
  double  fstop      = 12.0 V;
  double  ffinal     = fstop;
  int    numSamples   = (ceil)((fstop - fstart) / fincr);

  VI.SetBandwidthV(pin1, VI_COMP_MIN_OVERSHOOT, 0);
  VI.SetMeasureFilter ( pin1, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange(pin1, 5 mA);
  VI.SetMeasureVRange(pin1, 20 V);
  VI.SetMeasureDelay(pin1, 5.04 usec);
  VI.SetMeasureSamples(pin1, numSamples);
  VI.SetClampsI(pin1, 5 mA);
  VI.ForceV (pin1, 0 V);
  VI.Connect(pin1, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Disconnect (pin1);
  VI.Gate(pin1, VI_GATE_ON);

  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  StringS         syncRefName   ("Sync1");
  SYS.ConnectSyncRef( trigpin, syncRefName );
  VI.ConnectMeasureTrigger( pin1,   VI_TRIGGER_STEP,  syncRefName );    //  Must be done prior to recording sequence

  VI.ClearMeasurements(pin1);
  Sites saved_sites = ActiveSites;
  double fv;
  VI.StartMeasure (pin1, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  for (fv = fstart; fv < fstop; fv += fincr)
  {
    for (int piter = 0; piter < pin1.GetNumPins(); ++piter)
    {
      for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
      {
        RunTime.SetActiveSites (*siter);
        VI.ForceV(pin1[piter], fv, fstop);        //  force range must be the largest value used in sequence
        TIME.Wait(1.0 msec);
        SYS.GenerateTrigger( trigpin[piter] );
        // Wait for the ADC:
        TIME.Wait(1.0 msec);
      }
    }
    ffinal = fv;
  }
  RunTime.SetActiveSites (saved_sites);

  // Check the cache
  FloatM1D force = VI.GetForceV (pin1);
  force = VI.GetForceV (pin1);
  CHECK_EQUAL(ffinal, force);
  CHECK_EQUAL( 20 V, VI.GetMeasureVRange( pin1 ) );
  CHECK_EQUAL( -5 mA, VI.GetClampImin( pin1 ) );
  CHECK_EQUAL( 5 mA, VI.GetClampImax( pin1 ) );

  // Read and test the measurements:
  UnsignedM1D  count;
  VI.ReadMeasureCount  (pin1, count, numSamples);
  CHECK_EQUAL (numSamples, count );
  FloatM2D measres(pin1.GetNumPins());
  VI.ReadMeasureSamples (pin1, measres, FloatM(UTL_VOID));
  if (!isSim()) {
    fv = fstart;
    for (int sample = 0; sample < numSamples; ++sample, fv += fincr) {
      if (isDebug()) {
        IO.Print (IO.Stdout, "\t %2d  : force %6.3fV : %9.6fV\n", (IntS)(sample + 1), (FloatS)fv, measres[ 0 ][ sample ]);
      }
      CHECK_CLOSE( fv, measres[ 0 ][ sample ], fv * 0.05 );
    }
  }

  // Clean up:
  VI.ForceV (pin1, 0 V);
  VI.Gate (pin1, VI_GATE_OFF_LOZ);
  VI.DisconnectMeasureTrigger( pin1, VI_TRIGGER_STEP );
  SYS.DisconnectSyncRef( trigpin );

  // restore pins back to their defaults
  VI.Force(pin1, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureVRange(pin1, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(pin1, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pin1, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pin1, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetDefaultBandwidth( pin1 );
}
#endif

#ifdef TEST_FVMVAverageTriggerStep
TEST(FVMVAverageTriggerStep)
{
    // run on tester
  if ( LtxSoftwareUnitTest || isSim()) {
    TestHeader("Skipping FVMVAverageTriggerStep");
    return;
  } else {
    TestHeader("FVMVAverageTriggerStep");
  }

    // This test is based on /vobs/idrivers/vi/vi16/unit_test/VI16HUTLib.cpp
    // This test runs DISCONNECTED.
    // This test should have no settling delays, i.e should rely on the built-in
    // delay. It varies the current ranges because the posted delays depend on that.
    PinML pin1("pin1");
    PinML trigpin("sysTrigOut12");

    double  fstart      = 4.0 V;
    double  fincr       = 0.5 V;
    double  fstop       = 12.0 V;
    double  ffinal      = fstop;
    int     numSamples  = (ceil)((fstop - fstart) / fincr);

    VI.SetBandwidthV(pin1, VI_COMP_MIN_OVERSHOOT, 0);
    VI.SetMeasureFilter ( pin1, VI_FILTER_LOW_PASS, 5000.0 );
    VI.SetMeasureIRange(pin1, 5 mA);
    VI.SetMeasureVRange(pin1, 20 V);
    VI.SetMeasureDelay(pin1, 5.04 usec);
    VI.SetMeasureSamples(pin1, numSamples);
    VI.SetClampsI(pin1, 5 mA);
    VI.ForceV (pin1, 0 V);
    VI.Connect(pin1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect (pin1);
    VI.Gate(pin1, VI_GATE_ON);

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    StringS         syncRefName   ("Sync1");
    SYS.ConnectSyncRef( trigpin, syncRefName );
    VI.ConnectMeasureTrigger( pin1,   VI_TRIGGER_STEP,  syncRefName );      //  Must be done prior to recording sequence

    VI.ClearMeasurements(pin1);
    Sites saved_sites = ActiveSites;
    double fv;
    VI.StartMeasure (pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    for (fv = fstart; fv < fstop; fv += fincr)
    {
        for (int piter = 0; piter < pin1.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ForceV(pin1[piter], fv, fstop);              //  force range must be the largest value used in sequence
                TIME.Wait(1.0 msec);
                SYS.GenerateTrigger( trigpin[piter] );
                // Wait for the ADC:
                TIME.Wait(1.0 msec);
            }
        }
        ffinal = fv;
    }
    RunTime.SetActiveSites (saved_sites);

    // Check the cache
    FloatM1D force = VI.GetForceV (pin1);
    force = VI.GetForceV (pin1);
    CHECK_EQUAL(ffinal, force);
    CHECK_EQUAL( 20 V, VI.GetMeasureVRange( pin1 ) );
    CHECK_EQUAL( -5 mA, VI.GetClampImin( pin1 ) );
    CHECK_EQUAL( 5 mA, VI.GetClampImax( pin1 ) );

    // Read and test the measurements:
    UnsignedM1D count;
    VI.ReadMeasureCount  (pin1, count, numSamples);
    CHECK_EQUAL (numSamples, count );
    FloatM1D measres(pin1.GetNumPins());
    VI.ReadMeasureAverage (pin1, measres, fv);
    fv = (fstart + ffinal) / 2;
    CHECK_CLOSE(fv, measres[0], fv * 0.05);

    // Clean up:
    VI.ForceV (pin1, 0 V);
    VI.Gate (pin1, VI_GATE_OFF_LOZ);
    VI.DisconnectMeasureTrigger( pin1, VI_TRIGGER_STEP );
    SYS.DisconnectSyncRef( trigpin );

  // restore pins back to their defaults
  VI.Force(pin1, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureVRange(pin1, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(pin1, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pin1, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pin1, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetDefaultBandwidth( pin1 );
}
#endif

#ifdef TEST_FVMVSequence_01
TEST(FVMVSequence_01) 
{
  // run on tester
  // SEQ only supported on Phoenix
  if ( LtxSoftwareUnitTest || isSim() ) {
      TestHeader("Skipping FVMVSequence_01");
      return;
  } else {
      TestHeader("FVMVSequence_01");
  }

  // This test is based on /vobs/idrivers/vi/vi16/unit_test/VI16HUTLib.cpp
  // This test runs DISCONNECTED.
  // This test should have no settling delays, i.e should rely on the built-in
  // delay. It varies the current ranges because the posted delays depend on that.  
  PinML pin1("pin1");
  PinML trigpin("sysTrigOut12");

  double  fstart     = 1.5 V;
  double  fincr      = 0.5 V;
  double  fstop      = 12.0 V;
  double  ffinal     = fstop;
  int    numSamples   = (ceil)((fstop - fstart) / fincr);

  VI.SetBandwidthV(pin1, VI_COMP_MIN_OVERSHOOT, 0);
  VI.SetMeasureFilter ( pin1, VI_FILTER_LOW_PASS, 5000.0 );
  VI.SetMeasureIRange(pin1, 5 mA);
  VI.SetMeasureVRange(pin1, 6 V);
  VI.SetMeasureDelay(pin1, 5.04 usec);
  VI.SetMeasureSamples(pin1, 1);
  VI.SetClampsI(pin1, 1 mA);
  VI.Gate(pin1, VI_GATE_OFF_LOZ);
  VI.ForceV (pin1, 0 V);
  VI.Connect(pin1, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Disconnect (pin1);

  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());
  StringS         syncRefName   ("Sync1");
  SYS.ConnectSyncRef( trigpin, syncRefName );
  VI.ConnectMeasureTrigger( pin1,   VI_TRIGGER_STEP,  syncRefName );    //  Must be done prior to recording sequence

  VI.ClearMeasurements(pin1);  
  Sites saved_sites = ActiveSites; 
  SEQ.SetTimeout(0.5);
  SEQ.BeginRecording ("Ramp");

  VI.SetMeasureVRange(pin1, 20.0);
  VI.SetMeasureSamples(pin1, numSamples);
  VI.SetClampsI(pin1, 5 mA);
  VI.Gate(pin1, VI_GATE_ON);
  double fv;
  VI.StartMeasure (pin1, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  for (fv = fstart; fv < fstop; fv += fincr)
  {
    for (int piter = 0; piter < pin1.GetNumPins(); ++piter)
    {
      for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
      {
        RunTime.SetActiveSites (*siter);
        VI.ForceV(pin1[piter], fv, fstop);        //  force range must be the largest value used in sequence
        SEQ.Wait(1.0 msec);
        SYS.GenerateTrigger( trigpin[piter] );
        // Wait for the ADC:
        SEQ.Wait(1.0 msec); 
      }
    }
    ffinal = fv;
  }
  RunTime.SetActiveSites (saved_sites);  
  VI.Gate(pin1, VI_GATE_OFF_LOZ);
  SEQ.EndRecording();

  // Check the cache before the execution:
  FloatM1D force = VI.GetForceV (pin1);
  CHECK_CLOSE( 0 V,   force, 1e-4);
  CHECK_EQUAL( 1,     VI.GetMeasureSamples( pin1 ) );
  CHECK_EQUAL( 2 V,   VI.GetMeasureVRange( pin1 ) );
  CHECK_EQUAL( -1 mA, VI.GetClampImin( pin1 ) );
  CHECK_EQUAL( 1 mA,  VI.GetClampImax( pin1 ) );
  CHECK_EQUAL( VI_GATE_OFF_LOZ,   VI.GetGateState( pin1 ) );

  // Execute the sequence:
  SEQ.SetTimeout(5.0);
  SEQ.Start("Ramp");
  BoolS timedOut = SEQ.Wait();
  CHECK(timedOut == false);
  SEQ.Stop();

  // Check if the cache has been updated with the last value of the ramp:
  force = VI.GetForceV (pin1);
  CHECK_CLOSE(ffinal, force, 0.01);
  CHECK_EQUAL( 20 V,  VI.GetMeasureVRange( pin1 ) );
  CHECK_EQUAL( -5 mA, VI.GetClampImin( pin1 ) );
  CHECK_EQUAL( 5 mA,  VI.GetClampImax( pin1 ) );
  CHECK_EQUAL( VI_GATE_OFF_LOZ,   VI.GetGateState( pin1 ) );

  // Read and test the measurements:    
  UnsignedM1D  count;
  VI.ReadMeasureCount  (pin1, count, numSamples);
  CHECK_EQUAL (numSamples, count );
  FloatM2D measres(pin1.GetNumPins());
  VI.ReadMeasureSamples (pin1, measres, fv);
  fv = fstart;

  // SPR172341 "VIS16/VI1x VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_SAMPLES) first sample is bad"
  // Once this SPR is resolved change tol_factor to 0.05
  double tol_factor = 0.25; 

  for (int sample = 0; sample < numSamples; ++sample, fv += fincr)
  {
    if (isDebug()) {
      IO.Print (IO.Stdout, "\t   sample %2d  : force %6.3gV : %9.6gV\n", (IntS)(sample + 1), (FloatS)fv, measres[ 0 ][ sample ]);
    }
    CHECK_CLOSE( fv, measres[ 0 ][ sample ], fv * tol_factor );
  }

  // Clean up:
  VI.ForceV (pin1, 0 V);
  VI.Gate (pin1, VI_GATE_OFF_LOZ);
  VI.DisconnectMeasureTrigger( pin1, VI_TRIGGER_STEP );    //  Must be done after reading back data
  SYS.DisconnectSyncRef( trigpin );
  SEQ.DeleteAll();

  // restore pins back to their defaults
  VI.Force(pin1, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureVRange(pin1, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(pin1, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pin1, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pin1, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetDefaultBandwidth( pin1 );
}
#endif

#ifdef TEST_FVMVSequence_02
TEST(FVMVSequence_02) 
{
  // run on tester
  // SEQ only supported on Phoenix
  if ( LtxSoftwareUnitTest || isSim() ) {
    TestHeader("Skipping FVMVSequence_02");
    return;
  } else {
    TestHeader("FVMVSequence_02");
  }

  // This test runs DISCONNECTED.
  // This test should have no settling delays, i.e should rely on the built-in
  // delay. It varies the current ranges because the posted delays depend on that.  
  PinML pin1("pin1");
  FloatM1D measres(pin1.GetNumPins());

  VI.Gate (pin1, VI_GATE_OFF_LOZ);
  VI.Connect(pin1, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Disconnect (pin1);
  VI.SetBandwidthV(pin1, VI_COMP_MIN_OVERSHOOT, 0);
  VI.SetMeasureIRange(pin1, 5 mA);
  VI.SetMeasureDelay(pin1, 5.04 usec);
  VI.SetMeasureSamples(pin1, 1);
  VI.SetClampsI(pin1, 5 mA);
  VI.Gate(pin1, VI_GATE_ON);
  SEQ.SetTimeout(0.5);

  double fv;
  for (fv = 0.5 V; fv < 12.5 V; fv += 0.5 V) {
    VI.ForceV (pin1, 0 V);
    VI.ClearMeasurements(pin1);  
    Sites saved_sites = ActiveSites; 
    SEQ.BeginRecording ("FVMV");
    for (int piter = 0; piter < pin1.GetNumPins(); ++piter)
      for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) {
        RunTime.SetActiveSites (*siter);
        VI.ForceV(pin1[piter], fv);
        VI.SetMeasureVRange(pin1[piter], fv);
        VI.StartMeasure (pin1[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
        // Wait for the ADC:
        SEQ.Wait(5.04 usec);
      }

    SEQ.EndRecording();
    RunTime.SetActiveSites (saved_sites);  

    // Check the cache before the execution:
    FloatM1D force = VI.GetForceV (pin1);
    CHECK_EQUAL(0 V, force);

    // Execute the sequence:
    SEQ.SetTimeout(5.0);
    SEQ.Start("FVMV");
    BoolS timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();

    VI.ReadMeasureAverage (pin1, measres, fv);
    if (isDebug()) {
      IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(fv), measres);
    }
    CHECK_CLOSE (fv, measres, fv * 0.05);
  }    

  // Clean up:
  VI.ForceV (pin1, 0 V);
  VI.Gate (pin1, VI_GATE_OFF_LOZ);
  SEQ.DeleteAll();

  // restore pins back to their defaults
  VI.Force(pin1, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureVRange(pin1, VI1_DEFAULT_MV_RANGE);
  VI.SetMeasureSamples(pin1, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pin1, VI1_MIN_MEASURE_DELAY);
  VI.SetDefaultBandwidth( pin1 );
}
#endif

#ifdef TEST_SYSConnectVi1toDVM
TEST(SYSConnectVi1toDVM)
{
  // run on tester
  if ( isSim() ) {
    TestHeader("Skipping SYSConnectVi1toDVM");
    return;
  } else {
    TestHeader("SYSConnectVi1toDVM");
  }

  PinML Pin1 ("pin1");
  CHECK(Pin1.Valid());

  PinM dvmPin ("dvmPin");
  CHECK(dvmPin.Valid());

  VIConnectPathM1D connect_path;
  VIConnectModeM1D connect_mode;
  ConnectStateM1D connect_state;
  FloatS forceVal;
  FloatM simVal, measuredVal;

  VI.Initialize (Pin1);

  VI.Gate (Pin1, VI_GATE_OFF_LOZ);

  // making sure to disconnect from the DUT
  // do not want to fry anything out at DUT
  VI.Disconnect(Pin1);

  // Configure DMM
  DMM.Initialize        (dvmPin);
  DMM.SetMeasureMode    (dvmPin, DMM_MODE_MEASURE_V);
  DMM.SetMeasureSamples (dvmPin, 5); // 10

  VI.SetClampsI (Pin1, 0.03, -0.03);
  VI.ForceV     (Pin1, 0.0, 6.0);
  VI.SetBandwidth (Pin1, 5e3);
  VI.Gate       (Pin1, VI_GATE_ON);

  double testVal[] = { 5.0, 4.0, 3.0, 2.0, 0.31415926, 1.0 };

  Sites saved_sites = ActiveSites;
  for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
  {
    RunTime.SetActiveSites (*siter);
//    cout << "  Site = " << *siter << endl;

    // connect vi1 and dvm via cal bus
    SYS.Connect(Pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
              dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    TIME.Wait(0.1);

    connect_path = VI.GetConnectPath (Pin1);
    CHECK_EQUAL(VI_TO_ABUS, connect_path);
    connect_mode = VI.GetConnectMode (Pin1);
    CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
    connect_state = SYS.GetConnectState(Pin1);
    CHECK_EQUAL(CONNECT_ON, connect_state);

    for (int idx = 0; idx <= 5; idx++)
    {
      forceVal = testVal[idx];
      VI.ForceV (Pin1, forceVal, 6.0);
      TIME.Wait(0.1);
      simVal = forceVal;
      measuredVal = 0.0;

      // Measure with range 5.0V
      DMM.Measure (dvmPin, FloatS(5.0), FloatS(0.0001), measuredVal, simVal);
      CHECK_CLOSE (simVal, measuredVal, simVal*0.03);
      if (isDebug()) {
        IO.Print (IO.Stdout, "  V Exp: %10.6f V, Meas: %10.6f V\n", simVal, measuredVal);
      }
    }

    SYS.Disconnect(Pin1, dvmPin);
    connect_path = VI.GetConnectPath (Pin1);
    CHECK_EQUAL(VI_DISCONNECTED, connect_path);
    connect_mode = VI.GetConnectDZMode (Pin1);
    CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
    connect_state = SYS.GetConnectState(Pin1);
    CHECK_EQUAL(CONNECT_OFF, connect_state);

    TIME.Wait(0.01);

    // Measure after disconnect
//    DMM.Measure (dvmPin, FloatS(5.0), FloatS(0.0001), measuredVal, 0.0);
//    CHECK_CLOSE (0.0, measuredVal, 0.3);
  }
  RunTime.SetActiveSites (saved_sites);

  // restore pins back to their defaults
  VI.Gate (Pin1, VI_GATE_OFF_LOZ);
  VI.Disconnect(Pin1);
  VI.Force(Pin1, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetDefaultBandwidth( Pin1 );
//  cout << endl;
}
#endif

const double ACC3 = 0.15;
const double ACC4 = 0.25;

#ifdef TEST_CALBUSConnection
TEST(CALBUSConnection)
{
  // run on tester
  if (isSim() ) {
    TestHeader("Skipping CALBUSConnection");
    return;
  } else {
    TestHeader("CALBUSConnection");
  }

  PinM Pin1 ("pin1");
  PinM Pin2 ("pin2");
  PinM Pin3 ("pin3");
  PinM Pin4 ("pin4");

  PinML pinsA("pinGroup1");
  CHECK(pinsA.Valid());

#ifdef DEBUGGING
  FloatM1D res_samples;
  FloatM simVal(-20 uA);
#endif
  VI.Initialize(pinsA);

  // Setup source:
  PinML vsrcpins = ("pin1 + pin3");
  VI.ForceV (vsrcpins, 0 V);
  VI.SetBandwidth (vsrcpins, 5e3);

  VI.SetMeasureIRange (Pin1,   3 mA);
  VI.SetClampsI       (Pin1,   3 mA);
  VI.SetMeasureIRange (Pin3, 300 uA);
  VI.SetClampsI       (Pin3, 300 uA);
  VI.Gate             (vsrcpins, VI_GATE_ON);
  VI.ForceV           (Pin1,  5 V);

  PinML isrcpins = ("pin2 + pin4");
  VI.SetClampsV (isrcpins,  6 V, -6 V);
  VI.ForceI     (Pin2,  1 mA);
  VI.ForceI     (Pin4, 20 uA);
  VI.Gate       (isrcpins, VI_GATE_ON);

  Sites saved_sites = ActiveSites;
  for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
  {
    RunTime.SetActiveSites (*siter);
#ifdef DEBUGGING
    cout << "  Site = " << *siter << endl;
#endif

    // Cal bus: pin to pin local
    SYS.Connect (Pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                 Pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
    TIME.Wait( 100 msec );

    VIConnectPathM connect_path = VI.GetConnectPath (Pin1);
    CHECK_EQUAL (VI_TO_ABUS, connect_path);
    VIConnectModeM connect_mode = VI.GetConnectMode (Pin1);
    CHECK_EQUAL (VI_MODE_LOCAL, connect_mode);

    connect_path = VI.GetConnectPath (Pin2);
    CHECK_EQUAL (VI_TO_ABUS, connect_path);
    connect_mode = VI.GetConnectMode (Pin2);
    CHECK_EQUAL (VI_MODE_LOCAL, connect_mode);

    // Do a measure:
    FloatM res;
    VI.StartMeasure (Pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, 3 mA, 1, 50.0 usec);
    VI.ReadMeasureAverage (Pin1, res, -1 mA);
    CHECK_CLOSE (-1 mA, res, 1 mA * ACC3);
    if (isDebug()) {
      IO.Print (IO.Stdout, "  I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(-1 mA), res);
    }

    SYS.Disconnect (Pin1, Pin2);
    connect_path = VI.GetConnectPath (Pin1);
    CHECK_EQUAL (UTL::VI_DISCONNECTED, connect_path);
    connect_path = VI.GetConnectPath (Pin2);
    CHECK_EQUAL (UTL::VI_DISCONNECTED, connect_path);
    VI.ClearMeasurements (Pin1);

    // Measure disconnected:
    VI.StartMeasure (Pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, 3 mA, 1, 50.0 usec);
    VI.ReadMeasureAverage (Pin1, res, 0 mA);
    CHECK_CLOSE (0 mA, res, 0.2 mA);
    if (isDebug()) {
      IO.Print (IO.Stdout, "  I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(0 mA), res);
    }

    // Cal bus: pin to pin local
    SYS.Connect (Pin3, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                 Pin4, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
    // VIS16 uses a 5ms delay for this test. VI1x has much more trace length associated with the paths
    // between the two channels instrument connect switchs due to addition of the Smart Mux. So for the
    // low current being used it takes longer for the line to charge.
    TIME.Wait( 10 msec );

    connect_path = VI.GetConnectPath (Pin3);
    CHECK_EQUAL (VI_TO_ABUS, connect_path);
    connect_mode = VI.GetConnectMode (Pin3);
    CHECK_EQUAL (VI_MODE_LOCAL, connect_mode);

    connect_path = VI.GetConnectPath (Pin4);
    CHECK_EQUAL (VI_TO_ABUS, connect_path);
    connect_mode = VI.GetConnectMode (Pin4);
    CHECK_EQUAL (VI_MODE_LOCAL, connect_mode);

    // Do a measure:
#ifdef DEBUGGING
// debug signal behavior
    VI.StartMeasure (Pin3, VI_MEASURE_I, VI_MEASURE_SAMPLES, 300 uA, 100, 50.0 usec);
    VI.ReadMeasureSamples (Pin3, res_samples, simVal);
    cout << "  Samples :" << endl;
    for (int sample = 0; sample < 100; ++sample ) 
      IO.Print (IO.Stdout, "\t%3d : %9.6fA\n", (IntS)(sample + 1), res_samples [ sample ]);
#endif

    VI.StartMeasure (Pin3, VI_MEASURE_I, VI_MEASURE_AVERAGE, 300 uA, 1, 50.0 usec);
    VI.ReadMeasureAverage (Pin3, res, -20 uA);
    CHECK_CLOSE (-20 uA, res, 20 uA * ACC4);
    if (isDebug()) {
      IO.Print (IO.Stdout, "  I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(-20 uA), res);
    }
    SYS.Disconnect (Pin3, Pin4);
    connect_path = VI.GetConnectPath (Pin3);
    CHECK_EQUAL (UTL::VI_DISCONNECTED, connect_path);
    connect_path = VI.GetConnectPath (Pin4);
    CHECK_EQUAL (UTL::VI_DISCONNECTED, connect_path);

    // Measure disconnected:
    VI.StartMeasure (Pin3, VI_MEASURE_I, VI_MEASURE_AVERAGE, 300 uA, 1, 50.0 usec);
    VI.ReadMeasureAverage (Pin3, res, 0 mA);
    CHECK_CLOSE (0 mA, res, 0.2 mA);
    if (isDebug()) {
      IO.Print (IO.Stdout, "  I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(0 mA), res);
    }
  }
  RunTime.SetActiveSites (saved_sites);

  // restore pins back to their defaults
  VI.Gate (pinsA, VI_GATE_OFF_LOZ);
  VI.Disconnect(pinsA);
  VI.Force(pinsA, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_IRANGE, VI1_DEFAULT_MV_RANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP, UTL_VOID);
  VI.Force(pinsA, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_MI_RANGE, VI1_DEFAULT_ICLAMP, -VI1_DEFAULT_ICLAMP, UTL_VOID);
  VI.SetMeasureSamples(pinsA, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pinsA, VI1_MIN_MEASURE_DELAY);
  VI.SetDefaultBandwidth( pinsA );
//  cout << endl;
}
#endif

/////////////////////////////////////////////////////////////////////////////////////////////////////////// /////////////
//  SPR 167738 :  VI1 behavior is incorrect if the state of the pin in pingroup differs from the state of other pins.
/////////////////////////////////////////////////////////////////////////////////////////// //////////////////////////////

#ifdef TEST_SPR_167738
TEST(SPR_167738)
{
  // run only on simulator
  if (!isSim()) {
    TestHeader("Skipping SPR_167738");
    return;
  } else {
    TestHeader("SPR_167738");
  }

  PinML pinsOdd("pinGroupOdd1");
  PinML pin1("pin1");

  VI.Force(pinsOdd, VI_FORCE_V, 1.0, 2.0, 300.0e-6);
  VI.Gate(pin1, VI_GATE_ON);
  TIME.StartTimer();
  TIME.Wait(0.0);
  float meas_time1 = TIME.StopTimer()*1000;  // Get the queued delay for just the single pin (typically near .720 ms)

  VI.Gate(pinsOdd, VI_GATE_ON);
  TIME.StartTimer();
  TIME.Wait(0.0);
  float meas_time2 = TIME.StopTimer()*1000;  // Get the queued delay for the pingroup (should typically be near meas_time1)
                                             // Prior to fixing SPR 167738, this value was typically near .016 ms
  //CHECK_CLOSE (meas_time1, meas_time2, 0.2);  // in a nightly build environment the execution time can be highly variable due to system loading
  CHECK (0.1 < meas_time2);

  // Restore back to default values
  VI.Force(pinsOdd, VI_FORCE_V, 0.0, 20.0, 300.0e-3);
  VI.Gate(pinsOdd, VI_GATE_OFF_LOZ);
}
#endif

#ifdef TEST_GATE_MixedGroup
#include "VIS16RegDef.h"
using namespace vis16;

static IntM1D Read(PinML pins, unsigned int funcBase)
{
    IntM1D valHwM1D(pins.GetNumPins());

    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.DisableInvalidPins();
    Core::Register &reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
    Sites savedSites = ActiveSites;
    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter) {
        RunTime.SetActiveSites(*siter);
        utl_IPinMLIter ipinIter(ipins.Begin());
        int pinIdx(0);
        for(PinMLIter pinIter(pins.Begin()); !pinIter.End() && !ipinIter.End(); ++pinIter, ++ipinIter, ++pinIdx) {
            const Core::ResourceItem &rsrcItem(ipinIter->GetTesterBusResourceItem());
            reg.setResource(rsrcItem);
            valHwM1D[*siter][pinIdx] = reg.read(funcBase + ChannelBaseAddr[rsrcItem.getInstrRelativeId()]+ SelectOffset);
        }
     }
     RunTime.SetActiveSites(savedSites);
     return valHwM1D;
}

TEST(GATE_MixedGroup)
{
    // run on tester
  if (isSim()) {
    TestHeader("Skipping GATE_MixedGroup");
    return;
  } else {
    TestHeader("GATE_MixedGroup");
    //std::cout<<"\tTesting Mixed Gang and individual channel group API"<<std::endl  ;
  }

  {
    cout<<"\tAll channel(ganged+individual channels) gate is on"<<endl;
    PinML pins("vi1AllPins");
    VI.Gate(pins,VI_GATE_ON);
    IntM1D sStatus = Read(pins, SgtBase);
    IntM1D cStatus = Read(pins, CgtBase);
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    utl_IPinMLIter ipinIter(ipins.Begin());
    utl_IRIntM1DIter siter(sStatus, ipinIter);
    utl_IRIntM1DIter citer(cStatus, ipinIter);
    for (PinMLIter piter = pins.Begin() ; !piter.End() ; ++piter) {
      CHECK_EQUAL(((*siter) & 0x07), 1);
      CHECK_EQUAL(((*citer) & 0x07), 1);
    }
    cout<<"\tAll channel(ganged + individual channels) gate is off"<<endl;
    VI.Gate(pins,VI_GATE_OFF_LOZ);
    sStatus = Read(pins, SgtBase);
    cStatus = Read(pins, CgtBase);
    utl_IRIntM1DIter siter2(sStatus, ipinIter);
    utl_IRIntM1DIter citer2(cStatus, ipinIter);
    for (PinMLIter piter = pins.Begin() ; !piter.End() ; ++piter) {
      CHECK_EQUAL(((*siter2) & 0x07), 0);
      CHECK_EQUAL(((*citer2) & 0x07), 0);
    }
  }
  {
    cout<<"\tPin1 gate is on"<<endl;
    PinML pin1("pin1"); // individual pin
    utl_IPinML ipin1(UTL_GetInternalPinML(pin1));
    utl_IPinMLIter ipinIter(ipin1.Begin());
    VI.Gate(pin1,VI_GATE_ON);
    IntM1D sStatus = Read(pin1, SgtBase);
    IntM1D cStatus = Read(pin1, CgtBase);
    utl_IRIntM1DIter siter(sStatus, ipinIter);
    utl_IRIntM1DIter citer(cStatus, ipinIter);
    for (PinMLIter piter = pin1.Begin() ; !piter.End() ; ++piter) {
      CHECK_EQUAL(((*siter) & 0x07), 1);
      CHECK_EQUAL(((*citer) & 0x07), 1);
    }

    // verify rest VIS16 channels gate state no change.
    {
      cout<<"\tpin2, pin3,pin4,pin5 gates are off"<<endl;
      PinML pin2345("pin2+pin3+pin4+pin5");
      utl_IPinML ipin2345(UTL_GetInternalPinML(pin2345));
      utl_IPinMLIter ipinIter(ipin2345.Begin());
      IntM1D sStatus = Read(pin2345, SgtBase);
      IntM1D cStatus = Read(pin2345, CgtBase);
      utl_IRIntM1DIter siter(sStatus, ipinIter);
      utl_IRIntM1DIter citer(cStatus, ipinIter);
      for (PinMLIter piter = pin2345.Begin() ; !piter.End() ; ++piter) {
        CHECK_EQUAL(((*siter) & 0x07), 0);
        CHECK_EQUAL(((*citer) & 0x07), 0);
      }
    }
    cout<<"\tPin1 gate is off"<<endl;
    VI.Gate(pin1,VI_GATE_OFF_LOZ);
    sStatus = Read(pin1, SgtBase);
    cStatus = Read(pin1, CgtBase);
    utl_IRIntM1DIter siter3(sStatus, ipinIter);
    utl_IRIntM1DIter citer3(cStatus, ipinIter);
    for (PinMLIter piter = pin1.Begin() ; !piter.End() ; ++piter) {
      CHECK_EQUAL(((*siter3) & 0x07), 0);
      CHECK_EQUAL(((*citer3) & 0x07), 0);
    }
  }
  {
    cout<<"\tPin5 gate is on"<<endl;
    PinML pin5("pin5");  // gang
    utl_IPinML ipin5(UTL_GetInternalPinML(pin5));
    utl_IPinMLIter ipinIter(ipin5.Begin());
    VI.Gate(pin5,VI_GATE_ON);
    IntM1D sStatus = Read(pin5, SgtBase);
    IntM1D cStatus = Read(pin5, CgtBase);
    utl_IRIntM1DIter siter(sStatus, ipinIter);
    utl_IRIntM1DIter citer(cStatus, ipinIter);
    for (PinMLIter piter = pin5.Begin() ; !piter.End() ; ++piter) {
      CHECK_EQUAL(((*siter) & 0x07), 1); 
      CHECK_EQUAL(((*citer) & 0x07), 1); 
    }
    // verify rest VIS16 channels gate state no change.
    {
      cout<<"\tpin1, pin2,pin3,pin4 gates are off"<<endl;
      PinML pin1234("pin2+pin3+pin4+pin1");
      utl_IPinML ipin1234(UTL_GetInternalPinML(pin1234));
      utl_IPinMLIter ipinIter(ipin1234.Begin());
      IntM1D sStatus = Read(pin1234, SgtBase);
      IntM1D cStatus = Read(pin1234, CgtBase);
      utl_IRIntM1DIter siter(sStatus, ipinIter);
      utl_IRIntM1DIter citer(cStatus, ipinIter);
      for (PinMLIter piter = pin1234.Begin() ; !piter.End() ; ++piter) {
        CHECK_EQUAL(((*siter) & 0x07), 0);
        CHECK_EQUAL(((*citer) & 0x07), 0);
      }
    }

    cout<<"\tPin5 gate is off"<<endl;
    VI.Gate(pin5,VI_GATE_OFF_LOZ);
    sStatus = Read(pin5, SgtBase);
    cStatus = Read(pin5, CgtBase);
    utl_IRIntM1DIter siter4(sStatus, ipinIter);
    utl_IRIntM1DIter citer4(cStatus, ipinIter);
    for (PinMLIter piter = pin5.Begin() ; !piter.End() ; ++piter) {
      CHECK_EQUAL(((*siter4) & 0x07), 0);
      CHECK_EQUAL(((*citer4) & 0x07), 0);
    }
  }
  {
    cout<<"\tPinGroup1 gate is on"<<endl;
    PinML pinGroup1("pinGroup1");
    utl_IPinML ipinGroup1(UTL_GetInternalPinML(pinGroup1));
    utl_IPinMLIter ipinIter(ipinGroup1.Begin());
    VI.Gate(pinGroup1,VI_GATE_ON);
    IntM1D sStatus = Read(pinGroup1, SgtBase);
    IntM1D cStatus = Read(pinGroup1, CgtBase);
    utl_IRIntM1DIter siter(sStatus, ipinIter);
    utl_IRIntM1DIter citer(cStatus, ipinIter);
    for (PinMLIter piter = pinGroup1.Begin() ; !piter.End() ; ++piter) {
      CHECK_EQUAL(((*siter) & 0x07), 1); 
      CHECK_EQUAL(((*citer) & 0x07), 1); 
    }
    // verify rest VIS16 channels gate state no change.
    {
      cout<<"\tpin5 gate is off"<<endl;
      PinML pin5("pin5");
      utl_IPinML ipin5(UTL_GetInternalPinML(pin5));
      utl_IPinMLIter ipinIter(ipin5.Begin());
      IntM1D sStatus = Read(pin5, SgtBase);
      IntM1D cStatus = Read(pin5, CgtBase);
      utl_IRIntM1DIter siter(sStatus, ipinIter);
      utl_IRIntM1DIter citer(cStatus, ipinIter);
      for (PinMLIter piter = pin5.Begin() ; !piter.End() ; ++piter) {
        CHECK_EQUAL(((*siter) & 0x07), 0);
        CHECK_EQUAL(((*citer) & 0x07), 0);
      }
    }

    cout<<"\tPinGroup1 gate is off"<<endl;
    VI.Gate(pinGroup1,VI_GATE_OFF_LOZ);
    sStatus = Read(pinGroup1, SgtBase);
    cStatus = Read(pinGroup1, CgtBase);
    utl_IRIntM1DIter siter5(sStatus, ipinIter);
    utl_IRIntM1DIter citer5(cStatus, ipinIter);
    for (PinMLIter piter = pinGroup1.Begin() ; !piter.End() ; ++piter) {
      CHECK_EQUAL(((*siter5) & 0x07), 0);
      CHECK_EQUAL(((*citer5) & 0x07), 0);
    }
  }
}
#endif

#ifdef TEST_Initialize
TEST(Initialize)
{
  // run both on simulator and tester
  // N.B. This test presumes there are only 2 sites and both are active
  TestHeader("Initialize");
  Sites SaveSites = ActiveSites;
  CHECK_EQUAL ( 2 , SaveSites.GetNumSites() );

  PinM  measStartPin("pin1");
  PinM  measStepPin("pin2");
  PinM  sourceStartPin("pin4");
  PinM  sourceStepPin("pin5");
  PinM  ungangedPin("pin1");
  PinM  gangedPin("pin5");
  PinML pins(ungangedPin + gangedPin);
  PinML measPins(measStartPin + measStepPin);
  PinML sourcePins(sourceStartPin + sourceStepPin);
  PinML trigPins(measPins + sourcePins);
  PinML allViPins("pinGroup1 + pin5");
  CHECK(allViPins.Valid());

  // Load the Sync Table in preparation for Initialize API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  unsigned int const gangMultiplier(2);
  unsigned int const numPins(pins.GetNumPins());
  int const ungangedPinIdx(pins.Find(ungangedPin));
  int const   gangedPinIdx(pins.Find(gangedPin));

  double const maxI(300e-3);
  double const defaultForceIrange(300e-3);
  double const defaultMaxV(20.0);

  FloatM1D configI(numPins, maxI);
  configI[SITE_1][gangedPinIdx] *= gangMultiplier;
  configI[SITE_2][gangedPinIdx] *= gangMultiplier;

  // Analog/Cal Bus Check (HUT test, not EUT test)
  {
    SubTestHeader("Begin Analog/Cal Bus Check");
    // Analog Bus setup to DMM is limited to per pin per site (single pin at a time) usage
    PinM dvmPin ("dvmPin");
    CHECK(dvmPin.Valid());
    PinM  abusTestPin("pin3");
    RunTime.SetActiveSites(SITE_2);
    // connect test pin and dvm via cal bus
    SYS.Connect(abusTestPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                     dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    RunTime.SetActiveSites(SaveSites);
    TIME.Wait(0.1);

    VIConnectPathM1D connect_path(1, VI_DISCONNECTED);
    connect_path[SITE_2] = VI_TO_ABUS;
    CHECK_EQUAL( connect_path, VI.GetConnectPath(abusTestPin) );

    VI.Initialize(abusTestPin);

    CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath(abusTestPin) );

    // VI.Initialize can't fully clean up cache used by SYS.GetConnectState()
    SYS.Disconnect(abusTestPin, dvmPin);
    ConnectStateM1D connect_state;
    connect_state = SYS.GetConnectState(allViPins);
    CHECK_EQUAL( CONNECT_OFF, connect_state );
    SubTestHeader("End Analog/Cal Bus Check");
  }

  // Set pins (at least one unganged + one ganged) to non-default values
  // Connect
  VIConnectPathM1D setPathM1D ( numPins, VI_TO_DUT      );
  VIConnectModeM1D setModeM1D ( numPins, VI_MODE_REMOTE );
  VI.Connect( pins, setPathM1D, setModeM1D );
  // No-Op : VI.SetSwitchMode( pins, VI_SWITCH_AUTO );
  VIGateStateM1D gateState ( numPins, VI_GATE_ON );
  VI.Gate( pins, gateState );
  ConnectStateM1D connect_state ( 1, CONNECT_ON );
  StringS         syncRefName   ("Sync1");
  StringM1D       syncRefExpect ( 1, syncRefName );
  VI.ConnectMeasureTrigger( measStartPin,  VI_TRIGGER_START, syncRefName );
  VI.ConnectMeasureTrigger( measStepPin,   VI_TRIGGER_STEP,  syncRefName );
  VI.ConnectSourceTrigger( sourceStartPin, VI_TRIGGER_START, syncRefName );
  VI.ConnectSourceTrigger( sourceStepPin,  VI_TRIGGER_STEP,  syncRefName );
  // Compensation
  VICompensationTypeM1D compType(numPins, VI_COMP_MIN_OVERSHOOT);
  FloatM1D cLoad(numPins, 1.0e-4);
  VI.SetBandwidthV(pins, compType, cLoad);
  FloatM1D bandwidthFreq(numPins, 1.0e3);
  VI.SetBandwidth(pins, bandwidthFreq);
  // Force
  VIForceTypeM1D forceType(numPins, VI_FORCE_I);
  FloatM1D forceV(numPins, 1.0);
  FloatM1D forceVRange(numPins, 2.0);
  double ungangedIclamp(maxI / gangMultiplier);
  double gangedIclamp(ungangedIclamp * 3.0);
  FloatM1D iClampMax(numPins, ungangedIclamp);
  iClampMax[SITE_2][gangedPinIdx] = gangedIclamp;
  FloatM1D iClampMin(numPins, -ungangedIclamp);
  iClampMin[SITE_1][gangedPinIdx] = -gangedIclamp;
  iClampMin[SITE_2][gangedPinIdx] = -gangedIclamp;
  VI.Force(pins, VI_FORCE_V, forceV, forceVRange, iClampMax, iClampMin);
  FloatM1D forceI(numPins, 1.5e-6 );
  FloatM1D forceIRange(numPins, 3.0e-6);
  forceIRange[SITE_1][gangedPinIdx] *= gangMultiplier;
  forceIRange[SITE_2][gangedPinIdx] *= gangMultiplier;
  FloatM1D vClampMax(numPins, 1.0);
  FloatM1D vClampMin(numPins, -1.0);
  VI.Force(pins, VI_FORCE_I, forceI, forceIRange, vClampMax, vClampMin);
  // Setup conditions on the sourceStartPin that are favorable to the waveform to be used
  VI.Force(sourceStartPin, VI_FORCE_I, 0.0, 3.0e-6, 0.5, -0.5);
  // Ripple
  // N.B. The Ripple cache gets activated by the StartWaveform()
  VIRippleConnectPathM1D rippleConnectPath(numPins, VI_RIPPLE_SOURCE);
  VIRippleModeM1D rippleMode(numPins, VI_RIPPLE_NONINVERTED);
  VI.ConnectRipple(sourcePins, rippleConnectPath, rippleMode);
  // Waveforms
  // - all waveform names and attributes should remain unchanged by VI.Initialize
  // - a running waveform will be stopped by VI.Initialize
  StringS wfName_unganged("ungangedTriangleWf");
  unsigned int wfLoopCount(0);
  unsigned int wfSamples(20);
  double wfSampleRate(2000.0);
  double wfStartValue_unganged(0.0e-6);  // must be within forceIRange
  double wfStopValue_unganged(-2.0e-6);  // actually +1.0-e-6 (must be within forceIRange)
  FloatM wfIRange_unganged(3.0e-6);
  VI.DefineTriangleWaveform(wfName_unganged, sourceStartPin, wfStartValue_unganged, wfStopValue_unganged, wfSamples, VI_FORCE_I);
  VI.SetWaveformLoopCount(wfName_unganged, wfLoopCount);
  VI.SetWaveformRange(wfName_unganged, wfIRange_unganged);
  VI.SetWaveformSampleRate(wfName_unganged, wfSampleRate);
  VI.LoadWaveform(wfName_unganged);
  VI.SelectWaveform(wfName_unganged, sourceStartPin);
  VI.PrepareWaveform();

  StringS wfName_ganged("gangedTriangleWf");
  double wfStartValue_ganged(0.0e-6);  // must be within forceIRange
  double wfStopValue_ganged(-2.0e-6);  // actually +1.0-e-6 (must be within forceIRange)
  FloatM wfIRange_ganged(wfIRange_unganged * gangMultiplier);
  VI.DefineTriangleWaveform(wfName_ganged, sourceStepPin, wfStartValue_ganged, wfStopValue_ganged, wfSamples, VI_FORCE_I);
  VI.SetWaveformLoopCount(wfName_ganged, wfLoopCount);
  VI.SetWaveformRange(wfName_ganged, wfIRange_ganged);
  VI.SetWaveformSampleRate(wfName_ganged, wfSampleRate);
  VI.LoadWaveform(wfName_ganged);
  VI.SelectWaveform(wfName_ganged, sourceStepPin);
  VI.PrepareWaveform();
  VI.Force(pins, VI_FORCE_I, forceI, forceIRange, vClampMax, vClampMin); // VI.PrepareWaveform() set sourceStepPin forceI to 0. Reset to non-default value
  VI.StartWaveform(sourcePins);

  // Measure
  FloatM1D invalidMeasVal(numPins, 666.0);
  VI.SetInvalidMeasureValue(pins, invalidMeasVal);
  MeasureMethodS measMethod(MEASURE_SERIAL);
  VI.SetMeasureMethod(measMethod);
  UnsignedM1D measSamples(numPins, 7);
  VI.SetMeasureSamples(pins, measSamples);
  UnsignedM1D measSamplesAvgCount(numPins, 369);
  VI.SetSamplesAverageCount(pins, measSamplesAvgCount);
  VIFilterTypeM1D filterType(numPins, VI_FILTER_LOW_PASS);
  FloatM1D filterFreq(numPins, 3.0e3);
  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, filterFreq);
  FloatM1D measDelay(numPins, 10.0e-6);
  VI.SetMeasureDelay(pins, measDelay);
  FloatM1D measVRange(numPins, 2.0);
  VI.SetMeasureVRange(pins, measVRange);
  FloatM1D measIRange(numPins, 3.0e-3);
  double gangedMIrange(30.0e-3 * gangMultiplier);
  measIRange[SITE_1][gangedPinIdx] = gangedMIrange;
  measIRange[SITE_2][gangedPinIdx] = gangedMIrange;
  VI.SetMeasureIRange(pins, measIRange);
  VIMeasureTypeM1D measType(numPins, VI_MEASURE_V);
  VIMeasureModeM1D measMode(numPins, VI_MEASURE_SAMPLES);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

  // Misc
  VI.SetTimeout( 12.0 );

  // Perform initialization on site 2
  RunTime.SetActiveSites(SITE_2);
  VI.Initialize(trigPins);
  RunTime.SetActiveSites(SaveSites);

  // Config
  {
    CHECK_CLOSE( 60.0,                 VI.GetConfigV(pins), 1.0E-9 );
    CHECK_CLOSE( configI,              VI.GetConfigI(pins), 1.0E-9 );
    CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins) );
  }

  // Unless otherwise noted, Check that site 1 did not change state and site 2 went to the default values

  // Connect
  {
    setPathM1D[SITE_2] = VI_DISCONNECTED;
    setModeM1D[SITE_2] = VI_MODE_LOCAL;
    gateState[SITE_2]  = VI_GATE_OFF_LOZ;
    connect_state[SITE_2]  = CONNECT_OFF;
    syncRefExpect[SITE_2]  = "";

    CHECK_EQUAL( setPathM1D,    VI.GetConnectPath( pins ));
    CHECK_EQUAL( setModeM1D,    VI.GetConnectMode( pins ));
    // Remove GetConnectDZMode check to TEST(SPR185273_Supplement)
    //CHECK_EQUAL( setModeM1D,    VI.GetConnectDZMode( pins ));
    CHECK_EQUAL( VI_SWITCH_HOT, VI.GetSwitchMode( pins ));
    CHECK_EQUAL( gateState,     VI.GetGateState( pins ));

    CHECK_EQUAL( connect_state, VI.GetMeasureTriggerConnectState( measStartPin, VI_TRIGGER_START));
    CHECK_EQUAL( connect_state, VI.GetMeasureTriggerConnectState( measStepPin,  VI_TRIGGER_STEP ));

    CHECK_EQUAL( connect_state, VI.GetSourceTriggerConnectState( sourceStartPin, VI_TRIGGER_START));
    CHECK_EQUAL( connect_state, VI.GetSourceTriggerConnectState( sourceStepPin,  VI_TRIGGER_STEP));

    // Get of Trigger SyncRef values only returns the value of the first active site
    // So fetch the values in a loop
    StringM1D syncRef_mStart(1);
    StringM1D syncRef_mStep(1);
    StringM1D syncRef_sStart(1);
    StringM1D syncRef_sStep(1);
    for ( SiteIter sItr = SaveSites.Begin(); !sItr.End(); ++sItr ) {
      const SITE site(*sItr);
      RunTime.SetActiveSites(site);
      syncRef_mStart[site] = VI.GetMeasureTriggerSyncRef(measStartPin,  VI_TRIGGER_START); 
      syncRef_mStep[site]  = VI.GetMeasureTriggerSyncRef(measStepPin,   VI_TRIGGER_STEP); 
      syncRef_sStart[site] = VI.GetSourceTriggerSyncRef(sourceStartPin, VI_TRIGGER_START);
      syncRef_sStep[site]  = VI.GetSourceTriggerSyncRef(sourceStepPin,  VI_TRIGGER_STEP);
    }
    RunTime.SetActiveSites(SaveSites);

    CHECK_EQUAL( syncRefExpect, syncRef_mStart );
    CHECK_EQUAL( syncRefExpect, syncRef_mStep );
    CHECK_EQUAL( syncRefExpect, syncRef_sStart );
    CHECK_EQUAL( syncRefExpect, syncRef_sStep );
  }

  // Compensation
  {
    compType[SITE_2]      = VI_COMP_MIN_SETTLING_TIME;
    cLoad[SITE_2]         = 1.0E-11;
    bandwidthFreq[SITE_2] = 6.0e3;

    CHECK_EQUAL( compType      , VI.GetCompensationVType(pins) );
    CHECK_CLOSE( cLoad         , VI.GetCompensationVCload(pins), 1E-12 );
    CHECK_CLOSE( bandwidthFreq , VI.GetBandwidth(pins), 1E-9 );
  }

  // Force
  {
    forceType[SITE_2]                   = VI_FORCE_V;
    forceV[SITE_2]                      = 0.0;
    forceVRange[SITE_2]                 = defaultMaxV;
    iClampMax[SITE_2][ungangedPinIdx]   = maxI;
    iClampMax[SITE_2][gangedPinIdx]     = maxI * gangMultiplier;
    iClampMin[SITE_2][ungangedPinIdx]   = -maxI;
    iClampMin[SITE_2][gangedPinIdx]     = -maxI * gangMultiplier;
    forceI[SITE_2]                      = 0.0;
    forceIRange[SITE_2][ungangedPinIdx] = defaultForceIrange;
    forceIRange[SITE_2][gangedPinIdx]   = defaultForceIrange * gangMultiplier;
    vClampMax[SITE_2]                   = defaultMaxV;
    vClampMin[SITE_2]                   = -defaultMaxV;

    CHECK_EQUAL(   forceType, VI.GetForceType(pins) );
    CHECK_CLOSE(      forceV, VI.GetForceV(pins),      1E-9 );
    CHECK_CLOSE( forceVRange, VI.GetForceVRange(pins), 1E-9 );
    CHECK_CLOSE(   iClampMax, VI.GetClampImax(pins),   1E-9 );
    CHECK_CLOSE(   iClampMin, VI.GetClampImin(pins),   1E-9 );
    CHECK_CLOSE(      forceI, VI.GetForceI(pins),      1E-9 );
    CHECK_CLOSE( forceIRange, VI.GetForceIRange(pins), 1E-9 );
    CHECK_CLOSE(   vClampMax, VI.GetClampVmax(pins),   1E-9 );
    CHECK_CLOSE(   vClampMin, VI.GetClampVmin(pins),   1E-9 );
  }

  // Ripple
  {
    rippleConnectPath[SITE_2] = VI_RIPPLE_DISCONNECTED;

    CHECK_EQUAL( rippleConnectPath, VI.GetRippleConnectPath(sourcePins) );
    CHECK_EQUAL( VI_RIPPLE_NONINVERTED,  VI.GetRippleMode(sourcePins) );
  }

  // Waveforms
  // - all waveform names and attributes should remain unchanged by VI.Initialize
  {
    CHECK_EQUAL( wfName_ganged        , VI.GetWaveformNames(sourceStepPin) );
    CHECK_CLOSE( wfStartValue_ganged  , VI.GetTriangleWaveformStartLevel (wfName_ganged), 1E-9 );
    CHECK_CLOSE( wfStopValue_ganged   , VI.GetTriangleWaveformPeakLevel (wfName_ganged),  1E-9 );
    CHECK_EQUAL( wfLoopCount          , VI.GetWaveformLoopCount (wfName_ganged) );
    CHECK_CLOSE( wfIRange_ganged      , VI.GetWaveformRange (wfName_ganged, sourceStepPin),      1E-9);
    CHECK_CLOSE( wfSampleRate         , VI.GetWaveformSampleRate (wfName_ganged, sourceStepPin), 1E-9);
    CHECK_EQUAL( wfSamples            , VI.GetWaveformSamples (wfName_ganged) );
    CHECK_EQUAL( VI_WAVEFORM_TRIANGLE , VI.GetWaveformType (wfName_ganged) );
    CHECK_EQUAL( VI_FORCE_I           , VI.GetWaveformForceType (wfName_ganged) );

    CHECK_EQUAL( wfName_unganged      , VI.GetWaveformNames(sourceStartPin) );
    CHECK_CLOSE( wfStartValue_unganged, VI.GetTriangleWaveformStartLevel (wfName_unganged), 1E-9 );
    CHECK_CLOSE( wfStopValue_unganged , VI.GetTriangleWaveformPeakLevel (wfName_unganged),  1E-9 );
    CHECK_EQUAL( wfLoopCount          , VI.GetWaveformLoopCount (wfName_unganged) );
    CHECK_CLOSE( wfIRange_unganged    , VI.GetWaveformRange (wfName_unganged, sourceStartPin),      1E-9);
    CHECK_CLOSE( wfSampleRate         , VI.GetWaveformSampleRate (wfName_unganged, sourceStartPin), 1E-9);
    CHECK_EQUAL( wfSamples            , VI.GetWaveformSamples (wfName_unganged) );
    CHECK_EQUAL( VI_WAVEFORM_TRIANGLE , VI.GetWaveformType (wfName_unganged) );
    CHECK_EQUAL( VI_FORCE_I           , VI.GetWaveformForceType (wfName_unganged) );

    VI.StopWaveform(sourcePins);
  }

  // Measure
  {
    invalidMeasVal[SITE_2]             = UTL_FAIL_VALUE;
    measType[SITE_2]                   = VI_MEASURE_I;
    measMode[SITE_2]                   = VI_MEASURE_AVERAGE;
    measSamples[SITE_2]                = 1;
    measSamplesAvgCount[SITE_2]        = 1;
    filterType[SITE_2]                 = VI_FILTER_BYPASS;
    filterFreq[SITE_2]                 = VI1_MAX_MEASURE_BANDWIDTH;
    measDelay[SITE_2]                  = VI1_MIN_MEASURE_DELAY;
    measIRange[SITE_2][ungangedPinIdx] = maxI;
    measIRange[SITE_2][gangedPinIdx]   = maxI * gangMultiplier;
    measVRange[SITE_2]                 = defaultMaxV;

    CHECK_EQUAL( invalidMeasVal       , VI.GetInvalidMeasureValue( pins ) );
    CHECK_EQUAL( MEASURE_PARALLEL     , VI.GetMeasureMethod() );
    CHECK_EQUAL( measType             , VI.GetMeasureType(pins) );
    CHECK_EQUAL( measMode             , VI.GetMeasureMode(pins) );
    CHECK_EQUAL( measSamples          , VI.GetMeasureSamples(pins) );
    CHECK_EQUAL( measSamplesAvgCount  , VI.GetSamplesAverageCount(pins) );
    CHECK_EQUAL( filterType           , VI.GetMeasureFilterType(pins) );
    CHECK_CLOSE( filterFreq           , VI.GetMeasureFilterFrequency( pins ), 1E-9 );
    CHECK_CLOSE( measDelay            , VI.GetMeasureDelay( pins ), 1E-9 );
    CHECK_CLOSE( measIRange           , VI.GetMeasureIRange(pins), 1E-9 );
    CHECK_CLOSE( measVRange           , VI.GetMeasureVRange(pins), 1E-9 );
  }

  // Misc
  {
    IntM1D alarms = VI.ReadAlarms(pins, 0);
    CHECK_EQUAL(     0, alarms[SITE_2]                         );
    CHECK_CLOSE(   1.0, VI.GetTimeout(),                1.0E-12);
    CHECK_CLOSE(   1.0, VI.ReadDutyCycleCredit( pins ), 1.0E-12);
    CHECK_CLOSE(  60.0, VI.GetRailVmax( pins ),         1.0E-12);
    CHECK_CLOSE( -60.0, VI.GetRailVmin( pins ),         1.0E-12);

    CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );
    CHECK_EQUAL( false, VI.WaitForCharge( pins ) );
    CHECK_EQUAL( false, VI.Wait( pins ) );
  }

  // Initialize all pins all sites
  VI.Initialize(allViPins);
  VI.DeleteAllWaveforms();

  // Clamp Alarm Check (HUT test, not EUT test)
  if ( !LtxSoftwareUnitTest /*&& (SYS.GetProgramFileName().Length() != 0)*/ ) {
    SubTestHeader("Begin Clamp Alarm Check");

    // Cause clamp alarms on an unganged and a ganged pin
    // - ungangedPin Rload[SITE_1] = 3.92 MOhm; Rload[SITE_2] = 22 MOhm
    // - gangedPin   Rload[Site_1] = 50 Ohm;    Rload[SITE_2] = 500 Ohm

    setPathM1D[SITE_2] = VI_TO_DUT;
    setModeM1D[SITE_2] = VI_MODE_REMOTE;
    VI.Connect( pins, setPathM1D, setModeM1D );

    gateState[SITE_2]  = VI_GATE_ON;
    VI.Gate( pins, gateState );

    double const vForce(0.75);
    forceV = vForce;
    forceVRange = 2.0;

    measIRange[SITE_1][ungangedPinIdx] = 300e-9;  // unclamped I = 191nA
    measIRange[SITE_2][ungangedPinIdx] = 300e-9;  // unclamped I = 34.1nA
    measIRange[SITE_1][gangedPinIdx]   = 30e-3;   // unclamped I = 15mA
    measIRange[SITE_2][gangedPinIdx]   = 3e-3;    // unclamped I = 1.5mA
    VI.SetMeasureIRange(pins, measIRange);  // set the MI range to get the appropriate range for the iClamp

    FloatM1D iClamp(numPins, 0.0);  // set the clamps to 50% of the potential current per channel
    iClamp[SITE_1][ungangedPinIdx] = (vForce / 3.92e6) * 0.5;
    iClamp[SITE_2][ungangedPinIdx] = (vForce / 22e6) * 0.5;
    iClamp[SITE_1][gangedPinIdx]   = (vForce / 50) * 0.25;
    iClamp[SITE_2][gangedPinIdx]   = (vForce / 500) * 0.25;
    VI.Force(pins, VI_FORCE_V, forceV, forceVRange, iClamp);
    TIME.WaitForAllDelays();  // allow settling time to occur

    IntM1D alarms = VI.ReadAlarms(pins, 0);
    if ( isSim() )
      alarms = VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX;
    //CHECK_EQUAL( true, (alarms & (VI_ALARM_CLAMP|VI_ALARM_CLAMP_MAX)).AllNotEqual(0) ); 
    CHECK_EQUAL( (VI_ALARM_CLAMP|VI_ALARM_CLAMP_MAX), alarms ); 

    // Perform initialization on site 2
    RunTime.SetActiveSites(SITE_2);
    VI.Initialize(pins);
    RunTime.SetActiveSites(SaveSites);

    // Check that the clamp alarm remained on Site 1 and cleared on Site 2
    alarms = VI.ReadAlarms(pins, 0);
    if ( isSim() ) {
      alarms[SITE_1] = VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX;
      alarms[SITE_2] = 0;
    }
    CHECK_EQUAL( (VI_ALARM_CLAMP|VI_ALARM_CLAMP_MAX), alarms[SITE_1] ); 
    CHECK_EQUAL( 0, alarms[SITE_2] ); 

    SubTestHeader("End Clamp Alarm Check");

    VI.Initialize(pins);
  }
  std::cout << std::endl;
}
#endif

void printCurrentStatus(const PinML &myPin, const char *header)
{
    VIConnectPathM1D myConnectPath = VI.GetConnectPath(myPin);
    VIConnectModeM1D myConnectMode =  VI.GetConnectMode(myPin);
    VIGateStateM1D myGate = VI.GetGateState(myPin);
    FloatM1D myForce = VI.GetForceV(myPin);
    FloatM1D myForceRange = VI.GetForceVRange(myPin);
    FloatM1D myMeasRange = VI.GetMeasureIRange(myPin);
    FloatM1D myMaxClamp = VI.GetClampImax(myPin);
    FloatM1D myMinClamp = VI.GetClampImin(myPin);
    cout << "=========================================================" << endl;
    cout << "****  " << header << endl;
    cout << "=========================================================" << endl;
    cout << "Connect Path = " << myConnectPath << endl;
    cout << "Connect State = " << myConnectMode << endl;
    cout << "Gate State = " << myGate << endl;
    cout << "Force Value = " << myForce << endl;
    cout << "ForceRange Value = " << myForceRange << endl;
    cout << "MeasRange Value = " << myMeasRange << endl;
    cout << "MaxClamp Value = " << myMaxClamp << endl;
    cout << "MinClamp Value = " << myMinClamp << endl;
    printf("=========================================================\n");
}

#ifdef TEST_FVMI_SPR175421
TEST(FVMI_SPR175421)
{
    if (isSim()) {
        TestHeader("Skipping FVMI_SPR175421");
        return;
    }

    // run on tester
    TestHeader("FVMI_SPR175421");
    
    processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    PinML pins("pin5");
#ifdef DEBUGGING    
    printCurrentStatus(pins, "After SOT");
#endif
    FloatM1D iLoadM1D(pins.GetNumPins());
    FloatM1D iResolutionM1D(pins.GetNumPins());
    FloatM1D testResult(pins.GetNumPins());
    FloatM1D simResult(pins.GetNumPins());
    
    double vForce      = 20.0;
    double vForceRange = 20.0;
    double iClamp      = 600e-3;
    double iClampRange = 600e-3;
    iLoadM1D[SITE_1][0] = 50;  // pin5  CH_0   50 Ohms
    iLoadM1D[SITE_2][0] = 500; // pin5  CH_8  500 Ohms
    simResult = FloatM1D(pins.GetNumPins(), vForce) / iLoadM1D;
    iResolutionM1D = simResult * 0.2;    
    unsigned int measSample = 10;

    VI.Force (pins, VI_FORCE_V, vForce, vForceRange, iClampRange, iClamp, -iClamp, UTL_VOID);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate (pins, VI_GATE_ON);
    VI.SetMeasureIRange(pins, 600e-3);
    VI.SetMeasureSamples(pins, measSample);
#ifdef DEBUGGING    
    printCurrentStatus(pins, "After Force API");
#endif
    
    VI.MeasureIAverage(pins, testResult, simResult);
    CHECK_CLOSE(simResult, testResult, iResolutionM1D);
    
    VI.ForceV(pins, 0.0, 0.0); 
    VI.Disconnect(pins);
    
}
#endif

#ifdef TEST_FVMI_LevelObject_SPR175421
TEST(FVMI_LevelObject_SPR175421)
{
    if (isSim()) {
        TestHeader("Skipping FVMI_LevelObject_SPR175421");
        return;
    }
    // run on tester
    TestHeader("FVMI_LevelObject_SPR175421");
    PinML pins("pin5");
    
    processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
#ifdef DEBUGGING    
    printCurrentStatus(pins, "After SOT");
#endif
    UnitTestSetupObjects setupObjects("VI1_levels");
    CHECK(setupObjects.Valid());
    
    FloatM1D iLoadM1D(pins.GetNumPins());
    FloatM1D iResolutionM1D(pins.GetNumPins());
    FloatM1D testResult(pins.GetNumPins());
    FloatM1D simResult(pins.GetNumPins());
    unsigned int measSample = 10;    
    double vForce      = 20.0;
    double vForceRange = 20.0;
    double iClamp      = 600e-3;
    double iClampRange = 600e-3;
    iLoadM1D[SITE_1][0] = 50;  // pin5  CH_0   50 Ohms
    iLoadM1D[SITE_2][0] = 500; // pin5  CH_8  500 Ohms
    simResult = FloatM1D(pins.GetNumPins(), vForce) / iLoadM1D;
    iResolutionM1D = simResult * 0.2;
    
    VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate (pins, VI_GATE_ON);
    VI.SetMeasureIRange(pins, 600e-3);
    VI.SetMeasureSamples(pins, measSample);
#ifdef DEBUGGING    
    printCurrentStatus(pins, "After Force using LevelObject");
#endif    
    VI.MeasureIAverage(pins, testResult, simResult);
    CHECK_CLOSE(simResult, testResult, iResolutionM1D);
    
    VI.ForceV(pins, 0.0, 0.0); 
    VI.Disconnect(pins);
    
}
#endif

#ifdef TEST_CFM_NEGATIVE
TEST(CFM_NEGATIVE)
{
  // run on EUT only
  if ( !LtxSoftwareUnitTest ) {
    TestHeader("Skipping CFM_NEGATIVE");
    return;
  }

    printf("Start! TEST(CFM_NEGATIVE)\n");

    PinML Pins = "pin1";
    FloatM1D Result;
    FloatM SimulatedValue(UTL_VOID);

    VI.Initialize(Pins);

    //             PinML VI_FORCE_TYPE double     double     double        double        VI_MEASURE_TYPE   double       unsigned double        VI_CONNECT_SEQUENCE        FloatM1D FloatM           <- DCTEST.Measure types
    //             Pins  ForceType     ForceValue ForceRange ClampMaxValue ClampMinValue MeasureType       MeasureRange Samples  SettlingDelay Sequence                   Result   SimulatedValue   <- DCTEST.Measure arguments
    //                   ForceType     ForceValue ForceRange ClampMax      ClampMin      MeasType          MeasRange    Samples  SettlingTime  ConnectSequence                                      <- UTL_VI_CFM_STRUCT members
    //             ----- ------------- ---------- ---------- ------------- ------------- ----------------- ------------ -------- ------------- -------------------------- -------- ---------------  ----------------------------
    // Generic
    DCTEST.Measure(Pins, VI_FORCE_R,       0,         0,         0,         -0.1,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Unsupported Force Type
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,         0,         -0.1,      VI_MEASURE_VDIFF,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Unsupported Measure Type
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,         0,         -0.1,          VI_MEASURE_V,       0,           1,           1,          VI_MAKE_BEFORE_BREAK,      Result,  SimulatedValue); // Unsupported Connect Sequence
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,         0,         -0.1,          VI_MEASURE_V,       0,           1,           1,          VI_BREAK_BEFORE_MAKE,      Result,  SimulatedValue); // Unsupported Connect Sequence
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,         0,         -0.1,          VI_MEASURE_V,       0,           1,           1,          VI_NO_BREAK,               Result,  SimulatedValue); // Unsupported Connect Sequence
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,         0,         -0.1,          VI_MEASURE_V,       0,           0,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure Samples out of range
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,         0,         -0.1,          VI_MEASURE_V,       0,        7169,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure Samples out of range
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,         0,         -0.1,          VI_MEASURE_V,       0,           1,       2e-06,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure Delay out of range
    DCTEST.Measure(Pins, VI_FORCE_V,       0,         0,         0,         -0.1,          VI_MEASURE_V,       0,           1,         1.1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure Delay out of range

    // FVMV
    DCTEST.Measure(Pins, VI_FORCE_V,   60.01,      20.0,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force V out of range
    DCTEST.Measure(Pins, VI_FORCE_V,    20.0,      60.1,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force V Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,    20.0,    -60.01,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force V Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       1.9,       0.0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force voltage value out of constrained range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,     0.301,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // I Clamp Max out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         0,       -0.301,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // I Clamp Min out of range

    // NotImplement Yet
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         0,         -0.1,          VI_MEASURE_V,   60.01,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure V Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         0,         -0.1,          VI_MEASURE_V,  -60.01,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure V Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         0.0000004, -0.0000003,    VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range     FIXME
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,      -1.9,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force voltage value out of constrained range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.8,       2.0,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force voltage value out of range

    // FVMI
    // NotImplement Yet
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         0,         -0.1,          VI_MEASURE_I,  -0.301,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure I Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,     2.0,       2.0,         0,         -0.1,          VI_MEASURE_I,   0.301,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure I Range out of range
    DCTEST.Measure(Pins, VI_FORCE_V,    21.0,      60.0,         0,         -0.1,          VI_MEASURE_I,     0.3,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Measure I Range out of range

    // FIMV
    DCTEST.Measure(Pins, VI_FORCE_I,   0.301,     0.200,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force I out of range
    DCTEST.Measure(Pins, VI_FORCE_I,   0.300,     0.301,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force I Range out of range

    // NotImplement Yet
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.199,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force current value out of constrained range

    // NotImplement Yet
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.009,         0,            0,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // This force current range is invalid                 FIXME
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.200,    +99999,       -99999,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // FI: VClamps are ignored so no error expected        FIXME  

    // NotImplement Yet
    DCTEST.Measure(Pins, VI_FORCE_I,   0.300,     0.200,         0,       -99999,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force I out of range                                FIXME             
    DCTEST.Measure(Pins, VI_FORCE_I,   0.010,    -0.150,    +99999,       -99999,          VI_MEASURE_V,       0,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // Force current value out of range                    FIXME

    // FIMI
    // NotImplement Yet
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.200,         0,            0,          VI_MEASURE_I,  -0.301,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // No error: Measure current range ignored when in ForceI mode
    DCTEST.Measure(Pins, VI_FORCE_I,   0.200,     0.200,         0,            0,          VI_MEASURE_I,   0.301,           1,           1,          VI_CONNECT_AND_DISCONNECT, Result,  SimulatedValue); // No error: Measure current range ignored when in ForceI mode

    // Test for "Cannot switch from ForceI to ForceV while connected"
    // NotImplement Yet
    VI.ForceI(Pins, 0.01);
    VI.Connect(Pins, VI_TO_DUT, VI_MODE_LOCAL);
    DCTEST.Measure(Pins, VI_FORCE_V,     1.0,       2.5,       1.0,         -0.1,          VI_MEASURE_V,    10.0,           1,         0.1,          VI_CONNECT_AND_DISCONNECT,  Result,  SimulatedValue); // "Cannot switch from ForceI to ForceV while connected"
}
#endif



namespace {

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

  public:
      TestMsg(const std::string &prettyFunction) : _test(TestName(prettyFunction)) {
          std::cout << "Start! TEST(" << _test << ")" << std::endl;
      }
  };

  //--------------------------------------------------------------------------
  class CoutPrecision
  {
  private:
      std::streamsize oldPrec;
  public:

      CoutPrecision(int newPrec)
      {
          oldPrec = std::cout.precision(); // Save precision
          std::cout.precision(newPrec);
      }

      ~CoutPrecision()
      {
          std::cout.precision(oldPrec);
      }
  };

  //--------------------------------------------------------------------------
  class VI_OPT
  {
  private:
      // Class controls these private members
      LTXC::Cosmos::CpuTickTime StartTime;
      std::vector<FloatM1D> M1DResults;
      std::vector<double> ElapsedTimes;
      unsigned int Count;

  public:
      // Public definitions
      enum VI_OPT_TEST  { 
          VI_OPT_TEST_NONE, 
          VI_OPT_TEST_ATOMIC, 
          VI_OPT_TEST_DCTEST_SCALAR, 
          VI_OPT_TEST_DCTEST_NONSCALAR
      };

      std::vector<std::string> VI_OPT_TEST_NAMES = { 
          "VI_OPT_TEST_NONE", 
          "VI_OPT_TEST_ATOMIC", 
          "VI_OPT_TEST_DCTEST_SCALAR",
          "VI_OPT_TEST_DCTEST_NONSCALAR"
      };

      typedef std::pair<VI_OPT_TEST, double> TestTime;

      // Caller TEST(TestName) sets these public members
      std::string         TestName;
      VI_OPT_TEST         TestType;
      PinML               Pins;
      VI_FORCE_TYPE       ForceType;
      double              ForceValue;
      double              ForceRange;
      double              ClampMaxValue;
      double              ClampMinValue;
      VI_MEASURE_TYPE     MeasureType;
      double              MeasureRange;
      unsigned int        Samples;
      double              SettlingDelay;
      FloatM1D            ExpectedValues;

      FloatM1D            Tolerance;
      VI_CONNECT_SEQUENCE Sequence;

      // Class sets these public members
      unsigned int        LoopCount;
      unsigned int        ThrowAwayCount;
      bool                IsDebug;

      //----------------------------------------------------------------------
      // The following are called by TEST(TestName)
      //----------------------------------------------------------------------

      // Constructor
      VI_OPT(std::string testName, PinML pins,
             VI_FORCE_TYPE forceType, double forceValue, double forceRange, double clampMaxValue, double clampMinValue, 
             VI_MEASURE_TYPE measureType,double measureRange, unsigned samples, double settlingDelay, 
             const FloatM1D& expectedValues, const FloatM1D& tolerance, VI_CONNECT_SEQUENCE sequence) 
          :
          TestName(testName), TestType(VI_OPT_TEST_NONE), Pins(pins),
          ForceType(forceType), ForceValue(forceValue), ForceRange(forceRange),
          ClampMaxValue(clampMaxValue), ClampMinValue(clampMinValue), MeasureType(measureType),
          MeasureRange(measureRange), Samples(samples), SettlingDelay(settlingDelay), 
          ExpectedValues(expectedValues), Tolerance(tolerance), Sequence(sequence),
          Count(0), LoopCount(9), ThrowAwayCount(2)
      {
          IsDebug = !!::getenv("VI_OPT_DEBUG");
          M1DResults.resize(LoopCount);
          ElapsedTimes.resize(LoopCount);
          if ( LtxSoftwareUnitTest ) {
              ExpectedValues = 0;
          }

      }

      // Destructor
      ~VI_OPT() {}

      // Get a reference to test result container
      FloatM1D &GetResultsContainer(unsigned int count)
      {
          assert(count < LoopCount);
          return M1DResults[count];
      }

      // Start timer after untimed test initialization
      void StartTimer()
      {
          LTXC::Cosmos::CpuTickTime startTime;
          StartTime = startTime;
      }

      // Stop timer after timed test execution
      void StopTimer()
      {
          assert(Count < LoopCount);
          ElapsedTimes[Count] = LTXC::Cosmos::CpuTickTime().time(StartTime);
          ++Count;
      }

      // Display for debug
      void Display()
      {
          if(!IsDebug) return;

          std::cout << "VI_OPT::Display"
                    << " TestName " << TestName
                    << " TestType " << VI_OPT_TEST_NAMES[TestType]
                    << " Pins " << Pins
                    << " ForceType " << ForceType
                    << " ForceValue " << ForceValue
                    << " ForceRange " << ForceRange
                    << " ClampMaxValue " << ClampMaxValue
                    << " ClampMinValue " << ClampMinValue
                    << " MeasureType " << MeasureType
                    << " MeasureRange " << MeasureRange
                    << " Samples " << Samples
                    << " SettlingDelay " << SettlingDelay
                    << " ExpectedValues " << ExpectedValues
                    << " Tolerance " << Tolerance
                    << " Sequence " << Sequence
                    << " LoopCount " << LoopCount
                    << " ThrowAwayCount " << ThrowAwayCount
                    << std::endl;
      }

      //----------------------------------------------------------------------
      // The following are called by VI_OPT_Checker
      //----------------------------------------------------------------------

      // Clear results between VI_OPT_TEST calls
      void Clear()
      {
          M1DResults.clear();
          M1DResults.resize(LoopCount);
          ElapsedTimes.clear();
          ElapsedTimes.resize(LoopCount);
          Count = 0;
      }

      // 1. Compute adjusted elapsed times after throwing away ThrowAwayCount measurements
      // 2. Compute average and standard deviation of the non-thrown-away adjusted elapsed times (for debug only)
      // 3. Compute median of the non-thrown-away adjusted elapsed times as testTime return value
      void Check(TestTime &testTime)
      {
          assert(TestType != VI_OPT_TEST_NONE);

          if(IsDebug) std::cout << "  VI_OPT::Check() TestName \"" << TestName << "\" TestType " << VI_OPT_TEST_NAMES[TestType] << std::endl;

          double AdjustedElapsedTimesAverage, AdjustedElapsedTimesMedian, AdjustedElapsedTimesStDev;
          std::vector<double> AdjustedElapsedTimes;

          CoutPrecision cop(3);
          for(int i(0); i < Count; ++i) {
              bool throwAway(i < ThrowAwayCount);
              double AdjustedElapsedTime = ElapsedTimes[i] - SettlingDelay;
              if(IsDebug) {
                  M1DResults[i].SetUnits("");
                  std::cout << "    Loop " << i
                            << std::scientific // sticky
                            << " ElapsedTime = " << ElapsedTimes[i]
                            << " AdjustedElapsedTime = " << AdjustedElapsedTime
                            << (throwAway ? " Throwing away results" : " Using results        ")
                            << " M1DResults = " << M1DResults[i]
                            << std::endl;

                  std::cout.unsetf(std::ios_base::floatfield);
              }

              if(throwAway)
                  continue;

              AdjustedElapsedTimes.push_back(AdjustedElapsedTime);
          }
          assert(AdjustedElapsedTimes.size() > 1);

          double sum = std::accumulate(AdjustedElapsedTimes.begin(), AdjustedElapsedTimes.end(), 0.0);
          AdjustedElapsedTimesAverage = sum / AdjustedElapsedTimes.size();
          std::vector<double> diff(AdjustedElapsedTimes.size());
          std::transform(AdjustedElapsedTimes.begin(), AdjustedElapsedTimes.end(), diff.begin(), std::bind2nd(std::minus<double>(), AdjustedElapsedTimesAverage));
          double sq_sum = std::inner_product(diff.begin(), diff.end(), diff.begin(), 0.0);
          AdjustedElapsedTimesStDev = std::sqrt(sq_sum / (AdjustedElapsedTimes.size()-1)); // Uses Bessel's correction (denominator = (n-1) instead of n) to match Excel StDev
          AdjustedElapsedTimesMedian = FindMedian(AdjustedElapsedTimes);

          if(IsDebug) {
              std::cout
                  << std::scientific  // sticky
                  << "    " << TestName << " AdjustedElapsedTimesAverage = " << AdjustedElapsedTimesAverage << std::endl
                  << "    " << TestName << " AdjustedElapsedTimesMedian  = " << AdjustedElapsedTimesMedian << std::endl
                  << "    " << TestName << " AdjustedElapsedTimesStDev   = " << AdjustedElapsedTimesStDev << std::endl
                  << std::endl;

              std::cout.unsetf(std::ios_base::floatfield);
          }

          testTime.first  = TestType;
          testTime.second = AdjustedElapsedTimesMedian;
      }

  private:

      double FindMedian(std::vector<double> v) // pass by value to leave original vector unmodified
      {
          const auto b = v.begin();
          const auto e = v.end();

          // Find the two middle positions (they will be the same if size is odd)
          const auto i1 = b + (v.size()-1) / 2;
          const auto i2 = b +  v.size()    / 2;

          // Partial sort to place the correct elements at those indexes (it's okay to modify the vector,
          // as we've been given a copy; otherwise, we could use std::partial_sort_copy to populate a
          // temporary vector).
          std::nth_element(b, i1, e);
          std::nth_element(i1, i2, e);
          
          return 0.5 * (*i1 + *i2);
      }
  };

  //--------------------------------------------------------------------------
  class VI_OPT_Checker
  {
  private:
      std::vector<VI_OPT> VI_OPTs;

      struct NamedTestResult
      {
          std::string TestName;
          double PerCentImprovement;

          NamedTestResult(std::string testName, double perCentImprovement)
              : TestName(testName), PerCentImprovement(perCentImprovement)
          {}
      };
      std::vector<NamedTestResult> NamedTestResults;

  public:
      VI_OPT_Checker() {}

      void AddAndClear(VI_OPT &vo)
      {
          VI_OPTs.push_back(vo); // Save copy
          vo.Clear();
      }
      
      void CheckAndClear()
      {
          // Check
          assert(VI_OPTs.size() == 3);

          std::string testName(VI_OPTs.begin()->TestName);
          double VIAtomicElapsedTime(-1.0), DCTestScalarElapsedTime(-1.0); //, DCTestNonScalarElapsedTime(-1);

          for(auto itr(VI_OPTs.begin()), etr(VI_OPTs.end()); itr != etr; ++itr) {
              VI_OPT::TestTime testTime;
              itr->Check(testTime);
              switch(testTime.first) {
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC :
                  VIAtomicElapsedTime = testTime.second;
                  break;
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR :
                  DCTestScalarElapsedTime = testTime.second;
                  break;
              case VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR :
//                  DCTestNonScalarElapsedTime = testTime.second;
                  break;
              default :
                  assert(false);
              }
          }


          double perCentImprovement = 100.0*(VIAtomicElapsedTime-DCTestScalarElapsedTime)/VIAtomicElapsedTime;
          std::cout << "Elapsed time improvement = " << perCentImprovement << "%" << std::endl;

          NamedTestResults.push_back(NamedTestResult(testName, perCentImprovement)); 

          // Clear
          VI_OPTs.clear();
      }

      void CheckAverage()
      {
          IMPORT_UT_CONTEXT();
          assert(NamedTestResults.size() > 0);

          int numTests(NamedTestResults.size());

          std::stringstream tests;
          double perCentImprovementAverage(0.0);
          for(auto itr(NamedTestResults.begin()), etr(NamedTestResults.end()); itr != etr; ++itr) {
              tests  << "  " << itr->TestName << " (" << itr->PerCentImprovement << "%)" << std::endl;
              perCentImprovementAverage += itr->PerCentImprovement;
          }
          perCentImprovementAverage /= numTests;

          std::stringstream ss;
          std::cout << "Average test time improvement of the following " << numTests << " tests is " << perCentImprovementAverage << "%" << std::endl
                    << tests.str()
                    << std::endl;
          
          if(!isSim())
              CHECK(perCentImprovementAverage >= 20.0);

          NamedTestResults.clear();
          VI_OPTs.clear();
      }
  };

  VI_OPT_Checker g_vo_checker;

  //--------------------------------------------------------------------------
  void UntimedInitialization(VI_OPT &vo)
  {
      VI.Initialize(vo.Pins);
      VI.InitializeMeasure(vo.Pins);

      // Workaround. See SPR174484 "PMVIx: VI.Initialize and VI.InitializeMeasure do not initialize samples average count"
      VI.SetSamplesAverageCount(vo.Pins, 1);
      VI.Disconnect(vo.Pins, TRUE);

      VI.ForceV(vo.Pins, vo.ForceValue*1.01); // A slightly different value to force the SERIALIZER to iterate
  }

  //--------------------------------------------------------------------------
  // Run the VI_OPT tests
  void Execute(VI_OPT &vo)
  {
      IMPORT_UT_CONTEXT();

      vo.Display();

      // Shared variables
      FloatM SimulatedValueM(UTL_VOID);

      // Use these for DCTEST NONSCALAR APIs
      FloatM1D            SimulatedValueM1D  (vo.Pins.GetNumPins(), SimulatedValueM);
      VIForceTypeS        ForceType          (vo.ForceType);
      FloatM1D            ForceValue         (vo.Pins.GetNumPins(), vo.ForceValue);
      FloatM1D            ForceRange         (vo.Pins.GetNumPins(), vo.ForceRange);
      VIMeasureTypeS      MeasureType        (vo.MeasureType);
      FloatM1D            MeasureRange       (vo.Pins.GetNumPins(), vo.MeasureRange);
      FloatM1D            ClampMaxValue      (vo.Pins.GetNumPins(), vo.ClampMaxValue);
      FloatM1D            ClampMinValue      (vo.Pins.GetNumPins(), vo.ClampMinValue);
      MeasureMethodS      MeasureMethod      (MEASURE_PARALLEL);
      OptimizationMethodS OptimizationMethod (OPTIMIZE_FOR_SPEED);
      VIConnectSequenceS  Sequence           (VI_NO_BREAK);
      FloatS              SettlingDelay      (vo.SettlingDelay);
      FloatM1D            MeasureDelay       (vo.Pins.GetNumPins(), 8.804e-05); // min delay
      UnsignedM1D         Average            (vo.Pins.GetNumPins(), vo.Samples);

     utl_IPinML iPins = UTL_GetInternalPinML(vo.Pins);
     utl_IPinMLIter pinItr = iPins.Begin();
     utl_IRFloatM1DIter expValIter(vo.ExpectedValues, pinItr);
    

      // Test VI atomic commands
      vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_ATOMIC;
      for(int count(0); count < vo.LoopCount; ++count) {

          if(vo.IsDebug) {
              std::cout << "----------------------------------------------" << std::endl
                        << "Execute vo.TestType = " << vo.VI_OPT_TEST_NAMES[vo.TestType]
                        << " count = " << count
                        << std::endl;
          }

          // Untimed Initialization
          UntimedInitialization(vo);
          FloatM1D &M1DResults(vo.GetResultsContainer(count));

          vo.StartTimer();

          // Timed initialization
          // VI.ClearMeasurements(vo.Pins); // called internally by VI.MeasureVAverage

          // Timed Connection
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Gate(vo.Pins, VI_GATE_ON);

          // Timed Force
          VI.Force(vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue);
          TIME.Wait(vo.SettlingDelay);

          // Timed Measure setup
          VI.SetMeasureSamples(vo.Pins, vo.Samples );
          if(vo.MeasureType == VI_MEASURE_V)
              VI.SetMeasureVRange(vo.Pins, vo.MeasureRange);
          else
              VI.SetMeasureIRange(vo.Pins, vo.MeasureRange);

          // Timed Measure
          if(vo.MeasureType == VI_MEASURE_V)
              VI.MeasureVAverage(vo.Pins, M1DResults, SimulatedValueM);
          else
              VI.MeasureIAverage(vo.Pins, M1DResults, SimulatedValueM);

          // Timed Disconnect
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Disconnect(vo.Pins);

          vo.StopTimer();

          if(count < vo.ThrowAwayCount)
              continue;

          // Check measurement result
          for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
              int pinIndex = 0;
              for (pinItr = iPins.Begin(*siteItr); !pinItr.End(); ++pinItr) {
                  CHECK_CLOSE(vo.ExpectedValues[*siteItr][pinIndex], M1DResults[*siteItr][pinIndex], vo.Tolerance[*siteItr][pinIndex]);
                  pinIndex++;
              }
          }
      }

      g_vo_checker.AddAndClear(vo);

      // Test DCTEST SCALAR commands
      vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_SCALAR;
      for(int count(0); count < vo.LoopCount; ++count) {

          if(vo.IsDebug) {
              std::cout << "----------------------------------------------" << std::endl
                        << "Execute vo.TestType = " << vo.VI_OPT_TEST_NAMES[vo.TestType]
                        << " count = " << count
                        << std::endl;
          }

          // Untimed Initialization
          UntimedInitialization(vo);
          FloatM1D &M1DResults(vo.GetResultsContainer(count));

          vo.StartTimer();

          // Timed initialization
          // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure

          // Timed Connection
          // Performed by DCTEST.Measure

          // Timed Force
          // Performed by DCTEST.Measure

          // Timed Measure setup
          // Performed by DCTEST.Measure

          // Timed Measure
          // Performed by DCTEST.Measure

          // Timed CFM
                    DCTEST.Measure (vo.Pins, vo.ForceType, vo.ForceValue, vo.ForceRange, vo.ClampMaxValue, vo.ClampMinValue, 
                                    vo.MeasureType, vo.MeasureRange, vo.Samples, vo.SettlingDelay, vo.Sequence, M1DResults, SimulatedValueM);


          // Timed Disconnect
          // Performed by DCTEST.Measure

          vo.StopTimer();

          if(count < vo.ThrowAwayCount)
              continue;

          for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
              int pinIndex = 0;
              for (pinItr = iPins.Begin(*siteItr); !pinItr.End(); ++pinItr) {
                  if (M1DResults[*siteItr].GetSize() != 0)
                  CHECK_CLOSE(vo.ExpectedValues[*siteItr][pinIndex], M1DResults[*siteItr][pinIndex], vo.Tolerance[*siteItr][pinIndex]);
                  pinIndex++;
              }
          }
      }


      g_vo_checker.AddAndClear(vo);

      // Test DCTEST NONSCALAR commands
      vo.TestType = VI_OPT::VI_OPT_TEST::VI_OPT_TEST_DCTEST_NONSCALAR;
      for(int count(0); count < vo.LoopCount; ++count) {

          if(vo.IsDebug) {
              std::cout << "----------------------------------------------" << std::endl
                        << "Execute vo.TestType = " << vo.VI_OPT_TEST_NAMES[vo.TestType]
                        << " count = " << count
                        << std::endl;
          }

          // Untimed Initialization
          UntimedInitialization(vo);
          FloatM1D &M1DResults(vo.GetResultsContainer(count));

          vo.StartTimer();

          // Timed initialization
          // VI.ClearMeasurements(vo.Pins);  // called internally by DCTEST.Measure

          // Timed Connection
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Connect(vo.Pins, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Gate(vo.Pins, VI_GATE_ON);

          // Timed Force
          // Performed by DCTEST.Measure

          // Timed Measure setup
          DCTEST.Setup   (vo.Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue);

          // Timed Measure
          DCTEST.Measure (vo.Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, M1DResults, SimulatedValueM1D);

          // Timed Disconnect
          VI.Gate(vo.Pins, VI_GATE_OFF_LOZ);
          VI.Disconnect(vo.Pins);

          vo.StopTimer();

          if(count < vo.ThrowAwayCount)
              continue;

          // Check measurement result
          for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
              int pinIndex = 0;
              for (pinItr = iPins.Begin(*siteItr); !pinItr.End(); ++pinItr) {
                  if (M1DResults[*siteItr].GetSize() != 0)
                  CHECK_CLOSE(vo.ExpectedValues[*siteItr][pinIndex], M1DResults[*siteItr][pinIndex], vo.Tolerance[*siteItr][pinIndex]);
                  pinIndex++;
              }
          }
      }

      g_vo_checker.AddAndClear(vo);

      // Initialize
      VI.Initialize(vo.Pins);

  }


}; // namespace



#if TEST_VI_OPT_FVMV
TEST(VI_OPT_FVMV)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    

    // Shared variables
    PinML pins("pin1+pin2+pin3+pin4"); // all use my_pt 
    FloatM1D  expectedValues(pins.GetNumPins(), 1.5);
    FloatM1D  tolerance(pins.GetNumPins(), 0.2);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_V,                 // ForceType
              1.5,                        // Force Voltage
              2.0,                        // Force Voltage Range
              100e-3,                     // ClampMax Current
              -100e-3,                    // ClampMin Current
              VI_MEASURE_V,               // MeasureType
              2.0,                        // Voltage MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValues,             // Expected Voltage
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();
}

#endif // TEST_VI_OPT_FVMV

#if TEST_VI_OPT_FVMI_NONGANGED
TEST(VI_OPT_FVMI_NONGANGED)
{
    TestMsg tm(__PRETTY_FUNCTION__);


    // Shared variables
    PinML pins("pin1+pin2+pin3+pin4");

    double resistance(3.92e6);
    double vForce(0.9);
    double expectedValueS1(vForce/3.92e6);
    double toleranceS1(expectedValueS1 * 0.1);
    double iClampMax = expectedValueS1 *1.3;
    double iClampMin = -expectedValueS1 *1.3;

    double expectedValueS2(vForce/22.0e6);
    double toleranceS2(expectedValueS2 * 0.1);

    FloatM1D  expectedValues(pins.GetNumPins(), expectedValueS1);
    expectedValues[SITE_1][1] = 0;              // no resistor on this channel
    expectedValues[SITE_1][2] = iClampMax;      // measure current clamped at iClampMax
    expectedValues[SITE_1][3] = 0;              // no resistor on this channel  
    expectedValues[SITE_2][0] = expectedValueS2;
    expectedValues[SITE_2][1] = 0;              // no resistor on this channel
    expectedValues[SITE_2][2] = iClampMax;      // measure current clamped at iClampMax
    expectedValues[SITE_2][3] = 0;              // no resistor on this channel

    FloatM1D  tolerance(pins.GetNumPins(), toleranceS1);
    tolerance[SITE_1][1] = iClampMax*0.1;;
    tolerance[SITE_1][2] = iClampMax*0.1;
    tolerance[SITE_1][3] = iClampMax*0.1;
    tolerance[SITE_2][0] = toleranceS2;;
    tolerance[SITE_2][1] = iClampMax*0.1;
    tolerance[SITE_2][2] = iClampMax*0.1;
    tolerance[SITE_2][3] = iClampMax*0.1;

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_V,                 // ForceType
              vForce,                     // Force Voltage
              2.0,                        // Force Voltage Range
              iClampMax,                  // ClampMax Current
              iClampMin,                  // ClampMin Current
              VI_MEASURE_I,               // MeasureType
              iClampMax,                  // Current MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValues,             // Expected Current Value
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT);  // Sequence
    //              true);                      // old test the first pin (the current clamp limits the other pins)

    Execute(vo);
    g_vo_checker.CheckAndClear();


}
#endif // TEST_VI_OPT_FVMI_NONGANGED

#if TEST_VI_OPT_FVMI_GANGED
TEST(VI_OPT_FVMI_GANGED)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    Sites save_sites = ActiveSites;
    if ( !LtxSoftwareUnitTest ) {
        RunTime.SetActiveSites(SITE_1);
    }

    // Shared variables
    PinML pins("pinGroupGangBy2");

    double resistance(50.0);
    double vForce(19);
    double expectedValue(vForce/resistance);
    double toleranceS1(expectedValue * 0.1);
    double iClampMax = expectedValue *1.3;
    double iClampMin = -expectedValue *1.3;
    FloatM1D  expectedValues(pins.GetNumPins(), expectedValue);
    FloatM1D  tolerance(pins.GetNumPins(), toleranceS1);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_V,                 // ForceType
              vForce,                     // Force Voltage
              20.0,                       // Force Voltage Range
              iClampMax,                  // ClampMax Current
              iClampMin,                  // ClampMin Current
              VI_MEASURE_I,               // MeasureType
              iClampMax,                  // Current MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValues,             // Expected Current
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();

    if ( !LtxSoftwareUnitTest ) {
        RunTime.SetActiveSites(save_sites);
    }
}
#endif // TEST_VI_OPT_FVMI_GANGED


#if TEST_VI_OPT_FIMI_NONGANGED
TEST(VI_OPT_FIMI_NONGANGED)
{

    Sites save_sites = ActiveSites;

    TestMsg tm(__PRETTY_FUNCTION__);
    PinML pins("pinGroupOdd1");
    FloatM1D  expectedValues(pins.GetNumPins(), 1.5e-6);
    FloatM1D  tolerance(pins.GetNumPins(), 0.0015);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_I,                 // ForceType
              1.5e-6,                     // Force Current Value
              3e-6,                       // Force Current Range
              35.0,                       // ClampMax Voltage
              -35.0,                      // ClampMin Voltage
              VI_MEASURE_I,               // MeasureType
              3e-6,                       // Current MeasureRange
              10,                         // Samples1
              0.1,                        // SettlingDelay
              expectedValues,             // Expected Current
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();

}
#endif // TEST_VI_OPT_FIMI_NONGANGED

#if TEST_VI_OPT_FIMI_GANGED
TEST(VI_OPT_FIMI_GANGED)
{
    Sites save_sites = ActiveSites;
    if ( !LtxSoftwareUnitTest ) {
        RunTime.SetActiveSites(SITE_1);
    }

    TestMsg tm(__PRETTY_FUNCTION__);
    PinML pins("pinGroupGangBy2");
    FloatM1D  expectedValues(pins.GetNumPins(), 0.37);
    FloatM1D  tolerance(pins.GetNumPins(), 0.037);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_I,                 // ForceType
              0.37,                       // Force Current Value
              0.6,                        // Force Current Range
              19.5,                       // ClampMax Voltage 
              -19.5,                      // ClampMin Voltage
              VI_MEASURE_I,               // MeasureType
              0.6,                        // Current MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValues,             // Expected Current
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();

    if ( !LtxSoftwareUnitTest ) {
        RunTime.SetActiveSites(save_sites);
    }
}
#endif // TEST_VI_OPT_FIMI_GANGED

#if TEST_VI_OPT_FIMV_NONGANGED
TEST(VI_OPT_FIMV_NONGANGED)
{

    Sites save_sites = ActiveSites;
    if ( !LtxSoftwareUnitTest ) {
        RunTime.SetActiveSites(SITE_1);
    }

    TestMsg tm(__PRETTY_FUNCTION__);

    PinML pins("pin3");
    double resistance(5.0e3);
    double iForce(0.001);
    double expectedValue(iForce*resistance);
    double toleranceS1(expectedValue * 0.1);
    double vClampMax = expectedValue *1.3;
    double vClampMin = -expectedValue *1.3;
    FloatM1D  expectedValues(pins.GetNumPins(), expectedValue);
    FloatM1D  tolerance(pins.GetNumPins(), toleranceS1);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_I,                 // ForceType
              iForce,                     // ForceValue
              0.003,                      // ForceRange
              vClampMax,                  // ClampMaxValue ignored
              vClampMin,                  // ClampMinValue ignored
              VI_MEASURE_V,               // MeasureType
              10.0,                       // MeasureRange
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValues,             // ExpectedValue
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();

    if ( !LtxSoftwareUnitTest ) {
        RunTime.SetActiveSites(save_sites);
    }
}
#endif // TEST_VI_OPT_FIMV_NONGANGED

#if TEST_VI_OPT_FIMV_GANGED
TEST(VI_OPT_FIMV_GANGED)
{

    Sites save_sites = ActiveSites;
    if ( !LtxSoftwareUnitTest ) {
        RunTime.SetActiveSites(SITE_1);
    }

    TestMsg tm(__PRETTY_FUNCTION__);

    PinML pins("pinGroupGangBy2");

    double resistance(50.0);
    double iForce(0.04);
    double expectedValue(iForce*resistance);
    double toleranceS1(expectedValue * 0.1);
    double vClampMax = expectedValue *1.3;
    double vClampMin = -expectedValue *1.3;
    FloatM1D  expectedValues(pins.GetNumPins(), expectedValue);
    FloatM1D  tolerance(pins.GetNumPins(), toleranceS1);

    VI_OPT vo(TestName(__PRETTY_FUNCTION__),
              pins,                       // Pins
              VI_FORCE_I,                 // ForceType
              iForce,                     // Force Current
              0.06,                       // Force Current Range
              vClampMax,                  // ClampMax Voltage
              vClampMin,                  // ClampMin Voltage
              VI_MEASURE_V,               // MeasureType
              10.0,                       // Measure Voltage Range
              10,                         // Samples
              0.1,                        // SettlingDelay
              expectedValues,             // Expected Voltage
              tolerance,                  // Tolerance
              VI_CONNECT_AND_DISCONNECT); // Sequence

    Execute(vo);
    g_vo_checker.CheckAndClear();

    if ( !LtxSoftwareUnitTest ) {
        RunTime.SetActiveSites(save_sites);
    }
}
#endif // TEST_VI_OPT_FIMV_GANGED

#ifdef TEST_VI_OPT_CHECK_AVERAGE
TEST(VI_OPT_CHECK_AVERAGE)
{
  if ( LtxSoftwareUnitTest ) {
    TestHeader("Skipping VI_OPT_CHECK_AVERAGE");
    return;
  }
    printf("Start! TEST(VI_OPT_CHECK_AVERAGE)\n");
    g_vo_checker.CheckAverage();
}
#endif

#ifdef TEST_CFM_CONNECT
TEST(CFM_Connect)
{

  // run on EUT only
  if ( !LtxSoftwareUnitTest ) {
    TestHeader("Skipping CFM_NEGATIVE");
    return;
  }
    printf("Start! TEST(CFM_Connect)\n");

    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML pin3("pin3");
    PinML pin4("pin4");
    PinML allPins(pin1+pin2+pin3+pin4);

    FloatM1D M1DResults;    
    FloatM SimulatedValueM(UTL_VOID);

    VI.Initialize(allPins);

    // Make different connections per pin.
    VI.Gate(pin1, VI_GATE_OFF_LOZ);
    VI.Connect(pin1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pin1, VI_GATE_ON);

    VI.Gate(pin2, VI_GATE_OFF_LOZ);
    VI.Connect(pin2, VI_TO_DUT, VI_MODE_REMOTE); 
    VI.Gate(pin2, VI_GATE_ON);

    VI.Gate(pin3, VI_GATE_OFF_HIZ);
    VI.Connect(pin3, VI_TO_DUT, VI_MODE_THROUGH);
    VI.Gate(pin3, VI_GATE_OFF_HIZ);

    VI.Gate(pin4, VI_GATE_OFF_HIZ);
    VI.Connect(pin4, VI_TO_DUT, VI_MODE_VM);
    VI.Gate(pin4, VI_GATE_OFF_HIZ);

    // Expect error "Not allowed to gate connect as VI_MODE_THROUGH or VI_MODE_VM."
    DCTEST.Measure(allPins, VI_FORCE_V, 1.0,2.5,1.0,-0.1,VI_MEASURE_V,10.0,1,0.1,VI_CONNECT_AND_DISCONNECT,M1DResults,SimulatedValueM);

    VI.Disconnect(allPins);

    DCTEST.Measure(allPins, VI_FORCE_V, 1.0,2.5,1.0,-0.1,VI_MEASURE_V,10.0,1,0.1,VI_CONNECT_AND_DISCONNECT,M1DResults,SimulatedValueM);
}
#endif // TEST_CFM_CONNECT


#ifdef TEST_CFM_MeasureGangedFVMI
TEST(CFM_MeasureGangedFVMI)
{
  // run both on simulator and tester
  TestHeader("CFMMeasureGangedFVMI");

  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroupGangBy2");

  double vForce = 19.0;
  double vRange = 20.0;
  double resistance = 50.; // pin5  CH_0   50 Ohms
  double iExpected =  vForce/resistance;
  double iResolution = iExpected * 0.1;
  double iClamp = iExpected * 1.3;
  if ( LtxSoftwareUnitTest ) {
      iExpected =0;
  }

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

//   VI.SetClampsI(pins, iClampsM1D);
// //  VI.SetClampsI(pins, 0.0003);
//   VI.ForceV(pins, vForce, vRange);

//   FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);
//   VI.SetMeasureSamples( pins, 8   );
//   VI.SetMeasureDelay  ( pins, 100e-6  + 1.0e-3);
//   VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
//   VI.SetMeasureIRange ( pins, iClampsM1D );

//   VI.ClearMeasurements( pins );

//   FloatM1D  result2;
//   VI.MeasureIAverage( pins, result2, iExpectedM1D);
//   //      VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
//   //      VI.ReadMeasureAverage(pins, result2, iExpectedM1D);


  FloatM    SimulatedValueM(UTL_VOID);
  FloatM1D  SimulatedValueM1D  (pins.GetNumPins(), SimulatedValueM);
  FloatM1D  result2;
  DCTEST.Measure (pins, VI_FORCE_V, vForce, vRange, iClamp, -iClamp, 
                  VI_MEASURE_I, iClamp, 1400, 100e-6  + 1.0e-3, VI_NO_CONNECT, result2, SimulatedValueM);
  
  CHECK_CLOSE(iExpected, result2[SITE_1], iResolution);
  

  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins);

//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_GANGED_MI_RANGE, VI1_DEFAULT_GANGED_ICLAMP, -VI1_DEFAULT_GANGED_ICLAMP, UTL_VOID);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_CFM_MeasureGangedFVWithClampsMI
TEST(CFM_MeasureGangedFVWithClampsMI)
{
  // run both on simulator and tester
  TestHeader("CFMMeasureGangedFVWithClampsMI");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroupGangBy2");

  double vForce = 20.0;
  double vRange = 20.0;
  double resistance = 50.; // pin5  CH_0   50 Ohms
  double iExpected =  vForce/resistance;
  double iClamp = iExpected * 0.8;
  double iResolution = iClamp * 0.1;
  iExpected = iClamp;
  if ( LtxSoftwareUnitTest ) {
      iExpected =0;
  }

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

//   VI.SetClampsI(pins, iClampsM1D);
// //  VI.SetClampsI(pins, 0.0003);
//   VI.ForceV(pins, vForce, vRange);

//   FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);

//   VI.SetMeasureSamples( pins, 8   );
//   VI.SetMeasureDelay  ( pins, 100e-6 );
//   VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
//   VI.SetMeasureIRange ( pins, iClampsM1D );
//   VI.MeasureIAverage( pins, result2, iClampsM1D);


  FloatM    SimulatedValueM(UTL_VOID);
  FloatM1D  SimulatedValueM1D  (pins.GetNumPins(), SimulatedValueM);
  FloatM1D  result2;
  DCTEST.Measure (pins, VI_FORCE_V, vForce, vRange, iClamp, -iClamp, 
                  VI_MEASURE_I, iClamp, 8, 100e-6, VI_NO_CONNECT, result2, SimulatedValueM);


  CHECK_CLOSE(iExpected, result2[SITE_1], iResolution);

  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins);


//
//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pins, VI1_DEFAULT_FORCETYPE, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE, VI1_DEFAULT_GANGED_MI_RANGE, VI1_DEFAULT_GANGED_ICLAMP, -VI1_DEFAULT_GANGED_ICLAMP, UTL_VOID);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_CFM_MeasureGangedFIMI
TEST(CFM_MeasureGangedFIMI)
{
  // run both on simulator and tester
  TestHeader("CFMMeasureGangedFIMI");

//  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);

  PinML pins("pinGroupGangBy2");


  double iForce =  0.37;
  double iRange = 0.6;;
  double resistance = 50.; // pin5  CH_0   50 Ohms
  double iExpected =  iForce;
  double iResolution = iExpected * 0.1;
  double vClamp = 19.5;
  if ( LtxSoftwareUnitTest ) {
      iExpected =0;
  }


  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

//   VI.SetClampsV(pins, 19.5, -19.5);
// //  VI.SetClampsI(pins, 0.0003);
//   VI.ForceI(pins, iForce, iRange);

//   FloatM1D    filterNumM1D  (pins.GetNumPins(), 5000.0);

//   VI.SetMeasureSamples( pins, 8   );
//   VI.SetMeasureDelay  ( pins, 100e-6 );
//   VI.SetMeasureFilter ( pins, VI_FILTER_LOW_PASS, 5000.0 );
//   VI.SetMeasureIRange ( pins, 0.6 );

//   VI.MeasureIAverage( pins, result2, iExpectedM1D);


  FloatM    SimulatedValueM(UTL_VOID);
  FloatM1D  SimulatedValueM1D  (pins.GetNumPins(), SimulatedValueM);
  FloatM1D  result2;
  DCTEST.Measure (pins, VI_FORCE_I, iForce, iRange, vClamp, -vClamp, 
                  VI_MEASURE_I, 0.6, 8, 100e-6, VI_NO_CONNECT, result2, SimulatedValueM);
  CHECK_CLOSE(iExpected, result2[SITE_1], iResolution);


  VI.Gate(pins, VI_GATE_OFF_LOZ );
  VI.Disconnect( pins);


//  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
  // restore pins back to their defaults
  VI.Force(pins, VI_FORCE_I, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_GANGED_IRANGE, VI1_DEFAULT_VCLAMP, -VI1_DEFAULT_VCLAMP);
  VI.ForceV(pins, VI1_DEFAULT_FORCE_VAL, VI1_DEFAULT_VRANGE);
  VI.SetMeasureIRange (pins, VI1_DEFAULT_GANGED_MI_RANGE);
  VI.SetMeasureSamples(pins, VI1_MIN_MEASURE_SAMPLES);
  VI.SetMeasureDelay  (pins, VI1_MIN_MEASURE_DELAY);
  VI.SetMeasureFilter (pins, VI_FILTER_BYPASS, VI1_DEFAULT_FILTER_SETTING);
  VI.SetMeasureMethod( MEASURE_PARALLEL );
}
#endif

#ifdef TEST_SPR185273
TEST(Simple_SPR185273)
{
    TestHeader("Simple_SPR185273");

    PinML pin8a("pin8a");
    PinML pin8b("pin8b");
    PinML pin8c("pin8c");
    PinML pin8d("pin8d");
    PinML pin8alt("pin8alt");
    PinML allCh8Pins(pin8a+pin8b+pin8c+pin8d+pin8alt);

    // Test1: Connect pin8a. Check only pin8a is connected, others are disconnected.    
    VI.Connect(pin8a, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin8a));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(allCh8Pins-pin8a));
    VI.Disconnect(pin8a);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(allCh8Pins));
}

TEST(Complex_SPR185273)
{
    TestHeader("Complex_SPR185273");

    PinML pin8a("pin8a");
    PinML pin8b("pin8b");
    PinML pin8c("pin8c");
    PinML pin8d("pin8d");
    PinML pin8alt("pin8alt");
    PinML pin16a("pin16a");
    PinML pin16b("pin16b");
    PinML pin16c("pin16c");
    PinML pin16d("pin16d");
    PinML pin16alt("pin16alt");
    PinML Ch8Ch16pins(pin8a+pin8b+pin8c+pin8d+pin8alt+pin16a+pin16b+pin16c+pin16d+pin16alt);
    PinML pin8a16b("pin8a16b");

    ConnectPathTestStruct testloop[] = {
        //Description               VI.Con          MATRIX.Con        MATRIX.Discon       VI.Discon       ConExp         DiscExp   
        {"1a. Connect 8A,16A",      pin8a+pin16a,   "",               "",                 "",             pin8a+pin16a,  Ch8Ch16pins-pin8a-pin16a},
        {"1b. Disconnect 8A,16A",   "",             "",               "",                 pin8a+pin16a,   "",            Ch8Ch16pins},
        {"2a. Connect 8A",          pin8a,          "",               "",                 "",             pin8a,         Ch8Ch16pins-pin8a},
        {"2b. Connect 8B",          pin8b,          "",               "",                 "",             pin8b,         Ch8Ch16pins-pin8b},
        {"2c. Disconnect 8A",       "",             "",               "",                 pin8a,          "",            Ch8Ch16pins},
        {"3a. Connect 8A,16A",      pin8a+pin16a,   "",               "",                 "",             pin8a+pin16a,  Ch8Ch16pins-pin8a-pin16a},
        {"3b. Connect 8C",          pin8c,          "",               "",                 "",             pin8c+pin16a,  Ch8Ch16pins-pin8c-pin16a},
        {"3c. Disconnect 8C,16A",   "",             "",               "",                 pin8c+pin16a,   "",            Ch8Ch16pins},
        {"4a. Con8A,16A, Matrix Discon 8A", pin8a+pin16a, "",         pin8a,              "",             pin16a,        Ch8Ch16pins-pin16a},
        {"5a. Matrix Con 5C",       "",             pin16c,           "",                 "",             pin16a+pin16c, Ch8Ch16pins-pin16a-pin16c},
        {"5A. Matrix Discon 16A",   "",             "",               pin16a,              "",            pin16c,        Ch8Ch16pins-pin16c},
        {"6b. Disconnect 5C",       "",             "",               "",                 pin16c,         "",            Ch8Ch16pins},
        {"7a. Con8A, Matrix Con8B", pin8a,          pin8b,            "",                 "",             pin8a+pin8b,   Ch8Ch16pins-pin8a-pin8b},
        {"8a. Connect 8A16B",       pin8a16b,       "",               "",                 "",             pin8a16b,      Ch8Ch16pins-pin8a-pin16b},
        {"8b. Disconnect 8A16B",    "",             "",               "",                 pin8a16b,       "",            pin8a16b}
    };

    for(int idx = 0; idx < (sizeof(testloop)/sizeof(ConnectPathTestStruct)); idx++) {
        SubTestHeader(testloop[idx].description);
        //std::cout << "ConnectPin:" << testloop[idx].viConnectPins << "\n";
        //std::cout << "Matrix Connect Pin:" << testloop[idx].matrixConnectPins << "\n";
        //std::cout << "Matrix Disconnect Pin:" << testloop[idx].matrixDisconnectPins << "\n";
        //std::cout << "DisConnectPin:" << testloop[idx].viDisconnectPins << "\n";
        //std::cout << "Connect Exp Pins:" << testloop[idx].connectedExpect << "\n";
        //std::cout << "Disconnect Exp Pins:" << testloop[idx].disconnectedExpect << "\n";

        VI.Connect(testloop[idx].viConnectPins, VI_TO_DUT, VI_MODE_REMOTE);
        MATRIX.Connect(testloop[idx].matrixConnectPins);
        MATRIX.Disconnect(testloop[idx].matrixDisconnectPins);
        VI.Disconnect(testloop[idx].viDisconnectPins);

        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(testloop[idx].connectedExpect));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(testloop[idx].disconnectedExpect));
    }

    //Test9. Disconnect pin8a & pin16a with instrToMatrix as true. Check Matrix.GetConnectState are still CONNECT_ON
    SubTestHeader("9. Disconnect pin8a & pin16a with instrToMatrix as true");
    VI.Connect(pin8a+pin16a, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect(pin8c, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Disconnect(pin8a, true);
    VI.Disconnect(pin16a, true);
    CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pin8a));
    CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(pin16a));
    CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(pin8c));
    MATRIX.Disconnect(pin16a);
    MATRIX.Disconnect(pin8c);
}

TEST(SPR185273_Supplement)
{
    TestHeader("SPR185273_Supplement");

    PinML pin8a("pin8a");
    PinML pin8b("pin8b");
    PinML pin8c("pin8c");
    PinML pin8d("pin8d");
    PinML pin8alt("pin8alt");

    //Test1. Connect Pin8A with VI_MODE_LOCAL, Check ConnectDZMode for all pins are VI_MODE_LOCAL 
    VI.Connect(pin8a, VI_TO_DUT, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pin8a+pin8b+pin8c+pin8d+pin8alt));
    VI.Disconnect(pin8a);

    //Test2. Connect Pin8A with VI_MODE_REMOTE, Check ConnectDZMode is VI_MODE_REMOTE only for pin8A, others are UTL_VOID_VALUE
    VI.Connect(pin8a, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pin8a));
    CHECK_EQUAL(VI.GetConnectDZMode(pin8b+pin8c+pin8d+pin8alt), (int)UTL_VOID_VALUE);
    VI.Disconnect(pin8a);
}
#endif

#ifdef TEST_SetMeasureRange_SPR188535
TEST(SetMeasureRange_SPR188535) 
{

  if (LtxSoftwareUnitTest) {
    TestHeader("Skipping SetMeasureRange_SPR188535: Issue only occurs on HW");
    return;
  }

  TestHeader("SetMeasureRange_SPR188535");

  //Issue with the serializer incorrectly grouping pins

    PinM        VI1x_VI ("pin2");
    PinM        VI1x_VI2("pin4");

    FloatM      measI;
    FloatM      measI2;
 
    FloatM  Vdd  =  3.2;
    FloatM  VDD  =  6.6;
    FloatM  VDD2 = -6.6;

    //-------------------------
    //Part of Power Up function
    //-------------------------
    
    VI.Initialize(VI1x_VI+VI1x_VI2);
    
//    TestCase    VI1x_VI State     VI1x_VI2 State      VI.SetMeasureIRange     Pass/Fail
//    -----------------------------------------------------------------------------------
//    0           MeasureV          MeasureV            VI1x_VI+VI1x_VI2        Pass
//    1           MeasureI                                                      Failed before fix
//    2           MeasureV          MeasureI                                    Pass
//    3           MeasureI                                                      Pass
//    -----------------------------------------------------------------------------------
//    4           MeasureV          MeasureV            VI1x_VI2+VI1x_VI        Pass
//    5           MeasureI                                                      Pass
//    6           MeasureV          MeasureI                                    Failed before fix
//    7           MeasureI                                                      Pass
//    -----------------------------------------------------------------------------------
//    8           MeasureV          MeasureV            Individual Calls        Pass
//    9           MeasureI                                                      Pass
//    10          MeasureV          MeasureI                                    Pass
//    11          MeasureI                                                      Pass

    for(unsigned int iter = 0; iter < 12; ++iter){
        //VI1x_VI pin
        VI.Gate            (VI1x_VI, VI_GATE_OFF_LOZ);
        VI.Connect         (VI1x_VI, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetMeasureIRange(VI1x_VI, 300E-3);
        VI.Force           (VI1x_VI, VI_FORCE_V,Vdd,VDD, 300E-3, -300E-3);
        VI.Gate            (VI1x_VI, VI_GATE_ON);
        VI.SetMeasureVRange(VI1x_VI, 10.0); 
        if (iter & 0x1) VI.SetMeasureIRange(VI1x_VI, 300E-3); 
        
        TIME.Wait(0.5E-3);
        VI.ForceV(VI1x_VI,VDD);
    
        //VI1x_VI2 pin
        VI.Gate            (VI1x_VI2, VI_GATE_OFF_LOZ);
        VI.Connect         (VI1x_VI2, VI_TO_DUT,VI_MODE_LOCAL);
        VI.SetMeasureIRange(VI1x_VI2, 300E-3);
        VI.Force           (VI1x_VI2, VI_FORCE_V, VDD2, VDD2, 300E-3, -300E-3);
        VI.Gate            (VI1x_VI2, VI_GATE_ON);
        VI.SetMeasureVRange(VI1x_VI2, 10.0); 
        if (iter & 0x2)(VI.SetMeasureIRange(VI1x_VI2, 300E-3));  //comment out
    
        //---------------------------
        //Part of Device Current test
        //---------------------------
        VI.SetMeasureDelay  (VI1x_VI+VI1x_VI2, 100E-6);
        VI.SetMeasureSamples(VI1x_VI+VI1x_VI2, 10);
        
        if (iter < 4) VI.SetMeasureIRange (VI1x_VI+VI1x_VI2, 300E-6);
        if (iter & 0x4) VI.SetMeasureIRange (VI1x_VI2+VI1x_VI, 300E-6);
        if (iter & 0x8){
            VI.SetMeasureIRange (VI1x_VI, 300E-6);
            VI.SetMeasureIRange (VI1x_VI2, 300E-6);
        }
        TIME.Wait(1.0E-3);
    
        VI.MeasureIAverage  (VI1x_VI,  measI,  0.0); 
        VI.MeasureIAverage  (VI1x_VI2, measI2, 0.0); 
    
        bool MeasIcheck = (measI < 100E-9) && (measI > -100E-9);
        bool MeasI2check = (measI2 < 100E-9) && (measI2 > -100E-9);
        CHECK(MeasIcheck);
        CHECK(MeasI2check);
        
        if (!MeasIcheck || !MeasI2check) {
            cout << "Test case: " << iter << endl;
            cout << "measI  : " << measI  << (MeasIcheck  ? " Pass" : " Fail") << endl;
            cout << "measI2 : " << measI2 << (MeasI2check ? " Pass" : " Fail") << endl;
            cout << endl;
        }
    }

    VI.ForceV    (VI1x_VI+VI1x_VI2, 0.0);
    VI.Gate      (VI1x_VI+VI1x_VI2, VI_GATE_OFF_LOZ);
    VI.Disconnect(VI1x_VI+VI1x_VI2);
}
#endif


// The test checks  implementation of UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK and  UTL_VI_RESTORE_SAVED_STATE_TASK tasks of  VI_PR_CONNECT_SETUP property
// The UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task is supposed to connect disconnected pins in VI_MODE_VM (VI1/VIS16 VI_FORCE_I with force value = 0)
// The UTL_VI_RESTORE_SAVED_STATE_TASK is supposed to disconnected pins that have been connected in VI_MODE_VM mode by UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task.
#if TEST_VmMode
TEST(VmMode)
{
    if (LtxSoftwareUnitTest)
    {

        TestMsg tm(__PRETTY_FUNCTION__);
        PinML pgOdd("pinGroupOdd1");
        PinML pgEven("pinGroupEven1");
        PinML pins = pgOdd + pgEven;

        VI.Initialize(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Force(pins, VI_FORCE_I, 0.1, 0.2, 1, -1);
        VI.ForceV(pins, 0.5, 1);
        VI.Gate(pins, VI_GATE_ON);

        VI.Disconnect(pgEven, VI_TO_DUT);
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgOdd));

        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pgOdd));
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pgOdd));

        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pgEven));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pgEven));

        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(1, VI.GetClampVmax(pins));
        CHECK_EQUAL(-1, VI.GetClampVmin(pins));

        int numPins = pins.GetNumPins();
        UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");

        pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, FloatM1D(numPins,3), FloatM1D(numPins,-2)));

        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgOdd));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pgOdd));

        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pgEven));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgEven));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pgEven));
        CHECK_EQUAL(3, VI.GetClampVmax(pgEven));
        CHECK_EQUAL(-2, VI.GetClampVmin(pgEven));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pgEven));
        CHECK_EQUAL(0, VI.GetForceI(pgEven));
        CHECK_EQUAL(0.0003, MATH.Abs(VI.GetForceIRange(pgEven)));

        pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));

        CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pgEven));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgOdd));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pgEven));

        VI.Disconnect(pins);
    }
    else
    {
        TestMsg tm(__PRETTY_FUNCTION__);

        PinML DrivePins("pin510b+pin1Mb");
        PinML MeasPins("pin510b_VM+pin1Mb_VM");
        PinML allPins(DrivePins+MeasPins);
        FloatM ForceV1 = 2.5;  // V
        FloatM ForceV2 = 1.5;  // V
        FloatM IClamps = 6e-3;
        double guardband = 0.2;
        FloatM1D minVClamp(allPins.GetNumPins(), -3);
        FloatM1D maxVClamp(allPins.GetNumPins(), 3);

        UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");
        
        VI.Disconnect(MeasPins);
        VI.Connect(DrivePins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(DrivePins, VI_FORCE_V, ForceV1, ForceV1, IClamps);
        VI.SetMeasureIRange(DrivePins, IClamps);
        VI.Gate(DrivePins, VI_GATE_ON);

        pm->WriteProperty(VI_PR_SURETEST_SUPPORT, allPins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, maxVClamp, minVClamp));
   
        SubTestHeader("TEST(VmMode) - MV, Force ForceV1");
        FloatM1D VMPinsResult;
        FloatM VMPinsSimulatedValue(ForceV1);
        VI.SetMeasureVRange(MeasPins, ForceV1);
        VI.SetMeasureSamples(MeasPins, 100);
        VI.MeasureVAverage(MeasPins, VMPinsResult, VMPinsSimulatedValue);
        CHECK_CLOSE( VMPinsSimulatedValue, VMPinsResult, guardband );
      
        FloatM1D DrivePinsResult;
        FloatM DrivePinsSimulatedValue(5e-6);
        VI.SetMeasureIRange(DrivePins, IClamps);
        VI.SetMeasureSamples(DrivePins, 100);
        VI.MeasureIAverage(DrivePins, DrivePinsResult, DrivePinsSimulatedValue);
        CHECK_CLOSE(DrivePinsSimulatedValue, DrivePinsResult, guardband );

        pm->WriteProperty(VI_PR_SURETEST_SUPPORT, allPins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));

        pm->WriteProperty(VI_PR_SURETEST_SUPPORT, allPins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, maxVClamp, minVClamp));
        
        SubTestHeader("TEST(VmMode) - MV, Force ForceV2");
        VMPinsSimulatedValue = ForceV2;
        VI.Force(DrivePins, VI_FORCE_V, ForceV2, ForceV2, IClamps);
        VI.MeasureVAverage(MeasPins, VMPinsResult, VMPinsSimulatedValue);
        DLOG.Value(MeasPins, VMPinsResult, UTL_VOID, UTL_VOID, "A", StringS(": MeasPins, ForceV2"));
        CHECK_CLOSE( VMPinsSimulatedValue, VMPinsResult, guardband );

        VI.MeasureIAverage(DrivePins, DrivePinsResult, DrivePinsSimulatedValue);
        CHECK_CLOSE(DrivePinsSimulatedValue, DrivePinsResult, guardband );

        pm->WriteProperty(VI_PR_SURETEST_SUPPORT, allPins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));

        VI.Gate(DrivePins, VI_GATE_OFF_LOZ);
        VI.Disconnect(DrivePins, VI_TO_DUT);
    }

}
#endif
