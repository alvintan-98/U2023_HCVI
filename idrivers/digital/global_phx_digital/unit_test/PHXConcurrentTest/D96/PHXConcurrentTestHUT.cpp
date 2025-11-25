////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala
// Module:      PHXConcurrentTestHUT.cpp
//
// Description:
//	Hardware unit test for testing Concurernt Test operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("PHXConcurrentTestHUT.una", "D96");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "PHXConcurrentTestHUT.una", PreSetupPattern);
