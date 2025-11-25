////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mark Deome 
// Module:      GXHWMSTestHUT.cpp
//
// Description:
//	Hardware unit test for testing GX HWMS (Hardware Multisite) operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GXHWMSTestHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "GXHWMSTestHUT.una", "GXHWMSTestLIB.utso", PreSetupPattern);
