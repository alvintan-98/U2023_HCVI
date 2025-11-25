////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      PDHWMSTestHUT.cpp
//
// Description:
//	Hardware unit test for testing PD3x HWMS (Hardware Multisite) operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("PDHWMSTestHUT.una", "PD");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "PDHWMSTestHUT.una", "PDHWMSTestLIB.utso", PreSetupPattern);
