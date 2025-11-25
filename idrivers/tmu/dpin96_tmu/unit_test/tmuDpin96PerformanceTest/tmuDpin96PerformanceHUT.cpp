#include <unit_test/LtxHutMacros.h>


#define UNA_FILE "tmuDpin96Performance.una"
#define UTSO_FILE "tmuDpin96PerformanceLIB.utso"

bool PreSetupPattern()
{
  return CompilePatterns(UNA_FILE);
}
LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(UNA_FILE, UTSO_FILE, PreSetupPattern);

