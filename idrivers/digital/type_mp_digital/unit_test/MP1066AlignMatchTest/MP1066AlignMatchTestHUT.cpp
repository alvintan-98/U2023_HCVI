////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2015
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MP1066AlignMatchTestHUT.cpp
//
// Description:
//      Hardware unit test for testing the MP "ALIGN" and "SPMATCH"
//      micro-instructions at rates up to 1066Mb
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("MP1066AlignMatchTestHUT.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MP1066AlignMatchTestHUT.una", "MP1066AlignMatchTestLIB.utso", PreSetupPattern);
