//-----------------------------------------------------------------------------
// Digital GX1DeviceSetupEUT.cpp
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
    bool status = CompilePatterns("GX1DeviceSetupEUT.uno", "GX");

    // Driver loading is now done in EnvSetup.cpp by LoadUnisonDrivers
    // which occurs between presetup and postsetup. As a result the ProcessEvent
    // call for preload needs to move into the postsetup
    return status;
}

bool PostSetup(void)
{
    { // load adapter board
        SharedMemory::lock shmLock; // get semaphore to access shared memory
        EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_bd", EV_LOADBOARD));
    } // release semaphore

    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("GX1DeviceSetupEUTLIB.utso", "GX1DeviceSetupEUT.uno", PreSetup, PostSetup);
