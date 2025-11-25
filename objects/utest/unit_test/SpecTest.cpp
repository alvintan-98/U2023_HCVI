#include <sstream>
#include <unistd.h>
#include <unit_test/LtxSutMacros.h>
#include <NewFlow.hxx>
#include <UTL_MidData.h>
#include <dlfcn.h>
#include "etic/EVe_Sites.hxx"

using namespace std;

// This unit test is for SPR183963

//-----------------------------------------------------------------------------
TEST(Test)
{
    // do flow walk to instantiate UTL_TMFamily objects
    EVO_Flow* flow = (EVO_Flow*)TR_FindSymbol("Main_Flow", EV_NEW_FLOW);
    CHECK(flow);
    flow->ExecPrep();

    // to emulate opening a test group in TestTool
    EVO_SharedFlowNode *testGrp = (EVO_SharedFlowNode *)TR_FindSymbol("Chip_ID_T", EV_TESTGROUP);
    CHECK(testGrp);
    Expr::SetProcessType(EXPR_PROC_UI);
    testGrp->ExecSpec();

    // execute subflow
    // before SPR fix, it had "UTL_TMFamilyExec::Execute() called when dirty" error
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_SharedSubFlow *shared = (EVO_SharedSubFlow *)TR_FindSymbol("OnStartSiteSerial_S", EV_SHARED_SUBFLOW);
    CHECK(shared);
    EVO_SubFlow *subflow = shared->GetSubFlow(0);
    CHECK(subflow);
    subflow->Execute();
}

//-----------------------------------------------------------------------------
bool LoadMyUnso()
{
    // load my .un.so
    const char *unso = "./libSpecSource.un.so";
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
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("Spec.uno", LoadMyUnso);
