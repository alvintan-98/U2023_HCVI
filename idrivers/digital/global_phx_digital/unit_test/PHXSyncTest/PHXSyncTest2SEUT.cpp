#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    const char *do_gcov(getenv("DO_GCOV"));
    if(do_gcov != NULL) {
        setenv("DIGITAL_DEBUG","1", 1);
        setenv("D96_SB_EXEC_DEBUG", "1", 1);
        setenv("SYNCREF_INFO_DEBUG", "1", 1);
    }

    bool status = CompilePatterns("PHXSyncTest2SHUT.una");
    return status;
}

bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("PHXSyncTest2SLIB.utso", "PHXSyncTest2SHUT.una", PreSetup, PostSetup);
