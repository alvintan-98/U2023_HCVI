#include "unit_test/LtxEutMacros.h"
#include "symtab.hxx"
#include "set"
#include "iosfwd"
#include "expr.hxx"
#include "stage_dependencies.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

#define UNA_FILE "tmu_fxtmpApiEUT.una"
#define UTSO_FILE "tmu_fxtmpApiLIB.utso"

bool PreSetup(void)
{
    bool status = CompilePatterns(UNA_FILE, "FX");
    return status;
}


///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP( UTSO_FILE, UNA_FILE, PreSetup, PostSetup);

