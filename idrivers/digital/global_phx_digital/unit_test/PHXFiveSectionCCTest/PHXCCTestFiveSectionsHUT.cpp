////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala
// Module:      PHXCCTestFiveSectionsHUT.cpp
//
// Description:
//	Hardware unit test for testing Concurernt Test operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("PHXCCTestFiveSectionsHUT.una", "D96");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "PHXCCTestFiveSectionsHUT.una", PreSetupPattern);
