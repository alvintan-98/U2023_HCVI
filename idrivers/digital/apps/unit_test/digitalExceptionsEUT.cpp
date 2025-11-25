#include "unit_test/LtxEutMacros.h"
#include "PatSetup.hxx"
#include "dev/UTLDriver.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  CompilePatterns("digitalExceptions.uno", "D96");
  return true;
}

bool PostSetup(void)
{
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // initialize
  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);

    Loadboard* lb = (Loadboard *)TR_FindSymbol("EvenOdd_Generic_Site1_0000_Site2_0032_Site3_0064_Site4_0096", EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );  
    else
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "Loadboard not found");  
    EVO_PatSetup::CheckAndBindPatterns(true);

    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("digitalExceptionsLIB.utso", "digitalExceptions.uno", PreSetup, PostSetup);
