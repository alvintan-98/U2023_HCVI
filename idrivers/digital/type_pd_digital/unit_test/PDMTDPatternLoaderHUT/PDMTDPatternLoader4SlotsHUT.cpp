////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Nick Scheele
// Module:      PDMTDPatternLoader4SlotsHUT.cpp
//
// Description:
//	Hardware unit test for testing PD MTD pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("PDMTDPatternLoader4SlotsHUT.una", "PD");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("PDMTDPatternLoader4SlotsHUT.una", "PDMTDPatternLoaderHUTLIB.utso", PreSetupPattern);
