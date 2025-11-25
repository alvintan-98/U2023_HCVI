////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala
// Module:      TestHsioIteratorLIB.cpp
// Created:     April 18, 2011
//
// Description: Test library for checking HsioIterator.
//              Uses AdapterBoard 'MyHsioAdapterBoard' defined in TestHsioIteratorEUT.uno for testing.
//
////////////////////////////////////////////////////////////////////////////////
//

#include "UnisonDriver.h"
#include "UTLErrorHandler.hxx"
#include <mtplib/mtp_client.hxx>
#include <unit_test/LtxUtso.h>
#include <iomanip>

#include "HsioIterator.h"

using namespace std;


//-----------------------------------------------------------------------------
// TESTS - run in simulation only
//-----------------------------------------------------------------------------

static int hut_debug_code = 0;

// ---------------------------------------------------------------------------

static int
htoi (const char* s)
{
    int i;
    std::istringstream (s) >> std::hex >> i;

    return (i);
} // htoi ()

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    const char *HUT_DEBUG_STRING = getenv ("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi (HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << std::hex << hut_debug_code << std::dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
} // TEST (SetGlobalDebugEnvironment)

// ---------------------------------------------------------------------------

void DumpHsioIterator (const char *tstName, PinML pins, HsioIterator::hsio_iterator_filter group_filter = HsioIterator::hsio_resource_grp_1, UTL::SITE site = UTL::ACTIVE_SITES, const int pin_index = -1)
{
    cout << "Testing: " << tstName << " {" << endl;
    const utl_IPinML ipins = UTL_GetInternalPinML (pins);
    HsioIterator hsio_iter (ipins, group_filter, site, pin_index);
    cout << "    NumResources = " << hsio_iter.NumResources () << endl;
    int resource_counter = 0;
    int resource = -1;
    while ((resource = hsio_iter.Next ()) != -1) {
        cout << "    [" << setw (3) << resource_counter << "] - "
             << "Res = " << setw (4) << hsio_iter.GetResource ()
             << ", Inst = " << setw (4) << hsio_iter.GetInstance ()
             << ", Site = " << setw (3) << hsio_iter.GetSite ()
             << ", BrdSlot = " << setw (3) << hsio_iter.GetBoardSlot ()
             << ", BrdRes = " << setw (2) << hsio_iter.GetBoardChannel ()
             << endl;
        resource_counter++;
    } //  while ((resource = hsio_iter.Next ()) != -1)
    cout << "}" << endl;
} // DumpHsioIterator ()

// ---------------------------------------------------------------------------

struct HsioIteratorExpectStruct {
    int numResources;
    int InstArray[1024];
    int SiteArray[1024];
};

HsioIteratorExpectStruct Test10_Expect = { 16,
                                           { 0, 1, 2, 3, 64, 65, 66, 67, 128, 129, 130, 131, 192, 193, 194, 195 },
                                           { 1, 1, 1, 1,  2,  2,  2,  2,   3,   3,   3,   3,   4,   4,   4,   4 } };
HsioIteratorExpectStruct Test11_Expect = { 4,
                                           { 0, 1, 2, 3 },
                                           { 1, 1, 1, 1 } };
HsioIteratorExpectStruct Test12_Expect = { 4,
                                           { 64, 65, 66, 67 },
                                           {  2,  2,  2,  2 } };
HsioIteratorExpectStruct Test13_Expect = { 4,
                                           { 128, 129, 130, 131 },
                                           {   3,   3,   3,   3 } };
HsioIteratorExpectStruct Test14_Expect = { 4,
                                           { 192, 193, 194, 195 },
                                           {   4,   4,   4,   4 } };
HsioIteratorExpectStruct Test15_Expect = { 2,
                                           { 0, 2 },
                                           { 1, 1 } };
HsioIteratorExpectStruct Test16_Expect = { 1,
                                           { 66 },
                                           {  2 } };
HsioIteratorExpectStruct Test17_Expect = { 1,
                                           { 128 },
                                           {  3 } };
HsioIteratorExpectStruct Test18_Expect = { 1,
                                           { 192 },
                                           {  4 } };
HsioIteratorExpectStruct Test20_Expect = { 32,
                                           { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 },
                                           { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 } };
