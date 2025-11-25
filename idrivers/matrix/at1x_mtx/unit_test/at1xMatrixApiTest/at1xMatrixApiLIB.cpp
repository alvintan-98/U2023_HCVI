//-----------------------------------------------------------------------------
// tmuGx1Lib.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the gx1_tmu/tmu driver.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#endif

#include <UTLDigitalSupport.h>


#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

using namespace PHX_AT1x;
using namespace SEG1;
using namespace CHEZ;

#include <support_lib/at1x/include/at1xUnitTestDebug.h>

#define  NegativeTests          1

#define  ExtendedValidationTest 1
#define  InitializeTest         1
#define  DefaultsTest           1
#define  ConstraintsTest        0
#define  UnsupportedApiTest     (0 && NegativeTests)
#define  InvalidParametersTest  (1 && NegativeTests)
#define  NoOpTest               0
#define  PositiveTest           1
#define  SwitchControlTest      1

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it  prints some useful information
TEST(Init)
{
    if (verboseLevel() >= 2)
    {
        StringS adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;
    }
}

#if DefaultsTest
////////////////////////////////////////////////////////////////////////////////
// Test the default status values
TEST( Defaults )
{
    PrintTestName();

    PinML pins = "P00+P01";
    PinML digitalPins = "P00_DIGITAL+P01_DIGITAL";
    PinML dcPins = "P00_DC+P01_DC";

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL.Vch in adapter board GX is present
    VERBOSE_CHECK_CLOSE(pins, 7.0, DIGITAL.GetVch(pins), 1e-12);
    CHECK_REGISTER(pins, DBG_CALSW_STATE, DBG_CALSW_STATE_CLAMP_6_8V, 0, DBG_CALSW_STATE_CLAMP_6_8V);


    VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, digitalPins)));
    VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));

    CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_MATRIX_DC, 0, 0);
}
#endif

