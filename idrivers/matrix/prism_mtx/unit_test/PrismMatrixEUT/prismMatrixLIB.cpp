/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the PRISM matrix driver.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iomanip>
#include "support_lib/prism/prismUnitTestDebug.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

#define TEST_SYS
#define TEST_DEFAULTS
#define TEST_UNSUPPORTED
#define TEST_NOOP
#define TEST_CONNECT_ALT_AWG_SIMPLE
#define TEST_CONNECT_ALT_AWG_COMPLEX
#define TEST_CONNECT_ALT_AWG_WITH_DSP
#define TEST_CONNECT_ALT_DIG_SIMPLE
#define TEST_CONNECT_ALT_DIG_COMPLEX
#define TEST_CONNECT_ALT_DIG_WITH_DSP
#define TEST_CONNECT_VCM_ALT_AWG
#define TEST_CONNECT_VCM_ALT_DIG
#define TEST_CONNECT_VCM_AWG
#define TEST_CONNECT_VCM_DIG
#define TEST_DATA_SEQUENCER
#define TEST_EXTENDED_VALIDATION

using namespace LTXC::PHX_PRISM::SEG1::PRISM;

namespace {
    int isDebug() {
        static int debug(0);
        static bool first(true);
        if (first) {
            first = false;
            char *tmp(getenv("PRISM_DEBUG"));
            if (tmp)
                debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
        }
        return debug;
    }

    void processEvent(UTL_DRIVER_EVENT event) {
        static UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
        dvrMgr->GetDriver("prism_mtx")->ProcessEvent(event);
    }

    struct AwgExtValStruct {
        StringS testPin1;
        StringS testPin2;
        StringS testPin3;
        StringS altPin;
        DSPConnectModeS connectMode;
        bool sameMode;
        bool altOnly;
    };
    struct DigExtValStruct {
        StringS testPin1;
        StringS testPin2;
        StringS testPin3;
        StringS awgPin1;
        StringS awgPin2;
        StringS awgPin3;
        StringS altPin;
        DSPConnectModeS connectMode;
        bool sameMode;
        bool altOnly;
    };

    PinM Awg1AP("awg1ap"), Awg1BP("awg1bp"), Awg1AN("awg1an"), Awg1BN("awg1bn");
    PinM Awg2AP("awg2ap"), Awg2BP("awg2bp"), Awg2AN("awg2an"), Awg2BN("awg2bn");
    PinM Awg1ALTP("awg1altp"), Awg1ALTN("awg1altn"), Awg1VCM1("awg1vcm1"), Awg1VCM2("awg1vcm2"), Awg1VCMALT("awg1vcm_alt");
    PinM Awg2ALTP("awg2altp"), Awg2ALTN("awg2altn"), Awg2VCM1("awg2vcm1"), Awg2VCM2("awg2vcm2"), Awg2VCMALT("awg2vcm_alt");
    PinM Dig1AP("dig1ap"), Dig1BP("dig1bp"), Dig1AN("dig1an"), Dig1BN("dig1bn");
    PinM Dig2AP("dig2ap"), Dig2BP("dig2bp"), Dig2AN("dig2an"), Dig2BN("dig2bn");
    PinM Dig1ALTP("dig1altp"), Dig1ALTN("dig1altn"), Dig1VCM1("dig1vcm1"), Dig1VCM2("dig1vcm2"), Dig1VCMALT("dig1vcm_alt");
    PinM Dig2ALTP("dig2altp"), Dig2ALTN("dig2altn"), Dig2VCM1("dig2vcm1"), Dig2VCM2("dig2vcm2"), Dig2VCMALT("dig2vcm_alt");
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
                if (isDebug())
                    std::cout << "Slot: " << std::setw(2) << tsi.slot << ", Instrument: " << *hwType << std::endl;
                if (*hwType == "AWGPRISM")         found_AWGPRISM = true;
                if (*hwType == "DIGPRISM")         found_DIGPRISM = true;
                if (*hwType == "AWGPRISM_VCM")     found_AWGPRISM_VCM = true;
                if (*hwType == "DIGPRISM_VCM")     found_DIGPRISM_VCM = true;
                if (*hwType == "AWGPRISM_ALT")     found_AWGPRISM_ALT = true;
                if (*hwType == "DIGPRISM_ALT")     found_DIGPRISM_ALT = true;
                if (*hwType == "AWGPRISM_VCM_ALT") found_AWGPRISM_VCM_ALT = true;
                if (*hwType == "DIGPRISM_VCM_ALT") found_DIGPRISM_VCM_ALT = true;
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
            if (isDebug())
                std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << info.PartName
                          << " " << std::setw(3) << info.Prefix << "-" << std::setw(4) << info.PartNumber << "-" << std::setw(2) << std::setfill('0') << info.Variation << " Rev(" << info.Revision
                          << "), Serial# : " << std::setw(8) << info.SerialNumber << ", EEPROM Last Updated : \'" << info.Date << "\'"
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


#ifdef TEST_DEFAULTS
TEST(Defaults)
{
    PrintTestName();
    processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);

    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));

    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
} // TEST(Defaults)
#endif


