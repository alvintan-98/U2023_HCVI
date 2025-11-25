////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Anthony Thongkham
// Module:      vis72_viSysTrigSSiteHUT.cpp
//
// Description:
//      Hardware unit test for testing HDVI SyncRef operations.
//
////////////////////////////////////////////////////////////////////////////////

#include "dev/unit_test/UTL_UnitTestHutMacros.h"

bool PreSetupPattern()
{
  return CompilePatterns("vis72_viSysTrigSSiteHUT.una","D96");
}


LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "vis72_viSysTrigSSiteHUT.una", "vis72_viSysTrigSSiteHUTLIB.utso", PreSetupPattern);
