////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Frank Nguyen
// Module:      WFCompilerSupportHUT.cpp
//
// Description:
//	Hardware unit test for testing Diamond PatternBurst operation.
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    bool status = CompilePatterns("WFCompilerSupportHUT.una","D96");
    return status;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "WFCompilerSupportHUT.una", "WFCompilerSupportHutLib.utso", PreSetupPattern);
