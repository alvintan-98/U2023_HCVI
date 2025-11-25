//-----------------------------------------------------------------------------
// VI viDPS1xDeviceSetupEUT.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "dev/UTLDriver.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    using_sim = LTXC::Core::TesterBusIf().isSimMode(); // sim or real tester

    // Driver loading is now done in EnvSetup.cpp by LoadUnisonDrivers
    // which occurs between presetup and postsetup. As a result the ProcessEvent
    // call for preload needs to move into the postsetup
    return true;
}

bool PostSetup(void)
{
    return SetActiveAdapterboard("my_lb");
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viDPS1xDeviceSetupEUTLIB.utso", "viDPS1xDeviceSetupEUT.uno", PreSetup, PostSetup);
