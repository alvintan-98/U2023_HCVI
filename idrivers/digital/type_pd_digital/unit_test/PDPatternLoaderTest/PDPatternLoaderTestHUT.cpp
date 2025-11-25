////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      PDPatternLoaderTestHUT.cpp
//
// Description:
//	Hardware unit test for testing PD pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("PDPatternLoaderTestHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("PDPatternLoaderTestHUT.una", "PDPatternLoaderTestHUTLIB.utso", PreSetupPattern);
