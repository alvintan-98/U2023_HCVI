////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      XSSearchTestHUT.cpp
//
// Description:
//	Hardware unit test for testing X-Series Output Search operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("XSSearchTestHUT.una", "FX");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "XSSearchTestHUT.una", PreSetupPattern);
