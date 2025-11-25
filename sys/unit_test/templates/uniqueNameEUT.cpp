//-----------------------------------------------------------------------------
// <uniqueName>Eut.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"
#include "Device.hxx" // for TR_FindSymbol
#include "dev/UTLDriver.h"
#include "dev/UTLDriverManager.h"
#include "UTLDMDHelpers.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  // temporary (EUT is to be run in sim only)
  // hack to allow EUT to run on tester
  // was set in /vobs/sys/unit_test/utils/EnvSetup.cpp
  unsetenv("DMD_TESTER_MODE");

  using_sim = !UTL_DMDIsDiamondTester(); // sim or real DMD tester

  //    NOTE:
  //
  //    Driver loading is now done in EnvSetup.cpp by LoadUnisonDrivers
  //    which occurs between presetup and postsetup. As a result the ProcessEvent
  //    call for preload needs to move into the postsetup

  return true;
}

bool PostSetup(void)
{
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // initialize
  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);

  { // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb", EV_LOADBOARD));
  } // release semaphore

  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);

  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("<uniqueName>LIB.utso", "<uniqueName>EUT.uno", PreSetup, PostSetup);
