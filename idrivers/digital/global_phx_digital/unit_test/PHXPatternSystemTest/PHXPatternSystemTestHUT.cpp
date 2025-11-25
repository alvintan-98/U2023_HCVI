////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Patrick Mullin
// Module:      XSTestBurstHUT.cpp
// Created:     July 11, 2008
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("PHXPatternSystemTestHUT.una","D96");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "PHXPatternSystemTestHUT.una", "PHXPatternSystemTestLIB.utso", PreSetupPattern);
