//-----------------------------------------------------------------------------
// GXPatternSystemEUT.cpp
//-----------------------------------------------------------------------------
#include "unit_test/LtxHutMacros.h"
#include <dlfcn.h>

#define  UNIT_TEST
#include "UnisonDriver.h"
#include "vector"

bool PreSetupPattern()
{
    bool status = CompilePatterns("GXPatternSystemHwmsHUT.una");
    return status;
}

bool SetupForTests()
{    return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_AND_POST_SETUP("GXPatternSystemHwmsHUT.una", "GXPatternSystemHwmsHUTLIB.utso", PreSetupPattern, SetupForTests);
