//-----------------------------------------------------------------------------
// TestHsioSupportEUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriver.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
    return true;
} // PreSetup ()

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point after test program loading
    return true;
} // PostSetup ()

//-----------------------------------------------------------------------------

// LOAD_OBJECT_RUN_UTSO ("TestHsioSupportLIB.utso", "TestHsioSupportEUT.uno");
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("TestHsioSupportLIB.utso", "TestHsioSupportEUT.uno", PreSetup, PostSetup);

//-----------------------------------------------------------------------------
