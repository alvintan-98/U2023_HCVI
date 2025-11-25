//-----------------------------------------------------------------------------
// <uniqueName>LIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the cbit_dibu driver.
// Requires a tester with at least 1 dibu board, in order to pass.
// The TestEut.uno file must be adjusted to match the dibu board in the
// particular tester.
//
// This is a 2 sites program.
// pin1 are cbits 1 and 7.
// pin2 are cbits 2 and 8.
// pin3 are cbits 3 and 9.
// pin4 are cbits 4 and 10.
// pinGroup1 = pin1+pin2+pin3+pin4
//
//-----------------------------------------------------------------------------

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include "dev/UTLDriverManager.h"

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

  // <add local helpers here>
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  // <add pin as many pinname, hwType and UTL_AddValidationTypes as desired>
  char const pinname[] = "pinGroup1";
  char const IUname[] = "cbit_dibu";
  char const drivername[] = "cbit_dibu";

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);  
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Test the default status values
TEST(Defaults)
{
  // run both on simulator amd tester

  // test using pinlist
  PinML pins("pinGroup1");
  CHECK(pins.Valid());

  for (int cnt = 3; --cnt;) {

    // <add checks here>

    // test again after sot
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
// No noop for cbit_dibu
TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

  // <add checks here>
}

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("<pinname>");
  FloatS1D fmin, fmax;

  // <add checks here>
  // TODO no constraints test for enums yet

  //<DRV>.GetConstraints(pins, <DRV>_CONSTR_<API_NAME>, fmax, fmin);
  //CHECK_EQUAL(<min double value>, fmin);
  //CHECK_EQUAL(<max double value>, fmax);
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   TestEut.ut
//   unsetenv LTX_UT_ERROR_HANDLER
// NegativeTests may be broken down into many TEST blocks, one per API section
TEST(NegativeTests)
{
  // run on simulator only
  if (!isSim())
    return;

  // only test for error generated in physical idriver
  // some generic idriver may be tested here (idriver/apps UT)
  // do not test dmd services and utl_support layers ($DMD/src/services/UT)

  // <add checks here>

}

// Test the API's in sections
// prefer CHECK_EQUAL() and CHECK_CLSOE() instead of CHECK()
// Test the ApiSection1 routines
TEST(ApiSection1)
{
  // run both on simulator and tester

  // <add checks here>

}

// Test the ApiSection2 routines
TEST(ApiSection2)
{
  // run both on simulator and tester

  // <add checks here>

}

// Test the ApiSection3 routines
TEST(ApiSection3)
{
  // run both on simulator and tester

  // <add checks here>

}

// Test the default status values at eot
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(DefaultAtEndOfTest)
{
  // run both on simulator amd tester

  // <add checks here>

}

// Test the API routines requiring real tester
// Test UseCase1
TEST(UseCase1)
{
  // run on tester only
  if (isSim())
    return;

  // <add checks here>

}

// Test UseCase2
TEST(UseCase2)
{
  // run on tester only
  if (isSim())
    return;

  // <add checks here>

}
