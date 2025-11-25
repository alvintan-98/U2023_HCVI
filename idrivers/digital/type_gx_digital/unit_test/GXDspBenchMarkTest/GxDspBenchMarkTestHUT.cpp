#include <unit_test/LtxHutMacros.h>


#define UNA_FILE "GxDspBenchMarkTestHUT.una"

bool PreSetupPattern()
{
  return CompilePatterns(UNA_FILE, "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(UNA_FILE, "GxDspBenchMarkTestLIB.utso", PreSetupPattern);
