// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED

#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

bool PreSetup(void)
{
    // SetUnitTestCheckAdvisory(true); // uncomment this to see advisory messages
    const char *do_gcov(getenv("DO_GCOV"));
    if(do_gcov != NULL) {
        setenv("DIGITAL_DEBUG", "1", 1);
        setenv("MP_SB_EXEC_DEBUG", "1", 1);
    }
    
    // true -> Force pattern compile.
    bool status = CompilePatterns("MPD96SyncTest1SiteHUT.una", NULL, NULL, true);
    return status;
}

bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("MPD96SyncTest1SiteLIB.utso", "MPD96SyncTest1SiteHUT.una", PreSetup, PostSetup);
