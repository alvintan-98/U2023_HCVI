//-----------------------------------------------------------------------------
// GXPatternSystemEUT.cpp
//-----------------------------------------------------------------------------
#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include <UTL_MidData.h>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>

#define  UNIT_TEST
#include "GX_PatternLV.h"

bool PreSetupPattern()
{
    // load system enums for TM_RESULT
    char filename[512];
    snprintf(filename, 512, "%s/unison/ltx/methods/%s/libLTXCSystemEnums.un.so", getenv("CUSTOMER_DIR"), evx_arch_name());
    void *fptr = dlopen(filename, RTLD_NOW);
    if (!fptr) {
        std::cout << "FAILED: dlopen(" << filename << ", RTLD_NOW): " << dlerror() << std::endl;
       return false;
    }

    if (!UTL_MidData::InstallTableIntoSharedMemory()) {
        std::cout << "FAILED: UTL_MidData::InstallTableIntoSharedMemory()" << std::endl;
        return false;
    }

    bool status = CompilePatterns("GXPatternSystemHwmsEUT.una");
    return status;
}

bool SetupForTests()
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    // Enable the OPC loading for the Opcode update test under simulator
    GX_PatternLV::SetDiagSetupFlags(GX_PatternLV::GX_DIAG_FLAG_LOAD_OPC);
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("GXPatternSystemHwmsEUTLIB.utso", "GXPatternSystemHwmsEUT.una", PreSetupPattern, SetupForTests);


