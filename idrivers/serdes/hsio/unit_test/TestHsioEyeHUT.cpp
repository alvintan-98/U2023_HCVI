//-----------------------------------------------------------------------------
// TestHsioEyeHUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxHutMacros.h>
#include "UTLDriver.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------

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
  return true;
}


LOAD_RUN_APPLICATION_WITH_PRE_AND_POST_SETUP( "TestHsioEyeHUT.una", EyePreSetup, EyePostSetup);
