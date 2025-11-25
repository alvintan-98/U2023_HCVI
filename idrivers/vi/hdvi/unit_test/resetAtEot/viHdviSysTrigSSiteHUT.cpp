////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Anthony Thongkham
// Module:      viHdviSysTrigSSiteHUT.cpp
//
// Description:
//      Hardware unit test for testing HDVI SyncRef operations.
//
////////////////////////////////////////////////////////////////////////////////

#include "dev/unit_test/UTL_UnitTestHutMacros.h"

bool PreSetupPattern()
{
  return CompilePatterns("viHdviSysTrigSSiteHUT.una","D96");
}


LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "viHdviSysTrigSSiteHUT.una", PreSetupPattern);
