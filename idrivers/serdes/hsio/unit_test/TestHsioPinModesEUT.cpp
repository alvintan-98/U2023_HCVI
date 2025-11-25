//-----------------------------------------------------------------------------
// TestHsioPinModesEUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriver.h"

bool isEUT;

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
  isEUT = true;
  return true;
}

// LOAD_OBJECT_RUN_UTSO ("TestHsioPinModesLIB.utso", "TestHsioPinModesEUT.uno");
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("TestHsioPinModesLIB.utso", "TestHsioPinModesEUT.uno", PinModesPreSetup, PinModesPostSetup);