#ifdef TEST_UNSUPPORTED
TEST(Unsupported)
{
    PrintTestName();
    PinML AwgPins(Awg1AP+Awg1AN);
    PinML AltPins(Awg1ALTP+Awg1ALTN);
    PinM Awg1ALTP_dup("awg1altp_dup");

    // overlay=true should throw error
    NEGATIVE (MATRIX.Connect(Awg1AP, Awg1ALTP, true));
    NEGATIVE (MATRIX.Connect(Awg1ALTP, Awg1AP, true));
    NEGATIVE (MATRIX.Connect(Awg1BP, Awg1ALTP, true));
    NEGATIVE (MATRIX.Connect(Awg1ALTP, Awg1BP, true));
    NEGATIVE (MATRIX.Connect(Awg1AN, Awg1ALTN, true));
    NEGATIVE (MATRIX.Connect(Awg1ALTN, Awg1AN, true));
    NEGATIVE (MATRIX.Connect(Awg1BN, Awg1ALTN, true));
    NEGATIVE (MATRIX.Connect(Awg1ALTN, Awg1BN, true));
    NEGATIVE (MATRIX.Connect(Awg1VCM1, Awg1VCMALT, true));
    NEGATIVE (MATRIX.Connect(Awg1VCMALT, Awg1VCM1, true));
    NEGATIVE (MATRIX.Connect(Awg1VCM2, Awg1VCMALT, true));
    NEGATIVE (MATRIX.Connect(Awg1VCMALT, Awg1VCM2, true));
    NEGATIVE (MATRIX.Connect(AwgPins, AltPins, true));
    NEGATIVE (MATRIX.Connect(Awg1AP+Awg2AP, Awg1ALTP+Awg2ALTP, true));

    // Connect with only one pin passed needs to be a VCM pin
    NEGATIVE (MATRIX.Connect(Awg1AP));
    NEGATIVE (MATRIX.Connect(Awg1AN));
    NEGATIVE (MATRIX.Connect(Awg1BP));
    NEGATIVE (MATRIX.Connect(Awg1BN));
    NEGATIVE (MATRIX.Connect(Awg1ALTP));
    NEGATIVE (MATRIX.Connect(Awg1ALTN));
    NEGATIVE (MATRIX.Connect(Awg1VCMALT));
    NEGATIVE (MATRIX.Connect(AwgPins));

    // Connect with 2 pins: one needs to be ALT
    NEGATIVE (MATRIX.Connect(Awg1AP, Awg1AN, false));
    NEGATIVE (MATRIX.Connect(Awg1BP, Awg1BN, false));
    NEGATIVE (MATRIX.Connect(Awg1AP, Awg1BP, false));
    NEGATIVE (MATRIX.Connect(Awg1AN, Awg1BN, false));
    NEGATIVE (MATRIX.Connect(Awg1VCM1, Awg1VCM2, false));
    NEGATIVE (MATRIX.Connect(Awg1ALTP, Awg1ALTN, false));
    NEGATIVE (MATRIX.Connect(Awg1ALTP, Awg1VCMALT, false));

    // Connect with 2 pins: VCM resource cannot go with non-VCM resource
    NEGATIVE (MATRIX.Connect(Awg1AP, Awg1VCMALT, false));
    NEGATIVE (MATRIX.Connect(Awg1BP, Awg1VCMALT, false));
    NEGATIVE (MATRIX.Connect(Awg1AN, Awg1VCMALT, false));
    NEGATIVE (MATRIX.Connect(Awg1BN, Awg1VCMALT, false));
    NEGATIVE (MATRIX.Connect(Awg1VCM1, Awg1ALTN, false));
    NEGATIVE (MATRIX.Connect(Awg1VCM2, Awg1ALTN, false));
    NEGATIVE (MATRIX.Connect(Awg1VCM1, Awg1ALTP, false));
    NEGATIVE (MATRIX.Connect(Awg1VCM2, Awg1ALTP, false));

    // Connect with 2 pins: must be both P or both N, or both VCM
    NEGATIVE (MATRIX.Connect(Awg1AP, Awg1ALTN, false));
    NEGATIVE (MATRIX.Connect(Awg1BP, Awg1ALTN, false));
    NEGATIVE (MATRIX.Connect(Awg1AN, Awg1ALTP, false));
    NEGATIVE (MATRIX.Connect(Awg1BN, Awg1ALTP, false));

    // Multi-pin connect: AP+BP or AN+BN
    NEGATIVE (MATRIX.Connect(Awg1AP+Awg1BP, Awg1ALTP+Awg1ALTP_dup, false));

    // different channels
    NEGATIVE (MATRIX.Connect(Awg1AP, Awg2ALTP, false));

    // both VCM pins
    NEGATIVE (MATRIX.Connect(Awg1VCM1+Awg1VCM2));

    // different sized arrays
    NEGATIVE (MATRIX.Connect(Awg1AP+Awg1BP, Awg1ALTP, false));

    // disconnect non-ALT pins
    NEGATIVE (MATRIX.Disconnect(Awg1AP));
    NEGATIVE (MATRIX.Disconnect(Awg1AN));
    NEGATIVE (MATRIX.Disconnect(Awg1BP));
    NEGATIVE (MATRIX.Disconnect(Awg1BN));
    NEGATIVE (MATRIX.Disconnect(Awg1VCM1));
    NEGATIVE (MATRIX.Disconnect(Awg1VCM2));

} // TEST(Unsupported)
#endif

#ifdef TEST_NOOP
TEST(NOOP)
{
    PrintTestName();
    PinM Awg1ALTP_dup("awg1altp_dup");

    // Ignore Mode parameter
    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP, false, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));

    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP, false, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));

    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP, false, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));

    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false, MATRIX_MODE_LOSENSE_ONLY));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP, false, MATRIX_MODE_LOSENSE_ONLY));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));

    // Disconnect - ignore "clean" parameter
    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE (MATRIX.Connect(Awg1AN, Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP, true));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));

    // Disconnect - ignore mode
    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP, false, MATRIX_MODE_TRACKING));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));

    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP, false, MATRIX_MODE_FORCE_ONLY));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));

    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP, false, MATRIX_MODE_SENSE_ONLY));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));

    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP, false, MATRIX_MODE_LOSENSE_ONLY));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));

    // GetConnectState - Ignore Mode
    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP, MATRIX_MODE_TRACKING)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP, MATRIX_MODE_FORCE_ONLY)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP, MATRIX_MODE_SENSE_ONLY)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP, MATRIX_MODE_LOSENSE_ONLY)));
    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP, MATRIX_MODE_TRACKING)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP, MATRIX_MODE_FORCE_ONLY)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP, MATRIX_MODE_SENSE_ONLY)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP, MATRIX_MODE_LOSENSE_ONLY)));

    // GetConnectState - Return CONNECT_OFF for invalid pin pairs
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg2ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP+Awg1BP, Awg1ALTP+Awg1ALTP_dup)));
} // TEST(NOOP)
#endif


