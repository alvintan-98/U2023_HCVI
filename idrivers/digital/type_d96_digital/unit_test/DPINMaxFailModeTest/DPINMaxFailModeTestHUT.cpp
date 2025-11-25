////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen 
// Module:      DPINMaxFailModeTestHUT.cpp
//
// Description:
//	Hardware unit test for testing new DPIN mode: max 16 fails fails capture per pin
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("DPINMaxFailModeTestHUT.una", "DPIN");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "DPINMaxFailModeTestHUT.una", "DPINMaxFailModeTestLIB.utso", PreSetupPattern);
