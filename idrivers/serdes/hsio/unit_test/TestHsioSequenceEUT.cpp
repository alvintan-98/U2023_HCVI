//-----------------------------------------------------------------------------
// TestHsioSequenceEUT.cpp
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
}

bool PostSetup (void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
  return true;
}

// LOAD_OBJECT_RUN_UTSO ("TestHsioSequenceLIB.utso", "TestHsioSequenceEUT.uno");
LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("TestHsioSequenceLIB.utso", "TestHsioSequenceEUT.uno", PreSetup, PostSetup);
