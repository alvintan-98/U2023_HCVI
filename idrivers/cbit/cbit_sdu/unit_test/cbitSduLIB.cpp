//-----------------------------------------------------------------------------
// cbitSduLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the cbit_sdu driver.
// Requires a tester with at least 1 sdu board, in order to pass.
// The TestEut.uno file must be adjusted to match the sdu board in the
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

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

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

  // helper to initialize UnsignedM values for two sites
  void initMask(UnsignedM &mask, unsigned const site1Mask, unsigned const site2Mask) {
    mask = 0;
    mask[SITE_1] = site1Mask;
    mask[SITE_2] = site2Mask;
  }
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  char const pinname[] = "pinGroup1";
  char const IUname[] = "cbit_sdu";
  char const drivername[] = "cbit_sdu";

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes(pinname, &hwType, 1);  
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Enable necessary power supplies
TEST(EnablePowerSupplies)
{
  // run both on simulator amd tester
	//	  cout << "\n ~~~~~~~TEST(EnablePowerSupplies) "<<endl;
	//
   	//	    PinML pins("powerPins");
	//	    CHECK(pins.Valid());

	//SYS.EnableDUTPower(pins);
	//TIME.WaitForAllDelays();
	//CHECK_EQUAL(SYS_POWER_ON, SYS.ReadDUTPowerStatus(pins));
}

