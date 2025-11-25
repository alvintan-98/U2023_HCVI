////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Tigran Babayan
// Module:      PHXMiscTestHUT.cpp
//
// Description:
//  Hardware unit test for testing Diamond miscellaneous pattern operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("MPMiscTestHUT.una", "MP");
}


LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPMiscTestHUT.una", "MPMiscTestLIB.utso", PreSetupPattern);
