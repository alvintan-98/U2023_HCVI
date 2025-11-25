#include <sstream>
#include <unistd.h>
#include <unit_test/LtxSutMacros.h>
#include "BasicVarInterface.h"
#include "UTL_UTest.h"
#include "TestProg.hxx"
#include "unit_test_plus_plus/CheckMacros.h"

using namespace std;

namespace
{
    std::vector<std::string> messages;
    std::string testgroup;
    int blockNumber = -1;
    UUT_Block::Section section;
    int breakpointBlockIndex = -1;
    bool stopped = false;

    void resetBreakpointMessages()
    {
        messages.clear();
    }
    void debugBreakpointFunction(const char* message)
    {
        bool stopped = UUT_Block::GetBreakpointContext(testgroup, blockNumber, section, breakpointBlockIndex);

        if (message)
            messages.push_back(message);
    }
    std::vector<std::string> getBreakpointMessages()
    {
        return messages;
    }
    void expandAllDeviceSetups (UUT_Block* block)
    {
        // expand all device setup rows
        int numRows = block->GetNumCellRows();
        for (int index = 0; index < numRows; ++index)
        {
            UTL_ToolCellData cellData = block->GetCellData(index, 1);
            auto attrib = cellData.GetCellAttributes();
            if ((attrib & UTL_ToolCellInfo::COLLAPSIBLE) && (attrib & UTL_ToolCellInfo::DEVICE_SETUP_CELL))
            {
                block->OpenDeviceSetup(index, 1);
                // update number of rows
                numRows = block->GetNumCellRows();
            }
        }
    }
}

TEST(SetGet)
{
    UUT_Block::InitializeBreakpointFunction(debugBreakpointFunction);
    UTL_UTest* utest = TR_FindTestGroupUTest("PassingTest");
    CHECK_ABORT_FAIL(utest);
    UUT_Block* block = utest->GetBlock("Block1");
    CHECK_ABORT_FAIL(block);

    // Set global mode to on
    EV_CURTP->GetBreakpointCore()->SetMode(UTL_BPM_On);
    
    // by default, every row can have a breakpoint set
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 0));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 1));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 2));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 3));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 4));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 5));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Exec, 0));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::ExitSetup, 0));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::ResultsProcessing, 0));

    // now declare some rows as breakpoint eligible. The other rows should return false
    std::set<int> breakpointRows({1, 3, 5});
    block->DeclareBreakpointRows(UUT_Block::Section::Setup, breakpointRows);
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 0) == false);
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 1));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 2) == false);
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 3));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 4) == false);
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 5));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 6) == false);

    // check breakpoint enabled
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 0) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 1) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 2) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 3) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 4) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 5) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Exec, 0) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::ExitSetup, 0) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::ResultsProcessing, 0) == false);

    // set breakpoint enabled, note only 1, 3 and 5 should work
    block->SetBreakpointEnable(UUT_Block::Section::Setup, 0, UUT_Block::BreakpointState::On);
    block->SetBreakpointEnable(UUT_Block::Section::Setup, 1, UUT_Block::BreakpointState::On);
    block->SetBreakpointEnable(UUT_Block::Section::Setup, 2, UUT_Block::BreakpointState::On);
    block->SetBreakpointEnable(UUT_Block::Section::Setup, 3, UUT_Block::BreakpointState::On);
    block->SetBreakpointEnable(UUT_Block::Section::Setup, 4, UUT_Block::BreakpointState::On);
    block->SetBreakpointEnable(UUT_Block::Section::Setup, 5, UUT_Block::BreakpointState::On);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 0) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 1) == true);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 2) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 3) == true);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 4) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 5) == true);
    // these should work too, they are defaulted to all rows can have breakpoints
    block->SetBreakpointEnable(UUT_Block::Section::Exec, 0, UUT_Block::BreakpointState::On);
    block->SetBreakpointEnable(UUT_Block::Section::ExitSetup, 0, UUT_Block::BreakpointState::On);
    block->SetBreakpointEnable(UUT_Block::Section::ResultsProcessing, 0, UUT_Block::BreakpointState::On);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Exec, 0) == true);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::ExitSetup, 0) == true);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::ResultsProcessing, 0) == true);
    // Now try the breakpoint function
    resetBreakpointMessages();
    block->BreakIfEnabled(UUT_Block::Section::Setup, 0);
    CHECK(getBreakpointMessages().empty());
    resetBreakpointMessages();
    block->BreakIfEnabled(UUT_Block::Section::Setup, 1);
    CHECK(getBreakpointMessages().size() == 1);
    CHECK_ABORT_FAIL(!getBreakpointMessages().empty());
    CHECK_EQUAL("Break in PassingTest.Block1.Setup row: 1", getBreakpointMessages().front());

    // Disable all breakpoint
    block->DisableAllBreakpoints(UUT_Block::Section::Setup);
    block->DisableAllBreakpoints(UUT_Block::Section::Exec);
    block->DisableAllBreakpoints(UUT_Block::Section::ResultsProcessing);
    block->DisableAllBreakpoints(UUT_Block::Section::ExitSetup);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 0) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 1) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 2) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 3) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 4) == false);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Setup, 5) == false);
};

