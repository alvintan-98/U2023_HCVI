#include <unit_test/LtxSutMacros.h>

namespace {
    const std::string loaddir("/vobs/release/share/unit_test/Programs");
    const std::string programdir("/Bad/MangledSyntax/");
    const std::string programFile("MangledSyntax.una");
    const std::string loadfile(loaddir + programdir + programFile);
}

bool preLoadFunc()
{
    // Bypass destruction of the symbol table since it currently crashes.
    // This can be removed once SPR179896 is completed
    setenv("UT_BYPASS_DESTROY", "1", 1);

    // This is a global that modifies some error checking during program load
    extern int ev_i_am_object_mgr;
    ev_i_am_object_mgr = 1;

    // force compile the patterns
    CompilePatterns(loadfile.c_str(), "GX", NULL, true);

    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_LOAD(loadfile.c_str(), preLoadFunc);
