////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      SharedDatalogTestHUT.cpp
//
// Description:
//      Hardware unit test for testing datalog for sharing sites segment operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("SharedDatalogTestHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("SharedDatalogTestHUT.una", "SharedDatalogTestHUTLIB.utso", PreSetupPattern);

