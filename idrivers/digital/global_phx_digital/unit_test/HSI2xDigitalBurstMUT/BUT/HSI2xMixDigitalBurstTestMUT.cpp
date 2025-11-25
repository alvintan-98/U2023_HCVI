////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      HSI2xMixDigitalBurstTestMUT.cpp
//
// Description:
//	Hardware unit test for testing HSI2x and GX1x MultiTimeDomain operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("HSI2xMixDigitalBurstTest.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "HSI2xMixDigitalBurstTest.una", "HSI2xMixDigitalBurstTestLIB.utso", PreSetupPattern);
