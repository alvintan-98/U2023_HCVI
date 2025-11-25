//-----------------------------------------------------------------------------
// TestHsioJitterEUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxEutMacros.h>
#include "UTLDriver.h"

using namespace std;

bool isEUT;
//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool EyePreSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  return true;
}

bool EyePostSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  isEUT = true;
  return true;
}

// LOAD_OBJECT_RUN_UTSO ("TestHsioEyeLIB.utso", "TestHsioEyeEUT.uno");
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("TestHsioEyeLIB.utso", "TestHsioEyeEUT.uno", EyePreSetup, EyePostSetup);
