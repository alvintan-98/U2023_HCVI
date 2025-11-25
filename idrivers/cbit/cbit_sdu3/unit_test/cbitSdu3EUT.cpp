//-----------------------------------------------------------------------------
// cbitSduEUT.cpp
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
	//UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  { // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb", EV_LOADBOARD));
  } // release semaphore

  // need turn on SYS supplies? (no need for now with supplies hacked in cbit_sduu.cpp)
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("cbitSdu3LIB.utso", "cbitSdu3EUT.uno", PreSetup, PostSetup);
