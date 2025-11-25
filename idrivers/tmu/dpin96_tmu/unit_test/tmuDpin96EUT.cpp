//-----------------------------------------------------------------------------
// TestDPIN96.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    bool status = CompilePatterns("tmuDpin96EUT.uno");
    return status;
}

bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    return true;
    // need turn on SYS supplies? (no need for now with supplies hacked in cbit_dibu.cpp)
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("tmuDpin96LIB.utso", "tmuDpin96EUT.uno", PreSetup, PostSetup);
