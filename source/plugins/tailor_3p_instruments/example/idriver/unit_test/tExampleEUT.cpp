#include "unit_test/LtxEutMacros.h"

bool PreSetup()
{
  return true;
}

bool PostSetup()
{
  UnitTestSetupObjects setupObjects("my_lb"); // load adapter board
  SetUnitTestCheckAdvisory(true);
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("tExampleLib.utso", "tExampleEUT.uno", PreSetup, PostSetup);
