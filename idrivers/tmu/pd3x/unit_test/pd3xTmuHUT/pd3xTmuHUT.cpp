#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("pd3xTmuHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "pd3xTmuHUT.una", "pd3xTmuHUTLIB.utso", PreSetupPattern);
