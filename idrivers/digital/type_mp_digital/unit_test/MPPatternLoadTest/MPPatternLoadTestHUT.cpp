////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPPatternLoadTestHUT.cpp
//
// Description:
//	Hardware unit test for testing MP PatternPatternLoad operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    // setenv("MP_PAT_LOAD_TIMES", "1", 1); 
    setenv("MP_PAT_VERIFY", "1", 1); // this will make pattern load time longer

    return CompilePatterns("MPPatternLoadTestHUT.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPPatternLoadTestHUT.una", "MPPatternLoadTestLIB.utso", PreSetupPattern);
