#include <sstream>
#include <unistd.h>
#include <unit_test/LtxSutMacros.h>
#include <NewFlow.hxx>
#include <UTL_MidData.h>
#include <dlfcn.h>
#include "etic/EVe_Sites.hxx"

using namespace std;

// redirect cout to a stringstream
struct RedirectContext
{
    RedirectContext()  { save = cout.rdbuf(strm.rdbuf()); }
    ~RedirectContext() { cout.rdbuf(save); } // restore cout

    vector<string> getOutput()
    {
        vector<string> lines;
        string         line;
        while (getline(strm, line))
            lines.push_back(line);

        return lines;
    }

    stringstream strm;
    streambuf    *save;
};

// The initial subflow has 3 syncpoints at TestGroup_10, TestGroup_14, and TestGroup 16.
// SITE_1, SITE_3, and SITE_4 get to the GoodDUT and SITE_2 goes to the BadDUT in TestGroup_12.
// The table below shows input sites and output port sites of the each flow node.
//
// TestGroup_1 :       input=(S1,S2,S3,S4) port0=(S1,S2)       -> TestGroup_10
//                                         port1=(S3,S4)       -> TestGroup_10
// TestGroup_10: sync: input=(S1,S2,S3,S4) port0=(S1,S2,S3,S4) -> TestGroup_11
// TestGroup_11:       input=(S1,S2,S3,S4) port0=(S1,S2)       -> TestGroup_12
//                                         port1=(S3)          -> TestGroup_13
//                                         port2=(S4)          -> TestGroup_14
// TestGroup_12:       input=(S1,S2)       port0=(S1)          -> TestGroup_16
//                                         port1=(S2)          -> BadDUT(bin)
// TestGroup_13:       input=(S3)          port0=(S3)          -> TestGroup_14
// TestGroup_14: sync: input=(S3,S4)       port0=(S3)          -> TestGroup_15
//                                         port1=(S4)          -> TestGroup_16
// TestGroup_15:       input=(S3)          port0=(S3)          -> TestGroup_16
// TestGroup_16: sync: input=(S1,S3,S4)    port0=(S1,S3,S4)    -> GoodDUT(bin)

vector<string> expected1 = {
  "TestGroup_1: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_2,SITE_3,SITE_4 SuspendedSites = NO_SITES",
  "TestGroup_10: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_2,SITE_3,SITE_4 SuspendedSites = NO_SITES",
  "TestGroup_11: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_2,SITE_3,SITE_4 SuspendedSites = NO_SITES",
  "TestGroup_12: EnabledSites = SITE_1,SITE_2 ActiveSites = SITE_1,SITE_2 SuspendedSites = SITE_3,SITE_4",
  "TestGroup_13: EnabledSites = SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_1,SITE_2,SITE_4",
  "TestGroup_14: EnabledSites = SITE_3,SITE_4 ActiveSites = SITE_3,SITE_4 SuspendedSites = SITE_1,SITE_2",
  "TestGroup_15: EnabledSites = SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_1,SITE_2,SITE_4",
  "TestGroup_16: EnabledSites = SITE_1,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_3,SITE_4 SuspendedSites = SITE_2"
};

// The subflow has 3 syncpoints at TestGroup_10, TestGroup_14, and TestGroup 16
// and has 2 suspend states Suspend11 in TestGroup_11 and Suspend14 in TestGroup_14.
// SITE_1, SITE_3, and SITE_4 get to the GoodDUT and SITE_2 goes to the BadDUT in TestGroup_12.
//
// TestGroup_1 :       input=(S1,S2,S3,S4) port0=(S1,S2)       -> TestGroup_10
//                                         port1=(S3,S4)       -> TestGroup_10
// TestGroup_10: sync: input=(S1,S2,S3,S4) port0=(S1,S2,S3,S4) -> TestGroup_11
// TestGroup_11:       input=(S1,S2,S3,S4) port0=(S1,S2)       -> TestGroup_12
//                                         port1=(S3)          -> TestGroup_13
//                                         port2=(S4)          -> TestGroup_14
//   Suspend 11: suspend (S4)
//   Suspend 11: suspend (S3)
// TestGroup_12:       input=(S1,S2)       port0=(S1)          -> TestGroup_16
//                                         port1=(S2)          -> BadDUT(bin)
//   Suspend 11: suspend (S1,S2)
// TestGroup_13:       input=(S3)          port0=(S3)          -> TestGroup_14
// TestGroup_14: sync: input=(S3,S4)       port0=(S3)          -> TestGroup_15
//                                         port1=(S4)          -> TestGroup_16
//   Suspend 14: suspend (S4)
// TestGroup_15:       input=(S3)          port0=(S3)          -> TestGroup_16
// TestGroup_16: sync: input=(S1,S3,S4)    port0=(S1,S3,S4)    -> GoodDUT(bin)
//
// The suspend state should be executed for the suspending sites. For example, TestGroup_11 has 3 ports to 3 test groups.
//   port0 -> TestGroup_12 (input=S1,S2) : To execute TestGroup_12, Suspend11 should be executed to suspend (S3,S4)
//   port1 -> TestGroup_13 (input=S3)    : To execute TestGroup_13, Suspend11 should be executed to suspend (S1,S2,S4)
//   port2 -> TestGroup_14 (input=S3,S4) : To execute TestGroup_14, Suspend11 should be executed to suspend (S1,S2)

