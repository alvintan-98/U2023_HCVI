#include "unit_test/LtxEutMacros.h"
#include "dev/UTLDriver.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    return true;
}

bool PostSetup(void)
{
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("HDVIMeasureIRangeEUTLIB.utso", "HDVIMeasureIRangeEUT.una", PreSetup, PostSetup);
