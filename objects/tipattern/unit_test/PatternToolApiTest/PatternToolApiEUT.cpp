//-----------------------------------------------------------------------------
// PatternToolApiEUT.cpp
//-----------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTL_ModelInterface.h"

 




bool PreSetupPattern()
{
    SetUnitTestCheckAdvisory(true); // uncomment this to see advisory messages
    // remove upf files from /tmp directly used by this unit test.
    system("rm -f /tmp/MPatA_Bus_UD.upf");
    system("rm -f /tmp/MPatA_UD.upf");
    system("rm -f /tmp/Pat1_DR2211.upf");
    system("rm -f /tmp/Pat1_DR2288.upf");
    system("rm -f /tmp/VPatA_Bus_2Bit_UD.upf");
    system("rm -f /tmp/VPatA_MTD_DifferentPinsSameDomainName.upf");
    system("rm -f /tmp/VPatA_MTD.upf");
    system("rm -f /tmp/VPatA_MTD.upf");
    system("rm -f /tmp/VScanPatA1_UD.upf");
    system("rm -f /tmp/VScanPatA2_UD.upf");
    system("rm -f /tmp/VScanPatA3_UD.upf");
    system("rm -f /tmp/VScanPatA_UD.upf");
    system("cp EmptyPat.uno emptyPat.uno");

    return CompilePatterns("PatternToolApiEUT.una");
}

bool SetupForTests()
{
    SharedMemory::lock shmLock;
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    //    UTL_GateModelDriverCalls(true);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("EvenOdd_Generic_Site1_0000_MTD", EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); 
    UTL_ProcessEvent(UTL_START_TEST_EVENT); 
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("PatternToolApiLIB.utso", "PatternToolApiEUT.una", PreSetupPattern, SetupForTests);




