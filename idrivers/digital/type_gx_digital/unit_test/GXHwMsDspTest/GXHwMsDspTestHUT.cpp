#include <unit_test/LtxHutMacros.h>


#define UNA_FILE "GXHwMsDspTestHUT.una"
#define UTSO_FILE "GXHwMsDspTestLIB.utso"

bool PreSetupPattern()
{
  return CompilePatterns(UNA_FILE, "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(UNA_FILE, UTSO_FILE, PreSetupPattern);
