#include <unit_test/LtxSutMacros.h>
#include "utils.h"
#include "/vobs/src/include/object_load.hxx"
#include "EVO_GDT.hxx"
#include <boost/filesystem.hpp>
#include <iostream>
#include <fstream>
#include "TestProg.hxx"
#include "Device.hxx"

using namespace std;
namespace bfs = boost::filesystem;

void *dlOpenHandle = NULL;

namespace {
    const std::string loaddir("/vobs/release/share/unit_test/Programs");
    const std::string programdir("/Good/TestProgramA/Program/");
    const std::string programFile("TestProg.una");
    const std::string savedir("save");
    const std::string loadfile(loaddir + programdir + programFile);
    const std::string saveasfile(savedir + programdir + programFile);
}

TEST(SaveTest)
{
    cout << "loading " << loadfile << endl;

    // Resolve the GDTs or they won't save with the test program
    EVO_GDT::ResolveAllGDTs();

    system(("rm -rf " + savedir + programdir).c_str());
    system(("mkdir -p " + savedir + programdir).c_str());
    // justSave option will bypass error dialogs asking for permission to overwrite files
    std::string args = "-justSave -s " + saveasfile;
    // Invoke the save
    CHECK_EQUAL(0, ExecObjectProcessor(args.c_str()));
    // Check the saved files vs the originals
    compareProgram(loaddir + programdir, savedir + programdir);
}

TEST(DeletePin)
{
    // uno file content
    const char* pin0 = "    __Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; \n"
        "        __Connection[0] { __Instrument { \"DPIN96\" }; __SlotChannel[1] = Slot0.DP_0; }\n    }\n";
    const char* pin1 = "    __Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; \n"
        "        __Connection[0] { __Instrument { \"DPIN96\" }; __SlotChannel[1] = Slot0.DP_1; }\n    }\n";
    const char* pin2 = "    __Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; \n"
        "        __Connection[0] { __Instrument { \"DPIN96\" }; __SlotChannel[1] = Slot0.DP_2; }\n    }\n";

    // create a file to load
    const char* filename = "Loadboard.uno";
    const char* lbdname  = "Loadboard_1";
    ofstream fstrm(filename, ios_base::trunc);
    fstrm << "Unison:SyntaxRevision1909.15;\n"
          << "__AdapterBoard " << lbdname << " {\n" << pin0 << pin1 << pin2 << "}\n";
    fstrm.close();

    // load the created file
    ObjectProcess::StandAloneLoading(filename);
    auto loadboard = static_cast<Loadboard *>(TR_FindSymbol(lbdname, EV_LOADBOARD));
    CHECK(loadboard);

    // delete a pin
    CHECK_EQUAL(loadboard->NumOfPins(), 3);
    CHECK(loadboard->GetPin(1) != nullptr);
    loadboard->DelPin(1);
    CHECK_EQUAL(loadboard->NumOfPins(), 3);
    CHECK(loadboard->GetPin(1) == nullptr);

    // save the change
    string savefile = savedir + "/Loadboard.uno";
    if (bfs::exists(savefile))
        bfs::remove(savefile);
    ObjectProcess::StandAloneSaving(savefile.c_str(), loadboard, true);
 
    // create an expected file
    const char *expected = "LoadboardExpected.uno";
    ofstream estrm(expected, ios_base::trunc);
    estrm << "Unison:SyntaxRevision1909.15;\n"
          << "__AdapterBoard " << lbdname << " {\n" << pin0 << pin2 << "}\n";
    estrm.close();

    // compare files
    CHECK_EQUAL(DiffFile(expected, savefile), "");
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

    // force compile the patterns
    CompilePatterns(loadfile.c_str(), "GX", NULL, true);

    const char* sourceFile = "./libGoodProgramSource.un.so";

    bool dlstat = true;

    if (access(sourceFile, F_OK) == 0) {
        dlOpenHandle = dlopen(sourceFile, RTLD_NOW);
        if (dlOpenHandle == NULL) {
            cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
                << dlerror() << endl;
            dlstat = false;
        }
    }
    else
    {
        cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
        dlstat = false;
    }

    return dlstat;
}

//LOAD_OBJECTS_RUN_ALL(loadfile.c_str());
LOAD_OBJECTS_RUN_ALL_WITH_PRE_LOAD(loadfile.c_str(), preLoadFunc);
