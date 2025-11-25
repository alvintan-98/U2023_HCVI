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
std::string const &testerType(LTXC::Core::TesterBusIf().getSystemTypeName());
  { // load adapter board
	printf("active loadbord = %s",testerType.c_str());
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb", EV_LOADBOARD));
  } // release semaphore

  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("dmm3458aLIB.utso",  "dmm3458aDmdEUT.uno", PreSetup, PostSetup);