#ifdef TEST_CONNECT_ALT_AWG_SIMPLE
TEST(ConnectAltAwgSimple)
{
    PrintTestName();

    // Clean up
    VERBOSE(MATRIX.Disconnect(Awg1ALTP));
    VERBOSE(MATRIX.Disconnect(Awg1ALTN));

    // AP to ALTP
    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP, Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // ALTP to AP
    VERBOSE (MATRIX.Connect(Awg1ALTP, Awg1AP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP, Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // BP to ALTP
    VERBOSE (MATRIX.Connect(Awg1BP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_ON, MATRIX.GetConnectState(Awg1BP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP, Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_ON, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // ALTP to BP
    VERBOSE (MATRIX.Connect(Awg1ALTP, Awg1BP, false));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_ON, MATRIX.GetConnectState(Awg1BP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP, Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_ON, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP, Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AN to ALTN
    VERBOSE (MATRIX.Connect(Awg1AN, Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN, Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN, Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // ALTN to AN
    VERBOSE (MATRIX.Connect(Awg1ALTN, Awg1AN, false));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN, Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN, Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // BN to ALTN
    VERBOSE (MATRIX.Connect(Awg1BN, Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_ON, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN, Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_ON, MATRIX.GetConnectState(Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (MATRIX.Disconnect(Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN, Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // ALTN to BN
    VERBOSE (MATRIX.Connect(Awg1ALTN, Awg1BN, false));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_ON, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN, Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_ON, MATRIX.GetConnectState(Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (MATRIX.Disconnect(Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN, Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AP to ALTP, and AN to ALTN
    VERBOSE (MATRIX.Connect(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP, Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN, Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP+Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AP to ALTP, and ALTN to AN (verify order does not matter)
    VERBOSE (MATRIX.Connect(Awg1AP+Awg1ALTN, Awg1ALTP+Awg1AN, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP, Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN, Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP+Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AP to ALTP, and BN to ALTN
    VERBOSE (MATRIX.Connect(Awg1AP+Awg1BN, Awg1ALTP+Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1BN, CONNECT_ON, MATRIX.GetConnectState(Awg1AP+Awg1BN, Awg1ALTP+Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    //CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (MATRIX.Disconnect(Awg1ALTP+Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP+Awg1BN, Awg1ALTP+Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AN to ALTN, and BP to ALTP
    VERBOSE (MATRIX.Connect(Awg1BP+Awg1AN, Awg1ALTP+Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1BP+Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1BP+Awg1AN, Awg1ALTP+Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP+Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1BP+Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP+Awg1AN, Awg1ALTP+Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
} // TEST(ConnectAltAwgSimple)
#endif


#ifdef TEST_CONNECT_ALT_AWG_COMPLEX
TEST(ConnectAltAwgComplex)
{
    PrintTestName();

    // Clean up
    VERBOSE(MATRIX.Disconnect(Awg1ALTP));
    VERBOSE(MATRIX.Disconnect(Awg1ALTN));

    // Connect AP to ALTP, then connect BP to ALTP and verify AP is disconnected
    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP, Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Connect(Awg1BP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_ON, MATRIX.GetConnectState(Awg1BP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_ON, MATRIX.GetConnectState(Awg1BP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect AP to ALTP and AN to ALTN, disconnect ALTP, verify ALTN is still connected
    VERBOSE (MATRIX.Connect(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect AP to ALTP and AN to ALTN, disconnect ALTN, verify ALTP is still connected
    VERBOSE (MATRIX.Connect(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect AP to ALTP, then connect AP to ALTP and AN to ALTN
    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Connect(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP)));
    VERBOSE_CHECK (checkEqual(Awg1BP, CONNECT_OFF, MATRIX.GetConnectState(Awg1BP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, MATRIX.GetConnectState(Awg1AN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_ON, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP+Awg1ALTN));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1AN, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP+Awg1AN, Awg1ALTP+Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
} // TEST(ConnectAltAwgComplex)
#endif


#ifdef TEST_CONNECT_ALT_AWG_WITH_DSP
TEST(ConnectAltAwgWithDsp)
{
    PrintTestName();

    // Clean up
    VERBOSE(MATRIX.Disconnect(Awg1ALTP));
    VERBOSE(MATRIX.Disconnect(Awg1ALTN));
    VERBOSE (DSP.Disconnect(Awg1AP+Awg1AN+Awg1BP+Awg1BN, DSP_TO_DUT));

    // Connect AP DSP SE, then connect AP to ALTP and verify DSP is off
    VERBOSE (DSP.Connect(Awg1AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, DSP.GetConnectState(Awg1AP, DSP_TO_DUT)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, DSP.GetConnectState(Awg1AP, DSP_TO_DUT)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect DSP DIFF, then connect ALT and verify DSP is off
    VERBOSE (DSP.Connect(Awg1AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, DSP.GetConnectState(Awg1AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_ON, DSP.GetConnectState(Awg1AN, DSP_TO_DUT)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, DSP.GetConnectState(Awg1AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Awg1AN, CONNECT_OFF, DSP.GetConnectState(Awg1AN, DSP_TO_DUT)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Awg1ALTP));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect AP to ALTP, then connect AP DSP SE and verify MATRIX is off
    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(Awg1AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, DSP.GetConnectState(Awg1AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(Awg1AP, DSP_TO_DUT));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect AP to ALTP, then connect AP DSP DIFF and verify MATRIX is off
    VERBOSE (MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(Awg1AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(Awg1AP+Awg1AN, CONNECT_ON, DSP.GetConnectState(Awg1AP+Awg1AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP, Awg1ALTP)));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_OFF, MATRIX.GetConnectState(Awg1AP)));
    VERBOSE_CHECK (checkEqual(Awg1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTP)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(Awg1AP, DSP_TO_DUT));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect ALT, then connect same channel DSP SE and verify MATRIX is off
    VERBOSE (MATRIX.Connect(Awg1BN, Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_ON, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (DSP.Connect(Awg1AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(Awg1AP, CONNECT_ON, DSP.GetConnectState(Awg1AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(Awg1AP, DSP_TO_DUT));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect ALT, then connect same channel DSP DIFF and verify MATRIX is off
    VERBOSE (MATRIX.Connect(Awg1BN, Awg1ALTN, false));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_ON, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Awg1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Awg1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (DSP.Connect(Awg1BP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(Awg1BP+Awg1BN, CONNECT_ON, DSP.GetConnectState(Awg1BP+Awg1BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN, Awg1ALTN)));
    VERBOSE_CHECK (checkEqual(Awg1BN, CONNECT_OFF, MATRIX.GetConnectState(Awg1BN)));
    VERBOSE_CHECK (checkEqual(Awg1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Awg1ALTN)));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    VERBOSE (DSP.Disconnect(Awg1BP, DSP_TO_DUT));
    CHECK_REGISTER(Awg1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Awg1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
} // TEST(ConnectAltAwgWithDsp)
#endif


#ifdef TEST_CONNECT_ALT_DIG_SIMPLE
TEST(ConnectAltDigSimple)
{
    PrintTestName();

    // Clean up
    VERBOSE(MATRIX.Disconnect(Dig1ALTP));
    VERBOSE(MATRIX.Disconnect(Dig1ALTN));

    // AP to ALTP
    VERBOSE (MATRIX.Connect(Dig1AP, Dig1ALTP, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP, Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP, Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // ALTP to AP
    VERBOSE (MATRIX.Connect(Dig1ALTP, Dig1AP, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP, Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP, Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // BP to ALTP
    VERBOSE (MATRIX.Connect(Dig1BP, Dig1ALTP, false));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_ON, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP, Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_ON, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP, Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // ALTP to BP
    VERBOSE (MATRIX.Connect(Dig1ALTP, Dig1BP, false));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_ON, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP, Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_ON, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP, Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AN to ALTN
    VERBOSE (MATRIX.Connect(Dig1AN, Dig1ALTN, false));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN, Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN, Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // ALTN to AN
    VERBOSE (MATRIX.Connect(Dig1ALTN, Dig1AN, false));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN, Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN, Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // BN to ALTN
    VERBOSE (MATRIX.Connect(Dig1BN, Dig1ALTN, false));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_ON, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN, Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_ON, MATRIX.GetConnectState(Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (MATRIX.Disconnect(Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN, Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // ALTN to BN
    VERBOSE (MATRIX.Connect(Dig1ALTN, Dig1BN, false));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_ON, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN, Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_ON, MATRIX.GetConnectState(Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (MATRIX.Disconnect(Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN, Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AP to ALTP, and AN to ALTN
    VERBOSE (MATRIX.Connect(Dig1AP+Dig1AN, Dig1ALTP+Dig1ALTN, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP, Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN, Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP+Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AP to ALTP, and ALTN to AN (verify order does not matter)
    VERBOSE (MATRIX.Connect(Dig1AP+Dig1ALTN, Dig1ALTP+Dig1AN, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP, Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN, Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP+Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AP to ALTP, and BN to ALTN
    VERBOSE (MATRIX.Connect(Dig1AP+Dig1BN, Dig1ALTP+Dig1ALTN, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_ON, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    //CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (MATRIX.Disconnect(Dig1ALTP+Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // AN to ALTN, and BP to ALTP
    VERBOSE (MATRIX.Connect(Dig1BP+Dig1AN, Dig1ALTP+Dig1ALTN, false));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_ON, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP+Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
} // TEST(ConnectAltDigSimple)
#endif


#ifdef TEST_CONNECT_ALT_DIG_COMPLEX
TEST(ConnectAltDigComplex)
{
    PrintTestName();

    // Clean up
    VERBOSE(MATRIX.Disconnect(Dig1ALTP));
    VERBOSE(MATRIX.Disconnect(Dig1ALTN));

    // Connect AP to ALTP, then connect BP to ALTP and verify AP is disconnected
    VERBOSE (MATRIX.Connect(Dig1AP, Dig1ALTP, false));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP, Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Connect(Dig1BP, Dig1ALTP, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_ON, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_ON, MATRIX.GetConnectState(Dig1BP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect AP to ALTP and AN to ALTN, disconnect ALTP, verify ALTN is still connected
    VERBOSE (MATRIX.Connect(Dig1AP+Dig1AN, Dig1ALTP+Dig1ALTN, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect AP to ALTP, then connect AP to ALTP and AN to ALTN
    VERBOSE (MATRIX.Connect(Dig1AP, Dig1ALTP, false));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Connect(Dig1AP+Dig1AN, Dig1ALTP+Dig1ALTN, false));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP)));
    VERBOSE_CHECK (checkEqual(Dig1BP, CONNECT_OFF, MATRIX.GetConnectState(Dig1BP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, MATRIX.GetConnectState(Dig1AN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_ON, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP+Dig1ALTN));
    VERBOSE_CHECK (checkEqual(Dig1AP+Dig1AN, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP+Dig1AN, Dig1ALTP+Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
} // TEST(ConnectAltDigComplex)
#endif


#ifdef TEST_CONNECT_ALT_DIG_WITH_DSP
TEST(ConnectAltDigWithDsp)
{
    PrintTestName();

    // Clean up
    VERBOSE(MATRIX.Disconnect(Dig1ALTP));
    VERBOSE(MATRIX.Disconnect(Dig1ALTN));
    VERBOSE (DSP.Disconnect(Dig1AP+Dig1AN+Dig1BP+Dig1BN, DSP_TO_DUT));

    // Connect AP DSP SE, then connect AP to ALTP and verify DSP is off
    VERBOSE (DSP.Connect(Dig1AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, DSP.GetConnectState(Dig1AP, DSP_TO_DUT)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Connect(Dig1AP, Dig1ALTP, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, DSP.GetConnectState(Dig1AP, DSP_TO_DUT)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect DSP DIFF, then connect ALT and verify DSP is off
    VERBOSE (DSP.Connect(Dig1AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, DSP.GetConnectState(Dig1AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_ON, DSP.GetConnectState(Dig1AN, DSP_TO_DUT)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Connect(Dig1AP, Dig1ALTP, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, DSP.GetConnectState(Dig1AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Dig1AN, CONNECT_OFF, DSP.GetConnectState(Dig1AN, DSP_TO_DUT)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (MATRIX.Disconnect(Dig1ALTP));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect AP to ALTP, then connect AP DSP SE and verify MATRIX is off
    VERBOSE (MATRIX.Connect(Dig1AP, Dig1ALTP, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(Dig1AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, DSP.GetConnectState(Dig1AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(Dig1AP, DSP_TO_DUT));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect AP to ALTP, then connect AP DSP DIFF and verify MATRIX is off
    VERBOSE (MATRIX.Connect(Dig1AP, Dig1ALTP, false));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(Dig1AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(Dig1AP+Dig1AN, CONNECT_ON, DSP.GetConnectState(Dig1AP+Dig1AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP, Dig1ALTP)));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_OFF, MATRIX.GetConnectState(Dig1AP)));
    VERBOSE_CHECK (checkEqual(Dig1ALTP, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTP)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(Dig1AP, DSP_TO_DUT));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect ALT, then connect same channel DSP SE and verify MATRIX is off
    VERBOSE (MATRIX.Connect(Dig1BN, Dig1ALTN, false));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_ON, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (DSP.Connect(Dig1AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(Dig1AP, CONNECT_ON, DSP.GetConnectState(Dig1AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(Dig1AP, DSP_TO_DUT));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect ALT, then connect same channel DSP DIFF and verify MATRIX is off
    VERBOSE (MATRIX.Connect(Dig1BN, Dig1ALTN, false));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_ON, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(Dig1ALTP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    //CHECK_REGISTER(Dig1ALTN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA); // Alt folding does not work in Sim

    VERBOSE (DSP.Connect(Dig1BP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(Dig1BP+Dig1BN, CONNECT_ON, DSP.GetConnectState(Dig1BP+Dig1BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN, Dig1ALTN)));
    VERBOSE_CHECK (checkEqual(Dig1BN, CONNECT_OFF, MATRIX.GetConnectState(Dig1BN)));
    VERBOSE_CHECK (checkEqual(Dig1ALTN, CONNECT_OFF, MATRIX.GetConnectState(Dig1ALTN)));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    VERBOSE (DSP.Disconnect(Dig1BP, DSP_TO_DUT));
    CHECK_REGISTER(Dig1AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(Dig1BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
} // TEST(ConnectAltDigWithDsp)
#endif


#ifdef TEST_CONNECT_VCM_ALT_AWG
TEST(ConnectVcmAltAwg)
{
    // Note: VCM1 and VCM2 share the same register
    PrintTestName();

    // Cleanup
    VERBOSE (MATRIX.Disconnect(Awg1VCMALT));
    VERBOSE (MATRIX.Disconnect(Awg2VCMALT));

    // VCM1 to VCM_ALT
    VERBOSE (MATRIX.Connect(Awg1VCM1, Awg1VCMALT, false));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM2)));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    VERBOSE (MATRIX.Disconnect(Awg1VCMALT));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT)));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x0);

    // Verify pin order does not matter
    VERBOSE (MATRIX.Connect(Awg1VCMALT, Awg1VCM1, false));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM2)));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    VERBOSE (MATRIX.Disconnect(Awg1VCMALT));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT)));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x0);

    // VCM2 to VCM_ALT
    VERBOSE (MATRIX.Connect(Awg1VCM2, Awg1VCMALT, false));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM1)));
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    VERBOSE (MATRIX.Disconnect(Awg1VCMALT));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT)));
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);

    // Verify pin order does not matter
    VERBOSE (MATRIX.Connect(Awg1VCMALT, Awg1VCM2, false));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM1)));
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    VERBOSE (MATRIX.Disconnect(Awg1VCMALT));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT)));
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);

    // Multiple channels
    VERBOSE (MATRIX.Connect(Awg1VCMALT+Awg2VCMALT, Awg1VCM1+Awg2VCM1, false));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM2)));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE_CHECK (checkEqual(Awg2VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg2VCM1, Awg2VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg2VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg2VCMALT, Awg2VCM1)));
    VERBOSE_CHECK (checkEqual(Awg2VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg2VCM1)));
    VERBOSE_CHECK (checkEqual(Awg2VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg2VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg2VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg2VCM2)));
    VERBOSE_CHECK (checkEqual(Awg2VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg2VCM2, Awg2VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg2VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg2VCMALT, Awg2VCM2)));
    CHECK_REGISTER(Awg2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE (MATRIX.Disconnect(Awg1VCMALT+Awg2VCMALT));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT, Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg2VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg2VCM1, Awg2VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg2VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg2VCMALT, Awg2VCM1)));
    VERBOSE_CHECK (checkEqual(Awg2VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg2VCM1)));
    VERBOSE_CHECK (checkEqual(Awg2VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg2VCMALT)));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x0);
    CHECK_REGISTER(Awg2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x0);

    // Connect VCM1, then connect VCM2 and verify VCM1 is disconnected
    VERBOSE (MATRIX.Connect(Awg1VCMALT, Awg1VCM1, false));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE (MATRIX.Connect(Awg1VCMALT, Awg1VCM2, false));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM2, Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_ON, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Awg1VCMALT)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1, Awg1VCMALT)));
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);

    VERBOSE (MATRIX.Disconnect(Awg1VCMALT));
    VERBOSE_CHECK (checkEqual(Awg1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM1)));
    VERBOSE_CHECK (checkEqual(Awg1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCM2)));
    VERBOSE_CHECK (checkEqual(Awg1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Awg1VCMALT)));
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
} // TEST(ConnectVcmAlt)
#endif


#ifdef TEST_CONNECT_VCM_ALT_DIG
TEST(ConnectVcmAltDig)
{
    // Note: VCM1 and VCM2 share the same register
    PrintTestName();

    // Cleanup
    VERBOSE (MATRIX.Disconnect(Dig1VCMALT));
    VERBOSE (MATRIX.Disconnect(Dig2VCMALT));

    // VCM1 to VCM_ALT
    VERBOSE (MATRIX.Connect(Dig1VCM1, Dig1VCMALT, false));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM2)));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    VERBOSE (MATRIX.Disconnect(Dig1VCMALT));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT)));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x0);

    // Verify pin order does not matter
    VERBOSE (MATRIX.Connect(Dig1VCMALT, Dig1VCM1, false));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM2)));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    VERBOSE (MATRIX.Disconnect(Dig1VCMALT));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT)));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x0);

    // VCM2 to VCM_ALT
    VERBOSE (MATRIX.Connect(Dig1VCM2, Dig1VCMALT, false));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM2, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM1)));
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    VERBOSE (MATRIX.Disconnect(Dig1VCMALT));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT)));
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);

    // Verify pin order does not matter
    VERBOSE (MATRIX.Connect(Dig1VCMALT, Dig1VCM2, false));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM2, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM1)));
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    VERBOSE (MATRIX.Disconnect(Dig1VCMALT));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT)));
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);

    // Multiple channels
    VERBOSE (MATRIX.Connect(Dig1VCMALT+Dig2VCMALT, Dig1VCM1+Dig2VCM1, false));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM2)));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE_CHECK (checkEqual(Dig2VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig2VCM1, Dig2VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig2VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig2VCMALT, Dig2VCM1)));
    VERBOSE_CHECK (checkEqual(Dig2VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig2VCM1)));
    VERBOSE_CHECK (checkEqual(Dig2VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig2VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig2VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig2VCM2)));
    VERBOSE_CHECK (checkEqual(Dig2VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig2VCM2, Dig2VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig2VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig2VCMALT, Dig2VCM2)));
    CHECK_REGISTER(Dig2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE (MATRIX.Disconnect(Dig1VCMALT+Dig2VCMALT));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT, Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig2VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig2VCM1, Dig2VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig2VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig2VCMALT, Dig2VCM1)));
    VERBOSE_CHECK (checkEqual(Dig2VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig2VCM1)));
    VERBOSE_CHECK (checkEqual(Dig2VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig2VCMALT)));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x0);
    CHECK_REGISTER(Dig2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x0);

    // Connect VCM1, then connect VCM2 and verify VCM1 is disconnected
    VERBOSE (MATRIX.Connect(Dig1VCMALT, Dig1VCM1, false));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2, Dig1VCMALT)));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE (MATRIX.Connect(Dig1VCMALT, Dig1VCM2, false));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM2, Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_ON, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_ON, MATRIX.GetConnectState(Dig1VCMALT)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1, Dig1VCMALT)));
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);

    VERBOSE (MATRIX.Disconnect(Dig1VCMALT));
    VERBOSE_CHECK (checkEqual(Dig1VCM1, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM1)));
    VERBOSE_CHECK (checkEqual(Dig1VCM2, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCM2)));
    VERBOSE_CHECK (checkEqual(Dig1VCMALT, CONNECT_OFF, MATRIX.GetConnectState(Dig1VCMALT)));
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
} // TEST(ConnectVcmAlt)
#endif


