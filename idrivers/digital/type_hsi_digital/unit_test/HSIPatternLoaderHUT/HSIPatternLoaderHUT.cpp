////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      HSIPatternLoaderHUT.cpp
//
// Description:
//	Hardware unit test for testing HSI pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("HSIPatternLoaderHUT.una", "");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("HSIPatternLoaderHUT.una", "HSIPatternLoaderHUTLIB.utso", PreSetupPattern);





