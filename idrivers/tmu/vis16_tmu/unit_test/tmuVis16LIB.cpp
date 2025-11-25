//-----------------------------------------------------------------------------
// tmuVis16LIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the vis16_tmu driver.
// Requires a tester with at least 1 vis16 board.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

// Unison includes
#include "UTLDMDHelpers.h"
#include "dev/UTLDigitalSupport.h"
#include "testerbus/manager/TesterBusIf.h"

// Legacy Diamond includes
#include "VIS16.h"

#include "unit_test/LtxUtso.h"
#include <map>
#include <vector>

#define Test_SYS
#define Test_Defaults
#define Test_Constraints
#define Test_NegativeTests
#define Test_Connection
#define Test_Levels
#define Test_VoltageComparators
#define Test_CurrentComparators
#define Test_Trigger
#define Test_SeqMeasureSetup
#define Test_MeasureVoltageICAtomic
#define Test_MeasureCurrentICAtomic
#define Test_MeasureSineFrequencyByCount
#define Test_MeasureRampFrequencyByCount
#define Test_MeasureArbitraryFrequencyByCount
#define Test_MeasureVoltageIC
#define Test_Initialize
#define Test_Miscellaneous

//#define MAX_LEVEL( range ) ( range ) * 1.149

//-----------------------------------------------------------------------------
// Default values
//-----------------------------------------------------------------------------
const double VOH_DFLT( 0.0 );
const double VOL_DFLT( 0.0 );
const double IOH_DFLT( 313.0e-6 );
const double IOL_DFLT( 313.0e-6 );

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  bool isPHX = (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix

  int isDebug() {
    static int debug(0);
    static bool first(true);
    if ( first ) {
      first = false;
      char *tmp = getenv("VIS16_DEBUG");
      if ( NULL != tmp ) {
        debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
      }
    }
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }

  void DumpSeqTimeout(std::string const &str) {
    static char const padding[] = "#####";
    std::cout << padding << " ERROR: " << str << " Execution Timeout " << padding << "\n" << std::endl;
  }
  template<class TypeM1D, typename Type>
  class mkM1D: public TypeM1D
  {
  public:
    mkM1D(PinML pins, map<SITE, vector<Type> > values) :
        TypeM1D(pins.GetNumPins())
    {
      for (int pinNo = 0; pinNo < pins.GetNumPins(); pinNo++) {
        for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr) {
          SITE siteNo = siteItr.GetValue();
          (*this)[siteNo][pinNo] = values[siteNo][pinNo];
        }
      }
    }
  };

  void processEvent(UTL_DRIVER_EVENT event) {
    dvrMgr->GetDriver((isPHX) ? "system_phx" : "dmd_system")->ProcessEvent(event);
    dvrMgr->GetDriver("vis16_tmu")   ->ProcessEvent(event);
    dvrMgr->GetDriver("vis16")       ->ProcessEvent(event);
  }
}

//--------------------------------------------------------------------------------------

#ifdef Test_SYS
// Test the SYS API's that return information specific to this instrument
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

TEST(SYS)
{
  DumpDebug0("SYS");

  // Test_SysInfo[] needs to match the unison_config xxx_VIS16 content
  std::vector<Test_SysInfo> const values_dmd {
    {  3, 672, 6194, 6, }
  };
  std::vector<Test_SysInfo> const values_phx {
    {  3, 982, 6194, 6, }
  };
  std::vector<Test_SysInfo> const& values(isPHX ? values_phx : values_dmd);

  DumpDebug1("SYS.GetHardwareType");
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    StringS1D Info = SYS.GetHardwareType(tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      CHECK_EQUAL(1, Info.GetSize());
      bool found_VIS16(false);
      for ( RStringS1DIter instr = Info.Begin(); ! instr.End(); ++instr ) {
        if ( isDebug() ) {
          std::cout << "Slot: " << std::setw(2) << tsi.slot << ", Instrument: " << *instr << std::endl;
        }
        if (*instr == "VIS16") {
          found_VIS16 = true;
        }
      }
      CHECK_EQUAL(true, found_VIS16);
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
      CHECK_EQUAL((isPHX ? "PHX_VIS16" : "DMD_VIS16"), Info.PartName);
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

// Test the default property values
#ifdef Test_Defaults
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1505, 0, 100))); // CCTest load board
}

TEST( Defaults )
{
  DumpDebug0("Defaults");

  static bool first(true);

  // test using pinlist
  PinML pins("pinGroup1+pinGroupGangBy2");
  CHECK( pins.Valid() );

  for (int cnt(0); cnt < 3; ++cnt) {
    switch (cnt) {
    case 0: processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD); break;
    case 1: processEvent(UTL_DRIVER_EVENT_PROGRAM_START); break;
    case 2: processEvent(UTL_DRIVER_EVENT_END_OF_TEST); break;
    default: break;
    }

    // ---------------------------------------------- Ranges ----------------------------------------------

    CHECK_CLOSE( VIS16_IRANGE_100MA, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), VIS16_DATA_TOLERANCE );
    CHECK_CLOSE( - VIS16_IRANGE_100MA, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), VIS16_DATA_TOLERANCE );
    CHECK_CLOSE( VIS16_VFORCE_RANGE_2V, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS16_DATA_TOLERANCE );
    CHECK_CLOSE( -VIS16_VFORCE_RANGE_2V, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS16_DATA_TOLERANCE );

    // ---------------------------------------------- Levels ----------------------------------------------

    CHECK_CLOSE( VOH_DFLT, TMU.GetVoh( pins ), VIS16_DATA_TOLERANCE );
    CHECK_CLOSE( VOL_DFLT, TMU.GetVol( pins ), VIS16_DATA_TOLERANCE );
    CHECK_CLOSE( IOH_DFLT, TMU.GetIoh( pins ), VIS16_DATA_TOLERANCE );
    CHECK_CLOSE( IOL_DFLT, TMU.GetIol( pins ), VIS16_DATA_TOLERANCE );

    // ---------------------------------------------- Trigger ----------------------------------------------

    CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ) );
    CHECK_EQUAL( "", TMU.GetTriggerSyncRef( pins ) );
    CHECK_EQUAL( 0.0, TMU.GetTriggerTimeDelay( pins ) );

    // ---------------------------------------------- Measure ----------------------------------------------

    CHECK_CLOSE( UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue( pins ), VIS16_DATA_TOLERANCE );
    CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ) );
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );
    CHECK_EQUAL( UTL::TMU_CMP_LOW, TMU.GetStartComparator( pins ) );
    CHECK_EQUAL( UTL::TMU_CMP_HIGH, TMU.GetStopComparator( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetStartEdge( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetStopEdge( pins ) );
    CHECK_EQUAL( UTL::TMU_TRIGGER_NOW, TMU.GetTriggerMode( pins ) );
    if ( first ) {
      CHECK_EQUAL( UTL_VOID, TMU.GetMeasureRefPin( pins[0] ) );
      CHECK_EQUAL( UTL_VOID, TMU.GetMeasureRefPins( ) );
      CHECK_EQUAL( UTL_VOID, TMU.GetMeasureTriggerPins( ) );
      first = false;
//  } else {
//    The TMU generic driver stores the values returned by TMU.GetMeasureRefPins() and TMU.GetMeasureTriggerPins().
//    Once those values get set, they do not get reset back to UTL_VOID until the driver is reloaded.
//    CHECK( TMU.GetMeasureRefPins( ) != UTL_VOID );
//    CHECK( TMU.GetMeasureTriggerPins( ) != UTL_VOID );
    }

    // ------------------------------------------- Miscellaneous -------------------------------------------

    CHECK_CLOSE( 1.0, TMU.GetTimeout(), VIS16_DATA_TOLERANCE );
  }
  // perform all tests in sot state 
  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
} // TEST(Defaults)
#endif

