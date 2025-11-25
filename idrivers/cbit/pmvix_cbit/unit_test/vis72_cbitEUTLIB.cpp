/**
 * @file vis72_cbitEUTLIB.cpp
 * @brief Contains the unit tests for the vis72 CBIT driver.
 * @author Peter van Os
 */


#include "UnisonDriver.h"
#include "vis72.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include <stdlib.h>


#define USE_DECORATOR


//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace
{
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // helper to initialize UnsignedM values for two sites
    void initMask(UnsignedM &mask, unsigned const site1Mask, unsigned const site2Mask)
    {
        mask = 0;
        mask[SITE_1] = site1Mask;
        mask[SITE_2] = site2Mask;
    }


    /** @class OutputDecorator
     *  @brief Simple helper to generate entry- and exit debug statements
    */
    class OutputDecorator
    {
    public:
#ifdef USE_DECORATOR
        OutputDecorator(const char* label)
        {
            std::cout << std::endl << "TEST(" << label << ")" << std::endl << "[" << std::endl;
        }
        ~OutputDecorator()
        {
            std::cout << "]" <<std::endl;
        }
#else
        OutputDecorator(const char*) {}
#endif
    private:
        OutputDecorator(){}
    };
}


/** @brief Enable extended validation for a pin/pingroup.*/
TEST(ExtendedValidation)
{
    OutputDecorator decorator("ExtendedValidation");

    const char* pinName = "pinGroupAll1";
    PinML pins(pinName);
    utl_IPinML iPins(UTL_GetInternalPinML(pins));
    LTXC::Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    LTXC::Core::Resource pmvixRsrc(VIS72::CBIT::HARDWARE_TYPENAME_PMVIx);

    pmvixRsrc &= rsrc;
    if (pmvixRsrc.any()) {
        int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(VIS72::CBIT::HARDWARE_TYPENAME_PMVIx);
        CHECK(hwType != UTL_INVALID_HARDWARE_TYPE);

        UTL_AddValidationTypes(pinName, &hwType, 1);

        dvrMgr->GetDriver(VIS72::CBIT::PHYSICAL_DRIVERNAME_PMVIx)->GetPropertyManager()->SetExtendedValidation(true);
    }
}

/** @brief Tests the default values after initialisation.*/
TEST(Defaults)
{
    OutputDecorator decorator("Defaults");

    PinML pins("pinGroupAll1");
    CHECK(pins.Valid());

    // default is bool false or unsigned 0x0 (4 pins in pingroup)
    for (int cnt = 3; --cnt;)
    {
        // get boolean status and read boolean status with sim values
        BoolM1D statusg1(CBIT.GetBooleanStatus(pins));
        CHECK_EQUAL(false, statusg1);


        // get unsigned status and read unsigned status with sim values
        UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
        CHECK_EQUAL(0, statusg2);

        // test again after sot
        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    }
}


/** @brief Tests driver behaviour for properties that are not supported. Expected error messages are defined in the ERR file.*/
TEST(NoOp)
{
    OutputDecorator decorator("NoOp");

    PinML pins("pinGroupAll1");
    CHECK(pins.Valid());

    BoolM1D statusr1;
    CBIT.ReadBooleanStatus(pins, statusr1, UTL_VOID);
    CHECK_EQUAL(false, statusr1);

    UnsignedM statusr2;
    CBIT.ReadUnsignedStatus(pins, statusr2, UTL_VOID);
    CHECK_EQUAL(0, statusr2);
}

/** @brief Tests error handling. Expected error messages are defined in the ERR file.*/
TEST(NegativeTests)
{
    OutputDecorator decorator("NegativeTests");

    PinML pin="pinGroupAll1";

    /** @brief Force an out of range excpetion on SITE_1.*/
    UnsignedML pinsToClose1;
    pinsToClose1[SITE_1] += 4;
    CBIT.Set(pin, pinsToClose1);

    /** @brief Force an out of range excpetion on SITE_2.*/
    UnsignedML pinsToClose2;
    pinsToClose2[SITE_2] += 5;
    pinsToClose2[SITE_2] += 6;
    CBIT.Set(pin, pinsToClose2);
}


