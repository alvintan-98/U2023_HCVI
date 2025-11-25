//-----------------------------------------------------------------------------
// This unit tests all the functionality of the at1x_digital driver.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#endif

#include <UTLDigitalSupport.h>

#include <math.h>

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
#define  PositiveTests          1

#define  InfoTest               1
#define  GenericTest            0
#define  ExtendedValidationTest 0
#define  InitializeTest         1
#define  LevelsTest             (1 && PositiveTests)
#define  LinPathTest            (1 && PositiveTests)
#define  CanPathTest            (1 && PositiveTests)
#define  DefaultsTest           (1 && PositiveTests)
#define  ConstraintsTest        (1 && PositiveTests)
#define  UnsupportedApiTest     (1 && NegativeTests)
#define  InvalidParametersTest  (1 && NegativeTests)
#define  NoOpTest               1
#define  MiscellaneousTest      1
#define  EventsTest             1

#define  CHECK_SW_DUT_CONNECT     1
#define  CHECK_DBG_CHSW_STATE     (isTester())

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it prints some useful information
#if InfoTest
TEST(Info)
{
    PrintTestName();
    static int loopNo = 1;

    dprintf("###################### Loop %3d ################################\n", loopNo);

    if (loopNo == 1)
    {

        StringS adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };

        printf("Verbose Level  = %d\n", (int) verboseLevel());
        printf("Simulator      = %s\n", falseTrue[isSim()]);

        printf("\n");
    }
    loopNo++;
}
#endif

#if GenericTest
////////////////////////////////////////////////////////////////////////////////
//
TEST( Generic )
{
}

#endif

#if ExtendedValidationTest
////////////////////////////////////////////////////////////////////////////////
//
TEST(ExtendedValidation)
{
    PrintTestName();
    PinML pins("P00");

    StringS pinName = pins[0].GetName();
    char const* driverName = "at1x_digital";

    int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("AT1x");
    UTL_AddValidationTypes((const char *)pinName, &hwType, 1);
    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(driverName)->GetPropertyManager()->SetExtendedValidation(true);

    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(driverName)->GetPropertyManager()->SetExtendedValidation(false);
}
#endif