#ifdef Test_Constraints
// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST( Constraints )
{
  DumpDebug0("Constraints");

  PinML pins("pinGroup1");
  PinML gangs("pinGroupGangBy2");

  FloatS1D minFloat, maxFloat;
  UnsignedS1D minUnsigned, maxUnsigned;
  UnsignedS1D minInt, maxInt;

  DumpDebug1ML("Connection");
  TMU.GetConstraints( pins, TMU_CONSTR_RANGE_VMAX, maxFloat, minFloat);
  CHECK( maxFloat == VIS16_VFORCE_MAX );
  CHECK( minFloat == VIS16_VFORCE_MIN );

  TMU.GetConstraints( pins, TMU_CONSTR_RANGE_VMIN, maxFloat, minFloat);
  CHECK( maxFloat == VIS16_VFORCE_MAX );
  CHECK( minFloat == VIS16_VFORCE_MIN );

  TMU.GetConstraints( pins, TMU_CONSTR_RANGE_IMAX, maxFloat, minFloat);
  CHECK( maxFloat == VIS16_IRANGE_300MA );
  CHECK( minFloat == -VIS16_IRANGE_300MA );

  TMU.GetConstraints( pins, TMU_CONSTR_RANGE_IMIN, maxFloat, minFloat);
  CHECK( maxFloat == VIS16_IRANGE_300MA );
  CHECK( minFloat == -VIS16_IRANGE_300MA );

  TMU.GetConstraints(gangs, TMU_CONSTR_RANGE_VMAX, maxFloat, minFloat);
  CHECK(maxFloat == VIS16_VFORCE_MAX);
  CHECK(minFloat == VIS16_VFORCE_MIN);
  TMU.GetConstraints(gangs, TMU_CONSTR_RANGE_VMIN, maxFloat, minFloat);
  CHECK(maxFloat == VIS16_VFORCE_MAX);
  CHECK(minFloat == VIS16_VFORCE_MIN);
  TMU.GetConstraints(gangs, TMU_CONSTR_RANGE_IMAX, maxFloat, minFloat);
  CHECK(maxFloat == VIS16_IRANGE_300MA * 2);
  CHECK(minFloat == -VIS16_IRANGE_300MA * 2);
  TMU.GetConstraints(gangs, TMU_CONSTR_RANGE_IMIN, maxFloat, minFloat);
  CHECK(maxFloat == VIS16_IRANGE_300MA * 2);
  CHECK(minFloat == -VIS16_IRANGE_300MA * 2);
  DumpDebug1ML("Levels");
  TMU.GetConstraints( pins, TMU_CONSTR_VOH, maxFloat, minFloat);
  CHECK( maxFloat == VIS16_VFORCE_MAX );
  CHECK( minFloat == VIS16_VFORCE_MIN );

  TMU.GetConstraints( pins, TMU_CONSTR_VOL, maxFloat, minFloat);
  CHECK( maxFloat == VIS16_VFORCE_MAX );
  CHECK( minFloat == VIS16_VFORCE_MIN );

  TMU.GetConstraints( pins, TMU_CONSTR_IOH, maxFloat, minFloat);
  CHECK( maxFloat == VIS16_IRANGE_300MA );
  CHECK( minFloat == - VIS16_IRANGE_300MA );

  TMU.GetConstraints( pins, TMU_CONSTR_IOL, maxFloat, minFloat);
  CHECK( maxFloat == VIS16_IRANGE_300MA );
  CHECK( minFloat == -VIS16_IRANGE_300MA );
  TMU.GetConstraints(gangs, TMU_CONSTR_VOH, maxFloat, minFloat);
  CHECK(maxFloat == VIS16_VFORCE_MAX);
  CHECK(minFloat == VIS16_VFORCE_MIN);
  TMU.GetConstraints(gangs, TMU_CONSTR_VOL, maxFloat, minFloat);
  CHECK(maxFloat == VIS16_VFORCE_MAX);
  CHECK(minFloat == VIS16_VFORCE_MIN);
  TMU.GetConstraints(gangs, TMU_CONSTR_IOH, maxFloat, minFloat);
  CHECK(maxFloat == VIS16_IRANGE_300MA * 2);
  CHECK(minFloat == -VIS16_IRANGE_300MA * 2);
  TMU.GetConstraints(gangs, TMU_CONSTR_IOL, maxFloat, minFloat);
  CHECK(maxFloat == VIS16_IRANGE_300MA * 2);
  CHECK(minFloat == -VIS16_IRANGE_300MA * 2);

  if ( isPHX ) {
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Constraint API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VIS16_TMU_Seq_ConstraintTest");
    {
      DumpDebug1ML("Connection");
      TMU.GetConstraints( pins, TMU_CONSTR_RANGE_VMAX, maxFloat, minFloat);
      CHECK( maxFloat == VIS16_VFORCE_MAX );
      CHECK( minFloat == VIS16_VFORCE_MIN );

      TMU.GetConstraints( pins, TMU_CONSTR_RANGE_VMIN, maxFloat, minFloat);
      CHECK( maxFloat == VIS16_VFORCE_MAX );
      CHECK( minFloat == VIS16_VFORCE_MIN );

      TMU.GetConstraints( pins, TMU_CONSTR_RANGE_IMAX, maxFloat, minFloat);
      CHECK( maxFloat == VIS16_IRANGE_300MA );
      CHECK( minFloat == -VIS16_IRANGE_300MA );

      TMU.GetConstraints( pins, TMU_CONSTR_RANGE_IMIN, maxFloat, minFloat);
      CHECK( maxFloat == VIS16_IRANGE_300MA );
      CHECK( minFloat == -VIS16_IRANGE_300MA );

      DumpDebug1ML("Levels");
      TMU.GetConstraints( pins, TMU_CONSTR_VOH, maxFloat, minFloat);
      CHECK( maxFloat == VIS16_VFORCE_MAX );
      CHECK( minFloat == VIS16_VFORCE_MIN );

      TMU.GetConstraints( pins, TMU_CONSTR_VOL, maxFloat, minFloat);
      CHECK( maxFloat == VIS16_VFORCE_MAX );
      CHECK( minFloat == VIS16_VFORCE_MIN );

      TMU.GetConstraints( pins, TMU_CONSTR_IOH, maxFloat, minFloat);
      CHECK( maxFloat == VIS16_IRANGE_300MA );
      CHECK( minFloat == - VIS16_IRANGE_300MA );

      TMU.GetConstraints( pins, TMU_CONSTR_IOL, maxFloat, minFloat);
      CHECK( maxFloat == VIS16_IRANGE_300MA );
      CHECK( minFloat == -VIS16_IRANGE_300MA );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VIS16_TMU_Seq_ConstraintTest");
    SEQ.Start("VIS16_TMU_Seq_ConstraintTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VIS16_TMU_Seq_ConstraintTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
  }
}
#endif

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate tmuVis16EUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   tmuVis16EUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER

#ifdef Test_NegativeTests
TEST(NegativeTests)
{
  DumpDebug0("NegativeTests");

  PinML pins("pinGroup1");
  FloatM1D ResultsM1D( pins.GetNumPins() );
  FloatM2D ResultsM2D( pins.GetNumPins(), 1 );
  UnsignedM1D uv;

// Connection
  enum { TMUConnectPathSize = 3 };
  TMU_CONNECT_PATH path[ TMUConnectPathSize ] = { TMU_DIRECT_TO_DUT, TMU_BUFFERED_TO_DUT, TMU_DISCONNECTED };
  for ( int pdx = 0; pdx < TMUConnectPathSize; ++pdx )
    TMU.Connect( pins, path[ pdx ] );
  TMU.Disconnect( pins );
  TMUConnectPathM1D cpv = TMU.GetConnectPath( pins );
  CHECK(cpv == (int)UTL_VOID_VALUE);

  TMU.SetFilter( pins, TMU_FILTER_BYPASS, 1 MHz );
  TMU.SetFilter( pins, TMU_FILTER_LOW_PASS, 1 MHz );
  TMUFilterTypeM1D ftv = TMU.GetFilterType( pins );
  CHECK(ftv == (int)UTL_VOID_VALUE);
  FloatM1D fv = TMU.GetFilterFrequency( pins );
  CHECK(fv == UTL_VOID_VALUE);

// Levels
  TMU.SetVoh( pins, 2 V, 40 mV );
  TMU.SetVol( pins, -2 V, 40 mV );
//  TMU.SetVohVol( pins, 2 V, 40 mV, -2 V, 40 mV );
  TMU.SetVtrig( pins, 2 V, 40 mV );
  TMU.SetVtrig( pins, 2 V );
  fv = TMU.GetVohHysteresis( pins );
  CHECK(fv == UTL_VOID_VALUE);
  TMU.GetVolHysteresis( pins );
  fv = TMU.GetVtrig( pins );
  CHECK(fv == UTL_VOID_VALUE);
  fv = TMU.GetVtrigHysteresis( pins );
  CHECK(fv == UTL_VOID_VALUE);
  TMU.SetVoh( pins, VIS16_VFORCE_MAX+VIS16_DATA_TOLERANCE );
  TMU.SetVol( pins, VIS16_VFORCE_MIN-VIS16_DATA_TOLERANCE );
  TMU.SetVohVol( pins, VIS16_VFORCE_MAX+VIS16_DATA_TOLERANCE, VIS16_VFORCE_MIN-VIS16_DATA_TOLERANCE );
  TMU.SetIoh( pins, VIS16_IRANGE_300MA+VIS16_DATA_TOLERANCE );
  TMU.SetIol( pins, -VIS16_IRANGE_300MA-VIS16_DATA_TOLERANCE );
  TMU.SetIohIol( pins, VIS16_IRANGE_300MA+VIS16_DATA_TOLERANCE, -VIS16_IRANGE_300MA-VIS16_DATA_TOLERANCE );
  TMU.SetIoh( pins, VIS16_IRANGE_100MA+VIS16_DATA_TOLERANCE );  // no error expected for this line; setting up condition for subsequent tests
  TMU.SetVoh( pins, VIS16_VFORCE_RANGE_20V+VIS16_DATA_TOLERANCE );
  TMU.SetVol( pins, VIS16_VFORCE_RANGE_20V+VIS16_DATA_TOLERANCE );
  TMU.SetVohVol( pins, VIS16_VFORCE_RANGE_20V+VIS16_DATA_TOLERANCE, VIS16_VFORCE_RANGE_20V-VIS16_DATA_TOLERANCE );  // only VOH errors expected
  TMU.SetVohVol( pins, VIS16_VFORCE_RANGE_20V-VIS16_DATA_TOLERANCE, VIS16_VFORCE_RANGE_20V+VIS16_DATA_TOLERANCE );  // only VOL errors expected
  TMU.SetVohVol( pins, VIS16_VFORCE_RANGE_20V+(10*VIS16_DATA_TOLERANCE), VIS16_VFORCE_RANGE_20V+VIS16_DATA_TOLERANCE );  // both VOH & VOL errors expected
  TMU.SetIoh( pins, IOH_DFLT );  // no error expected for this line; restore default condition for subsequent tests
  TMU.SetVoh( pins, VIS16_VFORCE_RANGE_20V+VIS16_DATA_TOLERANCE );  // no error expected for this line; setting up condition for subsequent tests
  TMU.SetIoh( pins, VIS16_IRANGE_100MA+VIS16_DATA_TOLERANCE );
  TMU.SetIol( pins, VIS16_IRANGE_100MA+VIS16_DATA_TOLERANCE );
  TMU.SetIohIol( pins, VIS16_IRANGE_100MA+VIS16_DATA_TOLERANCE, VIS16_IRANGE_100MA-VIS16_DATA_TOLERANCE );  // only IOH errors expected
  TMU.SetIohIol( pins, VIS16_IRANGE_100MA-VIS16_DATA_TOLERANCE, VIS16_IRANGE_100MA+VIS16_DATA_TOLERANCE );  // only IOL errors expected
  TMU.SetIohIol( pins, VIS16_IRANGE_100MA+(10*VIS16_DATA_TOLERANCE), VIS16_IRANGE_100MA+VIS16_DATA_TOLERANCE );  // both IOH & IOL errors expected
  TMU.SetVoh( pins, VOH_DFLT );  // no error expected for this line; restore default condition for subsequent tests
  TMU.SetVol( pins, -VIS16_VFORCE_RANGE_2V-VIS16_DATA_TOLERANCE );  // no error expected for this line; setting up condition for subsequent tests
  TMU.SetRiseTimeMeasure( pins );
  TMU.SetFallTimeMeasure( pins );
  TMU.SetPeriodMeasure( pins, 1.0 );
  TMU.SetFrequencyMeasure( pins, 1.0 );
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH );
  TMU.MeasureFrequencyByCount( pins, 0, 1.0, ResultsM1D, fv );
  TMU.SetVol( pins, VOL_DFLT );  // no error expected for this line; restore default condition for subsequent tests
  TMU.SetVoh( pins, -VIS16_VFORCE_RANGE_2V-VIS16_DATA_TOLERANCE );  // no error expected for this line; setting up condition for subsequent tests
  TMU.SetRiseTimeMeasure( pins );
  TMU.SetFallTimeMeasure( pins );
  TMU.SetPeriodMeasure( pins, 1.0 );
  TMU.SetFrequencyMeasure( pins, 1.0 );
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH );
  TMU.MeasureFrequencyByCount( pins, 0, 1.0, ResultsM1D, fv );
  TMU.SetVoh( pins, VOH_DFLT );  // no error expected for this line; restore default condition for subsequent tests
  TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);  // no error expected for this line; setting up condition for subsequent tests
  TMU.SetIol( pins, -VIS16_IRANGE_100MA-VIS16_DATA_TOLERANCE );  // no error expected for this line; setting up condition for subsequent tests
  TMU.SetRiseTimeMeasure( pins );
  TMU.SetFallTimeMeasure( pins );
  TMU.SetPeriodMeasure( pins, 1.0 );
  TMU.SetFrequencyMeasure( pins, 1.0 );
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH );
  TMU.SetIol( pins, IOL_DFLT );  // no error expected for this line; restore default condition for subsequent tests
  TMU.SetIoh( pins, -VIS16_IRANGE_100MA-VIS16_DATA_TOLERANCE );  // no error expected for this line; setting up condition for subsequent tests
  TMU.SetRiseTimeMeasure( pins );
  TMU.SetFallTimeMeasure( pins );
  TMU.SetPeriodMeasure( pins, 1.0 );
  TMU.SetFrequencyMeasure( pins, 1.0 );
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH );
  TMU.SetIoh( pins, IOH_DFLT );  // no error expected for this line; restore default condition for subsequent tests
  TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);  // no error expected for this line; restore default condition for subsequent tests

