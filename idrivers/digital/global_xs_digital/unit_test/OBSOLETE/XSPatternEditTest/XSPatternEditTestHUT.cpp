////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      XSPatternEditTestHUT.cpp
//
// Description:
//	Hardware unit test for testing XS incremental pattern edit operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    CompilePatterns("XSPatternEditTestHUT.una", "XS");
    return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "XSPatternEditTestHUT.una", "XSPatternEditTestHUTLIB.utso", PreSetupPattern);