#if DefaultsTest
////////////////////////////////////////////////////////////////////////////////
// Test the default status values
TEST( Defaults )
{
    PrintTestName();

    PinML pin1 = "P00";
    PinML pin2 = "P01";
    PinML pin3 = "P02";
    PinML pin4 = "P03";
    PinML pins = pin1 + pin2 + pin3 + pin4;

    CHECK(pins.Valid());

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL.Connect
    if (1)
    {
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
    }
    ////////////////////////////////////////////////////////////////////////////
    // Modes
    if (1)
    {
        VERBOSE_CHECK(checkEqual(pins, DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RCLOAD, DIGITAL.GetLoadMode(pins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL.Levels
    if (1)
    {
        VERBOSE_CHECK_CLOSE(pins, -2.0, DIGITAL.GetVcl(pins), 1e-12);
        VERBOSE_CHECK_CLOSE(pins, 13.0, DIGITAL.GetVch(pins), 1e-12);
        CHECK_REGISTER(pins, DBG_CALSW_STATE, DBG_CALSW_STATE_CLAMP_6_8V, 0, 0);

        VERBOSE_CHECK(checkClose(pins, 0, DIGITAL.GetVil(pins), 1e-16));
        CHECK_REGISTER(pins, LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL, LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET, 0);

        VERBOSE_CHECK(checkClose(pins, 0, DIGITAL.GetVih(pins), 1e-16));
        CHECK_REGISTER(pins, LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL, LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET, 0);

        VERBOSE_CHECK(checkClose(pins, 0, DIGITAL.GetVol(pins), 1e-16));
        CHECK_REGISTER(pins, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, 0);

        VERBOSE_CHECK(checkClose(pins, 0, DIGITAL.GetVolHysteresis(pins), 1e-16));
        CHECK_REGISTER(pins, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, 0);

    }
    ////////////////////////////////////////////////////////////////////////////
    // Misceleneous
    if (1)
    {
        VERBOSE(DIGITAL.SetInvalidFloatValue(-9999.10));
        VERBOSE(CHECK_EQUAL(-9999.10, DIGITAL.GetInvalidFloatValue()));
        VERBOSE(DIGITAL.SetInvalidIntegerValue(-999999));
        VERBOSE(CHECK_EQUAL(-999999, DIGITAL.GetInvalidIntegerValue()));
        VERBOSE(DIGITAL.Initialize(pins));
        VERBOSE(CHECK_EQUAL(pow(2.0, 33), DIGITAL.GetInvalidFloatValue()));
        VERBOSE(CHECK_EQUAL(2147483630, DIGITAL.GetInvalidIntegerValue()));
    }       
}

#endif

////////////////////////////////////////////////////////////////////////////////
// Test the default status values
#if InitializeTest
TEST( Initialize )
{
    PrintTestName();

    PinML pin1 = "P00";
    PinML pin2 = "P05";
    PinML pin3 = "P02";
    PinML pin4 = "P07";

    PinML allPins = pin1 + pin2 + pin3 + pin4;
    PinML pins1 = pin1 + pin3;
    PinML pins2 = allPins - pins1;

    CHECK(pins1.Valid());
    CHECK(pins2.Valid());

    int allSubSystems = 0x55555555;

    ///////////////////////////////////////////////////////////////////////////
    // Initialize from DIGITAL_CAN_DCL_TO_DUT path
    {
        double Vil = 1;
        double Vih = 4;
        double Vol = 2;
        double VolHyst = 1;

        VERBOSE(DIGITAL.SetVil(allPins, Vil));
        VERBOSE(DIGITAL.SetVih(allPins, Vih));
        VERBOSE(DIGITAL.SetVol(allPins, Vol, VolHyst));
        VERBOSE(DIGITAL.SetRlv(allPins, 60));
        VERBOSE(DIGITAL.SetClv(allPins, 100e-12));
        VERBOSE(DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_CLOAD));
        VERBOSE(DIGITAL.Connect(allPins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(allPins, CONNECT_ON, DIGITAL.GetConnectState(allPins, DIGITAL_CAN_DCL_TO_DUT)));        
        VERBOSE(DIGITAL.Disconnect(allPins, DIGITAL_ALL_PATHS));
        VERBOSE_CHECK(checkEqual(allPins, CONNECT_OFF, DIGITAL.GetConnectState(allPins, DIGITAL_LIN_DCL_TO_DUT)));
        VERBOSE_CHECK(checkEqual(allPins, CONNECT_OFF, DIGITAL.GetConnectState(allPins, DIGITAL_CAN_DCL_TO_DUT)));
        VERBOSE(DIGITAL.Connect(allPins, DIGITAL_CAN_DCL_TO_DUT));
        
        // Verify altered values and related registers
        {
            VERBOSE_CHECK(checkClose(allPins, Vil, DIGITAL.GetVil(allPins), 1e-16));
            VERBOSE_CHECK(checkClose(allPins, Vih, DIGITAL.GetVih(allPins), 1e-16));
            VERBOSE_CHECK(checkClose(allPins, Vol, DIGITAL.GetVol(allPins), 1e-16));
            VERBOSE_CHECK(checkClose(allPins, VolHyst, DIGITAL.GetVolHysteresis(allPins), 1e-16));
            VERBOSE_CHECK(checkEqual(allPins, DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(allPins)));            
            VERBOSE_CHECK(checkEqual(allPins, DIGITAL_LD_MODE_CLOAD, DIGITAL.GetLoadMode(allPins)));
            VERBOSE_CHECK(checkEqual(allPins, CONNECT_OFF, DIGITAL.GetConnectState(allPins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(allPins, CONNECT_ON, DIGITAL.GetConnectState(allPins, DIGITAL_CAN_DCL_TO_DUT)));

            CHECK_REGISTER(allPins, LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL, LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET, (int(round(Vil / LDR_DAC_DRIVE_LVL_HI_VAL_LSB)) << LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_HI_VAL);
            CHECK_REGISTER(allPins, LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL, LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET, (int(round(Vih / LDR_DAC_DRIVE_LVL_LO_VAL_LSB)) << LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_LO_VAL);
            CHECK_REGISTER(allPins, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, (int(round(Vol / LDR_RX_VBUS_CENTER_VAL_LSB)) << LDR_RX_VBUS_CENTER_VAL_OFFSET) & LDR_RX_VBUS_CENTER_VAL);
            CHECK_REGISTER(allPins, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, (int(round(VolHyst / LDR_RX_VHYS_VAL_LSB)) << LDR_RX_VHYS_VAL_OFFSET) & LDR_RX_VHYS_VAL);

            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(allPins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);
                CHECK_REGISTER(allPins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 0);
                CHECK_REGISTER(allPins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1);
            }
            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(allPins, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, DBG_CHSW_STATE_K_AC);
                CHECK_REGISTER(allPins, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF | DBG_CHSW_STATE_100C_DIFF, 0, DBG_CHSW_STATE_100C_DIFF);
            }

            BREAKPOINT("AfterTest", 1);
        }

        // Initialize subset of pins
        DIGITAL.Initialize(pins1);

        // Verify that altered values return back to defaults
        {
            VERBOSE_CHECK(checkClose(pins1, 0, DIGITAL.GetVil(pins1), 1e-16));
            VERBOSE_CHECK(checkClose(pins1, 0, DIGITAL.GetVih(pins1), 1e-16));
            VERBOSE_CHECK(checkClose(pins1, 0, DIGITAL.GetVol(pins1), 1e-16));
            VERBOSE_CHECK(checkClose(pins1, 0, DIGITAL.GetVolHysteresis(pins1), 1e-16));
            VERBOSE_CHECK(checkEqual(pins1, DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(pins1)));
            VERBOSE_CHECK(checkEqual(pins1, DIGITAL_LD_MODE_RCLOAD, DIGITAL.GetLoadMode(pins1)));
            VERBOSE_CHECK(checkEqual(pins1, CONNECT_OFF, DIGITAL.GetConnectState(pins1, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins1, CONNECT_OFF, DIGITAL.GetConnectState(pins1, DIGITAL_CAN_DCL_TO_DUT)));

            CHECK_REGISTER(pins1, LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL, LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET, 0);
            CHECK_REGISTER(pins1, LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL, LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET, 0);
            CHECK_REGISTER(pins1, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, 0);
            CHECK_REGISTER(pins1, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, 0);

            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(pins1, SW_DUT_CONNECT, allSubSystems, 0x0, 0);
                CHECK_REGISTER(pins1, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 0);
                CHECK_REGISTER(pins1, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1); 
            }
            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(pins1, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, 0);
                CHECK_REGISTER(pins1, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF | DBG_CHSW_STATE_100C_DIFF, 0, 0);
            }

            BREAKPOINT("AfterTest", 1);
        }

        // Verify that altered values stays on other pins
        {
            VERBOSE_CHECK(checkClose(pins2, 1, DIGITAL.GetVil(pins2), 1e-16));
            VERBOSE_CHECK(checkClose(pins2, 4, DIGITAL.GetVih(pins2), 1e-16));
            VERBOSE_CHECK(checkClose(pins2, 2, DIGITAL.GetVol(pins2), 1e-16));
            VERBOSE_CHECK(checkClose(pins2, 1, DIGITAL.GetVolHysteresis(pins2), 1e-16));
            VERBOSE_CHECK(checkEqual(pins2, DIGITAL_LD_MODE_CLOAD, DIGITAL.GetLoadMode(pins2)));
            VERBOSE_CHECK(checkEqual(pins2, CONNECT_OFF, DIGITAL.GetConnectState(pins2, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins2, CONNECT_ON, DIGITAL.GetConnectState(pins2, DIGITAL_CAN_DCL_TO_DUT)));

            CHECK_REGISTER(pins2, LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL, LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET, (int(round(Vil / LDR_DAC_DRIVE_LVL_HI_VAL_LSB)) << LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_HI_VAL);
            CHECK_REGISTER(pins2, LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL, LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET, (int(round(Vih / LDR_DAC_DRIVE_LVL_LO_VAL_LSB)) << LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_LO_VAL);
            CHECK_REGISTER(pins2, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, (int(round(Vol / LDR_RX_VBUS_CENTER_VAL_LSB)) << LDR_RX_VBUS_CENTER_VAL_OFFSET) & LDR_RX_VBUS_CENTER_VAL);
            CHECK_REGISTER(pins2, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, (int(round(VolHyst / LDR_RX_VHYS_VAL_LSB)) << LDR_RX_VHYS_VAL_OFFSET) & LDR_RX_VHYS_VAL);

            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(pins2, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);
                CHECK_REGISTER(pins2, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 0);
                CHECK_REGISTER(pins2, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1);
            }
            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(pins2, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, DBG_CHSW_STATE_K_AC);
                CHECK_REGISTER(pins2, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF | DBG_CHSW_STATE_100C_DIFF, 0, DBG_CHSW_STATE_100C_DIFF);
            }

            BREAKPOINT("AfterTest", 1);
        }
        VERBOSE(DIGITAL.Disconnect(allPins, DIGITAL_CAN_DCL_TO_DUT));
    }

    ///////////////////////////////////////////////////////////////////////////
    // Initialize from DIGITAL_LIN_DCL_TO_DUT path
    {
        double Vil = 1;
        double Vih = 4;
        double Vol = 2;
        double VolHyst = 1;

        VERBOSE(DIGITAL.SetVil(allPins, Vil));
        VERBOSE(DIGITAL.SetVih(allPins, Vih));
        VERBOSE(DIGITAL.SetVol(allPins, Vol, VolHyst));
        VERBOSE(DIGITAL.SetRlv(allPins, 1000));
        VERBOSE(DIGITAL.SetClv(allPins, 10e-9));
        VERBOSE(DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(allPins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(allPins, CONNECT_ON, DIGITAL.GetConnectState(allPins, DIGITAL_LIN_DCL_TO_DUT)));        
        VERBOSE(DIGITAL.Disconnect(allPins, DIGITAL_ALL_PATHS));
        VERBOSE_CHECK(checkEqual(allPins, CONNECT_OFF, DIGITAL.GetConnectState(allPins, DIGITAL_LIN_DCL_TO_DUT)));
        VERBOSE_CHECK(checkEqual(allPins, CONNECT_OFF, DIGITAL.GetConnectState(allPins, DIGITAL_CAN_DCL_TO_DUT)));
        VERBOSE(DIGITAL.Connect(allPins, DIGITAL_LIN_DCL_TO_DUT));

        // Verify altered values and related registers
        {
            VERBOSE_CHECK(checkClose(allPins, Vil, DIGITAL.GetVil(allPins), 1e-16));
            VERBOSE_CHECK(checkClose(allPins, Vih, DIGITAL.GetVih(allPins), 1e-16));
            VERBOSE_CHECK(checkClose(allPins, Vol, DIGITAL.GetVol(allPins), 1e-16));
            VERBOSE_CHECK(checkClose(allPins, VolHyst, DIGITAL.GetVolHysteresis(allPins), 1e-16));
            VERBOSE_CHECK(checkEqual(allPins, DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(allPins)));            
            VERBOSE_CHECK(checkEqual(allPins, DIGITAL_LD_MODE_RCLOAD, DIGITAL.GetLoadMode(allPins)));
            VERBOSE_CHECK(checkEqual(allPins, CONNECT_ON, DIGITAL.GetConnectState(allPins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(allPins, CONNECT_OFF, DIGITAL.GetConnectState(allPins, DIGITAL_CAN_DCL_TO_DUT)));

            CHECK_REGISTER(allPins, LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL, LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET, (int(round(Vil / LDR_DAC_DRIVE_LVL_HI_VAL_LSB)) << LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_HI_VAL);
            CHECK_REGISTER(allPins, LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL, LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET, (int(round(Vih / LDR_DAC_DRIVE_LVL_LO_VAL_LSB)) << LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_LO_VAL);
            CHECK_REGISTER(allPins, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, (int(round(Vol / LDR_RX_VBUS_CENTER_VAL_LSB)) << LDR_RX_VBUS_CENTER_VAL_OFFSET) & LDR_RX_VBUS_CENTER_VAL);
            CHECK_REGISTER(allPins, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, (int(round(VolHyst / LDR_RX_VHYS_VAL_LSB)) << LDR_RX_VHYS_VAL_OFFSET) & LDR_RX_VHYS_VAL);

            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(allPins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_LIN);
                CHECK_REGISTER(allPins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_RLOAD, SW_LIN_RCLOAD_LIN_RLOAD_OFFSET, 1);
                CHECK_REGISTER(allPins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_CLOAD, SW_LIN_RCLOAD_LIN_CLOAD_OFFSET, 1);
            }
            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(allPins, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM);
            }

            BREAKPOINT("AfterTest", 1);
        }

        // Initialize subset of pins
        DIGITAL.Initialize(pins1);

        // Verify that altered values return back to defaults
        {
            VERBOSE_CHECK(checkClose(pins1, 0, DIGITAL.GetVil(pins1), 1e-16));
            VERBOSE_CHECK(checkClose(pins1, 0, DIGITAL.GetVih(pins1), 1e-16));
            VERBOSE_CHECK(checkClose(pins1, 0, DIGITAL.GetVol(pins1), 1e-16));
            VERBOSE_CHECK(checkClose(pins1, 0, DIGITAL.GetVolHysteresis(pins1), 1e-16));
            VERBOSE_CHECK(checkEqual(pins1, DIGITAL_LD_MODE_RCLOAD, DIGITAL.GetLoadMode(pins1)));
            VERBOSE_CHECK(checkEqual(pins1, CONNECT_OFF, DIGITAL.GetConnectState(pins1, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins1, CONNECT_OFF, DIGITAL.GetConnectState(pins1, DIGITAL_CAN_DCL_TO_DUT)));

            CHECK_REGISTER(pins1, LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL, LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET, 0);
            CHECK_REGISTER(pins1, LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL, LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET, 0);
            CHECK_REGISTER(pins1, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, 0);
            CHECK_REGISTER(pins1, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, 0);

            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(pins1, SW_DUT_CONNECT, allSubSystems, 0x0, 0);
                CHECK_REGISTER(pins1, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_RLOAD, SW_LIN_RCLOAD_LIN_RLOAD_OFFSET, 1);  
                CHECK_REGISTER(pins1, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_CLOAD, SW_LIN_RCLOAD_LIN_CLOAD_OFFSET, 1);  
            }
            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(pins1, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, 0);
            }

            BREAKPOINT("AfterTest", 1);
        }

        // Verify that altered values stays on other pins
        {
            VERBOSE_CHECK(checkClose(pins2, 1, DIGITAL.GetVil(pins2), 1e-16));
            VERBOSE_CHECK(checkClose(pins2, 4, DIGITAL.GetVih(pins2), 1e-16));
            VERBOSE_CHECK(checkClose(pins2, 2, DIGITAL.GetVol(pins2), 1e-16));
            VERBOSE_CHECK(checkClose(pins2, 1, DIGITAL.GetVolHysteresis(pins2), 1e-16));
            VERBOSE_CHECK(checkEqual(pins2, DIGITAL_LD_MODE_RCLOAD, DIGITAL.GetLoadMode(pins2)));
            VERBOSE_CHECK(checkEqual(pins2, CONNECT_ON, DIGITAL.GetConnectState(pins2, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins2, CONNECT_OFF, DIGITAL.GetConnectState(pins2, DIGITAL_CAN_DCL_TO_DUT)));

            CHECK_REGISTER(pins2, LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL, LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET, (int(round(Vil / LDR_DAC_DRIVE_LVL_HI_VAL_LSB)) << LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_HI_VAL);
            CHECK_REGISTER(pins2, LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL, LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET, (int(round(Vih / LDR_DAC_DRIVE_LVL_LO_VAL_LSB)) << LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_LO_VAL);
            CHECK_REGISTER(pins2, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, (int(round(Vol / LDR_RX_VBUS_CENTER_VAL_LSB)) << LDR_RX_VBUS_CENTER_VAL_OFFSET) & LDR_RX_VBUS_CENTER_VAL);
            CHECK_REGISTER(pins2, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, (int(round(VolHyst / LDR_RX_VHYS_VAL_LSB)) << LDR_RX_VHYS_VAL_OFFSET) & LDR_RX_VHYS_VAL);

            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(pins2, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_LIN);
                CHECK_REGISTER(pins2, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_RLOAD, SW_LIN_RCLOAD_LIN_RLOAD_OFFSET, 1);
                CHECK_REGISTER(pins2, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_CLOAD, SW_LIN_RCLOAD_LIN_CLOAD_OFFSET, 1);
            }
            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(pins2, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM);
            }

            VERBOSE(DIGITAL.Disconnect(allPins, DIGITAL_LIN_DCL_TO_DUT));
            BREAKPOINT("AfterTest", 1);
        }
    }

    DIGITAL.Initialize(allPins);

    BREAKPOINT("AfterTest", 1);
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if ConstraintsTest
TEST( Constraints )
{
    PrintTestName();

    PinML pin1 = "P00";
    PinML pin2 = "P01";
    PinML pin3 = "P02";
    PinML pin4 = "P03";
    PinML pins = pin1 + pin2 + pin3 + pin4;

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL_CONSTR_VIL
    {
        FloatS1D min, max;
        VERBOSE(DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIL, max, min));
        VERBOSE_CHECK(checkClose(pins, 28.0, max, 1e-16));
        VERBOSE_CHECK(checkClose(pins, 0.0, min, 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL_CONSTR_VIH
    {
        FloatS1D min, max;
        VERBOSE(DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIH, max, min));
        VERBOSE_CHECK(checkClose(pins, 28.0, max, 1e-16));
        VERBOSE_CHECK(checkClose(pins, 0.0, min, 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL_CONSTR_VOL
    {
        FloatS1D min, max;
        VERBOSE(DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VOL, max, min));
        VERBOSE_CHECK(checkClose(pins, 28.0, max, 1e-16));
        VERBOSE_CHECK(checkClose(pins, 0.0, min, 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL_CONSTR_VOL_HYSTERESIS
    {
        FloatS1D min, max;
        VERBOSE(DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VOL_HYSTERESIS, max, min));
        VERBOSE_CHECK(checkClose(pins, 28.0, max, 1e-16));
        VERBOSE_CHECK(checkClose(pins, 0.0, min, 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL_CONSTR_RLV
    {
        FloatS1D min, max;
        VERBOSE(DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_RLV, max, min));
        VERBOSE_CHECK(checkClose(pins, 1000.0, max, 1e-16));
        VERBOSE_CHECK(checkClose(pins, 45.0, min, 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL_CONSTR_CLV
    {
        FloatS1D min, max;
        VERBOSE(DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_CLV, max, min));
        VERBOSE_CHECK(checkClose(pins, 10e-9, max, 1e-16));
        VERBOSE_CHECK(checkClose(pins, 100e-12, min, 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL_CONSTR_VCH
    {
        FloatS1D min, max;
        VERBOSE(DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCH, max, min));
        VERBOSE_CHECK(checkClose(pins, 13, max, 1e-16));
        VERBOSE_CHECK(checkClose(pins, UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, min, 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL_CONSTR_VCL
    {
        FloatS1D min, max;
        VERBOSE(DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCL, max, min));
        VERBOSE_CHECK(checkClose(pins, UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, max, 1e-16));
        VERBOSE_CHECK(checkClose(pins, UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, min, 1e-16));
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Levels

#if LevelsTest
TEST(Levels)
{
    PrintTestName();

    PinML pins  = "P00+P01+P02+P03+P04+P05+P06+P07";

    DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
    DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT);
    Sites savedSites = ActiveSites;

//    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        ////////////////////////////////////////////////////////////////////////
        // SetVih, GetVih
        {

            VERBOSE(DIGITAL.SetVch(pins, 6.8));
            VERBOSE_CHECK_CLOSE(pins, 7.0, DIGITAL.GetVch(pins), 1e-12);
            CHECK_REGISTER(pins, DBG_CALSW_STATE, DBG_CALSW_STATE_CLAMP_6_8V, 0, DBG_CALSW_STATE_CLAMP_6_8V);

            VERBOSE(DIGITAL.SetVch(pins, 10.0));
            VERBOSE_CHECK_CLOSE(pins, 13.0, DIGITAL.GetVch(pins), 1e-12);
            CHECK_REGISTER(pins, DBG_CALSW_STATE, DBG_CALSW_STATE_CLAMP_6_8V, 0, 0);
        }


        ////////////////////////////////////////////////////////////////////////
        // SetVih, GetVih
        for (double v = 0; v <= 28.0; v += 4)
        {
            int regV = (int(round(v / LDR_DAC_DRIVE_LVL_HI_VAL_LSB)) << LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_HI_VAL;
            VERBOSE(DIGITAL.SetVih(pins, v));
            VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVih(pins), 1e-3));
            CHECK_REGISTER(pins, LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL, LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET, regV);
        }

        ////////////////////////////////////////////////////////////////////////
        // SetVil, GetVil
        for (double v = 0; v <= 28.0; v += 4)
        {
            int regV = (int(round(v / LDR_DAC_DRIVE_LVL_LO_VAL_LSB)) << LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_LO_VAL;
            VERBOSE(DIGITAL.SetVil(pins, v));
            VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVil(pins), 1e-3));
            CHECK_REGISTER(pins, LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL, LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET, regV);
        }

        ////////////////////////////////////////////////////////////////////////
        // SetVihVil, GetVih, GetVil
        for (double v = 1; v <= 28.0; v += 4)
        {
            int regVih = (int(round(v / LDR_DAC_DRIVE_LVL_LO_VAL_LSB)) << LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_LO_VAL;
            int regVil = (int(round((v -1) / LDR_DAC_DRIVE_LVL_LO_VAL_LSB)) << LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET) & LDR_DAC_DRIVE_LVL_LO_VAL;
            VERBOSE(DIGITAL.SetVihVil(pins, v, v - 1));
            VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVih(pins), 1e-3));
            VERBOSE_CHECK(checkClose(pins, v - 1, DIGITAL.GetVil(pins), 1e-3));
            CHECK_REGISTER(pins, LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_HI_VAL, LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET, regVih);
            CHECK_REGISTER(pins, LDR_DAC_DRIVE_LVL_LO, LDR_DAC_DRIVE_LVL_LO_VAL, LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET, regVil);
        }

        ////////////////////////////////////////////////////////////////////////
        // SetVol, GetVol
        for (double v = 0; v <= 28.0; v += 4)
        {
            int regV = (int(round(v / LDR_RX_VBUS_CENTER_VAL_LSB)) << LDR_RX_VBUS_CENTER_VAL_OFFSET) & LDR_RX_VBUS_CENTER_VAL;
            VERBOSE(DIGITAL.SetVol(pins, v));
            VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVol(pins), 1e-3));
            CHECK_REGISTER(pins, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, regV);
            CHECK_REGISTER(pins, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, 0);
        }

        ////////////////////////////////////////////////////////////////////////
        // SetVohVol, GetVol
        for (double v = 0; v <= 28.0; v += 4)
        {
            int regV = (int(round(v / LDR_RX_VBUS_CENTER_VAL_LSB)) << LDR_RX_VBUS_CENTER_VAL_OFFSET) & LDR_RX_VBUS_CENTER_VAL;
            VERBOSE(DIGITAL.SetVohVol(pins, v, v));
            VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVol(pins), 1e-3));
            CHECK_REGISTER(pins, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, regV);
            CHECK_REGISTER(pins, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, 0);
        }

        ////////////////////////////////////////////////////////////////////////
        // SetVol, GetVol
        for (double v = 0; v <= 28.0; v += 4)
        {
            double hys = 2 * min(v, 28.0 - v);

            int regV = (int(round(v / LDR_RX_VBUS_CENTER_VAL_LSB)) << LDR_RX_VBUS_CENTER_VAL_OFFSET) & LDR_RX_VBUS_CENTER_VAL;
            int regHys = (int(round(hys / LDR_RX_VHYS_VAL_LSB)) << LDR_RX_VHYS_VAL_OFFSET) & LDR_RX_VHYS_VAL;

            VERBOSE(DIGITAL.SetVol(pins, v, hys));
            VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVol(pins), 1e-3));
            VERBOSE_CHECK(checkClose(pins, hys, DIGITAL.GetVolHysteresis(pins), 1e-3));

            CHECK_REGISTER(pins, LDR_RX_VBUS_CENTER, LDR_RX_VBUS_CENTER_VAL, LDR_RX_VBUS_CENTER_VAL_OFFSET, regV);
            CHECK_REGISTER(pins, LDR_RX_VHYS, LDR_RX_VHYS_VAL, LDR_RX_VHYS_VAL_OFFSET, regHys);
        }
    }
    RunTime.SetActiveSites(ActiveSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// LinPath
#if LinPathTest
TEST(LinPath)
{
    PrintTestName();

    PinML pins  = "P00+P01+P02+P03+P04+P05+P06+P07";
    int allSubSystems = 0x55555555;

//    VERBOSE(DIGITAL.Initialize(pins));
    DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
    DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT);
    Sites savedSites = ActiveSites;
//    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    vector<pair<double, double>> loads = { { 500, 1e-9 }, { 500, 10e-9 }, { 1000, 1e-9 }, { 1000, 10e-9 } };

    ////////////////////////////////////////////////////////////////////////////
    // SetRlv, GetRlv  - disconnected
    if (1)
    {
        for (vector<pair<double, double>>::const_iterator it = loads.begin(); it != loads.end(); ++it)
        {
            double R = it->first;

            VERBOSE(DIGITAL.SetRlv(pins, R));
            VERBOSE_CHECK(checkClose(pins, R, DIGITAL.GetRlv(pins), 1e-16));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // SetRlv, GetClv   - disconnected
    if (1)
    {
        for (vector<pair<double, double>>::const_iterator it = loads.begin(); it != loads.end(); ++it)
        {
            double C = it->second;

            VERBOSE(DIGITAL.SetClv(pins, C));
            VERBOSE_CHECK(checkClose(pins, C, DIGITAL.GetClv(pins), 1e-16));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // SetRlv, GetClv   - connected
    if (1)
    {
        for (vector<pair<double, double>>::const_iterator it = loads.begin(); it != loads.end(); ++it)
        {
            double R = it->first;
            double C = it->second;

            VERBOSE(DIGITAL.SetRlv(pins, R));
            VERBOSE(DIGITAL.SetClv(pins, C));
            VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
            VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
            VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
            VERBOSE(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));


            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_LIN);
                if (R == 500) CHECK_REGISTER(pins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_RLOAD, SW_LIN_RCLOAD_LIN_RLOAD_OFFSET, 0);
                if (R == 1000) CHECK_REGISTER(pins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_RLOAD, SW_LIN_RCLOAD_LIN_RLOAD_OFFSET, 1);
                if (C == 1e-9) CHECK_REGISTER(pins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_CLOAD, SW_LIN_RCLOAD_LIN_CLOAD_OFFSET, 0);
                if (C == 10e-9) CHECK_REGISTER(pins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_CLOAD, SW_LIN_RCLOAD_LIN_CLOAD_OFFSET, 1);

            }
            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM);

                if (R == 500) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM_500, 0, DBG_CHSW_STATE_HV_TERM_500);
                if (R == 1000) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM_500, 0, 0);
                if (C == 1e-9) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM_10NF, 0, 0);
                if (C == 10e-9) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM_10NF, 0, DBG_CHSW_STATE_HV_TERM_10NF);
            }

            for (vector<pair<double, double>>::const_iterator it = loads.begin(); it != loads.end(); ++it)
            {
                double R = it->first;
                double C = it->second;

                VERBOSE(DIGITAL.SetRlv(pins, R));
                VERBOSE(DIGITAL.SetClv(pins, C));

                VERBOSE_CHECK(checkClose(pins, R, DIGITAL.GetRlv(pins), 1e-16));
                VERBOSE_CHECK(checkClose(pins, C, DIGITAL.GetClv(pins), 1e-16));

                dprintf("   R = %12.4e; C = %12.4e\n", R, C);

                if (CHECK_SW_DUT_CONNECT)
                {
                    CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_LIN);

                    if (R == 500) CHECK_REGISTER(pins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_RLOAD, SW_LIN_RCLOAD_LIN_RLOAD_OFFSET, 0);
                    if (R == 1000) CHECK_REGISTER(pins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_RLOAD, SW_LIN_RCLOAD_LIN_RLOAD_OFFSET, 1);
                    if (C == 1e-9) CHECK_REGISTER(pins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_CLOAD, SW_LIN_RCLOAD_LIN_CLOAD_OFFSET, 0);
                    if (C == 10e-9) CHECK_REGISTER(pins, SW_LIN_RCLOAD, SW_LIN_RCLOAD_LIN_CLOAD, SW_LIN_RCLOAD_LIN_CLOAD_OFFSET, 1);

                }
                if (CHECK_DBG_CHSW_STATE)
                {
                    CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM);

                    if (R == 500) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM_500, 0, DBG_CHSW_STATE_HV_TERM_500);
                    if (R == 1000) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM_500, 0, 0);
                    if (C == 1e-9) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM_10NF, 0, 0);
                    if (C == 10e-9) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM_10NF, 0, DBG_CHSW_STATE_HV_TERM_10NF);
                }

                BREAKPOINT("AfterTest", 1);
            }

            VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
            VERBOSE(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));

            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, 0);
            }

            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, 0);
            }

            BREAKPOINT("AfterTest", 1);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // SetDriveMode, GetDriveMode   - diconnected, connected
    if (1)
    {
        vector<DIGITAL_DRV_MODE> driveModes = { DIGITAL_DRV_MODE_LOW, DIGITAL_DRV_MODE_HIGH, DIGITAL_DRV_MODE_OFF, DIGITAL_DRV_MODE_ON };

        for (vector<DIGITAL_DRV_MODE>::const_iterator it = driveModes.begin(); it != driveModes.end(); ++it)
        {
            DIGITAL_DRV_MODE driveMode = *it;

            double R = 1000;
            double C = 1e-9;

            VERBOSE(DIGITAL.SetRlv(pins, R));
            VERBOSE(DIGITAL.SetClv(pins, C));
            VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
            VERBOSE(DIGITAL.SetDriveMode(pins, driveMode));
            VERBOSE(checkEqual(pins, driveMode, DIGITAL.GetDriveMode(pins)));
            VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            switch (driveMode)
            {
                case DIGITAL_DRV_MODE_LOW:
                    CHECK_REGISTER(pins, LDR_DRIVE_CSR, LDR_DRIVE_CSR_DRIVE_MODE, LDR_DRIVE_CSR_DRIVE_MODE_OFFSET, 3);
                    if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM ,  DBG_CHSW_STATE_HV_TERM_OFFSET , 1);

                    break;
                case DIGITAL_DRV_MODE_HIGH:
                    CHECK_REGISTER(pins, LDR_DRIVE_CSR, LDR_DRIVE_CSR_DRIVE_MODE, LDR_DRIVE_CSR_DRIVE_MODE_OFFSET, 2);
                    if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM ,  DBG_CHSW_STATE_HV_TERM_OFFSET , 1);
                    break;
                case DIGITAL_DRV_MODE_OFF:
                    CHECK_REGISTER(pins, LDR_DRIVE_CSR, LDR_DRIVE_CSR_DRIVE_MODE, LDR_DRIVE_CSR_DRIVE_MODE_OFFSET, 0);
                    if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM ,  DBG_CHSW_STATE_HV_TERM_OFFSET , 0);
                    break;
                case DIGITAL_DRV_MODE_ON:
                    CHECK_REGISTER(pins, LDR_DRIVE_CSR, LDR_DRIVE_CSR_DRIVE_MODE, LDR_DRIVE_CSR_DRIVE_MODE_OFFSET, 1);
                    if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM ,  DBG_CHSW_STATE_HV_TERM_OFFSET , 1);
                    break;
            }
            BREAKPOINT("AfterTest", 1);

            for (vector<DIGITAL_DRV_MODE>::const_iterator it = driveModes.begin(); it != driveModes.end(); ++it)
            {
                DIGITAL_DRV_MODE driveMode = *it;
                VERBOSE(DIGITAL.SetDriveMode(pins, driveMode));
                VERBOSE(checkEqual(pins, driveMode, DIGITAL.GetDriveMode(pins)));

                switch (driveMode)
                {
                    case DIGITAL_DRV_MODE_LOW:
                        CHECK_REGISTER(pins, LDR_DRIVE_CSR, LDR_DRIVE_CSR_DRIVE_MODE, LDR_DRIVE_CSR_DRIVE_MODE_OFFSET, 3);
                        if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM ,  DBG_CHSW_STATE_HV_TERM_OFFSET , 1);
                        break;
                    case DIGITAL_DRV_MODE_HIGH:
                        CHECK_REGISTER(pins, LDR_DRIVE_CSR, LDR_DRIVE_CSR_DRIVE_MODE, LDR_DRIVE_CSR_DRIVE_MODE_OFFSET, 2);
                        if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM ,  DBG_CHSW_STATE_HV_TERM_OFFSET , 1);
                        break;
                    case DIGITAL_DRV_MODE_OFF:
                        CHECK_REGISTER(pins, LDR_DRIVE_CSR, LDR_DRIVE_CSR_DRIVE_MODE, LDR_DRIVE_CSR_DRIVE_MODE_OFFSET, 0);
                        if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM ,  DBG_CHSW_STATE_HV_TERM_OFFSET , 0);
                        break;
                    case DIGITAL_DRV_MODE_ON:
                        CHECK_REGISTER(pins, LDR_DRIVE_CSR, LDR_DRIVE_CSR_DRIVE_MODE, LDR_DRIVE_CSR_DRIVE_MODE_OFFSET, 1);
                        if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM ,  DBG_CHSW_STATE_HV_TERM_OFFSET , 1);
                        break;
                }
            }

            VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
            if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_HV_TERM ,  DBG_CHSW_STATE_HV_TERM_OFFSET , 0);

            BREAKPOINT("AfterTest", 1);
        }
    }
    RunTime.SetActiveSites(ActiveSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// CanPath

#if CanPathTest
TEST(CanPath)
{
    PrintTestName();

    int allSubSystems = 0x55555555;

    PinML pinM = "P00";
    PinML pinML = "P00+P01";
    pinM = pinML;
//    VERBOSE(DIGITAL.Initialize(pinML));

    DIGITAL.Disconnect(pinML, DIGITAL_LIN_DCL_TO_DUT);
    DIGITAL.Disconnect(pinML, DIGITAL_CAN_DCL_TO_DUT);
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // SetLoadMode , GetLoadMode, SetRlv, GetRlv - disconnected
    if (1)
    {
        vector<pair<double, double>> loads = { { 45, 100e-12 }, { 60, 100e-12 } };
        vector<DIGITAL_LOAD_MODE> loadModes = { DIGITAL_LD_MODE_OFF, DIGITAL_LD_MODE_RLOAD, DIGITAL_LD_MODE_CLOAD, DIGITAL_LD_MODE_RCLOAD };

        for (vector<DIGITAL_LOAD_MODE>::const_iterator it = loadModes.begin(); it != loadModes.end(); ++it)
        {
            DIGITAL_LOAD_MODE loadMode = *it;
            VERBOSE(DIGITAL.SetLoadMode(pinM, loadMode));
            VERBOSE(checkEqual(pinM, loadMode, DIGITAL.GetLoadMode(pinM)));
            for (vector<pair<double, double>>::const_iterator it = loads.begin(); it != loads.end(); ++it)
            {
                double R = it->first;
                double C = it->second;

                VERBOSE(DIGITAL.SetRlv(pinM, R));
                VERBOSE(DIGITAL.SetClv(pinM, C));

                VERBOSE_CHECK(checkClose(pinM, R, DIGITAL.GetRlv(pinM), 1e-16));
                VERBOSE_CHECK(checkClose(pinM, C, DIGITAL.GetClv(pinM), 1e-16));
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // SetLoadMode , GetLoadMode, SetRlv, GetRlv - connected
    if (1)
    {
        vector<pair<double, double>> loads = { { 45, 100e-12 }, { 60, 100e-12 } };
        vector<DIGITAL_LOAD_MODE> loadModes = { DIGITAL_LD_MODE_OFF, DIGITAL_LD_MODE_RLOAD, DIGITAL_LD_MODE_CLOAD, DIGITAL_LD_MODE_RCLOAD, DIGITAL_LD_MODE_RLOAD, DIGITAL_LD_MODE_CLOAD, DIGITAL_LD_MODE_OFF, DIGITAL_LD_MODE_RCLOAD };

        for (vector<pair<double, double>>::const_iterator it = loads.begin(); it != loads.end(); ++it)
        {
            double R = it->first;
            double C = it->second;

            VERBOSE(DIGITAL.SetRlv(pinML, R));
            VERBOSE(DIGITAL.SetClv(pinML, C));
            VERBOSE(DIGITAL.SetLoadMode(pinML, DIGITAL_LD_MODE_OFF));
            VERBOSE(DIGITAL.Connect(pinML, DIGITAL_CAN_DCL_TO_DUT));
            VERBOSE(checkEqual(pinML, CONNECT_ON, DIGITAL.GetConnectState(pinML, DIGITAL_CAN_DCL_TO_DUT)));

            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(pinML, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);
            }
            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_DIG | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_K_DC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, DBG_CHSW_STATE_K_AC);
            }

            for (vector<pair<double, double>>::const_iterator it = loads.begin(); it != loads.end(); ++it)
            {
                double R = it->first;
                double C = it->second;

                VERBOSE(DIGITAL.SetRlv(pinML, R));
                VERBOSE(DIGITAL.SetClv(pinML, C));

                VERBOSE_CHECK(checkClose(pinML, R, DIGITAL.GetRlv(pinML), 1e-16));
                VERBOSE_CHECK(checkClose(pinML, C, DIGITAL.GetClv(pinML), 1e-16));

                for (vector<DIGITAL_LOAD_MODE>::const_iterator it = loadModes.begin(); it != loadModes.end(); ++it)
                {
                    DIGITAL_LOAD_MODE loadMode = *it;
                    VERBOSE(DIGITAL.SetLoadMode(pinML, loadMode));
                    VERBOSE(checkEqual(pinML, loadMode, DIGITAL.GetLoadMode(pinML)));

                    switch (loadMode)
                    {
                        case DIGITAL_LD_MODE_OFF:
                            dprintf("   %-24s\n", "DIGITAL_LD_MODE_OFF");
                            if (CHECK_SW_DUT_CONNECT)
                            {
                                CHECK_REGISTER(pinML, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);

                                CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 0);
                                CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 0);

                            }
                            if (CHECK_DBG_CHSW_STATE)
                            {
                                CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF | DBG_CHSW_STATE_100C_DIFF, 0, 0);
                                CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_100C_DIFF, 0, 0);
                            }

                            BREAKPOINT("AfterTest", 1);
                            break;

                        case DIGITAL_LD_MODE_RLOAD:
                            dprintf("   %-24s   R = %12.4e\n", "DIGITAL_LD_MODE_RLOAD", R);

                            if (CHECK_SW_DUT_CONNECT)
                            {
                                CHECK_REGISTER(pinML, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);

                                if (R == 45) CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 1);
                                if (R == 60) CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 2);
                               CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 0);
                            }

                            if (CHECK_DBG_CHSW_STATE)
                            {
                                if (R == 45) CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF, 0, DBG_CHSW_STATE_60R_DIFF | DBG_CHSW_STATE_180R_DIFF);
                                if (R == 60) CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF, 0, DBG_CHSW_STATE_60R_DIFF);
                                CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_100C_DIFF, 0, 0);
                            }


                            BREAKPOINT("AfterTest", 1);
                            break;

                        case DIGITAL_LD_MODE_CLOAD:
                            dprintf("   %-24s   C = %12.4e\n", "DIGITAL_LD_MODE_CLOAD", C);

                            if (CHECK_SW_DUT_CONNECT)
                            {
                                CHECK_REGISTER(pinML, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);

                                CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 0);
                                CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1);
                            }

                            if (CHECK_DBG_CHSW_STATE)
                            {
                                CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF, 0, 0);
                                CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_100C_DIFF, 0, DBG_CHSW_STATE_100C_DIFF);
                            }

                            BREAKPOINT("AfterTest", 1);
                            break;

                        case DIGITAL_LD_MODE_RCLOAD:
                            dprintf("   %-24s   R = %12.4e; C = %12.4e\n", "DIGITAL_LD_MODE_RCLOAD", R, C);

                            if (CHECK_SW_DUT_CONNECT)
                            {
                                CHECK_REGISTER(pinML, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);

                                if (R == 45) CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 1);
                                if (R == 60) CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 2);
                                CHECK_REGISTER(pinML, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1);
                            }

                            if (CHECK_DBG_CHSW_STATE)
                            {
                                if (R == 45) CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF, 0, DBG_CHSW_STATE_60R_DIFF | DBG_CHSW_STATE_180R_DIFF);
                                if (R == 60) CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF, 0, DBG_CHSW_STATE_60R_DIFF);
                                CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_100C_DIFF, 0, DBG_CHSW_STATE_100C_DIFF);
                            }

                            BREAKPOINT("AfterTest", 1);
                            break;
                    }
                }
            }

            VERBOSE(DIGITAL.Disconnect(pinML, DIGITAL_CAN_DCL_TO_DUT));
            VERBOSE(checkEqual(pinML, CONNECT_OFF, DIGITAL.GetConnectState(pinML, DIGITAL_CAN_DCL_TO_DUT)));

            if (CHECK_SW_DUT_CONNECT)
            {
                CHECK_REGISTER(pinML, SW_DUT_CONNECT, allSubSystems, 0x0, 0);
            }

            if (CHECK_DBG_CHSW_STATE)
            {
                CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_LDR | DBG_CHSW_STATE_K_AC | DBG_CHSW_STATE_WFMS | DBG_CHSW_STATE_HV_TERM, 0, 0);
                CHECK_REGISTER(pinML, DBG_CHSW_STATE, DBG_CHSW_STATE_180R_DIFF | DBG_CHSW_STATE_60R_DIFF | DBG_CHSW_STATE_100C_DIFF, 0, 0);
            }
        }
    }

    RunTime.SetActiveSites(ActiveSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Negative test
#if UnsupportedApiTest

TEST(UnsupportedApi)
{
    PinM pinM = "P00";
    PinML pinML = "P00+P01";
    int numPins = pinML.GetNumPins();

    FloatS floatS;
    FloatM floatM;
    FloatM1D floatM1D(numPins,0);
    TMResultM tmResultM;
    StringS stringS;
    UnsignedM unsignedM;
    UnsignedM1D unsignedM1D;
    FloatM2D floatM2D;
    FloatS1D floatS1D;
    IntS intS;
    IntS1D intS1D;
    UnsignedS unsignedS;
    UnsignedS1D unsignedS1D;

    DigitalCmpModeM digitalCmpModeM;
    DigitalCmpStateM digitalCmpStateM;
    DigitalCmpStateM1D digitalCmpStateM1D(numPins,DIGITAL_CMP_STATE_LOW);
    DigitalDrvStateM digitalDrvStateM;
    DigitalDrvStateM1D digitalDrvStateM1D(numPins,DIGITAL_DRV_STATE_OFF);

    PrintTestName();

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    //DiGITAL Connections
    if (1)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    //DiGITAL Levels
    if (1)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL.Modes
    if (1)
    {
        NEGATIVE(DIGITAL.SetCompareMode(pinM, digitalCmpModeM));
    }
    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL.States
    if (1)
    {
        NEGATIVE(DIGITAL.ReadCompareState(pinM, digitalCmpStateM, digitalCmpStateM));
        NEGATIVE(DIGITAL.SetDriveState(pinM, digitalDrvStateM));
        NEGATIVE(DIGITAL.TestCompareState(pinM, digitalCmpStateM, tmResultM));
        NEGATIVE(DIGITAL.TestCompareStateSequential (pinML, digitalDrvStateM1D, digitalCmpStateM1D, floatM1D, tmResultM));
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
    }

    RunTime.SetActiveSites(ActiveSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Negative test
#if InvalidParametersTest

TEST(InvalidParameters)
{
    if (isEUT())
    {
        PrintTestName();

        PinM pinM = "P00";
        PinML pins = "P00+P01+P02+P03+P04+P05+P06+P07";
        int numPins = pins.GetNumPins();
        StringS stringS;

        Sites savedSites = ActiveSites;
        RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

        ////////////////////////////////////////////////////////////////////////////
        // DIGITAL.Levels
        if (1)
        {
            FloatM1D nonScalarInvalidVoltage = makeM1D<FloatM1D, double>(numPins, (vector<double> ) { 30, 40, -2 });
            FloatM1D nonScalarInvalidLoad = makeM1D<FloatM1D, double>(numPins, (vector<double> ) { 30, 40, -2 });
            FloatM1D nonScalarValidVoltage = makeM1D<FloatM1D, double>(numPins, (vector<double> ) { 4, 3, 3.5 });
            ////////////////////////////////////////////////////////////////////////
            NEGATIVE(DIGITAL.SetVch(pins, 14));
            NEGATIVE(DIGITAL.SetVch(pins, nonScalarValidVoltage));

            NEGATIVE(DIGITAL.SetVil(pins, -1));
            NEGATIVE(DIGITAL.SetVil(pins, 29));
            // Non scalar version
            NEGATIVE(DIGITAL.SetVil(pins, nonScalarInvalidVoltage));

            NEGATIVE(DIGITAL.SetVih(pins, -1));
            NEGATIVE(DIGITAL.SetVih(pins, 29));
            NEGATIVE(DIGITAL.SetVih(pins, nonScalarInvalidVoltage));
            NEGATIVE(DIGITAL.SetVihVil(pins, 10, 11));
            NEGATIVE(DIGITAL.SetVihVil(pins, nonScalarInvalidVoltage, nonScalarInvalidVoltage));

            NEGATIVE(DIGITAL.SetVol(pins, -1));
            NEGATIVE(DIGITAL.SetVol(pins, -29));
            NEGATIVE(DIGITAL.SetVol(pins, nonScalarInvalidVoltage));

            NEGATIVE(DIGITAL.SetVol(pins, 1, -1));
            NEGATIVE(DIGITAL.SetVol(pins, 1, 29));
            NEGATIVE(DIGITAL.SetVol(pins, 1, 3));
            NEGATIVE(DIGITAL.SetVol(pins, 27, 3));
            NEGATIVE(DIGITAL.SetVol(pins, nonScalarInvalidVoltage, nonScalarInvalidVoltage));

            NEGATIVE(DIGITAL.SetRlv(pins, 0));
            NEGATIVE(DIGITAL.SetRlv(pins, nonScalarInvalidLoad));
            NEGATIVE(DIGITAL.SetClv(pins, 0));
            NEGATIVE(DIGITAL.SetClv(pins, nonScalarInvalidLoad));
        }

        ////////////////////////////////////////////////////////////////////////////
        // DIGITAL.Connect
        if (1)
        {
            ////////////////////////////////////////////////////////////////////////
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT));
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_ABUS_TO_DUT));
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_ALL_PATHS));
            NEGATIVE(DIGITAL.Connect(pins, (DIGITAL_CONNECT_PATH ) 100));

            ////////////////////////////////////////////////////////////////////////
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT));
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_ABUS_TO_DUT));
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_ALL_PATHS));
            NEGATIVE(DIGITAL.Connect(pins, (DIGITAL_CONNECT_PATH ) 100));

            ////////////////////////////////////////////////////////////////////////
            // Invalid Rlv for DIGITAL_LIN_DCL_TO_DUT
            DIGITAL.SetClv(pins, 1e-9);
            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
            DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);

            DIGITAL.SetRlv(pins, 45);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
            DIGITAL.SetRlv(pins, 60);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            ////////////////////////////////////////////////////////////////////////
            // Invalid Clv for DIGITAL_LIN_DCL_TO_DUT
            DIGITAL.SetRlv(pins, 1000);
            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
            DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);

            DIGITAL.SetClv(pins, 100e-12);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            ////////////////////////////////////////////////////////////////////////
            // Invalid LoadMode for DIGITAL_LIN_DCL_TO_DUT
            DIGITAL.SetRlv(pins, 1000);
            DIGITAL.SetClv(pins, 1e-9);
            DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);

            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_CLOAD);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            ////////////////////////////////////////////////////////////////////////
            // Invalid Rlv for DIGITAL_CAN_DCL_TO_DUT
            DIGITAL.SetClv(pins, 100e-12);
            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
            DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);

            DIGITAL.SetRlv(pins, 500);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
            DIGITAL.SetRlv(pins, 1000);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));

            ////////////////////////////////////////////////////////////////////////
            // Invalid Clv for DIGITAL_CAN_DCL_TO_DUT
            DIGITAL.SetRlv(pins, 45);
            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
            DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);

            DIGITAL.SetClv(pins, 1e-9);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
            DIGITAL.SetClv(pins, 10e-9);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));

            ////////////////////////////////////////////////////////////////////////
            // Invalid DriveMode for DIGITAL_CAN_DCL_TO_DUT
            DIGITAL.SetRlv(pins, 45);
            DIGITAL.SetClv(pins, 100e-12);
            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
            DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));

            ////////////////////////////////////////////////////////////////////////
            // already connected
            DIGITAL.SetRlv(pins, 500);
            DIGITAL.SetClv(pins, 1e-9);
            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
            DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);
            DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
            NEGATIVE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
            DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
        }

        ////////////////////////////////////////////////////////////////////////////
        // DIGITAL.Modes
        if (1)
        {

            NEGATIVE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN));
            NEGATIVE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_ACTIVE_LOAD));
            NEGATIVE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT));
            NEGATIVE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_HVTT));

            NEGATIVE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN));
            NEGATIVE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_ACTIVE_LOAD));
            NEGATIVE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT));
            NEGATIVE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_HVTT));

            ////////////////////////////////////////////////////////////////////////
            // Invalid Rlv, Clv, LoadMode when DIGITAL_LIN_DCL_TO_DUT connected
            DIGITAL.SetRlv(pins, 1000);
            DIGITAL.SetClv(pins, 1e-9);
            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
            DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);
            DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);

            NEGATIVE(DIGITAL.SetRlv(pins, 45));
            NEGATIVE(DIGITAL.SetRlv(pins, 60));
            // Non scalar version
            NEGATIVE(DIGITAL.SetRlv(pins, makeM1D<FloatM1D, double>(numPins, (vector<double> ) { 1.0, 2.0, 3.0 })));

            NEGATIVE(DIGITAL.SetClv(pins, 100e-12));
            // Non scalar version
            NEGATIVE(DIGITAL.SetClv(pins, makeM1D<FloatM1D, double>(numPins, (vector<double> ) { 1.0, 2.0, 3.0 })));

            NEGATIVE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF));
            NEGATIVE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD));
            NEGATIVE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_CLOAD));
            // Non scalar version
            NEGATIVE(DIGITAL.SetLoadMode(pins, makeM1D<DigitalLoadModeM1D, DIGITAL_LOAD_MODE>(numPins, (vector<DIGITAL_LOAD_MODE> ) { DIGITAL_LD_MODE_OFF, DIGITAL_LD_MODE_RLOAD, DIGITAL_LD_MODE_CLOAD, DIGITAL_LD_MODE_RCLOAD })));

            DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);

            ////////////////////////////////////////////////////////////////////////
            // Invalid Rlv, Clv, DriveMode when DIGITAL_CAN_DCL_TO_DUT connected
            DIGITAL.SetRlv(pins, 45);
            DIGITAL.SetClv(pins, 100e-12);
            DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
            DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);
            DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT);

            NEGATIVE(DIGITAL.SetRlv(pins, 500));
            NEGATIVE(DIGITAL.SetRlv(pins, 1000));
            // Non scalar version
            NEGATIVE(DIGITAL.SetRlv(pins, makeM1D<FloatM1D, double>(numPins, (vector<double> ) { 1.0, 2.0, 3.0 })));

            NEGATIVE(DIGITAL.SetClv(pins, 1e-9));
            NEGATIVE(DIGITAL.SetClv(pins, 10e-9));
            // Non scalar version
            NEGATIVE(DIGITAL.SetClv(pins, makeM1D<FloatM1D, double>(numPins, (vector<double> ) { 1.0, 2.0, 3.0 })));

            NEGATIVE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF));
            NEGATIVE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH));
            NEGATIVE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW));
            // Non scalar version
            NEGATIVE(DIGITAL.SetDriveMode(pins, makeM1D<DigitalDrvModeM1D, DIGITAL_DRV_MODE>(numPins, (vector<DIGITAL_DRV_MODE> ) { DIGITAL_DRV_MODE_OFF, DIGITAL_DRV_MODE_HIGH, DIGITAL_DRV_MODE_LOW })));

            DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT);
        }

        RunTime.SetActiveSites(ActiveSites);
    }
}
#endif

