//-----------------------------------------------------------------------------
// cbitHprfDiEUT.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    return true;
}

bool PostSetup(void)
{
    return SetActiveAdapterboard("my_lb");
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("hprfDiCbitLIB.utso", "hprfDiCbitEUT.uno", PreSetup, PostSetup);
