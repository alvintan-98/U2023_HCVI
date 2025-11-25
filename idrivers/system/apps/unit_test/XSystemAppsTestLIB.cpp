//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// XSystemAppsTestLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <UTL_TracerExtensions.h>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/numeric/EngValue.h"

UnsignedS play_val(0);
UnsignedS GpibAddress = 22; // set to the current 34401A gpib address
using namespace LTXC;
//-----------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------

//
//-----------------------------------------------------------------------------
// Support
//-----------------------------------------------------------------------------
//


void myFunc()
{
    play_val = 55;
    IMPORT_UT_CONTEXT();
    std::cout << __PRETTY_FUNCTION__ << std::endl;
}

void myFunc2()
{
    play_val = 44;
    IMPORT_UT_CONTEXT();
    std::cout << __PRETTY_FUNCTION__ << std::endl;

    IntS1D a1(40, 35);
    IntS a_val = 0;
    
    a1[5] = 20 ;
    CHECK_EQUAL(false, UTL_Tracer::DriverBifCallbackType::SetUserCallback(&myFunc));
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(20, a_val);
}

void myFunc3()
{
    StringS func3Str("");
    play_val = 33;

    IMPORT_UT_CONTEXT();
    std::cout << __PRETTY_FUNCTION__ << std::endl;
    
    func3Str = SYS.GetStatementName();
    std::cout << "Statement Name = "<< func3Str<<std::endl;
    //    CHECK (strcmp(func3Str, "static UTL::IntS UTL::UTL_MATH::Min(const UTL::IntS1D&)") == 0);
    ObjectSL ContextObj = SYS.GetProgramContext();

}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(SystemBifTests)
{
    std::cout << "-----------------------------" << std::endl;
    std::cout << "Entering system bif test" << std::endl;
    std::cout << "-----------------------------" << std::endl;

    StringS tmpStr("Entering system bif test\n");
    StringS TestName("Testing_Name_sim");
    StringS IuName ("ovi");
    StringS1D tmpStr1D;
    BoolS   sim_flag, tmpBool;
    IntM    tmpIntM;
    IntS    fp;
    int     waitf = 1, tmp_int;
    const char *res_str;
    const IntS stdo = 0;
    void(*funcPtr)(void);    
    IntS1D a1(20, 34);
    IntS a_val(0);
    UnsignedSL tchans(10);
    
    //  SYS.TesterSimulated
    
    sim_flag = SYS.TesterSimulated();
    std::cout <<"Tester Simulated returns "<< sim_flag << std::endl;
    if (sim_flag) {
         std::cout << "This is being run in simulation" << std::endl;
	 CHECK_EQUAL( BoolS (true), SYS.TesterSimulated());
    }else{
         CHECK_EQUAL( BoolS (false), SYS.TesterSimulated());
    }
    
    //  SYS.GetTesterName()
    //
    // Change the tester name using setenv then test

    tmpStr = SYS.GetTesterName();

    // Hold the original name
    res_str = tmpStr;
 
    setenv("LTX_TESTER", TestName, 1);
    tmpStr = SYS.GetTesterName();

    CHECK (strcmp(tmpStr, "Testing_Name_sim") == 0);

    setenv("LTX_TESTER", res_str, 1);

    tmpStr = SYS.GetTesterName();
    std::cout <<"Tester name = " << tmpStr << std::endl;
    
    //  SYS.GetProgramFileName();
    //
    tmpStr = SYS.GetProgramFileName();
    std::cout << "Program filename is "<< tmpStr<<std::endl;
    CHECK_EQUAL("XSystemAppsTestHUT.una",tmpStr); 

    //  SYS.GetTesterOS();
    //
    tmpStr = SYS.GetTesterOS();
    CHECK (tmpStr == UTL_UNISON_RELEASE);

    //  SYS.GetProgramPath(); 
    //
    // No check... always passes, just prints results
    // path changes from Accepted to Submitted
    //
    tmpStr = SYS.GetProgramPath(); 
    std::cout << "Program Path = "<< tmpStr<<std::endl;
    
    //  SYS.GetSoftwareBin();
    //
    tmpIntM = SYS.GetSoftwareBin();
    printf ("Software Bins = ");
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        tmp_int = tmpIntM[*si1];
        printf ("%d ", tmp_int);
	CHECK_EQUAL( -1, tmp_int);
        }
    printf ("\n");

    // Tester Board info tests

	//	look for OCTAL_VI which should always be in a X series tester in slot 2
	//	
	int					slot;
	BoolS 				slotValid;
	BoardInfoStruct		boardInfo = SYS.TesterBoardInfo( TESTHEAD_CRATE, 2, slotValid );
	CHECK_EQUAL( true, 	 				slotValid );
	CHECK_EQUAL( 122, 					boardInfo.PartNumber );
	CHECK_EQUAL( "OCTAL_VI", 	boardInfo.PartName );

