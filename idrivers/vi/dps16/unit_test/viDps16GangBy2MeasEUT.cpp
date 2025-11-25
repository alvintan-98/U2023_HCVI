//-----------------------------------------------------------------------------
// Test.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTLDMDHelpers.h"
#include "testerbus/manager/TesterBusIf.h"

//	#define	ORIGINAL_EUT_DRIVER_LOADING

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  // hack until /vobs/sys/unit_test/utils/EnvSetup.cpp is fixed not to set this
  unsetenv("DMD_TESTER_MODE");

  using_sim = LTXC::Core::TesterBusIf().isSimMode(); // sim or real tester

  //	NOTE:
  //
  //	Driver loading is now done in EnvSetup.cpp by LoadUnisonDrivers
  //	which occurs between presetup and postsetup. As a result the ProcessEvent
  //	call for preload needs to move into the postsetup
  //

#ifdef	ORIGINAL_EUT_DRIVER_LOADING
  // load drivers
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  dvrMgr->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);
  dvrMgr->LoadDriver("dmd_system");
  dvrMgr->LoadDriver("dps16");
  dvrMgr->Initialize();
#endif

  return true;
}


bool PostSetup(void)
{
  { // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb", EV_LOADBOARD));
  } // release semaphore

  // need turn on SYS supplies? (no need for now with supplies hacked in cbit_dibu.cpp)
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viDps16GangBy2MeasLIB.utso", "viDps16GangBy2MeasEUT.uno", PreSetup, PostSetup);
