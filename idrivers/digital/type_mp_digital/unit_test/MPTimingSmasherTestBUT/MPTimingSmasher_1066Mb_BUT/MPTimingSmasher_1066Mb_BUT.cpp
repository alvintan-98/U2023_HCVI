////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2016
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPTimingSmasher_1066Mb_BUT.cpp
//
// Description:
//	Unit Test to validate / stress the timing architecture of the MP1 instrument
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("MPTimingSmasher_1066Mb_BUT.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPTimingSmasher_1066Mb_BUT.una", "MPTimingSmasher_1066Mb_BUTLIB.utso", PreSetupPattern);
