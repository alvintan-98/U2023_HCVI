// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED

#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)


bool CheckPatternCksum ()
{
    std::cout << "---------------------------------------------" << std::endl;
    std::cout << " Start of Pattern CKSUM test " << std::endl;
    std::cout << "---------------------------------------------" << std::endl;
    char buff[256];

    system( "rm -rf Patterns.cksum.txt");
    system( "rm -rf Patterns.cksum.sorted.gold");
    sprintf(buff, "cksum UPF/*.upf | sort > Patterns.cksum.txt");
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


bool PreSetup(void)
{
    // SetUnitTestCheckAdvisory(true); // uncomment this to see advisory messages
    const char *do_gcov(getenv("DO_GCOV"));
    if(do_gcov != NULL) {
        setenv("DIGITAL_DEBUG", "1", 1);
        setenv("MP_SB_EXEC_DEBUG", "1", 1);
    }
    // true -> force pattern compile.
    bool status = CompilePatterns("MPSyncTestMultTrigHUT.una", NULL, NULL, true);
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

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("MPSyncTestMultTrigLIB.utso", "MPSyncTestMultTrigHUT.una", PreSetup, PostSetup);
