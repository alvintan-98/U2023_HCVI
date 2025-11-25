////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Anthony Thongkham
// Module:      viHdviSyncSSiteHUT.cpp
//
// Description:
//      Hardware unit test for testing HDVI SyncRef operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("viHdviSyncSSiteHUT.una","D96");
}


LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "viHdviSyncSSiteHUT.una", "viHdviSyncSSiteLIB.utso", PreSetupPattern);