/** @brief Tests the Open call.*/
TEST(OpenClose)
{
    OutputDecorator decorator("OpenClose");

    PinML pins("pinGroupAll1");

    // have to test open before close, because of cached defaults
    /** @brief We open all pins and verify the both GetBooleanStatus and GetUnsignedStatus report the opened status.*/
    CBIT.Open(pins);
    BoolM1D statusg1(CBIT.GetBooleanStatus(pins));
    CHECK_EQUAL(false, statusg1);
    UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(0, statusg2);

    /** @brief We close all pins and verify the both GetBooleanStatus and GetUnsignedStatus report the closed status.*/
    CBIT.Close(pins);
    BoolM1D statusg3(CBIT.GetBooleanStatus(pins));
    CHECK_EQUAL(true, statusg3);
    UnsignedM statusg4(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(0xF, statusg4);


    /** @brief We repeat the checks on individual pins.*/
    CBIT.Open(pins);
    for (int idx = 0; idx < pins.GetNumPins(); ++idx)
    {
        PinM pin(pins[idx]);
        CBIT.Close(pin);

        // get boolean status and read boolean status with sim values
        BoolM1D statusb(pins.GetNumPins(), false);
        statusb[SITE_1][idx] = true;
        statusb[SITE_2][idx] = true;

        BoolM1D statusg5(CBIT.GetBooleanStatus(pins));
        CHECK_EQUAL(statusb, statusg5);

        // get unsigned status and read unsigned status with sim values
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

/** @brief Tests the GetUnsignedStatus and GetBooleanStatus calls.*/
TEST(StatusCheck)
{
    OutputDecorator decorator("StatusCheck");

    // test using pinlist
    PinML pins("pinGroupAll1");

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

    // get boolean status and read boolean status with sim values
    BoolM1D statusg1(CBIT.GetBooleanStatus(pins));
    CHECK_EQUAL(boolCheck, statusg1);

    UnsignedM maskCheck;
    initMask(maskCheck, 0xA, 5);
    // get unsigned status and read unsigned status with sim values
    UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(maskCheck, statusg2);

    // test using single pin
    for (int idx = 0; idx < pins.GetNumPins(); ++idx)
    {
        PinM pin(pins[idx]);
        BoolM status(boolCheck[idx]);

        // get boolean status
        BoolM statusg3(CBIT.GetBooleanStatus(pin));
        CHECK_EQUAL(status, statusg3);
    }
}


/** @brief Tests the Set call.*/
TEST(SetCheck)
{
    OutputDecorator decorator("SetCheck");

    // test using UnsignedM
    PinML pins("pinGroupAll1");

    // Set with different values per pin and site
    UnsignedML pinsToClose;
    pinsToClose[SITE_1] += 0; // close pin 0 at site 1
    pinsToClose[SITE_2] += 1; // close pin 1 at site 2
    pinsToClose[SITE_1] += 2; // close pin 2 at site 1
    pinsToClose[SITE_2] += 3; // close pin 3 at site 2

    CBIT.Set(pins, pinsToClose);
    UnsignedM mask;
    initMask(mask, 0xA, 5);
    // get unsigned status and read unsigned status with sim values
    UnsignedM statusg1(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(mask, statusg1);


    // test using reference PinML
    PinML refPins("pin2"); // mask index 2
    refPins += "pin4"; // mask index 0
    CBIT.Set(pins, refPins);
    initMask(mask, 5, 5);
    // get unsigned status and read unsigned status with sim values
    UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(mask, statusg2);


    // test using UnsignedML
    // Set with different values per pin and site
    UnsignedML maskInput(pins.GetNumPins(), 1); // mask index 2
    maskInput[SITE_2] = 2; // mask index 1 for SITE_2
    CBIT.Set(pins, maskInput);
    initMask(mask, 4, 2);
    // get unsigned status and read unsigned status with sim values
    UnsignedM statusg3(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(mask, statusg3);
}


/** @brief Tests the default status values at eot.*/
TEST(DefaultAtEndOfTest)
{
    OutputDecorator decorator("DefaultAtEndOfTest");

    // test using pinlist
    PinML pins("pinGroupAll1");

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD);

    // default is bool false or unsigned 0x0 (4 pins in pingroup)
    // in sim when forcing to read hw value, Phx read hw value = 0 = UTL read 1

    // get boolean status and read boolean status with sim values
    BoolM1D statusg1(CBIT.GetBooleanStatus(pins));
    CHECK_EQUAL(false, statusg1);

    // get unsigned status and read unsigned status with sim values
    UnsignedM statusg2(CBIT.GetUnsignedStatus(pins));
    CHECK_EQUAL(0, statusg2);
}
