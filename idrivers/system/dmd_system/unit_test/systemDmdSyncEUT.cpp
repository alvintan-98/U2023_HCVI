///////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
///////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      systemDmdSyncHUT.cpp
//
// Description:
//	Hardware unit test for testing Diamond Support operations.
//
///////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxEutMacros.h>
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
  { // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory
//    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb", EV_LOADBOARD));
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("Site2_Slot0", EV_LOADBOARD));
  } // release semaphore

  return true;
}

//LOAD_RUN_APPLICATION_WITH_UTSO("systemDmdSyncHUT.una", "systemDmdSyncLIB.utso");
//LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("systemDmdSyncLIB.utso", "dmd_systemEUT.uno", PreSetup, PostSetup);
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("systemDmdSyncLIB.utso", "systemDmdSyncEUT.uno", PreSetup, PostSetup);

