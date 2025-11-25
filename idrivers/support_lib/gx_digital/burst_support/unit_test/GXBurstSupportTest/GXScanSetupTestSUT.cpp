// ****************************** Unison ***************************************
// GXScanSetupTestSUT.cpp
// Unit test code for testing GX Scan Setup support classes.
// ****************************** Unison ***************************************

#include <algorithm>
#include <PatternLV.hxx>

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>  // global definitions

#include "support_lib/gx_digital/burst_support/GX_PatternExec.h"

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Set the environment variable SUT_DEBUG before executing the test. (e.g., $ setenv SUT_DEBUG 0x1; GXScanSetupTestSUT.ut)
// BIT_0  = 0x00000001 - Ununsed
// BIT_1  = 0x00000002 - Ununsed
// BIT_2  = 0x00000004 - Ununsed
// BIT_3  = 0x00000008 - Ununsed
// BIT_30 = 0x40000000 - To enable the debug dump of GX_ScanSetup (ENABLE_SCAN_SETUP_DUMP)

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

namespace {
    int sut_debug_code = 0;
    const int ENABLE_SCAN_SETUP_DUMP = 0x40000000;

    typedef std::map<unsigned int, std::vector<unsigned int> > UniquePgidPerSegmentMap;

    unsigned int lowestSegId = 0xFFFFFFFF;
    unsigned int highestSegId = 0;

    struct ScanResolveExpectData {
        unsigned int ScanMode;                 // 0 = X1, 1 = X2, 2 = X4, 3 = X8
        unsigned int MaxScanBusPerSegment;     // 1 <= ScanBuses <= 64
        unsigned int NumScanBusPerSegment[3];  // Number of scan buses per segment
        unsigned int ScanBusPerSegment[3][64]; // Scan Buses/Pgid falling per segment
    };

    bool CheckScanResolveData(UnitTest::TestResults& testResults_,
                              const UnitTest::TestDetails& m_details,
                              const GX_ScanSetup& ScanSetup,
                              const ScanResolveExpectData& TestData)
    {
        bool status = true;
        CHECK_EQUAL(TestData.ScanMode, ScanSetup.getDspcModeAssignment());
        if (TestData.ScanMode != ScanSetup.getDspcModeAssignment()) {
            status = false;
        }
        CHECK_EQUAL(TestData.MaxScanBusPerSegment, ScanSetup.getMaxNumScanBusCount());
        if (TestData.MaxScanBusPerSegment != ScanSetup.getMaxNumScanBusCount()) {
            status = false;
        }
        const UniquePgidPerSegmentMap &uniqueScanBusPerSegment = ScanSetup.getSegChanOffsetMap();
        for (int segIdx = 0; segIdx < 3; ++segIdx) {
            if (TestData.NumScanBusPerSegment[segIdx] > 0) {
                if (uniqueScanBusPerSegment.find(lowestSegId+segIdx) != uniqueScanBusPerSegment.end()) {
                    const std::vector<unsigned int> &ScanBusIds = uniqueScanBusPerSegment.at(lowestSegId+segIdx);
                    int numScanBusPerSegment = ScanBusIds.size();
                    CHECK_EQUAL(TestData.NumScanBusPerSegment[segIdx], numScanBusPerSegment);
                    for (int busIdx = 0; busIdx < numScanBusPerSegment; ++busIdx) {
                        CHECK_EQUAL(TestData.ScanBusPerSegment[segIdx][busIdx], ScanBusIds[busIdx]);
                        if (TestData.ScanBusPerSegment[segIdx][busIdx] != ScanBusIds[busIdx]) {
                            status = false;
                        }
                    }
                }
                else {
                    status = false;
                }
            }
        }
        return status;
    } // CheckScanResolveData()
} // namespace

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;
    return (code);
} // htoi ()

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    const char *SUT_DEBUG_STRING = getenv("SUT_DEBUG");
    if (SUT_DEBUG_STRING != NULL) {
        sut_debug_code = htoi(SUT_DEBUG_STRING);
        std::cout << "SUT_DEBUG (input string) : " << SUT_DEBUG_STRING << " - sut_debug_code : " << sut_debug_code << " (0x" << std::hex << sut_debug_code << std::dec << ")" << std::endl;
    } // if (SUT_DEBUG_STRING != NULL)

    // Identify the segments which we will be testing
    // Adapterboard has been setup to use 3 segments at present
    {
        PinML AllPins = "AllPins";
        utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            unsigned int pinSegId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
            if (pinSegId < lowestSegId) {
                lowestSegId = pinSegId;
            }
            if (pinSegId > highestSegId) {
                highestSegId = pinSegId;
            }
        }
        CHECK(lowestSegId != 0xFFFFFFFF);
        CHECK(highestSegId != 0);
        CHECK_EQUAL(lowestSegId+2, highestSegId);
    }
} // TEST (SetGlobalDebugEnvironment)

