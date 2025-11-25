// Copyright (C) LTX-Credence Corporation 2015
//               ALL RIGHTS RESERVED

#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

//-----------------------------------------------------------------------------
bool PreSetup()
{
    const char *do_gcov(getenv("DO_GCOV"));
    if(do_gcov != NULL) {
        setenv("XS_BURST_SUT_DEBUG", "1", 1);
    }
    return CompilePatterns("XSBurstTestSUT.una","FX");
}

//-----------------------------------------------------------------------------
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("XSBurstTestLIB.utso", "XSBurstTestSUT.una", PreSetup, PostSetup);
