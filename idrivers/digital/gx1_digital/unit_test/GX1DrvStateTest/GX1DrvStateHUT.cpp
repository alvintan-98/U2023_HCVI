////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Karen Sahakyan
// Module:      GX1DrvStateHUT.cpp
//
// Description:
// Hardware unit test for testing GX Driver State API with pattern run for In/Out pins
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GX1DrvStateHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "GX1DrvStateHUT.una", "GX1DrvStateHUTLIB.utso", PreSetupPattern);
