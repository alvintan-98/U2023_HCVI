////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      PHXBurstTestHUT.cpp
//
// Description:
//	Hardware unit test for testing Diamond PatternBurst operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("PHXBurstTestHUT.una", "D96");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "PHXBurstTestHUT.una", PreSetupPattern);
