//-----------------------------------------------------------------------------
// Test.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTLDMDHelpers.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  // hack until /vobs/sys/unit_test/utils/EnvSetup.cpp is fixed not to set this
  unsetenv("DMD_TESTER_MODE");
  using_sim = LTXC::Core::TesterBusIf().isSimMode(); // sim or real tester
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

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viDps16LIB.utso", "viDps16GangBy8EUT.uno", PreSetup, PostSetup);
