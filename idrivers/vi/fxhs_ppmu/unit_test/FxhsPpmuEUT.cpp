//-----------------------------------------------------------------------------
// TestDPIN96.cpp
//-----------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTLDriverManager.h"


//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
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

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("ppmuLIB.utso", "FxhsPpmuEUT.uno", PreSetup, PostSetup);
