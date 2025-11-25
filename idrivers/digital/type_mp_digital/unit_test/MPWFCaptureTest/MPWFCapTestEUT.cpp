#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

//#include "dev/PWTResolver.h"
#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent

#define UNO_FILE "MPWFCapTestEUT.uno"

bool PreSetup(void)
{
  return CompilePatterns(UNO_FILE, "MP1");
}

bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder

    SharedMemory::lock shmLock; // get semaphore to access shared memory
    BaseSymbol *symb = TR_FindSymbol ("D96MP_TriSites_PerInstrument_Adapterboard"); // load adapter board
    if ( symb != NULL)
        EV_CURTP -> SetActiveLoadboard(symb);

    //  EVO_PatSetup::CheckAndBindPatterns(TRUE);
    //  PWTResolver::Instance()->Submit("PatternSetup_WFCap");
    //  PWTResolver::Instance()->Execute();

    SetUnitTestCheckAdvisory(true);
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("MPWFCapTestLIB.utso", UNO_FILE, PreSetup, PostSetup);
