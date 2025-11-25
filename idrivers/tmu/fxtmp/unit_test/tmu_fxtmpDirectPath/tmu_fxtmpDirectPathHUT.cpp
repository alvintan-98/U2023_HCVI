#include <unit_test/LtxHutMacros.h>


#define UNA_FILE "tmu_fxtmpDirectPathHUT.una"
#define UTSO_FILE "tmu_fxtmpDirectPathLIB.utso"

bool PreSetupPattern()
{
  return CompilePatterns(UNA_FILE, "XS");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(UNA_FILE, UTSO_FILE, PreSetupPattern);
