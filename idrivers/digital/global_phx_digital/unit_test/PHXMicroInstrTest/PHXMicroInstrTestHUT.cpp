////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Chi Jones
// Module:      PHXMicroInstrTestHUT.cpp
//
// Description:
//	Hardware unit test for testing Diamond pattern micro instructions.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    setenv("DMD_PAT_VERIFY", "1", 1); // this will make pattern load time longer
    return CompilePatterns("PHXMicroInstrTestHUT.una","D96");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "PHXMicroInstrTestHUT.una", "PHXMicroInstrTestLIB.utso", PreSetupPattern);
