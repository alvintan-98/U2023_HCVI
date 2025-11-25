////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      GXLoadSyncRefTestHUT.cpp
//
// Description:
//      Hardware unit test for testing GX SyncRef load operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GXLoadSyncRefTestHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "GXLoadSyncRefTestHUT.una", "GXLoadSyncRefTestHUTLIB.utso", PreSetupPattern);