// Trigger
  {
    enum { TMUTrigTypeSize = 2, TMUEdgeTypeSize = 2 }; //, VIGateModeSize = 3, VIMeasTrigTypeSize = 2, VITrigTypeSize = 3 };
    TMU_TRIGGER_TYPE trigType[ TMUTrigTypeSize ] = { TMU_TRIGGER_ON_PIN, TMU_TRIGGER_ON_SYNCREF };
    TMU_EDGE_TYPE edgeType[ TMUEdgeTypeSize ] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    DIGITAL.ConnectSyncRefTrigger("Sync1", "mixPin", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    for ( int tdx = 0; tdx < TMUTrigTypeSize; ++tdx ) {
      TMU.SetTrigger( pins, pins, trigType[ tdx ] );
      for ( int edx = 0; edx < TMUEdgeTypeSize; ++edx )
        TMU.SetTrigger( pins, pins, trigType[ tdx ], edgeType[ edx ] );
      TMU.SetTrigger( pins, trigType[ tdx ], "Sync1" );
    }
    DIGITAL.DisconnectSyncRef("Sync1");

    TMU.SetTriggerEventDelay( pins, 1 );
    uv = TMU.GetTriggerEventDelay( pins );
    CHECK(uv == UTL_VOID_VALUE);
  }

// Measure
  uv = TMU.GetMeasureSamples( pins );
  CHECK(uv == UTL_VOID_VALUE);
  TMU.SetRiseTimeMeasure( pins, 100 );
  TMU.SetFallTimeMeasure( pins, 100 );
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_MID, UTL::TMU_CMP_MID );
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH, 100 );
  TMU.SetDelayMeasure( pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH );
  TMU.SetDelayMeasure( pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, 100 );
  TMU.SetFrequencyMeasure( pins, 25000001 );
  TMU.SetFrequencyMeasure( pins, 1.0, UTL::TMU_RISING_EDGE, 10 );
  TMU.SetPeriodMeasure( pins, .0238 - VIS16_DATA_TOLERANCE );
  TMU.SetPeriodMeasure( pins, 1.0, UTL::TMU_RISING_EDGE, 10 );
  TMU.SetDutyCycleMeasure( pins, 1.0, UTL::TMU_RISING_EDGE );
  TMU.SetDigitizeMeasure( pins, 1.0, 100, UTL::TMU_RISING_EDGE, UTL::TMU_DIGITIZE_ABSOLUTE );
  TMUDigitizeModeM1D dmv = TMU.GetDigitizeMode( pins );
  CHECK(dmv == (int)UTL_VOID_VALUE);

  TMU.MeasureRiseTime( pins, 10, ResultsM2D, 1.0 );
  TMU.MeasureFallTime( pins, 10, ResultsM2D, 1.0 );
  TMU.MeasurePulseWidth( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH, 10, ResultsM2D, 1.0 );
  TMU.MeasureDelay( pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_FALLING_EDGE,
                  UTL::TMU_CMP_LOW, ResultsM1D, 1.0 );
  TMU.MeasureDelay( pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_FALLING_EDGE,
                  UTL::TMU_CMP_LOW, TMUDelayDirectionS( UTL::TMU_DELAY_INPUT_TO_OUTPUT ), 10, ResultsM2D, 1.0 );
  TMU.MeasureDutyCycle( pins, 1.0, UTL::TMU_RISING_EDGE, 10, ResultsM1D, 1.0 );
  TMU.MeasureDigitize( pins, 1.0, 10, UTL::TMU_RISING_EDGE, UTL::TMU_DIGITIZE_ABSOLUTE, ResultsM2D, 1.0 );
  TMU.MeasureFrequency( pins, 1e+3, UTL::TMU_RISING_EDGE, 10, ResultsM1D, 1e+3 );
  TMU.MeasurePeriod( pins, 1e-3, UTL::TMU_RISING_EDGE, 10, ResultsM1D, 1e-3 );
  TMU.MeasureFrequencyByCount( pins, 0, 1e7 + 1, ResultsM1D, fv );
  TMU.MeasureFrequencyByCount( pins, UnsignedM(420000001), FloatM(0.024 - VIS16_DATA_TOLERANCE), ResultsM1D, fv );

  //TMU.GetMeasureRefPins();
  TMU.ReadMeasureSamples( pins, ResultsM2D, 1.0 );

  TMUStatStruct stats;
  TMUStatStruct statsSimulated;
  statsSimulated.Resize(pins.GetNumPins());
  TMU.ReadMeasureStats(pins, stats, statsSimulated);

// Miscellaneous
  TMUMuxModeM1D mmv = TMU.GetMuxMode( pins );
  CHECK(mmv == (int)UTL_VOID_VALUE);
  uv = TMU.GetPrescaler( pins );
  CHECK(uv == UTL_VOID_VALUE);

  if ( isPHX ) {  // SEQ recordings are supported on PHX (DMDx) but not DMD (D10)
    double frequency = 66.7;
    FloatM1D aResults( pins.GetNumPins(), 0 );
    FloatM1D aSimResults( pins.GetNumPins(), UTL_VOID );
    UnsignedM1D uvM1D;
    UnsignedM1D uvSimResults( pins.GetNumPins(), UTL_VOID );
    TMUCMPStateM1D cmpState( pins.GetNumPins() );
    TMUCMPStateS testState( TMU_CMP_STATE_LOW );
    TMResultM stateRes;
    TMUStatusM1D resStatus;
    UnitTestSetupObjects setupObjects("SyncTable2");
    CHECK(setupObjects.Valid());
    StringS SyncRefName("Sync1");
    DIGITAL.ConnectSyncRefTrigger(SyncRefName, "mixPin", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    // Confirm these API's do result in an error being reported if they are used in a SEQ recording
    DumpDebug1("SEQ recording incompatible API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VIS16_TMU_Seq_NegTest");
    {
      TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_LOW );
      TMU.TestCompareState( pins, testState, TMU_CMP_VOLTAGE, stateRes );
      TMU.SetTrigger( pins, UTL::TMU_TRIGGER_ON_SYNCREF, SyncRefName );
      TMU.Initialize( pins );
      TMU.MeasureRiseTime( pins, aResults, aSimResults );
      TMU.MeasureFallTime( pins, aResults, aSimResults );
      TMU.MeasurePulseWidth( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW, aResults, aSimResults );
      TMU.MeasureFrequency( pins, frequency, UTL::TMU_FALLING_EDGE, aResults, aSimResults );  // this also generates an error (per pin) about Pulse Count
      TMU.MeasurePeriod( pins, frequency, UTL::TMU_FALLING_EDGE, aResults, aSimResults );  // this also generates an error (per pin) about Pulse Count
      TMU.Start( pins );
      TMU.Wait( pins );
      TMU.ReadStatus( pins, resStatus, UTL::TMU_STATUS_IDLE );
      TMU.ReadMeasureAverage( pins, aResults, aSimResults );
      TMU.MeasureFrequencyByCount(pins, 0, 0, aResults, aSimResults);
      TMU.ReadPulseCount(pins, uvM1D, uvSimResults);
      TMU.ReadGateTime(pins, aResults, aSimResults);
      TMU.ReadResolution(pins, aResults, aSimResults);
      TMU.SetFrequencyMeasure( pins, frequency );  // this generates an error (per pin) about Pulse Count 
      TMU.SetPeriodMeasure( pins, frequency );  // this generates an error (per pin) about Pulse Count 
    }
    SEQ.EndRecording();
    SEQ.DeleteAll();
    DIGITAL.DisconnectSyncRef(SyncRefName);
  }
}  // TEST(NegativeTests)
#endif

