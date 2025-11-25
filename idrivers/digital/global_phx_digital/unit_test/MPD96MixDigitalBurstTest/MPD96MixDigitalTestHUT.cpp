////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPD96MixDigitalTestHUT.cpp
//
// Description:
//      Hardware unit test for testing mixed digital MP1 and D96 operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("MPD96MixDigitalTestHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("MPD96MixDigitalTestHUT.una", "MPD96MixDigitalTestLIB.utso", PreSetupPattern);
