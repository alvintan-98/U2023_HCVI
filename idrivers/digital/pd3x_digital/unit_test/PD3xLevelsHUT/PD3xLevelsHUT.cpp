#include "unit_test/LtxHutMacros.h"

bool PreSetupPattern()
{
  return CompilePatterns("PD3xLevelsHUT.una", "PD");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("./PD3xLevelsHUT.una", "./PD3xLevelsHUTLIB.utso", PreSetupPattern)