extern bool ev_i_am_utlrt;

TEST(FailOnly)
{
    UUT_Block::InitializeBreakpointFunction(debugBreakpointFunction);
    UTL_UTest* utest = TR_FindTestGroupUTest("PassingTest");
    CHECK_ABORT_FAIL(utest);
    UUT_Block* block = utest->GetBlock("Block1");
    CHECK_ABORT_FAIL(block);
    UTL_BreakpointSet* bpset = block->GetBlockBreakpointSet();
    CHECK_ABORT_FAIL(bpset);
    ev_i_am_utlrt = true;
    UTL_BreakpointContext breakpoint_context( *bpset ); // needed to make the named breakpoints work

    // Set global mode to on fail
    EV_CURTP->GetBreakpointCore()->SetMode(UTL_BPM_OnFail);

    // OnFail in AfterTest
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::AfterTest, 0) == false);
    Expr*           result = block->GetResultExpr();
    result->Change("Site(TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL, TM_RESULT:TM_FAIL, TM_RESULT:TM_FAIL)");
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::AfterTest, 0));
    EV_CURTP->GetBreakpointCore()->SetMode(UTL_BPM_On);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::AfterTest, 0) == false);
    block->SetBreakpointEnable(UUT_Block::Section::AfterTest, 0, UUT_Block::BreakpointState::FailOnly);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::AfterTest, 0));

    // OnFail using Named "OnFail" breakpoint
    block->SetBreakpointEnable(UUT_Block::Section::AfterTest, 0, UUT_Block::BreakpointState::Off);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::AfterTest, 0) == false);
    EV_CURTP->GetBreakpointCore()->Select( "OnFail");
    // TODO: Can't figure out how to enable the named breakpoint from a unit test
    // CHECK(block->IsBreakpointEnabled(UUT_Block::Section::AfterTest, 0));
    resetBreakpointMessages();
    utest->Execute();
    // CHECK_ABORT_FAIL(!getBreakpointMessages().empty());

    // OnFail in Exec
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Exec, 1) == false);
    block->SetBreakpointEnable(UUT_Block::Section::Exec, 1, UUT_Block::BreakpointState::FailOnly);
    resetBreakpointMessages();
    utest->Execute();
    CHECK_ABORT_FAIL(!getBreakpointMessages().empty());
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::Exec, 1));

    // OnFail in ResultsProcessing
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::ResultsProcessing, 0) == false);
    block->SetBreakpointEnable(UUT_Block::Section::ResultsProcessing, 0, UUT_Block::BreakpointState::FailOnly);
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::ResultsProcessing, 0) == false);
    auto rp = block->GetResultsProcessing(0);
    UTL::EnumM<UTL::TM_RESULT> rpResult(UTL::TM_FAIL);
    BasicVarToOutputExpr(rpResult, *(rp->GetReturnValue()));
    CHECK(block->IsBreakpointEnabled(UUT_Block::Section::ResultsProcessing, 0));
}

TEST(NamedBreakpoints)
{
    // AfterSetup breakpoint
    // AfterTest breakpoint
}

TEST(BreakpointDisplayState)
{
}

TEST(BreakpointContext)
{
}

TEST(DeviceSetupBreakpoints)
{
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("DeviceSetupTestFlow", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    EV_CURTP->SetActiveNewFlow(flow);

    UTL_UTest* utest = TR_FindTestGroupUTest("DeviceSetupTestGroup");
    CHECK_ABORT_FAIL(utest);
    UUT_Block* block = utest->GetBlock("Block1");
    CHECK_ABORT_FAIL(block);

    flow->UpdatePWT();
    utest->IsBeingLoadedByTestTool();
    expandAllDeviceSetups(block);

    // Device Setup breakpoint indexes are no longer based on its "flattened" rows
    // They are now based on its "flattened" row tags with respect to its cache block indexes
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 0));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 1));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 2));
    CHECK(block->IsBreakpointAvailable(UUT_Block::Section::Setup, 3));

    // Now set a breakpoint
    block->SetBreakpointEnable(UUT_Block::Section::Setup, 1, UUT_Block::BreakpointState::On);
    // Check that the breakpoint stops in the expected location
    resetBreakpointMessages();
    utest->Execute();
    CHECK_ABORT_FAIL(!getBreakpointMessages().empty());
    CHECK_EQUAL("Break in DeviceSetupTestGroup.Block1.Setup DS1.SR5", getBreakpointMessages().front());
    CHECK_EQUAL("DeviceSetupTestGroup", testgroup);
    CHECK_EQUAL(0, blockNumber);
    CHECK_EQUAL(static_cast<int>(UUT_Block::Section::Setup), static_cast<int>(section));
    CHECK_EQUAL(1, breakpointBlockIndex);
}

bool MyPreSetup()
{
  return true;
}

bool LoadMyUnso()
{
  const char* sourceFile = "./libUTestSource.un.so";

  bool dlstat = true;

  if (access(sourceFile, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
           << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
    dlstat = false;
  }

  return dlstat;
}


LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("BreakpointTest.uno", LoadMyUnso, MyPreSetup)

