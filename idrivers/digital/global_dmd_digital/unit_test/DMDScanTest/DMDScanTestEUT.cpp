//-----------------------------------------------------------------------------
// TestDPIN96.cpp
//-----------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTL_ModelInterface.h"

 
bool PreSetupPattern()
{
  bool status = CompilePatterns("DMDScanTestHUT.una","D96");
  return status;
}

bool SetupForTests()
{
    SharedMemory::lock shmLock;
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    //    UTL_GateModelDriverCalls(true);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("Site2_Slot0", EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); 
    UTL_ProcessEvent(UTL_START_TEST_EVENT); 
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("DMDScanTestLIB.utso", "DMDScanTestHUT.una", PreSetupPattern, SetupForTests);





