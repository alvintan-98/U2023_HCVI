#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include <UTL_MidData.h>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>

#include <iostream>

using namespace std;

#define UNA_FILE "PHXDSPTestHUT.una"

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
    
    // true -> force pattern compile
    bool status = CompilePatterns(UNA_FILE, NULL, NULL, true);
    if (status == true)
        status = CheckPatternCksum();

    return status;
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

#if 1
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("PHXDSPTestLIB.utso", UNA_FILE, PreSetup, PostSetup);
#else
int main()
{
    return 0;
}
#endif
