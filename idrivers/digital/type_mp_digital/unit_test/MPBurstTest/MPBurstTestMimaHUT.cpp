////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPBurstTestHUT.cpp
//
// Description:
//	Hardware unit test for testing MP PatternBurst operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("MPBurstTestMimaHUT.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPBurstTestMimaHUT.una", "MPBurstTestLIB.utso", PreSetupPattern);
