////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      UTest.cpp
// Created:     Friday June 22, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/22/07       Initial implementation, diana_UTL_114520
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <UTL_UTest.h>
#include "SureTestFamily.h"
#include <object_load.hxx>
#include <UTL_BaseMid.h>
#include <RunTimeData.hxx>
#include <UTL_FunctionCall.h>
#include "UTL_ApplicationLibrary.h"
#include "mtplib/ev_type.h"
#include "unit_test_plus_plus/CheckMacros.h"
#include "SureTestDebug.h"
#include "UTL_LimitTable.h"

#include <dlfcn.h>
#include <unistd.h>
#include <iostream>

void *dlOpenHandle = NULL;

using namespace std;

std::map<std::string, UTL::BasicVar>& GetSureTestDebugCache()
{
    static std::map<std::string, UTL::BasicVar> SureTestDebugCache;
    return SureTestDebugCache;
}

TEST(InstallTable)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}


TEST(DebugExecuteRow)
{
    //   bool DebugExecuteRow(int rowIndex, bool IsShmoo);
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("PassFlow", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    flow->Execute();
    UTL_UTest *utest = TR_FindTestGroupUTest("PassingTest");
    CHECK_ABORT_FAIL(utest);
    UUT_Block* block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);
    //
    // Test that we can execute the row
    CHECK(.4 != Expression("PassingTest.Block1.floatOutputParam.ER1").GetFloatValue());
    // change the input value. The row execution will copy the input to the output
    BaseSymbol::ExprLookup("PassingTest.Block1.floatParam.ER1")->Change(".4V");
    GetSureTestDebugCache().clear();
    block->DebugExecuteRow(1, true);
    // now verify the changed value is in the output
    CHECK_EQUAL(.4, Expression("PassingTest.Block1.floatOutputParam.ER1").GetFloatValue());
    CHECK_EQUAL(1,GetSureTestDebugCache()["rowIndex"].GetIntS());
    CHECK_EQUAL(true, GetSureTestDebugCache()["IsShmoo"].GetBoolS());
}

TEST(DebugAndExecuteRow)
{
//   bool DebugAndExecuteRow(int rowIndex, bool debugAndExecute);
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("PassFlow", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    flow->Execute();
    UTL_UTest *utest = TR_FindTestGroupUTest("PassingTest");
    CHECK_ABORT_FAIL(utest);
    UUT_Block* block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);

// Test that the debug function is getting called
    GetSureTestDebugCache().clear();
    //
    // Debug with re-execute
    CHECK(.3 != Expression("PassingTest.Block1.floatOutputParam.ER1").GetFloatValue());
    // change the input value. The row execution will copy the input to the output
    BaseSymbol::ExprLookup("PassingTest.Block1.floatParam.ER1")->Change(".3V");
    block->DebugAndExecuteRow(1, true);
    CHECK_EQUAL(.3, Expression("PassingTest.Block1.floatOutputParam.ER1").GetFloatValue());
    CHECK_EQUAL(1, GetSureTestDebugCache()["rowIndex"].GetIntS());
    CHECK_EQUAL(true, GetSureTestDebugCache()["executeRow"].GetBoolS());
    CHECK_EQUAL(.3, GetSureTestDebugCache()["floatParam"].GetFloatM());
    CHECK_EQUAL(.3, GetSureTestDebugCache()["floatOutputParam"].GetFloatM());
    //
    // Debug without re-execute, change an input expression and values in the test do not update
    CHECK(1 == Expression("PassingTest.Block1.floatOutputParam.ER2").GetFloatValue());
    // change the input value. The row execution will copy the input to the output
    BaseSymbol::ExprLookup("PassingTest.Block1.floatParam.ER2")->Change(".9V");
    block->DebugAndExecuteRow(2, false);
    CHECK_EQUAL(1, Expression("PassingTest.Block1.floatOutputParam.ER2").GetFloatValue());
    CHECK_EQUAL(2, GetSureTestDebugCache()["rowIndex"].GetIntS());
    CHECK_EQUAL(false, GetSureTestDebugCache()["executeRow"].GetBoolS());
    CHECK_EQUAL(1, GetSureTestDebugCache()["floatParam"].GetFloatM());
    CHECK_EQUAL(1, GetSureTestDebugCache()["floatOutputParam"].GetFloatM());

}

TEST(DebugExecuteResultsProcessingRow)
{
//   bool DebugExecuteResultsProcessingRow(int rowIndex);
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("PassFlow", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    flow->Execute();
    UTL_UTest *utest = TR_FindTestGroupUTest("PassingTest");
    CHECK_ABORT_FAIL(utest);
    UUT_Block* block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);

// Test that the debug function is getting called
    GetSureTestDebugCache().clear();

    CHECK_EQUAL(.5, Expression("PassingTest.Block1.param.RP0").GetFloatValue());
    CHECK_EQUAL(TM_PASS, Expression("PassingTest.Block1.Result.RP0").GetValue().GetEnumM());

    // change param to make sure that the update is reflected
    BaseSymbol::ExprLookup("PassingTest.Block1.param.RP0")->Change("1.1");
    block->DebugExecuteResultsProcessingRow(0);

    CHECK_EQUAL(1.1, GetSureTestDebugCache()["MyFunctionCallParam"].GetFloatM());
    CHECK_EQUAL(TM_FAIL, Expression("PassingTest.Block1.Result.RP0").GetValue().GetEnumM());
    // restore param value
    BaseSymbol::ExprLookup("PassingTest.Block1.param.RP0")->Change(".5");
}

