////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Chi Jones
// Module:      DMDMicroInstrTestHUT.cpp
//
// Description:
//	Hardware unit test for testing Diamond pattern micro instructions.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("DMDMicroInstrTestHUT.una","D96");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "DMDMicroInstrTestHUT.una", "DMDMicroInstrTestLIB.utso", PreSetupPattern);