#if NoOpTest
TEST(NoOp)
{
    PrintTestName();

    PinM pinM = "P00";
    PinML pinML = "P00+P01";
    int numPins = pinML.GetNumPins();

    FloatS floatS;
    FloatM floatM;
    FloatM1D floatM1D(numPins,0);
    TMResultM tmResultM;
    StringS stringS;
    UnsignedM unsignedM;
    UnsignedM1D unsignedM1D;
    FloatM2D floatM2D;
    FloatS1D floatS1D;
    IntS intS;
    IntS1D intS1D;
    UnsignedS unsignedS;
    UnsignedS1D unsignedS1D;

    DigitalCmpModeM digitalCmpModeM;
    DigitalCmpStateM digitalCmpStateM;
    DigitalCmpStateM1D digitalCmpStateM1D(numPins,DIGITAL_CMP_STATE_LOW);
    DigitalDrvStateM digitalDrvStateM;
    DigitalDrvStateM1D digitalDrvStateM1D(numPins,DIGITAL_DRV_STATE_OFF);

    ////////////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        floatM = 0;

        ////////////////////////////////////////////////////////////////////////////
        // DIGITAL.Levels
        VERBOSE(DIGITAL.SetIoh(pinM, floatM));
        VERBOSE(DIGITAL.SetIoh(pinM, floatM, floatM));

        VERBOSE(DIGITAL.SetIohIol(pinM, floatM, floatM, floatM));

        VERBOSE(DIGITAL.SetIol(pinM, floatM));
        VERBOSE(DIGITAL.SetIol(pinM, floatM, floatM));

        VERBOSE(DIGITAL.SetVch(pinM, floatM));
        VERBOSE(DIGITAL.SetVchVcl(pinM, floatM, floatM));
        VERBOSE(DIGITAL.SetVcl(pinM, floatM));

        VERBOSE(DIGITAL.SetVoh(pinM, floatM));
        VERBOSE(DIGITAL.SetVohVol(pinM, floatM,floatM));

        VERBOSE(DIGITAL.SetVref(pinM, floatM));

        VERBOSE_CHECK(FloatM(UTL_VOID_VALUE) == DIGITAL.GetIoh(pinM));
        VERBOSE_CHECK(FloatM(UTL_VOID_VALUE) == DIGITAL.GetIohRange(pinM));
        VERBOSE_CHECK(FloatM(UTL_VOID_VALUE) == DIGITAL.GetIol(pinM));
        VERBOSE_CHECK(FloatM(UTL_VOID_VALUE) == DIGITAL.GetIolRange(pinM));
        VERBOSE_CHECK_CLOSE((PinML )pinM, -2.0, DIGITAL.GetVcl((PinML )pinM), 1e-12);
        VERBOSE_CHECK(FloatM(UTL_VOID_VALUE) == DIGITAL.GetVref(pinM));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL.Modes
    if (1)
    {
        VERBOSE(DIGITAL.SetInstrumentMode(pinM, ""));
        VERBOSE(DIGITAL.GetCompareMode(pinM));
        VERBOSE(DIGITAL.GetInstrumentMode(pinM, ""));
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL.States
    if (1)
    {
        VERBOSE(DIGITAL.GetDriveState(pinM));
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if MiscellaneousTest
TEST(Miscellaneous)
{
    PrintTestName();

    PinM pin0 = "P00";
    PinM pin1 = "P01";
    PinM pin2 = "P02";
    PinM pin3 = "P03";
    PinML pins = pin0 + pin1 + pin2 + pin3;
    int numPins = pins.GetNumPins();

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(LoadedSites);

    vector<double> rLoads = { 45, 60, 500, 1000 };
    vector<double> cLoads = { 100e-12, 1e-9, 10e-9 };
    vector<DIGITAL_LOAD_MODE> loadModes = { DIGITAL_LD_MODE_OFF, DIGITAL_LD_MODE_RLOAD, DIGITAL_LD_MODE_CLOAD, DIGITAL_LD_MODE_RCLOAD };
    vector<DIGITAL_DRV_MODE> driveModes = { DIGITAL_DRV_MODE_LOW, DIGITAL_DRV_MODE_HIGH, DIGITAL_DRV_MODE_OFF, DIGITAL_DRV_MODE_ON };
    vector<double> levels = { 0, 1, 2, 3, 4, 5 };

    FloatM1D R = makeM1D<FloatM1D, double>(numPins, rLoads);
    FloatM1D C = makeM1D<FloatM1D, double>(numPins, cLoads);
    FloatM1D v = makeM1D<FloatM1D, double>(numPins, levels);
    DigitalLoadModeM1D loadMode = makeM1D<DigitalLoadModeM1D, DIGITAL_LOAD_MODE>(numPins, loadModes);
    DigitalDrvModeM1D driveMode = makeM1D<DigitalDrvModeM1D, DIGITAL_DRV_MODE>(numPins, driveModes);

    VERBOSE(DIGITAL.SetRlv(pins, R));
    VERBOSE_CHECK(checkClose(pins, R, DIGITAL.GetRlv(pins), 1e-16));
    VERBOSE(DIGITAL.SetClv(pins, C));
    VERBOSE_CHECK(checkClose(pins, C, DIGITAL.GetClv(pins), 1e-16));

    VERBOSE(DIGITAL.SetLoadMode(pins, loadMode));
    VERBOSE_CHECK(checkEqual(pins, loadMode, DIGITAL.GetLoadMode(pins)));
    VERBOSE(DIGITAL.SetDriveMode(pins, driveMode));
    VERBOSE_CHECK(checkEqual(pins, driveMode, DIGITAL.GetDriveMode(pins)));

    VERBOSE(DIGITAL.SetVih(pins, v));
    VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVih(pins), 1e-3));

    VERBOSE(DIGITAL.SetVil(pins, v));
    VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVil(pins), 1e-3));

    VERBOSE(DIGITAL.SetVol(pins, v, v));
    VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVol(pins), 1e-3));
    VERBOSE_CHECK(checkClose(pins, v, DIGITAL.GetVolHysteresis(pins), 1e-3));

    ////////////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {

    }


    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if EventsTest
