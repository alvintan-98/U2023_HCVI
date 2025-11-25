// Copyright (C) LTX-Credence Corporation  2015
//               ALL RIGHTS RESERVED

#include <unit_test/LtxEutMacros.h>
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

//-----------------------------------------------------------------------------
bool PreSetup()
{
    const char *do_gcov(getenv("DO_GCOV"));
    if(do_gcov != NULL) {
        setenv("SYNCREF_INFO_DEBUG", "1", 1);
        setenv("XS_SYNCREF_TEST_DEBUG", "1", 1);
        setenv("DEBUG_XS_SB_EXEC", "1", 1);
    }
    return CompilePatterns("XSSyncRefTestSUT.una");
}

//-----------------------------------------------------------------------------
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("XSSyncRefTestLIB.utso", "XSSyncRefTestSUT.una", PreSetup, PostSetup);