#ifdef TEST_CONNECT_VCM_AWG
TEST(ConnectVcmAwg)
{
    PrintTestName();

    // Cleanup
    VERBOSE (MATRIX.Disconnect(Awg1VCMALT));
    VERBOSE (MATRIX.Disconnect(Awg2VCMALT));

    VERBOSE (MATRIX.Connect(Awg1VCM2, Awg1VCMALT, false));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);

    VERBOSE (MATRIX.Connect(Awg1VCM1));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE (MATRIX.Connect(Awg1VCM2));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);

    VERBOSE (MATRIX.Disconnect(Awg1VCMALT));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);

    // Check multiple pins
    VERBOSE (MATRIX.Connect(Awg1VCM1+Awg2VCM1, Awg1VCMALT+Awg2VCMALT, false));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    CHECK_REGISTER(Awg2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    CHECK_REGISTER(Awg2VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE (MATRIX.Connect(Awg1VCM2+Awg2VCM2));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Awg2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Awg2VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);

    VERBOSE (MATRIX.Disconnect(Awg1VCMALT+Awg2VCMALT));
    CHECK_REGISTER(Awg1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
    CHECK_REGISTER(Awg1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
    CHECK_REGISTER(Awg2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
    CHECK_REGISTER(Awg2VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
} // TEST(ConnectVcm)
#endif


#ifdef TEST_CONNECT_VCM_DIG
TEST(ConnectVcmDig)
{
    PrintTestName();

    // Cleanup
    VERBOSE (MATRIX.Disconnect(Dig1VCMALT));
    VERBOSE (MATRIX.Disconnect(Dig2VCMALT));

    VERBOSE (MATRIX.Connect(Dig1VCM2, Dig1VCMALT, false));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);

    VERBOSE (MATRIX.Connect(Dig1VCM1));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE (MATRIX.Connect(Dig1VCM2));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);

    VERBOSE (MATRIX.Disconnect(Dig1VCMALT));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);

    // Check multiple pins
    VERBOSE (MATRIX.Connect(Dig1VCM1+Dig2VCM1, Dig1VCMALT+Dig2VCMALT, false));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    CHECK_REGISTER(Dig2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);
    CHECK_REGISTER(Dig2VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x1);

    VERBOSE (MATRIX.Connect(Dig1VCM2+Dig2VCM2));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Dig2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);
    CHECK_REGISTER(Dig2VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x5);

    VERBOSE (MATRIX.Disconnect(Dig1VCMALT+Dig2VCMALT));
    CHECK_REGISTER(Dig1VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
    CHECK_REGISTER(Dig1VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
    CHECK_REGISTER(Dig2VCM1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
    CHECK_REGISTER(Dig2VCM2, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_MUX), VCM_CONNECT_VCM_ALT_OFFSET, 0x4);
} // TEST(ConnectVcm)
#endif

#ifdef TEST_DATA_SEQUENCER
TEST(DataSequencerNegative)
{
    PrintTestName();

    SEQ.BeginRecording("NegativeTest");
    NEGATIVE(MATRIX.GetConnectState(Awg1AP));
    NEGATIVE(MATRIX.GetConnectState(Awg1AP, Awg1ALTP));
    NEGATIVE(MATRIX.GetConnectState(Dig1AP));
    NEGATIVE(MATRIX.GetConnectState(Dig1AP, Dig1ALTP));
    SEQ.EndRecording();
    SEQ.DeleteAll();
}

TEST(DataSequencerPositive)
{
    // Basic positive test: Call API's that support Data Sequencer and verify that no error is thrown
    PrintTestName();

    SEQ.BeginRecording("PositiveTest");
    VERBOSE(MATRIX.Connect(Awg1AP, Awg1ALTP, false));
    VERBOSE(MATRIX.Connect(Awg1VCM1));
    VERBOSE(MATRIX.Disconnect(Awg1ALTP));
    VERBOSE(MATRIX.Connect(Dig1AP, Dig1ALTP, false));
    VERBOSE(MATRIX.Connect(Dig1VCM1));
    VERBOSE(MATRIX.Disconnect(Dig1ALTP));
    SEQ.EndRecording();
    SEQ.DeleteAll();
}
#endif


#ifdef TEST_EXTENDED_VALIDATION
TEST(ExtendedValidationTestAwg)
{
    PrintTestName();
    vector<AwgExtValStruct> tests = {
//      priorConnection      newAltConn     newDspConn           altPin     connectMode  sameMode? altOnly?  Subtest #
        {"awg1ap",               "awg1bp",   "awg1bn",          "awg1altp",   DSP_MODE_SE,  true,   false }, // 1
        {"awg1bp",               "awg1ap",   "awg1an",          "awg1altp", DSP_MODE_DIFF,  true,   false }, // 2
        {"awg1an",               "awg1bn",   "awg1bp",          "awg1altn",   DSP_MODE_SE, false,   false }, // 3
        {"awg1bn",               "awg1an",   "awg1ap",          "awg1altn", DSP_MODE_DIFF, false,   false }, // 4
        {"awg1ap+awg1an", "awg1bp+awg1bn",   "awg1bn", "awg1altp+awg1altn",   DSP_MODE_SE,  true,    true }, // 5
        {"awg1bp+awg1bn", "awg1ap+awg1bn",   "awg1an", "awg1altp+awg1altn", DSP_MODE_DIFF,  true,    true }, // 6
        {"awg1an+awg1bp", "awg1bn+awg1ap",   "awg1bp", "awg1altn+awg1altp",   DSP_MODE_SE, false,    true }, // 7
        {"awg1bn+awg1ap", "awg1an+awg1bp",   "awg1ap", "awg1altn+awg1altp", DSP_MODE_DIFF, false,    true }, // 8
     };

    VERBOSE (setExtendedValidation(true));

    for (int testNum(0); testNum < tests.size(); ++testNum) {
        DSPConnectModeS connectMode1 = tests[testNum].connectMode;
        DSPConnectModeS connectMode2 = (tests[testNum].sameMode ? connectMode1 : ((connectMode1 == DSP_MODE_SE) ? (DSPConnectModeS)DSP_MODE_DIFF : (DSPConnectModeS)DSP_MODE_SE));
        PinML testPin1(tests[testNum].testPin1);
        PinML testPin2(tests[testNum].testPin2);
        PinML testPin3(tests[testNum].testPin3);
        PinML altPin(tests[testNum].altPin);
        std::cout << "----- Subtest " << (testNum+1) << " of " << tests.size() << ": Testing pin " << tests[testNum].testPin1 << ", connect mode going from " << connectMode1 << " to " << connectMode2 << " -----" << std::endl;

        // ALT to ALT
        VERBOSE(MATRIX.Connect(testPin1, altPin, false));
        NEGATIVE(MATRIX.Connect(testPin2, altPin, false));
        VERBOSE(MATRIX.Disconnect(altPin));

        // ALT to DSP different pin
        VERBOSE(MATRIX.Connect(testPin1, altPin, false));
        NEGATIVE(DSP.Connect(testPin3, DSP_TO_DUT, connectMode1));
        VERBOSE(DSP.Disconnect(testPin3, DSP_TO_DUT));

        // ALT to LB different pin
        VERBOSE(MATRIX.Connect(testPin1, altPin, false));
        NEGATIVE(DSP.Connect(testPin3, DSP_LOOPBACK, connectMode1));
        VERBOSE(DSP.Disconnect(testPin3, DSP_LOOPBACK));

        if (!tests[testNum].altOnly) {
            // ALT to DSP same pin
            VERBOSE(MATRIX.Connect(testPin1, altPin, false));
            NEGATIVE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            VERBOSE(DSP.Disconnect(testPin1, DSP_TO_DUT));

            // ALT to LB same pin
            VERBOSE(MATRIX.Connect(testPin1, altPin, false));
            NEGATIVE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode1));
            VERBOSE(DSP.Disconnect(testPin1, DSP_LOOPBACK));

            // DSP to DSP
            VERBOSE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            NEGATIVE(DSP.Connect(testPin2, DSP_TO_DUT, connectMode2));
            VERBOSE(DSP.Disconnect(testPin2, DSP_TO_DUT));

            // DSP to ALT same pin
            VERBOSE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            NEGATIVE(MATRIX.Connect(testPin1, altPin, false));
            VERBOSE(MATRIX.Disconnect(altPin));

            // DSP to ALT different pin
            VERBOSE(DSP.Connect(testPin3, DSP_TO_DUT, connectMode1));
            NEGATIVE(MATRIX.Connect(testPin1, altPin, false));
            VERBOSE(MATRIX.Disconnect(altPin));

            // DSP to LB same pin
            VERBOSE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            NEGATIVE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode2));
            VERBOSE(DSP.Disconnect(testPin1, DSP_LOOPBACK));

            // DSP to LB different pin
            VERBOSE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            NEGATIVE(DSP.Connect(testPin3, DSP_LOOPBACK, connectMode2));
            VERBOSE(DSP.Disconnect(testPin3, DSP_LOOPBACK));

            // LB to LB
            VERBOSE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode1));
            NEGATIVE(DSP.Connect(testPin2, DSP_LOOPBACK, connectMode2));
            VERBOSE(DSP.Disconnect(testPin2, DSP_LOOPBACK));

            // LB to DSP same pin
            VERBOSE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode1));
            NEGATIVE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode2));
            VERBOSE(DSP.Disconnect(testPin1, DSP_TO_DUT));

            // LB to DSP different pin
            VERBOSE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode1));
            NEGATIVE(DSP.Connect(testPin3, DSP_TO_DUT, connectMode2));
            VERBOSE(DSP.Disconnect(testPin3, DSP_TO_DUT));

            // LB to ALT same pin
            VERBOSE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode1));
            NEGATIVE(MATRIX.Connect(testPin1, altPin, false));
            VERBOSE(MATRIX.Disconnect(altPin));

            // LB to ALT different pin
            VERBOSE(DSP.Connect(testPin3, DSP_LOOPBACK, connectMode1));
            NEGATIVE(MATRIX.Connect(testPin1, altPin, false));
            VERBOSE(MATRIX.Disconnect(altPin));
        }
    }
    VERBOSE (setExtendedValidation(false));
}

