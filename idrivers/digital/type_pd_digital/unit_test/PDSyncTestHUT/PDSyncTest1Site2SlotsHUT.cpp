#include <unit_test/LtxHutMacros.h>

bool PreSetup()
{
  return CompilePatterns("PDSyncTest1Site2SlotsHUT.una", "PD");
}

bool PostSetup(void)
{
    SetUnitTestCheckAdvisory(true); // turn on advisory error messages   
    return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_AND_POST_SETUP( "PDSyncTest1Site2SlotsHUT.una", "PDSyncTest1Site2SlotsLIB.utso", PreSetup, PostSetup);
