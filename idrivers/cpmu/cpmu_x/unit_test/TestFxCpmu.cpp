//-----------------------------------------------------------------------------
// TestProperty.cpp
//-----------------------------------------------------------------------------

// testscape includes - must come before unison includes
#include "IDrivers.h"
#include "InitTester.h"

// unison includes
#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriverManager.h"
#include <mtplib/mtp_client.hxx>
#include "dev/UTLDriver.h"
#include "dev/UTLPropertyManager.h"
 

static BOOL InitializeXTester ()
{   // Determine if tester present, setup CX level simulator when no tester.
    int cage;
    int slot;
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
 
    InitializeConfiguration ();
 
    if (StiIDriver::OemTesterPresent())
    {   // Use tester hardware.
        StiIDriver::SetInstrumentConfig(GetIDriverTesterConfig());
        StiIDriver::SetEmulating (FALSE);
        UTLDriverManager->GetDriver("digital")->GetPropertyManager()->SetSimulation(false);
        UTLDriverManager->GetDriver("cpmu")->GetPropertyManager()->SetSimulation(false);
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
                config->MakeTHBoard (cage * 32 + slot, TH_SLOT_OVI);
        StiIDriver::SetInstrumentConfig(config);
        StiIDriver::SetEmulating (TRUE);
        UTLDriverManager->GetDriver("digital")->GetPropertyManager()->SetSimulation(true);
        UTLDriverManager->GetDriver("cpmu")->GetPropertyManager()->SetSimulation(true);
    }
    return true;
//    LoadAndInitializeTestProgram();
}
 

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void) {
    
    // unison managers
    UTL_DRIVER_MANAGER		*pDM = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_RESOURCE_MANAGER	*pRM = UTL_RESOURCE_MANAGER::instance();

    pDM->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);

#if 0
    pDM->LoadDrivers( UTL_DRIVER_TYPE_PHYSICAL );
#else
	//	these are the only physical drivers we need
	//
	//	pDM->LoadDriver( "fx1_digital" );
	pDM->LoadDriver( "global_xs_digital" );
	pDM->LoadDriver( "cpmu_x" );
#endif

    pDM->Initialize();
    
    InitializeXTester();
    
    return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void) {
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP("TestFxCpmuLib.utso", "TestFxCpmu.uno", PreSetup);
