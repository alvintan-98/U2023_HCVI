//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PhxSystemAppsTestLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UTL_TracerExtensions.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"

#include "numeric/EngValue.h"

using namespace std;


using namespace std;

UnsignedS play_val(0);
UnsignedS GpibAddress = 22; // set to the current 34401A gpib address

//-----------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------

//
//-----------------------------------------------------------------------------
// Support
//-----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}
union bits_dbl
{
    char c[8];
    double b64;
    unsigned long long x64;
};

TEST(GPIBBifTests)
{
    cout << "-----------------------------" << endl;
    cout << "Entering gpib bif test using gpib addr " << GpibAddress << endl;
    cout << "-----------------------------" << endl;
   
    if (SYS.TesterSimulated()) {
        cout << "Bypassing TEST(GPIBBifTests): Not supported in simulation" <<endl;
        return;
    }

    bool debug_gpib_bif(!!::getenv("DEBUG_GPIB_BIF"));
    bool benchmarkTime(::getenv("DEBUG_GPIB_BENCHMARK"));
    UnsignedS eos_mode(GPIB_EOS_TERMINATE), eos_char(GPIB_EOS_NEWLINE);

    if(debug_gpib_bif) {
        // Look for an active address
        for (UnsignedS addr(1); addr <= GPIB_MAX_ADDRESS; ++addr) {
            if (GPIB.Detect(addr))
                cout << "Found an instrument at addr "<<addr<<endl;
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
        cout << "Average Time Per Clear/Talk/Listen Combo:" << LTXC::Cosmos::SecondsValue(totaltime) << endl;
    }
 
    bool IsHP(IDN == "HEW"); // "HEWLETT-PACKARD,34401A"
    bool IsKT(IDN == "Key"); // "Keysight Technologies,34461A"
    int floatSize(2);

    bool IsHP3458(false);
    if (!IsHP && !IsKT) {
        GPIB.DeviceClear(true);
        GPIB.Talk(GpibAddress, "ID?");
        IDN = GPIB.Listen(GpibAddress, UnsignedS(3));
        IsHP3458 = (IDN == "HP3");
    }
    
    if (benchmarkTime) {
        int runs(100);
        LTXC::Cosmos::CpuTickTime cummulativeTickTime;
        for (int ndx(0); ndx < runs; ++ndx) {
            GPIB.DeviceClear(GpibAddress);
            if (IsHP3458) GPIB.Talk(GpibAddress, "ID?");
            else          GPIB.Talk(GpibAddress, "*IDN?");
            IDN = GPIB.Listen(GpibAddress, UnsignedS(3));
        }
        double totaltime(LTXC::Cosmos::CpuTickTime().time(cummulativeTickTime));
        totaltime /= runs;
        cout << "Average Time Per Clear/Talk/Listen Combo:" << LTXC::Cosmos::SecondsValue(totaltime) << endl;
    }

    if (IsHP3458) {
        floatSize = 1;
    }

    if (debug_gpib_bif) {
        cout << "IDN " << IDN << endl;
        cout << "IsHP " << IsHP << endl;
        cout << "IsKT " << IsKT << endl;
        cout << "IsHP3458" << IsHP3458 << endl;
    }

    CHECK(IsHP || IsKT || IsHP3458);
    if (!(IsHP || IsKT || IsHP3458)) {
        cout << "Unrecognized DMM. Aborting test." << endl;
        return;
    }

    IntS1D  int_data(5, 0), int_result_be (5), int_result_le (5);
    UnsignedS1D  uns_data(5, 0), uns_result_be (5), uns_result_le (5);
    FloatS1D float_data (floatSize,0.0), float_result_be (floatSize), float_result_le (floatSize);
    StringS IDVal;
    bits_dbl dbits;
    int intSize(5);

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
    } else if (IsHP3458) {
        IDVal = "HP3458A";
        floatSize = 1;
        intSize = 2;

        int_result_be.Resize(intSize);
        int_result_be[0] = 0x48503334; // H P 3 4 // be = big endian
        int_result_be[1] = 0x35384100; // 5 8 A 0 

        int_result_le.Resize(intSize);
        int_result_le[0] = 0x34335048; // 4 3 P H // le = little endian
        int_result_le[1] = 0x00413835; // 0 A 8 5 

        uns_result_be.Resize(intSize);
        uns_result_be = int_result_be;
        uns_result_le.Resize(intSize);
        uns_result_le = int_result_le;

        float_result_le.Resize(floatSize);
        dbits.c[0] = 'H';
        dbits.c[1] = 'P';
        dbits.c[2] = '3';
        dbits.c[3] = '4';
        dbits.c[4] = '5';
        dbits.c[5] = '8';
        dbits.c[6] = 'A';
        dbits.c[7] = '\0';
        float_result_le [0] = dbits.b64;

        float_result_be.Resize(floatSize);
        dbits.c[7] = 'H';
        dbits.c[6] = 'P';
        dbits.c[5] = '3';
        dbits.c[4] = '4';
        dbits.c[3] = '5';
        dbits.c[2] = '8';
        dbits.c[1] = 'A';
        dbits.c[0] = '\0';
        float_result_be [0] = dbits.b64;
    }

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?");
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    StringS listenIdn(GPIB.Listen(GpibAddress, 400));
    CHECK_EQUAL(IDVal, listenIdn.Substring(0, IDVal.Length()));
    if (debug_gpib_bif)
        cout << "String data was " << listenIdn << endl;

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?");
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    int_data = GPIB.ListenInt(GpibAddress, UnsignedS(intSize));
    CHECK_EQUAL (int_result_be, int_data);
    if (debug_gpib_bif)
        cout << "Int data was " <<hex<< int_data <<dec<< endl;

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?"); 
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    int_data = GPIB.ListenInt(GpibAddress, intSize, BoolS(true));
    CHECK_EQUAL (int_result_le, int_data);
    if (debug_gpib_bif)
        cout << "Int data was LE " <<hex<< int_data <<dec<< endl;

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?"); 
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    int_data = GPIB.ListenInt(GpibAddress, intSize, BoolS(false));
    CHECK_EQUAL (int_result_be, int_data);
    if (debug_gpib_bif)
        cout << "Int data was BE " <<hex<< int_data <<dec << endl;

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?"); 
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    uns_data = GPIB.ListenUnsigned(GpibAddress, UnsignedS(intSize));
    CHECK_EQUAL (uns_result_be, uns_data);
    if (debug_gpib_bif)
        cout << "Unsigned data was " <<hex<< uns_data <<dec<< endl;

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?"); 
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    uns_data = GPIB.ListenUnsigned(GpibAddress, intSize, BoolS(true));
    CHECK_EQUAL (uns_result_le, uns_data);
    if (debug_gpib_bif)
        cout << "Unsigned data was LE " <<hex<< uns_data <<dec<< endl;

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?"); 
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    uns_data = GPIB.ListenUnsigned(GpibAddress, intSize, BoolS(false));
    CHECK_EQUAL (uns_result_be, uns_data);
    if (debug_gpib_bif)
        cout << "Unsigned data was BE " <<hex<< uns_data <<dec<< endl;

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?"); 
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    float_data = GPIB.ListenFloat(GpibAddress, UnsignedS(floatSize));
    CHECK_EQUAL (float_result_be, float_data);

    if (debug_gpib_bif) {
        cout << "Float data was " << float_data << endl;
        dbits.b64 = float_data[0];
        cout << "Float data was " <<hex<< dbits.x64 ;
        if (floatSize > 1) {
            dbits.b64 = float_data[1];
            cout << " " <<hex<< dbits.x64<<dec<< endl;
        } else
            cout << endl;
    }

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?"); 
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    float_data = GPIB.ListenFloat(GpibAddress, floatSize, BoolS(true));
    CHECK_EQUAL (float_result_le, float_data);

    if (debug_gpib_bif) {
        cout << "Float data was LE " << float_data << endl;
        dbits.b64 = float_data[0];
        cout << "Float data was " <<hex<< dbits.x64 ;
        if (floatSize > 1) {
            dbits.b64 = float_data[1];
            cout << " " <<hex<< dbits.x64<<dec<< endl;
        } else
            cout << endl;
    }

    GPIB.DeviceClear(GpibAddress);
    if (!IsHP3458) {
        GPIB.Talk(GpibAddress, "*IDN?"); 
    } else {
        GPIB.Talk(GpibAddress, "ID?");
    }
    float_data = GPIB.ListenFloat(GpibAddress, floatSize, BoolS(false));
    CHECK_EQUAL (float_result_be, float_data);

    if (debug_gpib_bif) {
        cout << "Float data was BE " << float_data << endl;
        dbits.b64 = float_data[0];
        cout << "Float data was " <<hex<< dbits.x64 ;
        if (floatSize > 1) {
            dbits.b64 = float_data[1];
            cout << " " <<hex<< dbits.x64<<dec<< endl;
        } else
            cout << endl;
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
