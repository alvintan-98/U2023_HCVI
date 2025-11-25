////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Seyran Mardiyan
// Module:      viVis16SyncSSiteHUT.cpp
//
// Description:
//      Hardware unit test for testing VIS16 SyncRef operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("viVis16SyncSSiteHUT.una","D96");
}


LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "viVis16SyncSSiteHUT.una", PreSetupPattern);
