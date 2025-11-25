//-----------------------------------------------------------------------------
// DMDMiscTestEUT.cpp
//-----------------------------------------------------------------------------
#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h"
 
bool PreSetupPattern()
{
    // SetUnitTestCheckAdvisory(true); // uncomment this to see advisory messages
    bool status = CompilePatterns("DMDMiscTestHUT.una");
    return status;
}

bool SetupForTests()
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("DMDMiscTestLIB.utso", "DMDMiscTestHUT.una", PreSetupPattern, SetupForTests);
