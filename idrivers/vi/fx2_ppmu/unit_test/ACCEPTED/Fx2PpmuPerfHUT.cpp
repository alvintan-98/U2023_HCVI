//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestFX1PPMU.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <unit_test/LtxHutMacros.h>

#if 0

#include "IDrivers.h"
#include "InitTester.h"
#include <unit_test/LtxEutMacros.h>
#include "UTLDriverManager.h"
#include "UTLDriver.h"
#include "UTLPropertyManager.h"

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

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    InitializeXTester();

    // unison managers
    UTL_DRIVER_MANAGER		*pDM = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_RESOURCE_MANAGER	*pRM = UTL_RESOURCE_MANAGER::instance();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );

	//	these are the only physical drivers we need
	//
	pDM->LoadDriver( "xs_digital" );
	if ( pDM->GetDriver( "xs_digital" ) == NULL )
	{
		printf( "\n    Driver xs_digital failed to load\n" );
	}

	pDM->LoadDriver( "fx2_ppmu" );
	if ( pDM->GetDriver( "fx2_ppmu" ) == NULL )
	{
		printf( "\n    Driver fx2_ppmu failed to load\n" );
		return false;
	}

    pDM->Initialize();

    return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void)
{
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP("TestFX2PPMULib.utso", "TestFX2PPMU.uno", PreSetup);

#endif


LOAD_RUN_APPLICATION_WITH_UTSO( "Fx2PpmuPerfHUT.una", "Fx2PpmuPerfLIB.utso" )





