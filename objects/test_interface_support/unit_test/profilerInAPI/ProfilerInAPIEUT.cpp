//-----------------------------------------------------------------------------
// ProfilerInAPIEUT.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"
#include "dev/UTLDriver.h"
#include "testerbus/manager/TesterBusIf.h"
#include "TestProg.hxx"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  // temporary (EUT is to be run in sim only)
  // hack to allow EUT to run on tester
  // was set in /vobs/sys/unit_test/utils/EnvSetup.cpp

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

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("ProfilerInAPIEutLIB.utso", "ProfilerInAPIEUT.uno", PreSetup, PostSetup);
