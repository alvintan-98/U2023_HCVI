#include <unit_test/LtxSutMacros.h>

namespace {
    const std::string loaddir("/vobs/release/share/unit_test/Programs");
    const std::string programdir("/ObjectsOnly/Errors/");
    const std::string programFile("BadObjects.una");
    const std::string loadfile(loaddir + programdir + programFile);
}
TEST(ObjectsOnlyTest)
{
    // Bypass destruction of the symbol table since it currently crashes.
    // This can be removed once SPR179896 is completed
    setenv("UT_BYPASS_DESTROY", "1", 1);
    // This is a global that modifies some error checking during program load
    extern int ev_i_am_object_mgr;
    ev_i_am_object_mgr = 1;
    // Load this manually rather than using the macro because the test will fail when the
    // load fails, which in this case is the expected behavior.
    UTLoadEvoFile(loadfile.c_str());
}
SIMPLE_RUN_ALL();