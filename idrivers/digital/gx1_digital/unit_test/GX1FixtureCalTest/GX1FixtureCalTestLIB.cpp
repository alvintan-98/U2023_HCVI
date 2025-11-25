////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:     Adel Sawaya
// Module:      GX1FixtureCalTestLIB.cpp
//
// Description:
//      Hardware unit test for testing GX1 CalibrateFixture API.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include <unit_test/LtxUtso.h>
#include <corelib/caldata/CalFile.h>
#include "dev/UTL_ModelSupport.h" // for UTLCalibration
#include "UTL_ModelInterface.h" // for UTL_FixtureCalibration
#include "dev/UnisonDriver.h"

using namespace LTXC;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
//----------------------------------------------------------------------------
class TestMsg 
{
public:
  TestMsg(std::string msg) : _msg(msg) {
        std::cout << "-----------------------------" << std::endl;
        std::cout << "Entering TEST(" << _msg << ")" << std::endl;
    }

    ~TestMsg() {
        std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
    }
private:
  const std::string  _msg;
};

//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return debug;
}

//----------------------------------------------------------------------------
bool IsSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
}

UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

}

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  TestMsg tm("ExtendedValidation");
  char const pinname[] = "AllPins";
  char const IUname[] = "";
  char const drivername[] = "digital";
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);  
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);

}


// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   TestEut.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
  // run on simulator only
  if (!IsSim())
    return;
    
  TestMsg tm("NegativeTests");
  BoolS LoadFromFile(true);
  PinML TestPins("AllPins");
  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile(""); // Loading an empty string.
  
  if (IsSim())
    setenv("CAL_DEBUG", "1", 1); // to force the fixture Cal to happen in sim

  test_result = DIGITAL.CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);

  if (IsSim())
      setenv("FIXTURE_CAL_DEBUG", "1", 1); // to force the fixture Cal to happen in sim

  TMResultM status = UTL_CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
  CHECK(status == TM_FAIL);

} 

//----------------------------------------------------------------------------
TEST(TestGX1FixtureCal_LoadFromFile)
{
  if (! IsSim() )
    return;

  TestMsg tm("TestGx1FixtureCal LoadFromFile");
  BoolS LoadFromFile(true);
  PinML TestPins("AllPins");
  TMResultM test_result = TM_NOTEST;
  StringS CalibrationFile("fixtureCal");
    
  test_result = DIGITAL.CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
  CHECK( 1 ==  1 );

  TMResultM status = UTL_CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
  CHECK(status == TM_PASS);

}

//----------------------------------------------------------------------------
TEST(TestGX1FixtureCal_DoTDR)
{
  TestMsg tm("TestGX1FixtureCal DoTDR");
  BoolS LoadFromFile(false);
  PinML TestPins("AllPins");
  TMResultM test_result = TM_NOTEST;
  //return;
  //When running this ut from Optool the xml file will be generated and stored in:
  ///opt/ltx/testers/<TESTER_NAME>/calfiles/.
  // if run from nightly build the xml file will be generated in the unit_test/FixtureCalTest/x86_64_linux_2.6.32/

    if ( IsDebug()){
      char *ltxTester = getenv("LTX_TESTERS");
      std::cout <<" ltxTester = " <<((ltxTester != NULL) ? ltxTester : "Undefined") <<std::endl;
      
      char *calFiles = getenv("CALFILES");
      std::cout <<" CALFILES = " <<((calFiles!= NULL) ? calFiles : "Undefined") <<std::endl;
    }

    StringS CalibrationFile("GX1fixtureCalTdrMeas");
    
    setenv("ev_TcalNoPrompt", "1", 1); // don't ask to remove the part from the DUT
    test_result = DIGITAL.CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);

    // Read the calfile generated by doing the TDR and check to expected.

    char *calFiles = getenv("CALFILES");
    Core::CalData SavedLengths;
    StringS FilePath = UTLCalibration::GetCalFilePath();
    FilePath += CalibrationFile;
    FilePath += ".xml";
		SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));
		SavedLengths.load();				// load in factors
		const Core::CalData::Element &root(SavedLengths.root());
		const Core::CalData::Element &lengths(root["DIBLengths"]);

		const utl_IPinML PI = UTL_GetInternalPinML(TestPins);
		utl_IPinMLIter p1;
    FloatM1D Offs(TestPins.GetNumPins(), -100.0);
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    string Buff;
		utl_IRWFloatM1DIter FD(Offs, p1);
		for (p1 = PI.Begin(); !p1.End(); ++p1) {
      const char *res_name = RM -> GetResourceName((*p1).GetResource());
      if (res_name != NULL) {
        if ((res_name[0] >= '0') && (res_name[0] <= '9')) {
          Buff = "DP";
          Buff += res_name;
          res_name = Buff.c_str();
        }
        if (lengths.find(res_name) != NULL) {
          *FD = lengths[res_name].getD();
          if (IsDebug())
            cout << " Length read from file " << FilePath << std::setw(8) << left <<" "<< res_name << " is = " <<*FD<< endl;
          if (IsSim() )
            CHECK_CLOSE( 3.0e-9, *FD , 1.0e-12); 
          else 
            CHECK_CLOSE( 0.0e-12, *FD , 700.0e-12); // expect 0pS because it is running without a loadBoard.

        }
        else{
          cout << "TestGX1FixtureCal_DoTDR: No factor length found for " << std::setw(16) << left << res_name << " in " << FilePath << endl;
          CHECK( false ); // force a fail
        }
      }
    }
    //	SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));
    //	SavedLengths.load();				// load in factors

}


