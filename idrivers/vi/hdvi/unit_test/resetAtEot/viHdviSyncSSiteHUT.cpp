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

#include "dev/unit_test/UTL_UnitTestHutMacros.h"

bool PreSetupPattern()
{
  return CompilePatterns("viHdviSyncSSiteHUT.una","D96");
}


LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "viHdviSyncSSiteHUT.una", PreSetupPattern);