#ifdef Test_Connection
TEST( Connection )
{
  DumpDebug0("Connection");

  PinML pins("pinGroup1");
  PinML gangs("pinGroupGangBy2");

  double max = 15.0, min = -5;
  TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_VOLTAGE );
  CHECK_CLOSE( VIS16_VFORCE_RANGE_20V, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), 1e-10 );
  CHECK_CLOSE( -VIS16_VFORCE_RANGE_20V, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), 1e-10 );

  max =  180.0e-3;
  min = -180.0e-3;
  TMU.SetRange(gangs, max, min, UTL::TMU_MEASURE_CURRENT);
  CHECK_CLOSE(VIS16_IRANGE_100MA * 2, TMU.GetRangeMax(gangs, UTL::TMU_MEASURE_CURRENT), 1e-10);
  CHECK_CLOSE(-VIS16_IRANGE_100MA * 2, TMU.GetRangeMin(gangs, UTL::TMU_MEASURE_CURRENT), 1e-10);

  max = 5.0e-3;
  min = 0.8e-3;
  TMU.SetRange(gangs, max, min, UTL::TMU_MEASURE_CURRENT);
  CHECK_CLOSE(VIS16_IRANGE_3MA * 2, TMU.GetRangeMax(gangs, UTL::TMU_MEASURE_CURRENT), 1e-10);
  CHECK_CLOSE(-VIS16_IRANGE_3MA * 2, TMU.GetRangeMin(gangs, UTL::TMU_MEASURE_CURRENT), 1e-10);

  max =  150.0e-9;
  min = -150.0e-9;
  TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_CURRENT );
  CHECK_CLOSE( VIS16_IRANGE_300NA, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );
  CHECK_CLOSE( -VIS16_IRANGE_300NA, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );

  max =  1.5e-6;
  min = -1.5e-6;
  TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_CURRENT );
  CHECK_CLOSE( VIS16_IRANGE_3UA, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );
  CHECK_CLOSE( -VIS16_IRANGE_3UA, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );

  max =  150.0e-6;
  min = -150.0e-6;
  TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_CURRENT );
  CHECK_CLOSE( VIS16_IRANGE_300UA, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );
  CHECK_CLOSE( -VIS16_IRANGE_300UA, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );

  max =  150.0e-3;
  min = -150.0e-3;
  TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_CURRENT );
  CHECK_CLOSE( VIS16_IRANGE_300MA, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );
  CHECK_CLOSE( -VIS16_IRANGE_300MA, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );

  max =  20.0e-3;
  min = -10.0e-3;
  TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_CURRENT );
  CHECK_CLOSE( VIS16_IRANGE_30MA, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );
  CHECK_CLOSE( -VIS16_IRANGE_30MA, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );

  max = 2.0e-3;
  min = 1.0e-3;
  TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_CURRENT );
  CHECK_CLOSE( VIS16_IRANGE_3MA, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );
  CHECK_CLOSE( -VIS16_IRANGE_3MA, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );

  if ( isPHX ) {
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Connection API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VIS16_TMU_Seq_ConnectionTest");
    {
      max = 15.0, min = -5;
      TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_VOLTAGE );
      CHECK_CLOSE( VIS16_VFORCE_RANGE_20V, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), 1e-10 );
      CHECK_CLOSE( -VIS16_VFORCE_RANGE_20V, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), 1e-10 );

      max = 2.0e-3;
      min = 1.0e-3;
      TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_CURRENT );
      CHECK_CLOSE( VIS16_IRANGE_3MA, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );
      CHECK_CLOSE( -VIS16_IRANGE_3MA, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), 1e-10 );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VIS16_TMU_Seq_ConnectionTest");
    SEQ.Start("VIS16_TMU_Seq_ConnectionTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VIS16_TMU_Seq_ConnectionTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
  }
}  // TEST( Connection )
#endif

#ifdef Test_Levels
TEST( Levels )
{
  DumpDebug0("Levels");

  PinML pins("pinGroup1");
  PinML gangs("pinGroupGangBy2");

  enum { TMUVLevels = 4, TMUILevels = 7 };
  double voh[ TMUVLevels ] = { 1.0, 5.0, 15.0, 55.0 };
  int vvdx;
  for ( int vdx = 0; vdx < TMUVLevels; ++vdx ) {
    TMU.SetVoh( pins, voh[ vdx ] );
    CHECK_CLOSE( voh[ vdx ], TMU.GetVoh( pins ), 1e-10 );
    TMU.SetVol( pins, -voh[ vdx ] );
    CHECK_CLOSE( -voh[ vdx ], TMU.GetVol( pins ), 1e-10 );

    vvdx = TMUVLevels - 1 - vdx;
    TMU.SetVohVol( pins, voh[ vvdx ], -voh[ vvdx ] );
    CHECK_CLOSE( voh[ vvdx ], TMU.GetVoh( pins ), 1e-10 );
    CHECK_CLOSE( -voh[ vvdx ], TMU.GetVol( pins ), 1e-10 );
  }

  double ioh[ TMUILevels ] = { 200.0e-9, 2.0e-6, 200.0e-6, 2.0e-3, 20.0e-3, 90.0e-3, 200.0e-3 };
  int iidx;
  for ( int idx = 0; idx < TMUILevels; ++idx ) {
    TMU.SetIoh( pins, ioh[ idx ] );
    CHECK_CLOSE( ioh[ idx ], TMU.GetIoh( pins ), 1e-10 );
    TMU.SetIol( pins, -ioh[ idx ] );
    CHECK_CLOSE( -ioh[ idx ], TMU.GetIol( pins ), 1e-10 );

    iidx = TMUILevels - 1 - idx;
    TMU.SetIohIol( pins, ioh[ iidx ], -ioh[ iidx ] );
    CHECK_CLOSE( ioh[ iidx ], TMU.GetIoh( pins ), 1e-10 );
    CHECK_CLOSE( -ioh[ iidx ], TMU.GetIol( pins ), 1e-10 );
  }
  vector<double> iomax = { 200.0e-9, 2.0e-6, 200.0e-6, 2.0e-3, 20.0e-3, 90.0e-3, 200.0e-3, 400e-3, 500e-3 };
  for (vector<double>::const_iterator it = iomax.begin(); it != iomax.end(); ++it) {
    double ioh = *it;
    double iol = -ioh;
    TMU.SetIoh(gangs, ioh);
    CHECK_CLOSE(ioh, TMU.GetIoh(gangs), 1e-10);
    TMU.SetIol(gangs, iol);
    CHECK_CLOSE(iol, TMU.GetIol(gangs), 1e-10);
    ioh += 1e-3;
    iol -= 1e-3;
    TMU.SetIohIol(gangs, ioh, iol);
    CHECK_CLOSE(ioh, TMU.GetIoh(gangs), 1e-10);
    CHECK_CLOSE(iol, TMU.GetIol(gangs), 1e-10);
  }

  TMUCMPStateM1D cmpState( pins.GetNumPins() );
  TMUCMPStateM1D cmpStateUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
  TMUCMPStateS testState( TMU_CMP_STATE_LOW );
  TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, cmpStateUtlVoidM1D );
  TMResultM stateRes;
  TMU.TestCompareState ( pins, testState, TMU_CMP_VOLTAGE, stateRes);
  CHECK_EQUAL( UTL::TM_PASS, stateRes );
  TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, cmpStateUtlVoidM1D );
  TMU.TestCompareState ( pins, testState, TMU_CMP_CURRENT, stateRes);
  CHECK_EQUAL( UTL::TM_PASS, stateRes );

  if ( isPHX ) {
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above Get & Set calls
    DumpDebug1("SEQ recording Levels API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VIS16_TMU_Seq_LevelsTest");
    {
      for( int vdx = 0; vdx < TMUVLevels; ++vdx ) {
        TMU.SetVoh( pins, voh[ vdx ] );
        CHECK_CLOSE( voh[ vdx ], TMU.GetVoh( pins ), 1e-10 );
        TMU.SetVol( pins, -voh[ vdx ] );
        CHECK_CLOSE( -voh[ vdx ], TMU.GetVol( pins ), 1e-10 );

        vvdx = TMUVLevels - 1 - vdx;
        TMU.SetVohVol( pins, voh[ vvdx ], -voh[ vvdx ] );
        CHECK_CLOSE( voh[ vvdx ], TMU.GetVoh( pins ), 1e-10 );
        CHECK_CLOSE( -voh[ vvdx ], TMU.GetVol( pins ), 1e-10 );
      }
      for( int idx = 0; idx < TMUILevels; ++idx ) {
        TMU.SetIoh( pins, ioh[ idx ] );
        CHECK_CLOSE( ioh[ idx ], TMU.GetIoh( pins ), 1e-10 );
        TMU.SetIol( pins, -ioh[ idx ] );
        CHECK_CLOSE( -ioh[ idx ], TMU.GetIol( pins ), 1e-10 );

        iidx = TMUILevels - 1 - idx;
        TMU.SetIohIol( pins, ioh[ iidx ], -ioh[ iidx ] );
        CHECK_CLOSE( ioh[ iidx ], TMU.GetIoh( pins ), 1e-10 );
        CHECK_CLOSE( -ioh[ iidx ], TMU.GetIol( pins ), 1e-10 );
      }
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VIS16_TMU_Seq_LevelsTest");
    SEQ.Start("VIS16_TMU_Seq_LevelsTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VIS16_TMU_Seq_LevelsTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
  }
}  // TEST( Levels )
#endif

#ifdef Test_VoltageComparators
TEST( VoltageComparators )
{
  DumpDebug0("VoltageComparators");

  PinML pins("pinGroup2+pinGroupGangBy2");

  TMU.Initialize( pins );
  const int TMUVLevels = 4;
  double vol[ TMUVLevels ]    = { -1.5, -5.0, -12.0, -50.0 };
  double voh[ TMUVLevels ]    = { 1.5, 5.0, 12.0, 50.0 };
  double range[ TMUVLevels ]  = { 2.0, 6.0, 20.0, 60.0 };

  double vLow[ TMUVLevels ]   = { -1.9, -5.5, -16.0, -55.0 };
  double vFloat[ TMUVLevels ] = { 1.0, 4.0, 8.0, 45.0 };
  double vHigh[ TMUVLevels ]  = { 1.9, 5.5, 16.0, 55.0 };
  for ( int i = 0; i < TMUVLevels; ++i ) {
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    // test the fix for SPR172618 (without calling VI.SetMeasureIRange before VI.ForceV)
    VI.ForceV(pins, vLow[i], range[i]);
    VI.SetMeasureVRange(pins, range[i]);
    VI.SetClampsI(pins, 0.04);
    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.SetRange(pins, range[i], -range[i]);
    TMU.SetVoh(pins, voh[i]);
    TMU.SetVol(pins, vol[i]);
    TMU.SetRiseTimeMeasure(pins);
    CHECK_CLOSE( voh[i], TMU.GetVoh( pins ), 1e-10 );
    CHECK_CLOSE( vol[i], TMU.GetVol( pins ), 1e-10 );

    TMUCMPStateM1D cmpState( pins.GetNumPins() );
    TMUCMPStateM1D cmpStateUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
    TIME.Wait(0.005);
    TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, cmpStateUtlVoidM1D );
    CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState); // will always read LOW in simulation
    TMResultM stateRes;
    TMU.TestCompareState ( pins, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
    CHECK_EQUAL( UTL::TM_PASS, stateRes ); // will always pass in simulation

    VI.ForceV(pins, vFloat[i], range[i]);
    TIME.Wait(0.005);
    TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, cmpStateUtlVoidM1D );
    CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState); // will always read LOW in simulation
    TMU.TestCompareState ( pins, TMU_CMP_STATE_FLOAT, TMU_CMP_VOLTAGE, stateRes);
    CHECK_EQUAL( UTL::TM_FAIL, stateRes ); // will always fail in simulation

    VI.ForceV(pins, vHigh[i], range[i]);
    TIME.Wait(0.005);
    TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, cmpStateUtlVoidM1D );
    CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState); // will always read LOW in simulation
    TMU.TestCompareState ( pins, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
    CHECK_EQUAL( UTL::TM_FAIL, stateRes ); // will always fail in simulation

    VI.ForceV(pins, 0.0);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
  }
  TMU.Start( pins );
  CHECK_EQUAL( false, TMU.Wait( pins ) );
}  // TEST( VoltageLevels )
#endif

