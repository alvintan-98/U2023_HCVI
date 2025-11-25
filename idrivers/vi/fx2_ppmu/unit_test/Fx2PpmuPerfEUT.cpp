//-----------------------------------------------------------------------------
// Fx2PpmuPerfEUT.cpp
// Checks the performance of the PPMU driver for FX2
//-----------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "dev/UTLDriverManager.h"


//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    return true;
}

bool PostSetup(void)
{
	printf ("\n--executing PostSetup-----\n");
	EV_CURTP->SetActiveLoadboard(TR_FindSymbol("max_fx2_sites_lb", EV_LOADBOARD));
	return true;
}


LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("Fx2PpmuPerfLIB.utso", "Fx2PpmuEUT.uno", PreSetup, PostSetup);

