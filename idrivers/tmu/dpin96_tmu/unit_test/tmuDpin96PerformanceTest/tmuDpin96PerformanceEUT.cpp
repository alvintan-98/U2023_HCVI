#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include <dlfcn.h>
#include "PatSetup.hxx"

#include <iostream>

using namespace std;
#define UNA_FILE "tmuDpin96Performance.una"
#define UTSO_FILE "tmuDpin96PerformanceLIB.utso"


///////////////////////////////////////////////////////////////////////////////
bool PreSetup(void)
{
    return CompilePatterns(UNA_FILE);
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP(UTSO_FILE, UNA_FILE, PreSetup, PostSetup);
