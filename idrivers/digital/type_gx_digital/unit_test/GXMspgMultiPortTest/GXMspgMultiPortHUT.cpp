#include <unit_test/LtxHutMacros.h>

#define UNA_FILE  "GXMspgMultiPortHUT.una"
#define UTSO_FILE "GXMspgMultiPortLIB.utso"

bool PreSetupPattern()
{
    return CompilePatterns(UNA_FILE, "GX", 0, true);
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(UNA_FILE, UTSO_FILE, PreSetupPattern);