// ---------------------------------------------------------------------------

static void DumpGXScanSetup(const GX_ScanSetup* ScanSetupPtr)
{
    if (sut_debug_code & ENABLE_SCAN_SETUP_DUMP) {
        if (ScanSetupPtr != NULL) {
            ScanSetupPtr->debugDump(stdout, 4);
        }
        else {
            std::cout << "ScanSetupPtr == NULL" << std::endl;
        }
    }
}

// ---------------------------------------------------------------------------

//============================================================================
// Test GX_ScanSetup class operation
//============================================================================
TEST(GX_ScanSetupTest)
{
    std::cout << std::endl;
    std::cout << "Start of GX_ScanSetupTest Test" << std::endl;

    // Create multiple ScanSetup. Check for unique ScanSetup creation.
    // Test : NumPins=2, ScanMode=X1, MaxScanBusPerSegment=2, NumSegmentsUsed=3
    {
        std::cout << "    Testing ScanSetup(\"P000+P001\")" << std::endl;
        PinML ScanSetup_pins = "P000+P001";
        int ScanSetupId = GX_ScanSetup::submitScanSetup(ScanSetup_pins);
        CHECK(ScanSetupId >= 0);
        GX_ScanSetup* ScanSetupPtr = GX_ScanSetup::getScanSetup(ScanSetupId);
        CHECK(ScanSetupPtr != NULL);
        DumpGXScanSetup(ScanSetupPtr);
        // Check that multiple call using ScanId gives same ScanSetup object
        GX_ScanSetup* DupScanSetupPtr = GX_ScanSetup::getScanSetup(ScanSetupId);
        CHECK_EQUAL(ScanSetupPtr, DupScanSetupPtr);

        if (ScanSetupPtr != NULL) {
            bool resolve_status = ScanSetupPtr->Resolve();
            CHECK_EQUAL(true, resolve_status);
            DumpGXScanSetup(ScanSetupPtr);
            ScanResolveExpectData TestData = {
                0,                            // ScanMode
                2,                            // MaxScanBusPerSegment
                { 2, 2, 2 },                  // NumScanBusPerSegment
                {{ 0, 1 },                    // ScanBusPerSegment[0]
                 { 0, 1 },                    // ScanBusPerSegment[1]
                 { 0, 1 }                     // ScanBusPerSegment[2]
                }
            };
            CHECK(CheckScanResolveData(testResults_, m_details, *ScanSetupPtr, TestData) == true);
        }

        // Same pins but with different pin order (same ScanSetup)
        PinML Swapped_ScanSetup_pins = "P001+P000";
        int SwappedScanSetupId = GX_ScanSetup::submitScanSetup(Swapped_ScanSetup_pins);
        CHECK_EQUAL(ScanSetupId, SwappedScanSetupId);
    }

    // Test : NumPins=8, ScanMode=X1, MaxScanBusPerSegment=8, NumSegmentsUsed=3
    {
        std::cout << "    Testing ScanSetup(\"P000+P001+P002+P003+P004+P005+P006+P007\")" << std::endl;
        PinML ScanSetup_pins = "P000+P001+P002+P003+P004+P005+P006+P007";
        int ScanSetupId = GX_ScanSetup::submitScanSetup(ScanSetup_pins);
        CHECK(ScanSetupId >= 0);
        GX_ScanSetup* ScanSetupPtr = GX_ScanSetup::getScanSetup(ScanSetupId);
        CHECK(ScanSetupPtr != NULL);
        if (ScanSetupPtr != NULL) {
            CHECK_EQUAL(true, ScanSetupPtr->Resolve());
            DumpGXScanSetup(ScanSetupPtr);
            ScanResolveExpectData TestData = {
                0,                            // ScanMode
                8,                            // MaxScanBusPerSegment
                { 2, 8, 4 },                  // NumScanBusPerSegment
                {{ 0, 1 },                    // ScanBusPerSegment[0]
                 { 2, 3, 4, 5, 6, 7, 0, 1 },  // ScanBusPerSegment[1]
                 { 0, 1, 6, 7 }               // ScanBusPerSegment[2]
                }
            };
            CHECK(CheckScanResolveData(testResults_, m_details, *ScanSetupPtr, TestData) == true);
        }
    }

    // Test : NumPins=9, ScanMode=X2, MaxScanBusPerSegment=9, NumSegmentsUsed=3
    {
        std::cout << "    Testing ScanSetup(\"P000+P001+P002+P003+P004+P005+P006+P007+P008+P009\")" << std::endl;
        PinML ScanSetup_pins = "P000+P001+P002+P003+P004+P005+P006+P007+P008+P009";
        int ScanSetupId = GX_ScanSetup::submitScanSetup(ScanSetup_pins);
        CHECK(ScanSetupId >= 0);
        GX_ScanSetup* ScanSetupPtr = GX_ScanSetup::getScanSetup(ScanSetupId);
        CHECK(ScanSetupPtr != NULL);
        if (ScanSetupPtr != NULL) {
            CHECK_EQUAL(true, ScanSetupPtr->Resolve());
            DumpGXScanSetup(ScanSetupPtr);
            ScanResolveExpectData TestData = {
                1,                            // ScanMode
                10,                           // MaxScanBusPerSegment
                { 2, 10, 6 },                 // NumScanBusPerSegment
                {{ 0, 1 },                    // ScanBusPerSegment[0]
                 { 2, 3, 4, 5, 6, 7, 8, 9, 0, 1 }, // ScanBusPerSegment[1]
                 { 0, 1, 6, 7, 8, 9 }         // ScanBusPerSegment[2]
                }
            };
            CHECK(CheckScanResolveData(testResults_, m_details, *ScanSetupPtr, TestData) == true);
        }
    }

    // Test : NumPins=6, ScanMode=X1, MaxScanBusPerSegment=6, NumSegmentsUsed=2
    {
        std::cout << "    Testing ScanSetup(\"P016+P017+P018+P019+P020+P021\")" << std::endl;
        PinML ScanSetup_pins = "P016+P017+P018+P019+P020+P021";
        int ScanSetupId = GX_ScanSetup::submitScanSetup(ScanSetup_pins);
        CHECK(ScanSetupId >= 0);
        GX_ScanSetup* ScanSetupPtr = GX_ScanSetup::getScanSetup(ScanSetupId);
        CHECK(ScanSetupPtr != NULL);
        if (ScanSetupPtr != NULL) {
            CHECK_EQUAL(true, ScanSetupPtr->Resolve());
            DumpGXScanSetup(ScanSetupPtr);
            ScanResolveExpectData TestData = {
                0,                            // ScanMode
                6,                            // MaxScanBusPerSegment
                { 6, 0, 6 },                  // NumScanBusPerSegment
                {{ 16, 17, 18, 19, 20, 21 },  // ScanBusPerSegment[0]
                 { },                         // ScanBusPerSegment[1]
                 { 16, 17, 18, 19, 20, 21 }   // ScanBusPerSegment[2]
                }
            };
            CHECK(CheckScanResolveData(testResults_, m_details, *ScanSetupPtr, TestData) == true);
        }
    }

    // Test : NumPins=2, ScanMode=X1, MaxScanBusPerSegment=2, NumSegmentsUsed=2
    {
        std::cout << "    Testing ScanSetup(\"P048+P049\")" << std::endl;
        PinML ScanSetup_pins = "P048+P049";
        int ScanSetupId = GX_ScanSetup::submitScanSetup(ScanSetup_pins);
        CHECK(ScanSetupId >= 0);
        GX_ScanSetup* ScanSetupPtr = GX_ScanSetup::getScanSetup(ScanSetupId);
        CHECK(ScanSetupPtr != NULL);
        if (ScanSetupPtr != NULL) {
            CHECK_EQUAL(true, ScanSetupPtr->Resolve());
            DumpGXScanSetup(ScanSetupPtr);
            ScanResolveExpectData TestData = {
                0,                            // ScanMode
                2,                            // MaxScanBusPerSegment
                { 2, 0, 0 },                  // NumScanBusPerSegment
                {{ 48, 49 },                  // ScanBusPerSegment[0]
                 { },                         // ScanBusPerSegment[1]
                 { }                          // ScanBusPerSegment[2]
                }
            };
            CHECK(CheckScanResolveData(testResults_, m_details, *ScanSetupPtr, TestData) == true);
        }
    }

    // Test : NumPins=10, ScanMode=X1, MaxScanBusPerSegment=8, NumSegmentsUsed=3
    {
        std::cout << "    Testing ScanSetup(\"P048+P049+P050+P051+P052+P053+P060+P061+P062+P063\")" << std::endl;
        PinML ScanSetup_pins = "P048+P049+P050+P051+P052+P053+P060+P061+P062+P063";
        int ScanSetupId = GX_ScanSetup::submitScanSetup(ScanSetup_pins);
        CHECK(ScanSetupId >= 0);
        GX_ScanSetup* ScanSetupPtr = GX_ScanSetup::getScanSetup(ScanSetupId);
        CHECK(ScanSetupPtr != NULL);
        if (ScanSetupPtr != NULL) {
            CHECK_EQUAL(true, ScanSetupPtr->Resolve());
            DumpGXScanSetup(ScanSetupPtr);
            ScanResolveExpectData TestData = {
                0,                            // ScanMode
                8,                            // MaxScanBusPerSegment
                { 6, 8, 6 },                  // NumScanBusPerSegment
                {{ 48, 49, 60, 61, 62, 63 },  // ScanBusPerSegment[0]
                 { 50, 51, 52, 53, 60, 61, 62, 63 }, // ScanBusPerSegment[1]
                 { 52, 53, 60, 61, 62, 63 }   // ScanBusPerSegment[2]
                }
            };
            CHECK(CheckScanResolveData(testResults_, m_details, *ScanSetupPtr, TestData) == true);
        }
    }

    // Test : NumPins=2, ScanMode=X1, MaxScanBusPerSegment=1, NumSegmentsUsed=2
    {
        std::cout << "    Testing ScanSetup(\"P048+P053\")" << std::endl;
        PinML ScanSetup_pins = "P048+P053";
        int ScanSetupId = GX_ScanSetup::submitScanSetup(ScanSetup_pins);
        CHECK(ScanSetupId >= 0);
        GX_ScanSetup* ScanSetupPtr = GX_ScanSetup::getScanSetup(ScanSetupId);
        CHECK(ScanSetupPtr != NULL);
        if (ScanSetupPtr != NULL) {
            CHECK_EQUAL(true, ScanSetupPtr->Resolve());
            DumpGXScanSetup(ScanSetupPtr);
            ScanResolveExpectData TestData = {
                0,                            // ScanMode
                1,                            // MaxScanBusPerSegment
                { 1, 0, 1 },                  // NumScanBusPerSegment
                {{ 48 },                      // ScanBusPerSegment[0]
                 { },                         // ScanBusPerSegment[1]
                 { 53 }                       // ScanBusPerSegment[2]
                }
            };
            CHECK(CheckScanResolveData(testResults_, m_details, *ScanSetupPtr, TestData) == true);
        }
    }

    // Test : NumPins=2, ScanMode=X1, MaxScanBusPerSegment=1, NumSegmentsUsed=3
    {
        std::cout << "    Testing ScanSetup(\"AllPins\")" << std::endl;
        PinML ScanSetup_pins = "P000+P002+P004+P006+P008+P010+P012+P014+P016+P018+P020+P022+P024+P026+P028+P030+P032+P034+P036+P038+P040+P042+P044+P046+P048+P050+P052+P054+P056+P058+P060+P062+\
                                P001+P003+P005+P007+P009+P011+P013+P015+P017+P019+P021+P023+P025+P027+P029+P031+P033+P035+P037+P039+P041+P043+P045+P047+P049+P051+P053+P055+P057+P059+P061+P063";
        int ScanSetupId = GX_ScanSetup::submitScanSetup(ScanSetup_pins);
        CHECK(ScanSetupId >= 0);
        GX_ScanSetup* ScanSetupPtr = GX_ScanSetup::getScanSetup(ScanSetupId);
        CHECK(ScanSetupPtr != NULL);
        if (ScanSetupPtr != NULL) {
            CHECK_EQUAL(true, ScanSetupPtr->Resolve());
            DumpGXScanSetup(ScanSetupPtr);
            ScanResolveExpectData TestData = {
                3,                            // ScanMode
                52,                           // MaxScanBusPerSegment
                { 46, 40, 52 },               // NumScanBusPerSegment
                {{  0, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 54, 56, 58, 60, 62,  1, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 55, 57, 59, 61, 63 }, // ScanBusPerSegment[0]
                 {  2,  4,  6,  8, 10, 12, 14, 50,  3,  5,  7,  9, 11, 13, 15, 51,  0, 38, 40, 42, 44, 46, 52, 54, 56, 58, 60, 62,  1, 39, 41, 43, 45, 47, 53, 55, 57, 59, 61, 63 }, // ScanBusPerSegment[1]
                 { 52, 53, 30, 32, 34, 36, 31, 33, 35, 37,  0,  6,  8, 10, 16, 18, 20, 22, 24, 26, 28, 38, 40, 42, 44, 46, 54, 56, 58, 60, 62,  1,  7,  9, 11, 17, 19, 21, 23, 25, 27, 29, 39, 41, 43, 45, 47, 55, 57, 59, 61, 63 } // ScanBusPerSegment[2]
                }
            };
            CHECK(CheckScanResolveData(testResults_, m_details, *ScanSetupPtr, TestData) == true);
        }
    }

    std::cout << "End of GX_ScanSetupTest Test" << std::endl << std::endl;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

LOAD_OBJECTS_RUN_ALL("GXScanSetupTestSUT.una");

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
