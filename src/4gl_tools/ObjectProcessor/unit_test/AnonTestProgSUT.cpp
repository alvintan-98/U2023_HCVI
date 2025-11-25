#include <unit_test/LtxSutMacros.h>
#include "/vobs/src/include/object_load.hxx"
#include "utils.h"
#include "TestProg.hxx"

namespace {
    const std::string loaddir("/vobs/release/share/unit_test/Programs");
    const std::string programdir("/Good/AnonTestProg/");
    const std::string programFile("TestProg.una");
    const std::string savedir("save");
    const std::string loadfile(loaddir + programdir + programFile);
    const std::string saveasfile(savedir + programdir + programFile);
}
TEST(SaveTest)
{
    cout << "loading " << loadfile << endl;
    system(("rm -rf " + savedir + programdir).c_str());
    system(("mkdir -p " + savedir + programdir).c_str());
    // justSave option will bypass error dialogs asking for permission to overwrite files
    std::string args = "-justSave -s " + saveasfile;
    // Invoke the save
    CHECK_EQUAL(0, ExecObjectProcessor(args.c_str()));
    // Check the saved files vs the originals
    compareProgram(loaddir + programdir, savedir + programdir);
}

bool preLoadFunc()
{
    std::cout << "Loading: " << loadfile << "\n";
    // Bypass destruction of the symbol table since it currently crashes.
    // This can be removed once SPR179896 is completed
    setenv("UT_BYPASS_DESTROY", "1", 1);

    // This is a global that modifies some error checking during program load
    extern int ev_i_am_object_mgr;
    ev_i_am_object_mgr = 1;
    // Clear out the default search paths
    EV_CURTP->resetSearchPaths();
    return true;
}

//LOAD_OBJECTS_RUN_ALL(loadfile.c_str());
LOAD_OBJECTS_RUN_ALL_WITH_PRE_LOAD(loadfile.c_str(), preLoadFunc);