#ifdef Test_CurrentComparators
TEST( CurrentComparators )
{
  DumpDebug0("CurrentComparators");

  PinML pins("pin2+pin5");

  TMU.Initialize( pins );
  const int TMUVLevels = 4;
  double vFloat[ TMUVLevels ] = { 1.0, 4.0,  8.0, 2.5 };
  double voh   [ TMUVLevels ] = { 1.5, 5.0, 12.0, 3.0 };
  double vHigh [ TMUVLevels ] = { 1.9, 5.5, 16.0, 4.0 };
  double range [ TMUVLevels ] = { 2.0, 6.0, 20.0, 60.0 };

  FloatM1D loadRes = mkM1D<FloatM1D, double>(pins, (map<SITE, vector<double> > )
      { { SITE_1, (vector<double> ) { 5.0e3, 50.0 } },
        { SITE_2, (vector<double> ) { 500.0, 50.0 } } } );

  for ( int i = 0; i < TMUVLevels; ++i ) {
    FloatM1D iHigh(pins.GetNumPins(), vHigh[i]*1.2);
    FloatM1D iol(pins.GetNumPins(), -voh[i]);
    FloatM1D ioh(pins.GetNumPins(), +voh[i]);
    iHigh = iHigh / loadRes;
    iol = iol / loadRes;
    ioh = ioh / loadRes;

    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    // test the fix for SPR172618 (without calling VI.SetMeasureIRange before VI.ForceV)
    VI.ForceV(pins, -vHigh[i], range[i]);
    VI.SetClampsI(pins, iHigh);

    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
    TMU.SetRange(pins, iHigh, -iHigh, TMU_MEASURE_CURRENT);
    TMU.SetIoh(pins, ioh);
    TMU.SetIol(pins, iol);
    TMU.SetRiseTimeMeasure(pins);
    CHECK_CLOSE( ioh, TMU.GetIoh( pins ), 1e-10 );
    CHECK_CLOSE( iol, TMU.GetIol( pins ), 1e-10 );

    TIME.Wait(0.01);

    TMUCMPStateM1D cmpState( pins.GetNumPins() );
    TMUCMPStateM1D cmpStateUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
    TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, cmpStateUtlVoidM1D );
    CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState); // will always read LOW in simulation
    TMResultM stateRes;
    TMU.TestCompareState ( pins, TMU_CMP_STATE_LOW, TMU_CMP_CURRENT, stateRes);
    CHECK_EQUAL( UTL::TM_PASS, stateRes ); // will always pass in simulation

    VI.ForceV(pins, vFloat[i], range[i]);
    TIME.Wait(0.01);
    TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, cmpStateUtlVoidM1D );
    CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState); // will always read LOW in simulation
    TMU.TestCompareState ( pins, TMU_CMP_STATE_FLOAT, TMU_CMP_CURRENT, stateRes);
    CHECK_EQUAL( UTL::TM_FAIL, stateRes ); // will always fail in simulation

    VI.ForceV(pins, vHigh[i], range[i]);
    TIME.Wait(0.01);
    TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, cmpStateUtlVoidM1D );
    CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState); // will always read LOW in simulation
    TMU.TestCompareState ( pins, TMU_CMP_STATE_HIGH, TMU_CMP_CURRENT, stateRes);
    CHECK_EQUAL( UTL::TM_FAIL, stateRes ); // will always fail in simulation

    VI.ForceV(pins, 0.0);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
  }
}  // TEST( CurrentLevels )
#endif

#ifdef Test_Trigger
TEST( Trigger )
{
  DumpDebug0("Trigger");

  PinML pins("pinGroup1");
  StringS syncRefName("Sync1");
  UnitTestSetupObjects setupObjects("SyncTable2");
  CHECK(setupObjects.Valid());

  TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );
  CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ) );
  CHECK_EQUAL( pins, TMU.GetMeasureTriggerPins() );
  CHECK_EQUAL( pins[0], TMU.GetMeasureTriggerPin( pins[0] ) );

  TMU.SetTriggerTimeDelay( pins, 1e-3 );
  CHECK_CLOSE( 1e-3, TMU.GetTriggerTimeDelay( pins ), 1e-10 );

  CHECK_EQUAL( UTL::TMU_TRIGGER_NOW, TMU.GetTriggerMode(pins) );
  TMU.SetTrigger( pins, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );
  CHECK_EQUAL( syncRefName, TMU.GetTriggerSyncRef( pins ) );

  if ( isPHX ) {
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Trigger API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VIS16_TMU_Seq_TriggerTest");
    {
      TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );
      CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ) );
      CHECK_EQUAL( pins, TMU.GetMeasureTriggerPins() );
      CHECK_EQUAL( pins[0], TMU.GetMeasureTriggerPin( pins[0] ) );

      TMU.SetTriggerTimeDelay( pins, 1e-3 );
      CHECK_CLOSE( 1e-3, TMU.GetTriggerTimeDelay( pins ), 1e-10 );

      CHECK_EQUAL( UTL::TMU_TRIGGER_NOW, TMU.GetTriggerMode(pins) );
      CHECK_EQUAL( syncRefName, TMU.GetTriggerSyncRef( pins ) );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VIS16_TMU_Seq_TriggerTest");
    SEQ.Start("VIS16_TMU_Seq_TriggerTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VIS16_TMU_Seq_TriggerTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
  }
}  // TEST( Trigger )
#endif

#ifdef Test_SeqMeasureSetup
TEST( SeqMeasureSetup )
{
  DumpDebug0("SeqMeasureSetup");

  PinML pins("pinGroup1");
//  double frequency = 66.7;

  if ( isPHX ) {
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    DumpDebug1("SEQ recording MeasureSetup API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VIS16_TMU_Seq_MeasureSetupTest");
    {
      TMU.SetInvalidMeasureValue( pins, 777);
      CHECK_CLOSE( 777, TMU.GetInvalidMeasureValue( pins ), 1e-10 );
      TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
      CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );
      TMU.SetRiseTimeMeasure(pins);
      CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ) );
      CHECK_EQUAL( UTL::TMU_CMP_LOW, TMU.GetStartComparator( pins ) );
      CHECK_EQUAL( UTL::TMU_CMP_HIGH, TMU.GetStopComparator( pins ) );
      CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetStartEdge( pins ) );
      CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetStopEdge( pins ) );
      TMU.SetFallTimeMeasure(pins);
      TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
      //  TMU.SetFrequencyMeasure( pins, frequency );  // this generates an error (per pin) about Pulse Count 
      //  TMU.SetPeriodMeasure( pins, frequency );  // this generates an error (per pin) about Pulse Count 
      TMU.GetMeasureRefPins();
      TMU.GetMeasureRefPin( pins[0] );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VIS16_TMU_Seq_MeasureSetupTest");
    SEQ.Start("VIS16_TMU_Seq_MeasureSetupTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VIS16_TMU_Seq_MeasureSetupTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
  }
}  // TEST( SeqMeasureSetup )
#endif

#ifdef Test_MeasureVoltageICAtomic
TEST(MeasureVoltageICAtomic)
{
  DumpDebug0("MeasureVoltageICAtomic");

  PinML pins("pinGroup2");

  TMU.SetInvalidMeasureValue( pins, 1e33);
  FloatM1D invalidMeasureValue = TMU.GetInvalidMeasureValue( pins );
  CHECK_CLOSE( 1e33, invalidMeasureValue, 1e-10 );

  double time = 1.0e-3;
  FloatM1D aResults( pins.GetNumPins(), 0 );

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-5  );
  VI.ForceV( pins, 2.0, 6.0 );
  VI.ForceI( pins, 100e-3, 100e-3     );
  VI.SetClampsV(pins, 6.0, -6.0);
  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  VI.Gate( pins, VI_GATE_ON );

  //unsigned int measSamples;
  //double       measDelay;
  double       measVRange;
  double       wfAmplitude;
  double       wfOffset;
  double       wfFrequency;
  unsigned int wfSamples;
  double       wfStartValue;
  double       wfStopValue;
  double       wfSampleRate;
  double       wfPhase;
  unsigned int wfLoopCount;
  double       average;
  double       guardband = 0.1;

//------------------- Arbitrary Waveform --------------------
  //measDelay    = 400e-6;
  measVRange   = 6.0;
  wfSamples    = 450;
  wfSampleRate = 30000.0;
  wfLoopCount = 0;
  //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
  double dOffset = -5.0;
  double dAmpl = 10.0;

  VI.SetMeasureVRange ( pins, measVRange );

  TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
  CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

  TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
  TMU.SetVohVol( pins, 2.0 V, -2.0 V );
  time = 0.002;  // rise time
  TMU.SetTimeout( 0.05 );
  FloatM triggerTimeDelay(0.001);
  // FIXME See SPR172615 "VIS16/VI1x TMU.Start() fails with non-scalar parameters"
  // triggerTimeDelay[SITE_2] = 0.00101; // To exercise TMU_PR_START not scalar code
  TMU.SetTriggerTimeDelay(pins, triggerTimeDelay);
  TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  TIME.Wait(0.01);

  VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
  VI.SetWaveformRange( "MyArbWave", measVRange );
  VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
  VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

  FloatS1D dataS1D(wfSamples);
  RWFloatS1DIter dataS1DItr(dataS1D.Begin());
  double dStep = dAmpl/(wfSamples/3);
  for ( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
    if ( ii < wfSamples/3 ) {
      (*dataS1DItr) = ii*dStep + dOffset;
    } else if ( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) {
      (*dataS1DItr) = dAmpl + dOffset;
    } else {
      (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
    }
  }

  FloatM1D dataM1D(dataS1D);
  VI.LoadWaveform( "MyArbWave", dataM1D);
  VI.SelectWaveform("MyArbWave", pins);
  VI.PrepareWaveform();

//  VI.StartWaveform(pins );
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
//  TIME.Wait(0.01);
//  VI.StopWaveform(pins);
//  VI.DisconnectRipple( pins );

  TMUStatusM1D resStatus;
  TMUStatusM1D statusUtlVoidM1D(pins.GetNumPins(), UTL_VOID );

  // Measure Frequency atomic
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( UTL::TMU_STATUS_MEASURING, resStatus);
  TMU.SetVohVol( pins, 2.0 V, -2.0 V );
  double frequency = 66.7;  // period
  TMU.SetFrequencyMeasure( pins, frequency );
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
  TMU.Start( pins );
  FloatM1D measureAverageUtlVoidM1D( pins.GetNumPins(), UTL_VOID );
  TMU.ReadMeasureAverage( pins, aResults, measureAverageUtlVoidM1D );
  CHECK_CLOSE( 0, aResults, frequency * 0.1 ); // always measures 0 in simulation
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  // Measure Period atomic
  TMU.SetVohVol( pins, 3.0 V, -3.0 V );
  time = 0.015;  // period
  TMU.SetPeriodMeasure( pins, 65.0 );
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
  TMU.Start( pins );
  TMU.ReadMeasureAverage( pins, aResults, measureAverageUtlVoidM1D );
  CHECK_CLOSE( invalidMeasureValue, aResults, time * 0.1 ); // always measures invalidMeasureValue in simulation
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  // Measure Pulse Width atomic
  TMU.SetTimeout( 0.05 );
  TMU.SetVohVol( pins, 2.0 V, -2.0 V );
  time = 0.01;  // period
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
  TMU.Start( pins );
  TMU.ReadMeasureAverage( pins, aResults, measureAverageUtlVoidM1D );
  CHECK_CLOSE( invalidMeasureValue, aResults, time * 0.1 ); // always measures invalidMeasureValue in simulation
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  // Measure Pulse Width atomic
  TMU.SetTimeout( 0.05 );
  TMU.SetVohVol( pins, 2.0 V, -2.0 V );
  time = 0.005;  // period
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
  TMU.Start( pins );
  TMU.ReadMeasureAverage( pins, aResults, measureAverageUtlVoidM1D );
  CHECK_CLOSE( invalidMeasureValue, aResults, time * 0.1 ); // always measures invalidMeasureValue in simulation
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  VI.DeleteWaveform("MyArbWave");
  VI.DeleteAllWaveforms();

  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}
