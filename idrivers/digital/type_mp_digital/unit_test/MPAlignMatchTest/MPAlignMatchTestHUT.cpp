////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPAlignMatchTestHUT.cpp
//
// Description:
//      Hardware unit test for testing the MP "ALIGN" and "SPMATCH" micro-instructions
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("MPAlignMatchTestHUT.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPAlignMatchTestHUT.una", "MPAlignMatchTestLIB.utso", PreSetupPattern);
