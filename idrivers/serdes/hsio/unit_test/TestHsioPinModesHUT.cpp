//-----------------------------------------------------------------------------
// TestHsioPinModesHUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxHutMacros.h>

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PinModesPreSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  return true;
}

bool PinModesPostSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  return true;
}


LOAD_RUN_APPLICATION_WITH_PRE_AND_POST_SETUP( "TestHsioPinModesHUT.una", PinModesPreSetup, PinModesPostSetup);