TEST(DebugDisplayValue)
{
//   UTL::StringS DebugDisplayValue(int rowIndex, UTL::StringS const& parameterName);
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("PassFlow", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    flow->Execute();
    UTL_UTest *utest = TR_FindTestGroupUTest("PassingTest");
    CHECK_ABORT_FAIL(utest);
    UUT_Block* block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);

    // Value display with custom override in test method
    CHECK_EQUAL("DisplayValue", block->DebugDisplayValue(1, "floatParam"));
    // Value display using default functionality
    CHECK_EQUAL("<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>Enable (BoolS)</b></th></tr><tr><td><code>TRUE</code></td></tr></span></table>", block->DebugDisplayValue(1, "Enable"));
}

TEST(ShmooCallback)
{
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("PassFlow", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    flow->Execute();
    UTL_UTest *utest = TR_FindTestGroupUTest("PassingTest");
    CHECK_ABORT_FAIL(utest);
    UUT_Block* block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);

    // TEST Callback on a Row
    GetSureTestDebugCache().clear();
    EV_CURTP->SetBlockBreakpointContext(static_cast<int>(UUT_Block::Section::Exec), block, 0);
    CHECK_EQUAL(TM_PASS, Expression("PassingTest.Block1.Result").GetValue().GetEnumM());
    // change the input value, now the row will fail
    BaseSymbol::ExprLookup("PassingTest.Block1.floatParam.ER0")->Change("1.4V");
    // invoke callback, it should fail
    CHECK_EQUAL(TM_FAIL, block->ShmooSureTestCallback());
    EV_CURTP->ClearBlockBreakpointContext();
    // Verify DeviceSetup was called
    CHECK_EQUAL("EntrySetup", GetSureTestDebugCache()["DeviceSetupFunctionCall"].GetStringS());
    // Verify ExecuteRow was called with the right parameters
    CHECK_EQUAL(0, GetSureTestDebugCache()["rowIndex"].GetIntS());
    CHECK_EQUAL(true, GetSureTestDebugCache()["IsShmoo"].GetBoolS());

    // Verify Block/Row Result save/restore
    CHECK_EQUAL(TM_PASS, Expression("PassingTest.Block1.Result").GetValue().GetEnumM());

    // TEST Callback on a Block
    GetSureTestDebugCache().clear();

    CHECK_EQUAL(TM_PASS, Expression("PassingTest.Block1.Result").GetValue().GetEnumM());
    EV_CURTP->SetBlockBreakpointContext(static_cast<int>(UUT_Block::Section::AfterTest), block, 0);
    block->ShmooSureTestCallback();
    EV_CURTP->ClearBlockBreakpointContext();
    // Verify DeviceSetup was called
    CHECK_EQUAL("EntrySetup", GetSureTestDebugCache()["DeviceSetupFunctionCall"].GetStringS());
    // Verify last ExecuteRow was called
    CHECK_EQUAL(3, GetSureTestDebugCache()["rowIndex"].GetIntS());
    CHECK_EQUAL(true, GetSureTestDebugCache()["IsShmoo"].GetBoolS());
    // Verify ResultsProcessing was called
    CHECK_EQUAL(.5, GetSureTestDebugCache()["MyFunctionCallParam"].GetFloatM());

    // Verify Block result save/restore
    CHECK_EQUAL(TM_PASS, Expression("PassingTest.Block1.Result").GetValue().GetEnumM());
}

TEST(NeedsParamCheckFromLimitTableChange)
{
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("PassFlow", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    flow->Execute();
    UTL_UTest *utest = TR_FindTestGroupUTest("PassingTest");
    CHECK_ABORT_FAIL(utest);
    UUT_Block* block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);
    int blockNumber = block->GetBlockNumber();
    UTL_TMBaseExec *baseExec = block->GetExecObjectForLoad();

    auto ltable = static_cast<UTL_LimitTable *>(TR_FindSymbol("MyTable", EV_LIMIT_TABLE));
    CHECK(ltable);
    UTL_LimitStruct* limit = ltable->GetLimit(10001); CHECK(limit);
    limit->SetLowLimit("-1.1V", 0);
    CHECK_EQUAL(true, baseExec->NeedsParamCheck(blockNumber));
    CHECK(block->ExecParamCheck(EV_CURTP->GetActiveSites()));
    CHECK_EQUAL(false, baseExec->NeedsParamCheck(blockNumber));
}

bool MyPreSetup()
{
  const char* sourceFile = "./libSureTestDebugSource.un.so";

  bool dlstat = true;

  if (access(sourceFile, F_OK) == 0) {
    dlOpenHandle = dlopen(sourceFile, RTLD_NOW);
    if (dlOpenHandle == NULL) {
      std::cerr << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
           << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    std::cerr << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
    dlstat = false;
  }

  return dlstat;
}

// I don't need this adapter board, but loading in a uno 
//  will make the object access array get setup
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("SureTestDebug.uno", MyPreSetup)

//==============================================================================
