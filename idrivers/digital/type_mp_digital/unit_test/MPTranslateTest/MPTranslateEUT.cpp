//-----------------------------------------------------------------------------
// PHXMiscTestEUT.cpp
//-----------------------------------------------------------------------------
#include <sstream>
#include <sys/utsname.h>
#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include <UTL_MidData.h>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>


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

   struct utsname buf;
    uname(&buf);
    double rel = atof(buf.release);

    std::ostringstream strm;
    strm << "cat Patterns.cksum_" << (rel > 2.6 ? "c7.gold" : "c6.gold")
         <<  " | sort >Patterns.cksum.sorted.gold";

    // sort the gold file so the contents are the same order as the Patterns.cksum.txt file
    if (system(strm.str().c_str()) != 0) {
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
  
bool PreSetupPattern()
{
    // load system enums for TM_RESULT
    char filename[512];
    snprintf(filename, 512, "%s/unison/ltx/methods/%s/libLTXCSystemEnums.un.so", getenv("CUSTOMER_DIR"), evx_arch_name());
    void *fptr = dlopen(filename, RTLD_NOW);
    if (!fptr) {
        std::cout << "FAILED: dlopen(" << filename << ", RTLD_NOW): " << dlerror() << std::endl;
       return false;
    }

    if (!UTL_MidData::InstallTableIntoSharedMemory()) {
        std::cout << "FAILED: UTL_MidData::InstallTableIntoSharedMemory()" << std::endl;
        return false;
    }

    // true -> force pattern compile.
    bool status = CompilePatterns("MPTranslateEUT.una", NULL, NULL, true);
    if (status == true)
	status = CheckPatternCksum();
    return status;
}

bool SetupForTests()
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    SetUnitTestCheckAdvisory(true);
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("MPTranslateLIB.utso", "MPTranslateEUT.una", PreSetupPattern, SetupForTests);
