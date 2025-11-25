//-----------------------------------------------------------------------------
// TestHsioJitterHUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxHutMacros.h>

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------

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
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  return true;
}


LOAD_RUN_APPLICATION_WITH_PRE_AND_POST_SETUP( "TestHsioJitterHUT.una", JitterPreSetup, JitterPostSetup);
