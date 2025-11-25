////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Tigran Babayan
// Module:      DMDMiscTestHUT.cpp
//
// Description:
//  Hardware unit test for testing Diamond miscellaneous pattern operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("DMDMiscTestHUT.una","D96");
}


LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "DMDMiscTestHUT.una", PreSetupPattern);
