//-----------------------------------------------------------------------------
// TestDPIN96.cpp
//-----------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"

#include "unit_test/LtxEutMacros.h"
#include "symtab.hxx"
#include "set"
#include "iosfwd"
#include "expr.hxx"
#include "stage_dependencies.h"
#include "UTL_ModelInterface.h"


//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
/*
bool PreSetup(void)
{
	printf ("      Entering PreSetup\n");
	//InitializeXTester();

    printf ("            Exiting PreSetup\n");
    return true;
}


bool PostSetup(void)
{
	printf ("\n--executing PostSetup-----\n");
	// load adapter board
	//SharedMemory::lock shmLock; // get semaphore to access shared memory
	EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb", EV_LOADBOARD));
	// release semaphore

	// need turn on SYS supplies? (no need for now with supplies hacked in cbit_dibu.cpp)
	return true;
}
*/
bool SetupForTests()
{
     UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
     return true;
}

bool PreSetupPattern()
{
  return CompilePatterns("DMDPatternSystemTestEUT.uno");
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("DMDPatternSystemTestLIB.utso", "DMDPatternSystemTestEUT.uno", PreSetupPattern, SetupForTests);
