////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala
// Module:      TestHsioSupportLIB.cpp
// Created:     July 18, 2014
//
// Description: Test library for checking HsioSupport.
//              Uses AdapterBoard 'MyHsioAdapterBoard' defined in TestHsioSupportEUT.uno for testing.
//
////////////////////////////////////////////////////////////////////////////////
//

#include "UnisonDriver.h"
#include <mtplib/mtp_client.hxx>
#include <unit_test/LtxUtso.h>

#include "support_lib/hsio/HsioSupport.h"
#include "serdes/hsio/hsio_consts.h"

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

// Test the HSIOSupport
TEST (TestHSIOSupport)
{
    cout << endl << "=== Start of TestHSIOSupport test ===" << endl << endl;

    int firstResource = -1, lastResource = -1;
    int num_hsio_resources = HSIOSupport::GetHsioResources (firstResource, lastResource);
    cout << "    HSIOSupport::GetHsioResources(&firstResource = " << firstResource << ", &lastResource = " << lastResource << ") = " << num_hsio_resources << endl;

    // ***ContraintName******                           X-Value      Phoenix-Value
    // HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM          8              40
    // HSIO_MAX_SD_PER_SYSTEM                            16             80
    // HSIO_MAX_LAPIS_PER_SYSTEM                         16             80
    // HSIO_MAX_RESOURCE_PER_SYSTEM                      256            1280
    // HSIO_MAX_RESOURCE_PER_MODULE                      256            640
    int num_HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM = HSIOSupport::GetHardwareConstraint ("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM");
    int num_HSIO_MAX_SD_PER_SYSTEM                   = HSIOSupport::GetHardwareConstraint ("HSIO_MAX_SD_PER_SYSTEM");
    int num_HSIO_MAX_LAPIS_PER_SYSTEM                = HSIOSupport::GetHardwareConstraint ("HSIO_MAX_LAPIS_PER_SYSTEM");
    int num_HSIO_MAX_RESOURCE_PER_SYSTEM             = HSIOSupport::GetHardwareConstraint ("HSIO_MAX_RESOURCE_PER_SYSTEM");
    int num_HSIO_MAX_RESOURCE_PER_MODULE             = HSIOSupport::GetHardwareConstraint ("HSIO_MAX_RESOURCE_PER_MODULE");
    cout << "    HSIOSupport::GetHardwareConstraint (\"HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM\") = " << num_HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM << endl;
    cout << "    HSIOSupport::GetHardwareConstraint (\"HSIO_MAX_SD_PER_SYSTEM\")                   = " << num_HSIO_MAX_SD_PER_SYSTEM                   << endl;
    cout << "    HSIOSupport::GetHardwareConstraint (\"HSIO_MAX_LAPIS_PER_SYSTEM\")                = " << num_HSIO_MAX_LAPIS_PER_SYSTEM                << endl;
    cout << "    HSIOSupport::GetHardwareConstraint (\"HSIO_MAX_RESOURCE_PER_SYSTEM\")             = " << num_HSIO_MAX_RESOURCE_PER_SYSTEM             << endl;
    cout << "    HSIOSupport::GetHardwareConstraint (\"HSIO_MAX_RESOURCE_PER_MODULE\")             = " << num_HSIO_MAX_RESOURCE_PER_MODULE             << endl;

    for (int boardIndex = 0; boardIndex < num_HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM; boardIndex++) {
        cout << endl;
        int boardFirstResource      = HSIOSupport::ConvertBoardIndexToBoardFirstResource (boardIndex, false);
        int boardFirstResource_norm = HSIOSupport::ConvertBoardIndexToBoardFirstResource (boardIndex,  true);
        cout << "        HSIOSupport::ConvertBoardIndexToBoardFirstResource (" << boardIndex << ", false) unison resource = " << boardFirstResource      << endl;
        cout << "        HSIOSupport::ConvertBoardIndexToBoardFirstResource (" << boardIndex << ",  true) normal resource = " << boardFirstResource_norm << endl;
        int resToBoardIndex     = HSIOSupport::ConvertResourceToBoardIndex (boardFirstResource,      false);
        int normResToBoardIndex = HSIOSupport::ConvertResourceToBoardIndex (boardFirstResource_norm,  true);
        cout << "        HSIOSupport::ConvertResourceToBoardIndex (" << boardFirstResource      << ", false) = " << resToBoardIndex     << endl;
        cout << "        HSIOSupport::ConvertResourceToBoardIndex (" << boardFirstResource_norm << ",  true) = " << normResToBoardIndex << endl;
        for (int sd_index = 0; sd_index < HSIO_NUM_SD_PER_INSTRUMENT; ++sd_index) {
            int sdFirstResource      = boardFirstResource      + (sd_index * HSIO_NUM_RESOURCES_PER_SD);
            int sdFirstResource_norm = boardFirstResource_norm + (sd_index * HSIO_NUM_RESOURCES_PER_SD);
            int resToSdIndex     = HSIOSupport::ConvertResourceToSdIndex (sdFirstResource,      false);
            int normResToSdIndex = HSIOSupport::ConvertResourceToSdIndex (sdFirstResource_norm,  true);
            cout << "            HSIOSupport::ConvertResourceToSdIndex (" << sdFirstResource      << ", false) = " << resToSdIndex     << endl;
            cout << "            HSIOSupport::ConvertResourceToSdIndex (" << sdFirstResource_norm << ",  true) = " << normResToSdIndex << endl;
            int sdIndexToRes     = HSIOSupport::ConvertSdIndexToSdFirstResource(resToSdIndex, false);
            int sdIndexToNormRes = HSIOSupport::ConvertSdIndexToSdFirstResource(resToSdIndex,  true);
            cout << "            HSIOSupport::ConvertSdIndexToSdFirstResource (" << resToSdIndex << ", false) = " << sdIndexToRes     << endl;
            cout << "            HSIOSupport::ConvertSdIndexToSdFirstResource (" << resToSdIndex << ",  true) = " << sdIndexToNormRes << endl;
            cout << "            HSIOSupport::IsFirstSdResource (" << sdFirstResource        << ", false) = " << HSIOSupport::IsFirstSdResource(sdFirstResource,        false) << endl;
            cout << "            HSIOSupport::IsFirstSdResource (" << sdFirstResource+1      << ", false) = " << HSIOSupport::IsFirstSdResource(sdFirstResource+1,      false) << endl;
            cout << "            HSIOSupport::IsFirstSdResource (" << sdFirstResource_norm   << ",  true) = " << HSIOSupport::IsFirstSdResource(sdFirstResource_norm,    true) << endl;
            cout << "            HSIOSupport::IsFirstSdResource (" << sdFirstResource_norm+1 << ",  true) = " << HSIOSupport::IsFirstSdResource(sdFirstResource_norm+1,  true) << endl;
        }
        int boardPhySlot = HSIOSupport::ConvertHsioBoardIndexToPhysicalSlot (boardIndex);
        cout << "        HSIOSupport::ConvertHsioBoardIndexToPhysicalSlot (" << boardIndex << ") = " << boardPhySlot << endl;
    }

    cout << endl << "=== End of TestHSIOSupport test ===" << endl;
} // TEST (TestHSIOSupport)

// ---------------------------------------------------------------------------
