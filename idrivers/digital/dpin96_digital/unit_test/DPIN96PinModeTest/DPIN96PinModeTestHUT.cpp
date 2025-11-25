////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Frank D. Nguyen
// Module:      DPIN96PinModeTestHUT.cpp
//
// Description:
//	Hardware unit test for testing Diamond PatternSequence's pinmode operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("DPIN96PinModeTestHUT.una", "D96");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "DPIN96PinModeTestHUT.una", PreSetupPattern );