#if 0
	cout << "\t ####  STEPBUSII_ADAP_NEW" << endl;
	cout << "\t            Prefix      : " << boardInfo.Prefix     << endl;
	cout << "\t            Part number : " << boardInfo.PartNumber << endl;
	cout << "\t            Variation   : " << boardInfo.Variation  << endl;
	cout << "\t            Revision    : " << boardInfo.Revision   << endl;
	cout << "\t            PartName    : " << boardInfo.PartName   << endl;
	cout << "\t            SlotValid   : " << slotValid			   << endl;

	for ( slot = 0; slot < 256; slot++ )
	{
		boardInfo = SYS.TesterBoardInfo( TESTHEAD_CRATE, slot, slotValid );
		if ( slotValid )
		{
			cout << "\t ####  Slot " << slot << endl;
			cout << "\t            Prefix      : " << boardInfo.Prefix     << endl;
			cout << "\t            Part number : " << boardInfo.PartNumber << endl;
			cout << "\t            Variation   : " << boardInfo.Variation  << endl;
			cout << "\t            Revision    : " << boardInfo.Revision   << endl;
			cout << "\t            PartName    : " << boardInfo.PartName   << endl;
			cout << "\t            SlotValid   : " << slotValid			   << endl;
		}
	}
#endif

	StringS1D	hardwareTypes;
	slot = 1;
	hardwareTypes = SYS.GetHardwareType( slot,  slotValid );
#if 0
	cout << "\t   Slot " << slot <<  " : valid " << slotValid << " :: hwTypes  " << endl;
	for ( int idx = 0; idx < hardwareTypes.GetSize(); idx++ )
	{
		cout << "\t\t   hardwareType " << idx << " : " << hardwareTypes[ idx ] << endl;
	}
#endif
	//	they should come out in the same order in which they were registered
	CHECK_EQUAL( 3, 			hardwareTypes.GetSize() );
	CHECK_EQUAL( true, 	 		slotValid );
	CHECK_EQUAL( "ABUS", 		hardwareTypes[ 0 ] );	
	CHECK_EQUAL( "SSBASYNC", 	hardwareTypes[ 1 ] );	
	CHECK_EQUAL( "XIO", 		hardwareTypes[ 2 ] );	
    ////////////////////////////////////////////////////////////////////////////////
    // Check that correct statement name is returned
    //
    // Func3 will error if MATH.Min is not the reported statement
    ////////////////////////////////////////////////////////////////////////////////
    play_val = 0;

    SYS.InstallDriverCallbackHandler(&myFunc3);
    funcPtr = UTL_Tracer::DriverBifCallbackType::GetUserCallback();
    CHECK_EQUAL(&myFunc3, funcPtr);

    CHECK_EQUAL(0, play_val);
    
    a_val = 0;
    a1[5] = 10 ;
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(10, a_val);

    CHECK_EQUAL(33, play_val);  // Indicates myFunc3 was called


    ////////////////////////////////////////////////////////////////////////////////
    // Check that a callback can be installed and will be called on a bif call
    ////////////////////////////////////////////////////////////////////////////////
    play_val = 0;

    SYS.InstallDriverCallbackHandler(&myFunc);
    funcPtr = UTL_Tracer::DriverBifCallbackType::GetUserCallback();
    CHECK_EQUAL(&myFunc, funcPtr);

    CHECK_EQUAL(0, play_val);
    a_val = 0;
    a1[5] = 10 ;
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(10, a_val);

    CHECK_EQUAL(55, play_val);  // Indicates myFunc was called

    ////////////////////////////////////////////////////////////////////////////////
    // Check that a callback can be uninstalled
    ////////////////////////////////////////////////////////////////////////////////
    play_val = 0;
    a_val = 0;
    
    SYS.UninstallDriverCallbackHandler();
    funcPtr = UTL_Tracer::DriverBifCallbackType::GetUserCallback();
    // 32_to_64_porting
    CHECK(reinterpret_cast<uintptr_t>(funcPtr) == 0);

    a_val = MATH.Min( a1 );
    CHECK_EQUAL(10, a_val);

    CHECK_EQUAL(0, play_val);  // MyFunc should not be called.

    ////////////////////////////////////////////////////////////////////////////////
    // Check that a callback cannot be installed within callback
    //
    // myFunc2 will fail if it succeeds in setting callback driver
    ////////////////////////////////////////////////////////////////////////////////
    play_val = 0;

    SYS.InstallDriverCallbackHandler(&myFunc2);
    funcPtr = UTL_Tracer::DriverBifCallbackType::GetUserCallback();
    CHECK_EQUAL(&myFunc2, funcPtr);
    CHECK_EQUAL(0, play_val);

    a_val = 0;
    a1[5] = 10 ;
    a_val = MATH.Min( a1 );
    CHECK_EQUAL(10, a_val);

    CHECK_EQUAL(44, play_val);  // Indicates myFunc2 was called
    
    ////////////////////////////////////////////////////////////////////////////////
    // Check context
    //
    // NOTE:  Context cannot be checked in an HUT.  Needs an AUT
    ////////////////////////////////////////////////////////////////////////////////

    SYS.UninstallDriverCallbackHandler();
}

