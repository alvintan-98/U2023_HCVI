//-----------------------------------------------------------------------------
// PDPatternSystemEUT.cpp
//-----------------------------------------------------------------------------
#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include <UTL_MidData.h>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>

#define  UNIT_TEST
#include "PD_PatternLV.h"

bool PreSetupPattern()
{
    bool status = CompilePatterns("PDPatternSystemHwmsEUT.una");
    return status;
}

bool SetupForTests()
{
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("PDPatternSystemHwmsEUTLIB.utso", "PDPatternSystemHwmsEUT.una", PreSetupPattern, SetupForTests);