// Test the default status values
// CHECK_EQUAL() may be used as defaults are never rounded
// UTL set 1 = UTL close = Phx set 0 = Phx turn on = ground output = turn on pulled up LEDs on demo loadboard
TEST(Defaults)
{
  // run both on simulator amd tester

  // test using pinlist
  PinML pins("pinGroup1");
  CHECK(pins.Valid());
  //pins.Print();

  //cout << "\n ~~~~~~~TEST(Defaults) "<<endl;

  // default is bool false or unsigned 0x0 (4 pins in pingroup)
  for (int cnt = 3; --cnt;) {
    { // get boolean status and read boolean status with sim values
      BoolM1D statusg(CBIT.GetBooleanStatus(pins));
      CHECK_EQUAL(false, statusg);
      BoolM1D statusr;
      CBIT.ReadBooleanStatus(pins, statusr, statusg);
      CHECK_EQUAL(false, statusr);
    }
    { // read the boolean status without sim values
      BoolM1D statusr;
      CBIT.ReadBooleanStatus(pins, statusr, UTL_VOID);
      CHECK_EQUAL((isSim()) ? true : 0, statusr);
    }

    { // get unsigned status and read unsigned status with sim values
      UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
      CHECK_EQUAL(0, statusg);
      UnsignedM statusr;
      CBIT.ReadUnsignedStatus(pins, statusr, statusg);
      CHECK_EQUAL(0, statusr);
    }
    { // read the unsigned status without sim values
      UnsignedM statusr;
      CBIT.ReadUnsignedStatus(pins, statusr, UTL_VOID);
      //CHECK_EQUAL((isSim()) ? 0xF : 0, statusr);
      CHECK_EQUAL( (isSim()) ? 15 : 0, statusr);
    }

    // test again after sot
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
// No noop for cbit_sdu
/*TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

  // <add checks here>
}*/

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
// No constraints for cbit_sdu
/*TEST(Constraints)
{
  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("<pinname>");
  FloatS1D fmin, fmax;

  // <add list of checks here>
  // TODO no constraints test for enums yet

  //<DRV>.GetConstraints(pins, <DRV>_CONSTR_<API_NAME>, fmax, fmin);
  //CHECK_EQUAL(<min double value>, fmin);
  //CHECK_EQUAL(<max double value>, fmax);
}*/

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
  if (!isSim())
    return;

  // only test for error generated in physical cbit/cbit_sdu
  // do not test generic cbit (cbit/apps UT)
  // do not test services and utl_support layers 
  // in cbit/cbit_sdu physical idrivers, no errors except translated errors from phx. Need to test these?, should not as should be tested in utl_support

  { // should this be tested in cbit/apps UT instead?
    PinML pin="pinGroup1";
    {
      UnsignedML pinsToClose; // index of pins to close
      pinsToClose[SITE_1] += 4; // set an out of bounds index
      CBIT.Set(pin, pinsToClose); // throw Index out of range exception
    }
    {
      UnsignedML pinsToClose; // index of pins to close
      pinsToClose[SITE_2] += 5; // set an out of bounds index
      pinsToClose[SITE_2] += 6; // set an out of bounds index
      CBIT.Set(pin, pinsToClose); // throw Index out of range exception
    }
  }
#if 0
  { // do not test here as it should be tested in cbit/apps UT
    UnsignedM maskInput = 0x3;
    // test with a large pin group - 33 pins or greater
    PinML bigPinGroup="pinGroup2";

    cout << "-- generate mask too large error --"
         << "\nTest with " << bigPinGroup.GetNumPins() << " pins - should get error" << endl;
    CBIT.Set(bigPinGroup, maskInput);
  }
  { // do not test here as it should be tested in cbit/apps UT
    UnsignedM maskStatus = 0;
    // test with a large pin group - 33 pins or greater
    PinML bigPinGroup="pinGroup2";
    cout << "-- generate mask too large error for status --"
         << "\nTest with " << bigPinGroup.GetNumPins() << " pins - should get error" << endl;
    maskStatus = CBIT.GetUnsignedStatus(bigPinGroup);
  }
#endif
}

// Test the open and close routines
TEST(OpenClose)
{
  // run both on simulator and tester

  // test using pinlist
  PinML pins("pinGroup1");
  //pins.Print();
  // cout << "\n ~~~~~~~TEST(OpenClose) "<<endl;

  // have to test open before close, because of cached defaults
  CBIT.Open(pins);
  { // get boolean status and read boolean status with sim values
    BoolM1D statusg(CBIT.GetBooleanStatus(pins));
    CHECK_EQUAL(false, statusg);
    BoolM1D statusr;
    CBIT.ReadBooleanStatus(pins, statusr, statusg);
    CHECK_EQUAL(false, statusr);
  }
  { // get unsigned status and read unsigned status with sim values
    UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(0, statusg);
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, statusg);
    CHECK_EQUAL(0, statusr);
  }

  CBIT.Close(pins);
  { // get boolean status and read boolean status with sim values
    BoolM1D statusg(CBIT.GetBooleanStatus(pins));
    CHECK_EQUAL(true, statusg);
    BoolM1D statusr;
    CBIT.ReadBooleanStatus(pins, statusr, statusg);
    CHECK_EQUAL(true, statusr);
  }
  { // get unsigned status and read unsigned status with sim values
    UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(0xF, statusg);
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, statusg);
    CHECK_EQUAL(0xF, statusr);
  }

  CBIT.Open(pins);
  // test using single pin
  //int idx = 0;
  //for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++idx) {
  //  PinM pin(*pItr);
  for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
    PinM pin(pins[idx]);
    CBIT.Close(pin);
    BoolM1D statusb(pins.GetNumPins(), false);
    statusb[SITE_1][idx] = true;
    statusb[SITE_2][idx] = true;
    { // get boolean status and read boolean status with sim values
      BoolM1D statusg(CBIT.GetBooleanStatus(pins));
      CHECK_EQUAL(statusb, statusg);
      BoolM1D statusr;
      CBIT.ReadBooleanStatus(pins, statusr, statusg);
      CHECK_EQUAL(statusb, statusr);
      //CHECK_EQUAL(((isSim()) ? 0 :statusb), statusr);
    }
    { // get unsigned status and read unsigned status with sim values
      UnsignedM status(1 << (pins.GetNumPins() - 1 - idx));
      UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
      CHECK_EQUAL(status, statusg);
      UnsignedM statusr;
      CBIT.ReadUnsignedStatus(pins, statusr, statusg);
      CHECK_EQUAL(status, statusr);
    }

    CBIT.Open(pin);
    { // get boolean status and read boolean status with sim values
      BoolM1D statusg(CBIT.GetBooleanStatus(pins));
      CHECK_EQUAL(false, statusg);
      BoolM1D statusr;
      CBIT.ReadBooleanStatus(pins, statusr, statusg);
      CHECK_EQUAL(false, statusr);
    }
    { // get unsigned status and read unsigned status with sim values
      UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
      CHECK_EQUAL(0, statusg);
      UnsignedM statusr;
      CBIT.ReadUnsignedStatus(pins, statusr, statusg);
      CHECK_EQUAL(0, statusr);
    }
  }
}

