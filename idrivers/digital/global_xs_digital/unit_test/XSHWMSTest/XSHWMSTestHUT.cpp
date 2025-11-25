#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("XSHWMSTestHUT.una");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "XSHWMSTestHUT.una", PreSetupPattern);
