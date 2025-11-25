////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2016
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPTimingSmasher_800Mb_BUT.cpp
//
// Description:
//      Unit Test to validate / stress the timing architecture of the MP1 instrument
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("MPTimingSmasher_800Mb_BUT.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPTimingSmasher_800Mb_BUT.una", "MPTimingSmasher_800Mb_BUTLIB.utso", PreSetupPattern);
