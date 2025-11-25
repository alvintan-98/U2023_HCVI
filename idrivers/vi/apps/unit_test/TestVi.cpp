//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestVi.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "IDrivers.h"
#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriverManager.h"

/*static BOOL InitializeXTester ()
{   // Determine if tester present, setup CX level simulator when no tester.
    int cage;
    int slot;
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();

    InitializeConfiguration ();

    if (StiIDriver::OemTesterPresent())
    {   // Use tester hardware.
        StiIDriver::SetInstrumentConfig(GetIDriverTesterConfig());
        StiIDriver::SetEmulating (FALSE);
        UTLDriverManager->GetDriver("vi")->GetPropertyManager()->SetSimulation(false);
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
        UTLDriverManager->GetDriver("vi")->GetPropertyManager()->SetSimulation(true);
    }
//    LoadAndInitializeTestProgram();
}
*/
//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
/*    // unison managers
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_RESOURCE_MANAGER* UTLResourceManager = UTL_RESOURCE_MANAGER::instance();
    UTLDriverManager->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);
    UTLDriverManager->LoadDrivers(UTL_DRIVER_TYPE_PHYSICAL);
    UTLDriverManager->Initialize();

    InitializeXTester();
*/
    return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void)
{
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP("TestViLib.utso", "TestVi.uno", PreSetup);

