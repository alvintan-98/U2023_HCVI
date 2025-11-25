//-----------------------------------------------------------------------------
// digital HSI2xDigitalApiTestEUT.cpp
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
  bool status = CompilePatterns("HSI2xDigitalApiTestEUT.una", "HSI");
  return status;

  // Driver loading is now done in EnvSetup.cpp by LoadUnisonDrivers
  // which occurs between presetup and postsetup. As a result the ProcessEvent
  // call for preload needs to move into the postsetup
  return true;
}

bool PostSetup(void)
{
  { // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("HSI2xGXAdapterBoard", EV_LOADBOARD));
  } // release semaphore

  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("HSI2xDigitalApiTestEutLIB.utso", "HSI2xDigitalApiTestEUT.una", PreSetup, PostSetup);
