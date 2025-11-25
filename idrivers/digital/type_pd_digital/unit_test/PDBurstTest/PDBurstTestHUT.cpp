////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      PDBurstTestHUT.cpp
//
// Description:
//      Hardware unit test for testing PD PatternBurst operations
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  setenv("PD_FAIL_LOOPBACK", "1", 1);
  return CompilePatterns("PDBurstTestHUT.una", "PD");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "PDBurstTestHUT.una", "PDBurstTestHUTLIB.utso", PreSetupPattern);
