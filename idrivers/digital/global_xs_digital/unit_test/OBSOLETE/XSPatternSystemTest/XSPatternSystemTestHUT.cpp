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
  return CompilePatterns("XSPatternSystemTestHUT.una","FX");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "XSPatternSystemTestHUT.una", PreSetupPattern);
