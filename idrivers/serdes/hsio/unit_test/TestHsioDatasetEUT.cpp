//-----------------------------------------------------------------------------
// TestHsioDatasetEUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxEutMacros.h>
#include "UTLDriver.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  return true;
}

bool PostSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  return true;
}

// LOAD_OBJECT_RUN_UTSO ("TestHsioDatasetLIB.utso", "TestHsioDatasetEUT.uno");
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("TestHsioDatasetLIB.utso", "TestHsioDatasetEUT.uno", PreSetup, PostSetup);
