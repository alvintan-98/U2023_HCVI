#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include <UTL_MidData.h>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>

#include <iostream>

using namespace std;

#define UNA_FILE "at1xDigitalTest.una"
///////////////////////////////////////////////////////////////////////////////
bool PreSetup(void)
{
    bool status = CompilePatterns(UNA_FILE);
    return status;
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("at1xDigitalTestLIB.utso", UNA_FILE, PreSetup, PostSetup);

