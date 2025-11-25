#include <Unison.h>
#include <stdio.h>
#include <string.h>
#include <RunTimeData.hxx>
#include <dlfcn.h>
#include <UTL_ModelInterface.h>
#include "unit_test/LtxEutMacros.h"
#include "UTL_BaseMid.h"
// #include "/user/tools/linux/Development/valgrind/v3.8.1/3.10.0/include/valgrind/callgrind.h"


bool compilePats()
{
    CompilePatterns("GXMultisiteProg32.una", "GX1");
    return true;
}

bool setupForTests()
{
    EVO_PatSetup::CheckAndBindPatterns(TRUE);
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("Setup1");
    if (setup != NULL) {
        setup->ClearPatterns(); // causes PatternTranslate to happen
        ((BaseSymbol *)setup)->ExecPrep();
        setup->RegisterPatSetup();
        int cid = ev_RunTime.GetLastSpecCxt();
        setup->LoadTiming();
        setup->EvaluatePatternExecs();
    }
    UTL_MidData::InstallTableIntoSharedMemory();
    extern void utl_install_dlmid();
    utl_install_dlmid();
//    CALLGRIND_START_INSTRUMENTATION;
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("DLOGPerf32Lib.utso", "GXMultisiteProg32.una", compilePats, setupForTests)
