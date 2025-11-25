#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxHutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
//#include <UTL_MidData.h>
//#include <mtplib/evx_arch_name.hxx>
//#include <dlfcn.h>
//#include <iostream>

using namespace std;

#define UNA_FILE "MPDspCaptureTestHUT.una"

///////////////////////////////////////////////////////////////////////////////
bool PreSetupPattern()
{
    { // load adapter board

      setenv("SET_ADAPTER_BOARD", "lb_MP1_1site_2slots_generic", 1);
      char* lb = getenv("SET_ADAPTER_BOARD");
      assert(lb != NULL);

      if (lb == NULL)
          return false;

    } // 

    return CompilePatterns(UNA_FILE, "MP");
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder

    return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_AND_POST_SETUP(UNA_FILE ,"MPDspCaptureTestHUTLIB.utso", PreSetupPattern, PostSetup);