#endif

#ifdef Test_MeasureCurrentICAtomic
TEST(MeasureCurrentICAtomic)
{
  DumpDebug0("MeasureCurrentICAtomic");

  PinML pins("pin2");

  FloatM1D loadRes = mkM1D<FloatM1D, double>(pins, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 5.0e3 } }, { SITE_2, (vector<double> ) { 500.0 } } });

  TMU.SetInvalidMeasureValue( pins, 1e33);
  FloatM1D invalidMeasureValue = TMU.GetInvalidMeasureValue( pins );

  double time = 1.0e-3;
  double vRange = 6.0;
  FloatM1D aResults( pins.GetNumPins(), 0 );

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-9  );
  VI.ForceV( pins, 2.0, 6.0 );
  VI.ForceI( pins, 100e-3, 100e-3     );
  VI.SetClampsV(pins, 6.0, -6.0);
  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  VI.Gate( pins, VI_GATE_ON );

  //unsigned int measSamples;
  //double       measDelay;
  double       measVRange;
  double       wfAmplitude;
  double       wfOffset;
  double       wfFrequency;
  unsigned int wfSamples;
  double       wfStartValue;
  double       wfStopValue;
  double       wfSampleRate;
  double       wfPhase;
  unsigned int wfLoopCount;
  double       average;
  double       guardband = 0.1;

//------------------- Arbitrary Waveform --------------------
  //measDelay    = 400e-6;
  measVRange   = 6.0;
  wfSamples    = 450;
  wfSampleRate = 3000.0;
  wfLoopCount = 0;
  //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
  double dOffset = -5.0;
  double dAmpl = 10.0;


  VI.ForceV(pins, 0, vRange);
  double vHigh = 5.0;
  FloatM1D iHigh(pins.GetNumPins(), vHigh);
  iHigh = iHigh / loadRes;

  FloatM1D iRange = iHigh * 1.2;

  VI.SetMeasureIRange(pins, iRange);
  VI.SetClampsI(pins, iRange);

  TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
  CHECK_EQUAL( UTL::TMU_MEASURE_CURRENT, TMU.GetMeasureMode( pins ) );
  TMU.SetRange(pins, iRange, -iRange, TMU_MEASURE_CURRENT);
  TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.2));
  TMU.SetTimeout( 0.5 );
  TMU.SetTriggerTimeDelay(pins, 0.001);
  TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  TIME.Wait(0.01);

  VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
  VI.SetWaveformRange( "MyArbWave", measVRange );
  VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
  VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

  FloatS1D dataS1D(wfSamples);
  RWFloatS1DIter dataS1DItr(dataS1D.Begin());
  double dStep = dAmpl/(wfSamples/3);
  for ( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
    if ( ii < wfSamples/3 ) {
      (*dataS1DItr) = ii*dStep + dOffset;
    } else if ( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) {
      (*dataS1DItr) = dAmpl + dOffset;
    } else {
      (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
    }
  }

  FloatM1D dataM1D(dataS1D);
  VI.LoadWaveform( "MyArbWave", dataM1D);
  VI.SelectWaveform("MyArbWave", pins);
  VI.PrepareWaveform();

//    VI.StartWaveform(pins );
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
//  TIME.Wait(0.01);
//  VI.StopWaveform(pins);
//  VI.DisconnectRipple( pins );

  // Measure Rise Time atomic
  TMU.SetTimeout( 0.5 );
  TMU.SetRiseTimeMeasure( pins );
  TIME.Wait(0.005);
  time = 0.01;  // rise time
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
  TMU.Start( pins );
  FloatM1D measureAverageUtlVoidM1D( pins.GetNumPins(), UTL_VOID );
  TMU.ReadMeasureAverage( pins, aResults, measureAverageUtlVoidM1D );
  CHECK_CLOSE( invalidMeasureValue, aResults, time * 0.1 ); // always measures invalidMeasureValue in simulation
  TMUStatusM1D resStatus;
  TMUStatusM1D statusUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ) );
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  // Measure Fall Time atomic
//  TMU.SetTimeout( 0.05 );
//  TMU.SetIohIol(pins, iHigh*0.6, iHigh*(-0.6));
//    TIME.Wait(0.005);
//    time = 0.003;  // fall time
//  TMU.SetFallTimeMeasure( pins );
//    VI.StartWaveform(pins );
//  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
//  TMU.Start( pins );
//  TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
//  CHECK_CLOSE( time, aResults, time * 0.1 );
//  TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_MEASURING ) );
//  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
//  CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pins ) );
//  VI.StopWaveform(pins);
//  VI.DisconnectRipple( pins );

  // Measure Frequency atomic
  TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.2));
  TIME.Wait(0.005);
  double frequency = 6.67;  // period
  TMU.SetFrequencyMeasure( pins, frequency );
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
  TMU.Start( pins );
  TMU.ReadMeasureAverage( pins, aResults, measureAverageUtlVoidM1D );
  CHECK_CLOSE( 0, aResults, frequency * 0.1 ); // always measures 0 in simulation
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  // Measure Period atomic
  TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
  TIME.Wait(0.005);
  time = 0.15;  // period
  TMU.SetPeriodMeasure( pins, 6.50 );
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
  TMU.Start( pins );
  TMU.ReadMeasureAverage( pins, aResults, measureAverageUtlVoidM1D );
  CHECK_CLOSE( invalidMeasureValue, aResults, time * 0.1 ); // always measures invalidMeasureValue in simulation
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  // Measure Pulse Width atomic
  TMU.SetTimeout( 0.5 );
  TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
  TIME.Wait(0.005);
  time = 0.1;  // period
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
  TMU.Start( pins );
  TMU.ReadMeasureAverage( pins, aResults, measureAverageUtlVoidM1D );
  CHECK_CLOSE( invalidMeasureValue, aResults, time * 0.1 ); // always measures invalidMeasureValue in simulation
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  // Measure Pulse Width atomic
  TMU.SetTimeout( 0.5 );
  TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
  TIME.Wait(0.005);
  time = 0.05;  // period
  TMU.SetPulseWidthMeasure( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
  TMU.Start( pins );
  TMU.ReadMeasureAverage( pins, aResults, measureAverageUtlVoidM1D );
  CHECK_CLOSE( invalidMeasureValue, aResults, time * 0.1 ); // always measures invalidMeasureValue in simulation
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  VI.DeleteWaveform("MyArbWave");
  VI.DeleteAllWaveforms();

  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}
#endif

#ifdef Test_MeasureSineFrequencyByCount
TEST(MeasureSineFrequencyByCount)
{
  DumpDebug0("MeasureSineFrequencyByCount");

  PinML pins("pinGroup2");

  TMU.SetInvalidMeasureValue( pins, 1e33);
  CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

  FloatM1D aResults( pins.GetNumPins(), 0 );

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-4  );
  VI.ForceV( pins, 2.0, 6.0 );
  VI.ForceI( pins, 100e-3, 100e-3     );
  VI.SetClampsV(pins, 6.0, -6.0);
  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  VI.Gate( pins, VI_GATE_ON );

  //unsigned int measSamples;
  //double       measDelay;
  double       measVRange;
  double       wfAmplitude;
  double       wfOffset;
  double       wfFrequency;
  unsigned int wfSamples;
  double       wfStartValue;
  double       wfStopValue;
  double       wfSampleRate;
  double       wfPhase;
  unsigned int wfLoopCount;
  double       average;
  double       guardband = 0.1;

  //------------------ Sine Waveform --------------------

  //measDelay   = 20e-6;
  measVRange  = 6.0;
  wfAmplitude = 4.0;
  wfOffset    = 0.0;
  wfFrequency = 240.0;
  wfSamples   = 500;
  //    wfPhase     = -1.5708;
  wfPhase     = -2.0;
  wfLoopCount = 200;
  //measSamples = (unsigned int)((1 / wfFrequency) / measDelay);

  VI.SetMeasureVRange ( pins, measVRange );

  TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
  CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

  TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
  TMU.SetVohVol( pins, 2.0 V, -2.0 V );
  TMU.SetTimeout( 1.0 );
  TMU.SetTriggerTimeDelay(pins, 0.001);
  TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  TIME.Wait(0.01);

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

  VI.SelectWaveform("SineWaveform", pins);
  VI.PrepareWaveform();

  std::vector<unsigned int> const pulseCount = { 100, 0 };  // last value chosen for GCOV getCorrectPeriod(), adds 30 sec to EUT execution time
  //std::vector<unsigned int> const pulseCount = { 100, 0, 10081 };  // last 2 values chosen for GCOV getCorrectPeriod(), adds 6 min to EUT execution time

  for ( auto itr(pulseCount.begin()), iEnd(pulseCount.end()); itr != iEnd; ++itr ) {
    VI.StartWaveform(pins);
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    TMU.MeasureFrequencyByCount(pins, *itr, wfFrequency, aResults, wfFrequency);
    if ( isDebug() )
      std::cout << "-- line, " << __LINE__ << ", pulseCount, " << *itr << ", exp, " << wfFrequency << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( wfFrequency, aResults, wfFrequency * 0.1 );

    TMUStatusM1D statusUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
    TMUStatusM1D resStatus;
    TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
    CHECK_EQUAL( TMU_STATUS_BUSY, resStatus ); // always TMU_STATUS_BUSY in simulation
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );
  }

  VI.DeleteWaveform("SineWaveform");

  VI.DeleteAllWaveforms();

  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}
