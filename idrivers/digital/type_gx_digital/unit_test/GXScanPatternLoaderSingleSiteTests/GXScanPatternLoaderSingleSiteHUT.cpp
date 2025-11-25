////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXBroadsideScanPatternLoaderHUT.cpp
//
// Description:
//	Hardware unit test for testing GX scan pattern and burst loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GXScanPatternLoaderSingleSiteHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("GXScanPatternLoaderSingleSiteHUT.una", "GXScanPatternLoaderSingleSiteHUTLIB.utso", PreSetupPattern);
