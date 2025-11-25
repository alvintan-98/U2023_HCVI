#include "unit_test/LtxEutMacros.h"
#include "dev/UTLDriver.h"
#include "testerbus/manager/TesterBusIf.h"

bool PreSetup(void)
{
    return true;
}

bool PostSetup(void)
{
    return SetActiveAdapterboard("pd3x");
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("pd3xDeviceSetupSimpleEUTLIB.utso", "pd3xDeviceSetupSimpleEUT.una", PreSetup, PostSetup);