// Test the status routines
TEST(StatusCheck)
{
  // run both on simulator and tester

  // test using pinlist
  PinML pins("pinGroup1");
  // pins.Print();
  //	  cout << "\n ~~~~~~~TEST(StatusCheck) "<<endl;

  // Set with different values per pin and site
  UnsignedML pinsToClose;
  pinsToClose[SITE_1] += 0; // close pin 0 at site 1
  pinsToClose[SITE_2] += 1; // close pin 1 at site 2
  pinsToClose[SITE_1] += 2; // close pin 2 at site 1
  pinsToClose[SITE_2] += 3; // close pin 3 at site 2
  CBIT.Set(pins, pinsToClose); // close the pins

  BoolM1D boolCheck(pins.GetNumPins(), false);
  boolCheck[SITE_1][0] = true;
  boolCheck[SITE_2][1] = true;
  boolCheck[SITE_1][2] = true;
  boolCheck[SITE_2][3] = true;
  { // get boolean status and read boolean status with sim values
    BoolM1D statusg(CBIT.GetBooleanStatus(pins));
    CHECK_EQUAL(boolCheck, statusg);
    BoolM1D statusr;
    CBIT.ReadBooleanStatus(pins, statusr, statusg);
    CHECK_EQUAL(boolCheck, statusr);
  }
  {
    BoolM1D statusb(pins.GetNumPins(), true);
    //BoolM1D statusbSim(pins.GetNumPins(), true);
    if (!isSim())
	 statusb = boolCheck;
    BoolM1D statusr;
    CBIT.ReadBooleanStatus(pins, statusr, UTL_VOID);
	CHECK_EQUAL(statusb, statusr);
	//CHECK_EQUAL((isSim()) ? statusbSim : statusb, statusr);

  }

  UnsignedM maskCheck;
  initMask(maskCheck, 0xA, 5);
  { // get unsigned status and read unsigned status with sim values
    UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(maskCheck, statusg);
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, statusg);
    CHECK_EQUAL(maskCheck, statusr);
  }
  { // in sim when forcing to read hw value, Phx read hw value = 0 = UTL read 1
    UnsignedM statusi = (isSim()) ? UnsignedM(0xF) : maskCheck;
    //UnsignedM statusi =  maskCheck;
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, UTL_VOID);
    CHECK_EQUAL(statusi, statusr);
    //CHECK_EQUAL((isSim()) ? 0 : statusi, statusr);
  }

  // test using single pin
  for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
    PinM pin(pins[idx]);
    BoolM status(boolCheck[idx]);

    // get boolean status
    BoolM statusg(CBIT.GetBooleanStatus(pin));
    CHECK_EQUAL(status, statusg);

    // read boolean status with sim values
    BoolM statusr;
    CBIT.ReadBooleanStatus(pin, statusr, statusg);
    CHECK_EQUAL(status, statusr);

    // read boolean status without sim values
    if (isSim()) // in sim when forcing to read hw value, Phx read hw value = 0 = UTL read 1
      status = true;
    CBIT.ReadBooleanStatus(pin, statusr, UTL_VOID);
    ///CHECK_EQUAL((isSim()) ? 0 : status, statusr);
    CHECK_EQUAL( status, statusr);
  }
}

