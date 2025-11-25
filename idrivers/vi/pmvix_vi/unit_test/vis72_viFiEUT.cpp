#include "dev/unit_test/UTL_UnitTestEutMacros.h"
#include "dev/UTLDriver.h"

bool PreSetup(void)
{
    return true;
}

bool PostSetup(void)
{
    if ( SetActiveAdapterboard("my_lb"))
        return true;
    return false;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("vis72_viFiEUTLIB.utso", "vis72_viFiEUT.uno", PreSetup, PostSetup);
