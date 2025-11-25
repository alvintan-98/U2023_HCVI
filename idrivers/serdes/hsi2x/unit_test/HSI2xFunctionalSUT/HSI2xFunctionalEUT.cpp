#include "unit_test/LtxEutMacros.h"

bool isEUT;

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup (void)
{
    setenv("CAL_DEBUG", "1", 1);
    return true;
}

bool PostSetup (void)
{
    isEUT = true;
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("HSI2xFunctionalEUTLIB.utso", "HSI2xFunctionalEUT.uno", PreSetup, PostSetup);