// Test the set routines
TEST(SetCheck)
{
  // run both on simulator and tester

  // test using UnsignedM
  PinML pins("pinGroup1");
  // pins.Print();
  //cout << "\n ~~~~~~~TEST(SetCheck) "<<endl;
  // Set with different values per pin and site
  UnsignedML pinsToClose;
  pinsToClose[SITE_1] += 0; // close pin 0 at site 1
  pinsToClose[SITE_2] += 1; // close pin 1 at site 2
  pinsToClose[SITE_1] += 2; // close pin 2 at site 1
  pinsToClose[SITE_2] += 3; // close pin 3 at site 2

  CBIT.Set(pins, pinsToClose);
  UnsignedM mask;
  initMask(mask, 0xA, 5);
  { // get unsigned status and read unsigned status with sim values
    UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(mask, statusg);
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, statusg);
    CHECK_EQUAL(mask, statusr);
  }

  // test using reference PinML
  PinML refPins("pin2"); // mask index 2
  refPins += "pin4"; // mask index 0
  CBIT.Set(pins, refPins);
  initMask(mask, 5, 5);
  { // get unsigned status and read unsigned status with sim values
    UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(mask, statusg);
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, statusg);
    CHECK_EQUAL(mask, statusr);
  }

  // test using UnsignedML
  // Set with different values per pin and site
  UnsignedML maskInput(pins.GetNumPins(), 1); // mask index 2
  maskInput[SITE_2] = 2; // mask index 1 for SITE_2
  CBIT.Set(pins, maskInput);
  initMask(mask, 4, 2);
  { // get unsigned status and read unsigned status with sim values
    UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(mask, statusg);
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, statusg);
    CHECK_EQUAL(mask, statusr);
  }
}

// Test the default status values at eot
// CHECK_EQUAL() may be used as defaults are never rounded
// UTL set 1 = UTL close = Phx set 0 = Phx turn on = ground output = turn on pulled up LEDs on demo loadboard
TEST(DefaultAtEndOfTest)
{
  // run both on simulator amd tester
	//	  cout << "\n ~~~~~~~TEST(DefaultAtEndOfTest) "<<endl;

  // test using pinlist
  PinML pins("pinGroup1");
  // pins.Print();
  UnsignedM maskCheck;
  initMask(maskCheck, 4, 2);
  /*   BoolM1D statusb(pins.GetNumPins(), false);
  statusb[SITE_1][0] = false;
  statusb[SITE_2][0] = false;
  statusb[SITE_1][1] = true;
  statusb[SITE_2][1] = false;
  statusb[SITE_1][2] = false;
  statusb[SITE_2][2] = true;
  statusb[SITE_1][3] = false;
  statusb[SITE_2][3] = false;
  */
  
  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

  // default is bool false or unsigned 0x0 (4 pins in pingroup)
  // in sim when forcing to read hw value, Phx read hw value = 0 = UTL read 1
  { // get boolean status and read boolean status with sim values
    BoolM1D statusg(CBIT.GetBooleanStatus(pins));
    CHECK_EQUAL(false, statusg);
    BoolM1D statusr;
    CBIT.ReadBooleanStatus(pins, statusr, statusg);
    CHECK_EQUAL(false, statusr);
  }
  { // read the boolean status without sim values
    BoolM1D statusr;
    CBIT.ReadBooleanStatus(pins, statusr, UTL_VOID);
    CHECK_EQUAL(isSim(), statusr);
    ///CHECK_EQUAL(0, statusr);
  }

  { // get unsigned status and read unsigned status with sim values
    UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(0, statusg);
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, statusg);
    CHECK_EQUAL(0, statusr);
  }
  { // read the unsigned status without sim values
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, UTL_VOID);
    CHECK_EQUAL((isSim()) ? 0xF : 0, statusr);
    ///CHECK_EQUAL( 0, statusr);
  }
}

// Disable power supplies
TEST(DisablePowerSupplies)
{
  // run both on simulator amd tester
  PinML pins("powerPins");
  CHECK(pins.Valid());

//  SYS.DisableDUTPower(pins);
  TIME.WaitForAllDelays();
//  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));
}
