///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestSystemXLibHUT.cpp
//
// HUT for SystemX (requires real hardware, cannot be used with simulated tester)
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Include Files
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

// StepTech Legacy IDrivers
//#include "IDrivers/IDrivers/IDriver.h"


//#define DEBUG_GDT

#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str) 
#endif


#define   NUM_SAMPLES            (100)

FloatS    S   (double v1)                                   { FloatS    v;      v = v1;   return v; }

namespace {
  bool isVerbose = false; // for debug verbose mode
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974,  296, 0, 100) +  // UILB
                                             UT_LoadBoard(974, 1164, 0, 100))); // UILB2
}

TEST(BANNER)
{
    printf("###############################################################\n");
    printf("###############################################################\n");
    printf("######                                                    #####\n");
    printf("######           Test Head must be powered for            #####\n");
    printf("######           this HUT to PASS                         #####\n");
    printf("######                                                    #####\n");
    printf("###############################################################\n");
    printf("###############################################################\n\n");
}

TEST(DUTBUS_IO)
{
    printf("############ DUT BUS IO        ################################\n");

    PinM ioPin("XIOPin");

    UnsignedS   address;
    UnsignedM   data;
    UnsignedM   simData;

    Sites       savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        RunTime.SetActiveSites(*siter);

	UnsignedS          writeData;
	UnsignedM          readData;
        UnsignedM          expectedData;

	EV_BreakPoint("BP_1"); 

	printf("----- Data Bus Check    (site %d)   ---------------------------\n", *siter);

	// walk bits 1 thru 8 of data line
	//
	// based on the test from 
	//    /vobs/testscape/Maintenance/DutSiteCommon/UilbSbaSsbaTest.cpp
	for (int idx = 0; idx <= 7; idx++)
	{	
	    writeData    = 0x00FF & (0x0001<<idx);
	    expectedData = UnsignedM(writeData);

	    // write to reg/addr 4
	    SYS.WriteDUTBus(ioPin, UnsignedS(0x04), writeData);

	    // write to different address to discharge the data bus of previously written data
		//	136334 :	HUT was acting like a checker which it is not 
	    //	SYS.WriteDUTBus(ioPin, UnsignedS(0x05), UnsignedS(0x00));

	    SYS.ReadDUTBus (ioPin, UnsignedS(0x04), readData, expectedData);
	    readData &= 0x00FF;

	    
	    printf("-----     Data Bit %d\n", idx);
	    CHECK_EQUAL( expectedData, readData );
	}

	printf("----- Address Bus Check (site %d)   ---------------------------\n", *siter);

        // walk address bus
	// since there are no register writes, no need to save the old content
	for (int idx = 0; idx <= 3; idx++)
	{
	    unsigned short addr = (0x0001<<idx) & 0x000F;
	    UnsignedS addrS(addr);

	    // dummy read just to set address bits on dut bus, they are acquired by register read below
	    SYS.ReadDUTBus(ioPin, addrS, readData, expectedData);

	    // read back address bits from this register
	    expectedData = UnsignedM(addrS);
	    SYS.ReadDUTBus(ioPin, UnsignedS(0x0000), readData, expectedData); 

	    readData &= 0x000F;

	    printf("-----     Addr Bit %d\n", idx);
	    CHECK_EQUAL( expectedData, readData );
	}
    }

    RunTime.SetActiveSites(savedSites);
}