vector<string> expected2 = {
  "TestGroup_1: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_2,SITE_3,SITE_4 SuspendedSites = NO_SITES",
  "TestGroup_10: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_2,SITE_3,SITE_4 SuspendedSites = NO_SITES",

  // TestGroup_11
  "TestGroup_11: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_2,SITE_3,SITE_4 SuspendedSites = NO_SITES",

  // Suspend 11 is executed to suspend SITE_4 by making it an active site. There's no suspended site yet.
  "Suspend 11: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_4 SuspendedSites = NO_SITES",

  // Suspend 11 is executed to suspend SITE_3. It shows SITE_4 is suspended by the previous Suspend 11.
  "Suspend 11: EnabledSites = SITE_1,SITE_2,SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_4",

  // At this point SITE_3 & SITE_4 are suspended
  "TestGroup_12: EnabledSites = SITE_1,SITE_2 ActiveSites = SITE_1,SITE_2 SuspendedSites = SITE_3,SITE_4",

  // To execute TestGroup_13, SITE_1, SITE_2, and SITE_4 need to be suspended.
  // Since SITE_4 is already suspended, Suspend 11 is executed to suspend SITE_1 & SITE_2
  // and it requires to temporarily change the enabled sites to SITE_1 & SITE_2.
  "Suspend 11: EnabledSites = SITE_1,SITE_2 ActiveSites = SITE_1,SITE_2 SuspendedSites = SITE_4",
  "TestGroup_13: EnabledSites = SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_1,SITE_2,SITE_4",

  // To execute TestGroup_14, SITE_1 & SITE_2 need to be suspended and
  // there's mo more sites to suppend since they are already suspended.
  "TestGroup_14: EnabledSites = SITE_3,SITE_4 ActiveSites = SITE_3,SITE_4 SuspendedSites = SITE_1,SITE_2",

  // Suspend 14 is executed to supend SITE_4
  "Suspend 14: EnabledSites = SITE_3,SITE_4 ActiveSites = SITE_4 SuspendedSites = SITE_1,SITE_2",
  "TestGroup_15: EnabledSites = SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_1,SITE_2,SITE_4",
  "TestGroup_16: EnabledSites = SITE_1,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_3,SITE_4 SuspendedSites = SITE_2"
};

