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
        setenv("SYNC_INFO_DEBUG", "1", 1);
    }

    bool status = CompilePatterns("DMDSyncTest2SHUT.una");
    return status;
}

bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("DMDSyncTest2SLIB.utso", "DMDSyncTest2SHUT.una", PreSetup, PostSetup);
