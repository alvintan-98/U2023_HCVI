////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      HSIBurstTestEUT.cpp
//
// Description:
//	Hardware unit test for testing HSI PatternBurst operation.
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

bool PreSetup()
{
    bool status = CompilePatterns("HSIBurstTestEUT.una", "HSI");
    return status;
}

bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    UTL_ProcessEvent(UTL_START_TEST_EVENT);
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("HSIBurstTestEUTLIB.utso", "HSIBurstTestEUT.una", PreSetup, PostSetup);
