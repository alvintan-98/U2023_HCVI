//-----------------------------------------------------------------------------
// TestHsioLevelEUT.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriver.h"

bool isEUT;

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
  isEUT = true;
  return true;
}

// LOAD_OBJECT_RUN_UTSO ("TestHsioSequenceLIB.utso", "TestHsiolevelEUT.uno");
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("TestHsioLevelLIB.utso", "TestHsioLevelEUT.uno", PreSetup, PostSetup);
