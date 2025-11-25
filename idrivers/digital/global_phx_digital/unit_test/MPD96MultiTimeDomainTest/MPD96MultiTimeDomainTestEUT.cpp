////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPD96MultiTimeDomainTestEUT.cpp
//
// Description:
//	Hardware unit test for testing MP and D96 MultiTimeDomain operation.
//
////////////////////////////////////////////////////////////////////////////////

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

bool PreSetup()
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
    bool status = CompilePatterns("MPD96MultiTimeDomainTest.una", NULL, NULL, true);
	// this needs fix. test failed.
    if (status == true)
	status = CheckPatternCksum();
    return status;
}

bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("MPD96MultiTimeDomainTestLIB.utso", "MPD96MultiTimeDomainTest.una", PreSetup, PostSetup);
