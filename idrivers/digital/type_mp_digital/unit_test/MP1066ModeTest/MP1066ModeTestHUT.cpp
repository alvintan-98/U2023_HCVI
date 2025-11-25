////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MP1066ModeTestHUT.cpp
//
// Description:
//	Hardware unit test for testing the 1066 Mbit mode of the MP1x.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("MP1066ModeTestHUT.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MP1066ModeTestHUT.una", "MP1066ModeTestLIB.utso", PreSetupPattern);
