//-----------------------------------------------------------------------------
// TestDPIN96.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTLDMDHelpers.h"
#include "testerbus/manager/TesterBusIf.h"

//extern bool using_sim;

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
	  // hack until /vobs/sys/unit_test/utils/EnvSetup.cpp is fixed not to set this
	  unsetenv("DMD_TESTER_MODE");

	  using_sim = LTXC::Core::TesterBusIf().isSimMode(); // sim or real tester

	#ifdef	ORIGINAL_EUT_DRIVER_LOADING
	  // load drivers
	  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	  dvrMgr->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);
	  dvrMgr->LoadDriver("dmd_system");
	  dvrMgr->LoadDriver("dpin96_ppmu");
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

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viDpin96PpmuLIB.utso", "viDpin96PpmuEUT.uno", PreSetup, PostSetup);
