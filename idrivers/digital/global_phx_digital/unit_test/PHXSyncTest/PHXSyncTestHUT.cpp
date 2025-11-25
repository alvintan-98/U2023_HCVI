////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      PHXSyncTestHUT.cpp
//
// Description:
//      Hardware unit test for testing Diamond SyncRef operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("PHXSyncTestHUT.una", "D96");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "PHXSyncTestHUT.una", PreSetupPattern);
