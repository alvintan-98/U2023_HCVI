#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTL_ModelInterface.h"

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

bool PreSetupPattern()
{
    // true -> force pattern compile.
    bool status = CompilePatterns("GXPatternTest.una", "GX", "-ipct", true, "CompileOutput.txt");
    if (status == true) {
        status = CheckPatternCksum();
    }

    // The ParseErr pattern contains a lex/yacc error the cause the closing brace to be missed this the ClosePattern/ClosePatternWithError
    // methods were not being called. Because of this the upf file as not removed after this type of error. This issue is fixed by
    // SPR179093, this check to to verify the upf is removed when this type of error occurs.
    int fstatus = access("./ParseErr.upf", F_OK);
    if (fstatus ==0) {
        std::cout << "Error, compile error ParseErr.upf exist after compiling the pattern which has errors" << std::endl;
        status = false;
    }

    return status;
}

bool SetupForTests()
{
    SharedMemory::lock shmLock;
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);

    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); 
    UTL_ProcessEvent(UTL_START_TEST_EVENT);
    SetUnitTestCheckAdvisory(true);
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("GXPatternEUTLIB.utso", "GXPatternTest.una", PreSetupPattern, SetupForTests);
