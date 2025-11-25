#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("PD3DeviceSetupHUT.una", "PD");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "PD3DeviceSetupHUT.una", "PD3DeviceSetupHUTLIB.utso", PreSetupPattern );
