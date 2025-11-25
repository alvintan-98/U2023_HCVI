#include <unit_test/LtxSutMacros.h>
#include "utils.h"
#include "/vobs/src/include/object_load.hxx"
#include "EVO_GDT.hxx"
#include <boost/filesystem.hpp>
#include <iostream>
#include <fstream>
#include "TestProg.hxx"
#include "Device.hxx"
#include "cosmlib/file/FileUtil.h"
#include <sstream>


using namespace std;
namespace bfs = boost::filesystem;

void *dlOpenHandle = NULL;

extern bool LtxNoLogEventInUnitTest;

namespace {
    const std::string loaddir("/vobs/release/share/unit_test/Programs");
    const std::string testproguno("/ObjectsOnly/TestProgWriterTestDlogs.uno");
    const std::string programdir("/Good/TestProgramA/Program/");
    const std::string programFile("TestProg.una");
    const std::string loadfile(loaddir + programdir + programFile);
    const std::string testProgFile(loaddir + testproguno);
}

TEST(overlayTestProg)
{
    // magic required to turn off log_event errors during overlay b/c
    // it likely can't write to user_data directory
    LtxNoLogEventInUnitTest = true;

    cout << "loading " << loadfile << endl;
    // Resolve the GDTs or they won't save with the test program
    EVO_GDT::ResolveAllGDTs();

    string activeLimits("Limits_2"); 
    string activeLoadboard("AdapterBoard_1");
    auto& dli = EV_CURTP->GetUTLDlogImmediate();
    auto& dlb = EV_CURTP->GetUTLDlogBuffered();
    set<int> utlImm;
    set<int> utlBuff;

    CHECK_EQUAL(activeLimits.c_str(), EV_CURTP->GetActiveLimitTable()->GetName());
    CHECK_EQUAL(activeLoadboard.c_str(), EV_CURTP->GetActiveLoadboard()->GetName());
    CHECK_EQUAL(true, EVO_TestProgData::GetTestProgData()->GetFastBinning());
    set<int> expImmPre({0,3});
    set<int> expBuffPre({});

    for (int i(0); i <= dli.LargestDefined(); ++i)
    {
        if (dli[i].dref())
            utlImm.insert(i);
    }
    for (int i(0); i <= dlb.LargestDefined(); ++i)
    {
        if (dlb[i].dref())
            utlBuff.insert(i);
    }
    CHECK_EQUAL(expImmPre.size(), utlImm.size());
    auto ii1 = expImmPre.begin();
    auto ii2 = utlImm.begin();
    for ( ; ii1 != expImmPre.end() && ii2 != utlImm.end(); )
    {
        CHECK_EQUAL(*ii1, *ii2);
        ++ii1;
        ++ii2;
    }
    CHECK_EQUAL(expBuffPre.size(), utlBuff.size());
    auto ib1 = expBuffPre.begin();
    auto ib2 = utlBuff.begin();
    for ( ; ib1 != expBuffPre.end() && ib2 != utlBuff.end(); )
    {
        CHECK_EQUAL(*ib1, *ib2);
        ++ib1;
        ++ib2;
    }

    // simulate the user having a __DatalogSetup.uno in their user_data dir that triggers the 
    // -overlayTestProg option
    std::string args = "-o " + testProgFile + " -ignoreDupeError -overlayTestProg";
    // turn on Advisory so we see any AdapterBoard (initial purpose of UT - or other) Advisory
    SetUnitTestCheckAdvisory(true);
    // Invoke
    CHECK_EQUAL(0, ExecObjectProcessor(args.c_str()));

    CHECK_EQUAL(activeLimits.c_str(), EV_CURTP->GetActiveLimitTable()->GetName());
    CHECK_EQUAL(activeLoadboard.c_str(), EV_CURTP->GetActiveLoadboard()->GetName());
    CHECK_EQUAL(true, EVO_TestProgData::GetTestProgData()->GetFastBinning());
    // utlrt will actually clear out the old dlogs and thus only have the newly loaded ones...
    // however, we are testing the ObjProcessor code here, which doesn't clear out the dlogs
    // so it will have old and new
    set<int> expImmPost({0,1,3});
    set<int> expBuffPost({0});
    dli = EV_CURTP->GetUTLDlogImmediate();
    dlb = EV_CURTP->GetUTLDlogBuffered();
    utlImm.clear();
    utlBuff.clear();
    for (int i(0); i <= dli.LargestDefined(); ++i)
    {
        if (dli[i].dref())
            utlImm.insert(i);
    }
    for (int i(0); i <= dlb.LargestDefined(); ++i)
    {
        if (dlb[i].dref())
            utlBuff.insert(i);
    }
    CHECK_EQUAL(expImmPost.size(), utlImm.size());
    ii1 = expImmPost.begin();
    ii2 = utlImm.begin();
    for ( ; ii1 != expImmPost.end() && ii2 != utlImm.end(); )
    {
        CHECK_EQUAL(*ii1, *ii2);
        ++ii1;
        ++ii2;
    }
    CHECK_EQUAL(expBuffPost.size(), utlBuff.size());
    ib1 = expBuffPost.begin();
    ib2 = utlBuff.begin();
    for ( ; ib1 != expBuffPost.end() && ib2 != utlBuff.end(); )
    {
        CHECK_EQUAL(*ib1, *ib2);
        ++ib1;
        ++ib2;
    }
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

LOAD_OBJECTS_RUN_ALL_WITH_PRE_LOAD(loadfile.c_str(), preLoadFunc);
