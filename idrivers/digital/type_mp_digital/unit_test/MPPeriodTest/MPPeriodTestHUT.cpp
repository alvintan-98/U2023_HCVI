////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      B. White
// Module:      MPPeriodTestHUT.cpp
//
// Description:
//	Hardware unit test for MP Period API's.
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxHutMacros.h"

bool PreSetupPattern()
{
  return CompilePatterns("MPPeriodTestHUT.una", "MPT");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPPeriodTestHUT.una", "MPPeriodTestLIB.utso", PreSetupPattern );
