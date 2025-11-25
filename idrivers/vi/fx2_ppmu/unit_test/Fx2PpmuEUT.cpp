//-----------------------------------------------------------------------------
// TestDPIN96.cpp
//-----------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "dev/UTLDriverManager.h"


//#include "Fx1PpmuLIB.cpp"

//extern bool using_sim;
/*
static BOOL InitializeXTester ()
{   // Determine if tester present, setup CX level simulator when no tester.
    int cage;
    int slot;

    InitializeConfiguration ();

    if (StiIDriver::OemTesterPresent())
    {   // Use tester hardware.
        StiIDriver::SetInstrumentConfig(GetIDriverTesterConfig());
        StiIDriver::SetEmulating (FALSE);
		using_sim = false;
    }
    else
    {   // Simulating
        StiInstrumentConfig* config = GetIDriverUserConfig();
        for (cage = 0 ; cage < 3 ; cage++)
        {
            config->MakeTHBoard (cage * 32,     TH_SLOT_SBB);
            config->MakeTHBoard (cage * 32 + 1, TH_SLOT_SSBA);
        }
        for (cage = 0 ; cage < 3 ; cage++)
            for (slot = 2 ; slot < 22 ; slot++)
                config->MakeTHBoard (cage * 32 + slot, TH_SLOT_PECFX);
        StiIDriver::SetInstrumentConfig(config);
        StiIDriver::SetEmulating (TRUE);
		using_sim = true;
    }
    return (TRUE);

//    LoadAndInitializeTestProgram();

}
*/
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

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("ppmuLIB.utso", "Fx2PpmuEUT.uno", PreSetup, PostSetup);
