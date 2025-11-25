////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Tigran Babayan
// Module:      DMDScanTestHUT.cpp
//
// Description:
//  Hardware unit test for testing Diamond Scan pattern operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("DMDScanTestHUT.una", "D96");
}


LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "DMDScanTestHUT.una", PreSetupPattern);
