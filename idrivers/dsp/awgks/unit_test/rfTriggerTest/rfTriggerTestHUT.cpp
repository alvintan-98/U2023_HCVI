#include <unit_test/LtxHutMacros.h>

bool PreSetup()
{
    return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "rfTriggerTest.una", "rfTriggerTestLIB.utso", PreSetup);