union bits_dbl
{
    char c[8];
    double b64;
    unsigned long long x64;
};

TEST(GPIBBifTests)
{
    std::cout << "-----------------------------" << std::endl;
    std::cout << "Entering gpib bif test using gpib addr " << GpibAddress << std::endl;
    std::cout << "-----------------------------" << std::endl;

    if (SYS.TesterSimulated()) {
        std::cout << "Bypassing TEST(GPIBBifTests): Not supported in simulation" <<std::endl;
        return;
    }

    bool debug_gpib_bif(!!::getenv("DEBUG_GPIB_BIF"));
    bool benchmarkTime(::getenv("DEBUG_GPIB_BENCHMARK"));
    UnsignedS eos_mode(GPIB_EOS_TERMINATE), eos_char(GPIB_EOS_NEWLINE);

    if(debug_gpib_bif) {
        // Look for an active address
        for (UnsignedS addr(1); addr <= GPIB_MAX_ADDRESS; ++addr) {
            if (GPIB.Detect(addr))
                std::cout << "Found an instrument at addr "<<addr<<std::endl;
        }
    }

    // Verify GPIB.Initialize
    for (UnsignedS Address(1); Address <= GPIB_MAX_ADDRESS; ++Address) {
        GPIB.Initialize(Address, eos_mode, eos_char + Address);
        CHECK_EQUAL ((eos_char + Address), GPIB.GetEosChar(Address));
        CHECK_EQUAL (eos_mode, GPIB.GetEosMode(Address));
        int taddr = Address;
        GPIB.SetTimeout(Address, FloatS(taddr));
        CHECK_EQUAL(FloatS(taddr), GPIB.GetTimeout(Address));
    }

    GPIB.Initialize(GpibAddress, eos_mode, eos_char);
    CHECK(GPIB.Detect(GpibAddress));

    GPIB.SetRemoteMode(true);
    CHECK (GPIB.GetRemoteMode());

    GPIB.SetTimeout(GpibAddress, 6);
    CHECK_EQUAL(6, GPIB.GetTimeout(GpibAddress));

    int runs(1);
    if (benchmarkTime) runs = 100;
    StringS IDN("");
    LTXC::Cosmos::CpuTickTime cummulativeTickTime;
    for (int ndx(0); ndx < runs; ++ndx) {
        GPIB.DeviceClear(GpibAddress);
        GPIB.Talk(GpibAddress, "*IDN?");
        IDN = GPIB.Listen(GpibAddress, UnsignedS(3));
    }
    if (benchmarkTime) {
        double totaltime(LTXC::Cosmos::CpuTickTime().time(cummulativeTickTime));
        totaltime /= runs;
        std::cout << "Average Time Per Clear/Talk/Listen Combo:" << LTXC::Cosmos::SecondsValue(totaltime) << std::endl;
    }

    bool IsHP(IDN == "HEW"); // "HEWLETT-PACKARD,34401A"
    bool IsKT(IDN == "Key"); // "Keysight Technologies,34461A"

    if (debug_gpib_bif) {
        std::cout << "IDN " << IDN << std::endl;
        std::cout << "IsHP " << IsHP << std::endl;
        std::cout << "IsKT " << IsKT << std::endl;
    }

    CHECK(IsHP || IsKT);
    if (!(IsHP || IsKT)) {
        std::cout << "Unrecognized DMM. Aborting test." << std::endl;
        return;
    }

    IntS1D  int_data(5, 0), int_result_be (5), int_result_le (5);
    UnsignedS1D  uns_data(5, 0), uns_result_be (5), uns_result_le (5);
    FloatS1D float_data (2,0.0), float_result_be (2), float_result_le (2);
    StringS IDVal;
    bits_dbl dbits;

    if(IsHP) {

        IDVal = "HEWLETT-PACKARD,34401A";

        int_result_be[0] = 0x4845574c; // H E W L // be = big endian
        int_result_be[1] = 0x4554542d; // E T T - 
        int_result_be[2] = 0x5041434b; // P A C K 
        int_result_be[3] = 0x4152442c; // A R D ,
        int_result_be[4] = 0x33343430; // 3 4 4 0

        int_result_le[0] = 0x4c574548; // L W E H // le = little endian
        int_result_le[1] = 0x2d545445; // - T T E 
        int_result_le[2] = 0x4b434150; // K C A P 
        int_result_le[3] = 0x2c445241; // , D R A
        int_result_le[4] = 0x30343433; // 0 4 4 3

        uns_result_be = int_result_be;
        uns_result_le = int_result_le;

        dbits.c[0] = 'H';
        dbits.c[1] = 'E';
        dbits.c[2] = 'W';
        dbits.c[3] = 'L';
        dbits.c[4] = 'E';
        dbits.c[5] = 'T';
        dbits.c[6] = 'T';
        dbits.c[7] = '-';
        float_result_le [0] = dbits.b64;

        dbits.c[0] = 'P';
        dbits.c[1] = 'A';
        dbits.c[2] = 'C';
        dbits.c[3] = 'K';
        dbits.c[4] = 'A';
        dbits.c[5] = 'R';
        dbits.c[6] = 'D';
        dbits.c[7] = ',';
        float_result_le [1] = dbits.b64;

        dbits.c[7] = 'H';
        dbits.c[6] = 'E';
        dbits.c[5] = 'W';
        dbits.c[4] = 'L';
        dbits.c[3] = 'E';
        dbits.c[2] = 'T';
        dbits.c[1] = 'T';
        dbits.c[0] = '-';
        float_result_be [0] = dbits.b64;

        dbits.c[7] = 'P';
        dbits.c[6] = 'A';
        dbits.c[5] = 'C';
        dbits.c[4] = 'K';
        dbits.c[3] = 'A';
        dbits.c[2] = 'R';
        dbits.c[1] = 'D';
        dbits.c[0] = ',';
        float_result_be [1] = dbits.b64;
    }
    else if(IsKT) {

        IDVal = "Keysight Technologies,34461A";

        int_result_be[0] = 0x4b657973; // K e y s // be = big endian
        int_result_be[1] = 0x69676874; // i g h t 
        int_result_be[2] = 0x20546563; //   T e c
        int_result_be[3] = 0x686e6f6c; // h n o l
        int_result_be[4] = 0x6f676965; // o g i e

        int_result_le[0] = 0x7379654b; // s y e K // le = little endian
        int_result_le[1] = 0x74686769; // t h g i 
        int_result_le[2] = 0x63655420; // c e T   
        int_result_le[3] = 0x6c6f6e68; // l o n h
        int_result_le[4] = 0x6569676f; // e i g o

        uns_result_be = int_result_be;
        uns_result_le = int_result_le;

        dbits.c[0] = 'K';
        dbits.c[1] = 'e';
        dbits.c[2] = 'y';
        dbits.c[3] = 's';
        dbits.c[4] = 'i';
        dbits.c[5] = 'g';
        dbits.c[6] = 'h';
        dbits.c[7] = 't';
        float_result_le [0] = dbits.b64;

        dbits.c[0] = ' ';
        dbits.c[1] = 'T';
        dbits.c[2] = 'e';
        dbits.c[3] = 'c';
        dbits.c[4] = 'h';
        dbits.c[5] = 'n';
        dbits.c[6] = 'o';
        dbits.c[7] = 'l';
        float_result_le [1] = dbits.b64;

        dbits.c[7] = 'K';
        dbits.c[6] = 'e';
        dbits.c[5] = 'y';
        dbits.c[4] = 's';
        dbits.c[3] = 'i';
        dbits.c[2] = 'g';
        dbits.c[1] = 'h';
        dbits.c[0] = 't';
        float_result_be [0] = dbits.b64;

        dbits.c[7] = ' ';
        dbits.c[6] = 'T';
        dbits.c[5] = 'e';
        dbits.c[4] = 'c';
        dbits.c[3] = 'h';
        dbits.c[2] = 'n';
        dbits.c[1] = 'o';
        dbits.c[0] = 'l';
        float_result_be [1] = dbits.b64;
    }

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    StringS listenIdn(GPIB.Listen(GpibAddress, 400));
    CHECK_EQUAL(IDVal, listenIdn.Substring(0, IDVal.Length()));
    if (debug_gpib_bif)
        std::cout << "String data was " << listenIdn << std::endl;

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    int_data = GPIB.ListenInt(GpibAddress, UnsignedS(5));
    CHECK_EQUAL (int_result_be, int_data);
    if (debug_gpib_bif)
        std::cout << "Int data was " <<std::hex<< int_data <<std::dec<< std::endl;

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    int_data = GPIB.ListenInt(GpibAddress, 5, BoolS(true));
    CHECK_EQUAL (int_result_le, int_data);
    if (debug_gpib_bif)
        std::cout << "Int data was LE " <<std::hex<< int_data <<std::dec<< std::endl;

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    int_data = GPIB.ListenInt(GpibAddress, 5, BoolS(false));
    CHECK_EQUAL (int_result_be, int_data);
    if (debug_gpib_bif)
        std::cout << "Int data was BE " <<std::hex<< int_data <<std::dec << std::endl;

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    uns_data = GPIB.ListenUnsigned(GpibAddress, UnsignedS(5));
    CHECK_EQUAL (uns_result_be, uns_data);
    if (debug_gpib_bif)
        std::cout << "Unsigned data was " <<std::hex<< uns_data <<std::dec<< std::endl;

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    uns_data = GPIB.ListenUnsigned(GpibAddress, 5, BoolS(true));
    CHECK_EQUAL (uns_result_le, uns_data);
    if (debug_gpib_bif)
        std::cout << "Unsigned data was LE " <<std::hex<< uns_data <<std::dec<< std::endl;

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    uns_data = GPIB.ListenUnsigned(GpibAddress, 5, BoolS(false));
    CHECK_EQUAL (uns_result_be, uns_data);
    if (debug_gpib_bif)
        std::cout << "Unsigned data was BE " <<std::hex<< uns_data <<std::dec<< std::endl;

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    float_data = GPIB.ListenFloat(GpibAddress, UnsignedS(2));
    CHECK_EQUAL (float_result_be, float_data);

    if (debug_gpib_bif) {
            std::cout << "Float data was " << float_data << std::endl;
            dbits.b64 = float_data[0];
            std::cout << "Float data was " <<std::hex<< dbits.x64 ;
            dbits.b64 = float_data[1];
        std::cout << " " <<std::hex<< dbits.x64<<std::dec<< std::endl;
    }

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    float_data = GPIB.ListenFloat(GpibAddress, 2, BoolS(true));
    CHECK_EQUAL (float_result_le, float_data);

    if (debug_gpib_bif) {
        std::cout << "Float data was LE " << float_data << std::endl;
        dbits.b64 = float_data[0];
        std::cout << "Float data was " <<std::hex<< dbits.x64 ;
        dbits.b64 = float_data[1];
        std::cout << " " <<std::hex<< dbits.x64<<std::dec<< std::endl;
    }

    GPIB.DeviceClear(GpibAddress);
    GPIB.Talk(GpibAddress, "*IDN?");
    float_data = GPIB.ListenFloat(GpibAddress, 2, BoolS(false));
    CHECK_EQUAL (float_result_be, float_data);

    if (debug_gpib_bif) {
        std::cout << "Float data was BE " << float_data << std::endl;
        dbits.b64 = float_data[0];
        std::cout << "Float data was " <<std::hex<< dbits.x64 ;
        dbits.b64 = float_data[1];
        std::cout << " " <<std::hex<< dbits.x64<<std::dec<< std::endl;
    }
        
    GPIB.SetRemoteMode(BoolS(false));
    CHECK_EQUAL(BoolS(false), GPIB.GetRemoteMode());
    GPIB.SetRemoteMode(BoolS(true));
    CHECK_EQUAL(BoolS(true), GPIB.GetRemoteMode());
        
    // Make sure they compile & run
    GPIB.UntalkUnlisten();
    UnsignedS statusreg = GPIB.Poll(GpibAddress);
    GPIB.Trigger(GpibAddress);
    GPIB.DeviceClear(GpibAddress);

    GPIB.DeviceClear(); // test without specifying address, which means it should clear devices on all addresses
}
