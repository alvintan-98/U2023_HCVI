////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mark Deome 
// Module:      GXWFCompilerTestHUT.cpp
//
// Description:
//	Hardware unit test for testing GX WFCompiler operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GXWFCompilerTestHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "GXWFCompilerTestHUT.una", "GXWFCompilerTestLIB.utso", PreSetupPattern);
