#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

using namespace std;

#define UNO_FILE "MPDspCaptureTestEUT.uno"

bool CheckPatternCksum ()
{
    std::cout << "---------------------------------------------" << std::endl;
    std::cout << " Start of Pattern CKSUM test " << std::endl;
    std::cout << "---------------------------------------------" << std::endl;
    char buff[256];

    system( "rm -rf Patterns.cksum.txt");
    system( "rm -rf Patterns.cksum.sorted.gold");
    sprintf(buff, "cksum *.upf | sort > Patterns.cksum.txt");
    if (system(buff) != 0 ) {
        std::cout << "Error generating cksum file: Patterns.cksum.txt" << std::endl;
        return false;
    }

    // sort the gold file so the contents are the same order as the Patterns.cksum.txt file
    if (system("cat Patterns.cksum.gold | sort >Patterns.cksum.sorted.gold") != 0) {
        std::cout << "Error generating sorted cksum file: Patterns.cksum.sorted.gold" << std::endl;
        return false;
    }
    
    sprintf(buff, "diff -q Patterns.cksum.sorted.gold Patterns.cksum.txt");
    if (system(buff) != 0 ) {
        std::cout << "Error comparing cksum file: Patterns.cksum.txt with Patterns.cksum.sorted.gold" << std::endl;
        return false;
    }

    return true;
}

///////////////////////////////////////////////////////////////////////////////
bool PreSetupPattern()
{
    SetUnitTestCheckAdvisory(true);

    // true -> force pattern compile.
    bool status = CompilePatterns(UNO_FILE, NULL, NULL, true);
    if (status == true)
        status = CheckPatternCksum();
    return status;
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder

    { // load adapter board
      SharedMemory::lock shmLock; // get semaphore to access shared memory

      //UTL_GateModelDriverCalls(true);
      Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_MP1_7sites_7sites_per_slot_4_5_6_7_8_9_10_11_12_13_14_15_16_17", EV_LOADBOARD);
      assert(lb != NULL);

      if (lb != NULL)
          EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
      else
          return false;

    } // release semaphore

    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("MPDspCaptureTestEUTLIB.utso", UNO_FILE, PreSetupPattern, PostSetup);
