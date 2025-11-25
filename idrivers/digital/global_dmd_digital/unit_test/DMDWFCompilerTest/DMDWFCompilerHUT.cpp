////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      DMDTestBurstHUT.cpp
//
// Description:
//	Hardware unit test for testing Diamond PatternBurst operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("DMDWFCompilerHUT.una","D96");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "DMDWFCompilerHUT.una", PreSetupPattern);
