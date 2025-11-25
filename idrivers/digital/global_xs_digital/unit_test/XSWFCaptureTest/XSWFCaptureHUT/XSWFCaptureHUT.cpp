#include <unit_test/LtxHutMacros.h>

const char *unaFile ("XSWFCaptureHUT.una");
const char *utsoName("XSWFCaptureLIB.utso");

bool PreSetup()
{
    bool status = CompilePatterns(unaFile);
    return status;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(unaFile, utsoName, PreSetup);
