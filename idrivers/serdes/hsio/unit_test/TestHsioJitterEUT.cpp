//-----------------------------------------------------------------------------
// TestHsioJitterEUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriver.h"

bool isEUT;
//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool JitterPreSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  return true;
}

bool JitterPostSetup (void)
{
  isEUT = true;
  return true;
}

// LOAD_OBJECT_RUN_UTSO ("TestHsioJitterLIB.utso", "TestHsioJitterEUT.uno");
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("TestHsioJitterLIB.utso", "TestHsioJitterEUT.uno", JitterPreSetup, JitterPostSetup);
