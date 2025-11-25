////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      GX1D96MixDigitalTestHUT.cpp
//
// Description:
//      Hardware unit test for testing mixed digital GX1 and D96 operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("GX1D96MixDigitalTestHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("GX1D96MixDigitalTestHUT.una", "GX1D96MixDigitalTestLIB.utso", PreSetupPattern);

