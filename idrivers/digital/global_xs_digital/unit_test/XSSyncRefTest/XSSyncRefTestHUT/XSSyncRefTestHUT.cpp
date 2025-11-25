////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      XSSyncRefTestHUT.cpp
//
// Description:
//	Hardware unit test for testing X-Series SyncRef operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  SetUnitTestCheckAdvisory(true); // uncomment this to see advisory messages
  return CompilePatterns("XSSyncRefTestHUT.una","FX");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "XSSyncRefTestHUT.una", PreSetupPattern);
