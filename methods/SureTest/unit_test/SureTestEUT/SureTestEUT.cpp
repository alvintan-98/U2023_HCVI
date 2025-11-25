//-----------------------------------------------------------------------------
// Digital SureTestEUT.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    return CompilePatterns("SureTestEUT.una", "GX");
}

bool PostSetup(void)
{
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("SureTestEUTLIB.utso", "SureTestEUT.una", PreSetup, PostSetup);
