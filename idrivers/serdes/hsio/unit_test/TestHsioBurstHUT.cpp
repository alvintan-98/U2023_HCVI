//-----------------------------------------------------------------------------
// TestHsioBurstHUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxHutMacros.h>

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  return true;
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP ("TestHsioBurstHUT.una", PreSetup);