// The subflow has 1 syncpoint at TestGroup_10 and has 2 suspend states
// Suspend11 in TestGroup_11 and Suspend14 in TestGroup_14.
// SITE_1, SITE_3, and SITE_4 get to the GoodDUT and SITE_2 goes to the BadDUT in TestGroup_12.
//
// TestGroup_1 :       input=(S1,S2,S3,S4) port0=(S1,S2)       -> TestGroup_10
//                                         port1=(S3,S4)       -> TestGroup_10
// TestGroup_10: sync: input=(S1,S2,S3,S4) port0=(S1,S2,S3,S4) -> TestGroup_11
// TestGroup_11:       input=(S1,S2,S3,S4) port0=(S1,S2)       -> TestGroup_12
//                                         port1=(S3)          -> TestGroup_13
//                                         port2=(S4)          -> TestGroup_14
//   Suspend 11: suspend (S4)
//   Suspend 11: suspend (S3)
// TestGroup_12:       input=(S1,S2)       port0=(S1)          -> TestGroup_16
//                                         port1=(S2)          -> BadDUT(bin)
// TestGroup_16:       input=(S1)          port0=(S1)          -> GoodDUT(bin)
//   Suspend 11: suspend (S1,S2)
// TestGroup_13:       input=(S3)          port0=(S3)          -> TestGroup_14
// TestGroup_14:       input=(S3)          port0=(S3)          -> TestGroup_15
// TestGroup_15:       input=(S3)          port0=(S3)          -> TestGroup_16
// TestGroup_16:       input=(S3)          port0=(S3)          -> GoodDUT(bin)
//   Suspend 11: suspend (S3)
// TestGroup_14:       input=(S4)          port0=(S4)          -> TestGroup_16
// TestGroup_16:       input=(S4)          port0=(S4)          -> GoodDUT(bin)
//
// The suspend state should be executed for the suspending sites. For example, TestGroup_11 has 3 ports to 3 test groups.
// TestGroup_14 is executed twice with different sites because there's no sync point.
//   TestGroup_11 port0 -> TestGroup_12 (input=S1,S2) : To execute TestGroup_12, Suspend11 should be executed to suspend (S3,S4)
//   TestGroup_11 port1 -> TestGroup_13 (input=S3)    : To execute TestGroup_13, Suspend11 should be executed to suspend (S1,S2,S4)
//   TestGroup_11 port2 -> TestGroup_14 (input=S4)    : To execute TestGroup_14, Suspend11 should be executed to suspend (S1,S2,S3)
//   TestGroup_13 port0 -> TestGroup_14 (input=S3)    : To execute TestGroup_14, Suspend11 should be executed to suspend (S1,S2,S4)

vector<string> expected3 = {
  "TestGroup_1: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_2,SITE_3,SITE_4 SuspendedSites = NO_SITES",
  "TestGroup_10: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_2,SITE_3,SITE_4 SuspendedSites = NO_SITES",

  // TestGroup_11
  "TestGroup_11: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_1,SITE_2,SITE_3,SITE_4 SuspendedSites = NO_SITES",

  // Suspend 11 is executed to suspend SITE_4 by making it an active site. There's no suspended site yet.
  "Suspend 11: EnabledSites = SITE_1,SITE_2,SITE_3,SITE_4 ActiveSites = SITE_4 SuspendedSites = NO_SITES",

  // Suspend 11 is executed to suspend SITE_3. It shows SITE_4 is suspended by the previous Suspend 11.
  "Suspend 11: EnabledSites = SITE_1,SITE_2,SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_4",

  // At this point SITE_3 & SITE_4 are suspended
  "TestGroup_12: EnabledSites = SITE_1,SITE_2 ActiveSites = SITE_1,SITE_2 SuspendedSites = SITE_3,SITE_4",

  // SITE_1 continues to TestGroup_16 since the sync point is removed.
  "TestGroup_16: EnabledSites = SITE_1 ActiveSites = SITE_1 SuspendedSites = SITE_2,SITE_3,SITE_4",

  // To execute TestGroup_13, SITE_1, SITE_2, and SITE_4 need to be suspended.
  // Since SITE_4 is already suspended, Suspend 11 is executed to suspend SITE_1 & SITE_2
  // and it requires to temporarily change the enabled sites to SITE_1 & SITE_2.
  "Suspend 11: EnabledSites = SITE_1,SITE_2 ActiveSites = SITE_1,SITE_2 SuspendedSites = SITE_4",
  "TestGroup_13: EnabledSites = SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_1,SITE_2,SITE_4",

  // SITE_3 continues to TestGroup_16 since there's no sync points.
  "TestGroup_14: EnabledSites = SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_1,SITE_2,SITE_4",
  "TestGroup_15: EnabledSites = SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_1,SITE_2,SITE_4",
  "TestGroup_16: EnabledSites = SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_1,SITE_2,SITE_4",

  // To execute TestGroup_14, SITE_1, SITE_2, and SITE_3 need to be suspended.
  // Since SITE_1 & SITE_2 are already suspended, Suspend 11 is executed to suspend SITE_3
  // and it requires to temporarily change the enabled sites to SITE_3.
  "Suspend 11: EnabledSites = SITE_3 ActiveSites = SITE_3 SuspendedSites = SITE_1,SITE_2",
  "TestGroup_14: EnabledSites = SITE_4 ActiveSites = SITE_4 SuspendedSites = SITE_1,SITE_2,SITE_3",

  // SITE_4 continues to TestGroup_16
  "TestGroup_16: EnabledSites = SITE_4 ActiveSites = SITE_4 SuspendedSites = SITE_1,SITE_2,SITE_3"
};

