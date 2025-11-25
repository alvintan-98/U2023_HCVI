//-----------------------------------------------------------------------------
// Test.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"
#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"
#include "UTLDMDHelpers.h"
#include "testerbus/manager/TesterBusIf.h"

//#define	ORIGINAL_EUT_DRIVER_LOADING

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
  // hack for EUT on tester: cannot rely on LoadUnisonDrivers because it will
  //   read the local user_config and results in resource load errors.
    if (!using_sim) {
      // load drivers
      UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
      dvrMgr->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);
      dvrMgr->LoadDriver("dmd_system");
      dvrMgr->LoadDriver("vi1");
      dvrMgr->Initialize();
   }
  return true;
}

bool PostSetup(void)
{
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  if (!using_sim) {
    // initialize
    dvrMgr->GetDriver("dmd_system")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
    dvrMgr->GetDriver("vi1")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);

  }

#if 0
  { // load adapter board
	SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb_full", EV_LOADBOARD));
  } // release semaphore
#endif

  // hack: call this until dmd_system pre load init is delivered
//  dvrMgr->GetDriver("dmd_system")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
  dvrMgr->GetDriver("vi1")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);

  // need turn on SYS supplies? (no need for now with supplies hacked in cbit_dibu.cpp)
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viVi1LIB.utso", "viVi1EUT.uno", PreSetup, PostSetup);