HsioIteratorExpectStruct Test21_Expect = { 8,
                                           { 2, 6, 10, 14, 18, 22, 26, 30 },
                                           { 1, 1,  1,  1,  1,  1,  1,  1 } };
HsioIteratorExpectStruct Test22_Expect = { 4,
                                           { 0, 64, 128, 192 },
                                           { 1,  2,   3,   4 } };
HsioIteratorExpectStruct Test23_Expect = { 8,
                                           { 0, 16, 64, 80, 128, 144, 192, 208 },
                                           { 1,  1,  2,  2,   3,   3,   4,   4 } };
HsioIteratorExpectStruct Test24_Expect = { 8,
                                           { 64, 68, 72, 76, 80, 84, 88, 92 },
                                           {  2,  2,  2,  2,  2,  2,  2,  2 } };
HsioIteratorExpectStruct Test30_Expect = { 0,
                                           { },
                                           { } };
HsioIteratorExpectStruct Test31_Expect = { 4,
                                           { 0, 64, 128, 192 },
                                           { 1,  2,   3,   4 } };
HsioIteratorExpectStruct Test32_Expect = { 4,
                                           { 1, 65, 129, 193 },
                                           { 1,  2,   3,   4 } };

// ---------------------------------------------------------------------------

// Note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside ValidateHsioIterator () which
//       is not a member of UnitTest::Test.
static void ValidateHsioIterator (const char *tstName, PinML pins, HsioIterator::hsio_iterator_filter group_filter, UTL::SITE site, const int pinIndex, HsioIteratorExpectStruct &expect,
                                  const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    const utl_IPinML ipins = UTL_GetInternalPinML (pins);
    HsioIterator hsio_iter (ipins, group_filter, site, pinIndex);
    int num_resources = hsio_iter.NumResources ();
    CHECK (num_resources == expect.numResources);
    if (num_resources != expect.numResources) {
        cout << tstName << " : num_resources = " << num_resources << ", expect.numResources = " << expect.numResources << endl;
        return;
    } // if (num_resources != expect.numResources)
    int resource_counter = 0;
    int resource = -1;
    while ((resource = hsio_iter.Next ()) != -1) {
        CHECK (hsio_iter.GetInstance () == expect.InstArray[resource_counter]);
        if (hsio_iter.GetInstance () != expect.InstArray[resource_counter]) {
            cout << tstName << " : hsio_iter.GetInstance (" << resource_counter << ") = " << hsio_iter.GetInstance () << ", expect.InstArray[" << resource_counter << "] = " << expect.InstArray[resource_counter] << endl;
            return;
        } // if (hsio_iter.GetInstance () != expect.InstArray[resource_counter])
        CHECK (hsio_iter.GetSite () == expect.SiteArray[resource_counter]);
        if (hsio_iter.GetSite () != expect.SiteArray[resource_counter]) {
            cout << tstName << " : hsio_iter.GetSite (" << resource_counter << ") = " << hsio_iter.GetSite () << ", expect.SiteArray[" << resource_counter << "] = " << expect.SiteArray[resource_counter] << endl;
            return;
        } // if (hsio_iter.GetSite () != expect.SiteArray[resource_counter])
        resource_counter++;
    } //  while ((resource = hsio_iter.Next ()) != -1)
} // ValidateHsioIterator ()

// ---------------------------------------------------------------------------

