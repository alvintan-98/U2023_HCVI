#include "unit_test/LtxEutMacros.h"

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
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("TestReloadLIB.utso", "TestReloadEUT.uno", PreSetup, PostSetup);
