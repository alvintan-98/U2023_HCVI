#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("ExprMultiSiteHUT.una", "D96");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP("ExprMultiSiteHUT.una", PreSetupPattern)
