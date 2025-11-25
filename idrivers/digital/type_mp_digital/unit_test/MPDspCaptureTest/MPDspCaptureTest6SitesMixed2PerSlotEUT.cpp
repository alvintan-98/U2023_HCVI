#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

using namespace std;

#define UNO_FILE "MPDspCaptureTestEUT.uno"

///////////////////////////////////////////////////////////////////////////////
bool PreSetupPattern()
{
    SetUnitTestCheckAdvisory(true);
    return CompilePatterns(UNO_FILE, "MP");
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder

    { // load adapter board
      SharedMemory::lock shmLock; // get semaphore to access shared memory

      //UTL_GateModelDriverCalls(true);
      Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_MP1_6sites_2sites_per_slot_4_5_6_7_8_9_10_11_12_13_14_15", EV_LOADBOARD);
      assert(lb != NULL);

      if (lb != NULL)
          EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
      else
          return false;

    } // release semaphore

    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("MPDspCaptureTestEUTLIB.utso", UNO_FILE, PreSetupPattern, PostSetup);