#endif

#ifdef Test_MeasureRampFrequencyByCount
TEST(MeasureRampFrequencyByCount)
{
  DumpDebug0("MeasureRampFrequencyByCount");

  PinML pins("pinGroup2");

  TMU.SetInvalidMeasureValue( pins, 1e33);
  CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

  double frequency = 100.0;
  FloatM1D aResults( pins.GetNumPins(), 0 );

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-5  );
  VI.ForceV( pins, 2.0, 6.0 );
  VI.ForceI( pins, 100e-3, 100e-3     );
  VI.SetClampsV(pins, 6.0, -6.0);
  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  VI.Gate( pins, VI_GATE_ON );

  unsigned int measSamples;
  //double       measDelay;
  double       measVRange;
  double       wfAmplitude;
  double       wfOffset;
  double       wfFrequency;
  unsigned int wfSamples;
  double       wfStartValue;
  double       wfStopValue;
  double       wfSampleRate;
  double       wfPhase;
  unsigned int wfLoopCount;
  double       average;
  double       guardband = 0.1;

  //------------------- Ramp Waveform --------------------

  //measDelay    = 80e-6;
  measVRange   = 6.0;
  wfSamples    = 50;
  wfStartValue = -5.0;
  wfStopValue  = 5.0;
  wfSampleRate = 20000.0;
  wfLoopCount = 0;

  VI.SetMeasureVRange ( pins, measVRange );

  TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
  CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

  frequency = wfSampleRate / wfSamples;

  TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
  TMU.SetVohVol( pins, 3.0 V, -3.0 V );
  TMU.SetTimeout( 0.03 );
  TMU.SetTriggerTimeDelay(pins, 0.01);
  TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );
  TMU.SetRiseTimeMeasure( pins );

  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  TIME.Wait(0.01);

  VI.DefineRampWaveform ("RampWaveform", pins, wfStartValue, wfStopValue, wfSamples);
  VI.SetWaveformRange("RampWaveform", measVRange);
  VI.SetWaveformSampleRate("RampWaveform", wfSampleRate);
  VI.SetWaveformLoopCount("RampWaveform", wfLoopCount);
  VI.LoadWaveform("RampWaveform");

  VI.SelectWaveform("RampWaveform", pins);
  VI.PrepareWaveform();

//  TMU.Start( pins );
  VI.StartWaveform(pins);
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  TMU.MeasureFrequencyByCount(pins, 100, frequency, aResults, frequency);
//  std::cout << "-- line, " << __LINE__ << ", exp, " << frequency << ", meas, " << aResults << std::endl;
  CHECK_CLOSE( frequency, aResults, frequency * 0.1 );

  TMUStatusM1D resStatus;
  TMUStatusM1D statusUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_BUSY, resStatus ); // always TMU_STATUS_BUSY in simulation
  CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType( pins ) );

  //    delayMgr.Wait(0.15);
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );
  VI.DeleteWaveform("RampWaveform");

  VI.DeleteAllWaveforms();

  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}
#endif

#ifdef Test_MeasureArbitraryFrequencyByCount
TEST(MeasureArbitraryFrequencyByCount)
{
  DumpDebug0("MeasureArbitraryFrequencyByCount");

  PinML pins("pinGroup2");

  TMU.SetInvalidMeasureValue( pins, 1e33);
  CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

  double frequency = 100.0;
  FloatM1D aResults( pins.GetNumPins(), 0 );

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-6  );
  VI.ForceV( pins, 2.0, 6.0 );
  VI.ForceI( pins, 100e-3, 100e-3     );
  VI.SetClampsV(pins, 6.0, -6.0);
  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  VI.Gate( pins, VI_GATE_ON );

  //unsigned int measSamples;
  //double       measDelay;
  double       measVRange;
  double       wfAmplitude;
  double       wfOffset;
  double       wfFrequency;
  unsigned int wfSamples;
  double       wfStartValue;
  double       wfStopValue;
  double       wfSampleRate;
  double       wfPhase;
  unsigned int wfLoopCount;
  double       average;
  double       guardband = 0.1;

//------------------- Arbitrary Waveform --------------------
  //measDelay    = 400e-6;
  measVRange   = 6.0;
  wfSamples    = 300;
  wfSampleRate = 90000.0;
  wfLoopCount = 0;
  //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
  double dOffset = -5.0;
  double dAmpl = 10.0;

  frequency = wfSampleRate/wfSamples;
  VI.SetMeasureVRange ( pins, measVRange );

  TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
  CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  TIME.Wait(0.01);

  VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
  VI.SetWaveformRange( "MyArbWave", measVRange );
  VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
  VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

  FloatS1D dataS1D(wfSamples);
  RWFloatS1DIter dataS1DItr(dataS1D.Begin());
  double dStep = dAmpl/(wfSamples/3);
  for ( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
    if ( ii < 3*wfSamples/10 ) {
      (*dataS1DItr) = ii*dStep + dOffset;
    } else if ( (ii >= 3*wfSamples/10)  && (ii < 7*wfSamples/10) ) {
      (*dataS1DItr) = dAmpl + dOffset;
    } else {
      (*dataS1DItr) = dAmpl - (ii - 7*wfSamples/10 + 1)*dStep + dOffset;
    }
  }

  TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
  TMU.SetVohVol( pins, 2.0 V, -2.0 V );
  TMU.SetTimeout( 1.0 );
  TMU.SetTriggerTimeDelay(pins, 0.001);
  TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

  FloatM1D dataM1D(dataS1D);
  VI.LoadWaveform( "MyArbWave", dataM1D);
  VI.SelectWaveform("MyArbWave", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  TIME.Wait(0.015);
  int pulseCount = 200;
  TMU.MeasureFrequencyByCount(pins, pulseCount, frequency, aResults, frequency);

  CHECK_CLOSE( frequency, aResults, frequency * 0.1 );

  TMUStatusM1D resStatus;
  TMUStatusM1D statusUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_BUSY, resStatus ); // always TMU_STATUS_BUSY in simulation
  CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType( pins ) );

  FloatM1D resolutionM1D;
  FloatM1D resolutionUtlVoidM1D( pins.GetNumPins(), UTL_VOID );
  double expResolution = frequency/(pulseCount * 1.1);
  TMU.ReadResolution(pins, resolutionM1D, resolutionUtlVoidM1D);
  CHECK_CLOSE(expResolution, resolutionM1D, expResolution * 0.1);
  UnsignedM1D pulsesM1D;
  UnsignedM1D pulsesUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
  int expPulseCount = (int)(pulseCount*1.1);
  TMU.ReadPulseCount(pins, pulsesM1D, pulsesUtlVoidM1D);
  int expPulseRes = (int)(expResolution * 2);
  // CHECK_CLOSE(expPulseCount, pulsesM1D, expPulseRes); result is meaningless in simulation with UTL_VOID
  FloatM1D gateM1D;
  FloatM1D gateTimeUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
  double expGateTime = pulseCount*1.1/frequency;
  TMU.ReadGateTime(pins, gateM1D, gateTimeUtlVoidM1D);
  CHECK_CLOSE(expGateTime, gateM1D, expGateTime * 0.01);
  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  VI.DeleteWaveform("MyArbWave");
  VI.DeleteAllWaveforms();

  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}
#endif

#ifdef Test_MeasureVoltageIC
TEST(MeasureVoltageIC)
{
  DumpDebug0("MeasureVoltageIC");

  PinML pins("pinGroup2");

  TMU.SetInvalidMeasureValue( pins, 1e33);
  CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

  double time = 1.0e-3;
  FloatM1D aResults( pins.GetNumPins(), 0 );

  VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-5  );
  VI.ForceV( pins, 2.0, 6.0 );
  VI.ForceI( pins, 100e-3, 100e-3     );
  VI.SetClampsV(pins, 6.0, -6.0);
  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
  VI.Gate( pins, VI_GATE_ON );

  //unsigned int measSamples;
  //double       measDelay;
  double       measVRange;
  double       wfAmplitude;
  double       wfOffset;
  double       wfFrequency;
  unsigned int wfSamples;
  double       wfStartValue;
  double       wfStopValue;
  double       wfSampleRate;
  double       wfPhase;
  unsigned int wfLoopCount;
  double       average;
  double       guardband = 0.1;

//------------------- Arbitrary Waveform --------------------
  //measDelay    = 400e-6;
  measVRange   = 6.0;
  wfSamples    = 450;
  wfSampleRate = 30000.0;
  wfLoopCount = 0;
  //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
  double dOffset = -5.0;
  double dAmpl = 10.0;

  VI.SetMeasureVRange ( pins, measVRange );

  TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
  CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

  TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
  TMU.SetVohVol( pins, 2.0 V, -2.0 V );
  time = 0.002;
  TMU.SetTimeout( 0.03 );
  TMU.SetTriggerTimeDelay(pins, 0.001 * 2);
  TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

  VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
  TIME.Wait(0.01);

  VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
  VI.SetWaveformRange( "MyArbWave", measVRange );
  VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
  VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

  FloatS1D dataS1D(wfSamples);
  RWFloatS1DIter dataS1DItr(dataS1D.Begin());
  double dStep = dAmpl/(wfSamples/3);
  for ( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
    if ( ii < wfSamples/3 ) {
      (*dataS1DItr) = ii*dStep + dOffset;
    } else if ( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) {
      (*dataS1DItr) = dAmpl + dOffset;
    } else {
      (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
    }
  }

  FloatM1D dataM1D(dataS1D);
  VI.LoadWaveform( "MyArbWave", dataM1D);
  VI.SelectWaveform("MyArbWave", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  time = 0.01;
  TMU.MeasurePulseWidth( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW, aResults, FloatM1D( pins.GetNumPins(), time ) );
  CHECK_CLOSE( time, aResults, time * 0.1 );

  TMUStatusM1D resStatus;
  TMUStatusM1D statusUtlVoidM1D(pins.GetNumPins(), UTL_VOID );
  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );

  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  time = 0.005;
  TMU.MeasurePulseWidth( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH, aResults, FloatM1D( pins.GetNumPins(), time ) );
  CHECK_CLOSE( time, aResults, time * 0.1 );

  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );

  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  time = 0.002;
  TIME.Wait(0.015);
  TMU.MeasureRiseTime( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
  CHECK_CLOSE( time, aResults, time * 0.1 );

  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ) );

  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  time = 0.015;
  TIME.Wait(0.015);
  TMU.MeasurePeriod( pins, 66.7, UTL::TMU_FALLING_EDGE, aResults, FloatM1D( pins.GetNumPins(), time ) );
  CHECK_CLOSE( time, aResults, time * 0.1 );

  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );

  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  double frequency = 66.7;
  TMU.MeasureFrequency( pins, frequency, UTL::TMU_FALLING_EDGE, aResults, FloatM1D( pins.GetNumPins(), frequency ) );
  CHECK_CLOSE( frequency, aResults, frequency * 0.1 );

  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );

  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  VI.StartWaveform(pins );
  VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

  time = 0.002;
  TIME.Wait(0.005);
  TMU.MeasureFallTime( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
  CHECK_CLOSE( time, aResults, time * 0.1 );

  TMU.ReadStatus( pins, resStatus, statusUtlVoidM1D );
  CHECK_EQUAL( TMU_STATUS_MEASURING, resStatus );
  CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pins ) );

  VI.StopWaveform(pins);
  VI.DisconnectRipple( pins );

  VI.DeleteWaveform("MyArbWave");
  VI.DeleteAllWaveforms();

  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}
