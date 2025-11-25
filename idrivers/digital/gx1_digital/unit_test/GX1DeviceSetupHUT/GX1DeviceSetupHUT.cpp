#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("GX1DeviceSetupHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "GX1DeviceSetupHUT.una", "GX1DeviceSetupHUTLIB.utso", PreSetupPattern );