TEST (Events)
{
    PrintTestName();

    PinM pin0 = "P00";
    PinM pin1 = "P01";
    PinM pin2 = "P02";
    PinM pin3 = "P03";
    PinML pins = pin0 + pin1 + pin2 + pin3;

//    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (UTL_DRIVER_EVENT_PRE_FIXTURE_CAL);
//    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (UTL_DRIVER_EVENT_POST_FIXTURE_CAL);
//    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (UTL_DRIVER_EVENT_PROGRAM_PINMAP);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
}

#endif

TEST(PosTestBusSequence)
{  
    PrintTestName();

    PinML pin1 = "P00";
    PinML pin2 = "P05";
    PinML pin3 = "P02";
    PinML pin4 = "P07";

    PinML allPins = pin1 + pin2 + pin3 + pin4;
    PinML pins1 = pin1 + pin3;
    PinML pins2 = allPins - pins1;

    CHECK(pins1.Valid());
    CHECK(pins2.Valid());

    ///////////////////////////////////////////////////////////////////////////
    // Initialize from DIGITAL_CAN_DCL_TO_DUT path
    {
        double Vil = 1;
        double Vih = 4;
        double Vol = 2;
        double Voh = 3;
        double VolHyst = 1;
        // Test the following DIGITAL APIs to ensure they should not produce a run time fault as they are supported in Sequences
        SEQ.BeginRecording ("PosTest");

        FloatS1D min, max;
        VERBOSE(DIGITAL.GetConstraints(allPins, DIGITAL_CONSTR_VIL, max, min));
        VERBOSE(DIGITAL.GetInvalidFloatValue());
        VERBOSE(DIGITAL.GetInvalidIntegerValue());
         
        VERBOSE(DIGITAL.SetVil(allPins, Vil));
        VERBOSE(DIGITAL.SetVih(allPins, Vih));
        VERBOSE(DIGITAL.SetVihVil(allPins, Vih, Vil));
        VERBOSE(DIGITAL.SetVol(allPins, Vol));
        VERBOSE(DIGITAL.SetVol(allPins, Vol, VolHyst));
        VERBOSE(DIGITAL.SetVoh(allPins, Voh));
        VERBOSE(DIGITAL.SetVohVol(allPins, Vol, Vol));
        VERBOSE(DIGITAL.SetRlv(allPins, 60));
        VERBOSE(DIGITAL.SetClv(allPins, 100e-12));
        VERBOSE(DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_CLOAD));
        VERBOSE(DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(allPins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE(DIGITAL.GetConnectState (allPins, DIGITAL_CAN_DCL_TO_DUT));
 
        VERBOSE(DIGITAL.GetDriveMode(allPins));
        VERBOSE(DIGITAL.GetLoadMode(allPins));
        VERBOSE(DIGITAL.GetVoh (allPins));
        VERBOSE(DIGITAL.GetVol (allPins));
        VERBOSE(DIGITAL.GetVih (allPins));
        VERBOSE(DIGITAL.GetVil (allPins));
        VERBOSE(DIGITAL.GetRlv (allPins));
        VERBOSE(DIGITAL.GetClv (allPins));
        VERBOSE(DIGITAL.GetVohHysteresis (allPins));
        VERBOSE(DIGITAL.GetVolHysteresis (allPins));
        
        VERBOSE(DIGITAL.Disconnect (allPins, DIGITAL_CAN_DCL_TO_DUT));

        SEQ.EndRecording();
    }
    SEQ.DeleteAll();
}

TEST(NegTestBusSequence)
{  
    PrintTestName();

    PinML pin1 = "P00";
    PinML pin2 = "P05";
    PinML pin3 = "P02";
    PinML pin4 = "P07";

    PinML allPins = pin1 + pin2 + pin3 + pin4;

    ///////////////////////////////////////////////////////////////////////////
    // Test the following DIGITAL APIs to ensure they will produce a run time fault as they are not supported in Sequences
    {
        SEQ.BeginRecording ("NegTest");
        NEGATIVE(DIGITAL.Initialize(allPins));
        NEGATIVE(DIGITAL.SetInvalidFloatValue(9999.0));     // Property INVALID_FLOAT
        NEGATIVE(DIGITAL.SetInvalidIntegerValue(-999999));  // Property INVALID_INT
        SEQ.EndRecording();
    }
    SEQ.DeleteAll();
}
