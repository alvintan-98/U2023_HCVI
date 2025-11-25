// *************************************************************************************
// This is an attempt to convert FUT developed by Niraj Rangwala to test Concurrent
//      Test (FUT_CTest_Rev4) features in Phoenix into EUT.  
//
//      The EUT attempts to test Validation of Section Resources, uses the same 
//      set of files (Test Program, Patterns, Application Library etc) in FUT. 
//      All Application Library files in FUT are copied (***AS IS***) into single file 
//      and compiled as (libPHXConcurrentTestFuncLIB.un.so), and loaded as part of 
//      PreSetup() for EUT. ***This is needed for Test Groups in .uno(a) file to 
//      use custom methods in EUT environment*** 
//
// *************************************************************************************

//#include "IDrivers.h"
//#include "InitTester.h"
#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTL_ModelInterface.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------

// There are two ways to load Application Library Files.  
// Use this method only if myLibraryFiles[] does not work
bool LoadMyUnso()
{
    const char* sourceFile = "./libPHXConcurrentTestAppsLIB.un.so";

    bool dlstat = true;

    if (access(sourceFile, F_OK) == 0) {
        void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
        if (dlOpenPtr1 == NULL) {
            cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
               << dlerror() << endl;
            dlstat = false;
        }
    }
    else {
        cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
        dlstat = false;
    }

    return dlstat;
}

bool PreSetup()
{
    /*
    // To fix unso not recognizing digital APIs.  Got it from Diana.
    if (!LoadMyDrivers()) {
        printf("\n---LoadMyDrivers() failed---\n");
        return false;
    }

    if (!LoadMyUnso()) {
        printf("\n---LoadMyUnso() failed---\n");
        return false;
    }

    // To bring in system Enums.  Got it from Diana.
    if (!UTL_MidData::InstallTableIntoSharedMemory()) {
        printf("\n---LoadMyUnso() failed---\n");
        return false;
    }
    */
    return CompilePatterns("PHXConcurrentTestEUT.uno", "D96");
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------

bool PostSetup(void)
{
    // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE); // copied from Gary
    Loadboard* lb = (Loadboard *) TR_FindSymbol("EvenOddShorted__SecA_SlotN_0__SecB_SlotNplus1_0", EV_LOADBOARD);

    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb);
    }
    else {
        printf("\n---SetActiveLoadBoard() failed---\n");
        return false;
    }

    // Needed to run PatternBurst.  Waveform Manager etc. gets initialized during PRE_LOAD event
    // Also, any inheritance in Waveform object in una file does not carry Data values.  __Data need
    //    to be copied explicitly.
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    UTL_ProcessEvent(UTL_START_TEST_EVENT);

    return true;
}

//-----------------------------------------------------------------------------
// Unit Test
//-----------------------------------------------------------------------------

//There are two ways to load Application Library Files.  If this method does not work, uncomment LoadMyUnso() in PreSetup()
//const char *myLibraryFiles[] = {"libPHXConcurrentTestFuncLIB.un.so", "PHXConcurrentTestLIB.utso", NULL};
const char *myLibraryFiles[] = {"PHXConcurrentTestLIB.utso", NULL};
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP(myLibraryFiles, "PHXConcurrentTestEUT.uno", PreSetup, PostSetup);

