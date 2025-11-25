////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Davit Baghdasaryan
// Module:      digitalTmsHUT.cpp
//
// Description:
//      Hardware unit test for testing DPIN96 TMS operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("digitalTmsHUT.una");
}


LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "digitalTmsHUT.una", PreSetupPattern);
