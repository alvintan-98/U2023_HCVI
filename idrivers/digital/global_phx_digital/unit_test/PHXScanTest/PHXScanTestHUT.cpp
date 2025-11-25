////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Tigran Babayan
// Module:      PHXScanTestHUT.cpp
//
// Description:
//  Hardware unit test for testing Diamond Scan pattern operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    setenv("DMD_PAT_VERIFY", "1", 1); // this will make pattern load time longer
    return CompilePatterns("PHXScanTestHUT.una", "D96");
}


LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "PHXScanTestHUT.una", PreSetupPattern);
