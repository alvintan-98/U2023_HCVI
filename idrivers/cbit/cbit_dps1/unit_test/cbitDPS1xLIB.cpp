/*************************************************************************\
* (c) Copyright 2015-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the dps1 cbit driver.
// HUT requires a tester with at least 1 DPS1x board.

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"

namespace {
  int const NUM_CBITS_PER_DPS1(16);
  unsigned int const ALL_PINS_CLOSED_MASK(65535);

  UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());

  // return true means running on simulator
  bool isSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
  }

  int isDebug() {
    static int debug = !!::getenv("DPS1_DEBUG");
    return debug;
  }

  void Breakpoint(char const *BPName) {
    if (RunTime.BreakpointActive(BPName)) {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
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

  // helper to initialize UnsignedM values for two sites
  void initMask(UnsignedM &mask, unsigned const site1Mask, unsigned const site2Mask)
  {
      mask = 0;
      mask[SITE_1] = site1Mask;
      mask[SITE_2] = site2Mask;
  }

  struct Test_SysInfo {
  //  public:
  //    Test_SysInfo(IntS slot, IntS prefix, IntS partNumber, IntS variation, BoolS dps16Compa) :
  //      slot(slot), prefix(prefix), partNumber(partNumber), variation(variation), dps16Compa(dps16Compa) {}
  //    ~Test_SysInfo() {}
  
      int  slot;
      int  prefix;
      int  partNumber;
      int  variation;
      bool dps16Compa;
  };
}

#if 1 //Test_SYS
// Test the SYS API's that return information specific to this instrument

TEST(SYS)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0 ) {
    DumpDebug0("Skipping SYS");
    return;
  } else {
    DumpDebug0("SYS");
  }

  // Test_SysInfo[] needs to match the unison_config PHX_DPS1x content
  std::vector<Test_SysInfo> const values {
    {  3, 979, 1652, 0, false },
    {  4, 979, 1652, 1, false },
    { 33, 979, 1652, 1, false }
  };

  DumpDebug1("SYS.GetHardwareType");
  for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
    Test_SysInfo const &tsi(*itr);
    BoolS slotValid(false);
    StringS1D Info = SYS.GetHardwareType(tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      CHECK_EQUAL(3, Info.GetSize());
      bool found_DPS1(false);
      bool found_DPS16Compa(false);
      bool found_DPS1CBIT(false);
      for ( RStringS1DIter instr = Info.Begin(); ! instr.End(); ++instr ) {
        if ( isDebug() ) {
          std::cout << "Slot: " << std::setw(2) << tsi.slot << ", Instrument: " << *instr << std::endl;
        }
        if (*instr == "DPS1") {
          found_DPS1 = true;
        } else if (*instr == "DPS1d") {
          found_DPS16Compa = true; 
        } else if (*instr == "DPS1CBIT") {
          found_DPS1CBIT = true;
        }
      }
      CHECK_EQUAL(true, (found_DPS1 && found_DPS16Compa && found_DPS1CBIT));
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
      CHECK_EQUAL("PHX_DPS1x", Info.PartName);
      CHECK_EQUAL(tsi.prefix, Info.Prefix);
      CHECK_EQUAL(tsi.partNumber, Info.PartNumber);
      CHECK_EQUAL(tsi.variation, Info.Variation);
      // Skip checking of Info.Revision, it isn't available in simulation mode
      CHECK_EQUAL("0", Info.SerialNumber );
      // Skip checking of Info.Date, it isn't available in simulation mode
    }
  }
}
#endif

// Test the default status values
// Defaults are tested after test program load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(Defaults)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping Defaults");
    return;
  } else {
    DumpDebug0("Defaults");
  }

  // test using pinlist
  PinML pins("pgAll");
  CHECK(pins.Valid());

  // loops: 1st for POST_LOAD, 2nd for PROGRAM_START and 3rd for END_OF_TEST
  for (int cnt = 0; cnt < 3; ++cnt) {
    // Output Status
	{
      BoolM1D statusg(CBIT.GetBooleanStatus(pins));
      CHECK_EQUAL(false, statusg);
	}
    {
      UnsignedM statusg(CBIT.GetUnsignedStatus(pins));
      CHECK_EQUAL(0, statusg);
    }
    // test again after sot and eot
    dvrMgr->ProcessEvent((!cnt) ? UTL_DRIVER_EVENT_PROGRAM_START : UTL_DRIVER_EVENT_END_OF_TEST);
  }
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// Running cbitDPS1xEUT.ut generate the error. Error gold file is copy of it.
TEST(NegativeTests)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping NegativeTests");
    return;
  } else {
    DumpDebug0("NegativeTests");
  }

  PinML pins("pgAll");
  PinM  pin(pins[0]);

  // Input Status
  { // read the boolean status without sim values
    BoolM1D statusr;
    CBIT.ReadBooleanStatus(pins, statusr, UTL_VOID);
  }
  { // read the boolean status without and with sim values
    BoolM statusr;
    CBIT.ReadBooleanStatus(pin, statusr, UTL_VOID);
    CBIT.ReadBooleanStatus(pin, statusr, BoolM(true));
  }
  { // read the unsigned status without sim values
    UnsignedM statusr;
    CBIT.ReadUnsignedStatus(pins, statusr, UTL_VOID);
  }
}

TEST(ControlStatus)
{
  // run as EUT or HUT and runs both on simulator and tester
  DumpDebug0("ControlStatus");

  StringS name = SYS.GetProgramFileName();
  bool const isEUT(name.Find("HUT", 0) < 0);

  PinML pins("pgAll");
  UnsignedM mask;

  /** @brief First tests the Set via List API and the GetBooleanStatus and GetUnsignedStatus calls.*/
  {
	  // Set with different values per pin and site
	  UnsignedML pinsToClose;
	  BoolM1D boolCheck(pins.GetNumPins(), false);
	  int maxIdx(isEUT ? NUM_CBITS_PER_DPS1 : (NUM_CBITS_PER_DPS1 / 2));
	  for ( int idx(0); idx < maxIdx; idx += 2) {
		  pinsToClose[SITE_1] += idx;      // close even pins on site 1
		  pinsToClose[SITE_2] += (idx+1);  // close odd  pins on site 2

		  boolCheck[SITE_1][idx]   = true;
		  boolCheck[SITE_2][idx+1] = true;
	  }
	  CBIT.Set(pins, pinsToClose); // close the pins
	  Breakpoint("SetList");

	  // get boolean status
	  BoolM1D statusg1(CBIT.GetBooleanStatus(pins));
	  CHECK_EQUAL(boolCheck, statusg1);

	  if ( isEUT )
	    initMask(mask, 0xAAAA, 0x5555);
	  else
        initMask(mask, 0xAA, 0x55);

	  // get unsigned status
	  UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
	  CHECK_EQUAL(mask, statusg2);

	  // test using single pin
	  for (int idx = 0; idx < pins.GetNumPins(); ++idx) {
		  PinM pin(pins[idx]);
		  BoolM status(boolCheck[idx]);

		  // get boolean status
		  BoolM statusg3(CBIT.GetBooleanStatus(pin));
		  CHECK_EQUAL(status, statusg3);
	  }
  }

  /** @brief Second tests the remaining forms of the Set calls, via RefPins and Mask.*/
  {
	    // test using reference PinML
	    PinML pinsFirstGroup("pgEvenMSB");
	    PinML refPins("pgRefSet");
	    CBIT.Set(pinsFirstGroup, refPins);
	    Breakpoint("SetRefPins");
	    if ( isEUT )
	      initMask(mask, 0xFAAA, 0x5055);
	    else
          initMask(mask, 0xFA, 0x50);
	    // get unsigned status
	    UnsignedM statusg1(CBIT.GetUnsignedStatus(pins));
	    CHECK_EQUAL(mask, statusg1);

	    // test using UnsignedM Mask
	    // Set with different values per pin and site
	    if ( isEUT )
	      initMask(mask, 0xC3C3, 0x3C3C);
	    else
          initMask(mask, 0xC3, 0x3C);
	    CBIT.Set(pins, mask);
	    Breakpoint("SetMask");
	    // get unsigned status
	    UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
	    CHECK_EQUAL(mask, statusg2);
  }

  /** @brief Third tests the Open and Close calls. */
  {
	    // have to test open before close, because of cached values
	    /** @brief We open all pins and verify that both GetBooleanStatus and GetUnsignedStatus report the opened status.*/
	    CBIT.Open(pins);
	    Breakpoint("Open");
	    BoolM1D statusg1(CBIT.GetBooleanStatus(pins));
	    CHECK_EQUAL(false, statusg1);
	    UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
	    CHECK_EQUAL(0, statusg2);

	    /** @brief We close all pins and verify that both GetBooleanStatus and GetUnsignedStatus report the closed status.*/
	    CBIT.Close(pins);
	    Breakpoint("Close");
	    BoolM1D statusg3(CBIT.GetBooleanStatus(pins));
	    CHECK_EQUAL(true, statusg3);
	    UnsignedM statusg4(CBIT.GetUnsignedStatus(pins));
	    unsigned int const closedMask(isEUT ? ALL_PINS_CLOSED_MASK : (ALL_PINS_CLOSED_MASK & 0x00FF));
	    CHECK_EQUAL(closedMask, statusg4);

	    /** @brief Repeat the checks on individual pins.*/
	    CBIT.Open(pins);
	    for ( int idx = 0; idx < pins.GetNumPins(); ++idx ) {
	        PinM pin(pins[idx]);
	        CBIT.Close(pin);

	        // get boolean status
	        BoolM1D statusb(pins.GetNumPins(), false);
	        statusb[SITE_1][idx] = true;
	        statusb[SITE_2][idx] = true;

	        BoolM1D statusg5(CBIT.GetBooleanStatus(pins));
	        CHECK_EQUAL(statusb, statusg5);

	        // get unsigned status
	        UnsignedM status(1 << (pins.GetNumPins() - 1 - idx));
	        UnsignedM statusg6(CBIT.GetUnsignedStatus(pins));
	        CHECK_EQUAL(status, statusg6);

	        CBIT.Open(pin);
	        BoolM1D statusg7(CBIT.GetBooleanStatus(pins));
	        CHECK_EQUAL(false, statusg7);
	        UnsignedM statusg8(CBIT.GetUnsignedStatus(pins));
	        CHECK_EQUAL(0, statusg8);
	    }
  }
}

TEST(EOT_State)
{
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0) {
    DumpDebug0("Skipping EOT_State");
    return;
  } else {
    DumpDebug0("EOT_State");
  }

  PinML pins("pgAll");

  { // From condition of all CBITs closed, check EOT doesn't change their state
	  CBIT.Close(pins);

	  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

	  // get boolean status
	  BoolM1D statusg1(CBIT.GetBooleanStatus(pins));
	  CHECK_EQUAL(true, statusg1);

	  // get unsigned status
	  UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
	  CHECK_EQUAL(ALL_PINS_CLOSED_MASK, statusg2);

  }
  { // From condition of all CBITs open, their default state, check EOT doesn't change their state
	  CBIT.Open(pins);

	  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

	  // get boolean status
	  BoolM1D statusg1(CBIT.GetBooleanStatus(pins));
	  CHECK_EQUAL(false, statusg1);

	  // get unsigned status
	  UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
	  CHECK_EQUAL(0, statusg2);
  }
}
