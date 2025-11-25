//-----------------------------------------------------------------------------
// PHXMiscTestEUT.cpp
//-----------------------------------------------------------------------------
#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h"
 
bool PreSetupPattern()
{
    // SetUnitTestCheckAdvisory(true); // uncomment this to see advisory messages
    bool status = CompilePatterns("PHXMiscTestHUT.una");
    return status;
}

bool SetupForTests()
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("PHXMiscTestLIB.utso", "PHXMiscTestHUT.una", PreSetupPattern, SetupForTests);