TEST(PINLESS_DUTBUS_IO)
{
    printf("############ PINLESS DUT BUS IO     ###########################\n");

    UnsignedS   address;
    UnsignedS   data;
    UnsignedS   simData;
    UnsignedS          writeData;
    UnsignedS          readData;
    UnsignedS          expectedData;

    for (int cage = 0; cage <= 3; cage++)
    {
        printf("----- Data Bus Check    (cage %d)   ---------------------------\n", cage);

	////////////////////////////////////////////////////////////////////////
	// walk bits 1 thru 8 of data line
	// based on the test from 
	//    /vobs/testscape/Maintenance/DutSiteCommon/UilbSbaSsbaTest.cpp
	////////////////////////////////////////////////////////////////////////
	for (int idx = 0; idx <= 7; idx++)
	{	
	    writeData    = 0x00FF & (0x0001<<idx);
	    expectedData = writeData;
	    
	    // write to reg/addr 4
	    SYS.WriteDUTBus(SYS_BUS_PARALLEL, UnsignedS(cage), 0x4, writeData);
	    
	    // write to different address to discharge the data bus of previously written data
		//	136334 :	HUT was acting like a checker which it is not 
	    //	SYS.WriteDUTBus(SYS_BUS_PARALLEL, UnsignedS(cage), 0x5, UnsignedS(0x00));
	    
	    SYS.ReadDUTBus (SYS_BUS_PARALLEL, UnsignedS(cage), 0x4, readData, expectedData);
	    readData &= 0x00FF;
	    
	    printf("-----     Data Bit %d\n", idx);
	    CHECK_EQUAL( expectedData, readData );
	}

	printf("----- Address Bus Check (cage %d)   ---------------------------\n", cage);

	////////////////////////////////////////////////////////////////////////
	// walk bits 1 thru 4 of data line
	// based on the test from 
	//    /vobs/testscape/Maintenance/DutSiteCommon/UilbSbaSsbaTest.cpp
	////////////////////////////////////////////////////////////////////////

	for (int idx = 0; idx <= 3; idx++)
	{
	    unsigned short addr = (0x0001<<idx) & 0x000F;
	    UnsignedS addrS(addr);

	    // dummy read just to set address bits on dut bus, they are acquired by register read below
	    SYS.ReadDUTBus (SYS_BUS_PARALLEL, UnsignedS(cage), addrS, readData, expectedData);

	    // read back address bits from this register
	    expectedData = addrS;
	    SYS.ReadDUTBus (SYS_BUS_PARALLEL, UnsignedS(cage), UnsignedS(0x0000), readData, expectedData);

	    readData &= 0x000F;

	    printf("-----     Addr Bit %d\n", idx);
	    CHECK_EQUAL( expectedData, readData );
	}
    }
}



TEST(TEST_HEAD_POWER)
{
    printf("############ TestHeadPowered()      ###########################\n");
    printf("----- Test Head MUST be powered for this test to PASS     -----\n");
    
    BoolS powerStatus = BoolS(false);

    powerStatus = SYS.TestHeadPowered();

    if (isSim())
    {
        powerStatus = BoolS(true);
    }

    CHECK_EQUAL(BoolS(true), powerStatus);

}


TEST(DUT_BOARD_POWER)
{
    printf("############ DUTBoardPowered() ###########################\n");
    printf("----- DUT Board MUST be powered for this test to PASS ----\n");
    
    BoolS powerStatus = BoolS(false);

    powerStatus = SYS.DUTBoardPowered();

    if (isSim())
    {
        powerStatus = BoolS(true);
    }

    CHECK_EQUAL(BoolS(true), powerStatus);
}



TEST(DUT_BOARD_INFO)
{
    printf("############ GetDUTBoardInfo   ###########################\n");

    //EV_BreakPoint("break"); 

	BoardInfoStruct info;

	info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

	printf("DUTBoardInfo(DUT_BOARD_MAIN)\n");
	printf("  Prefix    : "); info.Prefix.Print();
	printf("  Part No   : "); info.PartNumber.Print();
	printf("  Variation : "); info.Variation.Print();
	printf("  Revision  : "); info.Revision.Print();
	printf("  Serial No : "); info.SerialNumber.Print();
	printf("  Data      : "); info.Date.Print();

#ifdef TEST_FOR_SPECIFIC_LB
	CHECK_EQUAL( info.PartNumber, UnsignedS(296) );
#else
	if ( isSim()) {
		CHECK_EQUAL( info.PartNumber, UnsignedS(0) );
	} else {
		// make sure Part number is greater than zero
		CHECK( info.PartNumber > 0 );
	}
#endif //TEST_FOR_SPECIFIC_LB

	info = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1);

	printf("DUTBoardInfo(DUT_BOARD_AUX1)\n");
	printf("  Prefix    : "); info.Prefix.Print();
	printf("  Part No   : "); info.PartNumber.Print();
	printf("  Variation : "); info.Variation.Print();
	printf("  Revision  : "); info.Revision.Print();
	printf("  Serial No : "); info.SerialNumber.Print();
	printf("  Data      : "); info.Date.Print();

	// should have failed to read eeprom (talk to Lew if this fails)
	CHECK_EQUAL( 0, info.PartNumber );
}
