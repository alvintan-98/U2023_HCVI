////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      HSI2xBurstMUT.cpp
//
// Description:
//	Hardware unit test for testing HSI2x and GX1x MultiTimeDomain operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("HSI2XBurstMUT.una", "HSI");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "HSI2XBurstMUT.una", "HSI2XBurstMUTLIB.utso", PreSetupPattern);
