////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXScanPatternLoaderHUT.cpp
//
// Description:
//	Hardware unit test for testing GX scan pattern and burst loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GXScanPatternLoaderHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("GXScanPatternLoaderHUT.una", "GXScanPatternLoaderHUTLIB.utso", PreSetupPattern);
