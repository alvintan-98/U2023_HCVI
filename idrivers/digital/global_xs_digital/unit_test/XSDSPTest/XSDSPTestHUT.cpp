#include <unit_test/LtxHutMacros.h>


#define UNA_FILE "XSDSPTestHUT.una"

bool PreSetupPattern()
{
  return CompilePatterns(UNA_FILE, "XS");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(UNA_FILE, "XSDSPTestLIB.utso", PreSetupPattern);
