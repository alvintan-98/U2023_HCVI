//-----------------------------------------------------------------------------
// DMDInvalidTranslateEUT.cpp
//-----------------------------------------------------------------------------
#include <sstream>
#include <sys/utsname.h>
#include "unit_test/LtxEutMacros.h"
#include "Device.hxx" // for TR_FindSymbol
#include "TestProg.hxx"
#include "UTLDriverManager.h"
#include "UTLDriver.h"
#include "UTLPropertyManager.h"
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
    // force compile on DMD_Pat24K only, DMD_Pat24KTransErr.upf came from a bad translate and is in the vob
    system("touch DMD_Pat24K.uno");
    system("touch DMD_Pat8K.uno");
    system("touch DMD_Pat8Kplus1.uno");
    system("touch DMD_Pat8Kplus2.uno");
    system("touch DMD_Pat16K.uno");
    system("touch DMD_Pat16Kminus1.uno");
    system("touch DMD_Pat16Kplus1.uno");
    system("cp DMD_Pat24KTransErr.upf.orig DMD_Pat24KTransErr.upf");
    // false -> force pattern compile.
    bool status = CompilePatterns("DMDInvalidTranslateEUT.una", NULL, NULL, false);
    if (status == true)
	status = CheckPatternCksum();
    return status;
}

bool SetupForTests()
{
    SharedMemory::lock shmLock;
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    //    UTL_GateModelDriverCalls(true);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_2S_Slot0", EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); 
    UTL_ProcessEvent(UTL_START_TEST_EVENT);
    SetUnitTestCheckAdvisory(true);
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("DMDInvalidTranslateEUTLIB.utso", "DMDInvalidTranslateEUT.una", PreSetupPattern, SetupForTests);

