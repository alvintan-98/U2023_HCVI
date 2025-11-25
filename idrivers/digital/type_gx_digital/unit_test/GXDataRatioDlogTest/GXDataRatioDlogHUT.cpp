////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      GXDataRatioDlogHUT.cpp
//
// Description:
//	Hardware unit test for testing GX DataRatio > 1 patterns.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GXDataRatioDlogHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "GXDataRatioDlogHUT.una", "GXDataRatioDlogHUTLIB.utso", PreSetupPattern);