// Test the HsioIterator
TEST (TestHsioIterator)
{
    cout << endl << "=== Start of TestHsioIterator test ===" << endl << endl;

    // Create various Pins for testing
    PinML oneLaneResourcePins   = "Lane1";
    PinML allLaneResourcePins   = "AllLanes";
    PinML nonSerdesResoucePins  = "AllDigitalPins";

    cout << "Validating Test 10 : Pins=Lane1,          Filter=grp_1,     Site=ActiveSites, PinIndex=-1" << endl;
    ValidateHsioIterator ("Test10: (Lane1, Grp1, AS, -1)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::ACTIVE_SITES, -1, Test10_Expect, m_details, testResults_);
    cout << "Validating Test 11 : Pins=Lane1,          Filter=grp_1,     Site=S1,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test11: (Lane1, Grp1, S1, -1)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::SITE_1, -1, Test11_Expect, m_details, testResults_);
    cout << "Validating Test 12 : Pins=Lane1,          Filter=grp_1,     Site=S2,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test12: (Lane1, Grp1, S2, -1)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::SITE_2, -1, Test12_Expect, m_details, testResults_);
    cout << "Validating Test 13 : Pins=Lane1,          Filter=grp_1,     Site=S3,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test13: (Lane1, Grp1, S3, -1)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::SITE_3, -1, Test13_Expect, m_details, testResults_);
    cout << "Validating Test 14 : Pins=Lane1,          Filter=grp_1,     Site=S4,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test14: (Lane1, Grp1, S4, -1)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::SITE_4, -1, Test14_Expect, m_details, testResults_);
    cout << "Validating Test 15 : Pins=Lane1,          Filter=grp_2,     Site=S1,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test15: (Lane1, Grp2, S1, -1)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_2, UTL::SITE_1, -1, Test15_Expect, m_details, testResults_);
    cout << "Validating Test 16 : Pins=Lane1,          Filter=grp_2_rx,  Site=S2,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test16: (Lane1, Grp2Rx, S2, -1)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_2_rx, UTL::SITE_2, -1, Test16_Expect, m_details, testResults_);
    cout << "Validating Test 17 : Pins=Lane1,          Filter=grp_4_tx,  Site=S3,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test17: (Lane1, Grp4Tx, S3, -1)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_4_tx, UTL::SITE_3, -1, Test17_Expect, m_details, testResults_);
    cout << "Validating Test 18 : Pins=Lane1,          Filter=grp_32,    Site=S4,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test18: (Lane1, Grp32, S4, -1)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_32, UTL::SITE_4, -1, Test18_Expect, m_details, testResults_);

    cout << "Validating Test 20 : Pins=AllLanes,       Filter=grp_1,     Site=S1,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test20: (AllLanes, Grp1, S1, -1)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::SITE_1, -1, Test20_Expect, m_details, testResults_);
    cout << "Validating Test 21 : Pins=AllLanes,       Filter=grp_2_rx,  Site=S1,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test21: (AllLanes, Grp1Rx, S1, -1)", allLaneResourcePins, HsioIterator::hsio_resource_grp_2_rx, UTL::SITE_1, -1, Test21_Expect, m_details, testResults_);
    cout << "Validating Test 22 : Pins=AllLanes,       Filter=grp_32,    Site=LS,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test22: (AllLanes, Grp32, LS, -1)", allLaneResourcePins, HsioIterator::hsio_resource_grp_32, UTL::LOADED_SITES, -1, Test22_Expect, m_details, testResults_);
    cout << "Validating Test 23 : Pins=AllLanes,       Filter=grp_16_tx, Site=AS,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test23: (AllLanes, Grp16Tx, AS, -1)", allLaneResourcePins, HsioIterator::hsio_resource_grp_16_tx, UTL::ACTIVE_SITES, -1, Test23_Expect, m_details, testResults_);
    cout << "Validating Test 24 : Pins=AllLanes,       Filter=grp_4,     Site=S2,          PinIndex=-1" << endl;
    ValidateHsioIterator ("Test24: (AllLanes, Grp4, S2, -1)", allLaneResourcePins, HsioIterator::hsio_resource_grp_4, UTL::SITE_2, -1, Test24_Expect, m_details, testResults_);

    cout << "Validating Test 30 : Pins=AllDigitalPins, Filter=grp_1,     Site=ActiveSites, PinIndex=-1" << endl;
    ValidateHsioIterator ("Test30: (AllDigitalPins, Grp1, AS, -1)", nonSerdesResoucePins, HsioIterator::hsio_resource_grp_1, UTL::ACTIVE_SITES, -1, Test30_Expect, m_details, testResults_);
    cout << "Validating Test 31 : Pins=AllLanes,       Filter=grp_1,     Site=ActiveSites, PinIndex=0" << endl;
    ValidateHsioIterator ("Test31: (AllLanes, Grp1, AS, 0)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::ACTIVE_SITES, 0, Test31_Expect, m_details, testResults_);
    cout << "Validating Test 32 : Pins=AllLanes,       Filter=grp_1,     Site=ActiveSites, PinIndex=1" << endl;
    ValidateHsioIterator ("Test32: (AllLanes, Grp1, AS, 1)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::ACTIVE_SITES, 1, Test32_Expect, m_details, testResults_);

    PinML oneTxResourcePins     = "TxPin1P";
    PinML oneTxResourcePairPins = "TxPin1";
    PinML oneRxResourcePins     = "RxPin1P";
    PinML oneRxResourcePairPins = "RxPin1";
    PinML mixedResoucePins      = "Lane2+P000+Lane3";
    PinML oneLaneResOrder1      = "TxPin1P+TxPin1N+RxPin1P+RxPin1N";
    PinML oneLaneResOrder2      = "TxPin1N+TxPin1P+RxPin1P+RxPin1N";
    PinML oneLaneResOrder3      = "RxPin1P+TxPin1P+TxPin1N+RxPin1N";
    PinML oneLaneResOrder4      = "RxPin1N+RxPin1P+TxPin1N+TxPin1P";

    if (hut_debug_code & 0x1) {
        cout << "The pin group oneTxResourcePins     : " << oneTxResourcePins     << endl;
        cout << "The pin group oneTxResourcePairPins : " << oneTxResourcePairPins << endl;
        cout << "The pin group oneRxResourcePins     : " << oneRxResourcePins     << endl;
        cout << "The pin group oneRxResourcePairPins : " << oneRxResourcePairPins << endl;
        cout << "The pin group nonSerdesResoucePins  : " << nonSerdesResoucePins  << endl;
    } // if (hut_debug_code & 0x1)

    if (hut_debug_code & 0x10) {
        cout << "The pin group oneLaneResourcePins   : " << oneLaneResourcePins   << endl;
        DumpHsioIterator ("oneLaneResourcePins (grp_1)",    oneLaneResourcePins);
        DumpHsioIterator ("oneLaneResourcePins (grp_2)",    oneLaneResourcePins, HsioIterator::hsio_resource_grp_2);
        DumpHsioIterator ("oneLaneResourcePins (grp_2_tx)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_2_tx);
        DumpHsioIterator ("oneLaneResourcePins (grp_2_rx)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_2_rx);
        DumpHsioIterator ("oneLaneResourcePins (grp_4)",    oneLaneResourcePins, HsioIterator::hsio_resource_grp_4);
        DumpHsioIterator ("oneLaneResourcePins (grp_4_tx)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_4_tx);
        DumpHsioIterator ("oneLaneResourcePins (grp_4_rx)", oneLaneResourcePins, HsioIterator::hsio_resource_grp_4_rx);
    } // if (hut_debug_code & 0x10)

    if (hut_debug_code & 0x20) {
        cout << "The pin group oneLaneResOrder1      : " << oneLaneResOrder1      << endl;
        cout << "The pin group oneLaneResOrder2      : " << oneLaneResOrder2      << endl;
        cout << "The pin group oneLaneResOrder3      : " << oneLaneResOrder3      << endl;
        cout << "The pin group oneLaneResOrder4      : " << oneLaneResOrder4      << endl;
        DumpHsioIterator ("oneLaneResOrder1 (grp_1)",    oneLaneResOrder1);
        DumpHsioIterator ("oneLaneResOrder2 (grp_1)",    oneLaneResOrder2);
        DumpHsioIterator ("oneLaneResOrder3 (grp_1)",    oneLaneResOrder3);
        DumpHsioIterator ("oneLaneResOrder4 (grp_1)",    oneLaneResOrder4);
        DumpHsioIterator ("oneLaneResOrder1 (grp_2)",    oneLaneResOrder1, HsioIterator::hsio_resource_grp_2);
        DumpHsioIterator ("oneLaneResOrder2 (grp_2)",    oneLaneResOrder2, HsioIterator::hsio_resource_grp_2);
        DumpHsioIterator ("oneLaneResOrder3 (grp_2)",    oneLaneResOrder3, HsioIterator::hsio_resource_grp_2);
        DumpHsioIterator ("oneLaneResOrder4 (grp_2)",    oneLaneResOrder4, HsioIterator::hsio_resource_grp_2);
        DumpHsioIterator ("oneLaneResOrder1 (grp_4_tx)", oneLaneResOrder1, HsioIterator::hsio_resource_grp_4_tx);
        DumpHsioIterator ("oneLaneResOrder2 (grp_4_tx)", oneLaneResOrder2, HsioIterator::hsio_resource_grp_4_tx);
        DumpHsioIterator ("oneLaneResOrder3 (grp_4_tx)", oneLaneResOrder3, HsioIterator::hsio_resource_grp_4_tx);
        DumpHsioIterator ("oneLaneResOrder4 (grp_4_tx)", oneLaneResOrder4, HsioIterator::hsio_resource_grp_4_tx);
        DumpHsioIterator ("oneLaneResOrder1 (grp_4_rx)", oneLaneResOrder1, HsioIterator::hsio_resource_grp_4_rx);
        DumpHsioIterator ("oneLaneResOrder2 (grp_4_rx)", oneLaneResOrder2, HsioIterator::hsio_resource_grp_4_rx);
        DumpHsioIterator ("oneLaneResOrder3 (grp_4_rx)", oneLaneResOrder3, HsioIterator::hsio_resource_grp_4_rx);
        DumpHsioIterator ("oneLaneResOrder4 (grp_4_rx)", oneLaneResOrder4, HsioIterator::hsio_resource_grp_4_rx);
    } // if (hut_debug_code & 0x20)

    if (hut_debug_code & 0x100) {
        cout << "The pin group allLaneResourcePins   : " << allLaneResourcePins   << endl;
        DumpHsioIterator ("allLaneResourcePins (grp1, AS)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::ACTIVE_SITES);
        DumpHsioIterator ("allLaneResourcePins (grp1, LS)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::LOADED_SITES);
        DumpHsioIterator ("allLaneResourcePins (grp1, S1)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::SITE_1);
        DumpHsioIterator ("allLaneResourcePins (grp1, S2)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::SITE_2);
        DumpHsioIterator ("allLaneResourcePins (grp1, S3)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::SITE_3);
        DumpHsioIterator ("allLaneResourcePins (grp1, S4)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::SITE_4);
        DumpHsioIterator ("allLaneResourcePins (grp1, AS, PinIndex=-1)", allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::ACTIVE_SITES, -1);
        DumpHsioIterator ("allLaneResourcePins (grp1, AS, PinIndex=0)",  allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::ACTIVE_SITES, 0);
        DumpHsioIterator ("allLaneResourcePins (grp1, AS, PinIndex=1)",  allLaneResourcePins, HsioIterator::hsio_resource_grp_1, UTL::ACTIVE_SITES, 1);
    } // if (hut_debug_code & 0x100)

    if (hut_debug_code & 0x200) {
        cout << "The pin group mixedResoucePins      : " << mixedResoucePins      << endl;
        DumpHsioIterator ("mixedResoucePins (grp1, AS)",     mixedResoucePins, HsioIterator::hsio_resource_grp_1,    UTL::ACTIVE_SITES);
        DumpHsioIterator ("mixedResoucePins (grp1, LS)",     mixedResoucePins, HsioIterator::hsio_resource_grp_1,    UTL::LOADED_SITES);
        DumpHsioIterator ("mixedResoucePins (grp1, S1)",     mixedResoucePins, HsioIterator::hsio_resource_grp_1,    UTL::SITE_1);
        DumpHsioIterator ("mixedResoucePins (grp_2_tx, S2)", mixedResoucePins, HsioIterator::hsio_resource_grp_2_tx, UTL::SITE_2);
        DumpHsioIterator ("mixedResoucePins (grp_4_rx, S3)", mixedResoucePins, HsioIterator::hsio_resource_grp_4_rx, UTL::SITE_3);
        DumpHsioIterator ("mixedResoucePins (grp_16, S4)",   mixedResoucePins, HsioIterator::hsio_resource_grp_16,   UTL::SITE_4);
    } // if (hut_debug_code & 0x200)

    cout << endl << "=== End of TestHsioIterator test ===" << endl;
} // TEST (TestHsioIterator)

