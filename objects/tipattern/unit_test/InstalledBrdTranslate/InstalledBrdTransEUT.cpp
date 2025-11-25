//-----------------------------------------------------------------------------
// InstalledBrdTranEUT.cpp
//
// Verify error messages because only the installed boards are translated at runtime.
//-----------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"

#include "unit_test/LtxEutMacros.h"
#include "Device.hxx" // for TR_FindSymbol
#include "TestProg.hxx"
#include "UTLDriverManager.h"
#include "UTLDriver.h"
#include "UTLPropertyManager.h"
#include "UTL_ModelInterface.h"

 


bool PreSetupPattern()
{
    SetUnitTestCheckAdvisory(true); // uncomment this to see advisory messages
    // remove upf files from /tmp directly used by this unit test.
    system("rm -f /tmp/PatA.upf");

    // intially compile the patterns but do not do the translation. This will cause an incomplete
    // translation error message to be given on the first execution. This is done to verify this
    // message.
    return CompilePatterns("InstalledBrdTransEUT.una", "", "", true);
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

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("InstalledBrdTransLIB.utso", "InstalledBrdTransEUT.una", PreSetupPattern, SetupForTests);




