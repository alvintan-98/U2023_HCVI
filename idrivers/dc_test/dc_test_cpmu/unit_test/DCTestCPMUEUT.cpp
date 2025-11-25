#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriverManager.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup ()
{
    return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup ()
{
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP ("DCTestCPMUEUTLib.utso", "DCTestCPMUEUT.uno", PreSetup);