//-----------------------------------------------------------------------------
TEST(SyncPointAndSuspendStateAndUnisonSites)
{
    EVO_SharedSubFlow *sharedSubFlow = (EVO_SharedSubFlow *)TR_FindSymbol("StartFlow", EV_SHARED_SUBFLOW);
    CHECK(sharedSubFlow);
    EVO_SubFlow *subflow = sharedSubFlow->GetSubFlow(0);
    CHECK(subflow);

    // to clear SuspendedSites
    set_loaded_sites();

    // execute as loaded
    {
        RedirectContext redirect; // redirect cout to string stream
        subflow->Execute();

        // compare execution output to the expected
        vector<string> lines = redirect.getOutput();
        CHECK_EQUAL(expected1.size(), lines.size());
        int num = min(expected1.size(), lines.size());
        for (int idx = 0; idx < num; ++idx)
            CHECK_EQUAL(expected1[idx], lines[idx]);
    }

    // find objects to change
    EVO_SharedFlowNode *sharedNode11 = (EVO_SharedFlowNode *)TR_FindSymbol("TestGroup_11");
    CHECK(sharedNode11);
    EVO_FlowNode *flownode11 = sharedNode11->GetFlowNode(0); CHECK(flownode11);
    BaseSymbol   *suspend11  = TR_FindSymbol("SuspendState11"); CHECK(suspend11);

    EVO_SharedFlowNode *sharedNode14 = (EVO_SharedFlowNode *)TR_FindSymbol("TestGroup_14");
    CHECK(sharedNode14);
    EVO_FlowNode *flownode14 = sharedNode14->GetFlowNode(0); CHECK(flownode14);
    BaseSymbol   *suspend14  = TR_FindSymbol("SuspendState14"); CHECK(suspend14);

    EVO_SharedFlowNode *sharedNode16 = (EVO_SharedFlowNode *)TR_FindSymbol("TestGroup_16");
    CHECK(sharedNode16);
    EVO_FlowNode *flownode16 = sharedNode16->GetFlowNode(0); CHECK(flownode16);

    {
        // set suspend objects
        flownode11->PutSuspendObj(suspend11);
        flownode14->PutSuspendObj(suspend14);

        RedirectContext redirect; // redirect cout to string stream
        subflow->Execute();

        // compare execution output to the expected
        vector<string> lines = redirect.getOutput();
        CHECK_EQUAL(expected2.size(), lines.size());
        int num = min(expected2.size(), lines.size());
        for (int idx = 0; idx < num; ++idx)
            CHECK_EQUAL(expected2[idx], lines[idx]);
    }

    {
        // clear sync points
        flownode14->SetSyncPoint(false);
        flownode16->SetSyncPoint(false);

        RedirectContext redirect; // redirect cout to string stream
        subflow->Execute();

        // compare execution output to the expected
        vector<string> lines = redirect.getOutput();
        CHECK_EQUAL(expected3.size(), lines.size());
        int num = min(expected3.size(), lines.size());
        for (int idx = 0; idx < num; ++idx)
            CHECK_EQUAL(expected3[idx], lines[idx]);
    }
}

//-----------------------------------------------------------------------------
TEST(RTVCategoryError)
{
    EVO_SharedSubFlow *shared = (EVO_SharedSubFlow *)TR_FindSymbol("OnStart_S", EV_SHARED_SUBFLOW);
    CHECK(shared);
    EVO_SubFlow *subflow = shared->GetSubFlow(0);
    CHECK(subflow);

    // enable extended validation
    EV_CURTP->SetExtendedValidationMode(true);

    // expect error message
    subflow->Execute();
}

//-----------------------------------------------------------------------------
bool LoadMyUnso()
{
  // load my .un.so
  const char *unso = "./libTestFunc.un.so";
  bool dlstat = true;
  if (access(unso, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(unso, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << unso << ", RTLD_NOW): " << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << unso << ", F_OK)" << endl;
    dlstat = false;
  }

  if (dlstat)
    return UTL_MidData::InstallTableIntoSharedMemory();

  return dlstat;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("Misc.uno", LoadMyUnso);