TEST(ExtendedValidationTestDig)
{
    PrintTestName();
    vector<DigExtValStruct> tests = {
//      priorConnection      newAltConn     newDspConn   awg1                   awg2      awg3              altPin     connectMode  sameMode? altOnly?  Subtest #
        {"dig1ap",               "dig1bp",   "dig1bn", "awg1ap",               "awg1bp", "awg1bn",          "dig1altp",   DSP_MODE_SE,  true,   false }, // 1
        {"dig1bp",               "dig1ap",   "dig1an", "awg1bp",               "awg1ap", "awg1an",          "dig1altp", DSP_MODE_DIFF,  true,   false }, // 2
        {"dig1an",               "dig1bn",   "dig1bp", "awg1an",               "awg1bn", "awg1bp",          "dig1altn",   DSP_MODE_SE, false,   false }, // 3
        {"dig1bn",               "dig1an",   "dig1ap", "awg1bn",               "awg1an", "awg1ap",          "dig1altn", DSP_MODE_DIFF, false,   false }, // 4
        {"dig1ap+dig1an", "dig1bp+dig1bn",   "dig1bn", "awg1ap+awg1an", "awg1bp+awg1bn", "awg1bn", "dig1altp+dig1altn",   DSP_MODE_SE,  true,    true }, // 5
        {"dig1bp+dig1bn", "dig1ap+dig1an",   "dig1an", "awg1bp+awg1bn", "awg1ap+awg1an", "awg1an", "dig1altp+dig1altn", DSP_MODE_DIFF,  true,    true }, // 6
        {"dig1an+dig1bp", "dig1bn+dig1ap",   "dig1bp", "awg1an+awg1bp", "awg1bn+awg1ap", "awg1bp", "dig1altn+dig1altp",   DSP_MODE_SE, false,    true }, // 7
        {"dig1bn+dig1ap", "dig1an+dig1bp",   "dig1ap", "awg1bn+awg1ap", "awg1an+awg1bp", "awg1ap", "dig1altn+dig1altp", DSP_MODE_DIFF, false,    true }, // 8
     };

    VERBOSE (setExtendedValidation(true));

    for (int testNum(0); testNum < tests.size(); ++testNum) {
        DSPConnectModeS connectMode1 = tests[testNum].connectMode;
        DSPConnectModeS connectMode2 = (tests[testNum].sameMode ? connectMode1 : ((connectMode1 == DSP_MODE_SE) ? (DSPConnectModeS)DSP_MODE_DIFF : (DSPConnectModeS)DSP_MODE_SE));
        PinML testPin1(tests[testNum].testPin1);
        PinML testPin2(tests[testNum].testPin2);
        PinML testPin3(tests[testNum].testPin3);
        PinML awgPin1(tests[testNum].awgPin1);
        PinML awgPin2(tests[testNum].awgPin2);
        PinML awgPin3(tests[testNum].awgPin3);
        PinML altPin(tests[testNum].altPin);
        std::cout << "----- Subtest " << (testNum+1) << " of " << tests.size() << ": Testing pin " << tests[testNum].testPin1 << ", connect mode going from " << connectMode1 << " to " << connectMode2 << " -----" << std::endl;

        // ALT to ALT
        VERBOSE(MATRIX.Connect(testPin1, altPin, false));
        NEGATIVE(MATRIX.Connect(testPin2, altPin, false));
        VERBOSE(MATRIX.Disconnect(altPin));

        // ALT to DSP different pin
        VERBOSE(MATRIX.Connect(testPin1, altPin, false));
        NEGATIVE(DSP.Connect(testPin3, DSP_TO_DUT, connectMode1));
        VERBOSE(DSP.Disconnect(testPin3, DSP_TO_DUT));

        // ALT to LB different pin
        VERBOSE(MATRIX.Connect(testPin1, altPin, false));
        VERBOSE(DSP.Connect(awgPin3, DSP_LOOPBACK, connectMode1));
        NEGATIVE(DSP.Connect(testPin3, DSP_LOOPBACK, connectMode1));
        VERBOSE(DSP.Disconnect(testPin3, DSP_LOOPBACK));
        VERBOSE(DSP.Disconnect(awgPin3, DSP_LOOPBACK));

        if (!tests[testNum].altOnly) {
            // ALT to DSP same pin
            VERBOSE(MATRIX.Connect(testPin1, altPin, false));
            NEGATIVE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            VERBOSE(DSP.Disconnect(testPin1, DSP_TO_DUT));

            // ALT to LB same pin
            VERBOSE(MATRIX.Connect(testPin1, altPin, false));
            VERBOSE(DSP.Connect(awgPin1, DSP_LOOPBACK, connectMode1));
            NEGATIVE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode1));
            VERBOSE(DSP.Disconnect(testPin1, DSP_LOOPBACK));
            VERBOSE(DSP.Disconnect(awgPin1, DSP_LOOPBACK));

            // DSP to DSP
            VERBOSE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            NEGATIVE(DSP.Connect(testPin2, DSP_TO_DUT, connectMode2));
            VERBOSE(DSP.Disconnect(testPin2, DSP_TO_DUT));

            // DSP to ALT same pin
            VERBOSE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            NEGATIVE(MATRIX.Connect(testPin1, altPin, false));
            VERBOSE(MATRIX.Disconnect(altPin));

            // DSP to ALT different pin
            VERBOSE(DSP.Connect(testPin3, DSP_TO_DUT, connectMode1));
            NEGATIVE(MATRIX.Connect(testPin1, altPin, false));
            VERBOSE(MATRIX.Disconnect(altPin));

            // DSP to LB same pin
            VERBOSE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            VERBOSE(DSP.Connect(awgPin1, DSP_LOOPBACK, connectMode2));
            NEGATIVE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode2));
            VERBOSE(DSP.Disconnect(testPin1, DSP_LOOPBACK));
            VERBOSE(DSP.Disconnect(awgPin1, DSP_LOOPBACK));

            // DSP to LB different pin
            VERBOSE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode1));
            VERBOSE(DSP.Connect(awgPin3, DSP_LOOPBACK, connectMode2));
            NEGATIVE(DSP.Connect(testPin3, DSP_LOOPBACK, connectMode2));
            VERBOSE(DSP.Disconnect(testPin3, DSP_LOOPBACK));
            VERBOSE(DSP.Disconnect(awgPin3, DSP_LOOPBACK));

            // LB to LB -> Impossible for DIG due to LB connection protection

            // LB to DSP same pin
            VERBOSE(DSP.Connect(awgPin1, DSP_LOOPBACK, connectMode1));
            VERBOSE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode1));
            NEGATIVE(DSP.Connect(testPin1, DSP_TO_DUT, connectMode2));
            VERBOSE(DSP.Disconnect(testPin1, DSP_TO_DUT));
            VERBOSE(DSP.Disconnect(awgPin1, DSP_LOOPBACK));

            // LB to DSP different pin
            VERBOSE(DSP.Connect(awgPin1, DSP_LOOPBACK, connectMode1));
            VERBOSE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode1));
            NEGATIVE(DSP.Connect(testPin3, DSP_TO_DUT, connectMode2));
            VERBOSE(DSP.Disconnect(testPin3, DSP_TO_DUT));
            VERBOSE(DSP.Disconnect(awgPin1, DSP_LOOPBACK));

            // LB to ALT same pin
            VERBOSE(DSP.Connect(awgPin1, DSP_LOOPBACK, connectMode1));
            VERBOSE(DSP.Connect(testPin1, DSP_LOOPBACK, connectMode1));
            NEGATIVE(MATRIX.Connect(testPin1, altPin, false));
            VERBOSE(MATRIX.Disconnect(altPin));
            VERBOSE(DSP.Disconnect(awgPin1, DSP_LOOPBACK));

            // LB to ALT different pin
            VERBOSE(DSP.Connect(awgPin3, DSP_LOOPBACK, connectMode1));
            VERBOSE(DSP.Connect(testPin3, DSP_LOOPBACK, connectMode1));
            NEGATIVE(MATRIX.Connect(testPin1, altPin, false));
            VERBOSE(MATRIX.Disconnect(altPin));
            VERBOSE(DSP.Disconnect(awgPin3, DSP_LOOPBACK));
        }
    }
    VERBOSE (setExtendedValidation(false));
}
#endif
