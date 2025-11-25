#include <unit_test/LtxHutMacros.h>

#define UNA_FILE  "GXDataSequencerHUT.una"
#define UTSO_FILE "GXDataSequencerLIB.utso"

bool PreSetupPattern()
{
    return CompilePatterns(UNA_FILE);
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( UNA_FILE, UTSO_FILE, PreSetupPattern);

