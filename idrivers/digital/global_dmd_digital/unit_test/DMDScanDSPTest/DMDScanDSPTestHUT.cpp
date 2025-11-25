////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Kui Gong
// Module:      DMDTestDSPHUT.cpp
//
// Description:
//	Hardware unit test for testing Diamond DSP send and capture operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("DMDScanDSPTestHUT.una","D96");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "DMDScanDSPTestHUT.una", PreSetupPattern );
