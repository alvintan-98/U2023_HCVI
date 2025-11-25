#include "Levels.hxx"
#include <unit_test/LtxSutMacros.h>
#include "utils.h"
#include "/vobs/src/include/object_load.hxx"
#include "EVO_GDT.hxx"
#include <boost/filesystem.hpp>
#include <iostream>
#include "TestProg.hxx"

extern bool LtxNoLogEventInUnitTest;

namespace {
    const std::string loaddir("/vobs/release/share/unit_test/Programs");
    const std::string programdir("/Bad/OnlyHeaderProgram/");
    const std::string programFile("OnlyHeader.una");
    const std::string savedir("save");
    const std::string loadfile(loaddir + programdir + programFile);
    const std::string saveasfile(savedir + programdir + programFile);
}

TEST(SaveTest)
{
    cout << "loading " << loadfile << endl;

    // Resolve the GDTs or they won't save with the test program
    EVO_GDT::ResolveAllGDTs();

    LtxNoLogEventInUnitTest = true;

    // Make load happen so default bin gets added
    std::string args = "-o " + loaddir + programdir + programFile;
    CHECK_EQUAL(0, ExecObjectProcessor(args.c_str()));
    system(("rm -rf " + savedir + programdir + programFile).c_str());
    system(("mkdir -p " + savedir + programdir).c_str());
    // justSave option will bypass error dialogs asking for permission to overwrite files
    args = "-s " + saveasfile + " -unison -eng";
    // Invoke the save
    
    Levels *level = new(BASE_SHMINFO) Levels("NewLevel");
    level->Status_Reserved();

    CHECK_EQUAL(0, ExecObjectProcessor(args.c_str()));
    // Check the saved files vs the originals
    CHECK_EQUAL(DiffFile("../" + programFile, savedir + programdir + programFile), "");
}

bool preLoadFunc()
{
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

LOAD_OBJECTS_RUN_ALL_WITH_PRE_LOAD(loadfile.c_str(), preLoadFunc);
