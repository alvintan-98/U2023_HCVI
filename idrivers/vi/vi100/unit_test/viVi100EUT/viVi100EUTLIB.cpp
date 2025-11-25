/************************************************************************* \
* (c) Copyright 2022-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viVi100EUTLIB.cpp
//-----------------------------------------------------------------------------

#include "./viVi100EUT.h"
#include "BaseObjSupport.h" // to enable utl_sites in the measure test block - site loop tests
#include "XDB/Phoenix/derived/registers/THCTL.h"

using namespace VI100_VI_EUT;
using namespace LTXC::VI100_SUP_LIB;

// Test blocks that can be disabled
#define TEST_SYSBOARDINFO                   1
#define TEST_HELPER_FUNCTION                0 // this is the unit test block for helper function. need to close when you finished the helper unit test.
#define TEST_DEFAULTS                       1
#define TEST_NO_SUPPORT                     1
#define TEST_NOOP                           1
#define TEST_CONSTRAINTS                    1
#define TEST_PROPERTY_CACHE_READ_WRITE      1
#define TEST_INIT_PROPERTY_CACHE            1
#define TEST_RESET_CACHE                    1
#define TEST_NEGATIVE                       1
#define TEST_NEGATIVE_SEQ_RECORDING         1
#define TEST_GANG_REGISTER                  1
#define TEST_CONNECT                        1
#define TEST_CONNECT_REGISTER               1
#define TEST_RAILS                          1
#define TEST_FORCEV                         1
#define TEST_FORCEI                         1
#define TEST_VCLAMPS                        1
#define TEST_ICLAMPS                        1
#define TEST_SET_CONFIG                     1
#define TEST_CAL_RESISTOR_MAX_VOLTAGE       1
#define TEST_BANDWIDTH_FREQUENCY            1
#define TEST_BANDWIDTHV                     1
#define TEST_FORCECLAMP                     1
#define TEST_FORCE                          1
#define TEST_VCLAMPSRAILS                   1
#define TEST_FORCERAILS                     1
#define TEST_POWER_COMPLIANCE               1
#define TEST_MEASURETRIGGERDELAY            1
#define TEST_FORCECONNECTGATE               1
#define TEST_ALARMS                         1
#define TEST_SPR193005                      1
#define TEST_SPR193447                      1
#define TEST_SPR194776                      1
#define TEST_INITIALIZE                     1 // This test should be the second to last one
#define TEST_NEGATIVE_BAD_ADAPTERBOARD      1 // This test should be the last

//Test blocks for proof of concept. The value of the macros should be zero by default.
#define TEST_POC_SV_TYPED_DCTEST            0
#define TEST_POC_SYS_CONNECTION             0

//------------------------------------------------------------------------------
// Check Adapterboard
//------------------------------------------------------------------------------
TEST(Adapterboard)
{
    PrintTestName();

    // Check if the current active adapterboard is the one needed and set it active if necessary
    const StringS needAdapterboard("AdapterBoard_vi100");
    StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
    const Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard);
    CHECK(desiredAdapterboard.Valid());
    if ( !desiredAdapterboard.Valid() ) {
        VERBOSE_TEXT(std::cout << "Aborting - Can't find valid required Adapterboard " << needAdapterboard << std::endl);
        return;
    }
    if ( activeAdapterboard != needAdapterboard ) {
        SetActiveAdapterboard(needAdapterboard);
        activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
        if ( activeAdapterboard != desiredAdapterboard.GetName() ) {
            VERBOSE_TEXT(std::cout << "Aborting - Failed to activate required Adapterboard " << needAdapterboard << std::endl);
            return;
        }
    }

    // FIXME: InitInstanceMap(); // Do not by-pass this call (calls UTL_DRIVER_EVENT_PROGRAM_PINMAP)

    // FCM_CSR.CAL_BYPASS default is 0, set it to 1, keep the same behavior as HUT,
    // no need to set FCM_CSR.CAL_BYPASS back to 0 after running EUT, because simulator restarts every time.
    LTXC::VI100_SUP_LIB::enableCalBypass();

    // Check the pins of ganging in each quadrant and each spanning quadrants cases
    PinML const& pins(pinMainAB);
    int   const& expectedNumPins(expectedNumPinMainAB[gangFactor - 1]);
    CHECK_EQUAL(expectedNumPins, pins.GetNumPins());
    for (PinMLIter pin = pins.Begin(); !pin.End(); ++pin) {
        CHECK_EQUAL(true, (*pin).ValidPin());
    }

    // utl_IPinML iPins(UTL_GetInternalPinML(test.pinsA));
    // for (utl_IPinMLIter pinIter = iPins.Begin(); !pinIter.End(); ++pinIter) {
    //     CHECK_EQUAL(gangFactor, LTXC::VI100_SUP_LIB::ChannelGangMgr::GetReference().GetGangMultiplier(pinIter->GetTesterBusResourceItem()));
    // }

    CHECK_EQUAL(true, pins.VerifyBasicTypes(PINTYPE_VI_PIN));
}

#if TEST_SYSBOARDINFO
//------------------------------------------------------------------------------
// Test the SYS API's that return information specific to this instrument
//------------------------------------------------------------------------------
TEST(SysBoardInfo)
{
    PrintTestName();

    // SysInfo[] needs to match the unison_config content
    // VI100_16 and VI100_32 instruments
    constexpr SysInfo SysInfoVector[] = {
        {   3, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {   4, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {   5, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {   6, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {   7, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {   8, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {   9, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  10, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  11, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  12, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  13, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  14, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  15, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  16, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  17, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  33, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  34, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  35, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  36, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  37, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  38, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  39, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  40, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  41, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  42, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  43, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  44, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  45, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
        {  46, 979, 1854, 2, 0, UTL_PHX_BOARD_NAME_VI100_32 },
        {  47, 979, 1855, 5, 0, UTL_PHX_BOARD_NAME_VI100_16 },
    };

    subTestHeader("SYS.GetHardwareType");
    for (const auto& tsi : SysInfoVector) {
        BoolS slotValid(false);
        StringS1D Info = SYS.GetHardwareType(tsi.slot, slotValid);
        CHECK_EQUAL(true, slotValid);
        if ( slotValid ) {
            bool found_VI100(false);
            CHECK_EQUAL(1, Info.GetSize());
            for ( RStringS1DIter instr = Info.Begin(); ! instr.End(); ++instr ) {
                if ( isDebug() ) {
                    VERBOSE_TEXT(std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", InstrumentHwType: " << *instr << std::endl);
                }
                if ( *instr == UTL_PHX_HWTYPE_VI100_16 || *instr == UTL_PHX_HWTYPE_VI100_32 )
                    found_VI100 = true;
            }
            CHECK_EQUAL(true, found_VI100);
        }
    }

    std::stringstream ss;
    subTestHeader("SYS.TesterBoardInfo");
    for (const auto& tsi : SysInfoVector) {
        BoolS slotValid(false);
        BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, tsi.slot, slotValid);
        CHECK_EQUAL(true, slotValid);
        if ( slotValid ) {
            if ( isDebug() ) {
                VERBOSE_TEXT(std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << brdInfo.PartName
                                       << " " << std::setw(3) << brdInfo.Prefix << "-" << std::setw(4) << brdInfo.PartNumber
                                       << "-" << std::setw(2) << std::setfill('0') << brdInfo.Variation << " Rev(" << brdInfo.Revision
                                       << "), Serial# : " << std::setw(8) << brdInfo.SerialNumber << ", EEPROM Last Updated : \'" << brdInfo.Date << "\'"
                                       << std::endl);
            }
            CHECK_EQUAL(tsi.partName, brdInfo.PartName);
            CHECK_EQUAL(tsi.prefix, brdInfo.Prefix);
            CHECK_EQUAL(tsi.partNumber, brdInfo.PartNumber);
            CHECK_EQUAL(tsi.variation, brdInfo.Variation);
            // Skip checking of Info.Revision, it isn't available in simulation mode
            ss.str(""); ss.clear();
            ss << tsi.serialNumber;
            CHECK_EQUAL(ss.str().c_str(), brdInfo.SerialNumber);
            // Skip checking of Info.Date, it isn't available in simulation mode
        }
    }
}
#endif

#if TEST_HELPER_FUNCTION
//------------------------------------------------------------------------------
// Test the helper function
    // arrange
    // act
    // check
// Need to close when finished the helper function test
//------------------------------------------------------------------------------
TEST(HelperFunction)
{
    PrintTestName();
    std::stringstream ss;

    PinML setPins;
    FloatM1D actualM1D;
    std::vector<double> expectedVector;

    auto checkValue = [&] (FloatM1D actualValue, std::vector<double> expectValue) {
        bool isPass(true);
        if (isPass) {
            if (actualValue.GetSize() != expectValue.size()) {
                VERBOSE_TEXT(std::cout << "error: Failure in Helper_UT: Expected " << expectValue << " but was " << actualValue << std::endl);
                isPass = false;
            }
        }

        if (isPass) {
            for (int i = 0; i < expectValue.size(); ++i) {
                if (expectValue[i] != actualValue[i]) {
                    VERBOSE_TEXT(std::cout << "error: Failure in Helper_UT: Expected " << expectValue[i] << " but was " << actualValue[i] << std::endl);
                    isPass = false;
                    break;
                }
            }
        }

        if (isPass) {
            VERBOSE_TEXT(std::cout << "TEST PASS!!" << std::endl);
        } else {
            VERBOSE_TEXT(std::cout << "TEST FAIL..." << std::endl);
        }

        return isPass;
    };

    subTestHeader("========= FillArrayBySetValue =========");
    // arrange
    actualM1D.Resize(5, SV_CONTENT_LOSE);
    ss.str(""); ss.clear();
    ss << "setValue: " << "{ 5.0, 2.0, 4.0, 1.0, 3.0 }";
    subTestHeader(ss.str());

    // act
    VERBOSE(FillArrayBySetValue(actualM1D, { 5.0, 2.0, 4.0, 1.0, 3.0 }));

    // check
    expectedVector = { 5.0, 2.0, 4.0, 1.0, 3.0 };
    VERBOSE_CHECK(checkValue(actualM1D, expectedVector));

    // arrange
    ss.str(""); ss.clear();
    ss << "setValue: " << "{ 9.0, 6.0 }"; // test repeat vector
    subTestHeader(ss.str());

    // act
    VERBOSE(FillArrayBySetValue(actualM1D, { 9.0, 6.0 }));

    // check
    expectedVector = { 9.0, 6.0, 9.0, 6.0, 9.0 };
    VERBOSE_CHECK(checkValue(actualM1D, expectedVector));

    subTestHeader("========= FillArrayWithBank =========");
    // arrange
    setPins = "vi100_16_pin7_A+vi100_16_pin1_A+vi100_16_pin5_A+vi100_16_pin3_A";
    actualM1D.Resize(setPins.GetNumPins(), SV_CONTENT_LOSE);
    ss.str(""); ss.clear();
    ss << "FillArrayWithBank: map"
       << ", setPins: "  << setPins
       << ", setValue: " << "{ {2, 20.0}, {1, 10.0}, {5, 30.0} }";
    subTestHeader(ss.str());

    // act
    VERBOSE_CHECK(FillArrayWithBank(setPins, actualM1D, { {2, 20.0}, {1, 10.0}, {5, 30.0} }));

    // check
    expectedVector = { 20.0, 10.0, 20.0, 10.0 };
    VERBOSE_CHECK(checkValue(actualM1D, expectedVector));

    // arrange
    ss.str(""); ss.clear();
    ss << "FillArrayWithBank: map(if not set bank1's value)" // do not resize the actualM1D(keep previous value)
       << ", setPins: "  << setPins
       << ", setValue: " << "{ {2, 90.0} }";
    subTestHeader(ss.str());

    // act
    VERBOSE_CHECK(FillArrayWithBank(setPins, actualM1D, { {2, 90.0} }));

    // check
    expectedVector = { 90.0, 10.0, 90.0, 10.0 };
    VERBOSE_CHECK(checkValue(actualM1D, expectedVector));

    // arrange
    setPins = "vi100_16_pin7_B+vi100_16_pin5_B+vi100_16_pin1_B+vi100_16_pin3_B+vi100_16_pin7_A";
    actualM1D.Resize(setPins.GetNumPins(), SV_CONTENT_LOSE);
    ss.str(""); ss.clear();
    ss << "FillArrayWithBank: vector"
       << ", setPins: "  << setPins
       << ", setValue: " << "{ 1.0, 2.0 }";
    subTestHeader(ss.str());

    // act
    VERBOSE_CHECK(FillArrayWithBank(setPins, actualM1D, { 1.0, 2.0 }));

    // check
    expectedVector = { 1.0, 1.0, 2.0, 2.0, 1.0 };
    VERBOSE_CHECK(checkValue(actualM1D, expectedVector));

    // arrange
    ss.str(""); ss.clear();
    ss << "FillArrayWithBank: vector(if not set bank1's value)" // if value is not enough for bank, repeat the value.
       << ", setPins: "  << setPins
       << ", setValue: " << "{ 9.0 }";
    subTestHeader(ss.str());

    // act
    VERBOSE_CHECK(FillArrayWithBank(setPins, actualM1D, { 9.0 }));

    // check
    expectedVector = { 9.0, 9.0, 9.0, 9.0, 9.0 };
    VERBOSE_CHECK(checkValue(actualM1D, expectedVector));

    // test checkEqual, checkNotEqual, checkClose and checkNotClose as follows:
    // bool checkEqual(PinML pins, BoolM1D expected, BoolM1D actual)
    // bool checkNotEqual(PinML pins, BoolM1D expected, BoolM1D actual)
    // bool checkEqual(PinML pins, IntM1D expected, IntM1D actual)
    // bool checkNotEqual(PinML pins, IntM1D expected, IntM1D actual)
    // bool checkEqual(PinML pins, UnsignedM1D expected, UnsignedM1D actual)
    // bool checkNotEqual(PinML pins, UnsignedM1D expected, UnsignedM1D actual)
    // bool checkEqual(PinML pins, UnsignedM2D expected, UnsignedM2D actual)
    // bool checkNotEqual(PinML pins, UnsignedM2D expected, UnsignedM2D actual)
    // bool checkClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
    // bool checkClose(PinM pin, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
    // bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
    // bool checkClose(PinML pins, FloatM1D expected, FloatM2D actual, FloatM1D tolerance)
    // bool checkNotClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
    // bool checkNotClose(PinM pin, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
    // bool checkNotClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
    // bool checkNotClose(PinML pins, FloatM1D expected, FloatM2D actual, FloatM1D tolerance)
    PinM pin1A("vi100_16_pin1_A");
    int numSamples(10);
    BoolM1D boolM1D(setPins.GetNumPins(), false);
    BoolM1D boolM1DNot(setPins.GetNumPins(), false);
    IntM1D intM1D(setPins.GetNumPins(), 0);
    IntM1D intM1DNot(setPins.GetNumPins(), 999);
    UnsignedM1D unsignedM1D(setPins.GetNumPins(), 0);
    UnsignedM1D unsignedM1DNot(setPins.GetNumPins(), 999);
    UnsignedM2D unsignedM2D(setPins.GetNumPins(), numSamples, 0);
    UnsignedM2D unsignedM2DNot(setPins.GetNumPins(), numSamples, 999);
    FloatM1D floatM1D(setPins.GetNumPins(), 0.0);
    FloatM1D floatM1DNot(setPins.GetNumPins(), 0.1);
    FloatM2D floatM2D(setPins.GetNumPins(), numSamples, 0.0);
    FloatM2D floatM2DNot(setPins.GetNumPins(), numSamples, 0.1);
    FloatM2D floatM2DSame(setPins.GetNumPins(), numSamples, 0.0);
    FloatM2D floatM2DSameNot(setPins.GetNumPins(), numSamples, 0.1);

    const Sites savedSites(ActiveSites);
    for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr){
        for (int pinNo = 0; pinNo < setPins.GetNumPins(); ++pinNo){
            boolM1D[*siteItr][pinNo] = pinNo & 1 ? true : false;
            boolM1DNot[*siteItr][pinNo] = pinNo & 1 ? false : true;
            intM1D[*siteItr][pinNo] = pinNo;
            unsignedM1D[*siteItr][pinNo] = pinNo;
            floatM1D[*siteItr][pinNo] = pinNo;
            for (int sampleNo = 0; sampleNo < numSamples; ++ sampleNo){
                unsignedM2D[*siteItr][pinNo][sampleNo] = pinNo * numSamples;
                floatM2D[*siteItr][pinNo][sampleNo] = pinNo * numSamples;
                floatM2DSame[*siteItr][pinNo][sampleNo] = pinNo;
            }
        }
    }

    VERBOSE_CHECK( checkEqual   (setPins, boolM1D,     boolM1D) );
    VERBOSE_CHECK( checkNotEqual(setPins, boolM1D,     boolM1DNot) );
    VERBOSE_CHECK( checkEqual   (setPins, intM1D,      intM1D) );
    VERBOSE_CHECK( checkNotEqual(setPins, intM1D,      intM1DNot) );
    VERBOSE_CHECK( checkEqual   (setPins, unsignedM1D, unsignedM1D) );
    VERBOSE_CHECK( checkNotEqual(setPins, unsignedM1D, unsignedM1DNot) );
    VERBOSE_CHECK( checkEqual   (setPins, unsignedM2D, unsignedM2D) );
    VERBOSE_CHECK( checkNotEqual(setPins, unsignedM2D, unsignedM2DNot) );

    VERBOSE_CHECK( checkClose   (setPins, floatM1D, floatM1D,        FloatM1D(setPins.GetNumPins(), 0.0)) );
    VERBOSE_CHECK( checkClose   (pin1A,   floatM1D, floatM1D,        FloatM1D(setPins.GetNumPins(), 0.0)) );
    VERBOSE_CHECK( checkClose   (setPins, floatM2D, floatM2D,        FloatM2D(setPins.GetNumPins(), numSamples, 0.0)) );
    VERBOSE_CHECK( checkClose   (setPins, floatM1D, floatM2DSame,    FloatM1D(setPins.GetNumPins(), 0.0)) );
    VERBOSE_CHECK( checkNotClose(setPins, floatM1D, floatM1DNot,     FloatM1D(setPins.GetNumPins(), 0.0)) );
    VERBOSE_CHECK( checkNotClose(pin1A,   floatM1D, floatM1DNot,     FloatM1D(setPins.GetNumPins(), 0.0)) );
    VERBOSE_CHECK( checkNotClose(setPins, floatM2D, floatM2DNot,     FloatM2D(setPins.GetNumPins(), numSamples, 0.0)) );
    VERBOSE_CHECK( checkNotClose(setPins, floatM1D, floatM2DSameNot, FloatM1D(setPins.GetNumPins(), 0.0)) );

    subTestHeader("Automatic pin pairs selection for differential measure voltage");
    {
        using namespace LTXC::PHX_VI100;
        using namespace LTXC::VI100_SUP_LIB;

        {
            PinML const& pinsA(pinMainA);
            PinML lowerNoPins;
            PinML higherNoPins;
            GetMostMeasureVdiffPins(pinsA, gangFactor, lowerNoPins, higherNoPins);
            VERBOSE_TEXT(std::cout << "Lower NO. Pins : " << lowerNoPins  << std::endl);
            VERBOSE_TEXT(std::cout << "Higher NO. Pins: " << higherNoPins << std::endl);
            const int lowerNoPinCount(lowerNoPins.GetNumPins());
            const int higherNoPinCount(higherNoPins.GetNumPins());
            VERBOSE_CHECK(lowerNoPinCount == higherNoPinCount); // number of pins should be the same

            const Sites savedSites(ActiveSites);
            for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
                SITE site(sItr.GetValue());
                SiteSetRestore siteSetRestore(site);
                for (int i = 0; i < lowerNoPinCount; ++i) {
                    const utl_PinSRec lowerNoPinSRec  = UTL_GetPinRecFromPinM(lowerNoPins[i] , site);
                    const utl_PinSRec higherNoPinSRec = UTL_GetPinRecFromPinM(higherNoPins[i], site);
                    const int lowerNo = VI100ConfigSupport::getRelChannelId(lowerNoPinSRec.GetTesterBusResourceItem());
                    const int higherNo = VI100ConfigSupport::getRelChannelId(higherNoPinSRec.GetTesterBusResourceItem());
                    const int expOffset = (gangFactor < 3) ? gangFactor : 4;
                    // The pair of pins should be in the same segment.
                    VERBOSE_CHECK(lowerNoPinSRec.GetBoardSlot() == higherNoPinSRec.GetBoardSlot());
                    VERBOSE_CHECK((lowerNo - 1) / MAX_CHANNELS_PER_SEGMENT == (higherNo - 1) / MAX_CHANNELS_PER_SEGMENT);
                    // check the offset
                    VERBOSE_CHECK(expOffset == (higherNo - lowerNo));
                }
            }
        }
    }

    subTestHeader("Differential measurement programmed pins from mixed ganging pin pairs");
    {
        DifferentialMeasureResource::SelfTestMixedGangChannels();

#if 0 // FIXME: enable this when the mixed ganging pins are added to .uno
        using namespace VI100_SUP_LIB;
        const StringS mixedGangingTestAdapterboardName("AdapterBoard_vi100_MixedGanging");
        const StringS originalAdapterboardName = TestProgram::GetActiveAdapterboard().GetName();
        if (mixedGangingTestAdapterboardName != originalAdapterboardName) {
            SetActiveAdapterboard(mixedGangingTestAdapterboardName);
        }
        TestFinalizer finializer([=] () {
            if (originalAdapterboardName != TestProgram::GetActiveAdapterboard().GetName()) {
                SetActiveAdapterboard(originalAdapterboardName);
            }
        });

        // loPinsA: "gang11231_pin2_A+gang111131_pin4_A+gang2114_pin4_A+gang2114_pin1_A+gang11231_pin3_A+gang1124_pin3_A+gang11231_pin5_A+gang311111_pin1_A+gang31211_pin1_A+gang314_pin1_A+gang41111_pin1_A+gang4211_pin1_A+gang431_pin1_A"
        // hiPinsA: "gang11231_pin3_A+gang111131_pin5_A+gang2114_pin5_A+gang2114_pin3_A+gang11231_pin5_A+gang1124_pin5_A+gang11231_pin7_A+gang311111_pin5_A+gang31211_pin5_A+gang314_pin5_A+gang41111_pin5_A+gang4211_pin5_A+gang431_pin5_A"
        const std::vector<int> loMiProgrammedChIds[]   = { {}, {}, {}, { 1, 2 }, { 3, 4 }, { 3, 4 }, { 5, 6, 8 }, { 1, 2, 4 }, { 1, 2, 4 }, { 1, 2, 4 }, { 1, 2, 3, 4 }, { 1, 2, 3, 4 }, { 1, 2, 3, 4 } };
        const std::vector<int> hiMiProgrammedChIds[]   = { { 3, 4 }, { 5, 6, 8 }, { 5, 6, 7, 8 }, { 3 }, { 5, 6, 8 }, { 5, 6, 7, 8 }, { 7 }, { 5 }, { 5, 6 }, { 5, 6, 7, 8 }, { 5 }, { 5, 6 }, { 5, 6, 8 } };
        constexpr int loMivdProgrammedChIds[] = {  2,  4,  4, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
        constexpr int mvdProgrammedChIds[]    = {  2,  4,  4,  2,  4,  4,  6,  4,  4,  4,  4,  4,  4 };
        constexpr unsigned int loMiChIdCount = (sizeof(loMiProgrammedChIds) / sizeof(loMiProgrammedChIds[0]));
        constexpr unsigned int hiMiChIdCount = (sizeof(hiMiProgrammedChIds) / sizeof(hiMiProgrammedChIds[0]));
        constexpr unsigned int loMivdChIdCount = (sizeof(loMivdProgrammedChIds) / sizeof(loMivdProgrammedChIds[0]));
        constexpr unsigned int mvdChIdCount  = (sizeof(mvdProgrammedChIds)  / sizeof(mvdProgrammedChIds[0]));
        const PinML loPinsA("MVDMixedGangLowPinGroup_A" );
        const PinML hiPinsA("MVDMixedGangHighPinGroup_A");
        const DifferentialMeasureResource loHiMivdRsrc(loPinsA, hiPinsA, VI_MEASURE_I_VDIFF);
        const DifferentialMeasureResource hiLoMivdRsrc(hiPinsA, loPinsA, VI_MEASURE_I_VDIFF);
        const DifferentialMeasureResource loHiMvdRsrc (loPinsA, hiPinsA, VI_MEASURE_VDIFF  );
        const DifferentialMeasureResource hiLoMvdRsrc (hiPinsA, loPinsA, VI_MEASURE_VDIFF  );

        // VI_MEASURE_I_VDIFF when loPinsA are pins. Test the MI programmed channels.
        loHiMivdRsrc.ForEachMIProgrammedResource([&] (const SITE& site, const uint32_t& pairIndex, const Core::SitelessHwResource& rsrc) {
            const bool validPairIndex(pairIndex < loMiChIdCount);
            if (!validPairIndex) {
                VERBOSE_CHECK(validPairIndex);
                return;
            }
            std::vector<int> actChIds;
            for (RsrcItemIter rsrcItemItr(rsrc); !rsrcItemItr.atEnd(); ++rsrcItemItr) {
                actChIds.push_back(VI100ConfigSupport::getRelChannelId(rsrcItemItr.getResourceItem()));
            }
            std::sort(actChIds.begin(), actChIds.end());
            std::cout << "Site " << site << ", pairIndex " << pairIndex << ", expected MI programmed channels " << loMiProgrammedChIds[pairIndex] << ", actual " << actChIds << std::endl;
            VERBOSE_CHECK(std::equal(loMiProgrammedChIds[pairIndex].begin(), loMiProgrammedChIds[pairIndex].end(), actChIds.begin()));
        });

        // VI_MEASURE_I_VDIFF when loPinsA are pins. Test the MI_VDIFF programmed channels.
        loHiMivdRsrc.ForEachMIVDiffProgrammedResource([&] (const SITE& site, const uint32_t& pairIndex, const Core::SitelessHwResource& rsrc) {
            const bool validPairIndex(pairIndex < loMivdChIdCount);
            if (!validPairIndex) {
                VERBOSE_CHECK(validPairIndex);
                return;
            }
            const int actChId(VI100ConfigSupport::getRelChannelId(rsrc.getFirstResourceItem()));
            std::cout << "Site " << site << ", pairIndex " << pairIndex << ", expected MIVDIFF programmed channel " << loMivdProgrammedChIds[pairIndex] << ", actual " << actChId << std::endl;
            VERBOSE_CHECK(loMivdProgrammedChIds[pairIndex] == actChId);
        });

        // VI_MEASURE_I_VDIFF when hiPinsA are pins. Test the MI programmed channels.
        hiLoMivdRsrc.ForEachMIProgrammedResource([&] (const SITE& site, const uint32_t& pairIndex, const Core::SitelessHwResource& rsrc) {
            const bool validPairIndex(pairIndex < hiMiChIdCount);
            if (!validPairIndex) {
                VERBOSE_CHECK(validPairIndex);
                return;
            }
            std::vector<int> actChIds;
            for (RsrcItemIter rsrcItemItr(rsrc); !rsrcItemItr.atEnd(); ++rsrcItemItr) {
                actChIds.push_back(VI100ConfigSupport::getRelChannelId(rsrcItemItr.getResourceItem()));
            }
            std::sort(actChIds.begin(), actChIds.end());
            std::cout << "Site " << site << ", pairIndex " << pairIndex << ", expected MI programmed channels " << hiMiProgrammedChIds[pairIndex] << ", actual " << actChIds << std::endl;
            VERBOSE_CHECK(std::equal(hiMiProgrammedChIds[pairIndex].begin(), hiMiProgrammedChIds[pairIndex].end(), actChIds.begin()));
        });

        // VI_MEASURE_VDIFF when loPinsA are pins. Test the MVDIFF programmed channels.
        loHiMvdRsrc.ForEachMVDiffProgrammedResource([&] (const SITE& site, const uint32_t& pairIndex, const Core::SitelessHwResource& rsrc) {
            const bool validPairIndex(pairIndex < mvdChIdCount);
            if (!validPairIndex) {
                VERBOSE_CHECK(validPairIndex);
                return;
            }
            const int actChId(VI100ConfigSupport::getRelChannelId(rsrc.getFirstResourceItem()));
            std::cout << "Site " << site << ", pairIndex " << pairIndex << ", expected MVD programmed channel " << mvdProgrammedChIds[pairIndex] << ", actual " << actChId << std::endl;
            VERBOSE_CHECK(mvdProgrammedChIds[pairIndex] == actChId);
        });

        // VI_MEASURE_VDIFF when hiPinsA are pins. Test the MVDIFF programmed channels.
        hiLoMvdRsrc.ForEachMVDiffProgrammedResource([&] (const SITE& site, const uint32_t& pairIndex, const Core::SitelessHwResource& rsrc) {
            const bool validPairIndex(pairIndex < mvdChIdCount);
            if (!validPairIndex) {
                VERBOSE_CHECK(validPairIndex);
                return;
            }
            const int actChId(VI100ConfigSupport::getRelChannelId(rsrc.getFirstResourceItem()));
            std::cout << "Site " << site << ", pairIndex " << pairIndex << ", expected MVD programmed channel " << mvdProgrammedChIds[pairIndex] << ", actual " << actChId << std::endl;
            VERBOSE_CHECK(mvdProgrammedChIds[pairIndex] == actChId);
        });
#endif
    }
}
#endif

#if TEST_DEFAULTS
//------------------------------------------------------------------------------
// Test default values after test program load and again after start-of-test and end-of-test.
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(Defaults)
{
    PrintTestName();

    std::vector<UTL_DRIVER_EVENT> const testingEvent = {
        UTL_DRIVER_EVENT_PROGRAM_POST_LOAD,
        UTL_DRIVER_EVENT_PROGRAM_START,
        UTL_DRIVER_EVENT_END_OF_TEST
    };

    //NOTE: This test should happen before checking VI.ReadAlarms() default value since CheckDefaultsByAPIs() will call VI.ReadAlarms()
    {
        const PinML& pins(pinMainAB);
        CheckDefaultRegisters(pins, true, ""); //NOTE: Only need to check measureDiff registers for first time since they will not change
        UnsignedM1D AlarmConditionM1D;
        StringM1D MyAlarmDlogString;
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(pins.GetNumPins(), VI_ALARM_GATE), AlarmConditionM1D));
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(pins.GetNumPins(), VI_ALARM_TEMP), MyAlarmDlogString));
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_DISPLAY_REPORT));
    }

    //loops: 1st for PoST_LOAD, 2nd for PROGRAM_START and 3rd for END_OF_TEST
    for (int cnt(0); cnt <3; cnt++) {
        processEvent(testingEvent[cnt]);
        {
            const PinML& pins(pinMainAB);
            const PinML& dynaGangMasterPins(pinGangableAB);
            const PinML& allPins(pins+dynaGangMasterPins);
            CHECK(allPins.Valid());

            // The waveform output should be within the default forceVrange 2.5V.
            constexpr double waveformStartLevel(0);
            constexpr double waveformStopLevel (0.05);
            // Using pins.GetText() as the waveform name so that each pin group will have a specific waveform name.
            const StringS& waveform(allPins.GetText());
            // Define a simple waveform and keep waveform range and sample rate unchanged.
            VERBOSE(VI.DefineRampWaveform(waveform, allPins, waveformStartLevel, waveformStopLevel, VI100_DEF_WAVEFORM_SAMPLE, VI_FORCE_V));
            VERBOSE(VI.LoadWaveform      (waveform));
            VERBOSE(VI.SelectWaveform    (waveform, allPins));
            VERBOSE(VI.PrepareWaveform   ());
            VERBOSE(VI.SetWaveformRange  (waveform, UTL_VOID));
            CheckDefaultRegisters(allPins, false, waveform); //NOTE: No need to check measureDiff registers since they will not change
            CheckDefaultsByAPIs(pins, gangFactor, waveform);
            CheckDefaultsByAPIs(dynaGangMasterPins, 1, waveform); // Note: dynamic pins default gangFactor = 1
            VERBOSE(VI.DeleteWaveform(waveform));
        }
    }
}
#endif

#if TEST_NO_SUPPORT
//------------------------------------------------------------------------------
// Test the API's that the relevant properties are not supported. Trying to change the values of these properties, will not change the value and no error will be reported.
// Assuming all property values are default.
//------------------------------------------------------------------------------
TEST(NoSupport)
{
    PrintTestName();

    const PinML& pins(pinMainAB);

    // Measurement
    double         constexpr notDefMeasFilterFreq(Higher(VI100_DEF_MEASURE_FILTER_FREQUENCY));
    VI_FILTER_TYPE constexpr notDefMeasFilterType(VI_FILTER_LOW_PASS                       );
    VERBOSE(VI.SetMeasureFilter(pins, notDefMeasFilterType,               notDefMeasFilterFreq                         ));
    VERBOSE_CHECK(checkClose   (pins, VI100_DEF_MEASURE_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins), PRECISION));
    VERBOSE_CHECK(checkEqual   (pins, VI_FILTER_BYPASS,                   VI.GetMeasureFilterType(pins)                ));
}
#endif

#if TEST_NOOP
//------------------------------------------------------------------------------
// Test the API's which are no operation in certain specific conditions. Calling these API's in those conditions will not change values and will not report error.
// Assuming all property values are default.
//------------------------------------------------------------------------------
TEST(NoOp)
{
    PrintTestName();

    const PinML& pins(pinMainAB);
    const PinML& gangMasterPins(pinGangableA);

    FloatM1D maxIM1D;
    FloatM1D minIM1D;
    FloatM1D maxVM1D;
    FloatM1D minVM1D;
    FloatM1D chanLimitIM1D;
    FloatM1D chanLimitVM1D;

    // Config
    // Confirm no-op behavior of config request that doesn't cause any gang
    VERBOSE(VI.SetConfig(gangMasterPins, VI_CONFIG_CONTINUOUS, VI100_DEF_CONFIG_I, VI100_MAX_CONFIG_V));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_DEF_CONFIG_V,   VI.GetConfigV(gangMasterPins), PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_DEF_CONFIG_I,   VI.GetConfigI(gangMasterPins), PRECISION));
    VERBOSE_CHECK(checkEqual(gangMasterPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(gangMasterPins)));
    VERBOSE(VI.GetConfigI(gangMasterPins, maxIM1D, minIM1D, chanLimitIM1D));
    VERBOSE(VI.GetConfigV(gangMasterPins, maxVM1D, minVM1D, chanLimitVM1D));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MAX_CONFIG_I, maxIM1D,       PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MIN_CONFIG_I, minIM1D,       PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MAX_CONFIG_V, maxVM1D,       PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MIN_CONFIG_V, minVM1D,       PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MAX_CONFIG_I, chanLimitIM1D, PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));

    // Confirm no-op behavior of SetConfigIndependent() when the pins are already independent
    VERBOSE(VI.SetConfigIndependent(gangMasterPins));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_DEF_CONFIG_V,   VI.GetConfigV(gangMasterPins), PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_DEF_CONFIG_I,   VI.GetConfigI(gangMasterPins), PRECISION));
    VERBOSE_CHECK(checkEqual(gangMasterPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(gangMasterPins)));
    VERBOSE(VI.GetConfigI(gangMasterPins, maxIM1D, minIM1D, chanLimitIM1D));
    VERBOSE(VI.GetConfigV(gangMasterPins, maxVM1D, minVM1D, chanLimitVM1D));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MAX_CONFIG_I, maxIM1D,       PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MIN_CONFIG_I, minIM1D,       PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MAX_CONFIG_V, maxVM1D,       PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MIN_CONFIG_V, minVM1D,       PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MAX_CONFIG_I, chanLimitIM1D, PRECISION));
    VERBOSE_CHECK(checkClose(gangMasterPins, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));

    // Confirm no-op behavior of SetConfigIndependent() on pins that can only be slaves when ganging by GangMultiplier
    if (gangFactor < 2) {
        const PinML& canOnlyBeSlavePins("gangable_16_pin2_A+gangable_16_pin4_A+gangable_32_pin2_A+gangable_32_pin4_A+gangable_32_pin6_A+gangable_32_pin8_A");
        VERBOSE(VI.SetConfigIndependent(canOnlyBeSlavePins));
    }

    // Miscellaneous
    FloatM1D       const voidValueM1D(pins.GetNumPins(), UTL_VOID);
    VIRailsModeM1D const voidRailsModeM1D(pins.GetNumPins(), UTL_VOID);
    VERBOSE(VI.SetRailsV       (pins, voidValueM1D, voidValueM1D));
    VERBOSE_CHECK(checkClose   (pins, VI100_DEF_RAIL_VMAX,                   VI.GetRailVmax(pins), PRECISION));
    VERBOSE_CHECK(checkClose   (pins, VI100_DEF_RAIL_VMIN,                   VI.GetRailVmin(pins), PRECISION));
    VERBOSE(VI.SetRailsV       (pins, voidValueM1D, voidValueM1D, voidRailsModeM1D));
    VERBOSE_CHECK(checkClose   (pins, VI100_DEF_RAIL_VMAX,                   VI.GetRailVmax(pins), PRECISION));
    VERBOSE_CHECK(checkClose   (pins, VI100_DEF_RAIL_VMIN,                   VI.GetRailVmin(pins), PRECISION));
    VERBOSE_CHECK(checkEqual   (pins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(pins)));
    VERBOSE(VI.ForceV          (pins, VI100_DEF_FORCEV));
    VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
    VERBOSE(VI.SetRailsV       (pins, VI100_DEF_RAIL_VMAX,  VI100_DEF_RAIL_VMIN)); // set rails back to defaults
    VERBOSE(VI.SetRailsV       (pins, 2.0, UTL_VOID)); // set VMax
    VERBOSE_CHECK(checkClose   (pins, VI100_DEF_RAIL_VMAX, VI.GetRailVmax(pins), PRECISION));
    VERBOSE(VI.SetRailsV       (pins, UTL_VOID, -2.0)); // set VMin
    VERBOSE_CHECK(checkClose   (pins, VI100_DEF_RAIL_VMIN, VI.GetRailVmin(pins), PRECISION));

    VERBOSE(VI.SetRailsV       (pins,  30.0, -20.0));
    VERBOSE_CHECK(checkClose   (pins,  30.0,                                VI.GetRailVmax(pins), PRECISION));
    VERBOSE_CHECK(checkClose   (pins, -20.0,                                VI.GetRailVmin(pins), PRECISION));
    VERBOSE_CHECK(checkEqual   (pins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(pins)));
    VERBOSE(VI.SetRailsV       (pins,  30.0, -20.0)); //no-op behaviour
    VERBOSE_CHECK(checkClose   (pins,  30.0,                                VI.GetRailVmax(pins), PRECISION));
    VERBOSE_CHECK(checkClose   (pins, -20.0,                                VI.GetRailVmin(pins), PRECISION));
    VERBOSE_CHECK(checkEqual   (pins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(pins)));

    VERBOSE(VI.SetRailsV       (pins, VI100_BALANCED_RAIL_VMAX, VI100_BALANCED_RAIL_VMIN, VI_RAILS_BALANCED));
    VERBOSE_CHECK(checkClose   (pins, VI100_BALANCED_RAIL_VMAX,              VI.GetRailVmax(pins), PRECISION));
    VERBOSE_CHECK(checkClose   (pins, VI100_BALANCED_RAIL_VMIN,              VI.GetRailVmin(pins), PRECISION));
    VERBOSE_CHECK(checkEqual   (pins, VI_RAILS_BALANCED,                    VI.GetRailsMode(pins)));
    VERBOSE(VI.SetRailsV       (pins, 30.0, -20.0, VI_RAILS_BALANCED)); //no-op behaviour
    VERBOSE_CHECK(checkClose   (pins, VI100_BALANCED_RAIL_VMAX,              VI.GetRailVmax(pins), PRECISION));
    VERBOSE_CHECK(checkClose   (pins, VI100_BALANCED_RAIL_VMIN,              VI.GetRailVmin(pins), PRECISION));
    VERBOSE_CHECK(checkEqual   (pins, VI_RAILS_BALANCED,                    VI.GetRailsMode(pins)));

    // Set to default Rails
    VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
    VERBOSE(VI.EnableAutomaticRails(pins));

    VERBOSE(VI.ForceI          (pins, VI100_DEF_FORCEI, VI100_DEF_MEASURE_IRANGE));
    VERBOSE(VI.SetMeasureIRange(pins, 0.0));

    subTestHeader("ExtendedValidation Warning Test");
    {
        RestoreExtendedValidation restoreExtendedValidation;
        setExtendedValidation(true);
        // Wrapped in NEGATIVE to assist in debugging where the warning is issued.
        NEGATIVE(VI.SetMeasureIRange(pins, 0.0));
    }
    subTestHeader("ExtendedValidation Warning Test--END");

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
    VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
    VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
#else
    VERBOSE(InitAtEndOfTestBlock()); // From this test forward call InitAtEndOfTestBlock() at end of each TEST() block
#endif
}
#endif

#if TEST_CONSTRAINTS
//------------------------------------------------------------------------------
// Test GetConstraints API.
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(Constraints)
{
    PrintTestName();

    UnsignedS1D Max_uvalue, Min_uvalue;
    FloatS1D    Max_fvalue, Min_fvalue;

    subTestHeader("Pins without pin type constraints");
    {
        const PinML& pins (pinMainAB);
        const PinML& pinsA(pinMainA);
        CHECK(pins.Valid());
        CHECK(pinsA.Valid());

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_IRANGE * gangFactor, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_IRANGE * gangFactor, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MAX, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MIN, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MAX * gangFactor, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MAX * gangFactor, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MIN * gangFactor, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MIN * gangFactor, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_IRANGE * gangFactor, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_IRANGE * gangFactor, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, Max_uvalue, Min_uvalue));
        VERBOSE_CHECK(checkEqual(pins, VI100_MAX_MEASURE_SAMPLES, Max_uvalue));
        VERBOSE_CHECK(checkEqual(pins, VI100_MIN_MEASURE_SAMPLES, Min_uvalue));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_DELAY, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_DELAY, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_MEASURE_TRIGGER_DELAY, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_TRIGGER_DELAY, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_TRIGGER_DELAY, Min_fvalue, PRECISION));

#if 0 //FIXME by #if 0 for VI_CONSTR_GATE_TIME (Do not test this constraint until TMU sprint)
        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_GATE_TIME, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_GATE_TIME, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_GATE_TIME, Min_fvalue, PRECISION));
#endif

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CLOAD, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_COMPENSATION_VCLOAD, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_COMPENSATION_VCLOAD, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * gangFactor, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * gangFactor, Min_fvalue, PRECISION));

        FloatM1D MaxV, MinV, ChanLimitV, MaxI, MinI, ChanLimitI;
        VERBOSE(VI.GetConfigV(pins, MaxV, MinV, ChanLimitV));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, MaxV, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, MinV, PRECISION));

        VERBOSE(VI.GetConfigI(pins, MaxI, MinI, ChanLimitI));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * gangFactor, MaxI, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * gangFactor, MinI, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLE_RATE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_WAVEFORM_SAMPLE_RATE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_WAVEFORM_SAMPLE_RATE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_LOOP_COUNT, Max_uvalue, Min_uvalue));
        VERBOSE_CHECK(checkEqual(pins, VI100_MAX_WAVEFORM_LOOP_COUNT, Max_uvalue));
        VERBOSE_CHECK(checkEqual(pins, VI100_MIN_WAVEFORM_LOOP_COUNT, Min_uvalue));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLES, Max_uvalue, Min_uvalue));
        VERBOSE_CHECK(checkEqual(pins, VI100_MAX_WAVEFORM_SAMPLE, Max_uvalue));
        VERBOSE_CHECK(checkEqual(pins, VI100_MIN_WAVEFORM_SAMPLE, Min_uvalue));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_BANDWIDTH_FREQUENCY, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_BANDWIDTH, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_BANDWIDTH, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_TRANSIENT_VOLTAGE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_TRANSIENT_VLIMIT, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_TRANSIENT_VLIMIT, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_TRANSIENT_CURRENT, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_TRANSIENT_ILIMIT * gangFactor, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_TRANSIENT_ILIMIT * gangFactor, Min_fvalue, PRECISION));

        //Measurement
        PinML measPins;
        PinML refPins;
        GetMostMeasureVdiffPins(pinsA, gangFactor, measPins, refPins);
        if (measPins.GetNumPins() > 0 && refPins.GetNumPins() > 0) {
            FloatM1D actResultsVdiffM1D;
            VI.MeasureVdiffAverage(measPins, refPins, actResultsVdiffM1D, static_cast<FloatM1D>(UTL_VOID));
            VERBOSE(VI.GetConstraints(measPins, VI_CONSTR_VMEASURE, Max_fvalue, Min_fvalue));
            VERBOSE_CHECK(checkClose(measPins, VI100_MAX_MEASURE_DIFF_VRANGE, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(measPins, VI100_MIN_MEASURE_DIFF_VRANGE, Min_fvalue, PRECISION));

            subTestHeader("Restore defaults");
            VI.SetAccuracy(measPins, VI100_DEF_ACCURACY_MODE);
            VI.SetMeasureVRange(measPins, refPins, VI100_DEF_MEASURE_DIFF_VRANGE);
            FloatM1D actResultsVM1D;
            VI.MeasureVAverage(measPins, actResultsVM1D, static_cast<FloatM1D>(UTL_VOID));
        }
    }

    // Only running in viVi100EUT
    if (gangFactor < 2) {
        subTestHeader("Pins with pin type constraints 20V, 80mA");
        const PinML pins("constrainted20V80mA_1_A+constrainted20V80mA_2_B+constrainted20V80mA_3_A+constrainted20V80mA_4_B");
        CHECK(pins.Valid());

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_IRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_IRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, 20, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MIN, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, 80e-3, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MAX, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MIN, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MIN, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_IRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_IRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CLOAD, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_COMPENSATION_VCLOAD, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_COMPENSATION_VCLOAD, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I, Min_fvalue, PRECISION));

        FloatM1D MaxV, MinV, ChanLimitV, MaxI, MinI, ChanLimitI;
        VERBOSE(VI.GetConfigV(pins, MaxV, MinV, ChanLimitV));
        VERBOSE_CHECK(checkClose(pins, 20, MaxV, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, MinV, PRECISION));

        VERBOSE(VI.GetConfigI(pins, MaxI, MinI, ChanLimitI));
        VERBOSE_CHECK(checkClose(pins, 80e-3, MaxI, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I, MinI, PRECISION));
    }

    // Only running in viVi100EUT
    if (gangFactor < 2) {
        subTestHeader("Pins ganged by 2 with pin type constraints 20V, 750mA");
        const PinML pins("constrainted20V750mA_5_A+constrainted20V750mA_7_B");
        CHECK(pins.Valid());

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MAX_FORCE_IRANGE), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MIN_FORCE_IRANGE), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, 20, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MIN, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, 750e-3, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MIN_CLAMPI_MAX), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MAX_CLAMPI_MIN), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MIN_CLAMPI_MIN), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MAX_MEASURE_IRANGE), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MIN_MEASURE_IRANGE), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CLOAD, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_COMPENSATION_VCLOAD, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_COMPENSATION_VCLOAD, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MAX_CONFIG_I), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MIN_CONFIG_I), Min_fvalue, PRECISION));

        FloatM1D MaxV, MinV, ChanLimitV, MaxI, MinI, ChanLimitI;
        VERBOSE(VI.GetConfigV(pins, MaxV, MinV, ChanLimitV));
        VERBOSE_CHECK(checkClose(pins, 20, MaxV, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, MinV, PRECISION));

        VERBOSE(VI.GetConfigI(pins, MaxI, MinI, ChanLimitI));
        VERBOSE_CHECK(checkClose(pins, 750e-3, MaxI, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<2>(VI100_MIN_CONFIG_I), MinI, PRECISION));
    }

    // Only running in viVi100EUT
    if (gangFactor < 2) {
        subTestHeader("Pins ganged by 3 with pin type constraints -15V, 1300mA");
        const PinML pins("constrainted_15V1300mA_9_A+constrainted_15V1300mA_13_B");
        CHECK(pins.Valid());

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MAX_FORCE_IRANGE), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MIN_FORCE_IRANGE), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MAX, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, -15, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, 1.3, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MIN_CLAMPI_MAX), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MAX_CLAMPI_MIN), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MIN_CLAMPI_MIN), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MAX_MEASURE_IRANGE), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MIN_MEASURE_IRANGE), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CLOAD, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_COMPENSATION_VCLOAD, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_COMPENSATION_VCLOAD, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MAX_CONFIG_I), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MIN_CONFIG_I), Min_fvalue, PRECISION));

        FloatM1D MaxV, MinV, ChanLimitV, MaxI, MinI, ChanLimitI;
        VERBOSE(VI.GetConfigV(pins, MaxV, MinV, ChanLimitV));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, MaxV, PRECISION));
        VERBOSE_CHECK(checkClose(pins, -15, MinV, PRECISION));

        VERBOSE(VI.GetConfigI(pins, MaxI, MinI, ChanLimitI));
        VERBOSE_CHECK(checkClose(pins, 1.3, MaxI, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<3>(VI100_MIN_CONFIG_I), MinI, PRECISION));
    }

    // Only running in viVi100EUT
    if (gangFactor < 2) {
        subTestHeader("Pins ganged by 4 with pin type constraints 10V, -15V, 1600mA, -1200mA");
        const PinML pins("constrainted10V_15V1600mA_1200mA_17_A+constrainted10V_15V1600mA_1200mA_21_B");
        CHECK(pins.Valid());

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IFORCE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<4>(VI100_MAX_FORCE_IRANGE), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<4>(VI100_MIN_FORCE_IRANGE), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, 10, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, -15, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, 1.6, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<4>(VI100_MIN_CLAMPI_MAX), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<4>(VI100_MAX_CLAMPI_MIN), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, -1.2, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_VMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_VRANGE, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_IMEASURE, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<4>(VI100_MAX_MEASURE_IRANGE), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<4>(VI100_MIN_MEASURE_IRANGE), Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CLOAD, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_COMPENSATION_VCLOAD, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_COMPENSATION_VCLOAD, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));

        VERBOSE(VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue));
        VERBOSE_CHECK(checkClose(pins, Gang<4>(VI100_MAX_CONFIG_I), Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, Gang<4>(VI100_MIN_CONFIG_I), Min_fvalue, PRECISION));

        FloatM1D MaxV, MinV, ChanLimitV, MaxI, MinI, ChanLimitI;
        VERBOSE(VI.GetConfigV(pins, MaxV, MinV, ChanLimitV));
        VERBOSE_CHECK(checkClose(pins, 10, MaxV, PRECISION));
        VERBOSE_CHECK(checkClose(pins, -15, MinV, PRECISION));

        VERBOSE(VI.GetConfigI(pins, MaxI, MinI, ChanLimitI));
        VERBOSE_CHECK(checkClose(pins, 1.6, MaxI, PRECISION));
        VERBOSE_CHECK(checkClose(pins, -1.2, MinI, PRECISION));
    }
}
#endif

#if TEST_PROPERTY_CACHE_READ_WRITE
//------------------------------------------------------------------------------
// Test the property cache read and write.
//------------------------------------------------------------------------------
TEST(PropertyCacheReadWrite)
{
    PrintTestName();

    PinML           const&    pins          (pinMainAB         );
    PinML           const&    pinsA         (pinMainA          );
    PinML           const&    pinsB         (pinMainB          );
    PinML           const&    dynaGangPins  (pinGangableAB     );
    PinML           const&    dynaGangPinsA (pinGangableA      );
    PinML           const&    dynaGangPinsB (pinGangableB      );
    VI_MEASURE_MODE constexpr notDefMeasMode(VI_MEASURE_SAMPLES);
    VI_MEASURE_TYPE constexpr notDefMeasType(VI_MEASURE_I      );
    int             const     numPins       (pins.GetNumPins() );
    FloatM          const     simulatedValue(0.0               );
    FloatM1D                  resultM1D     (numPins, 0.0      );
    FloatM2D                  resultM2D     (numPins, 0.0      );
    char constexpr notDefSyncRef[] = "MySyncRef1";
    StringS const waveform("MyWaveform");

    CHECK(pins.Valid());
    CHECK(PrepSyncTable("MySyncTable"));

    subTestHeader("Write properties to non-default value and then verify that property values written correctly");
    SetNonDefaultsByAPIs(pins, pinsA, pinsB, dynaGangPins, dynaGangPinsA, dynaGangPinsB, gangFactor, notDefSyncRef, waveform);
    CheckNonDefaultsByAPIs(pins, dynaGangPins, gangFactor, waveform);

    VERBOSE(VI.StopWaveform  (pins));
    VERBOSE(VI.DeleteWaveform(waveform));

    // Additional tests for measure mode and measure type cache read/write through API's
    // Uses the VI.StartMeasure() API first to set these properties to the values other than the expected values that the tested API will set. And then checks if the values are set correctly by the tested API.
    VERBOSE(VI.ClearMeasurements(pins));
    VERBOSE(VI.StartMeasure     (pins, VI_MEASURE_V,       VI_MEASURE_SAMPLES     ));
    VERBOSE(VI.MeasureIAverage  (pins, resultM1D,          simulatedValue         ));
    VERBOSE_CHECK(checkEqual    (pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkEqual    (pins, VI_MEASURE_I,       VI.GetMeasureType(pins)));

    VERBOSE(VI.ClearMeasurements(pins));
    VERBOSE(VI.StartMeasure     (pins, VI_MEASURE_V,       VI_MEASURE_AVERAGE     ));
    VERBOSE(VI.MeasureISamples  (pins, resultM2D,          simulatedValue         ));
    VERBOSE_CHECK(checkEqual    (pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkEqual    (pins, VI_MEASURE_I,       VI.GetMeasureType(pins)));

    VERBOSE(VI.ClearMeasurements(pins));
    VERBOSE(VI.StartMeasure     (pins, VI_MEASURE_I,       VI_MEASURE_SAMPLES     ));
    VERBOSE(VI.MeasureVAverage  (pins, resultM1D,          simulatedValue         ));
    VERBOSE_CHECK(checkEqual    (pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkEqual    (pins, VI_MEASURE_V,       VI.GetMeasureType(pins)));

    VERBOSE(VI.ClearMeasurements(pins));
    VERBOSE(VI.StartMeasure     (pins, VI_MEASURE_I,       VI_MEASURE_AVERAGE     ));
    VERBOSE(VI.MeasureVSamples  (pins, resultM2D,          simulatedValue         ));
    VERBOSE_CHECK(checkEqual    (pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkEqual    (pins, VI_MEASURE_V,       VI.GetMeasureType(pins)));

    if (gangFactor < 2) {
        const PinML pinOddA ("vi100_16_pin1_A+vi100_16_pin3_A+vi100_16_pin5_A+vi100_16_pin7_A");
        const PinML pinEvenA("vi100_16_pin2_A+vi100_16_pin4_A+vi100_16_pin6_A+vi100_16_pin8_A");

        VERBOSE(VI.ClearMeasurements  (pins));
        VERBOSE(VI.StartMeasure       (pinOddA, VI_MEASURE_I,       VI_MEASURE_SAMPLES                               ));
        VERBOSE(VI.MeasureVdiffAverage(pinOddA, pinEvenA,           resultM1D,                  simulatedValue       ));
        VERBOSE_CHECK(checkEqual      (pinOddA, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinOddA)                       ));
        VERBOSE_CHECK(checkEqual      (pinOddA, VI_MEASURE_VDIFF,   VI.GetMeasureType(pinOddA)                       ));

        VERBOSE(VI.ClearMeasurements  (pins));
        VERBOSE(VI.StartMeasure       (pinOddA, VI_MEASURE_I,       VI_MEASURE_AVERAGE                               ));
        VERBOSE(VI.MeasureVdiffSamples(pinOddA, pinEvenA,           resultM2D,                  simulatedValue       ));
        VERBOSE_CHECK(checkEqual      (pinOddA, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pinOddA)                       ));
        VERBOSE_CHECK(checkEqual      (pinOddA, VI_MEASURE_VDIFF,   VI.GetMeasureType(pinOddA)                       ));

        VERBOSE(VI.ClearMeasurements  (pins));
        VERBOSE(VI.StartMeasure       (pinOddA, VI_MEASURE_I,       VI_MEASURE_SAMPLES                               ));
        VERBOSE(VI.SetMeasureDelay    (pinOddA, 1_ms,                static_cast<FloatM>(UTL_VOID),   VI_MEASURE_VDIFF));
        VERBOSE(VI.ClearMeasurements  (pins));
        VERBOSE(VI.StartMeasureDiff   (pinOddA, pinEvenA,           VI_MEASURE_VDIFF,              VI_MEASURE_AVERAGE));
        VERBOSE_CHECK(checkEqual      (pinOddA, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinOddA)                       ));
        VERBOSE_CHECK(checkEqual      (pinOddA, VI_MEASURE_VDIFF,   VI.GetMeasureType(pinOddA)                       ));
    }

    // Additional tests for VI.EnableAutomaticRails() API, which should enable automatic rail mode
    VERBOSE(VI.EnableAutomaticRails(pins                                  ));
    VERBOSE_CHECK(checkEqual       (pins, true, VI.GetAutoRailsState(pins)));

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(VI.Gate(dynaGangPinsA, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(dynaGangPinsA));
    VERBOSE(VI.SetConfigIndependent(dynaGangPinsA));
    VERBOSE(InitializeEntirePropertyCache());
    VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
    VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
#else
    VERBOSE(InitAtEndOfTestBlock()); // From this test forward call InitAtEndOfTestBlock() at end of each TEST() block
#endif
}
#endif

#if TEST_INIT_PROPERTY_CACHE
//------------------------------------------------------------------------------
// Test ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD) restores properties cache to default values.
//------------------------------------------------------------------------------
TEST(InitPropertyCache)
{
    PrintTestName();

    const PinML&  pins (pinMainAB);
    const PinML&  pinsA(pinMainA );
    const PinML&  pinsB(pinMainB );
    const PinML&  dynaGangPins (pinGangableAB);
    const PinML&  dynaGangPinsA(pinGangableA );
    const PinML&  dynaGangPinsB(pinGangableB );
    const StringS notDefSyncRef("MySyncRef1" );

    CHECK(pins.Valid());
    CHECK(PrepSyncTable("MySyncTable"));

    subTestHeader("Write properties to non-default value and then verify that property values written correctly");
    SetNonDefaultsByAPIs(pins, pinsA, pinsB, dynaGangPins, dynaGangPinsA, dynaGangPinsB, gangFactor, notDefSyncRef, "");
    CheckNonDefaultsByAPIs(pins, dynaGangPins, gangFactor, "");

    subTestHeader("Verify that property values changed to the default values after InitPropertyCache()");
    const PinML&  allPins(pinMainAB+pinGangableAB);
#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(VI.Gate(dynaGangPinsA, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(dynaGangPinsA));
    VERBOSE(VI.SetConfigIndependent(dynaGangPinsA));
    VERBOSE(InitializeEntirePropertyCache());
    VERBOSE(VI.ForceV(allPins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
    VERBOSE(VI.SetMeasureVRange(allPins, VI100_DEF_MEASURE_VRANGE));
    VERBOSE(VI.SetMeasureDelay (allPins, VI100_DEF_MEASURE_DELAY,                                   static_cast<FloatM>(UTL_VOID), VI_MEASURE_V    ));
    VERBOSE(VI.SetMeasureDelay (allPins, VI100_DEF_SAMPLES_AVG_COUNT * VI100_MIN_MEASURE_DELAY_MVD, static_cast<FloatM>(UTL_VOID), VI_MEASURE_VDIFF));
#else
    VERBOSE(InitPropertyCache());
#endif

    CheckDefaultsByAPIs(pins, gangFactor, "");
    CheckDefaultsByAPIs(pinGangableAB, 1, "");
}
#endif

#if TEST_RESET_CACHE
//------------------------------------------------------------------------------
// Test ProcessEvent(UTL_DRIVER_EVENT_RESET_TEST) restores properties cache to default values.
//------------------------------------------------------------------------------
TEST(ResetCache)
{
    PrintTestName();

    const PinML&  pins (pinMainAB);
    const PinML&  pinsA(pinMainA );
    const PinML&  pinsB(pinMainB );
    const PinML&  dynaGangPins (pinGangableAB);
    const PinML&  dynaGangPinsA(pinGangableA );
    const PinML&  dynaGangPinsB(pinGangableB );
    const StringS notDefSyncRef("MySyncRef1" );

    CHECK(pins.Valid());
    CHECK(PrepSyncTable("MySyncTable"));

    subTestHeader("Write properties to non-default value and then verify that property values written correctly");
    SetNonDefaultsByAPIs(pins, pinsA, pinsB, dynaGangPins, dynaGangPinsA, dynaGangPinsB, gangFactor, notDefSyncRef, "");
    CheckNonDefaultsByAPIs(pins, dynaGangPins, gangFactor, "");

    subTestHeader("Verify that property values changed to the default values after UTL_DRIVER_EVENT_RESET_TEST");
    const PinML&  allPins(pinMainAB+pinGangableAB);
#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(VI.Gate(dynaGangPinsA, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(dynaGangPinsA));
    VERBOSE(VI.SetConfigIndependent(dynaGangPinsA));
    VERBOSE(InitializeEntirePropertyCache());
    VERBOSE(VI.ForceV(allPins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
    VERBOSE(VI.SetMeasureVRange(allPins, VI100_DEF_MEASURE_VRANGE));
    VERBOSE(VI.SetMeasureDelay (allPins, VI100_DEF_MEASURE_DELAY,                                   static_cast<FloatM>(UTL_VOID), VI_MEASURE_V    ));
    VERBOSE(VI.SetMeasureDelay (allPins, VI100_DEF_SAMPLES_AVG_COUNT * VI100_MIN_MEASURE_DELAY_MVD, static_cast<FloatM>(UTL_VOID), VI_MEASURE_VDIFF));
#else
    VERBOSE(processEvent(UTL_DRIVER_EVENT_RESET_TEST));
#endif

    CheckDefaultsByAPIs(pins, gangFactor, "");
    CheckDefaultsByAPIs(pinGangableAB, 1, "");
}
#endif

#if TEST_NEGATIVE
//------------------------------------------------------------------------------
// Negative test of routines
//------------------------------------------------------------------------------
TEST(Negative)
{
    PrintTestName();

    PinML          const& pins          (pinMainAB    );
    PinML          const& pinsA         (pinMainA     );
    PinML          const& pinsB         (pinMainB     );
    PinML          const& dyanGangPins  (pinGangableAB);
    PinML          const& dyanGangPinsA (pinGangableA );
    PinML          const& dyanGangPinsB (pinGangableB );
    StringS        const  notDefSyncRef ("MySyncRef1");
    StringS        SeqName              ("MySequence");

    double const defConfigI    (VI100_DEF_CONFIG_I       * gangFactor);
    double const maxConfigI    (VI100_MAX_CONFIG_I       * 4);
    double const minConfigI    (VI100_MIN_CONFIG_I       * 4);
    double const defForceIRange(VI100_DEF_FORCE_IRANGE   * gangFactor);
    double const maxForceIRange(VI100_MAX_FORCE_IRANGE   * gangFactor);
    double const minForceIRange(VI100_MIN_FORCE_IRANGE   * gangFactor);
    double const maxForceI     (VI100_MAX_FORCEI         * gangFactor);
    double const minForceI     (VI100_MIN_FORCEI         * gangFactor);
    double const defMeasIRange (VI100_DEF_MEASURE_IRANGE * gangFactor);
    double const maxMeasIRange (VI100_MAX_MEASURE_IRANGE * gangFactor);
    double const minMeasIRange (VI100_MIN_MEASURE_IRANGE * gangFactor);
    double const defClampImax  (VI100_DEF_CLAMPI_MAX     * gangFactor);
    double const maxClampIMax  (VI100_MAX_CLAMPI_MAX     * gangFactor);
    double const minClampIMax  (VI100_MIN_CLAMPI_MAX     * gangFactor);
    double const defClampImin  (VI100_DEF_CLAMPI_MIN     * gangFactor);
    double const maxClampIMin  (VI100_MAX_CLAMPI_MIN     * gangFactor);
    double const minClampIMin  (VI100_MIN_CLAMPI_MIN     * gangFactor);

    PinML measPins;
    PinML refPins;
    GetMostMeasureVdiffPins(pinsA, gangFactor, measPins, refPins);

    CHECK(pins.Valid());
    CHECK(pinsA.Valid());
    CHECK(pinsB.Valid());
    CHECK(measPins.Valid());
    CHECK(refPins.Valid());
    CHECK(PrepSyncTable("MySyncTable"));

    //----------------------------------------------------------------------------
    subTestHeader("Test unsupported properties by calling the associated API's to verify the generated error messages");
    // Ganging Configuration
    NEGATIVE(VI.EnableDynamicGanging(pins));
    NEGATIVE(VI.DisableDynamicGanging(pins));
    //Connection
    NEGATIVE(VI.ConnectMS             (pins, VI_CONNECT_MS_HS ));
    NEGATIVE(VI.DisconnectMS          (pins                   ));
    NEGATIVE(VI.SetGuardDisconnectMode(pins, VI_GUARD_GROUNDED));
    // Measurement
    if (measPins.GetNumPins() > 0 && refPins.GetNumPins() > 0) {
        VERBOSE(VI.ClearMeasurements(pins));
        VERBOSE(VI.StartMeasure     (pins,              VI100_DEF_MEASURE_TYPE, VI100_DEF_MEASURE_MODE));
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF,       VI100_DEF_MEASURE_MODE));
        NEGATIVE(VI.StartMeasure    (pins,              VI100_DEF_MEASURE_TYPE, VI100_DEF_MEASURE_MODE));
    }

    // Ripple (Modulation)
    NEGATIVE(VI.ConnectRipple         (pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
    NEGATIVE(VI.DisconnectRipple      (pins                                      ));
    NEGATIVE(VI.SetRippleGain         (pins, 1.0                                 ));
    // Sequence Definition
    NEGATIVE(VI.DefineSequence(SeqName, pins));
    NEGATIVE(VI.DeleteAllSequences());
    NEGATIVE(VI.DeleteSequence(SeqName));
    NEGATIVE(VI.EndSequence(SeqName));
    // Sequence Control
    NEGATIVE(VI.StartSequence(SeqName, pins));
    NEGATIVE(VI.StopSequence(pins));
    // Miscellaneous
    const FloatM chargeWaitThreshold(0.75);
    const FloatM kelvinAlarmThreshold(1.0);
    NEGATIVE(VI.SetChargeWaitThreshold(pins, chargeWaitThreshold));
    NEGATIVE(VI.SetKelvinAlarmThreshold(pins, kelvinAlarmThreshold));
    NEGATIVE(VI.SetSource(pins, VI_SOURCE_VIS));
    // Ammeter and Load Compensation
    int nPins(pins.GetNumPins());
    FloatM1D t1M1D(nPins,   0.0);
    FloatM1D t2M1D(nPins,   0.0);
    FloatM1D gainM1D(nPins, 0.0);
    NEGATIVE(VI.SetBandwidthFactors(pins, t1M1D, t2M1D, gainM1D));

    //----------------------------------------------------------------------------
    subTestHeader("Test unsupported API's");
    NEGATIVE(VI.SetConfig(dyanGangPins, VI100_MAX_CONFIG_V, defConfigI));
    NEGATIVE(VI.SetConfig(dyanGangPins, VI100_MAX_CONFIG_V, defConfigI, VI_CONFIG_CONTINUOUS));

    //----------------------------------------------------------------------------
    subTestHeader("Test supported API's with illegal parameters to verify the generated error messages");

    // Ganging Configuration
    NEGATIVE(VI.SetConfig(dyanGangPins, static_cast<VI_CONFIG_MODE>(-1)                      , defConfigI, VI100_MAX_CONFIG_V));
    NEGATIVE(VI.SetConfig(dyanGangPins, static_cast<VI_CONFIG_MODE>(VI_CONFIG_CONTINUOUS + 1), defConfigI, VI100_MAX_CONFIG_V));

    // Connection
    NEGATIVE(VI.Connect  (pinsA, VI_TO_ABUS,                                        VI_MODE_LOCAL                                      ));
    NEGATIVE(VI.Connect  (pinsA, VI_LOOPBACK,                                       VI_MODE_LOCAL                                      ));
    NEGATIVE(VI.Connect  (pinsA, VI_TO_DUT,                                         VI_MODE_REMOTE_HIZ                                 ));
    NEGATIVE(VI.Connect  (pinsA, VI_TO_DUT,                                         VI_MODE_THROUGH                                    ));
    NEGATIVE(VI.Connect  (pinsA, VI_TO_DUT,                                         VI_MODE_DISCHARGE                                  ));
    NEGATIVE(VI.ConnectDZ(pinsA,                                                    VI_MODE_REMOTE_HIZ                                 ));
    NEGATIVE(VI.ConnectDZ(pinsA,                                                    VI_MODE_VM                                         ));
    NEGATIVE(VI.ConnectDZ(pinsA,                                                    VI_MODE_THROUGH                                    ));
    NEGATIVE(VI.ConnectDZ(pinsA,                                                    VI_MODE_DISCHARGE                                  ));
    NEGATIVE(VI.Connect  (pinsA, static_cast<VI_CONNECT_PATH>(-1),                  VI_MODE_LOCAL                                      ));
    NEGATIVE(VI.Connect  (pinsA, static_cast<VI_CONNECT_PATH>(VI_DISCONNECTED + 1), VI_MODE_LOCAL                                      ));
    NEGATIVE(VI.Connect  (pinsA, VI_TO_DUT,                                         static_cast<VI_CONNECT_MODE>(-1)                   ));
    NEGATIVE(VI.Connect  (pinsA, VI_TO_DUT,                                         static_cast<VI_CONNECT_MODE>(VI_MODE_DISCHARGE + 1)));
    NEGATIVE(VI.ConnectDZ(pinsA,                                                    static_cast<VI_CONNECT_MODE>(-1)                   ));
    NEGATIVE(VI.ConnectDZ(pinsA,                                                    static_cast<VI_CONNECT_MODE>(VI_MODE_DISCHARGE + 1)));

    NEGATIVE(VI.Connect  (pinsB, VI_TO_ABUS,                                        VI_MODE_LOCAL                                      ));
    NEGATIVE(VI.Connect  (pinsB, VI_LOOPBACK,                                       VI_MODE_LOCAL                                      ));
    NEGATIVE(VI.Connect  (pinsB, VI_TO_DUT,                                         VI_MODE_REMOTE_HIZ                                 ));
    NEGATIVE(VI.Connect  (pinsB, VI_TO_DUT,                                         VI_MODE_THROUGH                                    ));
    NEGATIVE(VI.Connect  (pinsB, VI_TO_DUT,                                         VI_MODE_DISCHARGE                                  ));
    NEGATIVE(VI.ConnectDZ(pinsB,                                                    VI_MODE_REMOTE_HIZ                                 ));
    NEGATIVE(VI.ConnectDZ(pinsB,                                                    VI_MODE_VM                                         ));
    NEGATIVE(VI.ConnectDZ(pinsB,                                                    VI_MODE_THROUGH                                    ));
    NEGATIVE(VI.ConnectDZ(pinsB,                                                    VI_MODE_DISCHARGE                                  ));
    NEGATIVE(VI.Connect  (pinsB, static_cast<VI_CONNECT_PATH>(-1),                  VI_MODE_LOCAL                                      ));
    NEGATIVE(VI.Connect  (pinsB, static_cast<VI_CONNECT_PATH>(VI_DISCONNECTED + 1), VI_MODE_LOCAL                                      ));
    NEGATIVE(VI.Connect  (pinsB, VI_TO_DUT,                                         static_cast<VI_CONNECT_MODE>(-1)                   ));
    NEGATIVE(VI.Connect  (pinsB, VI_TO_DUT,                                         static_cast<VI_CONNECT_MODE>(VI_MODE_DISCHARGE + 1)));
    NEGATIVE(VI.ConnectDZ(pinsB,                                                    static_cast<VI_CONNECT_MODE>(-1)                   ));
    NEGATIVE(VI.ConnectDZ(pinsB,                                                    static_cast<VI_CONNECT_MODE>(VI_MODE_DISCHARGE + 1)));

    NEGATIVE(VI.Gate         (pins, static_cast<VI_GATE_STATE>(-1)                 ));
    NEGATIVE(VI.Gate         (pins, static_cast<VI_GATE_STATE>(VI_GATE_OFF_HIZ + 1)));
    NEGATIVE(VI.SetSwitchMode(pins, static_cast<VI_SWITCH_MODE>(-1)                ));
    NEGATIVE(VI.SetSwitchMode(pins, static_cast<VI_SWITCH_MODE>(VI_SWITCH_HOT + 1) ));

    // Trigger
    NEGATIVE(VI.ConnectMeasureTrigger   (pins, VI_TRIGGER_GATE,                                   notDefSyncRef));
    NEGATIVE(VI.ConnectMeasureTrigger   (pins, static_cast<VI_TRIGGER_TYPE>(-1),                  notDefSyncRef));
    NEGATIVE(VI.ConnectMeasureTrigger   (pins, static_cast<VI_TRIGGER_TYPE>(VI_TRIGGER_GATE + 1), notDefSyncRef));
    NEGATIVE(VI.ConnectSourceTrigger    (pins, VI_TRIGGER_GATE,                                   notDefSyncRef));
    NEGATIVE(VI.ConnectSourceTrigger    (pins, static_cast<VI_TRIGGER_TYPE>(-1),                  notDefSyncRef));
    NEGATIVE(VI.ConnectSourceTrigger    (pins, static_cast<VI_TRIGGER_TYPE>(VI_TRIGGER_GATE + 1), notDefSyncRef));
    NEGATIVE(VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_GATE                                                 ));
    NEGATIVE(VI.DisconnectMeasureTrigger(pins, static_cast<VI_TRIGGER_TYPE>(-1)                                ));
    NEGATIVE(VI.DisconnectMeasureTrigger(pins, static_cast<VI_TRIGGER_TYPE>(VI_TRIGGER_GATE + 1)               ));
    NEGATIVE(VI.DisconnectSourceTrigger (pins, VI_TRIGGER_GATE                                                 ));
    NEGATIVE(VI.DisconnectSourceTrigger (pins, static_cast<VI_TRIGGER_TYPE>(-1)                                ));
    NEGATIVE(VI.DisconnectSourceTrigger (pins, static_cast<VI_TRIGGER_TYPE>(VI_TRIGGER_GATE + 1)               ));

    // NOTE: the implementation of VI.Force() doesn't handle the invalid VI_FORCE_TYPE (generic layer)
    // NEGATIVE(VI.Force(pins, static_cast<VI_FORCE_TYPE>(-1),             VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_MAX_CLAMPI_MAX));
    // NEGATIVE(VI.Force(pins, static_cast<VI_FORCE_TYPE>(VI_FORCE_I + 1), VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_MAX_CLAMPI_MAX));

    // Measurement
    NEGATIVE(VI.SetMeasureMethod(static_cast<MEASURE_METHOD>(-1)                ));
    NEGATIVE(VI.SetMeasureMethod(static_cast<MEASURE_METHOD>(MEASURE_SERIAL + 1)));

    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_RAIL_MAX,                                               VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_RAIL_MIN,                                               VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_MS_HS,                                                  VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_MS_LS,                                                  VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_MS_DIFF,                                                VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_GROUND,                                                 VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_THEVENIN,                                               VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_VDIFF,                                                  VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_VCHARGE,                                                VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_SEQUENTIAL_CONTINUITY,                                VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_SEQUENTIAL_LEAKAGE,                                   VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I_VDIFF,                                                VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, static_cast<VI_MEASURE_TYPE>(-1),                                  VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, static_cast<VI_MEASURE_TYPE>(VI_MEASURE_I_VDIFF + 1),              VI_MEASURE_AVERAGE                                  ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,                                                      static_cast<VI_MEASURE_MODE>(-1)                    ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,                                                      static_cast<VI_MEASURE_MODE>(VI_MEASURE_SAMPLES + 1)));

    // Non-gang
    if (measPins.GetNumPins() > 0 && refPins.GetNumPins() > 0) {
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_V,                                         VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_I,                                         VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_V_I,                                       VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_RAIL_MAX,                                  VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_RAIL_MIN,                                  VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_MS_HS,                                     VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_MS_LS,                                     VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_MS_DIFF,                                   VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_GROUND,                                    VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_THEVENIN,                                  VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VCHARGE,                                   VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_V_SEQUENTIAL_CONTINUITY,                   VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_V_SEQUENTIAL_LEAKAGE,                      VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, static_cast<VI_MEASURE_TYPE>(-1),                     VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, static_cast<VI_MEASURE_TYPE>(VI_MEASURE_I_VDIFF + 1), VI_MEASURE_AVERAGE                                  ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_V,                                         static_cast<VI_MEASURE_MODE>(-1)                    ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_V,                                         static_cast<VI_MEASURE_MODE>(VI_MEASURE_SAMPLES + 1)));
    }

    NEGATIVE(VI.SetAccuracy(pins, static_cast<VI_ACCURACY_MODE>(-1                 )));
    NEGATIVE(VI.SetAccuracy(pins, static_cast<VI_ACCURACY_MODE>(VI_ACCURACY_LOW + 1)));

    // Waveform force type
    // Note: the generic layer doesn't report an error when the force type is not allowable.
    const StringS waveform("NegativeTestWaveform");
    NEGATIVE(VI.DeleteWaveform(waveform));

    // Ammeter and Load Compensation
    NEGATIVE(VI.SetBandwidthV(pins, static_cast<VI_COMPENSATION_TYPE>(-1),                         VI100_DEF_COMPENSATION_VCLOAD));
    NEGATIVE(VI.SetBandwidthV(pins, static_cast<VI_COMPENSATION_TYPE>(VI_COMP_MIN_RESISTANCE + 1), VI100_DEF_COMPENSATION_VCLOAD));
#if TEST_TRANSIENT // FIXME: deferred until transient sprint
    // Transient Detect
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_RAIL_MAX,                                               VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_RAIL_MIN,                                               VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_MS_HS,                                                  VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_MS_LS,                                                  VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_MS_DIFF,                                                VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_V_I,                                                    VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_GROUND,                                                 VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_THEVENIN,                                               VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_VDIFF,                                                  VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_VCHARGE,                                                VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_V_SEQUENTIAL_CONTINUITY,                                VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_V_SEQUENTIAL_LEAKAGE,                                   VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, static_cast<VI_MEASURE_TYPE>(-1),                                  VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, static_cast<VI_MEASURE_TYPE>(VI_MEASURE_I_VDIFF + 1),              VI100_DEF_TRANSIENT_MODE,                                      VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI100_DEF_TRANSIENT_TYPE,                                           static_cast<VI_TRANSIENT_STATUS>(-1),                         VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
    NEGATIVE(VI.SetTransientLimits(pins, VI100_DEF_TRANSIENT_TYPE,                                           static_cast<VI_TRANSIENT_STATUS>(VI_TRANSIENT_TRIP_NONE + 1), VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
#endif
    // Miscellaneous
    NEGATIVE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN, static_cast<VI_RAILS_MODE>(-1                   )));
    NEGATIVE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN, static_cast<VI_RAILS_MODE>(VI_RAILS_BALANCED + 1)));
    // Alarms
    UnsignedM1D AlarmMaskSet = UnsignedM1D(nPins, VI_ALARM_NONE);
    UnsignedM1D AlarmUnmaskSet = UnsignedM1D(nPins, VI_ALARM_NONE);
    NEGATIVE(VI.ManageAlarms(pins, UTL_VOID, AlarmMaskSet, AlarmUnmaskSet));
    NEGATIVE(VI.ManageAlarms(pins, static_cast<VI_ALARM_ACTION>(-1), AlarmMaskSet, AlarmUnmaskSet));
    NEGATIVE(VI.ManageAlarms(pins, static_cast<VI_ALARM_ACTION>(VI_ALARM_ACTION_DISPLAY_REPORT + 1), AlarmMaskSet, AlarmUnmaskSet));
    UnsignedM1D MyAlarmCondition;
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(nPins, -1), MyAlarmCondition));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(nPins, (VI_ALARM_ALLBITS+1) << 1), MyAlarmCondition));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(nPins, VI_ALARM_DUTY_CYCLE), MyAlarmCondition));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(nPins, VI_ALARM_UNDERCURRENT), MyAlarmCondition));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(nPins, VI_ALARM_TRANSIENT_HIGHLIMIT), MyAlarmCondition));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(nPins, VI_ALARM_TRANSIENT_LOWLIMIT), MyAlarmCondition));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(nPins, VI_ALARM_NONE), MyAlarmCondition));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(nPins, VI_ALARM_CLAMP | VI_ALARM_CLAMP_MIN), MyAlarmCondition));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(nPins, VI_ALARM_ALLBITS), MyAlarmCondition));
    StringM1D MyAlarmDlogString;
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(nPins, -1), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(nPins, (VI_ALARM_ALLBITS+1) << 1), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(nPins, VI_ALARM_DUTY_CYCLE), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(nPins, VI_ALARM_UNDERCURRENT), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(nPins, VI_ALARM_TRANSIENT_HIGHLIMIT), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(nPins, VI_ALARM_TRANSIENT_LOWLIMIT), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(nPins, VI_ALARM_NONE), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(nPins, VI_ALARM_TRIGGER | VI_ALARM_SOURCE_TRIGGER), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(nPins, VI_ALARM_ALLBITS), MyAlarmDlogString));
    //choose incorrect parameter prototype
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, AlarmMaskSet, AlarmUnmaskSet));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, IntM1D(nPins, VI_ALARM_GATE), MyAlarmCondition));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_DISPLAY_REPORT, IntM1D(nPins, VI_ALARM_GATE), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, 0));

    //----------------------------------------------------------------------------
    subTestHeader("Test supported API's with out-of-range parameters to verify the generated error messages");

    auto MakeNonScalarFloat = [] (double const initialValue, SITE const specificSite, double const specificValue) -> FloatM {
        FloatM value(initialValue);
        value[specificSite] = specificValue;
        return value;
    };

    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_PULSED,     defConfigI,         VI100_MAX_CONFIG_V));
    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI,         Higher(VI100_MAX_CONFIG_V)));
    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI,         Lower(0)));
    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, Higher(maxConfigI), VI100_MAX_CONFIG_V));
    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, Lower (0),          VI100_MAX_CONFIG_V));

    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI, VI100_MAX_CONFIG_V, Higher(0)));
    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI, VI100_MAX_CONFIG_V, Lower (minConfigI)));

    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI, VI100_MAX_CONFIG_V, -defConfigI, Higher(0)));
    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI, VI100_MAX_CONFIG_V, -defConfigI, Lower (VI100_MIN_CONFIG_V)));

    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI, VI100_MAX_CONFIG_V, -defConfigI, VI100_MIN_CONFIG_V, Higher(VI100_MAX_CONFIG_I)));
    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI, VI100_MAX_CONFIG_V, -defConfigI, VI100_MIN_CONFIG_V, Lower (VI100_MIN_CONFIG_I)));

    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI, VI100_MAX_CONFIG_V, -defConfigI, VI100_MIN_CONFIG_V, VI100_DEF_CONFIG_I, Higher(VI100_MAX_CONFIG_V)));
    NEGATIVE(VI.SetConfig(dyanGangPinsA, VI_CONFIG_CONTINUOUS, defConfigI, VI100_MAX_CONFIG_V, -defConfigI, VI100_MIN_CONFIG_V, VI100_DEF_CONFIG_I, Lower (VI100_MIN_CONFIG_V)));

    NEGATIVE(VI.SetMeasureTriggerDelay(pins, Higher(VI100_MAX_MEASURE_TRIGGER_DELAY)));
    NEGATIVE(VI.SetMeasureTriggerDelay(pins, Lower (VI100_MIN_MEASURE_TRIGGER_DELAY)));

    // This test considers user constraints PinCurrent and PinVoltage in PinType
    NEGATIVE(VI.SetClampsI(pins, Higher(maxClampIMax)                                      ));
    NEGATIVE(VI.SetClampsI(pins, Lower (minClampIMax)                                      ));
    NEGATIVE(VI.SetClampsI(pins, Higher(maxClampIMax),         defClampImin                ));
    NEGATIVE(VI.SetClampsI(pins, Lower (minClampIMax),         defClampImin                ));
    NEGATIVE(VI.SetClampsI(pins, defClampImax,                 Higher(maxClampIMin)        ));
    NEGATIVE(VI.SetClampsI(pins, defClampImax,                 Lower (minClampIMin)        ));

    NEGATIVE(VI.SetClampsV(pins, Higher(VI100_MAX_CLAMPV_MAX), VI100_DEF_CLAMPV_MIN        ));
    NEGATIVE(VI.SetClampsV(pins, Lower (VI100_MIN_CLAMPV_MAX), VI100_DEF_CLAMPV_MIN        ));
    NEGATIVE(VI.SetClampsV(pins, VI100_DEF_CLAMPV_MAX,         Higher(VI100_MAX_CLAMPV_MIN)));
    NEGATIVE(VI.SetClampsV(pins, VI100_DEF_CLAMPV_MAX,         Lower (VI100_MIN_CLAMPV_MIN)));

    // This test considers user constraints PinCurrent and PinVoltage in PinType
    double forceRange = Lower(Lower(VI100_DEF_FORCE_VRANGE));
    FloatM1D nonScalarforceVRangeM1D(nPins);
    FloatM1D defForceVM1D(nPins, VI100_DEF_FORCEV);
    FloatM1D defClampImaxM1D(nPins, defClampImax);
    FillArrayWith2Values(nonScalarforceVRangeM1D, 0, nPins, Higher(VI100_MAX_FORCE_VRANGE), Lower(VI100_MIN_FORCE_VRANGE));
    NEGATIVE(VI.Force(pins, VI_FORCE_V, Higher(forceRange),       forceRange,                      defClampImax                              )); // force > requested force range (rather than promoted range)
    NEGATIVE(VI.Force(pins, VI_FORCE_V, Higher(VI100_MAX_FORCEV), VI100_MAX_FORCE_VRANGE,          defClampImax                              )); // force out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_V, Lower (VI100_MIN_FORCEV), VI100_MIN_FORCE_VRANGE,          defClampImax                              )); // force out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_V, VI100_DEF_FORCEV,         Higher(VI100_MAX_FORCE_VRANGE),  defClampImax                              )); // range out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_V, VI100_DEF_FORCEV,         Lower (VI100_MIN_FORCE_VRANGE),  defClampImax                              )); // range out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_V, defForceVM1D,             nonScalarforceVRangeM1D,         defClampImaxM1D                           )); // non-scalar range out of range, for GCOV
    NEGATIVE(VI.Force(pins, VI_FORCE_V, VI100_DEF_FORCEV,         VI100_DEF_FORCE_VRANGE,          Higher(maxClampIMax)                      )); // iclamp out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_V, VI100_DEF_FORCEV,         VI100_DEF_FORCE_VRANGE,          Lower (minClampIMax)                      )); // iclamp out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_V, VI100_DEF_FORCEV,         VI100_DEF_FORCE_VRANGE,          defClampImax,         Higher(maxClampIMin))); // iclamp out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_V, VI100_DEF_FORCEV,         VI100_DEF_FORCE_VRANGE,          defClampImax,         Lower (minClampIMin))); // iclamp out of range

    forceRange = Lower(Lower(defForceIRange));
    // run VI_COMP_MIN_RISE_TIME type for GCOV
    VERBOSE(VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, VI100_DEF_COMPENSATION_VCLOAD));
    NEGATIVE(VI.Force(pins, VI_FORCE_I, Higher(forceRange), forceRange,             VI100_DEF_CLAMPV_MAX                                      )); // force > requested force range (rather than promoted range)
    VERBOSE(VI.SetBandwidthV(pins, VI100_DEF_COMPENSATION_TYPE, VI100_DEF_COMPENSATION_VCLOAD));
    NEGATIVE(VI.Force(pins, VI_FORCE_I, Higher(maxForceI),  maxForceIRange,         VI100_DEF_CLAMPV_MAX                                      )); // force out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_I, Lower (minForceI),  minForceIRange,         VI100_DEF_CLAMPV_MAX                                      )); // force out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_I, VI100_DEF_FORCEI,   Higher(maxForceIRange), VI100_DEF_CLAMPV_MAX                                      )); // range out of constraint
    NEGATIVE(VI.Force(pins, VI_FORCE_I, VI100_DEF_FORCEI,   Lower (minForceIRange), VI100_DEF_CLAMPV_MAX                                      )); // range out of constraint
    NEGATIVE(VI.Force(pins, VI_FORCE_I, VI100_DEF_FORCEI,   defForceIRange,         Higher(VI100_MAX_CLAMPV_MAX)                              )); // vclamp out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_I, VI100_DEF_FORCEI,   defForceIRange,         Lower (VI100_MIN_CLAMPV_MAX)                              )); // vclamp out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_I, VI100_DEF_FORCEI,   defForceIRange,         VI100_DEF_CLAMPV_MAX,         Higher(VI100_MAX_CLAMPV_MIN))); // vclamp out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_I, VI100_DEF_FORCEI,   defForceIRange,         VI100_DEF_CLAMPV_MAX,         Lower (VI100_MIN_CLAMPV_MIN))); // vclamp out of range

    // No need to test non-scalar condition on ranges and clamps, since they are handled in default Validate methods.
    forceRange = Lower(Lower(VI100_DEF_FORCE_VRANGE));
    NEGATIVE(VI.Force(pins, VI_FORCE_V, MakeNonScalarFloat(VI100_DEF_FORCEV, SITE_2, Higher(forceRange)),       forceRange,             defClampImax)); // SITE_2, force > requested force range (rather than promoted range)
    NEGATIVE(VI.Force(pins, VI_FORCE_V, MakeNonScalarFloat(VI100_DEF_FORCEV, SITE_2, Higher(VI100_MAX_FORCEV)), VI100_MAX_FORCE_VRANGE, defClampImax)); // SITE_2, force out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_V, MakeNonScalarFloat(VI100_DEF_FORCEV, SITE_2, Lower (VI100_MIN_FORCEV)), VI100_MAX_FORCE_VRANGE, defClampImax)); // SITE_2, force out of range

    forceRange = Lower(Lower(defForceIRange));
    NEGATIVE(VI.Force(pins, VI_FORCE_I, MakeNonScalarFloat(VI100_DEF_FORCEI, SITE_2, Higher(forceRange)), forceRange,     VI100_DEF_CLAMPV_MAX)); // SITE_2, force > requested force range (rather than promoted range)
    NEGATIVE(VI.Force(pins, VI_FORCE_I, MakeNonScalarFloat(VI100_DEF_FORCEI, SITE_2, Higher(maxForceI)),  maxForceIRange, VI100_DEF_CLAMPV_MAX)); // SITE_2, force out of range
    NEGATIVE(VI.Force(pins, VI_FORCE_I, MakeNonScalarFloat(VI100_DEF_FORCEI, SITE_2, Lower (minForceI)),  minForceIRange, VI100_DEF_CLAMPV_MAX)); // SITE_2, force out of range

    forceRange = Lower(Lower(defForceIRange));
    NEGATIVE(VI.ForceI(pins, Higher(forceRange), forceRange            )); // force > requested force range (rather than promoted range)
    NEGATIVE(VI.ForceI(pins, Higher(maxForceI)                         )); // force out of range
    NEGATIVE(VI.ForceI(pins, Lower (minForceI),  minForceIRange        )); // force out of range
    NEGATIVE(VI.ForceI(pins, VI100_DEF_FORCEI,   Higher(maxForceIRange))); // range out of constraint
    NEGATIVE(VI.ForceI(pins, minForceI,          Lower (minForceIRange))); // range out of constraint

    forceRange = Lower(Lower(VI100_DEF_FORCE_VRANGE));
    NEGATIVE(VI.ForceV(pins, Higher(forceRange),       forceRange                    )); // force > requested range (rather than promoted range)
    NEGATIVE(VI.ForceV(pins, Higher(VI100_MAX_FORCEV)                                )); // force out of range
    NEGATIVE(VI.ForceV(pins, Lower (VI100_MIN_FORCEV), VI100_MIN_FORCE_VRANGE        )); // force out of range
    NEGATIVE(VI.ForceV(pins, VI100_DEF_FORCEV,         Higher(VI100_MAX_FORCE_VRANGE))); // range out of constraint
    NEGATIVE(VI.ForceV(pins, VI100_MIN_FORCEV,         Lower (VI100_MIN_FORCE_VRANGE))); // range out of constraint

    // No need to test non-scalar condition on ranges and clamps, since they are handled in default Validate methods.
    forceRange = Lower(Lower(defForceIRange));
    NEGATIVE(VI.ForceI(pins, MakeNonScalarFloat(VI100_DEF_FORCEI, SITE_2, Higher(forceRange)),            forceRange             )); // SITE_2, force > requested force range (rather than promoted range)
    NEGATIVE(VI.ForceI(pins, MakeNonScalarFloat(VI100_DEF_FORCEI, SITE_2, Higher(maxForceI))                                     )); // SITE_2, force out of range
    NEGATIVE(VI.ForceI(pins, MakeNonScalarFloat(VI100_DEF_FORCEI, SITE_2, Lower (minForceI))                                     )); // SITE_2, force out of range
    NEGATIVE(VI.ForceV(pins, MakeNonScalarFloat(VI100_DEF_FORCEV, SITE_2, Higher(VI100_DEF_FORCE_VRANGE)), VI100_DEF_FORCE_VRANGE)); // SITE_2, force > requested force range (rather than promoted range)
    NEGATIVE(VI.ForceV(pins, MakeNonScalarFloat(VI100_DEF_FORCEV, SITE_2, Higher(VI100_MAX_FORCEV))                              )); // SITE_2, force out of range
    NEGATIVE(VI.ForceV(pins, MakeNonScalarFloat(VI100_DEF_FORCEV, SITE_2, Lower (VI100_MIN_FORCEV))                              )); // SITE_2, force out of range

    NEGATIVE(VI.SetMeasureDelay(pins, Higher(VI100_MAX_MEASURE_DELAY)));
    NEGATIVE(VI.SetMeasureDelay(pins, Lower (VI100_MIN_MEASURE_DELAY)));

    NEGATIVE(VI.SetMeasureIRange(pins, Higher(maxMeasIRange)));
    NEGATIVE(VI.SetMeasureIRange(pins, Lower (minMeasIRange)));

    NEGATIVE(VI.SetMeasureIRange(pins, Lower (defClampImax) * 0.1));
    NEGATIVE(VI.SetMeasureIRange(pins, Higher(defClampImin) * 0.1));

    NEGATIVE(VI.SetMeasureSamples(pins, Higher(VI100_MAX_MEASURE_SAMPLES)));
    NEGATIVE(VI.SetMeasureSamples(pins, Lower (VI100_MIN_MEASURE_SAMPLES) ));

    NEGATIVE(VI.SetMeasureVRange(pins, Higher(VI100_MAX_MEASURE_VRANGE)));
    NEGATIVE(VI.SetMeasureVRange(pins, Lower (VI100_MIN_MEASURE_VRANGE)));

    NEGATIVE(VI.SetSamplesAverageCount(pins, Higher(VI100_MAX_SAMPLES_AVG_COUNT)));
    NEGATIVE(VI.SetSamplesAverageCount(pins, Lower (VI100_MIN_SAMPLES_AVG_COUNT)));

    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,   VI_MEASURE_AVERAGE, Higher(VI100_MAX_FORCE_VRANGE), VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY                                            ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,   VI_MEASURE_AVERAGE, Lower (VI100_MIN_FORCE_VRANGE), VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY                                            ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,   VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         Higher(VI100_MAX_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                            ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,   VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         Lower (VI100_MIN_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                            ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,   VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         Higher(VI100_MAX_MEASURE_DELAY)                                    ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,   VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         Lower (VI100_MIN_MEASURE_DELAY)                                    ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,   VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Higher(VI100_MAX_SAMPLES_AVG_COUNT)));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V,   VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Lower (VI100_MIN_SAMPLES_AVG_COUNT)));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I,   VI_MEASURE_AVERAGE, defMeasIRange         ,         Higher(VI100_MAX_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                              ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I,   VI_MEASURE_AVERAGE, defMeasIRange         ,         Lower (VI100_MIN_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                              ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I,   VI_MEASURE_AVERAGE, defMeasIRange         ,         VI100_DEF_MEASURE_SAMPLES,         Higher(VI100_MAX_MEASURE_DELAY)                                      ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I,   VI_MEASURE_AVERAGE, defMeasIRange         ,         VI100_DEF_MEASURE_SAMPLES,         Lower (VI100_MIN_MEASURE_DELAY)                                      ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I,   VI_MEASURE_AVERAGE, defMeasIRange         ,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Higher(VI100_MAX_SAMPLES_AVG_COUNT) ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I,   VI_MEASURE_AVERAGE, defMeasIRange         ,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Lower (VI100_MIN_SAMPLES_AVG_COUNT) ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, Higher(VI100_MAX_FORCE_VRANGE), VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY                                             ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, Lower (VI100_MIN_FORCE_VRANGE), VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY                                             ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         Higher(VI100_MAX_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                             ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         Lower (VI100_MIN_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                             ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         Higher(VI100_MAX_MEASURE_DELAY)                                     ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         Lower (VI100_MIN_MEASURE_DELAY)                                     ));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Higher(VI100_MAX_SAMPLES_AVG_COUNT)));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, VI100_DEF_FORCE_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Lower (VI100_MIN_SAMPLES_AVG_COUNT)));

    VIMeasureModeM1D measureModeM1D (nPins, VI_MEASURE_AVERAGE       );
    FloatM1D         rangeM1D       (nPins, VI100_DEF_FORCE_VRANGE   );
    UnsignedM1D      sampleM1D      (nPins, VI100_DEF_MEASURE_SAMPLES);
    FloatM1D         delayM1D       (nPins);
    FillArrayWith2Values(delayM1D, 0, nPins, Lower(VI100_MIN_MEASURE_DELAY), Higher(VI100_MAX_MEASURE_DELAY));
    VI.ClearMeasurements(pins);
    NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V_I, measureModeM1D, rangeM1D, sampleM1D, delayM1D));

    if (measPins.GetNumPins() > 0 && refPins.GetNumPins() > 0) {
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF,   VI_MEASURE_AVERAGE, Higher(VI100_MAX_MEASURE_DIFF_VRANGE), VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY                                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF,   VI_MEASURE_AVERAGE, Lower(VI100_MIN_MEASURE_DIFF_VRANGE),  VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY                                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF,   VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         Higher(VI100_MAX_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF,   VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         Lower (VI100_MIN_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF,   VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         Higher(VI100_MAX_MEASURE_DELAY)                                    ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF,   VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         Lower (VI100_MIN_MEASURE_DELAY)                                    ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF,   VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Higher(VI100_MAX_SAMPLES_AVG_COUNT)));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF,   VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Lower (VI100_MIN_SAMPLES_AVG_COUNT)));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE, Higher(VI100_MAX_MEASURE_DIFF_VRANGE), VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY                                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE, Lower(VI100_MIN_MEASURE_DIFF_VRANGE),  VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY                                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         Higher(VI100_MAX_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         Lower (VI100_MIN_MEASURE_SAMPLES), VI100_DEF_MEASURE_DELAY                                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         Higher(VI100_MAX_MEASURE_DELAY)                                    ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         Lower (VI100_MIN_MEASURE_DELAY)                                    ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Higher(VI100_MAX_SAMPLES_AVG_COUNT)));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_I_VDIFF, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE,         VI100_DEF_MEASURE_SAMPLES,         VI100_DEF_MEASURE_DELAY,         Lower (VI100_MIN_SAMPLES_AVG_COUNT)));
    }

    // Waveform parameters
    {
        StringS waveform("NegativeTestWaveform");

        // Invalid sample count, loop count, VRange, sample rate that exceed upper limits
        VERBOSE (VI.DefineRampWaveform   (waveform, pins, 0.0, 0.01, Higher(VI100_MAX_WAVEFORM_SAMPLE), VI_FORCE_V));
        VERBOSE (VI.SetWaveformLoopCount (waveform, Higher(VI100_MAX_WAVEFORM_LOOP_COUNT)));
        VERBOSE (VI.SetWaveformRange     (waveform, Higher(VI100_MAX_FORCE_VRANGE)));
        VERBOSE (VI.SetWaveformSampleRate(waveform, Higher(VI100_MAX_WAVEFORM_SAMPLE_RATE+1)));
        NEGATIVE(VI.LoadWaveform         (waveform));
        VERBOSE (VI.SelectWaveform       (waveform, pins));
        VERBOSE (VI.DeleteWaveform       (waveform));
        VERBOSE (VI.DefineRampWaveform   (waveform, pins, 0.0, 0.01, VI100_DEF_WAVEFORM_SAMPLE, VI_FORCE_V));
        VERBOSE (VI.LoadWaveform         (waveform));
        VERBOSE (VI.SelectWaveform       (waveform, pins));
        VERBOSE (VI.SetWaveformLoopCount (waveform, Higher(VI100_MAX_WAVEFORM_LOOP_COUNT)));
        VERBOSE (VI.SetWaveformSampleRate(waveform, Higher(VI100_MAX_WAVEFORM_SAMPLE_RATE+1)));
        NEGATIVE(VI.PrepareWaveform      ());
        VERBOSE (VI.DeleteWaveform       (waveform));

        // Invalid sample count, loop count, VRange, sample rate that are under lower limits
        VERBOSE (VI.DefineRampWaveform   (waveform, pins, 0.0, 0.01, Lower((int)VI100_MIN_WAVEFORM_SAMPLE), VI_FORCE_V));
        VERBOSE (VI.SetWaveformLoopCount (waveform, Lower ((int)VI100_MIN_WAVEFORM_LOOP_COUNT)));
        VERBOSE (VI.SetWaveformRange     (waveform, Lower (VI100_MIN_FORCE_VRANGE)));
        VERBOSE (VI.SetWaveformSampleRate(waveform, Lower (VI100_MIN_WAVEFORM_SAMPLE_RATE)));
        NEGATIVE(VI.LoadWaveform         (waveform));
        VERBOSE (VI.SelectWaveform       (waveform, pins));
        VERBOSE (VI.DeleteWaveform       (waveform));
        VERBOSE (VI.DefineRampWaveform   (waveform, pins, 0.0, 0.01, VI100_DEF_WAVEFORM_SAMPLE, VI_FORCE_V));
        VERBOSE (VI.LoadWaveform         (waveform));
        VERBOSE (VI.SelectWaveform       (waveform, pins));
        VERBOSE (VI.SetWaveformLoopCount (waveform, Lower ((int)VI100_MIN_WAVEFORM_LOOP_COUNT)));
        VERBOSE (VI.SetWaveformSampleRate(waveform, Lower (VI100_MIN_WAVEFORM_SAMPLE_RATE)));
        NEGATIVE(VI.PrepareWaveform      ());
        VERBOSE (VI.DeleteWaveform       (waveform));

        // Invalid IRange that exceeds the upper limit
        VERBOSE (VI.ForceI(pins, 0));
        VERBOSE (VI.DefineRampWaveform(waveform, pins, 0.0, 500e-6, VI100_MIN_WAVEFORM_SAMPLE, VI_FORCE_I));
        VERBOSE (VI.SetWaveformRange  (waveform, Higher(maxForceIRange)));
        NEGATIVE(VI.LoadWaveform      (waveform));
        VERBOSE (VI.SelectWaveform    (waveform, pins));
        NEGATIVE(VI.PrepareWaveform   ());
        VERBOSE (VI.DeleteWaveform    (waveform));
        VERBOSE (VI.ForceV            (pins, 0));
        VERBOSE (VI.SetMeasureVRange  (pins, VI100_DEF_MEASURE_VRANGE));

        // Invalid IRange that is under the lower limit
        VERBOSE (VI.ForceI(pins, 0));
        VERBOSE (VI.DefineRampWaveform(waveform, pins, 0.0, 500e-6, VI100_MIN_WAVEFORM_SAMPLE, VI_FORCE_I));
        VERBOSE (VI.SetWaveformRange  (waveform, Lower(minForceIRange)));
        NEGATIVE(VI.LoadWaveform      (waveform));
        VERBOSE (VI.SelectWaveform    (waveform, pins));
        NEGATIVE(VI.PrepareWaveform   ());
        VERBOSE (VI.DeleteWaveform    (waveform));
        VERBOSE (VI.ForceV            (pins, 0));
        VERBOSE (VI.SetMeasureVRange  (pins, VI100_DEF_MEASURE_VRANGE));

        // Invalid sample count for triangle waveform
        VERBOSE (VI.DefineTriangleWaveform(waveform, pins, 0.0, 0.01, VI100_MAX_WAVEFORM_SAMPLE + 2, VI_FORCE_V));
        NEGATIVE(VI.LoadWaveform          (waveform));
        VERBOSE (VI.SelectWaveform        (waveform, pins));
        // We don't have chances to test invalid sample count for triangle waveform in PrepareWaveform()
        // NEGATIVE(VI.PrepareWaveform       ());
        VERBOSE (VI.DeleteWaveform        (waveform));

        VERBOSE (VI.DefineTriangleWaveform(waveform, pins, 0.0, 0.01, (int)VI100_MIN_WAVEFORM_SAMPLE - 2, VI_FORCE_V));
        NEGATIVE(VI.LoadWaveform         (waveform));
        VERBOSE (VI.SelectWaveform        (waveform, pins));
        // We don't have chances to test invalid sample count for triangle waveform in PrepareWaveform()
        // NEGATIVE(VI.PrepareWaveform       ());
        VERBOSE (VI.DeleteWaveform        (waveform));

        // Sine Waveform SampleRate (1.024e+06 = Frequency * Samples) exceeds upper limits
        VERBOSE (VI.DefineSineWaveform(waveform, pins, 1, 0, 1000, 0, 1024));
        NEGATIVE(VI.LoadWaveform      (waveform));
        VERBOSE (VI.DeleteWaveform    (waveform));

        // Sine Waveform SampleRate is under lower limits
        VERBOSE (VI.DefineSineWaveform(waveform, pins, 1, 0, 2, 0, VI100_MIN_WAVEFORM_SAMPLE));
        NEGATIVE(VI.LoadWaveform      (waveform));
        VERBOSE (VI.DeleteWaveform    (waveform));
    }

    NEGATIVE(VI.SetBandwidth(pins, VI100_MAX_BANDWIDTH + 1.0e-10)); // 1.0e-12 is not big enough to tell the difference
    NEGATIVE(VI.SetBandwidth(pins, Lower(VI100_MIN_BANDWIDTH)   ));

    NEGATIVE(VI.SetBandwidthV(pins, VI100_DEF_COMPENSATION_TYPE, Higher(VI100_MAX_COMPENSATION_VCLOAD)));
    NEGATIVE(VI.SetBandwidthV(pins, VI100_DEF_COMPENSATION_TYPE, Lower (VI100_MIN_COMPENSATION_VCLOAD)));

    // FIXME: need to test VI.SetTransientLimits

    NEGATIVE(VI.SetTimeout(Higher(VI100_MAX_TIMEOUT)));
    NEGATIVE(VI.SetTimeout(Lower (VI100_MIN_TIMEOUT)));

    // Tests for rails
    // Balanced (-25V to  +25V)
    // Negative (-45V to    0V, including 0V)
    // Positive (  0V to  +45V, including 0V)
    // High     (  0V to +100V, including 0V)
    NEGATIVE(VI.SetRailsV(pins, Higher(VI100_MAX_RAIL_VMAX), -46, VI_RAILS_POSITIVE));
    NEGATIVE(VI.SetRailsV(pins, Lower (VI100_MIN_RAIL_VMIN), -45, VI_RAILS_POSITIVE));
    NEGATIVE(VI.SetRailsV(pins, Higher(VI100_MAX_RAIL_VMAX), VI100_MAX_RAIL_VMIN        ));
    NEGATIVE(VI.SetRailsV(pins, VI100_MIN_RAIL_VMAX        , Lower (VI100_MIN_RAIL_VMIN)));
    NEGATIVE(VI.SetRailsV(pins, -2.0,  2.0                   )); // max < min

    // Tests for the force values and rails
    VERBOSE (VI.SetRailsV(pins,  VI100_BALANCED_RAIL_VMAX, VI100_BALANCED_RAIL_VMIN, VI_RAILS_BALANCED));
    NEGATIVE(VI.ForceV   (pins,  26.0,  30.0                   ));
    VERBOSE (VI.SetRailsV(pins,  VI100_NEGATIVE_RAIL_VMAX, VI100_NEGATIVE_RAIL_VMIN, VI_RAILS_NEGATIVE));
    NEGATIVE(VI.ForceV   (pins,  26.0,  30.0                   ));
    VERBOSE (VI.SetRailsV(pins,  VI100_POSITIVE_RAIL_VMAX, VI100_POSITIVE_RAIL_VMIN, VI_RAILS_POSITIVE));
    NEGATIVE(VI.ForceV   (pins, -20.0, -10.0                   ));

    subTestHeader("Negative tests that Irange 500mA is not allowed when EN100 is enabled");
    {
        const double testingV (Higher(VI100_POSITIVE_RAIL_VMAX    ));
        const double testingI (GetGangCurrent(0.5)                 );
        const double clampImax(GetGangCurrent(0.0)                 );
        const double clampImin(GetGangCurrent(0.0)                 );
        const double clampVmax(std::min(0.5 , VI100_DEF_CLAMPV_MAX));
        const double clampVmin(std::max(-0.5, VI100_DEF_CLAMPV_MIN));

        // set rails back to default, automatic mode
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pins));

        // set Irange to 500mA and forceV
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.ForceI    (pinsA, VI100_DEF_FORCEI, testingI));
        VERBOSE(VI.SetClampsI(pinsB, clampImax, clampImin));
        VERBOSE(VI.ForceV    (pinsA, 0));

        // negative test of calls that would cause EN100=1 when Irange is already 500mA
        NEGATIVE(VI.SetRailsV (pinsA, testingV, VI100_DEF_RAIL_VMIN));

        // set Irange to 500mA and forceI
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.ForceI    (pinsA, VI100_DEF_FORCEI, testingI ));

        // negative test of calls that would cause EN100=1 when Irange is already 500mA
        NEGATIVE(VI.SetClampsV(pinsB, testingV, VI100_DEF_CLAMPV_MIN ));
        NEGATIVE(VI.ForceV(pinsA, testingV));
        NEGATIVE(VI.Force(pinsB, VI_FORCE_V, testingV, testingV, clampImax           ));
        NEGATIVE(VI.Force(pinsA, VI_FORCE_V, testingV, testingV, clampImax, clampImin));

        // set Irange back to default
        VERBOSE(VI.ForceI(pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE));

        // negative test of calls that would case EN100=1 and Irange=500mA simultaneously
        NEGATIVE(VI.Force(pinsA, VI_FORCE_V, testingV, testingV, testingI                , clampImax, clampImin, UTL_VOID));
        NEGATIVE(VI.Force(pinsB, VI_FORCE_I, 0       , testingI, testingV                , clampVmin                     ));
        NEGATIVE(VI.Force(pinsA, VI_FORCE_I, testingI, testingI, testingV                , clampVmin                     ));
        NEGATIVE(VI.Force(pinsB, VI_FORCE_I, testingI, testingI, VI100_DEF_MEASURE_VRANGE, clampVmin                     ));

        NEGATIVE(VI.Force(pinsA, VI_FORCE_V, testingV , testingV , -testingI               , clampImax, clampImin, UTL_VOID));
        NEGATIVE(VI.Force(pinsB, VI_FORCE_I, 0        , -testingI, testingV                , clampVmin                     ));
        NEGATIVE(VI.Force(pinsA, VI_FORCE_I, -testingI, -testingI, testingV                , clampVmin                     ));
        NEGATIVE(VI.Force(pinsB, VI_FORCE_I, -testingI, -testingI, VI100_DEF_MEASURE_VRANGE, clampVmin                     ));

        // set to expert rails mode, EN100=1
        VERBOSE(VI.SetClampsV(pins, clampVmax, clampVmin));
        VERBOSE(VI.SetRailsV(pins, testingV, VI100_DEF_RAIL_VMIN));

        // negative test of calls that would set Irange to 500mA when EN100 is already enabled in expert mode
        NEGATIVE(VI.ForceI(pinsA, 0         , testingI                                ));
        NEGATIVE(VI.Force (pinsB, VI_FORCE_I, 0       , testingI, clampVmax, clampVmin));
        NEGATIVE(VI.ForceI(pinsA, testingI                                            ));
        NEGATIVE(VI.Force (pinsB, VI_FORCE_I, testingI, testingI, clampVmax, clampVmin));

        NEGATIVE(VI.ForceI(pinsA, 0         , -testingI                                ));
        NEGATIVE(VI.Force (pinsB, VI_FORCE_I, 0        , -testingI, clampVmax, clampVmin));
        NEGATIVE(VI.ForceI(pinsA, testingI                                            ));
        NEGATIVE(VI.Force (pinsB, VI_FORCE_I, -testingI, -testingI, clampVmax, clampVmin));

        // enasure in FV
        VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));

        // negative test of measure API's calls that would set Irange to 500mA when EN100 is already enabled
        NEGATIVE(VI.SetMeasureIRange(pinsA, testingI));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasure    (pinsB, VI_MEASURE_I, VI_MEASURE_AVERAGE, testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasure    (pinsA, VI_MEASURE_I, VI_MEASURE_AVERAGE, testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY, VI100_DEF_SAMPLES_AVG_COUNT));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasure    (pinsB, VI_MEASURE_I, VI_MEASURE_SAMPLES, testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasure    (pinsA, VI_MEASURE_I, VI_MEASURE_SAMPLES, testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY, VI100_DEF_SAMPLES_AVG_COUNT));

        NEGATIVE(VI.SetMeasureIRange(pinsA, -testingI));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasure    (pinsB, VI_MEASURE_I, VI_MEASURE_AVERAGE, -testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasure    (pinsA, VI_MEASURE_I, VI_MEASURE_AVERAGE, -testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY, VI100_DEF_SAMPLES_AVG_COUNT));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasure    (pinsB, VI_MEASURE_I, VI_MEASURE_SAMPLES, -testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY                            ));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasure    (pinsA, VI_MEASURE_I, VI_MEASURE_SAMPLES, -testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY, VI100_DEF_SAMPLES_AVG_COUNT));

        // NOTE: Follow the online help notes for ForceI in regards to ForceIRange and MeasureIrange.
        // For SetMeasureIRange and StartMeasure, under FI mode, the MeasureIRange setting will be ignored (no-op). So no error will happen.
        // // ensure in FI
        // VERBOSE(VI.ForceI(pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE));

        // // negative test of measure API's calls that would set Irange to 500mA when EN100 is already enabled
        // NEGATIVE(VI.SetMeasureIRange(pinsA, testingI));
        // VI.ClearMeasurements(pins);
        // NEGATIVE(VI.StartMeasure    (pinsB, VI_MEASURE_I, VI_MEASURE_AVERAGE, testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY                            ));
        // VI.ClearMeasurements(pins);
        // NEGATIVE(VI.StartMeasure    (pinsA, VI_MEASURE_I, VI_MEASURE_AVERAGE, testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY, VI100_DEF_SAMPLES_AVG_COUNT));
        // VI.ClearMeasurements(pins);
        // NEGATIVE(VI.StartMeasure    (pinsB, VI_MEASURE_I, VI_MEASURE_SAMPLES, testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY                            ));
        // VI.ClearMeasurements(pins);
        // NEGATIVE(VI.StartMeasure    (pinsA, VI_MEASURE_I, VI_MEASURE_SAMPLES, testingI, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY, VI100_DEF_SAMPLES_AVG_COUNT));

        // // set back to FV mode
        // NEGATIVE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));

        // back to defaults
        VERBOSE(VI.ForceI(pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE));
        VERBOSE(VI.SetClampsI(pins, defClampImax, defClampImin));
        VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetClampsV(pins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN));
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pins));
        VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX, VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN, VI.GetRailVmin(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(pins)));
    }

    subTestHeader("Test supported API's with set illegal pins and reference pins to verify the generated error messages");
    {
        // at least 4 pairs
        if (measPins.GetNumPins() > 3 && refPins.GetNumPins() > 3) {
            const PinML reversePins        (measPins[0] + refPins[0]);
            const PinML reverseRefPins     (refPins[0]  + measPins[0]);
            const PinML crossSegmentPins   ("vi100_32_pin1_A");
            const PinML crossSegmentRefPins("vi100_32_pin17_A");

            subTestHeader("VI.StartMeasureDiff API");
            {
                // Pins and RefPins are not the same number of pins
                VI.ClearMeasurements(pins);
                NEGATIVE(VI.StartMeasureDiff(measPins, refPins[0], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE));

                // Non-adjacent Pins and RefPins
                VI.ClearMeasurements(pins);
                NEGATIVE(VI.StartMeasureDiff(measPins[0] + measPins[1], refPins[2] + refPins[3], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE));

                // Pin pair reverse
                VI.ClearMeasurements(pins);
                NEGATIVE(VI.StartMeasureDiff(reversePins, reverseRefPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE));

                // Crossing segments for Pins and RefPins
                VI.ClearMeasurements(crossSegmentPins);
                VI.ClearMeasurements(crossSegmentRefPins);
                NEGATIVE(VI.StartMeasureDiff(crossSegmentPins, crossSegmentRefPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE));
            }

            subTestHeader("VI.MeasureVDiffAverage API");
            {
                FloatM1D resultM1D(measPins.GetNumPins(), 0.0);

                // Pins and RefPins are not the same number of pins
                NEGATIVE(VI.MeasureVdiffAverage(measPins, refPins[0], resultM1D, 0.0));

                // Non-adjacent Pins and RefPins
                NEGATIVE(VI.MeasureVdiffAverage(measPins[0] + measPins[1], refPins[2] + refPins[3], resultM1D, 0.0));

                // Pin pair reverse
                NEGATIVE(VI.MeasureVdiffAverage(reversePins, reverseRefPins, resultM1D, 0.0));

                // Crossing segments for Pins and RefPins
                NEGATIVE(VI.MeasureVdiffAverage(crossSegmentPins, crossSegmentRefPins, resultM1D, 0.0));
            }

            subTestHeader("VI.MeasureVDiffSamples API");
            {
                FloatM2D resultM2D(measPins.GetNumPins(), 0.0);
                // Pins and RefPins are not the same number of pins
                NEGATIVE(VI.MeasureVdiffSamples(measPins, refPins[0], resultM2D, 0.0));

                // Non-adjacent Pins and RefPins
                NEGATIVE(VI.MeasureVdiffSamples(measPins[0] + measPins[1], refPins[2] + refPins[3], resultM2D, 0.0));

                // Pin pair reverse
                NEGATIVE(VI.MeasureVdiffSamples(reversePins, reverseRefPins, resultM2D, 0.0));

                // Crossing segments for Pins and RefPins
                NEGATIVE(VI.MeasureVdiffSamples(crossSegmentPins, crossSegmentRefPins, resultM2D, 0.0));
            }
        }
    }

    //----------------------------------------------------------------------------
    subTestHeader("Test connect API's in forbidden or inappropriate ways to verify the generated error messages");
    {
        // call to VI.Connect() for both port A and B of the same channel
        NEGATIVE(VI.Connect  (pins,  VI_TO_DUT,     VI_MODE_LOCAL ));
        NEGATIVE(VI.Connect  (pins,  VI_TO_DUT,     VI_MODE_REMOTE));
        NEGATIVE(VI.Connect  (pins,  VI_TO_DUT,     VI_MODE_VM    ));

        // call VI.ConnectDZ() for both port A/B of the same channel
        NEGATIVE(VI.ConnectDZ(pins,  VI_MODE_LOCAL ));
        NEGATIVE(VI.ConnectDZ(pins,  VI_MODE_REMOTE));
    }

    subTestHeader("Test APIs that will report an error if A+B was requested with different values to verify the generated error messages");
    {
        int const numPins (pins.GetNumPins() );
        int const numPinsA(pinsA.GetNumPins());
        int const numPinsB(pinsB.GetNumPins());

        // Call to VI.Gate() with different gate state between the ports of a same channel
        VIGateStateM1D gateStateM1D (numPins );
        FillArray(gateStateM1D, { {numPinsA, VI_GATE_ON}
                                , {numPinsB, VI_GATE_OFF_LOZ}});
        NEGATIVE(VI.Gate(pins, gateStateM1D));
        FillArray(gateStateM1D, { {numPinsA, VI_GATE_OFF_LOZ}
                                , {numPinsB, VI_GATE_ON}});
        NEGATIVE(VI.Gate(pins, gateStateM1D));
        FillArray(gateStateM1D, { {numPinsA, VI_GATE_ON}
                                , {numPinsB, VI_GATE_OFF_HIZ}});
        NEGATIVE(VI.Gate(pins, gateStateM1D));
        FillArray(gateStateM1D, { {numPinsA, VI_GATE_OFF_HIZ}
                                , {numPinsB, VI_GATE_ON}});
        NEGATIVE(VI.Gate(pins, gateStateM1D));
        FillArray(gateStateM1D, { {numPinsA, VI_GATE_OFF_LOZ}
                                , {numPinsB, VI_GATE_OFF_HIZ}});
        NEGATIVE(VI.Gate(pins, gateStateM1D));

        // Call to VI.SetBandwidth() with different value between the ports of a same channel
        FloatM1D frequencyM1D(numPins);
        FillArray(frequencyM1D, { {numPinsA, 5.0e3}
                                , {numPinsB, 80.0e3}});
        NEGATIVE(VI.SetBandwidth(pins, frequencyM1D));

        VICompensationTypeM1D comptypeM1D(numPins, VI100_DEF_COMPENSATION_TYPE);
        FloatM1D capacitanceM1D(numPins, VI100_DEF_COMPENSATION_VCLOAD);

        FillArray(capacitanceM1D, { {numPinsA, 30.0e-6}
                                  , {numPinsB, 40.0e-6}});
        NEGATIVE(VI.SetBandwidthV(pins, comptypeM1D, capacitanceM1D));
        FillArray(capacitanceM1D, 0, numPins, VI100_DEF_COMPENSATION_VCLOAD);
        FillArray(comptypeM1D, { {numPinsA, VI_COMP_MIN_OVERSHOOT}
                               , {numPinsB, VI_COMP_MIN_RISE_TIME}});
        NEGATIVE(VI.SetBandwidthV(pins, comptypeM1D, capacitanceM1D));

        // Call to VI.Force(VI_FORCE_I), VI.ForceI() with different value between the ports of a same channel
        const double forceIValue   (5e-6);
        const double forceIValueB  (6e-6);
        const double forceIRng     (50e-6);
        const double forceIRngB    (500e-6);
        const double measVRng      (10);
        const double measVRngB     (8);
        const double clampVMaxValue(0);
        const double clampVMinValue(0);
        FloatM1D forceIValueMD     (numPins, forceIValue);
        FloatM1D forceIRangeM1D    (numPins, forceIRng);
        FloatM1D measVRangeM1D     (numPins, measVRng);
        FloatM1D clampVMaxM1D      (numPins, clampVMaxValue);
        FloatM1D clampVMinM1D      (numPins, clampVMinValue);
        FillArray(forceIValueMD, { {numPinsA, forceIValue}
                                 , {numPinsB, forceIValueB}});
        NEGATIVE(VI.Force(pins, VI_FORCE_I, forceIValueMD, forceIRangeM1D, measVRangeM1D, clampVMaxM1D, clampVMinM1D, UTL_VOID));
        FillArray(forceIValueMD, 0, numPins, forceIValue);
        FillArray(forceIRangeM1D, { {numPinsA, forceIRng}
                                  , {numPinsB, forceIRngB}});
        NEGATIVE(VI.Force(pins, VI_FORCE_I, forceIValueMD, forceIRangeM1D, measVRangeM1D, clampVMaxM1D, clampVMinM1D, UTL_VOID));
        FillArray(forceIRangeM1D, 0, numPins, forceIRng);
        FillArray(measVRangeM1D, { {numPinsA, measVRng}
                                 , {numPinsB, measVRngB}});
        NEGATIVE(VI.Force(pins, VI_FORCE_I, forceIValueMD, forceIRangeM1D, measVRangeM1D, clampVMaxM1D, clampVMinM1D, UTL_VOID));
        FillArray(measVRangeM1D, 0, numPins, measVRng);
        FillArray(clampVMaxM1D, { {numPinsA, clampVMaxValue}
                                , {numPinsB, Higher(clampVMaxValue)}});
        FillArray(clampVMinM1D, { {numPinsA, clampVMinValue}
                                , {numPinsB, Lower(clampVMinValue)}});
        NEGATIVE(VI.Force(pins, VI_FORCE_I, forceIValueMD, forceIRangeM1D, measVRangeM1D, clampVMaxM1D, clampVMinM1D, UTL_VOID));

        FillArray(forceIValueMD, { {numPinsA, forceIValue}
                                 , {numPinsB, forceIValueB}});
        NEGATIVE(VI.ForceI(pins, forceIValueMD));
        FillArray(forceIValueMD, 0, numPins, forceIValue);
        FillArray(forceIRangeM1D, { {numPinsA, forceIRng}
                                  , {numPinsB, forceIRngB}});
        NEGATIVE(VI.ForceI(pins, forceIValueMD, forceIRangeM1D));

        // Call to VI.Force(VI_FORCE_V), VI.ForceV() with different value between the ports of a same channel
        const double forceVValue    (2.5e-3);
        const double forceVValueB   (4.5e-3);
        const double forceVRng      (2.5);
        const double forceVRngB     (5);
        const double measIRng       (500e-6);
        const double measIRngB      (5.5e-3);
        const double clampIMaxValue (450e-6);
        const double clampIMaxValueB(300e-6);
        const double clampIMinValue (-450e-6);
        const double clampIMinValueB(-300e-6);
        FloatM1D forceVValueMD     (numPins, forceVValue);
        FloatM1D forceVRangeM1D    (numPins, forceVRng);
        FloatM1D measIRangeM1D     (numPins, measIRng);
        FloatM1D clampIMaxM1D      (numPins, clampIMaxValue);
        FloatM1D clampIMinM1D      (numPins, clampIMinValue);
        FillArray(forceVValueMD, { {numPinsA, forceVValue}
                                 , {numPinsB, forceVValueB}});
        NEGATIVE(VI.Force(pins, VI_FORCE_V, forceVValueMD, forceVRangeM1D, measIRangeM1D, clampIMaxM1D, clampIMinM1D, UTL_VOID));
        FillArray(forceVValueMD, 0, numPins, forceVValue);
        FillArray(forceVRangeM1D, { {numPinsA, forceVRng}
                                  , {numPinsB, forceVRngB}});
        NEGATIVE(VI.Force(pins, VI_FORCE_V, forceVValueMD, forceVRangeM1D, measIRangeM1D, clampIMaxM1D, clampIMinM1D, UTL_VOID));
        FillArray(forceVRangeM1D, 0, numPins, forceVRng);
        FillArray(measIRangeM1D, { {numPinsA, measIRng}
                                 , {numPinsB, measIRngB}});
        NEGATIVE(VI.Force(pins, VI_FORCE_V, forceVValueMD, forceVRangeM1D, measIRangeM1D, clampIMaxM1D, clampIMinM1D, UTL_VOID));
        FillArray(measIRangeM1D, 0, numPins, measIRng);
        FillArray(clampIMaxM1D, { {numPinsA, clampIMaxValue}
                                , {numPinsB, clampIMaxValueB}});
        FillArray(clampIMinM1D, { {numPinsA, clampIMinValue}
                                , {numPinsB, clampIMinValueB}});
        NEGATIVE(VI.Force(pins, VI_FORCE_V, forceVValueMD, forceVRangeM1D, measIRangeM1D, clampIMaxM1D, clampIMinM1D, UTL_VOID));

        FillArray(forceVValueMD, { {numPinsA, forceVValue}
                                 , {numPinsB, forceVValueB}});
        NEGATIVE(VI.ForceV(pins, forceVValueMD));
        FillArray(forceVValueMD, 0, numPins, forceVValue);
        FillArray(forceVRangeM1D, { {numPinsA, forceVRng}
                                  , {numPinsB, forceVRngB}});
        NEGATIVE(VI.ForceV(pins, forceVValueMD, forceVRangeM1D));

        // Call to VI.SetMeasureDelay() with different value between the ports of a same channel
        FloatM1D delayM1D(numPins);
        FillArray(delayM1D, { {numPinsA, 1.2e-6}
                            , {numPinsB, 1.5e-6}});
        NEGATIVE(VI.SetMeasureDelay(pins, delayM1D));
        NEGATIVE(VI.SetMeasureDelay(pins, delayM1D, static_cast<FloatM>(UTL_VOID), VI_MEASURE_V));
        NEGATIVE(VI.SetMeasureDelay(pins, delayM1D, static_cast<FloatM>(UTL_VOID), VI_MEASURE_VDIFF));

        // Call to VI.SetMeasureVRange() with different value between the ports of a same channel
        FloatM1D measureVRangeM1D(numPins);
        FillArray(measureVRangeM1D, { {numPinsA, 1.25}
                                    , {numPinsB, 2.5}});
        NEGATIVE(VI.SetMeasureVRange(pins, measureVRangeM1D));

        const int numPairPins(measPins.GetNumPins());
        FloatM1D measurediffVRangeM1D(numPairPins);
        FillArray(measurediffVRangeM1D, { {measPins.GetNumPins(), 1.25}
                                        , {numPairPins - measPins.GetNumPins(), 2.5}});
        NEGATIVE(VI.SetMeasureVRange(measPins, refPins, measurediffVRangeM1D));

        // Call to VI.StartMeasure(), VI.StartMeasureDiff with different MeasureVRange value between the ports of a same channel
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V, VIMeasureModeM1D(numPins, VI_MEASURE_AVERAGE), measureVRangeM1D, UnsignedM1D(numPins, VI100_DEF_MEASURE_SAMPLES), FloatM1D(numPins, VI100_DEF_MEASURE_DELAY), FloatM1D(numPins, VI100_DEF_SAMPLES_AVG_COUNT)));
        VI.ClearMeasurements(measPins);
        NEGATIVE(VI.StartMeasureDiff(measPins, refPins, VI_MEASURE_VDIFF, VIMeasureModeM1D(numPairPins, VI_MEASURE_AVERAGE), measurediffVRangeM1D, UnsignedM1D(numPairPins, VI100_DEF_MEASURE_SAMPLES), FloatM1D(numPairPins, VI100_DEF_MEASURE_DELAY_MVD), FloatM1D(numPairPins, VI100_DEF_SAMPLES_AVG_COUNT)));

        // Call to VI.ManageAlarms() with different value between the ports of a same channel
        UnsignedM1D AlarmMaskSet(numPins, VI_ALARM_NONE);
        UnsignedM1D AlarmUnmaskSet(nPins, VI_ALARM_NONE);
        FillArray(AlarmMaskSet, { {numPinsA, VI_ALARM_CLAMP}
                                , {numPinsB, VI_ALARM_TEMP}});
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
        AlarmMaskSet = FloatM1D(numPins, VI_ALARM_NONE);
        FillArray(AlarmUnmaskSet, { {numPinsA, VI_ALARM_CLAMP}
                                  , {numPinsB, VI_ALARM_TEMP}});
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

        // back to defaults
        // NEGATIVE(VI.Force(pins, VI_FORCE_I, forceIValueMD, forceIRangeM1D, measVRangeM1D, clampVMaxM1D, clampVMinM1D, UTL_VOID))
        // for different A/B MeasureVRange still changes Force type to ForceI, due to the behavior on the generic layer. So need to setback to default ForceV type.
        VERBOSE(VI.ForceI(pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE));
        VERBOSE(VI.SetClampsI(pins, defClampImax, defClampImin));
        VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetClampsV(pins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN));
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
    }

    subTestHeader("Negative test for using same pin in VI.StartMeasureDiff() with different avgCount and measureDelay");
    if (measPins.GetNumPins() > 2 && refPins.GetNumPins() > 2) {
        // at least 3 pairs
        PinML const& pair1_3_meas(measPins[0] + refPins[2]);
        PinML const& pair1_3_ref (refPins[0] + measPins[2]);
        PinML const& pair2_3_meas(refPins[1] + measPins[2]);
        PinML const& pair2_3_ref (measPins[1] + refPins[2]);
        const int numPairPins (pair1_3_meas.GetNumPins());
        VIMeasureModeM1D measureModeM1D(numPairPins, VI_MEASURE_AVERAGE);
        FloatM1D vRangeM1D(numPairPins, VI100_DEF_MEASURE_DIFF_VRANGE);
        UnsignedM1D sampleCount(numPairPins, 500);
        UnsignedM1D pair1_3_avgCount(numPairPins, 10);
        UnsignedM1D pair2_3_avgCount(numPairPins);
        FloatM1D pair1_3_dly(numPairPins, 60e-6);
        FloatM1D pair2_3_dly(numPairPins);

        FillArrayWith2Values(pair1_3_avgCount, 0, numPairPins, (unsigned)10, (unsigned)20);
        FillArrayWith2Values(pair2_3_avgCount, 0, numPairPins, (unsigned)50, (unsigned)20);
        FillArrayWith2Values(pair1_3_dly, 0, numPairPins, 60e-6, 120e-6);
        FillArrayWith2Values(pair2_3_dly, 0, numPairPins, 250e-6, 120e-6);

        VI.ClearMeasurements(pins);
        VERBOSE(VI.StartMeasureDiff(pair1_3_meas, pair1_3_ref, VI_MEASURE_I_VDIFF, measureModeM1D, vRangeM1D, sampleCount, pair1_3_dly));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(pair2_3_meas, pair2_3_ref, VI_MEASURE_I_VDIFF, measureModeM1D, vRangeM1D, sampleCount, pair2_3_dly));
        VI.ClearMeasurements(pins);
        VERBOSE(VI.StartMeasureDiff(pair1_3_meas, pair1_3_ref, VI_MEASURE_I_VDIFF, measureModeM1D, vRangeM1D, sampleCount, pair1_3_dly, pair1_3_avgCount));
        VI.ClearMeasurements(pins);
        NEGATIVE(VI.StartMeasureDiff(pair2_3_meas, pair2_3_ref, VI_MEASURE_I_VDIFF, measureModeM1D, vRangeM1D, sampleCount, pair1_3_dly, pair2_3_avgCount));
    }

    subTestHeader("Negative test for same bit is set in AlarmMask & AlarmUnmask");
    {
        std::vector<unsigned> const AlarmTestSet = {
            VI_ALARM_CLAMP_MAX,
            VI_ALARM_CLAMP_MIN,
            VI_ALARM_CLAMP,
            VI_ALARM_TEMP,
            VI_ALARM_MEASURE_OVERFLOW,
            VI_ALARM_MEASURE_UNDERFLOW,
            VI_ALARM_KELVIN_LOW,
            VI_ALARM_KELVIN_HIGH,
            VI_ALARM_TRIGGER,
            VI_ALARM_MEASURE_TRIGGER,
            VI_ALARM_SOURCE_TRIGGER,
            VI_ALARM_OVERCURRENT
        };

        for (auto const& test : AlarmTestSet) {
            UnsignedM1D AlarmMaskSet = UnsignedM1D(nPins, VI_ALARM_ALLBITS & (~VI_ALARM_GATE));
            UnsignedM1D AlarmUnmaskSet = UnsignedM1D(nPins, test);
            NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
        }
    }

    UnsignedM1D AlarmMaskGet;
    UnsignedM1D AlarmUnmaskGet;

    subTestHeader("Negative test for bit is set in AlarmMask & that Alarm is not maskable");
    {
        RestoreExtendedValidation restoreExtendedValidation;
        setExtendedValidation(true);

        AlarmMaskSet = UnsignedM1D(nPins, VI_ALARM_GATE);
        AlarmUnmaskSet = UnsignedM1D(nPins, VI_ALARM_NONE);
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_MASK), AlarmMaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_UNMASK), AlarmUnmaskGet));
    }

    subTestHeader("Negative ManageAlarms() test for bits set in AlarmMask & that Alarm are conflict");
    {
        AlarmMaskSet = UnsignedM1D(nPins, VI_ALARM_CLAMP);
        AlarmUnmaskSet = UnsignedM1D(nPins, VI_ALARM_CLAMP_MIN);
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_MASK), AlarmMaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_UNMASK), AlarmUnmaskGet));

        AlarmMaskSet = UnsignedM1D(nPins, VI_ALARM_CLAMP_MAX);
        AlarmUnmaskSet = UnsignedM1D(nPins, VI_ALARM_CLAMP);
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_MASK), AlarmMaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_UNMASK), AlarmUnmaskGet));

        AlarmMaskSet = UnsignedM1D(nPins, VI_ALARM_TRIGGER);
        AlarmUnmaskSet = UnsignedM1D(nPins, VI_ALARM_MEASURE_TRIGGER);
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_MASK), AlarmMaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_UNMASK), AlarmUnmaskGet));

        AlarmMaskSet = UnsignedM1D(nPins, VI_ALARM_SOURCE_TRIGGER);
        AlarmUnmaskSet = UnsignedM1D(nPins, VI_ALARM_TRIGGER);
        NEGATIVE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_MASK), AlarmMaskGet));
        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(nPins, VI100_DEF_ALARM_UNMASK), AlarmUnmaskGet));
    }

    if (gangFactor > 1) {
        subTestHeader("Negative test for using ganged pin in VI.TestKelvin");
        const int numPins(pinsA.GetNumPins());
        VITestKelvinResultStruct results;
        FloatM2D simMVM2D(2, numPins);
        results.TestResultHigh = TMResultM1D(numPins);
        results.TestResultLow = TMResultM1D(numPins);
        results.MeasureVoltage = FloatM2D(2, numPins);
        VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_REMOTE));
        NEGATIVE(VI.TestKelvin(pinsA, results, simMVM2D));
        VERBOSE(VI.Disconnect(pinsA));
    }

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_NEGATIVE_SEQ_RECORDING
//------------------------------------------------------------------------------
// Negative sequence recording
//------------------------------------------------------------------------------
TEST(NegativeSeqRecording)
{
    PrintTestName();

    // Run with non ganged
    if (gangFactor != 1) {
        dprintf("Skipping %s\n", __CLASS_NAME__.c_str());
        return;
    }

    const PinML& pins(pinMainA);
    const PinML& dyanGangPins (pinGangableAB);
    const PinML& dyanGangPinsA(pinGangableA );
    const PinML& dyanGangPinsB(pinGangableB );
    int const numPins(pins.GetNumPins());
    const StringS notDefSyncRef("MySyncRef1");
    StringS waveform("MyWaveform");

    CHECK(pins.Valid());
    CHECK(PrepSyncTable("MySyncTable"));

    subTestHeader("SEQ recording incompatible API's");

    VERBOSE(SEQ.DeleteAll());
    VERBOSE(SEQ.BeginRecording("VI100_VI_Negative_Seq_Test"));

    //Initialization
    subTestHeader("Initialization");
    NEGATIVE(VI.Initialize (pins));

    //Ganging Configuration
    subTestHeader("Ganging Configuration");
    NEGATIVE(VI.SetConfig(dyanGangPins, VI_CONFIG_CONTINUOUS, VI100_DEF_CONFIG_I, VI100_MAX_CONFIG_V));
    NEGATIVE(VI.SetConfigIndependent(dyanGangPins));

    // Connection
    subTestHeader("Connection");
    NEGATIVE(VI.Connect      (pins, VI_DISCONNECTED, VI_MODE_LOCAL));
    NEGATIVE(VI.ConnectDZ    (pins, VI_MODE_REMOTE                ));
    NEGATIVE(VI.Disconnect   (pins                                ));
    NEGATIVE(VI.Gate         (pins, VI_GATE_OFF_LOZ               ));
    NEGATIVE(VI.SetSwitchMode(pins, VI_SWITCH_AUTO                ));

    // Trigger
    subTestHeader("Trigger");
    NEGATIVE(VI.ConnectMeasureTrigger   (pins, VI_TRIGGER_START, notDefSyncRef));
    NEGATIVE(VI.ConnectSourceTrigger    (pins, VI_TRIGGER_START, notDefSyncRef));
    NEGATIVE(VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START               ));
    NEGATIVE(VI.DisconnectSourceTrigger (pins, VI_TRIGGER_START               ));
    NEGATIVE(VI.SetMeasureTriggerDelay  (pins, VI100_DEF_MEASURE_TRIGGER_DELAY));

    // Clamp
    subTestHeader("Clamp");
    NEGATIVE(VI.SetClampsI(pins, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
    NEGATIVE(VI.SetClampsV(pins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN));

    // Force
    subTestHeader("Force");
    NEGATIVE(VI.Force (pins, VI_FORCE_V,      VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN));
    NEGATIVE(VI.Force (pins, VI_FORCE_I,      VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
    NEGATIVE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
    NEGATIVE(VI.ForceI(pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE));

    //Measure
    subTestHeader("Measure");
    NEGATIVE(VI.ClearMeasurements     (pins                                               ));
    NEGATIVE(VI.InitializeMeasure     (pins                                               ));
    FloatM1D    resultOfMeasAverage;
    FloatM2D    resultOfMeasSamples;
    FloatM      simulatedValue;
    subTestHeader("Measure I Average");
    NEGATIVE(VI.MeasureIAverage       (pins, resultOfMeasAverage,       simulatedValue    ));
    subTestHeader("Measure I Samples");

    NEGATIVE(VI.MeasureISamples       (pins, resultOfMeasSamples,       simulatedValue    ));
    subTestHeader("Measure V Average");

    NEGATIVE(VI.MeasureVAverage       (pins, resultOfMeasAverage,       simulatedValue    ));
    subTestHeader("Measure Vdiff Average");

    NEGATIVE(VI.MeasureVdiffAverage   (pins, pins, resultOfMeasAverage, simulatedValue    ));
    subTestHeader("Measure Vdiff Samples");

    NEGATIVE(VI.MeasureVdiffSamples   (pins, pins, resultOfMeasSamples, simulatedValue    ));
    subTestHeader("Measure V Samples");

    NEGATIVE(VI.MeasureVSamples       (pins, resultOfMeasSamples,       simulatedValue    ));
    FloatM1D    resultOfReadAverage;
    UnsignedM1D resultOfReadCount;
    FloatM      resultOfReadGanged;
    FloatM2D    resultOfReadSamples;
    NEGATIVE(VI.ReadMeasureAverage    (pins, resultOfReadAverage,       simulatedValue    ));
    NEGATIVE(VI.ReadMeasureCount      (pins, resultOfReadCount,         simulatedValue    ));
    NEGATIVE(VI.ReadMeasureGanged     (pins, resultOfReadGanged,        UTL_VOID          ));
    NEGATIVE(VI.ReadMeasureSamples    (pins, resultOfReadSamples,       simulatedValue    ));
    NEGATIVE(VI.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE                               ));
    NEGATIVE(VI.SetMeasureDelay       (pins, VI100_DEF_MEASURE_DELAY                       ));
    NEGATIVE(VI.SetMeasureIRange      (pins, VI100_DEF_MEASURE_IRANGE                      ));
    NEGATIVE(VI.SetMeasureMethod      (      MEASURE_PARALLEL                             ));
    NEGATIVE(VI.SetMeasureSamples     (pins, VI100_DEF_MEASURE_SAMPLES                     ));
    NEGATIVE(VI.SetMeasureVRange      (pins, VI100_DEF_MEASURE_VRANGE                      ));
    NEGATIVE(VI.SetSamplesAverageCount(pins, VI100_DEF_SAMPLES_AVG_COUNT                   ));
    NEGATIVE(VI.StartMeasure          (pins, VI_MEASURE_V,              VI_MEASURE_AVERAGE));
    NEGATIVE(VI.StartMeasureDiff      (pins, pins, VI_MEASURE_V,        VI_MEASURE_AVERAGE));

    // Ammeter and Load Compensation
    subTestHeader("Ammeter and Load Compensation");
    NEGATIVE(VI.SetAmmeterCompensation(pins, VI100_DEF_AMMETERCOMPENSATION_STATE));
    NEGATIVE(VI.SetBandwidth          (pins, VI100_DEF_BANDWIDTH));
    NEGATIVE(VI.SetBandwidthV         (pins, VI_COMP_MIN_OVERSHOOT, VI100_DEF_COMPENSATION_VCLOAD));
    NEGATIVE(VI.SetDefaultBandwidth   (pins));

    // Waveform
    subTestHeader("Waveform");
    // NOTE: No corresponding properties for VI.DefineWaveform, VI.SelectWaveform, VI.SetWaveformLoopCount, VI.SetWaveformRange, and VI.SetWaveformSampleRate.
    NEGATIVE(VI.StartWaveform        (pins));
    NEGATIVE(VI.StopWaveform         (pins));
    NEGATIVE(VI.LoadWaveform         (waveform));
    NEGATIVE(VI.PrepareWaveform      ());
    NEGATIVE(VI.DeleteWaveform       (waveform));
    NEGATIVE(VI.DeleteAllWaveforms   ());

#if TEST_TRANSIENT // FIXME: deferred until transient sprint
    // Transient Detect
    subTestHeader("Transient Detect");
    NEGATIVE(VI.DisableTransientDetect(pins));
    NEGATIVE(VI.EnableTransientDetect (pins));
    NEGATIVE(VI.SetTransientLimits    (pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, VI100_DEF_TRANSIENT_HIGH_LIMIT, VI100_DEF_TRANSIENT_LOW_LIMIT));
#endif
    // Miscellaneous
    subTestHeader("Miscellaneous");
    NEGATIVE(VI.EnableAutomaticRails(pins));
    NEGATIVE(VI.ReadAlarms          (pins));
    NEGATIVE(VI.SetAccuracy         (pins, VI100_DEF_ACCURACY_MODE));
    NEGATIVE(VI.SetRailsV           (pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN, VI100_DEF_RAILS_MODE));
    NEGATIVE(VI.SetTimeout          (      VI100_DEF_TIMEOUT));
    NEGATIVE(VI.Wait                (pins));
    UnsignedM1D AlarmMaskSet(numPins, VI100_DEF_ALARM_MASK);
    UnsignedM1D AlarmUnmaskSet(numPins, VI100_DEF_ALARM_UNMASK);
    NEGATIVE(VI.ManageAlarms        (pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
    UnsignedM1D AlarmMaskGet;
    UnsignedM1D AlarmUnmaskGet;
    NEGATIVE(VI.ManageAlarms        (pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
    UnsignedM1D MyAlarmCondition;
    NEGATIVE(VI.ManageAlarms        (pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(numPins, VI_ALARM_TEMP), MyAlarmCondition));
    StringM1D MyAlarmDlogString;
    NEGATIVE(VI.ManageAlarms        (pins, VI_ALARM_ACTION_GET_DLOG_STR, IntM1D(numPins, VI_ALARM_GATE), MyAlarmDlogString));
    NEGATIVE(VI.ManageAlarms        (pins, VI_ALARM_ACTION_DISPLAY_REPORT));
    NEGATIVE(VI.GetAlarmMask        (pins));

    VERBOSE(SEQ.EndRecording());
    VERBOSE(SEQ.DeleteAll());

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_GANG_REGISTER
//------------------------------------------------------------------------------
// Test values of the registers related to gang
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(GangRegister)
{
    PrintTestName();

    uint32_t constexpr GANG_NONE        (0);
    uint32_t constexpr GANG_MASTER      (0);
    uint32_t constexpr GANG_SLAVE_OF_CH1(1); // slave of ch1 in bank
    uint32_t constexpr GANG_SLAVE_OF_CH3(3); // slave of ch3 in bank
    uint32_t constexpr FV_MODE_FV       (1);
    uint32_t constexpr FV_MODE_FI       (0);
    int      constexpr BANK_CH1         (1);
    int      constexpr BANK_CH3         (3);
    int      constexpr NUM_CHANNEL_PER_BANK(4);

    {
        const PinML& pins(pinMainAB);

        // check non-ganged or static ganged master pins
        if (gangFactor < 2) {
            // check non-ganged pins
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_NONE  },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV }
            }));
        } else {
            // check master pins
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
            }));

            // check slave pins
            const StaticGangedSlaveResource rsrcStaticSlave(pins, gangFactor);
            rsrcStaticSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
                int const& channelId(LTXC::VI100_SUP_LIB::VI100ConfigSupport::getRelChannelId(rsrcMaster));
                uint32_t const expRegGang(((channelId % NUM_CHANNEL_PER_BANK) == BANK_CH1) ? GANG_SLAVE_OF_CH1 : GANG_SLAVE_OF_CH3);
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                    { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , expRegGang },
                    { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
                }));
            });
        }
    }

    // NOTE: dynamic ganging is tested in TEST(SetConfig)
    subTestHeader("Dynamic ganging is tested in TEST(SetConfig)");

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_CONNECT
//------------------------------------------------------------------------------
// TEST Connection APIs
//------------------------------------------------------------------------------
TEST(Connect)
{
    PrintTestName();

    const PinML& pinsA     (pinMainA             );
    const PinML& pinsB     (pinMainB             );
    const PinML& pinsAB    (pinMainAB            );
    const int    numPinsA  (pinsA.GetNumPins()   );
    const int    numPinsB  (pinsB.GetNumPins()   );
    const int    numPinsAB (pinsAB.GetNumPins()  );
    VISwitchModeM1D  switchModeSet     (numPinsA );
    VISwitchModeM1D  switchModeSetAB   (numPinsAB);
    VIGateStateM1D   gateStateSet      (numPinsA );
    VIGateStateM1D   gateStateSetAB    (numPinsAB);
    VIConnectModeM1D connectDZModeSet  (numPinsA );
    VIConnectModeM1D connectDZModeSetAB(numPinsAB);
    VIConnectModeM1D connectModeSet    (numPinsA );
    VIConnectModeM1D connectModeSetAB  (numPinsAB);
    VIConnectPathM1D connectPathSet    (numPinsA );
    VIConnectPathM1D connectPathSetAB  (numPinsAB);

    // Connect DZ
    VERBOSE(VI.ConnectDZ (pinsA, VI_MODE_REMOTE));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.ConnectDZ (pinsB, VI_MODE_LOCAL));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_OFF_LOZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));

    // Scalar test for VI.Connect(), VI.Gate(), VI.Disconnect()
    VERBOSE(VI.SetSwitchMode (pinsB, VI_SWITCH_HOT));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.SetSwitchMode (pinsA, VI_SWITCH_AUTO));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_OFF_LOZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));

    VERBOSE(VI.Gate (pinsA, VI_GATE_ON));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_ON,      VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Gate (pinsA, VI_GATE_OFF_LOZ));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_OFF_LOZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Gate (pinsA, VI_GATE_ON));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_ON,      VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Gate (pinsA, VI_GATE_OFF_HIZ));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_OFF_HIZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Gate (pinsA, VI_GATE_ON));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_ON,      VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));

    VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_ON,      VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_TO_DUT      }));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_ON,      VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_VM));
    // FW overridden gate state to Gate Off HiZ, and cached value remains unchanged
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_ON,      VI_MODE_REMOTE, VI_MODE_VM,     VI_TO_DUT      }));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_ON,      VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_ON,      VI_MODE_REMOTE, VI_MODE_REMOTE, VI_TO_DUT      }));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_ON,      VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));

    VERBOSE(VI.SetSwitchMode (pinsB, VI_SWITCH_HOT));
    VERBOSE_CHECK(checkEqual(pinsB, VI_SWITCH_HOT,  VI.GetSwitchMode(pinsB)));
    VERBOSE_CHECK(checkEqual(pinsA, VI_SWITCH_HOT,  VI.GetSwitchMode(pinsA)));

    VERBOSE(VI.Gate (pinsB, VI_GATE_OFF_LOZ));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_REMOTE, VI_TO_DUT      }));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Gate (pinsB, VI_GATE_ON));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_ON,      VI_MODE_REMOTE, VI_MODE_REMOTE, VI_TO_DUT      }));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_ON,      VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Gate (pinsB, VI_GATE_OFF_HIZ));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_HIZ, VI_MODE_REMOTE, VI_MODE_REMOTE, VI_TO_DUT      }));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_HIZ, VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Gate (pinsB, VI_GATE_ON));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_ON,      VI_MODE_REMOTE, VI_MODE_REMOTE, VI_TO_DUT      }));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_ON,      VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(VI.Gate (pinsB, VI_GATE_OFF_LOZ));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_REMOTE, VI_TO_DUT      }));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));

    VERBOSE(VI.Connect(pinsB, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_TO_DUT      }));
    VERBOSE(VI.Connect(pinsB, VI_TO_DUT, VI_MODE_VM));
    // FW overridden gate state to Gate Off HiZ, and cached value remains unchanged
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_VM,     VI_TO_DUT      }));
    VERBOSE(VI.Connect(pinsB, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_REMOTE, VI_TO_DUT      }));

    VERBOSE(VI.Disconnect(pinsB, true));
    VERBOSE(checkPinStatusWithExpectedValue(pinsA,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));
    VERBOSE(checkPinStatusWithExpectedValue(pinsB,  pinConnectStatusS{VI_SWITCH_HOT,  VI_GATE_OFF_LOZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));

    // Non-scalar test
    FillArrayWith2Values(switchModeSet,   0,        numPinsA, VI_SWITCH_HOT, VI_SWITCH_AUTO);
    FillArrayWith2Values(switchModeSetAB, 0,        numPinsA, VI_SWITCH_HOT, VI_SWITCH_AUTO);
    FillArrayWith2Values(switchModeSetAB, numPinsA, numPinsB, VI_SWITCH_HOT, VI_SWITCH_AUTO);
    FillArray(gateStateSetAB    , {{numPinsAB, VI_GATE_OFF_LOZ}});
    FillArray(connectDZModeSetAB, {{numPinsAB, VI_MODE_LOCAL}});
    FillArray(connectModeSetAB  , {{numPinsAB, VI_MODE_LOCAL}});
    FillArray(connectPathSetAB  , {{numPinsAB, VI_DISCONNECTED}});
    VERBOSE(VI.SetSwitchMode (pinsA, switchModeSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));

    FillArrayWith2Values (connectDZModeSet,   0,        numPinsA, VI_MODE_LOCAL, VI_MODE_REMOTE);
    FillArrayWith2Values (connectDZModeSetAB, 0,        numPinsA, VI_MODE_LOCAL, VI_MODE_REMOTE);
    FillArrayWith2Values (connectDZModeSetAB, numPinsA, numPinsB, VI_MODE_LOCAL, VI_MODE_REMOTE);
    VERBOSE(VI.ConnectDZ (pinsB, connectDZModeSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));

    FillArrayWith2Values (gateStateSet,   0,        numPinsA, VI_GATE_ON, VI_GATE_OFF_HIZ);
    FillArrayWith2Values (gateStateSetAB, 0,        numPinsA, VI_GATE_ON, VI_GATE_OFF_HIZ);
    FillArrayWith2Values (gateStateSetAB, numPinsA, numPinsB, VI_GATE_ON, VI_GATE_OFF_HIZ);
    VERBOSE(VI.Gate (pinsA, gateStateSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));
    FillArrayWith2Values (gateStateSet,   0,        numPinsA, VI_GATE_OFF_LOZ, VI_GATE_ON);
    FillArrayWith2Values (gateStateSetAB, 0,        numPinsA, VI_GATE_OFF_LOZ, VI_GATE_ON);
    FillArrayWith2Values (gateStateSetAB, numPinsA, numPinsB, VI_GATE_OFF_LOZ, VI_GATE_ON);
    VERBOSE(VI.Gate (pinsB, gateStateSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));
    FillArrayWith2Values (gateStateSet,   0,        numPinsA, VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ);
    FillArrayWith2Values (gateStateSetAB, 0,        numPinsA, VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ);
    FillArrayWith2Values (gateStateSetAB, numPinsA, numPinsB, VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ);
    VERBOSE(VI.Gate (pinsA, gateStateSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));

    FillArrayWith2Values (connectModeSet,     0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArrayWith2Values (connectModeSetAB,   0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArrayWith2Values (connectModeSetAB,   numPinsA, numPinsB, VI_MODE_LOCAL,   VI_MODE_LOCAL);
    FillArrayWith2Values (connectDZModeSetAB, 0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArrayWith2Values (connectDZModeSetAB, numPinsA, numPinsB, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArray           (connectPathSet,     0,        numPinsA, VI_TO_DUT);
    FillArrayWith2Values (connectPathSetAB,   0,        numPinsA, VI_TO_DUT,       VI_TO_DUT);
    FillArrayWith2Values (connectPathSetAB,   numPinsA, numPinsB, VI_DISCONNECTED, VI_DISCONNECTED);
    VERBOSE(VI.Connect (pinsA, connectPathSet, connectModeSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));
    FillArrayWith2Values (connectModeSet,     0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_VM);
    FillArrayWith2Values (connectModeSetAB,   0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_VM);
    FillArrayWith2Values (connectModeSetAB,   numPinsA, numPinsB, VI_MODE_LOCAL,   VI_MODE_LOCAL);
    FillArrayWith2Values (connectDZModeSetAB, 0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArrayWith2Values (connectDZModeSetAB, numPinsA, numPinsB, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    VERBOSE(VI.Connect (pinsA, connectPathSet, connectModeSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));
    FillArrayWith2Values (connectModeSet,     0,        numPinsA, VI_MODE_REMOTE,  VI_MODE_VM);
    FillArrayWith2Values (connectModeSetAB,   0,        numPinsA, VI_MODE_REMOTE,  VI_MODE_VM);
    FillArrayWith2Values (connectModeSetAB,   numPinsA, numPinsB, VI_MODE_LOCAL,   VI_MODE_LOCAL);
    FillArrayWith2Values (connectDZModeSetAB, 0,        numPinsA, VI_MODE_REMOTE,  VI_MODE_REMOTE);
    FillArrayWith2Values (connectDZModeSetAB, numPinsA, numPinsB, VI_MODE_REMOTE,  VI_MODE_REMOTE);
    VERBOSE(VI.Connect (pinsA, connectPathSet, connectModeSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));

    FillArrayWith2Values (connectModeSet,     0,        numPinsB, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArrayWith2Values (connectModeSetAB,   0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_LOCAL);
    FillArrayWith2Values (connectModeSetAB,   numPinsA, numPinsB, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArrayWith2Values (connectDZModeSetAB, 0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArrayWith2Values (connectDZModeSetAB, numPinsA, numPinsB, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArrayWith2Values (connectPathSetAB,   0,        numPinsA, VI_DISCONNECTED, VI_DISCONNECTED);
    FillArrayWith2Values (connectPathSetAB,   numPinsA, numPinsB, VI_TO_DUT,       VI_TO_DUT);
    VERBOSE(VI.Connect (pinsB, connectPathSet, connectModeSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));
    FillArrayWith2Values (connectModeSet,     0,        numPinsB, VI_MODE_LOCAL,   VI_MODE_VM);
    FillArrayWith2Values (connectModeSetAB,   0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_LOCAL);
    FillArrayWith2Values (connectModeSetAB,   numPinsA, numPinsB, VI_MODE_LOCAL,   VI_MODE_VM);
    FillArrayWith2Values (connectDZModeSetAB, 0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    FillArrayWith2Values (connectDZModeSetAB, numPinsA, numPinsB, VI_MODE_LOCAL,   VI_MODE_REMOTE);
    VERBOSE(VI.Connect (pinsB, connectPathSet, connectModeSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));
    FillArrayWith2Values (connectModeSet,     0,        numPinsB, VI_MODE_REMOTE,  VI_MODE_VM);
    FillArrayWith2Values (connectModeSetAB,   0,        numPinsA, VI_MODE_LOCAL,   VI_MODE_LOCAL);
    FillArrayWith2Values (connectModeSetAB,   numPinsA, numPinsB, VI_MODE_REMOTE,  VI_MODE_VM);
    FillArrayWith2Values (connectDZModeSetAB, 0,        numPinsA, VI_MODE_REMOTE,  VI_MODE_REMOTE);
    FillArrayWith2Values (connectDZModeSetAB, numPinsA, numPinsB, VI_MODE_REMOTE,  VI_MODE_REMOTE);
    VERBOSE(VI.Connect (pinsB, connectPathSet, connectModeSet));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusM1D{switchModeSetAB, gateStateSetAB, connectDZModeSetAB,  connectModeSetAB,  connectPathSetAB}));

    // Test for the last one wins style of switch mode
    VERBOSE(FillArray(switchModeSetAB, { {numPinsA, VI_SWITCH_AUTO}
                                       , {numPinsB, VI_SWITCH_HOT}}));
    VERBOSE(VI.SetSwitchMode(pinsAB, switchModeSetAB));
    VERBOSE_CHECK(checkEqual(pinsAB, VI_SWITCH_HOT, VI.GetSwitchMode(pinsAB)));
    VERBOSE(VI.SetSwitchMode((pinsB+pinsA), switchModeSetAB));
    VERBOSE_CHECK(checkEqual(pinsAB, VI_SWITCH_HOT, VI.GetSwitchMode(pinsAB)));

    // remove this subtest due to new a/b port rules.
    // Test for the last one wins style of connect DZ mode
    // VERBOSE(FillArray(connectDZModeSetAB, { {numPinsA, VI_MODE_LOCAL}
    //                                       , {numPinsB, VI_MODE_REMOTE}}));
    // VERBOSE(VI.ConnectDZ(pinsAB, connectDZModeSetAB));
    // VERBOSE_CHECK(checkEqual(pinsAB, VI_MODE_REMOTE, VI.GetConnectDZMode(pinsAB)));
    // VERBOSE(FillArray(connectDZModeSetAB, { {numPinsA, VI_MODE_REMOTE}
    //                                       , {numPinsB, VI_MODE_LOCAL}}));
    // VERBOSE(VI.ConnectDZ((pinsB+pinsA), connectDZModeSetAB));
    // VERBOSE_CHECK(checkEqual(pinsAB, VI_MODE_LOCAL, VI.GetConnectDZMode(pinsAB)));

    // Disconnect
    VERBOSE(VI.SetSwitchMode (pinsA, VI_SWITCH_AUTO));
    VERBOSE_CHECK(checkEqual(pinsAB, VI_SWITCH_AUTO, VI.GetSwitchMode(pinsAB)));
    VERBOSE(VI.Connect       (pinsA, VI_TO_DUT, VI_MODE_LOCAL)); // Make sure no channel is in VM mode
    VERBOSE(VI.Gate          (pinsA, VI_GATE_OFF_LOZ));
    VERBOSE_CHECK(checkEqual(pinsAB, VI_GATE_OFF_LOZ, VI.GetGateState(pinsAB)));
    VERBOSE(VI.Disconnect    (pinsAB, false));
    VERBOSE(checkPinStatusWithExpectedValue(pinsAB, pinConnectStatusS{VI_SWITCH_AUTO, VI_GATE_OFF_LOZ, VI_MODE_LOCAL, VI_MODE_LOCAL,  VI_DISCONNECTED}));

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_CONNECT_REGISTER
//------------------------------------------------------------------------------
// Test values of the registers related to the connect API's
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(ConnectRegister)
{
    PrintTestName();

    uint32_t constexpr GATE_OFF         (0);
    uint32_t constexpr GATE_ON          (1);
    uint32_t constexpr GATE_MODE_OFF_LOZ(0);
    uint32_t constexpr GATE_MODE_OFF_HIZ(1);
    uint32_t constexpr MODE_AUTO        (0);
    uint32_t constexpr MODE_HOT         (1);
    uint32_t constexpr CON_H_OPEN       (0);
    uint32_t constexpr CON_H_LOCAL      (1);
    uint32_t constexpr CON_H_REMOTE     (2);
    uint32_t constexpr CON_H_VM         (3);
    uint32_t constexpr CON_L_LOCAL      (0);
    uint32_t constexpr CON_L_REMOTE     (1);

    const PinML& pinsA   (pinMainA          );
    const PinML& pinsB   (pinMainB          );
    const PinML& pins    (pinMainAB         );
    const int    numPinsA(pinsA.GetNumPins());
    const int    numPinsB(pinsB.GetNumPins());
    const int    numPins (pins.GetNumPins() );
    const GangedSlaveResource rsrcSlaveA(pinsA, gangFactor);
    const GangedSlaveResource rsrcSlaveB(pinsB, gangFactor);

    VIGateStateM1D   gateStateM1D    (numPinsA);
    VISwitchModeM1D  switchModeM1D   (numPinsA);
    VIConnectPathM1D connectPathM1D  (numPinsA);
    VIConnectModeM1D connectModeM1D  (numPinsA);
    UnsignedM1D      regGateModeM1D  (numPins);
    UnsignedM1D      regSwitchModeM1D(numPins);
    UnsignedM1D      regConHM1D      (numPins);
    UnsignedM1D      regConLM1D      (numPins);
    // VI.Gate()
    VERBOSE(VI.Gate(pinsA, VI_GATE_ON));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON)); });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON)); });

    FillArrayWith2Values (gateStateM1D,          0, numPinsB, VI_GATE_OFF_LOZ  , VI_GATE_OFF_HIZ  );
    FillArrayWith2Values (regGateModeM1D,        0, numPinsA, GATE_MODE_OFF_LOZ, GATE_MODE_OFF_HIZ);
    FillArrayWith2Values (regGateModeM1D, numPinsA, numPinsB, GATE_MODE_OFF_LOZ, GATE_MODE_OFF_HIZ);
    VERBOSE(VI.Gate(pinsB, gateStateM1D));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF      ));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, regGateModeM1D));
    rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF                },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, regGateModeM1D[site][pinMLIndex] },
        }));
    });
    rsrcSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF                },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, regGateModeM1D[site][pinMLIndex] },
        }));
    });

    FillArrayWith2Values (gateStateM1D,          0, numPinsB, VI_GATE_OFF_HIZ  , VI_GATE_OFF_LOZ  );
    FillArrayWith2Values (regGateModeM1D,        0, numPinsA, GATE_MODE_OFF_HIZ, GATE_MODE_OFF_LOZ);
    FillArrayWith2Values (regGateModeM1D, numPinsA, numPinsB, GATE_MODE_OFF_HIZ, GATE_MODE_OFF_LOZ);
    VERBOSE(VI.Gate(pinsA, gateStateM1D));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF      ));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, regGateModeM1D));
    rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF                },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, regGateModeM1D[site][pinMLIndex] },
        }));
    });
    rsrcSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF                },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, regGateModeM1D[site][pinMLIndex] },
        }));
    });

    VERBOSE(VI.Gate(pinsB, VI_GATE_OFF_LOZ));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF         ));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ },
        }));
    });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ },
        }));
    });

    // VI.ConnectDZ()
    VERBOSE(VI.SetSwitchMode(pinsB, VI_SWITCH_AUTO));
    VERBOSE(VI.SetSwitchMode(pinsA, VI_SWITCH_HOT ));
    VERBOSE(VI.ConnectDZ    (pinsA, VI_MODE_REMOTE));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_HOT   ));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_HOT    },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE},
        }));
    });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_HOT    },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE},
        }));
    });

    FillArrayWith2Values (connectModeM1D,        0, numPinsB, VI_MODE_LOCAL, VI_MODE_REMOTE  );
    FillArrayWith2Values (regConLM1D,            0, numPinsA, CON_L_LOCAL  , CON_L_REMOTE);
    FillArrayWith2Values (regConLM1D,     numPinsA, numPinsB, CON_L_LOCAL  , CON_L_REMOTE);
    VERBOSE(VI.ConnectDZ(pinsA, connectModeM1D));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_HOT  ));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, regConLM1D));
    rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_HOT            },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, regConLM1D[site][pinMLIndex] },
        }));
    });
    rsrcSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_HOT            },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, regConLM1D[site][pinMLIndex] },
        }));
    });

    FillArrayWith2Values (switchModeM1D,           0, numPinsB, VI_SWITCH_AUTO, VI_SWITCH_HOT);
    FillArrayWith2Values (regSwitchModeM1D,        0, numPinsA, MODE_AUTO     , MODE_HOT     );
    FillArrayWith2Values (regSwitchModeM1D, numPinsA, numPinsB, MODE_AUTO     , MODE_HOT     );
    VERBOSE(VI.SetSwitchMode(pinsB, switchModeM1D ));
    VERBOSE(VI.ConnectDZ    (pinsA, VI_MODE_REMOTE));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , regSwitchModeM1D));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE    ));
    rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , regSwitchModeM1D[site][pinMLIndex] },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE              },
        }));
    });
    rsrcSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , regSwitchModeM1D[site][pinMLIndex] },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE              },
        }));
    });

    // remove this subtest due to new a/b port rules.
    //VI.ConnectDZ() last one win
    // VIConnectModeM1D connectDZModeM1D(numPins);
    // FillArray(connectDZModeM1D, { {numPinsA, VI_MODE_REMOTE}
    //                             , {numPinsB, VI_MODE_LOCAL}});
    // VERBOSE(VI.ConnectDZ(pins, connectDZModeM1D));
    // VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
    //     { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , regSwitchModeM1D                       },
    //     { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, UnsignedM1D(numPins, CON_L_LOCAL) },
    // }));
    // rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
    //     VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
    //         { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , regSwitchModeM1D[site][pinMLIndex] },
    //         { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_LOCAL              },
    //     }));
    // });
    // rsrcSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
    //     VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
    //         { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , regSwitchModeM1D[site][pinMLIndex] },
    //         { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_LOCAL              },
    //     }));
    // });

    // VI.Connect(), VI.Disconnect()
    VERBOSE(VI.Gate(pinsA, VI_GATE_ON)); // gate on
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON)); });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON)); });

    VERBOSE(VI.SetSwitchMode(pinsA, VI_SWITCH_HOT                ));
    VERBOSE(VI.ConnectDZ    (pinsA, VI_MODE_LOCAL)); // for applying Switch Mode
    VERBOSE(VI.ConnectDZ    (pinsA, VI_MODE_REMOTE)); // connectDZ port A
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
        { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_HOT   },
        { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE },
    }));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_HOT   },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE },
        }));
    });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_HOT},
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE },
        }));
    });

    VERBOSE(VI.SetSwitchMode(pinsB, VI_SWITCH_AUTO               ));
    VERBOSE(VI.Connect      (pinsA, VI_TO_DUT     , VI_MODE_LOCAL)); // connect port A
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
        { DUT_CONNECT_GATE , DUT_CONNECT_GATE_OFFSET , GATE_ON     },
        { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_AUTO   },
        { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_LOCAL },
    }));
    VERBOSE_CHECK(checkRegister(pinsA, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H, DUT_CONNECT_CON_H_OFFSET, CON_H_LOCAL));
    if (!isSim()) VERBOSE_CHECK(checkRegister(pinsB, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H, DUT_CONNECT_CON_H_OFFSET, CON_H_OPEN ));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE , DUT_CONNECT_GATE_OFFSET , GATE_ON     },
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_AUTO   },
            { DUT_CONNECT_CON_H, DUT_CONNECT_CON_H_OFFSET, CON_H_LOCAL },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_LOCAL },
        }));
    });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE , DUT_CONNECT_GATE_OFFSET , GATE_ON  },
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , MODE_AUTO},
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_LOCAL },
        }));
        if (!isSim()) VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H, DUT_CONNECT_CON_H_OFFSET, CON_H_OPEN ));
    });

    VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_HIZ)); // gate off HiZ
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
        { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
        { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_HIZ },
    }));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_HIZ },
        }));
    });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_HIZ },
        }));
    });

    regConHM1D.Resize(numPinsB);
    FillArrayWith2Values (connectModeM1D, 0, numPinsB, VI_MODE_REMOTE, VI_MODE_VM);
    FillArrayWith2Values (regConHM1D,     0, numPinsB, CON_H_REMOTE  , CON_H_VM  );
    connectPathM1D.Resize(numPinsB, VI_TO_DUT);
    VERBOSE(connectPathM1D.Resize(numPinsB, VI_TO_DUT));
    VERBOSE(VI.Connect(pinsB, connectPathM1D, connectModeM1D)); // connect port B
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
        { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
        { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_HIZ },
        { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , MODE_AUTO   },
        { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , CON_L_REMOTE },
    }));
    if (!isSim()) VERBOSE_CHECK(checkRegister(pinsA, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN       ));
    VERBOSE_CHECK(checkRegister(pinsB, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , regConHM1D       ));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_HIZ },
            { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , MODE_AUTO         },
            { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , CON_L_REMOTE      },
        }));
        if (!isSim()) VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN       ));
    });
    rsrcSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF            },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_HIZ   },
            { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , MODE_AUTO           },
            { DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , regConHM1D[site][pinMLIndex] },
            { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , CON_L_REMOTE        },
        }));
    });

    regConLM1D.Resize(numPinsA);
    FillArrayWith2Values (switchModeM1D,           0, numPinsA, VI_SWITCH_AUTO, VI_SWITCH_HOT);
    FillArrayWith2Values (connectModeM1D,          0, numPinsA, VI_MODE_LOCAL , VI_MODE_VM   );
    FillArray(connectPathM1D, {{numPinsA, VI_TO_DUT}});
    FillArrayWith2Values (regConHM1D,              0, numPinsA, CON_H_LOCAL   , CON_H_VM    );
    FillArrayWith2Values (regConLM1D,              0, numPinsA, CON_L_LOCAL   , CON_L_REMOTE);
    FillArrayWith2Values (regSwitchModeM1D,        0, numPinsA, MODE_AUTO     , MODE_HOT     );
    FillArrayWith2Values (regSwitchModeM1D, numPinsA, numPinsB, MODE_AUTO     , MODE_HOT     );
    VERBOSE(VI.SetSwitchMode(pinsA, switchModeM1D                 ));
    VERBOSE(VI.Connect      (pinsA, connectPathM1D, connectModeM1D)); // connect port A
    VERBOSE_CHECK(checkRegister(pinsA, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
                { DUT_CONNECT_CON_H     , DUT_CONNECT_CON_H_OFFSET    , regConHM1D       },
                { DUT_CONNECT_CON_L     , DUT_CONNECT_CON_L_OFFSET    , regConLM1D       },
    }));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
        { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , UnsignedM1D(numPins, GATE_OFF)          },
        { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, UnsignedM1D(numPins, GATE_MODE_OFF_HIZ) },
        { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , regSwitchModeM1D                             },
    }));
    if (!isSim()) VERBOSE_CHECK(checkRegister(pinsB, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H     , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN       ));
    rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF                  },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_HIZ         },
            { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , regSwitchModeM1D[site][pinMLIndex] },
            { DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , regConHM1D[site][pinMLIndex]       },
            { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , regConLM1D[site][pinMLIndex]       },
        }));
    });
    rsrcSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF                  },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_HIZ         },
            { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , regSwitchModeM1D[site][pinMLIndex] },
            { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET   , regConLM1D[site][pinMLIndex]       },
        }));
        if (!isSim()) VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN               ));
    });

    FillArray(connectModeM1D, {{numPinsA, VI_MODE_LOCAL}});
    VERBOSE(VI.Connect(pinsA, connectPathM1D, connectModeM1D)); // connect port A
    VERBOSE(VI.Gate(pinsA, VI_GATE_ON)); // gate on
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON)); });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON)); });

    FillArrayWith2Values (switchModeM1D,           0, numPinsA, VI_SWITCH_HOT, VI_SWITCH_AUTO);
    FillArrayWith2Values (regSwitchModeM1D,        0, numPinsA, MODE_HOT     , MODE_AUTO     );
    FillArrayWith2Values (regSwitchModeM1D, numPinsA, numPinsB, MODE_HOT     , MODE_AUTO     );
    VERBOSE(VI.SetSwitchMode(pinsB, switchModeM1D));
    VERBOSE(VI.Disconnect   (pinsA, true         )); // disconnect port A
    VERBOSE_CHECK(checkRegister(pinsA, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
                { DUT_CONNECT_CON_H     , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN       },
                { DUT_CONNECT_CON_L     , DUT_CONNECT_CON_L_OFFSET    , CON_L_LOCAL      },
    }));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
        { DUT_CONNECT_GATE , DUT_CONNECT_GATE_OFFSET , UnsignedM1D(numPins, GATE_ON)    },
        { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , regSwitchModeM1D                      },
    }));
    if (!isSim()) VERBOSE_CHECK(checkRegister(pinsB, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H     , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN       ));
    rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE , DUT_CONNECT_GATE_OFFSET , GATE_ON                   },
            { DUT_CONNECT_MODE , DUT_CONNECT_MODE_OFFSET , regSwitchModeM1D[site][pinMLIndex] },
            { DUT_CONNECT_CON_H, DUT_CONNECT_CON_H_OFFSET, CON_H_OPEN                },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_LOCAL               },
        }));
    });
    rsrcSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, GATE_ON                   },
            { DUT_CONNECT_MODE, DUT_CONNECT_MODE_OFFSET, regSwitchModeM1D[site][pinMLIndex] },
            { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_LOCAL               },
        }));
        if (!isSim()) VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN               ));
    });

    VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_LOZ)); // gate off LoZ
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF         ));
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ },
        }));
    });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ },
        }));
    });

    FillArrayWith2Values (switchModeM1D,           0, numPinsA, VI_SWITCH_AUTO, VI_SWITCH_HOT );
    FillArrayWith2Values (regSwitchModeM1D,        0, numPinsA, MODE_AUTO     , MODE_HOT      );
    FillArrayWith2Values (regSwitchModeM1D, numPinsA, numPinsB, MODE_AUTO     , MODE_HOT      );
    VERBOSE(VI.SetSwitchMode(pinsB, switchModeM1D                ));
    VERBOSE(VI.Connect      (pinsB, VI_TO_DUT    , VI_MODE_REMOTE)); // connect port B
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
        { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , UnsignedM1D(numPins, GATE_OFF)          },
        { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, UnsignedM1D(numPins, GATE_MODE_OFF_LOZ) },
        { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , regSwitchModeM1D                             },
        { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , UnsignedM1D(numPins, CON_L_REMOTE)      },
    }));
    if (!isSim()) VERBOSE_CHECK(checkRegister(pinsA, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN       ));
    VERBOSE_CHECK(checkRegister(pinsB, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H     , DUT_CONNECT_CON_H_OFFSET    , CON_H_REMOTE));
    rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF                  },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ         },
            { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , regSwitchModeM1D[site][pinMLIndex] },
            { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , CON_L_REMOTE              },
        }));
        if (!isSim()) VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN               ));
    });
    rsrcSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF                  },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ         },
            { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , regSwitchModeM1D[site][pinMLIndex] },
            { DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_REMOTE              },
            { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , CON_L_REMOTE              },
        }));
    });

    VERBOSE(VI.SetSwitchMode(pins , VI_SWITCH_AUTO));
    VERBOSE(VI.Disconnect   (pins , false         )); // disconnect all
    VERBOSE_CHECK(checkRegister(pins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
        { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
        { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ },
        { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , MODE_AUTO         },
        { DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN        },
        { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , CON_L_LOCAL       },
    }));
    rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ },
            { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , MODE_AUTO         },
            { DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN        },
            { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , CON_L_LOCAL       },
        }));
    });
    rsrcSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) {
        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
            { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , GATE_OFF          },
            { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, GATE_MODE_OFF_LOZ },
            { DUT_CONNECT_MODE     , DUT_CONNECT_MODE_OFFSET     , MODE_AUTO         },
            { DUT_CONNECT_CON_H    , DUT_CONNECT_CON_H_OFFSET    , CON_H_OPEN        },
            { DUT_CONNECT_CON_L    , DUT_CONNECT_CON_L_OFFSET    , CON_L_LOCAL       },
        }));
    });

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_RAILS
//------------------------------------------------------------------------------
// TEST Rails APIs
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(Rails)
{
    PrintTestName();

    const PinML& pinsMaster(pinGangableAB);

    std::stringstream ss;

    struct ExpertRailsTestStruct
    {
        bool           isPortA;
        bool           withRailMode;
        double         railVmax;
        double         railVmin;
        VI_RAILS_MODE  railsMode;  // if withRailsMode == false, ignore this item
        double         expRailVmax;
        double         expRailVmin;
        VI_RAILS_MODE  expRailsMode;
        const uint32_t expPOS;
        const uint32_t expNEG;
        const uint32_t expEN100;

        ExpertRailsTestStruct(bool isPortA, bool withRailMode, double railVmax, double railVmin, VI_RAILS_MODE railsMode, double expRailVmax, double expRailVmin, VI_RAILS_MODE expRailsMode, const uint32_t expPOS, const uint32_t expNEG, const uint32_t expEN100):
            isPortA(isPortA), withRailMode(withRailMode), railVmax(railVmax), railVmin(railVmin), railsMode(railsMode), expRailVmax(expRailVmax), expRailVmin(expRailVmin), expRailsMode(expRailsMode), expPOS(expPOS), expNEG(expNEG), expEN100(expEN100) {}
    };

    std::vector<ExpertRailsTestStruct> expertRailsTestStructs = {
     // isPortA withMode     railVmax railVmin                      railsMode              expRailVmax             expRailVmin                         expRailsMode                    expPOS                    expNEG                     expEN100
        {  true,   true,         30.0,   -30.0,              VI_RAILS_POSITIVE,                  45.0,                    0.0,                    VI_RAILS_POSITIVE, GetRailPOSDac(                 45.0), GetRailNEGDac(                   0.0), 0},
        { false,   true,         80.0,   -30.0,              VI_RAILS_POSITIVE,                 100.0,                    0.0,                    VI_RAILS_POSITIVE, VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(                   0.0), 1},
        {  true,   true,         30.0,   -30.0,              VI_RAILS_NEGATIVE,                   0.0,                  -45.0,                    VI_RAILS_NEGATIVE, GetRailPOSDac(                  0.0), GetRailNEGDac(                 -45.0), 0},
        { false,   true,         30.0,   -30.0,              VI_RAILS_BALANCED,                  25.0,                  -25.0,                    VI_RAILS_BALANCED, GetRailPOSDac(                 25.0), GetRailNEGDac(                 -25.0), 0},

        {  true,  false,         45.0,     0.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                  45.0,                    0.0,                    VI_RAILS_POSITIVE, GetRailPOSDac(                 45.0), GetRailNEGDac(                   0.0), 0},
        { false,  false,        100.0,     0.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                 100.0,                    0.0,                    VI_RAILS_POSITIVE, VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(                   0.0), 1},
        {  true,  false,          0.0,   -45.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                   0.0,                  -45.0,                    VI_RAILS_NEGATIVE, GetRailPOSDac(                  0.0), GetRailNEGDac(                 -45.0), 0},
        { false,  false,         25.0,   -25.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                  25.0,                  -25.0,                    VI_RAILS_BALANCED, GetRailPOSDac(                 25.0), GetRailNEGDac(                 -25.0), 0},
        {  true,  false,         45.0,    45.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                  45.0,                    0.0,                    VI_RAILS_POSITIVE, GetRailPOSDac(                 45.0), GetRailNEGDac(                   0.0), 0},
        { false,  false,         80.0,    30.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                 100.0,                    0.0,                    VI_RAILS_POSITIVE, VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(                   0.0), 1},
        {  true,  false,        -43.0,   -45.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                   0.0,                  -45.0,                    VI_RAILS_NEGATIVE, GetRailPOSDac(                  0.0), GetRailNEGDac(                 -45.0), 0},

        { false,  false,          0.0,     0.0, EnumS<VI_RAILS_MODE>(UTL_VOID), VI100_RAILS_MIN_SPAN/2, -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(VI100_RAILS_MIN_SPAN/2), GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2), 0},
        {  true,  false,          2.0,    -2.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                   2.0,                   -2.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                  2.0), GetRailNEGDac(                  -2.0), 0},
        { false,  false,          1.5,    -0.5, EnumS<VI_RAILS_MODE>(UTL_VOID),                   2.0,                   -1.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                  2.0), GetRailNEGDac(                  -1.0), 0},
        {  true,  false,          0.5,    -1.5, EnumS<VI_RAILS_MODE>(UTL_VOID),                   1.0,                   -2.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                  1.0), GetRailNEGDac(                  -2.0), 0},
        { false,  false,         45.0,   -45.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                  45.0,                  -45.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                 45.0), GetRailNEGDac(                 -45.0), 0},
        {  true,  false, Higher(45.0),   -45.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                 100.0,                  -45.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(                 -45.0), 1},
        { false,  false,        100.0,   -30.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                 100.0,                  -30.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(                 -30.0), 1},
        {  true,  false,          0.0,   -30.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                   0.0,                  -30.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                  0.0), GetRailNEGDac(                 -30.0), 0},
        { false,  false,         30.0,     0.0, EnumS<VI_RAILS_MODE>(UTL_VOID),                  30.0,                    0.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                 30.0), GetRailNEGDac(                   0.0), 0},
    };

    struct RailsBankPinStruct
    {
        const PinML& bankA;
        const PinML& bankB;
        const PinML& bankAB;

        constexpr RailsBankPinStruct(const PinML& bankA, const PinML& bankB, const PinML& bankAB) :
            bankA(bankA), bankB(bankB), bankAB(bankAB) {}
    };

    {
        const PinML&         pins    (pinMainAB);
        const PinML&         pinsA   (pinMainA );
        const PinML&         pinsB   (pinMainB );
        const double         railVmax(VI100_MAX_FORCEV);
        const double         railVmin(VI100_MIN_FORCEV);

        const std::vector<PinML> pinsBankA(GetPinsBanks(pinsA, gangFactor));
        const std::vector<PinML> pinsBankB(GetPinsBanks(pinsB, gangFactor));
        const PinML&         pinsBank1A (pinsBankA[0]);
        const PinML&         pinsBank1B (pinsBankB[0]);
        const PinML&         pinsBank1  (pinsBank1A + pinsBank1B);
        const PinML&         pinsBank2A (pinsBankA[1]);
        const PinML&         pinsBank2B (pinsBankB[1]);
        const PinML&         pinsBank2  (pinsBank2A + pinsBank2B);
        const PinML&         pinsBank3A (pinsBankA[2]);
        const PinML&         pinsBank3B (pinsBankB[2]);
        const PinML&         pinsBank3  (pinsBank3A + pinsBank3B);
        const PinML&         pinsBank4A (pinsBankA[3]);
        const PinML&         pinsBank4B (pinsBankB[3]);
        const PinML&         pinsBank4  (pinsBank4A + pinsBank4B);
        const PinML&         pinsBank5A (pinsBankA[4]);
        const PinML&         pinsBank5B (pinsBankB[4]);
        const PinML&         pinsBank5  (pinsBank5A + pinsBank5B);
        const PinML&         pinsBank6A (pinsBankA[5]);
        const PinML&         pinsBank6B (pinsBankB[5]);
        const PinML&         pinsBank6  (pinsBank6A + pinsBank6B);
        const PinML&         pinsBank7A (pinsBankA[6]);
        const PinML&         pinsBank7B (pinsBankB[6]);
        const PinML&         pinsBank7  (pinsBank7A + pinsBank7B);
        const PinML&         pinsBank8A (pinsBankA[7]);
        const PinML&         pinsBank8B (pinsBankB[7]);
        const PinML&         pinsBank8  (pinsBank8A + pinsBank8B);

        const int            numPins    (pins.GetNumPins()        );
        const int            numPinsA   (pinsA.GetNumPins()       );
        const int            numPinsB   (pinsB.GetNumPins()       );
        const std::vector <RailsBankPinStruct> railsBankPinStruct = {
            //  bankA        bankB       bankAB
            {  pinsBank1A, pinsBank1B, pinsBank1 },
            {  pinsBank2A, pinsBank2B, pinsBank2 },
            {  pinsBank3A, pinsBank3B, pinsBank3 },
            {  pinsBank4A, pinsBank4B, pinsBank4 },
            {  pinsBank5A, pinsBank5B, pinsBank5 },
            {  pinsBank6A, pinsBank6B, pinsBank6 },
            {  pinsBank7A, pinsBank7B, pinsBank7 },
            {  pinsBank8A, pinsBank8B, pinsBank8 }
        };

        subTestHeader("Test Scalar values of RailsV API");

        // scalar tests
        for (ExpertRailsTestStruct expertRailsTest : expertRailsTestStructs) {
            const PinML& testPins(expertRailsTest.isPortA ? pinsA : pinsB);
            ss.str(""); ss.clear();
            ss << "pins " << testPins
               << " railVmax " << expertRailsTest.railVmax
               << " railVmin " << expertRailsTest.railVmin
               << " railsMode " << expertRailsTest.railsMode;
            subTestHeader(ss.str());

            VERBOSE(VI.EnableAutomaticRails(testPins));
            VERBOSE_CHECK(checkEqual       (pins, true, VI.GetAutoRailsState(pins)));

            if (expertRailsTest.withRailMode) {
                VERBOSE(VI.SetRailsV(testPins, expertRailsTest.railVmax, expertRailsTest.railVmin, expertRailsTest.railsMode));
            } else {
                VERBOSE(VI.SetRailsV(testPins, expertRailsTest.railVmax, expertRailsTest.railVmin));
            }

            VERBOSE_CHECK(checkEqual(pins, false,                        VI.GetAutoRailsState(pins)));
            VERBOSE_CHECK(checkClose(pins, expertRailsTest.expRailVmax,  VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expertRailsTest.expRailVmin,  VI.GetRailVmin(pins), PRECISION));
            VERBOSE_CHECK(checkEqual(pins, expertRailsTest.expRailsMode, VI.GetRailsMode(pins)));

            VERBOSE_CHECK(checkRegister(pins, RAIL_REF_REG_NAME, RAIL_REF,
                                         {
                                             {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, expertRailsTest.expEN100},
                                             {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   expertRailsTest.expPOS},
                                             {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   expertRailsTest.expNEG},
                                         }));
        }

        // Non-scalar tests in multi-banks
        FloatM1D       railVmaxSet      (numPins );
        FloatM1D       railVmaxPortSet  (numPinsA);
        FloatM1D       railVminSet      (numPins );
        FloatM1D       railVminPortSet  (numPinsA);
        VIRailsModeM1D railsModeSet     (numPins );
        VIRailsModeM1D railsModePortSet (numPinsA);
        UnsignedM1D    regEN100Set      (numPins );
        UnsignedM1D    regPOSSet        (numPins );
        UnsignedM1D    regNEGSet        (numPins );

        subTestHeader("Test non-scalar values of RailsV API in multi-banks");

        ss.str(""); ss.clear();
        ss << "pins " << pins
            << " railVmax " << "[ 30, 80]"
            << " railVmin " << "[-20,-40]"
            << " railsMode " << "[VI_RAILS_POSITIVE,VI_RAILS_POSITIVE]";
        subTestHeader(ss.str());
        FillArrayWithBank(pinsA, railVmaxPortSet, {  30.0,  80.0 });
        FillArrayWithBank(pins,  railVmaxSet,     {  45.0, 100.0 });
        FillArrayWithBank(pinsA, railVminPortSet, { -20.0, -40.0 });
        FillArrayWithBank(pins,  regEN100Set,     {     0,   1   });
        FillArray(railVminSet     , {{numPins , 0.0}});
        FillArray(railsModeSet    , {{numPins , VI_RAILS_POSITIVE}});
        FillArray(railsModePortSet, {{numPinsA, VI_RAILS_POSITIVE}});
        FillArray(regPOSSet       , {{numPins , VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE}});
        FillArray(regNEGSet       , {{numPins , GetRailNEGDac( 0.0)}});
        VERBOSE(VI.EnableAutomaticRails(pinsA));
        VERBOSE_CHECK(checkEqual       (pins, true, VI.GetAutoRailsState(pins)));
        VERBOSE(VI.SetRailsV(pinsA, railVmaxPortSet, railVminPortSet, railsModePortSet));
        VERBOSE_CHECK(checkEqual(pins, false,        VI.GetAutoRailsState(pins)));
        VERBOSE_CHECK(checkClose(pins, railVmaxSet,  VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, railVminSet,  VI.GetRailVmin(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, railsModeSet, VI.GetRailsMode(pins)));
        VERBOSE_CHECK(checkRegister(pins, RAIL_REF_REG_NAME, RAIL_REF,     {
            {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, regEN100Set},
            {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   regNEGSet},
        }));
        VERBOSE_CHECK(checkRegister(pinsBank1, RAIL_REF_REG_NAME, RAIL_REF, RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac( 45.0)));

        ss.str(""); ss.clear();
        ss << "pins " << pins
            << " railVmax " << "[ 30, 80]"
            << " railVmin " << "[-20,-40]"
            << " railsMode " << "[VI_RAILS_NEGATIVE, VI_RAILS_BALANCED]";
        subTestHeader(ss.str());
        FillArrayWithBank(pins,  railVmaxSet,      {   0.0,  25.0 });
        FillArrayWithBank(pins,  railVminSet,      { -45.0, -25.0 });
        FillArrayWithBank(pinsA, railsModePortSet, { VI_RAILS_NEGATIVE,    VI_RAILS_BALANCED    });
        FillArrayWithBank(pins,  railsModeSet,     { VI_RAILS_NEGATIVE,    VI_RAILS_BALANCED    });
        FillArrayWithBank(pins,  regPOSSet,        { GetRailPOSDac(  0.0), GetRailPOSDac( 25.0) });
        FillArrayWithBank(pins,  regNEGSet,        { GetRailNEGDac(-45.0), GetRailNEGDac(-25.0) });
        FillArray(regEN100Set, {{numPins, 0}});
        VERBOSE(VI.EnableAutomaticRails(pinsB));
        VERBOSE_CHECK(checkEqual       (pins, true, VI.GetAutoRailsState(pins)));
        VERBOSE(VI.SetRailsV(pinsB, railVmaxPortSet, railVminPortSet, railsModePortSet));
        VERBOSE_CHECK(checkEqual(pins, false,        VI.GetAutoRailsState(pins)));
        VERBOSE_CHECK(checkClose(pins, railVmaxSet,  VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, railVminSet,  VI.GetRailVmin(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, railsModeSet, VI.GetRailsMode(pins)));
        VERBOSE_CHECK(checkRegister(pins, RAIL_REF_REG_NAME, RAIL_REF,     {
            {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, regEN100Set},
            {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   regPOSSet},
            {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   regNEGSet},
        }));

        ss.str(""); ss.clear();
        ss << "pins " << pins
            << " railVmax " << "[ 45,100]"
            << " railVmin " << "[-10,-45]";
        subTestHeader(ss.str());
        FillArrayWithBank(pinsA, railVmaxPortSet, {  45.0, 100.0 });
        FillArrayWithBank(pins,  railVmaxSet,     {  45.0, 100.0 });
        FillArrayWithBank(pinsA, railVminPortSet, { -10.0, -45.0 });
        FillArrayWithBank(pins,  railVminSet,     { -10.0, -45.0 });
        FillArrayWithBank(pins,  regEN100Set,     {   0,     1   });
        FillArrayWithBank(pins,  regPOSSet,       { GetRailPOSDac( 25.0), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE });
        FillArrayWithBank(pins,  regNEGSet,       { GetRailNEGDac(-10.0), GetRailNEGDac(-45.0) });
        FillArray(railsModeSet, {{numPins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE)}});
        VERBOSE(VI.EnableAutomaticRails(pinsA));
        VERBOSE_CHECK(checkEqual       (pins, true, VI.GetAutoRailsState(pins)));
        VERBOSE(VI.SetRailsV(pinsA, railVmaxPortSet, railVminPortSet));
        VERBOSE_CHECK(checkEqual(pins, false,        VI.GetAutoRailsState(pins)));
        VERBOSE_CHECK(checkClose(pins, railVmaxSet,  VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, railVminSet,  VI.GetRailVmin(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, railsModeSet, VI.GetRailsMode(pins)));
        VERBOSE_CHECK(checkRegister(pins, RAIL_REF_REG_NAME, RAIL_REF,     {
            {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, regEN100Set},
            {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   regNEGSet},
        }));
        VERBOSE_CHECK(checkRegister(pinsBank1, RAIL_REF_REG_NAME, RAIL_REF, RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac( 45.0)));

        // only run in viVi100EUT.ut and viVi100Gang2EUT.ut since there is only one pin in each bank when the pins are ganged by 3 and 4
        if (gangFactor < 3) {
            subTestHeader("Test non-scalar values of RailsV API in one bank");
            for (RailsBankPinStruct test: railsBankPinStruct) {
                if (test.bankA != UTL_VOID) {
                    std::vector<PinML> bankAbyBoard;
                    std::vector<PinML> bankBbyBoard;
                    std::vector<PinML> bankABbyBoard;
                    SplitPinsByBoard(test.bankA,  bankAbyBoard);
                    SplitPinsByBoard(test.bankB,  bankBbyBoard);
                    SplitPinsByBoard(test.bankAB, bankABbyBoard);

                    for (int i = 0; i < bankABbyBoard.size(); i++) {
                        const PinML& testBankA    (bankAbyBoard[i] );
                        const PinML& testBankB    (bankBbyBoard[i] );
                        const PinML& testBankAB   (bankABbyBoard[i]);
                        const int    numTestBankA (testBankA.GetNumPins());
                        const int    numTestBankB (testBankB.GetNumPins());
                        const int    numTestBankAB(testBankAB.GetNumPins());

                        VERBOSE(railVmaxSet.Resize (numTestBankAB, 0.0));
                        VERBOSE(railVminSet.Resize (numTestBankAB, 0.0));
                        VERBOSE(railsModeSet.Resize(numTestBankAB, VI_RAILS_POSITIVE));
                        ss.str(""); ss.clear();
                        ss << "pins " << testBankAB
                        << " Pin1+Pin3 -> (railVmax, railVmin, railsMode) " << "( 30, -45, VI_RAILS_POSITIVE) "
                        << " Pin2+Pin4 -> (railVmax, railVmin, railsMode) " << "( 80, -45, VI_RAILS_POSITIVE) "
                        << " in the same bank ";
                        subTestHeader(ss.str());
                        FillArrayWith2Values(railVmaxSet, 0, numTestBankA,  30.0,  80.0);
                        FillArray(railVminSet , {{numTestBankA, -45.0}});
                        FillArray(railsModeSet, {{numTestBankA, VI_RAILS_POSITIVE}});
                        VERBOSE(VI.EnableAutomaticRails(testBankA));
                        VERBOSE_CHECK(checkEqual       (testBankAB, true, VI.GetAutoRailsState(testBankAB)));
                        VERBOSE(VI.SetRailsV(testBankA, railVmaxSet, railVminSet, railsModeSet));
                        VERBOSE_CHECK(checkEqual(testBankAB, false,  VI.GetAutoRailsState(testBankAB)));
                        VERBOSE_CHECK(checkClose(testBankAB, 100.0,  VI.GetRailVmax(testBankAB), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB,   0.0,  VI.GetRailVmin(testBankAB), PRECISION));
                        VERBOSE_CHECK(checkEqual(testBankAB, VI_RAILS_POSITIVE, VI.GetRailsMode(testBankAB)));
                        VERBOSE_CHECK(checkRegister(testBankAB, RAIL_REF_REG_NAME, RAIL_REF, {
                            { RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, 1                                       },
                            { RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE },
                            { RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac( 0.0)                     },
                        }));

                        subTestHeader("Negative test for different rails in the same bank.");
                        ss.str(""); ss.clear();
                        ss << "pins " << testBankAB
                        << " Pin1+Pin3 -> (railVmax, railVmin, railsMode) " << "( 30, -45, VI_RAILS_NEGATIVE) "
                        << " Pin2+Pin4 -> (railVmax, railVmin, railsMode) " << "( 80, -45, VI_RAILS_BALANCED) "
                        << " in the same bank ";
                        subTestHeader(ss.str());
                        FillArrayWith2Values(railsModeSet, 0, numTestBankAB, VI_RAILS_NEGATIVE, VI_RAILS_BALANCED);
                        VERBOSE(VI.EnableAutomaticRails(testBankB));
                        VERBOSE_CHECK(checkEqual       (testBankAB, true, VI.GetAutoRailsState(testBankAB)));
                        NEGATIVE(VI.SetRailsV(testBankB, railVmaxSet, railVminSet, railsModeSet));   // generate an error

                        if (gangFactor < 3) {
                            VERBOSE(railVmaxPortSet.Resize(numTestBankA, 0.0));
                            VERBOSE(railVminPortSet.Resize(numTestBankA, 0.0));
                            railVmaxPortSet.SetValue(0,  80.0);
                            railVmaxPortSet.SetValue(1, -20.0);
                            if (gangFactor < 2) {
                                railVmaxPortSet.SetValue(2, 60.0);
                                railVmaxPortSet.SetValue(3,  0.0);
                            }
                            railVminPortSet.SetValue(0,  20.0);
                            railVminPortSet.SetValue(1, -45.0);
                            if (gangFactor < 2) {
                                railVminPortSet.SetValue(2,   0.0);
                                railVminPortSet.SetValue(3, -15.0);
                            }
                            ss.str(""); ss.clear();
                            ss << "pins " << testBankA
                            << " (railVmax, railVmin) " << railVmaxPortSet << ", " << railVminPortSet
                            << " in the same bank ";
                            subTestHeader(ss.str());
                            VERBOSE(VI.EnableAutomaticRails(testBankA));
                            VERBOSE_CHECK(checkEqual       (testBankAB, true, VI.GetAutoRailsState(testBankAB)));
                            VERBOSE(VI.SetRailsV(testBankA,  railVmaxPortSet,  railVminPortSet));
                            VERBOSE_CHECK(checkEqual(testBankAB, false,  VI.GetAutoRailsState(testBankAB)));
                            VERBOSE_CHECK(checkClose(testBankAB, 100.0,  VI.GetRailVmax(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB, -45.0,  VI.GetRailVmin(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkEqual(testBankAB, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testBankAB)));
                            VERBOSE_CHECK(checkRegister(testBankAB, RAIL_REF_REG_NAME, RAIL_REF, {
                                { RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, 1                                       },
                                { RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE },
                                { RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(-45.0)                    },
                            }));

                            VERBOSE(railVmaxPortSet.Resize(numTestBankA + numTestBankB, 0.0));
                            VERBOSE(railVminPortSet.Resize(numTestBankA + numTestBankB, 0.0));
                            FillArray(railVmaxSet, {{numTestBankA,  30}, {numTestBankB,  40}});
                            FillArray(railVminSet, {{numTestBankA, -10}, {numTestBankB, -20}});
                            ss.str(""); ss.clear();
                            ss << "pins " << testBankAB
                            << " (railVmax, railVmin) " << railVmaxPortSet << ", " << railVminPortSet
                            << " in the same bank ";
                            subTestHeader(ss.str());
                            VERBOSE(VI.EnableAutomaticRails(testBankB));
                            VERBOSE_CHECK(checkEqual       (testBankAB, true, VI.GetAutoRailsState(testBankAB)));
                            VERBOSE(VI.SetRailsV(testBankAB, railVmaxSet, railVminSet));
                            VERBOSE_CHECK(checkEqual(testBankAB, false,  VI.GetAutoRailsState(testBankAB)));
                            VERBOSE_CHECK(checkClose(testBankAB,  40.0,  VI.GetRailVmax(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB, -20.0,  VI.GetRailVmin(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkEqual(testBankAB, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testBankAB)));
                            VERBOSE_CHECK(checkRegister(testBankAB, RAIL_REF_REG_NAME, RAIL_REF, {
                                { RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, 0},
                                { RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac( 40.0)},
                                { RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(-20.0)},
                            }));

                            ss.str(""); ss.clear();
                            ss << "pins " << testBankAB[1]
                            << " (railVmax, railVmin) " << "(50, -10) "
                            << " in the same bank ";
                            subTestHeader(ss.str());
                            VERBOSE(VI.EnableAutomaticRails(testBankB));
                            VERBOSE_CHECK(checkEqual       (testBankAB, true, VI.GetAutoRailsState(testBankAB)));
                            VERBOSE(VI.SetRailsV(testBankAB[1],  50.0, -10.0));
                            VERBOSE_CHECK(checkEqual(testBankAB, false,  VI.GetAutoRailsState(testBankAB)));
                            VERBOSE_CHECK(checkClose(testBankAB, 100.0,  VI.GetRailVmax(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB, -10.0,  VI.GetRailVmin(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkEqual(testBankAB, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testBankAB)));
                            VERBOSE_CHECK(checkRegister(testBankAB, RAIL_REF_REG_NAME, RAIL_REF, {
                                { RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, 1                                       },
                                { RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE },
                                { RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(-10.0)                    },
                            }));

                            subTestHeader("Test bank last win style for VI.EnableAutomaticRails()");
                            VERBOSE(VI.EnableAutomaticRails(testBankA));
                            VERBOSE_CHECK(checkEqual(testBankAB, true,  VI.GetAutoRailsState(testBankAB)));
                            VERBOSE(VI.SetRailsV(testBankAB[0], 0.0, 0.0));
                            VERBOSE_CHECK(checkEqual(testBankAB, false, VI.GetAutoRailsState(testBankAB)));
                            VERBOSE(VI.EnableAutomaticRails(testBankAB[1]));
                            VERBOSE_CHECK(checkEqual(testBankAB, true,  VI.GetAutoRailsState(testBankAB)));
                        }
                    }
                }
            }
        }

        subTestHeader("Restore Defaults");
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pins));
    }

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_FORCEV
//------------------------------------------------------------------------------
// Test ForceV API's
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(ForceV)
{
    PrintTestName();

    std::stringstream ss;
    const     PinML&   pinsMaster   (pinGangableAB);
    constexpr double   defIRNGLSB   (5.3385e-6);
    constexpr uint32_t regFVRNG2p5V (1);
    constexpr uint32_t regFVRNG5V   (2);
    constexpr uint32_t regFVRNG10V  (3);
    constexpr uint32_t regFVRNG25V  (4);
    constexpr uint32_t regFVRNG50V  (5);
    constexpr uint32_t regFVRNG100V (6);
    constexpr uint32_t regMVRNG1p25V(0);
    constexpr uint32_t regMVRNG2p5V (1);
    constexpr uint32_t regMVRNG5V   (2);
    constexpr uint32_t regMVRNG10V  (3);
    constexpr uint32_t regMVRNG25V  (4);
    constexpr uint32_t regMVRNG50V  (5);
    constexpr uint32_t regMVRNG100V (6);
    constexpr uint32_t regFIMODE    (0);
    constexpr uint32_t regFVMODE    (1);
    constexpr uint32_t regAMCTRUE   (1);
    constexpr uint32_t regAMCFALSE  (0);
    constexpr double   VRNG[] = { 2.5, 5.0, 10.0, 25.0, 50.0, 100.0};

    struct ForceVTestStruct
    {
        const bool   isPortA;    // true=PortA, false=PortB
        const bool   autoVRNGFlag;
        const double forceVRNG;  // if autoVRNGFlag == true, ignore this value
        const double expForceV;
        const double expForceVRNG;
        const double expMeasureVRNG;
        const bool   expAMC;
        const uint16_t expRegFVREF;  //2s-comp of (expforceV/LSB)
        const uint32_t expRegFVRNG;
        const uint32_t expRegMVRNG;
        const uint32_t expRegAMC;

        ForceVTestStruct(bool isPortA, bool autoVRNGFlag, double forceVRNG, double expForceV, double expForceVRNG, double expMeasureVRNG, bool expAMC, const uint32_t expRegFVRNG, const uint32_t expRegMVRNG, const uint32_t expRegAMC) :
            isPortA(isPortA), autoVRNGFlag(autoVRNGFlag), forceVRNG(forceVRNG), expForceV(expForceV), expForceVRNG(expForceVRNG), expMeasureVRNG(expMeasureVRNG), expAMC(expAMC), expRegFVREF(ForceV::GetForceVREF(expForceV, int(expRegFVRNG))), expRegFVRNG(expRegFVRNG), expRegMVRNG(expRegMVRNG), expRegAMC(expRegAMC) {}
    };

    std::vector<ForceVTestStruct> forceVTestStructs = {
        //  isPortA     autoVRNGFlag    ForceVRNG                   expForceV     expForceVRNG   expMeasureVRNG     expAMC       expRegFVRNG     expRegMVRNG     expRegAMC
        //  autoVNRG => VI.ForceV(expForceV)
        {     true,        true,              2.5,             Lower(    2.5),           2.5,           2.5,         true,    regFVRNG2p5V,  regMVRNG2p5V ,     regAMCTRUE },
        {    false,        true,              5.0,             Lower(    5.0),           5.0,           5.0,        false,    regFVRNG5V  ,  regMVRNG5V   ,     regAMCFALSE},
        {     true,        true,             10.0,             Lower(   10.0),          10.0,          10.0,         true,    regFVRNG10V ,  regMVRNG10V  ,     regAMCTRUE },
        {    false,        true,             25.0,             Lower(   25.0),          25.0,          25.0,        false,    regFVRNG25V ,  regMVRNG25V  ,     regAMCFALSE},
        {     true,        true,             50.0,             Lower(   50.0),          50.0,          50.0,         true,    regFVRNG50V ,  regMVRNG50V  ,     regAMCTRUE },
        {    false,        true,            100.0,             Lower(  100.0),         100.0,         100.0,        false,    regFVRNG100V,  regMVRNG100V ,     regAMCFALSE},
        {     true,        true,              2.5,                       2.5,            2.5,           2.5,         true,    regFVRNG2p5V,  regMVRNG2p5V ,     regAMCTRUE },
        {    false,        true,              5.0,                       5.0,            5.0,           5.0,        false,    regFVRNG5V  ,  regMVRNG5V   ,     regAMCFALSE},
        {     true,        true,             10.0,                      10.0,           10.0,          10.0,         true,    regFVRNG10V ,  regMVRNG10V  ,     regAMCTRUE },
        {    false,        true,             25.0,                      25.0,           25.0,          25.0,        false,    regFVRNG25V ,  regMVRNG25V  ,     regAMCFALSE},
        {     true,        true,             50.0,                      50.0,           50.0,          50.0,         true,    regFVRNG50V ,  regMVRNG50V  ,     regAMCTRUE },
        {    false,        true,            100.0,                     100.0,          100.0,         100.0,        false,    regFVRNG100V,  regMVRNG100V ,     regAMCFALSE},
        {     true,        true,              2.5,             Higher(  -2.5),           2.5,           2.5,         true,    regFVRNG2p5V,  regMVRNG2p5V ,     regAMCTRUE },
        {    false,        true,              5.0,             Higher(  -5.0),           5.0,           5.0,        false,    regFVRNG5V  ,  regMVRNG5V   ,     regAMCFALSE},
        {     true,        true,             10.0,             Higher( -10.0),          10.0,          10.0,         true,    regFVRNG10V ,  regMVRNG10V  ,     regAMCTRUE },
        {    false,        true,             25.0,             Higher( -25.0),          25.0,          25.0,        false,    regFVRNG25V ,  regMVRNG25V  ,     regAMCFALSE},
        {     true,        true,              2.5,                       -2.5,           2.5,           2.5,         true,    regFVRNG2p5V,  regMVRNG2p5V ,     regAMCTRUE },
        {    false,        true,              5.0,                       -5.0,           5.0,           5.0,        false,    regFVRNG5V  ,  regMVRNG5V   ,     regAMCFALSE},
        {     true,        true,             10.0,                      -10.0,          10.0,          10.0,         true,    regFVRNG10V ,  regMVRNG10V  ,     regAMCTRUE },
        {    false,        true,             25.0,                      -25.0,          25.0,          25.0,        false,    regFVRNG25V ,  regMVRNG25V  ,     regAMCFALSE},
        {     true,        true,             50.0,                      -45.0,          50.0,          50.0,         true,    regFVRNG50V ,  regMVRNG50V  ,     regAMCTRUE },
        // non-autoVRNG => VI.ForceV(expForceV, expForceVRNG)      0x7D7D,
        {     true,       false,     Lower(  2.5),  FV_REF_SET_VAL_LSB_arr[0],           2.5,          1.25,         true,    regFVRNG2p5V,  regMVRNG1p25V,     regAMCTRUE },
        {    false,       false,     Lower(  5.0),  FV_REF_SET_VAL_LSB_arr[1],           5.0,          1.25,        false,    regFVRNG5V  ,  regMVRNG1p25V,     regAMCFALSE},
        {     true,       false,     Lower( 10.0),  FV_REF_SET_VAL_LSB_arr[2],          10.0,          1.25,         true,    regFVRNG10V ,  regMVRNG1p25V,     regAMCTRUE },
        {    false,       false,     Lower( 25.0),  FV_REF_SET_VAL_LSB_arr[3],          25.0,          1.25,        false,    regFVRNG25V ,  regMVRNG1p25V,     regAMCFALSE},
        {     true,       false,     Lower( 50.0),  FV_REF_SET_VAL_LSB_arr[4],          50.0,          1.25,         true,    regFVRNG50V ,  regMVRNG1p25V,     regAMCTRUE },
        {    false,       false,     Lower(100.0),  FV_REF_SET_VAL_LSB_arr[5],         100.0,          1.25,        false,    regFVRNG100V,  regMVRNG1p25V,     regAMCFALSE},
        {     true,       false,     Lower(  2.5),                          0,           2.5,          1.25,         true,    regFVRNG2p5V,  regMVRNG1p25V,     regAMCTRUE },
        {    false,       false,     Lower(  5.0),                          0,           5.0,          1.25,        false,    regFVRNG5V  ,  regMVRNG1p25V,     regAMCFALSE},
        {     true,       false,     Lower( 10.0),                          0,          10.0,          1.25,         true,    regFVRNG10V ,  regMVRNG1p25V,     regAMCTRUE },
        {    false,       false,     Lower( 25.0),                          0,          25.0,          1.25,        false,    regFVRNG25V ,  regMVRNG1p25V,     regAMCFALSE},
        {     true,       false,     Lower( 50.0),                          0,          50.0,          1.25,         true,    regFVRNG50V ,  regMVRNG1p25V,     regAMCTRUE },
        {    false,       false,     Lower(100.0),                          0,         100.0,          1.25,        false,    regFVRNG100V,  regMVRNG1p25V,     regAMCFALSE},
        {     true,       false,     Lower(  2.5), -FV_REF_SET_VAL_LSB_arr[0],           2.5,          1.25,         true,    regFVRNG2p5V,  regMVRNG1p25V,     regAMCTRUE },
        {    false,       false,     Lower(  5.0), -FV_REF_SET_VAL_LSB_arr[1],           5.0,          1.25,        false,    regFVRNG5V  ,  regMVRNG1p25V,     regAMCFALSE},
        {     true,       false,     Lower( 10.0), -FV_REF_SET_VAL_LSB_arr[2],          10.0,          1.25,         true,    regFVRNG10V ,  regMVRNG1p25V,     regAMCTRUE },
        {    false,       false,     Lower( 25.0), -FV_REF_SET_VAL_LSB_arr[3],          25.0,          1.25,        false,    regFVRNG25V ,  regMVRNG1p25V,     regAMCFALSE},
        {     true,       false,     Lower( 50.0), -FV_REF_SET_VAL_LSB_arr[4],          50.0,          1.25,         true,    regFVRNG50V ,  regMVRNG1p25V,     regAMCTRUE },
        {    false,       false,     Lower(100.0), -FV_REF_SET_VAL_LSB_arr[5],         100.0,          1.25,        false,    regFVRNG100V,  regMVRNG1p25V,     regAMCFALSE},
        {     true,       false,     Lower(  5.0),              Lower(   2.5),           5.0,           2.5,         true,    regFVRNG5V  ,  regMVRNG2p5V ,     regAMCTRUE },
        {    false,       false,     Lower( 10.0),              Lower(   5.0),          10.0,           5.0,        false,    regFVRNG10V ,  regMVRNG5V   ,     regAMCFALSE},
        {     true,       false,     Lower( 25.0),              Lower(  10.0),          25.0,          10.0,         true,    regFVRNG25V ,  regMVRNG10V  ,     regAMCTRUE },
        {    false,       false,     Lower( 50.0),              Lower(  25.0),          50.0,          25.0,        false,    regFVRNG50V ,  regMVRNG25V  ,     regAMCFALSE},
        {     true,       false,     Lower(100.0),              Lower(  50.0),         100.0,          50.0,         true,    regFVRNG100V,  regMVRNG50V  ,     regAMCTRUE },
        {    false,       false,    Higher( -5.0),              Higher( -2.5),           5.0,           2.5,        false,    regFVRNG5V  ,  regMVRNG2p5V ,     regAMCFALSE},
        {     true,       false,    Higher(-10.0),              Higher( -5.0),          10.0,           5.0,         true,    regFVRNG10V ,  regMVRNG5V   ,     regAMCTRUE },
        {    false,       false,    Higher(-25.0),              Higher(-10.0),          25.0,          10.0,        false,    regFVRNG25V ,  regMVRNG10V  ,     regAMCFALSE},
        {     true,       false,           -45.0,               Higher(-25.0),          50.0,          25.0,         true,    regFVRNG50V ,  regMVRNG25V  ,     regAMCTRUE },
    };

    {
        const PinML&       pins        (pinMainAB);
        const PinML&       pinsA       (pinMainA );
        const PinML&       pinsB       (pinMainB );
        const int          numPins     (pins.GetNumPins()       );
        const int          numPinsA    (pinsA.GetNumPins()      );
        const int          numPinsB    (pinsB.GetNumPins()      );
        const double       forceVMax   (VI100_MAX_FORCEV        );
        const double       forceVMin   (VI100_MIN_FORCEV        );
        const FloatM1D     defForceV   (VI.GetForceV(pinsA)     );
        const FloatM1D     defForceVRNG(VI.GetForceVRange(pinsA));
        const GangedSlaveResource rsrcSlave(pins, gangFactor);

        subTestHeader("Test Scalar values of forceV API");

        // scalar tests
        for (ForceVTestStruct forceVTest : forceVTestStructs){
            PinML testPins;
            forceVTest.isPortA ? testPins = pinsA : testPins = pinsB;

            ss.str(""); ss.clear();
            ss << "pins " << testPins
               << " AMC " << forceVTest.expAMC
               << " autoVRNG " << forceVTest.autoVRNGFlag
               << " forceV " << forceVTest.expForceV
               << " forceVRNG " << forceVTest.expForceVRNG;
            subTestHeader(ss.str());

            VERBOSE(VI.SetAmmeterCompensation(testPins, forceVTest.expAMC));
            if (forceVTest.autoVRNGFlag) {
                VERBOSE(VI.ForceV (testPins, forceVTest.expForceV));
            } else {
                VERBOSE(VI.ForceV (testPins, forceVTest.expForceV, forceVTest.forceVRNG));
            }
            const double railVmax(VI.GetRailVmax(testPins)[SITE_1][0]);
            const double railVmin(VI.GetRailVmin(testPins)[SITE_1][0]);
            VERBOSE_CHECK(checkClose   (pins,     forceVTest.expForceV,      VI.GetForceV(pins),        PRECISION));
            VERBOSE_CHECK(checkClose   (pins,     forceVTest.expForceVRNG,   VI.GetForceVRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose   (pins,     forceVTest.expMeasureVRNG, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkEqual   (pins,     VI_FORCE_V,                VI.GetForceType(pins)             ));
            VERBOSE_CHECK(checkEqual   (pins,     forceVTest.expAMC,         VI.GetAmmeterCompensationState(pins)));
            VERBOSE_CHECK(checkRegister(testPins, FV_REF_REG_NAME,  FV_REF,  FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, forceVTest.expRegFVREF));
            VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, {
                {FCM_CSR_FV_RNG,      FCM_CSR_FV_RNG_OFFSET,      forceVTest.expRegFVRNG},
                {FCM_CSR_MV_RNG,      FCM_CSR_MV_RNG_OFFSET,      forceVTest.expRegMVRNG},
                {FCM_CSR_FV_MODE,     FCM_CSR_FV_MODE_OFFSET,     regFVMODE},
                {FCM_CSR_AMC,         FCM_CSR_AMC_OFFSET,         forceVTest.expRegAMC},
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(forceVTest.expForceV, railVmax) },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(forceVTest.expForceV, railVmin) }
                }));
            });
        }

        subTestHeader("Test that AMC will be updated even No-Op on VI.ForceV()");
        BoolM1D nonAMCStatus(!VI.GetAmmeterCompensationState(pins));
        UnsignedM1D regNonAMCStatus = StructuredVariableCast<UnsignedM1D>(nonAMCStatus);
        VERBOSE(VI.SetAmmeterCompensation(pinsA, nonAMCStatus));
        VERBOSE(VI.ForceV (pinsA, VI.GetForceV(pinsA), VI.GetForceVRange(pinsA)));
        VERBOSE_CHECK(checkEqual (pins, nonAMCStatus,  VI.GetAmmeterCompensationState(pins)));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_AMC, FCM_CSR_AMC_OFFSET, regNonAMCStatus));

        // Non-scalar tests
        FloatM1D    forceVSet         (numPins );
        FloatM1D    forceVPortSet     (numPinsA);
        FloatM1D    forceVRNGSet      (numPins );
        FloatM1D    forceVRNGPortSet  (numPinsA);
        FloatM1D    measureVRNGSet    (numPins );
        BoolM1D     AMCSet            (numPins );
        BoolM1D     AMCPortSet        (numPinsA);
        UnsignedM1D regForceVSet      (numPinsA);
        UnsignedM1D regForceVRNGSet   (numPinsA);
        UnsignedM1D regMeasureVRNGSet (numPinsA);
        UnsignedM1D regAMCSet         (numPinsA);
        UnsignedM1D regClampVmaxSet   (numPins);
        UnsignedM1D regClampVminSet   (numPins);

        double testingForceV1;
        double testingForceV2;

        subTestHeader("Test non-scalar values of forceV API");

        testingForceV1 = VRNG[0];
        testingForceV2 = VRNG[1];
        if(std::max(testingForceV1, testingForceV2) <= forceVMax && std::min(testingForceV1, testingForceV2) >= forceVMin) {
            ss.str(""); ss.clear();
            ss << "pins " << pins
               << " AMC " << "[true, false]"
               << " forceV " << "[" << testingForceV1 << "," << testingForceV2 << "]";
            subTestHeader(ss.str());

            FillArrayWith2Values(forceVSet,         0,        numPinsA, testingForceV1, testingForceV2);
            FillArrayWith2Values(forceVSet,         numPinsA, numPinsB, testingForceV1, testingForceV2);
            FillArrayWith2Values(forceVPortSet,     0,        numPinsB, testingForceV1, testingForceV2);
            FillArrayWith2Values(forceVRNGSet,      0,        numPinsA, VRNG[0], VRNG[1]);
            FillArrayWith2Values(forceVRNGSet,      numPinsA, numPinsB, VRNG[0], VRNG[1]);
            FillArrayWith2Values(measureVRNGSet,    0,        numPinsA, VRNG[0], VRNG[1]);
            FillArrayWith2Values(measureVRNGSet,    numPinsA, numPinsB, VRNG[0], VRNG[1]);
            FillArrayWith2Values(AMCSet,            0,        numPinsA, true, false);
            FillArrayWith2Values(AMCSet,            numPinsA, numPinsB, true, false);
            FillArrayWith2Values(AMCPortSet,        0,        numPinsB, true, false);
            FillArrayWith2Values(regForceVSet,      0,        numPinsB, (unsigned)ForceV::GetForceVREF(testingForceV1, int(regFVRNG2p5V)), (unsigned)ForceV::GetForceVREF(testingForceV2, int(regFVRNG5V))); //2s-comp of (expforceV/LSB)
            FillArrayWith2Values(regForceVRNGSet,   0,        numPinsB, regFVRNG2p5V, regFVRNG5V);
            FillArrayWith2Values(regMeasureVRNGSet, 0,        numPinsB, regMVRNG2p5V, regMVRNG5V);
            FillArrayWith2Values(regAMCSet,         0,        numPinsB, regAMCTRUE,   regAMCFALSE);

            VERBOSE(VI.SetAmmeterCompensation(pinsB, AMCPortSet));
            VERBOSE(VI.ForceV                (pinsB, forceVPortSet));

            const double railVmax1(VI.GetRailVmax(pinsB)[SITE_1][0]);
            const double railVmin1(VI.GetRailVmin(pinsB)[SITE_1][0]);
            const double railVmax2(VI.GetRailVmax(pinsB)[SITE_1][1]);
            const double railVmin2(VI.GetRailVmin(pinsB)[SITE_1][1]);
            FillArrayWith2Values(regClampVmaxSet, 0,        numPinsA, ClampsV::GetSlaveVclHi(testingForceV1, railVmax1), ClampsV::GetSlaveVclHi(testingForceV2, railVmax2));
            FillArrayWith2Values(regClampVmaxSet, numPinsA, numPinsB, ClampsV::GetSlaveVclHi(testingForceV1, railVmax1), ClampsV::GetSlaveVclHi(testingForceV2, railVmax2));
            FillArrayWith2Values(regClampVminSet, 0,        numPinsA, ClampsV::GetSlaveVclLo(testingForceV1, railVmin1), ClampsV::GetSlaveVclLo(testingForceV2, railVmin2));
            FillArrayWith2Values(regClampVminSet, numPinsA, numPinsB, ClampsV::GetSlaveVclLo(testingForceV1, railVmin1), ClampsV::GetSlaveVclLo(testingForceV2, railVmin2));

            VERBOSE_CHECK(checkClose   (pins,  forceVSet,      VI.GetForceV(pins),        PRECISION));
            VERBOSE_CHECK(checkClose   (pins,  forceVRNGSet,   VI.GetForceVRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose   (pins,  measureVRNGSet, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkEqual   (pins,  VI_FORCE_V,     VI.GetForceType(pins)               ));
            VERBOSE_CHECK(checkEqual   (pins,  AMCSet,         VI.GetAmmeterCompensationState(pins)));
            VERBOSE_CHECK(checkRegister(pinsB, FV_REF_REG_NAME,      FV_REF,      FV_REF_SET_VAL,      FV_REF_SET_VAL_OFFSET,      regForceVSet));
            VERBOSE_CHECK(checkRegister(pinsB, FCM_CSR_REG_NAME,     FCM_CSR, {
                {FCM_CSR_FV_RNG,      FCM_CSR_FV_RNG_OFFSET,      regForceVRNGSet},
                {FCM_CSR_MV_RNG,      FCM_CSR_MV_RNG_OFFSET,      regMeasureVRNGSet},
                {FCM_CSR_FV_MODE,     FCM_CSR_FV_MODE_OFFSET,     UnsignedM1D(numPins, regFVMODE)},
                {FCM_CSR_AMC,         FCM_CSR_AMC_OFFSET,         regAMCSet},
            }));
            rsrcSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmaxSet[site][pinMLIndex] },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVminSet[site][pinMLIndex] }
                }));
            });
        }

        testingForceV1 = Higher(-VRNG[1]);
        testingForceV2 = Higher(-VRNG[0]);
        if(std::max(testingForceV1, testingForceV2) <= forceVMax && std::min(testingForceV1, testingForceV2) >= forceVMin) {
            ss.str(""); ss.clear();
            ss << "pins " << pins
               << " AMC " << "[true, false]"
               << " forceV " << "[" << testingForceV1 << "," << testingForceV2 << "]"
               << " forceVRNG " << "[" << VRNG[2] << "," << VRNG[1] << "]";
            subTestHeader(ss.str());

            FillArrayWith2Values(forceVSet,          0,        numPinsA, testingForceV1, testingForceV2);
            FillArrayWith2Values(forceVSet,          numPinsA, numPinsB, testingForceV1, testingForceV2);
            FillArrayWith2Values(forceVPortSet,      0,        numPinsB, testingForceV1, testingForceV2);
            FillArrayWith2Values(forceVRNGSet,       0,        numPinsA, VRNG[2], VRNG[1]);
            FillArrayWith2Values(forceVRNGSet,       numPinsA, numPinsB, VRNG[2], VRNG[1]);
            FillArrayWith2Values(forceVRNGPortSet,   0,        numPinsB, VRNG[2], VRNG[1]);
            FillArrayWith2Values(measureVRNGSet,     0,        numPinsA, VRNG[1], VRNG[0]);
            FillArrayWith2Values(measureVRNGSet,     numPinsA, numPinsB, VRNG[1], VRNG[0]);
            FillArrayWith2Values(AMCSet,             0,        numPinsA, false, true);
            FillArrayWith2Values(AMCSet,             numPinsA, numPinsB, false, true);
            FillArrayWith2Values(AMCPortSet,         0,        numPinsB, false, true);
            FillArrayWith2Values(regForceVSet,       0,        numPinsB, (unsigned)ForceV::GetForceVREF(testingForceV1, int(regFVRNG10V)), (unsigned)ForceV::GetForceVREF(testingForceV2, int(regFVRNG5V)));  //2s-comp of (expforceV/LSB)
            FillArrayWith2Values(regForceVRNGSet,    0,        numPinsB, regFVRNG10V, regFVRNG5V);
            FillArrayWith2Values(regMeasureVRNGSet,  0,        numPinsB, regMVRNG5V,  regMVRNG2p5V);
            FillArrayWith2Values(regAMCSet,          0,        numPinsB, regAMCFALSE, regAMCTRUE);

            VERBOSE(VI.SetAmmeterCompensation(pinsB, AMCPortSet));
            VERBOSE(VI.ForceV                (pinsB, forceVPortSet, forceVRNGPortSet));

            const double railVmax1(VI.GetRailVmax(pinsB)[SITE_1][0]);
            const double railVmin1(VI.GetRailVmin(pinsB)[SITE_1][0]);
            const double railVmax2(VI.GetRailVmax(pinsB)[SITE_1][1]);
            const double railVmin2(VI.GetRailVmin(pinsB)[SITE_1][1]);
            FillArrayWith2Values(regClampVmaxSet,    0,        numPinsA, ClampsV::GetSlaveVclHi(testingForceV1, railVmax1), ClampsV::GetSlaveVclHi(testingForceV2, railVmax2));
            FillArrayWith2Values(regClampVmaxSet,    numPinsA, numPinsB, ClampsV::GetSlaveVclHi(testingForceV1, railVmax1), ClampsV::GetSlaveVclHi(testingForceV2, railVmax2));
            FillArrayWith2Values(regClampVminSet,    0,        numPinsA, ClampsV::GetSlaveVclLo(testingForceV1, railVmin1), ClampsV::GetSlaveVclLo(testingForceV2, railVmin2));
            FillArrayWith2Values(regClampVminSet,    numPinsA, numPinsB, ClampsV::GetSlaveVclLo(testingForceV1, railVmin1), ClampsV::GetSlaveVclLo(testingForceV2, railVmin2));

            VERBOSE_CHECK(checkClose   (pins,  forceVSet,      VI.GetForceV(pins),        PRECISION));
            VERBOSE_CHECK(checkClose   (pins,  forceVRNGSet,   VI.GetForceVRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose   (pins,  measureVRNGSet, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkEqual   (pins,  VI_FORCE_V,     VI.GetForceType(pins)               ));
            VERBOSE_CHECK(checkEqual   (pins,  AMCSet,         VI.GetAmmeterCompensationState(pins)));
            VERBOSE_CHECK(checkRegister(pinsB, FV_REF_REG_NAME,      FV_REF,      FV_REF_SET_VAL,      FV_REF_SET_VAL_OFFSET,      regForceVSet));
            VERBOSE_CHECK(checkRegister(pinsB, FCM_CSR_REG_NAME,     FCM_CSR, {
                {FCM_CSR_FV_RNG,      FCM_CSR_FV_RNG_OFFSET,      regForceVRNGSet},
                {FCM_CSR_MV_RNG,      FCM_CSR_MV_RNG_OFFSET,      regMeasureVRNGSet},
                {FCM_CSR_FV_MODE,     FCM_CSR_FV_MODE_OFFSET,     UnsignedM1D(numPins, regFVMODE)},
                {FCM_CSR_AMC,         FCM_CSR_AMC_OFFSET,         regAMCSet},
            }));
            rsrcSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmaxSet[site][pinMLIndex] },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVminSet[site][pinMLIndex] }
                }));
            });
        }

        subTestHeader("Test that AMC will be updated even No-Op on VI.ForceV()");
        nonAMCStatus = !VI.GetAmmeterCompensationState(pins);
        StructuredVariableCast<UnsignedM1D>(nonAMCStatus, regNonAMCStatus);
        VERBOSE(VI.SetAmmeterCompensation(pinsA, nonAMCStatus));
        VERBOSE(VI.ForceV (pinsA, VI.GetForceV(pinsA), VI.GetForceVRange(pinsA)));
        VERBOSE_CHECK(checkEqual (pins, nonAMCStatus,  VI.GetAmmeterCompensationState(pins)));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_AMC, FCM_CSR_AMC_OFFSET, regNonAMCStatus));

        // remove this subtest due to new a/b port rules.
        // Non-Scalar test for last port wins style

        // subTestHeader("Test last port wins style of forceV API");

        // testingForceV1 = VRNG[0];
        // testingForceV2 = VRNG[1];
        // if(std::max(testingForceV1, testingForceV2) <= forceVMax && std::min(testingForceV1, testingForceV2) >= forceVMin) {
        //     FillArray(forceVSet, { {numPinsA, testingForceV1}
        //                          , {numPinsB, testingForceV2}});
        //     FillArray(forceVRNGSet, { {numPinsA, VRNG[1]}
        //                             , {numPinsB, VRNG[2]}});
        //     FillArray(AMCSet, { {numPinsA, true}
        //                       , {numPinsB, false}});
        //     VERBOSE(VI.SetAmmeterCompensation(pins, AMCSet));
        //     VERBOSE(VI.ForceV          (pins, forceVSet, forceVRNGSet));
        //     VERBOSE_CHECK(checkClose   (pins,  testingForceV2, VI.GetForceV(pins),        PRECISION));
        //     VERBOSE_CHECK(checkClose   (pins,  VRNG[2],        VI.GetForceVRange(pins),   PRECISION));
        //     VERBOSE_CHECK(checkClose   (pins,  VRNG[1],        VI.GetMeasureVRange(pins), PRECISION));
        //     VERBOSE_CHECK(checkEqual   (pins,  VI_FORCE_V,     VI.GetForceType(pins)               ));
        //     VERBOSE_CHECK(checkEqual   (pins,  false,          VI.GetAmmeterCompensationState(pins)));
        //     VERBOSE_CHECK(checkRegister(pinsB, FV_REF_REG_NAME,      FV_REF,      FV_REF_SET_VAL,      FV_REF_SET_VAL_OFFSET,  (unsigned)ForceV::GetForceVREF(testingForceV2, int(regFVRNG10V))));  //2s-comp of (expforceV/LSB)
        //     VERBOSE_CHECK(checkRegister(pinsB, FCM_CSR_REG_NAME,     FCM_CSR, {
        //         {FCM_CSR_FV_RNG,      FCM_CSR_FV_RNG_OFFSET,      regFVRNG10V},
        //         {FCM_CSR_MV_RNG,      FCM_CSR_MV_RNG_OFFSET,      regMVRNG5V},
        //         {FCM_CSR_FV_MODE,     FCM_CSR_FV_MODE_OFFSET,     regFVMODE},
        //         {FCM_CSR_AMC,         FCM_CSR_AMC_OFFSET,         regAMCFALSE},
        //     }));
        //     rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
        //         VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
        //         VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
        //             { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(testingForceV2) },
        //             { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(testingForceV2) }
        //         }));
        //     });

        //     FillArray(forceVSet, { {numPinsA, testingForceV2}
        //                          , {numPinsB, testingForceV1}});
        //     FillArray(forceVRNGSet, { {numPinsA, VRNG[2]}
        //                             , {numPinsB, VRNG[1]}});
        //     FillArray(AMCSet, { {numPinsA, false}
        //                       , {numPinsB, true}});
        //     VERBOSE(VI.SetAmmeterCompensation(pinsB+pinsA, AMCSet));
        //     VERBOSE(VI.ForceV          (pinsB+pinsA, forceVSet, forceVRNGSet));
        //     VERBOSE_CHECK(checkClose   (pins,  testingForceV1, VI.GetForceV(pins),        PRECISION));
        //     VERBOSE_CHECK(checkClose   (pins,  VRNG[1],        VI.GetForceVRange(pins),   PRECISION));
        //     VERBOSE_CHECK(checkClose   (pins,  VRNG[0],        VI.GetMeasureVRange(pins), PRECISION));
        //     VERBOSE_CHECK(checkEqual   (pins,  VI_FORCE_V,     VI.GetForceType(pins)               ));
        //     VERBOSE_CHECK(checkEqual   (pins,  true,           VI.GetAmmeterCompensationState(pins)));
        //     VERBOSE_CHECK(checkRegister(pinsA, FV_REF_REG_NAME,      FV_REF,      FV_REF_SET_VAL,      FV_REF_SET_VAL_OFFSET,  (unsigned)ForceV::GetForceVREF(testingForceV1, int(regFVRNG5V))));  //2s-comp of (expforceV/LSB)
        //     VERBOSE_CHECK(checkRegister(pinsB, FCM_CSR_REG_NAME,     FCM_CSR, {
        //         {FCM_CSR_FV_RNG,      FCM_CSR_FV_RNG_OFFSET,      regFVRNG5V},
        //         {FCM_CSR_MV_RNG,      FCM_CSR_MV_RNG_OFFSET,      regMVRNG2p5V},
        //         {FCM_CSR_FV_MODE,     FCM_CSR_FV_MODE_OFFSET,     regFVMODE},
        //         {FCM_CSR_AMC,         FCM_CSR_AMC_OFFSET,         regAMCTRUE},
        //     }));
        //     rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
        //         VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
        //         VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
        //             { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(testingForceV1) },
        //             { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(testingForceV1) }
        //         }));
        //     });
        // }

        // Check the behavior of slave pins in FV type with different forceV value
        subTestHeader("Check the behavior of slave pins in FV type with different forceV value");
        if(VCL_REF_HI_LSB <= forceVMax) {
            VERBOSE(VI.ForceV(pinsA, VCL_REF_HI_LSB));
            const double railVmax(VI.GetRailVmax(pinsA)[SITE_1][0]);
            const double railVmin(VI.GetRailVmin(pinsA)[SITE_1][0]);
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(VCL_REF_HI_LSB, railVmax) },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(VCL_REF_HI_LSB, railVmin) }
                }));
            });
        }

        if(-VCL_REF_HI_LSB >= forceVMin) {
            VERBOSE(VI.ForceV(pinsB, -VCL_REF_HI_LSB));
            const double railVmax(VI.GetRailVmax(pinsB)[SITE_1][0]);
            const double railVmin(VI.GetRailVmin(pinsB)[SITE_1][0]);
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(VCL_REF_LO_LSB, railVmax) },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(VCL_REF_LO_LSB, railVmin) }
                }));
            });
        }

        subTestHeader("Negative test for ForceV");
        NEGATIVE(VI.ForceV(pins, Higher(forceVMax)));
        NEGATIVE(VI.ForceV(pins, Lower (forceVMin)));

        subTestHeader("ForceV modifies MeasureVRange");
        constexpr double testForceVmax(3);
        constexpr double testForceVmin(0);
        if(testForceVmax <= forceVMax && testForceVmin >= forceVMin) {
            constexpr double force0V(0.0);
            VI.ForceV(pins, force0V);
            constexpr double setMeasureVRange(1.0);
            unsigned mvRng(0);
            VERBOSE(VI.SetMeasureVRange(pinsA, setMeasureVRange));
            VERBOSE_CHECK(checkClose(pins, LTXC::VI100_SUP_LIB::HwMVRangeInfo(setMeasureVRange).GetRange(), VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, mvRng));
            double forceV(3);
            mvRng = 2;
            VERBOSE(VI.ForceV(pinsB, forceV));
            VERBOSE_CHECK(checkClose(pins, LTXC::VI100_SUP_LIB::HwMVRangeInfo(forceV).GetRange(), VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, mvRng));
            forceV = 1;
            mvRng = 0;
            VERBOSE(VI.ForceV(pinsA, forceV));
            VERBOSE_CHECK(checkClose(pins, LTXC::VI100_SUP_LIB::HwMVRangeInfo(forceV).GetRange(), VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, mvRng));
        }

        // Set to default forceV
        subTestHeader("Restore to default");
        VERBOSE(VI.SetAmmeterCompensation(pins, VI100_DEF_AMMETERCOMPENSATION_STATE));
        VERBOSE(VI.ForceV   (pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pins));
        VERBOSE(VI.SetMeasureVRange (pins, VI100_DEF_MEASURE_VRANGE));
    }

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_FORCEI
//------------------------------------------------------------------------------
// Test ForceI API's
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(ForceI)
{
    PrintTestName();

    std::stringstream ss;
    const PinML&       pinsMaster     (pinGangableAB);
    constexpr uint32_t regFIRNGI500NA (0);
    constexpr uint32_t regFIRNGI5UA   (1);
    constexpr uint32_t regFIRNGI50UA  (2);
    constexpr uint32_t regFIRNGI500UA (3);
    constexpr uint32_t regFIRNGI5MA   (4);
    constexpr uint32_t regFIRNGI50MA  (5);
    constexpr uint32_t regFIRNGI500MA (6);
    constexpr uint32_t regFIMODE      (0);
    constexpr uint32_t regAMCTRUE     (1);
    constexpr uint32_t regAMCFALSE    (0);

    struct ForceITestStruct
    {
        bool   autoIRNGFlag;
        bool   isPortA;
        double expForceI;
        double setForceIRNG;
        double expForceIRNG;
        bool   expAMC;
        const uint16_t expRegFIREF;  //2s-comp of (expForceI /LSB)
        const uint32_t expRegFIRNG;

        ForceITestStruct(bool autoIRNGFlag,  bool isPortA, double expForceI, double setForceIRNG, double expForceIRNG,  bool expAMC, const uint16_t expRegFIREF, const uint32_t expRegFIRNG) :
            autoIRNGFlag(autoIRNGFlag), isPortA(isPortA), expForceI(expForceI), setForceIRNG(setForceIRNG), expForceIRNG(expForceIRNG), expAMC(expAMC), expRegFIREF(expRegFIREF), expRegFIRNG(expRegFIRNG) {}
    };

    std::vector<ForceITestStruct> forceIScalarTestStructs = { // NOTE: Since ForceI = 0.5A and default VClamps = 2.5V cause over-power, the related cases are commented out.
        //  autoIRNGFlag      isPortA                            expForceI                     setForceIRNG                 expForceIRNG            expAMC                                           expRegFIREF                                      expRegFIRNG
        //  autoIRNG => VI.ForceI(expForceI)                                                                                                        // FIXME_AMC, all odd rows changed from true to false for expAMC
        {      true,           true,                  Lower(500e-9) * gangFactor,          500e-9 * gangFactor,       500e-9 * gangFactor,       false,    ForceI::GetForceIREF(  Lower(500e-9) * gangFactor, gangFactor, int(regFIRNGI500NA)),    regFIRNGI500NA },
        {      true,           true,                    Lower(5e-6) * gangFactor,            5e-6 * gangFactor,         5e-6 * gangFactor,       false,    ForceI::GetForceIREF(    Lower(5e-6) * gangFactor, gangFactor, int(regFIRNGI5UA)  ),    regFIRNGI5UA   },
        {      true,           true,                   Lower(50e-6) * gangFactor,           50e-6 * gangFactor,        50e-6 * gangFactor,       false,    ForceI::GetForceIREF(   Lower(50e-6) * gangFactor, gangFactor, int(regFIRNGI50UA) ),    regFIRNGI50UA  },
        {      true,           true,                  Lower(500e-6) * gangFactor,          500e-6 * gangFactor,       500e-6 * gangFactor,       false,    ForceI::GetForceIREF(  Lower(500e-6) * gangFactor, gangFactor, int(regFIRNGI500UA)),    regFIRNGI500UA },
        {      true,           true,                    Lower(5e-3) * gangFactor,            5e-3 * gangFactor,         5e-3 * gangFactor,       false,    ForceI::GetForceIREF(    Lower(5e-3) * gangFactor, gangFactor, int(regFIRNGI5MA)  ),    regFIRNGI5MA   },
        {      true,           true,                   Lower(50e-3) * gangFactor,           50e-3 * gangFactor,        50e-3 * gangFactor,       false,    ForceI::GetForceIREF(   Lower(50e-3) * gangFactor, gangFactor, int(regFIRNGI50MA) ),    regFIRNGI50MA  },
        // {      true,           true,                  Lower(500e-3) * gangFactor,          500e-3 * gangFactor,       500e-3 * gangFactor,       false,    ForceI::GetForceIREF(  Lower(500e-3) * gangFactor, gangFactor, int(regFIRNGI500MA)),    regFIRNGI500MA },
        {      true,          false,                         500e-9 * gangFactor,          500e-9 * gangFactor,       500e-9 * gangFactor,       false,    ForceI::GetForceIREF(         500e-9 * gangFactor, gangFactor, int(regFIRNGI500NA)),    regFIRNGI500NA },
        {      true,          false,                           5e-6 * gangFactor,            5e-6 * gangFactor,         5e-6 * gangFactor,       false,    ForceI::GetForceIREF(           5e-6 * gangFactor, gangFactor, int(regFIRNGI5UA)  ),    regFIRNGI5UA   },
        {      true,          false,                          50e-6 * gangFactor,           50e-6 * gangFactor,        50e-6 * gangFactor,       false,    ForceI::GetForceIREF(          50e-6 * gangFactor, gangFactor, int(regFIRNGI50UA) ),    regFIRNGI50UA  },
        {      true,          false,                         500e-6 * gangFactor,          500e-6 * gangFactor,       500e-6 * gangFactor,       false,    ForceI::GetForceIREF(         500e-6 * gangFactor, gangFactor, int(regFIRNGI500UA)),    regFIRNGI500UA },
        {      true,          false,                           5e-3 * gangFactor,            5e-3 * gangFactor,         5e-3 * gangFactor,       false,    ForceI::GetForceIREF(           5e-3 * gangFactor, gangFactor, int(regFIRNGI5MA)  ),    regFIRNGI5MA   },
        {      true,          false,                          50e-3 * gangFactor,           50e-3 * gangFactor,        50e-3 * gangFactor,       false,    ForceI::GetForceIREF(          50e-3 * gangFactor, gangFactor, int(regFIRNGI50MA) ),    regFIRNGI50MA  },
        // {      true,          false,                         500e-3 * gangFactor,          500e-3 * gangFactor,       500e-3 * gangFactor,       false,    ForceI::GetForceIREF(         500e-3 * gangFactor, gangFactor, int(regFIRNGI500MA)),    regFIRNGI500MA },
        {      true,          false,                Higher(-500e-9) * gangFactor,          500e-9 * gangFactor,       500e-9 * gangFactor,       false,    ForceI::GetForceIREF(Higher(-500e-9) * gangFactor, gangFactor, int(regFIRNGI500NA)),    regFIRNGI500NA },
        {      true,          false,                  Higher(-5e-6) * gangFactor,            5e-6 * gangFactor,         5e-6 * gangFactor,       false,    ForceI::GetForceIREF(  Higher(-5e-6) * gangFactor, gangFactor, int(regFIRNGI5UA)  ),    regFIRNGI5UA   },
        {      true,          false,                 Higher(-50e-6) * gangFactor,           50e-6 * gangFactor,        50e-6 * gangFactor,       false,    ForceI::GetForceIREF( Higher(-50e-6) * gangFactor, gangFactor, int(regFIRNGI50UA) ),    regFIRNGI50UA  },
        {      true,          false,                Higher(-500e-6) * gangFactor,          500e-6 * gangFactor,       500e-6 * gangFactor,       false,    ForceI::GetForceIREF(Higher(-500e-6) * gangFactor, gangFactor, int(regFIRNGI500UA)),    regFIRNGI500UA },
        {      true,          false,                  Higher(-5e-3) * gangFactor,            5e-3 * gangFactor,         5e-3 * gangFactor,       false,    ForceI::GetForceIREF(  Higher(-5e-3) * gangFactor, gangFactor, int(regFIRNGI5MA)  ),    regFIRNGI5MA   },
        {      true,          false,                 Higher(-50e-3) * gangFactor,           50e-3 * gangFactor,        50e-3 * gangFactor,       false,    ForceI::GetForceIREF( Higher(-50e-3) * gangFactor, gangFactor, int(regFIRNGI50MA) ),    regFIRNGI50MA  },
        // {      true,          false,                Higher(-500e-3) * gangFactor,          500e-3 * gangFactor,       500e-3 * gangFactor,       false,    ForceI::GetForceIREF(Higher(-500e-3) * gangFactor, gangFactor, int(regFIRNGI500MA)),    regFIRNGI500MA },
        {      true,           true,                        -500e-9 * gangFactor,          500e-9 * gangFactor,       500e-9 * gangFactor,       false,    ForceI::GetForceIREF(        -500e-9 * gangFactor, gangFactor, int(regFIRNGI500NA)),    regFIRNGI500NA },
        {      true,           true,                          -5e-6 * gangFactor,            5e-6 * gangFactor,         5e-6 * gangFactor,       false,    ForceI::GetForceIREF(          -5e-6 * gangFactor, gangFactor, int(regFIRNGI5UA)  ),    regFIRNGI5UA   },
        {      true,           true,                         -50e-6 * gangFactor,           50e-6 * gangFactor,        50e-6 * gangFactor,       false,    ForceI::GetForceIREF(         -50e-6 * gangFactor, gangFactor, int(regFIRNGI50UA) ),    regFIRNGI50UA  },
        {      true,           true,                        -500e-6 * gangFactor,          500e-6 * gangFactor,       500e-6 * gangFactor,       false,    ForceI::GetForceIREF(        -500e-6 * gangFactor, gangFactor, int(regFIRNGI500UA)),    regFIRNGI500UA },
        {      true,           true,                          -5e-3 * gangFactor,            5e-3 * gangFactor,         5e-3 * gangFactor,       false,    ForceI::GetForceIREF(          -5e-3 * gangFactor, gangFactor, int(regFIRNGI5MA)  ),    regFIRNGI5MA   },
        {      true,           true,                         -50e-3 * gangFactor,           50e-3 * gangFactor,        50e-3 * gangFactor,       false,    ForceI::GetForceIREF(         -50e-3 * gangFactor, gangFactor, int(regFIRNGI50MA) ),    regFIRNGI50MA  },
        // {      true,           true,                        -500e-3 * gangFactor,          500e-3 * gangFactor,       500e-3 * gangFactor,       false,    ForceI::GetForceIREF(        -500e-3 * gangFactor, gangFactor, int(regFIRNGI500MA)),    regFIRNGI500MA },
        // non-autoIRNG => VI.ForceI(expForceI, expForceI
        {      false,          true,     -FI_REF_SET_VAL_LSB_arr[0] * gangFactor,   Lower(500e-9 * gangFactor),       500e-9 * gangFactor,       false,    ForceI::GetForceIREF(-FI_REF_SET_VAL_LSB_arr[0] * gangFactor, gangFactor, int(regFIRNGI500NA)),    regFIRNGI500NA },
        {      false,          true,     -FI_REF_SET_VAL_LSB_arr[1] * gangFactor,     Lower(5e-6 * gangFactor),         5e-6 * gangFactor,       false,    ForceI::GetForceIREF(-FI_REF_SET_VAL_LSB_arr[1] * gangFactor, gangFactor, int(regFIRNGI5UA)  ),    regFIRNGI5UA   },
        {      false,          true,     -FI_REF_SET_VAL_LSB_arr[2] * gangFactor,    Lower(50e-6 * gangFactor),        50e-6 * gangFactor,       false,    ForceI::GetForceIREF(-FI_REF_SET_VAL_LSB_arr[2] * gangFactor, gangFactor, int(regFIRNGI50UA) ),    regFIRNGI50UA  },
        {      false,          true,     -FI_REF_SET_VAL_LSB_arr[3] * gangFactor,   Lower(500e-6 * gangFactor),       500e-6 * gangFactor,       false,    ForceI::GetForceIREF(-FI_REF_SET_VAL_LSB_arr[3] * gangFactor, gangFactor, int(regFIRNGI500UA)),    regFIRNGI500UA },
        {      false,          true,     -FI_REF_SET_VAL_LSB_arr[4] * gangFactor,     Lower(5e-3 * gangFactor),         5e-3 * gangFactor,       false,    ForceI::GetForceIREF(-FI_REF_SET_VAL_LSB_arr[4] * gangFactor, gangFactor, int(regFIRNGI5MA)  ),    regFIRNGI5MA   },
        {      false,          true,     -FI_REF_SET_VAL_LSB_arr[5] * gangFactor,    Lower(50e-3 * gangFactor),        50e-3 * gangFactor,       false,    ForceI::GetForceIREF(-FI_REF_SET_VAL_LSB_arr[5] * gangFactor, gangFactor, int(regFIRNGI50MA) ),    regFIRNGI50MA  },
        // {      false,          true,     -FI_REF_SET_VAL_LSB_arr[6] * gangFactor,   Lower(500e-3 * gangFactor),       500e-3 * gangFactor,       false,    ForceI::GetForceIREF(-FI_REF_SET_VAL_LSB_arr[6] * gangFactor, gangFactor, int(regFIRNGI500MA)),   regFIRNGI500MA },
        {      false,          true,                                            0,   Lower(500e-9 * gangFactor),       500e-9 * gangFactor,       false,    ForceI::GetForceIREF(                         0 * gangFactor, gangFactor, int(regFIRNGI500NA)),    regFIRNGI500NA },
        {      false,          true,                                            0,     Lower(5e-6 * gangFactor),         5e-6 * gangFactor,       false,    ForceI::GetForceIREF(                         0 * gangFactor, gangFactor, int(regFIRNGI5UA)  ),    regFIRNGI5UA   },
        {      false,          true,                                            0,    Lower(50e-6 * gangFactor),        50e-6 * gangFactor,       false,    ForceI::GetForceIREF(                         0 * gangFactor, gangFactor, int(regFIRNGI50UA) ),    regFIRNGI50UA  },
        {      false,          true,                                            0,   Lower(500e-6 * gangFactor),       500e-6 * gangFactor,       false,    ForceI::GetForceIREF(                         0 * gangFactor, gangFactor, int(regFIRNGI500UA)),    regFIRNGI500UA },
        {      false,          true,                                            0,     Lower(5e-3 * gangFactor),         5e-3 * gangFactor,       false,    ForceI::GetForceIREF(                         0 * gangFactor, gangFactor, int(regFIRNGI5MA)  ),    regFIRNGI5MA   },
        {      false,          true,                                            0,    Lower(50e-3 * gangFactor),        50e-3 * gangFactor,       false,    ForceI::GetForceIREF(                         0 * gangFactor, gangFactor, int(regFIRNGI50MA) ),    regFIRNGI50MA  },
        // {      false,          true,                                            0,   Lower(500e-3 * gangFactor),       500e-3 * gangFactor,       false,    ForceI::GetForceIREF(                         0 * gangFactor, gangFactor, int(regFIRNGI500MA)),   regFIRNGI500MA },
        {      false,          true,      FI_REF_SET_VAL_LSB_arr[0] * gangFactor,   Lower(500e-9 * gangFactor),       500e-9 * gangFactor,       false,    ForceI::GetForceIREF( FI_REF_SET_VAL_LSB_arr[0] * gangFactor, gangFactor, int(regFIRNGI500NA)),    regFIRNGI500NA },
        {      false,          true,      FI_REF_SET_VAL_LSB_arr[1] * gangFactor,     Lower(5e-6 * gangFactor),         5e-6 * gangFactor,       false,    ForceI::GetForceIREF( FI_REF_SET_VAL_LSB_arr[1] * gangFactor, gangFactor, int(regFIRNGI5UA)  ),    regFIRNGI5UA   },
        {      false,          true,      FI_REF_SET_VAL_LSB_arr[2] * gangFactor,    Lower(50e-6 * gangFactor),        50e-6 * gangFactor,       false,    ForceI::GetForceIREF( FI_REF_SET_VAL_LSB_arr[2] * gangFactor, gangFactor, int(regFIRNGI50UA) ),    regFIRNGI50UA  },
        {      false,          true,      FI_REF_SET_VAL_LSB_arr[3] * gangFactor,   Lower(500e-6 * gangFactor),       500e-6 * gangFactor,       false,    ForceI::GetForceIREF( FI_REF_SET_VAL_LSB_arr[3] * gangFactor, gangFactor, int(regFIRNGI500UA)),    regFIRNGI500UA },
        {      false,          true,      FI_REF_SET_VAL_LSB_arr[4] * gangFactor,     Lower(5e-3 * gangFactor),         5e-3 * gangFactor,       false,    ForceI::GetForceIREF( FI_REF_SET_VAL_LSB_arr[4] * gangFactor, gangFactor, int(regFIRNGI5MA)  ),    regFIRNGI5MA   },
        {      false,          true,      FI_REF_SET_VAL_LSB_arr[5] * gangFactor,    Lower(50e-3 * gangFactor),        50e-3 * gangFactor,       false,    ForceI::GetForceIREF( FI_REF_SET_VAL_LSB_arr[5] * gangFactor, gangFactor, int(regFIRNGI50MA) ),    regFIRNGI50MA  },
        // {      false,          true,      FI_REF_SET_VAL_LSB_arr[6] * gangFactor,   Lower(500e-3 * gangFactor),       500e-3 * gangFactor,       false,    ForceI::GetForceIREF( FI_REF_SET_VAL_LSB_arr[6] * gangFactor, gangFactor, int(regFIRNGI500MA)),   regFIRNGI500MA },
        {      false,          true,                         500e-9 * gangFactor,          500e-9 * gangFactor,       500e-9 * gangFactor,       false,    ForceI::GetForceIREF(                    500e-9 * gangFactor, gangFactor, int(regFIRNGI500NA)),    regFIRNGI500NA },
        {      false,          true,                         500e-9 * gangFactor,            5e-6 * gangFactor,         5e-6 * gangFactor,       false,    ForceI::GetForceIREF(                    500e-9 * gangFactor, gangFactor, int(regFIRNGI5UA)  ),    regFIRNGI5UA   },
        {      false,          true,                         500e-9 * gangFactor,           50e-6 * gangFactor,        50e-6 * gangFactor,       false,    ForceI::GetForceIREF(                    500e-9 * gangFactor, gangFactor, int(regFIRNGI50UA) ),    regFIRNGI50UA  },
        {      false,          true,                         500e-9 * gangFactor,          500e-6 * gangFactor,       500e-6 * gangFactor,       false,    ForceI::GetForceIREF(                    500e-9 * gangFactor, gangFactor, int(regFIRNGI500UA)),    regFIRNGI500UA },
        {      false,          true,                         500e-9 * gangFactor,            5e-3 * gangFactor,         5e-3 * gangFactor,       false,    ForceI::GetForceIREF(                    500e-9 * gangFactor, gangFactor, int(regFIRNGI5MA)  ),    regFIRNGI5MA   },
        {      false,          true,                         500e-9 * gangFactor,           50e-3 * gangFactor,        50e-3 * gangFactor,       false,    ForceI::GetForceIREF(                    500e-9 * gangFactor, gangFactor, int(regFIRNGI50MA) ),    regFIRNGI50MA  },
        // {      false,          true,                         500e-9 * gangFactor,          500e-3 * gangFactor,       500e-3 * gangFactor,       false,    ForceI::GetForceIREF(                    500e-9 * gangFactor, gangFactor, int(regFIRNGI500MA)),   regFIRNGI500MA },
        {      false,         false,                        -500e-9 * gangFactor,         -500e-9 * gangFactor,       500e-9 * gangFactor,       false,    ForceI::GetForceIREF(                   -500e-9 * gangFactor, gangFactor, int(regFIRNGI500NA)),    regFIRNGI500NA },
        {      false,         false,                        -500e-9 * gangFactor,           -5e-6 * gangFactor,         5e-6 * gangFactor,       false,    ForceI::GetForceIREF(                   -500e-9 * gangFactor, gangFactor, int(regFIRNGI5UA)  ),    regFIRNGI5UA   },
        {      false,         false,                        -500e-9 * gangFactor,          -50e-6 * gangFactor,        50e-6 * gangFactor,       false,    ForceI::GetForceIREF(                   -500e-9 * gangFactor, gangFactor, int(regFIRNGI50UA) ),    regFIRNGI50UA  },
        {      false,         false,                        -500e-9 * gangFactor,         -500e-6 * gangFactor,       500e-6 * gangFactor,       false,    ForceI::GetForceIREF(                   -500e-9 * gangFactor, gangFactor, int(regFIRNGI500UA)),    regFIRNGI500UA },
        {      false,         false,                        -500e-9 * gangFactor,           -5e-3 * gangFactor,         5e-3 * gangFactor,       false,    ForceI::GetForceIREF(                   -500e-9 * gangFactor, gangFactor, int(regFIRNGI5MA)  ),    regFIRNGI5MA   },
        {      false,         false,                        -500e-9 * gangFactor,          -50e-3 * gangFactor,        50e-3 * gangFactor,       false,    ForceI::GetForceIREF(                   -500e-9 * gangFactor, gangFactor, int(regFIRNGI50MA) ),    regFIRNGI50MA  },
        // {      false,         false,                        -500e-9 * gangFactor,         -500e-3 * gangFactor,       500e-3 * gangFactor,       false,    ForceI::GetForceIREF(                   -500e-9 * gangFactor, gangFactor, int(regFIRNGI500MA)),    regFIRNGI500MA }
    };

    {
        const PinML& pins          (pinMainAB                          );
        const PinML& pinsA         (pinMainA                           );
        const PinML& pinsB         (pinMainB                           );
        const int    numPins       (pins.GetNumPins()                  );
        const int    numPinsA      (pinsA.GetNumPins()                 );
        const int    numPinsB      (pinsB.GetNumPins()                 );
        const double forceIMax     (VI100_MAX_FORCEI                   );
        const double forceIMin     (VI100_MIN_FORCEI                   );
        const double forceIRangeMax(VI100_MAX_FORCE_IRANGE * gangFactor);
        const double forceIRangeMin(VI100_MIN_FORCE_IRANGE * gangFactor);
        const double defaultFIRNG  (VI100_DEF_FORCE_IRANGE * gangFactor);
        const StaticGangedSlaveResource rsrcStaticSlaveA(pinsA, gangFactor);
        const StaticGangedSlaveResource rsrcStaticSlaveB(pinsB, gangFactor);

        // Scalar test
        subTestHeader("Scalar test of VI.ForceI()");

        for (ForceITestStruct forceITest: forceIScalarTestStructs) {
            const PinML& testPins(forceITest.isPortA ? pinsA : pinsB);

            ss.str(""); ss.clear();
            ss << "pins: " << testPins
               << ", AMC: " << forceITest.expAMC
               << ", forceI: " << forceITest.expForceI
               << ", setForceIRNG: " << forceITest.setForceIRNG
               << ", forceIRNG: " << forceITest.expForceIRNG;
            subTestHeader(ss.str());

            VERBOSE(VI.SetAmmeterCompensation(testPins, forceITest.expAMC));

            if (forceITest.autoIRNGFlag) {
                // automatic range
                VERBOSE(VI.ForceI(testPins, forceITest.expForceI));
            } else {
                // non-automatic range
                VERBOSE(VI.ForceI(testPins, forceITest.expForceI, forceITest.setForceIRNG));
            }

            VERBOSE_CHECK(checkEqual   (pins,     forceITest.expAMC,       VI.GetAmmeterCompensationState(pins)));
            VERBOSE_CHECK(checkClose   (pins,     forceITest.expForceI,    VI.GetForceI(pins),        PRECISION));
            VERBOSE_CHECK(checkClose   (pins,     forceITest.expForceIRNG, VI.GetForceIRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose   (pins,     forceITest.expForceIRNG, VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkEqual   (pins,     VI_FORCE_I,              VI.GetForceType(pins)               ));
            VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME,        FCM_CSR, {
                { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     forceITest.expAMC ? regAMCTRUE : regAMCFALSE },
                { FCM_CSR_IRNG,    FCM_CSR_IRNG_OFFSET,    forceITest.expRegFIRNG                       },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE                                    },
            }));
            VERBOSE_CHECK(checkRegister(testPins, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, forceITest.expRegFIREF));
            if (forceITest.isPortA) {
                rsrcStaticSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FCM_CSR_REG_NAME, FCM_CSR, {
                        { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     forceITest.expAMC ? regAMCTRUE : regAMCFALSE },
                        { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE                                    },
                    }));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, forceITest.expRegFIREF));
                });
            } else {
                rsrcStaticSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, FCM_CSR_REG_NAME, FCM_CSR, {
                        { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     forceITest.expAMC ? regAMCTRUE : regAMCFALSE },
                        { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE                                    },
                    }));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, forceITest.expRegFIREF));
                });
            }
        }

        // Test that AMC will be updated even No-Op on VI.ForceI()
        subTestHeader("Test that AMC will be updated even No-Op on VI.ForceI()");
        BoolM1D portAmcState = VI.GetAmmeterCompensationState(pinsA);
        BoolM1D amcState = VI.GetAmmeterCompensationState(pins);
        FloatM1D testAMCforceI    = VI.GetForceI(pinsA);
        FloatM1D testAMCforceIRNG = VI.GetForceIRange(pinsA);
        UnsignedM1D regAMCM1D = StructuredVariableCast<UnsignedM1D>(!portAmcState);

        VERBOSE(VI.SetAmmeterCompensation(pinsA, !portAmcState));
        VERBOSE(VI.ForceI(pinsA, testAMCforceI, testAMCforceIRNG));
        VERBOSE_CHECK(checkEqual   (pins, !amcState, VI.GetAmmeterCompensationState(pins)));
        // FIXME_AMC, AMC should always be disabled in FI mode for both master and slaves, so the following test can be removed
        // VERBOSE_CHECK(checkRegister(pinsA, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_AMC, FCM_CSR_AMC_OFFSET, regAMCM1D));
        // rsrcStaticSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
        //     VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_AMC, FCM_CSR_AMC_OFFSET, regAMCM1D[site][pinMLIndex]));
        // });

        // Non-Scalar test
        subTestHeader("Non-Scalar test of VI.ForceI()");
        FloatM1D    forceISet       (numPins );
        FloatM1D    forceIPortSet   (numPinsA);
        FloatM1D    forceIRNGSet    (numPins );
        FloatM1D    forceIRNGPortSet(numPinsA);
        FloatM1D    expForceIRNG    (numPins );
        UnsignedM1D expRegForceIRNG (numPinsA);
        UnsignedM1D expRegForceIREF (numPinsA);
        BoolM1D     AMCSet          (numPins );
        BoolM1D     AMCPortSet      (numPinsA);
        UnsignedM1D expRegAMCPortSet(numPinsA);
        double      testForceI1;
        double      testForceI2;

        testForceI1 = 500e-9 * gangFactor;
        testForceI2 = Higher(-5e-6 * gangFactor);
        if (std::max(testForceI1, testForceI2) <= forceIMax && std::min(testForceI1, testForceI2) >= forceIMin) {
            ss.str(""); ss.clear();
            ss << "pins: " << pinsA
               << ", AMC: " << "[false, false]" // FIXME_AMC, first one changed from true to false
               << ", forceI: [" << testForceI1 << ", " << testForceI2
               << ", setForceIRNG: auto ForceI Range"
               << ", expForceIRNG: [" << 500e-9 * gangFactor << ", " << 5e-6 * gangFactor << "]";
            subTestHeader(ss.str());
            FillArrayWith2Values(forceIPortSet,    0,        numPinsA, testForceI1,          testForceI2       );
            FillArrayWith2Values(forceISet,        0,        numPinsA, testForceI1,          testForceI2       );
            FillArrayWith2Values(forceISet,        numPinsA, numPinsB, testForceI1,          testForceI2       );
            FillArrayWith2Values(expForceIRNG,     0,        numPinsA, 500e-9 * gangFactor,  5e-6 * gangFactor );
            FillArrayWith2Values(expForceIRNG,     numPinsA, numPinsB, 500e-9 * gangFactor,  5e-6 * gangFactor );
            FillArrayWith2Values(expRegForceIRNG,  0,        numPinsA, regFIRNGI500NA,       regFIRNGI5UA      );
            FillArrayWith2Values(expRegForceIREF,  0,        numPinsA, (unsigned)ForceI::GetForceIREF(testForceI1, gangFactor, int(regFIRNGI500NA)), (unsigned)ForceI::GetForceIREF(testForceI2, gangFactor, int(regFIRNGI5UA)));
            FillArrayWith2Values(AMCPortSet,       0,        numPinsA, true,                 false             );
            FillArrayWith2Values(AMCSet,           0,        numPinsA, true,                 false             );
            FillArrayWith2Values(AMCSet,           numPinsA, numPinsB, true,                 false             );
            FillArrayWith2Values(expRegAMCPortSet, 0,        numPinsA, (unsigned)0,          (unsigned)0                 ); // FIXME_AMC, first one changed from 1 to 0
            VERBOSE(VI.SetAmmeterCompensation(pinsA, AMCPortSet));
            VERBOSE(VI.ForceI(pinsA, forceIPortSet));
            VERBOSE_CHECK(checkEqual   (pins,  AMCSet,           VI.GetAmmeterCompensationState(pins)));
            VERBOSE_CHECK(checkClose   (pins,  forceISet,        VI.GetForceI(pins),        PRECISION));
            VERBOSE_CHECK(checkClose   (pins,  expForceIRNG,     VI.GetForceIRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose   (pins,  expForceIRNG,     VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkEqual   (pins,  VI_FORCE_I,       VI.GetForceType(pins)               ));
            VERBOSE_CHECK(checkRegister(pinsA, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     expRegAMCPortSet                 },
                { FCM_CSR_IRNG,    FCM_CSR_IRNG_OFFSET,    expRegForceIRNG                  },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, UnsignedM1D(numPinsA, regFIMODE) },
            }));
            VERBOSE_CHECK(checkRegister(pinsA, FI_REF_REG_NAME,  FI_REF,  FI_REF_SET_VAL,   FI_REF_SET_VAL_OFFSET,  expRegForceIREF ));
            rsrcStaticSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FCM_CSR_REG_NAME, FCM_CSR, {
                    { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     expRegAMCPortSet[site][pinMLIndex] },
                    { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE                       },
                }));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, expRegForceIREF[site][pinMLIndex]));
            });
        }

        testForceI1 = 5e-6 * gangFactor;
        testForceI2 = -500e-9 * gangFactor;
        if (std::max(testForceI1, testForceI2) <= forceIMax && std::min(testForceI1, testForceI2) >= forceIMin) {
            ss.str(""); ss.clear();
            ss << "pins: " << pinsB
               << ", AMC: " << "[false, false]" // FIXME_AMC, second one changed from true to false
               << ", forceI: [" << testForceI1 << ", " << testForceI2
               << ", setForceIRNG: [" << 50e-6 * gangFactor << ", "  << -500e-9 * gangFactor << "]"
               << ", expForceIRNG: [" << 500e-9 * gangFactor << ", " << 5e-6 * gangFactor    << "]";
            subTestHeader(ss.str());
            FillArrayWith2Values(forceIPortSet,    0,        numPinsB, testForceI1,          testForceI2         );
            FillArrayWith2Values(forceISet,        0,        numPinsA, testForceI1,          testForceI2         );
            FillArrayWith2Values(forceISet,        numPinsA, numPinsB, testForceI1,          testForceI2         );
            FillArrayWith2Values(forceIRNGPortSet, 0,        numPinsB, 50e-6 * gangFactor,  -500e-9 * gangFactor );
            FillArrayWith2Values(expForceIRNG,     0,        numPinsA, 50e-6 * gangFactor,   500e-9 * gangFactor );
            FillArrayWith2Values(expForceIRNG,     numPinsA, numPinsB, 50e-6 * gangFactor,   500e-9 * gangFactor );
            FillArrayWith2Values(expRegForceIRNG,  0,        numPinsB, regFIRNGI50UA,        regFIRNGI500NA      );
            FillArrayWith2Values(expRegForceIREF,  0,        numPinsB, (unsigned)ForceI::GetForceIREF(testForceI1, gangFactor, int(regFIRNGI50UA)), (unsigned)ForceI::GetForceIREF(testForceI2, gangFactor, int(regFIRNGI500NA)));
            FillArrayWith2Values(AMCPortSet,       0,        numPinsB, false,                true                );
            FillArrayWith2Values(AMCSet,           0,        numPinsA, false,                true                );
            FillArrayWith2Values(AMCSet,           numPinsA, numPinsB, false,                true                );
            FillArrayWith2Values(expRegAMCPortSet, 0,        numPinsB, (unsigned)0,          (unsigned)0                   ); // FIXME_AMC, second one changed from 1 to 0
            VERBOSE(VI.SetAmmeterCompensation(pinsB, AMCPortSet));
            VERBOSE(VI.ForceI(pinsB, forceIPortSet, forceIRNGPortSet));
            VERBOSE_CHECK(checkEqual   (pins,  AMCSet,           VI.GetAmmeterCompensationState(pins)));
            VERBOSE_CHECK(checkClose   (pins,  forceISet,        VI.GetForceI(pins),        PRECISION));
            VERBOSE_CHECK(checkClose   (pins,  expForceIRNG,     VI.GetForceIRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose   (pins,  expForceIRNG,     VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkEqual   (pins,  VI_FORCE_I,       VI.GetForceType(pins)               ));
            VERBOSE_CHECK(checkRegister(pinsB, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     expRegAMCPortSet                 },
                { FCM_CSR_IRNG,    FCM_CSR_IRNG_OFFSET,    expRegForceIRNG                  },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, UnsignedM1D(numPinsA, regFIMODE) },
            }));
            VERBOSE_CHECK(checkRegister(pinsB, FI_REF_REG_NAME,  FI_REF,  FI_REF_SET_VAL,   FI_REF_SET_VAL_OFFSET,  expRegForceIREF ));
            rsrcStaticSlaveB.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_B) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, FCM_CSR_REG_NAME, FCM_CSR, {
                    { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     expRegAMCPortSet[site][pinMLIndex] },
                    { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE                          },
                }));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, expRegForceIREF[site][pinMLIndex]));
            });
        }

        subTestHeader("Test that AMC will be updated even No-Op on VI.ForceI()");
        portAmcState = VI.GetAmmeterCompensationState(pinsA);
        amcState = VI.GetAmmeterCompensationState(pins);
        testAMCforceI    = VI.GetForceI(pinsA);
        testAMCforceIRNG = VI.GetForceIRange(pinsA);
        StructuredVariableCast(!amcState, regAMCM1D);

        // FIXME, AMC should always be disabled in FI mode for both master and slaves, so the following test can be removed
        // VERBOSE(VI.SetAmmeterCompensation(pinsA, !portAmcState));
        // VERBOSE(VI.ForceI(pinsA, testAMCforceI, testAMCforceIRNG));
        // VERBOSE_CHECK(checkEqual   (pins, !amcState, VI.GetAmmeterCompensationState(pins)));
        // VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_AMC, FCM_CSR_AMC_OFFSET, regAMCM1D));
        // rsrcStaticSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
        //     VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_AMC, FCM_CSR_AMC_OFFSET, regAMCM1D[site][pinMLIndex]));
        // });

        // remove this subtest due to new a/b port rules.
        // Non-Scalar test for last win
        // subTestHeader("Test last port win style of VI.ForceI()");
        // // Set for port A and then port B. port B win.
        // testForceI1 = Lower(50e-6 * gangFactor);
        // testForceI2 = Lower(5e-6 * gangFactor);
        // if (std::max(testForceI1, testForceI2) <= forceIMax && std::min(testForceI1, testForceI2) >= forceIMin) {
        //     ss.str(""); ss.clear();
        //     ss << "pins: " << pinsA + pinsB
        //        << ", AMC[A,B]: "           << "[true, false]"
        //        << ", forceI[A,B]: ["       << testForceI1 << ", " << testForceI2 << "]"
        //        << ", setForceIRNG[A,B]: [" << 50e-6 * gangFactor << ", "  << 50e-6 * gangFactor << "]"
        //        << ", expForceIRNG: " << 50e-6 * gangFactor;
        //     subTestHeader(ss.str());
        //     FillArray(forceISet, { {numPinsA, testForceI1}
        //                          , {numPinsB, testForceI2}});
        //     FillArray(forceIRNGSet, { {numPinsA, 500e-6 * gangFactor}
        //                             , {numPinsB, 50e-6 * gangFactor }});
        //     FillArray(AMCSet, { {numPinsA, true}
        //                       , {numPinsB, false}});
        //     VERBOSE(VI.SetAmmeterCompensation(pinsA + pinsB, AMCSet));
        //     VERBOSE(VI.ForceI(pinsA + pinsB, forceISet, forceIRNGSet));
        //     VERBOSE_CHECK(checkEqual   (pins,  false,                     VI.GetAmmeterCompensationState(pins)));
        //     VERBOSE_CHECK(checkClose   (pins,  testForceI2,               VI.GetForceI(pins),        PRECISION));
        //     VERBOSE_CHECK(checkClose   (pins,  50e-6 * gangFactor,        VI.GetForceIRange(pins),   PRECISION));
        //     VERBOSE_CHECK(checkClose   (pins,  50e-6 * gangFactor,        VI.GetMeasureIRange(pins), PRECISION));
        //     VERBOSE_CHECK(checkEqual   (pins,  VI_FORCE_I,                VI.GetForceType(pins)               ));
        //     VERBOSE_CHECK(checkRegister(pinsB, FCM_CSR_REG_NAME, FCM_CSR, {
        //         { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     0             },
        //         { FCM_CSR_IRNG,    FCM_CSR_IRNG_OFFSET,    regFIRNGI50UA },
        //         { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE     },
        //     }));
        //     VERBOSE_CHECK(checkRegister(pinsB, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, (unsigned)ForceI::GetForceIREF(testForceI2, gangFactor, int(regFIRNGI50UA))));
        //     rsrcStaticSlaveB.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_B) {
        //         VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, FCM_CSR_REG_NAME, FCM_CSR, {
        //             { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     0         },
        //             { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE },
        //         }));
        //         VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_B, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, (unsigned)ForceI::GetForceIREF(testForceI2, gangFactor, int(regFIRNGI50UA))));
        //     });

        //     // Set for port B and then port A. port A win.
        //     ss.str(""); ss.clear();
        //     ss << "pins: " << pinsB + pinsA
        //        << ", AMC[A,B]: " << "[false, true]"
        //        << ", forceI[A,B]: [" << testForceI2 << ", " << testForceI1 << "]"
        //        << ", setForceIRNG[A,B]: [" << 500e-6 * gangFactor << ", "  << 50e-6 * gangFactor << "]"
        //        << ", expForceIRNG: " << 500e-6 * gangFactor;
        //     subTestHeader(ss.str());
        //     FillArray(forceISet, { {numPinsB, testForceI2}
        //                          , {numPinsA, testForceI1}});
        //     FillArray(forceIRNGSet, { {numPinsB, 50e-6 * gangFactor}
        //                             , {numPinsA, 500e-6 * gangFactor}});
        //     FillArray(AMCSet, { {numPinsB, false}
        //                       , {numPinsA, true}});
        //     VERBOSE(VI.SetAmmeterCompensation(pinsB + pinsA, AMCSet));
        //     VERBOSE(VI.ForceI(pinsB + pinsA, forceISet, forceIRNGSet));
        //     VERBOSE_CHECK(checkEqual   (pins,  true,                       VI.GetAmmeterCompensationState(pins)));
        //     VERBOSE_CHECK(checkClose   (pins,  testForceI1,                VI.GetForceI(pins),      PRECISION  ));
        //     VERBOSE_CHECK(checkClose   (pins,  500e-6 * gangFactor,       VI.GetForceIRange(pins), PRECISION  ));
        //     VERBOSE_CHECK(checkClose   (pins,  500e-6 * gangFactor,       VI.GetMeasureIRange(pins), PRECISION));
        //     VERBOSE_CHECK(checkEqual   (pins,  VI_FORCE_I,                 VI.GetForceType(pins)               ));
        //     VERBOSE_CHECK(checkRegister(pinsA, FCM_CSR_REG_NAME, FCM_CSR, {
        //         { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     1              },
        //         { FCM_CSR_IRNG,    FCM_CSR_IRNG_OFFSET,    regFIRNGI500UA },
        //         { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE      },
        //     }));
        //     VERBOSE_CHECK(checkRegister(pinsA, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, (unsigned)ForceI::GetForceIREF(testForceI1, gangFactor, int(regFIRNGI500UA))));
        //     rsrcStaticSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_A) {
        //         VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FCM_CSR_REG_NAME, FCM_CSR, {
        //             { FCM_CSR_AMC,     FCM_CSR_AMC_OFFSET,     1         },
        //             { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE },
        //         }));
        //         VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, (unsigned)ForceI::GetForceIREF(testForceI1, gangFactor, int(regFIRNGI500UA))));
        //     });
        // }

        // Negative test (write in TEST(Negative))

        // Restore to default state
        subTestHeader("Restore Defaults");
        // Restore to default ForceI
        VERBOSE(VI.SetAmmeterCompensation(pinsA, false));
        VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI, defaultFIRNG));

        // Restore to ForceV type
        VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pinsA));
    }

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_VCLAMPS
//------------------------------------------------------------------------------
// TEST VClamps APIs
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(VClamps)
{
    PrintTestName();

    std::stringstream ss;
    const     uint32_t regMinHwClampV(ClampsV::GetVclHi(0.0));
    constexpr uint32_t regFIMODE     (0                     );
    constexpr double   force0I(0.0);
    constexpr double   force0V(0.0);
    constexpr double   setMinMeasVRange(1.25);
    constexpr double   setClampV0 (0.0);
    const     unsigned regMinMeasVRange(DIG_MV_DATA_DATA_LSB_arr[0]);

    FloatM1D  defClampVmaxOfSlave;
    FloatM1D  defClampVminOfSlave;

    struct VClampsTestStruct
    {
        bool   isPortA;
        double setClampVmax;
        double setClampVmin;
        double expClampVmax;
        double expClampVmin;
        const uint32_t expRegHI;
        const uint32_t expRegLO;

        constexpr VClampsTestStruct(bool isPortA, double setClampVmax, double setClampVmin, double expClampVmax, double expClampVmin, const uint32_t expRegHI, const uint32_t expRegLO) :
            isPortA(isPortA), setClampVmax(setClampVmax), setClampVmin(setClampVmin), expClampVmax(expClampVmax), expClampVmin(expClampVmin), expRegHI(expRegHI), expRegLO(expRegLO) {}
    };

    struct VMmodeClampVTestStruct
    {
        const bool     isPortA;
        const double   setPreMeasureVRange;
        const double   setPreClampVmax;
        const double   setPreClampVmin;
        const unsigned expPreMvRng;
        const uint32_t expPreRegHI;
        const uint32_t expPreRegLO;
        const double   setMeasureVRange;
        const double   setClampVmax;
        const double   setClampVmin;
        const unsigned expMvRng;
        const uint32_t expRegHI;
        const uint32_t expRegLO;

        constexpr VMmodeClampVTestStruct(const bool isPortA, const double setPreMeasureVRange, const double setPreClampVmax, const double setPreClampVmin, const unsigned expPreMvRng, const uint32_t expPreRegHI, const uint32_t expPreRegLO,const double setMeasureVRange, const double setClampVmax, const double setClampVmin, const unsigned expMvRng, const uint32_t expRegHI, const uint32_t expRegLO):
            isPortA(isPortA), setPreMeasureVRange(setPreMeasureVRange), setPreClampVmax(setPreClampVmax), setPreClampVmin(setPreClampVmin), expPreMvRng(expPreMvRng), expPreRegHI(expPreRegHI), expPreRegLO(expPreRegLO), setMeasureVRange(setMeasureVRange), setClampVmax(setClampVmax), setClampVmin(setClampVmin), expMvRng(expMvRng), expRegHI(expRegHI), expRegLO(expRegLO) {}
    };

    const std::vector<VMmodeClampVTestStruct> vMmodeClampVTestStructs = {
        // isPortA, setPreMeasureVRange, setPreClampVmax, setPreClampVmin, expPreMvRng,              expPreRegHI,              expPreRegLO, setMeasureVRange, setClampVmax, setClampVmin, expMvRng,                 expRegHI,                expRegLO
        {    false,                1.25,            1.25,           -1.25,           0, ClampsV::GetVclHi( 1.25), ClampsV::GetVclLo(-1.25),              5.0,          5.0,        -5.0,         2, ClampsV::GetVclHi(  5.0), ClampsV::GetVclLo( -5.0) },
        {     true,                 2.5,             2.5,            -2.5,           1, ClampsV::GetVclHi(  2.5), ClampsV::GetVclLo( -2.5),             10.0,         10.0,       -10.0,         3, ClampsV::GetVclHi( 10.0), ClampsV::GetVclLo(-10.0) },
        {    false,                 5.0,             5.0,            -5.0,           2, ClampsV::GetVclHi(  5.0), ClampsV::GetVclLo( -5.0),             25.0,         25.0,       -25.0,         4, ClampsV::GetVclHi( 25.0), ClampsV::GetVclLo(-25.0) },
        {     true,                10.0,            10.0,           -10.0,           3, ClampsV::GetVclHi( 10.0), ClampsV::GetVclLo(-10.0),             50.0,         50.0,       -40.0,         5, ClampsV::GetVclHi( 50.0), ClampsV::GetVclLo(-40.0) },
        {    false,                25.0,            25.0,           -25.0,           4, ClampsV::GetVclHi( 25.0), ClampsV::GetVclLo(-25.0),            100.0,        100.0,       -45.0,         6, ClampsV::GetVclHi(100.0), ClampsV::GetVclLo(-45.0) },
        {     true,                50.0,            50.0,           -40.0,           5, ClampsV::GetVclHi( 50.0), ClampsV::GetVclLo(-40.0),             1.25,         1.25,       -1.25,         0, ClampsV::GetVclHi( 1.25), ClampsV::GetVclLo(-1.25) },
        {    false,               100.0,           100.0,           -45.0,           6, ClampsV::GetVclHi(100.0), ClampsV::GetVclLo(-45.0),              2.5,          2.5,        -2.5,         1, ClampsV::GetVclHi(  2.5), ClampsV::GetVclLo( -2.5) },
    };

    struct VMmodeClampVNegativeTestStruct
    {
        const bool   isPortA;
        const double setMeasureVRange;
        const double setClampVmax;
        const double setClampVmin;

        constexpr VMmodeClampVNegativeTestStruct(const bool isPortA, const double setMeasureVRange, const double setClampVmax, const double setClampVmin):
            isPortA(isPortA), setMeasureVRange(setMeasureVRange), setClampVmax(setClampVmax), setClampVmin(setClampVmin) {}
    };

    const std::vector<VMmodeClampVNegativeTestStruct> vMmodeClampVNegativeTestStructs = {
        // isPortA, setMeasureVRange,                                       setClampVmax,                                        setClampVmin
        {    false,             1.25,  1.25 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {     true,             1.25,                                                  0,  -1.25 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {    false,              2.5,   2.5 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {     true,              2.5,                                                  0,   -2.5 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {    false,              5.0,   5.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {     true,              5.0,                                                  0,   -5.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {    false,             10.0,  10.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {     true,             10.0,                                                  0,  -10.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {    false,             25.0,  25.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {     true,             25.0,                                                  0,  -25.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {    false,             50.0,  50.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
    };

    struct VMmodeClampVFVNegTestStruct
    {
        const double setMeasureVRange;
        const double setClampVmax;
        const double setClampVmin;
        const double setForceV;

        constexpr VMmodeClampVFVNegTestStruct(const double setMeasureVRange, const double setClampVmax, const double setClampVmin, const double setForceV):
            setMeasureVRange(setMeasureVRange), setClampVmax(setClampVmax), setClampVmin(setClampVmin),setForceV(setForceV) {}
    };

    const std::vector<VMmodeClampVFVNegTestStruct> vMmodeClampVFVNegTestStructs = {
        // setMeasureVRange, setClampVmax, setClampVmin, setForceV
        {               2.5,          2.0,         -2.0,      0.0 },
        {               5.0,          3.0,         -3.0,      1.5 },
        {              10.0,          7.0,         -7.0,      4.0 },
        {              25.0,         15.0,        -15.0,      9.0 },
        {              50.0,         30.0,        -30.0,     24.0 },
        {             100.0,         90.0,        -45.0,     40.0 }
    };

    {
        const PinML&         pins                 (pinMainAB                              );
        const PinML&         pinsA                (pinMainA                               );
        const PinML&         pinsB                (pinMainB                               );
        const int            numPins              (pins.GetNumPins()                      );
        const int            numPinsA             (pinsA.GetNumPins()                     );
        const int            numPinsB             (pinsB.GetNumPins()                     );
        const double&        defClampVmax         (VI100_DEF_CLAMPV_MAX                   );
        const double&        defClampVmin         (VI100_DEF_CLAMPV_MIN                   );
        const double&        defFIRNG             (VI100_DEF_FORCE_IRANGE * gangFactor    );
        const uint32_t       regDefHwClampVmax    (ClampsV::GetVclHi(defClampVmax)        );
        const uint32_t       regDefHwClampVmin    (ClampsV::GetVclLo(defClampVmin)        );
        const double&        maxClampVmax         (VI100_MAX_CLAMPV_MAX                   );
        const double&        minClampVmin         (VI100_MIN_CLAMPV_MIN                   );
        const double         lowerMaxClampVmax    (maxClampVmax - std::abs(VCL_REF_HI_LSB));
        const double         higherMinClampVmin   (minClampVmin + std::abs(VCL_REF_LO_LSB));
        const uint32_t       regMaxClampVmax      (ClampsV::GetVclHi(maxClampVmax)        );
        const uint32_t       regMinClampVmin      (ClampsV::GetVclLo(minClampVmin)        );
        const uint32_t       regLowerMaxClampVmax (ClampsV::GetVclHi(lowerMaxClampVmax)   );
        const uint32_t       regHigherMinClampVmin(ClampsV::GetVclLo(higherMinClampVmin)  );
        const GangedSlaveResource rsrcSlave       (pins,  gangFactor                      );
        const GangedSlaveResource rsrcSlaveA      (pinsA, gangFactor                      );

        std::vector<VClampsTestStruct> vClampsScalarTestStructs = {
            //  isPortA setClampVmax          setClampVmin      expClampVmax       expClampVmin                     expRegHI                                expRegLO
            {   false,                  0,                  0,                 0,                  0,                       regMinHwClampV,                        regMinHwClampV },
            {    true,  lowerMaxClampVmax, higherMinClampVmin, lowerMaxClampVmax, higherMinClampVmin, ClampsV::GetVclHi(lowerMaxClampVmax), ClampsV::GetVclLo(higherMinClampVmin) },
            {   false,       maxClampVmax,       minClampVmin,      maxClampVmax,       minClampVmin,      ClampsV::GetVclHi(maxClampVmax),       ClampsV::GetVclLo(minClampVmin) },
        };

        // Scalar test
        subTestHeader("Scalar test");
        subTestHeader("Set force type to FI mode");
        VERBOSE(VI.ForceI(pins, 5e-4));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));

        // Test clampV of no offseted value
        subTestHeader("Test clampV of no offseted value");
        for (VClampsTestStruct vclampTest: vClampsScalarTestStructs) {
            const PinML& testPins(vclampTest.isPortA ? pinsA : pinsB);

            ss.str(""); ss.clear();
            ss << "pins: " << testPins
               << ", setClampVMax: " << vclampTest.setClampVmax
               << ", setClampVMin: " << vclampTest.setClampVmin;
            subTestHeader(ss.str());

            VERBOSE(VI.SetClampsV(testPins, vclampTest.setClampVmax, vclampTest.setClampVmin));
            VERBOSE_CHECK(checkClose(pins,  vclampTest.expClampVmax, VI.GetClampVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins,  vclampTest.setClampVmin, VI.GetClampVmin(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, vclampTest.expRegHI },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, vclampTest.expRegLO }
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, vclampTest.expRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, vclampTest.expRegLO }
                }));
            });
        }

        // Non-scalar test
        subTestHeader("Non-scalar test");
        FloatM1D    clampVmaxPortSet (numPinsA);
        FloatM1D    clampVminPortSet (numPinsA);
        FloatM1D    clampVmaxPinSet  (numPins );
        FloatM1D    clampVminPinSet  (numPins );
        UnsignedM1D regClampVmaxSet  (numPinsA);
        UnsignedM1D regClampVminSet  (numPinsA);

        // Test clampV of no offseted value
        subTestHeader("Test clampV of no offseted value  (Non-scalar)");
        ss.str(""); ss.clear();
        ss << "pins: " << pinsA
           << ", clampVMax: [ " << maxClampVmax << ", " << lowerMaxClampVmax  << " ]"
           << ", clampVMin: [ " << minClampVmin << ", " << higherMinClampVmin << " ]";
        subTestHeader(ss.str());
        FillArrayWith2Values(clampVmaxPortSet, 0,        numPinsA, maxClampVmax,    lowerMaxClampVmax    );
        FillArrayWith2Values(clampVminPortSet, 0,        numPinsA, minClampVmin,    higherMinClampVmin   );
        FillArrayWith2Values(clampVmaxPinSet,  0,        numPinsA, maxClampVmax,    lowerMaxClampVmax    );
        FillArrayWith2Values(clampVmaxPinSet,  numPinsA, numPinsB, maxClampVmax,    lowerMaxClampVmax    );
        FillArrayWith2Values(clampVminPinSet,  0,        numPinsA, minClampVmin,    higherMinClampVmin   );
        FillArrayWith2Values(clampVminPinSet,  numPinsA, numPinsB, minClampVmin,    higherMinClampVmin   );
        FillArrayWith2Values(regClampVmaxSet,  0,        numPinsA, regMaxClampVmax, regLowerMaxClampVmax );
        FillArrayWith2Values(regClampVminSet,  0,        numPinsA, regMinClampVmin, regHigherMinClampVmin);
        VERBOSE(VI.SetClampsV(pinsA, clampVmaxPortSet, clampVminPortSet));
        VERBOSE_CHECK(checkClose(pins, clampVmaxPinSet, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, clampVminPinSet, VI.GetClampVmin(pins), PRECISION));
        VERBOSE_CHECK(checkRegister(pinsA, VCL_REF_REG_NAME, VCL_REF, {
            { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmaxSet },
            { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVminSet }
        }));
        rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmaxSet[site][pinMLIndex] },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVminSet[site][pinMLIndex] }
            }));
        });

        // Test 0 will be offseted
        subTestHeader("Test 0 will be offseted (Non-scalar)");
        ss.str(""); ss.clear();
        ss << "pins: " << pinsA
           << ", clampVMax: [ " << 0.0 << ", " << maxClampVmax << " ]"
           << ", clampVMin: [ " << 0.0 << ", " << minClampVmin << " ]";
        subTestHeader(ss.str());
        FillArrayWith2Values(clampVmaxPortSet, 0,        numPinsA, 0.0,            maxClampVmax   );
        FillArrayWith2Values(clampVminPortSet, 0,        numPinsA, 0.0,            minClampVmin   );
        FillArrayWith2Values(clampVmaxPinSet,  0,        numPinsA, 0.0,            maxClampVmax   );
        FillArrayWith2Values(clampVmaxPinSet,  numPinsA, numPinsB, 0.0,            maxClampVmax   );
        FillArrayWith2Values(clampVminPinSet,  0,        numPinsA, 0.0,            minClampVmin   );
        FillArrayWith2Values(clampVminPinSet,  numPinsA, numPinsB, 0.0,            minClampVmin   );
        FillArrayWith2Values(regClampVmaxSet,  0,        numPinsA, regMinHwClampV, regMaxClampVmax);
        FillArrayWith2Values(regClampVminSet,  0,        numPinsA, regMinHwClampV, regMinClampVmin);
        VERBOSE(VI.SetClampsV(pinsA, clampVmaxPortSet,  clampVminPortSet));
        VERBOSE_CHECK(checkClose(pins, clampVmaxPinSet, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, clampVminPinSet, VI.GetClampVmin(pins), PRECISION));
        VERBOSE_CHECK(checkRegister(pinsA, VCL_REF_REG_NAME, VCL_REF, {
            { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmaxSet },
            { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVminSet }
        }));
        rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_A) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_A, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmaxSet[site][pinMLIndex] },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVminSet[site][pinMLIndex] }
            }));
        });

        // modify this subtest due to new a/b port rules.
        subTestHeader("Report an error if A+B was requested with different values");
        // Non-scalar test of last port wins style
        // subTestHeader("Non-scalar test of last port wins style");
        // Test clampV of no trimming value (pinsA + pinsB)
        // ss.str(""); ss.clear();
        // ss << "pins: " << pinsA + pinsB
        //    << ", clampVMax[A,B]: [ " << maxClampVmax << ", " << lowerMaxClampVmax  << " ]"
        //    << ", clampVMin[A,B]: [ " << minClampVmin << ", " << higherMinClampVmin << " ]";
        // subTestHeader(ss.str());
        FillArray(clampVmaxPinSet, { {numPinsA, maxClampVmax}
                                   , {numPinsB, lowerMaxClampVmax}});
        FillArray(clampVminPinSet, { {numPinsA, minClampVmin}
                                   , {numPinsB, higherMinClampVmin}});
        NEGATIVE(VI.SetClampsV(pinsA + pinsB, clampVmaxPinSet,  clampVminPinSet));
        // VERBOSE_CHECK(checkClose(pins, lowerMaxClampVmax,  VI.GetClampVmax(pins), PRECISION));
        // VERBOSE_CHECK(checkClose(pins, higherMinClampVmin, VI.GetClampVmin(pins), PRECISION));
        // VERBOSE_CHECK(checkRegister(pinsB, VCL_REF_REG_NAME, VCL_REF, {
        //     { VCL_REF_HI, VCL_REF_HI_OFFSET, regLowerMaxClampVmax  },
        //     { VCL_REF_LO, VCL_REF_LO_OFFSET, regHigherMinClampVmin }
        // }));
        // rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
        //     VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
        //     VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
        //         { VCL_REF_HI, VCL_REF_HI_OFFSET, regLowerMaxClampVmax },
        //         { VCL_REF_LO, VCL_REF_LO_OFFSET, regHigherMinClampVmin }
        //     }));
        // });

        // Test clampV of no trimming value (pinsB + pinsA)
        // ss.str(""); ss.clear();
        // ss << "pins: " << pinsA + pinsB
        //    << ", clampVMax[B,A]: [ " << lowerMaxClampVmax  << ", " << maxClampVmax << " ]"
        //    << ", clampVMin[B,A]: [ " << higherMinClampVmin << ", " << minClampVmin << " ]";
        // subTestHeader(ss.str());
        FillArray(clampVmaxPinSet, { {numPinsB, lowerMaxClampVmax}
                                   , {numPinsA, maxClampVmax}});
        FillArray(clampVminPinSet, { {numPinsB, higherMinClampVmin}
                                   , {numPinsA, minClampVmin}});
        NEGATIVE(VI.SetClampsV(pinsB + pinsA, clampVmaxPinSet, clampVminPinSet));
        // VERBOSE_CHECK(checkClose(pins, maxClampVmax, VI.GetClampVmax(pins), PRECISION));
        // VERBOSE_CHECK(checkClose(pins, minClampVmin, VI.GetClampVmin(pins), PRECISION));
        // VERBOSE_CHECK(checkRegister(pinsA, VCL_REF_REG_NAME, VCL_REF, {
        //     { VCL_REF_HI, VCL_REF_HI_OFFSET, regMaxClampVmax },
        //     { VCL_REF_LO, VCL_REF_LO_OFFSET, regMinClampVmin }
        // }));
        // rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
        //     VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
        //     VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
        //         { VCL_REF_HI, VCL_REF_HI_OFFSET, regMaxClampVmax },
        //         { VCL_REF_LO, VCL_REF_LO_OFFSET, regMinClampVmin }
        //     }));
        // });

        uint32_t expLastRegHI;
        uint32_t expLastRegLO;

        // FIXME: This test fails and will be resolved once the SPR193941 is resolved
        subTestHeader("Voltmeter mode test of VI.SetClampsV()");
        {
            double railVmax(0);
            double railVmin(0);
            expLastRegHI = ClampsV::GetVclHi(setClampV0);
            expLastRegLO = ClampsV::GetVclLo(setClampV0);

            VERBOSE(VI.ForceI(pins, force0I));
            VERBOSE(VI.SetClampsV(pins, setClampV0, setClampV0));
            VERBOSE(VI.SetMeasureVRange(pins, setMinMeasVRange));
            VERBOSE_CHECK(checkClose(pins, setClampV0,       VI.GetClampVmax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, setClampV0,       VI.GetClampVmin(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, setMinMeasVRange, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, expLastRegHI },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, expLastRegLO }
            }));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, regMinMeasVRange));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expLastRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expLastRegLO }
                }));
            });

            VERBOSE(VI.ForceV(pins, force0V));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            for (VMmodeClampVTestStruct Test: vMmodeClampVTestStructs) {
                const PinML& testPins(Test.isPortA ? pinsA : pinsB);

                ss.str(""); ss.clear();
                ss << "pins: "                  << testPins
                   << ", setPreClampVmax: "     << Test.setPreClampVmax
                   << ", setPreClampVmin: "     << Test.setPreClampVmin
                   << ", setPreMeasureVRange: " << Test.setPreMeasureVRange
                   << ", setClampVMax: "        << Test.setClampVmax
                   << ", setClampVMin: "        << Test.setClampVmin
                   << ", setMeasureVRange: "    << Test.setMeasureVRange;
                subTestHeader(ss.str());

                VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
                VERBOSE_CHECK(checkEqual(testPins, VI_MODE_LOCAL, VI.GetConnectMode(testPins)));

                VERBOSE(VI.SetClampsV(testPins, Test.setPreClampVmax, Test.setPreClampVmin));
                VERBOSE(VI.SetMeasureVRange(testPins, Test.setPreMeasureVRange));
                railVmax = VI.GetRailVmax(testPins)[SITE_1][0];
                railVmin = VI.GetRailVmin(testPins)[SITE_1][0];
                VERBOSE_CHECK(checkClose(testPins, Test.setPreClampVmax,     VI.GetClampVmax(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreClampVmin,     VI.GetClampVmin(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreMeasureVRange, VI.GetMeasureVRange(testPins), PRECISION));
                VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expLastRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expLastRegLO }
                }));
                VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, Test.expPreMvRng));
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(force0V, railVmax) },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(force0V, railVmin) }
                    }));
                });

                VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_VM));
                VERBOSE_CHECK(checkEqual(testPins, VI_MODE_VM, VI.GetConnectMode(testPins)));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreClampVmax,     VI.GetClampVmax(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreClampVmin,     VI.GetClampVmin(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreMeasureVRange, VI.GetMeasureVRange(testPins), PRECISION));
                VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, Test.expPreRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, Test.expPreRegLO }
                }));
                VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, Test.expPreMvRng));
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, Test.expPreRegHI },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, Test.expPreRegLO }
                    }));
                });

                if (Test.setMeasureVRange > Test.setPreClampVmax) {
                    VERBOSE(VI.SetMeasureVRange(testPins, Test.setMeasureVRange));
                    VERBOSE(VI.SetClampsV(testPins, Test.setClampVmax, Test.setClampVmin));
                }
                else {
                    VERBOSE(VI.SetClampsV(testPins, Test.setClampVmax, Test.setClampVmin));
                    VERBOSE(VI.SetMeasureVRange(testPins, Test.setMeasureVRange));
                }

                VERBOSE_CHECK(checkClose(testPins, Test.setClampVmax,     VI.GetClampVmax(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setClampVmin,     VI.GetClampVmin(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setMeasureVRange, VI.GetMeasureVRange(testPins), PRECISION));
                VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, Test.expRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, Test.expRegLO }
                }));
                VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, Test.expMvRng));
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, Test.expRegHI },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, Test.expRegLO }
                    }));
                });

                expLastRegHI = Test.expRegHI;
                expLastRegLO = Test.expRegLO;
                railVmax = VI.GetRailVmax(testPins)[SITE_1][0];
                railVmin = VI.GetRailVmin(testPins)[SITE_1][0];

                VERBOSE(VI.Disconnect(testPins));
                VERBOSE_CHECK(checkClose(testPins, Test.setClampVmax,     VI.GetClampVmax(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setClampVmin,     VI.GetClampVmin(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setMeasureVRange, VI.GetMeasureVRange(testPins), PRECISION));
                VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expLastRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expLastRegLO }
                }));
                VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, Test.expMvRng));
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(force0V, railVmax) },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(force0V, railVmin) }
                    }));
                });

                VERBOSE(VI.ForceV(testPins, 0));
                VERBOSE_CHECK(checkEqual(testPins, VI_FORCE_V, VI.GetForceType(testPins)));
                VERBOSE (VI.Gate(testPins, VI_GATE_OFF_LOZ));
            }
        }

        subTestHeader("Gate Off HiZ test of VI.SetClampsV()");
        {
            double railVmax(0);
            double railVmin(0);
            expLastRegHI = ClampsV::GetVclHi(setClampV0);
            expLastRegLO = ClampsV::GetVclLo(setClampV0);

            // VERBOSE(VI.ForceI(pins, force0I));
            VERBOSE(VI.SetClampsV(pins, setClampV0, setClampV0));
            VERBOSE(VI.SetMeasureVRange(pins, setMinMeasVRange));
            VERBOSE(VI.ForceI(pins, force0I));
            VERBOSE_CHECK(checkClose(pins, setClampV0,       VI.GetClampVmax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, setClampV0,       VI.GetClampVmin(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, setMinMeasVRange, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, expLastRegHI },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, expLastRegLO }
            }));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, regMinMeasVRange));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expLastRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expLastRegLO }
                }));
            });

            VERBOSE(VI.ForceV(pins, force0V));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            for (VMmodeClampVTestStruct Test: vMmodeClampVTestStructs) {
                const PinML& testPins(Test.isPortA ? pinsA : pinsB);

                ss.str(""); ss.clear();
                ss << "pins: "                  << testPins
                   << ", setPreClampVmax: "     << Test.setPreClampVmax
                   << ", setPreClampVmin: "     << Test.setPreClampVmin
                   << ", setPreMeasureVRange: " << Test.setPreMeasureVRange
                   << ", setClampVMax: "        << Test.setClampVmax
                   << ", setClampVMin: "        << Test.setClampVmin
                   << ", setMeasureVRange: "    << Test.setMeasureVRange;
                subTestHeader(ss.str());

                VERBOSE (VI.Gate(testPins, VI_GATE_ON));
                VERBOSE(VI.SetMeasureVRange(testPins, Test.setPreMeasureVRange));
                VERBOSE(VI.SetClampsV(testPins, Test.setPreClampVmax, Test.setPreClampVmin));
                railVmax = VI.GetRailVmax(testPins)[SITE_1][0];
                railVmin = VI.GetRailVmin(testPins)[SITE_1][0];
                VERBOSE_CHECK(checkClose(testPins, Test.setPreClampVmax,     VI.GetClampVmax(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreClampVmin,     VI.GetClampVmin(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreMeasureVRange, VI.GetMeasureVRange(testPins), PRECISION));
                VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expLastRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expLastRegLO }
                }));
                VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, Test.expPreMvRng));
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(force0V, railVmax) },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(force0V, railVmin) }
                    }));
                });

                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreClampVmax,     VI.GetClampVmax(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreClampVmin,     VI.GetClampVmin(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setPreMeasureVRange, VI.GetMeasureVRange(testPins), PRECISION));
                VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, Test.expPreRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, Test.expPreRegLO }
                }));
                VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, Test.expPreMvRng));
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, Test.expPreRegHI },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, Test.expPreRegLO }
                    }));
                });

                if (Test.setMeasureVRange > Test.setPreClampVmax) {
                    VERBOSE(VI.SetMeasureVRange(testPins, Test.setMeasureVRange));
                    VERBOSE(VI.SetClampsV(testPins, Test.setClampVmax, Test.setClampVmin));
                }
                else {
                    VERBOSE(VI.SetClampsV(testPins, Test.setClampVmax, Test.setClampVmin));
                    VERBOSE(VI.SetMeasureVRange(testPins, Test.setMeasureVRange));
                }

                VERBOSE_CHECK(checkClose(testPins, Test.setClampVmax,     VI.GetClampVmax(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setClampVmin,     VI.GetClampVmin(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setMeasureVRange, VI.GetMeasureVRange(testPins), PRECISION));
                VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, Test.expRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, Test.expRegLO }
                }));
                VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, Test.expMvRng));
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, Test.expRegHI },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, Test.expRegLO }
                    }));
                });

                expLastRegHI = Test.expRegHI;
                expLastRegLO = Test.expRegLO;
                railVmax = VI.GetRailVmax(testPins)[SITE_1][0];
                railVmin = VI.GetRailVmin(testPins)[SITE_1][0];

                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                VERBOSE_CHECK(checkClose(testPins, Test.setClampVmax,     VI.GetClampVmax(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setClampVmin,     VI.GetClampVmin(testPins),     PRECISION));
                VERBOSE_CHECK(checkClose(testPins, Test.setMeasureVRange, VI.GetMeasureVRange(testPins), PRECISION));
                VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expLastRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expLastRegLO }
                }));
                VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_MV_RNG, FCM_CSR_MV_RNG_OFFSET, Test.expMvRng));
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(force0V, railVmax) },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(force0V, railVmin) }
                    }));
                });
            }
        }

        subTestHeader("Negative test for the validation that VClamps should be within the MVrange in voltmeter mode or VI_GATE_OFF_HIZ");
        {
            VERBOSE(VI.ForceI(pins, force0I));
            VERBOSE(VI.SetClampsV(pins, setClampV0, setClampV0));
            VERBOSE(VI.SetMeasureVRange(pins, setMinMeasVRange));
            VERBOSE(VI.ForceV(pins, force0V));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

             for (VMmodeClampVNegativeTestStruct Test: vMmodeClampVNegativeTestStructs) {
                const PinML& testPins(Test.isPortA ? pinsA : pinsB);

                ss.str(""); ss.clear();
                ss << "pins: "               << testPins
                   << ", setMeasureVRange: " << Test.setMeasureVRange
                   << ", setClampVmax: "     << Test.setClampVmax
                   << ", setClampVmin: "     << Test.setClampVmin;
                subTestHeader(ss.str());

                // Voltmeter mode
                VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
                VERBOSE_CHECK(checkEqual(testPins, VI_MODE_LOCAL, VI.GetConnectMode(testPins)));

                VERBOSE(VI.SetMeasureVRange(testPins, Test.setMeasureVRange));
                VERBOSE(VI.SetClampsV(testPins, Test.setClampVmax, Test.setClampVmin));
                NEGATIVE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_VM));

                VERBOSE(VI.SetClampsV(testPins, setClampV0, setClampV0));
                VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_VM));
                NEGATIVE(VI.SetClampsV(testPins, Test.setClampVmax, Test.setClampVmin));

                VERBOSE(VI.Disconnect(testPins));

                // GATE_OFF_HIZ
                VERBOSE(VI.ForceV(testPins, force0V));
                VERBOSE(VI.SetMeasureVRange(testPins, Test.setMeasureVRange));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                VERBOSE(VI.SetClampsV(testPins, Test.setClampVmax, Test.setClampVmin));
                NEGATIVE(VI.Gate(testPins, VI_GATE_OFF_HIZ));

                VERBOSE(VI.SetClampsV(testPins, setClampV0, setClampV0));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
                NEGATIVE(VI.SetClampsV(testPins, Test.setClampVmax, Test.setClampVmin));

                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ)); // restore gate off status
             }
        }

        subTestHeader("Negative test for the validation that VClamps should be within the MVrange when call VI.ForceV in Voltmeter mode or VI_GATE_OFF_HIZ");
        {
            VERBOSE(VI.SetClampsV(pins, setClampV0, setClampV0));
            VERBOSE(VI.SetMeasureVRange(pins, setMinMeasVRange));

            for (VMmodeClampVFVNegTestStruct Test: vMmodeClampVFVNegTestStructs) {
                const PinML& testPins(pinsA);

                ss.str(""); ss.clear();
                ss << "pins: "                              << testPins
                   << ", initial MeasureVRange: "           << Test.setMeasureVRange
                   << ", setClampVmax: "                    << Test.setClampVmax
                   << ", setClampVmin: "                    << Test.setClampVmin
                   << ", setForceV and new MeasureVRange: " << Test.setForceV;
                subTestHeader(ss.str());

                // Voltmeter mode
                VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_VM));

                VERBOSE(VI.SetMeasureVRange(testPins, Test.setMeasureVRange));
                VERBOSE(VI.SetClampsV(testPins, Lower(Test.setClampVmax), Higher(Test.setClampVmin)));

                VERBOSE(VI.ForceV(testPins, Test.setClampVmax));
                VERBOSE(VI.ForceV(testPins, Test.setClampVmax));

                NEGATIVE(VI.ForceV(testPins, Test.setForceV));

                VERBOSE(VI.Disconnect(testPins));

                // GATE_OFF_HIZ
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));

                VERBOSE(VI.SetMeasureVRange(testPins, Test.setMeasureVRange));
                VERBOSE(VI.SetClampsV(testPins, Lower(Test.setClampVmax), Higher(Test.setClampVmin)));

                VERBOSE(VI.ForceV(testPins, Test.setClampVmax));
                VERBOSE(VI.ForceV(testPins, Test.setClampVmax));

                NEGATIVE(VI.ForceV(testPins, Test.setForceV));

                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ)); // restore gate off status
            }
        }

        VERBOSE(VI.SetClampsV(pins, setClampV0, setClampV0));
        VERBOSE(VI.SetMeasureVRange(pins, setMinMeasVRange));
        VERBOSE(VI.ForceI(pins, force0I));

        subTestHeader("Negative tests for Vclampmin should be less than Vclampmax");
        constexpr double clampMax(-std::abs(VCL_REF_HI_LSB));
        constexpr double clampMin(std::abs(VCL_REF_LO_LSB));
        NEGATIVE(VI.SetClampsV(pins, clampMax, clampMin));

        // Restore to default state
        subTestHeader("Restore Defaults");
        // Set to default ClampV
        VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetClampsV(pinsA, defClampVmax, defClampVmin));
        VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI, defFIRNG));

        // Set FV mode
        VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));

        // Set to default Rail
        VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pinsA));
    }

    VI.SetConfigIndependent(pinGangableAB);
#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_ICLAMPS
//------------------------------------------------------------------------------
// Test IClamps API's
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(IClamps)
{
    PrintTestName();

    using namespace SEG1::VIC;
    using namespace VI100_SUP_LIB;
    std::stringstream ss;
    constexpr double   setFV       (1.5             );
    constexpr uint32_t regFIMODE   (0               );
    const     uint32_t regClampVmax(ClampsV::GetSlaveVclHi(setFV, VI100_DEF_RAIL_VMAX));
    const     uint32_t regClampVmin(ClampsV::GetSlaveVclLo(setFV, VI100_DEF_RAIL_VMIN));
    constexpr double IRNGExtendedFactor(1.1);
    const double IRNGtestList[] = { 500.0e-9, 5.0e-6 * IRNGExtendedFactor, 50.0e-6, 500.0e-6, 5.0e-3, 50.0e-3, 500.0e-3  }; // The boundary of 5uA should be extended by 10%.
    // An arbitrary factor to IRange leads to an value of IClamp that is less than IRange and not be trimmed either
    const     double   irangeFactor(0.8);
    // The threshold factors of IClamps to IRange that just lead to a trimmed or not trimmed ICL_REF values; IClamp = factor * IRange; factor >= 0
    auto TrimmedThreshold = [](const unsigned irangeIndex) -> double {
        return VI100_ICLAMPS_COERCION_MIN_RATIO - (ICL_REF_SRC_LSB_arr[irangeIndex] / HW_IRANGE[irangeIndex]);
    };
    auto NotTrimmedThreshold = [](const unsigned irangeIndex) -> double {
        return VI100_ICLAMPS_COERCION_MIN_RATIO + (ICL_REF_SRC_LSB_arr[irangeIndex] / HW_IRANGE[irangeIndex]);
    };

    FloatM1D defClampImaxOfSlave;
    FloatM1D defClampIminOfSlave;

    struct IClampsTestStruct
    {
        bool   isPositive;
        PinML  pins;
        bool   isSymmetric;
        double expClampImax;
        double expClampImin;
        const bool reportExtValidation;

        IClampsTestStruct(bool isPositive, PinML pins, bool isSymmetric, double expClampImax, double expClampImin, const bool reportExtValidation) :
            isPositive(isPositive), pins(pins), isSymmetric(isSymmetric), expClampImax(expClampImax), expClampImin(expClampImin), reportExtValidation(reportExtValidation){}
    };

    unsigned pinTestIndex(0);
    {
        const PinML&  pins        (pinMainAB                        );
        const PinML&  pinsA       (pinMainA                         );
        const PinML&  pinsB       (pinMainB                         );
        const int     numPins     (pins.GetNumPins()                );
        const int     numPinsA    (pinsA.GetNumPins()               );
        const int     numPinsB    (pinsB.GetNumPins()               );
        const double  defClampImax(VI100_DEF_CLAMPI_MAX * gangFactor);
        const double  defClampImin(VI100_DEF_CLAMPI_MIN * gangFactor);
        const GangedSlaveResource rsrcSlave(pins, gangFactor);
        FloatM1D    clampImaxSet    (numPins );
        FloatM1D    clampIminSet    (numPins );
        FloatM1D    clampImaxPortSet(numPinsA);
        FloatM1D    clampIminPortSet(numPinsA);
        UnsignedM1D regClampImaxSet (numPins );
        UnsignedM1D regClampIminSet (numPins );

        for (double IRNG : IRNGtestList) {
            const double promotedIRNG(HwIRangeInfo(IRNG, gangFactor, false).GetRange());
            const unsigned irngIndex(HwIRangeInfo(IRNG, gangFactor, false).GetIndex());
            const double trimmedThr(TrimmedThreshold(irngIndex));
            const double notTrimmedThr(NotTrimmedThreshold(irngIndex));
            std::vector<IClampsTestStruct> IClampsTestStructs = {
                // isPositive, pins isSymmetric                expClampImax                      expClampImin  reportExtValidation
                {     true,   pinsA,    true,               IRNG*gangFactor,               -IRNG*gangFactor,              false},
                {     true,   pinsB,    true,    trimmedThr*IRNG*gangFactor,    -trimmedThr*IRNG*gangFactor,               true},
                {    false,   pinsA,    true,       Higher(IRNG*gangFactor),       -Higher(IRNG*gangFactor),              false}, // generate an error
                {     true,   pinsA,    true, notTrimmedThr*IRNG*gangFactor, -notTrimmedThr*IRNG*gangFactor,              false},
                {     true,   pinsB,    true,                              0,                               0,               true},
                {     true,   pinsA,   false,               IRNG*gangFactor,               -IRNG*gangFactor,              false},
                {     true,   pinsB,   false,    trimmedThr*IRNG*gangFactor,    -trimmedThr*IRNG*gangFactor,               true},
                {    false,   pinsB,   false,       Higher(IRNG*gangFactor),       -Higher(IRNG*gangFactor),              false}, // generate an error
                {     true,   pinsA,   false, notTrimmedThr*IRNG*gangFactor, -notTrimmedThr*IRNG*gangFactor,              false},
                {     true,   pinsB,   false,                              0,                               0,               true},
            };

            // Scalar test for symmetric and asymmetric Iclamps
            subTestHeader("Test Scalar values of IClamps API");
            {
                VERBOSE(VI.SetClampsI(pins, 0.0));
                VERBOSE(VI.SetMeasureIRange(pins, IRNG*gangFactor));
                VERBOSE_CHECK(checkClose(pins, promotedIRNG*gangFactor, VI.GetMeasureIRange(pins), PRECISION));

                // Set FV = 1.5 (FV type);
                VERBOSE(VI.ForceV       (pins, setFV));
                VERBOSE_CHECK(checkClose(pins, setFV,      VI.GetForceV(pins), PRECISION));
                VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)        ));

                RestoreExtendedValidation restoreExtendedValidation;
                setExtendedValidation(pinTestIndex < 1);

                for (IClampsTestStruct IClampsTest : IClampsTestStructs) {
                    PinML& testPins(IClampsTest.pins);
                    ss.str(""); ss.clear();
                    ss << "pins " << testPins
                        << " IRNG " << IRNG*gangFactor
                        << " ClampImax " << IClampsTest.expClampImax
                        << " ClampImin " << IClampsTest.expClampImin;
                    subTestHeader(ss.str());

                    if(IClampsTest.isPositive) {
                        if (IClampsTest.isSymmetric){
                            if (pinTestIndex < 1 && IClampsTest.reportExtValidation) {
                                NEGATIVE(VI.SetClampsI(IClampsTest.pins, IClampsTest.expClampImax));
                            } else {
                                VERBOSE(VI.SetClampsI(IClampsTest.pins, IClampsTest.expClampImax));
                            }

                        } else {
                            if (pinTestIndex < 1 && IClampsTest.reportExtValidation) {
                                NEGATIVE(VI.SetClampsI(IClampsTest.pins, IClampsTest.expClampImax, IClampsTest.expClampImin));
                            } else {
                                VERBOSE(VI.SetClampsI(IClampsTest.pins, IClampsTest.expClampImax, IClampsTest.expClampImin));
                            }
                        }
                        VERBOSE_CHECK(checkClose(pins, IClampsTest.expClampImax, VI.GetClampImax(pins), PRECISION));
                        VERBOSE_CHECK(checkClose(pins, IClampsTest.expClampImin, VI.GetClampImin(pins), PRECISION));
                        VERBOSE_CHECK(checkRegister(pinsA, ICL_REF_REG_NAME, ICL_REF, {
                            { ICL_REF_SRC, ICL_REF_SRC_OFFSET, ClampsI::GetIclSrc(IClampsTest.expClampImax, promotedIRNG*gangFactor, gangFactor) },
                            { ICL_REF_SNK, ICL_REF_SNK_OFFSET, ClampsI::GetIclSnk(IClampsTest.expClampImin, promotedIRNG*gangFactor, gangFactor) }
                        }));
                        rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                                { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmax },
                                { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVmin }
                            }));
                        });
                    } else {
                        subTestHeader("Negative tests");
                        if (IClampsTest.isSymmetric){
                            NEGATIVE(VI.SetClampsI   (IClampsTest.pins, IClampsTest.expClampImax));
                        } else {
                            NEGATIVE(VI.SetClampsI   (IClampsTest.pins, IClampsTest.expClampImax, IClampsTest.expClampImin));
                        }
                    }
                }
            }

            // Non-scalar test for the last one wins style of Iclamps
            subTestHeader("Test non-scalar values of IClamps API");

            const double maxClampImaxIRNG (IRNG*gangFactor );
            const double minClampIminIRNG (-IRNG*gangFactor);
            double testingClampImax;
            double testingClampImin;
            std::stringstream ss;

            testingClampImax = irangeFactor*IRNG*gangFactor;
            testingClampImin = -irangeFactor*IRNG*gangFactor;
            ss.str(""); ss.clear();
            ss << "pins " << pins
               << " IRNG " << IRNG*gangFactor
               << " ClampImax [" << maxClampImaxIRNG << "," << testingClampImax << "]"
               << " ClampImin [" << testingClampImin << "," << minClampIminIRNG << "]";
            subTestHeader(ss.str());
            FillArrayWith2Values(clampImaxPortSet, 0,        numPinsA, maxClampImaxIRNG, testingClampImax);
            FillArrayWith2Values(clampIminPortSet, 0,        numPinsA, testingClampImin, minClampIminIRNG);
            FillArrayWith2Values(clampImaxSet,     0,        numPinsA, maxClampImaxIRNG, testingClampImax);
            FillArrayWith2Values(clampImaxSet,     numPinsA, numPinsB, maxClampImaxIRNG, testingClampImax);
            FillArrayWith2Values(clampIminSet,     0,        numPinsA, testingClampImin, minClampIminIRNG);
            FillArrayWith2Values(clampIminSet,     numPinsA, numPinsB, testingClampImin, minClampIminIRNG);
            FillArrayWith2Values(regClampImaxSet,  0,        numPinsA, ClampsI::GetIclSrc(maxClampImaxIRNG, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSrc(testingClampImax, promotedIRNG*gangFactor, gangFactor));
            FillArrayWith2Values(regClampImaxSet,  numPinsA, numPinsB, ClampsI::GetIclSrc(maxClampImaxIRNG, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSrc(testingClampImax, promotedIRNG*gangFactor, gangFactor));
            FillArrayWith2Values(regClampIminSet,  0,        numPinsA, ClampsI::GetIclSnk(testingClampImin, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSnk(minClampIminIRNG, promotedIRNG*gangFactor, gangFactor));
            FillArrayWith2Values(regClampIminSet,  numPinsA, numPinsB, ClampsI::GetIclSnk(testingClampImin, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSnk(minClampIminIRNG, promotedIRNG*gangFactor, gangFactor));
            VERBOSE(VI.SetClampsI   (pinsA, clampImaxPortSet, clampIminPortSet));
            VERBOSE_CHECK(checkClose(pins,  clampImaxSet,      VI.GetClampImax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins,  clampIminSet,      VI.GetClampImin(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pinsA, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, regClampImaxSet },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, regClampIminSet }
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmax },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVmin }
                }));
            });

            testingClampImax = trimmedThr*IRNG*gangFactor;
            testingClampImin = trimmedThr*(-IRNG)*gangFactor;
            ss.str(""); ss.clear();
            ss << "pins " << pins
               << " IRNG " << IRNG
               << " ClampImax [" << testingClampImax << "," << maxClampImaxIRNG << "]"
               << " ClampImin [" << minClampIminIRNG << "," << testingClampImin << "]";
            subTestHeader(ss.str());
            FillArrayWith2Values(clampImaxPortSet,     0,        numPinsA,  testingClampImax, maxClampImaxIRNG);
            FillArrayWith2Values(clampIminPortSet,     0,        numPinsA,  minClampIminIRNG, testingClampImin);
            FillArrayWith2Values(clampImaxSet,         0,        numPinsA,  testingClampImax, maxClampImaxIRNG);
            FillArrayWith2Values(clampImaxSet,         numPinsA, numPinsB,  testingClampImax, maxClampImaxIRNG);
            FillArrayWith2Values(clampIminSet,         0,        numPinsA,  minClampIminIRNG, testingClampImin);
            FillArrayWith2Values(clampIminSet,         numPinsA, numPinsB,  minClampIminIRNG, testingClampImin);
            FillArrayWith2Values(regClampImaxSet,  0,        numPinsA, ClampsI::GetIclSrc(testingClampImax, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSrc(maxClampImaxIRNG, promotedIRNG*gangFactor, gangFactor));
            FillArrayWith2Values(regClampImaxSet,  numPinsA, numPinsB, ClampsI::GetIclSrc(testingClampImax, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSrc(maxClampImaxIRNG, promotedIRNG*gangFactor, gangFactor));
            FillArrayWith2Values(regClampIminSet,  0,        numPinsA, ClampsI::GetIclSnk(minClampIminIRNG, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSnk(testingClampImin, promotedIRNG*gangFactor, gangFactor));
            FillArrayWith2Values(regClampIminSet,  numPinsA, numPinsB, ClampsI::GetIclSnk(minClampIminIRNG, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSnk(testingClampImin, promotedIRNG*gangFactor, gangFactor));
            VERBOSE(VI.SetClampsI   (pinsB, clampImaxPortSet, clampIminPortSet));
            VERBOSE_CHECK(checkClose(pins,  clampImaxSet,      VI.GetClampImax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins,  clampIminSet,      VI.GetClampImin(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pinsB, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, regClampImaxSet },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, regClampIminSet }
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmax },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVmin }
                }));
            });

            testingClampImax = 0;
            testingClampImin = 0;
            ss.str(""); ss.clear();
            ss << "pins " << pins
               << " IRNG " << IRNG
               << " ClampImax [" << testingClampImax << "," << maxClampImaxIRNG << "]"
               << " ClampImin [" << minClampIminIRNG << "," << testingClampImin << "]";
            subTestHeader(ss.str());
            FillArrayWith2Values(clampImaxPortSet,     0,        numPinsA,  testingClampImax, maxClampImaxIRNG);
            FillArrayWith2Values(clampIminPortSet,     0,        numPinsA,  minClampIminIRNG, testingClampImin);
            FillArrayWith2Values(clampImaxSet,         0,        numPinsA,  testingClampImax, maxClampImaxIRNG);
            FillArrayWith2Values(clampImaxSet,         numPinsA, numPinsB,  testingClampImax, maxClampImaxIRNG);
            FillArrayWith2Values(clampIminSet,         0,        numPinsA,  minClampIminIRNG, testingClampImin);
            FillArrayWith2Values(clampIminSet,         numPinsA, numPinsB,  minClampIminIRNG, testingClampImin);
            FillArrayWith2Values(regClampImaxSet,  0,        numPinsA, ClampsI::GetIclSrc(testingClampImax, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSrc(maxClampImaxIRNG, promotedIRNG*gangFactor, gangFactor));
            FillArrayWith2Values(regClampImaxSet,  numPinsA, numPinsB, ClampsI::GetIclSrc(testingClampImax, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSrc(maxClampImaxIRNG, promotedIRNG*gangFactor, gangFactor));
            FillArrayWith2Values(regClampIminSet,  0,        numPinsA, ClampsI::GetIclSnk(minClampIminIRNG, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSnk(testingClampImin, promotedIRNG*gangFactor, gangFactor));
            FillArrayWith2Values(regClampIminSet,  numPinsA, numPinsB, ClampsI::GetIclSnk(minClampIminIRNG, promotedIRNG*gangFactor, gangFactor), ClampsI::GetIclSnk(testingClampImin, promotedIRNG*gangFactor, gangFactor));
            VERBOSE(VI.SetClampsI   (pinsB, clampImaxPortSet, clampIminPortSet));
            VERBOSE_CHECK(checkClose(pins,  clampImaxSet,      VI.GetClampImax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins,  clampIminSet,      VI.GetClampImin(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pinsB, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, regClampImaxSet },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, regClampIminSet }
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, regClampVmax },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, regClampVmin }
                }));
            });

            subTestHeader("Report an error if A+B was requested with different values");
            testingClampImax = irangeFactor*IRNG*gangFactor;
            testingClampImin = -irangeFactor*IRNG*gangFactor;
            FillArray(clampImaxSet, {{numPinsA, maxClampImaxIRNG}, {numPinsB, testingClampImax}});
            FillArray(clampIminSet, {{numPinsA, minClampIminIRNG}, {numPinsB, testingClampImin}});
            NEGATIVE(VI.SetClampsI   (pins, clampImaxSet, clampIminSet));

            FillArray(clampImaxSet, {{numPinsA, testingClampImax}, {numPinsB, maxClampImaxIRNG}});
            FillArray(clampIminSet, {{numPinsA, testingClampImin}, {numPinsB, minClampIminIRNG}});
            NEGATIVE(VI.SetClampsI   (pinsB+pinsA, clampImaxSet, clampIminSet));

            pinTestIndex++;

            // Set to default clampI
            subTestHeader("Restore Defaults");
            VERBOSE(VI.ForceV   (pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
            VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
            VERBOSE(VI.EnableAutomaticRails(pins));
            VERBOSE(VI.SetMeasureIRange (pins, VI100_MAX_MEASURE_IRANGE));
            VERBOSE(VI.SetClampsI   (pinsA, defClampImax, defClampImin));
            VERBOSE(VI.SetClampsI   (pinsB, defClampImax, defClampImin));
            VERBOSE(VI.SetMeasureVRange (pins, VI100_DEF_MEASURE_VRANGE));
        }
    }

    VI.SetConfigIndependent(pinGangableAB);
#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_SET_CONFIG
//------------------------------------------------------------------------------
// Test API VI.SetConfig and VI.SetConfigIndependent
//------------------------------------------------------------------------------
TEST(SetConfig)
{
    PrintTestName();

    uint32_t constexpr GANG_NONE        (0);
    uint32_t constexpr GANG_MASTER      (0);
    uint32_t constexpr GANG_SLAVE_OF_CH1(1); // slave of ch1 in bank
    uint32_t constexpr GANG_SLAVE_OF_CH3(3); // slave of ch4 in bank
    uint32_t constexpr FV_MODE_FV       (1);
    uint32_t constexpr FV_MODE_FI       (0);
    uint32_t constexpr BANK_CH1         (1);
    uint32_t constexpr BANK_CH3         (3);
    uint32_t constexpr NUM_CHANNEL_PER_BANK(4);

    // Only test in viVi100EUT
    if (gangFactor > 1) {
        subTestHeader("Skipping SetConfig test - only running in viVi100EUT");
        return;
    }

    const PinML dynaGang2MasterPinA("gangable_16_pin1_A+gangable_16_pin3_A+gangable_32_pin1_A+gangable_32_pin3_A+gangable_32_pin5_A+gangable_32_pin7_A");
    const PinML dynaGang2MasterPinB("gangable_16_pin1_B+gangable_16_pin3_B+gangable_32_pin1_B+gangable_32_pin3_B+gangable_32_pin5_B+gangable_32_pin7_B");
    const PinML dynaGang2MasterPinAB(dynaGang2MasterPinA + dynaGang2MasterPinB);
    const PinML dynaGang3MasterPinA("gangable_16_pin1_A+gangable_32_pin1_A+gangable_32_pin5_A");
    const PinML dynaGang3MasterPinB("gangable_16_pin1_B+gangable_32_pin1_B+gangable_32_pin5_B");
    const PinML dynaGang3MasterPinAB(dynaGang3MasterPinA + dynaGang3MasterPinB);
    const PinML dynaGang4MasterPinA("gangable_16_pin1_A+gangable_32_pin1_A+gangable_32_pin5_A");
    const PinML dynaGang4MasterPinB("gangable_16_pin1_B+gangable_32_pin1_B+gangable_32_pin5_B");
    const PinML dynaGang4MasterPinAB(dynaGang4MasterPinA + dynaGang4MasterPinB);
    const DynamicGangedSlaveResource dynaGang2SlaveRsrc(dynaGang2MasterPinAB, 2);
    const DynamicGangedSlaveResource dynaGang3SlaveRsrc(dynaGang3MasterPinAB, 3);
    const DynamicGangedSlaveResource dynaGang4SlaveRsrc(dynaGang4MasterPinAB, 4);
    const double gang2I(0.5 * 2);
    const double gang3I(0.5 * 3);
    const double gang4I(0.5 * 4);
    static_assert((0.5 * 2 / 0.5) == 2, "unexpected gang multiplier");
    static_assert((0.5 * 3 / 0.5) == 3, "unexpected gang multiplier");
    static_assert((0.5 * 4 / 0.5) == 4, "unexpected gang multiplier");

    FloatM1D maxIM1D;
    FloatM1D minIM1D;
    FloatM1D maxVM1D;
    FloatM1D minVM1D;
    FloatM1D chanLimitIM1D;
    FloatM1D chanLimitVM1D;
    FloatS1D Max_fvalue, Min_fvalue;

    auto CheckConstraintsAfterConfigIndependent = [&](const PinML& pins) {
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I, maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I, minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I, chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));

        VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I, Min_fvalue, PRECISION));
        VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue,    PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue,    PRECISION));
        VI.GetConstraints(pins, VI_CONSTR_VFORCE, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_VRANGE, Min_fvalue, PRECISION));
        VI.GetConstraints(pins, VI_CONSTR_IFORCE, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_IRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_IRANGE, Min_fvalue, PRECISION));
        VI.GetConstraints(pins, VI_CONSTR_VMEASURE, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_VRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_VRANGE, Min_fvalue, PRECISION));
        VI.GetConstraints(pins, VI_CONSTR_IMEASURE, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_IRANGE, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_IRANGE, Min_fvalue, PRECISION));
        VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MAX, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));
        VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MIN, Min_fvalue, PRECISION));
        VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MAX, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MAX, Min_fvalue, PRECISION));
        VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue);
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MIN, Max_fvalue, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MIN, Min_fvalue, PRECISION));
    };

    auto CheckDefaultsAfterConfigIndependent = [&](const PinML& pins, const DynamicGangedSlaveResource& dynaGangSlaveRsrc) {
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CONFIG_V,       VI.GetConfigV(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CONFIG_I,       VI.GetConfigI(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_CONFIG_CONTINUOUS,     VI.GetConfigMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,               VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEI,         VI.GetForceI(pins),        PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEV,         VI.GetForceV(pins),        PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MAX,     VI.GetClampImax(pins),     PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MIN,     VI.GetClampImin(pins),     PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MAX,     VI.GetClampVmax(pins),     PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MIN,     VI.GetClampVmin(pins),     PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE,   VI.GetForceVRange(pins),   PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_IRANGE, VI.GetMeasureIRange(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE, VI.GetMeasureVRange(pins), PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_NONE  },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV },
            { FCM_CSR_FV_RNG,  FCM_CSR_FV_RNG_OFFSET,  1          },
            { FCM_CSR_MVD_RNG, FCM_CSR_MVD_RNG_OFFSET, 2          },
            { FCM_CSR_MV_RNG,  FCM_CSR_MV_RNG_OFFSET,  6          },
            { FCM_CSR_IRNG,    FCM_CSR_IRNG_OFFSET,    4          },
        }));
        VERBOSE_CHECK(checkRegister(pins, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, ICL_REF_REG_NAME, ICL_REF, {
            { ICL_REF_SRC, ICL_REF_SRC_OFFSET, ClampsI::GetIclSrc(VI100_DEF_CLAMPI_MAX, VI100_DEF_MEASURE_IRANGE, 1) },
            { ICL_REF_SNK, ICL_REF_SNK_OFFSET, ClampsI::GetIclSnk(VI100_DEF_CLAMPI_MIN, VI100_DEF_MEASURE_IRANGE, 1) }
        }));
        // VERBOSE_CHECK(checkRegister(pins, VCL_REF_REG_NAME, VCL_REF, {
        //     { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetVclHi(VI100_DEF_CLAMPV_MAX) },
        //     { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetVclLo(VI100_DEF_CLAMPV_MIN) }
        // }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_NONE  },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV },
                { FCM_CSR_FV_RNG,  FCM_CSR_FV_RNG_OFFSET,  1          },
                { FCM_CSR_MVD_RNG, FCM_CSR_MVD_RNG_OFFSET, 2          },
                { FCM_CSR_MV_RNG,  FCM_CSR_MV_RNG_OFFSET,  6          },
                { FCM_CSR_IRNG,    FCM_CSR_IRNG_OFFSET,    4          },
            }));
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, 0));
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, 0));
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, ClampsI::GetIclSrc(VI100_DEF_CLAMPI_MAX, VI100_DEF_MEASURE_IRANGE, 1) },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, ClampsI::GetIclSnk(VI100_DEF_CLAMPI_MIN, VI100_DEF_MEASURE_IRANGE, 1) }
            }));
            // VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, VCL_REF_REG_NAME, VCL_REF, {
            //     { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetVclHi(VI100_DEF_CLAMPV_MAX) },
            //     { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetVclLo(VI100_DEF_CLAMPV_MIN) }
            // }));
        });
    };

    subTestHeader("Check defaults before dynamic ganging");
    {
        CheckDefaultsAfterConfigIndependent(dynaGang2MasterPinA, dynaGang2SlaveRsrc);
        CheckDefaultsAfterConfigIndependent(dynaGang3MasterPinA, dynaGang3SlaveRsrc);
        CheckDefaultsAfterConfigIndependent(dynaGang4MasterPinA, dynaGang4SlaveRsrc);
    }

    subTestHeader("Dynamic ganging by 2 determined by 0.5A");
    {
        const double maxI(gang2I - FI_REF_SET_VAL_LSB_arr[6]);
        const double minI(-gang2I);
        const PinML& pinsA(dynaGang2MasterPinA );
        const PinML& pinsB(dynaGang2MasterPinB );
        const PinML  pins (dynaGang2MasterPinAB);
        const DynamicGangedSlaveResource& dynaGangSlaveRsrc(dynaGang2SlaveRsrc);
        const uint32_t expRegVclRefHI(ClampsV::GetSlaveVclHi(0, VI100_DEF_RAIL_VMAX));
        const uint32_t expRegVclRefLo(ClampsV::GetSlaveVclLo(0, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, VI100_MAX_CONFIG_V));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, maxI,                   maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * 2, minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V,     minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I,     chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            const int& channelId(LTXC::VI100_SUP_LIB::VI100ConfigSupport::getRelChannelId(rsrcMaster));
            const uint32_t expRegGang(((channelId % NUM_CHANNEL_PER_BANK) == BANK_CH1) ? GANG_SLAVE_OF_CH1 : GANG_SLAVE_OF_CH3);
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , expRegGang },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, expRegVclRefHI },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, expRegVclRefLo }
            }));
        });

        VERBOSE(VI.SetConfigIndependent(pinsB));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);

        VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, UTL_VOID, UTL_VOID, minI));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * 2, maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, minI,                   minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V,     minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I,     chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            int const& channelId(LTXC::VI100_SUP_LIB::VI100ConfigSupport::getRelChannelId(rsrcMaster));
            uint32_t const expRegGang(((channelId % NUM_CHANNEL_PER_BANK) == BANK_CH1) ? GANG_SLAVE_OF_CH1 : GANG_SLAVE_OF_CH3);
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , expRegGang },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });

        // check defaults after calling VI.SetConfigIndependent
        VERBOSE(VI.SetClampsV(pinsA, 2.0, -2.0));
        VERBOSE(VI.ForceI(pinsA, 0.8));
        VERBOSE(VI.ForceV(pinsA, 4.0));
        VERBOSE(VI.SetMeasureVRange(pinsA, 2.5));
        VERBOSE(VI.SetClampsI(pinsA, 2e-4, -2e-4));
        VERBOSE(VI.SetMeasureIRange(pinsA, 5e-4));
        VERBOSE(VI.SetConfigIndependent(pinsA));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);
    }

    subTestHeader("Dynamic ganging by 3 determined by 0.5A");
    {
        const double maxI(gang2I + FI_REF_SET_VAL_LSB_arr[6] * 1.5);
        const double minI(-gang2I - FI_REF_SET_VAL_LSB_arr[6] * 1.5);
        const PinML& pinsA(dynaGang3MasterPinA );
        const PinML& pinsB(dynaGang3MasterPinB );
        const PinML  pins (dynaGang3MasterPinAB);
        const DynamicGangedSlaveResource& dynaGangSlaveRsrc(dynaGang3SlaveRsrc);
        VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, maxI, VI100_MAX_CONFIG_V));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, maxI,                   maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * 3, minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V,     minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I,     chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , BANK_CH1   },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });

        VERBOSE(VI.SetConfigIndependent(pinsA));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);

        VERBOSE(VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, UTL_VOID, UTL_VOID, minI));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * 3, maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, minI,                   minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V,     minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I,     chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , BANK_CH1   },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });

        // check defaults after calling VI.SetConfigIndependent
        VERBOSE(VI.SetMeasureIRange(pinsA, 1.2));
        VERBOSE(VI.SetClampsI(pinsA, 1.0, -1.0));
        VERBOSE(VI.ForceI(pinsA, 1.0));
        VERBOSE(VI.SetClampsV(pinsA, 2.0, -2.0));
        VERBOSE(VI.SetMeasureVRange(pinsA, 2.5));
        VERBOSE(VI.SetConfigIndependent(pinsB));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);
    }

    subTestHeader("Dynamic ganging by 4 determined by 0.5A");
    {
        const double maxI(gang4I);
        const double minI(-gang4I + FI_REF_SET_VAL_LSB_arr[6] * 2);
        const PinML& pinsA(dynaGang4MasterPinA );
        const PinML& pinsB(dynaGang4MasterPinB );
        const PinML  pins (dynaGang4MasterPinAB);
        const DynamicGangedSlaveResource& dynaGangSlaveRsrc(dynaGang4SlaveRsrc);
        VERBOSE(VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, VI100_MAX_CONFIG_V));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, maxI,                   maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * 4, minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V,     minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I,     chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , BANK_CH1   },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });

        VERBOSE(VI.SetConfigIndependent(pinsB));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);

        VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, UTL_VOID, UTL_VOID, minI));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * 4, maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, minI,                   minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V,     minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I,     chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,     chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , BANK_CH1   },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });

        VERBOSE(VI.SetConfigIndependent(pinsA));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);
    }

    subTestHeader("Dynamic ganging by 2 determined ChanLimit");
    {
        const PinML& pinsA(dynaGang2MasterPinA );
        const PinML& pinsB(dynaGang2MasterPinB );
        const PinML  pins (dynaGang2MasterPinAB);
        const DynamicGangedSlaveResource& dynaGangSlaveRsrc(dynaGang2SlaveRsrc);
        const double chanLimitI(0.07);
        const double gangMultiplier(1.9); // gang by 2
        const double maxI(chanLimitI * gangMultiplier);
        VERBOSE(VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, UTL_VOID, UTL_VOID, UTL_VOID, chanLimitI));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, maxI,               maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, -chanLimitI * 2,    minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, chanLimitI,         chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            int const& channelId(LTXC::VI100_SUP_LIB::VI100ConfigSupport::getRelChannelId(rsrcMaster));
            uint32_t const expRegGang(((channelId % NUM_CHANNEL_PER_BANK) == BANK_CH1) ? GANG_SLAVE_OF_CH1 : GANG_SLAVE_OF_CH3);
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , expRegGang },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });
        VERBOSE(VI.SetConfigIndependent(pinsB));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);

        VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, UTL_VOID, UTL_VOID, -maxI, UTL_VOID, chanLimitI));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, chanLimitI * 2,     maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, -maxI,              minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, chanLimitI,         chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            int const& channelId(LTXC::VI100_SUP_LIB::VI100ConfigSupport::getRelChannelId(rsrcMaster));
            uint32_t const expRegGang(((channelId % NUM_CHANNEL_PER_BANK) == BANK_CH1) ? GANG_SLAVE_OF_CH1 : GANG_SLAVE_OF_CH3);
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , expRegGang },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });
        VERBOSE(VI.SetConfigIndependent(pinsA));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);
    }

    subTestHeader("Dynamic ganging by 3 determined ChanLimit");
    {
        const PinML& pinsA(dynaGang3MasterPinA );
        const PinML& pinsB(dynaGang3MasterPinB );
        const PinML  pins (dynaGang3MasterPinAB);
        const DynamicGangedSlaveResource& dynaGangSlaveRsrc(dynaGang3SlaveRsrc);
        const double chanLimitI(0.07);
        const double gangMultiplier(2.1); // gang by 3
        const double maxI(chanLimitI * gangMultiplier);
        VERBOSE(VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, UTL_VOID, UTL_VOID, UTL_VOID, chanLimitI));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, maxI,               maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, -chanLimitI * 3,    minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, chanLimitI,         chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , BANK_CH1   },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });
        VERBOSE(VI.SetConfigIndependent(pinsB));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);

        VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, UTL_VOID, UTL_VOID, -maxI, UTL_VOID, chanLimitI));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, chanLimitI * 3,     maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, -maxI,              minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, chanLimitI,         chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , BANK_CH1   },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });
        VERBOSE(VI.SetConfigIndependent(pinsA));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);
    }

    subTestHeader("Dynamic ganging by 4 determined ChanLimit");
    {
        const PinML& pinsA(dynaGang4MasterPinA );
        const PinML& pinsB(dynaGang4MasterPinB );
        const PinML  pins (dynaGang4MasterPinAB);
        const DynamicGangedSlaveResource& dynaGangSlaveRsrc(dynaGang4SlaveRsrc);
        const double chanLimitI(0.07);
        const double gangMultiplier(4); // gang by 4
        const double maxI(chanLimitI * gangMultiplier);
        VERBOSE(VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, UTL_VOID, UTL_VOID, UTL_VOID, chanLimitI));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, maxI,               maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, -chanLimitI * 4,    minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, chanLimitI,         chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , BANK_CH1   },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });
        VERBOSE(VI.SetConfigIndependent(pinsB));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);

        VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, UTL_VOID, UTL_VOID, -maxI, UTL_VOID, chanLimitI));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, chanLimitI * 4,     maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, -maxI,              minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, chanLimitI,         chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));
        VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
            { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , GANG_MASTER },
            { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FV  }
        }));
        dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , BANK_CH1   },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, FV_MODE_FI }
            }));
        });
        VERBOSE(VI.SetConfigIndependent(pinsA));
        CheckConstraintsAfterConfigIndependent(pins);
        CheckDefaultsAfterConfigIndependent(pins, dynaGangSlaveRsrc);
    }

    // Sites disabled test
    {
        std::stringstream ss;
        const PinML& pinsA(dynaGang3MasterPinA);
        const PinML& pinsB(dynaGang3MasterPinB);
        const PinML  pins(pinsA + pinsB);
        const DynamicGangedSlaveResource& dynaGangSlaveRsrc(dynaGang3SlaveRsrc);
        const int numPins(pins.GetNumPins());
        UnsignedM1D masterFcmCsrGangOffsetM1D(numPins, GANG_NONE );
        UnsignedM1D masterFcmCsrFvModeM1D    (numPins, FV_MODE_FV);
        UnsignedM1D slaveFcmCsrGangOffsetM1D (numPins, GANG_NONE );
        UnsignedM1D slaveFcmCsrFvModeM1D     (numPins, FV_MODE_FV);
        const Sites savedSites(ActiveSites);
        for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr) {
            ss.str(""); ss.clear();
            ss << "SetConfig @Site " << *siteItr << std::endl;
            subTestHeader(ss.str());
            RunTime.SetActiveSites(*siteItr); // set with only the target site enabled
            VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, gang3I, VI100_MAX_CONFIG_V));
            FillArray(masterFcmCsrGangOffsetM1D, 0, numPins, unsigned(GANG_MASTER));
            FillArray(slaveFcmCsrGangOffsetM1D,  0, numPins, unsigned(BANK_CH1));
            FillArray(slaveFcmCsrFvModeM1D,      0, numPins, unsigned(FV_MODE_FI));
            RunTime.SetActiveSites(savedSites); // check with all sites enabled
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , masterFcmCsrGangOffsetM1D },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, masterFcmCsrFvModeM1D     }
            }));
            dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                    { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , slaveFcmCsrGangOffsetM1D[site][pinMLIndex] },
                    { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, slaveFcmCsrFvModeM1D[site][pinMLIndex]     }
                }));
            });
        }
        for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr) {
            ss.str(""); ss.clear();
            ss << "SetConfigIndependent @Site " << *siteItr << std::endl;
            subTestHeader(ss.str());
            RunTime.SetActiveSites(*siteItr); // set with only the target site enabled
            VERBOSE(VI.SetConfigIndependent(pinsA));
            FillArray(masterFcmCsrGangOffsetM1D, 0, numPins, unsigned(GANG_NONE));
            FillArray(slaveFcmCsrGangOffsetM1D,  0, numPins, unsigned(GANG_NONE));
            FillArray(slaveFcmCsrFvModeM1D,      0, numPins, unsigned(FV_MODE_FV));
            RunTime.SetActiveSites(savedSites); // check with all sites enabled
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , masterFcmCsrGangOffsetM1D },
                { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, masterFcmCsrFvModeM1D     }
            }));
            dynaGangSlaveRsrc.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, {
                    { FCM_CSR_GANG   , FCM_CSR_GANG_OFFSET   , slaveFcmCsrGangOffsetM1D[site][pinMLIndex] },
                    { FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, slaveFcmCsrFvModeM1D[site][pinMLIndex]     }
                }));
            });
        }
    }

    // Check defaults and constraints affected by VI.SetConfig
    {
        auto CheckConstConstraints = [&](const PinML& pins, const double gangMultiplier) {
            VI.GetConstraints(pins, VI_CONSTR_VFORCE, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_VRANGE, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_VRANGE, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_IFORCE, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_FORCE_IRANGE * gangMultiplier, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_FORCE_IRANGE * gangMultiplier, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VMEASURE, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_VRANGE, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_VRANGE, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_IMEASURE, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_MEASURE_IRANGE * gangMultiplier, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_MEASURE_IRANGE * gangMultiplier, Min_fvalue, PRECISION));
        };

        subTestHeader("Check defaults and constraints affected by VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, maxV)");
        {
            const PinML& pinsA(dynaGang2MasterPinA);
            const PinML& pinsB(dynaGang2MasterPinB);
            const PinML  pins(pinsA + pinsB);
            const double maxI(0.5 * 1.5); // gang by 2
            const double maxV(25);
            VERBOSE(VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, maxV));
            VERBOSE(VI.GetConfigI(pinsA, maxIM1D, minIM1D, chanLimitIM1D));
            VERBOSE(VI.GetConfigV(pinsA, maxVM1D, minVM1D, chanLimitVM1D));
            VERBOSE_CHECK(checkClose(pinsA, maxI,                   maxIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MIN_CONFIG_I * 2, minIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, maxV,                   maxVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MIN_CONFIG_V,     minVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MAX_CONFIG_I,     chanLimitIM1D, PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MAX_CONFIG_V,     chanLimitVM1D, PRECISION));
            CheckConstConstraints(pins, 2);
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * 2, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * 2, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, maxV, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MIN, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, maxI, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MAX * 2, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MIN * 2, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MIN * 2, Min_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MAX,   VI.GetClampImax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MIN,   VI.GetClampImin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MAX,   VI.GetClampVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MIN,   VI.GetClampVmin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_IRANGE * 2, VI.GetForceIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_IRANGE * 2, VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX,      VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN,      VI.GetRailVmin(pins), PRECISION));
            NEGATIVE(VI.ForceV(pinsA, Higher(maxV)));
            NEGATIVE(VI.ForceV(pinsB, Lower(VI100_MIN_FORCEV)));
            NEGATIVE(VI.ForceI(pinsB, Higher(maxI)));
            NEGATIVE(VI.ForceI(pinsA, Lower(VI100_MIN_FORCEI * 2)));
            VERBOSE(VI.SetConfigIndependent(pinsB));
        }

        subTestHeader("Check defaults and constraints affected by VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, maxV, minI, minV)");
        {
            const PinML& pinsA(dynaGang2MasterPinA);
            const PinML& pinsB(dynaGang2MasterPinB);
            const PinML  pins(pinsA + pinsB);
            const double maxI(0.5 * 1.5); // gang by 2
            const double maxV(25);
            const double minI(-0.5 * 1.9); // gang by 2
            const double minV(-15);
            const double expChanLimitI(std::max(maxI, std::abs(minI)) / 2);
            VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, maxI, maxV, minI, minV));
            VERBOSE(VI.GetConfigI(pinsA, maxIM1D, minIM1D, chanLimitIM1D));
            VERBOSE(VI.GetConfigV(pinsA, maxVM1D, minVM1D, chanLimitVM1D));
            VERBOSE_CHECK(checkClose(pinsA, maxI,               maxIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, minI,               minIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, maxV,               maxVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, minV,               minVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, expChanLimitI,      chanLimitIM1D, PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));
            CheckConstConstraints(pins, 2);
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * 2, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * 2, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, maxV, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, minV, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, maxI, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MAX * 2, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MIN * 2, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, minI, Min_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MAX,   VI.GetClampImax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MIN,   VI.GetClampImin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MAX,   VI.GetClampVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MIN,   VI.GetClampVmin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_IRANGE * 2, VI.GetForceIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_IRANGE * 2, VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX,      VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN,      VI.GetRailVmin(pins), PRECISION));
            NEGATIVE(VI.ForceV(pinsB, Higher(maxV)));
            NEGATIVE(VI.ForceV(pinsA, Lower(minV)));
            NEGATIVE(VI.ForceI(pinsA, Higher(maxI)));
            NEGATIVE(VI.ForceI(pinsB, Lower(minI)));
            VERBOSE(VI.SetConfigIndependent(pinsA));
        }

        subTestHeader("Check defaults and constraints affected by VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, UTL_VOID, UTL_VOID, minI, minV)");
        {
            const PinML& pinsA(dynaGang2MasterPinA);
            const PinML& pinsB(dynaGang2MasterPinB);
            const PinML  pins(pinsA + pinsB);
            const double minI(-0.5 * 1.9); // gang by 2
            const double minV(-15);
            VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, UTL_VOID, UTL_VOID, minI, minV));
            VERBOSE(VI.GetConfigI(pinsA, maxIM1D, minIM1D, chanLimitIM1D));
            VERBOSE(VI.GetConfigV(pinsA, maxVM1D, minVM1D, chanLimitVM1D));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MAX_CONFIG_I * 2, maxIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, minI,                   minIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MAX_CONFIG_V,     maxVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, minV,                   minVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MAX_CONFIG_I,     chanLimitIM1D, PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MAX_CONFIG_V,     chanLimitVM1D, PRECISION));
            CheckConstConstraints(pins, 2);
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * 2, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * 2, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MAX, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, minV, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MAX * 2, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MAX * 2, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MIN * 2, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, minI, Min_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MAX,   VI.GetClampImax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MIN,   VI.GetClampImin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MAX,   VI.GetClampVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MIN,   VI.GetClampVmin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_IRANGE * 2, VI.GetForceIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_IRANGE * 2, VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX,      VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN,      VI.GetRailVmin(pins), PRECISION));
            NEGATIVE(VI.ForceV(pinsB, Higher(VI100_MAX_FORCEV)));
            NEGATIVE(VI.ForceV(pinsA, Lower(minV)));
            NEGATIVE(VI.ForceI(pinsA, Higher(VI100_MAX_FORCEI * 2)));
            NEGATIVE(VI.ForceI(pinsB, Lower(minI)));
            VERBOSE(VI.SetConfigIndependent(pinsA));
        }

        subTestHeader("Check defaults and constraints affected by VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, maxV, minI, minV, chanLimitI)");
        {
            const PinML& pinsA(dynaGang3MasterPinA);
            const PinML& pinsB(dynaGang3MasterPinB);
            const PinML  pins(pinsA + pinsB);
            const double chanLimitI(VI100_DEF_FORCE_IRANGE * 0.2);
            const double maxI(chanLimitI * 2.4); // gang by 3
            const double maxV(25);
            const double minI(-chanLimitI * 2.9); // gang by 3
            const double minV(-15);
            const double expChanLimitI((chanLimitI > 0 ? 1.0 : -1.0) * std::min(abs(chanLimitI), std::max(maxI, std::abs(minI)) / 3));
            VERBOSE(VI.SetConfig(pinsB, VI_CONFIG_CONTINUOUS, maxI, maxV, minI, minV, chanLimitI));
            VERBOSE(VI.GetConfigI(pinsA, maxIM1D, minIM1D, chanLimitIM1D));
            VERBOSE(VI.GetConfigV(pinsA, maxVM1D, minVM1D, chanLimitVM1D));
            VERBOSE_CHECK(checkClose(pinsA, maxI,               maxIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, minI,               minIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, maxV,               maxVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, minV,               minVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, expChanLimitI,      chanLimitIM1D, PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, VI100_MAX_CONFIG_V, chanLimitVM1D, PRECISION));
            CheckConstConstraints(pins, 3);
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * 3, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * 3, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, maxV, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, minV, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, maxI, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MAX * 3, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MIN * 3, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, minI, Min_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, maxI,                   VI.GetClampImax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, minI,                   VI.GetClampImin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MAX,   VI.GetClampVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MIN,   VI.GetClampVmin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_IRANGE * 3, VI.GetForceIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_IRANGE * 3, VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX,      VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN,      VI.GetRailVmin(pins), PRECISION));
            NEGATIVE(VI.ForceV(pinsB, Higher(maxV)));
            NEGATIVE(VI.ForceV(pinsA, Lower(minV)));
            NEGATIVE(VI.ForceI(pinsA, Higher(maxI)));
            NEGATIVE(VI.ForceI(pinsB, Lower(minI)));
            VERBOSE(VI.SetConfigIndependent(pinsA));
        }

        subTestHeader("Check defaults and constraints affected by VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, maxV, minI, minV, chanLimitI, chanLimitV)");
        {
            const PinML& pinsA(dynaGang3MasterPinA);
            const PinML& pinsB(dynaGang3MasterPinB);
            const PinML  pins(pinsA + pinsB);
            const double chanLimitI(-0.35);
            const double chanLimitV(2);
            const double maxI(0.5 * 1.5);
            const double maxV(2);
            const double minI(-0.5 * 1.9);
            const double minV(-1.5);
            const double expChanLimitI((chanLimitI > 0 ? 1.0 : -1.0) * std::min(abs(chanLimitI), std::max(maxI, std::abs(minI)) / 3));
            VERBOSE(VI.SetConfig(pinsA, VI_CONFIG_CONTINUOUS, maxI, maxV, minI, minV, chanLimitI, chanLimitV));
            VERBOSE(VI.GetConfigI(pinsA, maxIM1D, minIM1D, chanLimitIM1D));
            VERBOSE(VI.GetConfigV(pinsA, maxVM1D, minVM1D, chanLimitVM1D));
            VERBOSE_CHECK(checkClose(pinsA, maxI,          maxIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, minI,          minIM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, maxV,          maxVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, minV,          minVM1D,       PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, expChanLimitI, chanLimitIM1D, PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, chanLimitV,    chanLimitVM1D, PRECISION));
            CheckConstConstraints(pins, 3);
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * 3, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * 3, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, maxV, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPV_MAX, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPV_MIN, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, minV, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, maxI, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_MIN_CLAMPI_MAX * 3, Min_fvalue, PRECISION));
            VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue);
            VERBOSE_CHECK(checkClose(pins, VI100_MAX_CLAMPI_MIN * 3, Max_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, minI, Min_fvalue, PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MAX,         VI.GetClampImax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MIN,         VI.GetClampImin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, maxV,                         VI.GetClampVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, minV,                         VI.GetClampVmin(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_IRANGE * 3,   VI.GetForceIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE,       VI.GetForceVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_IRANGE * 3, VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE,     VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX,          VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN,          VI.GetRailVmin(pins), PRECISION));
            NEGATIVE(VI.ForceV(pinsB, Higher(maxV)));
            NEGATIVE(VI.ForceV(pinsA, Lower(minV)));
            NEGATIVE(VI.ForceI(pinsA, Higher(maxI)));
            NEGATIVE(VI.ForceI(pinsB, Lower(minI)));
            VERBOSE(VI.SetConfigIndependent(pinsB));
        }
    }

    subTestHeader("Negative tests");
    {
        const PinML& pinsDynaGan2MasterA(pinGangableA );
        const PinML& pinsDynaGan2MasterB(pinGangableB );
        const PinML& pinsDynaGan2Master (pinGangableAB);
        const PinML  pinsDynaGan2SlaveA ("gangable_16_pin2_A+gangable_16_pin4_A+gangable_32_pin2_A+gangable_32_pin4_A+gangable_32_pin6_A+gangable_32_pin8_A");
        const PinML  pinsDynaGan2SlaveB ("gangable_16_pin2_B+gangable_16_pin4_B+gangable_32_pin2_B+gangable_32_pin4_B+gangable_32_pin6_B+gangable_32_pin8_B");
        const PinML  pinsDynaGan2Slave  (pinsDynaGan2SlaveA + pinsDynaGan2SlaveB);
        const PinML  pinsGangableBankCh1("gangable_16_pin1_A+gangable_32_pin1_A+gangable_32_pin5_A");
        const PinML  pinsGangableBankCh3("gangable_16_pin3_A+gangable_32_pin3_A+gangable_32_pin7_A");
        const PinML  pinsStaticGanged("gang2_A+gang3_A+gang4_A");
        const PinML  pinsWithConstraints("constrainted20V80mA_1_A+constrainted20V80mA_3_A");
        const PinML& pinsUngangable(pinMainA);
        CHECK(pinsGangableBankCh1.Valid());
        CHECK(pinsGangableBankCh3.Valid());
        CHECK(pinsStaticGanged.Valid());
        CHECK(pinsWithConstraints.Valid());

        // Dynamic gang on pins which can only be slaves when ganging by GangMultiplier
        NEGATIVE(VI.SetConfig("ch34ganged_ch2_A", VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig("ch34ganged_ch2_A", VI_CONFIG_CONTINUOUS, Gang<3>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig("ch34ganged_ch2_A", VI_CONFIG_CONTINUOUS, Gang<4>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));

        // Call SetConfig() and SetConfigIndependent() on pins that are already ganged as slave (including the case that chan 3 and 7 are already ganged as slave)
        VERBOSE (VI.SetConfig(pinsGangableBankCh1, VI_CONFIG_CONTINUOUS, Gang<3>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig(pinsGangableBankCh3, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        VERBOSE (VI.SetConfigIndependent(pinsGangableBankCh1));

        VERBOSE (VI.SetConfig(pinsGangableBankCh1, VI_CONFIG_CONTINUOUS, Gang<4>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig(pinsGangableBankCh3, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        VERBOSE (VI.SetConfigIndependent(pinsGangableBankCh1));

        // Dynamic ganging on pins with the same gang multiplier that are already ganged as master pins but with slightly different in configV and configI
        VERBOSE (VI.SetConfig(pinsDynaGan2Master, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig(pinsDynaGan2Master, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        VERBOSE (VI.SetConfigIndependent(pinsDynaGan2Master));

        // Call SetConfig() on pins with pintype constraints but not static ganged
        NEGATIVE(VI.SetConfig(pinsWithConstraints, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        // Call SetConfig() on static ganged pins
        NEGATIVE(VI.SetConfig(pinsStaticGanged, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        // Call SetConfigIndependent() on static ganged pins
        NEGATIVE(VI.SetConfigIndependent(pinsStaticGanged));
        // Call SetConfig() on gang disabled pins to gang by GangMultiplier > 1
        NEGATIVE(VI.SetConfig(pinsUngangable, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        // Call SetConfig() on a bank's ch3 and try to gang them by 2 but ch1, 2 and 4 have been already ganged
        NEGATIVE(VI.SetConfig("ch124ganged_ch3_A", VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        // Call SetConfig() on a bank's ch1 and try to gang them by 3 or 4 but ch3 and ch4 have been already ganged
        NEGATIVE(VI.SetConfig("ch34ganged_ch1_A", VI_CONFIG_CONTINUOUS, Gang<3>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig("ch34ganged_ch1_A", VI_CONFIG_CONTINUOUS, Gang<4>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));

        // Call SetConfig() for connected pins
        VERBOSE(VI.Connect(pinsDynaGan2MasterA, VI_TO_DUT, VI_MODE_LOCAL));
        NEGATIVE(VI.SetConfig(pinsDynaGan2MasterA, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig(pinsDynaGan2MasterB, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        VERBOSE(VI.Disconnect(pinsDynaGan2MasterA));
        VERBOSE(VI.Connect(pinsDynaGan2MasterB, VI_TO_DUT, VI_MODE_REMOTE));
        NEGATIVE(VI.SetConfig(pinsDynaGan2MasterA, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig(pinsDynaGan2MasterB, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        VERBOSE(VI.Connect(pinsDynaGan2MasterA, VI_TO_DUT, VI_MODE_VM));
        NEGATIVE(VI.SetConfig(pinsDynaGan2MasterA, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig(pinsDynaGan2MasterB, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        VERBOSE(VI.Disconnect(pinsDynaGan2MasterA));
        VERBOSE(VI.Disconnect(pinsDynaGan2MasterB));

        // Call SetConfig() for gated-on pins
        VERBOSE(VI.Gate(pinsDynaGan2MasterB, VI_GATE_ON));
        NEGATIVE(VI.SetConfig(pinsDynaGan2MasterA, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.SetConfig(pinsDynaGan2MasterB, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        VERBOSE(VI.Gate(pinsDynaGan2MasterB, VI_GATE_OFF_LOZ));

        // Call VI.Connect(), VI.Disconnect(), VI.ConnectDZ(), and VI.SetRailsV() for dynamically ganged slave pins
        VERBOSE (VI.SetConfig(pinsDynaGan2Master, VI_CONFIG_CONTINUOUS, Gang<2>(VI100_DEF_CONFIG_I), VI100_MAX_CONFIG_V));
        NEGATIVE(VI.Connect(pinsDynaGan2SlaveA, VI_TO_DUT, VI_MODE_LOCAL));
        NEGATIVE(VI.Connect(pinsDynaGan2SlaveB, VI_TO_DUT, VI_MODE_REMOTE));
        NEGATIVE(VI.Connect(pinsDynaGan2SlaveA, VI_TO_DUT, VI_MODE_REMOTE));
        NEGATIVE(VI.Disconnect(pinsDynaGan2SlaveB));
        NEGATIVE(VI.ConnectDZ(pinsDynaGan2SlaveA, VI_MODE_LOCAL));
        NEGATIVE(VI.EnableAutomaticRails(pinsDynaGan2SlaveB));
        NEGATIVE(VI.SetRailsV(pinsDynaGan2SlaveA, 30, -30));
        NEGATIVE(VI.SetRailsV(pinsDynaGan2SlaveB, 30, -30, VI_RAILS_POSITIVE));
        VERBOSE (VI.SetConfigIndependent(pinsDynaGan2Master));
    }

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_CAL_RESISTOR_MAX_VOLTAGE
//------------------------------------------------------------------------------
// TEST Cal Resistor MaxVoltage
//------------------------------------------------------------------------------
TEST(CalResistorMaxVoltage)
{
    PrintTestName();

    const double maxV0p5ohm(0.56);
    const double maxV1ohm(0.7);
    const double maxV10ohm(1.1);
    const double maxV100ohm(1.75);
    const double maxV1kohm(5.5);
    const double maxV10kohm(18.0);
    const double maxV100kohm(55.0);
    const double maxV1Mohm(100);
    const double delta(1.0e-6);

    struct OverVoltageCalResistorStruct
    {
        double voltageVal;
        double setResistor;

        constexpr OverVoltageCalResistorStruct(double voltageVal, double setResistor) :
        voltageVal(voltageVal), setResistor(setResistor) {}

        std::string Print() const {
            static std::stringstream strs;
            strs.str(""); strs.clear();
            strs << "voltageVal: " << voltageVal << " setResistor: " << setResistor;
            return strs.str();
        }
    };

    std::vector<OverVoltageCalResistorStruct> overVoltageCalResistorStructs = {
        //  voltageVal          setResistor
        {   maxV0p5ohm+delta,   0.5         },
        {   maxV1ohm+delta,     1.0         },
        {   maxV10ohm+delta,    10.0        },
        {   maxV100ohm+delta,   100.0       },
        {   maxV1kohm+delta,    1.0e3       },
        {   maxV10kohm+delta,   10.0e3      },
        {   maxV100kohm+delta,  100.0e3     },
        // {   maxV1Mohm+delta.     1.0e6       }, // Note: cannot test because 100V is allowed and above is constraint error.
        {   -maxV0p5ohm-delta,   0.5         },
        {   -maxV1ohm-delta,     1.0         },
        {   -maxV10ohm-delta,    10.0        },
        {   -maxV100ohm-delta,   100.0       },
        {   -maxV1kohm-delta,    1.0e3       },
        {   -maxV10kohm-delta,   10.0e3      },
        // {   -maxV100kohm-delta,  100.0e3     },  // Note: only go up to -45V
        // {   -maxV1Mohm-delta.     1.0e6       }, // Note: only go up to -45V
    };

    const int numIdx(overVoltageCalResistorStructs.size());
    const double force0V(0.0);
    const double clamp0V(0.0);

    {
        const PinML&   pins        (pinMainAB               );
        const PinML&   pinsA       (pinMainA                );
        const PinML&   pinsB       (pinMainB                );
        const int      numPins     (pins.GetNumPins()       );
        const int      numPinsA    (pinsA.GetNumPins()      );
        const int      numPinsB    (pinsB.GetNumPins()      );
        const double   forceVMax   (VI100_MAX_FORCEV        );
        const double   forceVMin   (VI100_MIN_FORCEV        );
        const FloatM1D defForceV   (VI.GetForceV(pinsA)     );
        const FloatM1D defForceVRNG(VI.GetForceVRange(pinsA));
        const double   defClampVmax(VI100_DEF_CLAMPV_MAX    );
        const double   defClampVmin(VI100_DEF_CLAMPV_MIN    );
        const GangedSlaveResource rsrcSlave(pins, gangFactor);

        subTestHeader("Test cal resistor connected gives error when calling ForceV");
        {
            for (int idx(0); idx < numIdx; ++idx) { // stop after we have gone thru the different voltages.
                std::set<int> usedInstance;
                utl_IPinML const ipins(UTL_GetInternalPinML(pinsA));
                for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                    int instance((*pinIter).GetInstance());
                    int channel((*pinIter).GetBoardChannel());

                    if (usedInstance.count(instance) == 0) {
                        PinML testPins;
                        utl_IPinML itestPins;
                        GetOneSpecificPinPerSegment(ipins, testPins, itestPins, channel, instance & 1); // channel number is 0-base, want to match resource.
                        const int numTestPins(testPins.GetNumPins());
                        // Mark the testpin as being used.
                        for(utl_IPinMLIter pItr = itestPins.Begin(); !pItr.End(); ++pItr) {
                            int instance2(pItr->GetInstance());
                            usedInstance.insert(instance2);
                        }

                        double voltageVal = overVoltageCalResistorStructs[idx%numIdx].voltageVal;
                        while (voltageVal > forceVMax || voltageVal < forceVMin) {
                            ++idx;
                            voltageVal = overVoltageCalResistorStructs[idx%numIdx].voltageVal;
                        }
                        double resistor = overVoltageCalResistorStructs[idx%numIdx].setResistor;

                        VERBOSE_TEXT(std::cout << "voltageVal: " << voltageVal << " resistor: " << resistor << std::endl);
                        VI.SetClampsV(testPins, clamp0V, clamp0V);
                        VI.ForceV(testPins, force0V);
                        SetChannelSwitches(testPins, resistor);
                        NEGATIVE(VI.ForceV(testPins, voltageVal)); // This is the test and should give an error.
                        VI.ForceV(testPins, force0V);
                        ResetChannelSwitches(testPins, resistor);
                        VERBOSE(VI.ForceV(testPins, voltageVal)); // should not cause an error because cal resistor not connected.
                        VI.ForceV(testPins, VI100_DEF_FORCEV);
                        VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE);
                        ++idx;
                    }
                }
            }
        }

        subTestHeader("Test cal resistor connected gives error when calling SetClampsV");
        {
            // change the mode of this test to FI so we can adjust vclamps.
            VI.ForceI(pinsA, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE);

            for (int idx(0); idx < numIdx; ++idx) { // stop after we have gone thru the different voltages.
                std::set<int> usedInstance;
                utl_IPinML const ipins(UTL_GetInternalPinML(pinsA));
                for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                    int instance((*pinIter).GetInstance());
                    int channel((*pinIter).GetBoardChannel());

                    if (usedInstance.count(instance) == 0) {
                        PinML testPins;
                        utl_IPinML itestPins;
                        GetOneSpecificPinPerSegment(ipins, testPins, itestPins, channel, instance & 1); // channel number is 0-base, want to match resource.
                        const int numTestPins(testPins.GetNumPins());
                        // Mark the testpin as being used.
                        for(utl_IPinMLIter pItr = itestPins.Begin(); !pItr.End(); ++pItr) {
                            int instance2(pItr->GetInstance());
                            usedInstance.insert(instance2);
                        }

                        double voltageVal = overVoltageCalResistorStructs[idx%numIdx].voltageVal;
                        while (voltageVal > forceVMax || voltageVal < forceVMin) {
                            ++idx;
                            voltageVal = overVoltageCalResistorStructs[idx%numIdx].voltageVal;
                        }
                        double resistor = overVoltageCalResistorStructs[idx%numIdx].setResistor;

                        VERBOSE_TEXT(std::cout << "voltageVal: " << voltageVal << " resistor: " << resistor << std::endl);
                        VI.SetClampsV(testPins, clamp0V, clamp0V);
                        SetChannelSwitches(testPins, resistor);
                        if (voltageVal > 0) {
                            NEGATIVE(VI.SetClampsV(testPins, voltageVal, clamp0V)); // This is the test and should give an error.
                        }
                        else {
                            NEGATIVE(VI.SetClampsV(testPins, clamp0V, voltageVal)); // This is the test and should give an error.
                        }
                        VI.SetClampsV(testPins, clamp0V, clamp0V);
                        ResetChannelSwitches(testPins, resistor);
                        if (voltageVal > 0) {
                            VERBOSE(VI.SetClampsV(testPins, voltageVal, clamp0V)); // should not cause an error because cal resistor not connected.
                        }
                        else {
                            VERBOSE(VI.SetClampsV(testPins, clamp0V, voltageVal)); // should not cause an error because cal resistor not connected.
                        }
                        VI.SetClampsV(testPins, defClampVmax, defClampVmin);
                        ++idx;
                    }
                }
            }
            // restore back to FV mode.
            VI.ForceV(pinsA, VI100_DEF_FORCEV);
            VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE);
        }

        subTestHeader("Test cal resistor connected gives error when calling Force");
        {
            for (int idx(0); idx < numIdx; ++idx) { // stop after we have gone thru the different voltages.
                std::set<int> usedInstance;
                utl_IPinML const ipins(UTL_GetInternalPinML(pinsA));
                for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                    int instance((*pinIter).GetInstance());
                    int channel((*pinIter).GetBoardChannel());

                    if (usedInstance.count(instance) == 0) {
                        PinML testPins;
                        utl_IPinML itestPins;
                        GetOneSpecificPinPerSegment(ipins, testPins, itestPins, channel, instance & 1); // channel number is 0-base, want to match resource.
                        const int numTestPins(testPins.GetNumPins());
                        // Mark the testpin as being used.
                        for(utl_IPinMLIter pItr = itestPins.Begin(); !pItr.End(); ++pItr) {
                            int instance2(pItr->GetInstance());
                            usedInstance.insert(instance2);
                        }

                        double voltageVal = overVoltageCalResistorStructs[idx%numIdx].voltageVal;
                        while (voltageVal > forceVMax || voltageVal < forceVMin) {
                            ++idx;
                            voltageVal = overVoltageCalResistorStructs[idx%numIdx].voltageVal;
                        }
                        double resistor = overVoltageCalResistorStructs[idx%numIdx].setResistor;

                        VERBOSE_TEXT(std::cout << "voltageVal: " << voltageVal << " resistor: " << resistor << std::endl);
                        VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, clamp0V, clamp0V, UTL_VOID);
                        SetChannelSwitches(testPins, resistor);
                        if (voltageVal > 0) {
                            NEGATIVE(VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, voltageVal, clamp0V)); // This is the test and should give an error.
                        }
                        else {
                            NEGATIVE(VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, clamp0V, voltageVal)); // This is the test and should give an error.
                        }
                        VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, clamp0V);
                        ResetChannelSwitches(testPins, resistor);
                        if (voltageVal > 0) {
                            VERBOSE(VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, voltageVal, clamp0V)); // should not cause an error because cal resistor not connected.
                        }
                        else {
                            VERBOSE(VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, clamp0V, voltageVal)); // should not cause an error because cal resistor not connected.
                        }
                        VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, defClampVmax, defClampVmin);
                        ++idx;
                    }
                }
            }
            // restore back to FV mode.
            VI.ForceV(pinsA, VI100_DEF_FORCEV);
            VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE);
        }

         subTestHeader("Restore Defaults");
         {
            VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI));
            VERBOSE(VI.SetClampsV(pinsA, defClampVmax, defClampVmin));
            VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
         }
    }

    subTestHeader("Restore Defaults for End Of CalResistorMaxVoltage");
    {
        const PinML& pinsA(pinMainA);
        VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE));
        VERBOSE(VI.SetClampsV(pinsA, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN));
        VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV));
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
    }
}
#endif

#if TEST_BANDWIDTH_FREQUENCY
//------------------------------------------------------------------------------
// TEST BandwidthFrequency APIs
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(BandwidthFrequency)
{
    PrintTestName();

    // Valid frequencies to program.
    static double const freq5000(5.0e3);
    static double const freq10000(10.0e3);
    static double const freq20000(20.0e3);
    static double const freq40000(40.0e3);
    static double const freq80000(80.0e3);
    static double const freq160000(160.0e3);
    static double const freq320000(320.0e3);  // FI mode only
    static double const freq640000(640.0e3);  // FI mode only

    static const unsigned reg5k     (0);
    static const unsigned reg10k    (1);
    static const unsigned reg20k    (2);
    static const unsigned reg40k    (3);
    static const unsigned reg80k    (4);
    static const unsigned reg160k   (5);
    static const unsigned reg320k   (6);
    static const unsigned reg640k   (7);

    struct BandwidthTestStruct
    {
        bool isPortA;
        VI_FORCE_TYPE forceType;
        double bandwidthFreq;
        double expBandwidthFreq;
        const unsigned expRegValue;
        VI_COMPENSATION_TYPE expCompVType;

        BandwidthTestStruct(bool isPortA, VI_FORCE_TYPE forceType, double bandwidthFreq, double expBandwidthFreq, const unsigned expRegValue, VI_COMPENSATION_TYPE expCompVType) :
            isPortA(isPortA), forceType(forceType), bandwidthFreq(bandwidthFreq), expBandwidthFreq(expBandwidthFreq), expRegValue(expRegValue), expCompVType(expCompVType) {}
    };

    static double delta(1.0e-10);

    std::vector<BandwidthTestStruct> bandwidthTestStruct = {
        // The ordering is so we force bandwidth frequency changes for each row.
        // isPortA          forceType    bandwidthFreq       expBandwidthFreq  expRegValue  expCompVType
        {  true,            VI_FORCE_V,  5.0e3,              freq5000,         reg5k,       VI_COMP_MIN_OVERSHOOT },
        {  false,           VI_FORCE_V,  7.5e3,              freq10000,        reg10k,      VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_V,  7.5e3 - delta,      freq5000,         reg5k,       VI_COMP_MIN_OVERSHOOT },
        {  true,            VI_FORCE_V,  15.0e3,             freq20000,        reg20k,      VI_COMP_MIN_SETTLING_TIME },
        {  false,           VI_FORCE_V,  15.0e3 - delta,     freq10000,        reg10k,      VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_V,  30.0e3,             freq40000,        reg40k,      VI_COMP_MIN_SETTLING_TIME },
        {  false,           VI_FORCE_V,  30.0e3 - delta,     freq20000,        reg20k,      VI_COMP_MIN_SETTLING_TIME },
        {  false,           VI_FORCE_V,  60.0e3,             freq80000,        reg80k,      VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_V,  60.0e3 - delta,     freq40000,        reg40k,      VI_COMP_MIN_SETTLING_TIME },
        {  false,           VI_FORCE_V,  120.0e3,            freq160000,       reg160k,     VI_COMP_MIN_RISE_TIME },
        {  true,            VI_FORCE_V,  120.0e3 - delta,    freq80000,        reg80k,      VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_V,  160.0e3,            freq160000,       reg160k,     VI_COMP_MIN_RISE_TIME },
        {  false,           VI_FORCE_V,  160.0e3 + delta,    freq160000,       reg160k,     VI_COMP_MIN_RISE_TIME },  // Should give error, it won't check the expCompVType
        {  true,            VI_FORCE_V,  5.0e3,              freq5000,         reg5k,       VI_COMP_MIN_OVERSHOOT },  // Program to 5khz before switching to ForceType to eliminate glitch.
        {  false,           VI_FORCE_I,  5.0e3,              freq5000,         reg5k,       VI_COMP_MIN_OVERSHOOT },
        {  false,           VI_FORCE_I,  7.5e3,              freq10000,        reg10k,      VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_I,  7.5e3 - delta,      freq5000,         reg5k,       VI_COMP_MIN_OVERSHOOT },
        {  false,           VI_FORCE_I,  15.0e3,             freq20000,        reg20k,      VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_I,  15.0e3 - delta,     freq10000,        reg10k,      VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_I,  30.0e3,             freq40000,        reg40k,      VI_COMP_MIN_SETTLING_TIME },
        {  false,           VI_FORCE_I,  30.0e3 - delta,     freq20000,        reg20k,      VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_I,  60.0e3,             freq80000,        reg80k,      VI_COMP_MIN_SETTLING_TIME },
        {  false,           VI_FORCE_I,  60.0e3 - delta,     freq40000,        reg40k,      VI_COMP_MIN_SETTLING_TIME },
        {  false,           VI_FORCE_I,  120.0e3,            freq160000,       reg160k,     VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_I,  120.0e3 - delta,    freq80000,        reg80k,      VI_COMP_MIN_SETTLING_TIME },
        {  false,           VI_FORCE_I,  240.0e3,            freq320000,       reg320k,     VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_I,  240.0e3 - delta,    freq160000,       reg160k,     VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_I,  480.0e3,            freq640000,       reg640k,     VI_COMP_MIN_RISE_TIME },
        {  false,           VI_FORCE_I,  480.0e3 - delta,    freq320000,       reg320k,     VI_COMP_MIN_SETTLING_TIME },
        {  true,            VI_FORCE_I,  640.0e3,            freq640000,       reg640k,     VI_COMP_MIN_RISE_TIME },
        {  false,           VI_FORCE_I,  640.0e3 + delta,    freq640000,       reg640k,     VI_COMP_MIN_RISE_TIME },  // Should give error, it won't check the expCompVType
        {  false,           VI_FORCE_I,  5.0e3,              freq5000,         reg5k,       VI_COMP_MIN_OVERSHOOT },  // Program to 5khz before switching to ForceType to eliminate glitch.
    };

    // for each non-ganged, static ganged, dynamic ganged pin group
    {
        const PinML&         pinsAB   (pinMainAB);
        const PinML          pinsA    (pinMainA );
        const PinML          pinsB    (pinMainB );
        const int            numPinsA (pinsA.GetNumPins() );
        const int            numPinsB (pinsB.GetNumPins() );
        const int            numPinsAB(pinsAB.GetNumPins());

        for (auto test : bandwidthTestStruct) {
            const PinML& testPins(test.isPortA ? pinsA : pinsB);
            VI_FORCE_TYPE forceType(test.forceType);
            double bandwidthFreq(test.bandwidthFreq);
            double expBandwidthFreq(test.expBandwidthFreq);
            unsigned expRegValue(test.expRegValue);
            VI_COMPENSATION_TYPE expCompVType(test.expCompVType);
                int numPins(testPins.GetNumPins());

            std::stringstream ss;
                ss << "pins " << testPins
            << " forceType " << (forceType == VI_FORCE_V ? "VI_FORCE_V" : "VI_FORCE_I")
            << " bandwidthFreq " << bandwidthFreq;
            subTestHeader(ss.str());

            // The compCLoad value should not change at all in this test.
            FloatM1D expCLoadM1D = VI.GetCompensationVCload(pinsAB);

            if (forceType == VI_FORCE_V) {
                double forceValV(2.0);
                VI.ForceV(testPins, forceValV);
            }
            else {
                double forceValI(20e-3);
                VI.ForceI(testPins, forceValI);
            }

            if (((forceType == VI_FORCE_V) && (bandwidthFreq > freq160000)) ||
                ((forceType == VI_FORCE_I) && (bandwidthFreq > freq640000))) {
                NEGATIVE(VI.SetBandwidth(testPins, bandwidthFreq));
            }
            else {
                VI.SetBandwidth(testPins, bandwidthFreq);
                FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
                FloatM1D expBandwidthM1D(numPinsAB, expBandwidthFreq);
                VERBOSE_CHECK(checkClose(pinsAB, expBandwidthM1D, actBandwidthM1D, PRECISION));

                VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
                VICompensationTypeM1D expCompVTypeM1D(numPinsAB, expCompVType);
                VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

                FloatM1D actCLoadM1D = VI.GetCompensationVCload(pinsAB);
                VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCLoadM1D, PRECISION));

                VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

                if (forceType == VI_FORCE_I) {
                    StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
                    rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue)); });
                }
            }
        }

        subTestHeader("Test non-scalar values of frequency for Force Type FV");
        {
            // key = (channel << 16) | Board; tuple = <freq, regvalue, compVType>
            typedef std::map<unsigned, std::tuple<double, unsigned, VI_COMPENSATION_TYPE>> MapToPrevValues;
            MapToPrevValues mapToPrevValues;
            RsrcNumToSiteIndexMap rsrcNumToSiteIndexMap;

            // The compCLoad value should not change at all in this test.
            FloatM1D expCLoadM1D = VI.GetCompensationVCload(pinsAB);

            FloatM1D expFreqM1D(numPinsAB);
            VICompensationTypeM1D expCompVTypeM1D(numPinsAB);
            UnsignedM1D expRegValue(numPinsAB);
            std::vector<double> freqsForFV = { freq5000, freq10000, freq20000, freq40000, freq80000, freq160000 };
            int numFreqs(freqsForFV.size());
            utl_IPinML const pins(UTL_GetInternalPinML(pinsAB));
            int cnt(0);
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                int channel = pinSRec.GetBoardChannel();
                int board = pinSRec.GetBoardSlot();
                int pin_index = pinSRec.GetPinIndex();
                SITE site = pinSRec.GetSite();
                rsrcNumToSiteIndexMap[pinSRec.GetTesterBusResourceItem().getRsrcNum()] = std::make_tuple(site, pin_index);

                // VERBOSE_TEXT(std::cout << " site: " << site << " pin_index: " << pin_index << " board: " << board << " channel: " << channel << " rsrc " << pinSRec.GetTesterBusResourceItem().getRsrcNum() << std::endl);
                unsigned key = (channel << 16) | board;
                MapToPrevValues::iterator it = mapToPrevValues.find(key);
                if (it != mapToPrevValues.end()) {
                    expFreqM1D[site][pin_index]      = std::get<0>(it->second);
                    expRegValue[site][pin_index]     = std::get<1>(it->second);
                    expCompVTypeM1D[site][pin_index] = std::get<2>(it->second);
                }
                else {
                    int index = cnt % numFreqs;
                    double freq(freqsForFV[index]);
                    // VERBOSE_TEXT(std::cout << "index: " << index << " freq: " << freq << " site: " << site << " pin_index: " << pin_index << " board: " << board << " channel: " << channel << std::endl);
                    VI_COMPENSATION_TYPE compType(VI_COMP_MIN_SETTLING_TIME);
                    unsigned regValue(0);
                    switch (index) {
                        case 0:
                            regValue = reg5k;
                            compType = VI_COMP_MIN_OVERSHOOT;
                            break;
                        case 1:
                            regValue = reg10k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 2:
                            regValue = reg20k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 3:
                            regValue = reg40k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 4:
                            regValue = reg80k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 5:
                            regValue = reg160k;
                            compType = VI_COMP_MIN_RISE_TIME;
                            break;
                        default:
                        break;
                    };
                    mapToPrevValues[key] = std::make_tuple(freq, regValue, compType);
                    expFreqM1D[site][pin_index]      = freq;
                    expRegValue[site][pin_index]     = regValue;
                    expCompVTypeM1D[site][pin_index] = compType;
                    ++cnt;
                }
            }

            double forceValV(2.0);
            VI.ForceV(pinsAB, forceValV);

            VI.SetBandwidth(pinsAB, expFreqM1D);
            FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expFreqM1D, actBandwidthM1D, PRECISION));

            VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
            VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

            FloatM1D actCLoadM1D = VI.GetCompensationVCload(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCLoadM1D, PRECISION));

            VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

            // No need to check slave pins in FV mode
            // StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
            // rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, rsrcNumToSiteIndexMap, expRegValue)); });

            // Set bandwidth to 5khz to not glitch when switching force type
            VI.SetBandwidth(pinsAB, freq5000);
        }

        subTestHeader("Test non-scalar values of frequency for Force Type FI");
        {
            // key = (channel << 16) | Board; tuple = <freq, regvalue, compVType>
            typedef std::map<unsigned, std::tuple<double, unsigned, VI_COMPENSATION_TYPE>> MapToPrevValues;
            MapToPrevValues mapToPrevValues;
            RsrcNumToSiteIndexMap rsrcNumToSiteIndexMap;

            // The compCLoad value should not change at all in this test.
            FloatM1D expCLoadM1D = VI.GetCompensationVCload(pinsAB);

            FloatM1D expFreqM1D(numPinsAB);
            VICompensationTypeM1D expCompVTypeM1D(numPinsAB);
            UnsignedM1D expRegValue(numPinsAB);
            std::vector<double> freqsForFI = { freq5000, freq10000, freq20000, freq40000, freq80000, freq160000, freq320000, freq640000 };
            int numFreqs(freqsForFI.size());
            utl_IPinML const pins(UTL_GetInternalPinML(pinsAB));
            int cnt(0);
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                int channel = pinSRec.GetBoardChannel();
                int board = pinSRec.GetBoardSlot();
                int pin_index = pinSRec.GetPinIndex();
                SITE site = pinSRec.GetSite();
                rsrcNumToSiteIndexMap[pinSRec.GetTesterBusResourceItem().getRsrcNum()] = std::make_tuple(site, pin_index);

                // VERBOSE_TEXT(std::cout << " site: " << site << " pin_index: " << pin_index << " board: " << board << " channel: " << channel << std::endl);
                unsigned key = (channel << 16) | board;
                MapToPrevValues::iterator it = mapToPrevValues.find(key);
                if (it != mapToPrevValues.end()) {
                    expFreqM1D[site][pin_index]      = std::get<0>(it->second);
                    expRegValue[site][pin_index]     = std::get<1>(it->second);
                    expCompVTypeM1D[site][pin_index] = std::get<2>(it->second);
                }
                else {
                    int index = cnt % numFreqs;
                    double freq(freqsForFI[index]);
                    // VERBOSE_TEXT(std::cout << "index: " << index << " freq: " << freq << " site: " << site << " pin_index: " << pin_index << " board: " << board << " channel: " << channel << std::endl);
                    VI_COMPENSATION_TYPE compType(VI_COMP_MIN_SETTLING_TIME);
                    unsigned regValue(0);
                    switch (index) {
                        case 0:
                            regValue = reg5k;
                            compType = VI_COMP_MIN_OVERSHOOT;
                            break;
                        case 1:
                            regValue = reg10k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 2:
                            regValue = reg20k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 3:
                            regValue = reg40k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 4:
                            regValue = reg80k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 5:
                            regValue = reg160k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 6:
                            regValue = reg320k;
                            compType = VI_COMP_MIN_SETTLING_TIME;
                            break;
                        case 7:
                            regValue = reg640k;
                            compType = VI_COMP_MIN_RISE_TIME;
                            break;
                        default:
                        break;
                    };
                    mapToPrevValues[key] = std::make_tuple(freq, regValue, compType);
                    expFreqM1D[site][pin_index]      = freq;
                    expRegValue[site][pin_index]     = regValue;
                    expCompVTypeM1D[site][pin_index] = compType;
                    ++cnt;
                }
            }

            double forceValI(20.0e-3);
            VI.ForceI(pinsAB, forceValI);

            VI.SetBandwidth(pinsAB, expFreqM1D);
            FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expFreqM1D, actBandwidthM1D, PRECISION));

            VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
            VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

            FloatM1D actCLoadM1D = VI.GetCompensationVCload(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCLoadM1D, PRECISION));

            VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

            StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
            rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, rsrcNumToSiteIndexMap, expRegValue)); });

            // Set bandwidth to 5khz to not glitch when switching force type
            VI.SetBandwidth(pinsAB, freq5000);
        }

        subTestHeader("Negative test switch Force Type FI to FV");
        {
            double forceValI(20.0e-3);
            VERBOSE(VI.ForceI(pinsA, forceValI));

            FloatM1D expFreqM1D(numPinsA, freq320000);
            VERBOSE(VI.SetBandwidth(pinsA, expFreqM1D));
            FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsA);
            VERBOSE_CHECK(checkClose(pinsA, expFreqM1D, actBandwidthM1D, PRECISION));

            double forceValV(2.0);
            NEGATIVE(VI.ForceV(pinsA, forceValV));
        }

        subTestHeader("Set to default frequency for Force Type FV");
        {
            // Set Bandwidth to 5khz to not glitch when switching force type
            VI.SetBandwidth(pinsAB, freq5000);

            double forceValV(2.0);
            VI.ForceV(pinsA, forceValV);

            // The compCLoad value should not change at all in this test.
            FloatM1D expCLoadM1D = VI.GetCompensationVCload(pinsAB);

            double bandwidthFreq(freq5000);
            FloatM1D bandwidthFreqM1D(numPinsA, bandwidthFreq);
            FloatM1D expBandwidthM1D(numPinsAB, bandwidthFreq);
            VICompensationTypeM1D expCompVTypeM1D(numPinsAB, VI_COMP_MIN_OVERSHOOT);
            unsigned expRegValue(reg5k);

            // pinsA and pinsB should have same values because they are MUX property.
            VI.SetBandwidth(pinsA, bandwidthFreqM1D);
            FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expBandwidthM1D, actBandwidthM1D, PRECISION));

            VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
            VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

            FloatM1D actCLoadM1D = VI.GetCompensationVCload(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCLoadM1D, PRECISION));

            VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

            StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
            rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue)); });
        }
    }

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_BANDWIDTHV
//------------------------------------------------------------------------------
// TEST BandwidthV APIs
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(BandwidthV)
{
    PrintTestName();

    // Valid bandwidth frequencies.
    static double const freq5000(5.0e3);
    static double const freq10000(10.0e3);
    static double const freq20000(20.0e3);
    static double const freq40000(40.0e3);
    static double const freq80000(80.0e3);
    static double const freq160000(160.0e3);
    static double const freq320000(320.0e3);  // FI mode only
    static double const freq640000(640.0e3);  // FI mode only

    static const unsigned reg5k     (0);
    static const unsigned reg10k    (1);
    static const unsigned reg20k    (2);
    static const unsigned reg40k    (3);
    static const unsigned reg80k    (4);
    static const unsigned reg160k   (5);
    static const unsigned reg320k   (6);
    static const unsigned reg640k   (7);

    struct BandwidthVTestStruct
    {
        bool isPortA;
        VI_FORCE_TYPE forceType;
        VI_COMPENSATION_TYPE compVType;
        double cload;
        double expBandwidthFreq;
        const unsigned expRegValue;

        BandwidthVTestStruct(bool isPortA, VI_FORCE_TYPE forceType, VI_COMPENSATION_TYPE compVType, double cload, double expBandwidthFreq, const unsigned expRegValue) :
            isPortA(isPortA), forceType(forceType), compVType(compVType), cload(cload), expBandwidthFreq(expBandwidthFreq), expRegValue(expRegValue) {}
    };

    std::vector<BandwidthVTestStruct> bandwidthVTestStruct = {
        // isPortA          forceType    compVType                   cload       expBandwidthFreq  expRegValue
        {  true,            VI_FORCE_V,  VI_COMP_MIN_OVERSHOOT,      5.0e-6,     freq5000,         reg5k },
        {  false,           VI_FORCE_V,  VI_COMP_MIN_SETTLING_TIME,  20.0e-6,    freq80000,        reg80k },
        {  true,            VI_FORCE_V,  VI_COMP_MIN_RISE_TIME,      50.0e-6,    freq160000,       reg160k },
        {  true,            VI_FORCE_V,  VI_COMP_MIN_OVERSHOOT,      5.0e-6,     freq5000,         reg5k },  // Program to 5khz before switching to ForceType to eliminate glitch.
        {  false,           VI_FORCE_I,  VI_COMP_MIN_OVERSHOOT,      5.0e-6,     freq5000,         reg5k },
        {  true,            VI_FORCE_I,  VI_COMP_MIN_SETTLING_TIME,  20.0e-6,    freq80000,        reg80k },
        {  false,           VI_FORCE_I,  VI_COMP_MIN_RISE_TIME,      50.0e-6,    freq640000,       reg640k },
        {  false,           VI_FORCE_I,  VI_COMP_MIN_OVERSHOOT,      5.0e-6,     freq5000,         reg5k },  // Program to 5khz before switching to ForceType to eliminate glitch.
    };

    // for each non-ganged, static ganged, dynamic ganged pin group
    {
        const PinML&         pinsAB   (pinMainAB);
        const PinML          pinsA    (pinMainA );
        const PinML          pinsB    (pinMainB );
        const int            numPinsAB(pinsAB.GetNumPins());

        for (auto test : bandwidthVTestStruct) {
            const PinML& testPins(test.isPortA ? pinsA : pinsB);
            VI_FORCE_TYPE forceType(test.forceType);
            VI_COMPENSATION_TYPE compVType(test.compVType);
            double cload(test.cload);
            double expBandwidthFreq(test.expBandwidthFreq);
            unsigned expRegValue(test.expRegValue);

            std::stringstream ss;
            ss << "pins " << testPins
            << " forceType " << (forceType == VI_FORCE_V ? "VI_FORCE_V" : "VI_FORCE_I")
            << " compVType " << compVType << " cload " << cload;
            subTestHeader(ss.str());

            if (forceType == VI_FORCE_V) {
                double forceValV(2.0);
                VI.ForceV(testPins, forceValV);
            }
            else {
                double forceValI(20e-3);
                VI.ForceI(testPins, forceValI);
            }

            VI.SetBandwidthV(testPins, compVType, cload);
            FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
            FloatM1D expBandwidthM1D(numPinsAB, expBandwidthFreq);
            VERBOSE_CHECK(checkClose(pinsAB, expBandwidthM1D, actBandwidthM1D, PRECISION));

            VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
            VICompensationTypeM1D expCompVTypeM1D(numPinsAB, compVType);
            VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

            FloatM1D actCloadM1D = VI.GetCompensationVCload(pinsAB);
            FloatM1D expCLoadM1D(numPinsAB, cload);
            VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCloadM1D, PRECISION));

            VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

            if (forceType == VI_FORCE_I) {
                StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
                rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue)); });
            }
        }

        subTestHeader("Test non-scalar values of VI_COMPENSATION_TYPE for Force Type FV");
        {
            // key = (channel << 16) | Board; tuple = <freq, regvalue, compVType, cload>
            typedef std::map<unsigned, std::tuple<double, unsigned, VI_COMPENSATION_TYPE, double>> MapToPrevValues;
            MapToPrevValues mapToPrevValues;
            RsrcNumToSiteIndexMap rsrcNumToSiteIndexMap;

            FloatM1D expFreqM1D(numPinsAB);
            FloatM1D expCLoadM1D(numPinsAB);
            VICompensationTypeM1D expCompVTypeM1D(numPinsAB);
            UnsignedM1D expRegValue(numPinsAB);
            std::vector<VI_COMPENSATION_TYPE> compVTypeForFV = { VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT, VI_COMP_MIN_RISE_TIME };
            int numCompVType(compVTypeForFV.size());
            utl_IPinML const iPins(UTL_GetInternalPinML(pinsAB));
            int cnt(0);
            for (utl_IPinMLIter pinIter = iPins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                int channel = pinSRec.GetBoardChannel();
                int board = pinSRec.GetBoardSlot();
                int pin_index = pinSRec.GetPinIndex();
                SITE site = pinSRec.GetSite();
                rsrcNumToSiteIndexMap[pinSRec.GetTesterBusResourceItem().getRsrcNum()] = std::make_tuple(site, pin_index);

                // VERBOSE_TEXT(std::cout << " site: " << site << " pin_index: " << pin_index << " board: " << board << " channel: " << channel << std::endl);
                unsigned key = (channel << 16) | board;
                MapToPrevValues::iterator it = mapToPrevValues.find(key);
                if (it != mapToPrevValues.end()) {
                    expFreqM1D[site][pin_index]      = std::get<0>(it->second);
                    expRegValue[site][pin_index]     = std::get<1>(it->second);
                    expCompVTypeM1D[site][pin_index] = std::get<2>(it->second);
                    expCLoadM1D[site][pin_index]     = std::get<3>(it->second);
                }
                else {
                    int index = cnt % numCompVType;
                    VI_COMPENSATION_TYPE compType(compVTypeForFV[index]);
                    // VERBOSE_TEXT(std::cout << "index: " << index << " compType: " << compType << " site: " << site << " pin_index: " << pin_index << " board: " << board << " channel: " << channel << std::endl);
                    unsigned regValue(0);
                    double freq(freq5000);
                    double cload(0.0);
                    switch (index) {
                        case 0:
                            regValue = reg80k;
                            freq     = freq80000;
                            cload    = 20e-6;
                            break;
                        case 1:
                            regValue = reg5k;
                            freq     = freq5000;
                            cload    = 60e-6;
                            break;
                        case 2:
                            regValue = reg160k;
                            freq     = freq160000;
                            cload     = 80e-6;
                            break;
                        default:
                        break;
                    };
                    mapToPrevValues[key] = std::make_tuple(freq, regValue, compType, cload);
                    expFreqM1D[site][pin_index]      = freq;
                    expRegValue[site][pin_index]     = regValue;
                    expCompVTypeM1D[site][pin_index] = compType;
                    expCLoadM1D[site][pin_index]     = cload;
                    ++cnt;
                }
            }

            double forceValV(2.0);
            VI.ForceV(pinsAB, forceValV);

            VI.SetBandwidthV(pinsAB, expCompVTypeM1D, expCLoadM1D);
            FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expFreqM1D, actBandwidthM1D, PRECISION));

            VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
            VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

            FloatM1D actCLoadM1D = VI.GetCompensationVCload(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCLoadM1D, PRECISION));

            VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

            // No need to check slave pins in FV mode
            // StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
            // rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, rsrcNumToSiteIndexMap, expRegValue)); });

            // Set bandwidth to 5khz to not glitch when switching force type
            VI_COMPENSATION_TYPE compVType(VI_COMP_MIN_OVERSHOOT);
            double cload(5.0e-6);
            VI.SetBandwidthV(pinsAB, compVType, cload);
        }

        subTestHeader("Test non-scalar values of VI_COMPENSATION_TYPE for Force Type FI");
        {
            // key = (channel << 16) | Board; tuple = <freq, regvalue, compVType, cload>
            typedef std::map<unsigned, std::tuple<double, unsigned, VI_COMPENSATION_TYPE, double>> MapToPrevValues;
            MapToPrevValues mapToPrevValues;
            RsrcNumToSiteIndexMap rsrcNumToSiteIndexMap;

            FloatM1D expFreqM1D(numPinsAB);
            FloatM1D expCLoadM1D(numPinsAB);
            VICompensationTypeM1D expCompVTypeM1D(numPinsAB);
            UnsignedM1D expRegValue(numPinsAB);
            std::vector<VI_COMPENSATION_TYPE> compVTypeForFV = { VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT, VI_COMP_MIN_RISE_TIME };
            int numCompVType(compVTypeForFV.size());
            utl_IPinML const iPins(UTL_GetInternalPinML(pinsAB));
            int cnt(0);
            for (utl_IPinMLIter pinIter = iPins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                int channel = pinSRec.GetBoardChannel();
                int board = pinSRec.GetBoardSlot();
                int pin_index = pinSRec.GetPinIndex();
                SITE site = pinSRec.GetSite();
                rsrcNumToSiteIndexMap[pinSRec.GetTesterBusResourceItem().getRsrcNum()] = std::make_tuple(site, pin_index);

                // VERBOSE_TEXT(std::cout << " site: " << site << " pin_index: " << pin_index << " board: " << board << " channel: " << channel << std::endl);
                unsigned key = (channel << 16) | board;
                MapToPrevValues::iterator it = mapToPrevValues.find(key);
                if (it != mapToPrevValues.end()) {
                    expFreqM1D[site][pin_index]      = std::get<0>(it->second);
                    expRegValue[site][pin_index]     = std::get<1>(it->second);
                    expCompVTypeM1D[site][pin_index] = std::get<2>(it->second);
                    expCLoadM1D[site][pin_index]     = std::get<3>(it->second);
                }
                else {
                    int index = cnt % numCompVType;
                    VI_COMPENSATION_TYPE compType(compVTypeForFV[index]);
                    // VERBOSE_TEXT(std::cout << "index: " << index << " compType: " << compType << " site: " << site << " pin_index: " << pin_index << " board: " << board << " channel: " << channel << std::endl);
                    unsigned regValue(0);
                    double freq(freq5000);
                    double cload(0.0);
                    switch (index) {
                        case 0:
                            regValue = reg80k;
                            freq     = freq80000;
                            cload    = 20e-6;
                            break;
                        case 1:
                            regValue = reg5k;
                            freq     = freq5000;
                            cload    = 60e-6;
                            break;
                        case 2:
                            regValue = reg640k;
                            freq     = freq640000;
                            cload     = 80e-6;
                            break;
                        default:
                        break;
                    };
                    mapToPrevValues[key] = std::make_tuple(freq, regValue, compType, cload);
                    expFreqM1D[site][pin_index]      = freq;
                    expRegValue[site][pin_index]     = regValue;
                    expCompVTypeM1D[site][pin_index] = compType;
                    expCLoadM1D[site][pin_index]     = cload;
                    ++cnt;
                }
            }

            double forceValI(20e-3);
            VI.ForceI(pinsAB, forceValI);

            VI.SetBandwidthV(pinsAB, expCompVTypeM1D, expCLoadM1D);
            FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expFreqM1D, actBandwidthM1D, PRECISION));

            VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
            VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

            FloatM1D actCLoadM1D = VI.GetCompensationVCload(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCLoadM1D, PRECISION));

            VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

            StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
            rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, rsrcNumToSiteIndexMap, expRegValue)); });

            // Set bandwidth to 5khz to not glitch when switching force type
            VI_COMPENSATION_TYPE compVType(VI_COMP_MIN_OVERSHOOT);
            double cload(5.0e-6);
            VI.SetBandwidthV(pinsAB, compVType, cload);
        }

        subTestHeader("Set to default frequency using SetBandwidthV for Force Type FV");
        {
            double forceValV(2.0);
            VI.ForceV(pinsA, forceValV);

            double bandwidthFreq(freq5000);
            double cload(30.0e-6);
            VI_COMPENSATION_TYPE compType(VI_COMP_MIN_OVERSHOOT);
            FloatM1D expBandwidthM1D(numPinsAB, bandwidthFreq);
            FloatM1D expCLoadM1D(numPinsAB, cload);
            VICompensationTypeM1D expCompVTypeM1D(numPinsAB, compType);
            unsigned expRegValue(reg5k);

            // pinsA and pinsB should have same values because they are MUX property.
            VI.SetBandwidthV(pinsA, compType, cload);
            FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expBandwidthM1D, actBandwidthM1D, PRECISION));

            VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
            VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

            FloatM1D actCLoadM1D = VI.GetCompensationVCload(pinsAB);
            VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCLoadM1D, PRECISION));

            VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

            // No need to check slave pins in FV mode
            // StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
            // rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue)); });
        }

        subTestHeader("Test SetDefaultBandwidth API");
        {
            double forceValV(2.0);
            VI.ForceV(pinsA, forceValV);

            {
                double bandwidthFreq(freq160000);
                double cload(30.0e-6);
                VI_COMPENSATION_TYPE compType(VI_COMP_MIN_RISE_TIME);
                FloatM1D expBandwidthM1D(numPinsAB, bandwidthFreq);
                FloatM1D expCLoadM1D(numPinsAB, cload);
                VICompensationTypeM1D expCompVTypeM1D(numPinsAB, compType);
                unsigned expRegValue(reg160k);

                // pinsA and pinsB should have same values because they are MUX property.
                VI.SetBandwidthV(pinsA, compType, cload);
                FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
                VERBOSE_CHECK(checkClose(pinsAB, expBandwidthM1D, actBandwidthM1D, PRECISION));

                VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
                VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

                FloatM1D actCLoadM1D = VI.GetCompensationVCload(pinsAB);
                VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCLoadM1D, PRECISION));

                VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

                // No need to check slave pins in FV mode
                // StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
                // rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue)); });
            }
            {
                double bandwidthFreq(freq5000);
                double cload(VI100_DEF_COMPENSATION_VCLOAD);
                VI_COMPENSATION_TYPE compType(VI_COMP_MIN_OVERSHOOT);
                FloatM1D expBandwidthM1D(numPinsAB, bandwidthFreq);
                FloatM1D expCLoadM1D(numPinsAB, cload);
                VICompensationTypeM1D expCompVTypeM1D(numPinsAB, compType);
                unsigned expRegValue(reg5k);

                // pinsA and pinsB should have same values because they are MUX property.
                VI.SetDefaultBandwidth(pinsA);
                FloatM1D actBandwidthM1D = VI.GetBandwidth(pinsAB);
                VERBOSE_CHECK(checkClose(pinsAB, expBandwidthM1D, actBandwidthM1D, PRECISION));

                VICompensationTypeM1D actCompVTypeM1D = VI.GetCompensationVType(pinsAB);
                VERBOSE_CHECK(checkEqual(pinsAB, expCompVTypeM1D, actCompVTypeM1D));

                FloatM1D actCLoadM1D = VI.GetCompensationVCload(pinsAB);
                VERBOSE_CHECK(checkClose(pinsAB, expCLoadM1D, actCLoadM1D, PRECISION));

                VERBOSE_CHECK(checkRegister(pinsAB, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue));

                // No need to check slave pins in FV mode
                // StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
                // rsrcStaticSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) { VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_BW, FCM_CSR_BW_OFFSET, expRegValue)); });
            }
            VERBOSE(VI.ForceV(pinsAB, VI100_DEF_FORCEV));
            VERBOSE(VI.SetRailsV(pinsAB, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        }
    }

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_FORCECLAMP
//------------------------------------------------------------------------------
// Test Force API and Clamp API interaction
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(ForceClamp)
{
    PrintTestName();

    std::stringstream ss;

    const double       IRange         (50e-6 * gangFactor    );
    const     uint32_t regMinHwClampV (ClampsV::GetVclHi(0.0));
    constexpr uint32_t regFIRNGI500NA (0);
    constexpr uint32_t regFIRNGI5UA   (1);
    constexpr uint32_t regFIRNGI50UA  (2);
    constexpr uint32_t regFVRNG2p5V   (1);
    constexpr uint32_t regFVRNG5V     (2);
    constexpr uint32_t regFIMODE      (0);
    const     double iRngExtendedFactor(1.1);

    struct ForceIClampVTestStruct
    {
        bool   isPortA;
        double setForceI;
        double setClampVmax;
        double setClampVmin;
        const uint32_t expRegFIRNG;
        const uint16_t expRegFIREF;  //2s-comp of (expForceI /LSB)
        const uint32_t expRegHI;
        const uint32_t expRegLO;

        ForceIClampVTestStruct(bool isPortA, double setForceI, double setClampVmax, double setClampVmin, const uint32_t expRegFIRNG, const uint16_t expRegFIREF, const uint32_t expRegHI, const uint32_t expRegLO) :
            isPortA(isPortA), setForceI(setForceI), setClampVmax(setClampVmax), setClampVmin(setClampVmin), expRegFIRNG(expRegFIRNG), expRegFIREF(expRegFIREF), expRegHI(expRegHI), expRegLO(expRegLO) {}
    };

    std::vector<ForceIClampVTestStruct> forceIClampVTestStructs = {
        //  isPortA        setForceI          setClampVmax   setClampVmin   expRegFIRNG                                           expRegFIREF                                     expRegHI                 expRegLO
        {    true,    500e-9 * gangFactor,         3,            -3,      regFIRNGI500NA,   ForceI::GetForceIREF(500e-9 * gangFactor, gangFactor, int(regFIRNGI500NA)),    ClampsV::GetVclHi(3),     ClampsV::GetVclLo(-3) },
        {   false,     50e-6 * gangFactor,       1.5,          -1.5,       regFIRNGI50UA,   ForceI::GetForceIREF( 50e-6 * gangFactor, gangFactor, int(regFIRNGI50UA) ),  ClampsV::GetVclHi(1.5),   ClampsV::GetVclLo(-1.5) },
        {    true,      5e-6 * gangFactor,       2.5,          -2.5,        regFIRNGI5UA,   ForceI::GetForceIREF(  5e-6 * gangFactor, gangFactor, int(regFIRNGI5UA)  ),  ClampsV::GetVclHi(2.5),   ClampsV::GetVclLo(-2.5) },
        {   false,    500e-9 * gangFactor,       1.0,          -1.0,      regFIRNGI500NA,   ForceI::GetForceIREF(500e-9 * gangFactor, gangFactor, int(regFIRNGI500NA)),  ClampsV::GetVclHi(1.0),   ClampsV::GetVclLo(-1.0) },
        {    true,      5e-6 * gangFactor,       2.5,          -0.5,        regFIRNGI5UA,   ForceI::GetForceIREF(  5e-6 * gangFactor, gangFactor, int(regFIRNGI5UA)  ),  ClampsV::GetVclHi(2.5),   ClampsV::GetVclLo(-0.5) },
        {   false,     50e-6 * gangFactor,       1.0,          -2.5,       regFIRNGI50UA,   ForceI::GetForceIREF( 50e-6 * gangFactor, gangFactor, int(regFIRNGI50UA) ),  ClampsV::GetVclHi(1.0),   ClampsV::GetVclLo(-2.5) },
        {    true,      5e-6 * gangFactor,       3.0,          -2.0,        regFIRNGI5UA,   ForceI::GetForceIREF(  5e-6 * gangFactor, gangFactor, int(regFIRNGI5UA)  ),  ClampsV::GetVclHi(3.0),   ClampsV::GetVclLo(-2.0) },
        {   false,    500e-9 * gangFactor,       2.5,          -3.0,      regFIRNGI500NA,   ForceI::GetForceIREF(500e-9 * gangFactor, gangFactor, int(regFIRNGI500NA)),  ClampsV::GetVclHi(2.5),   ClampsV::GetVclLo(-3.0) },
    };

    struct ForceVClampITestStruct
    {
        bool   isPortA;
        double setForceV;
        double setClampImax;
        double setClampImin;
        const uint32_t expRegFVRNG;
        const uint16_t expRegFVREF;  //2s-comp of (expForceV /LSB)
        const uint32_t expRegICLSRC;
        const uint32_t expRegICLSNK;

        ForceVClampITestStruct(bool isPortA, double setForceV, double setClampImax, double setClampImin, const uint32_t expRegFVRNG, const uint16_t expRegFVREF, const uint32_t expRegICLSRC, const uint32_t expRegICLSNK) :
            isPortA(isPortA), setForceV(setForceV), setClampImax(setClampImax), setClampImin(setClampImin), expRegFVRNG(expRegFVRNG), expRegFVREF(expRegFVREF), expRegICLSRC(expRegICLSRC), expRegICLSNK(expRegICLSNK) {}
    };

    std::vector<ForceVClampITestStruct> forceVClampITestStructs = {
        //  isPortA   setForceV           setClampImax                   setClampImin        expRegFVRNG                      expRegFVREF                                              expRegICLSRC                                                       expRegICLSNK
        {    true,       1.0,         5e-6 * gangFactor,           -5e-6 * gangFactor,    regFVRNG2p5V,   ForceV::GetForceVREF(1.0, int(regFVRNG2p5V)),    ClampsI::GetIclSrc(  5e-6 * gangFactor, IRange, gangFactor),    ClampsI::GetIclSnk(  -5e-6 * gangFactor, IRange, gangFactor) },
        {   false,       2.0,       500e-9 * gangFactor,         -500e-9 * gangFactor,    regFVRNG2p5V,   ForceV::GetForceVREF(2.0, int(regFVRNG2p5V)),    ClampsI::GetIclSrc(500e-9 * gangFactor, IRange, gangFactor),    ClampsI::GetIclSnk(-500e-9 * gangFactor, IRange, gangFactor) },
        {    true,       1.5,        50e-6 * gangFactor,          -50e-6 * gangFactor,    regFVRNG2p5V,   ForceV::GetForceVREF(1.5, int(regFVRNG2p5V)),    ClampsI::GetIclSrc( 50e-6 * gangFactor, IRange, gangFactor),    ClampsI::GetIclSnk( -50e-6 * gangFactor, IRange, gangFactor) },
        {   false,       0.5,         5e-6 * gangFactor,           -5e-6 * gangFactor,    regFVRNG2p5V,   ForceV::GetForceVREF(0.5, int(regFVRNG2p5V)),    ClampsI::GetIclSrc(  5e-6 * gangFactor, IRange, gangFactor),    ClampsI::GetIclSnk(  -5e-6 * gangFactor, IRange, gangFactor) },
        {    true,       1.5,        50e-6 * gangFactor,         -500e-9 * gangFactor,    regFVRNG2p5V,   ForceV::GetForceVREF(1.5, int(regFVRNG2p5V)),    ClampsI::GetIclSrc( 50e-6 * gangFactor, IRange, gangFactor),    ClampsI::GetIclSnk(-500e-9 * gangFactor, IRange, gangFactor) },
        {   false,       2.0,       500e-9 * gangFactor,          -50e-6 * gangFactor,    regFVRNG2p5V,   ForceV::GetForceVREF(2.0, int(regFVRNG2p5V)),    ClampsI::GetIclSrc(500e-9 * gangFactor, IRange, gangFactor),    ClampsI::GetIclSnk( -50e-6 * gangFactor, IRange, gangFactor) },
        {    true,       1.0,        50e-6 * gangFactor,           -5e-6 * gangFactor,    regFVRNG2p5V,   ForceV::GetForceVREF(1.0, int(regFVRNG2p5V)),    ClampsI::GetIclSrc( 50e-6 * gangFactor, IRange, gangFactor),    ClampsI::GetIclSnk(  -5e-6 * gangFactor, IRange, gangFactor) },
        {   false,       0.5,         5e-6 * gangFactor,          -50e-6 * gangFactor,    regFVRNG2p5V,   ForceV::GetForceVREF(0.5, int(regFVRNG2p5V)),    ClampsI::GetIclSrc(  5e-6 * gangFactor, IRange, gangFactor),    ClampsI::GetIclSnk( -50e-6 * gangFactor, IRange, gangFactor) },
    };

    struct MVRangeClampVTestStruct
    {
        const double setMeasureVRange;
        const double setClampVmax;
        const double setClampVmin;
    };

    struct MIRangeClampITestStruct
    {
        const double setMeasureIRange;
        const double setClampImax;
        const double setClampImin;
    };

    const std::vector<MVRangeClampVTestStruct> mVRangeClampVTests = {
        {  1.25,  1.25 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {  1.25,                                                  0,  -1.25 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {   2.5,   2.5 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {   2.5,                                                  0,   -2.5 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {   5.0,   5.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {   5.0,                                                  0,   -5.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {  10.0,  10.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {  10.0,                                                  0,  -10.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {  25.0,  25.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {  25.0,                                                  0,  -25.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {  50.0,  50.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
    };

    VERBOSE(VI.SetConfig(pinGangableAB, VI_CONFIG_CONTINUOUS, GetGangCurrent(VI100_MAX_CONFIG_I), VI100_MAX_CONFIG_V));

    // for each non-ganged, static ganged, dynamic ganged pin group
    {
        const PinML&  pins        (pinMainAB                          );
        const PinML&  pinsA       (pinMainA                           );
        const PinML&  pinsB       (pinMainB                           );
        const int     numPins     (pins.GetNumPins()                  );
        const int     numPinsA    (pinsA.GetNumPins()                 );
        const int     numPinsB    (pinsB.GetNumPins()                 );
        const double& defClampVmax(VI100_DEF_CLAMPV_MAX               );
        const double& defClampVmin(VI100_DEF_CLAMPV_MIN               );
        const double& maxClampVmax(VI100_MAX_CLAMPV_MAX               );
        const double& minClampVmin(VI100_MIN_CLAMPV_MIN               );
        const double& defFIRNG    (VI100_DEF_FORCE_IRANGE * gangFactor);
        const double& defClampImax(VI100_DEF_CLAMPI_MAX * gangFactor  );
        const double& defClampImin(VI100_DEF_CLAMPI_MIN * gangFactor  );
        const double& maxClampImax(VI100_MAX_CLAMPI_MAX * gangFactor  );
        const double& minClampImin(VI100_MIN_CLAMPI_MIN * gangFactor  );
        const GangedSlaveResource rsrcSlave(pins, gangFactor);

        // Check the VI.SetClampsV() and VI.SetRailsV() in FV Type
        subTestHeader("Check the VI.SetClampsV() and VI.SetRailsV() in FV Type");
        VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetClampsV(pinsA, Higher(VI100_DEF_RAIL_VMAX), Lower(VI100_DEF_RAIL_VMIN)));
        VERBOSE_CHECK(checkClose(pins, Higher(VI100_DEF_RAIL_VMAX), VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, Lower(VI100_DEF_RAIL_VMIN),  VI.GetClampVmin(pins), PRECISION));

        // Check the behavior of VI.SetClampsV() in FV & FI Type
        subTestHeader("Check the behavior of VI.SetClampsV() in FV & FI Type");
        UnsignedM1D preHwClampVmax(regRead(pins, VCL_REF, VCL_REF_HI, VCL_REF_HI_OFFSET));
        UnsignedM1D preHwClampVmin(regRead(pins, VCL_REF, VCL_REF_LO, VCL_REF_LO_OFFSET));
        VERBOSE(VI.SetClampsV(pinsA, 0, 0));
        const double railVmax(VI.GetRailVmax(pinsA)[SITE_1][0]);
        const double railVmin(VI.GetRailVmin(pinsA)[SITE_1][0]);
        VERBOSE_CHECK(checkClose(pins,  0, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins,  0, VI.GetClampVmin(pins), PRECISION));
        VERBOSE_CHECK(checkRegister(pinsA, VCL_REF_REG_NAME, VCL_REF, {
            { VCL_REF_HI, VCL_REF_HI_OFFSET, preHwClampVmax },
            { VCL_REF_LO, VCL_REF_LO_OFFSET, preHwClampVmin }
        }));
        rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(0, railVmax) },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(0, railVmin) }
            }));
        });

        VERBOSE(VI.ForceI(pins, VI100_DEF_FORCEI));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins,  0, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins,  0, VI.GetClampVmin(pins), PRECISION));
        VERBOSE_CHECK(checkRegister(pinsA, VCL_REF_REG_NAME, VCL_REF, {
            { VCL_REF_HI, VCL_REF_HI_OFFSET, regMinHwClampV },
            { VCL_REF_LO, VCL_REF_LO_OFFSET, regMinHwClampV }
        }));
        rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
            VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, regMinHwClampV },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, regMinHwClampV }
            }));
        });

        // Check the interaction of VI.ForceI() and VI.SetClampsV()
        subTestHeader("Check the interaction of VI.ForceI() and VI.SetClampsV()");
        for (ForceIClampVTestStruct forceIclampVTest: forceIClampVTestStructs) {
            const PinML& testPins(forceIclampVTest.isPortA ? pinsA : pinsB);

            ss.str(""); ss.clear();
            ss << "pins: " << testPins
               << ", setForceI: "    << forceIclampVTest.setForceI
               << ", setClampVMax: " << forceIclampVTest.setClampVmax
               << ", setClampVMin: " << forceIclampVTest.setClampVmin;
            subTestHeader(ss.str());

            VERBOSE(VI.ForceI(testPins, forceIclampVTest.setForceI));
            VERBOSE(VI.SetClampsV(testPins, forceIclampVTest.setClampVmax, forceIclampVTest.setClampVmin));
            VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_IRNG,   FCM_CSR_IRNG_OFFSET,   forceIclampVTest.expRegFIRNG));
            VERBOSE_CHECK(checkRegister(testPins, FI_REF_REG_NAME,  FI_REF,  FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET, forceIclampVTest.expRegFIREF));
            VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, forceIclampVTest.expRegHI },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, forceIclampVTest.expRegLO }
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMODE));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, forceIclampVTest.expRegHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, forceIclampVTest.expRegLO }
                }));
            });
        }

        // =========
        // Check the VI.SetClampsI() and VI.SetMeasureIRange() and VI.ForceI() in FI Type
        subTestHeader("Check the VI.SetClampsI() and VI.SetMeasureIRange() and VI.ForceI() in FI Type");
        double forceIVal = GetGangCurrent(5.0e-6);
        double clampImax =  50.0e-6;
        double clampImin = -50.0e-6;
        VERBOSE(VI.ForceI(pinsA, forceIVal, forceIVal));
        VERBOSE(VI.SetClampsI(pinsA, clampImax, clampImin));
        VERBOSE_CHECK(checkClose(pins, PromoteToHardwareFCMIRange(forceIVal, gangFactor), VI.GetForceIRange(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, clampImax,                                         VI.GetClampImax(pins),   PRECISION));
        VERBOSE_CHECK(checkClose(pins, clampImin,                                         VI.GetClampImin(pins),   PRECISION));

        forceIVal = GetGangCurrent(500.0e-9);
        clampImax =  5.0e-6;
        clampImin = -5.0e-6;
        VERBOSE(VI.SetClampsI(pinsA, clampImax, clampImin));
        VERBOSE(VI.ForceI(pinsA, forceIVal, forceIVal));
        VERBOSE_CHECK(checkClose(pins, clampImax,                                         VI.GetClampImax(pins),   PRECISION));
        VERBOSE_CHECK(checkClose(pins, clampImin,                                         VI.GetClampImin(pins),   PRECISION));
        VERBOSE_CHECK(checkClose(pins, PromoteToHardwareFCMIRange(forceIVal, gangFactor), VI.GetForceIRange(pins), PRECISION));
        VERBOSE_CHECK(checkRegister(pinsA, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_IRNG, FCM_CSR_IRNG_OFFSET, regFIRNGI500NA));

        // Check the behavior of VI.SetClampsI() in FV & FI Type
        subTestHeader("Check the behavior of VI.SetClampsI() in FV & FI Type");
        UnsignedM1D preHwClampImax(regRead(pins, ICL_REF, ICL_REF_SRC, ICL_REF_SRC_OFFSET));
        UnsignedM1D preHwClampImin(regRead(pins, ICL_REF, ICL_REF_SNK, ICL_REF_SNK_OFFSET));
        VERBOSE(VI.SetClampsI(pinsA, 0, 0));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetClampImax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetClampImin(pins), PRECISION));
        VERBOSE_CHECK(checkRegister(pinsA, ICL_REF_REG_NAME, ICL_REF, {
            { ICL_REF_SRC, ICL_REF_SRC_OFFSET, preHwClampImax },
            { ICL_REF_SNK, ICL_REF_SNK_OFFSET, preHwClampImin }
        }));

        VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV));
        VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetClampImax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetClampImin(pins), PRECISION));
        VERBOSE_CHECK(checkRegister(pinsA, ICL_REF_REG_NAME, ICL_REF, {
            { ICL_REF_SRC, ICL_REF_SRC_OFFSET, ClampsI::GetIclSrc(0, forceIVal, gangFactor) },
            { ICL_REF_SNK, ICL_REF_SNK_OFFSET, ClampsI::GetIclSnk(0, forceIVal, gangFactor) }
        }));

        // Check the interaction of VI.ForceV() and VI.SetClampsI()
        subTestHeader("Check the interaction of VI.ForceV() and VI.SetClampsI()");
        VERBOSE(VI.SetMeasureIRange(pins, IRange));
        for (ForceVClampITestStruct forceVclampITest: forceVClampITestStructs) {
            const PinML& testPins(forceVclampITest.isPortA ? pinsA : pinsB);

            ss.str(""); ss.clear();
            ss << "pins: " << testPins
               << ", setForceV: "    << forceVclampITest.setForceV
               << ", setClampIMax: " << forceVclampITest.setClampImax
               << ", setClampIMin: " << forceVclampITest.setClampImin
               << ", setIRnage: "    << IRange;
            subTestHeader(ss.str());

            VERBOSE(VI.ForceV(testPins, forceVclampITest.setForceV));
            VERBOSE(VI.SetClampsI(testPins, forceVclampITest.setClampImax, forceVclampITest.setClampImin));
            VERBOSE_CHECK(checkEqual(testPins, VI_FORCE_V, VI.GetForceType(testPins)));
            VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_RNG, FCM_CSR_FV_RNG_OFFSET, forceVclampITest.expRegFVRNG));
            VERBOSE_CHECK(checkRegister(testPins, FV_REF_REG_NAME,  FV_REF,  FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, forceVclampITest.expRegFVREF));
            VERBOSE_CHECK(checkRegister(testPins, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, forceVclampITest.expRegICLSRC },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, forceVclampITest.expRegICLSNK }
            }));
        }

        // Negative test for the validation that VClamps should be within the MeasureVRange
        subTestHeader("Negative test for the validation that VClamps should be within the MeasureVRange");
        bool usingPortA(true);
        for (const MVRangeClampVTestStruct& testCase: mVRangeClampVTests) {
            // using port A and port B alternately
            const PinML& testPins(usingPortA ? pinsA : pinsB);
            usingPortA = !usingPortA;

            // 1. Set VClamps and MeasureVRange in FV mode first and then change to FI mode
            VERBOSE (VI.ForceV          (testPins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
            VERBOSE (VI.SetClampsV      (testPins, testCase.setClampVmax, testCase.setClampVmin));
            VERBOSE (VI.SetMeasureVRange(testPins, testCase.setMeasureVRange));
            NEGATIVE(VI.ForceI          (testPins, VI100_DEF_FORCEI, defFIRNG));

            // FI mode
            VERBOSE (VI.SetMeasureVRange(testPins, VI100_MAX_MEASURE_VRANGE));
            VERBOSE (VI.SetClampsV      (testPins, VI100_MIN_CLAMPV_MAX, VI100_MAX_CLAMPV_MIN));
            VERBOSE (VI.ForceI          (testPins, VI100_DEF_FORCEI, defFIRNG));

            // 2. Set MeasureVRange first and then VClamps
            VERBOSE (VI.SetMeasureVRange(testPins, testCase.setMeasureVRange));
            NEGATIVE(VI.SetClampsV      (testPins, testCase.setClampVmax, testCase.setClampVmin));

            // 3. Set VClamps first and then MeasureVRange
            VERBOSE (VI.SetMeasureVRange(testPins, VI100_MAX_MEASURE_VRANGE));
            VERBOSE (VI.SetClampsV      (testPins, testCase.setClampVmax, testCase.setClampVmin));
            NEGATIVE(VI.SetMeasureVRange(testPins, testCase.setMeasureVRange));

            // Restore to FV mode and default rails
            VERBOSE(VI.ForceV(testPins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
            VERBOSE(VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetClampsV(testPins, defClampVmax, defClampVmin));
            VERBOSE(VI.SetRailsV(testPins, VI100_DEF_RAIL_VMAX,  VI100_DEF_RAIL_VMIN)); // set rails back to defaults
            VERBOSE(VI.EnableAutomaticRails(testPins));
        }

        // Negative test for the validation that IClamps should be within the MeasureIRange
        subTestHeader("Negative test for the validation that IClamps should be within the MeasureIRange");
        const std::vector<MIRangeClampITestStruct> mIRangeClampITests = {
            {                       500e-9 * gangFactor,                      500e-9 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                     0 },
            {                       500e-9 * gangFactor,                                                    0,                      -500e-9 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {    5e-6 * iRngExtendedFactor * gangFactor,   5e-6 * iRngExtendedFactor * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                     0 },
            {    5e-6 * iRngExtendedFactor * gangFactor,                                                    0,   -5e-6 * iRngExtendedFactor * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {                        50e-6 * gangFactor,                       50e-6 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                     0 },
            {                        50e-6 * gangFactor,                                                    0,                       -50e-6 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {                       500e-6 * gangFactor,                      500e-6 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                     0 },
            {                       500e-6 * gangFactor,                                                    0,                      -500e-6 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {                         5e-3 * gangFactor,                        5e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                     0 },
            {                         5e-3 * gangFactor,                                                    0,                        -5e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {                        50e-3 * gangFactor,                       50e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                     0 },
            {                        50e-3 * gangFactor,                                                    0,                       -50e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
        };
        usingPortA = true;
        for (const MIRangeClampITestStruct& testCase: mIRangeClampITests) {
            // using port A and port B alternately
            const PinML& testPins(usingPortA ? pinsA : pinsB);
            usingPortA = !usingPortA;

            // FV mode
            VERBOSE (VI.SetMeasureIRange(testPins, VI100_MAX_MEASURE_IRANGE));
            VERBOSE (VI.SetClampsI      (testPins, VI100_MIN_CLAMPI_MAX, VI100_MAX_CLAMPI_MIN));
            VERBOSE (VI.ForceV          (testPins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));

            // Set MeasureIRange first and then IClamps
            VERBOSE (VI.SetMeasureIRange(testPins, testCase.setMeasureIRange));
            NEGATIVE(VI.SetClampsI      (testPins, testCase.setClampImax, testCase.setClampImin));

            // Set IClamps first and then MeasureIRange
            VERBOSE (VI.SetMeasureIRange(testPins, VI100_MAX_MEASURE_IRANGE));
            VERBOSE (VI.SetClampsI      (testPins, testCase.setClampImax, testCase.setClampImin));
            NEGATIVE(VI.SetMeasureIRange(testPins, testCase.setMeasureIRange));
        }

        // Set default value
        subTestHeader("Restore Defaults");
        // Set to default ForceI & IRange
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI, defFIRNG));

        // Set to default ClampV
        VERBOSE(VI.SetClampsV(pinsA, defClampVmax, defClampVmin));

        // Set back to FV mode
        VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));

        // Set to default ClampI
        VERBOSE(VI.SetClampsI(pins, defClampImax, defClampImin));

        // Set to default Rail
        VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pinsA));
    }

    VI.SetConfigIndependent(pinGangableAB);
#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_FORCE
//------------------------------------------------------------------------------
// Test Force API's
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(Force)
{
    PrintTestName();
    std::stringstream ss;
    constexpr uint32_t regMVRNG100V (6);

    struct ForceVTestStruct
    {
        const PinML         pins;
        const VI_FORCE_TYPE forceType;
        const double        preMeasureIRNG;
        const double        forceV;
        const double        forceVRNG;
        const double        expForceVRNG;
        const double        measureIRNG;
        const bool          symmetricClamp;
        const double        IclampVal1;
        const double        IclampVal2;
        const uint32_t      regFVMode;
        const uint32_t      regFVRNG;
        const uint32_t      regFVREF;
        const uint32_t      regIRNG;
        const uint32_t      regICLSRC;
        const uint32_t      regICLSNK;
        const bool          reportExtValidation;

        ForceVTestStruct(PinML pins, VI_FORCE_TYPE forceType, double preMeasureIRNG, double forceV, double forceVRNG, double expForceVRNG, double measureIRNG, bool symmetricClamp, double IclampVal1, double IclampVal2,  uint32_t regFVMode, uint32_t regFVRNG, uint32_t regIRNG, uint32_t regICLSRC, uint32_t regICLSNK, bool reportExtValidation) :
            pins(pins), forceType(forceType), preMeasureIRNG(preMeasureIRNG), forceV(forceV), forceVRNG(forceVRNG), expForceVRNG(expForceVRNG), measureIRNG(measureIRNG), symmetricClamp(symmetricClamp), IclampVal1(IclampVal1), IclampVal2(IclampVal2), regFVMode(regFVMode), regFVREF(ForceV::GetForceVREF(forceV, int(regFVRNG))), regFVRNG(regFVRNG), regIRNG(regIRNG), regICLSRC(regICLSRC), regICLSNK(regICLSNK), reportExtValidation(reportExtValidation) {}
    };

    struct ForceITestStruct
    {
        const PinML         pins;
        const VI_FORCE_TYPE forceType;
        const double        forceI;
        const double        forceIRNG;
        const double        expForceIRNG;
        const bool          symmetricClamp;
        const double        VclampVal1;
        const double        VclampVal2;
        const double        gangFactor;
        const uint32_t      regFVMode;
        const uint32_t      regIRNG;
        const uint32_t      regFIREF;
        const uint32_t      regVCLHI;
        const uint32_t      regVCLLO;

        ForceITestStruct(PinML pins, VI_FORCE_TYPE forceType, double forceI, double forceIRNG, double expForceIRNG, bool symmetricClamp, double VclampVal1, double VclampVal2, double gangFactor, uint32_t regFVMode, uint32_t regIRNG, uint32_t regVCLHI, uint32_t regVCLLO) :
            pins(pins), forceType(forceType), forceI(forceI), forceIRNG(forceIRNG), expForceIRNG(expForceIRNG), symmetricClamp(symmetricClamp), VclampVal1(VclampVal1), VclampVal2(VclampVal2), gangFactor(gangFactor), regFVMode(regFVMode), regFIREF(ForceI::GetForceIREF(forceI, gangFactor, int(regIRNG))), regIRNG(regIRNG), regVCLHI(regVCLHI), regVCLLO(regVCLLO) {}
    };

    struct ForceIWithMeasureTestStruct
    {
        const ForceITestStruct test;
        const double   measureVRNG;
        const uint32_t regMVRNG;

        ForceIWithMeasureTestStruct(ForceITestStruct test, double measureVRNG, uint32_t regMVRNG) :
            test(test), measureVRNG(measureVRNG), regMVRNG(regMVRNG) {}
    };

    struct MVRangeClampVTestStruct
    {
        const double setMeasureVRange;
        const double setClampVmax;
        const double setClampVmin;
    };

    struct MIRangeClampITestStruct
    {
        const double setMeasureIRange;
        const double setClampImax;
        const double setClampImin;
    };

    const std::vector<MVRangeClampVTestStruct> mVRangeClampVTests = {
        {  1.25,  1.25 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {  1.25,                                                  0,  -1.25 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {   2.5,   2.5 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {   2.5,                                                  0,   -2.5 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {   5.0,   5.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {   5.0,                                                  0,   -5.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {  10.0,  10.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {  10.0,                                                  0,  -10.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {  25.0,  25.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
        {  25.0,                                                  0,  -25.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB },
        {  50.0,  50.0 + LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB,                                                   0 },
    };

    const double iRngExtendedFactor(1.1);
    VERBOSE(VI.SetConfig(pinGangableAB, VI_CONFIG_CONTINUOUS, GetGangCurrent(VI100_MAX_CONFIG_I), VI100_MAX_CONFIG_V));

    unsigned pinTestIndex(0);

    // for each non-ganged, static ganged, dynamic ganged pin group
    {
        const PinML&  pins        (pinMainAB                        );
        const PinML&  pinsA       (pinMainA                         );
        const PinML&  pinsB       (pinMainB                         );
        const int     numPins     (pins.GetNumPins()                );
        const int     numPinsA    (pinsA.GetNumPins()               );
        const int     numPinsB    (pinsB.GetNumPins()               );
        const double& forceVMax   (VI100_MAX_FORCEV                 );
        const double& forceVMin   (VI100_MIN_FORCEV                 );
        const double  forceIMax   (VI100_MAX_FORCEI * gangFactor    );
        const double  forceIMin   (VI100_MIN_FORCEI * gangFactor    );
        const double& defClampVmax(VI100_DEF_CLAMPV_MAX             );
        const double& defClampVmin(VI100_DEF_CLAMPV_MIN             );
        const double& maxClampVmax(VI100_MAX_CLAMPV_MAX             );
        const double& minClampVmin(VI100_MIN_CLAMPV_MIN             );
        const double  defClampImax(VI100_DEF_CLAMPI_MAX * gangFactor);
        const double  defClampImin(VI100_DEF_CLAMPI_MIN * gangFactor);
        const double  maxClampImax(VI100_MAX_CLAMPI_MAX * gangFactor);
        const double  minClampImin(VI100_MIN_CLAMPI_MIN * gangFactor);
        const StaticGangedSlaveResource rsrcSlave(pinsA, gangFactor);

        std::vector<ForceVTestStruct> forceVTestStructs = {
            //pins    forceType            preMeasureIRNG forceV            forceRNG    expForceRNG               measureIRNG symmetric                                             IClampVal1                         IClampVal2 FVMode  FVRNG IRNG ICLSRC ICLSNK
            { pinsA, VI_FORCE_V, HW_IRANGE[0]*gangFactor,   1.5, Lower(HW_VRANGE[1]), HW_VRANGE[1], HW_IRANGE[0]*gangFactor,    true,                                                     0,                                0,    1,      1,   0, ClampsI::GetIclSrc(                                                  0.0, HW_IRANGE[0]*gangFactor, gangFactor), ClampsI::GetIclSnk(                             0.0, HW_IRANGE[0]*gangFactor, gangFactor),  true},
            { pinsB, VI_FORCE_V, HW_IRANGE[4]*gangFactor,   1.5, Lower(HW_VRANGE[1]), HW_VRANGE[1], HW_IRANGE[4]*gangFactor,    true,                              HW_IRANGE[4]*gangFactor,        -HW_IRANGE[4]*gangFactor,    1,      1,   4, ClampsI::GetIclSrc(                             HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor), ClampsI::GetIclSnk(       -HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor), false},
            { pinsA, VI_FORCE_V, HW_IRANGE[1]*gangFactor,   1.5, Lower(HW_VRANGE[1]), HW_VRANGE[1], HW_IRANGE[1]*gangFactor,   false,                  Lower(0.04*HW_IRANGE[1]*gangFactor), 0.04*(-HW_IRANGE[1])*gangFactor,    1,      1,   1, ClampsI::GetIclSrc(                 Lower(0.04*HW_IRANGE[1]*gangFactor), HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSnk(0.04*(-HW_IRANGE[1])*gangFactor, HW_IRANGE[1]*gangFactor, gangFactor),  true},
            { pinsB, VI_FORCE_V, HW_IRANGE[2]*gangFactor,   1.5, Lower(HW_VRANGE[1]), HW_VRANGE[1], HW_IRANGE[2]*gangFactor,   false,                              HW_IRANGE[2]*gangFactor,        -HW_IRANGE[2]*gangFactor,    1,      1,   2, ClampsI::GetIclSrc(                             HW_IRANGE[2]*gangFactor, HW_IRANGE[2]*gangFactor, gangFactor), ClampsI::GetIclSnk(       -HW_IRANGE[2]*gangFactor, HW_IRANGE[2]*gangFactor, gangFactor), false},
            { pinsA, VI_FORCE_V, HW_IRANGE[0]*gangFactor,   1.5, Lower(HW_VRANGE[1]), HW_VRANGE[1], HW_IRANGE[2]*gangFactor,   false, Higher(iRngExtendedFactor*(HW_IRANGE[1]))*gangFactor,        -HW_IRANGE[0]*gangFactor,    1,      1,   2, ClampsI::GetIclSrc(Higher(iRngExtendedFactor*(HW_IRANGE[1]))*gangFactor, HW_IRANGE[2]*gangFactor, gangFactor), ClampsI::GetIclSnk(       -HW_IRANGE[0]*gangFactor, HW_IRANGE[2]*gangFactor, gangFactor), false},
       };

        subTestHeader("Test scalar values for VI.Force() with force type VI_FORCE_V");
        {
            RestoreExtendedValidation restoreExtendedValidation;
            setExtendedValidation(pinTestIndex < 1);

            for (const auto& forceVTest : forceVTestStructs) {
                ss.str(""); ss.clear();
                ss << "pins " << forceVTest.pins
                    << " preMeasureIRNG " << forceVTest.preMeasureIRNG
                    << " forceV " << forceVTest.forceV
                    << " forceVRNG " << forceVTest.forceVRNG;
                if (forceVTest.symmetricClamp) {
                    ss << " IclampValue " << forceVTest.IclampVal1;
                } else {
                    ss << " IclampMax " << forceVTest.IclampVal1
                        << " IclampMin " << forceVTest.IclampVal2;
                }
                subTestHeader(ss.str());

                if (VI.GetMeasureIRange(forceVTest.pins) > forceVTest.preMeasureIRNG) {
                    if (pinTestIndex < 1)
                        NEGATIVE(VI.SetClampsI(forceVTest.pins, forceVTest.preMeasureIRNG)); // To avoid the clampsI violate Measure IRange but it will be report extended validation.
                    else
                        VERBOSE(VI.SetClampsI(forceVTest.pins, forceVTest.preMeasureIRNG));
                }
                VERBOSE(VI.SetMeasureIRange(forceVTest.pins, forceVTest.preMeasureIRNG));
                VERBOSE_CHECK(checkClose(pins, forceVTest.preMeasureIRNG, VI.GetMeasureIRange(pins), PRECISION));

                if (forceVTest.symmetricClamp) {
                    if (pinTestIndex < 1 && forceVTest.reportExtValidation) {
                        NEGATIVE(VI.Force(forceVTest.pins, forceVTest.forceType, forceVTest.forceV, forceVTest.forceVRNG, forceVTest.IclampVal1));
                    } else {
                        VERBOSE(VI.Force(forceVTest.pins, forceVTest.forceType, forceVTest.forceV, forceVTest.forceVRNG, forceVTest.IclampVal1));
                    }
                } else {
                    if (pinTestIndex < 1 && forceVTest.reportExtValidation) {
                        NEGATIVE(VI.Force(forceVTest.pins, forceVTest.forceType, forceVTest.forceV, forceVTest.forceVRNG, forceVTest.IclampVal1, forceVTest.IclampVal2));
                    } else {
                        VERBOSE(VI.Force(forceVTest.pins, forceVTest.forceType, forceVTest.forceV, forceVTest.forceVRNG, forceVTest.IclampVal1, forceVTest.IclampVal2));
                    }
                }
                const double railVmax(VI.GetRailVmax(forceVTest.pins)[SITE_1][0]);
                const double railVmin(VI.GetRailVmin(forceVTest.pins)[SITE_1][0]);

                VERBOSE_CHECK(checkEqual(pins, forceVTest.forceType,    VI.GetForceType(pins)));
                VERBOSE_CHECK(checkClose(pins, forceVTest.forceV,       VI.GetForceV(pins),        PRECISION));
                VERBOSE_CHECK(checkClose(pins, forceVTest.expForceVRNG, VI.GetForceVRange(pins),   PRECISION));
                VERBOSE_CHECK(checkClose(pins, forceVTest.expForceVRNG, VI.GetMeasureVRange(pins), PRECISION));
                VERBOSE_CHECK(checkClose(pins, forceVTest.measureIRNG,  VI.GetMeasureIRange(pins), PRECISION));
                VERBOSE_CHECK(checkClose(pins, forceVTest.IclampVal1,   VI.GetClampImax(pins),     PRECISION));
                VERBOSE_CHECK(checkClose(pins, forceVTest.IclampVal2,   VI.GetClampImin(pins),     PRECISION));
                VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                    { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, forceVTest.regFVMode},
                    { FCM_CSR_FV_RNG ,  FCM_CSR_FV_RNG_OFFSET , forceVTest.regFVRNG },
                    { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , forceVTest.regFVRNG },
                    { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , forceVTest.regIRNG  },
                }));
                VERBOSE_CHECK(checkRegister(pins, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, forceVTest.regFVREF));
                VERBOSE_CHECK(checkRegister(pins, ICL_REF_REG_NAME, ICL_REF, {
                    { ICL_REF_SRC, ICL_REF_SRC_OFFSET, forceVTest.regICLSRC },
                    { ICL_REF_SNK, ICL_REF_SNK_OFFSET, forceVTest.regICLSNK }
                }));
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(forceVTest.forceV, railVmax) },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(forceVTest.forceV, railVmin) }
                    }));
                });
            }
        }

        subTestHeader("Test scalar values for VI.Force() with force type VI_FORCE_V and measure IRange");

        std::vector<ForceVTestStruct> forceVWithMeasureTestStructs = {
            // pins    forceType           preMeasureIRNG forceV            forceRNG    expForceRNG measureIRNG              symmetric                        IClampVal1                        IClampVal2  FVMode FVRNGIRNG ICLSRC ICLSNK
            {pinsA, VI_FORCE_V, HW_IRANGE[0]*gangFactor,   1.5, Lower(HW_VRANGE[1]), HW_VRANGE[1], HW_IRANGE[1]*gangFactor,    false, Lower(HW_IRANGE[1]*gangFactor), Higher(-HW_IRANGE[1]*gangFactor), 1,      1,   1, ClampsI::GetIclSrc(Lower(HW_IRANGE[1]*gangFactor), HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSnk(Higher(-HW_IRANGE[1]*gangFactor), HW_IRANGE[1]*gangFactor, gangFactor), false},
            {pinsA, VI_FORCE_V, HW_IRANGE[1]*gangFactor,   1.5, Lower(HW_VRANGE[1]), HW_VRANGE[1], HW_IRANGE[3]*gangFactor,    false,        HW_IRANGE[2]*gangFactor, Higher(-HW_IRANGE[3]*gangFactor), 1,      1,   3, ClampsI::GetIclSrc(       HW_IRANGE[2]*gangFactor, HW_IRANGE[3]*gangFactor, gangFactor), ClampsI::GetIclSnk(Higher(-HW_IRANGE[3]*gangFactor), HW_IRANGE[3]*gangFactor, gangFactor), false},
            {pinsA, VI_FORCE_V, HW_IRANGE[3]*gangFactor,   1.5, Lower(HW_VRANGE[1]), HW_VRANGE[1], HW_IRANGE[4]*gangFactor,    false, Lower(HW_IRANGE[4]*gangFactor), Higher(-HW_IRANGE[4]*gangFactor), 1,      1,   4, ClampsI::GetIclSrc(Lower(HW_IRANGE[4]*gangFactor), HW_IRANGE[4]*gangFactor, gangFactor), ClampsI::GetIclSnk(Higher(-HW_IRANGE[4]*gangFactor), HW_IRANGE[4]*gangFactor, gangFactor), false},
            {pinsA, VI_FORCE_V, HW_IRANGE[4]*gangFactor,   1.5, Lower(HW_VRANGE[1]), HW_VRANGE[1], HW_IRANGE[6]*gangFactor,    false,        HW_IRANGE[5]*gangFactor,  Lower(-HW_IRANGE[5]*gangFactor), 1,      1,   6, ClampsI::GetIclSrc(       HW_IRANGE[5]*gangFactor, HW_IRANGE[6]*gangFactor, gangFactor), ClampsI::GetIclSnk( Lower(-HW_IRANGE[5]*gangFactor), HW_IRANGE[6]*gangFactor, gangFactor), false},
        };

        for (const auto& forceVWithMeasureTest : forceVWithMeasureTestStructs) {
            const ForceVTestStruct& test(forceVWithMeasureTest);
            ss.str(""); ss.clear();
            ss << "pins " << forceVWithMeasureTest.pins
               << " preMeasureIRNG " << forceVWithMeasureTest.preMeasureIRNG
               << " forceV " << forceVWithMeasureTest.forceV
               << " forceVRNG " << forceVWithMeasureTest.forceVRNG
               << " measureIRNG " << forceVWithMeasureTest.measureIRNG
               << " IclampMax " << forceVWithMeasureTest.IclampVal1
               << " IclampMin " << forceVWithMeasureTest.IclampVal2;
            subTestHeader(ss.str());

            VERBOSE(VI.SetClampsI(pins, 0.0)); // To avoid the clampsI violate Measure IRange
            VERBOSE(VI.SetMeasureIRange(forceVWithMeasureTest.pins, forceVWithMeasureTest.preMeasureIRNG));
            VERBOSE_CHECK(checkClose(pins, forceVWithMeasureTest.preMeasureIRNG, VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE(VI.Force(forceVWithMeasureTest.pins, forceVWithMeasureTest.forceType, forceVWithMeasureTest.forceV, forceVWithMeasureTest.forceVRNG, forceVWithMeasureTest.measureIRNG, forceVWithMeasureTest.IclampVal1, forceVWithMeasureTest.IclampVal2, UTL_VOID));
            const double railVmax(VI.GetRailVmax(forceVWithMeasureTest.pins)[SITE_1][0]);
            const double railVmin(VI.GetRailVmin(forceVWithMeasureTest.pins)[SITE_1][0]);

            VERBOSE_CHECK(checkEqual(pins, forceVWithMeasureTest.forceType,    VI.GetForceType(pins)));
            VERBOSE_CHECK(checkClose(pins, forceVWithMeasureTest.forceV,       VI.GetForceV(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceVWithMeasureTest.expForceVRNG, VI.GetForceVRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceVWithMeasureTest.expForceVRNG, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceVWithMeasureTest.measureIRNG,  VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceVWithMeasureTest.IclampVal1,   VI.GetClampImax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceVWithMeasureTest.IclampVal2,   VI.GetClampImin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, forceVWithMeasureTest.regFVMode},
                { FCM_CSR_FV_RNG ,  FCM_CSR_FV_RNG_OFFSET , forceVWithMeasureTest.regFVRNG },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , forceVWithMeasureTest.regFVRNG },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , forceVWithMeasureTest.regIRNG  },
            }));
            VERBOSE_CHECK(checkRegister(pins, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, forceVWithMeasureTest.regFVREF));
            VERBOSE_CHECK(checkRegister(pins, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, forceVWithMeasureTest.regICLSRC },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, forceVWithMeasureTest.regICLSNK }
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(forceVWithMeasureTest.forceV, railVmax) },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(forceVWithMeasureTest.forceV, railVmin) }
                }));
            });
        }

        subTestHeader("Test scalar values for VI.Force() with force type VI_FORCE_I");

        std::vector<ForceITestStruct> forceITestStructs = {
            //pins    forceType                    forceI                        forceIRNG              expForceIRNG symmetric    VClampVal1    VClampVal2  gangFactor           FVMode  IRNG  VCLHI VCLLO
            { pinsA, VI_FORCE_I, HW_IRANGE[0]*gangFactor,        HW_IRANGE[0]*gangFactor, HW_IRANGE[0]*gangFactor,    false, maxClampVmax, minClampVmin, (double)gangFactor,    0,      0,  ClampsV::GetVclHi(maxClampVmax), ClampsV::GetVclLo(minClampVmin)},
            { pinsB, VI_FORCE_I,      -4.0e-5*gangFactor, Lower(HW_IRANGE[2])*gangFactor, HW_IRANGE[2]*gangFactor,     true,          0.0,          0.0, (double)gangFactor,    0,      2,  ClampsV::GetVclHi(         0.0), ClampsV::GetVclLo(         0.0)},
        };

        for (const auto& forceITest : forceITestStructs) {
            ss.str(""); ss.clear();
            ss << "pins " << forceITest.pins
               << " forceI " << forceITest.forceI
               << " forceIRNG " << forceITest.forceIRNG;

            if (forceITest.symmetricClamp) {
                ss << " VclampValue " << forceITest.VclampVal1;
            } else {
                ss << " VclampMax " << forceITest.VclampVal1
                   << " VclampMin " << forceITest.VclampVal2;
            }
            subTestHeader(ss.str());

            VERBOSE(VI.SetClampsI(forceITest.pins, 0.0)); // To avoid the clampsI violate Measure IRange
            VERBOSE(VI.ForceV(forceITest.pins, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(forceITest.pins, VI100_DEF_MEASURE_VRANGE));

            if (forceITest.symmetricClamp) {
                VERBOSE(VI.Force(forceITest.pins, forceITest.forceType, forceITest.forceI, forceITest.forceIRNG, forceITest.VclampVal1));
            } else {
                VERBOSE(VI.Force(forceITest.pins, forceITest.forceType, forceITest.forceI, forceITest.forceIRNG, forceITest.VclampVal1, forceITest.VclampVal2));
            }

            VERBOSE_CHECK(checkClose(pins, forceITest.forceI,       VI.GetForceI(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceITest.expForceIRNG, VI.GetForceIRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceITest.expForceIRNG, VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceITest.VclampVal1,   VI.GetClampVmax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceITest.VclampVal2,   VI.GetClampVmin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, forceITest.regFVMode },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , forceITest.regIRNG   },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , regMVRNG100V         },
            }));
            VERBOSE_CHECK(checkRegister(pins, FI_REF_REG_NAME    , FI_REF    , FI_REF_SET_VAL    , FV_REF_SET_VAL_OFFSET     , forceITest.regFIREF   ));
            VERBOSE_CHECK(checkRegister(pins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, forceITest.regVCLHI },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, forceITest.regVCLLO }
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, forceITest.regVCLHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, forceITest.regVCLLO }
                }));
            });
        }

        subTestHeader("Test scalar values for VI.Force() with force type VI_FORCE_I and measure VRange");
        std::vector<ForceIWithMeasureTestStruct> forceIWithMeasureTestStructs = {
            // pins    forceType                    forceI                        forceIRNG              expForceIRNG symmetric    VClampVal1    VClampVal2  gangFactor           FVMode  IRNG  VCLHI VCLLO
            {{ pinsA, VI_FORCE_I, HW_IRANGE[1]*gangFactor, Lower(HW_IRANGE[3])*gangFactor, HW_IRANGE[3]*gangFactor,    false, maxClampVmax, minClampVmin, (double)gangFactor,    0,      3,  ClampsV::GetVclHi(maxClampVmax), ClampsV::GetVclLo(minClampVmin)}, HW_VRANGE[6], 6 },
            {{ pinsB, VI_FORCE_I, HW_IRANGE[0]*gangFactor,        HW_IRANGE[0]*gangFactor, HW_IRANGE[0]*gangFactor,     true,          0.0,          0.0, (double)gangFactor,    0,      0,  ClampsV::GetVclHi(         0.0), ClampsV::GetVclLo(         0.0)}, HW_VRANGE[4], 4 },
        };

        for (const auto& forceIWithMeasureTest : forceIWithMeasureTestStructs) {
            const ForceITestStruct& test(forceIWithMeasureTest.test);

            ss.str(""); ss.clear();
            ss << "pins " << test.pins
               << " forceI " << test.forceI
               << " forceIRNG " << test.forceIRNG
               << " measureVRNG " << forceIWithMeasureTest.measureVRNG
               << " VclampMax " << test.VclampVal1
               << " VclampMin " << test.VclampVal2;
            subTestHeader(ss.str());
            VERBOSE(VI.Force(test.pins, test.forceType, test.forceI, test.forceIRNG, forceIWithMeasureTest.measureVRNG, test.VclampVal1, test.VclampVal2, UTL_VOID));

            VERBOSE_CHECK(checkClose(pins, test.forceI,                       VI.GetForceI(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, test.expForceIRNG,                 VI.GetForceIRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, test.expForceIRNG,                 VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceIWithMeasureTest.measureVRNG, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, test.VclampVal1,                   VI.GetClampVmax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, test.VclampVal2,                   VI.GetClampVmin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, test.regFVMode },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , test.regIRNG   },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , forceIWithMeasureTest.regMVRNG  },
            }));
            VERBOSE_CHECK(checkRegister(pins, FI_REF_REG_NAME    , FI_REF    , FI_REF_SET_VAL    , FV_REF_SET_VAL_OFFSET     , test.regFIREF   ));
            VERBOSE_CHECK(checkRegister(pins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, test.regVCLHI },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, test.regVCLLO }
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, test.regVCLHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, test.regVCLLO }
                }));
            });
        }

        // Non-scalar test
        FloatM1D    forceM1D         (numPinsA);
        FloatM1D    forceRNGM1D      (numPinsA);
        FloatM1D    clampMaxM1D      (numPinsA);
        FloatM1D    clampMinM1D      (numPinsA);
        FloatM1D    measureRNGM1D    (numPinsA);
        FloatM1D    preMeasureRNGM1D (numPinsA);
        FloatM1D    expForceM1D      (numPins);
        FloatM1D    expForceRNGM1D   (numPins);
        FloatM1D    expMeasureVRNGM1D(numPins);
        FloatM1D    expMeasureRNGM1D (numPins);
        FloatM1D    expClampMaxM1D   (numPins);
        FloatM1D    expClampMinM1D   (numPins);
        UnsignedM1D expFVMODEM1D     (numPins);
        UnsignedM1D expFVRNGM1D      (numPins);
        UnsignedM1D expFVREFM1D      (numPins);
        UnsignedM1D expMVRNGM1D      (numPins);
        UnsignedM1D expIRNGM1D       (numPins);
        UnsignedM1D expICLSRCM1D     (numPins);
        UnsignedM1D expICLSNKM1D     (numPins);
        UnsignedM1D expFIREFM1D      (numPins);
        UnsignedM1D expVCLHIM1D      (numPins);
        UnsignedM1D expVCLLOM1D      (numPins);

        subTestHeader("Test non-scalar values for VI.Force() with force type VI_FORCE_V");

        if (forceVMax >= 0.5 && forceVMin <= -1.0 && maxClampImax>= HW_IRANGE[1]*gangFactor && minClampImin <= -HW_IRANGE[0]*gangFactor) {

            ss.str(""); ss.clear();
            ss << "pins " << pinsA
               << "preMeasureIRNG" << HW_IRANGE[0]*gangFactor
               << " forceV " << "[0.5, -1.0]"
               << " forceVRNG " << "[2.0, 10.0]"
               << " IclampMax " << "[" << HW_IRANGE[1]*gangFactor << ",0.0]"
               << " IclampMin " << "[0.0, " << -HW_IRANGE[0]*gangFactor << "]";
            subTestHeader(ss.str());

            FillArray(preMeasureRNGM1D, {{numPinsA, HW_IRANGE[0]*gangFactor}});
            FillArrayWith2Values(forceM1D,         0,        numPinsA, 0.5,          -1.0         );
            FillArrayWith2Values(forceRNGM1D,      0,        numPinsA, 2.0,          Lower(10.0)  );
            FillArrayWith2Values(clampMaxM1D,      0,        numPinsA, HW_IRANGE[1]*gangFactor, 0.0*gangFactor);
            FillArrayWith2Values(clampMinM1D,      0,        numPinsA,          0.0*gangFactor, -HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(expForceM1D,      0,        numPinsA, 0.5,          -1.0         );
            FillArrayWith2Values(expForceM1D,      numPinsA, numPinsA, 0.5,          -1.0         );
            FillArrayWith2Values(expForceRNGM1D,   0,        numPinsA, 2.5,          10.0         );
            FillArrayWith2Values(expForceRNGM1D,   numPinsA, numPinsA, 2.5,          10.0         );
            FillArray(expMeasureVRNGM1D, {{numPins, 1.25  }});
            FillArrayWith2Values(expClampMaxM1D,   0,        numPinsA, HW_IRANGE[1]*gangFactor, 0.0*gangFactor);
            FillArrayWith2Values(expClampMaxM1D,   numPinsA, numPinsA, HW_IRANGE[1]*gangFactor, 0.0*gangFactor);
            FillArrayWith2Values(expClampMinM1D,   0,        numPinsA,          0.0*gangFactor, -HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(expClampMinM1D,   numPinsA, numPinsA,          0.0*gangFactor, -HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(expMeasureRNGM1D, 0,        numPinsA, HW_IRANGE[1]*gangFactor, HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(expMeasureRNGM1D, numPinsA, numPinsA, HW_IRANGE[1]*gangFactor, HW_IRANGE[0]*gangFactor);
            FillArray(expFVMODEM1D, {{numPins, 1  }});
            FillArrayWith2Values(expFVRNGM1D,      0,        numPinsA, (unsigned)1,      (unsigned)3            );
            FillArrayWith2Values(expFVRNGM1D,      numPinsA, numPinsA, (unsigned)1,      (unsigned)3            );
            FillArray(expMVRNGM1D, {{numPins,  0  }});
            FillArrayWith2Values(expFVREFM1D,      0,        numPinsA, (unsigned)ForceV::GetForceVREF(0.5, 1), (unsigned)ForceV::GetForceVREF(-1.0, 3));
            FillArrayWith2Values(expFVREFM1D,      numPinsA, numPinsA, (unsigned)ForceV::GetForceVREF(0.5, 1), (unsigned)ForceV::GetForceVREF(-1.0, 3));
            FillArrayWith2Values(expIRNGM1D,       0,        numPinsA, (unsigned)1,      (unsigned)0            );
            FillArrayWith2Values(expIRNGM1D,       numPinsA, numPinsA, (unsigned)1,      (unsigned)0            );
            FillArrayWith2Values(expICLSRCM1D,     0,        numPinsA, ClampsI::GetIclSrc(HW_IRANGE[1]*gangFactor, HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSrc(          0.0*gangFactor, HW_IRANGE[0]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSRCM1D,     numPinsA, numPinsA, ClampsI::GetIclSrc(HW_IRANGE[1]*gangFactor, HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSrc(          0.0*gangFactor, HW_IRANGE[0]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSNKM1D,     0,        numPinsA, ClampsI::GetIclSnk(         0.0*gangFactor, HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSnk(-HW_IRANGE[0]*gangFactor, HW_IRANGE[0]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSNKM1D,     numPinsA, numPinsA, ClampsI::GetIclSnk(         0.0*gangFactor, HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSnk(-HW_IRANGE[0]*gangFactor, HW_IRANGE[0]*gangFactor, gangFactor));
            VERBOSE(VI.SetClampsI(pins, 0.0)); // To avoid the clampsI violate Measure IRange
            VERBOSE(VI.SetMeasureIRange(pinsA, preMeasureRNGM1D));
            VERBOSE_CHECK(checkClose(pinsA, preMeasureRNGM1D, VI.GetMeasureIRange(pinsA), PRECISION));
            VERBOSE(VI.Force(pinsA, VI_FORCE_V, forceM1D, forceRNGM1D, clampMaxM1D, clampMinM1D));
            const double railVmax1(VI.GetRailVmax(pinsA)[SITE_1][0]);
            const double railVmin1(VI.GetRailVmin(pinsA)[SITE_1][0]);
            const double railVmax2(VI.GetRailVmax(pinsA)[SITE_1][1]);
            const double railVmin2(VI.GetRailVmin(pinsA)[SITE_1][1]);
            FillArrayWith2Values(expVCLHIM1D, 0,        numPinsA, ClampsV::GetSlaveVclHi(0.5, railVmax1), ClampsV::GetSlaveVclHi(-1.0, railVmax2));
            FillArrayWith2Values(expVCLHIM1D, numPinsA, numPinsB, ClampsV::GetSlaveVclHi(0.5, railVmax1), ClampsV::GetSlaveVclHi(-1.0, railVmax2));
            FillArrayWith2Values(expVCLLOM1D, 0,        numPinsA, ClampsV::GetSlaveVclLo(0.5, railVmin1), ClampsV::GetSlaveVclLo(-1.0, railVmin2));
            FillArrayWith2Values(expVCLLOM1D, numPinsA, numPinsB, ClampsV::GetSlaveVclLo(0.5, railVmin1), ClampsV::GetSlaveVclLo(-1.0, railVmin2));

            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,        VI.GetForceType(pins)));
            VERBOSE_CHECK(checkClose(pins, expForceM1D,       VI.GetForceV(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, expForceRNGM1D,    VI.GetForceVRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, expMeasureVRNGM1D, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expMeasureRNGM1D,  VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMaxM1D,    VI.GetClampImax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMinM1D,    VI.GetClampImin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, expFVMODEM1D},
                { FCM_CSR_FV_RNG ,  FCM_CSR_FV_RNG_OFFSET , expFVRNGM1D },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , expMVRNGM1D },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , expIRNGM1D  },
            }));
            VERBOSE_CHECK(checkRegister(pins, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, expFVREFM1D));
            VERBOSE_CHECK(checkRegister(pins, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, expICLSRCM1D },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, expICLSNKM1D }
            }));
            rsrcSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D[site][pinMLIndex] },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D[site][pinMLIndex] }
                }));
            });
        }

        if (forceVMax >= 0.5 && forceVMin <= -1.0 && maxClampImax>= HW_IRANGE[4]*gangFactor && minClampImin <= -HW_IRANGE[4]*gangFactor) {

            ss.str(""); ss.clear();
            ss << "pins " << pinsA
               << "preMeasureIRNG" << HW_IRANGE[4]*gangFactor
               << " forceV " << "[0.5, -1.0]"
               << " forceVRNG " << "[2.0, 10.0]"
               << " IclampMax " << "[" << HW_IRANGE[4]*gangFactor << "," << 0.04*HW_IRANGE[4]*gangFactor<< "]"
               << " IclampMin " << "[" << 0.04*-HW_IRANGE[4]*gangFactor << ","  << -HW_IRANGE[4]*gangFactor << "]";
            subTestHeader(ss.str());

            FillArray(preMeasureRNGM1D, {{numPinsA, HW_IRANGE[4]*gangFactor}});
            FillArrayWith2Values(clampMaxM1D,    0,        numPinsA,       HW_IRANGE[4]*gangFactor, 0.04*HW_IRANGE[4]*gangFactor);
            FillArrayWith2Values(clampMinM1D,    0,        numPinsA, 0.04*-HW_IRANGE[4]*gangFactor,     -HW_IRANGE[4]*gangFactor);
            FillArrayWith2Values(expClampMaxM1D, 0,        numPinsA,       HW_IRANGE[4]*gangFactor, 0.04*HW_IRANGE[4]*gangFactor);
            FillArrayWith2Values(expClampMaxM1D, numPinsA, numPinsA,       HW_IRANGE[4]*gangFactor, 0.04*HW_IRANGE[4]*gangFactor);
            FillArrayWith2Values(expClampMinM1D, 0,        numPinsA, 0.04*-HW_IRANGE[4]*gangFactor,     -HW_IRANGE[4]*gangFactor);
            FillArrayWith2Values(expClampMinM1D, numPinsA, numPinsA, 0.04*-HW_IRANGE[4]*gangFactor,     -HW_IRANGE[4]*gangFactor);
            FillArray(expMeasureRNGM1D, {{numPins, HW_IRANGE[4]*gangFactor}});
            FillArray(expIRNGM1D, {{numPins, 4}});
            FillArrayWith2Values(expICLSRCM1D,   0,        numPinsA, ClampsI::GetIclSrc(      HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor), ClampsI::GetIclSrc(0.04*HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSRCM1D,   numPinsA, numPinsA, ClampsI::GetIclSrc(      HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor), ClampsI::GetIclSrc(0.04*HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSNKM1D,   0,        numPinsA, ClampsI::GetIclSnk(0.04*-HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor), ClampsI::GetIclSnk(    -HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSNKM1D,   numPinsA, numPinsA, ClampsI::GetIclSnk(0.04*-HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor), ClampsI::GetIclSnk(    -HW_IRANGE[4]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor));
            VERBOSE(VI.SetClampsI(pins, 0.0)); // To avoid the clampsI violate Measure IRange
            VERBOSE(VI.SetMeasureIRange(pinsB, preMeasureRNGM1D));
            VERBOSE_CHECK(checkClose(pinsB, preMeasureRNGM1D, VI.GetMeasureIRange(pinsB), PRECISION));
            VERBOSE(VI.Force(pinsB, VI_FORCE_V, forceM1D, forceRNGM1D, clampMaxM1D, clampMinM1D));
            const double railVmax1(VI.GetRailVmax(pinsB)[SITE_1][0]);
            const double railVmin1(VI.GetRailVmin(pinsB)[SITE_1][0]);
            const double railVmax2(VI.GetRailVmax(pinsB)[SITE_1][1]);
            const double railVmin2(VI.GetRailVmin(pinsB)[SITE_1][1]);
            FillArrayWith2Values(expVCLHIM1D, 0,        numPinsA, ClampsV::GetSlaveVclHi(0.5, railVmax1), ClampsV::GetSlaveVclHi(-1.0, railVmax2));
            FillArrayWith2Values(expVCLHIM1D, numPinsA, numPinsB, ClampsV::GetSlaveVclHi(0.5, railVmax1), ClampsV::GetSlaveVclHi(-1.0, railVmax2));
            FillArrayWith2Values(expVCLLOM1D, 0,        numPinsA, ClampsV::GetSlaveVclLo(0.5, railVmin1), ClampsV::GetSlaveVclLo(-1.0, railVmin2));
            FillArrayWith2Values(expVCLLOM1D, numPinsA, numPinsB, ClampsV::GetSlaveVclLo(0.5, railVmin1), ClampsV::GetSlaveVclLo(-1.0, railVmin2));

            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,        VI.GetForceType(pins)));
            VERBOSE_CHECK(checkClose(pins, expForceM1D,       VI.GetForceV(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, expForceRNGM1D,    VI.GetForceVRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, expMeasureVRNGM1D, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expMeasureRNGM1D,  VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMaxM1D,    VI.GetClampImax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMinM1D,    VI.GetClampImin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, expFVMODEM1D},
                { FCM_CSR_FV_RNG ,  FCM_CSR_FV_RNG_OFFSET , expFVRNGM1D },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , expMVRNGM1D },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , expIRNGM1D  },
            }));
            VERBOSE_CHECK(checkRegister(pins, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, expFVREFM1D));
            VERBOSE_CHECK(checkRegister(pins, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, expICLSRCM1D },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, expICLSNKM1D }
            }));
            rsrcSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D[site][pinMLIndex] },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D[site][pinMLIndex] }
                }));
            });
        }

        if (forceVMax >= 2.5 && forceVMin <= -2.5 && maxClampImax >= HW_IRANGE[3]*gangFactor && minClampImin <= -HW_IRANGE[3]*gangFactor) {
            ss.str(""); ss.clear();
            ss << "pins " << pinsA
               << "preMeasureIRNG" << "[" << HW_IRANGE[0]*gangFactor << "," << HW_IRANGE[1]*gangFactor<< "]"
               << " forceV " << "1.5 "
               << " forceVRNG " << "2.5 "
               << " measureIRNG " << "[" << HW_IRANGE[1]*gangFactor << "," << HW_IRANGE[3]*gangFactor<< "]"
               << " IclampMax " << "[" << HW_IRANGE[1]*gangFactor << "," << HW_IRANGE[2]*gangFactor<< "]"
               << " IclampMin " << "[" << -HW_IRANGE[1]*gangFactor << "," << -HW_IRANGE[2]*gangFactor<< "]";
            subTestHeader(ss.str());

            FillArrayWith2Values(preMeasureRNGM1D, 0,        numPinsA,  HW_IRANGE[0]*gangFactor,  HW_IRANGE[1]*gangFactor);
            FillArray(forceM1D,    {{numPinsA, 1.5}});
            FillArray(forceRNGM1D, {{numPinsA, 2.5}});
            FillArrayWith2Values(measureRNGM1D,    0,        numPinsA,  HW_IRANGE[1]*gangFactor,  HW_IRANGE[3]*gangFactor);
            FillArrayWith2Values(clampMaxM1D,      0,        numPinsA,  HW_IRANGE[1]*gangFactor,  HW_IRANGE[2]*gangFactor);
            FillArrayWith2Values(clampMinM1D,      0,        numPinsA, -HW_IRANGE[1]*gangFactor, -HW_IRANGE[2]*gangFactor);
            FillArray(expForceM1D,    {{numPins, 1.5}});
            FillArray(expForceRNGM1D, {{numPins, 2.5}});
            FillArray(expMeasureVRNGM1D, {{numPins, 2.5}});
            FillArrayWith2Values(expMeasureRNGM1D, 0,        numPinsA,  HW_IRANGE[1]*gangFactor,  HW_IRANGE[3]*gangFactor);
            FillArrayWith2Values(expMeasureRNGM1D, numPinsA, numPinsA,  HW_IRANGE[1]*gangFactor,  HW_IRANGE[3]*gangFactor);
            FillArrayWith2Values(expClampMaxM1D,   0,        numPinsA,  HW_IRANGE[1]*gangFactor,  HW_IRANGE[2]*gangFactor);
            FillArrayWith2Values(expClampMaxM1D,   numPinsA, numPinsA,  HW_IRANGE[1]*gangFactor,  HW_IRANGE[2]*gangFactor);
            FillArrayWith2Values(expClampMinM1D,   0,        numPinsA, -HW_IRANGE[1]*gangFactor, -HW_IRANGE[2]*gangFactor);
            FillArrayWith2Values(expClampMinM1D,   numPinsA, numPinsA, -HW_IRANGE[1]*gangFactor, -HW_IRANGE[2]*gangFactor);
            FillArray(expFVRNGM1D, {{numPins, 1}});
            FillArray(expMVRNGM1D, {{numPins, 1}});
            FillArray(expFVREFM1D, {{numPins, (unsigned)ForceV::GetForceVREF(1.5, 1)}});
            FillArrayWith2Values(expIRNGM1D,       0,        numPinsA, (unsigned)1, (unsigned)3            );
            FillArrayWith2Values(expIRNGM1D,       numPinsA, numPinsA, (unsigned)1, (unsigned)3            );
            FillArrayWith2Values(expICLSRCM1D,     0,        numPinsA, ClampsI::GetIclSrc( HW_IRANGE[1]*gangFactor, HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSrc( HW_IRANGE[2]*gangFactor, HW_IRANGE[3]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSRCM1D,     numPinsA, numPinsA, ClampsI::GetIclSrc( HW_IRANGE[1]*gangFactor, HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSrc( HW_IRANGE[2]*gangFactor, HW_IRANGE[3]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSNKM1D,     0,        numPinsA, ClampsI::GetIclSnk(-HW_IRANGE[1]*gangFactor, HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSnk(-HW_IRANGE[2]*gangFactor, HW_IRANGE[3]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSNKM1D,     numPinsA, numPinsA, ClampsI::GetIclSnk(-HW_IRANGE[1]*gangFactor, HW_IRANGE[1]*gangFactor, gangFactor), ClampsI::GetIclSnk(-HW_IRANGE[2]*gangFactor, HW_IRANGE[3]*gangFactor, gangFactor));
            VERBOSE(VI.SetClampsI(pins, 0.0)); // To avoid the clampsI violate Measure IRange
            VERBOSE(VI.SetMeasureIRange(pinsA, preMeasureRNGM1D));
            VERBOSE_CHECK(checkClose(pinsA, preMeasureRNGM1D, VI.GetMeasureIRange(pinsA), PRECISION));
            VERBOSE(VI.Force(pinsA, VI_FORCE_V, forceM1D, forceRNGM1D, measureRNGM1D, clampMaxM1D, clampMinM1D, UTL_VOID));
            const double railVmax1(VI.GetRailVmax(pinsA)[SITE_1][0]);
            const double railVmin1(VI.GetRailVmin(pinsA)[SITE_1][0]);
            const double railVmax2(VI.GetRailVmax(pinsA)[SITE_1][1]);
            const double railVmin2(VI.GetRailVmin(pinsA)[SITE_1][1]);
            FillArrayWith2Values(expVCLHIM1D, 0,        numPinsA, ClampsV::GetSlaveVclHi(1.5, railVmax1), ClampsV::GetSlaveVclHi(1.5, railVmax2));
            FillArrayWith2Values(expVCLHIM1D, numPinsA, numPinsB, ClampsV::GetSlaveVclHi(1.5, railVmax1), ClampsV::GetSlaveVclHi(1.5, railVmax2));
            FillArrayWith2Values(expVCLLOM1D, 0,        numPinsA, ClampsV::GetSlaveVclLo(1.5, railVmin1), ClampsV::GetSlaveVclLo(1.5, railVmin2));
            FillArrayWith2Values(expVCLLOM1D, numPinsA, numPinsB, ClampsV::GetSlaveVclLo(1.5, railVmin1), ClampsV::GetSlaveVclLo(1.5, railVmin2));

            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,        VI.GetForceType(pins)));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,        VI.GetForceType(pins)));
            VERBOSE_CHECK(checkClose(pins, expForceM1D,       VI.GetForceV(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, expForceRNGM1D,    VI.GetForceVRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, expMeasureVRNGM1D, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expMeasureRNGM1D,  VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMaxM1D,    VI.GetClampImax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMinM1D,    VI.GetClampImin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, expFVMODEM1D},
                { FCM_CSR_FV_RNG ,  FCM_CSR_FV_RNG_OFFSET , expFVRNGM1D },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , expMVRNGM1D },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , expIRNGM1D  },
            }));
            VERBOSE_CHECK(checkRegister(pins, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, expFVREFM1D));
            VERBOSE_CHECK(checkRegister(pins, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, expICLSRCM1D },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, expICLSNKM1D }
            }));
            rsrcSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D[site][pinMLIndex] },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D[site][pinMLIndex] }
                }));
            });
        }

        if (forceVMax >= 2.5 && forceVMin <= -2.5 && maxClampImax >= HW_IRANGE[6]*gangFactor && minClampImin <= -HW_IRANGE[6]*gangFactor) {
            ss.str(""); ss.clear();
            ss << "pins " << pinsB
               << "preMeasureIRNG" << "[" << HW_IRANGE[4]*gangFactor << "," << HW_IRANGE[1]*gangFactor<< "]"
               << " forceV " << "1.5 "
               << " forceVRNG " << "2.5 "
               << " measureIRNG " << "[" << HW_IRANGE[6]*gangFactor << "," << HW_IRANGE[4]*gangFactor<< "]"
               << " IclampMax " << "[" << HW_IRANGE[5]*gangFactor << "," << HW_IRANGE[3]*gangFactor<< "]"
               << " IclampMin " << "[" << -HW_IRANGE[5]*gangFactor << "," << -HW_IRANGE[3]*gangFactor<< "]";
            subTestHeader(ss.str());

            FillArrayWith2Values(preMeasureRNGM1D, 0,        numPinsA,  HW_IRANGE[4]*gangFactor,  HW_IRANGE[1]*gangFactor);
            FillArrayWith2Values(measureRNGM1D,    0,        numPinsA,  HW_IRANGE[6]*gangFactor,  HW_IRANGE[4]*gangFactor);
            FillArrayWith2Values(clampMaxM1D,      0,        numPinsA,  HW_IRANGE[5]*gangFactor,  HW_IRANGE[3]*gangFactor);
            FillArrayWith2Values(clampMinM1D,      0,        numPinsA, -HW_IRANGE[5]*gangFactor, -HW_IRANGE[3]*gangFactor);
            FillArrayWith2Values(expMeasureRNGM1D, 0,        numPinsA,  HW_IRANGE[6]*gangFactor,  HW_IRANGE[4]*gangFactor);
            FillArrayWith2Values(expMeasureRNGM1D, numPinsA, numPinsA,  HW_IRANGE[6]*gangFactor,  HW_IRANGE[4]*gangFactor);
            FillArrayWith2Values(expClampMaxM1D,   0,        numPinsA,  HW_IRANGE[5]*gangFactor,  HW_IRANGE[3]*gangFactor);
            FillArrayWith2Values(expClampMaxM1D,   numPinsA, numPinsA,  HW_IRANGE[5]*gangFactor,  HW_IRANGE[3]*gangFactor);
            FillArrayWith2Values(expClampMinM1D,   0,        numPinsA, -HW_IRANGE[5]*gangFactor, -HW_IRANGE[3]*gangFactor);
            FillArrayWith2Values(expClampMinM1D,   numPinsA, numPinsA, -HW_IRANGE[5]*gangFactor, -HW_IRANGE[3]*gangFactor);
            FillArray(expFVRNGM1D, {{numPins, 1}});
            FillArray(expMVRNGM1D, {{numPins, 1}});
            FillArray(expFVREFM1D, {{numPins, (unsigned)ForceV::GetForceVREF(1.5, 1)}});
            FillArrayWith2Values(expIRNGM1D,       0,        numPinsA, (unsigned)6, (unsigned)4            );
            FillArrayWith2Values(expIRNGM1D,       numPinsA, numPinsA, (unsigned)6, (unsigned)4            );
            FillArrayWith2Values(expICLSRCM1D,     0,        numPinsA, ClampsI::GetIclSrc( HW_IRANGE[5]*gangFactor, HW_IRANGE[6]*gangFactor, gangFactor), ClampsI::GetIclSrc( HW_IRANGE[3]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSRCM1D,     numPinsA, numPinsA, ClampsI::GetIclSrc( HW_IRANGE[5]*gangFactor, HW_IRANGE[6]*gangFactor, gangFactor), ClampsI::GetIclSrc( HW_IRANGE[3]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSNKM1D,     0,        numPinsA, ClampsI::GetIclSnk(-HW_IRANGE[5]*gangFactor, HW_IRANGE[6]*gangFactor, gangFactor), ClampsI::GetIclSnk(-HW_IRANGE[3]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor));
            FillArrayWith2Values(expICLSNKM1D,     numPinsA, numPinsA, ClampsI::GetIclSnk(-HW_IRANGE[5]*gangFactor, HW_IRANGE[6]*gangFactor, gangFactor), ClampsI::GetIclSnk(-HW_IRANGE[3]*gangFactor, HW_IRANGE[4]*gangFactor, gangFactor));
            VERBOSE(VI.SetClampsI(pins, 0.0)); // To avoid the clampsI violate Measure IRange
            VERBOSE(VI.SetMeasureIRange(pinsB, preMeasureRNGM1D));
            VERBOSE_CHECK(checkClose(pinsB, preMeasureRNGM1D, VI.GetMeasureIRange(pinsA), PRECISION));
            VERBOSE(VI.Force(pinsA, VI_FORCE_V, forceM1D, forceRNGM1D, measureRNGM1D, clampMaxM1D, clampMinM1D, UTL_VOID));
            const double railVmax1(VI.GetRailVmax(pinsB)[SITE_1][0]);
            const double railVmin1(VI.GetRailVmin(pinsB)[SITE_1][0]);
            const double railVmax2(VI.GetRailVmax(pinsB)[SITE_1][1]);
            const double railVmin2(VI.GetRailVmin(pinsB)[SITE_1][1]);
            FillArrayWith2Values(expVCLHIM1D, 0,        numPinsA, ClampsV::GetSlaveVclHi(1.5, railVmax1), ClampsV::GetSlaveVclHi(1.5, railVmax2));
            FillArrayWith2Values(expVCLHIM1D, numPinsA, numPinsB, ClampsV::GetSlaveVclHi(1.5, railVmax1), ClampsV::GetSlaveVclHi(1.5, railVmax2));
            FillArrayWith2Values(expVCLLOM1D, 0,        numPinsA, ClampsV::GetSlaveVclLo(1.5, railVmin1), ClampsV::GetSlaveVclLo(1.5, railVmin2));
            FillArrayWith2Values(expVCLLOM1D, numPinsA, numPinsB, ClampsV::GetSlaveVclLo(1.5, railVmin1), ClampsV::GetSlaveVclLo(1.5, railVmin2));

            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,        VI.GetForceType(pins)));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,        VI.GetForceType(pins)));
            VERBOSE_CHECK(checkClose(pins, expForceM1D,       VI.GetForceV(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, expForceRNGM1D,    VI.GetForceVRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, expMeasureVRNGM1D, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expMeasureRNGM1D,  VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMaxM1D,    VI.GetClampImax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMinM1D,    VI.GetClampImin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, expFVMODEM1D},
                { FCM_CSR_FV_RNG ,  FCM_CSR_FV_RNG_OFFSET , expFVRNGM1D },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , expMVRNGM1D },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , expIRNGM1D  },
            }));
            VERBOSE_CHECK(checkRegister(pins, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, expFVREFM1D));
            VERBOSE_CHECK(checkRegister(pins, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, expICLSRCM1D },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, expICLSNKM1D }
            }));
            rsrcSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D[site][pinMLIndex] },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D[site][pinMLIndex] }
                }));
            });
        }

        subTestHeader("Test non-scalar values for VI.Force() with force type VI_FORCE_I");

        if (forceIMax >= HW_IRANGE[1]*gangFactor && forceIMin <= -HW_IRANGE[0]*gangFactor) {

            ss.str(""); ss.clear();
            ss << "pins " << pinsA
               << " forceI " << "[" << -HW_IRANGE[0]*gangFactor << "," << HW_IRANGE[1]*gangFactor << "]"
               << " forceIRNG " << "[" << -HW_IRANGE[0]*gangFactor << "," << Lower(HW_IRANGE[2])*gangFactor << "]"
               << " VclampMax " << "[" << maxClampVmax << ",0.0]"
               << " VclampMin " << "[0.0, " << minClampVmin << "]";
            subTestHeader(ss.str());

            VERBOSE(VI.SetClampsI      (pinsA, 0.0                     )); // To avoid the clampsI violate Measure IRange
            VERBOSE(VI.ForceV          (pinsA, VI100_DEF_FORCEV        ));
            VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));

            FillArrayWith2Values(forceM1D,         0,        numPinsA, -HW_IRANGE[0]*gangFactor, HW_IRANGE[1]*gangFactor);
            FillArrayWith2Values(forceRNGM1D,      0,        numPinsA,  HW_IRANGE[0]*gangFactor, Lower(HW_IRANGE[2])*gangFactor);
            FillArrayWith2Values(clampMaxM1D,      0,        numPinsA, maxClampVmax,          0.0);
            FillArrayWith2Values(clampMinM1D,      0,        numPinsA,          0.0, minClampVmin);
            FillArrayWith2Values(expForceM1D,      0,        numPinsA, -HW_IRANGE[0]*gangFactor, HW_IRANGE[1]*gangFactor);
            FillArrayWith2Values(expForceM1D,      numPinsA, numPinsA, -HW_IRANGE[0]*gangFactor, HW_IRANGE[1]*gangFactor);
            FillArrayWith2Values(expForceRNGM1D,   0,        numPinsA,  HW_IRANGE[0]*gangFactor, HW_IRANGE[2]*gangFactor);
            FillArrayWith2Values(expForceRNGM1D,   numPinsA, numPinsA,  HW_IRANGE[0]*gangFactor, HW_IRANGE[2]*gangFactor);
            FillArrayWith2Values(expClampMaxM1D,   0,        numPinsA, maxClampVmax,          0.0);
            FillArrayWith2Values(expClampMaxM1D,   numPinsA, numPinsA, maxClampVmax,          0.0);
            FillArrayWith2Values(expClampMinM1D,   0,        numPinsA,          0.0, minClampVmin);
            FillArrayWith2Values(expClampMinM1D,   numPinsA, numPinsA,          0.0, minClampVmin);
            FillArray(expFVMODEM1D, {{numPins, 0  }});
            FillArrayWith2Values(expIRNGM1D,       0,        numPinsA, (unsigned)0,      (unsigned)2            );
            FillArrayWith2Values(expIRNGM1D,       numPinsA, numPinsA, (unsigned)0,      (unsigned)2            );
            FillArrayWith2Values(expFIREFM1D,      0,        numPinsA, (unsigned)ForceI::GetForceIREF(-HW_IRANGE[0]*gangFactor, gangFactor, 0), (unsigned)ForceI::GetForceIREF(HW_IRANGE[1]*gangFactor, gangFactor, 2));
            FillArrayWith2Values(expFIREFM1D,      numPinsA, numPinsA, (unsigned)ForceI::GetForceIREF(-HW_IRANGE[0]*gangFactor, gangFactor, 0), (unsigned)ForceI::GetForceIREF(HW_IRANGE[1]*gangFactor, gangFactor, 2));
            FillArrayWith2Values(expVCLHIM1D,      0,        numPinsA, ClampsV::GetVclHi(maxClampVmax), ClampsV::GetVclHi(         0.0));
            FillArrayWith2Values(expVCLHIM1D,      numPinsA, numPinsA, ClampsV::GetVclHi(maxClampVmax), ClampsV::GetVclHi(         0.0));
            FillArrayWith2Values(expVCLLOM1D,      0,        numPinsA, ClampsV::GetVclLo(         0.0), ClampsV::GetVclLo(minClampVmin));
            FillArrayWith2Values(expVCLLOM1D,      numPinsA, numPinsA, ClampsV::GetVclLo(         0.0), ClampsV::GetVclLo(minClampVmin));
            VERBOSE(VI.Force(pinsA, VI_FORCE_I, forceM1D, forceRNGM1D, clampMaxM1D, clampMinM1D));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_I,       VI.GetForceType(pins)));
            VERBOSE_CHECK(checkClose(pins, expForceM1D,      VI.GetForceI(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, expForceRNGM1D,   VI.GetForceIRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, expForceRNGM1D,   VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMaxM1D,   VI.GetClampVmax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMinM1D,   VI.GetClampVmin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, expFVMODEM1D},
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , expIRNGM1D  },
            }));
            VERBOSE_CHECK(checkRegister(pins, FI_REF_REG_NAME    , FI_REF    , FI_REF_SET_VAL    , FV_REF_SET_VAL_OFFSET     , expFIREFM1D   ));
            VERBOSE_CHECK(checkRegister(pins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D }
            }));
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
            });
            rsrcSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D[site][pinMLIndex] },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D[site][pinMLIndex] }
                }));
            });
        }

        if (forceIMax >= HW_IRANGE[1]*gangFactor && forceIMin <= -HW_IRANGE[1]*gangFactor && maxClampVmax >= maxClampVmax && minClampVmin <= minClampVmin) {
            ss.str(""); ss.clear();
            ss << "pins " << pinsA
               << " forceI " << "[" << HW_IRANGE[1]*gangFactor << "," << HW_IRANGE[0]*gangFactor << "]"
               << " forceIRNG " << "[" << HW_IRANGE[3]*gangFactor << "," << HW_IRANGE[0]*gangFactor << "]"
               << " measureVRNG " << "[" << VI100_DEF_MEASURE_VRANGE << "," << VI100_DEF_MEASURE_VRANGE << "]"
               << " VclampMax " << "[0.0, " << maxClampVmax << "]"
               << " VclampMin " << "[" << minClampVmin << ", 0.0]";
            subTestHeader(ss.str());

            VERBOSE(VI.SetClampsI(pinsB, 0.0)); // To avoid the clampsI violate Measure IRange
            VERBOSE(VI.ForceV(pinsB, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsB, VI100_DEF_MEASURE_VRANGE));

            FillArrayWith2Values(forceM1D,          0,        numPinsA,  HW_IRANGE[1]*gangFactor, HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(forceRNGM1D,       0,        numPinsA,  HW_IRANGE[3]*gangFactor, HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(measureRNGM1D,     0,        numPinsA,  VI100_DEF_MEASURE_VRANGE, VI100_DEF_MEASURE_VRANGE);
            FillArrayWith2Values(clampMaxM1D,       0,        numPinsA,          0.0, std::min(maxClampVmax, HW_VRANGE[4]));
            FillArrayWith2Values(clampMinM1D,       0,        numPinsA, std::max(minClampVmin, -HW_VRANGE[3]),          0.0);
            FillArrayWith2Values(expForceM1D,       0,        numPinsA,  HW_IRANGE[1]*gangFactor, HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(expForceM1D,       numPinsA, numPinsA,  HW_IRANGE[1]*gangFactor, HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(expForceRNGM1D,    0,        numPinsA,  HW_IRANGE[3]*gangFactor, HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(expForceRNGM1D,    numPinsA, numPinsA,  HW_IRANGE[3]*gangFactor, HW_IRANGE[0]*gangFactor);
            FillArrayWith2Values(expMeasureVRNGM1D, 0,        numPinsA,  VI100_DEF_MEASURE_VRANGE, VI100_DEF_MEASURE_VRANGE);
            FillArrayWith2Values(expMeasureVRNGM1D, numPinsA, numPinsA,  VI100_DEF_MEASURE_VRANGE, VI100_DEF_MEASURE_VRANGE);
            FillArrayWith2Values(expClampMaxM1D,    0,        numPinsA,          0.0, std::min(maxClampVmax, HW_VRANGE[4]));
            FillArrayWith2Values(expClampMaxM1D,    numPinsA, numPinsA,          0.0, std::min(maxClampVmax, HW_VRANGE[4]));
            FillArrayWith2Values(expClampMinM1D,    0,        numPinsA, std::max(minClampVmin, -HW_VRANGE[3]),          0.0);
            FillArrayWith2Values(expClampMinM1D,    numPinsA, numPinsA, std::max(minClampVmin, -HW_VRANGE[3]),          0.0);
            FillArray(expFVMODEM1D, {{numPins, 0  }});
            FillArrayWith2Values(expIRNGM1D,        0,        numPinsA, (unsigned)3,      (unsigned)0            );
            FillArrayWith2Values(expIRNGM1D,        numPinsA, numPinsA, (unsigned)3,      (unsigned)0            );
            FillArrayWith2Values(expFIREFM1D,       0,        numPinsA, (unsigned)ForceI::GetForceIREF(HW_IRANGE[1]*gangFactor, gangFactor, 3), (unsigned)ForceI::GetForceIREF(HW_IRANGE[0]*gangFactor, gangFactor, 0));
            FillArrayWith2Values(expFIREFM1D,       numPinsA, numPinsA, (unsigned)ForceI::GetForceIREF(HW_IRANGE[1]*gangFactor, gangFactor, 3), (unsigned)ForceI::GetForceIREF(HW_IRANGE[0]*gangFactor, gangFactor, 0));
            FillArrayWith2Values(expVCLHIM1D,       0,        numPinsA, ClampsV::GetVclHi(         0.0), ClampsV::GetVclHi(std::min(maxClampVmax, HW_VRANGE[4])));
            FillArrayWith2Values(expVCLHIM1D,       numPinsA, numPinsA, ClampsV::GetVclHi(         0.0), ClampsV::GetVclHi(std::min(maxClampVmax, HW_VRANGE[4])));
            FillArrayWith2Values(expVCLLOM1D,       0,        numPinsA, ClampsV::GetVclLo(std::max(minClampVmin, -HW_VRANGE[3])), ClampsV::GetVclLo(         0.0));
            FillArrayWith2Values(expVCLLOM1D,       numPinsA, numPinsA, ClampsV::GetVclLo(std::max(minClampVmin, -HW_VRANGE[3])), ClampsV::GetVclLo(         0.0));
            VERBOSE(VI.Force(pinsA, VI_FORCE_I, forceM1D, forceRNGM1D, measureRNGM1D, clampMaxM1D, clampMinM1D, UTL_VOID));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_I,        VI.GetForceType(pins)));
            VERBOSE_CHECK(checkClose(pins, expForceM1D,       VI.GetForceI(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, expForceRNGM1D,    VI.GetForceIRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, expForceRNGM1D,    VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expMeasureVRNGM1D, VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMaxM1D,    VI.GetClampVmax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, expClampMinM1D,    VI.GetClampVmin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, expFVMODEM1D},
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , expIRNGM1D  },
            }));
            VERBOSE_CHECK(checkRegister(pins, FI_REF_REG_NAME    , FI_REF    , FI_REF_SET_VAL    , FV_REF_SET_VAL_OFFSET     , expFIREFM1D   ));
            VERBOSE_CHECK(checkRegister(pins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D }
            }));
            rsrcSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D[site][pinMLIndex] },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D[site][pinMLIndex] }
                }));
            });
        }

        // Negative test for the validation that VClamps should be within the MeasureVRange
        subTestHeader("Negative test for the validation that VClamps should be within the MeasureVRange");
        bool usingPortA(true);
        for (const MVRangeClampVTestStruct& testCase: mVRangeClampVTests) {
            // using port A and port B alternately
            const PinML& testPins(usingPortA ? pinsA : pinsB);
            usingPortA = !usingPortA;

            const FloatM1D preClampVmax    (VI.GetClampVmax(testPins));
            const FloatM1D preClampVmin    (VI.GetClampVmin(testPins));
            const double   preMeasureVRange(VI100_DEF_MEASURE_VRANGE );
            VERBOSE (VI.SetMeasureVRange(testPins, preMeasureVRange)); // To ensure the generic layer driver could validate the new setting VClamps and MVrange properly.
            NEGATIVE(VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE * gangFactor, testCase.setMeasureVRange, testCase.setClampVmax, testCase.setClampVmin, UTL_VOID));
            VERBOSE_CHECK(checkClose(testPins, preClampVmax,     VI.GetClampVmax(testPins), PRECISION));
            VERBOSE_CHECK(checkClose(testPins, preClampVmin,     VI.GetClampVmin(testPins), PRECISION));
            // NOTE: in generic layer, VI.SetMeasureVRange may still be executed even if validation fails in PR_FORCEI_SETUP
            // ex. mvrange + user require vclamps is illegal, but mvrange + existing vclamps is legal
            // VERBOSE_CHECK(checkClose(testPins, preMeasureVRange, VI.GetMeasureVRange(testPins), PRECISION));
            VERBOSE(VI.ForceV(testPins, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE));
        }

        // Negative test for the validation that IClamps should be within the MeasureIRange
        subTestHeader("Negative test for the validation that IClamps should be within the MeasureIRange");
        const std::vector<MIRangeClampITestStruct> mIRangeClampITests = {
            {                       500e-9 * gangFactor,                  500e-9 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                         0 },
            {                       500e-9 * gangFactor,                                                    0,                      -500e-9 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {    5e-6 * iRngExtendedFactor * gangFactor,   5e-6 * iRngExtendedFactor * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                     0 },
            {    5e-6 * iRngExtendedFactor * gangFactor,                                                    0,   -5e-6 * iRngExtendedFactor * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {                        50e-6 * gangFactor,                   50e-6 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                         0 },
            {                        50e-6 * gangFactor,                                                    0,                       -50e-6 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {                       500e-6 * gangFactor,                  500e-6 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                         0 },
            {                       500e-6 * gangFactor,                                                    0,                     -500e-6 *  gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {                         5e-3 * gangFactor,                    5e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                         0 },
            {                         5e-3 * gangFactor,                                                    0,                        -5e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {                        50e-3 * gangFactor,                       50e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                     0 },
            {                        50e-3 * gangFactor,                                                    0,                       -50e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
            {                       500e-3 * gangFactor,                      500e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB,                                                     0 },
            {                       500e-3 * gangFactor,                                                    0,                      -500e-3 * gangFactor + LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB },
        };
        usingPortA = true;
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX,  VI100_DEF_RAIL_VMIN)); // set rails back to defaults
        VERBOSE(VI.EnableAutomaticRails(pins));
        for (const MIRangeClampITestStruct& testCase: mIRangeClampITests) {
            // using port A and port B alternately
            const PinML& testPins(usingPortA ? pinsA : pinsB);
            usingPortA = !usingPortA;

            const FloatM1D preClampImax    (VI.GetClampImax(testPins));
            const FloatM1D preClampImin    (VI.GetClampImin(testPins));
            NEGATIVE(VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, testCase.setMeasureIRange, testCase.setClampImax, testCase.setClampImin, UTL_VOID));
            VERBOSE_CHECK(checkClose(testPins, preClampImax,     VI.GetClampImax(testPins), PRECISION));
            VERBOSE_CHECK(checkClose(testPins, preClampImin,     VI.GetClampImin(testPins), PRECISION));
        }

        pinTestIndex++;

        // Restore to default state
        subTestHeader("Restore Defaults");
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.Force(pinsA, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE*gangFactor, defClampVmax, defClampVmin));
        VERBOSE(VI.Force(pinsA, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE,             defClampImax, defClampImin));
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pinsA));
    }

    VI.SetConfigIndependent(pinGangableAB);
#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_VCLAMPSRAILS
//------------------------------------------------------------------------------
// TEST VClamps SetClampsV() APIs interaction with Rails APIs
//------------------------------------------------------------------------------
TEST(VClampsRails)
{
    PrintTestName();
    std::stringstream ss;

    struct ClampsRailsTestStruct
    {
        bool   isPortA;
        bool   isSetRailV; // if true, just SetRailsV() with the setRailsVmax & setRailsVmin values to set rails and then call VI.EnableAutomaticRails() immediately to back to automatic rails mode
        double setRailVmax;
        double setRailVmin;
        double setClampVmax; // equal expClampVmax
        double setClampVmin; // equal expClampVmin
        double expRailVmax;
        double expRailVmin;
        VI_RAILS_MODE expRailMode;
        const  uint32_t expRegPOS;
        const  uint32_t expRegNEG;
        const  uint32_t expRegEN100;

        ClampsRailsTestStruct(bool isPortA, bool isSetRailV, double setRailVmax,  double setRailVmin, double setClampVmax, double setClampVmin, double expRailVmax, double expRailVmin, VI_RAILS_MODE expRailMode, const uint32_t expRegPOS, const uint32_t expRegNEG, const uint32_t expRegEN100) :
            isPortA(isPortA), isSetRailV(isSetRailV), setRailVmax(setRailVmax), setRailVmin(setRailVmin), setClampVmax(setClampVmax), setClampVmin(setClampVmin), expRailVmax(expRailVmax), expRailVmin(expRailVmin), expRailMode(expRailMode), expRegPOS(expRegPOS), expRegNEG(expRegNEG), expRegEN100(expRegEN100) {}
    };

    std::vector<ClampsRailsTestStruct> clampsRailsTestStructs = {
        // isPortA   isSetRailV      setRailVmax              setRailVmin                 setClampVmax                      setClampVmin                      expRailVmax                       expRailVmin                       expRailMode                                   expRegPOS                                       expRegNEG                   expRegEN100
        {    true,      true,            0.0,                     0.0,                                         0.0,                              0.0,           VI100_RAILS_MIN_SPAN/2,         -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                           GetRailPOSDac(VI100_RAILS_MIN_SPAN/2),         GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      0      }, // 0
        {    true,     false,            0.0,                     0.0,                                         0.0,                              0.0,           VI100_RAILS_MIN_SPAN/2,         -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                           GetRailPOSDac(VI100_RAILS_MIN_SPAN/2),         GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      0      }, // 1
        {    true,     false,            0.0,                     0.0,                        VI100_RAILS_VPOS_MIN,             VI100_RAILS_VNEG_MAX,             VI100_RAILS_VPOS_MIN,            VI100_RAILS_VNEG_MAX, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                             GetRailPOSDac(VI100_RAILS_VPOS_MIN),            GetRailNEGDac(VI100_RAILS_VNEG_MAX),      0      }, // 2
        {    true,     false,            0.0,                     0.0,                 Lower(VI100_RAILS_VPOS_MIN),     Higher(VI100_RAILS_VNEG_MAX),             VI100_RAILS_VPOS_MIN,            VI100_RAILS_VNEG_MAX, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                             GetRailPOSDac(VI100_RAILS_VPOS_MIN),            GetRailNEGDac(VI100_RAILS_VNEG_MAX),      0      }, // 3
        {   false,      true, VI100_BALANCED_RAIL_VMAX, VI100_BALANCED_RAIL_VMIN,                              0.0,                              0.0,         VI100_BALANCED_RAIL_VMAX,        VI100_BALANCED_RAIL_VMIN,                    VI_RAILS_BALANCED,                         GetRailPOSDac(VI100_BALANCED_RAIL_VMAX),        GetRailNEGDac(VI100_BALANCED_RAIL_VMIN),      0      }, // 4
        {   false,     false, VI100_BALANCED_RAIL_VMAX, VI100_BALANCED_RAIL_VMIN,  Lower(VI100_BALANCED_RAIL_VMAX), Higher(VI100_BALANCED_RAIL_VMIN),         VI100_BALANCED_RAIL_VMAX,        VI100_BALANCED_RAIL_VMIN, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                         GetRailPOSDac(VI100_BALANCED_RAIL_VMAX),        GetRailNEGDac(VI100_BALANCED_RAIL_VMIN),      0      }, // 5
        {   false,     false, VI100_BALANCED_RAIL_VMAX, VI100_BALANCED_RAIL_VMIN, Higher(VI100_BALANCED_RAIL_VMAX),  Lower(VI100_BALANCED_RAIL_VMIN), Higher(VI100_BALANCED_RAIL_VMAX), Lower(VI100_BALANCED_RAIL_VMIN), EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                 GetRailPOSDac(Higher(VI100_BALANCED_RAIL_VMAX)), GetRailNEGDac(Lower(VI100_BALANCED_RAIL_VMIN)),      0      }, // 6
        {    true,      true,           45.0,                   -45.0,                                         0.0,                              0.0,                             45.0,                          -45.0,  EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                             GetRailPOSDac(                45.0),                           GetRailNEGDac(-45.0),      0      }, // 7
        {    true,     false,           45.0,                   -45.0,                                 Lower(45.0),                    Higher(-45.0),                             45.0,                          -45.0,  EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                             GetRailPOSDac(                45.0),                           GetRailNEGDac(-45.0),      0      }, // 8
        {    true,     false,           45.0,                   -45.0,                                Higher(45.0),                            -30.0,                            100.0,                          -45.0,  EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                         VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE,                           GetRailNEGDac(-45.0),      1      }, // 9
        {    true,     false,           45.0,                   -45.0,                                       100.0,                            -45.0,                            100.0,                          -45.0,  EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                         VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE,                           GetRailNEGDac(-45.0),      1      }, // 10
        {    true,     false,           45.0,                   -45.0,                                         0.0,                              0.0,                            100.0,                          -45.0,  EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE),                         VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE,                           GetRailNEGDac(-45.0),      1      }, // 11

    };

    struct RailsBankPinStruct
    {
        const PinML& bankA;
        const PinML& bankB;
        const PinML& bankAB;

        constexpr RailsBankPinStruct(const PinML& bankA, const PinML& bankB, const PinML& bankAB) :
            bankA(bankA), bankB(bankB), bankAB(bankAB) {}
    };

    {
        const PinML& pins (pinMainAB);
        const PinML& pinsA(pinMainA );
        const PinML& pinsB(pinMainB );

        const std::vector<PinML> pinsBankA(GetPinsBanks(pinsA, gangFactor));
        const std::vector<PinML> pinsBankB(GetPinsBanks(pinsB, gangFactor));
        const PinML&  pinsBank1A (pinsBankA[0]);
        const PinML&  pinsBank1B (pinsBankB[0]);
        const PinML&  pinsBank1  (pinsBank1A + pinsBank1B);
        const PinML&  pinsBank2A (pinsBankA[1]);
        const PinML&  pinsBank2B (pinsBankB[1]);
        const PinML&  pinsBank2  (pinsBank2A + pinsBank2B);
        const PinML&  pinsBank3A (pinsBankA[2]);
        const PinML&  pinsBank3B (pinsBankB[2]);
        const PinML&  pinsBank3  (pinsBank3A + pinsBank3B);
        const PinML&  pinsBank4A (pinsBankA[3]);
        const PinML&  pinsBank4B (pinsBankB[3]);
        const PinML&  pinsBank4  (pinsBank4A + pinsBank4B);
        const PinML&  pinsBank5A (pinsBankA[4]);
        const PinML&  pinsBank5B (pinsBankB[4]);
        const PinML&  pinsBank5  (pinsBank5A + pinsBank5B);
        const PinML&  pinsBank6A (pinsBankA[5]);
        const PinML&  pinsBank6B (pinsBankB[5]);
        const PinML&  pinsBank6  (pinsBank6A + pinsBank6B);
        const PinML&  pinsBank7A (pinsBankA[6]);
        const PinML&  pinsBank7B (pinsBankB[6]);
        const PinML&  pinsBank7  (pinsBank7A + pinsBank7B);
        const PinML&  pinsBank8A (pinsBankA[7]);
        const PinML&  pinsBank8B (pinsBankB[7]);
        const PinML&  pinsBank8  (pinsBank8A + pinsBank8B);

        const int     numPins      (pins.GetNumPins()    );
        const int     numPinsA     (pinsA.GetNumPins()   );
        const int     numPinsB     (pinsB.GetNumPins()   );

        // const double& maxClampVmax(VI100_MAX_CLAMPV_MAX  );
        // const double& minClampVmax(VI100_MIN_CLAMPV_MAX  );
        // const double& maxClampVmin(VI100_MAX_CLAMPV_MIN  );
        // const double& minClampVmin(VI100_MIN_CLAMPV_MIN  );
        const double& defClampVmax(VI100_DEF_CLAMPV_MAX  );
        const double& defClampVmin(VI100_DEF_CLAMPV_MIN  );
        // const double& forceVMax   (VI100_MAX_FORCEV      );
        // const double& forceVMin   (VI100_MIN_FORCEV      );
        const GangedSlaveResource rsrcSlaveA(pinsA, gangFactor);

        double   updatedRailsVmax(0);
        double   updatedRailsVmin(0);
        uint32_t updatedRegPOS(0);
        uint32_t updatedRegNEG(0);
        uint32_t updatedRegEN100(0);
        uint32_t expVCLHI(0);
        uint32_t expVCLLO(0);

        // Scalar test
        subTestHeader("Scalar test of ClampsV and Rails");
        for (ClampsRailsTestStruct clampsRailsTest: clampsRailsTestStructs) {
            const PinML& testPins(clampsRailsTest.isPortA ? pinsA : pinsB);
            const GangedSlaveResource rsrcSlave(testPins, gangFactor);

            if (clampsRailsTest.isSetRailV) { // set rails and enable automatic mode again
                ss.str(""); ss.clear();
                ss << "pins: "           << testPins
                   << ", isSetRailV: "   << clampsRailsTest.isSetRailV
                   << ", setRailVmax: "  << clampsRailsTest.setRailVmax
                   << ", setRailVmin: "  << clampsRailsTest.setRailVmin;
                subTestHeader(ss.str());

                expVCLHI = ClampsV::GetSlaveVclHi(VI100_DEF_FORCEV, clampsRailsTest.expRailVmax);
                expVCLLO = ClampsV::GetSlaveVclLo(VI100_DEF_FORCEV, clampsRailsTest.expRailVmin);
                VI.SetClampsI(pins, 0, 0); // To avoid the clampsI violate the power compliance of current rails
                VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
                VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
                VERBOSE(VI.SetRailsV(testPins, clampsRailsTest.setRailVmax, clampsRailsTest.setRailVmin));
                VERBOSE_CHECK(checkClose(pins, clampsRailsTest.expRailVmax, VI.GetRailVmax(pins), PRECISION));
                VERBOSE_CHECK(checkClose(pins, clampsRailsTest.expRailVmin, VI.GetRailVmin(pins), PRECISION));
                VERBOSE_CHECK(checkEqual(pins, clampsRailsTest.expRailMode, VI.GetRailsMode(pins)          ));

                VERBOSE(VI.EnableAutomaticRails(testPins));
                VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState(pins)));

                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                        { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHI },
                        { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLO }
                    }));
                });

                updatedRailsVmax = clampsRailsTest.expRailVmax;
                updatedRailsVmin = clampsRailsTest.expRailVmin;
                updatedRegPOS    = clampsRailsTest.expRegPOS;
                updatedRegNEG    = clampsRailsTest.expRegNEG;
                updatedRegEN100  = clampsRailsTest.expRegEN100;
            } else {
                ss.str(""); ss.clear();
                ss << "pins: "           << testPins
                   << ", isSetRailV: "   << clampsRailsTest.isSetRailV
                   << ", setClampVmax: " << clampsRailsTest.setClampVmax
                   << ", setClampVmin: " << clampsRailsTest.setClampVmin;
                subTestHeader(ss.str());

                if (clampsRailsTest.setClampVmax >= updatedRailsVmax) {
                    updatedRailsVmax = clampsRailsTest.expRailVmax;
                    updatedRegPOS    = clampsRailsTest.expRegPOS;
                    updatedRegEN100  = clampsRailsTest.expRegEN100;
                }
                if (clampsRailsTest.setClampVmin <= updatedRailsVmin) {
                    updatedRailsVmin = clampsRailsTest.expRailVmin;
                    updatedRegNEG    = clampsRailsTest.expRegNEG;
                }

                VERBOSE(VI.SetClampsV(testPins, clampsRailsTest.setClampVmax, clampsRailsTest.setClampVmin));
                VERBOSE(VI.ForceI(pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE));
                VERBOSE_CHECK(checkClose(pins, clampsRailsTest.setClampVmax, VI.GetClampVmax(pins), PRECISION));
                VERBOSE_CHECK(checkClose(pins, clampsRailsTest.setClampVmin, VI.GetClampVmin(pins), PRECISION));
                VERBOSE_CHECK(checkClose(pins, updatedRailsVmax,  VI.GetRailVmax(pins),  PRECISION));
                VERBOSE_CHECK(checkClose(pins, updatedRailsVmin,  VI.GetRailVmin(pins),  PRECISION));
                VERBOSE_CHECK(checkEqual(pins, clampsRailsTest.expRailMode,  VI.GetRailsMode(pins)           ));
                VERBOSE_CHECK(checkRegister(testPins, RAIL_REF_REG_NAME, RAIL_REF, {
                    { RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, updatedRegEN100 },
                    { RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   updatedRegPOS   },
                    { RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   updatedRegNEG   },
                }));
            };
        };

        // Non-Scalar test
        subTestHeader("Non-Scalar test of ClampsV and Rails");

        FloatM1D    setClampsVmax     (numPins );
        FloatM1D    setClampsVmaxPort (numPinsA);
        FloatM1D    setClampsVmin     (numPins );
        FloatM1D    setClampsVminPort (numPinsA);
        FloatM1D    expRailsVmax      (numPins );
        FloatM1D    expRailsVmin      (numPins );
        FloatM1D    expRailsMode      (numPins );

        UnsignedM1D regPOS       (numPinsA);
        UnsignedM1D regNEG       (numPinsA);
        UnsignedM1D regEN100     (numPinsA);

        double   bank1RailsVmax(0);
        double   bank1RailsVmin(0);
        double   bank2RailsVmax(0);
        double   bank2RailsVmin(0);
        uint32_t bank1RegPOS(0);
        uint32_t bank1RegNEG(0);
        uint32_t bank1RegEN100(0);
        uint32_t bank2RegPOS(0);
        uint32_t bank2RegNEG(0);
        uint32_t bank2RegEN100(0);

        struct ClampsRailsNonScalarTestStruct
        {
            bool isPortA;
            bool isSetRailsV;
            int  setTestIndex_1; // get test value from clampsRailsTestStruct index
            int  setTestIndex_2; // get test value from clampsRailsTestStruct index
            ClampsRailsNonScalarTestStruct(bool isPortA, bool isSetRailsV, int setTestIndex_1, int setTestIndex_2) :
                isPortA(isPortA), isSetRailsV(isSetRailsV), setTestIndex_1(setTestIndex_1), setTestIndex_2(setTestIndex_2) {}
        };

        std::vector<ClampsRailsNonScalarTestStruct> clampsRailsNonScalarTestStructs = {
            // isPortA   isSetRailsV   setTestIndex_1   setTestIndex_2
            {   false,      true,            0,                0       },
            {   false,     false,            1,                2       },
            {   false,     false,            2,                3       },
            {    true,      true,            4,                4       },
            {    true,     false,            5,                6       },
            {   false,      true,            7,                7       },
            {   false,     false,            8,                9       },
            {   false,     false,           10,               11       },
            {   false,     false,           11,               11       }, // set clampsV to 0
        };

        for (ClampsRailsNonScalarTestStruct nonScalarTest: clampsRailsNonScalarTestStructs) {
            const ClampsRailsTestStruct testValue1Struct (clampsRailsTestStructs[nonScalarTest.setTestIndex_1]);
            const ClampsRailsTestStruct testValue2Struct (clampsRailsTestStructs[nonScalarTest.setTestIndex_2]);

            const PinML& testPins(nonScalarTest.isPortA ? pinsA : pinsB);

            if (nonScalarTest.isSetRailsV) {
                ss.str(""); ss.clear();
                ss << "pins: "          << testPins
                   << ", isSetRailsV: "  << nonScalarTest.isSetRailsV
                   << ", setRailVmax: " << testValue1Struct.setRailVmax
                   << ", setRailVmin: " << testValue1Struct.setRailVmin;
                subTestHeader(ss.str());

                // Before executing SetRailsV, we have to make sure ClampsV range is less than SetRailsV.
                VERBOSE(VI.SetClampsV(testPins, 0, 0));
                VERBOSE(VI.SetRailsV(testPins, testValue1Struct.setRailVmax, testValue1Struct.setRailVmin));
                VERBOSE_CHECK(checkClose(pins, testValue1Struct.expRailVmax, VI.GetRailVmax(pins), PRECISION));
                VERBOSE_CHECK(checkClose(pins, testValue1Struct.expRailVmin, VI.GetRailVmin(pins), PRECISION));
                VERBOSE_CHECK(checkEqual(pins, testValue1Struct.expRailMode, VI.GetRailsMode(pins)          ));

                VERBOSE(VI.EnableAutomaticRails(testPins));
                VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState(pins)));

                bank1RailsVmax = testValue1Struct.expRailVmax;
                bank1RailsVmin = testValue1Struct.expRailVmin;
                bank2RailsVmax = testValue2Struct.expRailVmax;
                bank2RailsVmin = testValue2Struct.expRailVmin;
                bank1RegPOS    = testValue1Struct.expRegPOS;
                bank1RegNEG    = testValue1Struct.expRegNEG;
                bank1RegEN100  = testValue1Struct.expRegEN100;
                bank2RegPOS    = testValue2Struct.expRegPOS;
                bank2RegNEG    = testValue2Struct.expRegNEG;
                bank2RegEN100  = testValue2Struct.expRegEN100;
            } else {
                FillArrayWithBank(pinsA, setClampsVmaxPort, { testValue1Struct.setClampVmax, testValue2Struct.setClampVmax });
                FillArrayWithBank(pins,  setClampsVmax,     { testValue1Struct.setClampVmax, testValue2Struct.setClampVmax });
                FillArrayWithBank(pinsA, setClampsVminPort, { testValue1Struct.setClampVmin, testValue2Struct.setClampVmin });
                FillArrayWithBank(pins,  setClampsVmin,     { testValue1Struct.setClampVmin, testValue2Struct.setClampVmin });

                if (testValue1Struct.setClampVmax >= bank1RailsVmax) {
                    bank1RailsVmax = testValue1Struct.expRailVmax;
                    bank1RegPOS    = testValue1Struct.expRegPOS;
                    bank1RegEN100  = testValue1Struct.expRegEN100;
                }
                if (testValue1Struct.setClampVmin <= bank1RailsVmin) {
                    bank1RailsVmin = testValue1Struct.expRailVmin;
                    bank1RegNEG    = testValue1Struct.expRegNEG;
                }
                if (testValue2Struct.setClampVmax >= bank2RailsVmax) {
                    bank2RailsVmax = testValue2Struct.expRailVmax;
                    bank2RegPOS    = testValue2Struct.expRegPOS;
                    bank2RegEN100  = testValue2Struct.expRegEN100;
                }
                if (testValue2Struct.setClampVmin <= bank2RailsVmin) {
                    bank2RailsVmin = testValue2Struct.expRailVmin;
                    bank2RegNEG    = testValue2Struct.expRegNEG;
                }
                FillArrayWithBank(pins,  expRailsVmax, { bank1RailsVmax, bank2RailsVmax });
                FillArrayWithBank(pins,  expRailsVmin, { bank1RailsVmin, bank2RailsVmin });
                FillArrayWithBank(pinsA, regPOS,       { bank1RegPOS,    bank2RegPOS    });
                FillArrayWithBank(pinsA, regNEG,       { bank1RegNEG,    bank2RegNEG    });
                FillArrayWithBank(pinsA, regEN100,     { bank1RegEN100,  bank2RegEN100  });
                FillArrayWithBank(pins,  expRailsMode, { testValue1Struct.expRailMode, testValue2Struct.expRailMode });

                ss.str(""); ss.clear();
                ss << "pins: "           << testPins
                   << ", isSetRailsV: "  << nonScalarTest.isSetRailsV
                   << ", setClampVmax: " << setClampsVmaxPort
                   << ", setClampVmin: " << setClampsVminPort;
                subTestHeader(ss.str());

                VERBOSE(VI.SetClampsV(testPins, setClampsVmaxPort, setClampsVminPort));
                VERBOSE_CHECK(checkClose(pins, setClampsVmax, VI.GetClampVmax(pins), PRECISION));
                VERBOSE_CHECK(checkClose(pins, setClampsVmin, VI.GetClampVmin(pins), PRECISION));
                VERBOSE_CHECK(checkClose(pins, expRailsVmax,  VI.GetRailVmax(pins),  PRECISION));
                VERBOSE_CHECK(checkClose(pins, expRailsVmin,  VI.GetRailVmin(pins),  PRECISION));
                VERBOSE_CHECK(checkEqual(pins, expRailsMode,  VI.GetRailsMode(pins)           ));
                VERBOSE_CHECK(checkRegister(testPins, RAIL_REF_REG_NAME, RAIL_REF, {
                    { RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, regEN100 },
                    { RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   regPOS   },
                    { RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   regNEG   },
                }));
            }
        };

        // Non-Scalar test of choosing suitable rails in a bank
        subTestHeader("Non-Scalar suitable test of ClampsV and Rails");

        const std::vector <RailsBankPinStruct> railsBankPinStruct = {
            //  bankA        bankB       bankAB
            {  pinsBank1A, pinsBank1B, pinsBank1 },
            {  pinsBank2A, pinsBank2B, pinsBank2 },
            {  pinsBank3A, pinsBank3B, pinsBank3 },
            {  pinsBank4A, pinsBank4B, pinsBank4 },
            {  pinsBank5A, pinsBank5B, pinsBank5 },
            {  pinsBank6A, pinsBank6B, pinsBank6 },
            {  pinsBank7A, pinsBank7B, pinsBank7 },
            {  pinsBank8A, pinsBank8B, pinsBank8 }
        };

        for (RailsBankPinStruct test: railsBankPinStruct) {
            if (test.bankA != UTL_VOID) {
                std::vector<PinML> bankAbyBoard;
                std::vector<PinML> bankBbyBoard;
                std::vector<PinML> bankABbyBoard;
                SplitPinsByBoard(test.bankA,  bankAbyBoard);
                SplitPinsByBoard(test.bankB,  bankBbyBoard);
                SplitPinsByBoard(test.bankAB, bankABbyBoard);

                for (int i = 0; i < bankABbyBoard.size(); i++) {
                    const PinML& testBankA (bankAbyBoard[i] );
                    const PinML& testBankB (bankBbyBoard[i] );
                    const PinML& testBankAB(bankABbyBoard[i]);

                    ss.str(""); ss.clear();
                    ss << "pins: "          << testBankA
                       << ", isSetRailV: "  << "true"
                       << ", setRailVmax: " << "0"
                       << ", setRailVmin: " << "0";
                    subTestHeader(ss.str());

                    // Before executing SetRailsV, we have to make sure ClampsV range is less than SetRailsV.
                    VERBOSE(VI.SetClampsV(testBankA, 0, 0));
                    VERBOSE(VI.SetRailsV(testBankA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
                    VERBOSE_CHECK(checkClose(testBankAB,  VI100_RAILS_MIN_SPAN/2, VI.GetRailVmax(testBankAB), PRECISION));
                    VERBOSE_CHECK(checkClose(testBankAB, -VI100_RAILS_MIN_SPAN/2, VI.GetRailVmin(testBankAB), PRECISION));
                    VERBOSE_CHECK(checkEqual(testBankAB, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testBankAB)));

                    VERBOSE(VI.EnableAutomaticRails(testBankA));
                    VERBOSE_CHECK(checkEqual(testBankAB, true, VI.GetAutoRailsState(testBankAB)));

                    ss.str(""); ss.clear();
                    ss << "pins: "           << testBankA
                       << ", isSetRailV: "   << "false"
                       << ", setClampVmax: " << "[20, 10, 5, 15]"
                       << ", setClampVmin: " << "[-15, -20, -5, -10]";
                    subTestHeader(ss.str());

                    if (gangFactor < 3) {
                        VERBOSE(VI.SetClampsV   (testBankA[0], 20, -15));
                        VERBOSE(VI.SetClampsV   (testBankA[1], 10, -20));
                        if (gangFactor < 2) {
                            VERBOSE(VI.SetClampsV   (testBankA[2],  5,  -5));
                            VERBOSE(VI.SetClampsV   (testBankA[3], 15, -10));
                        }
                        VERBOSE_CHECK(checkClose(testBankAB[0],  20, VI.GetClampVmax(testBankAB[0]), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB[0], -15, VI.GetClampVmin(testBankAB[0]), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB[1],  10, VI.GetClampVmax(testBankAB[1]), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB[1], -20, VI.GetClampVmin(testBankAB[1]), PRECISION));
                        if (gangFactor < 2) {
                            VERBOSE_CHECK(checkClose(testBankAB[2],   5, VI.GetClampVmax(testBankAB[2]), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB[2],  -5, VI.GetClampVmin(testBankAB[2]), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB[3],  15, VI.GetClampVmax(testBankAB[3]), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB[3], -10, VI.GetClampVmin(testBankAB[3]), PRECISION));
                        }
                        VERBOSE_CHECK(checkClose(testBankAB,  20, VI.GetRailVmax(testBankAB), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB, -20, VI.GetRailVmin(testBankAB), PRECISION));
                        VERBOSE_CHECK(checkEqual(testBankAB, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testBankAB)));
                        VERBOSE_CHECK(checkRegister(testBankA, RAIL_REF_REG_NAME, RAIL_REF, {
                            { RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac( 20.0) },
                            { RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(-20.0) },
                            { RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, 0                    }
                        }));
                    }

                    ss.str(""); ss.clear();
                    ss << "pins: "          << testBankB
                       << ", isSetRailV: "  << "true"
                       << ", setRailVmax: " << "25"
                       << ", setRailVmin: " << "-25";
                    subTestHeader(ss.str());

                    VERBOSE(VI.SetRailsV(testBankB, 25, -25));
                    VERBOSE_CHECK(checkClose(testBankAB,  25, VI.GetRailVmax(testBankAB), PRECISION));
                    VERBOSE_CHECK(checkClose(testBankAB, -25, VI.GetRailVmin(testBankAB), PRECISION));
                    VERBOSE_CHECK(checkEqual(testBankAB, VI_RAILS_BALANCED, VI.GetRailsMode(testBankAB)));

                    VERBOSE(VI.EnableAutomaticRails(testBankB));
                    VERBOSE_CHECK(checkEqual(testBankAB, true, VI.GetAutoRailsState(testBankAB)));

                    ss.str(""); ss.clear();
                    ss << "pins: "           << testBankB
                       << ", isSetRailV: "   << "false"
                       << ", setClampVmax: " << "[20, 10, 5, 15]"
                       << ", setClampVmin: " << "[-15, -20, -5, -10]";
                    subTestHeader(ss.str());

                    if (gangFactor < 3) {
                        VERBOSE(VI.SetClampsV   (testBankB[0], 20, -15));
                        VERBOSE(VI.SetClampsV   (testBankB[1], 10, -20));
                        if (gangFactor < 2) {
                            VERBOSE(VI.SetClampsV   (testBankB[2],  5,  -5));
                            VERBOSE(VI.SetClampsV   (testBankB[3], 15, -10));
                        }
                        VERBOSE_CHECK(checkClose(testBankAB[0],  20, VI.GetClampVmax(testBankAB[0]), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB[0], -15, VI.GetClampVmin(testBankAB[0]), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB[1],  10, VI.GetClampVmax(testBankAB[1]), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB[1], -20, VI.GetClampVmin(testBankAB[1]), PRECISION));
                        if (gangFactor < 2) {
                            VERBOSE_CHECK(checkClose(testBankAB[2],   5, VI.GetClampVmax(testBankAB[2]), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB[2],  -5, VI.GetClampVmin(testBankAB[2]), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB[3],  15, VI.GetClampVmax(testBankAB[3]), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB[3], -10, VI.GetClampVmin(testBankAB[3]), PRECISION));
                        }
                        VERBOSE_CHECK(checkClose(testBankAB,     25, VI.GetRailVmax(testBankAB),     PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB,    -25, VI.GetRailVmin(testBankAB),     PRECISION));
                        VERBOSE_CHECK(checkEqual(testBankAB,     EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testBankAB)));
                        VERBOSE_CHECK(checkRegister(testBankB, RAIL_REF_REG_NAME, RAIL_REF, {
                            { RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac( 25.0) },
                            { RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(-25.0) },
                            { RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, 0                    }
                        }));
                    }

                    ss.str(""); ss.clear();
                    ss << "pins: "           << testBankB
                       << ", isSetRailV: "   << "false"
                       << ", setClampVmax: " << "[20, 50, 5, 15]"
                       << ", setClampVmin: " << "[-45, -20, -5, -10]";
                    subTestHeader(ss.str());

                    if (gangFactor < 3) {
                        VERBOSE(VI.SetClampsV(testBankB[0], 20, -45));
                        VERBOSE(VI.SetClampsV(testBankB[1], 50, -20));
                        if (gangFactor < 2) {
                            VERBOSE(VI.SetClampsV(testBankB[2],  5, -5));
                            VERBOSE(VI.SetClampsV(testBankB[3], 15, -10));
                        }
                        VERBOSE_CHECK(checkClose(testBankAB[0],  20, VI.GetClampVmax(testBankAB[0]), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB[0], -45, VI.GetClampVmin(testBankAB[0]), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB[1],  50, VI.GetClampVmax(testBankAB[1]), PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB[1], -20, VI.GetClampVmin(testBankAB[1]), PRECISION));
                        if (gangFactor < 2) {
                            VERBOSE_CHECK(checkClose(testBankAB[2],   5, VI.GetClampVmax(testBankAB[2]), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB[2],  -5, VI.GetClampVmin(testBankAB[2]), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB[3],  15, VI.GetClampVmax(testBankAB[3]), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB[3], -10, VI.GetClampVmin(testBankAB[3]), PRECISION));
                        }
                        VERBOSE_CHECK(checkClose(testBankAB,    100, VI.GetRailVmax(testBankAB),     PRECISION));
                        VERBOSE_CHECK(checkClose(testBankAB,    -45, VI.GetRailVmin(testBankAB),     PRECISION));
                        VERBOSE_CHECK(checkEqual(testBankAB,  EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testBankAB)));
                        VERBOSE_CHECK(checkRegister(testBankB, RAIL_REF_REG_NAME, RAIL_REF, {
                            { RAIL_REF_EN100, RAIL_REF_EN100_OFFSET,                                       1 },
                            { RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE },
                            { RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(                   -45.0) },
                        }));
                    }
                }
            }
        }

        // Check the behavior of VI.SetClampsV() and VI.SetClampsV in FV Type
        subTestHeader("Check the behavior of VI.SetClampsV() and VI.SetClampsV in FV Type ");
        {
            VERBOSE(VI.SetClampsV(pinsA, defClampVmax, defClampVmin));
            VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
            VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetRailsV(pinsA, Lower(defClampVmax), Higher(defClampVmin)));
            VERBOSE_CHECK(checkClose(pins, Lower(defClampVmax), VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, Higher(defClampVmin), VI.GetRailVmin(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pins, RAIL_REF_REG_NAME, RAIL_REF, {
                { RAIL_REF_POS, RAIL_REF_POS_OFFSET, GetRailPOSDac( Lower(defClampVmax)) },
                { RAIL_REF_NEG, RAIL_REF_NEG_OFFSET, GetRailNEGDac(Higher(defClampVmin)) },
            }));
            rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(VI100_DEF_FORCEV, Lower(defClampVmax)) },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(VI100_DEF_FORCEV, Higher(defClampVmin)) }
                }));
            });

            UnsignedM1D preHwClampsVmax(regRead(pins, VCL_REF, VCL_REF_HI, VCL_REF_HI_OFFSET));
            UnsignedM1D preHwClampsVmin(regRead(pins, VCL_REF, VCL_REF_LO, VCL_REF_LO_OFFSET));
            VERBOSE(VI.SetClampsV(pinsA, Higher(defClampVmax), Lower(defClampVmin)));
            VERBOSE_CHECK(checkClose(pins, Higher(defClampVmax), VI.GetClampVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins,  Lower(defClampVmin), VI.GetClampVmin(pins), PRECISION));
            VERBOSE_CHECK(checkRegister(pins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, preHwClampsVmax },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, preHwClampsVmin }
            }));
            VERBOSE(VI.EnableAutomaticRails(pinsA));
            VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE));
        }

        // Verify slave pins' clamps
        subTestHeader("Verify slave pins' clamps");
        {
            VERBOSE(VI.ForceV(pinsA, 0));
            VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetClampsV(pinsA, defClampVmax, defClampVmin));
            VERBOSE(VI.SetRailsV(pinsA, 25, -1.5));
            VERBOSE(VI.ForceV(pinsA, 10));
            VERBOSE(VI.SetClampsI(pinsA, 5e-3, -5e-3));
            expVCLHI = ClampsV::GetSlaveVclHi(10, 25);
            expVCLLO = ClampsV::GetSlaveVclLo(10, -1.5);
            rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLO }
                }));
            });

            VERBOSE(VI.SetRailsV(pinsA, 10, -1.0));
            expVCLHI = ClampsV::GetSlaveVclHi(10, 10);
            expVCLLO = ClampsV::GetSlaveVclLo(10, -1.0);
            rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLO }
                }));
            });

            VERBOSE(VI.SetClampsV(pinsA, defClampVmax, defClampVmin));
            VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
            VERBOSE(VI.EnableAutomaticRails(pinsA));
        }

        // Verify slave pins' clamps when the rails are automatically adjusted to meet the requirements of unganged pins in the same bank
        subTestHeader("Verify slave pins' clamps when the rails are automatically adjusted to meet the requirements of unganged pins in the same bank");
        if (gangFactor == 1) {
            const PinM ch1("gangable_32_pin1_A");
            const PinM ch2("gangable_32_pin2_A");
            const PinM ch3("gangable_32_pin3_A");
            const PinM ch4("gangable_32_pin4_A");
            const PinML bankPortA(ch1 + ch2 + ch3 + ch4);
            const GangedSlaveResource rsrcSlaveA(ch1, 2);
            // const double maxV(10);
            // const double maxI(VI100_VI_UT::GetGangCurrent(0.2, 2));
            // VERBOSE(VI.SetConfig(ch1, maxV, maxI)); // gang the first 2 pins
            const double maxI(VI100_VI_UT::GetGangCurrent(0.5, 2));
            VERBOSE(VI.SetConfig(ch1, VI_CONFIG_CONTINUOUS, maxI, VI100_MAX_CONFIG_V)); // gang the first 2 pins
            VERBOSE(VI.ForceV(ch3, 25));
            VERBOSE(VI.ForceV(ch1, 10));
            // check the slave pin
            expVCLHI = ClampsV::GetSlaveVclHi(10, 25);
            expVCLLO = ClampsV::GetSlaveVclLo(10, -1.5);
            rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLO }
                }));
            });

            VERBOSE(VI.ForceV(ch3, 10));
            VERBOSE(VI.ForceI(ch4, 150e-3));
            // check the slave pin
            expVCLHI = ClampsV::GetSlaveVclHi(10, 10);
            expVCLLO = ClampsV::GetSlaveVclLo(10, -1.5);
            rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLO }
                }));
            });

            VERBOSE(VI.SetConfigIndependent(ch1));
            VERBOSE(VI.SetClampsV(bankPortA, defClampVmax, defClampVmin));
            VERBOSE(VI.ForceV(bankPortA, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(bankPortA, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetRailsV(bankPortA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
            VERBOSE(VI.EnableAutomaticRails(bankPortA));
        }

        // Negative test
        subTestHeader("Negative test of ClampsV and Rails");
        FloatM1D    setRailsVmaxPort (numPinsA);
        FloatM1D    setRailsVminPort (numPinsA);
        VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE));
        VERBOSE(VI.SetClampsV(pinsA, VI100_DEF_CLAMPV_MAX,        VI100_DEF_CLAMPV_MIN        ));
        NEGATIVE(VI.SetRailsV(pinsA, Lower(VI100_DEF_CLAMPV_MAX), Higher(VI100_DEF_CLAMPV_MIN)));
        {
            VERBOSE(VI.SetClampsV(pinsA,  0.0,           0.0        ));
            VERBOSE(VI.SetRailsV(pinsA,   25.0,        -25.0        ));
            VERBOSE(VI.SetClampsV(pinsA,  20.0,        -20.0        ));
            NEGATIVE(VI.SetRailsV(pinsA,  Lower(20.0), Higher(-20.0)));
            NEGATIVE(VI.SetClampsV(pinsA, Higher(25.0), Lower(-25.0)));

            {
                VERBOSE(VI.SetRailsV(pinsA,   45.0,        -45.0        ));
                NEGATIVE(VI.SetClampsV(pinsA, Higher(45.0), Lower(-45.0)));

                VERBOSE(VI.SetClampsV(pinsA,  0.0,           0.0        ));
                FillArrayWithBank(pinsA, setRailsVmaxPort, {  25,  45 });
                FillArrayWithBank(pinsA, setRailsVminPort, { -25, -45 });
                VERBOSE(VI.SetRailsV(pinsA, setRailsVmaxPort, setRailsVminPort ));
                FillArrayWithBank(pinsA, setClampsVmaxPort, { Higher(25), Higher(45) });
                FillArrayWithBank(pinsA, setClampsVminPort, { Lower(-25), Lower(-45) });
                NEGATIVE(VI.SetClampsV(pinsA, setClampsVmaxPort, setClampsVminPort));
            }
        }

        // Restore to default state
        subTestHeader("Restore Defaults");
        VERBOSE(VI.SetClampsV(pinsA, defClampVmax, defClampVmin));
        VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV));
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pinsA));
    }

    VERBOSE(VI.SetConfigIndependent(pinGangableAB));
#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_FORCERAILS
//------------------------------------------------------------------------------
// TEST Force APIs interaction with Rails APIs
//------------------------------------------------------------------------------
TEST(ForceRails)
{
    PrintTestName();

    std::stringstream ss;

    struct ForceRailsTestStruct
    {
        bool           isPortA;
        double         forceV;
        double         expRailVmax;
        double         expRailVmin;
        VI_RAILS_MODE  expRailsMode;
        const uint32_t expPOS;
        const uint32_t expNEG;
        const uint32_t expEN100;

        ForceRailsTestStruct(bool isPortA, double forceV, double expRailVmax, double expRailVmin, VI_RAILS_MODE expRailsMode, const uint32_t expPOS, const uint32_t expNEG, const uint32_t expEN100):
            isPortA(isPortA), forceV(forceV), expRailVmax(expRailVmax), expRailVmin(expRailVmin), expRailsMode(expRailsMode), expPOS(expPOS), expNEG(expNEG), expEN100(expEN100) {}
    };

    std::vector<ForceRailsTestStruct> forceRailsTestStructs = {
     // isPortA                        forceV             expRailVmax             expRailVmin                         expRailsMode                                expPOS                          expNEG      expEN100
        {  true,                         0.0,  VI100_RAILS_MIN_SPAN/2, -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(VI100_RAILS_MIN_SPAN/2), GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      0},
        { false,         VI100_RAILS_VPOS_MIN,    VI100_RAILS_VPOS_MIN, -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(  VI100_RAILS_VPOS_MIN), GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      0},
        {  true,                         5.0,                    5.0, -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                  5.0), GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      0},
        {  true,                        10.0,                   10.0, -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                 10.0), GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      0},
        {  true,                        25.0,                   25.0, -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                 25.0), GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      0},
        {  true,                        45.0,                   45.0, -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), GetRailPOSDac(                 45.0), GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      0},
        { false,                Higher(45.0),                  100.0, -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      1},
        { false,                       100.0,                  100.0, -VI100_RAILS_MIN_SPAN/2, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2),      1},
        {  true,         VI100_RAILS_VNEG_MAX,                  100.0,    VI100_RAILS_VNEG_MAX, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(   VI100_RAILS_VNEG_MAX),      1},
        { false,                        -5.0,                  100.0,                   -5.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(                  -5.0),      1},
        { false,                       -10.0,                  100.0,                  -10.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(                 -10.0),      1},
        { false,                       -25.0,                  100.0,                  -25.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(                 -25.0),      1},
        { false,                       -45.0,                  100.0,                  -45.0, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE, GetRailNEGDac(                 -45.0),      1},
    };

    struct RailsBankPinStruct
    {
        const PinML& bankA;
        const PinML& bankB;
        const PinML& bankAB;

        constexpr RailsBankPinStruct(const PinML& bankA, const PinML& bankB, const PinML& bankAB) :
            bankA(bankA), bankB(bankB), bankAB(bankAB) {}
    };

    VERBOSE(VI.SetConfig(pinGangableAB, VI_CONFIG_CONTINUOUS, GetGangCurrent(VI100_MAX_CONFIG_I), VI100_MAX_CONFIG_V));

    {
        const PinML& pins    (pinMainAB         );
        const PinML& pinsA   (pinMainA          );
        const PinML& pinsB   (pinMainB          );
        const int    numPins (pins.GetNumPins() );
        const int    numPinsA(pinsA.GetNumPins());
        const int    numPinsB(pinsB.GetNumPins());
        const GangedSlaveResource rsrcSlaveA(pinsA, gangFactor);

        const std::vector<PinML> pinsBankA(GetPinsBanks(pinsA, gangFactor));
        const std::vector<PinML> pinsBankB(GetPinsBanks(pinsB, gangFactor));
        const PinML& pinsBank1A(pinsBankA[0]);
        const PinML& pinsBank1B(pinsBankB[0]);
        const PinML& pinsBank1 (pinsBank1A + pinsBank1B);
        const PinML& pinsBank2A(pinsBankA[1]);
        const PinML& pinsBank2B(pinsBankB[1]);
        const PinML& pinsBank2 (pinsBank2A + pinsBank2B);
        const PinML& pinsBank3A(pinsBankA[2]);
        const PinML& pinsBank3B(pinsBankB[2]);
        const PinML& pinsBank3 (pinsBank3A + pinsBank3B);
        const PinML& pinsBank4A(pinsBankA[3]);
        const PinML& pinsBank4B(pinsBankB[3]);
        const PinML& pinsBank4 (pinsBank4A + pinsBank4B);
        const PinML& pinsBank5A(pinsBankA[4]);
        const PinML& pinsBank5B(pinsBankB[4]);
        const PinML& pinsBank5 (pinsBank5A + pinsBank5B);
        const PinML& pinsBank6A(pinsBankA[5]);
        const PinML& pinsBank6B(pinsBankB[5]);
        const PinML& pinsBank6 (pinsBank6A + pinsBank6B);
        const PinML& pinsBank7A(pinsBankA[6]);
        const PinML& pinsBank7B(pinsBankB[6]);
        const PinML& pinsBank7 (pinsBank7A + pinsBank7B);
        const PinML& pinsBank8A(pinsBankA[7]);
        const PinML& pinsBank8B(pinsBankB[7]);
        const PinML& pinsBank8 (pinsBank8A + pinsBank8B);

        const double& forceVMax   (VI100_MAX_FORCEV                 );
        const double& forceVMin   (VI100_MIN_FORCEV                 );
        const double& forceIMax   (VI100_MAX_FORCEI * gangFactor    );
        const double& forceIMin   (VI100_MIN_FORCEI * gangFactor    );
        const double& defClampVmax(VI100_DEF_CLAMPV_MAX             );
        const double& defClampVmin(VI100_DEF_CLAMPV_MIN             );
        const double& defClampImax(VI100_DEF_CLAMPI_MAX * gangFactor);
        const double& defClampImin(VI100_DEF_CLAMPI_MIN * gangFactor);

        subTestHeader("Test Scalar values of Force API interaction with RailsV API");
        // scalar tests
        double updatedExpRailVmax(forceRailsTestStructs[0].expRailVmax);
        double updatedExpRailVmin(forceRailsTestStructs[0].expRailVmin);
        VI_RAILS_MODE updatedExpRailsMode(forceRailsTestStructs[0].expRailsMode);
        uint32_t updatedExpEN100(forceRailsTestStructs[0].expEN100);
        uint32_t updatedExpPOS(forceRailsTestStructs[0].expPOS);
        uint32_t updatedExpNEG(forceRailsTestStructs[0].expNEG);
        uint32_t expVCLHI(0);
        uint32_t expVCLLO(0);
        for (ForceRailsTestStruct forceRailsTest : forceRailsTestStructs) {
            if (forceRailsTest.forceV >=0) {
                updatedExpRailVmax = forceRailsTest.expRailVmax;
                updatedExpPOS = forceRailsTest.expPOS;
                updatedExpEN100 = forceRailsTest.expEN100;
            }
            else {
                updatedExpRailVmin = forceRailsTest.expRailVmin;
                updatedExpNEG = forceRailsTest.expNEG;
            }
            updatedExpRailsMode = forceRailsTest.expRailsMode;
            expVCLHI = ClampsV::GetSlaveVclHi(forceRailsTest.forceV, updatedExpRailVmax);
            expVCLLO = ClampsV::GetSlaveVclLo(forceRailsTest.forceV, updatedExpRailVmin);

            const PinML& testPins(forceRailsTest.isPortA ? pinsA : pinsB);
            ss.str(""); ss.clear();
            ss << "pins " << testPins
               << " forceV " << forceRailsTest.forceV;
            subTestHeader(ss.str());

            VERBOSE(VI.ForceV(testPins, forceRailsTest.forceV));
            VERBOSE_CHECK(checkClose(pins, updatedExpRailVmax , VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, updatedExpRailVmin , VI.GetRailVmin(pins), PRECISION));
            VERBOSE_CHECK(checkEqual(pins, updatedExpRailsMode, VI.GetRailsMode(pins)          ));
            VERBOSE_CHECK(checkRegister(pins, RAIL_REF_REG_NAME, RAIL_REF,     {
                        {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, updatedExpEN100},
                        {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   updatedExpPOS  },
                        {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   updatedExpNEG  },
            }));
            rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLO }
                }));
            });
        }

        subTestHeader("Case that rails keep unchanged in automatic rails mode");

        double testingForceV(20.0);
        if (testingForceV <= forceVMax && testingForceV >= forceVMin) {
            ss.str(""); ss.clear();
            ss << "pins " << pinsA
               << " forceV " << testingForceV;
            subTestHeader(ss.str());
            expVCLHI = ClampsV::GetSlaveVclHi(testingForceV, 45.0);
            expVCLLO = ClampsV::GetSlaveVclLo(testingForceV,  0.0);
            VERBOSE(VI.ForceV   (pinsA, 0));
            VERBOSE(VI.SetRailsV(pinsA, 45.0, 0.0, VI_RAILS_POSITIVE));
            VERBOSE(VI.EnableAutomaticRails(pinsA));
            VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState(pins)));
            VERBOSE(VI.ForceV(pinsA, testingForceV));
            VERBOSE_CHECK(checkClose(pins,           45.0, VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins,            0.0, VI.GetRailVmin(pins), PRECISION));
            VERBOSE_CHECK(checkEqual(pins, UTL_VOID_VALUE, VI.GetRailsMode(pins)          ));
            VERBOSE_CHECK(checkRegister(pins, RAIL_REF_REG_NAME, RAIL_REF, {
                {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, 0                   },
                {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac( 45.0)},
                {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(  0.0)},
            }));
            rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLO }
                }));
            });
        }

        testingForceV = -20.0;
        if (testingForceV <= forceVMax && testingForceV >= forceVMin) {
            ss.str(""); ss.clear();
            ss << "pins " << pinsB
               << " forceV " << testingForceV;
            subTestHeader(ss.str());
            expVCLHI = ClampsV::GetSlaveVclHi(testingForceV,   0.0);
            expVCLLO = ClampsV::GetSlaveVclLo(testingForceV, -45.0);
            VERBOSE(VI.ForceV   (pinsB, 0));
            VERBOSE(VI.SetRailsV(pinsB, 0, -45.0, VI_RAILS_NEGATIVE));
            VERBOSE(VI.EnableAutomaticRails(pinsB));
            VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState(pins)));
            VERBOSE(VI.ForceV(pinsB, testingForceV));
            VERBOSE_CHECK(checkClose(pins,            0.0, VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins,          -45.0, VI.GetRailVmin(pins), PRECISION));
            VERBOSE_CHECK(checkEqual(pins, UTL_VOID_VALUE, VI.GetRailsMode(pins)          ));
            VERBOSE_CHECK(checkRegister(pins, RAIL_REF_REG_NAME, RAIL_REF, {
                {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, 0                   },
                {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac(  0.0)},
                {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(-45.0)},
            }));
            rsrcSlaveA.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHI },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLO }
                }));
            });
        }

        // Non-scalar tests in multi-banks
        FloatM1D       forceVPortSet(numPinsA);
        FloatM1D       forceVSet    (numPins );
        FloatM1D       railVmaxSet  (numPins );
        FloatM1D       railVminSet  (numPins );
        VIRailsModeM1D railsModeSet (numPins );
        UnsignedM1D    regEN100Set  (numPins );
        UnsignedM1D    regPOSSet    (numPins );
        UnsignedM1D    regNEGSet    (numPins );
        UnsignedM1D    expVCLHIM1D  (numPinsA);
        UnsignedM1D    expVCLLOM1D  (numPinsA);

        subTestHeader("Non-scalar test for automatic rails mode and forcetype is FV in multi-banks");
        // reset rails to default states
        VERBOSE(VI.ForceV(pinsA, 0));
        VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pinsA));
        VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState(pins)));
        FillArray(railVmaxSet , {{numPins,  VI100_RAILS_MIN_SPAN/2}});
        FillArray(railVminSet , {{numPins, -VI100_RAILS_MIN_SPAN/2}});
        FillArray(railsModeSet, {{numPins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE)}});
        FillArray(regPOSSet   , {{numPins, GetRailPOSDac( VI100_RAILS_MIN_SPAN/2)}});
        FillArray(regNEGSet   , {{numPins, GetRailNEGDac(-VI100_RAILS_MIN_SPAN/2)}});
        FillArray(regEN100Set , {{numPins, 0}});

        double maxTestingForceV(0.0);
        double minTestingForceV(0.0);
        maxTestingForceV = std::max(25.0, 46.0);
        minTestingForceV = std::min(25.0, 46.0);
        if (maxTestingForceV <= forceVMax && minTestingForceV >= forceVMin) {
            ss.str(""); ss.clear();
            ss << "pins " << pins
               << " forceV " << "[ 25, 46]";
            subTestHeader(ss.str());
            FillArrayWithBank(pinsA, forceVPortSet, { 25.0,                                          Higher(45.0) });
            FillArrayWithBank(pins,  railVmaxSet,   { 25.0,                                                100.0  });
            FillArrayWithBank(pins,  regEN100Set,   { 0,                                                     1    });
            FillArrayWithBank(pins,  regPOSSet,     { GetRailPOSDac(25.0), VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE });
            FillArrayWithBank(pinsA, expVCLHIM1D, { ClampsV::GetSlaveVclHi(25.0, 25.0), ClampsV::GetSlaveVclHi(Higher(45.0), 100.0) });
            FillArrayWithBank(pinsA, expVCLLOM1D, { ClampsV::GetSlaveVclLo(25.0, -VI100_RAILS_MIN_SPAN/2), ClampsV::GetSlaveVclLo(Higher(45.0), -VI100_RAILS_MIN_SPAN/2) });

            VERBOSE(VI.ForceV   (pinsB, forceVPortSet));
            VERBOSE_CHECK(checkClose(pins, railVmaxSet,  VI.GetRailVmax(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, railVminSet,  VI.GetRailVmin(pins), PRECISION));
            VERBOSE_CHECK(checkEqual(pins, railsModeSet, VI.GetRailsMode(pins)));
            VERBOSE_CHECK(checkRegister(pins, RAIL_REF_REG_NAME, RAIL_REF,     {
                {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, regEN100Set},
                {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   regPOSSet},
                {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   regNEGSet},
            }));
            rsrcSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D[site][pinMLIndex] },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D[site][pinMLIndex] }
                }));
            });
        }

        if (gangFactor < 3) {
            subTestHeader("Non-scalar test for channels in one bank, automatic rails mode and forcetype is FV");

            const std::vector <RailsBankPinStruct> railsBankPinStruct = {
                //  bankA        bankB       bankAB
                {  pinsBank1A, pinsBank1B, pinsBank1 },
                {  pinsBank2A, pinsBank2B, pinsBank2 },
                {  pinsBank3A, pinsBank3B, pinsBank3 },
                {  pinsBank4A, pinsBank4B, pinsBank4 },
                {  pinsBank5A, pinsBank5B, pinsBank5 },
                {  pinsBank6A, pinsBank6B, pinsBank6 },
                {  pinsBank7A, pinsBank7B, pinsBank7 },
                {  pinsBank8A, pinsBank8B, pinsBank8 }
            };

            for (RailsBankPinStruct test: railsBankPinStruct) {
                if (test.bankA != UTL_VOID) {
                    std::vector<PinML> bankAbyBoard;
                    std::vector<PinML> bankABbyBoard;
                    SplitPinsByBoard(test.bankA,  bankAbyBoard);
                    SplitPinsByBoard(test.bankAB, bankABbyBoard);

                    for (int i = 0; i < bankABbyBoard.size(); i++) {
                        const PinML& testBankA   (bankAbyBoard[i] );
                        const PinML& testBankAB  (bankABbyBoard[i]);
                        const int    numTestBankA(testBankA.GetNumPins());
                        const GangedSlaveResource rsrcBankSlaveA(testBankA, gangFactor);

                        forceVSet.Resize(numTestBankA, 0.0);
                        forceVSet.SetValue(0,  0.0);
                        forceVSet.SetValue(1, 46.0);
                        if (gangFactor < 2) {
                            forceVSet.SetValue(2, 15.0);
                            forceVSet.SetValue(3, 20.0);
                        }

                        if (forceVSet <= forceVMax && forceVSet >= forceVMin) {
                            ss.str(""); ss.clear();
                            ss << "pins "    << testBankA
                               << " forceV " << forceVSet // "[0, 46, 15, 20] "
                               << " in the same bank ";
                            subTestHeader(ss.str());
                            // reset rails to default states
                            VERBOSE(VI.ForceV(pinsA, 0));
                            VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
                            VERBOSE(VI.EnableAutomaticRails(pinsA));
                            VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState(pins)));
                            // force voltage to set rails automatically
                            VERBOSE(VI.ForceV(testBankA, forceVSet));
                            VERBOSE_CHECK(checkClose(testBankAB,       100.0,  VI.GetRailVmax(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB, -VI100_RAILS_MIN_SPAN/2,  VI.GetRailVmin(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkEqual(testBankAB, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testBankAB)));
                            VERBOSE_CHECK(checkRegister(testBankAB, RAIL_REF_REG_NAME, RAIL_REF,     {
                                {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET,                                      1},
                                {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE},
                                {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac( -VI100_RAILS_MIN_SPAN/2)},
                            }));
                            if (gangFactor > 1) {
                                expVCLHIM1D.Resize(numTestBankA, 0.0);
                                expVCLLOM1D.Resize(numTestBankA, 0.0);
                                FillArrayWith2Values(expVCLHIM1D, 0, numTestBankA, ClampsV::GetSlaveVclHi(0, 100.0), ClampsV::GetSlaveVclHi(46.0, 100.0));
                                FillArrayWith2Values(expVCLLOM1D, 0, numTestBankA, ClampsV::GetSlaveVclLo(0, -VI100_RAILS_MIN_SPAN/2), ClampsV::GetSlaveVclLo(46.0, -VI100_RAILS_MIN_SPAN/2));
                                rsrcBankSlaveA.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave_All) {
                                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, 0));
                                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                                        { VCL_REF_HI, VCL_REF_HI_OFFSET, expVCLHIM1D[site][pinMLIndex] },
                                        { VCL_REF_LO, VCL_REF_LO_OFFSET, expVCLLOM1D[site][pinMLIndex] }
                                    }));
                                });
                            }
                        }
                    }
                }
            }

            for (RailsBankPinStruct test: railsBankPinStruct) {
                if (test.bankB != UTL_VOID) {
                    std::vector<PinML> bankBbyBoard;
                    std::vector<PinML> bankABbyBoard;
                    SplitPinsByBoard(test.bankB,  bankBbyBoard);
                    SplitPinsByBoard(test.bankAB, bankABbyBoard);

                    for (int i = 0; i < bankABbyBoard.size(); i++) {
                        const PinML& testBankB    (bankBbyBoard[i] );
                        const PinML& testBankAB   (bankABbyBoard[i]);
                        const int    numTestBankB (testBankB.GetNumPins());
                        forceVSet.Resize(numTestBankB, 0.0);
                        forceVSet.SetValue(0,  20.0);
                        forceVSet.SetValue(1, -10.0);
                        if (gangFactor < 2) {
                            forceVSet.SetValue(2, 5.0);
                            forceVSet.SetValue(3, 0.0);
                        }
                        if (forceVSet <= forceVMax && forceVSet >= forceVMin) {
                            ss.str(""); ss.clear();
                            ss << "pins "    << testBankB
                               << " forceV " << forceVSet // "[0, -10,  5, 20] "
                               << " in the same bank ";
                            subTestHeader(ss.str());
                            // reset rails to default states
                            VERBOSE(VI.ForceV(pinsA, 0));
                            VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
                            VERBOSE(VI.EnableAutomaticRails(pinsA));
                            VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState(pins)));
                            // force voltage to set rails automatically
                            VERBOSE(VI.ForceV(testBankB, forceVSet));
                            VERBOSE_CHECK(checkClose(testBankAB,  20.0,  VI.GetRailVmax(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkClose(testBankAB, -10.0,  VI.GetRailVmin(testBankAB), PRECISION));
                            VERBOSE_CHECK(checkEqual(testBankAB, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testBankAB)));
                            VERBOSE_CHECK(checkRegister(testBankAB, RAIL_REF_REG_NAME, RAIL_REF,     {
                                {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, 0},
                                {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac( 20.0)},
                                {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(-10.0)},
                            }));
                        }
                    }
                }
            }
        }

        maxTestingForceV =  25.0;
        minTestingForceV = -25.0;
        if (maxTestingForceV <= forceVMax && minTestingForceV >= forceVMin) {
            subTestHeader("Negative tests of forceV interaction with railsV");
            VERBOSE(VI.ForceV(pinsA,   0.0));
            VERBOSE(VI.SetRailsV(pinsA, 25.0, -25.0, VI_RAILS_BALANCED));
            VERBOSE(VI.ForceV(pinsA,  25.0));
            NEGATIVE(VI.SetRailsV(pinsA, Lower(25.0), -25.0)); // generate an error since the existing channels in the bank violate the desired rail setup
            VERBOSE(VI.ForceV(pinsA, -25.0));
            NEGATIVE(VI.SetRailsV(pinsA, 25.0, Higher(-25.0)));  // generate an error since the existing channels in the bank violate the desired rail setup
            VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
            VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
        }

        const double forceVvalue = 35;
        const double forceIvalue = 0.075;
        if (forceVvalue <= forceVMax && forceIvalue <= forceIMax){
            subTestHeader("GCOV: Find a middle point to change Rails");
            VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
            VERBOSE(VI.SetRailsV(pinsA, 20, -20));
            VERBOSE(VI.Force(pinsA, VI_FORCE_I, forceIvalue, forceIvalue, 0.75, -14));
            VERBOSE(VI.EnableAutomaticRails(pinsA));
            VERBOSE(VI.Force(pinsA, VI_FORCE_V, forceVvalue, forceVvalue, 0.06369, -0.01));
        }

        subTestHeader("Restore Defaults");
        VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetClampsI(pins, defClampImax, defClampImin));
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pins));
    }

    VERBOSE(VI.SetConfigIndependent(pinGangableAB));
#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_POWER_COMPLIANCE
//------------------------------------------------------------------------------
// Tests of power compliance
//------------------------------------------------------------------------------
TEST(PowerCompliance)
{
    PrintTestName();

    std::stringstream ss;

    // Rails. To reduce test cases, some rails were commented out.
    const RailsPower defaultRailsPower(0.0, 0.0);
    const RailsPower railsPowerSet[] = { // Note: execution time concerned -> disable some cases.
        RailsPower(0.0,  0.0),
        RailsPower(0.5, -2.5),
        RailsPower(1.0, -2.0),
        RailsPower(1.5, -1.5),
        RailsPower(2.0, -1.0),
        RailsPower(2.5, -0.5),

        RailsPower(0.0, -3.0),
        RailsPower(0.0, -25.0),
        RailsPower(0.0, -45.0),

        RailsPower(3.0,  0.0),
        RailsPower(3.0, -3.0),
        RailsPower(3.0, -25.0),
        RailsPower(3.0, -45.0),

        RailsPower(5.0, -45.0),
        RailsPower(5.0,  0.0),

        RailsPower(15.0,  0.0),
        RailsPower(15.0, -45.0),

        RailsPower(25.0, -45.0),
        RailsPower(25.0, -25.0),
        // RailsPower(25.0, -15.0),
        // RailsPower(25.0, -5.0),
        RailsPower(25.0, -3.0),
        RailsPower(25.0,  0.0),

        RailsPower(45.0,  0.0),
        RailsPower(45.0, -3.0),
        RailsPower(45.0, -45.0),

        RailsPower(100.0, -45.0),
        RailsPower(100.0, -3.0),
        RailsPower(100.0,  0.0),
    };

    const std::vector<double> autoRailsPosFVSet = { 0, 0.5, 0, 1.0, 0.5, 1.5, 2.0, 2.5, 3.0, 2.5, 2.0, 1.5, 1.0, 5.0, 2.0, 10.0, 25.0, 45.0, 25.0, 10.0, 100.0, 25.0, 15.0, 3.0 };
    const std::vector<double> autoRailsNegFVSet = { -0.5, -1.0, -1.5, -2.0, -2.5, -3.0, -2.5, -2.0, -1.5, -5.0, -2.0, -25.0, -45.0, -25.0, -15.0, -5.0, -1.0 };

    const std::tuple<const double, const double> autoRailsClampVSet[] = {
        std::make_tuple(0.0,  0.0),
        std::make_tuple(0.5, -2.5),
        std::make_tuple(1.0, -2.0),
        std::make_tuple(1.5, -1.5),
        std::make_tuple(2.0, -1.0),
        std::make_tuple(2.5, -0.5),

        std::make_tuple(5.0,  0.0),
        std::make_tuple(5.0, -3.0),
        std::make_tuple(5.0, -25.0),
        std::make_tuple(5.0, -45.0),

        std::make_tuple(3.0, -25.0),
        std::make_tuple(3.0, -3.0),
        std::make_tuple(3.0,  0.0),

        std::make_tuple(5.0, -5.0),

        std::make_tuple(15.0, -15.0),

        std::make_tuple(25.0, -45.0),
        std::make_tuple(45.0, -45.0),
        std::make_tuple(25.0, -25.0),
        std::make_tuple(45.0, -25.0),
        std::make_tuple(25.0, -15.0),
        std::make_tuple(45.0, -15.0),
        std::make_tuple(25.0, -3.0),
        std::make_tuple(45.0, -3.0),
        std::make_tuple(25.0,  0.0),
        std::make_tuple(45.0,  0.0),

        std::make_tuple(100.0, -45.0),
        std::make_tuple(100.0, -25.0),
        std::make_tuple(100.0, -3.0),
        std::make_tuple(100.0,  0.0),
    };

    const PinML& pinsMaster (pinGangableAB);

    {
        const PinML&  pins        (pinMainAB);
        const PinML&  pinsA       (pinMainA );
        const PinML&  pinsB       (pinMainB );
        const int     numPins     (pins.GetNumPins() );
        const int     numPinsA    (pinsA.GetNumPins());
        const int     numPinsB    (pinsB.GetNumPins());
        const double& defClampVmax(VI100_DEF_CLAMPV_MAX);
        const double& defClampVmin(VI100_DEF_CLAMPV_MIN);

        // For bank based tests
        const std::vector<PinML> pinsBankA(GetPinsBanks(pinsA, gangFactor));
        const std::vector<PinML> pinsBankB(GetPinsBanks(pinsB, gangFactor));
        const PinML& pinsBank1A   (pinsBankA[0]);
        const PinML& pinsBank1B   (pinsBankB[0]);
        const PinML& pinsBank2A   (pinsBankA[1]);
        const PinML& pinsBank2B   (pinsBankB[1]);
        const int    numPinsBank1A(pinsBank1A.GetNumPins());
        const int    numPinsBank1B(pinsBank1B.GetNumPins());
        const int    numPinsBank2A(pinsBank2A.GetNumPins());
        const int    numPinsBank2B(pinsBank2B.GetNumPins());

        PinML pinsBanksA (pinsBank1A + pinsBank2A  );
        PinML pinsBanksB (pinsBank1B + pinsBank2B  );
        int   numPinsBanksA(pinsBanksA.GetNumPins());
        int   numPinsBanksB(pinsBanksB.GetNumPins());
        if (numPinsBanksA == 0 || numPinsBanksB == 0) {
            pinsBanksA = pinsBankA[2] + pinsBankA[3];
            pinsBanksB = pinsBankB[2] + pinsBankB[3];
            numPinsBanksA = pinsBanksA.GetNumPins();
            numPinsBanksB = pinsBanksB.GetNumPins();
        }

        FloatM1D railsVMaxM1D(numPinsA);
        FloatM1D railsVMinM1D(numPinsA);
        FloatM1D forceVValM1D(numPinsA);
        FloatM1D clampIMaxM1D(numPinsA);
        FloatM1D clampIMinM1D(numPinsA);
        FloatM1D forceIValM1D(numPinsA);
        FloatM1D iRangeM1D   (numPinsA);
        FloatM1D clampVMaxM1D(numPinsA);
        FloatM1D clampVMinM1D(numPinsA);

        const size_t& iRngCount(LTXC::VI100_SUP_LIB::HW_IRANGE_ARRAY_SIZE);
        size_t iRngIndex(iRngCount - 1);

        //--------------------------------------
        // Expert rails mode
        for (auto railsPower : railsPowerSet) {
            double iRange   (0);
            double forceVVal(0);
            double clampVMax(0);
            double clampVMin(0);
            double adjustedClampVMax(0);
            double adjustedClampVMin(0);
            double forceIVal(0);
            double clampIMax(0);
            double clampIMin(0);
            bool   validClampIMax(false);
            bool   validClampIMin(false);
            double iOutMaxQ1(0), iOutMaxQ2(0), iOutMinQ3(0), iOutMinQ4(0), iUpper(0), iLower(0);

            ss.str(""); ss.clear();
            ss << "Expert rails mode with RailVmax " << railsPower.railVMax << " and RailVmin " << railsPower.railVMin << ".";
            subTestHeader(ss.str());

            // Setup rails
            VERBOSE(VI.SetRailsV(pinsA, railsPower.userVMax, railsPower.userVMin));

            //--------------------------------------
            subTestHeader("FV, power compliance");

            //--------------------------------------
            // FV >= 0
            iRange = GetIRangeByIndex(iRngIndex, gangFactor);
            forceVVal = railsPower.railVMax;
            clampIMax = railsPower.GetClampImaxQ1(iRange, gangFactor, validClampIMax);
            clampIMin = railsPower.GetClampIminQ4(iRange, forceVVal, gangFactor, validClampIMin);
            // std::cout << __FILE__ << ", " << __LINE__
            //     << ": iRange " << iRange
            //     << ": validClampIMax " << validClampIMax
            //     << ": validClampIMin " << validClampIMin
            //     << ": clampIMax " << clampIMax
            //     << ": clampIMin " << clampIMin
            //     << std::endl;
            if (!validClampIMax || !validClampIMin) {
                iRange = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                clampIMax = railsPower.GetClampImaxQ1(iRange, gangFactor, validClampIMax);
                clampIMin = railsPower.GetClampIminQ4(iRange, forceVVal, gangFactor, validClampIMin);
                // std::cout << __FILE__ << ", " << __LINE__
                //     << ": iRange " << iRange
                //     << ": clampIMax " << clampIMax
                //     << ": clampIMin " << clampIMin
                //     << std::endl;
            }
            {
                if (iRange < VI.GetClampImax(pinsA)) {
                    VERBOSE(VI.SetClampsI(pinsA, 0, 0));
                }
                // std::cout << __FILE__ << ", " << __LINE__
                //     << ": iRange " << iRange
                //     << ": clampIMax " << clampIMax
                //     << ": clampIMin " << clampIMin
                //     << std::endl;
                VERBOSE(VI.SetMeasureIRange(pinsA, iRange));
                VERBOSE(VI.SetClampsI(pinsA, clampIMax, clampIMin));
                VERBOSE(VI.ForceV(pinsA, forceVVal));
                VERBOSE_CHECK(checkClose(pinsA, forceVVal, VI.GetForceV(pinsA)   , PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, clampIMax, VI.GetClampImax(pinsA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, clampIMin, VI.GetClampImin(pinsA), PRECISION));

                // Negative test
                railsPower.GetExceedingClampIQ14(forceVVal, gangFactor, iRange, iOutMaxQ1, iOutMinQ4);
                {
                    VERBOSE(VI.SetClampsI(pinsA, 0, 0));
                    VERBOSE(VI.SetMeasureIRange(pinsA, iRange));
                    NEGATIVE(VI.SetClampsI(pinsA, iOutMaxQ1, clampIMin)); // report an error: power compliance violation or clampIMax exceeds Irange
                    NEGATIVE(VI.SetClampsI(pinsA, clampIMax, iOutMinQ4)); // report an error: power compliance violation or clampIMax exceeds Irange

                    // Non-scalar negative test
                    FillArrayWith2Values(clampIMaxM1D, 0, numPinsA, clampIMax, iOutMaxQ1);
                    FillArrayWith2Values(clampIMinM1D, 0, numPinsA, clampIMin, iOutMinQ4);
                    NEGATIVE(VI.SetClampsI(pinsA, clampIMaxM1D, clampIMinM1D)); // report an error: power compliance violation or clampIMax exceeds Irange
                }

                // Restore
                if (VI.GetMeasureIRange(pinsA) > VI100_DEF_MEASURE_IRANGE) {
                    VERBOSE(VI.SetClampsI(pinsA, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                    VERBOSE(VI.SetMeasureIRange(pinsA, VI100_DEF_MEASURE_IRANGE));
                }
                else {
                    VERBOSE(VI.SetMeasureIRange(pinsA, VI100_DEF_MEASURE_IRANGE));
                    VERBOSE(VI.SetClampsI(pinsA, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                }
            }

            //--------------------------------------
            // FV < 0
            iRange = GetIRangeByIndex(iRngIndex, gangFactor);
            forceVVal = railsPower.railVMin;
            if (forceVVal < 0) {
                clampIMax = railsPower.GetClampImaxQ2(iRange, forceVVal, gangFactor, validClampIMax);
                clampIMin = railsPower.GetClampIminQ3(iRange, gangFactor, validClampIMin);
                if (!validClampIMax || !validClampIMin) {
                    iRange = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                    clampIMax = railsPower.GetClampImaxQ2(iRange, forceVVal, gangFactor, validClampIMax);
                    clampIMin = railsPower.GetClampIminQ3(iRange, gangFactor, validClampIMin);
                }
                {
                    VERBOSE(VI.ForceV(pinsB, forceVVal));
                    if (iRange < VI.GetClampImax(pinsB)) {
                        VERBOSE(VI.SetClampsI(pinsB, 0, 0));
                    }
                    VERBOSE(VI.SetMeasureIRange(pinsB, iRange));
                    VERBOSE(VI.SetClampsI(pinsB, clampIMax, clampIMin));
                    VERBOSE_CHECK(checkClose(pinsB, forceVVal, VI.GetForceV(pinsB)   , PRECISION));
                    VERBOSE_CHECK(checkClose(pinsB, clampIMax, VI.GetClampImax(pinsB), PRECISION));
                    VERBOSE_CHECK(checkClose(pinsB, clampIMin, VI.GetClampImin(pinsB), PRECISION));

                    // Negative test
                    railsPower.GetExceedingClampIQ23(forceVVal, gangFactor, iRange, iOutMaxQ2, iOutMinQ3);
                    if (!(railsPower.railVMax > 45 && iRange > 5e-3)) { // When EN100=1, the iRange can not be higher than 5mA
                        VERBOSE(VI.SetClampsI(pinsB, 0, 0));
                        VERBOSE(VI.SetMeasureIRange(pinsB, iRange));
                        NEGATIVE(VI.SetClampsI(pinsB, iOutMaxQ2, clampIMin)); // report an error: power compliance violation or clampIMax exceeds Irange
                        NEGATIVE(VI.SetClampsI(pinsB, clampIMax, iOutMinQ3)); // report an error: power compliance violation or clampIMax exceeds Irange

                        // Non-scalar negative test
                        FillArrayWith2Values(clampIMaxM1D, 0, numPinsB, clampIMax, iOutMaxQ2);
                        FillArrayWith2Values(clampIMinM1D, 0, numPinsB, clampIMin, iOutMinQ3);
                        VERBOSE(VI.SetMeasureIRange(pinsB, iRange));
                        NEGATIVE(VI.SetClampsI(pinsB, clampIMaxM1D, clampIMinM1D)); // report an error: power compliance violation or clampIMax exceeds Irange
                    }

                    // Restore
                    if (VI.GetMeasureIRange(pinsB) > VI100_DEF_MEASURE_IRANGE) {
                        VERBOSE(VI.SetClampsI(pinsB, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                        VERBOSE(VI.SetMeasureIRange(pinsB, VI100_DEF_MEASURE_IRANGE));
                    }
                    else {
                        VERBOSE(VI.SetMeasureIRange(pinsB, VI100_DEF_MEASURE_IRANGE));
                        VERBOSE(VI.SetClampsI(pinsB, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                    }
                }
            }

            // Restore defaults
            VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));

            //--------------------------------------
            subTestHeader("FI, power compliance");

            //--------------------------------------
            // FI, setup clampsV
            clampVMax = railsPower.railVMax;
            clampVMin = railsPower.railVMin;
            adjustedClampVMax = ClampsV::GetAdjustedClampVmax(clampVMax);
            adjustedClampVMin = ClampsV::GetAdjustedClampVmin(clampVMin);
            VERBOSE(VI.SetClampsV(pinsA, clampVMax, clampVMin));
            VERBOSE_CHECK(checkClose(pinsA, clampVMax, VI.GetClampVmax(pinsA), PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, clampVMin, VI.GetClampVmin(pinsA), PRECISION));

            // Scalar, FI >= 0
            iUpper = std::min(railsPower.GetIMaxQ1(gangFactor), railsPower.GetIMaxQ2(adjustedClampVMin, gangFactor));
            iRange = PromoteToHardwareFCMIRange(iUpper, gangFactor);
            iOutMaxQ1 = railsPower.GetIOutMaxQ1(iRange, gangFactor);
            iOutMaxQ2 = railsPower.GetIOutMaxQ2(iRange, adjustedClampVMin, gangFactor);
            forceIVal = std::min(iOutMaxQ1, iOutMaxQ2);
            {
                VERBOSE(VI.ForceI(pinsA, forceIVal, iRange));
                VERBOSE_CHECK(checkClose(pinsA, forceIVal, VI.GetForceI(pinsA), PRECISION));
                // Negative test
                NEGATIVE(VI.ForceI(pinsA, RailsPower::HigherIOut(iUpper/gangFactor) * gangFactor, iRange)); // report an error: power compliance violation
                FillArrayWith2Values(forceIValM1D, 0, numPinsA, forceIVal, RailsPower::HigherIOut(iUpper/gangFactor) * gangFactor);
                FillArray(iRangeM1D, {{numPinsA, iRange}});
                NEGATIVE(VI.ForceI(pinsA, forceIValM1D, iRangeM1D)); // report an error: power compliance violation
            }

            // FI < 0
            iLower = std::max(railsPower.GetIMinQ3(gangFactor), railsPower.GetIMinQ4(adjustedClampVMax, gangFactor));
            iRange = PromoteToHardwareFCMIRange(iLower, gangFactor);
            iOutMinQ3 = railsPower.GetIOutMinQ3(iRange, gangFactor);
            iOutMinQ4 = railsPower.GetIOutMinQ4(iRange, adjustedClampVMax, gangFactor);
            forceIVal = std::max(iOutMinQ3, iOutMinQ4);
            {
                VERBOSE(VI.ForceI(pinsB, forceIVal, iRange));
                VERBOSE_CHECK(checkClose(pinsB, forceIVal, VI.GetForceI(pinsB), PRECISION));
                // Negative test
                NEGATIVE(VI.ForceI(pinsB, RailsPower::LowerIOut(iLower/gangFactor) * gangFactor, iRange)); // report an error: power compliance violation
                FillArrayWith2Values(forceIValM1D, 0, numPinsB, forceIVal, RailsPower::LowerIOut(iLower/gangFactor) * gangFactor);
                FillArray(iRangeM1D, {{numPinsB, iRange}});
                NEGATIVE(VI.ForceI(pinsB, forceIValM1D, iRangeM1D)); // report an error: power compliance violation
            }

            // Restore defaults
            VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI));
            VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));

            // next selected iRange
            iRngIndex = (iRngIndex + iRngCount - 1) % iRngCount;
        }

        //--------------------------------------
        // For tests between banks
        clampIMaxM1D.Resize(numPinsBanksA);
        clampIMinM1D.Resize(numPinsBanksA);
        forceVValM1D.Resize(numPinsBanksA);
        iRangeM1D.Resize(numPinsBanksA);
        railsVMaxM1D.Resize(numPinsBanksA);
        railsVMinM1D.Resize(numPinsBanksA);
        UnsignedM1D regRailVPosM1D(numPinsBanksA);
        UnsignedM1D regRailVNegM1D(numPinsBanksA);

        //--------------------------------------
        // Expert rails mode, different rails between banks
        const size_t railsPowerSetSize = sizeof(railsPowerSet) / sizeof(RailsPower);
        size_t i;
        for (i = 0; i < railsPowerSetSize; i += 2) {
            const RailsPower& bank1Rails = railsPowerSet[i];
            const RailsPower& bank2Rails = railsPowerSet[(i + 1) % railsPowerSetSize];
            double iRange1   (0);
            double iRange2   (0);
            double forceVVal1(0);
            double forceVVal2(0);
            double forceIVal1(0);
            double forceIVal2(0);
            double clampIMax1(0);
            double clampIMax2(0);
            double clampIMin1(0);
            double clampIMin2(0);
            double clampVMax1(0);
            double clampVMax2(0);
            double clampVMin1(0);
            double clampVMin2(0);
            double adjustedClampVMax1(0);
            double adjustedClampVMax2(0);
            double adjustedClampVMin1(0);
            double adjustedClampVMin2(0);
            bool   validClampIMax1(false);
            bool   validClampIMax2(false);
            bool   validClampIMin1(false);
            bool   validClampIMin2(false);
            double iUpper1(0), iLower1(0), iUpper2(0), iLower2(0);

            ss.str(""); ss.clear();
            ss << "Expert rails mode with Bank1 RailVmax " << bank1Rails.railVMax << " and RailVmin " << bank1Rails.railVMin << "; Bank2 RailVmax " << bank2Rails.railVMax << " and RailVmin " << bank2Rails.railVMin << ".";
            subTestHeader(ss.str());

            FillArrayWithBank(pinsBanksA, railsVMaxM1D, { bank1Rails.userVMax, bank2Rails.userVMax });
            FillArrayWithBank(pinsBanksA, railsVMinM1D, { bank1Rails.userVMin, bank2Rails.userVMin });
            // Before executing SetRailsV, we have to make sure ClampsV range is less than SetRailsV.
            VERBOSE(VI.SetClampsV(pinsA, 0.0, 0.0));
            VERBOSE(VI.SetRailsV(pinsBanksA, railsVMaxM1D, railsVMinM1D));

            //--------------------------------------
            // FV >= 0
            iRange1 = GetIRangeByIndex(iRngIndex, gangFactor);
            iRange2 = GetIRangeByIndex(iRngIndex, gangFactor);
            forceVVal1 = bank1Rails.railVMax;
            forceVVal2 = bank2Rails.railVMax;
            clampIMax1 = bank1Rails.GetClampImaxQ1(iRange1, gangFactor, validClampIMax1);
            clampIMax2 = bank2Rails.GetClampImaxQ1(iRange2, gangFactor, validClampIMax2);
            clampIMin1 = bank1Rails.GetClampIminQ4(iRange1, forceVVal1, gangFactor, validClampIMin1);
            clampIMin2 = bank2Rails.GetClampIminQ4(iRange2, forceVVal2, gangFactor, validClampIMin2);
            if (!validClampIMax1 || !validClampIMin1) {
                iRange1 = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                clampIMax1 = bank1Rails.GetClampImaxQ1(iRange1, gangFactor, validClampIMax1);
                clampIMin1 = bank1Rails.GetClampIminQ4(iRange1, forceVVal1, gangFactor, validClampIMin1);
            }
            if (!validClampIMax2 || !validClampIMin2) {
                iRange2 = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                clampIMax2 = bank2Rails.GetClampImaxQ1(iRange2, gangFactor, validClampIMax2);
                clampIMin2 = bank2Rails.GetClampIminQ4(iRange2, forceVVal2, gangFactor, validClampIMin2);
            }
            FillArrayWithBank(pinsBanksA, iRangeM1D,    { iRange1,    iRange2    });
            FillArrayWithBank(pinsBanksA, forceVValM1D, { forceVVal1, forceVVal2 });
            FillArrayWithBank(pinsBanksA, clampIMaxM1D, { clampIMax1, clampIMax2 });
            FillArrayWithBank(pinsBanksA, clampIMinM1D, { clampIMin1, clampIMin2 });
            {
                if (iRangeM1D < VI.GetClampImax(pinsBanksA)) {
                    VERBOSE(VI.SetClampsI(pinsBanksA, 0, 0));
                }
                VERBOSE(VI.SetMeasureIRange(pinsBanksA, iRangeM1D));
                VERBOSE(VI.SetClampsI(pinsBanksA, clampIMaxM1D, clampIMinM1D));
                VERBOSE(VI.ForceV(pinsBanksA, forceVValM1D));
                VERBOSE_CHECK(checkClose(pinsBanksA, forceVValM1D, VI.GetForceV(pinsBanksA)   , PRECISION));
                VERBOSE_CHECK(checkClose(pinsBanksA, clampIMaxM1D, VI.GetClampImax(pinsBanksA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsBanksA, clampIMinM1D, VI.GetClampImin(pinsBanksA), PRECISION));

                // Negative test
                bank1Rails.GetExceedingClampIQ14(forceVVal1, gangFactor, iRange1, clampIMax1, clampIMin1);
                bank2Rails.GetExceedingClampIQ14(forceVVal2, gangFactor, iRange2, clampIMax2, clampIMin2);
                FillArrayWithBank(pinsBanksA, clampIMaxM1D, { clampIMax1, clampIMax2 });
                FillArrayWithBank(pinsBanksA, clampIMinM1D, { clampIMin1, clampIMin2 });
                VERBOSE(VI.SetClampsI(pinsBanksA, 0, 0));
                VERBOSE(VI.SetMeasureIRange(pinsBanksA, iRangeM1D));
                NEGATIVE(VI.SetClampsI(pinsBanksA, clampIMaxM1D, clampIMinM1D)); // report an error: power compliance violation or clampIMax exceeds Irange

                // Restore
                VERBOSE(VI.ForceV(pinsBanksA, VI100_DEF_FORCEV));
                if (VI.GetMeasureIRange(pinsBanksA) > VI100_DEF_MEASURE_IRANGE) {
                    VERBOSE(VI.SetClampsI(pinsBanksA, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                    VERBOSE(VI.SetMeasureIRange(pinsBanksA, VI100_DEF_MEASURE_IRANGE));
                }
                else {
                    VERBOSE(VI.SetMeasureIRange(pinsBanksA, VI100_DEF_MEASURE_IRANGE));
                    VERBOSE(VI.SetClampsI(pinsBanksA, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                }
            }

            //--------------------------------------
            // FV < 0
            iRange1 = GetIRangeByIndex(iRngIndex, gangFactor);
            iRange2 = GetIRangeByIndex(iRngIndex, gangFactor);
            forceVVal1 = bank1Rails.railVMin;
            forceVVal2 = bank2Rails.railVMin;
            clampIMax1 = bank1Rails.GetClampImaxQ2(iRange1, forceVVal1, gangFactor, validClampIMax1);
            clampIMax2 = bank2Rails.GetClampImaxQ2(iRange2, forceVVal2, gangFactor, validClampIMax2);
            clampIMin1 = bank1Rails.GetClampIminQ3(iRange1, gangFactor, validClampIMin1);
            clampIMin2 = bank2Rails.GetClampIminQ3(iRange2, gangFactor, validClampIMin2);
            if (!validClampIMax1 || !validClampIMin1) {
                iRange1 = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                clampIMax1 = bank1Rails.GetClampImaxQ2(iRange1, forceVVal1, gangFactor, validClampIMax1);
                clampIMin1 = bank1Rails.GetClampIminQ3(iRange1, gangFactor, validClampIMin1);
            }
            if (!validClampIMax2 || !validClampIMin2) {
                iRange2 = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                clampIMax2 = bank2Rails.GetClampImaxQ2(iRange2, forceVVal2, gangFactor, validClampIMax2);
                clampIMin2 = bank2Rails.GetClampIminQ3(iRange2, gangFactor, validClampIMin2);
            }
            if (forceVVal1 < 0 && forceVVal2 < 0) {
                FillArrayWithBank(pinsBanksB, iRangeM1D,    { iRange1,    iRange2    });
                FillArrayWithBank(pinsBanksB, forceVValM1D, { forceVVal1, forceVVal2 });
                FillArrayWithBank(pinsBanksB, clampIMaxM1D, { clampIMax1, clampIMax2 });
                FillArrayWithBank(pinsBanksB, clampIMinM1D, { clampIMin1, clampIMin2 });
                {
                    VERBOSE(VI.ForceV(pinsBanksB, forceVValM1D));
                    if (iRangeM1D < VI.GetClampImax(pinsBanksB)) {
                        VERBOSE(VI.SetClampsI(pinsBanksB, 0, 0));
                    }
                    VERBOSE(VI.SetMeasureIRange(pinsBanksB, iRangeM1D));
                    VERBOSE(VI.SetClampsI(pinsBanksB, clampIMaxM1D, clampIMinM1D));
                    VERBOSE_CHECK(checkClose(pinsBanksB, forceVValM1D, VI.GetForceV(pinsBanksB)   , PRECISION));
                    VERBOSE_CHECK(checkClose(pinsBanksB, clampIMaxM1D, VI.GetClampImax(pinsBanksB), PRECISION));
                    VERBOSE_CHECK(checkClose(pinsBanksB, clampIMinM1D, VI.GetClampImin(pinsBanksB), PRECISION));

                    // Negative test
                    bank1Rails.GetExceedingClampIQ23(forceVVal1, gangFactor, iRange1, clampIMax1, clampIMin1);
                    bank2Rails.GetExceedingClampIQ23(forceVVal2, gangFactor, iRange2, clampIMax2, clampIMin2);
                    FillArrayWithBank(pinsBanksB, clampIMaxM1D, { clampIMax1, clampIMax2 });
                    FillArrayWithBank(pinsBanksB, clampIMinM1D, { clampIMin1, clampIMin2 });
                    {
                        VERBOSE(VI.SetClampsI(pinsBanksB, 0, 0));
                        VERBOSE(VI.SetMeasureIRange(pinsBanksB, iRangeM1D));
                        NEGATIVE(VI.SetClampsI(pinsBanksB, clampIMaxM1D, clampIMinM1D)); // report an error: power compliance violation or clampIMax exceeds Irange
                    }

                    // Restore
                    VERBOSE(VI.ForceV(pinsBanksA, VI100_DEF_FORCEV));
                    if (VI.GetMeasureIRange(pinsBanksB) > VI100_DEF_MEASURE_IRANGE) {
                        VERBOSE(VI.SetClampsI(pinsBanksB, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                        VERBOSE(VI.SetMeasureIRange(pinsBanksB, VI100_DEF_MEASURE_IRANGE));
                    }
                    else {
                        VERBOSE(VI.SetMeasureIRange(pinsBanksB, VI100_DEF_MEASURE_IRANGE));
                        VERBOSE(VI.SetClampsI(pinsBanksB, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                    }
                }
            }

            // Restore defaults
            VERBOSE(VI.SetMeasureVRange(pinsBanksA, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.ForceI          (pinsBanksA, VI100_DEF_FORCEI));
            VERBOSE(VI.ForceV          (pinsBanksA, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsBanksA, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetClampsV      (pinsBanksA, defClampVmax, defClampVmin));

            //--------------------------------------
            // FI, setup clampsV
            clampVMax1 = bank1Rails.railVMax;
            clampVMin1 = bank1Rails.railVMin;
            clampVMax2 = bank2Rails.railVMax;
            clampVMin2 = bank2Rails.railVMin;
            adjustedClampVMax1 = ClampsV::GetAdjustedClampVmax(clampVMax1);
            adjustedClampVMin1 = ClampsV::GetAdjustedClampVmin(clampVMin1);
            adjustedClampVMax2 = ClampsV::GetAdjustedClampVmax(clampVMax2);
            adjustedClampVMin2 = ClampsV::GetAdjustedClampVmin(clampVMin2);
            FillArrayWithBank(pinsBanksA, clampVMaxM1D, { clampVMax1, clampVMax2 });
            FillArrayWithBank(pinsBanksA, clampVMinM1D, { clampVMin1, clampVMin2 });
            VERBOSE(VI.SetClampsV(pinsBanksA, clampVMaxM1D, clampVMinM1D));
            VERBOSE_CHECK(checkClose(pinsBanksA, clampVMaxM1D, VI.GetClampVmax(pinsBanksA), PRECISION));
            VERBOSE_CHECK(checkClose(pinsBanksA, clampVMinM1D, VI.GetClampVmin(pinsBanksA), PRECISION));

            // FI >= 0
            iUpper1 = std::min(bank1Rails.GetIMaxQ1(gangFactor), bank1Rails.GetIMaxQ2(adjustedClampVMin1, gangFactor));
            iUpper2 = std::min(bank2Rails.GetIMaxQ1(gangFactor), bank2Rails.GetIMaxQ2(adjustedClampVMin2, gangFactor));
            iRange1 = PromoteToHardwareFCMIRange(iUpper1, gangFactor);
            iRange2 = PromoteToHardwareFCMIRange(iUpper2, gangFactor);
            forceIVal1 = std::min(bank1Rails.GetIOutMaxQ1(iRange1, gangFactor), bank1Rails.GetIOutMaxQ2(iRange1, adjustedClampVMin1, gangFactor));
            forceIVal2 = std::min(bank2Rails.GetIOutMaxQ1(iRange2, gangFactor), bank2Rails.GetIOutMaxQ2(iRange2, adjustedClampVMin2, gangFactor));
            {
                FillArrayWithBank(pinsBanksA, forceIValM1D, { forceIVal1, forceIVal2 });
                FillArrayWithBank(pinsBanksA, iRangeM1D,    { iRange1,    iRange2    });
                VERBOSE(VI.ForceI(pinsBanksA, forceIValM1D, iRangeM1D));
                VERBOSE_CHECK(checkClose(pinsBanksA, forceIValM1D, VI.GetForceI(pinsBanksA), PRECISION));

                // Negative Test
                FillArrayWithBank(pinsBanksA, forceIValM1D, { RailsPower::HigherIOut(iUpper1/gangFactor) * gangFactor, RailsPower::HigherIOut(iUpper2/gangFactor) * gangFactor });
                NEGATIVE(VI.ForceI(pinsBanksA, forceIValM1D, iRangeM1D)); // report an error: power compliance violation
            }

            // FI < 0
            iLower1 = std::max(bank1Rails.GetIMinQ3(gangFactor), bank1Rails.GetIMinQ4(adjustedClampVMax1, gangFactor));
            iLower2 = std::max(bank2Rails.GetIMinQ3(gangFactor), bank2Rails.GetIMinQ4(adjustedClampVMax2, gangFactor));
            iRange1 = PromoteToHardwareFCMIRange(iLower1, gangFactor);
            iRange2 = PromoteToHardwareFCMIRange(iLower2, gangFactor);
            forceIVal1 = std::max(bank1Rails.GetIOutMinQ3(iRange1, gangFactor), bank1Rails.GetIOutMinQ4(iRange1, adjustedClampVMax1, gangFactor));
            forceIVal2 = std::max(bank2Rails.GetIOutMinQ3(iRange2, gangFactor), bank2Rails.GetIOutMinQ4(iRange2, adjustedClampVMax2, gangFactor));
            {
                FillArrayWithBank(pinsBanksB, forceIValM1D, { forceIVal1, forceIVal2 });
                FillArrayWithBank(pinsBanksB, iRangeM1D,    { iRange1,    iRange2    });
                VERBOSE(VI.ForceI(pinsBanksB, forceIValM1D, iRangeM1D));
                VERBOSE_CHECK(checkClose(pinsBanksB, forceIValM1D, VI.GetForceI(pinsBanksB), PRECISION));

                // Negative Test
                FillArrayWithBank(pinsBanksB, forceIValM1D, { RailsPower::LowerIOut(iLower1/gangFactor) * gangFactor, RailsPower::LowerIOut(iLower2/gangFactor) * gangFactor });
                NEGATIVE(VI.ForceI(pinsBanksB, forceIValM1D, iRangeM1D)); // report an error: power compliance violation
            }

            // Restore defaults
            VERBOSE(VI.ForceI(pinsBanksB, VI100_DEF_FORCEI));
            VERBOSE(VI.ForceV(pinsBanksB, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsBanksB, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetClampsV(pinsBanksB, defClampVmax, defClampVmin));
            // next selected iRange
            iRngIndex = (iRngIndex + iRngCount - 1) % iRngCount;
        }

        // restore back to default
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pins));

        //--------------------------------------
        // For tests of all pins
        clampIMaxM1D.Resize(numPinsA);
        clampIMinM1D.Resize(numPinsA);
        forceVValM1D.Resize(numPinsA);
        iRangeM1D.Resize(numPinsA);
        railsVMaxM1D.Resize(numPinsA);
        railsVMinM1D.Resize(numPinsA);

        //--------------------------------------
        // Automatic rails mode, FV >= 0
        subTestHeader("Automatic rails mode, FV >= 0");
        // TimeOptimizationAutoRailsPower previousRailsPower = defaultRailsPower;
        HybridAutoRailsPower previousRailsPower = defaultRailsPower;
        iRngIndex = iRngCount - 1;
        for (const double forceVVal : autoRailsPosFVSet) {
            ss.str(""); ss.clear();
            ss << "FV = " << forceVVal;
            subTestHeader(ss.str());

            // const TimeOptimizationAutoRailsPower railsPower(previousRailsPower, forceVVal);
            HybridAutoRailsPower railsPower(previousRailsPower, forceVVal);
            double iRange(GetIRangeByIndex(iRngIndex, gangFactor));
            bool   validClampIMax(false);
            bool   validClampIMin(false);
            double clampIMax(railsPower.GetClampImaxQ1(iRange, gangFactor, validClampIMax));
            double clampIMin(railsPower.GetClampIminQ4(iRange, forceVVal, gangFactor, validClampIMin));
            // std::cout << __FILE__ << ", " << __LINE__
            //     << ": iRange " << iRange
            //     << ": validClampIMax " << validClampIMax
            //     << ": validClampIMin " << validClampIMin
            //     << ": clampIMax " << clampIMax
            //     << ": clampIMin " << clampIMin
            //     << std::endl;
            if (!validClampIMax || !validClampIMin) {
                iRange = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                clampIMax = railsPower.GetClampImaxQ1(iRange, gangFactor, validClampIMax);
                clampIMin = railsPower.GetClampIminQ4(iRange, forceVVal, gangFactor, validClampIMin);
                // std::cout << __FILE__ << ", " << __LINE__
                //     << ": recalculate iRange " << iRange
                //     << ": clampIMax " << clampIMax
                //     << ": clampIMin " << clampIMin
                //     << std::endl;
            }
            if (railsPower.TryToGetHigherCurrent(iRange, forceVVal, gangFactor)) {
                clampIMax = railsPower.GetClampImaxQ1(iRange, gangFactor, validClampIMax);
                clampIMin = railsPower.GetClampIminQ4(iRange, forceVVal, gangFactor, validClampIMin);
                // std::cout << __FILE__ << ", " << __LINE__
                //     << ": get higher iRange " << iRange
                //     << ": clampIMax " << clampIMax
                //     << ": clampIMin " << clampIMin
                //     << std::endl;
            }
            {
                previousRailsPower = railsPower;
                if (iRange < VI.GetClampImax(pinsA)) {
                    VERBOSE(VI.SetClampsI(pinsA, 0, 0));
                }
                // std::cout << __FILE__ << ", " << __LINE__
                //     << ": iRange " << iRange
                //     << ": clampIMax " << clampIMax
                //     << ": clampIMin " << clampIMin
                //     << ", forceVVal " << forceVVal
                //     << ", expected railVMax " << railsPower.railVMax
                //     << ", expected railVMin " << railsPower.railVMin
                //     << std::endl;
                VERBOSE(VI.SetMeasureIRange(pinsA, iRange));
                VERBOSE(VI.ForceV(pinsA, forceVVal));
                VERBOSE(VI.SetClampsI(pinsA, clampIMax, clampIMin));
                VERBOSE_CHECK(checkClose(pinsA, forceVVal, VI.GetForceV(pinsA)   , PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, clampIMax, VI.GetClampImax(pinsA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, clampIMin, VI.GetClampImin(pinsA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, railsPower.railVMax, VI.GetRailVmax(pinsA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, railsPower.railVMin, VI.GetRailVmin(pinsA), PRECISION));

                // Negative test
                HybridAutoRailsPower negRailsPower(railsPower);
                double iUpper = negRailsPower.GetIMaxQ1(gangFactor);
                double iLower = negRailsPower.GetIMinQ4(forceVVal, gangFactor);
                double iOutMaxQ1 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, iRange, gangFactor), true) * gangFactor;
                double iOutMinQ4 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, iRange, gangFactor), true) * gangFactor;
                const double newIrange = std::max(PromoteToHardwareFCMIRange(iOutMaxQ1, gangFactor, true), PromoteToHardwareFCMIRange(iOutMinQ4, gangFactor, true));
                if (newIrange > iRange && ClampsI::GetAdjustedClampImax(0, newIrange) <= iUpper && ClampsI::GetAdjustedClampImin(0, newIrange) >= iLower) {
                    iRange = newIrange;
                    iOutMaxQ1 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, iRange, gangFactor), true) * gangFactor;
                    iOutMinQ4 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, iRange, gangFactor), true) * gangFactor;
                    if (negRailsPower.TryToGetHigherCurrent(iRange, forceVVal, gangFactor)) {
                        iUpper = negRailsPower.GetIMaxQ1(gangFactor);
                        iLower = negRailsPower.GetIMinQ4(forceVVal, gangFactor);
                        iOutMaxQ1 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, iRange, gangFactor), true) * gangFactor;
                        iOutMinQ4 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, iRange, gangFactor), true) * gangFactor;
                    }
                }

                if (iOutMaxQ1 > iUpper && iOutMinQ4 < iLower) {
                    VERBOSE(VI.SetClampsI(pinsA, 0, 0));
                    VERBOSE(VI.SetMeasureIRange(pinsA, iRange));
                    NEGATIVE(VI.SetClampsI(pinsA, iOutMaxQ1, clampIMin)); // report an error: power compliance violation or clampIMax exceeds Irange
                    NEGATIVE(VI.SetClampsI(pinsA, clampIMax, iOutMinQ4)); // report an error: power compliance violation or clampIMax exceeds Irange

                    // Non-scalar negative test
                    FillArrayWith2Values(clampIMaxM1D, 0, numPinsA, clampIMax, iOutMaxQ1);
                    FillArrayWith2Values(clampIMinM1D, 0, numPinsA, clampIMin, iOutMinQ4);
                    NEGATIVE(VI.SetClampsI(pinsA, clampIMaxM1D, clampIMinM1D)); // report an error: power compliance violation or clampIMax exceeds Irange
                }

                // Restore
                if (VI.GetMeasureIRange(pinsA) > VI100_DEF_MEASURE_IRANGE) {
                    VERBOSE(VI.SetClampsI(pinsA, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                    VERBOSE(VI.SetMeasureIRange(pinsA, VI100_DEF_MEASURE_IRANGE));
                }
                else {
                    VERBOSE(VI.SetMeasureIRange(pinsA, VI100_DEF_MEASURE_IRANGE));
                    VERBOSE(VI.SetClampsI(pinsA, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                }
            }

            // Restore defaults
            VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));

            // next selected iRange
            iRngIndex = (iRngIndex + iRngCount - 1) % iRngCount;
        }

        //--------------------------------------
        // Automatic rails mode, FV < 0
        subTestHeader("Automatic rails mode, FV < 0");
        // previousRailsPower = defaultRailsPower;
        iRngIndex = iRngCount - 1;
        for (auto forceVVal : autoRailsNegFVSet) {
            ss.str(""); ss.clear();
            ss << "FV = " << forceVVal;
            subTestHeader(ss.str());

            // const TimeOptimizationAutoRailsPower railsPower(previousRailsPower, forceVVal);
            HybridAutoRailsPower railsPower(previousRailsPower, forceVVal);
            double iRange(GetIRangeByIndex(iRngIndex, gangFactor));
            bool   validClampIMax(false);
            bool   validClampIMin(false);
            double clampIMax(railsPower.GetClampImaxQ2(iRange, forceVVal, gangFactor, validClampIMax));
            double clampIMin(railsPower.GetClampIminQ3(iRange, gangFactor, validClampIMin));
            if (!validClampIMax || !validClampIMin) {
                iRange = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                clampIMax = railsPower.GetClampImaxQ2(iRange, forceVVal, gangFactor, validClampIMax);
                clampIMin = railsPower.GetClampIminQ3(iRange, gangFactor, validClampIMin);
            }
            if (railsPower.TryToGetHigherCurrent(iRange, forceVVal, gangFactor)) {
                clampIMax = railsPower.GetClampImaxQ2(iRange, forceVVal, gangFactor, validClampIMax);
                clampIMin = railsPower.GetClampIminQ3(iRange, gangFactor, validClampIMin);
            }
            {
                previousRailsPower = railsPower;
                if (iRange < VI.GetClampImax(pinsB)) {
                    VERBOSE(VI.SetClampsI(pinsB, 0, 0));
                }
                VERBOSE(VI.SetMeasureIRange(pinsB, iRange));
                VERBOSE(VI.ForceV(pinsB, forceVVal));
                VERBOSE(VI.SetClampsI(pinsB, clampIMax, clampIMin));
                VERBOSE_CHECK(checkClose(pinsB, forceVVal, VI.GetForceV(pinsB)   , PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, clampIMax, VI.GetClampImax(pinsB), PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, clampIMin, VI.GetClampImin(pinsB), PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, railsPower.railVMax, VI.GetRailVmax(pinsB), PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, railsPower.railVMin, VI.GetRailVmin(pinsB), PRECISION));

                // Negative test
                HybridAutoRailsPower negRailsPower(railsPower);
                double iUpper = negRailsPower.GetIMaxQ2(forceVVal, gangFactor);
                double iLower = negRailsPower.GetIMinQ3(gangFactor);
                double iOutMaxQ2 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, iRange, gangFactor), true) * gangFactor;
                double iOutMinQ3 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, iRange, gangFactor), true) * gangFactor;
                const double newIrange = std::max(PromoteToHardwareFCMIRange(iOutMaxQ2, gangFactor, true), PromoteToHardwareFCMIRange(iOutMinQ3, gangFactor, true));
                if (newIrange > iRange && ClampsI::GetAdjustedClampImax(0, newIrange) <= iUpper && ClampsI::GetAdjustedClampImin(0, newIrange) >= iLower) {
                    iRange = newIrange;
                    iOutMaxQ2 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, iRange, gangFactor), true) * gangFactor;
                    iOutMinQ3 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, iRange, gangFactor), true) * gangFactor;
                    if (negRailsPower.TryToGetHigherCurrent(iRange, forceVVal, gangFactor)) {
                        iUpper = negRailsPower.GetIMaxQ2(gangFactor, gangFactor);
                        iLower = negRailsPower.GetIMinQ3(forceVVal);
                        iOutMaxQ2 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, iRange, gangFactor), true) * gangFactor;
                        iOutMinQ3 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, iRange, gangFactor), true) * gangFactor;
                    }
                }

                {
                    VERBOSE(VI.SetClampsI(pinsB, 0, 0));
                    VERBOSE(VI.SetMeasureIRange(pinsB, iRange));
                    NEGATIVE(VI.SetClampsI(pinsB, iOutMaxQ2, clampIMin)); // report an error: power compliance violation or clampIMax exceeds Irange
                    NEGATIVE(VI.SetClampsI(pinsB, clampIMax, iOutMinQ3)); // report an error: power compliance violation or clampIMax exceeds Irange

                    // Non-scalar negative test
                    FillArrayWith2Values(clampIMaxM1D, 0, numPinsB, clampIMax, iOutMaxQ2);
                    FillArrayWith2Values(clampIMinM1D, 0, numPinsB, clampIMin, iOutMinQ3);
                    NEGATIVE(VI.SetClampsI(pinsB, clampIMaxM1D, clampIMinM1D)); // report an error: power compliance violation or clampIMax exceeds Irange
                }

                // Restore
                if (VI.GetMeasureIRange(pinsB) > VI100_DEF_MEASURE_IRANGE) {
                    VERBOSE(VI.SetClampsI(pinsB, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                    VERBOSE(VI.SetMeasureIRange(pinsB, VI100_DEF_MEASURE_IRANGE));
                }
                else {
                    VERBOSE(VI.SetMeasureIRange(pinsB, VI100_DEF_MEASURE_IRANGE));
                    VERBOSE(VI.SetClampsI(pinsB, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                }
            }

            // Restore defaults
            VERBOSE(VI.ForceV(pinsB, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsB, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetMeasureVRange(pinsB, VI100_DEF_MEASURE_VRANGE));

            // next selected iRange
            iRngIndex = (iRngIndex + iRngCount - 1) % iRngCount;
        }

        // restore back to default
        VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI));
        VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV));
        VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pins));

        //--------------------------------------
        // Automatic rails mode, FI
        subTestHeader("Automatic rails mode, FI");
        previousRailsPower = defaultRailsPower;
        for (const auto &clampsV : autoRailsClampVSet) {
            const double clampVMax(std::get<0>(clampsV));
            const double clampVMin(std::get<1>(clampsV));
            const double adjustedClampVMax(ClampsV::GetAdjustedClampVmax(clampVMax));
            const double adjustedClampVMin(ClampsV::GetAdjustedClampVmin(clampVMin));
            HybridAutoRailsPower railsPower(previousRailsPower, clampVMax, clampVMin);

            ss.str(""); ss.clear();
            ss << "ClampVMax = " << clampVMax << "; ClampVMin = " << clampVMin;
            subTestHeader(ss.str());

            double iRange;
            double forceIVal(0);
            double iOutMaxQ1(0), iOutMaxQ2(0), iOutMinQ3(0), iOutMinQ4(0), iUpper(0), iLower(0);

            VERBOSE(VI.SetClampsV(pinsA, clampVMax, clampVMin));
            VERBOSE_CHECK(checkClose(pinsA, clampVMax, VI.GetClampVmax(pinsA), PRECISION));
            VERBOSE_CHECK(checkClose(pinsA, clampVMin, VI.GetClampVmin(pinsA), PRECISION));

            // Scalar, FI >= 0
            iUpper = std::min(railsPower.GetIMaxQ1(gangFactor), railsPower.GetIMaxQ2(clampVMin, gangFactor));
            iRange = PromoteToHardwareFCMIRange(iUpper, gangFactor, true);
            if (railsPower.TryToGetHigherPosCurrent(iRange, clampVMax, clampVMin, gangFactor)) {
                iUpper = std::min(railsPower.GetIMaxQ1(gangFactor), railsPower.GetIMaxQ2(clampVMin, gangFactor));
            }
            iOutMaxQ1 = railsPower.GetIOutMaxQ1(iRange, gangFactor);
            iOutMaxQ2 = railsPower.GetIOutMaxQ2(iRange, adjustedClampVMin, gangFactor);
            forceIVal = std::min(iOutMaxQ1, iOutMaxQ2);
            {
                VERBOSE(VI.ForceI(pinsA, forceIVal, iRange));
                VERBOSE_CHECK(checkClose(pinsA, forceIVal, VI.GetForceI(pinsA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, railsPower.railVMax, VI.GetRailVmax(pinsA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, railsPower.railVMin, VI.GetRailVmin(pinsA), PRECISION));
                // Negative test
                NEGATIVE(VI.ForceI(pinsA, RailsPower::HigherIOut(iUpper/gangFactor, true) * gangFactor, iRange)); // report an error: power compliance violation
                FillArrayWith2Values(forceIValM1D, 0, numPinsA, forceIVal, RailsPower::HigherIOut(iUpper/gangFactor, true) * gangFactor);
                FillArray(iRangeM1D, {{numPinsA, iRange}});
                NEGATIVE(VI.ForceI(pinsA, forceIValM1D, iRangeM1D)); // report an error: power compliance violation
            }

            // Scalar, FI <= 0
            iLower = std::max(railsPower.GetIMinQ3(gangFactor), railsPower.GetIMinQ4(adjustedClampVMax, gangFactor));
            iRange = PromoteToHardwareFCMIRange(iLower, gangFactor, true);
            if (railsPower.TryToGetLowerNegCurrent(iRange, clampVMax, clampVMin, gangFactor)) {
                iLower = std::max(railsPower.GetIMinQ3(gangFactor), railsPower.GetIMinQ4(adjustedClampVMax, gangFactor));
            }
            iOutMinQ3 = railsPower.GetIOutMinQ3(iRange, gangFactor);
            iOutMinQ4 = railsPower.GetIOutMinQ4(iRange, adjustedClampVMax, gangFactor);
            forceIVal = std::max(iOutMinQ3, iOutMinQ4);
            {
                VERBOSE(VI.ForceI(pinsB, forceIVal, iRange));
                VERBOSE_CHECK(checkClose(pinsB, forceIVal, VI.GetForceI(pinsB), PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, railsPower.railVMax, VI.GetRailVmax(pinsB), PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, railsPower.railVMin, VI.GetRailVmin(pinsB), PRECISION));
                // Negative test
                NEGATIVE(VI.ForceI(pinsB, RailsPower::LowerIOut(iLower/gangFactor, true) * gangFactor, iRange)); // report an error: power compliance violation
                FillArrayWith2Values(forceIValM1D, 0, numPinsB, forceIVal, RailsPower::LowerIOut(iLower/gangFactor, true) * gangFactor);
                FillArray(iRangeM1D, {{numPinsB, iRange}});
                NEGATIVE(VI.ForceI(pinsB, forceIValM1D, iRangeM1D)); // report an error: power compliance violation
            }

            // Restore defaults
            VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI));
            VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetClampsV(pinsA, defClampVmax, defClampVmin));

            // next
            previousRailsPower = railsPower;
        }

        // restore back to default
        VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pins));

        //--------------------------------------
        // For tests between banks
        clampIMaxM1D.Resize(numPinsBanksA);
        clampIMinM1D.Resize(numPinsBanksA);
        forceVValM1D.Resize(numPinsBanksA);
        iRangeM1D.Resize(numPinsBanksA);
        railsVMaxM1D.Resize(numPinsBanksA);
        railsVMinM1D.Resize(numPinsBanksA);

        //--------------------------------------
        // Automatic rails mode, FV, different rails between banks
        const size_t autoRailsPosFVSetSize = autoRailsPosFVSet.size();
        const size_t autoRailsNegFVSetSize = autoRailsNegFVSet.size();
        const size_t minAutoRailsFVSetSize = std::min(autoRailsPosFVSetSize, autoRailsNegFVSetSize);
        // TimeOptimizationAutoRailsPower previousBank1Rails = defaultRailsPower;
        // TimeOptimizationAutoRailsPower previousBank2Rails = defaultRailsPower;
        HybridAutoRailsPower previousBank1Rails = defaultRailsPower;
        HybridAutoRailsPower previousBank2Rails = defaultRailsPower;
        iRngIndex = iRngCount - 1;
        unsigned caseIndex(0);
        for (i = 0; i < minAutoRailsFVSetSize; ++i) {
            const double& forceVVal1(autoRailsPosFVSet[i]);
            const double& forceVVal2(autoRailsNegFVSet[i]);
            HybridAutoRailsPower bank1Rails(previousBank1Rails, forceVVal1);
            HybridAutoRailsPower bank2Rails(previousBank2Rails, forceVVal2);
            double iRange1(GetIRangeByIndex(iRngIndex, gangFactor));
            double iRange2(GetIRangeByIndex(iRngIndex, gangFactor));
            bool   validClampIMax1(false);
            bool   validClampIMax2(false);
            bool   validClampIMin1(false);
            bool   validClampIMin2(false);
            double clampIMax1(bank1Rails.GetClampImaxQ1(iRange1, gangFactor, validClampIMax1));
            double clampIMax2(bank2Rails.GetClampImaxQ2(iRange2, forceVVal2, gangFactor, validClampIMax2));
            double clampIMin1(bank1Rails.GetClampIminQ4(iRange1, forceVVal1, gangFactor, validClampIMin1));
            double clampIMin2(bank2Rails.GetClampIminQ3(iRange2, gangFactor, validClampIMin2));
            if (!validClampIMax1 || !validClampIMin1) {
                iRange1 = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                clampIMax1 = bank1Rails.GetClampImaxQ1(iRange1, gangFactor, validClampIMax1);
                clampIMin1 = bank1Rails.GetClampIminQ4(iRange1, forceVVal1, gangFactor, validClampIMin1);
            }
            if (bank1Rails.TryToGetHigherCurrent(iRange1, forceVVal1, gangFactor)) {
                clampIMax1 = bank1Rails.GetClampImaxQ1(iRange1, gangFactor, validClampIMax1);
                clampIMin1 = bank1Rails.GetClampIminQ4(iRange1, forceVVal1, gangFactor, validClampIMin1);
            }
            if (!validClampIMax2 || !validClampIMin2) {
                iRange2 = GetIRangeByIndex(iRngIndex - 1, gangFactor);
                clampIMax2 = bank2Rails.GetClampImaxQ2(iRange2, forceVVal2, gangFactor, validClampIMax2);
                clampIMin2 = bank2Rails.GetClampIminQ3(iRange2, gangFactor, validClampIMin2);
            }
            if (bank2Rails.TryToGetHigherCurrent(iRange2, forceVVal2, gangFactor)) {
                clampIMax2 = bank2Rails.GetClampImaxQ2(iRange2, forceVVal2, gangFactor, validClampIMax2);
                clampIMin2 = bank2Rails.GetClampIminQ3(iRange2, gangFactor, validClampIMin2);
            }
            {
                ss.str(""); ss.clear();
                ss << "Auto rails mode with Bank1 ForceV " << forceVVal1 << "; Bank2 ForceV " << forceVVal2 << ".";
                subTestHeader(ss.str());

                FillArrayWithBank(pinsBanksA, iRangeM1D,      { iRange1,    iRange2    });
                FillArrayWithBank(pinsBanksA, forceVValM1D,   { forceVVal1, forceVVal2 });
                FillArrayWithBank(pinsBanksA, clampIMaxM1D,   { clampIMax1, clampIMax2 });
                FillArrayWithBank(pinsBanksA, clampIMinM1D,   { clampIMin1, clampIMin2 });
                FillArrayWithBank(pinsBanksA, railsVMaxM1D,   { bank1Rails.railVMax, bank2Rails.railVMax });
                FillArrayWithBank(pinsBanksA, railsVMinM1D,   { bank1Rails.railVMin, bank2Rails.railVMin });
                FillArrayWithBank(pinsBanksA, regRailVPosM1D, { GetRailPOSDac(bank1Rails.railVMax), GetRailPOSDac(bank2Rails.railVMax) });
                FillArrayWithBank(pinsBanksA, regRailVNegM1D, { GetRailNEGDac(bank1Rails.railVMin), GetRailNEGDac(bank2Rails.railVMin) });

                if (iRangeM1D < VI.GetClampImax(pinsBanksA)) {
                    VERBOSE(VI.SetClampsI(pinsBanksA, 0, 0));
                }
                if (caseIndex++ % 2) {  // using caseIndex to twiddle VI.ForceV and VI.SetClampsI
                    VERBOSE(VI.SetMeasureIRange(pinsBanksA, iRangeM1D));
                    VERBOSE(VI.SetClampsI(pinsBanksA, clampIMaxM1D, clampIMinM1D));
                    VERBOSE(VI.ForceV(pinsBanksA, forceVValM1D));
                } else {
                    VERBOSE(VI.ForceV(pinsBanksA, forceVValM1D));
                    VERBOSE(VI.SetMeasureIRange(pinsBanksA, iRangeM1D));
                    VERBOSE(VI.SetClampsI(pinsBanksA, clampIMaxM1D, clampIMinM1D));
                }
                VERBOSE_CHECK(checkClose(pinsBanksA, forceVValM1D, VI.GetForceV(pinsBanksA)   , PRECISION));
                VERBOSE_CHECK(checkClose(pinsBanksA, clampIMaxM1D, VI.GetClampImax(pinsBanksA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsBanksA, clampIMinM1D, VI.GetClampImin(pinsBanksA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsBanksA, railsVMaxM1D, VI.GetRailVmax(pinsBanksA), PRECISION));
                VERBOSE_CHECK(checkClose(pinsBanksA, railsVMinM1D, VI.GetRailVmin(pinsBanksA), PRECISION));
                VERBOSE_CHECK(checkRegister(pinsBanksA, RAIL_REF_REG_NAME, RAIL_REF,     {
                    {RAIL_REF_POS, RAIL_REF_POS_OFFSET, regRailVPosM1D},
                    {RAIL_REF_NEG, RAIL_REF_NEG_OFFSET, regRailVNegM1D},
                }));

                // Negative test
                HybridAutoRailsPower negBank1Rails(bank1Rails);
                HybridAutoRailsPower negBank2Rails(bank2Rails);
                double iUpper1 = negBank1Rails.GetIMaxQ1(gangFactor);
                double iLower1 = negBank1Rails.GetIMinQ4(forceVVal1, gangFactor);
                double iUpper2 = negBank2Rails.GetIMaxQ2(forceVVal2, gangFactor);
                double iLower2 = negBank2Rails.GetIMinQ3(gangFactor);
                clampIMax1 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper1, iRange1, gangFactor), true) * gangFactor;
                clampIMax2 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper2, iRange2, gangFactor), true) * gangFactor;
                clampIMin1 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower1, iRange1, gangFactor), true) * gangFactor;
                clampIMin2 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower2, iRange2, gangFactor), true) * gangFactor;
                const double newIrange1 = std::max(PromoteToHardwareFCMIRange(clampIMax1, gangFactor, true), PromoteToHardwareFCMIRange(clampIMin1, gangFactor, true));
                const double newIrange2 = std::max(PromoteToHardwareFCMIRange(clampIMax2, gangFactor, true), PromoteToHardwareFCMIRange(clampIMin2, gangFactor, true));
                if (newIrange1 > iRange1 && ClampsI::GetAdjustedClampImax(0, newIrange1) <= iUpper1 && ClampsI::GetAdjustedClampImin(0, newIrange1) >= iLower1) {
                    iRange1 = newIrange1;
                    if (negBank1Rails.TryToGetHigherCurrent(iRange1, forceVVal1, gangFactor)) {
                        iUpper1 = negBank1Rails.GetIMaxQ1(gangFactor);
                        iLower1 = negBank1Rails.GetIMinQ4(forceVVal1, gangFactor);
                    }
                    clampIMax1 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper1, iRange1, gangFactor), true) * gangFactor;
                    clampIMin1 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower1, iRange1, gangFactor), true) * gangFactor;
                    FillArrayWithBank(pinsBanksA, iRangeM1D, { {1, iRange1} });
                }
                if (newIrange2 > iRange2 && ClampsI::GetAdjustedClampImax(0, newIrange2) <= iUpper2 && ClampsI::GetAdjustedClampImin(0, newIrange2) >= iLower2) {
                    iRange2 = newIrange2;
                    if (negBank2Rails.TryToGetHigherCurrent(iRange2, forceVVal2, gangFactor)) {
                        iUpper2 = negBank2Rails.GetIMaxQ2(forceVVal2, gangFactor);
                        iLower2 = negBank2Rails.GetIMinQ3(gangFactor);
                    }
                    clampIMax2 = RailsPower::HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper2, iRange2, gangFactor), true) * gangFactor;
                    clampIMin2 = RailsPower::LowerIOut (ClampsI::GetUnadjustedClampImin(iLower2, iRange2, gangFactor), true) * gangFactor;
                    FillArrayWithBank(pinsBanksA, iRangeM1D, { {2, iRange2} });
                }

                FillArrayWithBank(pinsBanksA, clampIMaxM1D, { clampIMax1, clampIMax2 });
                FillArrayWithBank(pinsBanksA, clampIMinM1D, { clampIMin1, clampIMin2 });
                {
                    VERBOSE(VI.SetClampsI(pinsBanksA, 0, 0));
                    VERBOSE(VI.SetMeasureIRange(pinsBanksA, iRangeM1D));
                    NEGATIVE(VI.SetClampsI(pinsBanksA, clampIMaxM1D, clampIMinM1D)); // report an error: power compliance violation or clampIMax exceeds Irange
                }

                // Restore defaults
                VERBOSE(VI.ForceV(pinsBanksA, VI100_DEF_FORCEV));
                if (VI.GetMeasureIRange(pinsBanksA) > VI100_DEF_MEASURE_IRANGE) {
                    VERBOSE(VI.SetClampsI(pinsBanksA, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                    VERBOSE(VI.SetMeasureIRange(pinsBanksA, VI100_DEF_MEASURE_IRANGE));
                }
                else {
                    VERBOSE(VI.SetMeasureIRange(pinsBanksA, VI100_DEF_MEASURE_IRANGE));
                    VERBOSE(VI.SetClampsI(pinsBanksA, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN));
                }
                previousBank1Rails = bank1Rails;
                previousBank2Rails = bank2Rails;
            }

            // next selected iRange
            iRngIndex = (iRngIndex + iRngCount - 1) % iRngCount;
        }

        // restore back to default
        VERBOSE(VI.SetMeasureVRange    (pinsBanksA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.ForceI              (pinsBanksA, VI100_DEF_FORCEI));
        VERBOSE(VI.ForceV              (pinsBanksA, VI100_DEF_FORCEV));
        VERBOSE(VI.SetMeasureVRange    (pinsBanksA, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.SetClampsV          (pinsBanksA, defClampVmax, defClampVmin));
        VERBOSE(VI.SetRailsV           (pinsBanksA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pinsBanksA));

        //--------------------------------------
        // Automatic rails mode, FI, different rails between banks
        constexpr size_t autoRailsClampVSetSize = sizeof(autoRailsClampVSet) / sizeof(autoRailsClampVSet[0]);
        previousBank1Rails = defaultRailsPower;
        previousBank2Rails = defaultRailsPower;
        for (i = 0; i < autoRailsClampVSetSize; i += 2) {
            const std::tuple<const double, const double>& clampsV1 = autoRailsClampVSet[i];
            const std::tuple<const double, const double>& clampsV2 = autoRailsClampVSet[(i + 1) % autoRailsClampVSetSize];
            const double& clampVMax1(std::get<0>(clampsV1));
            const double& clampVMin1(std::get<1>(clampsV1));
            const double& clampVMax2(std::get<0>(clampsV2));
            const double& clampVMin2(std::get<1>(clampsV2));
            const double  adjustedClampVMax1(ClampsV::GetAdjustedClampVmax(clampVMax1));
            const double  adjustedClampVMin1(ClampsV::GetAdjustedClampVmin(clampVMin1));
            const double  adjustedClampVMax2(ClampsV::GetAdjustedClampVmax(clampVMax2));
            const double  adjustedClampVMin2(ClampsV::GetAdjustedClampVmin(clampVMin2));

            ss.str(""); ss.clear();
            ss << "Auto rails mode with Bank1 ClampVMax " << clampVMax1 << " and ClampVMin " << clampVMin1 << "; Bank2 ClampVMax " << clampVMax2 << " and ClampVMin " << clampVMin2 << ".";
            subTestHeader(ss.str());

            double iRange(0);
            double forceIVal1(0), forceIVal2(0), iUpper1(0), iLower1(0), iUpper2(0), iLower2(0);
            HybridAutoRailsPower bank1Rails(previousBank1Rails, clampVMax1, clampVMin1);
            HybridAutoRailsPower bank2Rails(previousBank2Rails, clampVMax2, clampVMin2);

            //--------------------------------------
            // FI, setup clampsV
            FillArrayWithBank(pinsBanksA, clampVMaxM1D, { clampVMax1, clampVMax2 });
            FillArrayWithBank(pinsBanksA, clampVMinM1D, { clampVMin1, clampVMin2 });
            VERBOSE(VI.SetClampsV(pinsBanksA, clampVMaxM1D, clampVMinM1D));
            VERBOSE_CHECK(checkClose(pinsBanksA, clampVMaxM1D, VI.GetClampVmax(pinsBanksA), PRECISION));
            VERBOSE_CHECK(checkClose(pinsBanksA, clampVMinM1D, VI.GetClampVmin(pinsBanksA), PRECISION));

            // FI >= 0
            iUpper1 = std::min(bank1Rails.GetIMaxQ1(gangFactor), bank1Rails.GetIMaxQ2(adjustedClampVMin1, gangFactor));
            iUpper2 = std::min(bank2Rails.GetIMaxQ1(gangFactor), bank2Rails.GetIMaxQ2(adjustedClampVMin2, gangFactor));
            iRange = PromoteToHardwareFCMIRange(std::min(iUpper1, iUpper2), gangFactor);
            if (bank1Rails.TryToGetHigherPosCurrent(iRange, clampVMax1, clampVMin1, gangFactor)) {
                iUpper1 = std::min(bank1Rails.GetIMaxQ1(gangFactor), bank1Rails.GetIMaxQ2(adjustedClampVMin1, gangFactor));
            }
            if (bank2Rails.TryToGetHigherPosCurrent(iRange, clampVMax2, clampVMin2, gangFactor)) {
                iUpper2 = std::min(bank2Rails.GetIMaxQ1(gangFactor), bank2Rails.GetIMaxQ2(adjustedClampVMin2, gangFactor));
            }
            forceIVal1 = std::min(bank1Rails.GetIOutMaxQ1(iRange, gangFactor), bank1Rails.GetIOutMaxQ2(iRange, adjustedClampVMin1, gangFactor));
            forceIVal2 = std::min(bank2Rails.GetIOutMaxQ1(iRange, gangFactor), bank2Rails.GetIOutMaxQ2(iRange, adjustedClampVMin2, gangFactor));
            {
                FillArrayWithBank(pinsBanksA, forceIValM1D, { forceIVal1, forceIVal2 });
                FillArrayWithBank(pinsBanksA, iRangeM1D,    { iRange,     iRange     });
                VERBOSE(VI.ForceI(pinsBanksA, forceIValM1D, iRangeM1D));
                VERBOSE_CHECK(checkClose(pinsBanksA, forceIValM1D, VI.GetForceI(pinsBanksA), PRECISION));

                // Negative Test
                FillArrayWithBank(pinsBanksA, forceIValM1D, { RailsPower::HigherIOut(iUpper1/gangFactor, true) * gangFactor, RailsPower::HigherIOut(iUpper2/gangFactor, true) * gangFactor });
                NEGATIVE(VI.ForceI(pinsBanksA, forceIValM1D, iRangeM1D)); // report an error: power compliance violation
            }

            // FI < 0
            iLower1 = std::max(bank1Rails.GetIMinQ3(gangFactor), bank1Rails.GetIMinQ4(adjustedClampVMax1, gangFactor));
            iLower2 = std::max(bank2Rails.GetIMinQ3(gangFactor), bank2Rails.GetIMinQ4(adjustedClampVMax2, gangFactor));
            iRange = PromoteToHardwareFCMIRange(std::max(iLower1, iLower2), gangFactor);
            if (bank1Rails.TryToGetLowerNegCurrent(iRange, clampVMax1, clampVMin1, gangFactor)) {
                iLower1 = std::max(bank1Rails.GetIMinQ3(gangFactor), bank1Rails.GetIMinQ4(adjustedClampVMax1, gangFactor));
            }
            if (bank2Rails.TryToGetLowerNegCurrent(iRange, clampVMax2, clampVMin2, gangFactor)) {
                iLower2 = std::max(bank2Rails.GetIMinQ3(gangFactor), bank2Rails.GetIMinQ4(adjustedClampVMax2, gangFactor));
            }
            forceIVal1 = std::max(bank1Rails.GetIOutMinQ3(iRange, gangFactor), bank1Rails.GetIOutMinQ4(iRange, adjustedClampVMax1, gangFactor));
            forceIVal2 = std::max(bank2Rails.GetIOutMinQ3(iRange, gangFactor), bank2Rails.GetIOutMinQ4(iRange, adjustedClampVMax2, gangFactor));
            {
                FillArrayWithBank(pinsBanksB, forceIValM1D, { forceIVal1, forceIVal2 });
                FillArrayWithBank(pinsBanksB, iRangeM1D,    { iRange,     iRange     });
                VERBOSE(VI.ForceI(pinsBanksB, forceIValM1D, iRangeM1D));
                VERBOSE_CHECK(checkClose(pinsBanksB, forceIValM1D, VI.GetForceI(pinsBanksB), PRECISION));

                // Negative Test
                FillArrayWithBank(pinsBanksB, forceIValM1D, { RailsPower::LowerIOut(iLower1/gangFactor, true) * gangFactor, RailsPower::LowerIOut(iLower2/gangFactor, true) * gangFactor });
                NEGATIVE(VI.ForceI(pinsBanksB, forceIValM1D, iRangeM1D)); // report an error: power compliance violation
            }

            // Restore defaults
            VERBOSE(VI.SetMeasureVRange(pinsBanksA, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.ForceI          (pinsBanksA, VI100_DEF_FORCEI));
            VERBOSE(VI.ForceV          (pinsBanksA, VI100_DEF_FORCEV));
            VERBOSE(VI.SetMeasureVRange(pinsBanksA, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetClampsV      (pinsBanksA, defClampVmax, defClampVmin));

            // next selected iRange
            previousBank1Rails = bank1Rails;
            previousBank2Rails = bank2Rails;
        }

        // restore back to default
        VERBOSE(VI.SetRailsV           (pinsBanksA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
        VERBOSE(VI.EnableAutomaticRails(pinsBanksA));
    }

#if DRIVER_EVENT_PROGRAM_POST_LOAD_AND_RESET_TEST_WORKAROUND // FIXME: get rid of this workaround when the implementation of event processing is ready
    VERBOSE(InitializeEntirePropertyCache());
#else
    VERBOSE(InitAtEndOfTestBlock());
#endif
}
#endif

#if TEST_MEASURETRIGGERDELAY
//------------------------------------------------------------------------------
// TEST MeasureTriggerDelay API
//------------------------------------------------------------------------------
TEST(MeasureTriggerDelay)
{
    PrintTestName();

    const PinML& pinsA          (pinMainA);
    const PinML& pinsAB         (pinMainAB);
    const PinML& pinsDynMasterA (pinGangableA);
    const PinML& pinsDynMasterAB(pinGangableAB);
    const PinML& masterPinsA    (pinsA + pinsDynMasterA);
    const PinML& masterPinsAB   (pinsAB + pinsDynMasterAB);
    const int    numMasterPinsA (masterPinsA.GetNumPins());
    const int    numMasterPinsAB(masterPinsAB.GetNumPins());

    // Dynamic gang on master pins
    VERBOSE(VI.SetConfig(pinsDynMasterA, VI_CONFIG_CONTINUOUS, GetGangCurrent(VI100_MAX_CONFIG_I), VI100_MAX_CONFIG_V));

    std::vector<double> triggerDelayTests = {VI100_MAX_MEASURE_TRIGGER_DELAY, VI100_MIN_MEASURE_TRIGGER_DELAY, VI100_DEF_MEASURE_TRIGGER_DELAY};
    for (auto triggerDelay : triggerDelayTests) {
        int triggerDelayRegVal((CalcMeasureTriggerDelayRegVal(triggerDelay) << DIG_START_DLY_OFFSET) & DIG_START_DLY);
        std::stringstream ss;
        ss << "Test scalar values of MeasureTriggerDelay value " << triggerDelay << " triggerDelayRegVal 0x" << std::hex << triggerDelayRegVal << std::dec;
        subTestHeader(ss.str());

        VI.SetMeasureTriggerDelay(masterPinsA, triggerDelay);

        FloatM1D actTriggerDelayM1D(VI.GetMeasureTriggerDelay(masterPinsAB));
        FloatM1D expTriggerDelayM1D(numMasterPinsAB, triggerDelay);
        VERBOSE(checkClose(masterPinsAB, expTriggerDelayM1D, actTriggerDelayM1D, VI100_MEASURE_TRIGGER_DELAY_LSB));

        VERBOSE_CHECK(checkRegister(masterPinsAB, DIG_START_REG_NAME, DIG_START, DIG_START_DLY, DIG_START_DLY_OFFSET, triggerDelayRegVal));

        StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
        rsrcStaticSlave.ForEach([=] (SITE site, SitelessHwResource const& rsrcSlave_All) {
            VERBOSE(checkRsrcRegister(rsrcSlave_All, DIG_START_REG_NAME, DIG_START, DIG_START_DLY, DIG_START_DLY_OFFSET, triggerDelayRegVal));
        });

        StaticGangedSlaveResource const rsrcDynamicSlave(pinsDynMasterAB, gangFactor);
        rsrcDynamicSlave.ForEach([=] (SITE site, SitelessHwResource const& rsrcSlave_All) {
            VERBOSE(checkRsrcRegister(rsrcSlave_All, DIG_START_REG_NAME, DIG_START, DIG_START_DLY, DIG_START_DLY_OFFSET, triggerDelayRegVal));
        });
    }

    subTestHeader("Test non-scalar values of MeasureTriggerDelay");
    {
        // key = (channel << 16) | Board; tuple = <exp trigger delay, exp trigger delay reg val>
        typedef std::map<unsigned, std::tuple<double, int>> MapToPrevValues;
        MapToPrevValues mapToPrevValues;
        RsrcNumToSiteIndexMap rsrcNumToSiteIndexMap;

        FloatM1D expTriggerDelayM1D(numMasterPinsAB);
        FloatM1D expDigStartValM1D(numMasterPinsAB);

        double triggerDelay(50.0e-6);
        double delayIncrement(60e-9);
        int cnt(0);
        utl_IPinML const pins(UTL_GetInternalPinML(masterPinsAB));
        for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
            const utl_PinSRec &pinSRec = *pinIter;
            int channel = pinSRec.GetBoardChannel();
            int board = pinSRec.GetBoardSlot();
            int pin_index = pinSRec.GetPinIndex();
            SITE site = pinSRec.GetSite();
            rsrcNumToSiteIndexMap[pinSRec.GetTesterBusResourceItem().getRsrcNum()] = std::make_tuple(site, pin_index);

            unsigned key = (channel << 16) | board;
            MapToPrevValues::iterator it = mapToPrevValues.find(key);
            if (it != mapToPrevValues.end()) {
                expTriggerDelayM1D[site][pin_index] = std::get<0>(it->second);
                expDigStartValM1D[site][pin_index]  = std::get<1>(it->second);
            }
            else{
                double newDelay(triggerDelay + (cnt * delayIncrement));
                int newtriggerDelayRegVal(CalcMeasureTriggerDelayRegVal(newDelay));
                mapToPrevValues[key] = std::make_tuple(newDelay, newtriggerDelayRegVal);
                expTriggerDelayM1D[site][pin_index] = newDelay;
                expDigStartValM1D[site][pin_index]  = newtriggerDelayRegVal;
                ++cnt;
            }
        }

        VI.SetMeasureTriggerDelay(masterPinsAB, expTriggerDelayM1D);

        FloatM1D actTriggerDelayM1D(VI.GetMeasureTriggerDelay(masterPinsAB));
        VERBOSE(checkClose(masterPinsAB, expTriggerDelayM1D, actTriggerDelayM1D, VI100_MEASURE_TRIGGER_DELAY_LSB));

        VERBOSE_CHECK(checkRegister(masterPinsAB, DIG_START_REG_NAME, DIG_START, DIG_START_DLY, DIG_START_DLY_OFFSET, expDigStartValM1D));

        StaticGangedSlaveResource const rsrcStaticSlave(pinsAB, gangFactor);
        rsrcStaticSlave.ForEach([=] (SITE site, SitelessHwResource const& rsrcSlave_All) {
            VERBOSE(checkRsrcRegister(rsrcSlave_All, DIG_START_REG_NAME, DIG_START, DIG_START_DLY, DIG_START_DLY_OFFSET, rsrcNumToSiteIndexMap, expDigStartValM1D));
        });

        StaticGangedSlaveResource const rsrcDynamicSlave(pinsDynMasterAB, gangFactor);
        rsrcDynamicSlave.ForEach([=] (SITE site, SitelessHwResource const& rsrcSlave_All) {
            VERBOSE(checkRsrcRegister(rsrcSlave_All, DIG_START_REG_NAME, DIG_START, DIG_START_DLY, DIG_START_DLY_OFFSET, rsrcNumToSiteIndexMap, expDigStartValM1D));
        });
    }

    subTestHeader("Restore Defaults");
    VERBOSE(VI.SetConfigIndependent(pinsDynMasterA));
    VI.SetMeasureTriggerDelay(masterPinsA, VI100_DEF_MEASURE_TRIGGER_DELAY);
}
#endif

#if TEST_FORCECONNECTGATE
//------------------------------------------------------------------------------
// TEST the interaction of Connect API's and Gate API's with Force related caches and registers
//------------------------------------------------------------------------------
TEST(ForceConnectGate)
{
    PrintTestName();
    constexpr double rails15   (15.0);
    constexpr double forceV10  (10.0);
    constexpr double vclamp0p5 (0.5);
    constexpr double vclamp5   (5.0);
    constexpr double vclamp15  (15.0);
    const uint32_t regVclampMax5 (ClampsV::GetVclHi( 5.0));
    const uint32_t regVclampMin5 (ClampsV::GetVclLo(-5.0));

    {
        const PinML&  pinsAB      (pinMainAB);
        const PinML&  pinsA       (pinMainA );
        const PinML&  pinsB       (pinMainB );
        const double& defClampVmax(VI100_DEF_CLAMPV_MAX);
        const double& defClampVmin(VI100_DEF_CLAMPV_MIN);
        const double& defFIRNG    (VI100_DEF_FORCE_IRANGE * gangFactor);
        const GangedSlaveResource rsrcSlave(pinsAB, gangFactor);

        VERBOSE(VI.SetRailsV(pinsA, rails15, -rails15));

        subTestHeader("Connecting VI_MODE_VM and changing force related registers");
        {
            for (int i = 0; i < 2; ++i) { // forceV value is positive(i=0) and negative(i=1)
                const double forceVal       = i ? -forceV10  :  forceV10 ;
                const double slaveVclampMax = i ?  vclamp0p5 :  vclamp15 ;
                const double slaveVclampMin = i ? -vclamp15  : -vclamp0p5;
                const uint32_t regSlvVclMax (ClampsV::GetVclHi(slaveVclampMax));
                const uint32_t regSlvVclMin (ClampsV::GetVclLo(slaveVclampMin));
                VERBOSE(VI.ForceV(pinsA, forceVal, forceVal));
                VERBOSE(VI.SetClampsV(pinsA, vclamp5, -vclamp5));
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regSlvVclMax },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regSlvVclMin }
                        }));
                    });
                }
                VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_VM));
                VERBOSE_CHECK(checkEqual(pinsA,  VI_MODE_VM,      VI.GetConnectMode(pinsA)));
                VERBOSE_CHECK(checkEqual(pinsAB, VI_GATE_OFF_LOZ, VI.GetGateState(pinsAB))); // FW overridden gate state to Gate Off HiZ, and cached value remains unchanged
                VERBOSE_CHECK(checkEqual(pinsAB, VI_FORCE_V,      VI.GetForceType(pinsAB))); // FW overridden ForceType to FI=0, and cached value remains unchanged
                // FW overridden Irange to 500nA, and cached value remains unchanged
                VERBOSE_CHECK(checkClose(pinsAB, VI100_DEF_FORCE_IRANGE * gangFactor,  VI.GetForceIRange(pinsAB), PRECISION));
                // in VM mode, FW overridden to FI=0, the slaves vclamps should be updated to the same as master
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regVclampMax5 },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regVclampMin5 }
                        }));
                    });
                }
                VERBOSE(VI.Disconnect(pinsA));
                // slaves vclamps should back to original value after existing VM mode
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regSlvVclMax },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regSlvVclMin }
                        }));
                    });
                }
            }
        }

        subTestHeader("Gating VI_GATE_OFF_HIZ and changing force related registers");
        {
            for (int i = 0; i < 2; ++i) { // forceV value is positive(i=0) and negative(i=1)
                const double forceVal       = i ? -forceV10  :  forceV10 ;
                const double slaveVclampMax = i ?  vclamp0p5 :  vclamp15 ;
                const double slaveVclampMin = i ? -vclamp15  : -vclamp0p5;
                const uint32_t regSlvVclMax (ClampsV::GetVclHi(slaveVclampMax));
                const uint32_t regSlvVclMin (ClampsV::GetVclLo(slaveVclampMin));
                VERBOSE(VI.ForceV(pinsA, forceVal, forceVal));
                VERBOSE(VI.SetClampsV(pinsA, vclamp5, -vclamp5));
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regSlvVclMax },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regSlvVclMin }
                        }));
                    });
                }
                VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_HIZ));
                VERBOSE_CHECK(checkEqual(pinsAB, VI_GATE_OFF_HIZ, VI.GetGateState(pinsAB)));
                VERBOSE_CHECK(checkEqual(pinsAB, VI_FORCE_V,      VI.GetForceType(pinsAB))); // FW overridden ForceType to FI=0, and cached value remains unchanged
                // in Gate Off Hiz, FW overridden to FI=0, the slaves vclamps should be updated to the same as master
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regVclampMax5 },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regVclampMin5 }
                        }));
                    });
                }
                VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));
                // slaves vclamps should back to original value after existing gate off hiz
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regSlvVclMax },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regSlvVclMin }
                        }));
                    });
                }
            }
        }

        subTestHeader("Connecting VI_MODE_VM and gating VI_GATE_OFF_HIZ and changing force related registers");
        {
            for (int i = 0; i < 2; ++i) { // forceV value is positive(i=0) and negative(i=1)
                const double forceVal       = i ? -forceV10  :  forceV10 ;
                const double slaveVclampMax = i ?  vclamp0p5 :  vclamp15 ;
                const double slaveVclampMin = i ? -vclamp15  : -vclamp0p5;
                const uint32_t regSlvVclMax (ClampsV::GetVclHi(slaveVclampMax));
                const uint32_t regSlvVclMin (ClampsV::GetVclLo(slaveVclampMin));
                VERBOSE(VI.ForceV(pinsA, forceVal, forceVal));
                VERBOSE(VI.SetClampsV(pinsA, vclamp5, -vclamp5));
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regSlvVclMax },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regSlvVclMin }
                        }));
                    });
                }
                VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_VM));
                VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_HIZ));
                VERBOSE_CHECK(checkEqual(pinsA,  VI_MODE_VM,      VI.GetConnectMode(pinsA)));
                VERBOSE_CHECK(checkEqual(pinsAB, VI_GATE_OFF_HIZ, VI.GetGateState(pinsAB)));
                VERBOSE_CHECK(checkEqual(pinsAB, VI_FORCE_V,      VI.GetForceType(pinsAB))); // FW overridden ForceType to FI=0, and cached value remains unchanged
                // FW overridden Irange to 500nA, and cached value remains unchanged
                VERBOSE_CHECK(checkClose(pinsAB, VI100_DEF_FORCE_IRANGE * gangFactor,  VI.GetForceIRange(pinsAB), PRECISION));
                // in VM mode and Gate Off HiZ, FW overridden to FI=0, the slaves vclamps should be updated to the same as master
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regVclampMax5 },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regVclampMin5 }
                        }));
                    });
                }
                VERBOSE(VI.Disconnect(pinsA));
                // gate state still in Gate Off HiZ, master and slaves vclamps should be the same
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regVclampMax5 },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regVclampMin5 }
                        }));
                    });
                }
                VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));
                // slaves vclamps should back to original value after existing gate off hiz
                if (gangFactor > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlave_All) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlave_All, VCL_REF_REG_NAME, VCL_REF, {
                            { VCL_REF_HI, VCL_REF_HI_OFFSET, regSlvVclMax },
                            { VCL_REF_LO, VCL_REF_LO_OFFSET, regSlvVclMin }
                        }));
                    });
                }
            }
        }

        subTestHeader("Negative tests of connected in VI_MODE_VM");
        {
            VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_VM));
            NEGATIVE(VI.Gate(pinsA, VI_GATE_ON));
            NEGATIVE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));
            VERBOSE(VI.Disconnect(pinsA));
        }

        subTestHeader("Extened validation tests of connected in VI_MODE_VM and gated in VI_GATE_OFF_LOZ/VI_GATE_OFF_HIZ");
        {
            RestoreExtendedValidation restoreExtendedValidation;
            setExtendedValidation(true);

            NEGATIVE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));
            NEGATIVE(VI.Gate(pinsA, VI_GATE_OFF_HIZ));
            NEGATIVE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_VM));
        }

        subTestHeader("Restore to default");
        {
            VERBOSE(VI.Disconnect(pinsA));
            VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));
            VERBOSE(VI.ForceI(pinsA, VI100_DEF_FORCEI, defFIRNG));
            VERBOSE(VI.ForceV(pinsA, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
            VERBOSE(VI.SetMeasureVRange(pinsA, VI100_DEF_MEASURE_VRANGE));
            VERBOSE(VI.SetClampsV(pinsA, defClampVmax, defClampVmin));
            VERBOSE(VI.SetRailsV(pinsA, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
            VERBOSE(VI.EnableAutomaticRails(pinsA));
        }
    }
}
#endif

#if TEST_ALARMS
//------------------------------------------------------------------------------
// TEST the ManageAlarms() API for different actions
//------------------------------------------------------------------------------
TEST(Alarms)
{
    PrintTestName();

    {
        const PinML&  pins    (pinMainAB         );
        const PinML&  pinsA   (pinMainA          );
        const PinML&  pinsB   (pinMainB          );
        const int     numPins (pins.GetNumPins() );
        const int     numPinsA(pinsA.GetNumPins());
        const int     numPinsB(pinsB.GetNumPins());

        subTestHeader("Scalar test for ManageAlarms with VI_GET_ALARM_MASKING and VI_ALTER_ALARM_MASKING");
        {
            UnsignedM1D AlarmMaskGet;
            UnsignedM1D AlarmUnmaskGet;
            UnsignedM1D GetMaskDirect;
            UnsignedM1D AlarmMaskSet;
            UnsignedM1D AlarmUnmaskSet;

            //Check nothing is masked
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
            VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, VI100_DEF_ALARM_MASK), AlarmMaskGet));
            VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, VI100_DEF_ALARM_UNMASK), AlarmUnmaskGet));

            std::vector<VI_ALARMS> const AlarmTestSet = {
                VI_ALARM_TEMP,
                VI_ALARM_MEASURE_OVERFLOW,
                VI_ALARM_MEASURE_UNDERFLOW,
                VI_ALARM_KELVIN_LOW,
                VI_ALARM_KELVIN_HIGH,
                VI_ALARM_OVERCURRENT
            };

            unsigned expectedPortAMask = VI100_DEF_ALARM_MASK;
            unsigned expectedPortAUnmask = VI100_DEF_ALARM_UNMASK;
            unsigned expectedPortBMask = VI100_DEF_ALARM_MASK;
            unsigned expectedPortBUnmask = VI100_DEF_ALARM_UNMASK;
            PinML testPins;
            //loop 0: AlarmUnmask = VI_ALARM_NONE, loop 1: AlarmMask = VI_ALARM_NONE
            //loop 0: testPins = PortA, loop 1: testPins = PortB
            //loop 0: Check maskable alarms can be set correctly for port A & port B not affected for Kelvin alarms
            //loop 1: Check unmasking of masked alarms can be cleared correctly for port B & port A not affected for Kelvin alarms (port A should still remain masked for Kelvin alarms)
            UnsignedM1D AlarmMaskGetA;
            UnsignedM1D AlarmUnmaskGetA;
            UnsignedM1D AlarmMaskGetB;
            UnsignedM1D AlarmUnmaskGetB;
            for (unsigned loop = 0; loop < 2; ++loop) {
                testPins = (0 == loop) ? pinsA : pinsB;
                for (auto const& test : AlarmTestSet) {
                    AlarmMaskSet = (0 == loop) ? UnsignedM1D(numPinsA, test) : UnsignedM1D(numPinsA, VI_ALARM_NONE);
                    AlarmUnmaskSet = (0 == loop) ? UnsignedM1D(numPinsA, VI_ALARM_NONE) : UnsignedM1D(numPinsA, test);
                    VERBOSE(VI.ManageAlarms(testPins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                    if (0 == loop) {
                        expectedPortAMask |= test;
                        expectedPortAUnmask &= ~test;
                        if (test != VI_ALARM_KELVIN_LOW && test != VI_ALARM_KELVIN_HIGH) {
                            expectedPortBMask |= test;
                            expectedPortBUnmask &= ~test;
                        }
                    }
                    else {
                        expectedPortBMask &= ~test;
                        expectedPortBUnmask |= test;
                        if (test != VI_ALARM_KELVIN_LOW && test != VI_ALARM_KELVIN_HIGH) {
                            expectedPortAMask &= ~test;
                            expectedPortAUnmask |= test;
                        }
                    }
                    VERBOSE(VI.ManageAlarms(pinsA, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGetA, AlarmUnmaskGetA));
                    VERBOSE_CHECK(checkEqual(pinsA, UnsignedM1D(numPinsA, expectedPortAMask), AlarmMaskGetA));
                    VERBOSE_CHECK(checkEqual(pinsA, UnsignedM1D(numPinsA, expectedPortAUnmask), AlarmUnmaskGetA));
                    VERBOSE(VI.ManageAlarms(pinsB, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGetB, AlarmUnmaskGetB));
                    VERBOSE_CHECK(checkEqual(pinsB, UnsignedM1D(numPinsB, expectedPortBMask), AlarmMaskGetB));
                    VERBOSE_CHECK(checkEqual(pinsB, UnsignedM1D(numPinsB, expectedPortBUnmask), AlarmUnmaskGetB));

                    GetMaskDirect = VI.GetAlarmMask(pinsA);
                    VERBOSE_CHECK(checkEqual(pinsA, UnsignedM1D(numPinsA, expectedPortAMask), GetMaskDirect));
                    GetMaskDirect = VI.GetAlarmMask(pinsB);
                    VERBOSE_CHECK(checkEqual(pinsB, UnsignedM1D(numPinsB, expectedPortBMask), GetMaskDirect));
                }
            }
            {
                //If mask is requested for VI_ALARM_CLAMP, then it will mask both VI_ALARM_CLAMP_MAX and VI_ALARM_CLAMP_MIN.
                //(Same rule for VI_ALARM_TRIGGER)
                AlarmMaskSet = UnsignedM1D(numPins, VI_ALARM_CLAMP | VI_ALARM_TRIGGER | VI_ALARM_OVERCURRENT);
                AlarmUnmaskSet = UnsignedM1D(numPins, VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH);
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                unsigned expectedMask = VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP | VI_ALARM_TRIGGER | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_SOURCE_TRIGGER | VI_ALARM_OVERCURRENT;
                unsigned expectedUnmask = VI100_DEF_ALARM_UNMASK & ~expectedMask;
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedMask), AlarmMaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedUnmask), AlarmUnmaskGet));

                //If either of VI_ALARM_CLAMP_MAX or VI_ALARM_CLAMP_MIN are not masked then VI_ALARM_CLAMP is not masked.
                AlarmMaskSet = UnsignedM1D(numPinsB, VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW);
                AlarmUnmaskSet = UnsignedM1D(numPinsB, VI_ALARM_CLAMP_MAX | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_OVERCURRENT);
                VERBOSE(VI.ManageAlarms(pinsB, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                expectedMask = VI_ALARM_CLAMP_MIN | VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW | VI_ALARM_SOURCE_TRIGGER;
                expectedUnmask = VI100_DEF_ALARM_UNMASK & ~expectedMask;
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedMask), AlarmMaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedUnmask), AlarmUnmaskGet));

                //If mask is requested for VI_ALARM_CLAMP, then it will mask both VI_ALARM_CLAMP_MAX and VI_ALARM_CLAMP_MIN.
                //(Same rule for VI_ALARM_TRIGGER)
                //AlarmUnmask = UTL_VOID
                AlarmMaskSet = UnsignedM1D(numPinsA, VI_ALARM_CLAMP | VI_ALARM_TRIGGER);
                AlarmUnmaskSet = UTL_VOID;
                VERBOSE(VI.ManageAlarms(pinsA, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                expectedMask = VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP | VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW | VI_ALARM_TRIGGER | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_SOURCE_TRIGGER;
                expectedUnmask = VI100_DEF_ALARM_UNMASK & ~expectedMask;
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedMask), AlarmMaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedUnmask), AlarmUnmaskGet));

                //If either of VI_ALARM_CLAMP_MAX or VI_ALARM_CLAMP_MIN are not masked then VI_ALARM_CLAMP is not masked.
                AlarmMaskSet = UTL_VOID;
                AlarmUnmaskSet = UnsignedM1D(numPinsB, VI_ALARM_CLAMP_MIN | VI_ALARM_SOURCE_TRIGGER);
                VERBOSE(VI.ManageAlarms(pinsB, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                expectedMask = VI_ALARM_CLAMP_MAX | VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW| VI_ALARM_MEASURE_TRIGGER;
                expectedUnmask = VI100_DEF_ALARM_UNMASK & ~expectedMask;
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedMask), AlarmMaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedUnmask), AlarmUnmaskGet));

                //If unmask is requested for VI_ALARM_CLAMP, then it will unmask both VI_ALARM_CLAMP_MAX and VI_ALARM_CLAMP_MIN.
                AlarmMaskSet = UTL_VOID;
                AlarmUnmaskSet = UnsignedM1D(numPinsA, VI_ALARM_CLAMP | VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW | VI_ALARM_TRIGGER);
                VERBOSE(VI.ManageAlarms(pinsA, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                expectedMask = VI_ALARM_NONE;
                expectedUnmask = VI100_DEF_ALARM_UNMASK;
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedMask), AlarmMaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedUnmask), AlarmUnmaskGet));

                // remove this subtest due to new a/b port rules.
                //Test the behavior that not only the last one setting is applied
                // std::vector<unsigned> const AlarmGroupTestSet = {
                //     VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP,
                //     VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW,
                //     VI_ALARM_TRIGGER | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_SOURCE_TRIGGER,
                //     VI_ALARM_OVERCURRENT
                // };
                // const unsigned numTestCases = AlarmGroupTestSet.size();
                // unsigned cnt(0);

                // for (auto const& test : AlarmGroupTestSet) {
                //     unsigned casePinsAMaskIdx(cnt % numTestCases);
                //     unsigned casePinsBMaskIdx((cnt + 1) % numTestCases);

                //     AlarmMaskSet = UnsignedM1D(numPins);
                //     AlarmUnmaskSet = UnsignedM1D(numPins, VI_ALARM_NONE);
                //     VERBOSE(FillArray(AlarmMaskSet, { {numPinsA, AlarmGroupTestSet[casePinsAMaskIdx]}
                //                                     , {numPinsB, AlarmGroupTestSet[casePinsBMaskIdx]}}));
                //     VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                //     expectedMask |= (AlarmGroupTestSet[casePinsAMaskIdx] | AlarmGroupTestSet[casePinsBMaskIdx]);
                //     expectedUnmask &= ~(AlarmGroupTestSet[casePinsAMaskIdx] | AlarmGroupTestSet[casePinsBMaskIdx]);
                //     VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                //     VERBOSE_CHECK(checkEqual(pins, expectedMask, AlarmMaskGet));
                //     VERBOSE_CHECK(checkEqual(pins, expectedUnmask, AlarmUnmaskGet));
                //     cnt++;
                // }

                // cnt = 0;
                // for (auto const& test : AlarmGroupTestSet) {
                //     unsigned casePinsAUnmaskIdx(cnt % numTestCases);
                //     unsigned casePinsBUnmaskIdx((cnt + 1) % numTestCases);

                //     AlarmMaskSet = UnsignedM1D(numPins, VI_ALARM_NONE);
                //     AlarmUnmaskSet = UnsignedM1D(numPins);
                //     VERBOSE(FillArray(AlarmUnmaskSet, { {numPinsA, AlarmGroupTestSet[casePinsAUnmaskIdx]}
                //                                       , {numPinsB, AlarmGroupTestSet[casePinsBUnmaskIdx]}}));
                //     VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                //     expectedMask &= ~(AlarmGroupTestSet[casePinsAUnmaskIdx] | AlarmGroupTestSet[casePinsBUnmaskIdx]);
                //     expectedUnmask |= (AlarmGroupTestSet[casePinsAUnmaskIdx] | AlarmGroupTestSet[casePinsBUnmaskIdx]);
                //     VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                //     VERBOSE_CHECK(checkEqual(pins, expectedMask, AlarmMaskGet));
                //     VERBOSE_CHECK(checkEqual(pins, expectedUnmask, AlarmUnmaskGet));
                //     cnt++;
                // }

                //Ignore unknown alarm setting
                //Check treatment of alarm enumerations context is arithmetic not logical
                AlarmMaskSet = UnsignedM1D(numPinsB, (VI_ALARM_ALLBITS + 1) << 1);
                AlarmUnmaskSet = UnsignedM1D(numPinsB, VI_ALARM_NONE);
                VERBOSE(VI.ManageAlarms(pinsB, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedMask), AlarmMaskGet));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, expectedUnmask), AlarmUnmaskGet));
            }
            {
                unsigned expectedAMask = VI_ALARM_NONE;
                unsigned expectedBMask = VI_ALARM_NONE;
                unsigned expectedAUnmask = VI100_DEF_ALARM_UNMASK;
                unsigned expectedBUnmask = VI100_DEF_ALARM_UNMASK;

                // Test Kelvin Alarm is an exception for new a/b port rules
                std::vector<unsigned> const AlarmGroupTestSet = {
                    VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP,
                    VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW,
                    VI_ALARM_TRIGGER | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_SOURCE_TRIGGER,
                    VI_ALARM_OVERCURRENT
                };

                unsigned cnt(0);
                for (auto const& test : AlarmGroupTestSet) {
                    AlarmMaskSet = UnsignedM1D(numPins);
                    AlarmUnmaskSet = UnsignedM1D(numPins, VI_ALARM_NONE);
                    VERBOSE(FillArray(AlarmMaskSet, { {numPinsA, test}
                                                    , {numPinsB, test | ((cnt % 2) ? VI_ALARM_KELVIN_HIGH : VI_ALARM_KELVIN_LOW)}}));
                    VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                    expectedAMask |= test;
                    expectedBMask |= test | ((cnt % 2) ? VI_ALARM_KELVIN_HIGH : VI_ALARM_KELVIN_LOW);
                    expectedAUnmask &= ~test;
                    expectedBUnmask &= ~(test | ((cnt % 2) ? VI_ALARM_KELVIN_HIGH : VI_ALARM_KELVIN_LOW));
                    VERBOSE(VI.ManageAlarms(pinsA, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGetA, AlarmUnmaskGetA));
                    VERBOSE_CHECK(checkEqual(pinsA, expectedAMask, AlarmMaskGetA));
                    VERBOSE_CHECK(checkEqual(pinsA, expectedAUnmask, AlarmUnmaskGetA));
                    VERBOSE(VI.ManageAlarms(pinsB, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGetB, AlarmUnmaskGetB));
                    VERBOSE_CHECK(checkEqual(pinsB, expectedBMask, AlarmMaskGetB));
                    VERBOSE_CHECK(checkEqual(pinsB, expectedBUnmask, AlarmUnmaskGetB));
                    cnt++;
                }
                cnt = 0;
                for (auto const& test : AlarmGroupTestSet) {
                    AlarmMaskSet = UnsignedM1D(numPins, VI_ALARM_NONE);
                    AlarmUnmaskSet = UnsignedM1D(numPins);
                    VERBOSE(FillArray(AlarmUnmaskSet, { {numPinsA, test}
                                                      , {numPinsB, test | ((cnt % 2) ? VI_ALARM_KELVIN_HIGH : VI_ALARM_KELVIN_LOW)}}));
                    VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                    expectedAUnmask |= test;
                    expectedBUnmask |= test | ((cnt % 2) ? VI_ALARM_KELVIN_HIGH : VI_ALARM_KELVIN_LOW);
                    expectedAMask &= ~test;
                    expectedBMask &= ~(test | ((cnt % 2) ? VI_ALARM_KELVIN_HIGH : VI_ALARM_KELVIN_LOW));
                    VERBOSE(VI.ManageAlarms(pinsA, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGetA, AlarmUnmaskGetA));
                    VERBOSE_CHECK(checkEqual(pinsA, expectedAMask, AlarmMaskGetA));
                    VERBOSE_CHECK(checkEqual(pinsA, expectedAUnmask, AlarmUnmaskGetA));
                    VERBOSE(VI.ManageAlarms(pinsB, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGetB, AlarmUnmaskGetB));
                    VERBOSE_CHECK(checkEqual(pinsB, expectedBMask, AlarmMaskGetB));
                    VERBOSE_CHECK(checkEqual(pinsB, expectedBUnmask, AlarmUnmaskGetB));
                    cnt++;
                }
            }
        }

        subTestHeader("Non-scalar test for ManageAlarms with VI_GET_ALARM_MASKING and VI_ALTER_ALARM_MASKING");
        {
            std::vector<unsigned> const AlarmGroupTestSet = {
                VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP,
                VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW,
                VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH,
                VI_ALARM_TRIGGER | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_SOURCE_TRIGGER,
                VI_ALARM_OVERCURRENT,
                VI_ALARM_TEMP
            };
            const unsigned numTestCases = AlarmGroupTestSet.size();

            UnsignedM1D expectedMaskM1D = UnsignedM1D(numPins, VI100_DEF_ALARM_MASK);
            UnsignedM1D expectedUnmaskM1D = UnsignedM1D(numPins, VI100_DEF_ALARM_UNMASK);
            UnsignedM1D AlarmMaskSet = UnsignedM1D(numPinsA, VI_ALARM_NONE);
            UnsignedM1D AlarmUnmaskSet = UnsignedM1D(numPinsA, VI_ALARM_NONE);
            UnsignedM1D AlarmMaskGet;
            UnsignedM1D AlarmUnmaskGet;
            UnsignedM1D GetMaskDirect;

            //Use PortA
            utl_IPinML ipins(UTL_GetInternalPinML(pinsA));
            unsigned cnt(0);
            for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                const int pinIndex = pinSRec.GetPinIndex();
                const SITE site = pinSRec.GetSite();

                unsigned caseIdx(cnt % numTestCases);
                AlarmMaskSet[site][pinIndex] = AlarmGroupTestSet[caseIdx];
                //PortA
                expectedMaskM1D[site][pinIndex] |= AlarmMaskSet[site][pinIndex];
                expectedUnmaskM1D[site][pinIndex] &= ~AlarmMaskSet[site][pinIndex];
                //PortB
                if (AlarmMaskSet[site][pinIndex] != (VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH)) {
                    expectedMaskM1D[site][pinIndex+numPinsA] |= AlarmMaskSet[site][pinIndex];
                    expectedUnmaskM1D[site][pinIndex+numPinsA] &= ~AlarmMaskSet[site][pinIndex];
                }
                cnt++;
            }

            VERBOSE(VI.ManageAlarms(pinsA, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
            VERBOSE_CHECK(checkEqual(pins, expectedMaskM1D, AlarmMaskGet));
            VERBOSE_CHECK(checkEqual(pins, expectedUnmaskM1D, AlarmUnmaskGet));

            //Use PortB
            ipins = UTL_GetInternalPinML(pinsB);
            cnt = 0;
            AlarmMaskSet = UnsignedM1D(numPinsB, VI_ALARM_NONE);
            AlarmUnmaskSet = UnsignedM1D(numPinsB, VI_ALARM_NONE);
            for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                const int pinIndex = pinSRec.GetPinIndex();
                const SITE site = pinSRec.GetSite();

                size_t caseUnalarmIdx(cnt % numTestCases);
                size_t caseAlarmIdx((cnt + 1) % numTestCases);
                AlarmMaskSet[site][pinIndex] = AlarmGroupTestSet[caseAlarmIdx];
                AlarmUnmaskSet[site][pinIndex] = AlarmGroupTestSet[caseUnalarmIdx];

                //PortB
                expectedMaskM1D[site][pinIndex+numPinsA] |= AlarmMaskSet[site][pinIndex];
                expectedUnmaskM1D[site][pinIndex+numPinsA] &= ~AlarmMaskSet[site][pinIndex];
                expectedMaskM1D[site][pinIndex+numPinsA] &= ~AlarmUnmaskSet[site][pinIndex];
                expectedUnmaskM1D[site][pinIndex+numPinsA] |= AlarmUnmaskSet[site][pinIndex];
                //PortA
                if (AlarmMaskSet[site][pinIndex] != (VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH)) {
                    expectedMaskM1D[site][pinIndex] |= AlarmMaskSet[site][pinIndex];
                    expectedUnmaskM1D[site][pinIndex] &= ~AlarmMaskSet[site][pinIndex];
                }
                if (AlarmUnmaskSet[site][pinIndex] != (VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH)) {
                    expectedMaskM1D[site][pinIndex] &= ~AlarmUnmaskSet[site][pinIndex];
                    expectedUnmaskM1D[site][pinIndex] |= AlarmUnmaskSet[site][pinIndex];
                }
                cnt++;
            }
            VERBOSE(VI.ManageAlarms(pinsB, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
            VERBOSE_CHECK(checkEqual(pins, expectedMaskM1D, AlarmMaskGet));
            VERBOSE_CHECK(checkEqual(pins, expectedUnmaskM1D, AlarmUnmaskGet));

            //Restore to default
            AlarmMaskSet = UnsignedM1D(numPins, VI100_DEF_ALARM_MASK);
            AlarmUnmaskSet = UnsignedM1D(numPins, VI100_DEF_ALARM_UNMASK);
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
            //Check default
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
            VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, VI100_DEF_ALARM_MASK), AlarmMaskGet));
            VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, VI100_DEF_ALARM_UNMASK), AlarmUnmaskGet));
            GetMaskDirect = VI.GetAlarmMask(pins);
            VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, VI100_DEF_ALARM_MASK), GetMaskDirect));
        }

        subTestHeader("Site Loop test for scalar cases to test ManageAlarms with VI_GET_ALARM_MASKING and VI_ALTER_ALARM_MASKING");
        {
            std::vector<unsigned> const AlarmGroupTestSet = {
                VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP,
                VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW,
                VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH,
                VI_ALARM_TRIGGER | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_SOURCE_TRIGGER,
                VI_ALARM_OVERCURRENT,
                VI_ALARM_TEMP
            };
            const unsigned numTestCases = AlarmGroupTestSet.size();

            UnsignedM1D expectedMaskM1D = UnsignedM1D(numPins, VI100_DEF_ALARM_MASK);
            UnsignedM1D expectedUnmaskM1D = UnsignedM1D(numPins, VI100_DEF_ALARM_UNMASK);
            UnsignedM1D AlarmMaskSet = UnsignedM1D(numPinsA, VI_ALARM_NONE);
            UnsignedM1D AlarmUnmaskSet = UnsignedM1D(numPinsA, VI_ALARM_NONE);
            UnsignedM1D AlarmMaskGet;
            UnsignedM1D AlarmUnmaskGet;
            UnsignedM1D GetMaskDirect;

            int numSites;
            const SITE *curSites = utl_Sites::GetActiveSites(numSites);
            Sites allSites(NO_SITES);
            for(int ii(0); ii < numSites; ii++){
                allSites += curSites[ii];
            }

            for (auto const& test : AlarmGroupTestSet) {
                AlarmMaskSet = UnsignedM1D(numPinsA, test);
                AlarmUnmaskSet = UnsignedM1D(numPinsA, VI_ALARM_NONE);

                const Sites savedSites(ActiveSites);
                for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
                    SITE site(sItr.GetValue());
                    SiteSetRestore siteSetRestore(site);

                    PinML sitePinML(pins);
                    utl_IPinML const pinsAB(UTL_GetInternalPinML(sitePinML));
                    for (utl_IPinMLIter pinIter = pinsAB.Begin(); !pinIter.End(); ++pinIter) {
                        const utl_PinSRec &pinSRec = *pinIter;
                        const int pinIndex = pinSRec.GetPinIndex();

                        //PortA or (PortB but not Kevin Alarm)
                        if ((pinIndex < numPinsA) || (test != (VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH))) {
                            expectedMaskM1D[site][pinIndex] |= test;
                            expectedUnmaskM1D[site][pinIndex] &= ~test;
                        }
                    }

                    VERBOSE(VI.ManageAlarms(pinsA, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
                    RunTime.SetActiveSites(allSites); // to test all sites including the selected and non-selected sites

                    VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                    VERBOSE_CHECK(checkEqual(pins, expectedMaskM1D, AlarmMaskGet));
                    VERBOSE_CHECK(checkEqual(pins, expectedUnmaskM1D, AlarmUnmaskGet));
                }
            }

            for (auto const& test : AlarmGroupTestSet) {
                AlarmMaskSet = UnsignedM1D(numPinsB, VI_ALARM_NONE);
                AlarmUnmaskSet = UnsignedM1D(numPinsB, test);

                const Sites savedSites(ActiveSites);
                for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
                    SITE site(sItr.GetValue());
                    SiteSetRestore siteSetRestore(site);

                    PinML sitePinML(pins);
                    utl_IPinML const pinsAB(UTL_GetInternalPinML(sitePinML));
                    for (utl_IPinMLIter pinIter = pinsAB.Begin(); !pinIter.End(); ++pinIter) {
                        const utl_PinSRec &pinSRec = *pinIter;
                        const int pinIndex = pinSRec.GetPinIndex();

                        //PortB or (PortA but not Kevin Alarm)
                        if ((pinIndex >= numPinsA) || (test != (VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH))) {
                            expectedMaskM1D[site][pinIndex] &= ~test;
                            expectedUnmaskM1D[site][pinIndex] |= test;
                        }
                    }

                    VERBOSE(VI.ManageAlarms(pinsB, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
                    RunTime.SetActiveSites(allSites); // to test all sites including the selected and non-selected sites

                    VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
                    VERBOSE_CHECK(checkEqual(pins, expectedMaskM1D, AlarmMaskGet));
                    VERBOSE_CHECK(checkEqual(pins, expectedUnmaskM1D, AlarmUnmaskGet));
                }
            }

            //Restore to default
            AlarmMaskSet = UnsignedM1D(numPins, VI100_DEF_ALARM_MASK);
            AlarmUnmaskSet = UnsignedM1D(numPins, VI100_DEF_ALARM_UNMASK);
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
            //Check default
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_MASKING, AlarmMaskGet, AlarmUnmaskGet));
            VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, VI100_DEF_ALARM_MASK), AlarmMaskGet));
            VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, VI100_DEF_ALARM_UNMASK), AlarmUnmaskGet));
            GetMaskDirect = VI.GetAlarmMask(pins);
            VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, VI100_DEF_ALARM_MASK), GetMaskDirect));
        }

        //////////////////////////////////////////////DataLogging Test//////////////////////////////////////////////
        struct DataLogStruct
        {
            const unsigned condition;
            const char *dlogstr;

            DataLogStruct(const unsigned condition, const char *dlogstr) :
                condition(condition), dlogstr(dlogstr) {}
        };

        const std::map<VI_ALARMS, std::vector<DataLogStruct>> DataLogMap = {
            {VI_ALARM_CLAMP_MAX,         {{VI_ALARM_CONDITION_CLAMP_MAX_V, "Vmax"},
                                          {VI_ALARM_CONDITION_CLAMP_MAX_I, "Imax"}}},
            {VI_ALARM_CLAMP_MIN,         {{VI_ALARM_CONDITION_CLAMP_MIN_V, "Vmin"},
                                          {VI_ALARM_CONDITION_CLAMP_MIN_I, "Imin"}}},
            {VI_ALARM_GATE,              {{VI_ALARM_CONDITION_GATE_FW_DETECTED_OVERPOWER, "HC"},
                                          {VI_ALARM_CONDITION_GATE_FW_DETECTED_NO_LOADBOARD, "!LB"},
                                          {VI_ALARM_CONDITION_GATE_HV_AUTHORIZED_INACTIVE_BUT_REQUESTED, "HV"},
                                          {VI_ALARM_CONDITION_GATE_CHANNEL_THERMAL_EVENT, "Temp"},
                                          {VI_ALARM_CONDITION_GATE_FW_INTERFACE_EVENT, "SFW"},
                                          {VI_ALARM_CONDITION_GATE_RAILS_NOT_AS_REQUESTED, "!PV"},
                                          {VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT, "HS"},
                                       //   At most one active settle failure condition can occur at a time on a pin
                                       //   {VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_OSCILLATION, "ASF:Osc"},
                                       //   {VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_CLAMP, "ASF:Clamp"},
                                       //   {VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_RANGE, "ASF:Range"},
                                          {VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_TIMEOUT, "ASF:Timeout"}}},
            {VI_ALARM_TEMP,              {{VI_ALARM_CONDITION_TEMP_DELTA_EXCEEDED_CAL_VALID_SPEC, "Cal"},
                                          {VI_ALARM_CONDITION_TEMP_SENSOR_MALFUNCTIONED, "Check"},
                                          {VI_ALARM_CONDITION_TEMP_EXCEEDED_VALID_REGION, "Check"}}},
            {VI_ALARM_MEASURE_OVERFLOW,  {{VI_ALARM_CONDITION_MEASURE_OVERFLOW_V, "Vmax"},
                                          {VI_ALARM_CONDITION_MEASURE_OVERFLOW_I, "Imax"},
                                          {VI_ALARM_CONDITION_MEASURE_OVERFLOW_VDIFF, "Dmax"}}},
            {VI_ALARM_MEASURE_UNDERFLOW, {{VI_ALARM_CONDITION_MEASURE_UNDERFLOW_V, "Vmin"},
                                          {VI_ALARM_CONDITION_MEASURE_UNDERFLOW_I, "Imin"},
                                          {VI_ALARM_CONDITION_MEASURE_UNDERFLOW_VDIFF, "Dmin"}}},
            {VI_ALARM_KELVIN_LOW,        {{VI_ALARM_CONDITION_KELVIN_LOW, "KL"}}},
            {VI_ALARM_KELVIN_HIGH,       {{VI_ALARM_CONDITION_KELVIN_HIGH, "KH"}}},
            {VI_ALARM_MEASURE_TRIGGER,   {{VI_ALARM_CONDITION_MEASURE_TRIGGER_WHILE_ACQUIRING, "Busy"},
                                          {VI_ALARM_CONDITION_MEASURE_TRIGGER_CHANNEL_NOT_ARMED, "!Armed"},
                                          {VI_ALARM_CONDITION_MEASURE_TRIGGER_NEGATIVE_TRIG_DELAY_NOT_COMPLETE, "-Delay"}}},
            {VI_ALARM_SOURCE_TRIGGER,    {{VI_ALARM_CONDITION_SOURCE_TRIGGER_START_TRIG_WHILE_RUNNING, "Busy"},
                                          {VI_ALARM_CONDITION_SOURCE_TRIGGER_FREQ_TOO_HIGH, "Freq"},
                                          {VI_ALARM_CONDITION_SOURCE_TRIGGER_CHANNEL_NOT_ARMED, "!Armed"}}},
            {VI_ALARM_OVERCURRENT,       {{VI_ALARM_CONDITION_OVERCURRENT_DETECTED, "Fclamp"}}}
        };
        constexpr unsigned VI100_DEF_DLOG_SUPPORT_ALARM = VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP | VI_ALARM_GATE | VI_ALARM_TEMP |
                                                            VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW | VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH |
                                                            VI_ALARM_TRIGGER | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_SOURCE_TRIGGER | VI_ALARM_OVERCURRENT;

        auto EnableFakeAlarms = [](const PinML& pins, const VI_ALARMS testAlarm, const unsigned condition = ~LTXC::VI100_SUP_LIB::N_AlarmInfo::UNKNOWN_ALARM) {
            utl_IPinML const ipins(UTL_GetInternalPinML(pins));
            for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();
                LTXC::VI100_SUP_LIB::N_AlarmInfo::RaiseFakeAlarm(rsrcItem, static_cast<int>(testAlarm), condition);
            }
        };

        auto EnableFakeAlarmsM1D = [](const PinML& pins, const VI_ALARMS testAlarm, const UnsignedM1D conditionM1D) {
            utl_IPinML const ipins(UTL_GetInternalPinML(pins));
            for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                const int pinIndex = pinSRec.GetPinIndex();
                const SITE site = pinSRec.GetSite();
                const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();
                LTXC::VI100_SUP_LIB::N_AlarmInfo::RaiseFakeAlarm(rsrcItem, static_cast<int>(testAlarm), conditionM1D[site][pinIndex]);
            }
        };

        auto GenerateAlarmReport = [&](const PinML& pins, const IntM1D AlarmEnableState, const std::map<VI_ALARMS, UnsignedM1D> &condition, const std::string outputfile, const std::ios_base::openmode mode = ios::trunc) {
            //When enabling LEARN mode, the Gold Alarm Report file will be generated. Users should copy the viVi100EUTGoldAlarmReport file under x86 folder to viVi100EUT folder
            if (!isLearnMode())
                return;

            std::stringstream strs;

            //If no alarms are active only display the following line: the TestId value may be blank if the user did not provide it
            if (AlarmEnableState == VI_ALARM_NONE) {
                strs << "No Alarms - LtxUnitTestProgram" << std::endl;
            }
            else {
                strs << "Alarms Detected - LtxUnitTestProgram" << std::endl;

                const Sites savedSites(ActiveSites);
                for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
                    strs << "                     |Kelvin|      Clamps       |Over   |              Gate                 | Temp |    MeasureRange   |   Trigger    |" << std::endl;
                    strs << "Site Pin             | L  H |Vmax Vmin Imax Imin|Current|HV !LB Pwr HS ASF Temp Cal Rail SFW|      |Vmax Vmin Imax Imin|Source Measure|" << std::endl;
                    strs << "---- ----------------+------+-------------------+-------+-----------------------------------+------+-------------------+--------------+" << std::endl;

                    SITE site(sItr.GetValue());
                    SiteSetRestore siteSetRestore(site);

                    PinML sitePinML(pins);
                    utl_IPinML const ipins(UTL_GetInternalPinML(pins));
                    for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                        const utl_PinSRec &pinSRec = *pinIter;
                        const int pinIndex = pinSRec.GetPinIndex();
                        const SITE site = pinSRec.GetSite();

                        //if (no alarms for this pin) skip
                        if (AlarmEnableState[site][pinIndex] != VI_ALARM_NONE) {
                            strs << std::setw(4) << site << " ";
                            strs << std::setw(16) << pinSRec.GetPinName();
                            strs << "|";
                            //Kevin
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_KELVIN_LOW) && (condition.find(VI_ALARM_KELVIN_LOW) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_KELVIN_LOW)->second;
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_KELVIN_LOW) ? (strs << " Y ") : (strs << "   ");
                            }
                            else
                                strs << "   ";
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_KELVIN_HIGH) && (condition.find(VI_ALARM_KELVIN_HIGH) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_KELVIN_HIGH)->second;
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_KELVIN_HIGH) ? (strs << " Y ") : (strs << "   ");
                            }
                            else
                                strs << "   ";
                            strs << "|";
                            //Clamps
                            bool clampVmaxEn(false), clampImaxEn(false), clampVminEn(false), clampIminEn(false);
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_CLAMP_MAX) && (condition.find(VI_ALARM_CLAMP_MAX) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_CLAMP_MAX)->second;
                                if (cond[site][pinIndex] & VI_ALARM_CONDITION_CLAMP_MAX_V)
                                    clampVmaxEn = true;
                                if (cond[site][pinIndex] & VI_ALARM_CONDITION_CLAMP_MAX_I)
                                    clampImaxEn = true;
                            }
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_CLAMP_MIN) && (condition.find(VI_ALARM_CLAMP_MIN) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_CLAMP_MIN)->second;
                                if (cond[site][pinIndex] & VI_ALARM_CONDITION_CLAMP_MIN_V)
                                    clampVminEn = true;
                                if (cond[site][pinIndex] & VI_ALARM_CONDITION_CLAMP_MIN_I)
                                    clampIminEn = true;
                            }
                            clampVmaxEn ? (strs << " Y   ") : (strs << "     ");
                            clampVminEn ? (strs << " Y   ") : (strs << "     ");
                            clampImaxEn ? (strs << " Y   ") : (strs << "     ");
                            clampIminEn ? (strs << " Y  ") : (strs << "    ");
                            strs << "|";
                            //OverCurrent
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_OVERCURRENT) && (condition.find(VI_ALARM_OVERCURRENT) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_OVERCURRENT)->second;
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_OVERCURRENT_DETECTED) ? (strs << "   Y   ") : (strs << "       ");
                            }
                            else
                                strs << "       ";
                            strs << "|";
                            //Gate
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_GATE) && (condition.find(VI_ALARM_GATE) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_GATE)->second;
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_GATE_HV_AUTHORIZED_INACTIVE_BUT_REQUESTED) ? (strs << " Y ") : (strs << "   ");
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_GATE_FW_DETECTED_NO_LOADBOARD) ? (strs << " Y ") : (strs << "   ");
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_GATE_FW_DETECTED_OVERPOWER) ? (strs << " HC  ") : (strs << "     ");
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT) ? (strs << " Y ") : (strs << "   ");
                                (cond[site][pinIndex] & (VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_OSCILLATION | VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_CLAMP |
                                                         VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_RANGE | VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_TIMEOUT)) ? (strs << " Y ") : (strs << "   ");
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_GATE_CHANNEL_THERMAL_EVENT) ? (strs << " Y   ") : (strs << "     ");
                                strs << "    ";
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_GATE_RAILS_NOT_AS_REQUESTED) ? (strs << "!PV  ") : (strs << "     ");
                                (cond[site][pinIndex] & VI_ALARM_CONDITION_GATE_FW_INTERFACE_EVENT) ? (strs << " Y ") : (strs << "   ");
                            }
                            else
                                strs << "                            ";
                            strs << "|";
                            //Temp
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_TEMP) && (condition.find(VI_ALARM_TEMP) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_TEMP)->second;
                                if (cond[site][pinIndex] & VI_ALARM_CONDITION_TEMP_DELTA_EXCEEDED_CAL_VALID_SPEC)
                                    strs << " Cal  ";
                                else if ((cond[site][pinIndex] & VI_ALARM_CONDITION_TEMP_SENSOR_MALFUNCTIONED) || (cond[site][pinIndex] & VI_ALARM_CONDITION_TEMP_EXCEEDED_VALID_REGION))
                                    strs << "Check ";
                                else
                                    strs << "      ";
                            }
                            else
                                strs << "      ";
                            strs << "|";
                            //Measure Range
                            bool MRVmaxEn(false), MRImaxEn(false), MRVminEn(false), MRIminEn(false);
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_MEASURE_OVERFLOW) && (condition.find(VI_ALARM_MEASURE_OVERFLOW) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_MEASURE_OVERFLOW)->second;
                                if ((cond[site][pinIndex] & VI_ALARM_CONDITION_MEASURE_OVERFLOW_V) || (cond[site][pinIndex] & VI_ALARM_CONDITION_MEASURE_OVERFLOW_VDIFF))
                                    MRVmaxEn = true;
                                if (cond[site][pinIndex] & VI_ALARM_CONDITION_MEASURE_OVERFLOW_I)
                                    MRImaxEn = true;
                            }
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_MEASURE_UNDERFLOW) && (condition.find(VI_ALARM_MEASURE_UNDERFLOW) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_MEASURE_UNDERFLOW)->second;
                                if ((cond[site][pinIndex] & VI_ALARM_CONDITION_MEASURE_UNDERFLOW_V) || (cond[site][pinIndex] & VI_ALARM_CONDITION_MEASURE_UNDERFLOW_VDIFF))
                                    MRVminEn = true;
                                if (cond[site][pinIndex] & VI_ALARM_CONDITION_MEASURE_UNDERFLOW_I)
                                    MRIminEn = true;
                            }
                            MRVmaxEn ? (strs << " Y   ") : (strs << "     ");
                            MRVminEn ? (strs << " Y   ") : (strs << "     ");
                            MRImaxEn ? (strs << " Y   ") : (strs << "     ");
                            MRIminEn ? (strs << " Y  ") : (strs << "    ");
                            strs << "|";
                            //Trigger
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_SOURCE_TRIGGER) && (condition.find(VI_ALARM_SOURCE_TRIGGER) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_SOURCE_TRIGGER)->second;
                                if (cond[site][pinIndex] & VI_ALARM_CONDITION_SOURCE_TRIGGER_START_TRIG_WHILE_RUNNING)
                                    strs << "Busy   ";
                                else if (cond[site][pinIndex] & VI_ALARM_CONDITION_SOURCE_TRIGGER_FREQ_TOO_HIGH)
                                    strs << "Freq   ";
                                else if (cond[site][pinIndex] & VI_ALARM_CONDITION_SOURCE_TRIGGER_CHANNEL_NOT_ARMED)
                                    strs << "!Armed ";
                                else
                                    strs << "       ";
                            }
                            else
                                strs << "       ";
                            if ((AlarmEnableState[site][pinIndex] & VI_ALARM_MEASURE_TRIGGER) && (condition.find(VI_ALARM_MEASURE_TRIGGER) != condition.end())) {
                                UnsignedM1D cond = condition.find(VI_ALARM_MEASURE_TRIGGER)->second;
                                if (cond[site][pinIndex] & VI_ALARM_CONDITION_MEASURE_TRIGGER_WHILE_ACQUIRING)
                                    strs << "Busy   ";
                                else if (cond[site][pinIndex] & VI_ALARM_CONDITION_MEASURE_TRIGGER_CHANNEL_NOT_ARMED)
                                    strs << "!Armed ";
                                else if (cond[site][pinIndex] & VI_ALARM_CONDITION_MEASURE_TRIGGER_NEGATIVE_TRIG_DELAY_NOT_COMPLETE)
                                    strs << "-Delay ";
                                else
                                    strs << "       ";
                            }
                            else
                                strs << "       ";
                            strs << "|";

                            strs << std::endl;
                        }
                    }
                    strs << "---- ----------------+------+-------------------+-------+-----------------------------------+------+-------------------+--------------+" << std::endl;
                }
            }

            // Create a new file
            ofstream newFile;
            newFile.open(outputfile.c_str(), mode);

            // Write to the file
            newFile << strs.str();
            newFile.close();
        };

        auto GetDisplayReport = [](const PinML &pins, const std::string filename1, const UnsignedS& testid, const std::ios_base::openmode mode = ios::trunc) {
            //Step1: Redirect DisplayReport to filename1
            ofstream fout(filename1, mode);
            streambuf *oldcout;
            if (fout) {
                oldcout = std::cout.rdbuf(fout.rdbuf());
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_DISPLAY_REPORT, testid));
                //Restore cout buffer
                std::cout.rdbuf(oldcout);
                fout.close();
            }
            else {
                std::cout << "create ofstream fail!" << std::endl;
            }
        };
        
        const std::string reportOutputName("viVi100EUTGoldAlarmReportGang"+std::to_string(gangFactor));
        const std::string displayReportName("DisplayReportGang"+std::to_string(gangFactor));
        bool ReportCmpResult(false);

        auto CompareReport = [=](const std::string filename1, const std::string filename2) -> bool {
            struct stat stat_buffer;
            if (stat (filename1.c_str(), &stat_buffer) != 0) {
                std::cout << filename1 << ": No such file or directory!" << std::endl;
                return false;
            }
            if (stat (filename2.c_str(), &stat_buffer) != 0) {
                std::cout << filename2 << ": No such file or directory!" << std::endl;
                return false;
            }

            //Step2: File Comparison
            char buffer[128];
            bool result(false);
            std::string cmd = "/usr/bin/diff -q " + filename1 + " " + filename2;
            FILE *pipe = popen(cmd.c_str(), "r");
            if (!pipe) {
                std::cout << "create pipe fail!" << std::endl;
                return false;
            }
            if (fgets(buffer, 128, pipe) == nullptr) {
                result = true;
            }
            else {
                std::cout << "!!!!!" << filename1 << ":" << filename2 << " CompareReport:FAIL!!!!!" << std::endl;
                std::cout << "Please enable LEARN mode to generate a new " << reportOutputName << ", Or check the " << displayReportName << " result." << std::endl;
                result = false;
            }
            pclose(pipe);
            return result;
        };

        subTestHeader("Combination scalar test for ReadAlarms and ManageAlarms with different actions");
        {
            StringM1D AlarmDlogStringM1D;
            UnsignedM1D AlarmConditionM1D;
            IntM1D GetAlarmsM1D;
            UnsignedM1D AlarmTypeEnableM1D;
            UnsignedM1D AlarmMaskSet;
            UnsignedM1D AlarmUnmaskSet;
            std::map<VI_ALARMS, UnsignedM1D> conditionList;

            //Clear All Alarms and check the alarms are cleared
            VI.ReadAlarms(pins);
            //Call VI.ReadAlarms again to read alarms that persist, clearing again isn't intended
            GetAlarmsM1D = VI.ReadAlarms(pins, VI_ALARM_NONE);
            VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI_ALARM_NONE), GetAlarmsM1D));

            //Test the case that no alarms happened
            AlarmTypeEnableM1D = IntM1D(numPins, VI_ALARM_NONE);
            GenerateAlarmReport(pins, AlarmTypeEnableM1D, conditionList, reportOutputName, ios::trunc);
            GetDisplayReport(pins, displayReportName, UTL_VOID, ios::trunc);

            //Enable Fake Alarms one by one to check the correctness for Alarm report, Alarm Condition and AlarmDlogString
            {
                std::vector<VI_ALARMS> const AlarmTestSet = {
                    VI_ALARM_GATE,
                    VI_ALARM_TEMP,
                    VI_ALARM_MEASURE_OVERFLOW,
                    VI_ALARM_MEASURE_UNDERFLOW,
                    VI_ALARM_KELVIN_LOW,
                    VI_ALARM_KELVIN_HIGH,
                    VI_ALARM_OVERCURRENT
                };

                for (VI_ALARMS const& testAlarm : AlarmTestSet) {
                    std::vector<DataLogStruct> condList = DataLogMap.find(testAlarm)->second;
                    for (DataLogStruct const& testCond : condList) {
                        //Enable FakeAlarms for each alarm condition.
                        EnableFakeAlarms(pins, testAlarm, testCond.condition);

                        if (testAlarm != VI_ALARM_GATE && testAlarm != VI_ALARM_TEMP) {
                            AlarmMaskSet = UnsignedM1D(numPins, testAlarm);
                            AlarmUnmaskSet = UnsignedM1D(numPins, VI_ALARM_NONE);
                            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                            //clearing is intended to check if the alarm status will not be cleared under masking.
                            GetAlarmsM1D = VI.ReadAlarms(pins);
                            VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI_ALARM_NONE), GetAlarmsM1D));

                            //conditionList is empty
                            if (conditionList.find(testAlarm) == conditionList.end())
                                AlarmTypeEnableM1D = UnsignedM1D(numPins, VI_ALARM_NONE);
                            else
                                AlarmTypeEnableM1D = UnsignedM1D(numPins, testAlarm);

                            GenerateAlarmReport(pins, AlarmTypeEnableM1D, conditionList, reportOutputName, ios::app);
                            GetDisplayReport(pins, displayReportName, UTL_VOID, ios::app);
                        }

                        AlarmMaskSet = UnsignedM1D(numPins, VI_ALARM_NONE);
                        AlarmUnmaskSet = UnsignedM1D(numPins, testAlarm);
                        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));

                        //clearing is intended at the end of the subtest.
                        GetAlarmsM1D = VI.ReadAlarms(pins);
                        VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, testAlarm), GetAlarmsM1D));

                        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, GetAlarmsM1D & testAlarm, AlarmDlogStringM1D));
                        VERBOSE_CHECK(checkEqual(pins, StringM1D(numPins, testCond.dlogstr), AlarmDlogStringM1D));
                        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, GetAlarmsM1D & testAlarm, AlarmConditionM1D));
                        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, testCond.condition), AlarmConditionM1D));
                        //Check report content: under the enabled alarm condition for AlarmType = AlarmTestSet[i] shows the corresponding Report, others are blank
                        conditionList.clear();
                        conditionList[testAlarm] = UnsignedM1D(numPins, testCond.condition);
                        AlarmTypeEnableM1D = UnsignedM1D(numPins, testAlarm);
                        GenerateAlarmReport(pins, AlarmTypeEnableM1D, conditionList, reportOutputName, ios::app);
                        GetDisplayReport(pins, displayReportName, UTL_VOID, ios::app);
                    }
                }
            }
            //Enable all Fake Alarms to check the correctness for Alarm report, Alarm Condition and AlarmDlogString
            {
                std::vector<VI_ALARMS> const AlarmTestSet = {
                    VI_ALARM_CLAMP_MAX,
                    VI_ALARM_CLAMP_MIN,
                    VI_ALARM_GATE,
                    VI_ALARM_TEMP,
                    VI_ALARM_MEASURE_OVERFLOW,
                    VI_ALARM_MEASURE_UNDERFLOW,
                    VI_ALARM_KELVIN_LOW,
                    VI_ALARM_KELVIN_HIGH,
                    VI_ALARM_MEASURE_TRIGGER,
                    VI_ALARM_SOURCE_TRIGGER,
                    VI_ALARM_OVERCURRENT
                };

                //Enable FakeAlarms for all alarm conditions for all alarm types for all portA and portB.
                for (VI_ALARMS const& testAlarm : AlarmTestSet) {
                    //Only one condition should be enabled for VI_ALARM_MEASURE_TRIGGER or VI_ALARM_SOURCE_TRIGGER
                    if (testAlarm == VI_ALARM_MEASURE_TRIGGER)
                        EnableFakeAlarms(pins, VI_ALARM_MEASURE_TRIGGER, VI_ALARM_CONDITION_MEASURE_TRIGGER_WHILE_ACQUIRING);
                    else if (testAlarm == VI_ALARM_SOURCE_TRIGGER)
                        EnableFakeAlarms(pins, VI_ALARM_SOURCE_TRIGGER, VI_ALARM_CONDITION_SOURCE_TRIGGER_START_TRIG_WHILE_RUNNING);
                    else if (testAlarm == VI_ALARM_TEMP)
                        EnableFakeAlarms(pins, VI_ALARM_TEMP, VI_ALARM_CONDITION_TEMP_DELTA_EXCEEDED_CAL_VALID_SPEC);
                    else if (testAlarm == VI_ALARM_GATE)
                        //Only one active settle failure condition should be enabled for VI_ALARM_GATE
                        EnableFakeAlarms(pins, VI_ALARM_GATE, VI_ALARM_CONDITION_GATE_FW_DETECTED_OVERPOWER |
                                                              VI_ALARM_CONDITION_GATE_FW_DETECTED_NO_LOADBOARD |
                                                              VI_ALARM_CONDITION_GATE_HV_AUTHORIZED_INACTIVE_BUT_REQUESTED |
                                                              VI_ALARM_CONDITION_GATE_CHANNEL_THERMAL_EVENT |
                                                              VI_ALARM_CONDITION_GATE_FW_INTERFACE_EVENT |
                                                              VI_ALARM_CONDITION_GATE_RAILS_NOT_AS_REQUESTED|
                                                              VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT |
                                                              VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_TIMEOUT );
                    else
                        EnableFakeAlarms(pins, testAlarm);
                }

                //clearing isn't intended
                GetAlarmsM1D = VI.ReadAlarms(pins, VI_ALARM_NONE);
                VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI100_DEF_DLOG_SUPPORT_ALARM), GetAlarmsM1D));

                conditionList.clear();
                for (VI_ALARMS const& testAlarm : AlarmTestSet) {
                    unsigned targetCond(0);
                    StringS targetDlogStr;
                    std::vector<DataLogStruct> condList = DataLogMap.find(testAlarm)->second;
                    for (DataLogStruct const& testCond : condList) {
                        if (testAlarm == VI_ALARM_MEASURE_TRIGGER && testCond.condition != VI_ALARM_CONDITION_MEASURE_TRIGGER_WHILE_ACQUIRING)
                            continue;
                        else if (testAlarm == VI_ALARM_SOURCE_TRIGGER && testCond.condition != VI_ALARM_CONDITION_SOURCE_TRIGGER_START_TRIG_WHILE_RUNNING)
                            continue;
                        else if (testAlarm == VI_ALARM_TEMP && testCond.condition != VI_ALARM_CONDITION_TEMP_DELTA_EXCEEDED_CAL_VALID_SPEC)
                            continue;

                        targetCond |= testCond.condition;
                        if ("" != targetDlogStr)
                            targetDlogStr += ",";
                        targetDlogStr += testCond.dlogstr;
                    }
                    VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, GetAlarmsM1D & testAlarm, AlarmDlogStringM1D));
                    VERBOSE_CHECK(checkEqual(pins, StringM1D(numPins, targetDlogStr), AlarmDlogStringM1D));
                    VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, GetAlarmsM1D & testAlarm, AlarmConditionM1D));
                    VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, targetCond), AlarmConditionM1D));
                    conditionList[testAlarm] = UnsignedM1D(numPins, targetCond);
                }
                //Check report content: All alarm conditions show the corresponding Report
                AlarmTypeEnableM1D = UnsignedM1D(numPins, VI100_DEF_DLOG_SUPPORT_ALARM);
                GenerateAlarmReport(pins, AlarmTypeEnableM1D, conditionList, reportOutputName, ios::app);
                GetDisplayReport(pins, displayReportName, 0, ios::app);

                AlarmMaskSet = UnsignedM1D(numPins, VI_ALARM_ALLBITS & ~(VI_ALARM_GATE | VI_ALARM_TEMP));
                AlarmUnmaskSet = UnsignedM1D(numPins, VI_ALARM_NONE);
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
                //clearing isn't intended
                GetAlarmsM1D = VI.ReadAlarms(pins, VI_ALARM_NONE);
                VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI_ALARM_GATE | VI_ALARM_TEMP), GetAlarmsM1D));

                //Check report content: All alarm conditions show the corresponding Report, including VI_ALARM_GATE and VI_ALARM_TEMP
                AlarmTypeEnableM1D = UnsignedM1D(numPins, VI100_DEF_DLOG_SUPPORT_ALARM);
                GenerateAlarmReport(pins, AlarmTypeEnableM1D, conditionList, reportOutputName, ios::app);
                GetDisplayReport(pins, displayReportName, 1, ios::app);

                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, GetAlarmsM1D & VI_ALARM_GATE, AlarmDlogStringM1D));
                VERBOSE_CHECK(checkEqual(pins, StringM1D(numPins, "HC,!LB,HV,Temp,SFW,!PV,HS,ASF:Timeout"), AlarmDlogStringM1D));
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, GetAlarmsM1D & VI_ALARM_GATE, AlarmConditionM1D));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins,
                                    VI_ALARM_CONDITION_GATE_FW_DETECTED_OVERPOWER |
                                    VI_ALARM_CONDITION_GATE_FW_DETECTED_NO_LOADBOARD |
                                    VI_ALARM_CONDITION_GATE_HV_AUTHORIZED_INACTIVE_BUT_REQUESTED |
                                    VI_ALARM_CONDITION_GATE_CHANNEL_THERMAL_EVENT |
                                    VI_ALARM_CONDITION_GATE_FW_INTERFACE_EVENT |
                                    VI_ALARM_CONDITION_GATE_RAILS_NOT_AS_REQUESTED |
                                    VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT |
                                    VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_TIMEOUT), AlarmConditionM1D));
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, GetAlarmsM1D & VI_ALARM_TEMP, AlarmDlogStringM1D));
                VERBOSE_CHECK(checkEqual(pins, StringM1D(numPins, "Cal"), AlarmDlogStringM1D));
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, GetAlarmsM1D & VI_ALARM_TEMP, AlarmConditionM1D));
                VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, VI_ALARM_CONDITION_TEMP_DELTA_EXCEEDED_CAL_VALID_SPEC), AlarmConditionM1D));

                //clearing is intended
                GetAlarmsM1D = VI.ReadAlarms(pins);
                VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI_ALARM_GATE | VI_ALARM_TEMP), GetAlarmsM1D));
                // VI_ALARM_GATE and VI_ALARM_TEMP have been cleared, clearing again isn't intended
                GetAlarmsM1D = VI.ReadAlarms(pins, VI_ALARM_NONE);
                VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI_ALARM_NONE), GetAlarmsM1D));
                //Check report content: under VI_ALARM_GATE and VI_ALARM_TEMP shows blank and others show the corresponding Report
                AlarmTypeEnableM1D = UnsignedM1D(numPins, VI100_DEF_DLOG_SUPPORT_ALARM);
                conditionList.erase(VI_ALARM_GATE);
                conditionList.erase(VI_ALARM_TEMP);
                GenerateAlarmReport(pins, AlarmTypeEnableM1D, conditionList, reportOutputName, ios::app);
                GetDisplayReport(pins, displayReportName, 2, ios::app);

                AlarmMaskSet = UnsignedM1D(numPins, VI_ALARM_NONE);
                AlarmUnmaskSet = UnsignedM1D(numPins, VI100_DEF_ALARM_UNMASK);
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
                //clearing is intended
                GetAlarmsM1D = VI.ReadAlarms(pins);
                VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI100_DEF_DLOG_SUPPORT_ALARM & ~(VI_ALARM_GATE | VI_ALARM_TEMP)), GetAlarmsM1D));

                //Check report content: under VI_ALARM_GATE and VI_ALARM_TEMP shows blank and others show the corresponding Report
                AlarmTypeEnableM1D = UnsignedM1D(numPins, VI100_DEF_DLOG_SUPPORT_ALARM);
                GenerateAlarmReport(pins, AlarmTypeEnableM1D, conditionList, reportOutputName, ios::app);
                GetDisplayReport(pins, displayReportName, 3, ios::app);

                for (VI_ALARMS const& testAlarm : AlarmTestSet) {
                    unsigned targetCond(0);
                    StringS targetDlogStr;
                    std::vector<DataLogStruct> condList = DataLogMap.find(testAlarm)->second;
                    for (DataLogStruct const& testCond : condList) {
                        if (testAlarm == VI_ALARM_MEASURE_TRIGGER && testCond.condition != VI_ALARM_CONDITION_MEASURE_TRIGGER_WHILE_ACQUIRING)
                            continue;
                        else if (testAlarm == VI_ALARM_SOURCE_TRIGGER && testCond.condition != VI_ALARM_CONDITION_SOURCE_TRIGGER_START_TRIG_WHILE_RUNNING)
                            continue;
                        else if (testAlarm == VI_ALARM_TEMP && testCond.condition != VI_ALARM_CONDITION_TEMP_DELTA_EXCEEDED_CAL_VALID_SPEC)
                            continue;
                        targetCond |= testCond.condition;
                        if ("" != targetDlogStr)
                            targetDlogStr += ",";
                        targetDlogStr += testCond.dlogstr;
                    }
                    if (testAlarm != VI_ALARM_GATE && testAlarm != VI_ALARM_TEMP) {
                        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, GetAlarmsM1D & testAlarm, AlarmDlogStringM1D));
                        VERBOSE_CHECK(checkEqual(pins, StringM1D(numPins, targetDlogStr), AlarmDlogStringM1D));
                        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, GetAlarmsM1D & testAlarm, AlarmConditionM1D));
                        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, targetCond), AlarmConditionM1D));
                    }
                }

                //Check all alarms have been cleared, clearing again isn't intended
                GetAlarmsM1D = VI.ReadAlarms(pins, VI_ALARM_NONE);
                VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI_ALARM_NONE), GetAlarmsM1D));
            }
            //Check VI_ALARM_CLAMP and VI_ALARM_TRIGGER group for Alarm report, Alarm Condition and AlarmDlogString
            {
                std::vector<VI_ALARMS> const AlarmTestSet = {
                    VI_ALARM_CLAMP_MAX,
                    VI_ALARM_CLAMP_MIN,
                    VI_ALARM_MEASURE_TRIGGER,
                    VI_ALARM_SOURCE_TRIGGER
                };

                for (VI_ALARMS const& testAlarm : AlarmTestSet) {
                    unsigned targetAlarmType = (testAlarm == VI_ALARM_CLAMP_MAX || testAlarm == VI_ALARM_CLAMP_MIN) ? VI_ALARM_CLAMP : VI_ALARM_TRIGGER;
                    std::vector<DataLogStruct> condList = DataLogMap.find(testAlarm)->second;
                    for (DataLogStruct const& testCond : condList) {
                        //Enable FakeAlarms for each alarm condition.
                        EnableFakeAlarms(pins, testAlarm, testCond.condition);
                        //clearing is intended
                        GetAlarmsM1D = VI.ReadAlarms(pins);
                        VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, targetAlarmType | testAlarm), GetAlarmsM1D));

                        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, UnsignedM1D(numPins, targetAlarmType), AlarmDlogStringM1D));
                        VERBOSE_CHECK(checkEqual(pins, StringM1D(numPins, testCond.dlogstr), AlarmDlogStringM1D));
                        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(numPins, targetAlarmType), AlarmConditionM1D));
                        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, testCond.condition), AlarmConditionM1D));
                        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, UnsignedM1D(numPins, testAlarm), AlarmDlogStringM1D));
                        VERBOSE_CHECK(checkEqual(pins, StringM1D(numPins, testCond.dlogstr), AlarmDlogStringM1D));
                        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, IntM1D(numPins, testAlarm), AlarmConditionM1D));
                        VERBOSE_CHECK(checkEqual(pins, UnsignedM1D(numPins, testCond.condition), AlarmConditionM1D));
                        //Check report content: under Clamps/Trigger shows the corresponding Report, others are blank.
                        AlarmTypeEnableM1D = IntM1D(numPins, targetAlarmType | testAlarm);
                        conditionList.clear();
                        conditionList[testAlarm] = UnsignedM1D(numPins, testCond.condition);
                        GenerateAlarmReport(pins, AlarmTypeEnableM1D, conditionList, reportOutputName, ios::app);
                        GetDisplayReport(pins, displayReportName, UTL_VOID, ios::app);
                    }
                }
            }
            //Restore to defaults:
            AlarmMaskSet = UnsignedM1D(numPins, VI_ALARM_NONE);
            AlarmUnmaskSet = UnsignedM1D(numPins, VI_ALARM_ALLBITS);
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, AlarmMaskSet, AlarmUnmaskSet));
            GetAlarmsM1D = VI.ReadAlarms(pins);
            VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI_ALARM_NONE), GetAlarmsM1D));
        }

        subTestHeader("Non-scalar test for ManageAlarms with VI_ALARM_ACTION_GET_CONDITION and VI_ALARM_ACTION_GET_DLOG_STR");
        {
            IntM1D AlarmTypeEnableM1D(numPins);
            IntM1D AlarmTypeCheckM1D(numPins);
            UnsignedM1D expectedAlarmCondM1D(numPins);
            StringM1D expectedAlarmDlogM1D(numPins);
            IntM1D expectedGetAlarmsM1D(numPins);
            StringM1D AlarmDlogStringM1D;
            UnsignedM1D AlarmConditionM1D;
            IntM1D GetAlarmsM1D;
            std::map<VI_ALARMS, UnsignedM1D> conditionList;

            std::vector<VI_ALARMS> const AlarmTestSet = {
                VI_ALARM_CLAMP_MAX,
                VI_ALARM_CLAMP_MIN,
                VI_ALARM_GATE,
                VI_ALARM_TEMP,
                VI_ALARM_MEASURE_OVERFLOW,
                VI_ALARM_MEASURE_UNDERFLOW,
                VI_ALARM_KELVIN_LOW,
                VI_ALARM_KELVIN_HIGH,
                VI_ALARM_MEASURE_TRIGGER,
                VI_ALARM_SOURCE_TRIGGER,
                VI_ALARM_OVERCURRENT
            };
            const unsigned numTestCases = AlarmTestSet.size();

            unsigned cnt(0);
            int conditionidx(0);
            utl_IPinML const ipins(UTL_GetInternalPinML(pinsA));
            for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                const int pinIndex = pinSRec.GetPinIndex();
                const SITE site = pinSRec.GetSite();

                unsigned caseIdx(cnt % numTestCases);
                VI_ALARMS testAlarm = AlarmTestSet[caseIdx];
                AlarmTypeCheckM1D[site][pinIndex+numPinsA] = AlarmTypeCheckM1D[site][pinIndex] = testAlarm;
                AlarmTypeEnableM1D[site][pinIndex] = testAlarm;
                if (testAlarm != VI_ALARM_KELVIN_LOW && testAlarm != VI_ALARM_KELVIN_HIGH)
                    AlarmTypeEnableM1D[site][pinIndex+numPinsA] = testAlarm;

                unsigned targetAllCond(0);
                StringS targetDlogStr;
                std::vector<DataLogStruct> condList = DataLogMap.find(testAlarm)->second;
                if (conditionidx == 0)
                    conditionidx = condList.size() - 1;
                else
                    conditionidx --;

                int targetAlarm = testAlarm;
                if (testAlarm == VI_ALARM_CLAMP_MAX || testAlarm == VI_ALARM_CLAMP_MIN)
                    targetAlarm |= VI_ALARM_CLAMP;
                else if (testAlarm == VI_ALARM_MEASURE_TRIGGER || testAlarm == VI_ALARM_SOURCE_TRIGGER)
                    targetAlarm |= VI_ALARM_TRIGGER;

                if (testAlarm == VI_ALARM_KELVIN_LOW || testAlarm == VI_ALARM_KELVIN_HIGH) {
                    expectedGetAlarmsM1D[site][pinIndex] = targetAlarm;
                    expectedAlarmCondM1D[site][pinIndex] = condList[conditionidx].condition;
                    expectedAlarmDlogM1D[site][pinIndex] = condList[conditionidx].dlogstr;
                }
                else {
                    expectedGetAlarmsM1D[site][pinIndex+numPinsA] = expectedGetAlarmsM1D[site][pinIndex] = targetAlarm;
                    expectedAlarmCondM1D[site][pinIndex+numPinsA] = expectedAlarmCondM1D[site][pinIndex] = condList[conditionidx].condition;
                    expectedAlarmDlogM1D[site][pinIndex+numPinsA] = expectedAlarmDlogM1D[site][pinIndex] = condList[conditionidx].dlogstr;
                }
                //conditionList is empty
                if (conditionList.find(testAlarm) == conditionList.end()) {
                    UnsignedM1D conditionDLogM1D = UnsignedM1D(numPins);
                    conditionDLogM1D[site][pinIndex] = condList[conditionidx].condition;
                    if (testAlarm != VI_ALARM_KELVIN_LOW && testAlarm != VI_ALARM_KELVIN_HIGH) {
                        conditionDLogM1D[site][pinIndex+numPinsA] = condList[conditionidx].condition;
                    }
                    conditionList[testAlarm] = conditionDLogM1D;
                }
                else {
                    UnsignedM1DRef conditionDLogM1DRef(conditionList.find(testAlarm)->second);
                    conditionDLogM1DRef[site][pinIndex] = condList[conditionidx].condition;
                    if (testAlarm != VI_ALARM_KELVIN_LOW && testAlarm != VI_ALARM_KELVIN_HIGH) {
                        conditionDLogM1DRef[site][pinIndex+numPinsA] = condList[conditionidx].condition;
                    }
                }

                if (conditionidx == 0)
                    cnt++;
            }

            //Enable FakeAlarms for each alarm conditions for each alarm types for all portA and portB.
            for (VI_ALARMS const& testAlarm : AlarmTestSet) {
                auto conditionListItem(conditionList.find(testAlarm));
                if (conditionList.end() != conditionListItem) {
                    EnableFakeAlarmsM1D(pins, testAlarm, conditionListItem->second);
                }
            }
            //clearing is intended
            GetAlarmsM1D = VI.ReadAlarms(pins);
            VERBOSE_CHECK(checkEqual(pins, expectedGetAlarmsM1D, GetAlarmsM1D));

            GenerateAlarmReport(pins, AlarmTypeEnableM1D, conditionList, reportOutputName, ios::app);
            GetDisplayReport(pins, displayReportName, UTL_VOID, ios::app);

            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_DLOG_STR, AlarmTypeCheckM1D, AlarmDlogStringM1D));
            VERBOSE_CHECK(checkEqual(pins, expectedAlarmDlogM1D, AlarmDlogStringM1D));
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_GET_CONDITION, AlarmTypeCheckM1D, AlarmConditionM1D));
            VERBOSE_CHECK(checkEqual(pins, expectedAlarmCondM1D, AlarmConditionM1D));
            //check default
            GetAlarmsM1D = VI.ReadAlarms(pins);
            VERBOSE_CHECK(checkEqual(pins, IntM1D(numPins, VI_ALARM_NONE), GetAlarmsM1D));
        }

        ReportCmpResult = CompareReport(reportOutputName, displayReportName);
        VERBOSE_CHECK_TRUE(ReportCmpResult);

        subTestHeader("Extended validation test of VI.ReadAlarms() with A and B pins");
        {
            RestoreExtendedValidation restoreExtendedValidation;
            setExtendedValidation(true);
            // Wrapped in NEGATIVE to assist in debugging where the warning is issued.
            NEGATIVE(VI.ReadAlarms(pins));
        }

        if (gangFactor > 1) {
            subTestHeader("Extended validation test of VI.ReadAlarms() with slave pins");
            {
                RestoreExtendedValidation restoreExtendedValidation;
                setExtendedValidation(true);
                VERBOSE(VI.SetConfig(pinGangableA, VI_CONFIG_CONTINUOUS, VI100_DEF_CONFIG_I * gangFactor, VI100_MAX_CONFIG_V));
                // Wrapped in NEGATIVE to assist in debugging where the warning is issued.
                NEGATIVE(VI.ReadAlarms(pinDyanGangSlaveA));
                VERBOSE(VI.SetConfigIndependent(pinGangableA));
            }
        }
    }
}
#endif

#if TEST_SPR193005
//------------------------------------------------------------------------------
// SPR193005: Long-form Force() with VI_FORCE_APPLY, VI_FORCE_REMOVE, or VI_FORCE_DISABLE
//   supported the pins in VI_MODE_VM.
//------------------------------------------------------------------------------
TEST(Spr193005_LongForceWithForceControl)
{
    PrintTestName();

    const PinML pinVM  ("vi100_32_pin1_A" ); //vm
    const PinML pinRM  ("vi100_32_pin17_A"); //remote
    const PinML pinsAll = ("vi100_32_pin1_A+vi100_32_pin17_A");

    subTestHeader("Connect A port to VM and Gate on B port");
    {
        const PinML pinVMb  ("vi100_32_pin1_B" ); //vm

        VERBOSE(VI.Initialize(pinsAll));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        NEGATIVE(VI.Gate(pinVMb, VI_GATE_ON));
    }

    {
        const PinML pin1A  ("vi100_32_pin1_A" );
        const PinML pin1B  ("vi100_32_pin1_B" );
        const PinML pin1AB ("vi100_32_pin1_A+vi100_32_pin1_B" );

        subTestHeader("VM mode restricts the LS from open through VI.ConnectDZ() - report error");
        VERBOSE(VI.Initialize(pin1AB));                    //both ports of channel 1 are in disconnect, gateOffLoZ
        VERBOSE(VI.Connect(pin1A, VI_TO_DUT, VI_MODE_VM)); //LS: closed, HF_A: open, HS_A: closed
        NEGATIVE(VI.ConnectDZ(pin1A, VI_MODE_LOCAL));      //If LS is open, it will break VM mode => error
        NEGATIVE(VI.ConnectDZ(pin1B, VI_MODE_LOCAL));      //If LS is open, it will break VM mode => error
        VERBOSE(VI.Disconnect(pin1B));                     //LS is still closed.
        // FW overridden gate state to Gate Off HiZ, and cached value remains unchanged
        VERBOSE(checkPinStatusWithExpectedValue(pin1B,   pinConnectStatusS{VI_SWITCH_AUTO,  VI_GATE_OFF_LOZ, VI_MODE_REMOTE, VI_MODE_LOCAL,  VI_DISCONNECTED}));
        VERBOSE(VI.Disconnect(pin1A));
        VERBOSE(checkPinStatusWithExpectedValue(pin1AB,  pinConnectStatusS{VI_SWITCH_AUTO,  VI_GATE_OFF_LOZ, VI_MODE_LOCAL,  VI_MODE_LOCAL,  VI_DISCONNECTED}));

        subTestHeader("VI.ConnectDZ() can freely change LS if the pin is VI.Connect() to VI_MODE_LOCAL or VI_MODE_REMOTE");
        VERBOSE(VI.Connect(pin1A, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.ConnectDZ(pin1A, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pin1A, VI_MODE_LOCAL, VI.GetConnectDZMode(pin1A)));
        VERBOSE(VI.Connect(pin1B, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ConnectDZ(pin1A, VI_MODE_REMOTE));
        VERBOSE_CHECK(checkEqual(pin1A, VI_MODE_REMOTE, VI.GetConnectDZMode(pin1A)));

        subTestHeader("VI.Disconnect() cannot open LS of a pin if it was closed through VI.Connect() with another port");
        VERBOSE(VI.Connect(pin1A, VI_TO_DUT, VI_MODE_VM)); //LS: closed, HF_A: open, HS_A: closed
        VERBOSE_CHECK(checkEqual(pin1AB, VI_MODE_REMOTE, VI.GetConnectDZMode(pin1AB)));
        VERBOSE(VI.Disconnect(pin1B));
        VERBOSE_CHECK(checkEqual(pin1AB, VI_MODE_REMOTE, VI.GetConnectDZMode(pin1AB)));
        VERBOSE(VI.Disconnect(pin1A));
        VERBOSE_CHECK(checkEqual(pin1AB, VI_MODE_LOCAL , VI.GetConnectDZMode(pin1AB)));

        VERBOSE(VI.Connect(pin1A, VI_TO_DUT, VI_MODE_REMOTE)); //LS: closed, HF_A: closed, HS_A: closed
        VERBOSE_CHECK(checkEqual(pin1AB, VI_MODE_REMOTE, VI.GetConnectDZMode(pin1AB)));
        VERBOSE(VI.Disconnect(pin1B));
        VERBOSE_CHECK(checkEqual(pin1AB, VI_MODE_REMOTE, VI.GetConnectDZMode(pin1AB)));
        VERBOSE(VI.Disconnect(pin1A));
        VERBOSE_CHECK(checkEqual(pin1AB, VI_MODE_LOCAL , VI.GetConnectDZMode(pin1AB)));
    }

    subTestHeader("Check the GateState after leaving VM mode");
    {
        //After connect/disconnecting a pin from VM mode, the gate state is what the pin is before VM mode.
        VERBOSE(VI.Initialize(pinsAll));

        subTestHeader("Gate() -> to VM -> Connect() to LOCAL");
        VERBOSE(VI.Gate(pinVM, VI_GATE_ON));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_ON, VI.GetGateState(pinVM)));

        VERBOSE(VI.Gate(pinVM, VI_GATE_OFF_HIZ));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_OFF_HIZ, VI.GetGateState(pinVM)));

        VERBOSE(VI.Gate(pinVM, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_OFF_LOZ, VI.GetGateState(pinVM)));

        subTestHeader("Gate() -> to VM -> Connect() to REMOTE");
        VERBOSE(VI.Gate(pinVM, VI_GATE_ON));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_ON, VI.GetGateState(pinVM)));

        VERBOSE(VI.Gate(pinVM, VI_GATE_OFF_HIZ));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_OFF_HIZ, VI.GetGateState(pinVM)));

        VERBOSE(VI.Gate(pinVM, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_OFF_LOZ, VI.GetGateState(pinVM)));

        subTestHeader("Gate() -> to VM -> Disconnect()");
        VERBOSE(VI.Gate(pinVM, VI_GATE_ON));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Disconnect(pinVM));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_ON, VI.GetGateState(pinVM)));

        VERBOSE(VI.Gate(pinVM, VI_GATE_OFF_HIZ));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Disconnect(pinVM));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_OFF_HIZ, VI.GetGateState(pinVM)));

        VERBOSE(VI.Gate(pinVM, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Disconnect(pinVM));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_OFF_LOZ, VI.GetGateState(pinVM)));

        subTestHeader("Gate() -> to VM -> to VM -> Disconnect()");
        VERBOSE(VI.Gate(pinVM, VI_GATE_ON));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinsAll, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Disconnect(pinVM));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_ON, VI.GetGateState(pinVM)));

        VERBOSE(VI.Gate(pinVM, VI_GATE_OFF_HIZ));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinsAll, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Disconnect(pinVM));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_OFF_HIZ, VI.GetGateState(pinVM)));

        VERBOSE(VI.Gate(pinVM, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinsAll, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Disconnect(pinVM));
        VERBOSE_CHECK(checkEqual(pinVM, VI_GATE_OFF_LOZ, VI.GetGateState(pinVM)));
    }

    subTestHeader("VI.Force() with VI_FORCE_APPLY");
    {
        //in default state
        VERBOSE(VI.Initialize(pinsAll));
        //pre-setup
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinRM, VI_TO_DUT, VI_MODE_LOCAL));
        //long-form force: connect, gate-on
        VERBOSE(VI.Force(pinsAll, VI_FORCE_V, 10, 10, 40e-3 * gangFactor, 41e-3 * gangFactor, -45e-3 * gangFactor, VI_FORCE_APPLY));
        //check
        VERBOSE_CHECK(checkEqual(pinsAll, VI_MODE_REMOTE,  VI.GetConnectMode(pinsAll)));
        VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_ON,      VI.GetGateState(pinsAll)));
        VERBOSE_CHECK(checkEqual(pinsAll, VI_FORCE_V,      VI.GetForceType(pinsAll)));
        VERBOSE_CHECK(checkClose(pinsAll, 10,              VI.GetForceV(pinsAll),        PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 10,              VI.GetForceVRange(pinsAll),   PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 50e-3 * gangFactor,  VI.GetMeasureIRange(pinsAll), PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 41e-3 * gangFactor,  VI.GetClampImax(pinsAll),     PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, -45e-3 * gangFactor, VI.GetClampImin(pinsAll),     PRECISION));

        //Make sure the special handling is invalidated.
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        NEGATIVE(VI.Gate(pinVM, VI_GATE_OFF_LOZ));
    }

    subTestHeader("VI.Force() with VI_FORCE_DISABLE");
    {
        //in default state
        VERBOSE(VI.Initialize(pinsAll));
        //pre-setup
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinRM, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Gate(pinRM, VI_GATE_ON));
        //long-form force: gate-off
        VERBOSE(VI.Force(pinsAll, VI_FORCE_V, 10, 10, 40e-3 * gangFactor, 41e-3 * gangFactor, -45e-3 * gangFactor, VI_FORCE_DISABLE));
        //check
        VERBOSE_CHECK(checkEqual(pinVM,  VI_MODE_VM,       VI.GetConnectMode(pinVM)));
        VERBOSE_CHECK(checkEqual(pinRM,  VI_MODE_REMOTE,   VI.GetConnectMode(pinRM)));
        // FW overridden gate state to Gate Off HiZ, and cached value remains unchanged
        VERBOSE_CHECK(checkEqual(pinVM,  VI_GATE_OFF_LOZ,  VI.GetGateState(pinVM)));
        VERBOSE_CHECK(checkEqual(pinRM,  VI_GATE_OFF_LOZ,  VI.GetGateState(pinRM)));
        VERBOSE_CHECK(checkEqual(pinsAll, VI_FORCE_V,      VI.GetForceType(pinsAll)));
        VERBOSE_CHECK(checkClose(pinsAll, 10,              VI.GetForceV(pinsAll),        PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 10,              VI.GetForceVRange(pinsAll),   PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 50e-3 * gangFactor,  VI.GetMeasureIRange(pinsAll), PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 41e-3 * gangFactor,  VI.GetClampImax(pinsAll),     PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, -45e-3 * gangFactor, VI.GetClampImin(pinsAll),     PRECISION));

        //Make sure the special handling is invalidated.
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        NEGATIVE(VI.Gate(pinVM, VI_GATE_OFF_LOZ));
    }

    subTestHeader("VI.Force() with VI_FORCE_REMOVE");
    {
        //in default state
        VERBOSE(VI.Initialize(pinsAll));
        //pre-setup
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinRM, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Gate(pinRM, VI_GATE_ON));
        //long-force: disconnect, gate-off
        VERBOSE(VI.Force(pinsAll, VI_FORCE_V, 10, 10, 40e-3 * gangFactor, 41e-3 * gangFactor, -45e-3 * gangFactor, VI_FORCE_REMOVE));
        //check
        VERBOSE_CHECK(checkEqual(pinsAll, VI_DISCONNECTED, VI.GetConnectPath(pinsAll)));
        VERBOSE_CHECK(checkEqual(pinsAll, VI_MODE_LOCAL,   VI.GetConnectMode(pinsAll)));
        VERBOSE_CHECK(checkEqual(pinVM,   VI_GATE_OFF_LOZ, VI.GetGateState(pinVM)));
        VERBOSE_CHECK(checkEqual(pinRM,   VI_GATE_OFF_LOZ, VI.GetGateState(pinRM)));
        VERBOSE_CHECK(checkEqual(pinsAll, VI_FORCE_V,      VI.GetForceType(pinsAll)));
        VERBOSE_CHECK(checkClose(pinsAll, 10,              VI.GetForceV(pinsAll),        PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 10,              VI.GetForceVRange(pinsAll),   PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 50e-3 * gangFactor,  VI.GetMeasureIRange(pinsAll), PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 41e-3 * gangFactor,  VI.GetClampImax(pinsAll),     PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, -45e-3 * gangFactor, VI.GetClampImin(pinsAll),     PRECISION));

        //Make sure the special handling is invalidated.
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        NEGATIVE(VI.Gate(pinVM, VI_GATE_OFF_LOZ));
    }

    subTestHeader("VI.Force() with VI_FORCE_ENABLE (negative)");
    {
        //in default state
        VERBOSE(VI.Initialize(pinsAll));
        //pre-setup
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        //long-force: force and then gate on. The special handling of skipping pins in VM mode doesn't apply
        //  to this ForceControl. An error will be reported in VI.Gate(VI_GATE_ON) for the pins in VM mode.
        NEGATIVE(VI.Force(pinVM, VI_FORCE_V, 10, 10, 40e-3 * gangFactor, 41e-3 * gangFactor, -45e-3 * gangFactor, VI_FORCE_ENABLE));
    }

    subTestHeader("VI.Force() with UTL_VOID as the ForceControl");
    {
        //in default state
        VERBOSE(VI.Initialize(pinsAll));
        //pre-setup
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Connect(pinRM, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Gate(pinRM, VI_GATE_ON));
        //long-force
        VERBOSE(VI.Force(pinsAll, VI_FORCE_V, 10, 10, 40e-3 * gangFactor, 41e-3 * gangFactor, -45e-3 * gangFactor, UTL_VOID));
        //check
        VERBOSE_CHECK(checkEqual(pinVM,  VI_MODE_VM,       VI.GetConnectMode(pinVM)));
        VERBOSE_CHECK(checkEqual(pinRM,  VI_MODE_REMOTE,   VI.GetConnectMode(pinRM)));
        // FW overridden gate state to Gate Off HiZ, and cached value remains unchanged
        VERBOSE_CHECK(checkEqual(pinVM,  VI_GATE_OFF_LOZ,  VI.GetGateState(pinVM)));
        VERBOSE_CHECK(checkEqual(pinRM,  VI_GATE_ON,       VI.GetGateState(pinRM)));
        VERBOSE_CHECK(checkEqual(pinsAll, VI_FORCE_V,      VI.GetForceType(pinsAll)));
        VERBOSE_CHECK(checkClose(pinsAll, 10,              VI.GetForceV(pinsAll),        PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 10,              VI.GetForceVRange(pinsAll),   PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 50e-3 * gangFactor,  VI.GetMeasureIRange(pinsAll), PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, 41e-3 * gangFactor,  VI.GetClampImax(pinsAll),     PRECISION));
        VERBOSE_CHECK(checkClose(pinsAll, -45e-3 * gangFactor, VI.GetClampImin(pinsAll),     PRECISION));

        //Make sure the special handling doesn't exist.
        VERBOSE(VI.Connect(pinVM, VI_TO_DUT, VI_MODE_VM));
        NEGATIVE(VI.Gate(pinVM, VI_GATE_OFF_LOZ));
    }

    VERBOSE(VI.Initialize(pinsAll));
}
#endif

#if TEST_SPR193447
//------------------------------------------------------------------------------
// SPR193447: For VI.Disconnect() on a VM-mode pin, it should do the GateOffHiZ
//   before the disconnection, disconnect, and then put the gate state back to the desired one.
//------------------------------------------------------------------------------
TEST(Spr193447_IntermediateGateOffHiZForVmPinInDisconnect)
{
    const PinML pinVM  ("vi100_32_pin1_A" ); //vm
    const PinML pinRM  ("vi100_32_pin17_A"); //remote
    const PinML pinsAll("vi100_32_pin1_A+vi100_32_pin17_A");

    subTestHeader("Check the GateState after leaving VM mode");
    {
        //After connect/disconnecting a pin from VM mode, the gate state is what the pin is before VM mode.
        VERBOSE(VI.Initialize(pinsAll));

        subTestHeader("Gate() -> to VM -> Disconnect()");
        VERBOSE(VI.Gate(pinsAll, VI_GATE_ON));
        VERBOSE(VI.Connect(pinRM, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Connect(pinsAll, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Disconnect(pinsAll));
        VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_ON, VI.GetGateState(pinsAll)));
        VERBOSE_CHECK(checkRegister(pinsAll, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
                    { DUT_CONNECT_GATE, DUT_CONNECT_GATE_OFFSET, 1 }
                }));

        VERBOSE(VI.Gate(pinsAll, VI_GATE_OFF_HIZ));
        VERBOSE(VI.Connect(pinRM, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Connect(pinsAll, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Disconnect(pinsAll));
        VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_OFF_HIZ, VI.GetGateState(pinsAll)));
        VERBOSE_CHECK(checkRegister(pinsAll, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
                    { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , 0 },
                    { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, 1 }
                }));

        VERBOSE(VI.Gate(pinsAll, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Connect(pinRM, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Connect(pinsAll, VI_TO_DUT, VI_MODE_VM));
        VERBOSE(VI.Disconnect(pinsAll));
        VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_OFF_LOZ, VI.GetGateState(pinsAll)));
        VERBOSE_CHECK(checkRegister(pinsAll, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
                    { DUT_CONNECT_GATE     , DUT_CONNECT_GATE_OFFSET     , 0 },
                    { DUT_CONNECT_GATE_MODE, DUT_CONNECT_GATE_MODE_OFFSET, 0 }
                }));
    }
}
#endif

#if TEST_SPR194776
TEST(spr194776_ExtMessageForMeasureDelay)
{
    PrintTestName();

    // Only test in viVi100EUT
    if (gangFactor > 1) {
        subTestHeader("Skipping spr194776_ExtMessageForMeasureDelay test - only running in viVi100EUT");
        return;
    }

    const PinML pins1A  = ("vi100_32_pin1_A");
    const PinML pins2A  = ("vi100_32_pin2_A");
    const PinML pinsAll = ("vi100_32_pin1_A+vi100_32_pin2_A");

    RestoreExtendedValidation restoreExtendedValidation;
    setExtendedValidation(true);

    const FloatM simulatedValue(0.0);    
    FloatM1D resultM1D    (pinsAll.GetNumPins(), 0.0);
    FloatM2D resultM2D    (pinsAll.GetNumPins(), 0.0);
    FloatM1D diffResultM1D(pins1A .GetNumPins(), 0.0);
    FloatM2D diffResultM2D(pins1A .GetNumPins(), 0.0);

    VERBOSE(VI.Gate(pinsAll, VI_GATE_ON));

    // no extended measure delay message when measure delay set to UTL_VOID (auto measure delay)
    VERBOSE(VI.SetMeasureDelay(pinsAll, static_cast<FloatM>(UTL_VOID)));
    VERBOSE(VI.SetSamplesAverageCount(pinsAll, 200));    
    VERBOSE(VI.ClearMeasurements(pinsAll));
    VERBOSE(VI.StartMeasure     (pinsAll, VI_MEASURE_V, VI_MEASURE_SAMPLES));
    VERBOSE(VI.ClearMeasurements(pinsAll));
    VERBOSE(VI.SetMeasureDelay  (pinsAll, static_cast<FloatM>(UTL_VOID), static_cast<FloatM>(UTL_VOID), VI_MEASURE_V));
    VERBOSE(VI.MeasureIAverage  (pinsAll, resultM1D, simulatedValue));
    VERBOSE(VI.MeasureISamples  (pinsAll, resultM2D, simulatedValue));
    VERBOSE(VI.MeasureVAverage  (pinsAll, resultM1D, simulatedValue));
    VERBOSE(VI.MeasureVSamples  (pinsAll, resultM2D, simulatedValue));
    VERBOSE(VI.SetMeasureDelay  (pinsAll, static_cast<FloatM>(UTL_VOID), static_cast<FloatM>(UTL_VOID), VI_MEASURE_VDIFF));
    VERBOSE(VI.ClearMeasurements(pinsAll));
    VERBOSE(VI.StartMeasureDiff (pins1A, pins2A, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE));
    VERBOSE(VI.MeasureVdiffAverage(pins1A, pins2A, diffResultM1D, simulatedValue));
    VERBOSE(VI.MeasureVdiffSamples(pins1A, pins2A, diffResultM2D, simulatedValue));

    //VERBOSE(VI.InitializeMeasure(pinsAll));

    // no extended measure delay message for VI.SetMeasureDelay() and VI.SetSamplesAverageCount()
    VERBOSE (VI.SetSamplesAverageCount(pinsAll, 100));
    VERBOSE (VI.SetMeasureDelay    (pinsAll, VI100_DEF_MEASURE_DELAY, VI100_DEF_MEASURE_DELAY, VI_MEASURE_V));
    VERBOSE (VI.SetMeasureDelay    (pinsAll, VI100_DEF_MEASURE_DELAY_MVD, VI100_DEF_MEASURE_DELAY_MVD, VI_MEASURE_VDIFF));
    VERBOSE (VI.SetSamplesAverageCount(pinsAll, 200));
    VERBOSE (VI.ClearMeasurements  (pinsAll));
    NEGATIVE(VI.MeasureIAverage    (pinsAll, resultM1D, simulatedValue));
    NEGATIVE(VI.MeasureISamples    (pinsAll, resultM2D, simulatedValue));
    NEGATIVE(VI.MeasureVAverage    (pinsAll, resultM1D, simulatedValue));
    NEGATIVE(VI.MeasureVSamples    (pinsAll, resultM2D, simulatedValue));
    VERBOSE (VI.ClearMeasurements  (pinsAll));
    NEGATIVE(VI.StartMeasure       (pinsAll, VI_MEASURE_V, VI_MEASURE_SAMPLES));
    NEGATIVE(VI.MeasureVdiffAverage(pins1A, pins2A, diffResultM1D, simulatedValue));
    NEGATIVE(VI.MeasureVdiffSamples(pins1A, pins2A, diffResultM2D, simulatedValue));
    VERBOSE (VI.ClearMeasurements  (pinsAll));
    NEGATIVE(VI.StartMeasureDiff   (pins1A, pins2A, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE));

    // VI.Initialize() and VI.InitializeMeasure() should reset auto measure delay state to default(true)
    VERBOSE(VI.SetMeasureDelay(pinsAll, VI100_DEF_MEASURE_DELAY_MVD, VI100_DEF_MEASURE_DELAY_MVD, VI_MEASURE_VDIFF));
    VERBOSE(VI.SetSamplesAverageCount(pinsAll, 200));
    VERBOSE(VI.Initialize(pinsAll));
    VERBOSE(VI.Gate(pinsAll, VI_GATE_ON));
    VERBOSE(VI.MeasureVdiffAverage(pins1A, pins2A, diffResultM1D, simulatedValue));

    VERBOSE(VI.SetMeasureDelay  (pinsAll, VI100_DEF_MEASURE_DELAY_MVD, VI100_DEF_MEASURE_DELAY_MVD, VI_MEASURE_VDIFF));
    VERBOSE(VI.SetSamplesAverageCount(pinsAll, 200));
    VERBOSE(VI.InitializeMeasure(pinsAll));
    VERBOSE(VI.MeasureVdiffSamples(pins1A, pins2A, diffResultM2D, simulatedValue));

    // restore to default state
    VERBOSE(VI.InitializeMeasure(pinsAll));
    VERBOSE(VI.Gate(pinsAll, VI_GATE_OFF_LOZ));
}
#endif

#if TEST_INITIALIZE
//------------------------------------------------------------------------------
// Test supported Initialization API. Use API's to set non-default values, call VI.Initialize, Use Get API's to validate default values.
// Note: This test should be the second to last one.
//------------------------------------------------------------------------------
TEST(Initialize)
{
    PrintTestName();

    std::stringstream ss;
    const StringS notDefSyncRef("MySyncRef1");
    CHECK(PrepSyncTable("MySyncTable"));

    const PinML& allPins        (pinMainAB+pinGangableAB);
    const PinML& allGangablePins(pinGangableAB+pinDyanGangSlaveAB);
    CHECK(pinMainAB.Valid());

    // Using pins.GetText() as the waveform name so that each pin group will have a specific waveform name.
    const StringS& waveform(pinMainAB.GetText());

    subTestHeader("Write properties to non-default value and then verify the property values of the main testing pins written correctly");
    {
        ss.str(""); ss.clear();
        ss << "pins " << pinMainAB;
        subTestHeader(ss.str());

        // NOTE: The helper SetNonDefaultsByAPIs will define and use waveforms with this waveform name. So, we need to delete these waveforms at the end of this test.
        SetNonDefaultsByAPIs(pinMainAB, pinMainA, pinMainB, pinGangableAB, pinGangableA, pinGangableB, gangFactor, notDefSyncRef, waveform);
        CheckNonDefaultsByAPIs(pinMainAB, pinGangableAB, gangFactor, waveform);
        CheckNonDefaultRegisters(pinMainAB, waveform);
        // x: uninitialized
        // o: initialized
        // slot   3   4   5   6
        // site1  x   x   x   x
        // site2  x   x   x   x
    }

    LTXC::Cosmos::BitMask slotInitialized;

    subTestHeader("Verify the SITE_1 property values changed to default values after calling VI.Initialize");
    RunTime.SetActiveSites(SITE_1);
    VERBOSE(VI.Initialize(allPins));
    for (Core::SlotRsrcIter slotItr(UTL_GetInternalPinML(allPins).GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
        slotInitialized += slotItr.getSlotId();
    }
    CheckDefaultRegisters(pinMainAB, true, "");
    CheckDefaultsByAPIs(pinMainAB, gangFactor, ""); // NOTE: No need to check waveforms since VI.Initialize doesn't reset waveform properties in waveform manager.
    CheckDefaultRegisters(allGangablePins, true, ""); // NOTE: VI.Initialize will ungang the dynamic pins.
    CheckDefaultsByAPIs(allGangablePins, 1, ""); // NOTE: VI.Initialize will ungang the dynamic pins.
    // x: uninitialized
    // o: initialized
    // slot   3   4   5   6
    // site1  o   x   x   x
    // site2  x   x   x   x

    subTestHeader("Verify the SITE_2 property values were non-default values");
    RunTime.SetActiveSites(SITE_2);
    CheckNonDefaultsByAPIs(pinMainAB, pinGangableAB, gangFactor, waveform);
    CheckNonDefaultRegisters(pinMainAB, waveform);

    subTestHeader("Verify the SITE_2 property values changed to default values after calling VI.Initialize");
    VERBOSE(VI.Initialize(allPins));
    for (Core::SlotRsrcIter slotItr(UTL_GetInternalPinML(allPins).GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
        slotInitialized += slotItr.getSlotId();
    }
    CheckDefaultRegisters(pinMainAB, true, "");
    CheckDefaultsByAPIs(pinMainAB, gangFactor, ""); // NOTE: No need to check waveforms since VI.Initialize doesn't reset waveform properties in waveform manager.
    CheckDefaultRegisters(allGangablePins, true, ""); // NOTE: VI.Initialize will ungang the dynamic pins.
    CheckDefaultsByAPIs(allGangablePins, 1, ""); // NOTE: VI.Initialize will ungang the dynamic pins.
    // x: uninitialized
    // o: initialized
    // slot   3   4   5   6
    // site1  o   x   x   x
    // site2  o   x   x   x

    subTestHeader("Verify other boards were non-default values and changed to default values after calling VI.Initialize");
    RunTime.SetActiveSites(SITE_1 + SITE_2);
    {
        bool hasSlotInitialized(false);
        for (Core::SlotRsrcIter slotItr(UTL_GetInternalPinML(allPins).GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
            if (slotInitialized[slotItr.getSlotId()]) {
                hasSlotInitialized = true;
                break;
            }
        }
        if (!hasSlotInitialized) {
            ss.str(""); ss.clear();
            ss << "pins " << pinMainAB;
            subTestHeader(ss.str());

            CheckNonDefaultsByAPIs(pinMainAB, pinGangableAB, gangFactor, waveform);
            CheckNonDefaultRegisters(pinMainAB, waveform);
            VERBOSE(VI.Initialize(allPins));
            for (Core::SlotRsrcIter slotItr(UTL_GetInternalPinML(allPins).GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
                slotInitialized += slotItr.getSlotId();
            }

            CheckDefaultRegisters(pinMainAB, true, "");
        }
    }
    // x: uninitialized
    // o: initialized
    // slot   3   4   5   6
    // site1  o   o   o   o
    // site2  o   o   o   o

    {
        VERBOSE(VI.DisconnectSourceTrigger(pinMainAB, VI_TRIGGER_START));
        VERBOSE(VI.DisconnectSourceTrigger(pinMainAB, VI_TRIGGER_STEP));
        VERBOSE(VI.StopWaveform(pinMainAB));
        VERBOSE(VI.DeleteWaveform(waveform));
    }

    // test on unganged
    if (gangFactor == 1) {
        subTestHeader("Test two sites in one board, Verity SITE_1 and SITE_2 changed to default values after calling VI.Initialize");
        SetActiveAdapterboard("AdapterBoard_vi100_TwoSitesInOneBoard");
        CHECK(pinMainAB.Valid());
        CHECK(pinMainAB.Valid());
        CHECK(pinMainAB.Valid());
        CHECK(PrepSyncTable("MySyncTable"));
        SetNonDefaultsByAPIs(pinMainAB, pinMainA, pinMainB, UTL_VOID, UTL_VOID, UTL_VOID, gangFactor, notDefSyncRef, waveform);
        CheckNonDefaultsByAPIs(pinMainAB, UTL_VOID, gangFactor, waveform);
        CheckNonDefaultRegisters(pinMainAB, waveform);
        RunTime.SetActiveSites(SITE_1);
        VERBOSE(VI.Initialize(pinMainAB));
        RunTime.SetActiveSites(SITE_1 + SITE_2);
        CheckDefaultRegisters(pinMainAB, true, "");
        CheckDefaultsByAPIs(pinMainAB, gangFactor, ""); // NOTE: No need to check waveforms since VI.Initialize doesn't reset waveform properties in waveform manager.
    }
}
#endif

#if TEST_NEGATIVE_BAD_ADAPTERBOARD
//------------------------------------------------------------------------------
// Negative test of bad_lb
// Note: This test should be the last one.
//------------------------------------------------------------------------------
TEST(NegativeBadAdapterboard)
{
    PrintTestName();

    // Only test in viVi100EUT
    if (gangFactor > 1) {
        subTestHeader("Skipping NegativeBadAdapterboard test - only running in viVi100EUT");
        return;
    }

    SetActiveAdapterboard("bad_lb");

    const PinML vi100_pintype_max_cload_higher_hw_constraint_A ("GoodHigherHWMaxConstraintCload_A");
    const PinML vi100_pintype_max_cload_higher_hw_constraint_B ("GoodHigherHWMaxConstraintCload_B");
    const PinML vi100_pintype_max_cload_higher_hw_constraint_AB("GoodHigherHWMaxConstraintCload_AB");
    const PinML vi100_pintype_max_cload_higher_hw_and_min_constraint_A ("GoodMinHigherHWMaxConstraintCload_A");
    const PinML vi100_pintype_max_cload_higher_hw_and_min_constraint_B ("GoodMinHigherHWMaxConstraintCload_B");
    const PinML vi100_pintype_max_cload_higher_hw_and_min_constraint_AB("GoodMinHigherHWMaxConstraintCload_AB");

    struct BadLBTestPinStruct
    {
        const PinML& pinsA;
        const PinML& pinsB;
        const PinML& pinsAB;

        BadLBTestPinStruct(const PinML& pinsA, const PinML& pinsB, const PinML& pinsAB) :
            pinsA(pinsA), pinsB(pinsB), pinsAB(pinsAB){}
    };

    const std::vector <BadLBTestPinStruct> badLBTestPinStructs = {
        // pinsA                                                   pinsB                                                   pinsAB
        {  vi100_pintype_max_cload_higher_hw_constraint_A,         vi100_pintype_max_cload_higher_hw_constraint_B,         vi100_pintype_max_cload_higher_hw_constraint_AB  },
        {  vi100_pintype_max_cload_higher_hw_and_min_constraint_A, vi100_pintype_max_cload_higher_hw_and_min_constraint_B, vi100_pintype_max_cload_higher_hw_and_min_constraint_AB },
    };

    for (BadLBTestPinStruct test : badLBTestPinStructs) {
        const int numPinsA (test.pinsA.GetNumPins());
        const int numPinsAB(test.pinsAB.GetNumPins());
        VITestKelvinResultStruct results;
        FloatM2D simMVM2D(2, numPinsA);
        FloatM2D testKelvinLoLimitM2D(2, numPinsA);
        FloatM2D testKelvinHiLimitM2D(2, numPinsA);
        results.TestResultHigh = TMResultM1D(numPinsA);
        results.TestResultLow = TMResultM1D(numPinsA);
        results.MeasureVoltage = FloatM2D(2, numPinsA);

        VERBOSE(VI.Connect(test.pinsA, VI_TO_DUT, VI_MODE_REMOTE));
        NEGATIVE(VI.TestKelvin(test.pinsA, results, simMVM2D));

        NEGATIVE(VI.SetBandwidthV(test.pinsAB, VI100_DEF_COMPENSATION_TYPE, -1.0));
        NEGATIVE(VI.SetBandwidthV(test.pinsAB, VI100_DEF_COMPENSATION_TYPE, 101.0e-6));
        if (test.pinsA == vi100_pintype_max_cload_higher_hw_and_min_constraint_A) {
            NEGATIVE(VI.SetBandwidthV(test.pinsAB, VI100_DEF_COMPENSATION_TYPE, 0.0));
        }

        // restore defaults
        VERBOSE(VI.Disconnect(test.pinsA));
    }
}
#endif

#if TEST_POC_SV_TYPED_DCTEST
//------------------------------------------------------------------------------
// This test block is intended to verify the update of DCTEST to support VI100.
// The manner of writing this test block is for PoC and not match the style of
//   official EUT.
//------------------------------------------------------------------------------
TEST(SvTyped_DCTEST_PoC)
{
    PrintTestName();

    const PinML&   pinsMaster(pinGangableAB);
    const unsigned numPins   (pinsMaster.GetNumPins());

    auto ShowInfo = [&pinsMaster, &numPins]() -> void {
        std::cout << "VI.GetMeasureVRange(pinsMaster): " << VI.GetMeasureVRange(pinsMaster) << std::endl;
        std::cout << "VI.GetClampVmax(pinsMaster): " <<  VI.GetClampVmax(pinsMaster) << std::endl;
        std::cout << "VI.GetClampVmin(pinsMaster): " <<  VI.GetClampVmin(pinsMaster) << std::endl;
        std::cout << "VI.GetMeasureIRange(pinsMaster): " << VI.GetMeasureIRange(pinsMaster) << std::endl;
        std::cout << "VI.GetClampImax(pinsMaster): " <<  VI.GetClampImax(pinsMaster) << std::endl;
        std::cout << "VI.GetClampImin(pinsMaster): " <<  VI.GetClampImin(pinsMaster) << std::endl;
    };

    auto SetMV = [&pinsMaster, &numPins](double mv) -> void {
            std::cout << "ForceI 0A and set Vclamps and MV to " << mv << std::endl;
            FloatM1D forceValue(numPins, 0);
            FloatM1D forceRange(numPins, 0);
            FloatM1D measRange (numPins, mv);
            FloatM1D clampMax  (numPins, mv);
            FloatM1D clampMin  (numPins, -mv);
            VERBOSE(VI.Force(pinsMaster, VI_FORCE_I, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID));
    };

    auto SetMI = [&pinsMaster, &numPins](double mi) -> void {
        std::cout << "ForceV 0V and set Iclamps and MI to " << mi << std::endl;
        FloatM1D forceValue(numPins, 0);
        FloatM1D forceRange(numPins, 0);
        FloatM1D measRange (numPins, mi);
        FloatM1D clampMax  (numPins, mi);
        FloatM1D clampMin  (numPins, -mi);
        VERBOSE(VI.Force(pinsMaster, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID));
    };

    //Driver issue: local property won't be stuffed with PropertyManager.
    SetMV(125);

    {
        // static void		Setup	(const PinML&				Pins,
        // 					 const VIForceTypeS&		ForceType,
        //                      const FloatM1D&			ForceValue,
        //                      const FloatM1D&			ForceRange,
        // 					 const VIMeasureTypeS&		MeasureType,
        //                      const FloatM1D&			MeasureRange,
        //                      const FloatM1D&			ClampMaxValue,
        //                      const FloatM1D&			ClampMinValue,
        //                      const FloatM1D&			HighLimit,
        //                      const FloatM1D&			LowLimit);

        // static void		Measure (const PinML&					Pins,
        // 				 const MeasureMethodS&			MeasureMethod,
        // 				 const OptimizationMethodS&		OptimizationMethod,
        // 				 const VIConnectSequenceS&		Sequence,
        // 				 const FloatS&					SettlingDelay,
        // 				 const FloatM1D&				MeasureDelay,
        // 				 const UnsignedM1D&				Average,
        //                  	   FloatM1D&				Result,
        // 				 const FloatM1D&				SimulatedValue);

        std::cout << "========DCTEST - FVMV ==========" << std::endl;
        SetMV(0);
        ShowInfo();

        FloatM1D forceValue(numPins, 10.0);
        FloatM1D forceRange(numPins, 10.0);
        FloatM1D measRange (numPins, 10.0);
        FloatM1D clampMax  (numPins, 0.2);
        FloatM1D clampMin  (numPins, -0.2);
        FloatM1D hiLimit   (numPins, 10.0);
        FloatM1D loLimit   (numPins, -10.0);

        VERBOSE(DCTEST.Setup (pinsMaster, VI_FORCE_V, forceValue, forceRange, VI_MEASURE_V,
                              measRange, clampMax, clampMin, hiLimit, loLimit));

        FloatS   settleDelay(UTL_VOID);
        FloatM1D measDelay  (UTL_VOID);
        FloatM1D numSamples (numPins, 2048);
        FloatM1D result     (UTL_VOID);
        FloatM1D simValue   (numPins, 7788.0);

        VERBOSE(DCTEST.Measure(pinsMaster, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
                               settleDelay, measDelay, numSamples, result, simValue));
        ShowInfo();
    }

    {
        std::cout << "========DCTEST - FVMI ==========" << std::endl;
        SetMV(0);
        ShowInfo();

        FloatM1D forceValue(numPins, 10.0);
        FloatM1D forceRange(numPins, 10.0);
        FloatM1D measRange (numPins, 5e-2); //MI
        FloatM1D clampMax  (numPins, 5e-2);
        FloatM1D clampMin  (numPins, -5e-2);
        FloatM1D hiLimit   (numPins, 10.0);
        FloatM1D loLimit   (numPins, -10.0);

        VERBOSE(DCTEST.Setup (pinsMaster, VI_FORCE_V, forceValue, forceRange, VI_MEASURE_I,
                              measRange, clampMax, clampMin, hiLimit, loLimit));

        FloatS   settleDelay(UTL_VOID);
        FloatM1D measDelay  (UTL_VOID);
        FloatM1D numSamples (numPins, 2048);
        FloatM1D result     (UTL_VOID);
        FloatM1D simValue   (numPins, 7788.0);

        VERBOSE(DCTEST.Measure(pinsMaster, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
                               settleDelay, measDelay, numSamples, result, simValue));
        ShowInfo();
    }

    {
        std::cout << "========DCTEST - FIMI ==========" << std::endl;
        SetMI(0);
        ShowInfo();

        FloatM1D forceValue(numPins, 0.2);
        FloatM1D forceRange(numPins, 0.2);
        FloatM1D measRange (numPins, 5e-3); //MI
        FloatM1D clampMax  (numPins, 1.1);
        FloatM1D clampMin  (numPins, -1.1);
        FloatM1D hiLimit   (numPins, 10.0);
        FloatM1D loLimit   (numPins, -10.0);

        std::cout << "measRange: " << measRange << std::endl;

        VERBOSE(DCTEST.Setup (pinsMaster, VI_FORCE_I, forceValue, forceRange, VI_MEASURE_I,
                              measRange, clampMax, clampMin, hiLimit, loLimit));

        FloatS   settleDelay(UTL_VOID);
        FloatM1D measDelay  (UTL_VOID);
        FloatM1D numSamples (numPins, 2048);
        FloatM1D result     (UTL_VOID);
        FloatM1D simValue   (numPins, 7788.0);

        VERBOSE(DCTEST.Measure(pinsMaster, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
                               settleDelay, measDelay, numSamples, result, simValue));
        ShowInfo();
    }

    {
        std::cout << "========DCTEST - FIMV (good)==========" << std::endl;
        SetMV(0);
        ShowInfo();
        FloatM1D forceValue(numPins, 0.2);
        FloatM1D forceRange(numPins, 0.2);
        FloatM1D measRange (numPins, 2.5); //MV
        FloatM1D clampMax  (numPins, 2.5);
        FloatM1D clampMin  (numPins, -2.5);
        FloatM1D hiLimit   (numPins, 10.0);
        FloatM1D loLimit   (numPins, -10.0);

        std::cout << "measRange: " << measRange << std::endl;
        VERBOSE(DCTEST.Setup (pinsMaster, VI_FORCE_I, forceValue, forceRange, VI_MEASURE_V,
                              measRange, clampMax, clampMin, hiLimit, loLimit));

        FloatS   settleDelay(UTL_VOID);
        FloatM1D measDelay  (UTL_VOID);
        FloatM1D numSamples (numPins, 2048);
        FloatM1D result     (UTL_VOID);
        FloatM1D simValue   (numPins, 7788.0);

        VERBOSE(DCTEST.Measure(pinsMaster, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
                               settleDelay, measDelay, numSamples, result, simValue));
        ShowInfo();
    }

    {
        std::cout << "========DCTEST - FIMV (fail: mvRange out of range)==========" << std::endl;
        SetMV(0);
        ShowInfo();
        FloatM1D forceValue(numPins, 0.2);
        FloatM1D forceRange(numPins, 0.2);
        FloatM1D measRange (numPins, 125.0); //MV
        FloatM1D clampMax  (numPins, 2.5);
        FloatM1D clampMin  (numPins, -2.5);
        FloatM1D hiLimit   (numPins, 10.0);
        FloatM1D loLimit   (numPins, -10.0);

        std::cout << "measRange: " << measRange << std::endl;
        VERBOSE(DCTEST.Setup (pinsMaster, VI_FORCE_I, forceValue, forceRange, VI_MEASURE_V,
                              measRange, clampMax, clampMin, hiLimit, loLimit));

        FloatS   settleDelay(UTL_VOID);
        FloatM1D measDelay  (UTL_VOID);
        FloatM1D numSamples (numPins, 2048);
        FloatM1D result     (UTL_VOID);
        FloatM1D simValue   (numPins, 7788.0);

        VERBOSE(DCTEST.Measure(pinsMaster, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
                               settleDelay, measDelay, numSamples, result, simValue));
        ShowInfo();
    }

    {
        std::cout << "========DCTEST - FIMVI (fail: unsupported measure type) ==========" << std::endl;
        SetMV(0);
        ShowInfo();
        FloatM1D forceValue(numPins, 0.2);
        FloatM1D forceRange(numPins, 0.2);
        FloatM1D measRange (numPins, 2.5); //MV
        FloatM1D clampMax  (numPins, 2.5);
        FloatM1D clampMin  (numPins, -2.5);
        FloatM1D hiLimit   (numPins, 10.0);
        FloatM1D loLimit   (numPins, -10.0);

        std::cout << "measRange: " << measRange << std::endl;
        VERBOSE(DCTEST.Setup (pinsMaster, VI_FORCE_I, forceValue, forceRange, VI_MEASURE_V_I,
                              measRange, clampMax, clampMin, hiLimit, loLimit));

        FloatS   settleDelay(UTL_VOID);
        FloatM1D measDelay  (UTL_VOID);
        FloatM1D numSamples (numPins, 2048);
        FloatM1D result     (UTL_VOID);
        FloatM1D simValue   (numPins, 7788.0);

        VERBOSE(DCTEST.Measure(pinsMaster, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
                               settleDelay, measDelay, numSamples, result, simValue));
        ShowInfo();
    }
}
#endif

#if TEST_POC_SYS_CONNECTION
namespace {
#define DBGPrint(fmt, ...) do {                 \
        DbgMsgBlock::PrintIndent();             \
        printf(fmt __VA_OPT__(,) __VA_ARGS__);  \
        printf("\n");                           \
    } while(false)

#define DBGCout DbgMsgBlock::PrintIndent(); std::cout

    const char * indentArr[] = {
        "",
        "--",
        "----",
        "------",
        "--------",
        "----------",
    };

    struct DbgMsgBlock {
        static int indentLvl;
        DbgMsgBlock(const char *title) {
            PrintIndent();
            printf("%s {\n", title);
            ++indentLvl;
        }
        ~DbgMsgBlock() {
            --indentLvl;
            PrintIndent();
            printf("}\n");
        }

        static void PrintIndent() {
            printf("%s", indentArr[indentLvl]);
        }
    };
    int DbgMsgBlock::indentLvl = 0;

    struct RegValues {
        struct vals_t {
            unsigned valTH_DC_DMM;
            unsigned valTH_DC_CSR;
            unsigned valIORLY_SE1; //ref pin
            unsigned valIORLY_SE2; //test pin
            unsigned valSW_CAL   ;
            unsigned valCALBUS   ;

            bool operator == (const vals_t& ot) const = default;
        };

        enum : unsigned {arrSZ = sizeof(vals_t)/sizeof(unsigned) };

        union u_t{
            unsigned arr[arrSZ];
            vals_t vals;
        } data;

        static_assert(sizeof(u_t) == sizeof(vals_t), "");

        RegValues() = default;

        bool operator == (const RegValues& ot) const {
            return ot.data.vals == data.vals;
        }

        RegValues(unsigned valTH_DC_DMM,
                  unsigned valTH_DC_CSR,
                  unsigned valIORLY_SE1,
                  unsigned valIORLY_SE2,
                  unsigned valSW_CAL   ,
                  unsigned valCALBUS   )
        {
            data.vals.valTH_DC_DMM = (valTH_DC_DMM);
            data.vals.valTH_DC_CSR = (valTH_DC_CSR);
            data.vals.valIORLY_SE1 = (valIORLY_SE1);
            data.vals.valIORLY_SE2 = (valIORLY_SE2);
            data.vals.valSW_CAL    = (valSW_CAL   );
            data.vals.valCALBUS    = (valCALBUS   );
        }

        RegValues GetSetBits(const RegValues& dest) const {
            RegValues ret;
            for (unsigned i = 0; i < arrSZ; ++i)
                ret.data.arr[i] = (data.arr[i] ^ dest.data.arr[i]) & dest.data.arr[i];
            return ret;
        }

        RegValues GetClearBits(const RegValues& dest) const {
            RegValues ret;
            for (unsigned i = 0; i < arrSZ; ++i)
                ret.data.arr[i] = (data.arr[i] ^ dest.data.arr[i]) & ~dest.data.arr[i];
            return ret;
        }

        explicit operator std::string() const {
            int sz = 256, len = 0;
            char arr[256], *pbuff = arr;
            pbuff += (len = snprintf(pbuff, sz -= len, "    Sys : reg TH_DC_DMM: 0x%08X\n", data.vals.valTH_DC_DMM));
            pbuff += (len = snprintf(pbuff, sz -= len, "    Sys : reg TH_DC_CSR: 0x%08X\n", data.vals.valTH_DC_CSR));
            pbuff += (len = snprintf(pbuff, sz -= len, "    Ref : reg IORLY_SE : 0x%08X\n", data.vals.valIORLY_SE1));
            pbuff += (len = snprintf(pbuff, sz -= len, "    Pin : reg IORLY_SE : 0x%08X\n", data.vals.valIORLY_SE2));
            pbuff += (len = snprintf(pbuff, sz -= len, "    Seg : reg SW_CAL   : 0x%08X\n", data.vals.valSW_CAL   ));
            pbuff += (len = snprintf(pbuff, sz -= len, "    Slot: reg CALBUS   : 0x%08X\n", data.vals.valCALBUS   ));
            return std::string(arr);
        }

        static void Print(const char *pszTitle, const RegValues& v) {
        }
        static void Print(const char *pszTitle, const RegValues& v1, const RegValues& v2) {
            DBGPrint("%s\n", pszTitle);
            DBGPrint("src\n%s", static_cast<std::string>(v1).c_str());
            DBGPrint("des\n%s", static_cast<std::string>(v2).c_str());
            DBGPrint("changed bits in des (set)\n%s", static_cast<std::string>(v1.GetSetBits(v2)).c_str());
            DBGPrint("changed bits in des (clr)\n%s", static_cast<std::string>(v1.GetClearBits(v2)).c_str());
        }
    };
}

//------------------------------------------------------------------------------
// This test block is intended to develope SYS APIs.
// The manner of writing this test block is for PoC and not match the style of
//   official EUT.
//------------------------------------------------------------------------------
TEST(SysConnection_PoC)
{
    PrintTestName();

    PinML pins1A("vi100_32_pin1_A");
    PinML pins2A("vi100_32_pin2_A");
    PinML pins3A("vi100_32_pin3_A");
    PinML pins16A("vi100_32_pin16_A");
    PinML pins17A("vi100_32_pin17_A");
    PinML pinsBank1A("vi100_32_pin1_A+vi100_32_pin2_A+vi100_32_pin3_A+vi100_32_pin4_A");

    auto SetMV = [](const PinML& pinsMaster, double mv) -> void {
        const int numPins = pinsMaster.GetNumPins();
        std::cout << pinsMaster << "ForceI 0A and set Vclamps and MV to " << mv << std::endl;
        FloatM1D forceValue(numPins, 0);
        FloatM1D forceRange(numPins, 0);
        FloatM1D measRange (numPins, mv);
        FloatM1D clampMax  (numPins, mv);
        FloatM1D clampMin  (numPins, -mv);
        VERBOSE(VI.Force(pinsMaster, VI_FORCE_I, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID));
    };

    auto SetMI = [](const PinML& pinsMaster, double mi) -> void {
        const int numPins = pinsMaster.GetNumPins();
        std::cout << pinsMaster << "ForceV 0V and set Iclamps and MI to " << mi << std::endl;
        FloatM1D forceValue(numPins, 0);
        FloatM1D forceRange(numPins, 0);
        FloatM1D measRange (numPins, mi);
        FloatM1D clampMax  (numPins, mi);
        FloatM1D clampMin  (numPins, -mi);
        VERBOSE(VI.Force(pinsMaster, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID));
    };

    //to ensure the definitions of the pins work well
    SetMV(pins1A, 0);
    SetMV(pinsBank1A, 0);
    SetMI(pins1A, 0);
    SetMI(pinsBank1A, 0);

    //learn the code from PMVIx. Try SYS.Connect(). I expect it will report an error.
    PinML dvmPins = "dvmpin";

    //SYS.Connect(pins1A, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
    // VERBOSE(SYS.Disconnect(pins1A, dvmPins));
    // VERBOSE(SYS.DisconnectAll());

    const Sites savedSites(ActiveSites);

    auto CheckRegisters = [&](const char *pszTitle, const PinML& Pins, const PinML& RefPins, const PinML& DmmPins) -> RegValues {
        DbgMsgBlock xx(pszTitle);
        //1. Check SYSTEM registers
        // 1.1 get DMM THCTL slot

        auto getThctlSlotFromSlot = [](int slot) -> int {
            Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
            int cage;
            translator.systemSlot2physicalCageSlot(slot, cage);
            return translator.physicalCageSlot2systemSlot(cage, 30);
        };
        utl_IPinML IPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter piter = IPins.Begin();
        const Core::ResourceItem& rsrcItem = piter->GetTesterBusResourceItem();
        const int slot = piter->GetBoardSlot();
        const int thctlSlot = getThctlSlotFromSlot(slot);

        utl_IPinML IPinsRef = UTL_GetInternalPinML(RefPins);
        utl_IPinMLIter piterRef = IPinsRef.Begin();
        const Core::ResourceItem& rsrcItemRef = piterRef->GetTesterBusResourceItem();
        const int slotRef = piterRef->GetBoardSlot();
        const int thctlSlotRef = getThctlSlotFromSlot(slotRef);

        utl_IPinML IPinsDmm = UTL_GetInternalPinML(DmmPins);
        utl_IPinMLIter piterDmm = IPinsDmm.Begin();
        const Core::ResourceItem& rsrcItemDmm = piterDmm->GetTesterBusResourceItem();
        const int slotDmm = piterDmm->GetBoardSlot();
        const int thctlSlotDmm = getThctlSlotFromSlot(slotDmm);

        DBGCout << "[VI100Pin] rsrcItem: " << rsrcItem << ", slot: " << slot << ", ThctlSlot: " << thctlSlot << std::endl;
        DBGCout << "[VI100Ref] rsrcItem: " << rsrcItemRef << ", slot: " << slotRef << ", ThctlSlot: " << thctlSlotRef << std::endl;
        DBGCout << "[DVMPin]   rsrcItem: " << rsrcItemDmm << ", slot: " << slotDmm << ", ThctlSlot: " << thctlSlotDmm << std::endl;

        auto sysReadReg = [](XDB::REG_ADDR_TYPE regAddr, unsigned int slot, unsigned int segment = 2) -> unsigned {
            Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
            if (instr) {
                Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
                reg.setRegisterBus( regBus );
                return reg.read(regAddr);
            }
            else {
                std::stringstream detail;
                detail<<"Slot="<<slot;
                COSMOS_THROW(Cosmos::RuntimeError,
                             "system_phx::sysWriteReg instrument does not exist.", detail.str());
            }
        };
        // const unsigned valThDcDmm = sysReadReg(THCTL::SEG2::THC::TH_DC_DMM, thctlSlotDmm);
        const unsigned valThDcDmm = sysReadReg(THCTL::SEG2::THC::TH_DC_DMM, thctlSlot);
        const unsigned valThDcCsr = sysReadReg(THCTL::SEG2::THC::TH_DC_CSR, thctlSlot);
        // DBGPrint("Sys:");
        // DBGPrint("    reg TH_DC_DMM: 0x%08X", valThDcDmm);
        // DBGPrint("    reg TH_DC_CSR: 0x%08X", valThDcCsr);

        //2. Check VI100 registers
        auto vi100ReadReg = [](const Core::Resource& rsrc, XDB::REG_ADDR_TYPE regAddr) -> unsigned {
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register &reg(hwc.getRegister());

            reg.setResource(rsrc);
            unsigned val = reg.read(regAddr);
            return val;
        };
        auto vi100CpinReadReg = [](const Core::Resource& rsrc, XDB::REG_ADDR_TYPE regAddr) -> unsigned {
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register &reg(hwc.getRegister());

            reg.setResource(rsrc);
            int slot = rsrc.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            Core::RegisterBus &regBus(instr->getRegisterBusByIndex(0));
            reg.setRegisterBus(regBus);
            unsigned val = reg.read(regAddr);
            return val;
        };
        //B per-channel
        // VI100_CommonUtil::ConnectChannelSwitches(refPins, VI100_CommonUtil::HS_CLS, VI100_CommonUtil::CONNECT);  //HS_CLS
        const unsigned valIorlySeRef = vi100ReadReg(rsrcItemRef, LTXC::PHX_VI100::SEG1::VIC::IORLY_SE);
        // VI100_CommonUtil::ConnectChannelSwitches(pins, VI100_CommonUtil::HS_CAL, VI100_CommonUtil::CONNECT);     //HS_CAL
        const unsigned valIorlySe = vi100ReadReg(rsrcItem, LTXC::PHX_VI100::SEG1::VIC::IORLY_SE);
        //C per-segment
        // VI100_CommonUtil::ConnectSegmentCalSwitches(pins, VI100_CommonUtil::SW_HS_LS, VI100_CommonUtil::CONNECT);//HS_LS_CA
        const unsigned valSwCal = vi100ReadReg(rsrcItem, LTXC::PHX_VI100::SEG1::VIC::SW_CAL);
        //D per-slot
        // VI100_CommonUtil::ConnectCalBusToBackplane(pins, VI100_CommonUtil::HS | VI100_CommonUtil::LS, VI100_CommonUtil::CONNECT); //BHS_SHS, BLS_SLS
        const unsigned valCalbus = vi100CpinReadReg(rsrcItem, LTXC::PHX_VI100::SEG0::CPIN::CALBUS);

        // DBGPrint("VI100:");
        // DBGPrint("    Ref : reg IORLY_SE: 0x%08X", valIorlySeRef);
        // DBGPrint("    Pin : reg IORLY_SE: 0x%08X", valIorlySe   );
        // DBGPrint("    Seg : reg SW_CAL  : 0x%08X", valSwCal     );
        // DBGPrint("    Slot: reg CALBUS  : 0x%08X", valCalbus    );

        return RegValues(valThDcDmm, valThDcCsr, valIorlySeRef, valIorlySe, valSwCal, valCalbus);
    };

    //negative
    std::cout << "=========Negative Test===============" << std::endl;
    std::cout << "----negative case 1: not one-pin and one-site" << std::endl;
    VERBOSE(SYS.Connect(pins1A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins2A));
    std::cout << "----negative case 2: Pins and RefPins are not consecutive" << std::endl;
    RunTime.SetActiveSites(SITE_1);
    VERBOSE(SYS.Connect(pins1A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins3A));
    RunTime.SetActiveSites(savedSites);
    std::cout << "----negative case 3: Pins and RefPins are consecutive but cross segments" << std::endl;
    RunTime.SetActiveSites(SITE_1);
    VERBOSE(SYS.Connect(pins16A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins17A));
    RunTime.SetActiveSites(savedSites);
    std::cout << "----negative case 4: Pins and RefPins are not identical for DIFF_CM" << std::endl;
    RunTime.SetActiveSites(SITE_1);
    VERBOSE(SYS.Connect(pins16A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_CME_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins17A));
    RunTime.SetActiveSites(savedSites);
    std::cout << "----negative case 5: RefPins are not UTL_VOID for V_SE" << std::endl;
    RunTime.SetActiveSites(SITE_1);
    VERBOSE(SYS.Connect(pins16A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins17A));
    RunTime.SetActiveSites(savedSites);
    // std::cout << "----negative case 4: connect 2 different pairs in a row" << std::endl;
    // RunTime.SetActiveSites(SITE_1);
    // VERBOSE(SYS.Connect(pins1A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins2A));
    // VERBOSE(SYS.Connect(pins2A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins3A));
    // VERBOSE(SYS.DisconnectAll());
    // RunTime.SetActiveSites(savedSites);
    VERBOSE(SYS.DisconnectAll());

    //positive
    std::cout << "=========Positive Test===============" << std::endl;

    std::cout << "----positive case 1: SYS_VI_MODE_DIFF with SYS.DisconnectAll()" << std::endl;
    {
        const RegValues v0 = CheckRegisters("[Registers] Default", pins1A, pins2A, dvmPins);
        for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr){
            std::cout << "@@Site: " << *siteItr << std::endl;
            RunTime.SetActiveSites(*siteItr);
            VERBOSE(SYS.Connect(pins1A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins2A));
            const RegValues v1 = CheckRegisters("[Registers] After DIFF", pins1A, pins2A, dvmPins);
            VERBOSE(SYS.DisconnectAll());
            const RegValues v2 = CheckRegisters("[Registers] After Disconnect", pins1A, pins2A, dvmPins);
            RegValues::Print("cmp: init. -> connect", v0, v1);
            RegValues::Print("cmp: connect -> disconnect", v1, v2);
            RegValues::Print("cmp: init.-> disconnect", v0, v2);
        }
        RunTime.SetActiveSites(savedSites);
    }

    std::cout << "----positive case 2: SYS_VI_MODE_DIFF_CM with SYS.DisconnectAll()" << std::endl;
    {
        const RegValues v0 = CheckRegisters("[Registers] Default", pins1A, pins2A, dvmPins);
        for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr){
            std::cout << "@@Site: " << *siteItr << std::endl;
            RunTime.SetActiveSites(*siteItr);
            VERBOSE(SYS.Connect(pins1A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_CME_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins1A));
            const RegValues v1 = CheckRegisters("[Registers] After DIFF CM", pins1A, pins2A, dvmPins);
            VERBOSE(SYS.DisconnectAll());
            const RegValues v2 = CheckRegisters("[Registers] After Disconnect", pins1A, pins2A, dvmPins);
            RegValues::Print("cmp: init. -> connect", v0, v1);
            RegValues::Print("cmp: connect -> disconnect", v1, v2);
            RegValues::Print("cmp: init.-> disconnect", v0, v2);
        }
        RunTime.SetActiveSites(savedSites);
    }

    std::cout << "----positive case 3: SYS_VI_MODE_SE with SYS.DisconnectAll()" << std::endl;
    {
        const RegValues v0 = CheckRegisters("[Registers] Default", pins1A, pins2A, dvmPins);
        for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr){
            std::cout << "@@Site: " << *siteItr << std::endl;
            RunTime.SetActiveSites(*siteItr);
            VERBOSE(SYS.Connect(pins1A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, UTL_VOID));
            const RegValues v1 = CheckRegisters("[Registers] After SE", pins1A, pins2A, dvmPins);
            VERBOSE(SYS.DisconnectAll());
            const RegValues v2 = CheckRegisters("[Registers] After Disconnect", pins1A, pins2A, dvmPins);
            RegValues::Print("cmp: init. -> connect", v0, v1);
            RegValues::Print("cmp: connect -> disconnect", v1, v2);
            RegValues::Print("cmp: init.-> disconnect", v0, v2);
        }
        RunTime.SetActiveSites(savedSites);
    }

    // std::cout << "----positive case 2: with SYS.Disconnect()" << std::endl;
    // for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr){
    //     std::cout << "@@Site: " << *siteItr << std::endl;
    //     RunTime.SetActiveSites(*siteItr);
    //     VERBOSE(SYS.Connect(pins1A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins2A));
    //     VERBOSE(SYS.Disconnect(pins1A, dvmPins));
    // }
    // RunTime.SetActiveSites(savedSites);

    // std::cout << "----positive case 3: 2 SYS.Connect() in a row" << std::endl;
    // RunTime.SetActiveSites(SITE_1);
    // VERBOSE(SYS.Connect(pins1A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins2A));
    // VERBOSE(SYS.Connect(pins2A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dvmPins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pins3A));
    // VERBOSE(SYS.DisconnectAll());
    // RunTime.SetActiveSites(savedSites);
}
#endif
