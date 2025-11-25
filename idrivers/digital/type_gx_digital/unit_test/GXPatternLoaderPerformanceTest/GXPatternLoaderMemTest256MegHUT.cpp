#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxHutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

using namespace std;

#define UNA_FILE "GXPatternLoaderMemUsageTest256MHUT.una"

///////////////////////////////////////////////////////////////////////////////
bool PreSetupPattern()
{
    // setenv to print pattern load time
    setenv("GX_PAT_LOAD_TIMES", "1", 1); 

    { // load adapter board

      setenv("SET_ADAPTER_BOARD", "AutoConfig_64pins_3sites", 1);
      char* lb = getenv("SET_ADAPTER_BOARD");
      assert(lb != NULL);

      if (lb == NULL)
          return false;
    } 

    return CompilePatterns(UNA_FILE, "GX");
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder


    return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_AND_POST_SETUP(UNA_FILE ,"GXPatternLoaderMemUsageTest256MHUTLIB.utso", PreSetupPattern, PostSetup);

















