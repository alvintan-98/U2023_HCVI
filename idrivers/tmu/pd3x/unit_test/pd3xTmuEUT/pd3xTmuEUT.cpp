#include <unit_test/LtxEutMacros.h>

bool PreSetup(void)
{
    return CompilePatterns("pd3xTmuEUT.uno");
}

bool PostSetup (void)
{
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("pd3xTmuEUTLIB.utso", "pd3xTmuEUT.uno", PreSetup, PostSetup);
