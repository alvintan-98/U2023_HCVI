#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxHutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

using namespace std;

#define UNA_FILE "PDPatternPerformanceMemUsageTestHUT.una"

///////////////////////////////////////////////////////////////////////////////
bool PreSetupPattern()
{
    return CompilePatterns(UNA_FILE, "PD");
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder


    return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_AND_POST_SETUP(UNA_FILE ,"PDPatternPerformanceMemUsageTestHUTLIB.utso", PreSetupPattern, PostSetup);