#endif

#ifdef Test_Initialize
TEST( Initialize )
{
  DumpDebug0("Initialize");

  // test using pinlist
  PinML pins("pinGroup1+pinGroupGangBy2");
  CHECK( pins.Valid() );
  PinM pin1("pin1");
  PinM pin2("pin2");
  PinM pin3("pin3");

  // Set properties to their non-default value for multiple pins

// ---------------------------------------------- Ranges ----------------------------------------------
  double max = 15.0, min = -5;
  TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_VOLTAGE );

  max = 2.0e-3; min = -2.0e-3;
  TMU.SetRange( pins, max, min, UTL::TMU_MEASURE_CURRENT );

// ---------------------------------------------- Levels ----------------------------------------------

  double voh = 3.0, vol = 1.2;
  TMU.SetVohVol( pins, voh, vol );

  double ioh = 1.0e-3, iol = -1.0e-3;
  TMU.SetIohIol( pins, ioh, iol );

// ---------------------------------------------- Trigger ----------------------------------------------

  StringS syncRefName("Sync1");
  UnitTestSetupObjects setupObjects("SyncTable2");
  CHECK(setupObjects.Valid());
  DIGITAL.ConnectSyncRefTrigger(syncRefName, "mixPin", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
  TMU.SetTrigger( pins, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );

  // VIS16/VI1 ignore the edge type for immediate triggering
  TMU.SetTrigger( pin3, pin3, UTL::TMU_TRIGGER_IMMEDIATE, UTL::TMU_FALLING_EDGE );

  double timeDelay = 10.0e-3;
  TMU.SetTriggerTimeDelay( pins, timeDelay );

// ---------------------------------------------- Measure ----------------------------------------------

  double invalidMeasureValue = 666;
  TMU.SetInvalidMeasureValue( pins, invalidMeasureValue );

  TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
  TMU.SetFallTimeMeasure(pins);

  // The VIS16 TMU support only supports asynchronous mode for MeasureFrequencyByCount();
  // So it is not possible to have a trigger mode of TRIGGER_START for VIS16 only TRIGGER_NOW.

// -------------------------------------------- Initialize ---------------------------------------------

  TMU.Initialize( pin2 );

  // Check that pin2 values went to their default state and other pin values did not change

// ---------------------------------------------- Ranges ----------------------------------------------

  CHECK_CLOSE( VIS16_IRANGE_3MA, TMU.GetRangeMax( pin1, UTL::TMU_MEASURE_CURRENT ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( - VIS16_IRANGE_3MA, TMU.GetRangeMin( pin1, UTL::TMU_MEASURE_CURRENT ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( VIS16_VFORCE_RANGE_20V, TMU.GetRangeMax( pin1, UTL::TMU_MEASURE_VOLTAGE ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( -VIS16_VFORCE_RANGE_20V, TMU.GetRangeMin( pin1, UTL::TMU_MEASURE_VOLTAGE ), VIS16_DATA_TOLERANCE );

  CHECK_CLOSE( VIS16_IRANGE_100MA, TMU.GetRangeMax( pin2, UTL::TMU_MEASURE_CURRENT ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( - VIS16_IRANGE_100MA, TMU.GetRangeMin( pin2, UTL::TMU_MEASURE_CURRENT ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( VIS16_VFORCE_RANGE_2V, TMU.GetRangeMax( pin2, UTL::TMU_MEASURE_VOLTAGE ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( -VIS16_VFORCE_RANGE_2V, TMU.GetRangeMin( pin2, UTL::TMU_MEASURE_VOLTAGE ), VIS16_DATA_TOLERANCE );

// ---------------------------------------------- Levels ----------------------------------------------

  CHECK_CLOSE( voh, TMU.GetVoh( pin1 ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( vol, TMU.GetVol( pin1 ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( ioh, TMU.GetIoh( pin1 ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( iol, TMU.GetIol( pin1 ), VIS16_DATA_TOLERANCE );

  CHECK_CLOSE( VOH_DFLT, TMU.GetVoh( pin2 ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( VOL_DFLT, TMU.GetVol( pin2 ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( IOH_DFLT, TMU.GetIoh( pin2 ), VIS16_DATA_TOLERANCE );
  CHECK_CLOSE( IOL_DFLT, TMU.GetIol( pin2 ), VIS16_DATA_TOLERANCE );

// ---------------------------------------------- Trigger ----------------------------------------------

  CHECK_EQUAL( UTL::TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType( pin1 ) );
  // The edge type is neither rising nor falling for SyncRef triggering
  //CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pin1 ) );
  CHECK_EQUAL( syncRefName, TMU.GetTriggerSyncRef( pin1 ) );
  CHECK_EQUAL( timeDelay, TMU.GetTriggerTimeDelay( pin1 ) );

  // VIS16/VI1 ignore the edge type for immediate triggering
  //CHECK_EQUAL( UTL::TMU_FALLING_EDGE, TMU.GetTriggerEdge( pin3 ) );
  CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pin3 ) );

  CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pin2 ) );
  CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pin2 ) );
  CHECK_EQUAL( "", TMU.GetTriggerSyncRef( pin2 ) );
  CHECK_EQUAL( 0.0, TMU.GetTriggerTimeDelay( pin2 ) );

  DIGITAL.DisconnectSyncRef(syncRefName);

// ---------------------------------------------- Measure ----------------------------------------------

  CHECK_CLOSE( invalidMeasureValue, TMU.GetInvalidMeasureValue( pin1 ), VIS16_DATA_TOLERANCE );
  CHECK_EQUAL( UTL::TMU_MEASURE_CURRENT, TMU.GetMeasureMode( pin1 ) );
  CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pin1 ) );
  CHECK_EQUAL( UTL::TMU_CMP_HIGH, TMU.GetStartComparator( pin1 ) );
  CHECK_EQUAL( UTL::TMU_CMP_LOW, TMU.GetStopComparator( pin1 ) );
  CHECK_EQUAL( UTL::TMU_FALLING_EDGE, TMU.GetStartEdge( pin1 ) );
  CHECK_EQUAL( UTL::TMU_FALLING_EDGE, TMU.GetStopEdge( pin1 ) );
  CHECK_EQUAL( UTL::TMU_TRIGGER_NOW, TMU.GetTriggerMode( pin1 ) );

  CHECK_CLOSE( UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue( pin2 ), VIS16_DATA_TOLERANCE );
  CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pin2 ) );
  CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pin2 ) );
  CHECK_EQUAL( UTL::TMU_CMP_LOW, TMU.GetStartComparator( pin2 ) );
  CHECK_EQUAL( UTL::TMU_CMP_HIGH, TMU.GetStopComparator( pin2 ) );
  CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetStartEdge( pin2 ) );
  CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetStopEdge( pin2 ) );
  CHECK_EQUAL( UTL::TMU_TRIGGER_NOW, TMU.GetTriggerMode( pin2 ) );

// The TMU generic driver stores the values returned by TMU.GetMeasureRefPins() and TMU.GetMeasureTriggerPins().
// Once those values get set, they do not get reset back to UTL_VOID until the driver is reloaded.
//  CHECK_EQUAL( UTL_VOID, TMU.GetMeasureRefPins( ) );
//  CHECK_EQUAL( UTL_VOID, TMU.GetMeasureTriggerPins( ) );
  CHECK( TMU.GetMeasureRefPins( ) != UTL_VOID );
  CHECK( TMU.GetMeasureTriggerPins( ) != UTL_VOID );

// ------------------------------------------- Miscellaneous -------------------------------------------

#if 0  // TMU.Initialize() does not change the TMU Timeout Property value
  CHECK_CLOSE( 1.0, TMU.GetTimeout(), VIS16_DATA_TOLERANCE );
#endif

  pins = "pinGroup1 + pinGroup2";
  TMU.Initialize( pins );
} // TEST(Initialize)
#endif

#ifdef Test_Miscellaneous
TEST( Miscellaneous )
{
  DumpDebug0("Miscellaneous");

  TMU.SetTimeout( 2.0 );
  CHECK_CLOSE( 2.0, TMU.GetTimeout(), 1e-10 );
  TMU.SetTimeout( 1.0 );
  CHECK_CLOSE( 1.0, TMU.GetTimeout(), 1e-10 );

  if ( isPHX ) {
    // Confirm these API's do not result in an error being reported if they are used in a SEQ recording
    // - Same as above
    DumpDebug1("SEQ recording Miscellaneous API's");
    SEQ.DeleteAll();
    SEQ.BeginRecording("VIS16_TMU_Seq_MiscellaneousTest");
    {
      TMU.SetTimeout( 2.0 );
      CHECK_CLOSE( 2.0, TMU.GetTimeout(), 1e-10 );
      TMU.SetTimeout( 1.0 );
      CHECK_CLOSE( 1.0, TMU.GetTimeout(), 1e-10 );
    }
    SEQ.EndRecording();
    DumpDebug1("SEQ.Start VIS16_TMU_Seq_MiscellaneousTest");
    SEQ.Start("VIS16_TMU_Seq_MiscellaneousTest");
    if (SEQ.Wait()) {
      DumpSeqTimeout("VIS16_TMU_Seq_MiscellaneousTest");
      SEQ.Stop();
    }
    SEQ.DeleteAll();
  }
}  // TEST( Miscellaneous )
#endif