#if ExtendedValidationTest
////////////////////////////////////////////////////////////////////////////////
//
TEST(ExtendedValidation)
{
    PrintTestName();

    UTL_DRIVER_MANAGER::SetExtendedValidation(true);
    EV_CURTP->SetExtendedValidationMode(true);

    PinML pins = "P00";
    PinML dcPins = "P00_DC";

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(*ActiveSites.Begin());

    {
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        NEGATIVE(MATRIX.Connect(pins, dcPins, false));
        VERBOSE(VI.Disconnect(pins, true));
        VERBOSE(MATRIX.Disconnect(dcPins));
    }

    RunTime.SetActiveSites(savedSites);

    UTL_DRIVER_MANAGER::SetExtendedValidation(false);
    EV_CURTP->SetExtendedValidationMode(false);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Test the default status values
#if InitializeTest
TEST( Initialize )
{
    PrintTestName();

    MATRIX.Connect(PinML("P00"), PinML("P00_DIGITAL"), false);
    MATRIX.Connect(PinML("P02"), PinML("P02_DC"), false);

    VERBOSE_CHECK(checkEqual(PinML("P00"), CONNECT_ON, MATRIX.GetConnectState(PinML("P00"), PinML("P00_DIGITAL"))));
    VERBOSE_CHECK(checkEqual(PinML("P02"), CONNECT_ON, MATRIX.GetConnectState(PinML("P02"), PinML("P02_DC"))));

    CHECK_REGISTER(PinML("P00"), SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
    CHECK_REGISTER(PinML("P02"), SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DC, 0, SW_DUT_CONNECT_MATRIX_DC);

    MATRIX.Disconnect(PinML("P00+P02"), true, MATRIX_MODE_TRACKING);

    VERBOSE_CHECK(checkEqual(PinML("P00"), CONNECT_OFF, MATRIX.GetConnectState(PinML("P00"), PinML("P00_DIGITAL"))));
    VERBOSE_CHECK(checkEqual(PinML("P02"), CONNECT_OFF, MATRIX.GetConnectState(PinML("P02"), PinML("P02_DC"))));

    CHECK_REGISTER(PinML("P00"), SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL, 0, 0);
    CHECK_REGISTER(PinML("P02"), SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DC, 0, 0);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if ConstraintsTest
TEST( Constraints )
{
    /* Intentionally left blank */
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Negative test
#if UnsupportedApiTest

TEST(UnsupportedApi)
{
    /* Intentionally left blank */
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Negative test
#if InvalidParametersTest

TEST(InvalidParameters)
{
    PrintTestName();

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    PinML pins = "P00+P01";
    PinML digitalPins = "P00_DIGITAL+P01_DIGITAL";
    PinML dcPins = "P00_DC+P01_DC";

    NEGATIVE(MATRIX.Connect(pins, digitalPins, true));
    NEGATIVE(MATRIX.Connect(pins, dcPins, true));
    NEGATIVE(MATRIX.Connect(digitalPins, dcPins, false));
    NEGATIVE(MATRIX.Connect(dcPins, dcPins, false));

    NEGATIVE(MATRIX.Connect(pins, pins, false));
    NEGATIVE(MATRIX.Connect(pins));
    NEGATIVE(MATRIX.Connect(pins, digitalPins + dcPins, false));
    NEGATIVE(MATRIX.Connect("P00+P01", "P01_DC+P00_DC", false));

    NEGATIVE(MATRIX.Disconnect(pins));

    RunTime.SetActiveSites(ActiveSites);
}
#endif

#if NoOpTest
TEST(NoOp)
{
    /* Intentionally left blank */
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if PositiveTest
TEST(Positive)
{
    PrintTestName();

    PinML pins = "P00+P01";
    PinML digitalPins = "P00_DIGITAL+P01_DIGITAL";
    PinML dcPins = "P00_DC+P01_DC";

    {
        MATRIX.Connect(pins, digitalPins, false);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_MATRIX_DC, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);

        BREAKPOINT("AfterTest", 1);
    }

    {
        MATRIX.Disconnect(digitalPins, MATRIX_MODE_TRACKING);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_MATRIX_DC, 0, 0);

        BREAKPOINT("AfterTest", 1);
    }

    {
        MATRIX.Connect(digitalPins, MATRIX_MODE_TRACKING);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_MATRIX_DC, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);

        BREAKPOINT("AfterTest", 1);
    }

    {
        MATRIX.Disconnect(digitalPins, MATRIX_MODE_TRACKING);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_MATRIX_DC, 0, 0);

        BREAKPOINT("AfterTest", 1);
    }

    {
        MATRIX.Connect(pins, dcPins, false);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, MATRIX.GetConnectState(pins, dcPins)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_MATRIX_DC, 0, SW_DUT_CONNECT_MATRIX_DC);

        BREAKPOINT("AfterTest", 1);
    }

    {
        MATRIX.Disconnect(dcPins, MATRIX_MODE_TRACKING);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_MATRIX_DC, 0, 0);

        BREAKPOINT("AfterTest", 1);
    }

    {
        MATRIX.Connect(dcPins, MATRIX_MODE_TRACKING);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, MATRIX.GetConnectState(pins, dcPins)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_MATRIX_DC, 0, SW_DUT_CONNECT_MATRIX_DC);

        BREAKPOINT("AfterTest", 1);
    }

    {
        MATRIX.Disconnect(dcPins, MATRIX_MODE_TRACKING);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_MATRIX_DC, 0, 0);

        BREAKPOINT("AfterTest", 1);
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////
//
TEST(TestBusSequence)
{
    PrintTestName();
    PinML pins = "P00+P01+P02+P03";
    PinML pins0_1 = "P00+P01";
    PinML pins2_3 = "P02+P03";
    PinML digitalPins = "P00_DIGITAL+P01_DIGITAL+P02_DIGITAL+P03_DIGITAL";
    PinML digitalPins0_1 = "P00_DIGITAL+P01_DIGITAL";
    PinML digitalPins2_3 = "P02_DIGITAL+P03_DIGITAL";
    PinML dcPins = "P00_DC+P01_DC+P02_DC+P03_DC";
    PinML dcPins0_1 = "P00_DC+P01_DC";
    PinML dcPins2_3 = "P02_DC+P03_DC";

    // Test the following DIGITAL APIs to ensure they will not produce a run time fault as they are supported in Sequences
    SEQ.BeginRecording("PosTest");
    {
        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        VERBOSE(MATRIX.Connect(digitalPins));
        VERBOSE(MATRIX.GetConnectState(pins, digitalPins));
        VERBOSE(MATRIX.GetConnectState(pins, dcPins));
        VERBOSE(MATRIX.GetConnectState(pins));
        VERBOSE(MATRIX.Disconnect(digitalPins, MATRIX_MODE_TRACKING));
    }
    SEQ.EndRecording();

    // Functional checking   
    {
        MATRIX.Disconnect(pins, true, MATRIX_MODE_TRACKING);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));

        BREAKPOINT("AfterTest", 1);

        SEQ.BeginRecording("MatrixConnectRec");
        {
            MATRIX.Connect(digitalPins0_1, MATRIX_MODE_TRACKING);
            MATRIX.Connect(pins2_3, dcPins2_3, MATRIX_MODE_TRACKING);
        }
        SEQ.EndRecording();

        // Just record not execute yet, both dc and digital pins are off
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));
        
        SEQ.Start("MatrixConnectRec");
        CHECK_EQUAL(false, SEQ.Wait());

        // just execute, digital0_1 should be on, dc2_3 should be on       
        VERBOSE_CHECK(checkEqual(pins0_1, CONNECT_ON, MATRIX.GetConnectState(pins0_1, digitalPins0_1)));
        VERBOSE_CHECK(checkEqual(pins0_1, CONNECT_OFF, MATRIX.GetConnectState(pins0_1, dcPins0_1)));
        VERBOSE_CHECK(checkEqual(pins2_3, CONNECT_OFF, MATRIX.GetConnectState(pins2_3, digitalPins2_3)));
        VERBOSE_CHECK(checkEqual(pins2_3, CONNECT_ON, MATRIX.GetConnectState(pins2_3, dcPins2_3)));

        BREAKPOINT("AfterTest", 1);

        SEQ.BeginRecording("MatrixDisconnectDigRec");
        {
            MATRIX.Disconnect(digitalPins0_1, MATRIX_MODE_TRACKING);
        }
        SEQ.EndRecording();
        SEQ.BeginRecording("MatrixDisconnectDcRec");
        {
            MATRIX.Disconnect(dcPins2_3, MATRIX_MODE_TRACKING);
        }
        SEQ.EndRecording();
        // Just record not execute yet, digital0_1 should still be on, dc2_3 should still be on
        VERBOSE_CHECK(checkEqual(pins0_1, CONNECT_ON, MATRIX.GetConnectState(pins0_1, digitalPins0_1)));
        VERBOSE_CHECK(checkEqual(pins0_1, CONNECT_OFF, MATRIX.GetConnectState(pins0_1, dcPins0_1)));
        VERBOSE_CHECK(checkEqual(pins2_3, CONNECT_OFF, MATRIX.GetConnectState(pins2_3, digitalPins2_3)));
        VERBOSE_CHECK(checkEqual(pins2_3, CONNECT_ON, MATRIX.GetConnectState(pins2_3, dcPins2_3)));

        SEQ.Start("MatrixDisconnectDigRec");
        TIME.Wait(0.5);
        CHECK_EQUAL(false, SEQ.Wait());

        // just execute, digital should be off
        VERBOSE_CHECK(checkEqual(pins0_1, CONNECT_OFF, MATRIX.GetConnectState(pins0_1, digitalPins0_1)));
        VERBOSE_CHECK(checkEqual(pins2_3, CONNECT_ON, MATRIX.GetConnectState(pins2_3, dcPins2_3)));

        SEQ.Start("MatrixDisconnectDcRec");
        TIME.Wait(0.5);
        CHECK_EQUAL(false, SEQ.Wait());

        // just execute, dc should be off
        VERBOSE_CHECK(checkEqual(pins0_1, CONNECT_OFF, MATRIX.GetConnectState(pins0_1, digitalPins0_1)));
        VERBOSE_CHECK(checkEqual(pins2_3, CONNECT_OFF, MATRIX.GetConnectState(pins2_3, dcPins2_3)));

    }
    SEQ.DeleteAll();
}
