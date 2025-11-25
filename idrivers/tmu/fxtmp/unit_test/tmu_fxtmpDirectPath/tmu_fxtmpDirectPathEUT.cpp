#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include <UTL_MidData.h>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>
#include "PatSetup.hxx"

#include <iostream>

using namespace std;
#define UNA_FILE "tmu_fxtmpDirectPathHUT.una"
#define UTSO_FILE "tmu_fxtmpDirectPathLIB.utso"


///////////////////////////////////////////////////////////////////////////////
bool PreSetup(void)
{
    // load system enums for TM_RESULT
    char filename[4096];
    snprintf(filename, 4096, "%s/unison/ltx/methods/%s/libLTXCSystemEnums.un.so", getenv("CUSTOMER_DIR"), evx_arch_name());

    void *fptr = dlopen(filename, RTLD_NOW);

    if (!fptr)
    {
        cout << __FILE__ << ":" << __LINE__ << ": error: "  <<__FUNCTION__<<": "<< "dlopen(" << filename << ", RTLD_NOW): " << dlerror() << endl;
        return false;
    }

    if (!UTL_MidData::InstallTableIntoSharedMemory())
    {
        cout << __FILE__ << ":" << __LINE__ << ": error: "  <<__FUNCTION__<<": "<<"FAILED: UTL_MidData::InstallTableIntoSharedMemory()"<<endl;
        return false;
    }

    bool status = CompilePatterns(UNA_FILE, "FX");

    return status;
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    EVO_PatSetup::CheckAndBindPatterns(TRUE);
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}


LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP(UTSO_FILE, UNA_FILE, PreSetup, PostSetup);

