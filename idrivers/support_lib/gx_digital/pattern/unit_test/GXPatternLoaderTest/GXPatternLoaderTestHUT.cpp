////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXPatternLoaderTestHUT.cpp
//
// Description:
//	Hardware unit test for testing GX pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("GXPatternLoaderTestHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("GXPatternLoaderTestHUT.una", "GXPatternLoaderTestHUTLIB.utso", PreSetupPattern);
