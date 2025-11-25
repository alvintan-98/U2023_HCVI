//-----------------------------------------------------------------------------
// TestProperty.cpp
//-----------------------------------------------------------------------------

// testscape includes - must come before unison includes
#include "IDrivers.h"
#include "InitTester.h"
        
// unison includes
#include <unit_test/LtxEutMacros.h>
#include <mtplib/mtp_client.hxx>
#include "dev/UTLDriverManager.h"
#include "dev/UTLDriver.h"
#include "dev/UTLPropertyManager.h"
 
int getBoardNum(int cage, int slot)
{
    return (cage * 32) + slot;
}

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
        for (cage = 0 ; cage < 3 ; cage++) {
            // add boards here
            config->MakeTHBoard ( getBoardNum(cage, 0), TH_SLOT_SBB);  // SSB  in slot 0
            config->MakeTHBoard ( getBoardNum(cage, 1), TH_SLOT_SSBA); // SSBA in slot 1
            config->MakeTHBoard ( getBoardNum(cage, 2), TH_SLOT_OVI);  // ovi  in slot 2
        }
        StiIDriver::SetInstrumentConfig(config);
        StiIDriver::SetEmulating (TRUE);
		using_sim = true;
    }
    return (TRUE);
}
 

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void) {
    
    //	InitializeXTester();
    
    return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void) {
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP("TestCbitLib.utso", "TestCbitEUT.uno", PreSetup);