//----------------------------------------------------------------------------
TEST(TestGX1PhasedFixtureCal_DoTDR)
{
  TestMsg tm("TestGX1PhasedFixtureCal DoTDR");
  BoolS LoadFromFile(false);
  PinML TestPins("AllPins");
  //return;
  //When running this ut from Optool the xml file will be generated and stored in:
  ///opt/ltx/testers/<TESTER_NAME>/calfiles/.
  // if run from nightly build the xml file will be generated in the unit_test/FixtureCalTest/x86_64_linux_2.6.32/

    if ( IsDebug()){
      char *ltxTester = getenv("LTX_TESTERS");
      std::cout <<" ltxTester = " <<((ltxTester != NULL) ? ltxTester : "Undefined") <<std::endl;
      
      char *calFiles = getenv("CALFILES");
      std::cout <<" CALFILES = " <<((calFiles!= NULL) ? calFiles : "Undefined") <<std::endl;
    }

    StringS CalibrationFile("GX1PhasedfixtureCalTdrMeas");
    
    setenv("ev_TcalNoPrompt", "1", 1); // don't ask to remove the part from the DUT
    TMResultM result = UTL_CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
    CHECK(result == TM_PASS);

    // Read the calfile generated by doing the TDR and check to expected.

    char *calFiles = getenv("CALFILES");
    Core::CalData SavedLengths;
    StringS FilePath = UTLCalibration::GetCalFilePath();
    FilePath += CalibrationFile;
    FilePath += ".xml";
		SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));
		SavedLengths.load();				// load in factors
		const Core::CalData::Element &root(SavedLengths.root());
		const Core::CalData::Element &lengths(root["DIBLengths"]);

		const utl_IPinML PI = UTL_GetInternalPinML(TestPins);
		utl_IPinMLIter p1;
    FloatM1D Offs(TestPins.GetNumPins(), -100.0);
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    string Buff;
		utl_IRWFloatM1DIter FD(Offs, p1);
		for (p1 = PI.Begin(); !p1.End(); ++p1) {
      const char *res_name = RM -> GetResourceName((*p1).GetResource());
      if (res_name != NULL) {
        if ((res_name[0] >= '0') && (res_name[0] <= '9')) {
          Buff = "DP";
          Buff += res_name;
          res_name = Buff.c_str();
        }
        if (lengths.find(res_name) != NULL) {
          *FD = lengths[res_name].getD();
          if (IsDebug())
            cout << " Length read from file " << FilePath << std::setw(8) << left <<" "<< res_name << " is = " <<*FD<< endl;
          if (IsSim() )
            CHECK_CLOSE( 3.0e-9, *FD , 1.0e-12); 
          else 
            CHECK_CLOSE( 0.0e-12, *FD , 700.0e-12); // expect 0pS because it is running without a loadBoard.

        }
        else{
          cout << "TestGX1FixtureCal_DoTDR: No factor length found for " << std::setw(16) << left << res_name << " in " << FilePath << endl;
          CHECK( false ); // force a fail
        }
      }
    }
    //	SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));
    //	SavedLengths.load();				// load in factors

}
