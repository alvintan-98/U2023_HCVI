////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Karen Sahakyan
// Module:      GX1DCLBidirHUT.cpp
//
// Description:
//	Hardware unit test for testing GX DCL API for bidirectional pins.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GX1DCLBidirHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "GX1DCLBidirHUT.una", "GX1DCLBidirHUTLIB.utso", PreSetupPattern);
