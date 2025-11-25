//-----------------------------------------------------------------------------
// systemPhxDmmEUT.cpp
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

  { // load adapter board
  	std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (!testerType.compare("PHX"))
    {
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb_DMD", EV_LOADBOARD));
    }
    else if (!testerType.compare("DMD"))
    {
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb_DMD", EV_LOADBOARD));
    } else 
    {
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb_X", EV_LOADBOARD));
    }
  } // release semaphore

  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("dmm34461aLIB.utso",  "dmm34461aEUT.uno", PreSetup, PostSetup);
