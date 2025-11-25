//-----------------------------------------------------------------------------
// viMp1PpmuEUT.cpp
//-----------------------------------------------------------------------------

#include "stdio.h"
#include "stdlib.h"
#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTLDMDHelpers.h"
#include "CInstrumentManager.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  // temporary (EUT is to be run in sim only)
  // hack to allow EUT to run on tester
  // was set in /vobs/sys/unit_test/utils/EnvSetup.cpp
  unsetenv("DMD_TESTER_MODE");

  if (!!::getenv("SKIP_NEGATIVE_TEST"))
    unsetenv("SKIP_NEGATIVE_TEST");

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

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viMp1PpmuEUTLIB.utso", "viMp1PpmuEUT.uno", PreSetup, PostSetup);
