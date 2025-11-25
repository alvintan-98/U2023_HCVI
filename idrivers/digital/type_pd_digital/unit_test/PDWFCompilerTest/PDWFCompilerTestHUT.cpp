////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mahesh Dua 
// Module:      PDWFCompilerTestHUT.cpp
//
// Description:
//    Hardware unit test for testing WFCompiler operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("PDWFCompilerTestHUT.una", "PD");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "PDWFCompilerTestHUT.una", "PDWFCompilerTestLIB.utso", PreSetupPattern);
