#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "dev/UTLDriver.h"
#include "testerbus/manager/TesterBusIf.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{

    system("cp OrigFixtureCal_GX_MP_D96.xml FixtureCal_GX_MP_D96.xml");
    system("cp OrigFixtureCal_GX_MP_D96_MissingValues.xml FixtureCal_GX_MP_D96_MissingValues.xml");
    system("cp OrigFixtureCalHSI.xml FixtureCalHSI.xml");
    system("cp OrigFixtureCalAll.xml FixtureCalAll.xml");
    using_sim = LTXC::Core::TesterBusIf().isSimMode(); // sim or real tester

    CompilePatterns("PHXFixtureCalTestEUT.uno", NULL , NULL, true);
    return true;
}

bool PostSetup(void)
{

 { // load adapter board
     UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
     SharedMemory::lock shmLock; // get semaphore to access shared memory
     EV_CURTP->SetActiveLoadboard(TR_FindSymbol("PHXAdapterboard", EV_LOADBOARD));
  } // release semaphore

    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("PHXFixtureCalTestLIB.utso", "PHXFixtureCalTestEUT.uno", PreSetup, PostSetup);
