#include "unit_test/LtxEutMacros.h"
//#include "Device.hxx" // for TR_FindSymbol
//#include "UTLDriverManager.h"
//#include "UTLDriver.h"
//#include "UTLPropertyManager.h"

bool isEUT;

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup (void)
{
    setenv("CAL_DEBUG", "1", 1);
    return true;
}

bool PostSetup (void)
{
    isEUT = true;
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("HSI1xFunctionalEUTLIB.utso", "HSI1xFunctionalEUT.uno", PreSetup, PostSetup);
