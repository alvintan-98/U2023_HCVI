////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen 
// Module:      GX1DCLPatTestHUT.cpp
//
// Description:
//	Hardware unit test for testing GX PatternBurst operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GX1DCLPatTestHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "GX1DCLPatTestHUT.una", "GX1DCLPatTestHUTLIB.utso", PreSetupPattern);
