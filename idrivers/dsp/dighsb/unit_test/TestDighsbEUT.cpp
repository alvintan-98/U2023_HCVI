///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestDighsbEUT.cpp
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Include files
#include "IDrivers.h"
#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriverManager.h"

//--------------------------------------------------------------------------------------------------------------------------
// PreSetup
//--------------------------------------------------------------------------------------------------------------------------
bool PreSetup(void)
{

    return true;
}

//--------------------------------------------------------------------------------------------------------------------------
// PostSetup
//--------------------------------------------------------------------------------------------------------------------------
bool PostSetup(void)
{
    printf("EUT => Entering PostSetup\n");
	
    // Is real hardware present?
    if (StiIDriver::OemTesterPresent())
    {   
        printf("EUT => Tester hardware is present");
        printf("EUT => DUT power is %s\n", StiIDriver::IsDutSiteOff() ? "off" : "on");
    }
    else
    {
        printf("EUT => PreSetup: Emulating tester hardware\n");
    }

    printf("EUT => Leaving PostSetup\n");

  	return true;
}

//--------------------------------------------------------------------------------------------------------------------------
// Load and Run
//--------------------------------------------------------------------------------------------------------------------------
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("TestDighsbLibEUT.utso", "TestDighsb.uno", PreSetup, PostSetup);

