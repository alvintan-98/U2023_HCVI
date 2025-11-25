/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the PRISM dsp driver.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.
// HUT requires a tester with at least 1 PRISM board. HUT does not require a physical loadboard.

#include <iomanip>
#include <vector>
#include "cosmos/cap/area/CapArea.h" // to debug with cap area access
#include "support_lib/prism/prismUnitTestDebug.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

// to debug with cap area access
//  Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.DIG.execCmd", "setup");
// or
//  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
//  cap->setS("Hw.PRISM.DIG.execCmd", "setup");

#define TEST_SYS
#define TEST_DEFAULTS
#define TEST_INITIALIZE
#define TEST_NOOP
#define TEST_INVALID_PROPERTIES
#define TEST_INVALID_PARAMETERS
#define TEST_CONSTRAINTS
#define TEST_CONNECT_NEGATIVE
#define TEST_CONNECT
#define TEST_DISCONNECT
#define TEST_SAMPLING_CLOCKS_SIMPLE
#define TEST_SAMPLING_CLOCKS_COMPLEX
#define TEST_RANGE
#define TEST_OFFSET
#define TEST_TRIGGERS
#define TEST_IMPEDANCE
#define TEST_WAVEFORM
#define TEST_SEQUENCING
#define TEST_WAVEFORM_MEASURE
#define TEST_EXECUTION
#define TEST_DATA_SEQUENCER
#define TEST_MISC

using namespace LTXC::PHX_PRISM::SEG1::PRISM;

namespace {
    void processEvent(UTL_DRIVER_EVENT event) {
        static UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());
        drvMgr->GetDriver("awgprism")->ProcessEvent(event);
        drvMgr->GetDriver("digprism")->ProcessEvent(event);
    }
  
    int poly2(double x, double a0, double a1) {
        return (int) round(a0 + x / a1);
    }
  
    FloatM1D ComputePerPinPerSiteValue(const PinML Pins, const double pinWeight, const double siteWeight, const double minLimit, const double maxLimit)
    {
        // Compute the return PerPin, PerSite FloatM1D variant within minLimit and maxlimit with pinWeight and siteWeight
        FloatM1D Value(Pins.GetNumPins(), 0.0);
  
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter ipItr;
        utl_IRWFloatM1DIter valueIter(Value, ipItr);
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            SITE siteNo  = ipItr->GetSite();
            int pinIndex = ipItr->GetPinIndex();
            double value = fmod((pinIndex * pinWeight) + (+siteNo * siteWeight), (maxLimit - minLimit));
            *valueIter = (minLimit + value);
        }
        if (verboseLevel() >= 4) std::cout << "ComputePerPinPerSiteValue()" << std::endl << "    Pins : " << Pins      << std::endl << "    Value: " << Value << std::endl;
        return Value;
    }
  
    FloatM1D ComputeExpectedVcmOffset(const PinML Pins, const FloatM1D PinsVcmOffset)
    {
        FloatM1D ExpectedVcmOffset(Pins.GetNumPins(), 0.0);
  
        std::map<int, double> lastChVcm;
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter ipItr;
        utl_IRFloatM1DIter valueIter(PinsVcmOffset, ipItr);
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            int hwType       = ipItr->GetHardwareType();
            int boardSlot    = ipItr->GetBoardSlot();
            int boardChannel = ipItr->GetBoardChannel();
            int key = (((hwType & 0xFFFF) << 16) | ((boardSlot & 0xFF) << 8) | ((boardChannel & 0xFF) << 8));
            lastChVcm[key] = *valueIter;
        }
        // Compute the return ExpectedVcmOffset
        utl_IRWFloatM1DIter expValueIter(ExpectedVcmOffset, ipItr);
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            int hwType       = ipItr->GetHardwareType();
            int boardSlot    = ipItr->GetBoardSlot();
            int boardChannel = ipItr->GetBoardChannel();
            int key = (((hwType & 0xFFFF) << 16) | ((boardSlot & 0xFF) << 8) | ((boardChannel & 0xFF) << 8));
            *expValueIter = lastChVcm[key];
        }
        if (verboseLevel() >= 4) std::cout << "ComputeExpectedVcmOffset()" << std::endl << "    Pins             : " << Pins              << std::endl << "    PinsVcmOffset    : " << PinsVcmOffset     << std::endl << "    ExpectedVcmOffset: " << ExpectedVcmOffset << std::endl;
        return ExpectedVcmOffset;
    }
  
    UnsignedM1D ComputeExpectedDacRelValues(const PinML Pins, const FloatM1D PinsDutImp)
    {
        UnsignedM1D ExpectedDacRelValues(Pins.GetNumPins(), 0);
  
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter ipItr;
        utl_IRFloatM1DIter dutImpItr(PinsDutImp, ipItr);
        // Compute the return ExpectedVcmOffset
        utl_IRWUnsignedM1DIter expValueIter(ExpectedDacRelValues, ipItr);
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            double dutImpValue(*dutImpItr);
            unsigned int expdigRelValue = 0;
            if (dutImpValue == 50) {
                expdigRelValue = 0x08;
            }
            else if (dutImpValue == 100) {
                expdigRelValue = 0x28;
            }
            else { // HiZ (or any value other than 50, 100 Ohms)
                expdigRelValue = 0x00;
            }
            *expValueIter = expdigRelValue;
        }
        if (verboseLevel() >= 4) std::cout << "ComputeExpectedDacRelValues()" << std::endl << "    Pins                : " << Pins                 << std::endl << "    PinsDutImp          : " << PinsDutImp           << std::endl << "    ExpectedDacRelValues: " << ExpectedDacRelValues << std::endl;
        return ExpectedDacRelValues;
    }
  
    const double delta (1e-9);
    const int intVoidValue (UTL_VOID_VALUE);
    const char *stringVoidValue ("");
  
    // Pin definitions used in multiple tests
    PinM digPin_1_AP("dig1ap"), digPin_1_AN("dig1an"), digPin_1_BP("dig1bp"), digPin_1_BN("dig1bn");
    PinM digPin_2_AP("dig2ap"), digPin_2_AN("dig2an"), digPin_2_BP("dig2bp"), digPin_2_BN("dig2bn");
    PinM digPin_3_AP("dig3ap"), digPin_3_AN("dig3an"), digPin_3_BP("dig3bp"), digPin_3_BN("dig3bn");
    PinM digPin_4_AP("dig4ap"), digPin_4_AN("dig4an"), digPin_4_BP("dig4bp"), digPin_4_BN("dig4bn");
    PinM digPin_5_AP("dig5ap"), digPin_5_AN("dig5an"), digPin_5_BP("dig5bp"), digPin_5_BN("dig5bn");
    PinM digPin_6_AP("dig6ap"), digPin_6_AN("dig6an"), digPin_6_BP("dig6bp"), digPin_6_BN("dig6bn");
    PinM digPin_7_AP("dig7ap"), digPin_7_AN("dig7an"), digPin_7_BP("dig7bp"), digPin_7_BN("dig7bn");
    PinM digPin_8_AP("dig8ap"), digPin_8_AN("dig8an"), digPin_8_BP("dig8bp"), digPin_8_BN("dig8bn");
    PinM digPin_1_ALTP("dig1altp"), digPin_1_ALTN("dig1altn"), digPin_1_VCM1("dig1vcm1"), digPin_1_VCM2("dig1vcm2"), digPin_1_VCMALT("dig1vcm_alt"); 
    PinM digPin_2_ALTP("dig2altp"), digPin_2_ALTN("dig2altn"), digPin_2_VCM1("dig2vcm1"), digPin_2_VCM2("dig2vcm2"), digPin_2_VCMALT("dig2vcm_alt"); 
    PinM digPin_3_ALTP("dig3altp"), digPin_3_ALTN("dig3altn"), digPin_3_VCM1("dig3vcm1"), digPin_3_VCM2("dig3vcm2"), digPin_3_VCMALT("dig3vcm_alt"); 
    PinM awgPin_1_AP("awg1ap"), awgPin_1_AN("awg1an"), awgPin_1_BP("awg1bp"), awgPin_1_BN("awg1bn");
    PinM awgPin_2_AP("awg2ap"), awgPin_2_AN("awg2an"), awgPin_2_BP("awg2bp"), awgPin_2_BN("awg2bn");
    PinM awgPin_3_AP("awg3ap"), awgPin_3_AN("awg3an"), awgPin_3_BP("awg3bp"), awgPin_3_BN("awg3bn");
    PinM awgPin_4_AP("awg4ap"), awgPin_4_AN("awg4an"), awgPin_4_BP("awg4bp"), awgPin_4_BN("awg4bn");
    PinM awgPin_5_AP("awg5ap"), awgPin_5_AN("awg5an"), awgPin_5_BP("awg5bp"), awgPin_5_BN("awg5bn");
    PinM awgPin_6_AP("awg6ap"), awgPin_6_AN("awg6an"), awgPin_6_BP("awg6bp"), awgPin_6_BN("awg6bn");
    PinM awgPin_7_AP("awg7ap"), awgPin_7_AN("awg7an"), awgPin_7_BP("awg7bp"), awgPin_7_BN("awg7bn");
    PinM awgPin_8_AP("awg8ap"), awgPin_8_AN("awg8an"), awgPin_8_BP("awg8bp"), awgPin_8_BN("awg8bn");
    PinM awgPin_1_ALTP("awg1altp"), awgPin_1_ALTN("awg1altn"), awgPin_1_VCM1("awg1vcm1"), awgPin_1_VCM2("awg1vcm2"), awgPin_1_VCMALT("awg1vcm_alt"); 
    PinM awgPin_2_ALTP("awg2altp"), awgPin_2_ALTN("awg2altn"), awgPin_2_VCM1("awg2vcm1"), awgPin_2_VCM2("awg2vcm2"), awgPin_2_VCMALT("awg2vcm_alt"); 
    PinM awgPin_3_ALTP("awg3altp"), awgPin_3_ALTN("awg3altn"), awgPin_3_VCM1("awg3vcm1"), awgPin_3_VCM2("awg3vcm2"), awgPin_3_VCMALT("awg3vcm_alt"); 
  
    PinML digPin_1(digPin_1_AP+digPin_1_AN+digPin_1_BP+digPin_1_BN);
    PinML digPin_2(digPin_2_AP+digPin_2_AN+digPin_2_BP+digPin_2_BN);
    PinML digPin_3(digPin_3_AP+digPin_3_AN+digPin_3_BP+digPin_3_BN);
    PinML digPin_4(digPin_4_AP+digPin_4_AN+digPin_4_BP+digPin_4_BN);
    PinML digPin_5(digPin_5_AP+digPin_5_AN+digPin_5_BP+digPin_5_BN);
    PinML digPin_6(digPin_6_AP+digPin_6_AN+digPin_6_BP+digPin_6_BN);
    PinML digPin_7(digPin_7_AP+digPin_7_AN+digPin_7_BP+digPin_7_BN);
    PinML digPin_8(digPin_8_AP+digPin_8_AN+digPin_8_BP+digPin_8_BN);
    PinML digPin_12(digPin_1+digPin_2);
    PinML digPin_1_A(digPin_1_AP+digPin_1_AN);
    PinML digPin_12_AP(digPin_1_AP+digPin_2_AP);
    PinML digPin_12_VCM1(digPin_1_VCM1+digPin_2_VCM1);
    PinML digPin_12_VCM2(digPin_1_VCM2+digPin_2_VCM2);
    PinML digPin_12_VCMALT(digPin_1_VCMALT+digPin_2_VCMALT);
    PinML allChannelsDig(digPin_1_AP+digPin_2_AN+digPin_3_BP+digPin_4_BN+digPin_5_AP+digPin_6_AN+digPin_7_BP+digPin_8_BN);
    PinML allChannelsDigDiff(digPin_1_AP+digPin_1_AN+digPin_2_AP+digPin_2_AN+digPin_3_BP+digPin_3_BN+digPin_4_BP+digPin_4_BN+digPin_5_AP+digPin_5_AN+digPin_6_AP+digPin_6_AN+digPin_7_BP+digPin_7_BN+digPin_8_BP+digPin_8_BN);
}

#ifdef TEST_SYS
// Test the SYS API's that return information specific to this instrument
namespace {
    struct Test_SysInfo {
        int slot;
        int prefix;
        int partNumber;
        int variation;
    };
}

TEST(SYS)
{
    PrintTestName();

    // Test_SysInfo[] needs to match the unison_config PHX_PRISM content
    std::vector<Test_SysInfo> const values {
        { 6, 979, 1777, 1},
        { 7, 979, 1777, 1},
        {34, 979, 1777, 1}
    };
    subTestHeader("SYS.GetHardwareType");
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
        Test_SysInfo const &tsi(*itr);
        BoolS slotValid(false);
        StringS1D info(SYS.GetHardwareType(tsi.slot, slotValid));
        CHECK_EQUAL(true, slotValid);
        if (slotValid) {
            bool found_AWGPRISM(false);
            bool found_DIGPRISM(false);
            bool found_AWGPRISM_VCM(false);
            bool found_DIGPRISM_VCM(false);
            bool found_AWGPRISM_ALT(false);
            bool found_DIGPRISM_ALT(false);
            bool found_AWGPRISM_VCM_ALT(false);
            bool found_DIGPRISM_VCM_ALT(false);
            for (RStringS1DIter hwType(info.Begin()); ! hwType.End(); ++hwType) {
                if (verboseLevel() >= 2)
                    std::cout << "Slot: " << std::setw(2) << tsi.slot << ", Instrument: " << *hwType << std::endl;
                if (*hwType == "AWGPRISM")
                    found_AWGPRISM = true;
                if (*hwType == "DIGPRISM")
                    found_DIGPRISM = true;
                if (*hwType == "AWGPRISM_VCM")
                    found_AWGPRISM_VCM = true;
                if (*hwType == "DIGPRISM_VCM")
                    found_DIGPRISM_VCM = true;
                if (*hwType == "AWGPRISM_ALT")
                    found_AWGPRISM_ALT = true;
                if (*hwType == "DIGPRISM_ALT")
                    found_DIGPRISM_ALT = true;
                if (*hwType == "AWGPRISM_VCM_ALT")
                    found_AWGPRISM_VCM_ALT = true;
                if (*hwType == "DIGPRISM_VCM_ALT")
                    found_DIGPRISM_VCM_ALT = true;
            }
            CHECK_EQUAL(true, found_AWGPRISM);
            CHECK_EQUAL(true, found_DIGPRISM);
            CHECK_EQUAL(true, found_AWGPRISM_VCM);
            CHECK_EQUAL(true, found_DIGPRISM_VCM);
            CHECK_EQUAL(true, found_AWGPRISM_ALT);
            CHECK_EQUAL(true, found_DIGPRISM_ALT);
            CHECK_EQUAL(true, found_AWGPRISM_VCM_ALT);
            CHECK_EQUAL(true, found_DIGPRISM_VCM_ALT);
        }
    }

    subTestHeader("SYS.TesterBoardInfo");
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
        Test_SysInfo const &tsi(*itr);
        BoolS slotValid(false);
        BoardInfoStruct info(SYS.TesterBoardInfo(TESTHEAD_CRATE, tsi.slot, slotValid));
        CHECK_EQUAL(true, slotValid);
        if (slotValid) {
            if (verboseLevel() >= 2)
                std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << info.PartName
                          << " " << std::setw(3) << info.Prefix << "-" << std::setw(4) << info.PartNumber << "-" << std::setw(2) << std::setfill('0') << info.Variation << " Rev(" << info.Revision
                          << "), Serial# : " << std::setw(8) << info.SerialNumber << ", EEPROM Last Updated : \'" << info.Date << "\'" << std::setfill(' ')
                          << std::endl;
            CHECK_EQUAL("PHX_PRISM", info.PartName);
            CHECK_EQUAL(tsi.prefix, info.Prefix);
            CHECK_EQUAL(tsi.partNumber, info.PartNumber);
            CHECK_EQUAL(tsi.variation, info.Variation);
            // Skip checking of info.Revision, it isn't available in simulation mode
            CHECK_EQUAL("0", info.SerialNumber );
            // Skip checking of info.Date, it isn't available in simulation mode
        }
    }
} // TEST(SYS)
#endif

// Test the default property values
#ifdef TEST_DEFAULTS
TEST(Defaults)
{
    PrintTestName();

    processEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD); // gcov

    PinML allPins("allDspPins");
    BoolM1D expectedMeasureInvertFlag(allPins.GetNumPins(), false);
    for (int cnt(0); cnt < 3; ++cnt) {
        switch (cnt) {
        case 0: processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD); break;
        case 1: processEvent(UTL_DRIVER_EVENT_PROGRAM_START); break;
        case 2: processEvent(UTL_DRIVER_EVENT_END_OF_TEST); break;
        default: break;
        }
        // Connect
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetConnectState(allPins, DSP_TO_DUT)));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetConnectState(allPins, DSP_LOOPBACK)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_MODE_SE, DSP.GetConnectMode(allPins, DSP_TO_DUT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_MODE_SE, DSP.GetConnectMode(allPins, DSP_LOOPBACK)));

        // Sampling clocks
        //VERBOSE_CHECK (checkEqual(allPins, 1, DSP.GetDecimationRatio(allPins)));

        // Offset
        VERBOSE_CHECK (checkEqual(allPins, DSP_OFFSET_GROUND, DSP.GetOffsetMode(allPins)));
        VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetCommonModeOffset(allPins), delta));

        // Trigger
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_NEXT)));

        // Miscellaneous
        VERBOSE_CHECK (checkClose(allPins, 50.0, DSP.GetDUTImpedance(allPins), delta));
        VERBOSE_CHECK (checkClose(1.0, DSP.GetTimeout(), delta));
        VERBOSE_CHECK (checkClose(allPins, UTL_FAIL_VALUE, DSP.GetInvalidMeasureValue(allPins), delta));
        VERBOSE_CHECK (checkEqual(allPins, expectedMeasureInvertFlag, DSP.GetMeasureInvertFlag(allPins)));

        // Waveform
        // no defaults for GetSampleRate, GetRange, GetBandRejectFilter, FilterFrequency
        // because UTL_VOID is returned if waveform is not prepared,
        // They will be checked at first prepared waveform in TEST(Waveform)
        // no defaults for GetPoints, Getfilter
        // because it only returns value from generic Waveform object, no properties involved
    }
    // perform all tests in sot state
    VERBOSE (processEvent(UTL_DRIVER_EVENT_PROGRAM_START));
} // TEST(Defaults)
#endif

#ifdef TEST_INITIALIZE
TEST(InitializeSimple)
{
    PrintTestName();
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    StringS mySyncRef("mySyncRef1");

    // Set properties to values other than defaults
    VERBOSE(DSP.DefineWaveform("MyInitializedWaveform", digPin_1_AP));
    VERBOSE(DSP.SetPoints("MyInitializedWaveform", 1000));
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(DSP.SetDUTImpedance(digPin_1_AP, DBL_MAX));
    VERBOSE(DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_INTERNAL));
    VERBOSE(DSP.SetCommonModeOffset(digPin_1_AP, -0.5));
    VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START, "mySyncRef1"));
    VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT, "mySyncRef1"));
    VERBOSE(DSP.SetTriggerDelay(digPin_1_AP, 10e-6));
    VERBOSE(DSP.SetInvalidMeasureValue(digPin_1_AP, 8888.8));
    VERBOSE(DSP.SetSampleRate("MyInitializedWaveform", 30e6));
    VERBOSE(DSP.SetRange("MyInitializedWaveform", 0.4));
    VERBOSE(DSP.SetUTPAveraging("MyInitializedWaveform", 33));
    VERBOSE(DSP.Select("MyInitializedWaveform", digPin_1_AP));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.SetTimeout(0.4));

    // ----------------------------------------------------------------
    // Check that connection was updated correctly
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    // Check that impedance was updated correctly
    VERBOSE_CHECK(checkClose(digPin_1_AP, DBL_MAX, DSP.GetDUTImpedance(digPin_1_AP), delta));

    // Check that offset mode and offset were updated correctly
    VERBOSE_CHECK(checkEqual(digPin_1_AP, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(digPin_1_AP)));
    VERBOSE_CHECK(checkClose(digPin_1_AP, -0.5, DSP.GetCommonModeOffset(digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x1);
    CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, 0xF060);

    // Check that trigger connection was updated correctly
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState(digPin_1_AP, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState(digPin_1_AP, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, mySyncRef, DSP.GetTriggerSyncRef(digPin_1_AP, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, mySyncRef, DSP.GetTriggerSyncRef(digPin_1_AP, DSP_TRIGGER_NEXT)));
    CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
    CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_NEXT_EN,  EVENT_NEXT_EN_OFFSET,  0x1);

    // Check that trigger delay was updated correctly
    VERBOSE_CHECK (checkClose(digPin_1_AP, 10e-6, DSP.GetTriggerDelay(digPin_1_AP), delta));
    regWrite(digPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4); // specify ch1
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next

    // Check that invalid measure value was updated correctly
    VERBOSE_CHECK(checkClose(digPin_1_AP, 8888.8, DSP.GetInvalidMeasureValue(digPin_1_AP), delta));

    // Check that sample rate was updated correctly
    VERBOSE_CHECK (checkClose(digPin_1_AP, 30e6, DSP.GetSampleRate("MyInitializedWaveform", digPin_1_AP), delta));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, 8, DSP.GetDecimationRatio(digPin_1_AP)));

    // Check that range was updated correctly
    VERBOSE_CHECK(checkClose(digPin_1_AP, 1.0, DSP.GetRange("MyInitializedWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1);

    // Check that UTP averaging was updated correctly
    VERBOSE_CHECK(checkEqual(digPin_1_AP, 33, DSP.GetUTPAveraging("MyInitializedWaveform")));
    CHECK_REGISTER(digPin_1_AP, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 32);

    // Check that timeout was updated correctly
    VERBOSE_CHECK(checkClose(0.4, DSP.GetTimeout(), delta));

    // ----------------------------------------------------------------
    // Initialize the pins
    VERBOSE(DSP.Initialize(digPin_1_AP));

    // ----------------------------------------------------------------
    // Check that the properties were initialized correctly
    // Connection
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // DUT impedance
    VERBOSE_CHECK(checkClose(digPin_1_AP, 50.0, DSP.GetDUTImpedance(digPin_1_AP), delta));

    // offset
    VERBOSE_CHECK(checkEqual(digPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_1_AP)));
    VERBOSE_CHECK(checkClose(digPin_1_AP, 0.0, DSP.GetCommonModeOffset(digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, DIG_VCM_DAC_REF1_VAL_RESET);

    // triggers
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState(digPin_1_AP, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState(digPin_1_AP, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(digPin_1_AP, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(digPin_1_AP, DSP_TRIGGER_NEXT)));
    CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, EVENT_START_EN_RESET);
    CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_NEXT_EN,  EVENT_NEXT_EN_OFFSET,  EVENT_NEXT_EN_RESET);

    // trigger delay
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetTriggerDelay(digPin_1_AP), delta));
    VERBOSE (regWrite(digPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify ch1
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start 
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next

    // range
    VERBOSE_CHECK(checkClose(digPin_1_AP, 2.0, DSP.GetRange("MyInitializedWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, DIG_REL_GAIN_CTL_RESET);

    // invalid measure value
    VERBOSE_CHECK(checkClose(digPin_1_AP, UTL_FAIL_VALUE, DSP.GetInvalidMeasureValue(digPin_1_AP), delta));

    // sample rate
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, DSP.GetSampleRate("MyInitializedWaveform", digPin_1_AP), delta));

    // Timeout
    VERBOSE_CHECK(checkClose(1.0, DSP.GetTimeout(), delta));

    VERBOSE(DSP.DeleteWaveform("MyInitializedWaveform"));
}

TEST(InitializeComplex)
{
    PrintTestName();
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    PinML allPins("allDspPins");
    PinML apPins(digPin_1_AP+digPin_2_AP+digPin_3_AP+digPin_4_AP+digPin_5_AP+digPin_6_AP+digPin_7_AP+digPin_8_AP);
    PinML nonInitPins(allPins-digPin_1);
    StringS mySyncRef("mySyncRef1");

    // Set properties to values other than defaults for pins on all 8 channels
    VERBOSE(DSP.DefineWaveform("MyInitializedWaveform", allPins));
    VERBOSE(DSP.SetPoints("MyInitializedWaveform", 1000));
    VERBOSE(DSP.Connect(apPins, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(DSP.SetDUTImpedance(allPins, DBL_MAX));
    VERBOSE(DSP.SetOffsetMode(allPins, DSP_OFFSET_INTERNAL));
    VERBOSE(DSP.SetCommonModeOffset(allPins, -0.5));
    VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_START, "mySyncRef1"));
    VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT, "mySyncRef1"));
    VERBOSE(DSP.SetTriggerDelay(allPins, 10e-6));
    VERBOSE(DSP.SetInvalidMeasureValue(allPins, 8888.8));
    VERBOSE(DSP.SetSampleRate("MyInitializedWaveform", 30e6));
    VERBOSE(DSP.SetRange("MyInitializedWaveform", 0.4));
    VERBOSE(DSP.SetUTPAveraging("MyInitializedWaveform", 33));
    VERBOSE(DSP.Select("MyInitializedWaveform", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.SetTimeout(0.4));

    // ----------------------------------------------------------------
    // Check that connection was updated correctly
    VERBOSE_CHECK(checkEqual(apPins, CONNECT_ON, DSP.GetConnectState(apPins, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(apPins, DSP_MODE_DIFF, DSP.GetConnectMode(apPins, DSP_TO_DUT)));
    CHECK_REGISTER(apPins, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    // Check that impedance was updated correctly
    VERBOSE_CHECK(checkClose(allPins, DBL_MAX, DSP.GetDUTImpedance(allPins), delta));

    // Check that offset mode and offset were updated correctly
    VERBOSE_CHECK(checkEqual(allPins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(allPins)));
    VERBOSE_CHECK(checkClose(allPins, -0.5, DSP.GetCommonModeOffset(allPins), delta));
    CHECK_REGISTER(allPins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x1);
    CHECK_REGISTER(allPins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, 0xF060);

    // Check that trigger connection was updated correctly
    VERBOSE_CHECK(checkEqual(allPins, CONNECT_ON, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(allPins, CONNECT_ON, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(allPins, mySyncRef, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(allPins, mySyncRef, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_NEXT)));
    CHECK_REGISTER(allPins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
    CHECK_REGISTER(allPins, EVENT, EVENT_NEXT_EN,  EVENT_NEXT_EN_OFFSET,  0x1);

    // Check that trigger delay was updated correctly
    VERBOSE_CHECK (checkClose(allPins, 10e-6, DSP.GetTriggerDelay(allPins), delta));
    VERBOSE (regWrite(digPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify dig ch1/2
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch1
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch1
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch2
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch2
    VERBOSE (regWrite(digPin_3_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify dig ch3/4
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch3
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch3
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch4
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch4
    VERBOSE (regWrite(digPin_5_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify dig ch5/6
    CHECK_REGISTER(digPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch5
    CHECK_REGISTER(digPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch5
    CHECK_REGISTER(digPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch6
    CHECK_REGISTER(digPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch6
    VERBOSE (regWrite(digPin_7_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify dig ch7/8
    CHECK_REGISTER(digPin_7_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch7
    CHECK_REGISTER(digPin_7_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch7
    CHECK_REGISTER(digPin_7_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch8
    CHECK_REGISTER(digPin_7_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch8

    // Check that invalid measure value was updated correctly
    VERBOSE_CHECK(checkClose(allPins, 8888.8, DSP.GetInvalidMeasureValue(allPins), delta));

    // Check that sample rate was updated correctly
    VERBOSE_CHECK (checkClose(allPins, 30e6, DSP.GetSampleRate("MyInitializedWaveform", allPins), delta));
    VERBOSE_CHECK (checkEqual(allPins, 8, DSP.GetDecimationRatio(allPins)));

    // Check that range was updated correctly
    VERBOSE_CHECK(checkClose(allPins, 1.0, DSP.GetRange("MyInitializedWaveform", allPins), delta));
    CHECK_REGISTER(allPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1);

    // Check that UTP averaging was updated correctly
    VERBOSE_CHECK(checkEqual(allPins, 33, DSP.GetUTPAveraging("MyInitializedWaveform")));
    CHECK_REGISTER(allPins, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 32);

    // Check that timeout was updated correctly
    VERBOSE_CHECK(checkClose(0.4, DSP.GetTimeout(), delta));

    // ----------------------------------------------------------------
    // Initialize a subset of the pins
    VERBOSE(DSP.Initialize(digPin_1_BP));

    // ----------------------------------------------------------------
    // Check that the properties were initialized correctly for channel 1, check that channels 2-8 are unchanged
    // Connection
    VERBOSE_CHECK(checkEqual(apPins-digPin_1_AP, CONNECT_ON, DSP.GetConnectState(apPins-digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(apPins-digPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(apPins-digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(digPin_1, CONNECT_OFF, DSP.GetConnectState(digPin_1, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(digPin_1, DSP_MODE_SE, DSP.GetConnectMode(digPin_1, DSP_TO_DUT)));
    CHECK_REGISTER(apPins-digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // DUT impedance
    VERBOSE_CHECK(checkClose(nonInitPins, DBL_MAX, DSP.GetDUTImpedance(nonInitPins), delta));
    VERBOSE_CHECK(checkClose(digPin_1, 50.0, DSP.GetDUTImpedance(digPin_1), delta));

    // offset
    VERBOSE_CHECK(checkEqual(nonInitPins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(nonInitPins)));
    VERBOSE_CHECK(checkClose(nonInitPins, -0.5, DSP.GetCommonModeOffset(nonInitPins), delta));
    VERBOSE_CHECK(checkEqual(digPin_1, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_1)));
    VERBOSE_CHECK(checkClose(digPin_1, 0.0, DSP.GetCommonModeOffset(digPin_1), delta));
    CHECK_REGISTER(nonInitPins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 1);
    CHECK_REGISTER(nonInitPins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, 0xF060);
    CHECK_REGISTER(digPin_1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    CHECK_REGISTER(digPin_1, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, DIG_VCM_DAC_REF1_VAL_RESET);

    // triggers
    VERBOSE_CHECK(checkEqual(nonInitPins, CONNECT_ON, DSP.GetTriggerConnectState(nonInitPins, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(nonInitPins, CONNECT_ON, DSP.GetTriggerConnectState(nonInitPins, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(nonInitPins, mySyncRef, DSP.GetTriggerSyncRef(nonInitPins, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(nonInitPins, mySyncRef, DSP.GetTriggerSyncRef(nonInitPins, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(digPin_1, CONNECT_OFF, DSP.GetTriggerConnectState(digPin_1, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(digPin_1, CONNECT_OFF, DSP.GetTriggerConnectState(digPin_1, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(digPin_1, stringVoidValue, DSP.GetTriggerSyncRef(digPin_1, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(digPin_1, stringVoidValue, DSP.GetTriggerSyncRef(digPin_1, DSP_TRIGGER_NEXT)));
    CHECK_REGISTER(nonInitPins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 1);
    CHECK_REGISTER(nonInitPins, EVENT, EVENT_NEXT_EN,  EVENT_NEXT_EN_OFFSET,  1);
    CHECK_REGISTER(digPin_1, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, EVENT_NEXT_EN_RESET);
    CHECK_REGISTER(digPin_1, EVENT, EVENT_NEXT_EN,  EVENT_NEXT_EN_OFFSET,  EVENT_NEXT_EN_RESET);

    // trigger delay
    VERBOSE_CHECK (checkClose(nonInitPins, 10e-6, DSP.GetTriggerDelay(nonInitPins), delta));
    VERBOSE_CHECK (checkClose(digPin_1, 0.0, DSP.GetTriggerDelay(digPin_1), delta));
    VERBOSE (regWrite(digPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify ch1/2
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start ch1 (initialized)
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next ch1 (initialized)
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch2
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch2
    VERBOSE (regWrite(digPin_3_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify ch3/4
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch3
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch3
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch4
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch4
    VERBOSE (regWrite(digPin_5_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify ch5/6
    CHECK_REGISTER(digPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch5
    CHECK_REGISTER(digPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch5
    CHECK_REGISTER(digPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch6
    CHECK_REGISTER(digPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch6
    VERBOSE (regWrite(digPin_7_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify ch7/8
    CHECK_REGISTER(digPin_7_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch7
    CHECK_REGISTER(digPin_7_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch7
    CHECK_REGISTER(digPin_7_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch8
    CHECK_REGISTER(digPin_7_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch8

    // range
    VERBOSE_CHECK(checkClose(nonInitPins, 1.0, DSP.GetRange("MyInitializedWaveform", nonInitPins), delta));
    VERBOSE_CHECK(checkClose(digPin_1, 2.0, DSP.GetRange("MyInitializedWaveform", digPin_1), delta));
    CHECK_REGISTER(nonInitPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1);
    CHECK_REGISTER(digPin_1, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, DIG_REL_GAIN_CTL_RESET);

    // invalid measure value
    VERBOSE_CHECK(checkClose(nonInitPins, 8888.8, DSP.GetInvalidMeasureValue(nonInitPins), delta));
    VERBOSE_CHECK(checkClose(digPin_1, UTL_FAIL_VALUE, DSP.GetInvalidMeasureValue(digPin_1), delta));

    // sample rate
    VERBOSE_CHECK (checkClose(nonInitPins, 30e6, DSP.GetSampleRate("MyInitializedWaveform", nonInitPins), delta));
    VERBOSE_CHECK (checkClose(digPin_1, UTL_VOID_VALUE, DSP.GetSampleRate("MyInitializedWaveform", digPin_1), delta));

    // Timeout
    VERBOSE_CHECK(checkClose(1.0, DSP.GetTimeout(), delta));

    VERBOSE(DSP.DeleteWaveform("MyInitializedWaveform"));
}
#endif

#ifdef TEST_NOOP
TEST(NOOP)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // ---- Connection ----
    subTestHeader("Connections");
    // PinM
    VERBOSE (DSP.SetResolution(digPin_1_AP, DSP_RESOLUTION_HR));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_RESOLUTION_HS, DSP.GetResolution(digPin_1_AP)));
    VERBOSE (DSP.SetResolution(digPin_1_AP, DSP_RESOLUTION_HS));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_RESOLUTION_HS, DSP.GetResolution(digPin_1_AP)));
    // PinML
    VERBOSE (DSP.SetResolution(allPins, DSP_RESOLUTION_HR));
    VERBOSE_CHECK (checkEqual(allPins, DSP_RESOLUTION_HS, DSP.GetResolution(allPins)));
    VERBOSE (DSP.SetResolution(allPins, DSP_RESOLUTION_HS));
    VERBOSE_CHECK (checkEqual(allPins, DSP_RESOLUTION_HS, DSP.GetResolution(allPins)));

    // ---- Sampling clocks ----
    subTestHeader("Sampling Clocks");
    // PinM
    VERBOSE (DSP.EnableLowSamplingMode(digPin_1_AP));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, false, DSP.GetLowSamplingMode(digPin_1_AP)));
    VERBOSE (DSP.DisableLowSamplingMode(digPin_1_AP));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, false, DSP.GetLowSamplingMode(digPin_1_AP)));
    // PinML
    VERBOSE (DSP.EnableLowSamplingMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, false, DSP.GetLowSamplingMode(allPins)));
    VERBOSE (DSP.DisableLowSamplingMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, false, DSP.GetLowSamplingMode(allPins)));

    VERBOSE_CHECK (checkEqual(digPin_1_AP, 1, DSP.GetPointClockDivider(digPin_1_AP)));
    VERBOSE_CHECK (checkEqual(allPins, 1, DSP.GetPointClockDivider(allPins)));

    // ---- Sampling data precision ----
    subTestHeader("Sampling Data precision");
    // PinM
    VERBOSE (DSP.EnableLowPrecisionMode(digPin_1_AP));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, false, DSP.GetLowPrecisionMode(digPin_1_AP)));
    VERBOSE (DSP.DisableLowPrecisionMode(digPin_1_AP));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, false, DSP.GetLowPrecisionMode(digPin_1_AP)));
    // PinML
    VERBOSE (DSP.EnableLowPrecisionMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, false, DSP.GetLowPrecisionMode(allPins)));
    VERBOSE (DSP.DisableLowPrecisionMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, false, DSP.GetLowPrecisionMode(allPins)));

    // ---- Filter ----
    subTestHeader("Filter");
    // PinM
    VERBOSE (DSP.DefineWaveform("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.SetSampleRate("MySinglePinWaveform", 300e6));
    VERBOSE (DSP.SetPoints("MySinglePinWaveform", 1000));
    // before Prepare(), return UTL_VOID
    VERBOSE (DSP.SetFilter("MySinglePinWaveform", DSP_FILTER_LOW_PASS, 12e6));
    CHECK_EQUAL (UTL_VOID, DSP.GetFilter("MyWaveform", digPin_1_AP));
    // low pass
    VERBOSE (DSP.SetFilter("MySinglePinWaveform", DSP_FILTER_LOW_PASS, 12e6));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_FILTER_BYPASS, DSP.GetFilter("MySinglePinWaveform", digPin_1_AP)));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 400e6, DSP.GetFilterFrequency("MySinglePinWaveform", digPin_1_AP), delta));
    // bandpass
    VERBOSE (DSP.SetFilter("MySinglePinWaveform", DSP_FILTER_BANDPASS, 12e6));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_FILTER_BYPASS, DSP.GetFilter("MySinglePinWaveform", digPin_1_AP)));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 400e6, DSP.GetFilterFrequency("MySinglePinWaveform", digPin_1_AP), delta));
    // noise
    VERBOSE (DSP.SetFilter("MySinglePinWaveform", DSP_FILTER_NOISE, 12e6));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_FILTER_BYPASS, DSP.GetFilter("MySinglePinWaveform", digPin_1_AP)));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 400e6, DSP.GetFilterFrequency("MySinglePinWaveform", digPin_1_AP), delta));
    // band reject
    VERBOSE (DSP.SetBandRejectFilter("MySinglePinWaveform", DSP_FILTER_BAND_REJECT));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_FILTER_BYPASS, DSP.GetBandRejectFilter("MySinglePinWaveform", digPin_1_AP)));
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform"));

    // PinML
    VERBOSE (DSP.DefineWaveform("MyWaveform", allPins));
    VERBOSE (DSP.SetSampleRate("MyWaveform", 300e6));
    VERBOSE (DSP.SetPoints("MyWaveform", 1000));
    // before Prepare(), return UTL_VOID
    VERBOSE (DSP.SetFilter("MyWaveform", DSP_FILTER_LOW_PASS, 12e6));
    CHECK_EQUAL (UTL_VOID, DSP.GetFilter("MyWaveform", allPins));
    // low pass
    VERBOSE (DSP.SetFilter("MyWaveform", DSP_FILTER_LOW_PASS, 12e6));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, DSP_FILTER_BYPASS, DSP.GetFilter("MyWaveform", allPins)));
    VERBOSE_CHECK (checkClose(allPins, 400e6, DSP.GetFilterFrequency("MyWaveform", allPins), delta));
    // bandpass
    VERBOSE (DSP.SetFilter("MyWaveform", DSP_FILTER_BANDPASS, 12e6));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, DSP_FILTER_BYPASS, DSP.GetFilter("MyWaveform", allPins)));
    VERBOSE_CHECK (checkClose(allPins, 400e6, DSP.GetFilterFrequency("MyWaveform", allPins), delta));
    // noise
    VERBOSE (DSP.SetFilter("MyWaveform", DSP_FILTER_NOISE, 12e6));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, DSP_FILTER_BYPASS, DSP.GetFilter("MyWaveform", allPins)));
    VERBOSE_CHECK (checkClose(allPins, 400e6, DSP.GetFilterFrequency("MyWaveform", allPins), delta));
    // band reject
    VERBOSE (DSP.SetBandRejectFilter("MyWaveform", DSP_FILTER_BAND_REJECT));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, DSP_FILTER_BYPASS, DSP.GetBandRejectFilter("MyWaveform", allPins)));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));
    VERBOSE (DSP.Initialize(allPins)); // unprepare all pins
} // TEST(NOOP)
#endif

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// To see all output errors:
//   setenv LTX_UT_ERROR_HANDLER Learn

#ifdef TEST_INVALID_PROPERTIES
TEST(InvalidProperties)
{
    PrintTestName();
    PinML allPins("allDspPins");
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    // ---- Connect ----
    subTestHeader("Connections");
    // PinM
    NEGATIVE (DSP.ConnectDZ(digPin_1_AP, DSP_DZ_LOCAL));
    NEGATIVE (DSP.ConnectDZ(digPin_1_AP, DSP_DZ_REMOTE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectDZMode(digPin_1_AP)));
    // PinML
    NEGATIVE (DSP.ConnectDZ(allPins, DSP_DZ_LOCAL));
    NEGATIVE (DSP.ConnectDZ(allPins, DSP_DZ_REMOTE));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectDZMode(allPins)));

    // ---- Sampling clocks ----
    subTestHeader("Sampling clocks");
    NEGATIVE (DSP.SetClockSourceSyncRef(allPins, "mySyncRef1"));
    VERBOSE_CHECK (stringVoidValue == DSP.GetClockSourceSyncRef(allPins));
    NEGATIVE (DSP.SetClockSourceSyncRef(digPin_1_AP, "mySyncRef1"));
    VERBOSE_CHECK (stringVoidValue == DSP.GetClockSourceSyncRef(digPin_1_AP));

    // ---- Gain ----
    subTestHeader("Gain");
    // PinM
    NEGATIVE (DSP.SetGain(digPin_1_AP, 1.0));
    NEGATIVE (DSP.SetGain(digPin_1_AP, 1.0, DSP_ANALOG_GAIN));
    NEGATIVE (DSP.SetGain(digPin_1_AP, 1.0, DSP_DIGITAL_GAIN));
    NEGATIVE (DSP.SetGain(digPin_1_AP, 1.0, DSP_AUTO_GAIN));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, DSP.GetGain(digPin_1_AP, DSP_ANALOG_GAIN), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, DSP.GetGain(digPin_1_AP, DSP_DIGITAL_GAIN), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, DSP.GetGain(digPin_1_AP, DSP_AUTO_GAIN), delta));
    // PinML
    NEGATIVE (DSP.SetGain(allPins, 1.0));
    NEGATIVE (DSP.SetGain(allPins, 1.0, DSP_ANALOG_GAIN));
    NEGATIVE (DSP.SetGain(allPins, 1.0, DSP_DIGITAL_GAIN));
    NEGATIVE (DSP.SetGain(allPins, 1.0, DSP_AUTO_GAIN));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetGain(allPins, DSP_ANALOG_GAIN), delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetGain(allPins, DSP_DIGITAL_GAIN), delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetGain(allPins, DSP_AUTO_GAIN), delta));

    // ---- Digital Upconversion ----
    subTestHeader("Upconversion");
    // PinM
    NEGATIVE (DSP.EnableUpconversionMode(digPin_1_AP, 100, DSP_Q_NORMAL));
    NEGATIVE (DSP.EnableUpconversionMode(digPin_1_AP, 100, DSP_Q_INVERTED));
    NEGATIVE (DSP.EnableUpconversionMode(digPin_1_AP, 100, DSP_POS_UPPER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(digPin_1_AP, 100, DSP_POS_LOWER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(digPin_1_AP, 100, DSP_NEG_UPPER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(digPin_1_AP, 100, DSP_NEG_LOWER_SIDEBAND));
    NEGATIVE (DSP.DisableUpconversionMode(digPin_1_AP));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, DSP.GetQInversion(digPin_1_AP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, DSP.GetUpconversionMode(digPin_1_AP)));
    // PinML
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_Q_NORMAL));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_Q_INVERTED));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_POS_UPPER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_POS_LOWER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_NEG_UPPER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_NEG_LOWER_SIDEBAND));
    NEGATIVE (DSP.DisableUpconversionMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetQInversion(allPins)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetUpconversionMode(allPins)));

    // ---- Interpolation ----
    subTestHeader("Interpolation");
    // PinM
    NEGATIVE (DSP.EnableInterpolationMode(digPin_1_AP));
    NEGATIVE (DSP.DisableInterpolationMode(digPin_1_AP));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, DSP.GetInterpolationMode(digPin_1_AP)));
    VERBOSE (DSP.DefineWaveform("MyWaveform", digPin_1_AP));
    VERBOSE (DSP.SetInterpolationRatio("MyWaveform", 2));
    VERBOSE (DSP.Select("MyWaveform", digPin_1_AP));
    NEGATIVE (DSP.Prepare()); // error for SetInterpolationRatio
    VERBOSE_CHECK (checkEqual(digPin_1_AP, UTL_VOID_VALUE, DSP.GetInterpolationRatio(digPin_1_AP)));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));
    // PinML
    NEGATIVE (DSP.EnableInterpolationMode(allPins));
    NEGATIVE (DSP.DisableInterpolationMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetInterpolationMode(allPins)));
    VERBOSE (DSP.DefineWaveform("MyWaveform", allPins));
    VERBOSE (DSP.SetInterpolationRatio(StringS("MyWaveform"), 2));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for SetInterpolationRatio
    VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, DSP.GetInterpolationRatio(allPins)));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));

    // ---- Digital downconversion ----
    subTestHeader("Downconversion");
    // PinM
    NEGATIVE (DSP.EnableDownconversionMode(digPin_1_AP, 200e6, 13e6));
    NEGATIVE (DSP.DisableDownconversionMode(digPin_1_AP));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, DSP.GetDownconversionMode(digPin_1_AP)));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, DSP.GetCarrier(digPin_1_AP), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, DSP.GetIF(digPin_1_AP), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetLOFrequency(digPin_1_AP), delta));
    // PinML
    NEGATIVE (DSP.EnableDownconversionMode(allPins, 200e6, 13e6));
    NEGATIVE (DSP.DisableDownconversionMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetDownconversionMode(allPins)));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetCarrier(allPins), delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetIF(allPins), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetLOFrequency(allPins), delta));

    // ---- Triggers ----
    subTestHeader("Triggers");
    // PinM
    UnsignedM1D singleSkewData;
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_LOW));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_FALLING));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_ANY_EDGE));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_STEP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_STOP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_NEXT,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_MARKER_1,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_MARKER_2,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_LOOP,      DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_AWG_START, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(digPin_1_AP, DSP_TRIGGER_NONE, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_STEP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_STOP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_MARKER_1, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_MARKER_2, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_LOOP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START_TOGETHER, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_AWG_START, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NONE, 1024, 1e-6));
    NEGATIVE (DSP.GenerateInternalTriggers(digPin_1_AP));
    NEGATIVE (DSP.ReadDigitizerTriggerSkew(digPin_1_AP, singleSkewData, UTL_VOID));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_HIGH, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_LOW, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_RISING, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_FALLING, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_ANY_EDGE, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_HIGH, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_LOW, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_RISING, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_FALLING, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(digPin_1_AP, 1e-3, 100, DSP_TRIGGER_ANY_EDGE, false));
    NEGATIVE (DSP.SetTriggerDelay(digPin_1_AP, DSP_TRIGGER_START, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(digPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(digPin_1_AP, DSP_TRIGGER_START_TOGETHER, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(digPin_1_AP, DSP_TRIGGER_AWG_START, 5e-6));
    // Property not implemented - returns 0.0, not UTL_VOID_VALUE
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetTriggerDelay(digPin_1_AP, DSP_TRIGGER_START), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetTriggerDelay(digPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetTriggerDelay(digPin_1_AP, DSP_TRIGGER_START_TOGETHER), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetTriggerDelay(digPin_1_AP, DSP_TRIGGER_AWG_START), delta));

    // PinML
    UnsignedM1D SkewData;
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_LOW));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_FALLING));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_ANY_EDGE));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_STEP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_STOP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_NEXT,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_MARKER_1,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_MARKER_2,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_LOOP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_AWG_START, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_NONE, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_STEP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_STOP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_MARKER_1, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_MARKER_2, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_LOOP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START_TOGETHER, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_AWG_START, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NONE, 1024, 1e-6));
    NEGATIVE (DSP.GenerateInternalTriggers(allPins));
    NEGATIVE (DSP.ReadDigitizerTriggerSkew(allPins, SkewData, UTL_VOID));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_HIGH, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_LOW, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_RISING, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_FALLING, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_ANY_EDGE, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_HIGH, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_LOW, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_RISING, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_FALLING, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_ANY_EDGE, false));
    NEGATIVE (DSP.SetTriggerDelay(allPins, DSP_TRIGGER_START, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(allPins, DSP_TRIGGER_START_TOGETHER, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(allPins, DSP_TRIGGER_AWG_START, 5e-6));
    // Property not implemented - returns 0.0, not UTL_VOID_VALUE
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetTriggerDelay(allPins, DSP_TRIGGER_START), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetTriggerDelay(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetTriggerDelay(allPins, DSP_TRIGGER_START_TOGETHER), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetTriggerDelay(allPins, DSP_TRIGGER_AWG_START), delta));

    // ---- AWG Sequencing ----
    subTestHeader("AWG Sequencing");
    // PinM
    BoolM1D singleValue (1, true);
    NEGATIVE (DSP.SetSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_1, singleValue));
    NEGATIVE (DSP.SetSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_2, singleValue));
    NEGATIVE (DSP.SetSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_3, singleValue));
    NEGATIVE (DSP.SetSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_4, singleValue));
    NEGATIVE (DSP.SetSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_5, singleValue));
    NEGATIVE (DSP.SetSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_6, singleValue));
    NEGATIVE (DSP.SetSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_7, singleValue));
    NEGATIVE (DSP.SetSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_8, singleValue));
    NEGATIVE (DSP.SetSequencerJump(digPin_1_AP, StringM1D(1, "JumpFlag")));
    NEGATIVE (DSP.ReadSequencerFlag(digPin_1_AP, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_1)));
    NEGATIVE (DSP.ReadSequencerFlag(digPin_1_AP, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_2)));
    NEGATIVE (DSP.ReadSequencerFlag(digPin_1_AP, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_3)));
    NEGATIVE (DSP.ReadSequencerFlag(digPin_1_AP, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_4)));
    NEGATIVE (DSP.ReadSequencerFlag(digPin_1_AP, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_5)));
    NEGATIVE (DSP.ReadSequencerFlag(digPin_1_AP, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_6)));
    NEGATIVE (DSP.ReadSequencerFlag(digPin_1_AP, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_7)));
    NEGATIVE (DSP.ReadSequencerFlag(digPin_1_AP, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_8)));
    NEGATIVE (DSP.ReadAllSequencerFlags(digPin_1_AP));
    NEGATIVE (DSP.WaitForSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_1, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_2, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_3, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_4, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_5, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_6, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_7, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag(digPin_1_AP, DSP_SEQUENCER_FLAG_8, singleValue));

    // PinML
    BoolM1D value (allPins.GetNumPins(), true);
    NEGATIVE (DSP.SetSequencerFlag(allPins, DSP_SEQUENCER_FLAG_1, value));
    NEGATIVE (DSP.SetSequencerFlag(allPins, DSP_SEQUENCER_FLAG_2, value));
    NEGATIVE (DSP.SetSequencerFlag(allPins, DSP_SEQUENCER_FLAG_3, value));
    NEGATIVE (DSP.SetSequencerFlag(allPins, DSP_SEQUENCER_FLAG_4, value));
    NEGATIVE (DSP.SetSequencerFlag(allPins, DSP_SEQUENCER_FLAG_5, value));
    NEGATIVE (DSP.SetSequencerFlag(allPins, DSP_SEQUENCER_FLAG_6, value));
    NEGATIVE (DSP.SetSequencerFlag(allPins, DSP_SEQUENCER_FLAG_7, value));
    NEGATIVE (DSP.SetSequencerFlag(allPins, DSP_SEQUENCER_FLAG_8, value));
    NEGATIVE (DSP.SetSequencerJump(allPins, StringM1D(allPins.GetNumPins(), "JumpFlag")));
    NEGATIVE (DSP.ReadSequencerFlag(allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_1)));
    NEGATIVE (DSP.ReadSequencerFlag(allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_2)));
    NEGATIVE (DSP.ReadSequencerFlag(allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_3)));
    NEGATIVE (DSP.ReadSequencerFlag(allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_4)));
    NEGATIVE (DSP.ReadSequencerFlag(allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_5)));
    NEGATIVE (DSP.ReadSequencerFlag(allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_6)));
    NEGATIVE (DSP.ReadSequencerFlag(allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_7)));
    NEGATIVE (DSP.ReadSequencerFlag(allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_8)));
    NEGATIVE (DSP.ReadAllSequencerFlags(allPins));
    NEGATIVE (DSP.WaitForSequencerFlag(allPins, DSP_SEQUENCER_FLAG_1, value));
    NEGATIVE (DSP.WaitForSequencerFlag(allPins, DSP_SEQUENCER_FLAG_2, value));
    NEGATIVE (DSP.WaitForSequencerFlag(allPins, DSP_SEQUENCER_FLAG_3, value));
    NEGATIVE (DSP.WaitForSequencerFlag(allPins, DSP_SEQUENCER_FLAG_4, value));
    NEGATIVE (DSP.WaitForSequencerFlag(allPins, DSP_SEQUENCER_FLAG_5, value));
    NEGATIVE (DSP.WaitForSequencerFlag(allPins, DSP_SEQUENCER_FLAG_6, value));
    NEGATIVE (DSP.WaitForSequencerFlag(allPins, DSP_SEQUENCER_FLAG_7, value));
    NEGATIVE (DSP.WaitForSequencerFlag(allPins, DSP_SEQUENCER_FLAG_8, value));

    // ---- Waveform Measure ----
    subTestHeader("Waveform Measure");
    VERBOSE (DSP.DefineWaveform("MyWaveform", allPins));
    FloatM2D myData(allPins.GetNumPins(), 1), simData(allPins.GetNumPins(), 1);
    FloatM1D clockPhase(allPins.GetNumPins()), simClockPhase(allPins.GetNumPins());
    NEGATIVE (DSP.ReadWaveform("MyWaveform", allPins, myData, simData, clockPhase, UTL_VOID));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));

    VERBOSE (DSP.DefineWaveform("SamplesPerPointWaveform", allPins));
    VERBOSE (DSP.SetSampleRate("SamplesPerPointWaveform", 300e6));
    VERBOSE (DSP.SetPoints("SamplesPerPointWaveform", 1000));
    // measure average
    VERBOSE (DSP.SetSamplesPerPoint("SamplesPerPointWaveform", 10, DSP_MEASURE_AVERAGE));
    VERBOSE (DSP.Select("SamplesPerPointWaveform", allPins));
    NEGATIVE(DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, 10, DSP.GetSamplesPerPoint("SamplesPerPointWaveform")));
    VERBOSE_CHECK (DSP_MEASURE_AVERAGE == DSP.GetMeasureMode("SamplesPerPointWaveform"));
    // measure samples
    VERBOSE (DSP.SetSamplesPerPoint("SamplesPerPointWaveform", 10, DSP_MEASURE_SAMPLES));
    VERBOSE (DSP.Select("SamplesPerPointWaveform", allPins));
    NEGATIVE(DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, 10, DSP.GetSamplesPerPoint("SamplesPerPointWaveform")));
    VERBOSE_CHECK (DSP_MEASURE_SAMPLES == DSP.GetMeasureMode("SamplesPerPointWaveform"));
    VERBOSE (DSP.DeleteWaveform("SamplesPerPointWaveform"));


    // ---- Execution ----
    subTestHeader("Execution");
    VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetSelectedPatternNames(allPins)));

    // ---- Constraints ----
    subTestHeader("Constraints");
    FloatS1D maxConstraint_Float, minConstraint_Float;
    UnsignedS1D maxConstraint_Unsigned, minConstraint_Unsigned;

    // PinM
    VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_ANALOG_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_DIGITAL_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_INTERPOLATION_RATIO, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_CARRIER, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_IF, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_STATIC_DC_OUTPUT, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_FILTER_FREQUENCY, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_LOOP_COUNT, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(digPin_1_AP, DSP_CONSTR_AUTO_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));

    // PinML
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_ANALOG_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_DIGITAL_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_INTERPOLATION_RATIO, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_CARRIER, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_IF, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_STATIC_DC_OUTPUT, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_FILTER_FREQUENCY, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_LOOP_COUNT, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_AUTO_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));

    // ---- Markers ----
    subTestHeader("Markers");
    // PinM
    UnsignedM2D MyData (100, 0);
    UnsignedM1D MyPinMData (1024);
    UnsignedM1D MyPinMData2(1024), SimPinMData2(1024);
    VERBOSE (DSP.DefineWaveform("MySinglePinWaveform", digPin_1_AP));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, MyPinMData));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_1, MyData));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_2, MyData));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_ALL, MyData));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_1, MyData, true));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_2, MyData, true));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_ALL, MyData, true));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_1, MyData, false));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_2, MyData, false));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_ALL, MyData, false));
    NEGATIVE (DSP.ReadMarkers("MySinglePinWaveform", digPin_1_AP, MyPinMData2, SimPinMData2));
    NEGATIVE (DSP.ReadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_1, MyPinMData2, SimPinMData2));
    NEGATIVE (DSP.ReadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_2, MyPinMData2, SimPinMData2));
    NEGATIVE (DSP.ReadMarkers("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_ALL, MyPinMData2, SimPinMData2));
    NEGATIVE (DSP.ClearMarker("MySinglePinWaveform", digPin_1_AP));
    NEGATIVE (DSP.ClearMarker("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_1));
    NEGATIVE (DSP.ClearMarker("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_2));
    NEGATIVE (DSP.ClearMarker("MySinglePinWaveform", digPin_1_AP, DSP_MARKER_ALL));
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform"));
    NEGATIVE (DSP.EnableMarker(digPin_1_AP, DSP_MARKER_1));
    NEGATIVE (DSP.EnableMarker(digPin_1_AP, DSP_MARKER_2));
    NEGATIVE (DSP.EnableMarker(digPin_1_AP, DSP_MARKER_ALL));
    NEGATIVE (DSP.DisableMarker(digPin_1_AP, DSP_MARKER_1));
    NEGATIVE (DSP.DisableMarker(digPin_1_AP, DSP_MARKER_2));
    NEGATIVE (DSP.DisableMarker(digPin_1_AP, DSP_MARKER_ALL));
    NEGATIVE (DSP.GetMarkerState(digPin_1_AP, DSP_MARKER_1));
    NEGATIVE (DSP.GetMarkerState(digPin_1_AP, DSP_MARKER_2));
    // PinML
    UnsignedM2D MyData2(allPins.GetNumPins(), 1), SimData2(allPins.GetNumPins(), 1);
    VERBOSE (DSP.DefineWaveform("MyWaveform", allPins));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, MyData));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_1, MyData));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_2, MyData));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_ALL, MyData));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_1, MyData, true));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_2, MyData, true));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_ALL, MyData, true));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_1, MyData, false));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_2, MyData, false));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_ALL, MyData, false));
    NEGATIVE (DSP.ReadMarkers("MyWaveform", allPins, MyData2, SimData2));
    NEGATIVE (DSP.ReadMarkers("MyWaveform", allPins, DSP_MARKER_1, MyData2, SimData2));
    NEGATIVE (DSP.ReadMarkers("MyWaveform", allPins, DSP_MARKER_2, MyData2, SimData2));
    NEGATIVE (DSP.ReadMarkers("MyWaveform", allPins, DSP_MARKER_ALL, MyData2, SimData2));
    NEGATIVE (DSP.ClearMarker("MyWaveform", allPins));
    NEGATIVE (DSP.ClearMarker("MyWaveform", allPins, DSP_MARKER_1));
    NEGATIVE (DSP.ClearMarker("MyWaveform", allPins, DSP_MARKER_2));
    NEGATIVE (DSP.ClearMarker("MyWaveform", allPins, DSP_MARKER_ALL));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));
    NEGATIVE (DSP.EnableMarker(allPins, DSP_MARKER_1));
    NEGATIVE (DSP.EnableMarker(allPins, DSP_MARKER_2));
    NEGATIVE (DSP.EnableMarker(allPins, DSP_MARKER_ALL));
    NEGATIVE (DSP.DisableMarker(allPins, DSP_MARKER_1));
    NEGATIVE (DSP.DisableMarker(allPins, DSP_MARKER_2));
    NEGATIVE (DSP.DisableMarker(allPins, DSP_MARKER_ALL));
    NEGATIVE (DSP.GetMarkerState(allPins, DSP_MARKER_1));
    NEGATIVE (DSP.GetMarkerState(allPins, DSP_MARKER_2));

    // ---- Waveforms ----
    subTestHeader("Waveforms");
    FloatM1D normalizedData(100, 0.0), samples(100, 0.0);

    VERBOSE  (DSP.DefineWaveform("MyWaveform", allPins));
    NEGATIVE (DSP.LoadWaveform("MyWaveform"));
    NEGATIVE (DSP.LoadWaveform("MyWaveform", false));
    NEGATIVE (DSP.LoadWaveform("MyWaveform", samples));
    NEGATIVE (DSP.LoadWaveform("MyWaveform", samples, false));
    NEGATIVE (DSP.LoadWaveform("MyWaveform", allPins, samples));
    NEGATIVE (DSP.LoadWaveform("MyWaveform", allPins, samples, false));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));
    VERBOSE  (DSP.DefineWaveform("MyWaveform", digPin_1_AP));
    NEGATIVE (DSP.LoadWaveform("MyWaveform", digPin_1_AP, samples));
    NEGATIVE (DSP.LoadWaveform("MyWaveform", digPin_1_AP, samples, false));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));

    VERBOSE  (DSP.DefineWaveform        ("UnsupportedNormalizedWaveform", allPins));
    NEGATIVE (DSP.LoadNormalizedWaveform("UnsupportedNormalizedWaveform", normalizedData));
    NEGATIVE (DSP.LoadNormalizedWaveform("UnsupportedNormalizedWaveform", normalizedData, false));
    NEGATIVE (DSP.LoadNormalizedWaveform("UnsupportedNormalizedWaveform", allPins, normalizedData));
    NEGATIVE (DSP.LoadNormalizedWaveform("UnsupportedNormalizedWaveform", allPins, normalizedData, false));
    VERBOSE (DSP.DeleteWaveform("UnsupportedNormalizedWaveform"));
    VERBOSE  (DSP.DefineWaveform        ("UnsupportedNormalizedWaveform", digPin_1_AP));
    NEGATIVE (DSP.LoadNormalizedWaveform("UnsupportedNormalizedWaveform", normalizedData));
    NEGATIVE (DSP.LoadNormalizedWaveform("UnsupportedNormalizedWaveform", normalizedData, false));
    NEGATIVE (DSP.LoadNormalizedWaveform("UnsupportedNormalizedWaveform", digPin_1_AP, normalizedData));
    NEGATIVE (DSP.LoadNormalizedWaveform("UnsupportedNormalizedWaveform", digPin_1_AP, normalizedData, false));
    VERBOSE (DSP.DeleteWaveform("UnsupportedNormalizedWaveform"));

    // for unsupported (non-arbit) waveforms, need to select and prepare to see error
    VERBOSE  (DSP.DefineComplexWaveform("UnsupportedComplexWaveform", allPins));
    VERBOSE  (DSP.Select               ("UnsupportedComplexWaveform", allPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("UnsupportedComplexWaveform"));
    VERBOSE  (DSP.DefineComplexWaveform("UnsupportedComplexWaveform", digPin_1_AP));
    VERBOSE  (DSP.Select               ("UnsupportedComplexWaveform", digPin_1_AP));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("UnsupportedComplexWaveform"));

    VERBOSE  (DSP.DefineNullWaveform("UnsupportedNullWaveform", allPins, 100));
    VERBOSE  (DSP.Select            ("UnsupportedNullWaveform", allPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("UnsupportedNullWaveform"));
    VERBOSE  (DSP.DefineNullWaveform("UnsupportedNullWaveform", digPin_1_AP, 100));
    VERBOSE  (DSP.Select            ("UnsupportedNullWaveform", digPin_1_AP));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("UnsupportedNullWaveform"));

    VERBOSE (DSP.DefineRampWaveform("UnsupportedRampWaveform", allPins, 0.01, 5.0, 1024));
    VERBOSE  (DSP.Select            ("UnsupportedRampWaveform", allPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allPins, 0.01, DSP.GetRampStartLevel("UnsupportedRampWaveform"), delta));
    VERBOSE_CHECK (checkClose(allPins, 5.0, DSP.GetRampStopLevel ("UnsupportedRampWaveform"), delta));
    VERBOSE (DSP.DeleteWaveform("UnsupportedRampWaveform"));
    VERBOSE (DSP.DefineRampWaveform("UnsupportedRampWaveform", digPin_1_AP, 0.01, 5.0, 1024));
    VERBOSE  (DSP.Select            ("UnsupportedRampWaveform", digPin_1_AP));
    NEGATIVE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.01, DSP.GetRampStartLevel("UnsupportedRampWaveform"), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 5.0, DSP.GetRampStopLevel ("UnsupportedRampWaveform"), delta));
    VERBOSE (DSP.DeleteWaveform("UnsupportedRampWaveform"));

    VERBOSE (DSP.DefineSineWaveform("UnsupportedSineWaveform", allPins, 0.5, 0.5, 300e6, 0.15, 1024)); // no error
    VERBOSE  (DSP.Select            ("UnsupportedSineWaveform", allPins)); // no error
    NEGATIVE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allPins, 0.5, DSP.GetSineAmplitude("UnsupportedSineWaveform"), delta));
    VERBOSE_CHECK (checkClose(allPins, 300e6, DSP.GetSineFrequency("UnsupportedSineWaveform"), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.5, DSP.GetSineOffset   ("UnsupportedSineWaveform"), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.15, DSP.GetSinePhase    ("UnsupportedSineWaveform"), delta));
    VERBOSE (DSP.DeleteWaveform("UnsupportedSineWaveform"));
    VERBOSE (DSP.DefineSineWaveform("UnsupportedSineWaveform", digPin_1_AP, 0.5, 0.5, 300e6, 0.15, 1024)); // no error
    VERBOSE  (DSP.Select            ("UnsupportedSineWaveform", digPin_1_AP)); // no error
    NEGATIVE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.5, DSP.GetSineAmplitude("UnsupportedSineWaveform"), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 300e6, DSP.GetSineFrequency("UnsupportedSineWaveform"), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.5, DSP.GetSineOffset   ("UnsupportedSineWaveform"), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.15, DSP.GetSinePhase    ("UnsupportedSineWaveform"), delta));
    VERBOSE (DSP.DeleteWaveform("UnsupportedSineWaveform"));

    VERBOSE (DSP.DefineTriangleWaveform("UnsupportedTriangleWaveform", allPins, 0.01, 5.0, 256));
    VERBOSE  (DSP.Select                ("UnsupportedTriangleWaveform", allPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allPins, 5.0, DSP.GetTrianglePeakLevel ("UnsupportedTriangleWaveform"), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.01, DSP.GetTriangleStartLevel("UnsupportedTriangleWaveform"), delta));
    VERBOSE (DSP.DeleteWaveform("UnsupportedTriangleWaveform"));
    VERBOSE (DSP.DefineTriangleWaveform("UnsupportedTriangleWaveform", digPin_1_AP, 0.01, 5.0, 256));
    VERBOSE  (DSP.Select                ("UnsupportedTriangleWaveform", digPin_1_AP));
    NEGATIVE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 5.0, DSP.GetTrianglePeakLevel ("UnsupportedTriangleWaveform"), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.01, DSP.GetTriangleStartLevel("UnsupportedTriangleWaveform"), delta));
    VERBOSE (DSP.DeleteWaveform("UnsupportedTriangleWaveform"));

    NEGATIVE (DSP.SetStaticDCOutputOnStop(allPins, 0.5));
    NEGATIVE (DSP.SetStaticDCOutputOnStop(digPin_1_AP, 0.5));
    NEGATIVE (DSP.SetStaticDCOutput(allPins, 5.0));
    NEGATIVE (DSP.SetStaticDCOutput(digPin_1_AP, 5.0));

    // ---- DCTM ----
    subTestHeader("DCTM");
    // PinM
    NEGATIVE (DSP.SetConfiguration(digPin_1_AP, DSP_CONFIG_DIRECT));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, DSP.GetConfiguration(digPin_1_AP)));
    NEGATIVE (DSP.SetConfiguration(digPin_1_AP, DSP_CONFIG_NULL));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, DSP.GetConfiguration(digPin_1_AP)));
    NEGATIVE (DSP.SetFunction(digPin_1_AP, DSP_FUNCTION_AC));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, DSP.GetFunction(digPin_1_AP)));
    NEGATIVE (DSP.SetFunction(digPin_1_AP, DSP_FUNCTION_DC));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, DSP.GetFunction(digPin_1_AP)));
    // PinML
    NEGATIVE (DSP.SetConfiguration(allPins, DSP_CONFIG_DIRECT));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConfiguration(allPins)));
    NEGATIVE (DSP.SetConfiguration(allPins, DSP_CONFIG_NULL));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConfiguration(allPins)));
    NEGATIVE (DSP.SetFunction(allPins, DSP_FUNCTION_AC));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetFunction(allPins)));
    NEGATIVE (DSP.SetFunction(allPins, DSP_FUNCTION_DC));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetFunction(allPins)));

    BoolM1D result;
    NEGATIVE (DSP.ExecuteDCSrcCal(allPins, result)); // should fault but does not reach physical driver on sim, see SPR
    NEGATIVE (DSP.ExecuteDCSrcCal(digPin_1_AP, result)); // should fault but does not reach physical driver on sim, see SPR
} // TEST(InvalidProperties)
#endif

#ifdef TEST_INVALID_PARAMETERS
TEST(InvalidParameters)
{
    PrintTestName();
    PinML allPins("allDspPins");
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    // ---- Connect ----
    subTestHeader("Connections");
    // PinM - Invalid Path
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_COAX1, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_COAX1, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_COAX2, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_COAX2, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_COAX3, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_COAX3, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_IF,    DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_IF,    DSP_MODE_DIFF));
    // PinML - Invalid Path
    NEGATIVE (DSP.Connect(allPins, DSP_TO_COAX1, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_COAX1, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_COAX2, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_COAX2, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_COAX3, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_COAX3, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_IF,    DSP_MODE_SE));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_IF,    DSP_MODE_DIFF));

    // PinM - Invalid Mode
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_DUT,   DSP_MODE_SE_REMOTE));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_DUT,   DSP_MODE_SE_SHORTED));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_DUT,   DSP_MODE_DIFF_SHORTED));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_DUT,   DSP_MODE_DIFF_AC));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_DUT,   DSP_MODE_PSEUDO_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE_REMOTE));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE_SHORTED));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF_SHORTED));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF_AC));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_PSEUDO_DIFF));
    // PinML - Invalid Mode
    NEGATIVE (DSP.Connect(allPins, DSP_TO_DUT,   DSP_MODE_SE_REMOTE));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_DUT,   DSP_MODE_SE_SHORTED));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_DUT,   DSP_MODE_DIFF_SHORTED));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_DUT,   DSP_MODE_DIFF_AC));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_DUT,   DSP_MODE_PSEUDO_DIFF));
    NEGATIVE (DSP.Connect(allPins, DSP_LOOPBACK, DSP_MODE_SE_REMOTE));
    NEGATIVE (DSP.Connect(allPins, DSP_LOOPBACK, DSP_MODE_SE_SHORTED));
    NEGATIVE (DSP.Connect(allPins, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE));
    NEGATIVE (DSP.Connect(allPins, DSP_LOOPBACK, DSP_MODE_DIFF_SHORTED));
    NEGATIVE (DSP.Connect(allPins, DSP_LOOPBACK, DSP_MODE_DIFF_AC));
    NEGATIVE (DSP.Connect(allPins, DSP_LOOPBACK, DSP_MODE_PSEUDO_DIFF));

    // PinM - Invalid Method
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE, CONNECT_ADD));
    NEGATIVE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF, CONNECT_ADD));
    // PinML - Invalid Method
    NEGATIVE (DSP.Connect(allPins, DSP_TO_DUT, DSP_MODE_SE, CONNECT_ADD));
    NEGATIVE (DSP.Connect(allPins, DSP_TO_DUT, DSP_MODE_DIFF, CONNECT_ADD));

    // PinM
    NEGATIVE (DSP.Disconnect(digPin_1_AP, DSP_TO_COAX1));
    NEGATIVE (DSP.Disconnect(digPin_1_AP, DSP_TO_COAX2));
    NEGATIVE (DSP.Disconnect(digPin_1_AP, DSP_TO_COAX3));
    NEGATIVE (DSP.Disconnect(digPin_1_AP, DSP_TO_IF));
    // PinML
    NEGATIVE (DSP.Disconnect(allPins, DSP_TO_COAX1));
    NEGATIVE (DSP.Disconnect(allPins, DSP_TO_COAX2));
    NEGATIVE (DSP.Disconnect(allPins, DSP_TO_COAX3));
    NEGATIVE (DSP.Disconnect(allPins, DSP_TO_IF));

    // PinM
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(digPin_1_AP, DSP_TO_ABUS)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(digPin_1_AP, DSP_TO_COAX1)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(digPin_1_AP, DSP_TO_COAX2)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(digPin_1_AP, DSP_TO_COAX3)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(digPin_1_AP, DSP_ABUS_TO_DUT)));
    // PinML
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectMode(allPins, DSP_TO_ABUS)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectMode(allPins, DSP_TO_COAX1)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectMode(allPins, DSP_TO_COAX2)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectMode(allPins, DSP_TO_COAX3)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectMode(allPins, DSP_ABUS_TO_DUT)));

    // PinM
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(digPin_1_AP, DSP_TO_ABUS)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(digPin_1_AP, DSP_TO_COAX1)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(digPin_1_AP, DSP_TO_COAX2)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(digPin_1_AP, DSP_TO_COAX3)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(digPin_1_AP, DSP_ABUS_TO_DUT)));
    // PinML
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectState(allPins, DSP_TO_ABUS)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectState(allPins, DSP_TO_COAX1)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectState(allPins, DSP_TO_COAX2)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectState(allPins, DSP_TO_COAX3)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectState(allPins, DSP_ABUS_TO_DUT)));

    // ---- Sampling Clocks ----
    subTestHeader("Sampling clocks");
    // PinM
    NEGATIVE (DSP.SetClockReference(digPin_1_AP, DSP_CLOCK_REF_DDS1));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(digPin_1_AP)));
    NEGATIVE (DSP.SetClockReference(digPin_1_AP, DSP_CLOCK_REF_DDS2));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(digPin_1_AP)));
    NEGATIVE (DSP.SetClockSource(digPin_1_AP, DSP_CLOCK_DUT));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(digPin_1_AP)));
    NEGATIVE (DSP.SetClockSource(digPin_1_AP, DSP_CLOCK_EXTERNAL));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(digPin_1_AP)));
    NEGATIVE (DSP.SetClockSource(digPin_1_AP, DSP_CLOCK_SYNCBUS));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(digPin_1_AP)));
    NEGATIVE (DSP.SetClockSource(digPin_1_AP, DSP_CLOCK_AWG));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(digPin_1_AP)));
    // PinML
    NEGATIVE (DSP.SetClockReference(allPins, DSP_CLOCK_REF_DDS1));
    VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(allPins)));
    NEGATIVE (DSP.SetClockReference(allPins, DSP_CLOCK_REF_DDS2));
    VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(allPins)));
    NEGATIVE (DSP.SetClockSource(allPins, DSP_CLOCK_DUT));
    VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allPins)));
    NEGATIVE (DSP.SetClockSource(allPins, DSP_CLOCK_EXTERNAL));
    VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allPins)));
    NEGATIVE (DSP.SetClockSource(allPins, DSP_CLOCK_SYNCBUS));
    VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allPins)));
    NEGATIVE (DSP.SetClockSource(allPins, DSP_CLOCK_AWG));
    VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allPins)));

    // ---- Common Mode Offset ----
    subTestHeader("Common Mode Offset");
    NEGATIVE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_DUT_REF));
    NEGATIVE (DSP.SetOffsetMode(allPins, DSP_OFFSET_DUT_REF));

    // ---- Triggers ----
    subTestHeader("Triggers");
    // PinM - Unsupported Event
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_LOW));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_FALLING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_ANY_EDGE));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_LOW));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_FALLING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_ANY_EDGE));
    // PinM - Unsupported Trigger type
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_STEP,     "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_STOP,     "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_MARKER_1, "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_MARKER_2, "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_LOOP,     "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR, "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START_TOGETHER,    "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_AWG_START, "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NONE,      "mySyncRef1", DSP_TRIGGER_RISING));
    // PinM - Undefined Syncref
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START,  "noneSyncRef", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT,   "noneSyncRef", DSP_TRIGGER_RISING));

    // PinML - Unsupported Event
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,     "mySyncRef1", DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,     "mySyncRef1", DSP_TRIGGER_LOW));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,     "mySyncRef1", DSP_TRIGGER_FALLING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,     "mySyncRef1", DSP_TRIGGER_ANY_EDGE));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,      "mySyncRef1", DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,      "mySyncRef1", DSP_TRIGGER_LOW));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,      "mySyncRef1", DSP_TRIGGER_FALLING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,      "mySyncRef1", DSP_TRIGGER_ANY_EDGE));
    // PinML - Unsupported Trigger type
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_STEP,      "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_STOP,      "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_MARKER_1,  "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_MARKER_2,  "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_LOOP,      "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR, "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START_TOGETHER,    "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_AWG_START, "mySyncRef1", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NONE,      "mySyncRef1", DSP_TRIGGER_RISING));
    // PinML - Undefined Syncref
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,     "noneSyncRef", DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,      "noneSyncRef", DSP_TRIGGER_RISING));

    // PinM
    NEGATIVE (DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_STEP));
    NEGATIVE (DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_STOP));
    NEGATIVE (DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_MARKER_1));
    NEGATIVE (DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_MARKER_2));
    NEGATIVE (DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_LOOP));
    NEGATIVE (DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR));
    NEGATIVE (DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_START_TOGETHER));
    NEGATIVE (DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_AWG_START));
    NEGATIVE (DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_NONE));
    // PinML
    NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_STEP));
    NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_STOP));
    NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_MARKER_1));
    NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_MARKER_2));
    NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_LOOP));
    NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR));
    NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_START_TOGETHER));
    NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_AWG_START));
    NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_NONE));

    // For DSP.GetTriggerConnectState, DSP.GetTriggerSource, DSP.GetTriggerEvent, and DSP.GetTriggerSyncRef,
    // parameters ENVELOPE_DETECTOR, START_TOGETHER, AWG_START, and NONE are not implemented in the generic.
    // They are not listed in the documentation under these API's but are part of the enumeration.

    // PinM
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(digPin_1_AP, DSP_TRIGGER_STEP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(digPin_1_AP, DSP_TRIGGER_STOP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(digPin_1_AP, DSP_TRIGGER_MARKER_1)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(digPin_1_AP, DSP_TRIGGER_MARKER_2)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(digPin_1_AP, DSP_TRIGGER_LOOP)));
    // PinML
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_STEP)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_STOP)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_MARKER_1)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_MARKER_2)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_LOOP)));

    // PinM
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(digPin_1_AP, DSP_TRIGGER_STEP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(digPin_1_AP, DSP_TRIGGER_STOP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(digPin_1_AP, DSP_TRIGGER_MARKER_1)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(digPin_1_AP, DSP_TRIGGER_MARKER_2)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(digPin_1_AP, DSP_TRIGGER_LOOP)));
    // PinML
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_STEP)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_STOP)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_MARKER_1)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_MARKER_2)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_LOOP)));

    // PinM
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(digPin_1_AP, DSP_TRIGGER_STEP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(digPin_1_AP, DSP_TRIGGER_STOP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(digPin_1_AP, DSP_TRIGGER_MARKER_1)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(digPin_1_AP, DSP_TRIGGER_MARKER_2)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(digPin_1_AP, DSP_TRIGGER_LOOP)));
    // PinML
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_STEP)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_STOP)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_MARKER_1)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_MARKER_2)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_LOOP)));

    // PinM
    VERBOSE_CHECK(checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(digPin_1_AP, DSP_TRIGGER_STEP)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(digPin_1_AP, DSP_TRIGGER_STOP)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(digPin_1_AP, DSP_TRIGGER_MARKER_1)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(digPin_1_AP, DSP_TRIGGER_MARKER_2)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(digPin_1_AP, DSP_TRIGGER_LOOP)));
    // PinML
    VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_STEP)));
    VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_STOP)));
    VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_MARKER_1)));
    VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_MARKER_2)));
    VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_LOOP)));
} // TEST(InvalidParameters)
#endif

#ifdef TEST_CONSTRAINTS
TEST(Constraints)
{
    PrintTestName();
    PinML allPins("allDspPins");
    PinML dig78("dig7+dig8");
    PinM digPin_P("dig1ap");

    // DUT Impedance
    double const expectedMinImpedance(1.0), expectedMaxImpedance(DBL_MAX);
    FloatS1D minImpedance, maxImpedance;
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_DUT_IMPEDANCE, maxImpedance, minImpedance));
    VERBOSE_CHECK (checkClose(allPins, expectedMinImpedance, minImpedance, delta));
    VERBOSE_CHECK (checkClose(allPins, expectedMaxImpedance, maxImpedance, delta));
    VERBOSE (DSP.GetConstraints(digPin_P, DSP_CONSTR_DUT_IMPEDANCE, maxImpedance, minImpedance));
    VERBOSE_CHECK (checkClose(digPin_P, expectedMinImpedance, minImpedance, delta));
    VERBOSE_CHECK (checkClose(digPin_P, expectedMaxImpedance, maxImpedance, delta));

    // Sample rate
    double const expectedMinSampleRate(200.0e6/256.0), expectedMaxSampleRate(400.0e6);
    FloatS1D minSampleRate, maxSampleRate;
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_SAMPLE_RATE, maxSampleRate, minSampleRate));
    VERBOSE_CHECK (checkClose(allPins, expectedMinSampleRate, minSampleRate, delta));
    VERBOSE_CHECK (checkClose(allPins, expectedMaxSampleRate, maxSampleRate, delta));
    VERBOSE (DSP.GetConstraints(digPin_P, DSP_CONSTR_SAMPLE_RATE, maxSampleRate, minSampleRate));
    VERBOSE_CHECK (checkClose(digPin_P, expectedMinSampleRate, minSampleRate, delta));
    VERBOSE_CHECK (checkClose(digPin_P, expectedMaxSampleRate, maxSampleRate, delta));

    // Range
    double const expectedMinRange(-2.0), expectedMaxRange(2.0);
    FloatS1D minRange, maxRange;
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_RANGE, maxRange, minRange));
    VERBOSE_CHECK (checkClose(allPins, expectedMinRange, minRange, delta));
    VERBOSE_CHECK (checkClose(allPins, expectedMaxRange, maxRange, delta));
    VERBOSE (DSP.GetConstraints(digPin_P, DSP_CONSTR_RANGE, maxRange, minRange));
    VERBOSE_CHECK (checkClose(digPin_P, expectedMinRange, minRange, delta));
    VERBOSE_CHECK (checkClose(digPin_P, expectedMaxRange, maxRange, delta));

    // UTP Averaging
    unsigned const expectedMinUtpAverage(1), expectedMaxUtpAverage(512);
    UnsignedS1D minUtpAverage, maxUtpAverage;
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_UTP_AVERAGES, maxUtpAverage, minUtpAverage));
    VERBOSE_CHECK(checkEqual(allPins, expectedMinUtpAverage, minUtpAverage));
    VERBOSE_CHECK(checkEqual(allPins, expectedMaxUtpAverage, maxUtpAverage));
    VERBOSE (DSP.GetConstraints(digPin_P, DSP_CONSTR_UTP_AVERAGES, maxUtpAverage, minUtpAverage));
    VERBOSE_CHECK(checkEqual(digPin_P, expectedMinUtpAverage, minUtpAverage));
    VERBOSE_CHECK(checkEqual(digPin_P, expectedMaxUtpAverage, maxUtpAverage));

    // Offset
    double const expectedMinOffset(-1.2), expectedMaxOffset(3.3);
    double const expectedPTMinOffset(-1.0), expectedPTMaxOffset(3.0);
    FloatS1D minOffset, maxOffset;
    VERBOSE (DSP.GetConstraints(allPins - dig78, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(allPins - dig78, expectedMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(allPins - dig78, expectedMaxOffset, maxOffset, delta));
    VERBOSE (DSP.GetConstraints(dig78, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(dig78, expectedPTMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(dig78, expectedPTMaxOffset, maxOffset, delta));
    VERBOSE (DSP.GetConstraints(digPin_P, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(digPin_P, expectedMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(digPin_P, expectedMaxOffset, maxOffset, delta));

    // Loop Count
    unsigned const expectedMinLoopCount(1), expectedMaxLoopCount(1024);
    UnsignedS1D minLoopCount, maxLoopCount;
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_LOOP_COUNT, maxLoopCount, minLoopCount));
    VERBOSE_CHECK(checkEqual(allPins, expectedMinLoopCount, minLoopCount));
    VERBOSE_CHECK(checkEqual(allPins, expectedMaxLoopCount, maxLoopCount));
    VERBOSE (DSP.GetConstraints(digPin_P, DSP_CONSTR_LOOP_COUNT, maxLoopCount, minLoopCount));
    VERBOSE_CHECK(checkEqual(digPin_P, expectedMinLoopCount, minLoopCount));
    VERBOSE_CHECK(checkEqual(digPin_P, expectedMaxLoopCount, maxLoopCount));
} // TEST(Constraints)
#endif

#ifdef TEST_CONNECT_NEGATIVE
TEST(ConnectInvalidParams)
{
    PrintTestName();

    // incorrect pin types - DUT mode
    NEGATIVE (DSP.Connect(digPin_1_ALTP, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_ALTN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_VCM1, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_VCM2, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_VCMALT, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_ALTP, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_ALTN, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_VCM1, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_VCM2, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_VCMALT, DSP_TO_DUT, DSP_MODE_DIFF));
    // incorrect pin types - Loopback mode
    NEGATIVE (DSP.Connect(digPin_1_ALTP, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_ALTN, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_VCM1, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_VCM2, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_VCMALT, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_ALTP, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_ALTN, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_VCM1, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_VCM2, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_VCMALT, DSP_LOOPBACK, DSP_MODE_DIFF));

    // invalid pin pairs - SE
    NEGATIVE (DSP.Connect(digPin_1_AP+digPin_1_AN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_BP+digPin_1_BN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_AP+digPin_1_BP, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_AN+digPin_1_BN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_AP+digPin_1_BN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(digPin_1_AN+digPin_1_BP, DSP_TO_DUT, DSP_MODE_SE));

    // invalid pin pairs - DIFF
    NEGATIVE (DSP.Connect(digPin_1_AP+digPin_1_AN+digPin_1_BP+digPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_AP+digPin_1_BP, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_AN+digPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_BP+digPin_1_AN, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(digPin_1_AP+digPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));
} // TEST(ConnectInvalidParams)
#endif


#ifdef TEST_CONNECT
TEST(Connect)
{
    PrintTestName();

    // Simple PinM test
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect one diff mode, verify both P+N are connected
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_A, CONNECT_ON, DSP.GetConnectState(digPin_1_A, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_A, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_A, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_A, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_A, CONNECT_OFF, DSP.GetConnectState(digPin_1_A, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect P+N diff mode, disconnect one
    VERBOSE (DSP.Connect(digPin_1_A, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(digPin_1_A, CONNECT_ON, DSP.GetConnectState(digPin_1_A, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_A, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_A, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Verify that last one wins in SE mode
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(digPin_1_AN, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(digPin_1_BP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_ON,  DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_BP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(digPin_1_BN, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_ON,  DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);

    VERBOSE (DSP.Disconnect(digPin_1_BN, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Verify that last one wins in DIFF mode
    VERBOSE (DSP.Connect(digPin_1_AP+digPin_1_AN, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(digPin_1_BP+digPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_ON,  DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_ON,  DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    VERBOSE (DSP.Disconnect(digPin_1_BP+digPin_1_BN, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect two pins SE, disconnect one at a time
    VERBOSE (DSP.Connect(digPin_12_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_12_AP, CONNECT_ON, DSP.GetConnectState(digPin_12_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_12_AP, DSP_MODE_SE, DSP.GetConnectMode(digPin_12_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(digPin_2_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_2_AP, CONNECT_ON,  DSP.GetConnectState(digPin_2_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_2_AP, DSP_MODE_SE, DSP.GetConnectMode(digPin_2_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_2_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE (DSP.Disconnect(digPin_2_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_2_AP, CONNECT_OFF, DSP.GetConnectState(digPin_2_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_2_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect pins on all 8 channels (2 sites) and verify connection
    VERBOSE (DSP.Connect(allChannelsDig, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(allChannelsDig, CONNECT_ON, DSP.GetConnectState(allChannelsDig, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(allChannelsDig, DSP_MODE_SE, DSP.GetConnectMode(allChannelsDig, DSP_TO_DUT)));
    CHECK_REGISTER(allChannelsDig, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_2_AN, CONNECT_ON, DSP.GetConnectState(digPin_2_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_3_BP, CONNECT_ON, DSP.GetConnectState(digPin_3_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_4_BN, CONNECT_ON, DSP.GetConnectState(digPin_4_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_5_AP, CONNECT_ON, DSP.GetConnectState(digPin_5_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_6_AN, CONNECT_ON, DSP.GetConnectState(digPin_6_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_7_BP, CONNECT_ON, DSP.GetConnectState(digPin_7_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_8_BN, CONNECT_ON, DSP.GetConnectState(digPin_8_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(allChannelsDig, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(allChannelsDig, CONNECT_OFF, DSP.GetConnectState(allChannelsDig, DSP_TO_DUT)));
    CHECK_REGISTER(allChannelsDig,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect pins on all 8 channels differentially
    VERBOSE (DSP.Connect(allChannelsDig, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(allChannelsDigDiff, CONNECT_ON, DSP.GetConnectState(allChannelsDigDiff, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(allChannelsDigDiff, DSP_MODE_DIFF, DSP.GetConnectMode(allChannelsDigDiff, DSP_TO_DUT)));
    CHECK_REGISTER(allChannelsDigDiff,  DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_2_AN, CONNECT_ON, DSP.GetConnectState(digPin_2_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_3_BP, CONNECT_ON, DSP.GetConnectState(digPin_3_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_4_BN, CONNECT_ON, DSP.GetConnectState(digPin_4_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_5_AP, CONNECT_ON, DSP.GetConnectState(digPin_5_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_6_AN, CONNECT_ON, DSP.GetConnectState(digPin_6_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_7_BP, CONNECT_ON, DSP.GetConnectState(digPin_7_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_8_BN, CONNECT_ON, DSP.GetConnectState(digPin_8_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(allChannelsDig, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(allChannelsDigDiff, CONNECT_OFF, DSP.GetConnectState(allChannelsDigDiff, DSP_TO_DUT)));
    CHECK_REGISTER(allChannelsDigDiff,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
} //TEST(Connect)
#endif 

#ifdef TEST_DISCONNECT
TEST(Disconnect)
{
    PrintTestName();
    VERBOSE (DSP.Disconnect(digPin_1, DSP_TO_DUT));
    VERBOSE_CHECK (checkEqual(digPin_1, CONNECT_OFF, DSP.GetConnectState(digPin_1, DSP_TO_DUT)));

    subTestHeader("Disconnect No-Op");
    // Disconnect pins that are not connected (No-op)
    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(digPin_1_AN, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(digPin_1_BP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(digPin_1_BN, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect DSP_TO_DUT, then disconnect DSP_LOOPBACK, should be No Op
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true)); // No Op
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect DSP_LOOPBACK, then disconnect DSP_TO_DUT, should be No Op
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // awg required to connect dig LB
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true)); // No Op
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);  

    // Connect DSP_TO_DUT, then disconnect ALT, should be No Op
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE(MATRIX.Disconnect(digPin_1_ALTP)); // No Op
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT))); // still connected
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect ALT, then disconnect DSP_TO_DUT, should be No Op
    VERBOSE(MATRIX.Connect(digPin_1_AP, digPin_1_ALTP, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true)); // No Op
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP))); // still connected
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(MATRIX.Disconnect(digPin_1_ALTP));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect DSP_LOOPBACK, then disconnect ALT, should be No Op
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // awg required to connect dig LB
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(MATRIX.Disconnect(digPin_1_ALTP)); // No Op
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect ALT, then disconnect LB, should be No Op
    VERBOSE(MATRIX.Connect(digPin_1_AP, digPin_1_ALTP, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true)); // No Op
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP))); // still connected
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(MATRIX.Disconnect(digPin_1_ALTP));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    subTestHeader("Disconnect InstrToMatrix=False"); // Disconnect the entire channel regardless of previous connection [IGNORED]
    // Connect DSP, then disconnect DSP
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // Connect DSP, then disconnect LB [no-op]
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    // Connect LB, then disconnect LB
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, false));
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // Connect LB, then disconnect DSP [no-op]
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, false));
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, false));
    // Connect ALT, then disconnect DSP [no-op]
    VERBOSE(MATRIX.Connect(digPin_1_AP, digPin_1_ALTP, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    // Connect ALT, then disconnect LB [no-op]
    VERBOSE(MATRIX.Connect(digPin_1_AP, digPin_1_ALTP, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, false));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    // Connect DSP, then disconnect channel using different pin [no-op]
    VERBOSE(DSP.Connect(digPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK(checkEqual(digPin_1_BN, CONNECT_ON, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(digPin_1_BN, CONNECT_ON, DSP.GetConnectState(digPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    // Connect LB, then disconnect channel using different pin [no-op]
    VERBOSE(DSP.Connect(awgPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE(DSP.Connect(digPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK(checkEqual(digPin_1_BN, CONNECT_ON, DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(digPin_1_BN, CONNECT_ON, DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    // Connect ALT, then disconnect channel using different pin [no-op]
    VERBOSE(MATRIX.Connect(digPin_1_BN, digPin_1_ALTN, false));
    VERBOSE_CHECK(checkEqual(digPin_1_BN, CONNECT_ON, MATRIX.GetConnectState(digPin_1_BN, digPin_1_ALTN)));
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(digPin_1_BN, CONNECT_ON, MATRIX.GetConnectState(digPin_1_BN, digPin_1_ALTN)));
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
} // TEST(Disconnect)
#endif


#ifdef TEST_SAMPLING_CLOCKS_SIMPLE
unsigned long long getTuningWord(double const sampleClk)
{
    double freq(sampleClk / (sampleClk <= 230e6 ? 1.0 : 2.0)); // SDR/DDR
        return (freq * (1 << 18));
}
unsigned long long getMultiplierWord(double const sampleClk)
{
    return (sampleClk <= 230e6 ? 0x0A : (sampleClk <= 300e6 ? 0x29 : 0x19));
}

TEST(SamplingClocksSimple)
{
    PrintTestName();
    PinML allDigPins("allDig");

    // ------------------------------------------------------------------------------------------
    // Clock source & clock reference
    subTestHeader("Clock source & clock reference");
    // PinM
    VERBOSE (DSP.SetClockSource(digPin_1_AP, DSP_CLOCK_INTERNAL));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(digPin_1_AP)));  
    VERBOSE (DSP.SetClockReference(digPin_1_AP, DSP_CLOCK_REF_AUTO));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(digPin_1_AP)));  
    // PinML
    VERBOSE (DSP.SetClockSource(allDigPins, DSP_CLOCK_INTERNAL));
    VERBOSE_CHECK (checkEqual(allDigPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allDigPins)));  
    VERBOSE (DSP.SetClockReference(allDigPins, DSP_CLOCK_REF_AUTO));
    VERBOSE_CHECK (checkEqual(allDigPins, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(allDigPins)));  

    // ------------------------------------------------------------------------------------------
    // Sample Rate
    subTestHeader("Sample Rate");

    // Positive testing: valid combinations of SampleRate / DecimationRatio
    // PinM
    double hwSampleRate(400e6);
    unsigned long long tw = getTuningWord(hwSampleRate);
    unsigned long long twMin = getTuningWord(200e6);
    double userSampleRate(hwSampleRate);
    VERBOSE (DSP.DefineWaveform("MyPinMWaveform", digPin_1_AP));
    VERBOSE (DSP.SetPoints("MyPinMWaveform", 1000));
    // check minimum sample rate
    VERBOSE (DSP.SetSampleRate("MyPinMWaveform", (200e6/256)));
    VERBOSE (DSP.Select("MyPinMWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(digPin_1_AP, 256, DSP.GetDecimationRatio(digPin_1_AP)));
    VERBOSE_CHECK (checkClose(digPin_1_AP, (200e6/256), DSP.GetSampleRate("MyPinMWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, twMin);
    CHECK_REGISTER(digPin_1_AP, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, (twMin >> 32));
    CHECK_REGISTER(digPin_1_AP, DDSINST, DDSINST_INST, DDSINST_INST_OFFSET, 0x14);
    CHECK_REGISTER(digPin_1_AP, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(200e6));
    // check sample rate limits for each decimation value
    for (int decRatio(1); decRatio <= 256; decRatio *= 2) {
        userSampleRate = hwSampleRate / decRatio;
        VERBOSE (DSP.SetSampleRate("MyPinMWaveform", userSampleRate));
        VERBOSE (DSP.Select("MyPinMWaveform", digPin_1_AP));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkEqual(digPin_1_AP, decRatio, DSP.GetDecimationRatio(digPin_1_AP)));
        VERBOSE_CHECK (checkClose(digPin_1_AP, userSampleRate, DSP.GetSampleRate("MyPinMWaveform", digPin_1_AP), delta));
        CHECK_REGISTER(digPin_1_AP, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, tw);
        CHECK_REGISTER(digPin_1_AP, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, (tw >> 32));
        CHECK_REGISTER(digPin_1_AP, DDSINST, DDSINST_INST, DDSINST_INST_OFFSET, 0x14);
        CHECK_REGISTER(digPin_1_AP, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(hwSampleRate));
    }
    VERBOSE (DSP.DeleteWaveform("MyPinMWaveform")); // Clean up for next test

    // PinML
    VERBOSE (DSP.DefineWaveform("MyPinMLWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyPinMLWaveform", 1000));
    // check minimum sample rate
    VERBOSE (DSP.SetSampleRate("MyPinMLWaveform", (300e6/256)));
    VERBOSE (DSP.Select("MyPinMLWaveform", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allDigPins, 256, DSP.GetDecimationRatio(allDigPins)));
    VERBOSE_CHECK (checkClose(allDigPins, (300e6/256), DSP.GetSampleRate("MyPinMLWaveform", allDigPins), delta));
    twMin = getTuningWord(300e6);
    CHECK_REGISTER(digPin_12, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, twMin);
    CHECK_REGISTER(digPin_12, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, (twMin >> 32));
    CHECK_REGISTER(digPin_12, DDSINST, DDSINST_INST, DDSINST_INST_OFFSET, 0x14);
    CHECK_REGISTER(digPin_12, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(300e6));
    // check maximum sample rate limit for each decimation value
    for (int decRatio(1); decRatio <= 256; decRatio *= 2) {
        userSampleRate = hwSampleRate / decRatio;
        VERBOSE (DSP.SetSampleRate("MyPinMLWaveform", userSampleRate));
        VERBOSE (DSP.Select("MyPinMLWaveform", allDigPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkEqual(allDigPins, decRatio, DSP.GetDecimationRatio(allDigPins)));
        VERBOSE_CHECK (checkClose(allDigPins, userSampleRate, DSP.GetSampleRate("MyPinMLWaveform", allDigPins), delta));
        CHECK_REGISTER(digPin_12, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, tw);
        CHECK_REGISTER(digPin_12, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, (tw >> 32));
        CHECK_REGISTER(digPin_12, DDSINST, DDSINST_INST, DDSINST_INST_OFFSET, 0x14);
        CHECK_REGISTER(digPin_12, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(hwSampleRate));
    }
    VERBOSE (DSP.DeleteWaveform("MyPinMLWaveform")); // Clean up for next test

    // Sample Rate Negative Tests: Verify invalid sample rates give error upon Prepare()
    // PinM
    VERBOSE (DSP.DefineWaveform("MyPinMSampleRateWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyPinMSampleRateWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyPinMSampleRateWaveform", (200e6/256)-1));
    VERBOSE (DSP.Select("MyPinMSampleRateWaveform", digPin_1_AP));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.SetSampleRate("MyPinMSampleRateWaveform", 400e6+1));
    VERBOSE (DSP.Select("MyPinMSampleRateWaveform", digPin_1_AP));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.SetSampleRate("MyPinMSampleRateWaveform", UTL_VOID));
    VERBOSE (DSP.Select("MyPinMSampleRateWaveform", digPin_1_AP));
    NEGATIVE (DSP.Prepare());

    // PinML
    VERBOSE (DSP.DefineWaveform("MyPinMLSampleRateWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyPinMLSampleRateWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyPinMLSampleRateWaveform", (200e6/256)-1));
    VERBOSE (DSP.Select("MyPinMLSampleRateWaveform", allDigPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.SetSampleRate("MyPinMLSampleRateWaveform", 400e6+1));
    VERBOSE (DSP.Select("MyPinMLSampleRateWaveform", allDigPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.SetSampleRate("MyPinMLSampleRateWaveform", UTL_VOID));
    VERBOSE (DSP.Select("MyPinMLSampleRateWaveform", allDigPins));
    NEGATIVE (DSP.Prepare());

    // Clean up for next test
    VERBOSE (DSP.DeleteWaveform("MyPinMLSampleRateWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyPinMSampleRateWaveform"));

    // Verify that before Prepare(), GetSampleRate returns UTL_VOID
    VERBOSE (DSP.DefineWaveform("MyNotPreparedWaveform", digPin_1_AP));
    VERBOSE (DSP.SetSampleRate("MyNotPreparedWaveform", 20e6));
    CHECK_EQUAL (UTL_VOID, DSP.GetSampleRate("MyNotPreparedWaveform", digPin_1_AP));
    VERBOSE (DSP.DeleteWaveform("MyNotPreparedWaveform")); // Clean up for next test

} //TEST(SamplingClocks)

#endif //TEST_SAMPLING_CLOCKS_SIMPLE


#ifdef TEST_SAMPLING_CLOCKS_COMPLEX
TEST(SamplingClocksComplex)
{
    PrintTestName();
    PinML allDigPins("allDig");
  
    // ------------------------------------------------------------------------------------------
    // Positive testing: Different sample rates on different boards are okay
    FloatM sampleRateFloatM;
    utl_IPinML iPins = UTL_GetInternalPinML(digPin_1_AP);
    utl_IPinMLIter ipItr;
    utl_IRWFloatMIter valueIter(sampleRateFloatM, ipItr);
    double siteWeight (0.0);
    for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
        *valueIter = 280e6 + siteWeight;
        siteWeight += 70e6;
    }
    VERBOSE (DSP.DefineWaveform("MyMultiSiteWaveform", digPin_1_AP));
    VERBOSE (DSP.SetPoints("MyMultiSiteWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyMultiSiteWaveform", sampleRateFloatM));
    VERBOSE (DSP.Select("MyMultiSiteWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare()); // no error expected
  
    VERBOSE_CHECK (checkEqual(digPin_1_AP, 1, DSP.GetDecimationRatio(digPin_1_AP)));
    VERBOSE_CHECK (checkClose(digPin_1_AP, FloatM1D(1, sampleRateFloatM), DSP.GetSampleRate("MyMultiSiteWaveform", digPin_1_AP), delta));
  
    VERBOSE (DSP.DeleteWaveform("MyMultiSiteWaveform")); // Clean up for next test
  
    // ------------------------------------------------------------------------------------------
    // Negative testing: Different sample rates on same board gives error
    VERBOSE (DSP.DefineWaveform("MyFirstWaveform", digPin_1_AP));
    VERBOSE (DSP.SetPoints("MyFirstWaveform", 1000));
    VERBOSE (DSP.DefineWaveform("MySecondWaveform", digPin_3_AP));
    VERBOSE (DSP.SetPoints("MySecondWaveform", 1000));
  
    VERBOSE (DSP.SetSampleRate("MyFirstWaveform", 280e6));
    VERBOSE (DSP.SetSampleRate("MySecondWaveform", 350e6));
    VERBOSE (DSP.Select("MyFirstWaveform", digPin_1_AP));
    VERBOSE (DSP.Select("MySecondWaveform", digPin_3_AP));
    NEGATIVE (DSP.Prepare());
  
    VERBOSE (DSP.SetSampleRate("MyFirstWaveform", 10e6));
    VERBOSE (DSP.SetSampleRate("MySecondWaveform", 4e6));
    VERBOSE (DSP.Select("MyFirstWaveform", digPin_1_AP));
    VERBOSE (DSP.Select("MySecondWaveform", digPin_3_AP));
    NEGATIVE (DSP.Prepare());
  
    // Clean up for next test
    VERBOSE (DSP.DeleteWaveform("MyFirstWaveform"));
    VERBOSE (DSP.DeleteWaveform("MySecondWaveform"));
  
    // ------------------------------------------------------------------------------------------
    // Verify SetDecimationRatio is no-op
    VERBOSE (DSP.DefineWaveform("MyDecimationWaveform", digPin_1_AP));
    VERBOSE (DSP.SetPoints("MyDecimationWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyDecimationWaveform", 40e6));
    VERBOSE (DSP.SetDecimationRatio("MyDecimationWaveform", 2));
    VERBOSE (DSP.Select("MyDecimationWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare()); // no error expected
    VERBOSE_CHECK (checkEqual(digPin_1_AP, 8, DSP.GetDecimationRatio(digPin_1_AP)));
    VERBOSE (DSP.DeleteWaveform("MyDecimationWaveform"));

} //TEST(SamplingClocksComplex)

TEST(SamplingClocksSequence)
{
    PrintTestName();
    PinML allDigPins("allDig");

    // ----------------------------------------------------------------------------
    // Sample Rate Negative Tests: Verify invalid sample rates give error upon Prepare()
    VERBOSE (DSP.DefineSequence("MySampleRateSequence", allDigPins));
    VERBOSE (DSP.DefineWaveform("MySampleRateWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MySampleRateWaveform", 1000));
    DSPSequenceSetupStruct settings("ArbWavelet1", "MySampleRateWaveform");
    VERBOSE (DSP.AddWavelet("MySampleRateSequence", settings));
    VERBOSE (DSP.SetSampleRate("MySampleRateSequence", (200e6/256)-1));
    VERBOSE (DSP.Select("MySampleRateSequence", allDigPins));
    NEGATIVE (DSP.Prepare());

    VERBOSE (DSP.SetSampleRate("MySampleRateSequence", 400e6+1));
    VERBOSE (DSP.Select("MySampleRateSequence", allDigPins));
    NEGATIVE (DSP.Prepare());

    // Clean up for next test
    VERBOSE (DSP.DeleteSequence("MySampleRateSequence"));
    VERBOSE (DSP.DeleteWaveform("MySampleRateWaveform"));

    // ----------------------------------------------------------------------------
    // Positive testing: valid combinations of samplerate / decimationratio
    VERBOSE (DSP.DefineSequence("MySequence", allDigPins));
    VERBOSE (DSP.DefineWaveform("MyWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyWaveform", 1000));
    DSPSequenceSetupStruct mySettings("ArbWavelet", "MyWaveform");
    VERBOSE (DSP.AddWavelet("MySequence", mySettings));
    double hwSampleRate(400e6);
    double userSampleRate(hwSampleRate);
    // check min
    VERBOSE (DSP.SetSampleRate("MySequence", (200e6/256)));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allDigPins, 256, DSP.GetDecimationRatio(allDigPins)));
    VERBOSE_CHECK (checkClose(allDigPins, (200e6/256), DSP.GetSampleRate("MySequence", allDigPins), delta));
    // check max
    for (int decRatio(1); decRatio <= 256; decRatio *= 2) {
        userSampleRate = hwSampleRate / decRatio;
        VERBOSE (DSP.SetSampleRate("MySequence", userSampleRate));
        VERBOSE (DSP.Select("MySequence", allDigPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkEqual(allDigPins, decRatio, DSP.GetDecimationRatio(allDigPins)));
        VERBOSE_CHECK (checkClose(allDigPins, userSampleRate, DSP.GetSampleRate("MySequence", allDigPins), delta));
    }
    // Clean up for next test
    VERBOSE (DSP.DeleteSequence("MySequence"));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));
}

#endif //TEST_SAMPLING_CLOCKS_COMPLEX


#ifdef TEST_RANGE
TEST(Range)
{
    PrintTestName();
    PinML allDigPins("allDig");

    // ----------------------------------------------------------------------------
    // PinM
    VERBOSE (DSP.DefineWaveform("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.SetPoints("MySinglePinWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MySinglePinWaveform", 300e6));

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 2.0));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 2.0, DSP.GetRange("MySinglePinWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 1.0));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 1.0, DSP.GetRange("MySinglePinWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1); // 0x1: gain 2x

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.2));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.2, DSP.GetRange("MySinglePinWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x

    // Negative: Any value above 2.0 gives error
    VERBOSE (DSP.SetRange("MySinglePinWaveform", 2.1));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    NEGATIVE (DSP.Prepare());

    // Non-deterministic range values
    VERBOSE (DSP.SetRange("MySinglePinWaveform", 1.9));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 2.0, DSP.GetRange("MySinglePinWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.9));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 1.0, DSP.GetRange("MySinglePinWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1); // 0x1: gain 2x

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.1));
    VERBOSE (DSP.Select("MySinglePinWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.2, DSP.GetRange("MySinglePinWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x

    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform")); // Clean up for next test

    // ----------------------------------------------------------------------------
    // PinML
    VERBOSE (DSP.DefineWaveform("MyWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyWaveform", 300e6));

    VERBOSE (DSP.SetRange("MyWaveform", 2.0));
    VERBOSE (DSP.Select("MyWaveform", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 2.0, DSP.GetRange("MyWaveform", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x

    VERBOSE (DSP.SetRange("MyWaveform", 1.0));
    VERBOSE (DSP.Select("MyWaveform", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 1.0, DSP.GetRange("MyWaveform", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1); // 0x1: gain 2x

    VERBOSE (DSP.SetRange("MyWaveform", 0.2));
    VERBOSE (DSP.Select("MyWaveform", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 0.2, DSP.GetRange("MyWaveform", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x

    // Negative: Any value above 2.0 gives error
    VERBOSE (DSP.SetRange("MyWaveform", 2.1));
    VERBOSE (DSP.Select("MyWaveform", allDigPins));
    NEGATIVE (DSP.Prepare());

    // Non-deterministic range values
    VERBOSE (DSP.SetRange("MyWaveform", 1.9));
    VERBOSE (DSP.Select("MyWaveform", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 2.0, DSP.GetRange("MyWaveform", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x

    VERBOSE (DSP.SetRange("MyWaveform", 0.9));
    VERBOSE (DSP.Select("MyWaveform", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 1.0, DSP.GetRange("MyWaveform", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1); // 0x1: gain 2x

    VERBOSE (DSP.SetRange("MyWaveform", 0.1));
    VERBOSE (DSP.Select("MyWaveform", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 0.2, DSP.GetRange("MyWaveform", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x

    VERBOSE (DSP.DeleteWaveform("MyWaveform")); // Clean up for next test

    // ----------------------------------------------------------------------------
    // Verify that without Prepare(), GetRange returns UTL_VOID
    // PinM
    VERBOSE (DSP.DefineWaveform("MyNotPreparedPinMWaveform", digPin_1_AP));
    VERBOSE (DSP.SetPoints("MyNotPreparedPinMWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyNotPreparedPinMWaveform", 300e6));
    VERBOSE (DSP.SetRange("MyNotPreparedPinMWaveform", 1.0));
    CHECK_EQUAL (UTL_VOID, DSP.GetRange("MyNotPreparedPinMWaveform", digPin_1_AP));
    VERBOSE (DSP.DeleteWaveform("MyNotPreparedPinMWaveform")); // Clean up for next test
    // PinML
    PinM digPin4_AP("dig4ap");
    VERBOSE (DSP.DefineWaveform("MyNotPreparedPinMLWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyNotPreparedPinMLWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyNotPreparedPinMLWaveform", 300e6));
    VERBOSE (DSP.SetRange("MyNotPreparedPinMLWaveform", 1.0));
    VERBOSE (DSP.Select("MyNotPreparedPinMLWaveform", digPin4_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin4_AP, 1.0, DSP.GetRange("MyNotPreparedPinMLWaveform", digPin4_AP), delta));
    CHECK_EQUAL (UTL_VOID, DSP.GetRange("MyNotPreparedPinMLWaveform", allDigPins)); // subset of pins were not prepared so all return UTL_VOID
    VERBOSE (DSP.DeleteWaveform("MyNotPreparedPinMLWaveform")); // Clean up for next test
    
    // ----------------------------------------------------------------------------
    // Verify that the default range is 2.0V
    // PinM
    VERBOSE (DSP.DefineWaveform("VerifyingDefaultRangeWaveform", digPin_1_AP));
    VERBOSE (DSP.SetPoints("VerifyingDefaultRangeWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("VerifyingDefaultRangeWaveform", 300e6));
    VERBOSE (DSP.SetRange("VerifyingDefaultRangeWaveform", 0.5));
    VERBOSE (DSP.Select("VerifyingDefaultRangeWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());

    VERBOSE (DSP.DefineWaveform("MyDefaultRangePinMWaveform", digPin_1_AP));
    VERBOSE (DSP.SetPoints("MyDefaultRangePinMWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyDefaultRangePinMWaveform", 300e6));
    VERBOSE (DSP.Select("MyDefaultRangePinMWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 2.0, DSP.GetRange("MyDefaultRangePinMWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x
    // Clean up for next test
    VERBOSE (DSP.DeleteWaveform("MyDefaultRangePinMWaveform"));
    VERBOSE (DSP.DeleteWaveform("VerifyingDefaultRangeWaveform"));

    // PinML
    VERBOSE (DSP.DefineWaveform("VerifyingDefaultRangePinMLWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("VerifyingDefaultRangePinMLWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("VerifyingDefaultRangePinMLWaveform", 300e6));
    VERBOSE (DSP.SetRange("VerifyingDefaultRangePinMLWaveform", 0.5));
    VERBOSE (DSP.Select("VerifyingDefaultRangePinMLWaveform", allDigPins));
    VERBOSE (DSP.Prepare());

    VERBOSE (DSP.DefineWaveform("MyDefaultRangePinMLWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyDefaultRangePinMLWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyDefaultRangePinMLWaveform", 300e6));
    VERBOSE (DSP.Select("MyDefaultRangePinMLWaveform", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 2.0, DSP.GetRange("MyDefaultRangePinMLWaveform", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x
    // Clean up for next test
    VERBOSE (DSP.DeleteWaveform("MyDefaultRangePinMLWaveform"));
    VERBOSE (DSP.DeleteWaveform("VerifyingDefaultRangePinMLWaveform"));

    // ----------------------------------------------------------------------------
    // Multiple channels, multiple waveforms
    std::vector<StringS> channelWaves = {"MyChannel1Waveform", "MyChannel2Waveform", "MyChannel3Waveform", "MyChannel4Waveform", "MyChannel5Waveform", "MyChannel6Waveform", "MyChannel7Waveform", "MyChannel8Waveform"};
    std::vector<PinML> channelPins = {digPin_1, digPin_2, digPin_3, digPin_4, digPin_5, digPin_6, digPin_7, digPin_8};
    for (int ii(0); ii < 8; ++ii) {
        VERBOSE (DSP.DefineWaveform(channelWaves[ii], channelPins[ii]));
        VERBOSE (DSP.SetPoints(channelWaves[ii], 1000));
        VERBOSE (DSP.SetSampleRate(channelWaves[ii], 300e6));
        VERBOSE (DSP.SetRange(channelWaves[ii], 0.5));
        VERBOSE (DSP.Select(channelWaves[ii], channelPins[ii]));
    }
    VERBOSE (DSP.Prepare());
    for (int ii(0); ii < 8; ++ii) {
        VERBOSE_CHECK (checkClose(channelPins[ii], 1.0, DSP.GetRange(channelWaves[ii], channelPins[ii]), delta));
        CHECK_REGISTER(channelPins[ii], DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1); // 0x1: gain 2x
    }

    // Set channel 1 to 0.2, verify the other 7 channels are still 1.0
    VERBOSE (DSP.SetRange("MyChannel1Waveform", 0.2));
    for (int ii(0); ii < 8; ++ii)
        VERBOSE (DSP.Select(channelWaves[ii], channelPins[ii]));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1, 0.2, DSP.GetRange("MyChannel1Waveform", digPin_1), delta));
    CHECK_REGISTER(digPin_1, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x
    for (int ii(1); ii < 8; ++ii) {
        VERBOSE_CHECK (checkClose(channelPins[ii], 1.0, DSP.GetRange(channelWaves[ii], channelPins[ii]), delta));
        CHECK_REGISTER(channelPins[ii], DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1); // 0x1: gain 2x
    }
    for (int ii(0); ii < 8; ++ii)
        VERBOSE (DSP.DeleteWaveform(channelWaves[ii])); // Clean up for next test

    // ----------------------------------------------------------------------------
    // Within one channel, last one wins
    VERBOSE (DSP.DefineWaveform("MyAPWaveform", digPin_1_AP));
    VERBOSE (DSP.SetPoints("MyAPWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyAPWaveform", 300e6));
    VERBOSE (DSP.SetRange("MyAPWaveform", 0.2));
    VERBOSE (DSP.Select("MyAPWaveform", digPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.2, DSP.GetRange("MyAPWaveform", digPin_1_AP), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x

    VERBOSE (DSP.DefineWaveform("MyANWaveform", digPin_1_AN));
    VERBOSE (DSP.SetPoints("MyANWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyANWaveform", 300e6));
    VERBOSE (DSP.SetRange("MyANWaveform", 1.0));
    VERBOSE (DSP.Select("MyANWaveform", digPin_1_AN));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AN, 1.0, DSP.GetRange("MyANWaveform", digPin_1_AN), delta));
    CHECK_REGISTER(digPin_1_AN, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1); // 0x1: gain 2x

    VERBOSE (DSP.DefineWaveform("MyBPWaveform", digPin_1_BP));
    VERBOSE (DSP.SetPoints("MyBPWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyBPWaveform", 300e6));
    VERBOSE (DSP.SetRange("MyBPWaveform", 2.0));
    VERBOSE (DSP.Select("MyBPWaveform", digPin_1_BP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_BP, 2.0, DSP.GetRange("MyBPWaveform", digPin_1_BP), delta));
    CHECK_REGISTER(digPin_1_BP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x

    VERBOSE (DSP.DefineWaveform("MyBNWaveform", digPin_1_BN));
    VERBOSE (DSP.SetPoints("MyBNWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyBNWaveform", 300e6));
    VERBOSE (DSP.SetRange("MyBNWaveform", 0.2));
    VERBOSE (DSP.Select("MyBNWaveform", digPin_1_BN));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_BN, 0.2, DSP.GetRange("MyBNWaveform", digPin_1_BN), delta));
    CHECK_REGISTER(digPin_1_BN, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x

    // Clean up for next test
    VERBOSE (DSP.DeleteWaveform("MyAPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyANWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBNWaveform"));

    // ----------------------------------------------------------------------------
    // Only one range per channel
    VERBOSE (DSP.DefineWaveform("MyAPWaveform", digPin_1_AP));
    VERBOSE (DSP.DefineWaveform("MyANWaveform", digPin_1_AN));
    VERBOSE (DSP.DefineWaveform("MyBPWaveform", digPin_1_BP));
    VERBOSE (DSP.DefineWaveform("MyBNWaveform", digPin_1_BN));
    VERBOSE (DSP.SetPoints("MyAPWaveform", 1000));
    VERBOSE (DSP.SetPoints("MyANWaveform", 1000));
    VERBOSE (DSP.SetPoints("MyBPWaveform", 1000));
    VERBOSE (DSP.SetPoints("MyBNWaveform", 1000));
    VERBOSE (DSP.SetSampleRate("MyAPWaveform", 300e6));
    VERBOSE (DSP.SetSampleRate("MyANWaveform", 300e6));
    VERBOSE (DSP.SetSampleRate("MyBPWaveform", 300e6));
    VERBOSE (DSP.SetSampleRate("MyBNWaveform", 300e6));
    VERBOSE (DSP.SetRange("MyAPWaveform", 0.5));
    VERBOSE (DSP.SetRange("MyANWaveform", 0.1));
    VERBOSE (DSP.SetRange("MyBPWaveform", 0.5));
    VERBOSE (DSP.SetRange("MyBNWaveform", 0.1));
    VERBOSE (DSP.Select("MyAPWaveform", digPin_1_AP));
    VERBOSE (DSP.Select("MyANWaveform", digPin_1_AN));
    VERBOSE (DSP.Select("MyBPWaveform", digPin_1_BP));
    VERBOSE (DSP.Select("MyBNWaveform", digPin_1_BN));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.2, DSP.GetRange("MyAPWaveform", digPin_1_AP), delta));
    VERBOSE_CHECK (checkClose(digPin_1_AN, 0.2, DSP.GetRange("MyANWaveform", digPin_1_AN), delta));
    VERBOSE_CHECK (checkClose(digPin_1_BP, 0.2, DSP.GetRange("MyBPWaveform", digPin_1_BP), delta));
    VERBOSE_CHECK (checkClose(digPin_1_BN, 0.2, DSP.GetRange("MyBNWaveform", digPin_1_BN), delta));
    CHECK_REGISTER(digPin_1_AP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x
    CHECK_REGISTER(digPin_1_AN, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x
    CHECK_REGISTER(digPin_1_BP, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x
    CHECK_REGISTER(digPin_1_BN, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x

    // Clean up for next test
    VERBOSE (DSP.DeleteWaveform("MyAPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyANWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBNWaveform"));
} //TEST(Range)

TEST(RangeSequence)
{
    PrintTestName();
    PinML allDigPins("allDig");

    // ----------------------------------------------------------------------------
    VERBOSE (DSP.DefineSequence("MySequence", allDigPins));
    VERBOSE (DSP.SetSampleRate("MySequence", 300e6));
    VERBOSE (DSP.DefineWaveform("MyWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyWaveform", 1000));
    DSPSequenceSetupStruct settings("ArbWavelet", "MyWaveform");
    VERBOSE (DSP.AddWavelet("MySequence", settings));

    VERBOSE (DSP.SetRange("MySequence", 2.0));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 2.0, DSP.GetRange("MySequence", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x

    VERBOSE (DSP.SetRange("MySequence", 1.0));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 1.0, DSP.GetRange("MySequence", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1); // 0x1: gain 2x

    VERBOSE (DSP.SetRange("MySequence", 0.2));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 0.2, DSP.GetRange("MySequence", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x

    // Negative: Any value above 2.0 gives error
    VERBOSE (DSP.SetRange("MySequence", 2.1));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    NEGATIVE (DSP.Prepare());

    VERBOSE (DSP.SetRange("MySequence", -2.1));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    NEGATIVE (DSP.Prepare());

    // Non-deterministic range values
    VERBOSE (DSP.SetRange("MySequence", 1.9));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 2.0, DSP.GetRange("MySequence", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x

    VERBOSE (DSP.SetRange("MySequence", 0.9));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 1.0, DSP.GetRange("MySequence", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1); // 0x1: gain 2x

    VERBOSE (DSP.SetRange("MySequence", 0.1));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 0.2, DSP.GetRange("MySequence", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3); // 0x3: gain 10x

    // Clean up for next test
    VERBOSE (DSP.DeleteSequence("MySequence"));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));

    // ----------------------------------------------------------------------------
    // Verify that without Prepare(), GetRange returns UTL_VOID
    PinM digPin4_AP("dig4ap");
    VERBOSE (DSP.DefineSequence("MySequence", allDigPins));
    VERBOSE (DSP.SetSampleRate("MySequence", 300e6));
    VERBOSE (DSP.SetRange("MySequence", 1.0));
    VERBOSE (DSP.DefineWaveform("MyNotPreparedPinMLWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyNotPreparedPinMLWaveform", 1000));
    DSPSequenceSetupStruct mySettings("ArbWavelet", "MyNotPreparedPinMLWaveform");
    VERBOSE (DSP.AddWavelet("MySequence", mySettings));
    VERBOSE (DSP.Select("MySequence", digPin4_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(digPin4_AP, 1.0, DSP.GetRange("MySequence", digPin4_AP), delta));
    CHECK_EQUAL (UTL_VOID, DSP.GetRange("MySequence", allDigPins)); // subset of pins were not prepared so all return UTL_VOID
    VERBOSE (DSP.DeleteSequence("MySequence"));
    VERBOSE (DSP.DeleteWaveform("MyNotPreparedPinMLWaveform")); // Clean up for next test
    
    // ----------------------------------------------------------------------------
    // Verify that the default range is 2.0V
    VERBOSE (DSP.DefineSequence("MySequence", allDigPins));
    VERBOSE (DSP.SetSampleRate("MySequence", 300e6));
    VERBOSE (DSP.SetRange("MySequence", 0.5));
    VERBOSE (DSP.DefineWaveform("VerifyingDefaultRangePinMLWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("VerifyingDefaultRangePinMLWaveform", 1000));
    DSPSequenceSetupStruct mySettings1("ArbWavelet", "VerifyingDefaultRangePinMLWaveform");
    VERBOSE (DSP.AddWavelet("MySequence", mySettings1));
    VERBOSE (DSP.Select("MySequence", allDigPins));
    VERBOSE (DSP.Prepare());

    VERBOSE (DSP.DefineSequence("MyDefaultRangePinMLSequence", allDigPins));
    VERBOSE (DSP.SetSampleRate("MyDefaultRangePinMLSequence", 300e6));
    VERBOSE (DSP.DefineWaveform("MyDefaultRangePinMLWaveform", allDigPins));
    VERBOSE (DSP.SetPoints("MyDefaultRangePinMLWaveform", 1000));
    DSPSequenceSetupStruct mySettings2("ArbWavelet", "MyDefaultRangePinMLWaveform");
    VERBOSE (DSP.AddWavelet("MyDefaultRangePinMLSequence", mySettings2));
    VERBOSE (DSP.Select("MyDefaultRangePinMLSequence", allDigPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allDigPins, 2.0, DSP.GetRange("MyDefaultRangePinMLSequence", allDigPins), delta));
    CHECK_REGISTER(allDigPins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0); // 0x0: gain 1x
    // Clean up for next test
    VERBOSE (DSP.DeleteSequence("MySequence"));
    VERBOSE (DSP.DeleteSequence("MyDefaultRangePinMLSequence"));
    VERBOSE (DSP.DeleteWaveform("MyDefaultRangePinMLWaveform"));
    VERBOSE (DSP.DeleteWaveform("VerifyingDefaultRangePinMLWaveform"));
    VERBOSE (DSP.Initialize(allDigPins)); // unprepare all pins
}

#endif // TEST_RANGE


#ifdef TEST_OFFSET

TEST(OffsetMode_Basic)
{
    PrintTestName();

    // PinM
    // Test Vcm mode for GND
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_1_AP)));
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    BREAKPOINT("SetOffsetMode(digPin_1_AP, DSP_OFFSET_GROUND)", 1);

    // Test Vcm mode for INTERNAL
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_INTERNAL));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(digPin_1_AP)));
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 1);
    BREAKPOINT("SetOffsetMode(digPin_1_AP, DSP_OFFSET_INTERNAL)", 1);

    // Test Vcm mode for DUT
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_DUT));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_OFFSET_DUT, DSP.GetOffsetMode(digPin_1_AP)));
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 2);
    BREAKPOINT("SetOffsetMode(digPin_1_AP, DSP_OFFSET_DUT)", 1);

    // Reset the Vcm mode to GND
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_1_AP)));
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    BREAKPOINT("SetOffsetMode(digPin_1_AP, DSP_OFFSET_GROUND) - 2", 1);

    // PinML
    // Test Vcm mode for GND
    VERBOSE (DSP.SetOffsetMode(digPin_1_A, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(digPin_1_A, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_1_A)));
    CHECK_REGISTER(digPin_1_A, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    BREAKPOINT("SetOffsetMode(digPin_1_A, DSP_OFFSET_GROUND)", 1);

    // Test Vcm mode for INTERNAL
    VERBOSE (DSP.SetOffsetMode(digPin_1_A, DSP_OFFSET_INTERNAL));
    VERBOSE_CHECK (checkEqual(digPin_1_A, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(digPin_1_A)));
    CHECK_REGISTER(digPin_1_A, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 1);
    BREAKPOINT("SetOffsetMode(digPin_1_A, DSP_OFFSET_INTERNAL)", 1);

    // Test Vcm mode for DUT
    VERBOSE (DSP.SetOffsetMode(digPin_1_A, DSP_OFFSET_DUT));
    VERBOSE_CHECK (checkEqual(digPin_1_A, DSP_OFFSET_DUT, DSP.GetOffsetMode(digPin_1_A)));
    CHECK_REGISTER(digPin_1_A, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 2);
    BREAKPOINT("SetOffsetMode(digPin_1_A, DSP_OFFSET_DUT)", 1);

    // Reset the Vcm mode to GND
    VERBOSE (DSP.SetOffsetMode(digPin_1_A, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(digPin_1_A, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_1_A)));
    CHECK_REGISTER(digPin_1_A, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    BREAKPOINT("SetOffsetMode(digPin_1_A, DSP_OFFSET_GROUND) - 2", 1);

} // TEST(OffsetMode_Basic)

TEST(OffsetMode)
{
    PrintTestName();
    PinML allPins("allDspPins");

    struct Test_OffsetMode_Pins {
        int TestNumber;                   // Arbitrary unique number for test datalog
        const char* TestDescription;      // Description of test
        const char* TestPinNames;         // AdapterBoard pin names for the test setup
        const char* ValidateTestPinNames; // AdapterBoard pin names for the test setup validation
        const char* ValidateNCPinNames;   // AdapterBoard pin names for no-change in the test setup validation
    };
    std::vector<Test_OffsetMode_Pins> const test_values {
        {  1, "Single Channel, Single Resource (AP)",               "dig1ap",                       "dig1",                "allDig-dig1"                },
        {  2, "Single Channel, Single Resource (AN)",               "dig1an",                       "dig1",                "allDig-dig1"                },
        {  3, "Single Channel, Single Resource (BP)",               "dig1bp",                       "dig1",                "allDig-dig1"                },
        {  4, "Single Channel, Single Resource (BN)",               "dig1bn",                       "dig1",                "allDig-dig1"                },
        {  5, "Single Channel, Multiple Resource (AP+AN)",          "dig1ap+dig1an",                "dig1",                "allDig-dig1"                },
        {  6, "Single Channel, Multiple Resource (BP+BN)",          "dig1bp+dig1bn",                "dig1",                "allDig-dig1"                },
        {  7, "Single Channel, Multiple Resource (AP+BP)",          "dig1ap+dig1bp",                "dig1",                "allDig-dig1"                },
        {  8, "Single Channel, Multiple Resource (AP+AN+BP+BN)",    "dig1ap+dig1an+dig1bp+dig1bn",  "dig1",                "allDig-dig1"                },
        { 10, "Multiple Channel (1,2), Single Resource (AP+AN)",    "dig1ap+dig2ap",                "dig1+dig2",           "allDig-dig1-dig2"           },
        { 11, "Multiple Channel (1,2), Single Resource (BP+BN)",    "dig1bp+dig2bn",                "dig2+dig1",           "allDig-dig1-dig2"           },
        { 12, "Multiple Channel (1,2), Multiple Resource (BP+BN)",  "dig1ap+dig1an+dig2ap+dig2an",  "dig1+dig2",           "allDig-dig1-dig2"           },
        { 13, "Multiple Segment Channels (1,3,5,7)",                "dig1ap+dig3ap+dig5ap+dig7ap",  "dig1+dig3+dig5+dig7", "allDig-dig1-dig3-dig5-dig7" },
        { 14, "Multiple Segment Channels (2,4,6,8)",                "dig2bn+dig4bn+dig6bn+dig8bn",  "dig2+dig4+dig6+dig8", "allDig-dig2-dig4-dig6-dig8" }
    };

    struct Test_OffsetModes {
        DSP_OFFSET_MODE preSetupMode;
        DSP_OFFSET_MODE testSetupMode;
    };
    std::vector<Test_OffsetModes> const test_mode_values {
        { DSP_OFFSET_GROUND,   DSP_OFFSET_DUT      },
        { DSP_OFFSET_GROUND,   DSP_OFFSET_INTERNAL },
        { DSP_OFFSET_INTERNAL, DSP_OFFSET_GROUND   },
        { DSP_OFFSET_INTERNAL, DSP_OFFSET_DUT      },
        { DSP_OFFSET_DUT,      DSP_OFFSET_GROUND   },
        { DSP_OFFSET_DUT,      DSP_OFFSET_INTERNAL }
    };

    for (auto itr1(test_values.begin()), itr1End(test_values.end()); itr1 != itr1End; ++itr1) {
        Test_OffsetMode_Pins const &tompItem(*itr1);
        PinML TestPins(tompItem.TestPinNames);
        PinML ValidateTestPins(tompItem.ValidateTestPinNames);
        PinML ValidateNCPins(tompItem.ValidateNCPinNames);

        if (verboseLevel() >= 3) std::cout << "    Test #" << tompItem.TestNumber << " - Description: " << tompItem.TestDescription << ", TestPins: " << TestPins << ", ValidateTestPins: " << ValidateTestPins << ", ValidateNCPins: " << ValidateNCPins << std::endl;

        for (auto itr2(test_mode_values.begin()), itr2End(test_mode_values.end()); itr2 != itr2End; ++itr2) {
            Test_OffsetModes const &tomItem(*itr2);
            const DSPOffsetModeS preSetupMode(tomItem.preSetupMode);
            const DSPOffsetModeS testSetupMode(tomItem.testSetupMode);
            uint32_t expectedPreSetup = (preSetupMode  == DSP_OFFSET_GROUND) ? 0 : ((preSetupMode  == DSP_OFFSET_INTERNAL) ? 1 : ((preSetupMode  == DSP_OFFSET_DUT) ? 2 : 0xF));
            uint32_t expectedTestPins = (testSetupMode == DSP_OFFSET_GROUND) ? 0 : ((testSetupMode == DSP_OFFSET_INTERNAL) ? 1 : ((testSetupMode == DSP_OFFSET_DUT) ? 2 : 0xF));

            if (verboseLevel() >= 3) std::cout << "        SubTest - TestSetupMode: " << testSetupMode << ", PreSetupMode: " << preSetupMode << std::endl;

            VERBOSE (DSP.SetOffsetMode(allPins, preSetupMode));
            VERBOSE_CHECK (checkEqual(allPins, preSetupMode, DSP.GetOffsetMode(allPins)));
            CHECK_REGISTER(allPins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, expectedPreSetup);
            BREAKPOINT("SetOffsetMode(allPins, preSetupMode)", 1);

            VERBOSE (DSP.SetOffsetMode(TestPins, testSetupMode));
            VERBOSE_CHECK (checkEqual(ValidateTestPins, testSetupMode, DSP.GetOffsetMode(ValidateTestPins)));
            VERBOSE_CHECK (checkEqual(ValidateNCPins,   preSetupMode,  DSP.GetOffsetMode(ValidateNCPins)));
            CHECK_REGISTER(ValidateTestPins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, expectedTestPins);
            CHECK_REGISTER(ValidateNCPins,   VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, expectedPreSetup);
            BREAKPOINT("SetOffsetMode(TestPins, testSetupMode)", 1);
        } // for (itr2)
    } // for (itr1)

} // TEST(OffsetMode)

TEST(OffsetMode_Misc)
{
    PrintTestName();

    // PinM
    // Special case #1: Use MATRIX API to have VCM_ALT connected to VCM1/2,
    //                  followed by calling DSP.SetOffsetMode() which disconnects the VCM_ALT path
    //                  Validate switch to Vcm DSP mode from the Vcm ALT mode by disconnecting VCM_ALT path
    MATRIX.Connect(digPin_1_VCMALT, digPin_1_VCM1, false);
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x08);
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_1_AP)));
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x00);

    MATRIX.Connect(digPin_1_VCMALT, digPin_1_VCM2, false);
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x28);
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_INTERNAL));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(digPin_1_AP)));
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x21);

    // Special case #2: Use MATRIX API to have VCM_ALT connected to VCM2,
    //                  followed by switching the VCM_ALT path from VCM2 to VCM1,
    //                  followed by calling DSP.SetOffsetMode() which disconnects the VCM_ALT path
    //                  Test to ensure it's still leaves VCM1 as last active VCM path
    MATRIX.Connect(digPin_1_VCMALT, digPin_1_VCM2, false);
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x28);
    MATRIX.Connect(digPin_1_VCM1);
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x08);
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_1_AP)));
    CHECK_REGISTER(digPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x00);

    // PinML
    MATRIX.Connect(digPin_12_VCMALT, digPin_12_VCM1, false);
    CHECK_REGISTER(digPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x08);
    VERBOSE (DSP.SetOffsetMode(digPin_12_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(digPin_12_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_12_AP)));
    CHECK_REGISTER(digPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x00);

    MATRIX.Connect(digPin_12_VCMALT, digPin_12_VCM2, false);
    CHECK_REGISTER(digPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x28);
    VERBOSE (DSP.SetOffsetMode(digPin_12_AP, DSP_OFFSET_INTERNAL));
    VERBOSE_CHECK (checkEqual(digPin_12_AP, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(digPin_12_AP)));
    CHECK_REGISTER(digPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x21);

    // Special case #2: Use MATRIX API to have VCM_ALT connected to VCM2,
    //                  followed by switching the VCM_ALT path from VCM2 to VCM1,
    //                  followed by calling DSP.SetOffsetMode() which disconnects the VCM_ALT path
    //                  Test to ensure it's still leaves VCM1 as last active VCM path
    MATRIX.Connect(digPin_12_VCMALT, digPin_12_VCM2, false);
    CHECK_REGISTER(digPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x28);
    MATRIX.Connect(digPin_12_VCM1);
    CHECK_REGISTER(digPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x08);
    VERBOSE (DSP.SetOffsetMode(digPin_12_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(digPin_12_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(digPin_12_AP)));
    CHECK_REGISTER(digPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x00);

} // TEST(OffsetMode_Misc)

TEST(CommonModeOffset_Negative)
{
    PrintTestName();
    PinML digPin1A2B("dig1ap+dig1an+dig2bp+dig2bn");
    PinML dig78("dig7+dig8");

    // PinM
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_INTERNAL));
    NEGATIVE (DSP.SetCommonModeOffset(digPin_1_AP, -1.3));     // Test Vcm<Min limit (-1.2 V), RDUT=HiZ
    NEGATIVE (DSP.SetCommonModeOffset(digPin_1_AP, +3.4));     // Test Vcm>Max limit (+3.3 V), RDUT=HiZ
    VERBOSE (DSP.SetOffsetMode(digPin_7_AP, DSP_OFFSET_INTERNAL));
    NEGATIVE (DSP.SetCommonModeOffset(digPin_7_AP, -1.1));     // Test Vcm<PinType Min limit (-1.0 V), RDUT=HiZ
    NEGATIVE (DSP.SetCommonModeOffset(digPin_7_AP, +3.1));     // Test Vcm>PinType Max limit (+3.0 V), RDUT=HiZ

    // PinML
    VERBOSE (DSP.SetOffsetMode(digPin1A2B, DSP_OFFSET_INTERNAL));
    NEGATIVE (DSP.SetCommonModeOffset(digPin1A2B, -1.5));      // Test Vcm=Min limit (-1.2 V), RDUT=HiZ
    NEGATIVE (DSP.SetCommonModeOffset(digPin1A2B, +4.0));      // Test Vcm=Max limit (+3.3 V), RDUT=HiZ
    VERBOSE (DSP.SetOffsetMode(dig78, DSP_OFFSET_INTERNAL));
    NEGATIVE (DSP.SetCommonModeOffset(dig78, -1.2));           // Test Vcm<PinType Min limit (-1.0 V), RDUT=HiZ
    NEGATIVE (DSP.SetCommonModeOffset(dig78, +3.3));           // Test Vcm>PinType Max limit (+3.0 V), RDUT=HiZ
} // TEST(CommonModeOffset_Negative)

TEST(CommonModeOffset_Basic)
{
    PrintTestName();
    PinML digPin1A2B("dig1ap+dig1an+dig2bp+dig2bn");

    // PinM
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_INTERNAL));

    VERBOSE (DSP.SetDUTImpedance(digPin_1_AP, DBL_MAX)); // Setting DUT impedance to HiZ
    {
        double VcmMultiplier = 1.0;                        // For RDUT=HiZ Ohm, VcmMultiplier = 1 (not dependant on DUT Impedance)
        CHECK_CLOSE(1.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, 0.0));    // Test Vcm=Nominal (0.0 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin_1_AP, 0.0), RDUT=HiZ", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, -1.2));    // Test Vcm=Min limit (-1.2 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(digPin_1_AP, -1.2, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.200*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin_1_AP, -1.2), RDUT=HiZ", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, +3.3));    // Test Vcm=Max limit (+3.3 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(digPin_1_AP, +3.3, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.300*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin_1_AP, +3.3), RDUT=HiZ", 1);
    }

    VERBOSE (DSP.SetDUTImpedance(digPin_1_AP, 50.0)); // Setting DUT impedance to 50 Ohm
    {
        double VcmMultiplier = 1.0;                        // For RDUT=50 Ohm, VcmMultiplier = 1 (not dependant on DUT Impedance)
        CHECK_CLOSE(1.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, 0.0));    // Test Vcm=Nominal (0.0 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin_1_AP, 0.0), RDUT=50 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, -1.2));    // Test Vcm=Min limit (-1.2 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(digPin_1_AP, -1.2, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.200*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin_1_AP, -1.2), RDUT=50 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, +3.3));    // Test Vcm=Max limit (+3.3 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(digPin_1_AP, +3.3, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.300*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin_1_AP, +3.3), RDUT=50 Ohm", 1);
    }

    VERBOSE (DSP.SetDUTImpedance(digPin_1_AP, 100.0)); // Setting DUT impedance to 100 Ohm
    {
        double VcmMultiplier = 1.0;                        // For RDUT=100 Ohm, VcmMultiplier = 1 (not dependant on DUT Impedance)
        CHECK_CLOSE(1.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, 0.0));    // Test Vcm=Nominal (0.0 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin_1_AP, 0.0), RDUT=100 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, -1.2));    // Test Vcm=Min limit (-1.2 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(digPin_1_AP, -1.2, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.200*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin_1_AP, -1.2), RDUT=100 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, +3.3));    // Test Vcm=Max limit (+3.3 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(digPin_1_AP, +3.3, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.300*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin_1_AP, +3.3), RDUT=100 Ohm", 1);
    }

    // PinML
    VERBOSE (DSP.SetOffsetMode(digPin1A2B, DSP_OFFSET_DUT)); // Selection of OffsetMode has no impact to SetCommonModeOffset value

    VERBOSE (DSP.SetDUTImpedance(digPin1A2B, DBL_MAX)); // Setting DUT impedance to HiZ Ohm
    {
        double VcmMultiplier = 1.0;                        // For RDUT=HiZ Ohm, VcmMultiplier = 1 (not dependant on DUT Impedance)
        CHECK_CLOSE(1.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(digPin1A2B, 0.0));     // Test Vcm=Nominal (0.0 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(digPin1A2B, 0.0, DSP.GetCommonModeOffset(digPin1A2B), 150e-6));
        CHECK_REGISTER(digPin1A2B, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin1A2B, 0.0), RDUT=HiZ", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin1A2B, -1.2));    // Test Vcm=Min limit (-1.2 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(digPin1A2B, -1.2, DSP.GetCommonModeOffset(digPin1A2B), 150e-6));
        CHECK_REGISTER(digPin1A2B, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.200*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin1A2B, -1.2), RDUT=HiZ", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin1A2B, +3.3));    // Test Vcm=Max limit (+3.3 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(digPin1A2B, +3.3, DSP.GetCommonModeOffset(digPin1A2B), 150e-6));
        CHECK_REGISTER(digPin1A2B, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.300*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin1A2B, +3.3), RDUT=HiZ", 1);
    }

    VERBOSE (DSP.SetDUTImpedance(digPin1A2B, 50.0)); // Setting DUT impedance to double user Vcm offset user value due to 50 Ohm driver impedance
    {
        double VcmMultiplier = 1.0;                        // For RDUT=50 Ohm, VcmMultiplier = 1 (not dependant on DUT Impedance)
        CHECK_CLOSE(1.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(digPin1A2B, 0.0));     // Test Vcm=Nominal (0.0 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(digPin1A2B, 0.0, DSP.GetCommonModeOffset(digPin1A2B), 150e-6));
        CHECK_REGISTER(digPin1A2B, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin1A2B, 0.0), RDUT=50 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin1A2B, -1.2));    // Test Vcm=Min limit (-1.2 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(digPin1A2B, -1.2, DSP.GetCommonModeOffset(digPin1A2B), 150e-6));
        CHECK_REGISTER(digPin1A2B, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.200*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin1A2B, -1.2), RDUT=50 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin1A2B, +3.3));    // Test Vcm=Max limit (+3.3 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(digPin1A2B, +3.3, DSP.GetCommonModeOffset(digPin1A2B), 150e-6));
        CHECK_REGISTER(digPin1A2B, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.300*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin1A2B, +3.3), RDUT=50 Ohm", 1);
    }

    VERBOSE (DSP.SetDUTImpedance(digPin1A2B, 100.0)); // Setting DUT impedance to double user Vcm offset user value due to 100 Ohm driver impedance
    {
        double VcmMultiplier = 1.0;                        // For RDUT=100 Ohm, VcmMultiplier = 1 (not dependant on DUT Impedance)
        CHECK_CLOSE(1.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(digPin1A2B, 0.0));     // Test Vcm=Nominal (0.0 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(digPin1A2B, 0.0, DSP.GetCommonModeOffset(digPin1A2B), 150e-6));
        CHECK_REGISTER(digPin1A2B, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin1A2B, 0.0), RDUT=100 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin1A2B, -1.2));    // Test Vcm=Min limit (-1.2 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(digPin1A2B, -1.2, DSP.GetCommonModeOffset(digPin1A2B), 150e-6));
        CHECK_REGISTER(digPin1A2B, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.200*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin1A2B, -1.2), RDUT=100 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(digPin1A2B, +3.3));    // Test Vcm=Max limit (+3.3 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(digPin1A2B, +3.3, DSP.GetCommonModeOffset(digPin1A2B), 150e-6));
        CHECK_REGISTER(digPin1A2B, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.300*VcmMultiplier, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(digPin1A2B, +3.3), RDUT=100 Ohm", 1);
    }

} // TEST(CommonModeOffset_Basic)

TEST(CommonModeOffset)
{
    PrintTestName();
    PinML digPin1APN2BPN("dig1ap+dig1an+dig2bp+dig2bn");
    PinML digPinMixed("dig1an+dig2bp+dig2bn+dig1ap");

    {
        PinML Pins = digPin1APN2BPN;
        VERBOSE (DSP.SetOffsetMode(Pins, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(Pins, DBL_MAX)); // Setting DUT impedance to HiZ Ohm driver impedance
        FloatM1D PinsVcmOffset = ComputePerPinPerSiteValue(Pins, DIG_VCM_DAC_REF1_VAL_LSB*20, DIG_VCM_DAC_REF1_VAL_LSB*2, 0.0, 3.0);
        VERBOSE (DSP.SetCommonModeOffset(Pins, PinsVcmOffset));
        FloatM1D ExpectedVcmOffset = ComputeExpectedVcmOffset(Pins, PinsVcmOffset);
        VERBOSE_CHECK (checkClose(Pins, ExpectedVcmOffset, DSP.GetCommonModeOffset(Pins), 150e-6));
    }

    {
        PinML Pins = digPinMixed;
        VERBOSE (DSP.SetOffsetMode(Pins, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(Pins, DBL_MAX)); // Setting DUT impedance to HiZ Ohm driver impedance
        FloatM1D PinsVcmOffset = ComputePerPinPerSiteValue(Pins, DIG_VCM_DAC_REF1_VAL_LSB*8, DIG_VCM_DAC_REF1_VAL_LSB*10, 1.0, 2.0);
        VERBOSE (DSP.SetCommonModeOffset(Pins, PinsVcmOffset));
        FloatM1D ExpectedVcmOffset = ComputeExpectedVcmOffset(Pins, PinsVcmOffset);
        VERBOSE_CHECK (checkClose(Pins, ExpectedVcmOffset, DSP.GetCommonModeOffset(Pins), 150e-6));
    }
} // TEST(CommonModeOffset)

#endif // of #ifdef TEST_OFFSET

#ifdef TEST_TRIGGERS
TEST(Triggers)
{
    PrintTestName();
    PinML allPins("allDspPins");
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    StringS mySyncRef1("mySyncRef1");
    StringS mySyncRef2("mySyncRef2");
  
    using namespace LTXC::PHX_PRISM::SEG1::CPIN; // for EVMAP register
  
    // ------------------------------------------------------------------------------------------
    // Simple START Trigger - PinM
    {
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_START)));
        IntM1D mySyncLine(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef1", digPin_1_AP, mySyncLine));
        VERBOSE (regWrite(digPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x4)); // specify ch1 start
        CHECK_REGISTER(digPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine);
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
  
        VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_START)));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0);
      
        VERBOSE(DSP.ConnectTrigger(digPin_2_AP, DSP_TRIGGER_START, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, CONNECT_ON, DSP.GetTriggerConnectState (digPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, mySyncRef1, DSP.GetTriggerSyncRef (digPin_2_AP, DSP_TRIGGER_START)));
        IntM1D mySyncLine2(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef1", digPin_2_AP, mySyncLine2));
        VERBOSE (regWrite(digPin_2_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x6)); // specify ch2 start
        CHECK_REGISTER(digPin_2_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
        CHECK_REGISTER(digPin_2_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
  
        VERBOSE(DSP.DisconnectTrigger(digPin_2_AP, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, stringVoidValue, DSP.GetTriggerSyncRef (digPin_2_AP, DSP_TRIGGER_START)));
        CHECK_REGISTER(digPin_2_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0);
    }
    // Simple NEXT Trigger - PinM
    {
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_NEXT)));
        IntM1D mySyncLine(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef1", digPin_1_AP, mySyncLine));
        VERBOSE (regWrite(digPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x5)); // specify ch1 next
        CHECK_REGISTER(digPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine);
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x1);
  
        VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x0);
      
        VERBOSE(DSP.ConnectTrigger(digPin_2_AP, DSP_TRIGGER_NEXT, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, CONNECT_ON, DSP.GetTriggerConnectState (digPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, mySyncRef1, DSP.GetTriggerSyncRef (digPin_2_AP, DSP_TRIGGER_NEXT)));
        IntM1D mySyncLine2(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef1", digPin_2_AP, mySyncLine2));
        VERBOSE (regWrite(digPin_2_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x7)); // specify ch2 next
        CHECK_REGISTER(digPin_2_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
        CHECK_REGISTER(digPin_2_AP, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x1);
  
        VERBOSE(DSP.DisconnectTrigger(digPin_2_AP, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_2_AP, stringVoidValue, DSP.GetTriggerSyncRef (digPin_2_AP, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(digPin_2_AP, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x0);
    }
  
    // ------------------------------------------------------------------------------------------
    // Simple START Trigger - PinML
    {
        PinML ch1Pins("dig1ap+dig3an+dig5bp+dig7bn");
        PinML ch2Pins("dig2ap+dig4an+dig6bp+dig8bn");
  
        // channel 1 pins
        VERBOSE(DSP.ConnectTrigger(ch1Pins, DSP_TRIGGER_START, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(ch1Pins, CONNECT_ON, DSP.GetTriggerConnectState (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, mySyncRef1, DSP.GetTriggerSyncRef (ch1Pins, DSP_TRIGGER_START)));
        IntM1D mySyncLine1(ch1Pins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef1", ch1Pins, mySyncLine1));
        VERBOSE (regWrite(ch1Pins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x4)); // specify ch1 start
        CHECK_REGISTER(ch1Pins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);
        CHECK_REGISTER(ch1Pins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
  
        VERBOSE(DSP.DisconnectTrigger(ch1Pins, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(ch1Pins, CONNECT_OFF, DSP.GetTriggerConnectState (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, stringVoidValue, DSP.GetTriggerSyncRef (ch1Pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(ch1Pins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0);
  
        // channel 2 pins
        VERBOSE(DSP.ConnectTrigger(ch2Pins, DSP_TRIGGER_START, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(ch2Pins, CONNECT_ON, DSP.GetTriggerConnectState (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, mySyncRef1, DSP.GetTriggerSyncRef (ch2Pins, DSP_TRIGGER_START)));
        IntM1D mySyncLine2(ch2Pins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef1", ch2Pins, mySyncLine2));
        VERBOSE (regWrite(ch2Pins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x6)); // specify ch2 start
        CHECK_REGISTER(ch2Pins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
        CHECK_REGISTER(ch2Pins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
  
        VERBOSE(DSP.DisconnectTrigger(ch2Pins, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(ch2Pins, CONNECT_OFF, DSP.GetTriggerConnectState (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, stringVoidValue, DSP.GetTriggerSyncRef (ch2Pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(ch2Pins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0);
    }
    // Simple NEXT Trigger - PinML
    {
        PinML ch1Pins("dig1ap+dig3an+dig5bp+dig7bn");
        PinML ch2Pins("dig2ap+dig4an+dig6bp+dig8bn");
  
        // channel 1 pins
        VERBOSE(DSP.ConnectTrigger(ch1Pins, DSP_TRIGGER_NEXT, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(ch1Pins, CONNECT_ON, DSP.GetTriggerConnectState (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, mySyncRef1, DSP.GetTriggerSyncRef (ch1Pins, DSP_TRIGGER_NEXT)));
        IntM1D mySyncLine1(ch1Pins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef1", ch1Pins, mySyncLine1));
        VERBOSE (regWrite(ch1Pins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x5)); // specify ch1 next
        CHECK_REGISTER(ch1Pins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);
        CHECK_REGISTER(ch1Pins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x1);
  
        VERBOSE(DSP.DisconnectTrigger(ch1Pins, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(ch1Pins, CONNECT_OFF, DSP.GetTriggerConnectState (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, stringVoidValue, DSP.GetTriggerSyncRef (ch1Pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(ch1Pins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x0);
  
        // channel 2 pins
        VERBOSE(DSP.ConnectTrigger(ch2Pins, DSP_TRIGGER_NEXT, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(ch2Pins, CONNECT_ON, DSP.GetTriggerConnectState (ch2Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch2Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch2Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch2Pins, mySyncRef1, DSP.GetTriggerSyncRef (ch2Pins, DSP_TRIGGER_NEXT)));
        IntM1D mySyncLine2(ch2Pins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef1", ch2Pins, mySyncLine2));
        VERBOSE (regWrite(ch2Pins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x7)); // specify ch2 next
        CHECK_REGISTER(ch2Pins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
        CHECK_REGISTER(ch2Pins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x1);
  
        VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(ch2Pins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x0);
    }
  
    // ------------------------------------------------------------------------------------------
    // Connect both START and NEXT - PinM
    {
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START, "mySyncRef1", DSP_TRIGGER_RISING));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT, "mySyncRef2", DSP_TRIGGER_RISING));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x1);
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, mySyncRef2, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_NEXT)));
  
        // EVMAP: last one wins on sim, but acts as hydrant on HW
        IntM1D mySyncLine2(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef2", digPin_1_AP, mySyncLine2));
        VERBOSE (regWrite(digPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x5));
        CHECK_REGISTER(digPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2); // syncline for next
  
        VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_START));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0);
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x0);
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_NEXT)));
  
        // Verify other order (disconnect NEXT, then START) still works as expected
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START, "mySyncRef1", DSP_TRIGGER_RISING));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT, "mySyncRef2", DSP_TRIGGER_RISING));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x1);
  
        VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x0);
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_START));
        CHECK_REGISTER(digPin_1_AP, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0);
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_NEXT)));
    }
  
    // ------------------------------------------------------------------------------------------
    // Connect both START and NEXT - PinML
    {
        VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_START, "mySyncRef1", DSP_TRIGGER_RISING));
        CHECK_REGISTER(allPins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
        VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT, "mySyncRef2", DSP_TRIGGER_RISING));
        CHECK_REGISTER(allPins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x1);
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_ON, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, mySyncRef1, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_ON, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, mySyncRef2, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_NEXT)));
  
        // EVMAP: last one wins on sim, but acts as hydrant on HW
        IntM1D mySyncLine2(allPins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef2", allPins, mySyncLine2));
        VERBOSE (regWrite(allPins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x7));
        CHECK_REGISTER(allPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2); // syncline for next
  
        VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_START));
        CHECK_REGISTER(allPins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0);
        CHECK_REGISTER(allPins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(allPins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0x0);
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_NEXT)));
    }
  
    // ------------------------------------------------------------------------------------------
    // Connect multiple pins, disconnect one at a time
    {
        VERBOSE(DSP.ConnectTrigger(digPin_1+digPin_2+digPin_3, DSP_TRIGGER_START, "mySyncRef1", DSP_TRIGGER_RISING));
        CHECK_REGISTER(digPin_1+digPin_2+digPin_3, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1);
        VERBOSE_CHECK (checkEqual(digPin_1+digPin_2+digPin_3, CONNECT_ON, DSP.GetTriggerConnectState (digPin_1+digPin_2+digPin_3, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_1+digPin_2+digPin_3, mySyncRef1, DSP.GetTriggerSyncRef (digPin_1+digPin_2+digPin_3, DSP_TRIGGER_START)));
  
        // EVMAP: last one wins on sim, but acts as hydrant on HW (tested in HUT)
        IntM1D mySyncLine1((digPin_1+digPin_2+digPin_3).GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine("mySyncRef1", digPin_1+digPin_2+digPin_3, mySyncLine1));
        VERBOSE (regWrite(digPin_1+digPin_2+digPin_3, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x4)); // specify ch1 start
        CHECK_REGISTER(digPin_1+digPin_2+digPin_3, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);
  
        // Disconnect channel 1
        VERBOSE(DSP.DisconnectTrigger(digPin_1, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(digPin_1, CONNECT_OFF, DSP.GetTriggerConnectState(digPin_1, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_2+digPin_3, CONNECT_ON, DSP.GetTriggerConnectState(digPin_2+digPin_3, DSP_TRIGGER_START)));
        CHECK_REGISTER(digPin_1, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0); // BP events disabled
        CHECK_REGISTER(digPin_2+digPin_3, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1); // still enabled
        VERBOSE (regWrite(digPin_1+digPin_2+digPin_3, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x4));
        CHECK_REGISTER(digPin_1+digPin_2+digPin_3, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);
  
        // Disconnect channel 2
        VERBOSE(DSP.DisconnectTrigger(digPin_2, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(digPin_1+digPin_2, CONNECT_OFF, DSP.GetTriggerConnectState(digPin_1+digPin_2, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(digPin_3, CONNECT_ON, DSP.GetTriggerConnectState(digPin_3, DSP_TRIGGER_START)));
        CHECK_REGISTER(digPin_1+digPin_2, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0); // BP events disabled
        CHECK_REGISTER(digPin_3, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x1); // still enabled
        VERBOSE (regWrite(digPin_1+digPin_2+digPin_3, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x4));
        CHECK_REGISTER(digPin_1+digPin_2+digPin_3, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);
  
        // Disconnect channel 3
        VERBOSE(DSP.DisconnectTrigger(digPin_3, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(digPin_1+digPin_2+digPin_3, CONNECT_OFF, DSP.GetTriggerConnectState(digPin_1+digPin_2+digPin_3, DSP_TRIGGER_START)));
        CHECK_REGISTER(digPin_1+digPin_2+digPin_3, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0); // BP events disabled
    }
  
    // ------------------------------------------------------------------------------------------
    // Ensure syncline is unique, based on syncref (not TriggerType)
    {
        IntM1D mySyncLine1(1, -1);
        IntM1D mySyncLine2(1, -1);
        UTL_GetSyncRefDestinationLine("mySyncRef1", digPin_1_AP, mySyncLine1);
        UTL_GetSyncRefDestinationLine("mySyncRef2", digPin_1_AP, mySyncLine2);
  
        VERBOSE_CHECK (mySyncLine1 != mySyncLine2);
  
        // connect start trigger to syncref1
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE (regWrite(digPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x4)); // specify ch1 start
        CHECK_REGISTER(digPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);
  
        // connect start trigger to syncref2
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START, "mySyncRef2", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, mySyncRef2, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE (regWrite(digPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x4)); // specify ch1 start
        CHECK_REGISTER(digPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
  
        VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_START)));
  
        // connect next trigger to syncref2
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT, "mySyncRef2", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, mySyncRef2, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE (regWrite(digPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x5)); // specify ch1 next
        CHECK_REGISTER(digPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
  
        // connect next trigger to syncref1
        VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT, "mySyncRef1", DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (digPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE (regWrite(digPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x5)); // specify ch1 next
        CHECK_REGISTER(digPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);
  
        VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (digPin_1_AP, DSP_TRIGGER_NEXT)));
    }

} // TEST(Triggers)

// Trigger delay Test (DLY_LSB = 20e-9)
TEST(TriggerDelay)
{
    PrintTestName();
    PinML allPins("allDspPins");
    const int delay10us (0x01F4); // 0x01F4 = 10e-6/DLY_LSB
    const int delay300ns(0x000F); // 0x000F = 30e-8/DLY_LSB
    const int delay260ns(0x000D); // 0x000D = 26e-8/DLY_LSB 
    const int delay340ns(0x0011); // 0x0011 = 34e-8/DLY_LSB
    const int delay220ns(0x000B); // 0x000B = 22e-8/DLY_LSB
    const int delay180ns(0x0009); // 0x0009 = 18e-8/DLY_LSB
    const int delay440ns(0x0016); // 0x0016 = 44e-8/DLY_LSB

    // ------------------------------------------------------------------------------------------
    // Simple
    VERBOSE(DSP.SetTriggerDelay(digPin_3_AP, 10e-6));
    VERBOSE_CHECK (checkClose(digPin_3_AP, 10e-6, DSP.GetTriggerDelay(digPin_3_AP), delta));
    VERBOSE (regWrite(digPin_3_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify ch1
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay10us); // start 
    CHECK_REGISTER(digPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay10us); // next

    VERBOSE(DSP.SetTriggerDelay(digPin_6_AP, 30e-8));
    VERBOSE_CHECK (checkClose(digPin_6_AP, 30e-8, DSP.GetTriggerDelay(digPin_6_AP), delta));
    VERBOSE (regWrite(digPin_6_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x6)); // specify ch2
    CHECK_REGISTER(digPin_6_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay300ns); // start
    CHECK_REGISTER(digPin_6_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay300ns); // next

    // 2 channels, different delay values
    VERBOSE(DSP.SetTriggerDelay(digPin_1, 26e-8));
    VERBOSE(DSP.SetTriggerDelay(digPin_2, 34e-8));
    VERBOSE_CHECK (checkClose(digPin_1, 26e-8, DSP.GetTriggerDelay(digPin_1), delta));
    VERBOSE_CHECK (checkClose(digPin_2, 34e-8, DSP.GetTriggerDelay(digPin_2), delta));
    for (PinMLIter piter = (digPin_1+digPin_2).Begin(); !piter.End(); ++piter) {
        VERBOSE (regWrite(digPin_1+digPin_2, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4));
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay260ns); // ch1 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay260ns); // ch1 next
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay340ns); // ch2 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay340ns); // ch2 next
    }

    // 2 channels, same delay values
    VERBOSE(DSP.SetTriggerDelay(digPin_1+digPin_2, 22e-8));
    VERBOSE_CHECK (checkClose(digPin_1+digPin_2, 22e-8, DSP.GetTriggerDelay(digPin_1+digPin_2), delta));
    for (PinMLIter piter = (digPin_1+digPin_2).Begin(); !piter.End(); ++piter) {
        VERBOSE (regWrite(digPin_1+digPin_2, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4));
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay220ns); // ch1 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay220ns); // ch1 next
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay220ns); // ch2 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay220ns); // ch2 next
    }

    // 8 channels, same delay values
    VERBOSE(DSP.SetTriggerDelay(allPins, 18e-8));
    VERBOSE_CHECK (checkClose(allPins, 18e-8, DSP.GetTriggerDelay(allPins), delta));
    for (PinMLIter piter = allPins.Begin(); !piter.End(); ++piter) {
        VERBOSE (regWrite(allPins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4));
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay180ns); // ch1 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay180ns); // ch1 next
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay180ns); // ch2 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay180ns); // ch2 next
    }

    // Within 1 channel, last one wins
    VERBOSE(DSP.SetTriggerDelay(digPin_1_AP, 40e-8));
    VERBOSE(DSP.SetTriggerDelay(digPin_1_AN, 41e-8));
    VERBOSE(DSP.SetTriggerDelay(digPin_1_BP, 42e-8));
    VERBOSE(DSP.SetTriggerDelay(digPin_1_BN, 44e-8));
    VERBOSE_CHECK (checkClose(digPin_1, 44e-8, DSP.GetTriggerDelay(digPin_1), delta));
    for (PinMLIter piter = digPin_1.Begin(); !piter.End(); ++piter) {
        VERBOSE (regWrite(digPin_1, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4));
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay440ns); // ch1 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay440ns); // ch1 next
    }

    // Test at limits
    VERBOSE(DSP.SetTriggerDelay(digPin_1_AP, 0.0)); // minimum allowed
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0, DSP.GetTriggerDelay(digPin_1_AP), delta));
    VERBOSE (regWrite(digPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify ch1
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0);

    VERBOSE(DSP.SetTriggerDelay(digPin_1_AP, (0xFFFFF * 20e-9))); // maximum allowed
    VERBOSE_CHECK (checkClose(digPin_1_AP, 0.0209715, DSP.GetTriggerDelay(digPin_1_AP), delta));
    VERBOSE (regWrite(digPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4)); // specify ch1
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0xFFFFF);
    CHECK_REGISTER(digPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0xFFFFF);

} // TEST(TriggerDelay)

TEST(NegativeTriggerDelay)
{
    PrintTestName();
    PinML allPins("allDspPins");
  
    // Invalid trigger delays - PinM
    NEGATIVE(DSP.SetTriggerDelay(digPin_1_AP, -10e-9));             // smaller than minimum allowed
    NEGATIVE(DSP.SetTriggerDelay(digPin_1_AP, (0x100000 * 20e-9))); // larger than maximum allowed
  
    // Invalid trigger delays - PinML
    NEGATIVE(DSP.SetTriggerDelay(allPins, -10e-9));             // smaller than minimum allowed
    NEGATIVE(DSP.SetTriggerDelay(allPins, (0x100000 * 20e-9))); // larger than maximum allowed

} // TEST(NegativeTriggerDelay)
#endif

#ifdef TEST_IMPEDANCE

TEST(Impedance_Basic)
{
    PrintTestName();

    // PinM
    VERBOSE (DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_INTERNAL));

    // DUT impedance = HiZ Ohm
    {
        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, +1.0));    // Vcm=+1.0  V, RDUT=HiZ
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        VERBOSE (DSP.SetDUTImpedance(digPin_1_AP, DBL_MAX));
        VERBOSE_CHECK (checkClose(digPin_1_AP, DBL_MAX, DSP.GetDUTImpedance(digPin_1_AP), 150e-6));
        VERBOSE_CHECK (checkClose(digPin_1,   DBL_MAX, DSP.GetDUTImpedance(digPin_1),   150e-6));
        VERBOSE_CHECK (checkClose(digPin_1_AP, +1.0, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(digPin_1_AP, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), DIG_REL_TERM_OFFSET, 0x00); // VCM_BAL = 0 (not balanced), TERM = 0 (HiZ)
        BREAKPOINT("SetDUTImpedance(digPin_1_AP, HiZ)", 1);
    }

    // DUT impedance = 50 Ohm
    {
        VERBOSE (DSP.SetDUTImpedance(digPin_1_AP, DBL_MAX));
        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, +1.0));    // Vcm=+1.0 V, RDUT=HiZ
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        VERBOSE (DSP.SetDUTImpedance(digPin_1_AP, 50.0));
        VERBOSE_CHECK (checkClose(digPin_1_AP, 50.0, DSP.GetDUTImpedance(digPin_1_AP), 150e-6));
        VERBOSE_CHECK (checkClose(digPin_1,   50.0, DSP.GetDUTImpedance(digPin_1),   150e-6));
        VERBOSE_CHECK (checkClose(digPin_1_AP, +1.0, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(digPin_1_AP, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), DIG_REL_TERM_OFFSET, 0x01); // VCM_BAL = 0 (not balanced), TERM = 1 (terminated)
        BREAKPOINT("SetDUTImpedance(digPin_1_AP, 50)", 1);
    }

    // DUT impedance = 100 Ohm
    {
        VERBOSE (DSP.SetDUTImpedance(digPin_1_AP, DBL_MAX));
        VERBOSE (DSP.SetCommonModeOffset(digPin_1_AP, +1.0));    // Vcm=+1.0 V, RDUT=HiZ
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        VERBOSE (DSP.SetDUTImpedance(digPin_1_AP, 100.0));
        VERBOSE_CHECK (checkClose(digPin_1_AP, 100.0, DSP.GetDUTImpedance(digPin_1_AP), 150e-6));
        VERBOSE_CHECK (checkClose(digPin_1,   100.0, DSP.GetDUTImpedance(digPin_1),   150e-6));
        VERBOSE_CHECK (checkClose(digPin_1_AP, +1.0, DSP.GetCommonModeOffset(digPin_1_AP), 150e-6));
        CHECK_REGISTER(digPin_1_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(digPin_1_AP, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), DIG_REL_TERM_OFFSET, 0x05); // VCM_BAL = 1 (balanced), TERM = 1 (terminated)
        BREAKPOINT("SetDUTImpedance(digPin_1_AP, 100)", 1);
    }
    VERBOSE (DSP.SetDUTImpedance(digPin_1_AP, 50)); // restore the DUT Impedance to 50 Ohms

    // PinML
    VERBOSE (DSP.SetOffsetMode(digPin_12_AP, DSP_OFFSET_INTERNAL));

    // DUT impedance = HiZ Ohm
    {
        VERBOSE (DSP.SetCommonModeOffset(digPin_12_AP, -1.0));    // Vcm=-1.0 V, RDUT=HiZ
        CHECK_REGISTER(digPin_12_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        VERBOSE (DSP.SetDUTImpedance(digPin_12_AP, DBL_MAX));
        VERBOSE_CHECK (checkClose(digPin_12_AP, DBL_MAX, DSP.GetDUTImpedance(digPin_12_AP), 150e-6));
        VERBOSE_CHECK (checkClose(digPin_12,     DBL_MAX, DSP.GetDUTImpedance(digPin_12),     150e-6));
        VERBOSE_CHECK (checkClose(digPin_12_AP, -1.0, DSP.GetCommonModeOffset(digPin_12_AP), 150e-6));
        CHECK_REGISTER(digPin_12_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(digPin_12_AP, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), DIG_REL_TERM_OFFSET, 0x00); // VCM_BAL = 0 (not balanced), TERM = 0 (HiZ)
        BREAKPOINT("SetDUTImpedance(digPin_12_AP, HiZ)", 1);
    }

    // DUT impedance = 50 Ohm with Vcm = Clamping at Vcm MIN (-1.2V) and Vdc = Clamping to Vdc MAX (+325mV)
    {
        VERBOSE (DSP.SetDUTImpedance(digPin_12_AP, DBL_MAX));
        VERBOSE (DSP.SetCommonModeOffset(digPin_12_AP, -1.0));    // Vcm=-1.0 V, RDUT=HiZ
        CHECK_REGISTER(digPin_12_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        VERBOSE (DSP.SetDUTImpedance(digPin_12_AP, 50.0));
        VERBOSE_CHECK (checkClose(digPin_12_AP, 50.0, DSP.GetDUTImpedance(digPin_12_AP), 150e-6));
        VERBOSE_CHECK (checkClose(digPin_12,     50.0, DSP.GetDUTImpedance(digPin_12),     150e-6));
        VERBOSE_CHECK (checkClose(digPin_12_AP, -1.0, DSP.GetCommonModeOffset(digPin_12_AP), 150e-6));
        CHECK_REGISTER(digPin_12_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(digPin_12_AP, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), DIG_REL_TERM_OFFSET, 0x01); // VCM_BAL = 0 (not balanced), TERM = 1 (terminated)
        BREAKPOINT("SetDUTImpedance(digPin_12_AP, 50)", 1);
    }

    // DUT impedance = 100 Ohm with Vcm = Camping at Vcm MAX (+3.3V) and Vdc = Clamping to Vdc MIN (-325mV)
    {
        VERBOSE (DSP.SetDUTImpedance(digPin_12_AP, DBL_MAX));
        VERBOSE (DSP.SetCommonModeOffset(digPin_12_AP, +3.0));    // Vcm=+3.0 V, RDUT=HiZ
        CHECK_REGISTER(digPin_12_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        VERBOSE (DSP.SetDUTImpedance(digPin_12_AP, 100.0));
        VERBOSE_CHECK (checkClose(digPin_12_AP, 100.0, DSP.GetDUTImpedance(digPin_12_AP), 150e-6));
        VERBOSE_CHECK (checkClose(digPin_12,     100.0, DSP.GetDUTImpedance(digPin_12),     150e-6));
        VERBOSE_CHECK (checkClose(digPin_12_AP, +3.0, DSP.GetCommonModeOffset(digPin_12_AP), 150e-6));
        CHECK_REGISTER(digPin_12_AP, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(digPin_12_AP, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), DIG_REL_TERM_OFFSET, 0x05); // VCM_BAL = 1 (balanced), TERM = 1 (terminated)
        BREAKPOINT("SetDUTImpedance(digPin_12_AP, 100)", 1);
    }
    VERBOSE (DSP.SetDUTImpedance(digPin_12_AP, 50)); // restore the DUT Impedance to 50 Ohms
} // TEST(Impedance_Basic)

TEST(Impedance)
{
    PrintTestName();

    // First 4 DIG channels
    {
        PinML Pins("dig1ap+dig2ap+dig3ap+dig4ap"); // Single pin per DSP channel

        VERBOSE (DSP.SetOffsetMode(Pins, DSP_OFFSET_INTERNAL));
        FloatM1D DutImpedanceHiZ(Pins.GetNumPins(), DBL_MAX);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceHiZ)); // Setting DUT impedance to HiZ Ohm driver impedance
        FloatM1D VcmOffsets(Pins.GetNumPins(), +1.0);
        VERBOSE (DSP.SetCommonModeOffset(Pins, VcmOffsets));    // Vcm=+1.0 V, RDUT=HiZ
        VERBOSE_CHECK (checkClose(Pins,  DutImpedanceHiZ, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedDacRelValuesHiZ = ComputeExpectedDacRelValues(Pins, DutImpedanceHiZ);
        CHECK_REGISTER(Pins, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), 0, expectedDacRelValuesHiZ);
        CHECK_REGISTER(Pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);

        FloatM1D DutImpedance50(Pins.GetNumPins(), 50);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance50)); // Setting DUT impedance to 50 Ohm driver impedance
        VERBOSE_CHECK (checkClose(Pins,   DutImpedance50, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedDacRelValues50 = ComputeExpectedDacRelValues(Pins, DutImpedance50);
        CHECK_REGISTER(Pins, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), 0, expectedDacRelValues50);
        CHECK_REGISTER(Pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);

        FloatM1D DutImpedance100(Pins.GetNumPins(), 100);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance100)); // Setting DUT impedance to 100 Ohm driver impedance
        VERBOSE_CHECK (checkClose(Pins,  DutImpedance100, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedDacRelValues100 = ComputeExpectedDacRelValues(Pins, DutImpedance100);
        CHECK_REGISTER(Pins, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), 0, expectedDacRelValues100);
        CHECK_REGISTER(Pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);

        FloatM1D DutImpedanceVar1 = ComputePerPinPerSiteValue(Pins, 50, 50, 50, 250);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceVar1)); // Setting different DUT impedance per pin / per site (Pin weight = 50, Site weight = 50, Min/Max limits (50/250)
        VERBOSE_CHECK (checkClose(Pins, DutImpedanceVar1, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedDacRelValuesVar1 = ComputeExpectedDacRelValues(Pins, DutImpedanceVar1);
        CHECK_REGISTER(Pins, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), 0, expectedDacRelValuesVar1);
        CHECK_REGISTER(Pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);

        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance50)); // Resetting DUT impedance to 50 Ohm driver impedance
    }

    // Mixed combination of DIG pins, all 8 channels
    {
        PinML Pins("dig1ap+dig5bp+dig3an+dig8bn+dig2ap+dig7bn+dig6ap+dig4an"); // Single pin per DSP channel

        VERBOSE (DSP.SetOffsetMode(Pins, DSP_OFFSET_INTERNAL));
        FloatM1D DutImpedanceHiZ(Pins.GetNumPins(), DBL_MAX);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceHiZ)); // Setting DUT impedance to HiZ Ohm driver impedance
        FloatM1D VcmOffsets(Pins.GetNumPins(), +1.0);
        VERBOSE (DSP.SetCommonModeOffset(Pins, VcmOffsets));    // Vcm=+1.0 V, RDUT=HiZ
        VERBOSE_CHECK (checkClose(Pins,  DutImpedanceHiZ, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedDacRelValuesHiZ = ComputeExpectedDacRelValues(Pins, DutImpedanceHiZ);
        CHECK_REGISTER(Pins, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), 0, expectedDacRelValuesHiZ);
        CHECK_REGISTER(Pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);

        FloatM1D DutImpedance50(Pins.GetNumPins(), 50);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance50)); // Setting DUT impedance to 50 Ohm driver impedance
        VERBOSE_CHECK (checkClose(Pins,   DutImpedance50, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedDacRelValues50 = ComputeExpectedDacRelValues(Pins, DutImpedance50);
        CHECK_REGISTER(Pins, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), 0, expectedDacRelValues50);
        CHECK_REGISTER(Pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);

        FloatM1D DutImpedance100(Pins.GetNumPins(), 100);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance100)); // Setting DUT impedance to 100 Ohm driver impedance
        VERBOSE_CHECK (checkClose(Pins,  DutImpedance100, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedDacRelValues100 = ComputeExpectedDacRelValues(Pins, DutImpedance100);
        CHECK_REGISTER(Pins, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), 0, expectedDacRelValues100);
        CHECK_REGISTER(Pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);

        FloatM1D DutImpedanceVar1 = ComputePerPinPerSiteValue(Pins, 50, 50, 50, 250);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceVar1)); // Setting different DUT impedance per pin / per site (Pin weight = 100, Site weight = 30, Min/Max limits (50/1000)
        VERBOSE_CHECK (checkClose(Pins, DutImpedanceVar1, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedDacRelValuesVar1 = ComputeExpectedDacRelValues(Pins, DutImpedanceVar1);
        CHECK_REGISTER(Pins, DIG_REL, (DIG_REL_VCM_BAL | DIG_REL_TERM), 0, expectedDacRelValuesVar1);
        CHECK_REGISTER(Pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, DIG_VCM_DAC_REF1_VAL_LSB) & DIG_VCM_DAC_REF1_VAL);

        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance50)); // Resetting DUT impedance to 50 Ohm driver impedance
    }
} // TEST(Impedance)
#endif


#ifdef TEST_WAVEFORM
TEST(WaveformNegative)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // ------------------------------------------------------------------
    // Invalid Loop count
    // PinM
    VERBOSE (DSP.DefineWaveform("LoopCountWave", digPin_1_AP));
    VERBOSE (DSP.SetSampleRate("LoopCountWave", 300e6));
    VERBOSE (DSP.SetPoints("LoopCountWave", 1024));
    VERBOSE (DSP.SetLoopCount("LoopCountWave", 100));
    VERBOSE (DSP.Select("LoopCountWave", digPin_1_AP));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("LoopCountWave"));

    // PinML
    VERBOSE (DSP.DefineWaveform("LoopCountWave", allPins));
    VERBOSE (DSP.SetSampleRate("LoopCountWave", 300e6));
    VERBOSE (DSP.SetPoints("LoopCountWave", 1024));
    VERBOSE (DSP.SetLoopCount("LoopCountWave", 100));
    VERBOSE (DSP.Select("LoopCountWave", allPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("LoopCountWave"));

    // ------------------------------------------------------------------
    // Invalid points value
    VERBOSE (DSP.DefineWaveform("InvalidPointsWave", allPins));
    VERBOSE (DSP.SetSampleRate("InvalidPointsWave", 300e6));
    VERBOSE (DSP.SetPoints("InvalidPointsWave", 0));
    VERBOSE (DSP.Select("InvalidPointsWave", allPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("InvalidPointsWave"));

    VERBOSE (DSP.DefineWaveform("InvalidPointsWave", allPins));
    VERBOSE (DSP.SetSampleRate("InvalidPointsWave", 300e6));
    VERBOSE (DSP.SetPoints("InvalidPointsWave", (32*1024*1024)+1));
    VERBOSE (DSP.Select("InvalidPointsWave", allPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("InvalidPointsWave"));

    // ------------------------------------------------------------------
    // DeleteAllWaveforms
    VERBOSE (DSP.DefineWaveform("DeletingWave1", allPins));
    VERBOSE (DSP.DefineWaveform("DeletingWave2", allPins));
    VERBOSE (DSP.DefineWaveform("DeletingWave3", allPins));
    VERBOSE (DSP.DeleteAllWaveforms());

    NEGATIVE (DSP.Select("DeletingWave1", allPins));
    NEGATIVE (DSP.Select("DeletingWave2", allPins));
    NEGATIVE (DSP.Select("DeletingWave3", allPins));
}

TEST(Waveform)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // ------------------------------------------------------------------
    // Basic waveform test
    VERBOSE (DSP.DefineWaveform("BasicWave", allPins));
    VERBOSE (DSP.SetSampleRate("BasicWave", 300e6));
    VERBOSE (DSP.SetPoints("BasicWave", 1024));
    VERBOSE (DSP.Select("BasicWave", allPins));
    VERBOSE (DSP.Prepare());

    StringS1D waveNames(1);
    waveNames[0] = "BasicWave";
    VERBOSE_CHECK (checkClose(allPins, 300e6, DSP.GetSampleRate("BasicWave", allPins), delta));
    VERBOSE_CHECK (checkEqual(allPins, 1024, DSP.GetPoints("BasicWave")));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, waveNames, DSP.GetWaveformNames(digPin_1_AP)));
    VERBOSE_CHECK (DSP_WAVEFORM_REAL == DSP.GetWaveformType("BasicWave"));
    CHECK_REGISTER(allPins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 1024);
    CHECK_REGISTER(allPins, LOOP_CNT, LOOP_CNT_CNT, LOOP_CNT_CNT_OFFSET, 1);
    VERBOSE (DSP.DeleteWaveform("BasicWave"));

    // ------------------------------------------------------------------
    // Test loop count (only valid values are 0 or 1)
    VERBOSE (DSP.DefineWaveform("TestLoopCountWave", allPins));
    VERBOSE (DSP.SetSampleRate("TestLoopCountWave", 300e6));
    VERBOSE (DSP.SetPoints("TestLoopCountWave", 1024));
    VERBOSE (DSP.SetLoopCount("TestLoopCountWave", 1)); // set loop count to 1
    VERBOSE (DSP.Select("TestLoopCountWave", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, 1, DSP.GetLoopCount("TestLoopCountWave")));
    VERBOSE (DSP.SetLoopCount("TestLoopCountWave", 0)); // set loop count to 0
    VERBOSE (DSP.Select("TestLoopCountWave", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, 0, DSP.GetLoopCount("TestLoopCountWave")));
    VERBOSE (DSP.DeleteWaveform("TestLoopCountWave"));

    // ------------------------------------------------------------------
    // Test points at limits
    VERBOSE (DSP.DefineWaveform("TestPointsWave", allPins));
    VERBOSE (DSP.SetSampleRate("TestPointsWave", 300e6));
    VERBOSE (DSP.SetPoints("TestPointsWave", 1));
    VERBOSE (DSP.Select("TestPointsWave", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, 1, DSP.GetPoints("TestPointsWave")));
    CHECK_REGISTER(allPins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 16);
    CHECK_REGISTER(allPins, LOOP_CNT, LOOP_CNT_CNT, LOOP_CNT_CNT_OFFSET, 1);
    VERBOSE (DSP.DeleteWaveform("TestPointsWave"));

    VERBOSE (DSP.DefineWaveform("TestPointsWave", allPins));
    VERBOSE (DSP.SetSampleRate("TestPointsWave", 300e6));
    VERBOSE (DSP.SetPoints("TestPointsWave", (32*1024*1024)));
    VERBOSE (DSP.Select("TestPointsWave", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, 33554432, DSP.GetPoints("TestPointsWave")));
    CHECK_REGISTER(allPins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 33554432);
    CHECK_REGISTER(allPins, LOOP_CNT, LOOP_CNT_CNT, LOOP_CNT_CNT_OFFSET, 1);
    VERBOSE (DSP.DeleteWaveform("TestPointsWave"));
    VERBOSE (DSP.Initialize(allPins)); // unprepare all pins
}
#endif


#ifdef TEST_SEQUENCING
TEST(SequencingNegative)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // ------------------------------------------------------------------------------------------
    // More than 2^16 wavelets
    {
      VERBOSE (DSP.DefineSequence("TooManyWaveletsSequence", allPins));
      VERBOSE (DSP.DefineWaveform("ArbWave", allPins));
      VERBOSE (DSP.SetPoints("ArbWave", 32));
      DSPSequenceSetupStruct settings("ArbWavelet", "ArbWave");
      for (int ii(0); ii < 65536; ++ii)
          VERBOSE (DSP.AddWavelet("TooManyWaveletsSequence", settings));
      VERBOSE (DSP.SetSampleRate("TooManyWaveletsSequence", 30e6));
      VERBOSE (DSP.Select("TooManyWaveletsSequence", allPins));
      NEGATIVE (DSP.Prepare());
      VERBOSE (DSP.DeleteSequence("TooManyWaveletsSequence")); // Clean up for next test
      VERBOSE (DSP.DeleteWaveform("ArbWave"));
    }

    // ------------------------------------------------------------------------------------------
    // Invalid setup struct settings
    DSPSequenceSetupStruct settings;
    settings.WaveformName = "MyWavelet1";
    settings.WaveletName = "MyArbWave1";
    settings.EnableJump = false;
    settings.EnableMarkers = false;
    settings.SingleShotMarkers = false;
    settings.EndTriggerType = DSP_TRIGGER_NONE;
    settings.NotInPhase = true;
    settings.RepeatCount = 0;
    settings.LoopCount = 0;
    settings.ExtraSamples = 0;
    settings.LoopToWavelet = "";
    settings.Flag = DSP_SEQUENCER_FLAG_NONE;
    settings.FlagValue = false;
    settings.AllFlagsValue = 0;
    settings.JumpMode = DSP_JUMP_IMMEDIATE;
    // Invalid All Flags Value
    {
        VERBOSE (DSP.DefineSequence("InvalidAllFlagsValueSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.AllFlagsValue = 29;
        VERBOSE (DSP.AddWavelet("InvalidAllFlagsValueSequence", settings));
        VERBOSE (DSP.Select("InvalidAllFlagsValueSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.AllFlagsValue = 0;
        VERBOSE (DSP.DeleteSequence("InvalidAllFlagsValueSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }  
    // Invalid Enable Jump
    {
        VERBOSE (DSP.DefineSequence("InvalidEnableJumpSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.EnableJump = true;
        VERBOSE (DSP.AddWavelet("InvalidEnableJumpSequence", settings));
        VERBOSE (DSP.Select("InvalidEnableJumpSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.EnableJump = false;
        VERBOSE (DSP.DeleteSequence("InvalidEnableJumpSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Enable Markers
    {
        VERBOSE (DSP.DefineSequence("InvalidEnableMarkersSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.EnableMarkers = true;
        VERBOSE (DSP.AddWavelet("InvalidEnableMarkersSequence", settings));
        VERBOSE (DSP.Select("InvalidEnableMarkersSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.EnableMarkers = false;
        VERBOSE (DSP.DeleteSequence("InvalidEnableMarkersSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid EndTriggerType
    {
        VERBOSE (DSP.DefineSequence("InvalidEndTriggerTypeSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.EndTriggerType = DSP_TRIGGER_START;
        VERBOSE (DSP.AddWavelet("InvalidEndTriggerTypeSequence", settings));
        VERBOSE (DSP.Select("InvalidEndTriggerTypeSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.EndTriggerType = DSP_TRIGGER_NONE;
        VERBOSE (DSP.DeleteSequence("InvalidEndTriggerTypeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Extra Samples
    {
        VERBOSE (DSP.DefineSequence("InvalidExtraSamplesSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.ExtraSamples = 10;
        VERBOSE (DSP.AddWavelet("InvalidExtraSamplesSequence", settings));
        VERBOSE (DSP.Select("InvalidExtraSamplesSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.ExtraSamples = 0;
        VERBOSE (DSP.DeleteSequence("InvalidExtraSamplesSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Flag
    {
        VERBOSE (DSP.DefineSequence("InvalidFlagSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.Flag = DSP_SEQUENCER_FLAG_1;
        VERBOSE (DSP.AddWavelet("InvalidFlagSequence", settings));
        VERBOSE (DSP.Select("InvalidFlagSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.Flag = DSP_SEQUENCER_FLAG_NONE;
        VERBOSE (DSP.DeleteSequence("InvalidFlagSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Flag Value
    {
        VERBOSE (DSP.DefineSequence("InvalidFlagValueSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.FlagValue = true;
        VERBOSE (DSP.AddWavelet("InvalidFlagValueSequence", settings));
        VERBOSE (DSP.Select("InvalidFlagValueSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.FlagValue = false;
        VERBOSE (DSP.DeleteSequence("InvalidFlagValueSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Jump Mode
    {
        VERBOSE (DSP.DefineSequence("InvalidJumpModeSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.JumpMode = DSP_JUMP_SEAMLESS;
        VERBOSE (DSP.AddWavelet("InvalidJumpModeSequence", settings));
        VERBOSE (DSP.Select("InvalidJumpModeSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.JumpMode = DSP_JUMP_IMMEDIATE;
        VERBOSE (DSP.DeleteSequence("InvalidJumpModeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Loop Count
    {
        VERBOSE (DSP.DefineSequence("InvalidLoopCountSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.LoopCount = 100;
        VERBOSE (DSP.AddWavelet("InvalidLoopCountSequence", settings));
        VERBOSE (DSP.Select("InvalidLoopCountSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.LoopCount = 0;
        VERBOSE (DSP.DeleteSequence("InvalidLoopCountSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Loop To Wavelet
    {
        VERBOSE (DSP.DefineSequence("InvalidLoopToWaveletSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.LoopToWavelet = "myWavelet";
        VERBOSE (DSP.AddWavelet("InvalidLoopToWaveletSequence", settings));
        VERBOSE (DSP.Select("InvalidLoopToWaveletSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.LoopToWavelet = "";
        VERBOSE (DSP.DeleteSequence("InvalidLoopToWaveletSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid NotInPhase
    {
        VERBOSE (DSP.DefineSequence("InvalidNotInPhaseSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.NotInPhase = false;
        VERBOSE (DSP.AddWavelet("InvalidNotInPhaseSequence", settings));
        VERBOSE (DSP.Select("InvalidNotInPhaseSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.NotInPhase = true;
        VERBOSE (DSP.DeleteSequence("InvalidNotInPhaseSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Repeat Count
    {
        VERBOSE (DSP.DefineSequence("InvalidRepeatCountSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.RepeatCount = 10;
        VERBOSE (DSP.AddWavelet("InvalidRepeatCountSequence", settings));
        VERBOSE (DSP.Select("InvalidRepeatCountSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.RepeatCount = 0;
        VERBOSE (DSP.DeleteSequence("InvalidRepeatCountSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid SingleShotMarkers
    {
        VERBOSE (DSP.DefineSequence("InvalidSingleShotSequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWavelet1", allPins));
        settings.SingleShotMarkers = true;
        VERBOSE (DSP.AddWavelet("InvalidSingleShotSequence", settings));
        VERBOSE (DSP.Select("InvalidSingleShotSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.SingleShotMarkers = false;
        VERBOSE (DSP.DeleteSequence("InvalidSingleShotSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }

    // ------------------------------------------------------------------------------------------
    // Pins on different channels
    {
        VERBOSE (DSP.DefineWaveform("ArbWave1", digPin_1));
        VERBOSE (DSP.DefineWaveform("ArbWave2", digPin_2));
        VERBOSE (DSP.DefineWaveform("ArbWave3", digPin_3));
        VERBOSE (DSP.DefineSequence("Sequence1", digPin_1+digPin_2+digPin_3));
        VERBOSE (DSP.SetSampleRate("Sequence1", 300e6));
        VERBOSE (DSP.SetPoints("ArbWave1", 1000));
        VERBOSE (DSP.SetPoints("ArbWave2", 1000));
        VERBOSE (DSP.SetPoints("ArbWave3", 1000));

        DSPSequenceSetupStruct settings1("ArbWavelet1", "ArbWave1");
        DSPSequenceSetupStruct settings2("ArbWavelet2", "ArbWave2");
        DSPSequenceSetupStruct settings3("ArbWavelet3", "ArbWave3");
        VERBOSE (DSP.AddWavelet("Sequence1", settings1));
        VERBOSE (DSP.AddWavelet("Sequence1", settings2));
        VERBOSE (DSP.AddWavelet("Sequence1", settings3));

        VERBOSE (DSP.Select("Sequence1", digPin_1+digPin_2+digPin_3));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("Sequence1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave2"));
        VERBOSE (DSP.DeleteWaveform("ArbWave3"));
    }

    // ------------------------------------------------------------------------------------------
    // Non-Arbitrary waveform
    {
        // Complex Waveform
        VERBOSE (DSP.DefineSequence("ComplexSequence", allPins));
        VERBOSE (DSP.DefineComplexWaveform("ComplexWaveform", allPins));
        DSPSequenceSetupStruct settingsComplex("complexWave", "ComplexWaveform");
        VERBOSE (DSP.AddWavelet("ComplexSequence", settingsComplex));
        VERBOSE (DSP.Select("ComplexSequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("ComplexSequence"));
        VERBOSE (DSP.DeleteWaveform("ComplexWaveform"));

        // Null Waveform
        VERBOSE (DSP.DefineSequence("NullSequence", allPins));
        VERBOSE (DSP.DefineNullWaveform("NullWaveform", allPins, 100e6));
        DSPSequenceSetupStruct settingsNull("nullWave", "NullWaveform");
        VERBOSE (DSP.AddWavelet("NullSequence", settingsNull));
        VERBOSE (DSP.Select("NullSequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("NullSequence"));
        VERBOSE (DSP.DeleteWaveform("NullWaveform"));

        // Ramp Waveform
        VERBOSE (DSP.DefineSequence("RampSequence", allPins));
        VERBOSE (DSP.DefineRampWaveform("RampWaveform", allPins, 0.1, 1.0, 100));
        DSPSequenceSetupStruct settingsRamp("rampWave", "RampWaveform");
        VERBOSE (DSP.AddWavelet("RampSequence", settingsRamp));
        VERBOSE (DSP.Select("RampSequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("RampSequence"));
        VERBOSE (DSP.DeleteWaveform("RampWaveform"));

        // Triangle Waveform
        VERBOSE (DSP.DefineSequence("TriangleSequence", allPins));
        VERBOSE (DSP.DefineTriangleWaveform("TriangleWaveform", allPins, 0.1, 1.0, 100));
        DSPSequenceSetupStruct settingsTriangle("triangleWave", "TriangleWaveform");
        VERBOSE (DSP.AddWavelet("TriangleSequence", settingsTriangle));
        VERBOSE (DSP.Select("TriangleSequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("TriangleSequence"));
        VERBOSE (DSP.DeleteWaveform("TriangleWaveform"));

        // Sine Waveform
        VERBOSE (DSP.DefineSequence("MySequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWaveform", allPins, 0.5, 0.5, 300e6, 0.15, 1024));
        DSPSequenceSetupStruct settingsSine("sineWave", "MyWaveform");
        VERBOSE (DSP.AddWavelet("MySequence", settingsSine));
        VERBOSE (DSP.Select("MySequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("MySequence"));
        VERBOSE (DSP.DeleteWaveform("MyWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Wavelets * points out of memory range
    {
        VERBOSE (DSP.DefineWaveform("ArbWave1", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave2", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave3", allPins));
        VERBOSE (DSP.DefineSequence("Sequence1", allPins));
        VERBOSE (DSP.SetSampleRate("Sequence1", 300e6));
        VERBOSE (DSP.SetPoints("ArbWave1", 15*1024*1024)); // Sequence only takes first wavelet's points
        VERBOSE (DSP.SetPoints("ArbWave2", 1024));
        VERBOSE (DSP.SetPoints("ArbWave3", 1024));

        DSPSequenceSetupStruct settings1("ArbWavelet1", "ArbWave1");
        DSPSequenceSetupStruct settings2("ArbWavelet2", "ArbWave2");
        DSPSequenceSetupStruct settings3("ArbWavelet3", "ArbWave3");
        VERBOSE (DSP.AddWavelet("Sequence1", settings1));
        VERBOSE (DSP.AddWavelet("Sequence1", settings2));
        VERBOSE (DSP.AddWavelet("Sequence1", settings3));

        VERBOSE (DSP.Select("Sequence1", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("Sequence1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave2"));
        VERBOSE (DSP.DeleteWaveform("ArbWave3"));
    }

    // ------------------------------------------------------------------------------------------
    // Wavelets * points out of memory range - Testing mod 16 memory
    {
        VERBOSE (DSP.DefineWaveform("ArbWave1", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave2", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave3", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave4", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave5", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave6", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave7", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave8", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave9", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave10", allPins));
        VERBOSE (DSP.DefineSequence("Sequence1", allPins));
        VERBOSE (DSP.SetSampleRate("Sequence1", 300e6));
        VERBOSE (DSP.SetPoints("ArbWave1", 3355442)); 
        // Sequence only takes first wavelet's points, the rest are ignored
        VERBOSE (DSP.SetPoints("ArbWave2", 1000));
        VERBOSE (DSP.SetPoints("ArbWave3", 2000));
        VERBOSE (DSP.SetPoints("ArbWave4", 3000));
        VERBOSE (DSP.SetPoints("ArbWave5", 4000));
        VERBOSE (DSP.SetPoints("ArbWave6", 5000));
        VERBOSE (DSP.SetPoints("ArbWave7", 6000));
        VERBOSE (DSP.SetPoints("ArbWave8", 7000));
        VERBOSE (DSP.SetPoints("ArbWave9", 8000));
        VERBOSE (DSP.SetPoints("ArbWave10", 9000));

        DSPSequenceSetupStruct settings1("ArbWavelet1", "ArbWave1");
        DSPSequenceSetupStruct settings2("ArbWavelet2", "ArbWave2");
        DSPSequenceSetupStruct settings3("ArbWavelet3", "ArbWave3");
        VERBOSE (DSP.AddWavelet("Sequence1", settings1));
        VERBOSE (DSP.AddWavelet("Sequence1", settings2));
        VERBOSE (DSP.AddWavelet("Sequence1", settings3));

        // 3355442*10 = 33554420, still within HW limit of 33554432
        // but 3355442 is not mod 16, so each wavelet will actually take 3355456
        // 3355456*10 = 33554560, which is greater than HW limit
        VERBOSE (DSP.Select("Sequence1", allPins));
        NEGATIVE (DSP.Prepare());

        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("Sequence1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave2"));
        VERBOSE (DSP.DeleteWaveform("ArbWave3"));
        VERBOSE (DSP.DeleteWaveform("ArbWave4"));
        VERBOSE (DSP.DeleteWaveform("ArbWave5"));
        VERBOSE (DSP.DeleteWaveform("ArbWave6"));
        VERBOSE (DSP.DeleteWaveform("ArbWave7"));
        VERBOSE (DSP.DeleteWaveform("ArbWave8"));
        VERBOSE (DSP.DeleteWaveform("ArbWave9"));
        VERBOSE (DSP.DeleteWaveform("ArbWave10"));
    }
}

TEST(Sequencing)
{
    PrintTestName();
    PinML allPins("allDspPins");

    {
        VERBOSE (DSP.DefineSequence("Sequence1", digPin_1));
        VERBOSE (DSP.DefineWaveform("ArbWave1", digPin_1));
        VERBOSE (DSP.DefineWaveform("ArbWave2", digPin_1));
        VERBOSE (DSP.DefineWaveform("ArbWave3", digPin_1));
        VERBOSE (DSP.DefineWaveform("ArbWave4", digPin_1));
        VERBOSE (DSP.DefineWaveform("ArbWave5", digPin_1));
        VERBOSE (DSP.SetPoints("ArbWave1", 1024));
        VERBOSE (DSP.SetPoints("ArbWave2", 1024));
        VERBOSE (DSP.SetPoints("ArbWave3", 1024));
        VERBOSE (DSP.SetPoints("ArbWave4", 1024));
        VERBOSE (DSP.SetPoints("ArbWave5", 1024));
        VERBOSE (DSP.SetSampleRate("Sequence1", 300e6));
        DSPSequenceSetupStruct settings1("ArbWavelet1", "ArbWave1");
        DSPSequenceSetupStruct settings2("ArbWavelet2", "ArbWave2");
        DSPSequenceSetupStruct settings3("ArbWavelet3", "ArbWave3");
        DSPSequenceSetupStruct settings4("ArbWavelet4", "ArbWave4");
        DSPSequenceSetupStruct settings5("ArbWavelet5", "ArbWave5");
        VERBOSE (DSP.AddWavelet("Sequence1", settings1));
        VERBOSE (DSP.AddWavelet("Sequence1", settings2));
        VERBOSE (DSP.AddWavelet("Sequence1", settings3));
        VERBOSE (DSP.AddWavelet("Sequence1", settings4));
        VERBOSE (DSP.AddWavelet("Sequence1", settings5));

        VERBOSE_CHECK (checkEqual(digPin_1_AP, StringS("Sequence1"), DSP.GetSequenceNames(digPin_1_AP)));
        VERBOSE_CHECK (checkEqual(5, DSP.GetWaveletCount("Sequence1")));
        DSPSequenceSetupStruct newSettings1 = DSP.GetWaveletSettings("Sequence1", 0);
        DSPSequenceSetupStruct newSettings2 = DSP.GetWaveletSettings("Sequence1", 1);
        DSPSequenceSetupStruct newSettings3 = DSP.GetWaveletSettings("Sequence1", 2);
        DSPSequenceSetupStruct newSettings4 = DSP.GetWaveletSettings("Sequence1", 3);
        DSPSequenceSetupStruct newSettings5 = DSP.GetWaveletSettings("Sequence1", 4);
        VERBOSE_CHECK (checkEqual(digPin_1_AP, settings1.WaveformName, newSettings1.WaveformName));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, settings2.WaveformName, newSettings2.WaveformName));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, settings3.WaveformName, newSettings3.WaveformName));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, settings4.WaveformName, newSettings4.WaveformName));
        VERBOSE_CHECK (checkEqual(digPin_1_AP, settings5.WaveformName, newSettings5.WaveformName));

        VERBOSE (DSP.Select("Sequence1", digPin_1));
        VERBOSE (DSP.Prepare());

        // check register for number of wavelets
        CHECK_REGISTER(digPin_1, LOOP_CNT, LOOP_CNT_CNT, LOOP_CNT_CNT_OFFSET, 0x5);
        CHECK_REGISTER(digPin_1, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 1024);

        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("Sequence1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave2"));
        VERBOSE (DSP.DeleteWaveform("ArbWave3"));
        VERBOSE (DSP.DeleteWaveform("ArbWave4"));
        VERBOSE (DSP.DeleteWaveform("ArbWave5"));
    }

    // ------------------------------------------------------------------------------------------
    // Wavelets * points at memory limit
    {
        VERBOSE (DSP.DefineWaveform("ArbWave1", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave2", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave3", allPins));
        VERBOSE (DSP.DefineWaveform("ArbWave4", allPins));
        VERBOSE (DSP.DefineSequence("Sequence1", allPins));
        VERBOSE (DSP.SetSampleRate("Sequence1", 300e6));
        VERBOSE (DSP.SetPoints("ArbWave1", 8*1024*1024)); // Sequence only takes first wavelet's points
        VERBOSE (DSP.SetPoints("ArbWave2", 24*1024*1024)); // these should give extended validation warnings
        VERBOSE (DSP.SetPoints("ArbWave3", 24*1024*1024));
        VERBOSE (DSP.SetPoints("ArbWave4", 24*1024*1024));

        DSPSequenceSetupStruct settings1("ArbWavelet1", "ArbWave1");
        DSPSequenceSetupStruct settings2("ArbWavelet2", "ArbWave2");
        DSPSequenceSetupStruct settings3("ArbWavelet3", "ArbWave3");
        DSPSequenceSetupStruct settings4("ArbWavelet4", "ArbWave4");
        VERBOSE (DSP.AddWavelet("Sequence1", settings1));
        VERBOSE (DSP.AddWavelet("Sequence1", settings2));
        VERBOSE (DSP.AddWavelet("Sequence1", settings3));
        VERBOSE (DSP.AddWavelet("Sequence1", settings4));

        VERBOSE (DSP.Select("Sequence1", allPins));
        VERBOSE (setExtendedValidation(true));
        VERBOSE (DSP.Prepare());
        VERBOSE (setExtendedValidation(false));

        VERBOSE_CHECK (checkEqual(4, DSP.GetWaveletCount("Sequence1")));
        VERBOSE_CHECK (checkEqual(8*1024*1024, DSP.GetPoints("ArbWave1")));
        VERBOSE_CHECK (checkEqual(24*1024*1024, DSP.GetPoints("ArbWave2")));
        VERBOSE_CHECK (checkEqual(24*1024*1024, DSP.GetPoints("ArbWave3")));
        VERBOSE_CHECK (checkEqual(24*1024*1024, DSP.GetPoints("ArbWave4")));
        CHECK_REGISTER(allPins, LOOP_CNT, LOOP_CNT_CNT, LOOP_CNT_CNT_OFFSET, 0x4);
        CHECK_REGISTER(allPins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 8388608);

        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("Sequence1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave1"));
        VERBOSE (DSP.DeleteWaveform("ArbWave2"));
        VERBOSE (DSP.DeleteWaveform("ArbWave3"));
        VERBOSE (DSP.DeleteWaveform("ArbWave4"));
    }
}
#endif

#ifdef TEST_WAVEFORM_MEASURE
TEST(WaveformMeasureNegative)
{
  PrintTestName();
  PinML allPins("allDspPins");

  VERBOSE(DSP.Initialize(allPins)); // unprepare all pins

  FloatM1D dataM1D;
  FloatM2D dataM2D;
  subTestHeader("ReadWaveform Undefined");
  NEGATIVE(DSP.ReadWaveform("UndefinedWaveform", digPin_2_BP , dataM1D, FloatM  (UTL_VOID)));
  NEGATIVE(DSP.ReadWaveform("UndefinedSequence", digPin_12_AP, dataM2D, FloatM2D(UTL_VOID)));

  VERBOSE(DSP.DefineWaveform("UnpreparedWaveform", allPins));
  VERBOSE(DSP.DefineSequence("UnpreparedSequence", allPins));
  VERBOSE(DSP.SetPoints("UnpreparedWaveform", 5));
  // warning: DSP.SetPoints() on a Sequence is a noop
  VERBOSE(DSP.AddWavelet("UnpreparedSequence", DSPSequenceSetupStruct("wavelet1", "UnpreparedWaveform")));
  VERBOSE(DSP.DisableTimeDomainCalibration(allPins));

  UnsignedM offsetM(0), countM(3);
  UnsignedM1D offsetM1D(digPin_12_AP.GetNumPins(), 0), countM1D(digPin_12_AP.GetNumPins(), 3);
// TODO uncomment once generic API validates this
//  subTestHeader("ReadWaveform Offset not scalar");
//  offsetM[ActiveSites.Begin().GetValue()] = 1;
//  offsetM1D.SetValue(0, 1);
//  NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_2_BP , offsetM  , countM  , dataM1D, FloatM1D(UTL_VOID)));
//  NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_12_AP, offsetM1D, countM1D, dataM2D, FloatM  (UTL_VOID)));
  subTestHeader("ReadWaveform Count not scalar");
  countM[ActiveSites.Begin().GetValue()] = 2;
  countM1D.SetValue(0, 2);
  NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_2_BP , offsetM  , countM  , dataM1D, FloatM1D(UTL_VOID)));
  NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_12_AP, offsetM1D, countM1D, dataM2D, FloatM2D(UTL_VOID)));

  {
    subTestHeader("ReadWaveform Offset Out of Bound");
    UnsignedM1D offsetM1D(digPin_12_AP.GetNumPins(), 6), countM1D(digPin_12_AP.GetNumPins(), 1);
    NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_2_BP , 6, 1, dataM1D, FloatM1D(UTL_VOID)));
    NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_12_AP, offsetM1D, countM1D, dataM2D, FloatM2D(UTL_VOID)));
    NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_2_BP , 6, 1, dataM1D, FloatM1D(UTL_VOID)));
    NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_12_AP, offsetM1D, countM1D, dataM2D, FloatM2D(UTL_VOID)));
  }
  {
    subTestHeader("ReadWaveform Count Out of Bound");
    UnsignedM1D offsetM1D(digPin_12_AP.GetNumPins(), 0), countM1D(digPin_12_AP.GetNumPins(), 6);
    NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_2_BP , 0, 6, dataM1D, FloatM1D(UTL_VOID)));
    NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_12_AP, offsetM1D, countM1D, dataM2D, FloatM2D(UTL_VOID)));
    NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_2_BP , 0, 6, dataM1D, FloatM1D(UTL_VOID)));
    NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_12_AP, offsetM1D, countM1D, dataM2D, FloatM2D(UTL_VOID)));
  }
  {
    subTestHeader("ReadWaveform Offset+Count Out of Bound");
    UnsignedM1D offsetM1D(digPin_12_AP.GetNumPins(), 3), countM1D(digPin_12_AP.GetNumPins(), 3);
    NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_2_BP , 3, 3, dataM1D, FloatM1D(UTL_VOID)));
    NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_12_AP, offsetM1D, countM1D, dataM2D, FloatM2D(UTL_VOID)));
    NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_2_BP , 3, 3, dataM1D, FloatM1D(UTL_VOID)));
    NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_12_AP, offsetM1D, countM1D, dataM2D, FloatM2D(UTL_VOID)));
  }

  subTestHeader("ReadWaveform Data Size Out of Bound");
  FloatM1D dataTooSmallM1D(2);
  FloatM2D dataTooSmallM2D(digPin_12_AP.GetNumPins(), 2);
  NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_2_BP , dataTooSmallM1D, FloatM1D(UTL_VOID)));
  NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_12_AP, dataTooSmallM2D, FloatM2D(UTL_VOID)));
  NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_2_BP , dataTooSmallM1D, FloatM1D(UTL_VOID)));
  NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_12_AP, dataTooSmallM2D, FloatM2D(UTL_VOID)));

  subTestHeader("ReadWaveform Unprepared (Extended Validation)");
  VERBOSE(setExtendedValidation(true));
  NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_2_BP , dataM1D, FloatM  (UTL_VOID)));
  NEGATIVE(DSP.ReadWaveform("UnpreparedWaveform", digPin_12_AP, dataM2D, FloatM2D(UTL_VOID)));
  NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_2_BP , dataM1D, FloatM  (UTL_VOID)));
  NEGATIVE(DSP.ReadWaveform("UnpreparedSequence", digPin_12_AP, dataM2D, FloatM2D(UTL_VOID)));
  // Cannot test UnpreparedWaveform used as wavelet in prepared Sequence which set prepared flag to all it's waveforms 
  VERBOSE(setExtendedValidation(false));
  VERBOSE(DSP.DeleteSequence("UnpreparedSequence")); // call first since UnpreparedWaveform is a wavelet
  VERBOSE(DSP.DeleteWaveform("UnpreparedWaveform"));

  // ------------------------------------------------------------------
  subTestHeader("UTP Averaging");
  VERBOSE(DSP.DefineWaveform("InvalidUTPWave", allPins));
  VERBOSE(DSP.SetSampleRate("InvalidUTPWave", 300e6));
  VERBOSE(DSP.SetPoints("InvalidUTPWave", 1024));
  VERBOSE(DSP.SetUTPAveraging("InvalidUTPWave", 0));
  VERBOSE(DSP.Select("InvalidUTPWave", allPins));
  NEGATIVE(DSP.Prepare());
  VERBOSE(DSP.SetUTPAveraging("InvalidUTPWave", 513));
  VERBOSE(DSP.Select("InvalidUTPWave", allPins));
  NEGATIVE(DSP.Prepare());
  VERBOSE(DSP.DeleteWaveform("InvalidUTPWave"));

  subTestHeader("Odd number of samples using SetPoints");
  VERBOSE(DSP.EnableTimeDomainCalibration(allPins));
  VERBOSE(DSP.DefineWaveform("OddSamplesWave", allPins));
  VERBOSE(DSP.SetSampleRate("OddSamplesWave", 300e6));
  VERBOSE(DSP.SetPoints("OddSamplesWave", 1023));
  VERBOSE(DSP.Select("OddSamplesWave", allPins));
  VERBOSE(DSP.Prepare());
  FloatM1D dataOddM1D;
  NEGATIVE(DSP.ReadWaveform("OddSamplesWave", digPin_1_AP, dataOddM1D, FloatM(UTL_VOID)));
  FloatM2D dataOddM2D;
  NEGATIVE(DSP.ReadWaveform("OddSamplesWave", allPins, dataOddM2D, FloatM2D(UTL_VOID)));

  // odd points but even count - no error
  UnsignedM evenOffsetM(0), evenCountM(1000);
  UnsignedM1D evenOffsetM1D(allPins.GetNumPins(), 0), evenCountM1D(allPins.GetNumPins(), 1000);
  VERBOSE(DSP.ReadWaveform("OddSamplesWave", digPin_1_AP, evenOffsetM, evenCountM, dataOddM1D, FloatM1D(UTL_VOID)));
  VERBOSE(DSP.ReadWaveform("OddSamplesWave", allPins, evenOffsetM1D, evenCountM1D, dataOddM2D, FloatM2D(UTL_VOID)));

  subTestHeader("Odd number of samples using Count parameter of ReadWaveform");
  UnsignedM oddOffsetM(0), oddCountM(1001);
  UnsignedM1D oddOffsetM1D(allPins.GetNumPins(), 0), oddCountM1D(allPins.GetNumPins(), 1001);
  VERBOSE(DSP.SetPoints("OddSamplesWave", 1024)); // even
  VERBOSE(DSP.Select("OddSamplesWave", allPins));
  VERBOSE(DSP.Prepare());
  NEGATIVE(DSP.ReadWaveform("OddSamplesWave", digPin_1_AP, oddOffsetM, oddCountM, dataOddM1D, FloatM1D(UTL_VOID)));
  NEGATIVE(DSP.ReadWaveform("OddSamplesWave", allPins, oddOffsetM1D, oddCountM1D, dataOddM2D, FloatM2D(UTL_VOID)));

  VERBOSE(DSP.DisableTimeDomainCalibration(allPins));
  VERBOSE(DSP.DeleteWaveform("OddSamplesWave"));
}

TEST(WaveformMeasureMisc)
{
  PrintTestName();
  PinML allPins("allDspPins");

  VERBOSE(DSP.Initialize(allPins)); // unprepare all pins
  VERBOSE(DSP.DefineWaveform("MeasureInvertFlagWave", allPins));
  VERBOSE(DSP.SetSampleRate("MeasureInvertFlagWave", 300e6));
  VERBOSE(DSP.SetPoints("MeasureInvertFlagWave", 1024));
  VERBOSE(DSP.Select("MeasureInvertFlagWave", allPins));
  VERBOSE(DSP.Prepare());

  // ------------------------------------------------------------------
  subTestHeader("GetMeasureInvertFlag");

  // connect dig1ap & dig2an
  VERBOSE(DSP.Connect(digPin_1_AP+digPin_2_BN, DSP_TO_DUT, DSP_MODE_SE));
  VERBOSE(DSP.Start(digPin_1_AP+digPin_2_AP)); // start AP pins
  VERBOSE_CHECK(checkEqual(digPin_1_AP, false, DSP.GetMeasureInvertFlag(digPin_1_AP)));
  VERBOSE_CHECK(checkEqual(digPin_1_AN, false, DSP.GetMeasureInvertFlag(digPin_1_AN)));
  VERBOSE_CHECK(checkEqual(digPin_1_BP, false, DSP.GetMeasureInvertFlag(digPin_1_BP)));
  VERBOSE_CHECK(checkEqual(digPin_1_BN, false, DSP.GetMeasureInvertFlag(digPin_1_BN)));
  VERBOSE_CHECK(checkEqual(digPin_2_AP,  true, DSP.GetMeasureInvertFlag(digPin_2_AP)));
  VERBOSE_CHECK(checkEqual(digPin_2_AN,  true, DSP.GetMeasureInvertFlag(digPin_2_AN)));
  VERBOSE_CHECK(checkEqual(digPin_2_BP,  true, DSP.GetMeasureInvertFlag(digPin_2_BP)));
  VERBOSE_CHECK(checkEqual(digPin_2_BN,  true, DSP.GetMeasureInvertFlag(digPin_2_BN)));
  VERBOSE_CHECK(checkEqual(digPin_1, false, DSP.GetMeasureInvertFlag(digPin_1)));
  VERBOSE_CHECK(checkEqual(digPin_2,  true, DSP.GetMeasureInvertFlag(digPin_2)));
  VERBOSE(DSP.Stop(digPin_1_AP+digPin_2_AP));

  VERBOSE(DSP.Start(digPin_1_BN+digPin_2_BN)); // start BN pins
  VERBOSE_CHECK(checkEqual(digPin_1_AP, false, DSP.GetMeasureInvertFlag(digPin_1_AP)));
  VERBOSE_CHECK(checkEqual(digPin_1_AN, false, DSP.GetMeasureInvertFlag(digPin_1_AN)));
  VERBOSE_CHECK(checkEqual(digPin_1_BP, false, DSP.GetMeasureInvertFlag(digPin_1_BP)));
  VERBOSE_CHECK(checkEqual(digPin_1_BN, false, DSP.GetMeasureInvertFlag(digPin_1_BN)));
  VERBOSE_CHECK(checkEqual(digPin_2_AP,  true, DSP.GetMeasureInvertFlag(digPin_2_AP)));
  VERBOSE_CHECK(checkEqual(digPin_2_AN,  true, DSP.GetMeasureInvertFlag(digPin_2_AN)));
  VERBOSE_CHECK(checkEqual(digPin_2_BP,  true, DSP.GetMeasureInvertFlag(digPin_2_BP)));
  VERBOSE_CHECK(checkEqual(digPin_2_BN,  true, DSP.GetMeasureInvertFlag(digPin_2_BN)));
  VERBOSE_CHECK(checkEqual(digPin_1, false, DSP.GetMeasureInvertFlag(digPin_1)));
  VERBOSE_CHECK(checkEqual(digPin_2,  true, DSP.GetMeasureInvertFlag(digPin_2)));
  VERBOSE(DSP.Stop(digPin_1_BN+digPin_2_BN));

  VERBOSE(DSP.Start(digPin_1+digPin_2)); // start all pins
  VERBOSE_CHECK(checkEqual(digPin_1_AP, false, DSP.GetMeasureInvertFlag(digPin_1_AP)));
  VERBOSE_CHECK(checkEqual(digPin_1_AN, false, DSP.GetMeasureInvertFlag(digPin_1_AN)));
  VERBOSE_CHECK(checkEqual(digPin_1_BP, false, DSP.GetMeasureInvertFlag(digPin_1_BP)));
  VERBOSE_CHECK(checkEqual(digPin_1_BN, false, DSP.GetMeasureInvertFlag(digPin_1_BN)));
  VERBOSE_CHECK(checkEqual(digPin_2_AP,  true, DSP.GetMeasureInvertFlag(digPin_2_AP)));
  VERBOSE_CHECK(checkEqual(digPin_2_AN,  true, DSP.GetMeasureInvertFlag(digPin_2_AN)));
  VERBOSE_CHECK(checkEqual(digPin_2_BP,  true, DSP.GetMeasureInvertFlag(digPin_2_BP)));
  VERBOSE_CHECK(checkEqual(digPin_2_BN,  true, DSP.GetMeasureInvertFlag(digPin_2_BN)));
  VERBOSE_CHECK(checkEqual(digPin_1, false, DSP.GetMeasureInvertFlag(digPin_1)));
  VERBOSE_CHECK(checkEqual(digPin_2,  true, DSP.GetMeasureInvertFlag(digPin_2)));
  VERBOSE(DSP.Stop(digPin_1+digPin_2));
  VERBOSE(DSP.Disconnect(digPin_1_AP+digPin_2_BN, DSP_TO_DUT));
  VERBOSE(DSP.DeleteWaveform("MeasureInvertFlagWave"));

  // ------------------------------------------------------------------
  subTestHeader("InvalidMeasureValue");
  VERBOSE(DSP.Initialize(allPins)); // unprepare all pins
  VERBOSE(DSP.DisableTimeDomainCalibration(allPins));
  FloatM1D expectedInvalidMeasureValue(allPins.GetNumPins(), UTL_FAIL_VALUE);
  // PinM
  VERBOSE(DSP.SetInvalidMeasureValue(digPin_1_AP, 1111.1));
  VERBOSE_CHECK(checkClose(digPin_1, 1111.1, DSP.GetInvalidMeasureValue(digPin_1), delta));
  VERBOSE_CHECK(checkClose(allPins-digPin_1, UTL_FAIL_VALUE, DSP.GetInvalidMeasureValue(allPins-digPin_1), delta));
  // PinML
  double dval(123.456);
  FloatM2D dataExpected(allChannelsDig.GetNumPins(), 5, UTL_FAIL_VALUE);
  for (int idx(1); idx < allChannelsDig.GetNumPins(); ++idx) {
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      expectedInvalidMeasureValue[sItr.GetValue()][idx] = dval;
      dataExpected[sItr.GetValue()][idx] = dval;
    }
    dval *= 1.2;
  }
  VERBOSE(DSP.SetInvalidMeasureValue(allChannelsDig, expectedInvalidMeasureValue));
  VERBOSE_CHECK(checkClose(allChannelsDig, expectedInvalidMeasureValue, DSP.GetInvalidMeasureValue(allChannelsDig), delta));

  subTestHeader("InvalidMeasureValue with ReadWaveform");
  VERBOSE(DSP.DefineWaveform("MyWaveform", allChannelsDig));
  VERBOSE(DSP.SetPoints("MyWaveform", 5));
  FloatM2D data;
  VERBOSE(DSP.ReadWaveform("MyWaveform", allChannelsDig, data, FloatM(UTL_VOID)));
  VERBOSE_CHECK(checkClose(allChannelsDig, dataExpected, data, delta));

  // cleanup
  VERBOSE(DSP.SetInvalidMeasureValue(allPins, UTL_FAIL_VALUE));
  VERBOSE_CHECK(checkClose(allPins, UTL_FAIL_VALUE, DSP.GetInvalidMeasureValue(allPins), delta));
  VERBOSE(DSP.DeleteWaveform("MyWaveform"));

  // ------------------------------------------------------------------
  subTestHeader("UTP Averaging at limits");
  VERBOSE(DSP.DefineWaveform("TestUTPWave", allPins));
  VERBOSE(DSP.SetSampleRate("TestUTPWave", 300e6));
  VERBOSE(DSP.SetPoints("TestUTPWave", 1024));
  VERBOSE(DSP.SetUTPAveraging("TestUTPWave", 1));
  VERBOSE(DSP.Select("TestUTPWave", allPins));
  VERBOSE(DSP.Prepare());
  VERBOSE_CHECK(checkEqual(allPins, 1, DSP.GetUTPAveraging("TestUTPWave")));
  CHECK_REGISTER(allPins, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 1-1);
  VERBOSE(DSP.DeleteWaveform("TestUTPWave"));

  VERBOSE(DSP.DefineWaveform("TestUTPWave", allPins));
  VERBOSE(DSP.SetSampleRate("TestUTPWave", 300e6));
  VERBOSE(DSP.SetPoints("TestUTPWave", 1024));
  VERBOSE(DSP.SetUTPAveraging("TestUTPWave", 512));
  VERBOSE(DSP.Select("TestUTPWave", allPins));
  VERBOSE(DSP.Prepare());
  VERBOSE_CHECK(checkEqual(allPins, 512, DSP.GetUTPAveraging("TestUTPWave")));
  CHECK_REGISTER(allPins, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 512-1);
  VERBOSE(DSP.DeleteWaveform("TestUTPWave"));

  // ------------------------------------------------------------------------------------------
  //subTestHeader("InvalidMeasureValue with Sequence");

  // ------------------------------------------------------------------
  subTestHeader("UTP Averaging in Sequence");
  VERBOSE(DSP.DefineWaveform("ArbWave1", allPins));
  VERBOSE(DSP.DefineWaveform("ArbWave2", allPins));
  VERBOSE(DSP.DefineWaveform("ArbWave3", allPins));
  VERBOSE(DSP.DefineWaveform("ArbWave4", allPins));
  VERBOSE(DSP.DefineSequence("Sequence1", allPins));
  VERBOSE(DSP.SetSampleRate("Sequence1", 300e6));
  VERBOSE(DSP.SetPoints("ArbWave1", 1024));
  VERBOSE(DSP.SetPoints("ArbWave2", 1024));
  VERBOSE(DSP.SetPoints("ArbWave3", 1024));
  VERBOSE(DSP.SetPoints("ArbWave4", 1024));
  VERBOSE(DSP.SetUTPAveraging("ArbWave1", 8));
  VERBOSE(DSP.SetUTPAveraging("ArbWave2", 32));
  VERBOSE(DSP.SetUTPAveraging("ArbWave3", 64));
  VERBOSE(DSP.SetUTPAveraging("ArbWave4", 512));

  DSPSequenceSetupStruct settings1("ArbWavelet1", "ArbWave1");
  DSPSequenceSetupStruct settings2("ArbWavelet2", "ArbWave2");
  DSPSequenceSetupStruct settings3("ArbWavelet3", "ArbWave3");
  DSPSequenceSetupStruct settings4("ArbWavelet4", "ArbWave4");
  VERBOSE(DSP.AddWavelet("Sequence1", settings1));
  VERBOSE(DSP.AddWavelet("Sequence1", settings2));
  VERBOSE(DSP.AddWavelet("Sequence1", settings3));
  VERBOSE(DSP.AddWavelet("Sequence1", settings4));

  VERBOSE(DSP.Select("Sequence1", allPins));
  VERBOSE(setExtendedValidation(true));
  NEGATIVE(DSP.Prepare());
  VERBOSE(setExtendedValidation(false));
  VERBOSE(DSP.Initialize(allPins)); // unprepare all pins
  VERBOSE(DSP.Select("Sequence1", allPins));
  VERBOSE(DSP.Prepare());

  VERBOSE_CHECK(checkEqual(allPins, 8,   DSP.GetUTPAveraging("ArbWave1")));
  VERBOSE_CHECK(checkEqual(allPins, 32,  DSP.GetUTPAveraging("ArbWave2")));
  VERBOSE_CHECK(checkEqual(allPins, 64,  DSP.GetUTPAveraging("ArbWave3")));
  VERBOSE_CHECK(checkEqual(allPins, 512, DSP.GetUTPAveraging("ArbWave4")));
  VERBOSE_CHECK(checkEqual(4, DSP.GetWaveletCount("Sequence1")));
  CHECK_REGISTER(allPins, LOOP_CNT, LOOP_CNT_CNT, LOOP_CNT_CNT_OFFSET, 0x4);
  CHECK_REGISTER(allPins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 1024);

  // Clean up for next test
  VERBOSE(DSP.DeleteSequence("Sequence1"));
  VERBOSE(DSP.DeleteWaveform("ArbWave1"));
  VERBOSE(DSP.DeleteWaveform("ArbWave2"));
  VERBOSE(DSP.DeleteWaveform("ArbWave3"));
  VERBOSE(DSP.DeleteWaveform("ArbWave4"));
  VERBOSE(DSP.Initialize(allPins)); // unprepare all pins
}

namespace {
  unsigned const points(16*4 + 5);
  unsigned const numWavelets(5);
  FloatM2D dataM2DLoaded; // (allDspPins.GetNumPins(), points * numWavelets)

  double convertAdcInt2Double(int ival) {
    static double const lsb(MEMDAT_DAT_LSB);
    return static_cast<double>(ival) * lsb;
  }
}
TEST(WaveformMeasureLoadMEMDAT)
{
  PrintTestName();
  PinML allPins("allDspPins");
  PinML allDigpPins("allDigP");

  // load sequence to MEMDAT
  unsigned const pointsMod16Up((points +0xF) & ~0xF); // whole blocks of 16 words
  unsigned const numData(pointsMod16Up * numWavelets);
  unsigned const SMP_ADR_ADR_HALF_SIM(0x8000); // dig sim memory half point reserved for 2nd channel (lower half reserved for 1st channel)
  int const numDigpPins(allDigpPins.GetNumPins());
  int dataBad(0x7FFFFF);
  dataM2DLoaded.Resize(allPins.GetNumPins(), points * numWavelets);
  dataM2DLoaded.SetUnits("V");
  Cosmos::ArrayOfInt rawData(numData);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  utl_IPinML ipins(UTL_GetInternalPinML(allDigpPins));
  for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
    SITE site(sItr.GetValue());
    FloatS2DRef dataS2D(dataM2DLoaded[site]);
    int data((site % 2) ? 3 : -2);
    int const step((site % 2) ? 10 : -10);
    for (int pdx(0); pdx < numDigpPins; pdx += 2) {
      utl_PinSRec const &pinSrec(ipins.GetFilteredPinRec(sItr.GetValue(), pdx));
      if (pinSrec.Valid()) {
//        std::cout<<"rawData size="<<rawData.size()<<" pdx="<<pdx<<" pin="<<pinSrec.GetPinName()<<" SITE_"<<site<<" rsrc="<<pinSrec.GetResourceName()<<" ch="<<pinSrec.GetBoardChannel()<<" adr=0x"<<std::hex<<((pinSrec.GetBoardChannel() % 2) ? SMP_ADR_ADR_HALF_SIM : SMP_ADR_ADR_RESET)<<std::dec;
        // This loop relies on the pin order thanks to allDspPins=allDigP+allDigN with allDigP=1ap+1bp+2ap+2bp...
        for (int idx(0), jdx(0); idx < rawData.size(); ++idx, data += step) {
          if (idx % pointsMod16Up >= points) {
            rawData[idx] = dataBad;
            --dataBad;
          }
          else {
            double const datal(convertAdcInt2Double(data));
            rawData[idx] = data;
            dataS2D[pdx                  ][jdx] = datal; // ap
            dataS2D[pdx + 1              ][jdx] = datal; // bp
            dataS2D[pdx     + numDigpPins][jdx] = datal; // an
            dataS2D[pdx + 1 + numDigpPins][jdx] = datal; // bn
            ++jdx;
          }
//          if (!(idx % pointsMod16Up) && idx)
//            std::cout<<" ---";
//          if (!(idx % 16))
//            std::cout<<std::endl<<std::setw(5)<<std::setfill(' ')<<idx<<":";
//          std::cout<<" "<<std::setw(8)<<std::setfill(' ')<<std::hex<<rawData[idx]<<std::dec;
        }
//        std::cout<<std::endl;

        reg.setResource(pinSrec.GetTesterBusResourceItem());
        reg.write(MEMDAT_P, (pinSrec.GetBoardChannel() % 2) ? SMP_ADR_ADR_HALF_SIM : SMP_ADR_ADR_RESET);
        reg.dmaWrite(MEMDAT, rawData);
      }
    }
  }
//  DumpCapture(dataM2DLoaded, dataM2DLoaded);
}

// requires WaveformMeasureLoadMEMDAT
TEST(WaveformMeasure)
{
  PrintTestName();
  PinML allPins("allDspPins");
  PinM pin1a(allPins[0]);
  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
  int numberOfLoops(isGcov() ? 2 : 1); // if Gcov, run both threaded and serial
  for (int idx(0); idx < numberOfLoops; ++idx) {
    if (idx == 1) VERBOSE(cap->setS("Hw.PRISM.DIG.execCmd", "digDebugFlags=0x3")); // force serial with cal disabled

    VERBOSE(DSP.Initialize(allPins)); // unprepare all pins
  
    // ------------------------------------------------------------------
    VERBOSE(DSP.DefineWaveform("MyWaveform", allPins));
    unsigned const pointsMod16(points & ~0xF);
    VERBOSE(DSP.SetPoints("MyWaveform", pointsMod16));
    VERBOSE(DSP.SetRange("MyWaveform", 0.8));
    VERBOSE(DSP.SetSampleRate("MyWaveform", 300e6));
    VERBOSE(DSP.DisableTimeDomainCalibration(allPins));
    VERBOSE(DSP.Select("MyWaveform", allPins));
    VERBOSE(DSP.Prepare());
  
    {
      subTestHeader("ReadWaveform all mod16 points");
      FloatM2D dataM2DExpected(dataM2DLoaded);
      dataM2DExpected.Resize(allPins.GetNumPins(), pointsMod16);
      FloatM1D dataM1DExpected(dataM2DExpected[0]);
      // PinM
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.Start(allPins));
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], dataM1D, FloatM1D(UTL_VOID))); // 1ap
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[1], dataM1D, FloatM1D(UTL_VOID))); // 1bp: same channel thus same data
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, FloatM2D &, FloatM2D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, dataM2D, FloatM2D(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
    {
      subTestHeader("ReadWaveform offset count mod16 points");
      // PinM
      // non Mod 16 offset and count
      FloatM1D dataM1DExpected1(dataM2DLoaded[0].Slice(13, 13 + 5 - 1));
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], 13, 5, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected1, dataM1D, delta));
  
      // Mod 16 offset and count
      FloatM1D dataM1DExpected2(dataM2DLoaded[0].Slice(32, 32 + 20 - 1));
      dataM1D = UTL_VOID;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], 32, 20, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected2, dataM1D, delta));
  
      // PinML
      // Mod 16 offset and non Mod 16 count
      FloatM2D dataM2DExpected1(allPins.GetNumPins(), 23);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected1.SetValue(pdx, dataM2DLoaded[pdx].Slice(16, 16 + 22));
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, UnsignedM1D(allPins.GetNumPins(), 16), UnsignedM1D(allPins.GetNumPins(), 23), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected1, dataM2D, delta));
  
      // non Mod 16 offset and Mod 16 count
      FloatM2D dataM2DExpected2(allPins.GetNumPins(), 16);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected2.SetValue(pdx, dataM2DLoaded[pdx].Slice(8, 8 + 15));
      dataM2D = UTL_VOID;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM2D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, UnsignedM1D(allPins.GetNumPins(), 8), UnsignedM1D(allPins.GetNumPins(), 16), dataM2D, FloatM2D(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected2, dataM2D, delta));
    }
  
    VERBOSE(DSP.SetPoints("MyWaveform", points));
    VERBOSE(DSP.Select("MyWaveform", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("ReadWaveform all non mod16 points");
      FloatM2D dataM2DExpected(dataM2DLoaded);
      dataM2DExpected.Resize(allPins.GetNumPins(), points);
      FloatM1D dataM1DExpected(dataM2DExpected[0]);
      // PinM
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], dataM1D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
    {
      subTestHeader("ReadWaveform offset count non mod16 points");
      // PinM
      // non Mod 16 offset and count
      FloatM1D dataM1DExpected1(dataM2DLoaded[0].Slice(22, 22 + 35 - 1));
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], 22, 35, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected1, dataM1D, delta));
  
      // Mod 16 offset and count
      FloatM1D dataM1DExpected2(dataM2DLoaded[0].Slice(16, 16 + 32 - 1));
      dataM1D = UTL_VOID;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], 16, 32, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected2, dataM1D, delta));
  
      // PinML
      // non Mod 16 offset and count
      FloatM2D dataM2DExpected1(allPins.GetNumPins(), 46);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected1.SetValue(pdx, dataM2DLoaded[pdx].Slice(20, 20 + 45));
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, UnsignedM1D(allPins.GetNumPins(), 20), UnsignedM1D(allPins.GetNumPins(), 46), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected1, dataM2D, delta));
  
      // Mod 16 offset and count
      FloatM2D dataM2DExpected2(allPins.GetNumPins(), 16);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected2.SetValue(pdx, dataM2DLoaded[pdx].Slice(32, 32 + 15));
      dataM2D = UTL_VOID;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM2D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, UnsignedM1D(allPins.GetNumPins(), 32), UnsignedM1D(allPins.GetNumPins(), 16), dataM2D, FloatM2D(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected2, dataM2D, delta));
    }
  
    {
      subTestHeader("ReadWaveform all oversize buffer");
      // PinM
      FloatM2D dataM2DExpected(dataM2DLoaded);
      dataM2DExpected.Resize(allPins.GetNumPins(), points, UTL_FAIL_VALUE);
      dataM2DExpected.Resize(allPins.GetNumPins(), points + 17, UTL_FAIL_VALUE);
      FloatM1D dataM1DExpected(dataM2DExpected[0]);
      dataM1DExpected.Resize(dataM1DExpected.GetSize() - 3, UTL_FAIL_VALUE);
      FloatM1D dataM1D(dataM1DExpected.GetSize());
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], dataM1D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2D(dataM2DExpected.GetSize(2), dataM2DExpected.GetSize(1));
      // ReadWaveform(StringS, PinML, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
    {
      subTestHeader("ReadWaveform offset count all oversize buffer");
      // PinM
      FloatM1D dataM1DExpected(dataM2DLoaded[0].Slice(22, 22 + 35 - 1));
      dataM1DExpected.Resize(dataM1DExpected.GetSize() + 50, UTL_FAIL_VALUE);
      FloatM1D dataM1D(dataM1DExpected.GetSize());
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], 22, 35, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2DExpected(allPins.GetNumPins(), 46 + 18);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx) {
        FloatM1D dataM1D(dataM2DLoaded[pdx].Slice(20, 20 + 45));
        dataM1D.Resize(dataM1D.GetSize() + 18, UTL_FAIL_VALUE);
        dataM2DExpected.SetValue(pdx, dataM1D);
      }
      FloatM2D dataM2D(dataM2DExpected.GetSize(2), dataM2DExpected.GetSize(1));
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, UnsignedM1D(allPins.GetNumPins(), 20), UnsignedM1D(allPins.GetNumPins(), 46), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    VERBOSE(DSP.SetRange("MyWaveform", 0.3));
    VERBOSE(DSP.Select("MyWaveform", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("ReadWaveform range");
      FloatM2D dataM2DExpected(dataM2DLoaded * 1.0);
      dataM2DExpected.Resize(allPins.GetNumPins(), points);
      FloatM1D dataM1DExpected(dataM2DExpected[0]);
      // PinM
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], dataM1D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    VERBOSE(DSP.SetRange("MyWaveform", 0.02));
    VERBOSE(DSP.Select("MyWaveform", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("ReadWaveform offset count range");
      // PinM
      FloatM1D dataM1DExpected(dataM2DLoaded[0].Slice(21, 21 + 34 - 1) * 0.2);
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], 21, 34, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2DExpected(allPins.GetNumPins(), 47);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected.SetValue(pdx, dataM2DLoaded[pdx].Slice(18, 18 + 47 - 1) * 0.2);
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, UnsignedM1D(allPins.GetNumPins(), 18), UnsignedM1D(allPins.GetNumPins(), 47), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
  
    VERBOSE(DSP.SetRange("MyWaveform", 2.0));
    VERBOSE(DSP.SetUTPAveraging("MyWaveform", 3));
    VERBOSE(DSP.Select("MyWaveform", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("ReadWaveform UTP Averaging");
      FloatM2D dataM2DExpected(dataM2DLoaded * 2.0 / 3.0);
      dataM2DExpected.Resize(allPins.GetNumPins(), points);
      FloatM1D dataM1DExpected(dataM2DExpected[0]);
      // PinM
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], dataM1D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    VERBOSE(DSP.SetUTPAveraging("MyWaveform", 7));
    VERBOSE(DSP.Select("MyWaveform", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("ReadWaveform offset count UTP Averaging");
      // PinM
      UnsignedM offsetM(21), countM(34); // also test non scalar offset and count
      offsetM[ActiveSites.Begin().GetValue()] = 18;
      countM[ActiveSites.Begin().GetValue()] = 20;
      FloatM1D dataM1DExpected(dataM2DLoaded[0].Slice(21, 21 + 34 - 1) * 2.0 / 7.0);
      dataM1DExpected[ActiveSites.Begin().GetValue()] = UTL_FAIL_VALUE;
      dataM1DExpected[ActiveSites.Begin().GetValue()].Slice(0, 20 - 1) = dataM2DLoaded[ActiveSites.Begin().GetValue()][0].Slice(18, 18 + 20 - 1) * 2.0 / 7.0;
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], offsetM, countM, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2DExpected(allPins.GetNumPins(), 47);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected.SetValue(pdx, dataM2DLoaded[pdx].Slice(18, 18 + 47 - 1) * 2.0 / 7.0);
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, UnsignedM1D(allPins.GetNumPins(), 18), UnsignedM1D(allPins.GetNumPins(), 47), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    {
      subTestHeader("ReadWaveform Incomplete capture");
      VERBOSE(DSP.SetUTPAveraging("MyWaveform", 3));
      VERBOSE(DSP.Select("MyWaveform", allPins));
      VERBOSE(DSP.Prepare());
      VERBOSE(DSP.Start(allPins));
      // channel 1: incomplete capture
      // channel 2: no capture
      // channel 3: no capture due to incomplete utpavg
      FloatM2D dataM2DExpected(dataM2DLoaded);
      dataM2DExpected.Resize(allPins.GetNumPins(), points);
      bool isFirst[9] {false};
      for (unsigned idx(1); idx <= 3; ++idx)
        isFirst[idx] = true;
      SITE site(ActiveSites.Begin().GetValue());
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx) {
        int channel(allPins[pdx].GetSlotChannel()[site]);
        if (isFirst[channel]) {
          if (1 == channel)
            VERBOSE(regWrite(allPins[pdx], SMP_LEN_ACTUAL, SMP_LEN_ACTUAL_LEN, SMP_LEN_ACTUAL_LEN_OFFSET, 5)); // only 5 samples captured
          if (2 == channel)
            VERBOSE(regWrite(allPins[pdx], SMP_LEN_ACTUAL, SMP_LEN_ACTUAL_LEN, SMP_LEN_ACTUAL_LEN_OFFSET, 0)); // no capture
          if (3 == channel)
            VERBOSE(regWrite(allPins[pdx], NUM_AVG_ACTUAL, NUM_AVG_ACTUAL_DAT, NUM_AVG_ACTUAL_DAT_OFFSET, 1)); // only 2 utpavg captured
          isFirst[channel] = false;
        }
        FloatM1D dataM1DExpected(dataM2DExpected[pdx]);
        switch (channel) {
        case 1:
          dataM1DExpected = UTL_FAIL_VALUE;
          dataM1DExpected.Slice(0, 4) = dataM2DLoaded[0].Slice(0, 4) * 2.0 / 3.0;
          dataM2DExpected.SetValue(pdx, dataM1DExpected);
          break;
        case 2:
        case 3:
          dataM1DExpected = UTL_FAIL_VALUE;
          dataM2DExpected.SetValue(pdx, dataM1DExpected);
          break;
        default:
          dataM2DExpected.SetValue(pdx, dataM1DExpected * 2.0 / 3.0);
          break;
        }
      }
  
      FloatM2D dataM2D;
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
  
      // incomplete capture outside of requested (offset, offset+count)
      FloatM1D dataM1DExpected(10, UTL_FAIL_VALUE);
      FloatM1D dataM1D(dataM1DExpected.GetSize());
      VERBOSE(DSP.ReadWaveform("MyWaveform", allPins[0], 5, 10, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
    }
  
    VERBOSE(DSP.Stop(allPins));
    VERBOSE(DSP.DeleteWaveform("MyWaveform"));
    if (idx == 1) VERBOSE(cap->setS("Hw.PRISM.DIG.execCmd", "digDebugFlags=0x1")); // reset to default
  }
}

// requires WaveformMeasureLoadMEMDAT
TEST(SequenceMeasure)
{
  PrintTestName();
  PinML allPins("allDspPins");
  PinM pin1a(allPins[0]);
  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
  int numberOfLoops(isGcov() ? 2 : 1); // if Gcov, run both threaded and serial
  for (int idx(0); idx < numberOfLoops; ++idx) {
    if (idx == 1) VERBOSE(cap->setS("Hw.PRISM.DIG.execCmd", "digDebugFlags=0x3")); // force serial with cal disabled

    VERBOSE(DSP.Initialize(allPins)); // unprepare all pins
  
    {
      subTestHeader("Read Sequence all mod16 points");
      // PinML
      {
        VERBOSE(DSP.DefineSequence("MySequence", allPins));
        VERBOSE(DSP.SetRange("MySequence", 0.8));
        VERBOSE(DSP.SetSampleRate("MySequence", 300e6));
        for (unsigned idx(0); idx < 2; ++idx) {
          std::ostringstream stm;
          stm << "MyWaveform" << idx;
          StringS waveform(stm.str().c_str());
          VERBOSE(DSP.DefineWaveform(waveform, allPins));
          VERBOSE(DSP.SetPoints(waveform, 32));
          VERBOSE(DSP.AddWavelet("MySequence", DSPSequenceSetupStruct(waveform, waveform)));
        }
        VERBOSE(DSP.DisableTimeDomainCalibration(allPins));
        VERBOSE(DSP.Select("MySequence", allPins));
        VERBOSE(DSP.Prepare());
        VERBOSE(DSP.Start(allPins));
        FloatM2D dataM2DExpected(allPins.GetNumPins(), 64);
        for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx) {
          FloatM1D dataM1D(64);
          for (int idx(0); idx < 64; idx += 32) {
            dataM1D.Slice(idx, idx + 32 - 1) = dataM2DLoaded[pdx].Slice(idx, idx + 32 - 1);
          }
          dataM2DExpected.SetValue(pdx, dataM1D);
        }
        FloatM2D dataM2D;
        // ReadWaveform(StringS, PinML, FloatM2D &, FloatM2D)
        VERBOSE(DSP.ReadWaveform("MySequence", allPins, dataM2D, FloatM2D(UTL_VOID)));
        VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
        VERBOSE(DSP.DeleteSequence("MySequence"));
        for (unsigned idx(0); idx < 2; ++idx) {
          std::ostringstream stm;
          stm << "MyWaveform" << idx;
          VERBOSE(DSP.DeleteWaveform(stm.str().c_str()));
        }
      }
  
      // ------------------------------------------------------------------
      unsigned const pointsMod16(points & ~0xF);
      VERBOSE(DSP.DefineSequence("MySequence", allPins));
      VERBOSE(DSP.SetRange("MySequence", 0.8));
      VERBOSE(DSP.SetSampleRate("MySequence", 300e6));
      for (unsigned idx(0); idx < 5; ++idx) {
        std::ostringstream stm;
        stm << "MyWaveform" << idx;
        StringS waveform(stm.str().c_str());
        VERBOSE(DSP.DefineWaveform(waveform, allPins));
        VERBOSE(DSP.SetPoints(waveform, pointsMod16));
        VERBOSE(DSP.AddWavelet("MySequence", DSPSequenceSetupStruct(waveform, waveform)));
      }
      VERBOSE(DSP.DisableTimeDomainCalibration(allPins));
      VERBOSE(DSP.Select("MySequence", allPins));
      VERBOSE(DSP.Prepare());
  
      unsigned const length(pointsMod16 * numWavelets);
      FloatM2D dataM2DExpected(allPins.GetNumPins(), length);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx) {
        FloatM1D dataM1D(length);
        for (int idx(0), jdx(0); idx < length; idx += pointsMod16, jdx += pointsMod16) {
          dataM1D.Slice(idx, idx + pointsMod16 - 1) = dataM2DLoaded[pdx].Slice(jdx, jdx + pointsMod16 - 1);
        }
        dataM2DExpected.SetValue(pdx, dataM1D);
      }
      FloatM1D dataM1DExpected(dataM2DExpected[0]);
      // PinM
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM1D)
      // not started
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[2], dataM1D, FloatM1D(UTL_VOID))); // 2ap
      VERBOSE_CHECK(checkClosePinM(allPins[2], FloatM1D(pointsMod16, UTL_FAIL_VALUE), dataM1D, delta));
      VERBOSE(DSP.Start(allPins));
      // TODO: Is this test necessary? what is it trying to test??
      //VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], dataM1D, FloatM1D(UTL_VOID)));
      //VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
      //VERBOSE(DSP.ReadWaveform("MySequence", allPins[1], dataM1D, FloatM1D(UTL_VOID))); // 1bp: same channel thus same data
      //VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      subTestHeader("Read Sequence offset count within wavelet mod16 points");
      // PinM
      // non Mod 16 offset and count
      FloatM1D dataM1DExpected1(dataM1DExpected.Slice(13, 13 + 5 - 1));
      dataM1D = UTL_VOID;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], 13, 5, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected1, dataM1D, delta));
      // Mod 16 offset and count
      FloatM1D dataM1DExpected2(dataM1DExpected.Slice(32, 32 + 20 - 1));
      dataM1D = UTL_VOID;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], 32, 20, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected2, dataM1D, delta));
  
      // PinML
      // Mod 16 offset and non Mod 16 count
      FloatM2D dataM2DExpected1(allPins.GetNumPins(), 23);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected1.SetValue(pdx, dataM2DExpected[pdx].Slice(16, 16 + 22));
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, UnsignedM1D(allPins.GetNumPins(), 16), UnsignedM1D(allPins.GetNumPins(), 23), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected1, dataM2D, delta));
  
      // non Mod 16 offset and Mod 16 count
      FloatM2D dataM2DExpected2(allPins.GetNumPins(), 16);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected2.SetValue(pdx, dataM2DExpected[pdx].Slice(8, 8 + 15));
      dataM2D = UTL_VOID;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM2D)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, UnsignedM1D(allPins.GetNumPins(), 8), UnsignedM1D(allPins.GetNumPins(), 16), dataM2D, FloatM2D(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected2, dataM2D, delta));
    }
  
    for (unsigned idx(0); idx < 5; ++idx) {
      std::ostringstream stm;
      stm << "MyWaveform" << idx;
      VERBOSE(DSP.SetPoints(stm.str().c_str(), points));
    }
    VERBOSE(DSP.Select("MySequence", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("Read Sequence all non mod16 points");
      // PinM
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], dataM1D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM2DLoaded[0], dataM1D, delta));
  
      // PinML
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DLoaded, dataM2D, delta));
    }
    {
      subTestHeader("Read Sequence offset count within wavelet non mod16 points");
      // PinM
      // non Mod 16 offset and count
      FloatM1D dataM1DExpected1(dataM2DLoaded[0].Slice(22, 22 + 35 - 1));
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], 22, 35, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected1, dataM1D, delta));
  
      // Mod 16 offset and count
      FloatM1D dataM1DExpected2(dataM2DLoaded[0].Slice(16, 16 + 32 - 1));
      dataM1D = UTL_VOID;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], 16, 32, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected2, dataM1D, delta));
  
      // PinML
      // non Mod 16 offset and count
      FloatM2D dataM2DExpected1(allPins.GetNumPins(), 46);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected1.SetValue(pdx, dataM2DLoaded[pdx].Slice(20, 20 + 45));
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, UnsignedM1D(allPins.GetNumPins(), 20), UnsignedM1D(allPins.GetNumPins(), 46), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected1, dataM2D, delta));
  
      // Mod 16 offset and count
      FloatM2D dataM2DExpected2(allPins.GetNumPins(), 16);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected2.SetValue(pdx, dataM2DLoaded[pdx].Slice(32, 32 + 15));
      dataM2D = UTL_VOID;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM2D)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, UnsignedM1D(allPins.GetNumPins(), 32), UnsignedM1D(allPins.GetNumPins(), 16), dataM2D, FloatM2D(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected2, dataM2D, delta));
    }
  
    {
      subTestHeader("Read Sequence all oversize buffer");
      // PinM
      FloatM1D dataM1DExpected(dataM2DLoaded[0]);
      dataM1DExpected.Resize(dataM1DExpected.GetSize() + 10, UTL_FAIL_VALUE);
      FloatM1D dataM1D(dataM1DExpected.GetSize());
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], dataM1D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2DExpected(dataM2DLoaded);
      dataM2DExpected.Resize(allPins.GetNumPins(), dataM2DLoaded.GetSize(1) + 15, UTL_FAIL_VALUE);
      FloatM2D dataM2D(dataM2DExpected.GetSize(2), dataM2DExpected.GetSize(1));
      // ReadWaveform(StringS, PinML, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
    {
      subTestHeader("Read Sequence offset count all oversize buffer");
      // PinM
      FloatM1D dataM1DExpected(dataM2DLoaded[0].Slice(22, 22 + 35 - 1));
      dataM1DExpected.Resize(dataM1DExpected.GetSize() + 50, UTL_FAIL_VALUE);
      FloatM1D dataM1D(dataM1DExpected.GetSize());
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], 22, 35, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2DExpected(allPins.GetNumPins(), 46 + 18);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx) {
        FloatM1D dataM1D(dataM2DLoaded[pdx].Slice(20, 20 + 45));
        dataM1D.Resize(dataM1D.GetSize() + 18, UTL_FAIL_VALUE);
        dataM2DExpected.SetValue(pdx, dataM1D);
      }
      FloatM2D dataM2D(dataM2DExpected.GetSize(2), dataM2DExpected.GetSize(1));
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, UnsignedM1D(allPins.GetNumPins(), 20), UnsignedM1D(allPins.GetNumPins(), 46), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    VERBOSE(DSP.SetRange("MySequence", 0.3));
    VERBOSE(DSP.Select("MySequence", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("Read Sequence range");
      FloatM2D dataM2DExpected(dataM2DLoaded * 1.0);
      dataM2DExpected.Resize(allPins.GetNumPins(), points);
      FloatM1D dataM1DExpected(dataM2DExpected[0]);
      // PinM
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], dataM1D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    VERBOSE(DSP.SetRange("MySequence", 0.02));
    VERBOSE(DSP.Select("MySequence", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("Read Sequence offset count range");
      // PinM
      FloatM1D dataM1DExpected(dataM2DLoaded[0].Slice(21, 21 + 34 - 1) * 0.2);
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], 21, 34, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2DExpected(allPins.GetNumPins(), 47);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected.SetValue(pdx, dataM2DLoaded[pdx].Slice(18, 18 + 46) * 0.2);
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, UnsignedM1D(allPins.GetNumPins(), 18), UnsignedM1D(allPins.GetNumPins(), 47), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    VERBOSE(DSP.SetRange("MySequence", 2.0));
    VERBOSE(DSP.SetUTPAveraging("MyWaveform0", 3));
    VERBOSE(DSP.Select("MySequence", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("Read Sequence UTP Averaging");
      FloatM2D dataM2DExpected(dataM2DLoaded * 2.0 / 3.0);
      dataM2DExpected.Resize(allPins.GetNumPins(), points);
      FloatM1D dataM1DExpected(dataM2DExpected[0]);
      // PinM
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, FloatM1D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], dataM1D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    VERBOSE(DSP.SetUTPAveraging("MyWaveform0", 7));
    VERBOSE(DSP.Select("MySequence", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("Read Sequence offset count UTP Averaging");
      // PinM
      UnsignedM offsetM(21), countM(34); // also test non scalar offset and count
      offsetM[ActiveSites.Begin().GetValue()] = 18;
      FloatM1D dataM1DExpected(dataM2DLoaded[0].Slice(21, 21 + 34 - 1) * 2.0 / 7.0);
      dataM1DExpected[ActiveSites.Begin().GetValue()].Slice(0, 34 - 1) = dataM2DLoaded[ActiveSites.Begin().GetValue()][0].Slice(18, 18 + 34 - 1) * 2.0 / 7.0;
      FloatM1D dataM1D;
      // ReadWaveform(StringS, PinM, UnsignedM, UnsignedM, FloatM1D &, FloatM1D)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], offsetM, countM, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2DExpected(allPins.GetNumPins(), 47);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected.SetValue(pdx, dataM2DLoaded[pdx].Slice(18, 18 + 46) * 2.0 / 7.0);
      FloatM2D dataM2D;
      // ReadWaveform(StringS, PinML, UnsignedM1D, UnsignedM1D, FloatM2D &, FloatM)
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, UnsignedM1D(allPins.GetNumPins(), 18), UnsignedM1D(allPins.GetNumPins(), 47), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    VERBOSE(DSP.SetUTPAveraging("MyWaveform0", 1));
    VERBOSE(DSP.Select("MySequence", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    {
      subTestHeader("Read Sequence offset count complete wavelet");
      // PinM
      FloatM1D dataM1DExpected(dataM2DLoaded[0].Slice(points, points * 2 - 1) * 2.0);
      FloatM1D dataM1D;
      // 2nd wavelet
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], points, points, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2DExpected(allPins.GetNumPins(), points);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected.SetValue(pdx, dataM2DLoaded[pdx].Slice(points * 2, points * 3 - 1) * 2.0);
      FloatM2D dataM2D;
      // 3rd wavelet
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, UnsignedM1D(allPins.GetNumPins(), points * 2), UnsignedM1D(allPins.GetNumPins(), points), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    {
      subTestHeader("Read Sequence offset count across wavelets");
      // PinM
      FloatM1D dataM1DExpected(dataM2DLoaded[0].Slice(points + 3, points * 3 + 7 - 1) * 2.0);
      FloatM1D dataM1D;
      // 2nd wavelet to 4th wavelet
      VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], points + 3, points * 2 - 3 + 7, dataM1D, FloatM1D(UTL_VOID)));
      VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
  
      // PinML
      FloatM2D dataM2DExpected(allPins.GetNumPins(), points * 2 + 19);
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx)
        dataM2DExpected.SetValue(pdx, dataM2DLoaded[pdx].Slice(18, points * 2 + 18 + 18) * 2.0);
      FloatM2D dataM2D;
      // 2nd wavelet to 4th wavelet
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, UnsignedM1D(allPins.GetNumPins(), 18), UnsignedM1D(allPins.GetNumPins(), points * 2 + 19), dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
    }
  
    {
      subTestHeader("ReadWaveform Incomplete capture");
      VERBOSE(DSP.SetUTPAveraging("MyWaveform0", 3));
      VERBOSE(DSP.Select("MySequence", allPins));
      VERBOSE(DSP.Prepare());
      VERBOSE(DSP.Start(allPins));
      // channel 1: incomplete capture on 1st wavelet
      // channel 2: no capture
      // channel 3: no capture due to incomplete utpavg on 1st wavelet
      // channel 4: incomplete: no capture on 4th wavelet
      // channel 5: incomplete capture on 3rd wavelet
      // channel 6: incomplete capture on 2nd wavelet due to incomplete utpavg 
      FloatM2D dataM2DExpected(dataM2DLoaded);
      bool isFirst[9] {false};
      for (unsigned idx(1); idx <= 6; ++idx)
        isFirst[idx] = true;
      SITE site(ActiveSites.Begin().GetValue());
      for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx) {
        int channel(allPins[pdx].GetSlotChannel()[site]);
        if (isFirst[channel]) {
          switch (channel) {
          case 1:
            VERBOSE(regWrite(allPins[pdx], LOOP_CNT_ACTUAL, LOOP_CNT_ACTUAL_CNT, LOOP_CNT_ACTUAL_CNT_OFFSET, 1)); // 1st wavelet
            VERBOSE(regWrite(allPins[pdx], SMP_LEN_ACTUAL, SMP_LEN_ACTUAL_LEN, SMP_LEN_ACTUAL_LEN_OFFSET, 5)); // only 5 samples captured
            break;
          case 2:
            VERBOSE(regWrite(allPins[pdx], LOOP_CNT_ACTUAL, LOOP_CNT_ACTUAL_CNT, LOOP_CNT_ACTUAL_CNT_OFFSET, 1)); // 1st wavelet
            VERBOSE(regWrite(allPins[pdx], SMP_LEN_ACTUAL, SMP_LEN_ACTUAL_LEN, SMP_LEN_ACTUAL_LEN_OFFSET, 0)); // no capture
            break;
          case 3:
            VERBOSE(regWrite(allPins[pdx], LOOP_CNT_ACTUAL, LOOP_CNT_ACTUAL_CNT, LOOP_CNT_ACTUAL_CNT_OFFSET, 1)); // 1st wavelet
            VERBOSE(regWrite(allPins[pdx], NUM_AVG_ACTUAL, NUM_AVG_ACTUAL_DAT, NUM_AVG_ACTUAL_DAT_OFFSET, 1)); // only 2 utpavg captured
            break;
          case 4:
            VERBOSE(regWrite(allPins[pdx], LOOP_CNT_ACTUAL, LOOP_CNT_ACTUAL_CNT, LOOP_CNT_ACTUAL_CNT_OFFSET, 4)); // 4th wavelet
            VERBOSE(regWrite(allPins[pdx], SMP_LEN_ACTUAL, SMP_LEN_ACTUAL_LEN, SMP_LEN_ACTUAL_LEN_OFFSET, 0)); // no capture
            break;
          case 5:
            VERBOSE(regWrite(allPins[pdx], LOOP_CNT_ACTUAL, LOOP_CNT_ACTUAL_CNT, LOOP_CNT_ACTUAL_CNT_OFFSET, 3)); // 3rd wavelet
            VERBOSE(regWrite(allPins[pdx], SMP_LEN_ACTUAL, SMP_LEN_ACTUAL_LEN, SMP_LEN_ACTUAL_LEN_OFFSET, 7)); // only 7 samples captured
            break;
          case 6:
            VERBOSE(regWrite(allPins[pdx], LOOP_CNT_ACTUAL, LOOP_CNT_ACTUAL_CNT, LOOP_CNT_ACTUAL_CNT_OFFSET, 2)); // 2nd wavelet
            VERBOSE(regWrite(allPins[pdx], NUM_AVG_ACTUAL, NUM_AVG_ACTUAL_DAT, NUM_AVG_ACTUAL_DAT_OFFSET, 0)); // only 1 utpavg captured
            break;
          default:
            break;
          }
          isFirst[channel] = false;
        }
        FloatM1D dataM1DExpected(dataM2DLoaded[pdx]);
        switch (channel) {
        case 1:
          dataM1DExpected = UTL_FAIL_VALUE;
          dataM1DExpected.Slice(0, 4) = dataM2DLoaded[pdx].Slice(0, 4) * 2.0 / 3.0;
          dataM2DExpected.SetValue(pdx, dataM1DExpected);
          break;
        case 2:
        case 3:
          dataM1DExpected = UTL_FAIL_VALUE;
          dataM2DExpected.SetValue(pdx, dataM1DExpected);
          break;
        case 4:
          dataM1DExpected = UTL_FAIL_VALUE;
          dataM1DExpected.Slice(0, points*3-1) = dataM2DLoaded[pdx].Slice(0, points*3-1) * 2.0 / 3.0;
          dataM2DExpected.SetValue(pdx, dataM1DExpected);
          break;
        case 5:
          dataM1DExpected = UTL_FAIL_VALUE;
          dataM1DExpected.Slice(0, points*2+6) = dataM2DLoaded[pdx].Slice(0, points*2+6) * 2.0 / 3.0;
          dataM2DExpected.SetValue(pdx, dataM1DExpected);
          break;
        case 6:
          dataM1DExpected = UTL_FAIL_VALUE;
          dataM1DExpected.Slice(0, points-1) = dataM2DLoaded[pdx].Slice(0, points-1) * 2.0 / 3.0;
          dataM2DExpected.SetValue(pdx, dataM1DExpected);
          break;
        default:
          dataM2DExpected.SetValue(pdx, dataM1DExpected * 2.0 / 3.0);
          break;
        }
      }
  
      FloatM2D dataM2D;
      VERBOSE(DSP.ReadWaveform("MySequence", allPins, dataM2D, FloatM(UTL_VOID)));
      VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));
  
      { // incomplete capture outside of requested (offset, offset+count)
        FloatM1D dataM1DExpected(10, UTL_FAIL_VALUE);
        FloatM1D dataM1D(dataM1DExpected.GetSize());
        VERBOSE(DSP.ReadWaveform("MySequence", allPins[0], 5, 10, dataM1D, FloatM1D(UTL_VOID)));
        VERBOSE_CHECK(checkClosePinM(allPins[0], dataM1DExpected, dataM1D, delta));
      }
      { // incomplete capture outside of requested (offset, offset+count)
        FloatM1D dataM1DExpected(points, UTL_FAIL_VALUE);
        FloatM1D dataM1D(dataM1DExpected.GetSize());
        VERBOSE(DSP.ReadWaveform("MySequence", digPin_6_AP, points, points, dataM1D, FloatM1D(UTL_VOID)));
        VERBOSE_CHECK(checkClosePinM(digPin_6_AP, dataM1DExpected, dataM1D, delta));
      }
    }
  
    VERBOSE(DSP.DeleteSequence("MySequence"));
    for (unsigned idx(0); idx < 5; ++idx) {
      std::ostringstream stm;
      stm << "MyWaveform" << idx;
      VERBOSE(DSP.DeleteWaveform(stm.str().c_str()));
    }
    if (idx == 1) VERBOSE(cap->setS("Hw.PRISM.DIG.execCmd", "digDebugFlags=0x1")); // reset to default
  }
}

double ranges[3] = {0.2, 1.0, 2.0};
double srates[2] = {10e6, 300e6};
// 3 ranges (1x, 2x, 10x)
// 2 samplerates (10MHz, 300MHz)
// 8 channels
// 64 data points
const double filtAryDbl[3][2][8][64] = {
    { // range = 10x
        // sample rate = 10MHz
        { {0.9988185634, 0, 0.9984402062, 0, 0.9980618491, 0, 0.997683492, 0, 0.9973051349, 0, 0.9969267778, 0, 0.9965484207, 0, 0.9961700636, 0, 0.9957917065, 0, 0.9954133494, 0, 0.9950349922, 0, 0.9946648491, 0, 0.9943587984, 0, 0.9940527476, 0, 0.9937466969, 0, 0.9934406462, 0, 0.9931381536, 0, 0.9928377472, 0, 0.9925373408, 0, 0.9922369344, 0, 0.9919597638, 0, 0.9918172091, 0, 0.9916746545, 0, 0.9915320998, 0, 0.9913895452, 0, 0.9912092349, 0, 0.9910098195, 0, 0.990810404, 0, 0.9906109885, 0, 0.9904421802, 0, 0.9904120519, 0, 0.9903819236, 0},
          {0.9986358057, 0, 0.9983228291, 0, 0.9980098524, 0, 0.9976968757, 0, 0.997383899, 0, 0.9970709223, 0, 0.9967579456, 0, 0.9964449689, 0, 0.9961319922, 0, 0.9958190155, 0, 0.9955060388, 0, 0.9952004424, 0, 0.9949524329, 0, 0.9947044234, 0, 0.9944564139, 0, 0.9942084044, 0, 0.9939503445, 0, 0.993686392, 0, 0.9934224395, 0, 0.993158487, 0, 0.9929106295, 0, 0.9927560182, 0, 0.9926014069, 0, 0.9924467956, 0, 0.9922921843, 0, 0.9921354034, 0, 0.9919775247, 0, 0.9918196459, 0, 0.9916617672, 0, 0.9915233178, 0, 0.9914729026, 0, 0.9914224873, 0},
          {0.9987343799, 0, 0.9983991079, 0, 0.9980638359, 0, 0.9977285639, 0, 0.997393292, 0, 0.99705802, 0, 0.996722748, 0, 0.996387476, 0, 0.996052204, 0, 0.995716932, 0, 0.99538166, 0, 0.9950558331, 0, 0.9948037042, 0, 0.9945515754, 0, 0.9942994466, 0, 0.9940473177, 0, 0.9938057855, 0, 0.9935704661, 0, 0.9933351467, 0, 0.9930998272, 0, 0.9928804246, 0, 0.9927532355, 0, 0.9926260464, 0, 0.9924988573, 0, 0.9923716682, 0, 0.9922264322, 0, 0.992072064, 0, 0.9919176958, 0, 0.9917633275, 0, 0.9916273621, 0, 0.9915747793, 0, 0.9915221965, 0},
          {1.000370088, 0, 1.000046241, 0, 0.9997223935, 0, 0.9993985464, 0, 0.9990746993, 0, 0.9987508522, 0, 0.9984270051, 0, 0.9981031579, 0, 0.9977793108, 0, 0.9974554637, 0, 0.9971316166, 0, 0.9968136897, 0, 0.9965419571, 0, 0.9962702245, 0, 0.9959984919, 0, 0.9957267594, 0, 0.9954965559, 0, 0.9952907007, 0, 0.9950848454, 0, 0.9948789902, 0, 0.9946895829, 0, 0.9945954664, 0, 0.9945013498, 0, 0.9944072332, 0, 0.9943131167, 0, 0.9941643498, 0, 0.9939879284, 0, 0.9938115071, 0, 0.9936350858, 0, 0.9934836428, 0, 0.9934453756, 0, 0.9934071084, 0},
          {0.9987218015, 0, 0.9983913521, 0, 0.9980609028, 0, 0.9977304534, 0, 0.997400004, 0, 0.9970695547, 0, 0.9967391053, 0, 0.9964086559, 0, 0.9960782066, 0, 0.9957477572, 0, 0.9954173078, 0, 0.9950962801, 0, 0.9948487675, 0, 0.994601255, 0, 0.9943537424, 0, 0.9941062298, 0, 0.9938748685, 0, 0.9936529766, 0, 0.9934310847, 0, 0.9932091928, 0, 0.9929937418, 0, 0.992815606, 0, 0.9926374702, 0, 0.9924593344, 0, 0.9922811986, 0, 0.9920909381, 0, 0.9918945421, 0, 0.9916981462, 0, 0.9915017503, 0, 0.9913307993, 0, 0.9912751391, 0, 0.9912194788, 0},
          {1.001846428, 0, 1.001532867, 0, 1.001219307, 0, 1.000905746, 0, 1.000592186, 0, 1.000278625, 0, 0.9999650644, 0, 0.9996515039, 0, 0.9993379433, 0, 0.9990243827, 0, 0.9987108222, 0, 0.9984087247, 0, 0.9981960715, 0, 0.9979834182, 0, 0.997770765, 0, 0.9975581117, 0, 0.9973440423, 0, 0.9971291426, 0, 0.9969142428, 0, 0.9966993431, 0, 0.9964954022, 0, 0.9963549515, 0, 0.9962145008, 0, 0.99607405, 0, 0.9959335993, 0, 0.9957993968, 0, 0.9956683561, 0, 0.9955373154, 0, 0.9954062747, 0, 0.9952940655, 0, 0.9952671812, 0, 0.9952402968, 0},
          {1.001493737, 0, 1.001167569, 0, 1.000841401, 0, 1.000515233, 0, 1.000189064, 0, 0.9998628959, 0, 0.9995367276, 0, 0.9992105592, 0, 0.9988843909, 0, 0.9985582226, 0, 0.9982320543, 0, 0.9979179599, 0, 0.9976980756, 0, 0.9974781914, 0, 0.9972583071, 0, 0.9970384229, 0, 0.9968046872, 0, 0.9965628304, 0, 0.9963209736, 0, 0.9960791168, 0, 0.9958555482, 0, 0.9957379323, 0, 0.9956203164, 0, 0.9955027005, 0, 0.9953850846, 0, 0.9952520743, 0, 0.9951112741, 0, 0.9949704738, 0, 0.9948296736, 0, 0.9947075099, 0, 0.9946697878, 0, 0.9946320658, 0},
          {1.004313536, 0, 1.003958528, 0, 1.00360352, 0, 1.003248512, 0, 1.002893503, 0, 1.002538495, 0, 1.002183487, 0, 1.001828479, 0, 1.001473471, 0, 1.001118462, 0, 1.000763454, 0, 1.000419258, 0, 1.000159429, 0, 0.9998995997, 0, 0.9996397704, 0, 0.999379941, 0, 0.9991461136, 0, 0.9989275309, 0, 0.9987089481, 0, 0.9984903654, 0, 0.9982864358, 0, 0.9981673982, 0, 0.9980483606, 0, 0.9979293229, 0, 0.9978102853, 0, 0.9976750684, 0, 0.9975316643, 0, 0.9973882603, 0, 0.9972448562, 0, 0.9971210869, 0, 0.9970862824, 0, 0.9970514779, 0},
        },
        // sample rate = 300MHz
        { {0.9988185634, 0, 0.988849885, 0, 0.9799202717, 0, 0.9819809384, 0, 0.972264766, 0, 0.9867966558, 0, 0.9756745689, 0, 0.9802029891, 0, 0.9875443678, 0, 0.9788942996, 0, 1.009564803, 0, 1.010449762, 0, 1.058214871, 0, 1.106303327, 0, 1.147667724, 0, 1.011601943, 0, 0.8110358797, 0, 0.8603441869, 0, 0.8946497464, 0, 0.9063382847, 0, 1.030672351, 0, 0.9907465666, 0, 1.003513765, 0, 1.041626265, 0, 1.033000321, 0, 1.061773053, 0, 1.110851432, 0, 0.9900815901, 0, 1.077930782, 0, 1.112821359, 0, 1.052241109, 0, 1.138290038, 0},
          {0.9986358057, 0, 0.9904882619, 0, 0.9823364349, 0, 0.9820878382, 0, 0.9771369224, 0, 0.9854230739, 0, 0.9796595832, 0, 0.9863832052, 0, 0.9872380835, 0, 0.9708300019, 0, 1.010126501, 0, 1.006855328, 0, 1.044538984, 0, 1.099323057, 0, 1.155234369, 0, 1.05639422, 0, 0.8439887025, 0, 0.8354699494, 0, 0.8986299119, 0, 0.8675901028, 0, 1.021705118, 0, 0.9756556352, 0, 0.9924884919, 0, 1.013531401, 0, 1.028694014, 0, 1.067788926, 0, 1.088291374, 0, 0.9644282925, 0, 1.064010157, 0, 1.087929548, 0, 1.062642196, 0, 1.073962726, 0},
          {0.9987343799, 0, 0.9902653852, 0, 0.9834517303, 0, 0.9839771887, 0, 0.9775614514, 0, 0.9852648409, 0, 0.984419146, 0, 0.9892118448, 0, 0.9896591278, 0, 0.9833156953, 0, 0.9988421361, 0, 1.028139619, 0, 1.043735769, 0, 1.101402431, 0, 1.133811078, 0, 1.024316078, 0, 0.8527537803, 0, 0.8520740484, 0, 0.8903980804, 0, 0.8689343341, 0, 1.018576273, 0, 0.9789058328, 0, 0.9871031099, 0, 0.9972009329, 0, 1.012994412, 0, 1.065036029, 0, 1.034322325, 0, 0.9984551941, 0, 1.025804561, 0, 1.095665364, 0, 0.9849363065, 0, 1.112356978, 0},
          {1.000370088, 0, 0.9916507707, 0, 0.9864389264, 0, 0.9881014231, 0, 0.9774043257, 0, 0.9888533119, 0, 0.9896732892, 0, 0.9892858133, 0, 0.9973347528, 0, 0.9631683868, 0, 1.013110007, 0, 1.0249138, 0, 1.04968649, 0, 1.098596074, 0, 1.150195407, 0, 1.026684551, 0, 0.8388549983, 0, 0.8417346999, 0, 0.8966098046, 0, 0.9014227661, 0, 0.9967529699, 0, 0.9902836846, 0, 0.9829249848, 0, 1.038760153, 0, 1.007919764, 0, 1.070720472, 0, 1.064222612, 0, 0.9888061726, 0, 1.047162503, 0, 1.084811331, 0, 1.050817513, 0, 1.079268649, 0},
          {0.9987218015, 0, 0.9903935415, 0, 0.9841116246, 0, 0.9805242361, 0, 0.9734333233, 0, 0.9845959073, 0, 0.9884197464, 0, 0.9808807376, 0, 0.9861518785, 0, 0.9655355469, 0, 1.008206293, 0, 1.016823149, 0, 1.045022709, 0, 1.10928877, 0, 1.130040903, 0, 1.009284021, 0, 0.8762972663, 0, 0.8438713671, 0, 0.8837404072, 0, 0.8835928805, 0, 1.014017064, 0, 0.9667132531, 0, 0.9962916173, 0, 1.041256335, 0, 0.9830342252, 0, 1.074204525, 0, 1.060003816, 0, 0.9852274262, 0, 1.078771326, 0, 1.050734851, 0, 1.037936515, 0, 1.103584913, 0},
          {1.001846428, 0, 0.9943683132, 0, 0.9878884539, 0, 0.9866638498, 0, 0.9833505317, 0, 0.9920410596, 0, 0.9893039762, 0, 0.9950955919, 0, 0.9891459133, 0, 0.9742205619, 0, 1.015121444, 0, 1.026052859, 0, 1.046672616, 0, 1.106000233, 0, 1.146700728, 0, 1.065518125, 0, 0.8578621354, 0, 0.8481380381, 0, 0.8809135608, 0, 0.8884581789, 0, 1.016784338, 0, 0.9820739403, 0, 0.9786238586, 0, 1.059818046, 0, 0.9809265062, 0, 1.050826167, 0, 1.069819101, 0, 0.9948941371, 0, 1.020193724, 0, 1.088793883, 0, 1.051107896, 0, 1.063466986, 0},
          {1.001493737, 0, 0.9937401594, 0, 0.986162988, 0, 0.9876224353, 0, 0.9818760502, 0, 0.9901431417, 0, 0.9921525666, 0, 0.986634087, 0, 0.9943894169, 0, 0.9807577685, 0, 1.006010655, 0, 1.030827043, 0, 1.050742134, 0, 1.126320774, 0, 1.134155411, 0, 1.038689976, 0, 0.8638446256, 0, 0.8249023502, 0, 0.9078901156, 0, 0.8857846083, 0, 1.020197826, 0, 0.9777909085, 0, 0.9943438909, 0, 1.058864756, 0, 1.008272564, 0, 1.0706567, 0, 1.063849799, 0, 0.9950642982, 0, 1.046138831, 0, 1.090984825, 0, 1.031791895, 0, 1.097168697, 0},
          {1.004313536, 0, 0.9954825009, 0, 0.9895284744, 0, 0.9899538033, 0, 0.9840516823, 0, 0.992909738, 0, 0.9923032864, 0, 0.9887344922, 0, 0.9946579435, 0, 0.9893180454, 0, 1.006142368, 0, 1.036698085, 0, 1.038230936, 0, 1.113262508, 0, 1.175991608, 0, 1.073888115, 0, 0.8469299029, 0, 0.8503864683, 0, 0.8948932678, 0, 0.9044240685, 0, 1.029738627, 0, 0.9688013615, 0, 1.008596, 0, 1.026819114, 0, 1.028574294, 0, 1.069702689, 0, 1.111495902, 0, 0.9876001799, 0, 1.048560478, 0, 1.119466388, 0, 1.017910684, 0, 1.133426806, 0},
        },
    },
    { // range = 2x
        // sample rate = 10MHz
        { {0.9988116106, 0, 0.9984242428, 0, 0.9980368751, 0, 0.9976495073, 0, 0.9972621396, 0, 0.9968747718, 0, 0.9964874041, 0, 0.9961000363, 0, 0.9957126686, 0, 0.9953253008, 0, 0.9949379331, 0, 0.9945560953, 0, 0.9942174067, 0, 0.9938787181, 0, 0.9935400296, 0, 0.993201341, 0, 0.9928595768, 0, 0.9925160094, 0, 0.9921724421, 0, 0.9918288747, 0, 0.9915057284, 0, 0.9913008917, 0, 0.9910960549, 0, 0.9908912181, 0, 0.9906863814, 0, 0.9904801879, 0, 0.9902733078, 0, 0.9900664278, 0, 0.9898595477, 0, 0.9896652222, 0, 0.9895277807, 0, 0.9893903391, 0},
          {0.9979744294, 0, 0.997623063, 0, 0.9972716967, 0, 0.9969203303, 0, 0.996568964, 0, 0.9962175977, 0, 0.9958662313, 0, 0.995514865, 0, 0.9951634986, 0, 0.9948121323, 0, 0.9944607659, 0, 0.9941137462, 0, 0.993800642, 0, 0.9934875377, 0, 0.9931744335, 0, 0.9928613293, 0, 0.992543765, 0, 0.9922235859, 0, 0.9919034067, 0, 0.9915832275, 0, 0.9912827173, 0, 0.9910961591, 0, 0.9909096009, 0, 0.9907230427, 0, 0.9905364846, 0, 0.9903193797, 0, 0.9900868176, 0, 0.9898542555, 0, 0.9896216933, 0, 0.9894113969, 0, 0.989301986, 0, 0.9891925752, 0},
          {0.9991176544, 0, 0.998777911, 0, 0.9984381676, 0, 0.9980984243, 0, 0.9977586809, 0, 0.9974189375, 0, 0.9970791941, 0, 0.9967394508, 0, 0.9963997074, 0, 0.996059964, 0, 0.9957202206, 0, 0.9953838433, 0, 0.9950737309, 0, 0.9947636185, 0, 0.9944535061, 0, 0.9941433937, 0, 0.9938378719, 0, 0.9935350415, 0, 0.993232211, 0, 0.9929293806, 0, 0.9926459459, 0, 0.99247488, 0, 0.9923038141, 0, 0.9921327482, 0, 0.9919616822, 0, 0.9917722609, 0, 0.9915735512, 0, 0.9913748416, 0, 0.9911761319, 0, 0.9909946793, 0, 0.990891418, 0, 0.9907881566, 0},
          {1.000210283, 0, 0.9998335284, 0, 0.9994567738, 0, 0.9990800193, 0, 0.9987032647, 0, 0.9983265101, 0, 0.9979497555, 0, 0.997573001, 0, 0.9971962464, 0, 0.9968194918, 0, 0.9964427373, 0, 0.9960719699, 0, 0.9957479195, 0, 0.9954238691, 0, 0.9950998188, 0, 0.9947757684, 0, 0.9944632058, 0, 0.9941573784, 0, 0.9938515511, 0, 0.9935457237, 0, 0.9932586208, 0, 0.9930799981, 0, 0.9929013754, 0, 0.9927227527, 0, 0.99254413, 0, 0.9923554407, 0, 0.9921616573, 0, 0.991967874, 0, 0.9917740906, 0, 0.9915973178, 0, 0.9914976192, 0, 0.9913979207, 0},
          {0.9976709758, 0, 0.9973059077, 0, 0.9969408397, 0, 0.9965757716, 0, 0.9962107035, 0, 0.9958456354, 0, 0.9954805673, 0, 0.9951154993, 0, 0.9947504312, 0, 0.9943853631, 0, 0.994020295, 0, 0.9936600202, 0, 0.9933371459, 0, 0.9930142716, 0, 0.9926913973, 0, 0.992368523, 0, 0.9920559814, 0, 0.9917494979, 0, 0.9914430143, 0, 0.9911365307, 0, 0.990849465, 0, 0.9906748962, 0, 0.9905003274, 0, 0.9903257587, 0, 0.9901511899, 0, 0.9899392208, 0, 0.9897083262, 0, 0.9894774317, 0, 0.9892465371, 0, 0.9890378554, 0, 0.9889298194, 0, 0.9888217834, 0},
          {1.001416603, 0, 1.00106345, 0, 1.000710296, 0, 1.000357143, 0, 1.00000399, 0, 0.9996508365, 0, 0.9992976832, 0, 0.9989445299, 0, 0.9985913766, 0, 0.9982382233, 0, 0.99788507, 0, 0.9975374562, 0, 0.9972330667, 0, 0.9969286771, 0, 0.9966242875, 0, 0.996319898, 0, 0.9960319664, 0, 0.995753684, 0, 0.9954754016, 0, 0.9951971192, 0, 0.9949332403, 0, 0.9947528076, 0, 0.9945723748, 0, 0.9943919421, 0, 0.9942115093, 0, 0.9940180411, 0, 0.9938179766, 0, 0.9936179122, 0, 0.9934178477, 0, 0.9932345003, 0, 0.9931268972, 0, 0.9930192941, 0},
          {1.000862662, 0, 1.000496383, 0, 1.000130103, 0, 0.9997638235, 0, 0.9993975438, 0, 0.9990312642, 0, 0.9986649846, 0, 0.9982987049, 0, 0.9979324253, 0, 0.9975661456, 0, 0.997199866, 0, 0.9968419767, 0, 0.9965495558, 0, 0.9962571349, 0, 0.995964714, 0, 0.9956722932, 0, 0.9953785438, 0, 0.9950840155, 0, 0.9947894872, 0, 0.9944949589, 0, 0.9942210528, 0, 0.9940666207, 0, 0.9939121885, 0, 0.9937577564, 0, 0.9936033243, 0, 0.9934164909, 0, 0.9932132618, 0, 0.9930100327, 0, 0.9928068035, 0, 0.9926235932, 0, 0.9925310878, 0, 0.9924385824, 0},
          {1.003578438, 0, 1.003209163, 0, 1.002839889, 0, 1.002470614, 0, 1.00210134, 0, 1.001732065, 0, 1.001362791, 0, 1.000993516, 0, 1.000624242, 0, 1.000254967, 0, 0.9998856925, 0, 0.9995210807, 0, 0.9991928511, 0, 0.9988646214, 0, 0.9985363917, 0, 0.9982081621, 0, 0.9979068564, 0, 0.997621336, 0, 0.9973358156, 0, 0.9970502953, 0, 0.9967820691, 0, 0.9966140362, 0, 0.9964460033, 0, 0.9962779704, 0, 0.9961099375, 0, 0.995910601, 0, 0.9956954241, 0, 0.9954802472, 0, 0.9952650702, 0, 0.9950736956, 0, 0.9949901686, 0, 0.9949066415, 0},
        },
        // sample rate = 300MHz
        { {0.9988116106, 0, 0.9881210124, 0, 0.9777426119, 0, 0.9771671546, 0, 0.970826584, 0, 0.9730347989, 0, 0.9736551652, 0, 0.9746057972, 0, 0.9719547877, 0, 0.9630030203, 0, 0.9914219271, 0, 1.004906198, 0, 1.028290324, 0, 1.099018654, 0, 1.138008686, 0, 0.9876473725, 0, 0.8039518019, 0, 0.8303947394, 0, 0.882365657, 0, 0.8853052001, 0, 1.001393759, 0, 0.9759742542, 0, 0.9808234723, 0, 1.021710871, 0, 0.9950987201, 0, 1.056761551, 0, 1.057760791, 0, 1.002740111, 0, 1.03835975, 0, 1.068296861, 0, 1.040743994, 0, 1.098658201, 0},
          {0.9979744294, 0, 0.9881647661, 0, 0.9784558811, 0, 0.9782236437, 0, 0.9682259761, 0, 0.976172682, 0, 0.9710591163, 0, 0.971993191, 0, 0.9749504208, 0, 0.963333913, 0, 0.9869115367, 0, 1.000157451, 0, 1.025345831, 0, 1.089962364, 0, 1.136454385, 0, 1.034773427, 0, 0.8393427414, 0, 0.8077949359, 0, 0.8649413962, 0, 0.8624316538, 0, 0.993311929, 0, 0.9590236134, 0, 0.9725242545, 0, 1.016428594, 0, 0.9886162258, 0, 1.043789982, 0, 1.045804628, 0, 0.9959828231, 0, 1.019693749, 0, 1.067818242, 0, 1.028779348, 0, 1.082535935, 0},
          {0.9991176544, 0, 0.9894917078, 0, 0.9805133328, 0, 0.980671332, 0, 0.9728948442, 0, 0.9785000529, 0, 0.9729366959, 0, 0.9794742155, 0, 0.9773542633, 0, 0.9657276121, 0, 0.9949935185, 0, 1.007467605, 0, 1.028248045, 0, 1.088429679, 0, 1.113356543, 0, 0.9969561644, 0, 0.8427882384, 0, 0.8240453712, 0, 0.8691815812, 0, 0.8598555141, 0, 0.9865362951, 0, 0.9526499178, 0, 0.961891707, 0, 0.9968584677, 0, 0.9709970146, 0, 1.03481074, 0, 1.029342214, 0, 0.9695157733, 0, 1.006511376, 0, 1.042213607, 0, 1.007998597, 0, 1.048630075, 0},
          {1.000210283, 0, 0.9899150129, 0, 0.9810068012, 0, 0.9807550317, 0, 0.9739460227, 0, 0.9795337916, 0, 0.9754852259, 0, 0.9777088507, 0, 0.9741844482, 0, 0.9614653733, 0, 0.9933752431, 0, 1.010493873, 0, 1.026921239, 0, 1.097966491, 0, 1.120033426, 0, 1.001159333, 0, 0.8240349856, 0, 0.8302719365, 0, 0.8786691617, 0, 0.8765736921, 0, 0.987026295, 0, 0.9733413778, 0, 0.9608299185, 0, 1.011900428, 0, 0.9895050591, 0, 1.038164328, 0, 1.049486293, 0, 0.9913837797, 0, 1.016793269, 0, 1.062622299, 0, 1.010255647, 0, 1.071743808, 0},
          {0.9976709758, 0, 0.9875254087, 0, 0.9785707038, 0, 0.9786296512, 0, 0.9680042374, 0, 0.975965502, 0, 0.971893591, 0, 0.974133939, 0, 0.9722612709, 0, 0.9533737545, 0, 0.9871126881, 0, 1.006431422, 0, 1.012648562, 0, 1.083285191, 0, 1.100309363, 0, 0.990616999, 0, 0.8621756499, 0, 0.8274502743, 0, 0.870796334, 0, 0.8620686756, 0, 0.9866882987, 0, 0.9565392907, 0, 0.9674790804, 0, 0.9983285799, 0, 0.9849618392, 0, 1.0404445, 0, 1.03251355, 0, 0.9841707228, 0, 1.010690786, 0, 1.053795078, 0, 1.013173844, 0, 1.060057348, 0},
          {1.001416603, 0, 0.9917540545, 0, 0.9837875413, 0, 0.9823029479, 0, 0.9750119171, 0, 0.9802145283, 0, 0.9784200197, 0, 0.9819407993, 0, 0.9816800796, 0, 0.9641412332, 0, 0.995047846, 0, 1.009552151, 0, 1.030396478, 0, 1.092725171, 0, 1.124163957, 0, 1.032987573, 0, 0.846610575, 0, 0.8173496103, 0, 0.8631220448, 0, 0.8657973517, 0, 0.9914964003, 0, 0.9626293635, 0, 0.9658870008, 0, 1.002080534, 0, 0.9803556641, 0, 1.04197516, 0, 1.040391656, 0, 0.9797381022, 0, 1.014742151, 0, 1.053645409, 0, 1.00497337, 0, 1.068843459, 0},
          {1.000862662, 0, 0.9912859799, 0, 0.9824192993, 0, 0.9834108041, 0, 0.9741097222, 0, 0.9814304401, 0, 0.9771707666, 0, 0.9812425348, 0, 0.979531182, 0, 0.9724021089, 0, 0.9959266382, 0, 1.013934751, 0, 1.041254054, 0, 1.101394363, 0, 1.134054224, 0, 1.00347018, 0, 0.8251484594, 0, 0.8216295885, 0, 0.8734741428, 0, 0.8684301004, 0, 0.9992849848, 0, 0.9573504863, 0, 0.9698543964, 0, 1.023340696, 0, 0.973483361, 0, 1.044083919, 0, 1.047977972, 0, 0.9872509181, 0, 1.015966729, 0, 1.051593324, 0, 1.01755162, 0, 1.079022645, 0},
          {1.003578438, 0, 0.9932847172, 0, 0.9853439603, 0, 0.9850197676, 0, 0.9754687929, 0, 0.9849669245, 0, 0.9795588883, 0, 0.9829311424, 0, 0.9824916651, 0, 0.9666970982, 0, 0.9960918947, 0, 1.007215639, 0, 1.026203593, 0, 1.089834487, 0, 1.14726111, 0, 1.052862634, 0, 0.8432085337, 0, 0.8175265479, 0, 0.8731751038, 0, 0.8786021571, 0, 0.9866883346, 0, 0.9749619862, 0, 0.9767299369, 0, 1.017745119, 0, 0.9977785315, 0, 1.042202854, 0, 1.056385282, 0, 0.9943301245, 0, 1.026333923, 0, 1.059395425, 0, 1.016227569, 0, 1.082962705, 0},
        },
    },
    { // range = 1x
        // sample rate = 10MHz
        { {0.9997707136, 0, 0.9993559092, 0, 0.9989411048, 0, 0.9985263005, 0, 0.9981114961, 0, 0.9976966917, 0, 0.9972818873, 0, 0.9968670829, 0, 0.9964522786, 0, 0.9960374742, 0, 0.9956226698, 0, 0.9952084155, 0, 0.9947984532, 0, 0.9943884909, 0, 0.9939785286, 0, 0.9935685664, 0, 0.9931714924, 0, 0.9927819748, 0, 0.9923924571, 0, 0.9920029395, 0, 0.99163199, 0, 0.9913686145, 0, 0.991105239, 0, 0.9908418634, 0, 0.9905784879, 0, 0.9902814706, 0, 0.9899674297, 0, 0.9896533889, 0, 0.9893393481, 0, 0.9890550532, 0, 0.9889055368, 0, 0.9887560204, 0},
          {0.9995980918, 0, 0.9991563169, 0, 0.9987145419, 0, 0.9982727669, 0, 0.997830992, 0, 0.997389217, 0, 0.9969474421, 0, 0.9965056671, 0, 0.9960638921, 0, 0.9956221172, 0, 0.9951803422, 0, 0.9947428137, 0, 0.9943384198, 0, 0.9939340259, 0, 0.9935296319, 0, 0.993125238, 0, 0.9927273911, 0, 0.9923333827, 0, 0.9919393743, 0, 0.991545366, 0, 0.9911632887, 0, 0.9908503344, 0, 0.9905373801, 0, 0.9902244258, 0, 0.9899114715, 0, 0.9896302483, 0, 0.9893650818, 0, 0.9890999152, 0, 0.9888347486, 0, 0.9885848468, 0, 0.9884041089, 0, 0.988223371, 0},
          {1.000133425, 0, 0.9996658107, 0, 0.9991981966, 0, 0.9987305825, 0, 0.9982629684, 0, 0.9977953543, 0, 0.9973277402, 0, 0.9968601261, 0, 0.996392512, 0, 0.9959248979, 0, 0.9954572838, 0, 0.9949988321, 0, 0.9946118727, 0, 0.9942249133, 0, 0.9938379539, 0, 0.9934509945, 0, 0.9930719005, 0, 0.992697418, 0, 0.9923229356, 0, 0.9919484531, 0, 0.9915891924, 0, 0.991318119, 0, 0.9910470457, 0, 0.9907759723, 0, 0.9905048989, 0, 0.9902302089, 0, 0.9899536886, 0, 0.9896771684, 0, 0.9894006482, 0, 0.9891473172, 0, 0.9889990558, 0, 0.9888507945, 0},
          {1.0013349, 0, 1.00095378, 0, 1.00057266, 0, 1.00019154, 0, 0.9998104203, 0, 0.9994293005, 0, 0.9990481807, 0, 0.9986670609, 0, 0.9982859411, 0, 0.9979048213, 0, 0.9975237015, 0, 0.9971448619, 0, 0.9967838147, 0, 0.9964227675, 0, 0.9960617203, 0, 0.9957006731, 0, 0.995319732, 0, 0.9949271272, 0, 0.9945345225, 0, 0.9941419177, 0, 0.993775443, 0, 0.9935603526, 0, 0.9933452622, 0, 0.9931301718, 0, 0.9929150814, 0, 0.9926506309, 0, 0.992361203, 0, 0.9920717752, 0, 0.9917823473, 0, 0.9915141677, 0, 0.9913422633, 0, 0.9911703589, 0},
          {0.9988620973, 0, 0.998451264, 0, 0.9980404306, 0, 0.9976295973, 0, 0.9972187639, 0, 0.9968079306, 0, 0.9963970972, 0, 0.9959862639, 0, 0.9955754305, 0, 0.9951645971, 0, 0.9947537638, 0, 0.9943398376, 0, 0.9939017783, 0, 0.9934637189, 0, 0.9930256596, 0, 0.9925876003, 0, 0.9921688994, 0, 0.9917615482, 0, 0.9913541971, 0, 0.9909468459, 0, 0.9905610914, 0, 0.9903004572, 0, 0.990039823, 0, 0.9897791887, 0, 0.9895185545, 0, 0.9892577353, 0, 0.9889968225, 0, 0.9887359097, 0, 0.9884749969, 0, 0.9882254263, 0, 0.9880272469, 0, 0.9878290675, 0},
          {1.003028797, 0, 1.002548005, 0, 1.002067213, 0, 1.001586422, 0, 1.00110563, 0, 1.000624838, 0, 1.000144046, 0, 0.9996632544, 0, 0.9991824626, 0, 0.9987016708, 0, 0.998220879, 0, 0.99774941, 0, 0.9973506854, 0, 0.9969519608, 0, 0.9965532361, 0, 0.9961545115, 0, 0.9957727839, 0, 0.9954010216, 0, 0.9950292593, 0, 0.994657497, 0, 0.9943078516, 0, 0.99408634, 0, 0.9938648284, 0, 0.9936433169, 0, 0.9934218053, 0, 0.9931704362, 0, 0.9929039584, 0, 0.9926374807, 0, 0.992371003, 0, 0.9921252855, 0, 0.9919736321, 0, 0.9918219787, 0},
          {1.002452484, 0, 1.002016767, 0, 1.001581051, 0, 1.001145334, 0, 1.000709617, 0, 1.0002739, 0, 0.9998381834, 0, 0.9994024666, 0, 0.9989667498, 0, 0.998531033, 0, 0.9980953162, 0, 0.997665464, 0, 0.9972813722, 0, 0.9968972805, 0, 0.9965131888, 0, 0.996129097, 0, 0.9957499292, 0, 0.9953736482, 0, 0.9949973671, 0, 0.9946210861, 0, 0.994263342, 0, 0.9940129906, 0, 0.9937626393, 0, 0.9935122879, 0, 0.9932619366, 0, 0.9930090309, 0, 0.9927548328, 0, 0.9925006346, 0, 0.9922464364, 0, 0.9920026358, 0, 0.991805946, 0, 0.9916092561, 0},
          {1.004637238, 0, 1.004204135, 0, 1.003771032, 0, 1.003337929, 0, 1.002904826, 0, 1.002471723, 0, 1.002038619, 0, 1.001605516, 0, 1.001172413, 0, 1.00073931, 0, 1.000306207, 0, 0.9998765595, 0, 0.9994738782, 0, 0.9990711969, 0, 0.9986685155, 0, 0.9982658342, 0, 0.9978654668, 0, 0.9974664561, 0, 0.9970674453, 0, 0.9966684346, 0, 0.9962901754, 0, 0.9960321402, 0, 0.995774105, 0, 0.9955160698, 0, 0.9952580346, 0, 0.9949886413, 0, 0.9947135004, 0, 0.9944383595, 0, 0.9941632186, 0, 0.993905454, 0, 0.9937264208, 0, 0.9935473877, 0},
        },
        // sample rate = 300MHz
        { {0.9997707136, 0, 0.9874191321, 0, 0.9760327171, 0, 0.9731957025, 0, 0.9604475907, 0, 0.9709635668, 0, 0.9603501642, 0, 0.9675853496, 0, 0.9646187453, 0, 0.9359847857, 0, 0.9770836772, 0, 0.9865801158, 0, 1.011890353, 0, 1.07607765, 0, 1.099956172, 0, 0.9611122558, 0, 0.7745965789, 0, 0.7858670877, 0, 0.8524475807, 0, 0.846357071, 0, 0.9654824944, 0, 0.9383842091, 0, 0.9279872608, 0, 0.9663995159, 0, 0.9447607066, 0, 1.027251764, 0, 0.9920413221, 0, 0.953220938, 0, 0.9518383601, 0, 1.021857706, 0, 0.9521150013, 0, 1.041924422, 0},
          {0.9995980918, 0, 0.9870593289, 0, 0.9753910221, 0, 0.969256488, 0, 0.9644394256, 0, 0.9667155623, 0, 0.9605417379, 0, 0.9596012017, 0, 0.962726136, 0, 0.9439344691, 0, 0.9719012895, 0, 0.9799343183, 0, 1.00476476, 0, 1.072486729, 0, 1.107281173, 0, 1.00814274, 0, 0.80758426, 0, 0.7618081002, 0, 0.8190425329, 0, 0.8249420071, 0, 0.9483631003, 0, 0.9194699444, 0, 0.9278798183, 0, 0.9620883989, 0, 0.9321088221, 0, 0.9869112834, 0, 0.9925264561, 0, 0.9330206243, 0, 0.9504511209, 0, 0.9650439148, 0, 0.9639212735, 0, 0.9824900157, 0},
          {1.000133425, 0, 0.9876466034, 0, 0.976594671, 0, 0.972614057, 0, 0.9639607869, 0, 0.9712076961, 0, 0.9667459265, 0, 0.9651978949, 0, 0.9666194393, 0, 0.9452884127, 0, 0.9821159567, 0, 0.9907941169, 0, 1.01112311, 0, 1.063872924, 0, 1.092687031, 0, 0.9762405724, 0, 0.8177695081, 0, 0.7997624408, 0, 0.8179452224, 0, 0.8343522571, 0, 0.942612654, 0, 0.9216262739, 0, 0.9286278513, 0, 0.9549327662, 0, 0.9358238612, 0, 0.980789742, 0, 0.982350141, 0, 0.9306296477, 0, 0.9353429514, 0, 0.9680703358, 0, 0.9643378552, 0, 0.9925327555, 0},
          {1.0013349, 0, 0.9902849652, 0, 0.9780451212, 0, 0.9787191147, 0, 0.9651549838, 0, 0.9707137382, 0, 0.9703077643, 0, 0.9678473153, 0, 0.9640107771, 0, 0.9325625141, 0, 0.9775306058, 0, 0.9986283755, 0, 1.014749854, 0, 1.077685324, 0, 1.08949822, 0, 0.9748727128, 0, 0.7840266204, 0, 0.7914001114, 0, 0.8420944666, 0, 0.8524185119, 0, 0.9448219295, 0, 0.932953149, 0, 0.9420970175, 0, 0.9610476511, 0, 0.9386360165, 0, 0.998784961, 0, 0.9824903259, 0, 0.912907916, 0, 0.9684531325, 0, 0.9846023049, 0, 0.951588076, 0, 1.003445467, 0},
          {0.9988620973, 0, 0.9860167107, 0, 0.9742454476, 0, 0.972316695, 0, 0.9644710186, 0, 0.9642457185, 0, 0.9615754277, 0, 0.9638137843, 0, 0.96443738, 0, 0.9465959731, 0, 0.978157622, 0, 0.9773890995, 0, 1.008251155, 0, 1.075953388, 0, 1.060989724, 0, 0.9734683074, 0, 0.8053730256, 0, 0.7894505462, 0, 0.8382657718, 0, 0.8288371953, 0, 0.940904893, 0, 0.9229792589, 0, 0.9254037225, 0, 0.9499416102, 0, 0.947223189, 0, 0.9723151996, 0, 1.011897054, 0, 0.9135162098, 0, 0.9701862167, 0, 0.998711027, 0, 0.9386197974, 0, 0.9970039446, 0},
          {1.003028797, 0, 0.9901736423, 0, 0.9794152422, 0, 0.9788020412, 0, 0.967855051, 0, 0.9737752247, 0, 0.9689804888, 0, 0.9729638035, 0, 0.974528833, 0, 0.9535505901, 0, 0.9823336476, 0, 0.9967155319, 0, 1.016377892, 0, 1.061043329, 0, 1.102188609, 0, 1.01017191, 0, 0.8126528099, 0, 0.7973678339, 0, 0.8080780654, 0, 0.8310245691, 0, 0.9654446978, 0, 0.896717898, 0, 0.9407257287, 0, 0.957783624, 0, 0.9525141253, 0, 0.9849249033, 0, 1.009113074, 0, 0.9085156378, 0, 0.9550770616, 0, 0.9669728887, 0, 0.9590229533, 0, 0.9761263853, 0},
          {1.002452484, 0, 0.9903677209, 0, 0.979193565, 0, 0.976738747, 0, 0.9688602055, 0, 0.9682031676, 0, 0.9737130935, 0, 0.9696141807, 0, 0.9783554772, 0, 0.9201189716, 0, 0.9908017517, 0, 1.003857325, 0, 1.023498763, 0, 1.080307527, 0, 1.114143814, 0, 0.9795837063, 0, 0.8045965848, 0, 0.8058312062, 0, 0.8384368482, 0, 0.8506222229, 0, 0.9500112846, 0, 0.9278332268, 0, 0.9381590258, 0, 0.9723287207, 0, 0.9511300772, 0, 1.000189001, 0, 0.999376879, 0, 0.9302885367, 0, 0.941093802, 0, 1.006492333, 0, 0.9648252686, 0, 1.00284247, 0},
          {1.004637238, 0, 0.9922256144, 0, 0.9803089938, 0, 0.9782277116, 0, 0.9688502575, 0, 0.9722424406, 0, 0.9677977949, 0, 0.9679488905, 0, 0.9707756435, 0, 0.9499051112, 0, 0.9810932301, 0, 0.9986172401, 0, 1.001988523, 0, 1.074009447, 0, 1.113811688, 0, 1.031835096, 0, 0.796360441, 0, 0.7861655869, 0, 0.8412463237, 0, 0.8391461875, 0, 0.9586251733, 0, 0.947968904, 0, 0.9331046585, 0, 0.9752063551, 0, 0.9606810638, 0, 0.9774545112, 0, 1.025311415, 0, 0.9245125853, 0, 0.9662434907, 0, 1.000900916, 0, 0.962154153, 0, 1.005463182, 0},
        },
    },
};

FloatM2D ApplyCalibration(PinML pins, FloatM2D rawData, int rangeIdx, int srateIdx)
{
    FloatS2D filtAry(8, 64, 0.0);
    for (int j(0); j < 8; ++j)
        for (int i(0); i < 32; ++i)
            filtAry[j][i*2] = filtAryDbl[rangeIdx][srateIdx][j][i*2];

    FloatM2D calibratedData(rawData);
    for (int pinIdx(0); pinIdx < rawData.GetSize(2); ++pinIdx) {
        FloatM1D rawM1D(rawData[pinIdx]);
        FloatM1D calibratedM1D(rawM1D);
        IntM chan = pins[pinIdx].GetSlotChannel();
        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            FloatS1DRef rawS1D(rawM1D[site]);
            FloatS1DRef calibratedS1D(calibratedM1D[site]);

            calibratedS1D = MATH.FFT(rawS1D);
            calibratedS1D = MATH.ComplexMultiply(calibratedS1D, filtAry[chan[site]-1]);
            calibratedS1D = MATH.InverseFFT(calibratedS1D);
        }
        calibratedData.SetValue(pinIdx, calibratedM1D);
    }
    return calibratedData;
}

// requires WaveformMeasureLoadMEMDAT
TEST(WaveformCal)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // Set up expected and calibrated values
    unsigned const pointsMod16(points & ~0xF);
    FloatM2D dataM2DExpected(dataM2DLoaded);
    dataM2DExpected.Resize(allPins.GetNumPins(), pointsMod16);
    FloatM1D dataM1DExpected(dataM2DExpected[0]);
    FloatM2D dataM2DCalibrated = ApplyCalibration(allPins, dataM2DExpected, 1, 1);
    FloatM1D dataM1DCalibrated(dataM2DCalibrated[0]);

    FloatM1D dataM1DExpectedCh2, dataM1DCalibratedCh2;
    for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx) {
        if (allPins[pdx].GetSlotChannel() == 2) {
            dataM1DExpectedCh2 = dataM2DExpected[pdx];
            dataM1DCalibratedCh2 = dataM2DCalibrated[pdx];
            break;
        }
    }

    VERBOSE(DSP.Initialize(allPins)); // unprepare all pins

    VERBOSE(DSP.DefineWaveform("MyCalibrationWaveform", allPins));
    VERBOSE(DSP.SetPoints("MyCalibrationWaveform", pointsMod16));
    VERBOSE(DSP.SetRange("MyCalibrationWaveform", 0.8));
    VERBOSE(DSP.SetSampleRate("MyCalibrationWaveform", 300e6));
    VERBOSE(DSP.Select("MyCalibrationWaveform", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));

    subTestHeader("Calibration disabled for all channels");
    VERBOSE(DSP.DisableTimeDomainCalibration(allPins));

    // PinM
    FloatM1D dataM1D;
    VERBOSE(DSP.ReadWaveform("MyCalibrationWaveform", digPin_1_AP, dataM1D, FloatM1D(UTL_VOID))); // 1ap
    VERBOSE_CHECK(checkClosePinM(digPin_1_AP, dataM1DExpected, dataM1D, delta));
    VERBOSE(DSP.ReadWaveform("MyCalibrationWaveform", digPin_1_BP, dataM1D, FloatM1D(UTL_VOID))); // 1bp: same channel thus same data
    VERBOSE_CHECK(checkClosePinM(digPin_1_BP, dataM1DExpected, dataM1D, delta));

    // PinML
    FloatM2D dataM2D;
    VERBOSE(DSP.ReadWaveform("MyCalibrationWaveform", allPins, dataM2D, FloatM2D(UTL_VOID)));
    VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));

    subTestHeader("Calibration enabled for channel 1 only");
    VERBOSE(DSP.EnableTimeDomainCalibration(digPin_1_AP));

    // PinM
    VERBOSE(DSP.ReadWaveform("MyCalibrationWaveform", digPin_1_AP, dataM1D, FloatM1D(UTL_VOID))); // 1ap: calibration enabled
    VERBOSE_CHECK(checkClosePinM(digPin_1_AP, dataM1DCalibrated, dataM1D, delta));
    VERBOSE(DSP.ReadWaveform("MyCalibrationWaveform", digPin_1_BP, dataM1D, FloatM1D(UTL_VOID))); // 1bp: same channel
    VERBOSE_CHECK(checkClosePinM(digPin_1_BP, dataM1DCalibrated, dataM1D, delta));
    VERBOSE(DSP.ReadWaveform("MyCalibrationWaveform", digPin_2_AP, dataM1D, FloatM1D(UTL_VOID))); // channel 2: calibration disabled
    VERBOSE_CHECK(checkClosePinM(digPin_2_AP, dataM1DExpectedCh2, dataM1D, delta));

    subTestHeader("Calibration enabled for all pins");
    VERBOSE(DSP.EnableTimeDomainCalibration(allPins));
    //Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
    //VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", "digCoefficients=dump"));

    // PinM
    VERBOSE(DSP.ReadWaveform("MyCalibrationWaveform", digPin_1_AP, dataM1D, FloatM1D(UTL_VOID))); // channel 1
    VERBOSE_CHECK(checkClosePinM(digPin_1_AP, dataM1DCalibrated, dataM1D, delta));
    VERBOSE(DSP.ReadWaveform("MyCalibrationWaveform", digPin_2_AP, dataM1D, FloatM1D(UTL_VOID))); // channel 2
    VERBOSE_CHECK(checkClosePinM(digPin_2_AP, dataM1DCalibratedCh2, dataM1D, delta));

    // PinML
    for (int rangeIdx(0); rangeIdx < 3; ++rangeIdx) {
        FloatM2D dataM2DExpected_WithRange(dataM2DExpected);
        dataM2DExpected_WithRange *= ::ranges[rangeIdx];
        for (int srateIdx(0); srateIdx < 2; ++srateIdx) {
            std::ostringstream stm1, stm2;
            stm1 << "====> range[" << rangeIdx << "] = " << ::ranges[rangeIdx];
            stm2 << "====> srate[" << srateIdx << "] = " << srates[srateIdx];
            subTestHeader(stm1.str().c_str(), 3);
            subTestHeader(stm2.str().c_str(), 3);
            dataM2DCalibrated = ApplyCalibration(allPins, dataM2DExpected_WithRange, rangeIdx, srateIdx);
            VERBOSE(DSP.SetRange("MyCalibrationWaveform", ::ranges[rangeIdx]));
            VERBOSE(DSP.SetSampleRate("MyCalibrationWaveform", srates[srateIdx]));
            VERBOSE(DSP.Select("MyCalibrationWaveform", allPins));
            VERBOSE(DSP.Prepare());
            VERBOSE(DSP.Start(allPins));
            VERBOSE(DSP.ReadWaveform("MyCalibrationWaveform", allPins, dataM2D, FloatM2D(UTL_VOID)));
            VERBOSE_CHECK(checkClose(allPins, dataM2DCalibrated, dataM2D, delta));
        }
    }

    VERBOSE(DSP.Stop(allPins));
    VERBOSE(DSP.DeleteWaveform("MyCalibrationWaveform"));
}

// requires WaveformMeasureLoadMEMDAT
TEST(SequenceCal)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // Set up expected and calibrated values
    FloatM2D dataM2DExpected(allPins.GetNumPins(), 64);
    for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx) {
      FloatM1D dataM1D(64);
      for (int idx(0); idx < 64; idx += 32) {
        dataM1D.Slice(idx, idx + 32 - 1) = dataM2DLoaded[pdx].Slice(idx, idx + 32 - 1);
      }
      dataM2DExpected.SetValue(pdx, dataM1D);
    }
    FloatM1D dataM1DExpected(dataM2DExpected[0]);
    FloatM2D dataM2DCalibrated = ApplyCalibration(allPins, dataM2DExpected, 1, 1);
    FloatM1D dataM1DCalibrated(dataM2DCalibrated[0]);
    FloatM1D dataM1DExpectedCh2, dataM1DCalibratedCh2;
    for (int pdx(0); pdx < allPins.GetNumPins(); ++pdx) {
        if (allPins[pdx].GetSlotChannel() == 2) {
            dataM1DExpectedCh2 = dataM2DExpected[pdx];
            dataM1DCalibratedCh2 = dataM2DCalibrated[pdx];
            break;
        }
    }

    VERBOSE(DSP.Initialize(allPins)); // unprepare all pins

    VERBOSE(DSP.DefineSequence("MyCalibrationSequence", allPins));
    VERBOSE(DSP.SetRange("MyCalibrationSequence", 0.8));
    VERBOSE(DSP.SetSampleRate("MyCalibrationSequence", 300e6));
    for (unsigned idx(0); idx < 2; ++idx) {
      std::ostringstream stm;
      stm << "MyWaveform" << idx;
      StringS waveform(stm.str().c_str());
      VERBOSE(DSP.DefineWaveform(waveform, allPins));
      VERBOSE(DSP.SetPoints(waveform, 32));
      VERBOSE(DSP.AddWavelet("MyCalibrationSequence", DSPSequenceSetupStruct(waveform, waveform)));
    }
    VERBOSE(DSP.Select("MyCalibrationSequence", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));

    subTestHeader("Calibration disabled for all pins");
    VERBOSE(DSP.DisableTimeDomainCalibration(allPins));

    // PinM
    FloatM1D dataM1D;
    VERBOSE(DSP.ReadWaveform("MyCalibrationSequence", digPin_1_AP, dataM1D, FloatM1D(UTL_VOID)));
    VERBOSE_CHECK(checkClose(digPin_1_AP, dataM1DExpected, dataM1D, delta)); // 1ap
    VERBOSE(DSP.ReadWaveform("MyCalibrationSequence", digPin_1_BP, dataM1D, FloatM1D(UTL_VOID)));
    VERBOSE_CHECK(checkClose(digPin_1_BP, dataM1DExpected, dataM1D, delta)); // 1bp: same channel thus same data

    // PinML
    FloatM2D dataM2D;
    VERBOSE(DSP.ReadWaveform("MyCalibrationSequence", allPins, dataM2D, FloatM2D(UTL_VOID)));
    VERBOSE_CHECK(checkClose(allPins, dataM2DExpected, dataM2D, delta));

    subTestHeader("Calibration enabled for channel 1 only");
    VERBOSE(DSP.EnableTimeDomainCalibration(digPin_1_AP));

    // PinM
    VERBOSE(DSP.ReadWaveform("MyCalibrationSequence", digPin_1_AP, dataM1D, FloatM1D(UTL_VOID)));
    VERBOSE_CHECK(checkClose(digPin_1_AP, dataM1DCalibrated, dataM1D, delta)); // 1ap: calibration enabled
    VERBOSE(DSP.ReadWaveform("MyCalibrationSequence", digPin_1_BP, dataM1D, FloatM1D(UTL_VOID)));
    VERBOSE_CHECK(checkClose(digPin_1_BP, dataM1DCalibrated, dataM1D, delta)); // 1bp: same channel thus cal enabled
    VERBOSE(DSP.ReadWaveform("MyCalibrationSequence", digPin_2_AP, dataM1D, FloatM1D(UTL_VOID)));
    VERBOSE_CHECK(checkClose(digPin_2_AP, dataM1DExpectedCh2, dataM1D, delta)); // channel 2: calibration disabled

    subTestHeader("Calibration enabled for all pins");
    VERBOSE(DSP.EnableTimeDomainCalibration(allPins));

    for (int rangeIdx(0); rangeIdx < 3; ++rangeIdx) {
        FloatM2D dataM2DExpected_WithRange(dataM2DExpected);
        dataM2DExpected_WithRange *= ::ranges[rangeIdx];
        for (int srateIdx(0); srateIdx < 2; ++srateIdx) {
            std::ostringstream stm1, stm2;
            stm1 << "====> range[" << rangeIdx << "] = " << ::ranges[rangeIdx];
            stm2 << "====> srate[" << srateIdx << "] = " << srates[srateIdx];
            subTestHeader(stm1.str().c_str(), 3);
            subTestHeader(stm2.str().c_str(), 3);
            dataM2DCalibrated = ApplyCalibration(allPins, dataM2DExpected_WithRange, rangeIdx, srateIdx);
            VERBOSE(DSP.SetRange("MyCalibrationSequence", ::ranges[rangeIdx]));
            VERBOSE(DSP.SetSampleRate("MyCalibrationSequence", srates[srateIdx]));
            VERBOSE(DSP.Select("MyCalibrationSequence", allPins));
            VERBOSE(DSP.Prepare());
            VERBOSE(DSP.Start(allPins));
            VERBOSE(DSP.ReadWaveform("MyCalibrationSequence", allPins, dataM2D, FloatM2D(UTL_VOID)));
            VERBOSE_CHECK(checkClose(allPins, dataM2DCalibrated, dataM2D, delta));
        }
    }

    VERBOSE(DSP.Stop(allPins));
    VERBOSE(DSP.DeleteSequence("MyCalibrationSequence"));
    for (unsigned idx(0); idx < 2; ++idx) {
      std::ostringstream stm;
      stm << "MyWaveform" << idx;
      VERBOSE(DSP.DeleteWaveform(stm.str().c_str()));
    }
}
#endif

#ifdef TEST_EXECUTION
TEST(Prepare_Negative)
{
    PrintTestName();
    PinML allPins("allDspPins");
  
    // Multiple waveforms per channel
    VERBOSE (DSP.DefineWaveform("MyAPWaveform", digPin_1_AP));
    VERBOSE (DSP.DefineWaveform("MyANWaveform", digPin_1_AN));
    VERBOSE (DSP.DefineWaveform("MyBPWaveform", digPin_1_BP));
    VERBOSE (DSP.DefineWaveform("MyBNWaveform", digPin_1_BN));
    VERBOSE (DSP.SetPoints("MyAPWaveform", 1024));
    VERBOSE (DSP.SetPoints("MyANWaveform", 1024));
    VERBOSE (DSP.SetPoints("MyBPWaveform", 1024));
    VERBOSE (DSP.SetPoints("MyBNWaveform", 1024));
    VERBOSE (DSP.SetSampleRate("MyAPWaveform", 300e6));
    VERBOSE (DSP.SetSampleRate("MyANWaveform", 300e6));
    VERBOSE (DSP.SetSampleRate("MyBPWaveform", 300e6));
    VERBOSE (DSP.SetSampleRate("MyBNWaveform", 300e6));
    VERBOSE (DSP.Select("MyAPWaveform", digPin_1_AP));
    VERBOSE (DSP.Select("MyANWaveform", digPin_1_AN));
    VERBOSE (DSP.Select("MyBPWaveform", digPin_1_BP));
    VERBOSE (DSP.Select("MyBNWaveform", digPin_1_BN));
    VERBOSE (setExtendedValidation(true));
    NEGATIVE (DSP.Prepare());
    VERBOSE (setExtendedValidation(false));
  
    VERBOSE (DSP.DeleteWaveform("MyAPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyANWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBNWaveform"));
  
    // Multiple sequences per channel
    VERBOSE (DSP.DefineSequence("MyAPSequence", digPin_1_AP));
    VERBOSE (DSP.DefineSequence("MyANSequence", digPin_1_AN));
    VERBOSE (DSP.DefineSequence("MyBPSequence", digPin_1_BP));
    VERBOSE (DSP.DefineSequence("MyBNSequence", digPin_1_BN));
    VERBOSE (DSP.DefineWaveform("MyAPWaveform", digPin_1_AP));
    VERBOSE (DSP.DefineWaveform("MyANWaveform", digPin_1_AN));
    VERBOSE (DSP.DefineWaveform("MyBPWaveform", digPin_1_BP));
    VERBOSE (DSP.DefineWaveform("MyBNWaveform", digPin_1_BN));
    VERBOSE(DSP.SetPoints("MyAPWaveform", 1024));
    VERBOSE(DSP.SetPoints("MyANWaveform", 1024));
    VERBOSE(DSP.SetPoints("MyBPWaveform", 1024));
    VERBOSE(DSP.SetPoints("MyBNWaveform", 1024));
    VERBOSE(DSP.SetSampleRate("MyAPSequence", 300e6));
    VERBOSE(DSP.SetSampleRate("MyANSequence", 300e6));
    VERBOSE(DSP.SetSampleRate("MyBPSequence", 300e6));
    VERBOSE(DSP.SetSampleRate("MyBNSequence", 300e6));
    DSP.AddWavelet("MyAPSequence", DSPSequenceSetupStruct("Wavelet1", "MyAPWaveform"));
    DSP.AddWavelet("MyANSequence", DSPSequenceSetupStruct("Wavelet2", "MyANWaveform"));
    DSP.AddWavelet("MyBPSequence", DSPSequenceSetupStruct("Wavelet3", "MyBPWaveform"));
    DSP.AddWavelet("MyBNSequence", DSPSequenceSetupStruct("Wavelet4", "MyBNWaveform"));
  
    VERBOSE (DSP.Select("MyAPSequence", digPin_1_AP));
    VERBOSE (DSP.Select("MyANSequence", digPin_1_AN));
    VERBOSE (DSP.Select("MyBPSequence", digPin_1_BP));
    VERBOSE (DSP.Select("MyBNSequence", digPin_1_BN));
    VERBOSE (setExtendedValidation(true));
    NEGATIVE (DSP.Prepare());
    VERBOSE (setExtendedValidation(false));
  
    VERBOSE (DSP.DeleteSequence("MyAPSequence"));
    VERBOSE (DSP.DeleteSequence("MyANSequence"));
    VERBOSE (DSP.DeleteSequence("MyBPSequence"));
    VERBOSE (DSP.DeleteSequence("MyBNSequence"));
    VERBOSE (DSP.DeleteWaveform("MyAPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyANWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBNWaveform"));
  
    // Sequence & Waveform for a channel - sequence wins
    VERBOSE (DSP.DefineSequence("MySequence", digPin_1_AP));
    VERBOSE (DSP.DefineWaveform("MyWaveform", digPin_1_AP));
    VERBOSE (DSP.DefineWaveform("MyWaveformWavelet1", digPin_1_AP));
    VERBOSE (DSP.DefineWaveform("MyWaveformWavelet2", digPin_1_AP));
    VERBOSE (DSP.SetPoints("MyWaveform", 1024));
    VERBOSE (DSP.SetPoints("MyWaveformWavelet1", 1024));
    VERBOSE (DSP.SetPoints("MyWaveformWavelet2", 1024));
    VERBOSE (DSP.SetSampleRate("MySequence", 300e6));
    VERBOSE (DSP.SetSampleRate("MyWaveform", 300e6));
    VERBOSE (DSP.AddWavelet("MySequence", DSPSequenceSetupStruct("Wavelet1", "MyWaveformWavelet1")));
    VERBOSE (DSP.AddWavelet("MySequence", DSPSequenceSetupStruct("Wavelet2", "MyWaveformWavelet2")));
    VERBOSE (DSP.Select("MySequence", digPin_1_AP));
    VERBOSE (DSP.Select("MyWaveform", digPin_1_AP));
    VERBOSE (setExtendedValidation(true));
    NEGATIVE (DSP.Prepare());
    VERBOSE (setExtendedValidation(false));
    VERBOSE (DSP.DeleteSequence("MySequence"));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyWaveformWavelet1"));
    VERBOSE (DSP.DeleteWaveform("MyWaveformWavelet2"));
  
    // Empty sequence
    VERBOSE (DSP.DefineSequence("MyEmptySequence", digPin_1_AP));
    VERBOSE (DSP.Select("MyEmptySequence", digPin_1_AP));
    setExtendedValidation(true);
    NEGATIVE (DSP.Prepare());
    setExtendedValidation(false);
    VERBOSE (DSP.DeleteSequence("MyEmptySequence"));
  
    // Verify no extended validation warning for sequence with wavelets
    VERBOSE (DSP.DefineSequence("Sequence1", digPin_1));
    VERBOSE (DSP.DefineWaveform("Wave1", digPin_1));
    VERBOSE (DSP.DefineWaveform("Wave2", digPin_1));
    VERBOSE (DSP.DefineWaveform("Wave3", digPin_1));
    VERBOSE (DSP.SetPoints("Wave1", 1024));
    VERBOSE (DSP.SetPoints("Wave2", 1024));
    VERBOSE (DSP.SetPoints("Wave3", 1024));
    VERBOSE (DSP.SetSampleRate("Sequence1", 300e6));
    VERBOSE (DSP.AddWavelet("Sequence1", DSPSequenceSetupStruct("Wavelet1", "Wave1")));
    VERBOSE (DSP.AddWavelet("Sequence1", DSPSequenceSetupStruct("Wavelet2", "Wave2")));
    VERBOSE (DSP.AddWavelet("Sequence1", DSPSequenceSetupStruct("Wavelet3", "Wave3")));
    VERBOSE (setExtendedValidation(true));
    VERBOSE (DSP.Select("Sequence1", digPin_1));
    VERBOSE (DSP.Prepare());
    VERBOSE (setExtendedValidation(false));
    VERBOSE (DSP.DeleteSequence("Sequence1"));
    VERBOSE (DSP.DeleteWaveform("Wave1"));
    VERBOSE (DSP.DeleteWaveform("Wave2"));
    VERBOSE (DSP.DeleteWaveform("Wave3"));
}

TEST(StartStopWait_Negative)
{
    PrintTestName();
  
    // no prepare
    VERBOSE(DSP.Initialize(digPin_1_AP)); // to unprepare
    NEGATIVE(DSP.Start(digPin_1_AP));
  
    // prepare of any other DSP pins
    VERBOSE(DSP.DefineSineWaveform("Sine", awgPin_1_AP, 0.5, 0.1, 1.0e3, 0.0, UTL_VOID));
    VERBOSE(DSP.Select("Sine", awgPin_1_AP));
    VERBOSE(DSP.Prepare());
    VERBOSE(setExtendedValidation(true));
    NEGATIVE(DSP.Start(digPin_1_AP));
    VERBOSE(setExtendedValidation(false));
    VERBOSE(DSP.Stop(digPin_1_AP));
    VERBOSE(DSP.DeleteWaveform("Sine"));
}

TEST(StartStopWait_Basic)
{
    PrintTestName();
    PinML allPins("allDspPins");
    // check alarms are cleared can only be tested in HUT
    // no useful readback of reg CPU this cannot test arm/start/stop events with CPU
    // check status in DSP_CSR can only be tested in HUT
    // start: stopadc, clear alarms (DSP_CSR) , arm, start if cputrig : CPU
    // stop: stopadc : CPU
    // wait: statuspoll (sim: always not busy), rd DSP_CSR if any timeout (never timeout in sim)
  
    // no prepare
    VERBOSE(DSP.Initialize(allPins)); // to unprepare
    VERBOSE(DSP.Stop(digPin_1_AP)); // noop
  
    // prepare of any other DSP pins
    PinM awg1pin("awg1ap");
    VERBOSE(DSP.DefineSineWaveform("Wave1", awg1pin, 0.0, 0.0, 0.0, 0.0, UTL_VOID));
    VERBOSE(DSP.Select("Wave1", awg1pin));
    VERBOSE(DSP.Prepare());
  
    VERBOSE(DSP.Start(digPin_1_AP)); // noop, without extended validation
    VERBOSE(DSP.Stop(digPin_1_AP)); // noop
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.Wait(allPins)));
    VERBOSE(DSP.DeleteWaveform("Wave1"));
  
    // basic test
    VERBOSE(DSP.DefineWaveform("BasicWave", allPins));
    VERBOSE(DSP.SetSampleRate("BasicWave", 300e6));
    VERBOSE(DSP.SetPoints("BasicWave", 1024));
    VERBOSE(DSP.Select("BasicWave", allPins));
    VERBOSE(DSP.Prepare());
  
    // PinM
    VERBOSE(DSP.Start(digPin_1_AP));
    // restart
    VERBOSE(DSP.Start(digPin_1_AP));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, false, DSP.Wait(digPin_1_AP)));
    VERBOSE(DSP.Stop(digPin_1_AP));
  
    // PinML
    VERBOSE(DSP.Start(allPins));
    // restart
    VERBOSE(DSP.Start(allPins));
    VERBOSE(DSP.Stop(allPins));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.Wait(allPins)));
    VERBOSE(DSP.DeleteWaveform("BasicWave"));
  
    // no-op test - ignored parameters for select()
    VERBOSE(DSP.DefineWaveform("NoOpWave", allPins));
    VERBOSE(DSP.SetSampleRate("NoOpWave", 300e6));
    VERBOSE(DSP.SetPoints("NoOpWave", 1024));
    VERBOSE(DSP.Select("NoOpWave", allPins, 15, 100));
    VERBOSE(DSP.Prepare());
  
    // PinM
    VERBOSE(DSP.Start(digPin_1_AP));
    // restart
    VERBOSE(DSP.Start(digPin_1_AP));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, false, DSP.Wait(digPin_1_AP)));
    VERBOSE(DSP.Stop(digPin_1_AP));
  
    // PinML
    VERBOSE(DSP.Start(allPins));
    // restart
    VERBOSE(DSP.Start(allPins));
    VERBOSE(DSP.Stop(allPins));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.Wait(allPins)));
    VERBOSE(DSP.DeleteWaveform("NoOpWave"));
    VERBOSE(DSP.Initialize(allPins)); // unprepare all pins
}

TEST(Timeout_Negative)
{
    PrintTestName();
  
    NEGATIVE(DSP.SetTimeout(-1e-12));
    NEGATIVE(DSP.SetTimeout(120.0+1e-12));
}

TEST(Timeout_Basic)
{
    PrintTestName();
  
    VERBOSE(DSP.SetTimeout(0.0));
    VERBOSE_CHECK(checkClose(0.0, DSP.GetTimeout(), delta));
  
    VERBOSE(DSP.SetTimeout(120.0));
    VERBOSE_CHECK(checkClose(120.0, DSP.GetTimeout(), delta));
  
    VERBOSE(DSP.SetTimeout(1.0));
    VERBOSE_CHECK(checkClose(1.0, DSP.GetTimeout(), delta));
}

TEST(OverrangeFlag)
{
    PrintTestName();
    PinML allPins("allDspPins");
  
    // basic test to ensure no crash (functionality tested in HUT)
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins)));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins, DSP_OVERRANGE_HI_POS)));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins, DSP_OVERRANGE_HI_NEG)));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins, DSP_OVERRANGE_LO_POS)));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins, DSP_OVERRANGE_LO_NEG)));
  
    if (isGcov())
    {
        subTestHeader("propMgrDig->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG)");
        static UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());
        UTL_PROPERTY_MANAGER *const propMgrDig(drvMgr->GetDriver("digprism")->GetPropertyManager());
        BoolM1D returnValue(allPins.GetNumPins());
        VERBOSE (propMgrDig->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, allPins, returnValue, UTL_VOID));
        VERBOSE_CHECK(checkEqual(allPins, false, returnValue));
    }
}
#endif


#ifdef TEST_DATA_SEQUENCER
TEST(DataSequencerNegative)
{
    // Negative test: Verify generic data sequencer errors are thrown upon calling these API's
    PrintTestName();
    PinML allPins("allDspPins");
    VERBOSE (SEQ.BeginRecording("NegativeTest"));

    // Connections
    // PinM
    NEGATIVE(DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT));
    NEGATIVE(DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK));
    NEGATIVE(DSP.GetConnectMode(digPin_1_AP, DSP_TO_DUT));
    NEGATIVE(DSP.GetConnectMode(digPin_1_AP, DSP_LOOPBACK));
    // PinML
    NEGATIVE(DSP.GetConnectState(allPins, DSP_TO_DUT));
    NEGATIVE(DSP.GetConnectState(allPins, DSP_LOOPBACK));
    NEGATIVE(DSP.GetConnectMode(allPins, DSP_TO_DUT));
    NEGATIVE(DSP.GetConnectMode(allPins, DSP_LOOPBACK));

    // Triggers
    NEGATIVE(DSP.GetTriggerDelay(digPin_1_AP)); // PinM
    NEGATIVE(DSP.GetTriggerDelay(allPins)); // PinML

    // Execution
    VERBOSE(DSP.DefineWaveform("NegBusSeqWave", allPins)); // setup for prepare
    VERBOSE(DSP.SetSampleRate("NegBusSeqWave", 300e6)); // setup for prepare
    VERBOSE(DSP.SetPoints("NegBusSeqWave", 1024)); // setup for prepare
    VERBOSE(DSP.Select("NegBusSeqWave", digPin_1_AP));
    NEGATIVE(DSP.Prepare()); // PinM
    VERBOSE(DSP.Select("NegBusSeqWave", allPins));
    NEGATIVE(DSP.Prepare()); // PinML
    VERBOSE(DSP.DeleteWaveform("NegBusSeqWave"));
    NEGATIVE(DSP.ReadOverrangeFlag(digPin_1_AP)); // PinM
    NEGATIVE(DSP.ReadOverrangeFlag(allPins)); // PinML
    VERBOSE(DSP.SetTimeout(0.51));
    NEGATIVE(DSP.Wait(digPin_1_AP)); // PinM
    NEGATIVE(DSP.Wait(allPins)); // PinML

    // Waveform Measure - PinM
    FloatM1D myDataM(1000), simDataM(1000);
    UnsignedM offsetM (50), countM (10);
    VERBOSE(DSP.DefineWaveform("MyWaveform", allPins));
    VERBOSE(DSP.SetPoints("MyWaveform", 1000));
    NEGATIVE(DSP.ReadWaveform("MyWaveform", digPin_1_AP, myDataM, simDataM));
    NEGATIVE(DSP.ReadWaveform("MyWaveform", digPin_1_AP, offsetM, countM, myDataM, simDataM));
    // Waveform Measure - PinML
    FloatM2D myData(allPins.GetNumPins(), 1000), simData(allPins.GetNumPins(), 1000);
    UnsignedM1D offset(allPins.GetNumPins(), 10), count(allPins.GetNumPins(), 10);
    NEGATIVE(DSP.ReadWaveform("MyWaveform", allPins, myData, simData));
    NEGATIVE(DSP.ReadWaveform("MyWaveform", allPins, offset, count, myData, simData));
    VERBOSE(DSP.DeleteWaveform("MyWaveform"));    

    VERBOSE (SEQ.EndRecording());
    VERBOSE (SEQ.DeleteAll());
}

TEST(DataSequencerPositive)
{
    // Basic positive test: Call API's that support Data Sequencer and verify that no error is thrown
    PrintTestName();
    PinML allPins("allDspPins");
    PinML apPins(digPin_1_AP+digPin_2_AP+digPin_3_AP+digPin_4_AP+digPin_5_AP+digPin_6_AP+digPin_7_AP+digPin_8_AP);
    PinML apAwgPins(awgPin_1_AP+awgPin_2_AP+awgPin_3_AP+awgPin_4_AP+awgPin_5_AP+awgPin_6_AP+awgPin_7_AP+awgPin_8_AP);
    VERBOSE (SEQ.BeginRecording("PositiveTest"));

    // Initialization - PinM
    VERBOSE(DSP.Initialize(digPin_1_AP));
    // Initialization - PinML
    VERBOSE(DSP.Initialize(allPins));

    // Connections - PinM
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // awg lb is required to connect dig lb
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF)); // awg lb is required to connect dig lb
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_TO_DUT));
    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK));
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK));
    // Connections - PinML
    VERBOSE(DSP.Connect(apPins, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(DSP.Connect(apAwgPins, DSP_LOOPBACK, DSP_MODE_SE)); // awg lb is required to connect dig lb
    VERBOSE(DSP.Connect(apPins, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE(DSP.Connect(apPins, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(DSP.Connect(apAwgPins, DSP_LOOPBACK, DSP_MODE_DIFF)); // awg lb is required to connect dig lb
    VERBOSE(DSP.Connect(apPins, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE(DSP.Disconnect(apPins, DSP_TO_DUT));
    VERBOSE(DSP.Disconnect(apPins, DSP_LOOPBACK));
    VERBOSE(DSP.Disconnect(apAwgPins, DSP_LOOPBACK));

    // Offset - PinM
    VERBOSE(DSP.SetCommonModeOffset(digPin_1_AP, 0.1));
    VERBOSE(DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_DUT));
    VERBOSE(DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_INTERNAL));
    // Offset - PinML
    VERBOSE(DSP.SetCommonModeOffset(allPins, 0.1));
    VERBOSE(DSP.SetOffsetMode(allPins, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetOffsetMode(allPins, DSP_OFFSET_DUT));
    VERBOSE(DSP.SetOffsetMode(allPins, DSP_OFFSET_INTERNAL));

    // Triggers - PinM
    VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_START, "mySyncRef1"));
    VERBOSE(DSP.ConnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT, "mySyncRef1"));
    VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_START));
    VERBOSE(DSP.DisconnectTrigger(digPin_1_AP, DSP_TRIGGER_NEXT));
    // Triggers - PinML
    VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_START, "mySyncRef1"));
    VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT, "mySyncRef1"));
    VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_START));
    VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_NEXT));

    // DUT Impedance - PinM
    VERBOSE(DSP.SetDUTImpedance(digPin_1_AP, DBL_MAX));
    // DUT Impedance - PinML
    VERBOSE(DSP.SetDUTImpedance(allPins, DBL_MAX));

    // Waveform Measure - PinM
    VERBOSE(DSP.SetInvalidMeasureValue(digPin_1_AP, 0.0));
    // Waveform Measure - PinML
    VERBOSE(DSP.SetInvalidMeasureValue(allPins, 0.0));

    VERBOSE(SEQ.EndRecording()); // PositiveTest

    // Set up waveform for DSP.Start below
    VERBOSE(DSP.DefineWaveform("DataSeqWaveform", allPins));
    VERBOSE(DSP.SetSampleRate("DataSeqWaveform", 300e6));
    VERBOSE(DSP.SetPoints("DataSeqWaveform", 1024));
    VERBOSE(DSP.Select("DataSeqWaveform", allPins));
    VERBOSE(DSP.Prepare());

    // Execution needs a separate recording so that Start() is called after Prepare()
    VERBOSE(SEQ.BeginRecording("PositiveTestExecution"));
    VERBOSE(DSP.SetTimeout(0.1));
    // PinM
    VERBOSE(DSP.Start(digPin_1_AP));
    VERBOSE(DSP.Wait(digPin_1_AP));
    VERBOSE(DSP.Stop(digPin_1_AP));
    // PinML
    VERBOSE(DSP.Start(allPins));
    VERBOSE(DSP.Wait(allPins));
    VERBOSE(DSP.Stop(allPins));

    VERBOSE(SEQ.EndRecording()); // PositiveTestExecution
    VERBOSE(DSP.DeleteWaveform("DataSeqWaveform"));
    VERBOSE(SEQ.DeleteAll());

    // Clean up for next test
    VERBOSE(DSP.Connect(apPins, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(DSP.Connect(apAwgPins, DSP_LOOPBACK, DSP_MODE_SE)); // awg lb is required to connect dig lb
    VERBOSE(DSP.Connect(apPins, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE(DSP.Disconnect(apPins, DSP_TO_DUT));
    VERBOSE(DSP.Disconnect(apPins, DSP_LOOPBACK));
    VERBOSE(DSP.Disconnect(apAwgPins, DSP_LOOPBACK));
}
#endif

#ifdef TEST_MISC
TEST(Miscellaneous)
{
    PrintTestName();

    if (isGcov())
    {
        subTestHeader("DigCapDriver::DumpChannelSetup - Start");
        VERBOSE(DSP.DefineWaveform("MySimpleWaveform", digPin_1_AP));
        VERBOSE(DSP.SetPoints("MySimpleWaveform", 1000));
        VERBOSE(DSP.SetDUTImpedance(digPin_1_AP, 50.0));
        VERBOSE(DSP.SetOffsetMode(digPin_1_AP, DSP_OFFSET_INTERNAL));
        VERBOSE(DSP.SetCommonModeOffset(digPin_1_AP, -0.5));
        VERBOSE(DSP.SetSampleRate("MySimpleWaveform", 30e6));
        VERBOSE(DSP.SetRange("MySimpleWaveform", 0.4));
        VERBOSE(DSP.Select("MySimpleWaveform", digPin_1_AP));
        VERBOSE(DSP.Prepare());

        // VERBOSE(DigCapDriver::DumpChannelSetup());
        Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
        VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", "setup"));
        VERBOSE(DSP.DeleteWaveform("MySimpleWaveform"));
        subTestHeader("DigCapDriver::DumpChannelSetup - End");

        subTestHeader("DigCapDriver::DebugFlags - Start");
        VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", "help"));              // test help/usage information
        VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", "digCoefficients=dump"));
        VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", "digCoefficients=1,1,1,2,3,4"));
        VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", "digCoefficients=9,1,1,2,3,4")); // invalid channel
        VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", "digCoefficients=1,5,1,2,3,4")); // invalid range
        VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", "digDebugFlags=0x1"));
        VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", "Invalid key"));       // test invalid key handling
        subTestHeader("DigCapDriver::DebugFlags - End");

        subTestHeader("DigCapDriver::DumpProperty - Start");
        for (int idx(-3); idx < 40; ++idx) { // start at -3 to get invalid property id message
            std::string propId = "property=" + std::to_string(idx);
            Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
            VERBOSE (cap->setS("Hw.PRISM.DIG.execCmd", propId));
        }
        subTestHeader("DigCapDriver::DumpProperty - End");
    }

    subTestHeader("propMgrDig->ReadProperty(UTL_DSP_PR_STATUS)");
    static UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    UTL_PROPERTY_MANAGER *const propMgrDig(drvMgr->GetDriver("digprism")->GetPropertyManager());
    StringM1D statusDigM1D(allChannelsDig.GetNumPins(), ""), statusDigexpectedM1D(allChannelsDig.GetNumPins(), "IDLE");
    VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allChannelsDig, statusDigM1D, StringM1D(UTL_VOID)));
    CHECK_EQUAL(statusDigexpectedM1D, statusDigM1D);
}
#endif
