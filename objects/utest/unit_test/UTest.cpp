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

#include <dlfcn.h>
#include <unistd.h>
#include <iostream>

void *dlOpenHandle = NULL;

using namespace std;

namespace {

    bool CheckEdges(UTL_ToolCellData cellData, bool top, bool bottom, bool left, bool right)
    {
        bool ok = true;
        if (top) 
            ok = ((cellData.GetCellAttributes() & UTL_ToolCellInfo::HAS_TOP_EDGE) != 0);
        if (ok && bottom)
            ok = ((cellData.GetCellAttributes() & UTL_ToolCellInfo::HAS_BOTTOM_EDGE) != 0);
        if (ok && left)
            ok = ((cellData.GetCellAttributes() & UTL_ToolCellInfo::HAS_LEFT_EDGE) != 0);
        if (ok && right)
            ok = ((cellData.GetCellAttributes() & UTL_ToolCellInfo::HAS_RIGHT_EDGE) != 0);
        return ok;
    }

    // From https://stackoverflow.com/questions/1666802/is-there-a-class-macro-in-c
    inline std::string className(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0,colons).rfind(" ") + 1;
        size_t end = colons - begin;

        return prettyFunction.substr(begin,end);
    }

    bool debugOn = false
;

    inline std::ostream& getDebugOstream()
    {
        static std::filebuf *fb = nullptr;
        static std::ostream *debugOstream = nullptr;
        if (debugOstream == nullptr)
        {
            if (debugOn == true)
            {
                debugOstream = &std::cout;
            }
            else
            {
                fb = new std::filebuf();
                fb->open("/dev/null", std::ios::out);
                debugOstream = new std::ostream(fb);
            }
        }

        return *debugOstream;
    }
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

#define errmsg std::cerr << "*** " << __CLASS_NAME__ << "." << __LINE__ << ":"
#define debugOstream getDebugOstream() << __CLASS_NAME__ << "." << __LINE__ << ":"


TEST(InstallTable)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}


TEST(BuiltInEnableArg)
{
  const UUTB_BuiltInArgInfo &argInfo =
    UUTB_BuiltInArgInfo::GetInfo(UUTB_BuiltInArgInfo::ENABLE);

  CHECK(argInfo.isInput);
  CHECK_EQUAL("BOOLEAN", argInfo.exprType.PrintType());
  CHECK_EQUAL("Enable", (char*)argInfo.GetName());
  CHECK_EQUAL("TRUE", argInfo.defaultValue.c_str());

}

TEST(BuiltInResultArg)
{
  const UUTB_BuiltInArgInfo &argInfo =
    UUTB_BuiltInArgInfo::GetInfo(UUTB_BuiltInArgInfo::RESULT);

  CHECK(!argInfo.isInput);
  CHECK_EQUAL("TM_RESULT:", argInfo.exprType.PrintType());
  CHECK_EQUAL("Result", (char*)argInfo.GetName());
  CHECK_EQUAL("TM_RESULT:TM_NOTEST", argInfo.defaultValue.c_str());
}

TEST(BuiltInValueArg)
{
  const UUTB_BuiltInArgInfo &argInfo =
    UUTB_BuiltInArgInfo::GetInfo(UUTB_BuiltInArgInfo::VALUE);

  CHECK(!argInfo.isInput);
  CHECK_EQUAL("Value", (char*)argInfo.GetName());
}

TEST(BuiltInCofArg)
{
  const UUTB_BuiltInArgInfo &argInfo =
    UUTB_BuiltInArgInfo::GetInfo(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);

  CHECK(argInfo.isInput);
  CHECK_EQUAL("BOOLEAN", argInfo.exprType.PrintType());
  CHECK_EQUAL("ContinueOnFail", (char*)argInfo.GetName());
  CHECK_EQUAL("FALSE", argInfo.defaultValue.c_str());
}


// I can't create a UUTB_BuiltInArgs without a UUT_Block
// and I can't create a UUT_Block without a UTL_UTest, so the remainder of the
// testing will have to be via the test object
TEST(TestBlockTitle)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaUTest");
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest");
  UUT_Block *ublock = utest->AppendBlock();
  UUT_Block *ublock2 = utest->AppendBlock();
  CHECK(ublock->GetParent() == utest);
  CHECK_EQUAL(ublock->GetTitle(), "Block1");

  Expr *expr = ublock->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK(expr != NULL);

  // The block name is part of its expression names -- unnamed blocks give themselves
  // anonymous names (this is needed so that expr scoping like "..myArg" work
  const char *title = expr->GetName();

  CHECK_EQUAL("DianaUTest.Block1.Enable", title);
  ublock->SetTitle("DianaBlock");
  CHECK_EQUAL("DianaUTest.DianaBlock.Enable", expr->GetName());
  ublock->SetTitle(NULL);
  title = expr->GetName();
  CHECK_EQUAL("DianaUTest.Block1.Enable", title);


  ublock->SetTitle("DianaBlock");

  // Naming the second block with the same name as the first should generate an
  // error and append a number to the end of the name
  ublock2->SetTitle("DianaBlock");
  CHECK_EQUAL("DianaBlock1", ublock2->GetTitle());

  // Block names must consist of letters, digits and underscores, must begin with a
  // letter and must contain no blanks. So make sure that invalid leading characters
  // are stripped and invalid embedded characters are replaced with "_".
  ublock2->SetTitle("43Bad Block%Name");
  CHECK_EQUAL("Bad_Block_Name", ublock2->GetTitle());
}


TEST(TestBlockInsertion)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaUTest2");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest2");
  UUT_Block *ublock0 = utest->AppendBlock();
  CHECK_EQUAL(0, ublock0->GetBlockNumber());

  // call this 2 because I am going to insert one before it below
  UUT_Block *ublock2 = utest->AppendBlock();
  CHECK_EQUAL(1, ublock2->GetBlockNumber());

  UUT_Block *ublock3 = utest->AppendBlock();
  CHECK_EQUAL(2, ublock3->GetBlockNumber());

  UUT_Block *ublock1 = utest->InsertBlock(1);
  CHECK_EQUAL(0, ublock0->GetBlockNumber());
  CHECK_EQUAL(1, ublock1->GetBlockNumber());
  CHECK_EQUAL(2, ublock2->GetBlockNumber());
  CHECK_EQUAL(3, ublock3->GetBlockNumber());

  // test for the dummy block -- it should have only 1 row
  int numBlocks = utest->GetNumBlocks();
  CHECK_EQUAL(5, numBlocks);
  UUT_Block *ublock4 = utest->GetBlock(4);
  CHECK_EQUAL(1, ublock4->GetNumCellRows());
}


TEST(TestBlockCells)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaUTest3");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  UUT_Block *ublock1 = utest->AppendBlock();
  ublock1->SetTitle("DianaBlock1");

  int rowsExpected = UUT_Block::GetStaticNumRows();
  int colsExpected = 7;
  
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(0));
  CHECK_EQUAL(colsExpected, utest->GetMaxNumCellCols(0));
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(0, 0));
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(0, 1));

  // block 0, row 0 and 1 of col 0 is the block title
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,0,0).GetCellType());
  CHECK_EQUAL("Block Title", utest->GetCellData(0,0,0).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, utest->GetCellData(0,1,0).GetCellType());
  CHECK_EQUAL("DianaBlock1", utest->GetCellData(0,1,0).GetDisplayString());

  bool titleStatus = utest->SetCellValue(0, 1, 0, "NewBlockTitle");
  CHECK(titleStatus);
  CHECK_EQUAL("NewBlockTitle", utest->GetCellData(0,1,0).GetDisplayString());

  // block 0, row 0 and 1 of col 1 is the Enable expr, default is true
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,0,1).GetCellType());
  CHECK_EQUAL("Enable", utest->GetCellData(0,0,1).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, utest->GetCellData(0,1,1).GetCellType());
  CHECK_EQUAL("TRUE", utest->GetCellData(0,1,1).GetDisplayString());
  
  Expr *expr = utest->GetCellData(0,1,1).GetExpr();
  CHECK(expr != NULL);
  if (expr != NULL) {
    CHECK_EQUAL(1, expr->GetIntValue());  // default is TRUE

    bool enableStatus = utest->SetCellValue(0, 1, 1, "FALSE");
    CHECK(enableStatus);
    CHECK_EQUAL(0, expr->GetIntValue());
  }
  

  // block 0, row 0 and 1 of col 2 is the Exec object
  // come back to this -- this is not done yet...
  // I am not adding the setter for the exec object until I have that implemented
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,0,2).GetCellType());
  CHECK_EQUAL("Exec", utest->GetCellData(0,0,2).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT, utest->GetCellData(0,1,2).GetCellType());
  const BaseSymbol *execObj = utest->GetCellData(0,1,2).GetObject();
  CHECK(execObj == NULL);  // NULL for now

  // block 0, row 0 and 1 of col 3 is the Value expr
  // I'm not sure how to set this yet so don't bother to check the value yet
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,0,3).GetCellType());
  CHECK_EQUAL("Value", utest->GetCellData(0,0,3).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, utest->GetCellData(0,1,3).GetCellType());

  // block 0, row 0 and 1 of col 4 is the Result expr
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,0,4).GetCellType());
  CHECK_EQUAL("Result", utest->GetCellData(0,0,4).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, utest->GetCellData(0,1,4).GetCellType());
  expr = utest->GetCellData(0,1,4).GetExpr();
  CHECK(expr != NULL);
  if (expr != NULL) {
    CHECK_EQUAL("TM_RESULT:TM_NOTEST", expr->GetValue(NATURAL_FORMAT));
    //expr->DebugDump(stdout);
  }

  // block 0, row 0 and 1 of col 5 is the ContinueOnFail expr
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,0,5).GetCellType());
  CHECK_EQUAL("ContinueOnFail", utest->GetCellData(0,0,5).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, utest->GetCellData(0,1,5).GetCellType());
  expr = utest->GetCellData(0,1,5).GetExpr();
  CHECK(expr != NULL);
  if (expr != NULL) {
    CHECK_EQUAL(0, expr->GetIntValue()); // default is FALSE

    // I set Enable to FALSE above, so this should set cof to TRUE
    const char *exprStr = "if(DianaUTest3.NewBlockTitle.Enable,FALSE, TRUE)";
    bool cofStatus = utest->SetCellValue(0, 1, 5, exprStr);
    CHECK_EQUAL(1, expr->GetIntValue());

    // the default display string for expressions is the expr str
    CHECK_EQUAL(exprStr, utest->GetCellData(0,1,5).GetDisplayString());

    // now get the value
    CHECK_EQUAL("TRUE", utest->GetCellData(0,1,5).GetDisplayString(ev_ShowValue));

    // Now change it to TRUE -- I don't want to leave it referring to the enable
    // epxression because later when I rename the test for the ascii test, that
    // changes the expr and then the original ascii and the new one don't match
    utest->SetCellValue(0, 1, 5, "TRUE");
  }

  // block 0, row 0 and 1 of col 4 is the Breakpoints control
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,0,6).GetCellType());
  CHECK_EQUAL("Breakpoints", utest->GetCellData(0,0,6).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::BREAKPOINT, utest->GetCellData(0,1,6).GetCellType());
}


TEST(ExecuteFunction)
{
  // get the test I made above
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);
  
  // the previous test set this to false, set it back
  bool enableStatus = utest->SetCellValue(0, 1, 1, "TRUE");
  CHECK(enableStatus);

  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyArithFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  // get the first block
  UUT_Block *block = utest->GetBlock(0);
  CHECK(block != NULL);

  // should have only default rows
  int rowsExpected = UUT_Block::GetStaticNumRows();
  int colsExpected = 7;
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(0));
  CHECK_EQUAL(colsExpected, utest->GetMaxNumCellCols(0));

  // put the function into the block's exec object, check its num args
  block->PutExecObject(*myFunc);
  CHECK_EQUAL(2, block->GetNumArgs());

  // now should have the function arg rows, plus Parameters label
  rowsExpected = rowsExpected + 2;
  colsExpected = 3;
  int startGroupRow = UUT_Block::GetStaticNumRows();
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(0));
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(0, startGroupRow));
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(0, startGroupRow + 1));

  // block 0, row 2, col 0 is the Parameters label, 
  // col 1 and 2 are the labels of arg1 and arg2
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,startGroupRow,0).GetCellType());
  CHECK_EQUAL("Parameters", utest->GetCellData(0,startGroupRow,0).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,startGroupRow,1).GetCellType());
  CHECK_EQUAL("arg1", utest->GetCellData(0,startGroupRow,1).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(0,startGroupRow,2).GetCellType());
  CHECK_EQUAL("arg2", utest->GetCellData(0,startGroupRow,2).GetDisplayString());

  // row 3 col 0 is blank, and col 1 and 2 are the expressions 
  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL, utest->GetCellData(0,startGroupRow + 1,0).GetCellType());
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, utest->GetCellData(0,startGroupRow + 1,1).GetCellType());
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, utest->GetCellData(0, startGroupRow + 1,2).GetCellType());

  // Put a value in the input arg
  CHECK(block->ChangeArgExpr("40", 0));
  
  // make sure we can reference the arguments by name
  Expr *expr = new(BASE_SHMINFO) Expr;
  expr->Change("DianaUTest3.NewBlockTitle.arg1");
  CHECK_EQUAL(40, expr->GetValue());

  // get the flownode and register it so we can execute the test
  EVO_FlowNode *flowNode = 
    (EVO_FlowNode *)TR_FindDisplaySymbol("DianaUTest3", EV_UTEST);
  flowNode->SyncMethodsToShared();
  ev_RunTime.RegisterFlowNode(flowNode);
  
  // execute the block and check the results
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  block->ExecParamCheck(activeSites);
  block->ExecInitialize(activeSites);
  block->Execute(activeSites);

  expr->Change("DianaUTest3.NewBlockTitle.arg2");
  CHECK_EQUAL(1, expr->GetValue());

  const char* retValue =
    block->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  printf("the 1st return value from block 1 is %s\n",
         (retValue == NULL) ? "is NULL" : retValue);
  CHECK_EQUAL("41", retValue);

  // change the result field [(0,1,4) is the result field] and make sure it saves
  utest->SetCellValue(0, 1, 4, "TM_RESULT:TM_TIMEOUT");
  expr->Change("DianaUTest3.NewBlockTitle.Result");
  CHECK_EQUAL("TM_RESULT:TM_TIMEOUT", expr->GetValue(NATURAL_FORMAT));

  // execute the block again -- 
  // originally, the output arg retained their values from run to run, and the code
  // in this function increments arg2 so after the second run it was 2 and the second 
  // return value was 42  -- but not the output args are cleared, so these should be 
  // 1 and 41 just like the first run now
  block->Execute(activeSites);
  expr->Change("DianaUTest3.NewBlockTitle.arg2");
  //CHECK_EQUAL(2, expr->GetValue());
  CHECK_EQUAL(1, expr->GetValue());
  block->ExecParamCheck(activeSites);
  block->ExecInitialize(activeSites);
  retValue =
    block->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  printf("the 2nd return value from block 1 is %s\n", (retValue == NULL) ? "is NULL" : retValue);
  //CHECK_EQUAL("42", retValue);
  CHECK_EQUAL("41", retValue);

  // set this back to false because that is what TestAscii expects
  enableStatus = utest->SetCellValue(0, 1, 1, "FALSE");
  CHECK(enableStatus);
}


// this FunctionCall object is used as an arg in the method execution tested below
TEST(CreateFunctionCall)
{
  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("MyArithFuncCall");

  funcCall->PutFuncDescriptor("MyArithFunc");

  int numParams = funcCall->GetNumParams();
  CHECK_EQUAL(2, numParams);
  CHECK_EQUAL("arg1", funcCall->GetParamName(0));
  CHECK_EQUAL("arg2", funcCall->GetParamName(1));

  
  CHECK(funcCall->ChangeParamExpr("40", 0));
}


TEST(ExecuteMethod)
{
  // get the test I made above
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);

  // add a new block
  UUT_Block *ublock2 = utest->AppendBlock();
  ublock2->SetTitle("DianaBlock2");

  // first put a function in it and execute it 
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyFunc2", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  ublock2->PutExecObject(*myFunc);
  CHECK(ublock2->ChangeArgExpr("30", 0));
  CHECK(ublock2->ChangeArgExpr("10", 1));
  CHECK(ublock2->ChangeArgExpr("2", 2));
  CHECK(ublock2->ChangeArgExpr("1", 3));

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  ublock2->ExecParamCheck(activeSites);
  ublock2->ExecInitialize(activeSites);
  ublock2->Execute(activeSites);

  // myFunc2 multiplies the sum of the floats (args 1 and 2)
  // by the sum of the ints (args 3 and 4)
  const char* retValue =
    ublock2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("120", retValue);

  // rows 2 and 3 should have 5 cells - check the labels for correctness
  int rowsExpected = UUT_Block::GetStaticNumRows() + 2;
  int colsExpected = 5;
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(1));
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(1, UUT_Block::GetStaticNumRows()));
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(1, UUT_Block::GetStaticNumRows() + 1));

  int startRow = UUT_Block::GetStaticNumRows();
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow,0).GetCellType());
  CHECK_EQUAL("Parameters", utest->GetCellData(1,startRow,0).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow,1).GetCellType());
  CHECK_EQUAL("f1", utest->GetCellData(1,startRow,1).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow,2).GetCellType());
  CHECK_EQUAL("f2", utest->GetCellData(1,startRow,2).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow,3).GetCellType());
  CHECK_EQUAL("int1", utest->GetCellData(1,startRow,3).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow,4).GetCellType());
  CHECK_EQUAL("int2", utest->GetCellData(1,startRow,4).GetDisplayString());
  
  // now replace it with my method
  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyTestMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  ublock2->PutExecObject(*myMethod);


  EVO_FlowNode *flowNode = (EVO_FlowNode *)TR_FindDisplaySymbol("DianaUTest3", EV_UTEST);
  flowNode->SyncMethodsToShared();
  
  // MyTestMethod has 5 args in two groups, 2 in the default Parameters group, 
  // and 3 in a group called Group1 -- make sure the cells changed
  rowsExpected = UUT_Block::GetStaticNumRows() + 4;
  int paramColsExpected = 3;
  int group1ColsExpected = 4;
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(1));
  CHECK_EQUAL(paramColsExpected, utest->GetNumCellCols(1, UUT_Block::GetStaticNumRows()));
  CHECK_EQUAL(paramColsExpected, utest->GetNumCellCols(1, UUT_Block::GetStaticNumRows() + 1));
  CHECK_EQUAL(group1ColsExpected, utest->GetNumCellCols(1, UUT_Block::GetStaticNumRows() + 2));
  CHECK_EQUAL(group1ColsExpected, utest->GetNumCellCols(1, UUT_Block::GetStaticNumRows() + 3));

  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow,0).GetCellType());
  CHECK_EQUAL("Parameters", utest->GetCellData(1,startRow,0).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow,1).GetCellType());
  CHECK_EQUAL("MyInt", utest->GetCellData(1,startRow,1).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow,2).GetCellType());
  CHECK_EQUAL("MyString", utest->GetCellData(1,startRow,2).GetDisplayString());
  
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow + 2,0).GetCellType());
  CHECK_EQUAL("Group1", utest->GetCellData(1,startRow + 2,0).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow + 2,1).GetCellType());
  CHECK_EQUAL("MyFloat", utest->GetCellData(1,startRow + 2,1).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow + 2,2).GetCellType());
  CHECK_EQUAL("MyFuncCall", utest->GetCellData(1,startRow + 2,2).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, utest->GetCellData(1,startRow + 2,3).GetCellType());
  CHECK_EQUAL("FCRetVal", utest->GetCellData(1,startRow + 2,3).GetDisplayString());

  // Verify Tooltip and Descripton for MyInt.
  CHECK_EQUAL("Int tooltip information", utest->GetCellData(1,startRow,1).GetTooltipStr());
  CHECK_EQUAL("Int description information", utest->GetCellData(1,startRow,1).GetDescriptionStr());
  

  // Test retrieval of group index for a given cell
  // Note -- even the "no cells" know what group they are in
  CHECK_EQUAL(0, ublock2->GetParamGroupIndex(startRow,0));
  CHECK_EQUAL(0, ublock2->GetParamGroupIndex(startRow,1));
  CHECK_EQUAL(0, ublock2->GetParamGroupIndex(startRow,2));
  CHECK_EQUAL(0, ublock2->GetParamGroupIndex(startRow + 1,0));
  CHECK_EQUAL(0, ublock2->GetParamGroupIndex(startRow + 1,1));
  CHECK_EQUAL(0, ublock2->GetParamGroupIndex(startRow + 1,2));
  CHECK_EQUAL(1, ublock2->GetParamGroupIndex(startRow + 2,0));
  CHECK_EQUAL(1, ublock2->GetParamGroupIndex(startRow + 2,1));
  CHECK_EQUAL(1, ublock2->GetParamGroupIndex(startRow + 2,2));
  CHECK_EQUAL(1, ublock2->GetParamGroupIndex(startRow + 2,3));
  CHECK_EQUAL(1, ublock2->GetParamGroupIndex(startRow + 3,0));
  CHECK_EQUAL(1, ublock2->GetParamGroupIndex(startRow + 3,1));
  CHECK_EQUAL(1, ublock2->GetParamGroupIndex(startRow + 3,2));
  CHECK_EQUAL(1, ublock2->GetParamGroupIndex(startRow + 3,3));

  // make sure the value expression was cleared,
  // note that I was expecting to get "???" not "??" but i stepped throught the code
  // and I understand why and it is ok
  retValue =
    ublock2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("??", retValue);
  
  // check to see if the args got their default values
  CHECK_EQUAL(5, ublock2->GetNumArgs());
  Expr *expr = new(BASE_SHMINFO) Expr;
  expr->Change("DianaUTest3.DianaBlock2.MyInt");
  CHECK_EQUAL(-1, expr->GetValue());

  // change the value for the integer input arg and make sure it is correct
  CHECK(ublock2->ChangeArgExpr("10", 0));
  CHECK_EQUAL(10, expr->GetValue());

  // first execution of block -- note that at this point I have not set the
  // FunctionCall arg yet
  ublock2->ExecParamCheck(activeSites);
  ublock2->ExecInitialize(activeSites);
  ublock2->Execute(activeSites);

  // the output float should be equal to the input int * 2, the string should be
  // "Not Executed", and FCRetVal should 0 because the function was not called
  expr->Change("DianaUTest3.DianaBlock2.MyFloat");
  Expr *expr2 = new(BASE_SHMINFO) Expr;
  expr2->Change("DianaUTest3.DianaBlock2.MyString");
  Expr *expr3 = new(BASE_SHMINFO) Expr;
  expr3->Change("DianaUTest3.DianaBlock2.FCRetVal");

  printf("After exec1 MyFloat is %s\n", expr->GetValue(NATURAL_FORMAT));
  printf("After exec1 MyString is %s\n", expr2->GetValue(NATURAL_FORMAT));
  printf("After exec1 FCRetVal is %s\n", expr3->GetValue(NATURAL_FORMAT));
  
  CHECK_EQUAL(20, expr->GetValue());
  CHECK_EQUAL("Not Executed", expr2->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(0, expr3->GetValue());

  // in test methods, the return from DoAction is put into the RESULT
  retValue =
    ublock2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  //printf("the return value from block2 is %s\n",
  //       (retValue == NULL) ? "is NULL" : retValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", retValue);

  // now set the FunctionCall arg and execute again
  // second execution of block - now the string should be "Executed" and the value
  // should be 20 and the FCRetVal should be the sum of its arg1 (40)
  // and the current value of arg2 (starts at 1 and increments each time called but
  // we have only called it once)
  CHECK(ublock2->ChangeArgExpr("&MyArithFuncCall", 3));
  ublock2->ExecParamCheck(activeSites);
  ublock2->ExecInitialize(activeSites);
  ublock2->Execute(activeSites);
  CHECK_EQUAL(20, expr->GetValue());
  CHECK_EQUAL("Executed", expr2->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(41, expr3->GetValue());

  printf("After exec2 MyFloat is %s\n", expr->GetValue(NATURAL_FORMAT));
  printf("After exec2 MyString is %s\n", expr2->GetValue(NATURAL_FORMAT));


}

TEST(GroupAndArgsChange)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "YetAnotherUTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("YetAnotherUTest");
  UUT_Block *block1 = utest->AppendBlock();
  block1->SetTitle("B1");

  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyTestMethod", EV_MID_TM_FAMILY);
  block1->PutExecObject(*myMethod);


  // MyTestMethod has 5 args in two groups, 2 in the default Parameters group, 
  // and 3 in a group called Group1 -- make sure the cells changed
  int rowsExpected = UUT_Block::GetStaticNumRows() + 4;
  int paramColsExpected = 3;
  int group1ColsExpected = 4;
  int startActualRows = UUT_Block::GetStaticNumRows();
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(0));
  CHECK_EQUAL(paramColsExpected, utest->GetNumCellCols(0, startActualRows));
  CHECK_EQUAL(paramColsExpected, utest->GetNumCellCols(0, startActualRows + 1));
  CHECK_EQUAL(group1ColsExpected, utest->GetNumCellCols(0, startActualRows + 2));
  CHECK_EQUAL(group1ColsExpected, utest->GetNumCellCols(0, startActualRows + 3));

  // Put a value in the second arg, a FloatS name MyFloat and amke sure tht when I
  // switch to MyTestMethod2 that it's FloatS called MyFloat gets the value
  CHECK(block1->ChangeArgExpr("2.5s", 1));

  Expr expr("YetAnotherUTest.B1.MyFloat");
  CHECK_EQUAL("2.5s", expr.GetValue(NATURAL_FORMAT));

  // Now replace exec object with MyTestMethod2 which has 4 parameters in the default
  // Parameters group and no other groups - make sure the cell matrix is correct
  myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyTestMethod2", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  block1->PutExecObject(*myMethod);
  rowsExpected = UUT_Block::GetStaticNumRows() + 2;
  int colsExpected = 6;
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(0));
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(0, UUT_Block::GetStaticNumRows()));

  // MyFloat should have gotten the previous value copied to it by the "resync" code
  CHECK_EQUAL("2.5s", block1->GetArg(1)->GetValue(NATURAL_FORMAT));

  //
  // I updated this test with what follows to make sure the changes I made for
  // initializing the enum info for TM args worked.
  // 
  // first put a value in the 4th arg -- this is copied into the 5th arg
  // note it does have a default of YELLOW but I want to make sure the new value
  // makes it in
  CHECK(block1->ChangeArgExpr("COLOR2:ORANGE", 3));

  // Sync the flow node and execute the test
  // I think I have some tests below that rely on this being set as it was above
  // so save the current flow node so we can restore it
  EVO_FlowNode *prevFlowNode = ev_RunTime.GetEVOFlowNode();

  flowNode->SyncMethodsToShared();
  ev_RunTime.RegisterFlowNode(flowNode);
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  block1->ExecParamCheck(activeSites);
  block1->ExecInitialize(activeSites);
  block1->Execute(activeSites);

  CHECK_EQUAL("COLOR2:ORANGE", block1->GetArg(4)->GetValue(NATURAL_FORMAT));

  ev_RunTime.RegisterFlowNode(prevFlowNode);
}




TEST(ArrayVals)
{
  // get the test I made above
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);

  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("IntArrayFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  // add a new block and put my array function in it
  UUT_Block *arrBlock = utest->AppendBlock();
  arrBlock->SetTitle("DianaArrBlock");
  arrBlock->PutExecObject(*myFunc);
  CHECK(arrBlock->ChangeArgExpr("IntArray(1,2,3,4,5,6,7,8,9,10)",0));

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  arrBlock->Execute(activeSites);
  const char* retValue =
    arrBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  //printf("Array ret vale = %s\n", retValue ? retValue : "NULL");
  CHECK_EQUAL("2 .. 20[10]", retValue);
}


TEST(ArrayOfTestMethod)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);

  UUT_Block *arrOfBlock = utest->AppendBlock();
  arrOfBlock->SetTitle("DianaArrOfBlock");

  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("ArrayOfTimesFive", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  arrOfBlock->PutExecObject(*myMethod);

  EVO_FlowNode *flowNode = (EVO_FlowNode *)TR_FindDisplaySymbol("DianaUTest3", EV_UTEST);
  flowNode->SyncMethodsToShared();

  int startRow = UUT_Block::GetStaticNumRows();
  arrOfBlock->AppendArrayOfElem(startRow + 1, 1);
  arrOfBlock->AppendArrayOfElem(startRow + 1, 1);

  // make sure they have the default
  Expr *expr = arrOfBlock->GetArg(0,0);
  CHECK_EQUAL("10",  expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(0,1);
  CHECK_EQUAL("10",  expr->GetValue(NATURAL_FORMAT));

  // change the second one
  expr->Change("20.0");
  CHECK_EQUAL("20",  expr->GetValue(NATURAL_FORMAT));

  // insert and make sure the second now has the default and the third is 20
  // note the args are row,col because this is geared to the GUI
  arrOfBlock->InsertArrayOfElem(startRow + 1, 1);

  expr = arrOfBlock->GetArg(0,1);
  CHECK_EQUAL("10",  expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(0,2);
  CHECK_EQUAL("20",  expr->GetValue(NATURAL_FORMAT));

  // execute and check the output array-of -- it multiplies by 5
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  arrOfBlock->ExecParamCheck(activeSites);
  arrOfBlock->ExecInitialize(activeSites);
  arrOfBlock->Execute(activeSites);
  expr = arrOfBlock->GetArg(1,0);
  CHECK_EQUAL("50",  expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(1,1);
  CHECK_EQUAL("50",  expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(1,2);
  CHECK_EQUAL("100",  expr->GetValue(NATURAL_FORMAT));

  // Replace the method and make sure the "resync" code is copying the arrayOf values
  myMethod =
    (UTL_TMFamily *)TR_FindSymbol("ArrayOfTimesTen", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  arrOfBlock->PutExecObject(*myMethod);

  // make sure all values were copied
  expr = arrOfBlock->GetArg(0,1);
  CHECK_EQUAL("10",  expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(0,1);
  CHECK_EQUAL("10",  expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(0,2);
  CHECK_EQUAL("20",  expr->GetValue(NATURAL_FORMAT));

  // another sanity check to make sure new default is 100
  arrOfBlock->AppendArrayOfElem(startRow + 1,1);
  expr = arrOfBlock->GetArg(0,3);
  CHECK_EQUAL("100",  expr->GetValue(NATURAL_FORMAT));
}


TEST(ArrayOfGroups)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);

  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MultipleArrayOfGroups2", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  UUT_Block *arrOfBlock = utest->AppendBlock();
  arrOfBlock->SetTitle("DianaArrOfBlock2");

  // This is letting the matrix get filled out with empty arrays to simulate what is
  // going to happen in the tool
  arrOfBlock->PutExecObject(*myFunc);

  int rowsExpected = UUT_Block::GetStaticNumRows() + 2;
  int paramColsExpected = 7;
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(4));
  CHECK_EQUAL(paramColsExpected, utest->GetNumCellCols(4, UUT_Block::GetStaticNumRows()));
  CHECK_EQUAL(paramColsExpected, utest->GetNumCellCols(4, UUT_Block::GetStaticNumRows() + 1));

  // before I set any values make sure the array-of borders are correct 
  // even though the arrays have zero length there is one empty cell and for the
  // purposes of the border we consider it part of the array-of
  // intArray1
  int startRow = UUT_Block::GetStaticNumRows();
  {
    int col = 1;
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow, col), true, false, true, false));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 1, col), false, true, true, false));
    ++col;

    // intArray2
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow, col), true, false, false, true));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 1, col), false, true, false, true));
    ++col; ++col;

    // stringArray1
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow, col), true, false, false, false));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 1, col), false, false, false, false));
    ++col;

    // stringArray2
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow, col), true, false, false, true));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 1, col), false, true, false, true));
  }


  // row 3, col 1 is the empty cell for the first array-of
  // Under this scenario, the user can type in that cell, a SetCellData can be
  // called, and it will create the expr
  arrOfBlock->SetCellValue(startRow + 1, 1, "1");    //intArray1 (arg index 0), array index 0
  Expr *expr = arrOfBlock->GetArg(0,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("1", expr->GetValue(NATURAL_FORMAT));

  // the insertion of the value in the first array-of should size the other one in
  // its group
  int otherInGroupLen = arrOfBlock->GetArgArrayLen(1);
  CHECK_EQUAL(1, otherInGroupLen);

  // the number of rows in the cell matrix should be rowsExpect+1 because it always have one 
  // blank row at the end
  CHECK_EQUAL(rowsExpected+1, utest->GetNumCellRows(4));

  // row 3, col 1 is the first data row of the first array
  // as before the should size the second array as well, check them both
  arrOfBlock->AppendArrayOfElem(startRow + 1, 1);
  int arrLen = arrOfBlock->GetArgArrayLen(0);
  CHECK_EQUAL(2, arrLen);
  otherInGroupLen = arrOfBlock->GetArgArrayLen(1);
  CHECK_EQUAL(2, otherInGroupLen);

  // but now I should have 6 rows
  CHECK_EQUAL(UUT_Block::GetStaticNumRows() + 4, utest->GetNumCellRows(4));

  // put values in the new cells and make sure the lengths are still the same
  arrOfBlock->SetCellValue(startRow + 2, 1, "11");  //intArray1, index 1
  expr = arrOfBlock->GetArg(0,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("11", expr->GetValue(NATURAL_FORMAT));  

  arrOfBlock->SetCellValue(startRow + 1, 2, "2");   // intArray2 (arg index 1), array index 0
  expr = arrOfBlock->GetArg(1,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("2", expr->GetValue(NATURAL_FORMAT));  

  arrOfBlock->SetCellValue(startRow + 2, 2, "22");  // intArray2 (arg index 1), array index 1
  expr = arrOfBlock->GetArg(1,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("22", expr->GetValue(NATURAL_FORMAT)); 

  arrLen = arrOfBlock->GetArgArrayLen(0);
  CHECK_EQUAL(2, arrLen);
  otherInGroupLen = arrOfBlock->GetArgArrayLen(1);
  CHECK_EQUAL(2, otherInGroupLen); 

  // now insert between the two elems
  arrOfBlock->InsertArrayOfElem(startRow + 2, 1);
  arrLen = arrOfBlock->GetArgArrayLen(0);
  CHECK_EQUAL(3, arrLen);
  otherInGroupLen = arrOfBlock->GetArgArrayLen(1);
  CHECK_EQUAL(3, otherInGroupLen); 

  // and now I should have 7 rows
  CHECK_EQUAL(UUT_Block::GetStaticNumRows() + 5, utest->GetNumCellRows(4));

  arrOfBlock->SetCellValue(startRow + 2, 1, "111");  //intArray1, index 1
  arrOfBlock->SetCellValue(startRow + 2, 2, "222");  // intArray2 (arg index 1), array index 1

  expr = arrOfBlock->GetArg(0,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("1", expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(0,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("111", expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(0,2);
  CHECK(expr != NULL);
  CHECK_EQUAL("11", expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(1,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("2", expr->GetValue(NATURAL_FORMAT));  
  expr = arrOfBlock->GetArg(1,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("222", expr->GetValue(NATURAL_FORMAT));  
  expr = arrOfBlock->GetArg(1,2);
  CHECK(expr != NULL);
  CHECK_EQUAL("22", expr->GetValue(NATURAL_FORMAT));  

  arrOfBlock->SetCellValue(startRow + 1, 3, "3");  //simpleInt1
  expr = arrOfBlock->GetArg(2);
  CHECK(expr != NULL);
  CHECK_EQUAL("3", expr->GetValue(NATURAL_FORMAT));

  arrOfBlock->SetCellValue(startRow + 1, 4, "'string1'");  //stringArray1
  expr = arrOfBlock->GetArg(3, 0);
  CHECK(expr != NULL);
  CHECK_EQUAL("string1", expr->GetValue(NATURAL_FORMAT));

  arrOfBlock->SetCellValue(startRow + 1, 5, "'string2'");  //stringArray2
  expr = arrOfBlock->GetArg(4, 0);
  CHECK(expr != NULL);
  CHECK_EQUAL("string2", expr->GetValue(NATURAL_FORMAT));

  // insert before first elem of second string array, below make sure first one nas
  // new cell also
  arrOfBlock->InsertArrayOfElem(startRow + 1, 5); // insert elem before the first
  arrOfBlock->SetCellValue(startRow + 1, 5, "'string2a'");  //stringArray2
  expr = arrOfBlock->GetArg(4, 0);
  CHECK(expr != NULL);
  CHECK_EQUAL("string2a", expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(4, 1);
  CHECK(expr != NULL);
  CHECK_EQUAL("string2", expr->GetValue(NATURAL_FORMAT));

  arrOfBlock->SetCellValue(startRow + 1, 4, "'string1a'");  //stringArray1
  expr = arrOfBlock->GetArg(3, 0);
  CHECK(expr != NULL);
  CHECK_EQUAL("string1a", expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(3, 1);
  CHECK(expr != NULL);
  CHECK_EQUAL("string1", expr->GetValue(NATURAL_FORMAT));

  arrOfBlock->SetCellValue(startRow + 1, 6, "'mySimpleString'");  //simpleString
  expr = arrOfBlock->GetArg(5);
  CHECK(expr != NULL);
  CHECK_EQUAL("mySimpleString", expr->GetValue(NATURAL_FORMAT));

  // the insertions into the other arrays should not have created additional rows
  rowsExpected = UUT_Block::GetStaticNumRows() + 5;
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(4));

  // make sure the border attributes are correct
  // note that the labels have top edge
  {
    int col = 1;
    // intArray1
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 0, col), true, false, true, false));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 1, col), false, false, true, false));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 2, col), false, false, true, false));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 3, col), false, false, true, false));  
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 4, col), false, true, true, false));
    ++col;

    // intArray2
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 0, col), true, false, false, true));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 1, col), false, false, false, true));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 2, col), false, false, false, true));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 3, col), false, false, false, true));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 4, col), false, true, false, true));
    ++col; ++col;

    // second tag name
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 0, col), true, false, true, false));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 1, col), false, false, true, false));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 2, col), false, false, true, false));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 3, col), false, true, true, false));
    ++col;

    // stringArray2
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 0, col), true, false, false, true));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 1, col), false, false, false, true));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 2, col), false, false, false, true));
    CHECK(CheckEdges(arrOfBlock->GetCellData(startRow + 3, col), false, true, false, true));
  }


  // Delete the first elem row in group1
  arrOfBlock->DeleteArrayOfElem(startRow + 1, 1);

  // the array len in this group should be 2 and there should be a total of 5 rows in 
  // the block
  arrLen = arrOfBlock->GetArgArrayLen(0);
  CHECK_EQUAL(2, arrLen);
  otherInGroupLen = arrOfBlock->GetArgArrayLen(1);
  CHECK_EQUAL(2, otherInGroupLen); 
  CHECK_EQUAL(UUT_Block::GetStaticNumRows() + 4, utest->GetNumCellRows(4));

  // check the values
  expr = arrOfBlock->GetArg(0,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("111", expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(0,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("11", expr->GetValue(NATURAL_FORMAT));
  expr = arrOfBlock->GetArg(1,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("222", expr->GetValue(NATURAL_FORMAT));  
  expr = arrOfBlock->GetArg(1,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("22", expr->GetValue(NATURAL_FORMAT));  

  // now put it back so my ascii test works
  arrOfBlock->InsertArrayOfElem(startRow + 1, 1);
  arrOfBlock->SetCellValue(startRow + 1, 1, "1");
  arrOfBlock->SetCellValue(startRow + 1, 2, "2");

  // delete everything from the second group and then make sure that the empty cell
  // is still there
  arrOfBlock->DeleteArrayOfElem(startRow + 2, 4); // second row in group
  arrLen = arrOfBlock->GetArgArrayLen(3);
  CHECK_EQUAL(1, arrLen);
  otherInGroupLen = arrOfBlock->GetArgArrayLen(4);
  CHECK_EQUAL(1, otherInGroupLen); 
  CHECK_EQUAL(UUT_Block::GetStaticNumRows() + 5, utest->GetNumCellRows(4)); // we should still have 7 rows

  arrOfBlock->DeleteArrayOfElem(startRow + 1, 5); // first and only row in group
  arrLen = arrOfBlock->GetArgArrayLen(3);
  CHECK_EQUAL(0, arrLen);
  otherInGroupLen = arrOfBlock->GetArgArrayLen(4);
  CHECK_EQUAL(0, otherInGroupLen); 
  CHECK_EQUAL(UUT_Block::GetStaticNumRows() + 5, utest->GetNumCellRows(4)); // we should still have 7 rows

  // even though the array length is 0, we should have an empty cell for those arrays
  UTL_ToolCellData cellData = arrOfBlock->GetCellData(startRow + 1, 4);
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, cellData.GetCellType());
  cellData = arrOfBlock->GetCellData(startRow + 1, 5);
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, cellData.GetCellType());

  // my ascii test doesn't look at this array-of, but put back one row anyway
  arrOfBlock->InsertArrayOfElem(startRow + 1, 4);
  arrOfBlock->SetCellValue(startRow + 1, 4, "'string1'");  //stringArray1
  arrOfBlock->SetCellValue(startRow + 1, 5, "'string2'");  //stringArray2


  // give the rows in the first group tag names and make sure their expr uses that name
  arrOfBlock->SetArrayOfGroupTagName(0, 0, "int1");
  arrOfBlock->SetArrayOfGroupTagName(0, 1, "int2");
  arrOfBlock->SetArrayOfGroupTagName(0, 2, "int3");
  Expr *nameCheck = new(BASE_SHMINFO) Expr;
  nameCheck->Change("DianaUTest3.DianaArrOfBlock2.intArray1.int1");

  // if the expression's value is correct, then the name lookup worked
  CHECK_EQUAL("1", nameCheck->GetValue(NATURAL_FORMAT));

  // make sure the second element in the group is also named
  nameCheck->Change("DianaUTest3.DianaArrOfBlock2.intArray2.int1");
  CHECK_EQUAL("2", nameCheck->GetValue(NATURAL_FORMAT));


  arrOfBlock->SetArrayOfGroupTagName(0, 0, "newint1");
  nameCheck->Change("DianaUTest3.DianaArrOfBlock2.intArray1.newint1");
  CHECK_EQUAL("1", nameCheck->GetValue(NATURAL_FORMAT));

  // make sure the second element in the group got the new name
  nameCheck->Change("DianaUTest3.DianaArrOfBlock2.intArray2.newint1");
  CHECK_EQUAL("2", nameCheck->GetValue(NATURAL_FORMAT));

  // now make sure I can't use duplicate tag names within the same group
  // this should produce an error and leave the name the same
  arrOfBlock->SetArrayOfGroupTagName(0, 1, "int3");
  CHECK_EQUAL("int2", arrOfBlock->GetArrayOfGroupTagName(0, 1));
}

TEST(ParamCheck)
{
  // the test above left the second blocks with MyTestMethod as its exec object
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);
  UUT_Block *ublock2 = utest->GetBlock(1);
  CHECK(ublock2 != NULL);

  // Note that the false passed to ExecParamCheck says don't force (I want the
  // built-in ParamCheck logic here). The true says it is running this "from the tool"
  // because if I don't it will lock down the dirty flag, but I am not calling
  // Initialize here to clear it.

  // it should be good
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  bool paramCheckStatus = ublock2->ExecParamCheck(activeSites, false, true);
  CHECK(paramCheckStatus);

  // now change MyInt -- the check on my method makes sure it is <100
  CHECK(ublock2->ChangeArgExpr("100", 0));
  paramCheckStatus = ublock2->ExecParamCheck(activeSites, false, true);
  CHECK(!paramCheckStatus);

}


TEST(ErrorHandler)
{
  // the test above left the second blocks with MyTestMethod as its exec object
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");

  CHECK(utest != NULL);
  utest->CallExecObjErrorHandler(1);

}


TEST(ExecutionSequence)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "AnotherUTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("AnotherUTest");
  UUT_Block *block1 = utest->AppendBlock();
  UUT_Block *block2 = utest->AppendBlock();
  UUT_Block *block3 = utest->AppendBlock();

  // this method returns TM_RESULT:TM_PASS if its first arg is greater than its second
  // arg, and TM_RESULT:TM_FAIL otherwise
  UTL_TMFamily *greaterThanMethod =
    (UTL_TMFamily *)TR_FindSymbol("GreaterThanMethod", EV_MID_TM_FAMILY);
  CHECK(greaterThanMethod != NULL);

  block1->PutExecObject(*greaterThanMethod);
  block2->PutExecObject(*greaterThanMethod);
  block3->PutExecObject(*greaterThanMethod);

  flowNode->SyncMethodsToShared();
  ev_RunTime.RegisterFlowNode(flowNode);

  // with this setup block 2 will fail
  block1->ChangeArgExpr("6", 0);  // 6 is greater than 5
  block1->ChangeArgExpr("5", 1);
  block2->ChangeArgExpr("0", 0);  // 0 is not greater than 3
  block2->ChangeArgExpr("3", 1);
  block3->ChangeArgExpr("2", 0);  // 2 is greater than 1
  block3->ChangeArgExpr("1", 1);

  // set block2 ContinueOnFail to false
  block2->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, "FALSE");

  utest->Execute();

  // block 1 should have passed, but block2 should have failed and with its
  // cof=false, block3 should not have executed so will be TM_NOTEST
  const char* retValue =
    block1->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", retValue);

  retValue = block2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_FAIL", retValue);

  retValue = block3->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_NOTEST", retValue);

  // the overall block result should be fail because block 2 failed
  retValue = utest->GetResultStr();
  CHECK_EQUAL("TM_RESULT:TM_FAIL", retValue);

  // now set block 2 cof=true and should see that block3 is pass now
  block2->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, "TRUE");
  utest->Execute();
  retValue =
    block1->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", retValue);

  retValue = block2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_FAIL", retValue);

  retValue = block3->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", retValue);

  // the overall block result should still be fail because block 2 failed
  retValue = utest->GetResultStr();
  CHECK_EQUAL("TM_RESULT:TM_FAIL", retValue);

  // now make block2 pass
  block2->ChangeArgExpr("4", 0);  // 4 is greater than 3
  utest->Execute();
  retValue =
    block1->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", retValue);

  retValue = block2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", retValue);

  retValue = block3->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", retValue);

  // now the overall block result should still be pass
  retValue = utest->GetResultStr();
  CHECK_EQUAL("TM_RESULT:TM_PASS", retValue);

}


TEST(MultiExecutionSequence)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "MultiUTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("MultiUTest");
  UUT_Block *block1 = utest->AppendBlock();
  UUT_Block *block2 = utest->AppendBlock();
  UUT_Block *block3 = utest->AppendBlock();

  // this method returns TM_RESULT:TM_PASS if its first arg is greater than its second
  // arg, and TM_RESULT:TM_FAIL otherwise
  UTL_TMFamily *multiGreaterThanMethod =
    (UTL_TMFamily *)TR_FindSymbol("MultiGreaterThanMethod", EV_MID_TM_FAMILY);
  CHECK(multiGreaterThanMethod != NULL);

  block1->PutExecObject(*multiGreaterThanMethod);
  block2->PutExecObject(*multiGreaterThanMethod);
  block3->PutExecObject(*multiGreaterThanMethod);

  flowNode->SyncMethodsToShared();
  ev_RunTime.RegisterFlowNode(flowNode);

  // with this setup block 2 will fail site 1 and block 3 will fail site 4
  block1->ChangeArgExpr("Site(5,4,3,2,1)", 0);
  block1->ChangeArgExpr("Site(4,3,2,1,0)", 1);
  block2->ChangeArgExpr("Site(50, 40, 30, 20, 10)", 0);
  block2->ChangeArgExpr("Site(51, 33, 25, 15, 5)", 1);
  block3->ChangeArgExpr("Site(10, 9, 8, 7, 6)", 0);
  block3->ChangeArgExpr("Site(9, 8, 7, 8, 5)", 1);

  utest->Execute();

  // block 1 should have passed, but block2 should have failed and with its
  // cof=false, block3 should not have executed so will be TM_NOTEST
  const char* retValue =
    block1->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowMultiValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS", retValue);

  retValue = block2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowMultiValue);
  CHECK_EQUAL("TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS", retValue);

  retValue = block3->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowMultiValue);
  // Since site1 failed in block2, the site should be deactivated and therefore the result for 
  // Site1 should be TM_NOTEST
  CHECK_EQUAL("TM_RESULT:TM_NOTEST,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS", retValue);

  // the overall block result should be fail because block 2 failed
  Expr *retExpr = utest->GetResultPtr();
  retValue = retExpr->DisplayCell(ev_ShowMultiValue);
  CHECK_EQUAL("TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS", retValue);

  // now set block2 cof-false and site1 should drop out of block3
  /* this doesn't work because I am not looking at this in my method and I'm not
   * sure how to do that so leave it out for now -- I did step in and verified that
   * the code in the block execute is doing the right thing
  block2->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, 
                               "Site(FALSE,FALSE,FALSE,FALSE,FALSE)");
  utest->Execute();
  retValue =
    block1->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowMultiValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS", retValue);

  retValue = block2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowMultiValue);
  CHECK_EQUAL("TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS", retValue);

  retValue = block3->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowMultiValue);
  CHECK_EQUAL("TM_RESULT:TM_NOTEST,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS", retValue);

  // the overall block result should be fail because block 2 failed
  retExpr = utest->GetResultPtr();
  retValue = retExpr->DisplayCell(ev_ShowMultiValue);
  CHECK_EQUAL("TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS",
  retValue);
  */
}


TEST(ExprToFromBVUnits)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaUnitsUTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUnitsUTest");
  UUT_Block *ublock = utest->AppendBlock();

  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("UnitsTestMethod", EV_MID_TM_FAMILY);
  ublock->PutExecObject(*myMethod);

  flowNode->SyncMethodsToShared();
  ev_RunTime.RegisterFlowNode(flowNode);

  // check defaults
  printf("f1 = %s, f2 = %s, f3 = %s, f4 = %s\n", 
         ublock->GetArgExprStr(0, ev_ShowValue),
         ublock->GetArgExprStr(1, ev_ShowMultiValue),
         ublock->GetArgExprStr(2, ev_ShowValue),
         ublock->GetArgExprStr(3, ev_ShowMultiValue));

  // first two for each should fail -- first float must be volts, second must be Ohms
  CHECK_EQUAL(false, ublock->ChangeArgExpr("50", 0));
  CHECK_EQUAL(false, ublock->ChangeArgExpr("50A", 0));
  CHECK_EQUAL(true, ublock->ChangeArgExpr("50V", 0));
  CHECK_EQUAL("50V", ublock->GetArgExprStr(0, ev_ShowValue));
  CHECK_EQUAL(false, ublock->ChangeArgExpr("500", 1));
  CHECK_EQUAL(false, ublock->ChangeArgExpr("500A", 1));
  CHECK_EQUAL(true, ublock->ChangeArgExpr("500Ohm", 1));
  CHECK_EQUAL("500Ohm", ublock->GetArgExprStr(1, ev_ShowValue));

  // these allow anything but should pass units into the SV
  // method want A or Hz in each in order to return TM_PASS, otherwise returns TM_FAIL
  CHECK_EQUAL(true, ublock->ChangeArgExpr("1A", 2));
  CHECK_EQUAL(true, ublock->ChangeArgExpr("2Hz", 3));

  // execute the block and check the results
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  ublock->ExecParamCheck(activeSites);
  ublock->ExecInitialize(activeSites);
  ublock->Execute(activeSites);
  const char* result =
    ublock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  printf("the 1st return value from block 1 is %s\n",
         (result == NULL) ? "is NULL" : result);
  CHECK_EQUAL("TM_RESULT:TM_PASS", result);

  // the expr should let me change these but the method should fail
  CHECK_EQUAL(true, ublock->ChangeArgExpr("1V", 2));
  ublock->ExecParamCheck(activeSites);
  ublock->ExecInitialize(activeSites);
  ublock->Execute(activeSites);
  result =
    ublock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  printf("the 1st return value from block 1 is %s\n",
         (result == NULL) ? "is NULL" : result);
  CHECK_EQUAL("TM_RESULT:TM_FAIL", result);
}


TEST(SetupObjects)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);

  CHECK_EQUAL(true, utest->IsValidSetupObjectType(EVT_ON_ENTRY, EV_LEVELS));
  CHECK_EQUAL(true, utest->IsValidSetupObjectType(EVT_ON_ENTRY, EV_PAT_SETUP));
  CHECK_EQUAL(true, utest->IsValidSetupObjectType(EVT_ON_ENTRY, EV_PIN_STATE));
  CHECK_EQUAL(true, utest->IsValidSetupObjectType(EVT_ON_ENTRY, EV_FUNCTION_CALL));
  CHECK_EQUAL(true, utest->IsValidSetupObjectType(EVT_ON_ENTRY, EV_SYNC_REFERENCE));
  CHECK_EQUAL(false, utest->IsValidSetupObjectType(EVT_ON_ENTRY, EV_MICRO_FLOW));
  CHECK_EQUAL(false, utest->IsValidSetupObjectType(EVT_ON_ENTRY, EV_PAT_SEQ));

  CHECK_EQUAL(true, utest->IsValidSetupObjectType(EVT_ON_EXIT, EV_LEVELS));
  CHECK_EQUAL(true, utest->IsValidSetupObjectType(EVT_ON_EXIT, EV_PIN_STATE));
  CHECK_EQUAL(true, utest->IsValidSetupObjectType(EVT_ON_EXIT, EV_FUNCTION_CALL));
  CHECK_EQUAL(false, utest->IsValidSetupObjectType(EVT_ON_EXIT, EV_MICRO_FLOW));
  CHECK_EQUAL(false, utest->IsValidSetupObjectType(EVT_ON_EXIT, EV_PAT_SETUP));

  CHECK_EQUAL(true, utest->IsValidSetupObjectType(EVT_MASK, EV_MASK));
  CHECK_EQUAL(false, utest->IsValidSetupObjectType(EVT_MASK, EV_LEVELS));
  CHECK_EQUAL(false, utest->IsValidSetupObjectType(EVT_MASK, EV_FUNCTION_CALL));
}


TEST(ValueAndResultsDefaults)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);

  // add a new block
  UUT_Block *newBlock = utest->AppendBlock();
  newBlock->SetTitle("TmResultFuncBlock");

  // first put a function in it and execute it 
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyScopedEnumFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  newBlock->PutExecObject(*myFunc);

  // Value should be "#" and because value is a TM_RESULT, Result should be "..Value"
  Expr *valueExpr = newBlock->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::VALUE);
  CHECK_EQUAL("#", valueExpr->GetString());
  Expr *resultExpr = newBlock->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::RESULT);
  CHECK_EQUAL("..Value", resultExpr->GetString());

  // change value, then clear it and make sure it reverts to its default
  newBlock->SetCellValue(1, 3, "TM_RESULT:TM_FAIL");
  CHECK_EQUAL("TM_RESULT:TM_FAIL", valueExpr->GetValue(NATURAL_FORMAT));
  newBlock->SetCellValue(1, 3, "");
  CHECK_EQUAL("#", valueExpr->GetString());

  // now set it back and make sure it saves (I have to do this part by manual inspection)
  newBlock->SetCellValue(1, 3, "TM_RESULT:TM_FAIL");

  // change the result field then clear it and make sure it reverts to the default 
  // and does not save (again, I have to do this last part by manual inspection)
  newBlock->SetCellValue(1, 4, "TM_RESULT:TM_REPAIRABLE");
  CHECK_EQUAL("TM_RESULT:TM_REPAIRABLE", resultExpr->GetValue(NATURAL_FORMAT));

  newBlock->SetCellValue(1, 4, "");
  CHECK_EQUAL("..Value", resultExpr->GetString());
}


TEST(TestAsciiAndCopyCtor)
{
  // get the test I made above
  EVO_FlowNode *flowNode = (EVO_FlowNode *)TR_FindDisplaySymbol("DianaUTest3",
                                                                EV_UTEST);
  CHECK(flowNode != NULL);

  // put the FlowNode in a subflow so I can save it
  EVO_SubFlow *subFlow = new(BASE_SHMINFO) EVO_SubFlow("DianaSubFlow");
  subFlow->PutFlowNode(flowNode);

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);

  UUT_Block *block = utest->GetBlock(0);
  block->TurnWrappingOn();

  if (utest != NULL) {
    FILE *testOutput = fopen("DianaUTest3.uno", "w");
    CHECK(testOutput != NULL);
    if (testOutput != NULL)
      ObjectProcess::StandAloneSaving("DianaUTest3.uno", subFlow->GetSharedSubFlow(), true);
  }

  flowNode->Rename("DianaUTest3Renamed");
  CHECK_EQUAL("DianaUTest3Renamed", flowNode->GetDisplayName());
  subFlow->Rename("DianaSubFlowRenamed");

  // give the copy the same name and the same test id that the original had then
  // there won't be any diffs 
  EVO_FlowNode *flowNodeCopy = new(BASE_SHMINFO) EVO_FlowNode(*flowNode);  
  flowNodeCopy->Rename("DianaUTest3");
  flowNodeCopy->SetTestID(flowNode->GetSharedFlowNode()->GetTestIDStr());
  EVO_SubFlow *subFlowCopy = new(BASE_SHMINFO) EVO_SubFlow("DianaSubFlow");
  subFlowCopy->PutFlowNode(flowNodeCopy);

  FILE *testOutput = fopen("DianaUTest3Copy.uno", "w");
  CHECK(testOutput != NULL);
  if (testOutput != NULL)
    //DeleteMe: ObjectProcess::StandAloneSaving("DianaUTest3Copy.uno", utestCopy, true);
    ObjectProcess::StandAloneSaving("DianaUTest3Copy.uno", subFlowCopy->GetSharedSubFlow(), true);

  int diffStat = system("diff DianaUTest3.uno DianaUTest3Copy.uno");
  CHECK_EQUAL(0, diffStat);

  // now rename the copy so I can load in the evo
  //DeleteMe: utestCopy->Rename("DianaUTest3Copy");
  flowNodeCopy->Rename("DianaUTest3Copy");
  subFlowCopy->Rename("DianaSubFlowCopy");

  // Make sure DianaUTest3 does not exist
  flowNode = (EVO_FlowNode *)TR_FindDisplaySymbol("DianaUTest3", EV_UTEST);
  CHECK(flowNode == NULL);
  utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest == NULL);

  bool loadStatus = UTLoadEvoFile("DianaUTest3.uno");
  //DeleteMe: BaseSymbol *node = TR_FindDisplaySymbol("DianaUTest3", EV_UTEST); CHECK(node);
  //DeleteMe: utest = (UTL_UTest *)((EVO_FlowNode *)node)->GetExecuteObj();
  utest = TR_FindTestGroupUTest("DianaUTest3");
  CHECK(utest != NULL);

  if (utest != NULL) {
    // there should 7 blocks because the last one is the dummy block
    CHECK_EQUAL(7, utest->GetNumBlocks());
    UUT_Block *block = utest->GetBlock(0);
    CHECK(block != NULL);
    if (block != NULL) {
      CHECK_EQUAL("NewBlockTitle", block->GetTitle());
      
      CHECK(block->WrappingIsOn());

      Expr *enable = block->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
      CHECK(enable != NULL);
      if (enable != NULL)
        CHECK_EQUAL(0, enable->GetIntValue()); // should be false
      
      Expr *cof = block->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
      CHECK(cof != NULL);
      if (cof != NULL)
        CHECK_EQUAL(1, cof->GetIntValue()); // should be true

      CHECK(block->GetExecObjectName() != NULL);
      if (block->GetExecObjectName() != NULL) {
        CHECK_EQUAL("MyArithFunc", block->GetExecObjectName());
        CHECK_EQUAL(2, block->GetNumArgs());
        CHECK_EQUAL("40", block->GetArgExprStr(0, ev_ShowExpr));
      }
    }
    block = utest->GetBlock(1);
    CHECK(block != NULL);
    if (block != NULL) {
      CHECK_EQUAL("DianaBlock2", block->GetTitle());
    }
    block = utest->GetBlock(2);
    CHECK(block != NULL);
    if (block != NULL) {
      CHECK_EQUAL("DianaArrBlock", block->GetTitle());
    }
    block = utest->GetBlock(3);
    CHECK(block != NULL);
    if (block != NULL) {
      CHECK_EQUAL("DianaArrOfBlock", block->GetTitle());
    }
    block = utest->GetBlock(4);
    CHECK(block != NULL);
    if (block != NULL) {
      CHECK_EQUAL("DianaArrOfBlock2", block->GetTitle());
    }
    block = utest->GetBlock(5);
    CHECK(block != NULL);
    if (block != NULL) {
      CHECK_EQUAL("TmResultFuncBlock", block->GetTitle());
    }
    
    // eventually I will have to fill out the cell matrix for loaded tests
    // but for now I am letting ObjectProcessor do it
    block = utest->GetBlock(4);
    block->IsBeingLoadedByTestTool();
    UTL_ToolCellData cellData = block->GetCellData(UUT_Block::GetStaticNumRows() + 1, 1); //intArray1, index 0
    Expr *expr = cellData.GetExpr();
    CHECK(expr != NULL);
    CHECK_EQUAL("1", expr->GetValue(NATURAL_FORMAT));
    cellData = block->GetCellData(UUT_Block::GetStaticNumRows() + 1, 2); //intArray1, index 1
    expr = cellData.GetExpr();
    CHECK(expr != NULL);
    CHECK_EQUAL("2", expr->GetValue(NATURAL_FORMAT));

    // uncomment this for manual inspection 
    //utest->DebugDump(stdout, 0, NULL);
  }
}

TEST(ValuesAndResults)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "ValueAndResultsUTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("ValueAndResultsUTest");
  CHECK(utest != NULL);

  UUT_Block *ublock = utest->AppendBlock();
  ublock->SetTitle("ValueBlock");

  UTL_TMFamily *valueMethod =
    (UTL_TMFamily *)TR_FindSymbol("ValueMethod", EV_MID_TM_FAMILY);
  CHECK(valueMethod != NULL);
  ublock->PutExecObject(*valueMethod);

  UUT_Block *ublock2 = utest->AppendBlock();
  ublock2->SetTitle("ValueResultBlock");

  UTL_TMFamily *valueResultMethod =
    (UTL_TMFamily *)TR_FindSymbol("ValueAndResultMethod", EV_MID_TM_FAMILY);
  CHECK(valueResultMethod != NULL);
  ublock2->PutExecObject(*valueResultMethod);

  flowNode->SyncMethodsToShared();
  ev_RunTime.RegisterFlowNode(flowNode);

  // Execute 
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  ublock->ExecParamCheck(activeSites);
  ublock->ExecInitialize(activeSites);
  ublock->Execute(activeSites);

  // ValueMethod adds the two args together and puts that into Value
  // Default values for args are 10 and 20, so expect 30 in Value
  Expr valExpr("ValueAndResultsUTest.ValueBlock.Value");
  CHECK_EQUAL(30, valExpr.GetValue());

  // this method does not return a result so it should be NOTEST
  Expr resExpr("ValueAndResultsUTest.ValueBlock.Result");
  CHECK_EQUAL("TM_RESULT:TM_NOTEST", resExpr.GetValue(NATURAL_FORMAT));

  ublock2->ExecParamCheck(activeSites);
  ublock2->ExecInitialize(activeSites);
  ublock2->Execute(activeSites);

  // this one also defaults 2 int args to 10 and 20, but multiplies them
  valExpr.Change("ValueAndResultsUTest.ValueResultBlock.Value");
  CHECK_EQUAL(200, valExpr.GetValue());

  // this method sets result to TM_PASS
  resExpr.Change("ValueAndResultsUTest.ValueResultBlock.Result");
  CHECK_EQUAL("TM_RESULT:TM_PASS", resExpr.GetValue(NATURAL_FORMAT));

  BaseSymbol *lookForKeyword = TR_FindSymbol("Mode");
  printf ("TR_FindSymbol('Mode') %s\n", lookForKeyword == NULL ? "is null" : "was found");
  if (lookForKeyword) 
    printf("it %s the EV_RESERVED_WORD type\n", 
           lookForKeyword->GetType() == EV_RESERVED_WORD ? "has" : "does not have");
}



TEST (UnsignedTest)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "UnsignedUTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("UnsignedUTest");
  UUT_Block *block1 = utest->AppendBlock();

  block1->SetTitle("B1");

  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("UnsignedMethod", EV_MID_TM_FAMILY);
  block1->PutExecObject(*myMethod);
  CHECK(block1->ChangeArgExpr("Site(unsigned(1700000000), unsigned(1700000001), unsigned(1700000002),unsigned(1700000003),unsigned(1700000004))", 0));

  // make sure the factor arg got its default of 2
  Expr *factorArg = utest->GetCellData(0, UUT_Block::GetStaticNumRows() + 1, 2).GetExpr();
  CHECK_EQUAL("2", factorArg->GetValue(NATURAL_FORMAT));

  flowNode->SyncMethodsToShared();
  ev_RunTime.RegisterFlowNode(flowNode);
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());

  block1->ExecParamCheck(activeSites);
  block1->ExecInitialize(activeSites);
  block1->Execute(activeSites);

  Expr *valExpr = new(BASE_SHMINFO) Expr("UnsignedUTest.B1.Value");
  CHECK_EQUAL("3400000000,3400000002,3400000004,3400000006,3400000008", 
              valExpr->DisplayCell(ev_ShowMultiValue));
  Expr *outvalExpr = new(BASE_SHMINFO) Expr("UnsignedUTest.B1.outVal");
  CHECK_EQUAL("3400000000,3400000002,3400000004,3400000006,3400000008", 
              outvalExpr->DisplayCell(ev_ShowMultiValue));

  // now change it to 1
  CHECK(block1->ChangeArgExpr("unsigned(1)", 1));
  CHECK_EQUAL("1", factorArg->GetValue(NATURAL_FORMAT));
  block1->ExecParamCheck(activeSites);
  block1->ExecInitialize(activeSites);
  block1->Execute(activeSites);
  CHECK_EQUAL("1700000000,1700000001,1700000002,1700000003,1700000004", 
              valExpr->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("1700000000,1700000001,1700000002,1700000003,1700000004", 
              outvalExpr->DisplayCell(ev_ShowMultiValue));


  // Now use the Unsigned Array method
  UUT_Block *block2 = utest->AppendBlock();
  block2->SetTitle("B2");
  myMethod =
    (UTL_TMFamily *)TR_FindSymbol("UnsignedArrMethod", EV_MID_TM_FAMILY);
  block2->PutExecObject(*myMethod);
  flowNode->SyncMethodsToShared();
  CHECK(block2->ChangeArgExpr("1", 0));
  CHECK(block2->ChangeArgExpr("Site(Array(3410000000U,3420000000U),Array(3420000000U,3430000000U),Array(3430000000U, 3440000000U),Array(3440000000U,3450000000U),Array(3450000000U,3460000000U))", 1));
  block2->ExecParamCheck(activeSites);
  block2->ExecInitialize(activeSites);
  block2->Execute(activeSites);
  Expr outvalExpr2("UnsignedUTest.B2.arrOut");
  CHECK_EQUAL("3410000000 .. 3420000000[2]",outvalExpr2.GetValue(NATURAL_FORMAT));

  CHECK(block2->ChangeArgExpr("2", 0));
  block2->ExecParamCheck(activeSites);
  block2->ExecInitialize(activeSites);
  block2->Execute(activeSites);
  Expr outvalExpr3("UnsignedUTest.B2.arrOut");
  CHECK_EQUAL("3420000000 .. 3430000000[2]",outvalExpr3.GetValue(NATURAL_FORMAT));

  CHECK(block2->ChangeArgExpr("3", 0));
  block2->ExecParamCheck(activeSites);
  block2->ExecInitialize(activeSites);
  block2->Execute(activeSites);
  Expr outvalExpr4("UnsignedUTest.B2.arrOut");
  CHECK_EQUAL("3430000000 .. 3440000000[2]",outvalExpr4.GetValue(NATURAL_FORMAT));

  CHECK(block2->ChangeArgExpr("4", 0));
  block2->ExecParamCheck(activeSites);
  block2->ExecInitialize(activeSites);
  block2->Execute(activeSites);
  Expr outvalExpr5("UnsignedUTest.B2.arrOut");
  CHECK_EQUAL("3440000000 .. 3450000000[2]",outvalExpr5.GetValue(NATURAL_FORMAT));

  CHECK(block2->ChangeArgExpr("5", 0));
  block2->ExecParamCheck(activeSites);
  block2->ExecInitialize(activeSites);
  block2->Execute(activeSites);
  Expr outvalExpr6("UnsignedUTest.B2.arrOut");
  CHECK_EQUAL("3450000000 .. 3460000000[2]",outvalExpr6.GetValue(NATURAL_FORMAT));

}


TEST(SPR124706) 
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "UTest124706");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("UTest124706");
  UUT_Block *block1 = utest->AppendBlock();
  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("Test124706Method", EV_MID_TM_FAMILY);
  block1->PutExecObject(*myMethod);
  block1->SetTitle("B1");

  flowNode->SyncMethodsToShared();
  ev_RunTime.RegisterFlowNode(flowNode);

  // use this to look at the output array arg
  Expr *outArrExpr = new(BASE_SHMINFO) Expr("UTest124706.B1.outArr");

  // execute with no values and see that the array is invalid
  ev_SiteInfo activeSites1(EV_CURTP->GetEnabledSites());
  block1->ExecParamCheck(activeSites1);
  block1->ExecInitialize(activeSites1);
  block1->Execute(activeSites1);
  CHECK_EQUAL("INVALID ARRAY", outArrExpr->GetValue(NATURAL_FORMAT));

  // put 5s in 10 values of the output arg
  CHECK(block1->ChangeArgExpr("10", 0));
  CHECK(block1->ChangeArgExpr("5s", 1));

  ev_SiteInfo activeSites2(EV_CURTP->GetEnabledSites());
  block1->ExecParamCheck(activeSites2);
  block1->ExecInitialize(activeSites2);
  block1->Execute(activeSites2);
  CHECK_EQUAL("5.00s .. 5.00s[10]", outArrExpr->GetValue(NATURAL_FORMAT));

  // Now put in 2A and the array should be empty
  CHECK(block1->ChangeArgExpr("2A", 1));
  ev_SiteInfo activeSites3(EV_CURTP->GetEnabledSites());
  block1->ExecParamCheck(activeSites3);
  block1->ExecInitialize(activeSites3);
  block1->Execute(activeSites3);
  CHECK_EQUAL("INVALID ARRAY", outArrExpr->GetValue(NATURAL_FORMAT));
}




TEST(breakpoints)
{
    // add breakpoints in utest and block and verify they end up in the 
    // correct UTL_BreakpointSet
    const char* block1_name = "breakBlock1";
    const char* block2_name = "breakBlock2";
    const int blk1_bb_cnt = 4;
    const int blk2_bb_cnt = 4;
    const int test_bb_cnt = 4;
    const int glob_bb_cnt = 4;
    const char blk1_bb_names[blk1_bb_cnt][10] = {"b1break1","b1break2","b1break3","b1break4"};
    const char blk2_bb_names[blk2_bb_cnt][10] = {"b2break1","b2break2","b2break3","b2break4"};
    const char test_bb_names[test_bb_cnt][10] = {"t1break1","t1break2","t1break3","t1break4"};
    const char glob_bb_names[glob_bb_cnt][10] = {"GBreak1","GBbreak2","GBbreak3","b1break4"};

    EVO_FlowNode *flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "breakUTest");  
    flownode->CreateTestGroup();

    UTL_UTest *utest = TR_FindTestGroupUTest("breakUTest");
    UUT_Block *ublock1 = utest->AppendBlock();
    UUT_Block *ublock2 = utest->AppendBlock();
    ublock1->SetTitle(block1_name);
    ublock2->SetTitle (block2_name);
    CHECK(ublock1->GetParent() == utest);
    CHECK_EQUAL(ublock1->GetTitle(), block1_name);
    CHECK(ublock2->GetParent() == utest);
    CHECK_EQUAL(ublock2->GetTitle(), block2_name);
 
    flownode->SyncMethodsToShared();
    ev_RunTime.RegisterFlowNode(flownode);
   
    // Add breakpoints to each block and test
    for (int ii=0; ii<blk1_bb_cnt; ii++) {
	ublock1->AddNewBreakpoint(blk1_bb_names[ii]);
    }
    int num_blocks = utest->GetNumBlocks();
    CHECK_EQUAL (3, num_blocks); // dummy block is added to each test autmatically so account for it.
    bool blk_ok = utest->ValidBlockIndex(1);
    CHECK(blk_ok == true);
    for (int ii=0; ii<blk2_bb_cnt; ii++) {
	utest->AddNewBlockBreakpoint(1, blk2_bb_names[ii]);
    }
    for (int ii=0; ii<test_bb_cnt; ii++) {
	utest->AddNewBreakpoint(test_bb_names[ii]);
    }

    // The block breakpoint sets and the test breakpoint set sould now have All 
    // selected breakpoints. The test breakpointset should have Some because the ones
    // from the blocks should be set to used only and not selected in the test.
    CHECK_EQUAL (ublock1->GetBreakpointState(), "All");
    CHECK_EQUAL (utest->GetBlockBreakpointState(1), "All");
    CHECK_EQUAL (utest->GetBreakpointState(), "Some");

    // check each BreakpointList that it matches.  The Test is a super set of the blocks.
    blk_ok = utest->ValidBlockIndex(0);
    CHECK(blk_ok == true);
    UTL_BreakpointList blk1_blist = utest->GetBlockBreakpointList(0);
    CHECK_EQUAL (blk1_bb_cnt, blk1_blist.size());
    int jj=0;
    for(UTL_BreakpointList::const_iterator iter = blk1_blist.begin(); iter != blk1_blist.end(); iter++) {
	CHECK_EQUAL (iter->name.c_str(), blk1_bb_names[jj++]);
    }    
    UTL_BreakpointList blk2_blist = ublock2->GetBreakpointList();
    CHECK_EQUAL (blk2_bb_cnt, blk2_blist.size());
    jj=0;
    for(UTL_BreakpointList::const_iterator iter = blk2_blist.begin(); iter != blk2_blist.end(); iter++) {
	CHECK_EQUAL (iter->name.c_str(), blk2_bb_names[jj++]);
    }
    // test breakpoint list is the superset of it's block plus it's set.
    UTL_BreakpointList test_blist = utest->GetBreakpointList();
    CHECK_EQUAL (blk1_bb_cnt+blk2_bb_cnt+test_bb_cnt, test_blist.size());
    int xx=0, yy=0, zz=0;
    jj=0;
    for(UTL_BreakpointList::const_iterator iter = test_blist.begin(); iter != test_blist.end(); iter++) {
	//printf("Name=%s\n",iter->name.c_str()); 
	if (jj < blk1_bb_cnt) {
	  CHECK_EQUAL (iter->name.c_str(), blk1_bb_names[xx++]);  
	}
	else if (jj < (blk1_bb_cnt + blk2_bb_cnt)) {
	    CHECK_EQUAL (iter->name.c_str(), blk2_bb_names[yy++]);
	}
	else {
	    CHECK_EQUAL (iter->name.c_str(), test_bb_names[zz++]);
	}
	jj++;
    }

    //select a breakpoint entry to block1 and verify it's in the set.
    UTL_BreakpointListEntry &entry = blk1_blist.front();
    CHECK_EQUAL (entry.flags.selected, 1);

    entry.flags.selected = 0;
    ublock1->SetBreakpointList(blk1_blist);

    UTL_BreakpointList blk1_mlist = ublock1->GetBreakpointList();
    CHECK_EQUAL (blk1_bb_cnt, blk1_mlist.size());

    UTL_BreakpointListEntry &entry2 = blk1_mlist.front();
    CHECK_EQUAL (entry2.flags.selected, 0);

    // select a breakpoint entry to block2 and verify it's in the set.
    UTL_BreakpointListEntry &entry3 = blk2_blist.front();
    CHECK_EQUAL (entry3.flags.selected, 1);

    entry3.flags.selected = 0;
    utest->SetBlockBreakpointList(1, blk2_blist);

    UTL_BreakpointList blk2_mlist = utest->GetBlockBreakpointList(1);
    CHECK_EQUAL (blk2_bb_cnt, blk2_mlist.size());
    
    UTL_BreakpointListEntry &entry4 = blk2_mlist.front();
    CHECK_EQUAL (entry4.flags.selected, 0);

    // Verify the test interface
    UTL_BreakpointList test_mlist = utest->GetBreakpointList();
    UTL_BreakpointListEntry &entry5 = test_mlist.front();
    CHECK_EQUAL (entry5.flags.selected, 0);
    CHECK_EQUAL (entry5.name.c_str(), blk1_bb_names[0]);

    // The block breakpoint sets and the test breakpoint set sould now have Some 
    // selected breakpoints
    CHECK_EQUAL (utest->GetBlockBreakpointState(0), "Some");
    CHECK_EQUAL (ublock2->GetBreakpointState(), "Some");
    CHECK_EQUAL (utest->GetBreakpointState(), "Some");

    // get the full names of all the breakpoints
    // The global OnFail breakpoint is first.
    // The order the breakpoint sets are created are:
    // Test (block1, block2, then test breapoints in this set)
    // Block0 
    // Block1 
    UTL_BreakpointList core_list = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_Used);
    jj = 0;
    xx = 0;
    yy = 0;
    zz = 0;
    char fullname[BUFSIZ];
    bool first_bp = true;
    for(UTL_BreakpointList::const_iterator iter = core_list.begin(); iter != core_list.end(); iter++) {
	// fprintf (stdout, "%d %s %s %s\n", jj, iter->testgroup_name.c_str(), iter->block_name.c_str(), iter->name.c_str());
	if (first_bp == true) {
	    CHECK_EQUAL("OnFail", iter->GetName());
	    first_bp = false;
	}
	else {
	    int test_bkpt_cnt = blk1_bb_cnt + blk2_bb_cnt + test_bb_cnt;
	    if (jj < test_bkpt_cnt) {
		CHECK_EQUAL ("", iter->block_name.c_str());  // test should not have a block name
		CHECK_EQUAL (flownode->GetDisplayName(), iter->testgroup_name.c_str()); 
		if (zz < blk1_bb_cnt) {
		    CHECK_EQUAL ( blk1_bb_names[zz], iter->name.c_str());
		    sprintf(fullname, "%s.%s", flownode->GetDisplayName(), blk1_bb_names[zz]);
		    CHECK_EQUAL(fullname, iter->GetFullName());
	    	
		}
		else if (zz < blk1_bb_cnt+blk2_bb_cnt) {
		    CHECK_EQUAL ( blk2_bb_names[zz-blk1_bb_cnt], iter->name.c_str());
		    sprintf(fullname, "%s.%s", flownode->GetDisplayName(), blk2_bb_names[zz-blk1_bb_cnt]);
		    CHECK_EQUAL(fullname, iter->GetFullName());
		}
		else {
		    CHECK_EQUAL ( test_bb_names[zz-blk1_bb_cnt-blk2_bb_cnt], iter->name.c_str());
		    sprintf(fullname, "%s.%s", flownode->GetDisplayName(), test_bb_names[zz-blk1_bb_cnt-blk2_bb_cnt]);
		    CHECK_EQUAL(fullname, iter->GetFullName());
		}
		zz++;
	    }
	    else if (jj < test_bkpt_cnt + blk1_bb_cnt) {
		xx = jj-test_bkpt_cnt;
		CHECK_EQUAL ( blk1_bb_names[xx], iter->GetName());
		CHECK_EQUAL (block1_name, iter->block_name.c_str());
		CHECK_EQUAL (flownode->GetDisplayName(), iter->testgroup_name.c_str());
		sprintf(fullname, "%s.%s.%s", flownode->GetDisplayName(), block1_name, blk1_bb_names[xx]);
		CHECK_EQUAL(fullname, iter->GetFullName());
	    }
	    else {
		yy = jj-(test_bkpt_cnt + blk1_bb_cnt);
		CHECK_EQUAL ( blk2_bb_names[yy], iter->name.c_str());
		CHECK_EQUAL (block2_name, iter->block_name.c_str());
		CHECK_EQUAL (flownode->GetDisplayName(), iter->testgroup_name.c_str());  
		sprintf(fullname, "%s.%s.%s", flownode->GetDisplayName(), block2_name, blk2_bb_names[yy]);
		CHECK_EQUAL(fullname, iter->GetFullName());
	    }
	    jj++;
	}
    }    
}


TEST (MoveBlockBreakpoints)
{
    const char* block1_name = "BBlock1";
    const int blk1_bb_cnt = 4;
    const char blk1_bb_names[blk1_bb_cnt][10] = {"bbreak1","bbreak2","bbreak3","bbreak4"};
  
    EVO_FlowNode *flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "breakMoveTest");  
    flownode->CreateTestGroup();

    UTL_UTest *utest = TR_FindTestGroupUTest("breakMoveTest");
    UUT_Block *ublock1 = utest->AppendBlock();
    ublock1->SetTitle(block1_name);
    CHECK(ublock1->GetParent() == utest);
    CHECK_EQUAL(ublock1->GetTitle(), block1_name);
    CHECK_EQUAL(0, ublock1->GetBlockNumber());

    flownode->SyncMethodsToShared();
    ev_RunTime.RegisterFlowNode(flownode);

    // Add breakpoints to each block and test
    for (int ii=0; ii<blk1_bb_cnt; ii++) {
	ublock1->AddNewBreakpoint(blk1_bb_names[ii]);
    }

    // The block breakpoint sets and the test breakpoint set sould now have All 
    // selected breakpoints
    CHECK_EQUAL (ublock1->GetBreakpointState(), "All");

    // check the block BreakpointList that it matches.
    UTL_BreakpointList blk1_blist = ublock1->GetBreakpointList();
    CHECK_EQUAL (blk1_bb_cnt, blk1_blist.size());
    int jj=0;
    for(UTL_BreakpointList::const_iterator iter = blk1_blist.begin(); iter != blk1_blist.end(); iter++) {
	CHECK_EQUAL (iter->name.c_str(), blk1_bb_names[jj++]);
    }

    //Add a block before this block and then verify breakpoints moved with the block.
     UUT_Block *ublock0 = utest->InsertBlock(0);
     CHECK_EQUAL(0, ublock0->GetBlockNumber());

     // verify block 1 still has breakpoints
    UTL_BreakpointList blk1_blist2 = ublock1->GetBreakpointList();
    CHECK_EQUAL (blk1_bb_cnt, blk1_blist2.size());
    jj=0;
    for(UTL_BreakpointList::const_iterator iter = blk1_blist2.begin(); iter != blk1_blist2.end(); iter++) {
	CHECK_EQUAL (iter->name.c_str(), blk1_bb_names[jj++]);
    }

    // delete the 0 block and verify breakpoints move
    utest->DeleteBlock(0);
    CHECK_EQUAL(0, ublock1->GetBlockNumber());

    // verify block 1 still has breakpoints
    UTL_BreakpointList blk1_blist3 = ublock1->GetBreakpointList();
    CHECK_EQUAL (blk1_bb_cnt, blk1_blist3.size());
    jj=0;
    for(UTL_BreakpointList::const_iterator iter = blk1_blist3.begin(); iter != blk1_blist3.end(); iter++) {
	CHECK_EQUAL (iter->name.c_str(), blk1_bb_names[jj++]);
    }
}

TEST(breakpointMethod)
{
    const char* block1_name = "BBlock1";
    const int blk1_bb_cnt = 4;
    const char blk1_bb_names[blk1_bb_cnt][10] = {"bbreak1","bbreak2","bbreak3","bbreak4"};
    
    EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "breakMUTest");  
    flowNode->CreateTestGroup();

    UTL_UTest *utest = TR_FindTestGroupUTest("breakMUTest");
    UUT_Block *ublock1 = utest->AppendBlock();
    ublock1->SetTitle(block1_name);
    CHECK(ublock1->GetParent() == utest);
    CHECK_EQUAL(ublock1->GetTitle(), block1_name);

    flowNode->SyncMethodsToShared();
    ev_RunTime.RegisterFlowNode(flowNode);

    // Add breakpoints to each block and test
    for (int ii=0; ii<blk1_bb_cnt; ii++) {
	ublock1->AddNewBreakpoint(blk1_bb_names[ii]);
    }

    // The block breakpoint sets and the test breakpoint set sould now have All 
    // selected breakpoints
    CHECK_EQUAL (ublock1->GetBreakpointState(), "All");

    // check the block BreakpointList that it matches.
    UTL_BreakpointList blk1_blist = ublock1->GetBreakpointList();
    CHECK_EQUAL (blk1_bb_cnt, blk1_blist.size());
    int jj=0;
    for(UTL_BreakpointList::const_iterator iter = blk1_blist.begin(); iter != blk1_blist.end(); iter++) {
	CHECK_EQUAL (iter->name.c_str(), blk1_bb_names[jj++]);
    }

    UTL_TMFamily *myMethod
	= (UTL_TMFamily*)TR_FindSymbol("BreakpointTestMethod", EV_MID_TM_FAMILY);
    CHECK(myMethod != NULL);

    // replace the current block with this method
    ublock1->PutExecObject(*myMethod);
    flowNode->SyncMethodsToShared();

    // check the block breakpoint list that it matches what was in the method
    const int numnames = 3;
    const char bpnames[numnames][10] = {"Break1", "Break2", "Break3"};
    const char bpgnames[numnames][10] = {"Breakg1", "Breakg2", "Breakg3"};

    
    CHECK_EQUAL (ublock1->GetBreakpointState(), "None");

    // check the block BreakpointList that it matches.
    UTL_BreakpointList blk1_blist2 = ublock1->GetBreakpointList();
    CHECK_EQUAL (numnames, blk1_blist2.size());
    jj=0;
    for(UTL_BreakpointList::const_iterator iter = blk1_blist2.begin(); iter != blk1_blist2.end(); iter++) {
	CHECK_EQUAL (iter->name.c_str(), bpnames[jj++]);
	CHECK (iter->flags.used);
	CHECK (!iter->flags.selected);
    }

    // check the global breakpoints now that they have what came from themethod.
    UTL_BreakpointCore *bp_core = EV_CURTP->GetBreakpointCore();
    CHECK(bp_core != NULL);
    if (bp_core == NULL) return;

    UTL_BreakpointList g_blist = bp_core->GetList( UTL_BPL_Register_Global );

    CHECK_EQUAL (numnames+1, g_blist.size());  // OnFail is in the Global list always
    jj=0;
    bool first_iter = true;
    for(UTL_BreakpointList::const_iterator iter = g_blist.begin(); iter != g_blist.end(); iter++) {
	if (first_iter) {
	    CHECK_EQUAL (iter->name.c_str(), "OnFail");
	    CHECK (iter->flags.used); 
	    first_iter = false;
	}
	else {
	    CHECK_EQUAL (iter->name.c_str(), bpgnames[jj++]);
	    CHECK (iter->flags.used);
	    CHECK (!iter->flags.selected);
	}
    }

    // Test to make sure if globals are marked as used that they do not show up twice in the list.
    UTL_BreakpointSet *glob_set = EV_CURTP->GetBreakpoints();
    UTL_BreakpointList glob_list = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_Register_Global);
    glob_set->SetFromBreakpointList(glob_list);
    UTL_BreakpointList all_list = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_All);
    jj = 0;
    for(UTL_BreakpointList::const_iterator iter = all_list.begin(); iter != all_list.end(); iter++) {
	// debugOstream << "name: " << iter->GetFullName() << std::endl;
	if (jj == 0) {
	    CHECK_EQUAL (iter->GetFullName(), "OnFail");
	}
	else if (jj < numnames+1) {
	    CHECK_EQUAL (iter->GetFullName(), bpgnames[jj-1]);
	}
	else { 
	    // test the next one to make sure globals are not duplicated.
	    // the next breakpoint after globals is from the previos test so hard code the value.
	    // the point of the test is to make sure the duplicate global is gone.
	    CHECK_EQUAL (iter->name.c_str(), "b1break1");
	    break;
	}
	jj++;
    }

    // Test local breakpoints.
    // Local Breakpoints are in the block and flownode for that block.
    jj=0;
    char fullname[BUFSIZ];
    UTL_BreakpointList loc_list = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_Register_Local);
    for(UTL_BreakpointList::const_iterator iter = loc_list.begin(); iter != loc_list.end(); iter++) {
	if (jj < numnames) {
	    sprintf(fullname, "%s.%s", flowNode->GetDisplayName(), bpnames[jj]);
	    CHECK_EQUAL(fullname, iter->GetFullName());
	}      
	else {
	    sprintf(fullname, "%s.%s.%s", flowNode->GetDisplayName(), block1_name, bpnames[jj-numnames]);
	    CHECK_EQUAL(fullname, iter->GetFullName());
	}
	jj++;   
    }
    // Add CellData calls for breakpoints
    // GetBreakpointState is row 1 col 6.
    CHECK_EQUAL("None", utest->GetCellData(0,1,6).GetBreakpointState());
}



TEST(MultiSiteArray_SPR128321_Func)
{
  // This test overall makes sure that when an expr A is dependent on expr B, and B
  // changes, that A is correctly getting retranslated.


  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "SPR128321");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("SPR128321");
  CHECK(utest != NULL);
  UUT_Block *block = utest->AppendBlock();
  CHECK(block != NULL);

  // try simple int first
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("SetIntS", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  block->PutExecObject(*myFunc);

  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *myint1 = prog->CreateGlobalExpr(BASE_SHMINFO, "Int1");
  myint1->Change("5");
  block->ChangeArgExpr("evTP.Int1", 0);

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());          
  block->ExecParamCheck(activeSites);
  block->ExecInitialize(activeSites);
  block->Execute(activeSites);
  CHECK_EQUAL("5", block->GetArg(1)->GetValue(NATURAL_FORMAT));

  myint1->Change("42");
  block->Execute(activeSites);
  CHECK_EQUAL("42", block->GetArg(1)->GetValue(NATURAL_FORMAT));


  // now try with a multi-site int
  block = utest->AppendBlock();
  CHECK(block != NULL);

  myFunc = (UTL_FuncDescriptor*)TR_FindSymbol("SetIntM", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  block->PutExecObject(*myFunc);
  Expr *myint2 = prog->CreateGlobalExpr(BASE_SHMINFO, "Int2");
  myint2->Change("6");
  Expr *myint3 = prog->CreateGlobalExpr(BASE_SHMINFO, "Int3");
  myint3->Change("7");
  Expr *myint4 = prog->CreateGlobalExpr(BASE_SHMINFO, "Int4");
  myint4->Change("8");
  Expr *myint5 = prog->CreateGlobalExpr(BASE_SHMINFO, "Int5");
  myint5->Change("9");
  block->ChangeArgExpr("Site(evTP.Int1,evTP.Int2,evTP.Int3,evTP.Int4,evTP.Int5)", 0);
  block->Execute(activeSites);
  CHECK_EQUAL("42,6,7,8,9", block->GetArg(1)->DisplayCell(ev_ShowMultiValue));

  myint2->Change("60");
  block->Execute(activeSites);
  CHECK_EQUAL("42,60,7,8,9", block->GetArg(1)->DisplayCell(ev_ShowMultiValue));


  // now try with a multi-site array
  block = utest->AppendBlock();
  CHECK(block != NULL);
  myFunc = (UTL_FuncDescriptor*)TR_FindSymbol("SetMultiSiteArrayFunc", 
                                              EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  block->PutExecObject(*myFunc);

  CHECK_EQUAL(2, block->GetNumArgs());

  CHECK_EQUAL("IM1DIn", block->GetArgName(0));
  CHECK_EQUAL("IM1DOut", block->GetArgName(1));

  Expr *site1 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArrSite1");
  site1->Change("IntArray(1,2,3,4)");
  Expr *site2 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArrSite2");
  site2->Change("IntArray(5,6,7,8)");
  Expr *site3 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArrSite3");
  site3->Change("IntArray(9,10,11,12)");
  Expr *site4 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArrSite4");
  site4->Change("IntArray(13,14,15,16)");
  Expr *site5 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArrSite5");
  site5->Change("IntArray(17,18,19,20)");

  block->ChangeArgExpr("Site(evTP.IntArrSite1, evTP.IntArrSite2, evTP.IntArrSite3, evTP.IntArrSite4, evTP.IntArrSite5)", 0);
  Expr *input = block->GetArg(0);
  Expr *output = block->GetArg(1);                                    

  CHECK_EQUAL("#", output->GetString());

  printf("Original Input param = %s\n",  input->DisplayCell(ev_ShowMultiValue));
  printf("Original Output param = %s\n", output->DisplayCell(ev_ShowMultiValue));
  
  // execute the block and check the results
  block->Execute(activeSites);
  printf("Input param  = %s\n", input->DisplayCell(ev_ShowMultiValue));
  printf("Output param = %s\n", output->DisplayCell(ev_ShowMultiValue));
  
  CHECK_EQUAL(input->DisplayCell(ev_ShowMultiValue), output->DisplayCell(ev_ShowMultiValue));

  site2->Change("IntArray(50,60,70,80)");

  printf("Input param change  = %s\n", input->DisplayCell(ev_ShowMultiValue));
  printf("Output param change before execute = %s\n", output->DisplayCell(ev_ShowMultiValue));

  block->Execute(activeSites);

  printf("Input param change  = %s\n", input->DisplayCell(ev_ShowMultiValue));
  printf("Output param change after execute = %s\n", output->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL(input->DisplayCell(ev_ShowMultiValue), output->DisplayCell(ev_ShowMultiValue));
}


TEST(MultiSiteChangingSites128697)
{
  // This is related to the work tested above for multisite values, namely a stale
  // cache, but for a slightly different reason. If not all the sites are enabled,
  // and the test is executed and parameters translated only for the enabled sited,
  // and then different sites are enabled the cache thinks it is ok because the expr
  // value hasn't changed. 
  // 
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "SPR128697");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("SPR128697");
  CHECK(utest != NULL);
  UUT_Block *block = utest->AppendBlock();
  CHECK(block != NULL);

  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("SetIntM", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  block->PutExecObject(*myFunc);


  // these evTP vars were created in the previous test and are currently
  // 42,60,7,8,9 respectively.

  block->ChangeArgExpr("Site(evTP.Int1,evTP.Int2,evTP.Int3,evTP.Int4,evTP.Int5)", 0);
  CHECK_EQUAL("42,60,7,8,9", block->GetArg(0)->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("??", block->GetArg(1)->DisplayCell(ev_ShowMultiValue));

  // tried to disable sites 2 and 5 and execute the block, but it doesn't produce the
  // behavior I am trying to test because these sites are not passed into the translator
  //
  // I am currently always translating the enabled sites in the test prog and I
  // cannot figure out hot to change those programmatically (no API in TestProg for it)
  //
  ev_SiteInfo enabledSites(EV_CURTP->GetEnabledSites());
  enabledSites.RemoveSite(2);
  enabledSites.RemoveSite(5);

  ev_SiteIterator siteLoop(enabledSites);
  for (ev_SiteNumber site = siteLoop.Start(); !siteLoop.Done(); site = siteLoop.Next()) {
    debugOstream << "site " << site << " is in my enabled site list" << endl;
  }

  block->Execute(enabledSites);

  // 
  // I can't actually test this -- problem is that 
  //CHECK_EQUAL("42,??,7,8,??", block->GetArg(1)->DisplayCell(ev_ShowMultiValue));


}


TEST(TestBlockClipboardTest)
{

  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "UTestForClipboardTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("UTestForClipboardTest");
  UUT_Block *ublock0 = utest->AppendBlock();
  CHECK_EQUAL(0, ublock0->GetBlockNumber());
  UUT_Block *ublock2 = utest->AppendBlock();
  CHECK_EQUAL(1, ublock2->GetBlockNumber());
  UUT_Block *ublock3 = utest->AppendBlock();
  CHECK_EQUAL(2, ublock3->GetBlockNumber());
  UUT_Block *ublock1 = utest->InsertBlock(1);
  CHECK_EQUAL(0, ublock0->GetBlockNumber());
  CHECK_EQUAL(1, ublock1->GetBlockNumber());
  CHECK_EQUAL(2, ublock2->GetBlockNumber());
  CHECK_EQUAL(3, ublock3->GetBlockNumber());
  int numBlocks = utest->GetNumBlocks(false);
  CHECK_EQUAL(4, numBlocks);

  UTL_UTestBlockClipboard  *clipboard = EV_CURTP->GetUTestBlockClipboard();
  clipboard->Copy(ublock0);
  clipboard->Copy(ublock1);
  clipboard->Paste(utest, numBlocks);
  numBlocks = utest->GetNumBlocks(false);
  CHECK_EQUAL(6, numBlocks);

  for (int i = 0; i < numBlocks; i++) {
      UUT_Block *blk = utest->GetBlock(i);
      printf("Block[%d] = %s\n", i, blk->GetTitle());
  }   
  clipboard->Paste(utest, 1);
  numBlocks = utest->GetNumBlocks(false);
  for (int i = 0; i < numBlocks; i++) {
      UUT_Block *blk = utest->GetBlock(i);
      printf("Block[%d] = %s\n", i, blk->GetTitle());
  } 
  clipboard->Clear();
  CHECK_EQUAL(clipboard->IsEmpty(), true);
}

TEST(DeniseFunctionTest)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "SPR128450");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("SPR128450");
  CHECK(utest != NULL);
  UUT_Block *block = utest->AppendBlock();
  CHECK(block != NULL);
  UTL_FuncDescriptor *myFunc =
      (UTL_FuncDescriptor*)TR_FindSymbol("Denise::DeniseAddFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  block->PutExecObject(*myFunc);
  int numParams = block->GetNumArgs();
  // There should be 2 args
  CHECK_EQUAL(2, numParams);
  CHECK_EQUAL("i1", block->GetArgName(0));
  CHECK_EQUAL("i2", block->GetArgName(1));

  // Set i1 to 11, i2 22
  CHECK(block->ChangeArgExpr("11", 0));
  const Expr* i1 = block->GetArg(0);
  CHECK_EQUAL("11", i1->GetValue(NATURAL_FORMAT));
  CHECK(block->ChangeArgExpr("22", 1));
  const Expr* i2 = block->GetArg(1);
  CHECK_EQUAL("22", i2->GetValue(NATURAL_FORMAT));

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());          
  block->ExecParamCheck(activeSites);
  block->ExecInitialize(activeSites);
  block->Execute(activeSites);
 
  const char* retValue =
    block->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("33", retValue);
}

TEST(DeniseAddMethodTest)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "SPR128450_1");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("SPR128450_1");
  UUT_Block *block1 = utest->AppendBlock();
  block1->SetTitle("DeniseAddBlock");

  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("DeniseAddMethod", EV_MID_TM_FAMILY);
  block1->PutExecObject(*myMethod);

  CHECK(block1->ChangeArgExpr("10", 0));
  CHECK(block1->ChangeArgExpr("20", 1));

   flowNode->SyncMethodsToShared();
   ev_RunTime.RegisterFlowNode(flowNode);

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());          
  block1->ExecParamCheck(activeSites);
  block1->ExecInitialize(activeSites);
  block1->Execute(activeSites);

  CHECK_EQUAL("30", block1->GetArg(2)->GetValue(NATURAL_FORMAT));
/* Comment out unter PreProcessor is ready for testing
  UTL_FuncDescriptor *myFunc =
       (UTL_FuncDescriptor*)TR_FindSymbol("Denise::DeniseAddMethod::GetAddCounter", EV_MID_FUNC_DESCRIPTOR);
   CHECK(myFunc != NULL);

   UTL_FuncDescriptor *myFunc1 =
        (UTL_FuncDescriptor*)TR_FindSymbol("DeniseSubtractMethod::GetSubCounter", EV_MID_FUNC_DESCRIPTOR);
    CHECK(myFunc1 != NULL);


   UTL_FuncDescriptor *myFunc2 =
        (UTL_FuncDescriptor*)TR_FindSymbol("MyTestMethod::GetMyCounter", EV_MID_FUNC_DESCRIPTOR);
    CHECK(myFunc2 != NULL);
*/

}
TEST(DeniseSubtractMethodTest)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "SPR128450_2");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("SPR128450_2");
  UUT_Block *block1 = utest->AppendBlock();
  block1->SetTitle("DeniseSubtractBlock");

  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("Denise::DeniseSubtractMethod", EV_MID_TM_FAMILY);
  block1->PutExecObject(*myMethod);

  CHECK(block1->ChangeArgExpr("50", 0));
  CHECK(block1->ChangeArgExpr("20", 1));

   flowNode->SyncMethodsToShared();
   ev_RunTime.RegisterFlowNode(flowNode);

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());          
  block1->ExecParamCheck(activeSites);
  block1->ExecInitialize(activeSites);
  block1->Execute(activeSites);

  CHECK_EQUAL("30", block1->GetArg(2)->GetValue(NATURAL_FORMAT));
}


TEST(TestSPR128129)
{
  // This is the SPR which added code that clears the output args before each
  // execution. The method and function below have lots of different types of output
  // args and the execution makes sure they have been cleared in the manner expected
  // and if so passes, otherwise fails.
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "SPR128129UT");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("SPR128129UT");
  UUT_Block *block1 = utest->AppendBlock();
  block1->SetTitle("B1");
  UUT_Block *block2 = utest->AppendBlock();
  block2->SetTitle("B2");

  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("Test128129Method", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  block1->PutExecObject(*myMethod);

  // All output array-ofs must be already be presized. In the normal usage, there
  // won't be an array-of group that is only outputs, and the outputs have to be
  // the same size as the inputs. So it doesn't make sense to let them size these
  // from their methods.
  block1->PreSizeArrayOf(12, 3);
  block1->PreSizeArrayOf(13, 3);

  UTL_FuncDescriptor *myFunc =
      (UTL_FuncDescriptor*)TR_FindSymbol("Test128129Function", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  block2->PutExecObject(*myFunc);
  block2->PreSizeArrayOf(12, 3);
  block2->PreSizeArrayOf(13, 3);


  flowNode->SyncMethodsToShared();
  ev_RunTime.RegisterFlowNode(flowNode);
  utest->Execute();

  Expr expr1("SPR128129UT.B1.Result");
  Expr expr2("SPR128129UT.B2.Value");
  CHECK_EQUAL("TM_RESULT:TM_PASS", expr1.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("TRUE", expr2.GetValue(NATURAL_FORMAT));
}

TEST(DisplayIf) 
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DisplayIfTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("DisplayIfTest");
  UUT_Block *block1 = utest->AppendBlock();
  block1->SetTitle("B1");

  // This has an EnumS<COLOR> and 3 IntS parameters, a, b, and c, where b is
  // displayed only if the COLOR is RED, which it is by default.
  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("DisplayIfMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  block1->PutExecObject(*myMethod);

  int rowsExpected = UUT_Block::GetStaticNumRows() + 2;
  int colsExpected = 5;
  CHECK_EQUAL(rowsExpected, utest->GetNumCellRows(0)); // 4 rows expected in block 0
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(0, UUT_Block::GetStaticNumRows())); // 5 columns expected in
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(0, UUT_Block::GetStaticNumRows() + 1)); // block 0, rows 2 and 3

  // these are all the defualt values of the arguments
  int startRow = UUT_Block::GetStaticNumRows();
  Expr *expr = utest->GetCellData(0,startRow + 1,1).GetExpr();
  CHECK_EQUAL("COLOR:RED", expr->GetValue(NATURAL_FORMAT));
  expr = utest->GetCellData(0,startRow + 1, 2).GetExpr();
  CHECK_EQUAL("1", expr->GetValue(NATURAL_FORMAT));
  expr = utest->GetCellData(0,startRow + 1, 3).GetExpr();
  CHECK_EQUAL("2", expr->GetValue(NATURAL_FORMAT));
  expr = utest->GetCellData(0,startRow + 1, 4).GetExpr();
  CHECK_EQUAL("3", expr->GetValue(NATURAL_FORMAT));

  utest->SetCellValue(0,startRow + 1, 1, "COLOR:GREEN");
  expr = utest->GetCellData(0,startRow + 1, 1).GetExpr();
  CHECK_EQUAL("COLOR:GREEN", expr->GetValue(NATURAL_FORMAT));

  // b should be display-if'd off and there should only be 4 columns in the 3rd and
  // 4th rows (indices 2 and 3)
  colsExpected = 4;

  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(0, startRow)); // 4 columns expected in
  CHECK_EQUAL(colsExpected, utest->GetNumCellCols(0, startRow + 1)); // block 0, rows 2 and 3

}

TEST(LTETestNumbers)
{
    BaseSymbol * limitTable1 = TR_FindSymbol("LimitTable1");
    BaseSymbol * limitTable2 = TR_FindSymbol("LimitTable2");
    CHECK(limitTable1 && limitTable2);

    EV_CURTP->SetActiveLimitTable(limitTable1);


    EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "LTETest");  
    flowNode->CreateTestGroup();

    UTL_UTest *utest = TR_FindTestGroupUTest("LTETest");
    utest->AppendBlock()->SetTitle("B1");
    utest->AppendBlock()->SetTitle("B2");
    utest->AppendBlock()->SetTitle("B3");

    CHECK(utest->GetTestNumbers().empty());
    CHECK_EQUAL(0, utest->GetShmTestNumbers().GetSize());

    utest->RegisterTestNumber(
        1,      // block index
        1024,   // test num
        NULL    // limit struct
    );
    CHECK_EQUAL(1, utest->GetTestNumbers().size());
    CHECK_EQUAL(1, utest->GetShmTestNumbers().GetSize());
    utest->RegisterTestNumber(
        0,      // block index
        1234,   // test num
        NULL    // limit struct
    );
    CHECK_EQUAL(2, utest->GetTestNumbers().size());
    CHECK_EQUAL(2, utest->GetShmTestNumbers().GetSize());
    utest->RegisterTestNumber(
        2,      // block index
        42,     // test num
        NULL    // limit struct
    );
    CHECK_EQUAL(3, utest->GetTestNumbers().size());
    CHECK_EQUAL(3, utest->GetShmTestNumbers().GetSize());

    for(size_t it = 0; it < utest->GetShmTestNumbers().GetSize(); ++it)
    {
        int val = utest->GetShmTestNumbers()[it];
        CHECK(utest->GetTestNumbers().count(val));
    }

    CHECK_EQUAL(0, utest->GetTestNumbers().count(1));
    CHECK_EQUAL(1, utest->GetTestNumbers().count(1024));
    CHECK_EQUAL(1, utest->GetTestNumbers().count(1234));
    CHECK_EQUAL(1, utest->GetTestNumbers().count(42));

    utest->ClearTestNumbers(0);

    // This is lazily updated the next time GetTestNumbers is called
    // Usually this will happen when the Test finishes executing
    CHECK_EQUAL(0, utest->GetShmTestNumbers().GetSize());

    CHECK_EQUAL(2, utest->GetTestNumbers().size());
    CHECK_EQUAL(2, utest->GetShmTestNumbers().GetSize());

    for(size_t it = 0; it < utest->GetShmTestNumbers().GetSize(); ++it)
    {
        int val = utest->GetShmTestNumbers()[it];
        CHECK(utest->GetTestNumbers().count(val));
    }

    utest->ClearTestNumbers();
    CHECK_EQUAL(0, utest->GetShmTestNumbers().GetSize());
    CHECK_EQUAL(0, utest->GetTestNumbers().size());
    CHECK_EQUAL(0, utest->GetShmTestNumbers().GetSize());


    utest->RegisterTestNumber(
        1,      // block index
        1,      // test num
        NULL    // limit struct
    );
    CHECK_EQUAL(1, utest->GetShmTestNumbers().GetSize());
    CHECK_EQUAL(1, utest->GetTestNumbers().size());
    
    // this clears shmem test number caches
    EV_CURTP->SetActiveLimitTable(limitTable2);
    
    // Again, this is lazily updated the next time GetTestNumbers is called
    // Usually this will happen when the Test finishes executing
    CHECK_EQUAL(0, utest->GetShmTestNumbers().GetSize());
    CHECK_EQUAL(0, utest->GetTestNumbers().size());
    CHECK_EQUAL(0, utest->GetShmTestNumbers().GetSize());

    utest->RegisterTestNumber(
        0,      // block index
        0,      // test num
        NULL    // limit struct
    );
    utest->RegisterTestNumber(
        1,      // block index
        1,      // test num
        NULL    // limit struct
    );
    utest->RegisterTestNumber(
        2,      // block index
        2,      // test num
        NULL    // limit struct
    );

    CHECK_EQUAL(3, utest->GetShmTestNumbers().GetSize());
    CHECK_EQUAL(3, utest->GetTestNumbers().size());

    utest->DeleteBlock(1);
    
    // Again, this is lazily updated the next time GetTestNumbers is called
    // Usually this will happen when the Test finishes executing
    CHECK_EQUAL(3, utest->GetShmTestNumbers().GetSize());

    CHECK_EQUAL(2, utest->GetTestNumbers().size());
    CHECK_EQUAL(2, utest->GetShmTestNumbers().GetSize());

    CHECK_EQUAL(1, utest->GetTestNumbers().count(0));
    CHECK_EQUAL(0, utest->GetTestNumbers().count(1));
    CHECK_EQUAL(1, utest->GetTestNumbers().count(2));
    
    for(size_t it = 0; it < utest->GetShmTestNumbers().GetSize(); ++it)
    {
        int val = utest->GetShmTestNumbers()[it];
        CHECK(utest->GetTestNumbers().count(val));
    }
}


TEST(CharacterizationResultNamesBlock)
{
    const char* block1_name = "CCBlock1";
    const int blk1_cc_cnt = 4;
    const char blk1_cc_names[blk1_cc_cnt][10] = {"cchar1","cchar2","cchar3","cchar4"};
    const bool blk1_cc_enables[blk1_cc_cnt] = {false, true, true, false};
    const int blk1_cc1_cnt = 5;
    const char blk1_cc1_names[blk1_cc1_cnt][10] = {"cchar1","cchar2", "cchar3", "cchar4","cchar5"};
    const bool blk1_cc1_enables[blk1_cc1_cnt] = {false, true, true, false, true};
    const int blk1_cc2_cnt = 6;
    const char blk1_cc2_names[blk1_cc2_cnt][10] = {"cchar1","cchar2", "cchar3", "cchar4","cchar5", "cchar6"};
    const bool blk1_cc2_enables[blk1_cc2_cnt] = {false, true, true, false, true, false};
     const int blk1_cc3_cnt = 4;
    const char blk1_cc3_names[blk1_cc3_cnt][10] = {"cchar1","cchar2", "cchar4","cchar5"};
    const bool blk1_cc3_enables[blk1_cc3_cnt] = {false, true,false, true};
   
  
    EVO_FlowNode *flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "CharTestBlock");  
    flownode->CreateTestGroup();

    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestBlock");
    UUT_Block *ublock1 = utest->AppendBlock();
    ublock1->SetTitle(block1_name);
    CHECK(ublock1->GetParent() == utest);
    CHECK_EQUAL(ublock1->GetTitle(), block1_name);
    CHECK_EQUAL(0, ublock1->GetBlockNumber());

    flownode->SyncMethodsToShared();
    ev_RunTime.RegisterFlowNode(flownode);

    // Add characterization enables
    for(int ii=0; ii < blk1_cc_cnt; ii++) {
	ublock1->RegisterCharacterizationResultEnable(blk1_cc_names[ii], blk1_cc_enables[ii]);
    }

    // read back enables
    for(int ii=0; ii < blk1_cc_cnt; ii++) {
	bool result = ublock1->GetCharacterizationResultEnable(blk1_cc_names[ii]);
	CHECK_EQUAL( blk1_cc_enables[ii], result);
    }

    // Add a new characterization name 
    ublock1->GetCharacterizationResultEnable(blk1_cc1_names[4]);
    bool result2 = ublock1->GetCharacterizationResultEnable(blk1_cc1_names[4]);
    CHECK_EQUAL( false, result2);

    // change the enable using the Register function
    ublock1->RegisterCharacterizationResultEnable(blk1_cc1_names[4], true);
    result2 = ublock1->GetCharacterizationResultEnable(blk1_cc1_names[4]);
    CHECK_EQUAL(true, result2);

    // copy a block and verify Characterization stuff moves.
    int numBlocks = utest->GetNumBlocks(false);
    CHECK_EQUAL(1, numBlocks);
    UTL_UTestBlockClipboard  *clipboard = EV_CURTP->GetUTestBlockClipboard();
    clipboard->Clear();
    clipboard->Copy(ublock1);
    clipboard->Paste(utest, numBlocks);
    clipboard->Clear();
    numBlocks = utest->GetNumBlocks(false);
    CHECK_EQUAL(2, numBlocks);
    UUT_Block *ublock2 = utest->GetBlock(1);

    CHECK_EQUAL(0, ublock1->GetBlockNumber());
    CHECK_EQUAL(1, ublock2->GetBlockNumber());

    // read back enables
    for(int ii=0; ii < blk1_cc1_cnt; ii++) {
	bool result = ublock1->GetCharacterizationResultEnable(blk1_cc1_names[ii]);
	CHECK_EQUAL( blk1_cc1_enables[ii], result);
    }
    // Add a new characterization name 
    ublock1->GetCharacterizationResultEnable(blk1_cc2_names[5]);
    bool result3 = ublock1->GetCharacterizationResultEnable(blk1_cc2_names[5]);
    CHECK_EQUAL( false, result3);    

    // Get the array of names and verify the size and names
    const ShmStringArray& tempArray =  ublock1-> GetCharacterizationResultEnableNames();
    CHECK_EQUAL(blk1_cc2_cnt, tempArray.LargestDefined()+1);
    for(int ii=0; ii < blk1_cc2_cnt; ii++) {
	CHECK_EQUAL(tempArray[ii], blk1_cc2_names[ii]);
	bool result = ublock1->GetCharacterizationResultEnable(blk1_cc2_names[ii]);
	CHECK_EQUAL( blk1_cc2_enables[ii], result);
    }

    // Block 2
    for(int ii=0; ii < blk1_cc1_cnt; ii++) {
	bool result = ublock2->GetCharacterizationResultEnable(blk1_cc1_names[ii]);
	CHECK_EQUAL( blk1_cc1_enables[ii], result);
    }
    
    // delete a result
    ublock2-> DeleteCharacterizationResultEnable("cchar3");
 
    // Get the array of names and verify the size and names
    const ShmStringArray& tempArray2 =  ublock2-> GetCharacterizationResultEnableNames();
    CHECK_EQUAL(blk1_cc3_cnt, tempArray2.LargestDefined()+1);
    for(int ii=0; ii < blk1_cc3_cnt; ii++) {
	CHECK_EQUAL(tempArray2[ii], blk1_cc3_names[ii]);
	bool result = ublock2->GetCharacterizationResultEnable(blk1_cc3_names[ii]);
	CHECK_EQUAL( blk1_cc3_enables[ii], result);
    }
    
    CHECK_EQUAL(false, ublock1->CharacterizationResultEnableNameExist("NotHere"));
    CHECK_EQUAL(true, ublock1->CharacterizationResultEnableNameExist("cchar6"));

    // save the block to file and read it back in.
    if (NULL != flownode) {
	const char* tname = "CharResultBlock.uno";
	 EVO_SubFlow *subFlow = new(BASE_SHMINFO) EVO_SubFlow("CharSubFlow");
	 subFlow->PutFlowNode(flownode);
	FILE *testOutput = fopen(tname, "w");
	CHECK(testOutput != NULL);
	if (testOutput != NULL) {
	    ObjectProcess::StandAloneSaving(tname, subFlow->GetSharedSubFlow(), true);
	}
	fclose(testOutput);

	// load the file back in.
	flownode->Rename("CharTestBlockRename");
	subFlow->Rename("CharSubFlowRename");
	ObjectProcess::StandAloneLoading(tname);
	UTL_UTest *utest1 = TR_FindTestGroupUTest("CharTestBlock");
	UUT_Block *ublock3 = utest->GetBlock(0);
	UUT_Block *ublock4 = utest->GetBlock(1);
	
	const ShmStringArray& tempArray3 =  ublock3-> GetCharacterizationResultEnableNames();
	CHECK_EQUAL(blk1_cc2_cnt, tempArray3.LargestDefined()+1);
	for(int ii=0; ii < blk1_cc2_cnt; ii++) {
	    CHECK_EQUAL(tempArray3[ii], blk1_cc2_names[ii]);
	    bool result = ublock3->GetCharacterizationResultEnable(blk1_cc2_names[ii]);
	    CHECK_EQUAL( blk1_cc2_enables[ii], result);
	}
	const ShmStringArray& tempArray4 =  ublock4-> GetCharacterizationResultEnableNames();
	CHECK_EQUAL(blk1_cc3_cnt, tempArray4.LargestDefined()+1);
	for(int ii=0; ii < blk1_cc3_cnt; ii++) {
	    CHECK_EQUAL(tempArray4[ii], blk1_cc3_names[ii]);
	    bool result = ublock4->GetCharacterizationResultEnable(blk1_cc3_names[ii]);
	    CHECK_EQUAL( blk1_cc3_enables[ii], result);
	}	
    }
}

// The purpose of this test is to have a custom test method that contains a parameter attribute "is-runtime-variant"
// If the test method does contain the attribute, then, upon execution, the TM_INITIALIZE and TM_PARAMETER_CHANGE should not be called
TEST(IsRunTimeVariantUTest)
{
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("RunTimeVariantFlow", EV_NEW_FLOW));
    CHECK(flow);
    EV_CURTP->SetActiveNewFlow(flow);

    // See if TestGroup exists
    UTL_UTest *utest = TR_FindTestGroupUTest("TestGroupHasRunTimeVariant");
    UUT_Block *block = utest ? utest->GetBlock(0) : nullptr;
    CHECK_ABORT_FAIL(block);

    // Validate param and initialize bool values are false
    UTL_TMFamily *referenceExprFamily = (UTL_TMFamily *)TR_FindSymbol("TestMethodReferenceOutParam", EV_MID_TM_FAMILY);
    CHECK_ABORT_FAIL(referenceExprFamily);
    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroupHasRunTimeVariant.Result").GetValue());
    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroupHasRunTimeVariant.Result").GetValue());
    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroupHasRunTimeVariant.Result").GetValue());
}

TEST(CharacterizationResultNamesUTest)
{
    const char* block1_name = "CTBlock1";
    const char* block2_name = "CTBlock2";
    const int test_cc_cnt = 4;
    const char test_cc_names[test_cc_cnt][20] = {"CTBlock1.cchar1","CTBlock1.cchar2","CTBlock1.cchar3","CTBlock1.cchar4"};
    const bool test_cc_enables[test_cc_cnt] = {false, true, true, false};
    const int test_cc1_cnt = 5;
    const char test_cc1_names[test_cc1_cnt][20] = {"CTBlock1.cchar1","CTBlock1.cchar2", "CTBlock1.cchar3", "CTBlock1.cchar4","CTBlock1.cchar5"};
    const bool test_cc1_enables[test_cc1_cnt] = {false, true, true, false, true};
    const int test_cc2_cnt = 6;
    const char test_cc2_names[test_cc2_cnt][20] = {"CTBlock1.cchar1","CTBlock1.cchar2", "CTBlock1.cchar3", "CTBlock1.cchar4","CTBlock1.cchar5", "CTBlock1.cchar6"};
    const bool test_cc2_enables[test_cc2_cnt] = {false, true, true, false, true, false};
    const int test_cc3_cnt = 4;
    const char test_cc3_names[test_cc3_cnt][20] = {"CTBlock2.cchar1","CTBlock2.cchar2", "CTBlock2.cchar4","CTBlock2.cchar5"};
    const bool test_cc3_enables[test_cc3_cnt] = {false, true,false, true};
    const int test_cc4_cnt = 5;
    const char test_cc4_names[test_cc4_cnt][20] = {"CTBlock2.cchar1","CTBlock2.cchar2", "CTBlock2.cchar3", "CTBlock2.cchar4","CTBlock2.cchar5"};
    const bool test_cc4_enables[test_cc4_cnt] = {false, true, true, false, true};
   
  
    EVO_FlowNode *flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "CharTestUTest");  
    flownode->CreateTestGroup();

    UTL_UTest *utest = TR_FindTestGroupUTest("CharTestUTest");
    UUT_Block *ublock1 = utest->AppendBlock();
    ublock1->SetTitle(block1_name);
    CHECK(ublock1->GetParent() == utest);
    CHECK_EQUAL(ublock1->GetTitle(), block1_name);
    CHECK_EQUAL(0, ublock1->GetBlockNumber());

    flownode->SyncMethodsToShared();
    ev_RunTime.RegisterFlowNode(flownode);

    // Add characterization enables
    for(int ii=0; ii < test_cc_cnt; ii++) {
	utest->RegisterCharacterizationResultEnable(test_cc_names[ii], test_cc_enables[ii]);
    }

    // read back enables
    for(int ii=0; ii < test_cc_cnt; ii++) {
	bool result = utest->GetCharacterizationResultEnable(test_cc_names[ii]);
	CHECK_EQUAL( test_cc_enables[ii], result);
    }

    // Add a new characterization name 
    utest->GetCharacterizationResultEnable(test_cc1_names[4]);
    bool result2 = utest->GetCharacterizationResultEnable(test_cc1_names[4]);
    CHECK_EQUAL( false, result2);

    // change the enable using the Register function
    utest->RegisterCharacterizationResultEnable(test_cc1_names[4], true);
    result2 = utest->GetCharacterizationResultEnable(test_cc1_names[4]);
    CHECK_EQUAL(true, result2);

    std::vector<std::string> tempArray1 = utest->GetCharacterizationResultEnableNames();
    int size1 =  tempArray1.size();
    CHECK_EQUAL(test_cc1_cnt, size1);
    for(int ii = 0; ii < size1; ii++) {
	    CHECK_EQUAL(tempArray1[ii].c_str(), test_cc1_names[ii]);
	    bool result = utest->GetCharacterizationResultEnable(test_cc1_names[ii]);
	    CHECK_EQUAL( test_cc1_enables[ii], result);
    }


    // copy a block and verify Characterization stuff moves.
    int numBlocks = utest->GetNumBlocks(false);
    CHECK_EQUAL(1, numBlocks);
    UTL_UTestBlockClipboard  *clipboard = EV_CURTP->GetUTestBlockClipboard();
    clipboard->Clear();
    clipboard->Copy(ublock1);
    clipboard->Paste(utest, numBlocks);
    clipboard->Clear();
    numBlocks = utest->GetNumBlocks(false);
    CHECK_EQUAL(2, numBlocks);
    UUT_Block *ublock2 = utest->GetBlock(1);
    ublock2->SetTitle(block2_name);

    CHECK_EQUAL(0, ublock1->GetBlockNumber());
    CHECK_EQUAL(1, ublock2->GetBlockNumber());

    // read back enables
    for(int ii=0; ii < test_cc1_cnt; ii++) {
	bool result = utest->GetCharacterizationResultEnable(test_cc1_names[ii]);
	CHECK_EQUAL( test_cc1_enables[ii], result);
    }
    // Add a new characterization name 
    utest->GetCharacterizationResultEnable(test_cc2_names[5]);
    bool result3 = utest->GetCharacterizationResultEnable(test_cc2_names[5]);
    CHECK_EQUAL( false, result3);    

   // Block 2
    for(int ii=0; ii < test_cc4_cnt; ii++) {
	bool result = utest->GetCharacterizationResultEnable(test_cc4_names[ii]);
	CHECK_EQUAL( test_cc4_enables[ii], result);
    }
    
    // delete a result
    utest-> DeleteCharacterizationResultEnable("CTBlock2.cchar3");
 
    // Get the array of names and verify the size and names
    // should be test_cc2_names and test_cc3_names in that order
    std::vector<std::string> tempArray =  utest-> GetCharacterizationResultEnableNames();
    CHECK_EQUAL(test_cc2_cnt + test_cc3_cnt, tempArray.size());
    for(int ii=0; ii < test_cc2_cnt + test_cc3_cnt; ii++) {
	if (ii <  test_cc2_cnt) {
	    CHECK_EQUAL(tempArray[ii].c_str(), test_cc2_names[ii]);
	    bool result = utest->GetCharacterizationResultEnable(test_cc2_names[ii]);
	    CHECK_EQUAL( test_cc2_enables[ii], result);
	}
	else {
	    CHECK_EQUAL(tempArray[ii].c_str(), test_cc3_names[ii - test_cc2_cnt]);
	    bool result = utest->GetCharacterizationResultEnable(test_cc3_names[ii - test_cc2_cnt]);
	    CHECK_EQUAL( test_cc3_enables[ii - test_cc2_cnt], result);

	}
    }
    
    CHECK_EQUAL(false, utest->CharacterizationResultEnableNameExist("CTBlock1.NotHere"));
    CHECK_EQUAL(true, utest->CharacterizationResultEnableNameExist("CTBlock1.cchar6"));
}

TEST(DeviceSetup)
{
    EVO_FlowNode *flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DeviceSetupTest");
    flownode->CreateTestGroup();
    UTL_UTest *utest = TR_FindTestGroupUTest("DeviceSetupTest");
    UUT_Block *block = utest->AppendBlock();
    block->SetTitle("DSTestBlock");

    CHECK_EQUAL(true, block->PutExecObject("UTL::SureTest::StaticIDD"));
    CHECK_EQUAL(true, block->GetIsSureTest());

    {
        auto *setupEntry = new(BASE_SHMINFO) UNO_DeviceSetup("DeviceSetupEntry");
        CHECK(setupEntry);
        block->SetDeviceSetup(setupEntry);
        CHECK_EQUAL(setupEntry, block->GetDeviceSetup());
        CHECK_EQUAL(true, block->IsDeviceSetupLocal());
        CHECK_EQUAL(0, block->GetDeviceSetup()->getNumRows());
    }

    {
        auto *setupExit = new(BASE_SHMINFO) UNO_DeviceSetup("DeviceSetupExit");
        CHECK(setupExit);
        block->SetExit(setupExit);
        CHECK_EQUAL(setupExit, block->GetExit());
        CHECK_EQUAL(true, block->IsExitLocal());
    }

    int baseBlockNumRows = block->GetNumCellRows();
    CHECK_EQUAL(12, block->GetNumCellRows());

    int entryStartRow = 3;
    // Task
    CHECK_EQUAL(UTL_ToolCellInfo::STRING,  block->GetCellData(entryStartRow, 2).GetCellType());
    CHECK_EQUAL("",  block->GetCellData(entryStartRow, 2).GetDisplayString());

    auto deviceSetupEntry = block->GetDeviceSetup();

    // Add 3 new DeviceSetup Entry Rows and validate cell data with DeviceSetup data
    block->SetCellValue(entryStartRow, 2, "Vref"); // Mody Task first for row creation
    block->SetCellValue(entryStartRow, 1, "DS0");
    // block->SetCellValue(entryStartRow, 3, "DS0"); // Pins
    block->SetCellValue(entryStartRow, 4, "2.2V");
    block->SetCellValue(entryStartRow, 5, "Commentating comment");

    // Updating the cell values should update the top level anonymous Entry DeviceSetup as well
    auto row = deviceSetupEntry->getRowConst(0);
    CHECK(row);
    CHECK_EQUAL(row->getTag(), block->GetCellData(entryStartRow, 1).GetDisplayString());
    CHECK_EQUAL(row->getTask(), block->GetCellData(entryStartRow, 2).GetDisplayString());
    // CHECK_EQUAL(row->getPins(), block->GetCellData(entryStartRow, 2).GetDisplayString());
    Expr* ee = block->GetCellData(entryStartRow, 4).GetExpr();
    CHECK(ee);
    CHECK(row->getValue());
    CHECK_EQUAL(row->getValue(), ee);
    CHECK_EQUAL(row->getComment(), block->GetCellData(entryStartRow, 5).GetDisplayString());

    CHECK_EQUAL(1, deviceSetupEntry->getNumRows());
    CHECK_EQUAL(++baseBlockNumRows, block->GetNumCellRows());

    block->SetCellValue(entryStartRow + 1, 2, "CBit");
    CHECK_EQUAL(++baseBlockNumRows, block->GetNumCellRows());

    block->SetCellValue(entryStartRow + 2, 2, "Vref");
    CHECK_EQUAL(++baseBlockNumRows, block->GetNumCellRows());

    CHECK_EQUAL(3, deviceSetupEntry->getNumRows());

    block->DeleteDeviceSetupRow(entryStartRow + 1, 2);
    CHECK_EQUAL(--baseBlockNumRows, block->GetNumCellRows());
    CHECK_EQUAL(2, deviceSetupEntry->getNumRows());

    block->DeleteDeviceSetupRow(entryStartRow + 1, 2);
    CHECK_EQUAL(--baseBlockNumRows, block->GetNumCellRows());
    CHECK_EQUAL(1, deviceSetupEntry->getNumRows());

    block->DeleteDeviceSetupRow(entryStartRow, 2);
    CHECK_EQUAL(--baseBlockNumRows, block->GetNumCellRows());
    CHECK_EQUAL(0, deviceSetupEntry->getNumRows());

    // should be back to base number of rows
    CHECK_EQUAL(12, block->GetNumCellRows());
    CHECK_EQUAL(12, baseBlockNumRows);

    int exitStartRow = 11;
    // Task
    CHECK_EQUAL(UTL_ToolCellInfo::STRING, block->GetCellData(exitStartRow, 2).GetCellType());
    CHECK_EQUAL("", block->GetCellData(exitStartRow, 2).GetDisplayString());

    auto deviceSetupExit = block->GetExit();

    // Add 3 new DeviceSetup Exit Rows and validate
    block->SetCellValue(exitStartRow, 2, "DriveState"); // Mody Task first for row creation
    block->SetCellValue(exitStartRow, 1, "DE0");
    // block->SetCellValue(exitStartRow, 3, "DS0"); // Pins
    block->SetCellValue(exitStartRow, 4, "DS_DriveState:Low");
    block->SetCellValue(exitStartRow, 5, "Comment commentating");

    // Updating the cell values should update the top level anonymous Exit DeviceSetup as well
    row = deviceSetupExit->getRowConst(0);
    CHECK(row);
    CHECK_EQUAL(row->getTag(), block->GetCellData(exitStartRow, 1).GetDisplayString());
    CHECK_EQUAL(row->getTask(), block->GetCellData(exitStartRow, 2).GetDisplayString());
    // CHECK_EQUAL(row->getPins(), block->GetCellData(exitStartRow, 2).GetDisplayString());
    ee = block->GetCellData(exitStartRow, 4).GetExpr();
    CHECK(ee);
    CHECK(row->getValue());
    CHECK_EQUAL(row->getValue(), ee);
    CHECK_EQUAL(row->getComment(), block->GetCellData(exitStartRow, 5).GetDisplayString());

    CHECK_EQUAL(1, deviceSetupExit->getNumRows());
    CHECK_EQUAL(++baseBlockNumRows, block->GetNumCellRows());

    block->SetCellValue(exitStartRow + 1, 2, "CBit");
    CHECK_EQUAL(++baseBlockNumRows, block->GetNumCellRows());

    block->SetCellValue(exitStartRow + 2, 2, "Vref");
    CHECK_EQUAL(++baseBlockNumRows, block->GetNumCellRows());

    CHECK_EQUAL(3, deviceSetupExit->getNumRows());

    block->DeleteDeviceSetupRow(exitStartRow + 1, 2);
    CHECK_EQUAL(--baseBlockNumRows, block->GetNumCellRows());
    CHECK_EQUAL(2, deviceSetupExit->getNumRows());

    block->DeleteDeviceSetupRow(exitStartRow + 1, 2);
    CHECK_EQUAL(--baseBlockNumRows, block->GetNumCellRows());
    CHECK_EQUAL(1, deviceSetupExit->getNumRows());

    block->DeleteDeviceSetupRow(exitStartRow, 2);
    CHECK_EQUAL(--baseBlockNumRows, block->GetNumCellRows());
    CHECK_EQUAL(0, deviceSetupExit->getNumRows());

    // should be back to base number of rows
    CHECK_EQUAL(12, block->GetNumCellRows());
    CHECK_EQUAL(12, baseBlockNumRows);

    block->ClearDeviceSetup();
    CHECK(!block->GetDeviceSetup());

    block->ClearExit();
    CHECK(!block->GetExit());
}


bool rpUnoLoadStatus = true;
TEST(ResultsProcessingLoadUno)
{
    rpUnoLoadStatus = UTLoadEvoFile("ResultsProcessing.uno");
    CHECK(rpUnoLoadStatus);
    if (!rpUnoLoadStatus)
    {
        errmsg
            << "Could not load ResultsProcessing.uno.  Cannot run ResultsProcessing tests."
            << std::endl;
    }
}

TEST(ResultsProcessingIncrementalEnableUpdate)
{
    CHECK_ABORT_FAIL(rpUnoLoadStatus);

    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("OldFlow_0", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    EV_CURTP->SetActiveNewFlow(flow);
    UTL_UTest *utest = TR_FindTestGroupUTest("TestGroup_0");
    UUT_Block *block = utest ? utest->GetBlock(0) : nullptr;
    CHECK_ABORT_FAIL(block);

    // ResultsProcessing at index 1 is disabled in the .uno.  It's configured
    // with parameters that should cause the test group (and groups that inherit
    // from it) to fail if enabled.  First, verify passing status with the RP
    // disabled (default behavior), then enable it and verify that everything
    // fails as expected.
    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_0.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_1.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_2.Result").GetValue());

    // Enable the bad RP and re-execute.
    block->SetResultsProcessingEnableExpr(1, "TRUE");
    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), Expression("TestGroup_0.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), Expression("TestGroup_1.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), Expression("TestGroup_2.Result").GetValue());

    block->SetResultsProcessingEnableExpr(1, "FALSE");

    // Make sure the RP enables remain inherited.
    utest = TR_FindTestGroupUTest("TestGroup_1");
    block = utest ? utest->GetBlock(0) : nullptr;
    UUT_ResultsProcessing *rp = block ? block->GetResultsProcessing(1) : nullptr;
    CHECK_ABORT_FAIL(rp);
    CHECK_EQUAL(false, rp->IsEnableLocal());

    utest = TR_FindTestGroupUTest("TestGroup_2");
    block = utest ? utest->GetBlock(0) : nullptr;
    rp = block ? block->GetResultsProcessing(1) : nullptr;
    CHECK_ABORT_FAIL(rp);
    CHECK_EQUAL(false, rp->IsEnableLocal());

    // Enable RP[1] on Block[0] of TestGroup_1.  This should make the enable
    // member local and make only that test group fail.
    utest = TR_FindTestGroupUTest("TestGroup_1");
    CHECK_ABORT_FAIL(utest);
    block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);
    block->SetResultsProcessingEnableExpr(1, "TRUE");
    rp = block->GetResultsProcessing(1);
    CHECK_ABORT_FAIL(rp);

    CHECK(rp->IsEnableLocal() == true);
    if (rp->IsEnableLocal() == false)
    {
        errmsg << "RP[1] in Block[0] of TestGroup_1 has an inherited enable member." << std::endl;
    }
    flow->Execute();

    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_0.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), Expression("TestGroup_1.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_2.Result").GetValue());

    // Restore the RP being disabled.
    block->SetResultsProcessingEnableExpr(1, "FALSE");

    // Make sure the RP enables now have the expected inheritance.  We've
    // already checked the one in TestGroup_1, which is now local.  We just need
    // to verify that the ones in TestGroup_0 and TestGroup_2 remain unchanged.
    utest = TR_FindTestGroupUTest("TestGroup_0");
    CHECK_ABORT_FAIL(utest);

    block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);

    rp = block->GetResultsProcessing(1);
    CHECK_ABORT_FAIL(rp);

    CHECK(rp->IsEnableLocal() == true);
    if (rp->IsEnableLocal() == false)
    {
        errmsg << "RP[1] in Block[0] of TestGroup_0 has an inherited enable member." << std::endl;
    }

    utest = TR_FindTestGroupUTest("TestGroup_2");
    CHECK_ABORT_FAIL(utest);

    block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);

    rp = block->GetResultsProcessing(1);
    CHECK_ABORT_FAIL(rp);

    CHECK(rp->IsEnableLocal() == false);
    if (rp->IsEnableLocal() == true)
    {
        errmsg << "RP[1] in Block[0] of TestGroup_2 has a local enable member." << std::endl;
    }
}


TEST(ResultsProcessingIncrementalExecUpdate)
{
    CHECK(rpUnoLoadStatus);
    if (!rpUnoLoadStatus)
    {
        errmsg
            << "Could not load ResultsProcessing.uno.  "
            << "Cannot run ResultsProcessingIncrementalUpdate test."
            << std::endl;
        return;
    }

    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("OldFlow_2", EV_NEW_FLOW));
    CHECK(flow);
    if (flow == nullptr)
    {
        errmsg << "TR_FindSymbol(\"OldFlow_0\", EV_NEW_FLOW) returned nullptr." << std::endl;
        return;
    }
    EV_CURTP->SetActiveNewFlow(flow);
    UTL_UTest *utest = TR_FindTestGroupUTest("TestGroup_20");
    CHECK(utest);
    // ev_ExprTable & expr_table = (ev_ExprTable &)(utest->GetTestGroupExprParent()) -> GetExprTable ();
    // expr_table.DebugDump();
    if (utest == nullptr) {
        errmsg << "TR_FindTestGroupUTest(\"TestGroup_20\") returned nullptr." << std::endl;
        return;
    }
    UUT_Block *block = utest->GetBlock(0);
    CHECK(block);
    if (block == nullptr)
    {
        errmsg << "utest->GetBlock(0) returned nullptr." << std::endl;
        return;
    }
    const char *outputExpressionName = nullptr;
    Expr *outputExpression = nullptr;
    int returnValue = 0;

    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_20.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_21.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_22.Result").GetValue());

    // resultsProcessingNoTestFunction returns TM_NOTEST, which should have no
    // effect on the results if it runs.  If we set the executive for the RP
    // at index 1 to that and enable it, everything should still pass.
    CHECK(block->SetResultsProcessingExecExpr(1, "resultsProcessingNoTestFunction"));
    CHECK(block->GetResultsProcessingExec(1));
    CHECK(block->SetResultsProcessingEnableExpr(1, "TRUE"));
    flow->Execute();

    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_20.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_21.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_22.Result").GetValue());

    // Change the parent executive back, then set it to
    // resultsProcessingFunction2 on one of the children, validate that
    // it's now local at that level, that the parent and other child still pass
    // and the child that was set now fails because the parameters are invalid.
    CHECK(block->SetResultsProcessingExecExpr(1, "resultsProcessingFunction"));
    CHECK(block->GetResultsProcessingExec(1));
    CHECK(block->SetResultsProcessingEnableExpr(1, "FALSE"));

    utest = TR_FindTestGroupUTest("TestGroup_21");
    CHECK(utest);
    if (utest == nullptr) {
        errmsg << "TR_FindTestGroupUTest(\"TestGroup_21\") returned nullptr." << std::endl;
        return;
    }
    block = utest->GetBlock(0);
    CHECK(block);
    if (block == nullptr)
    {
        errmsg << "utest->GetBlock(0) returned nullptr." << std::endl;
        return;
    }
    CHECK(block->GetResultsProcessingExecIsInherited(1));
    CHECK(block->SetResultsProcessingExecExpr(1, "resultsProcessingFunction2"));
    CHECK(block->GetResultsProcessingExec(1));
    CHECK(block->SetResultsProcessingEnableExpr(1, "TRUE"));
    CHECK(!block->GetResultsProcessingExecIsInherited(1));

    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_20.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), Expression("TestGroup_21.Result").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_22.Result").GetValue());
}


TEST(ResultsProcessingIncrementalTagUpdate)
{
    CHECK(rpUnoLoadStatus);
    if (!rpUnoLoadStatus)
    {
        errmsg
            << "Could not load ResultsProcessing.uno.  "
            << "Cannot run ResultsProcessingIncrementalUpdate test."
            << std::endl;
        return;
    }

    // First check the inheritance is properly setup.
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("OldFlow_2", EV_NEW_FLOW));
    CHECK(flow);
    if (flow == nullptr)
    {
        errmsg << "TR_FindSymbol(\"OldFlow_0\", EV_NEW_FLOW) returned nullptr." << std::endl;
        return;
    }
    EV_CURTP->SetActiveNewFlow(flow);
    UTL_UTest *utest = TR_FindTestGroupUTest("TestGroup_20");
    CHECK(utest);
    if (utest == nullptr) {
        errmsg << "TR_FindTestGroupUTest(\"TestGroup_20\") returned nullptr." << std::endl;
        return;
    }
    UUT_Block *block = utest->GetBlock(0);
    CHECK(block);
    if (block == nullptr)
    {
        errmsg << "utest->GetBlock(0) returned nullptr." << std::endl;
        return;
    }
    CHECK(!block->IsResultsProcessingTagNameInherited(0));
    utest = TR_FindTestGroupUTest("TestGroup_21");
    CHECK(utest);
    if (utest == nullptr) {
        errmsg << "TR_FindTestGroupUTest(\"TestGroup_21\") returned nullptr." << std::endl;
        return;
    }
    block = utest->GetBlock(0);
    CHECK(block);
    if (block == nullptr)
    {
        errmsg << "utest->GetBlock(0) returned nullptr." << std::endl;
        return;
    }
    // Setting the executive of the RP in the earlier made the whole block local,
    // so the tag name here should not be inherited.
    CHECK(!block->IsResultsProcessingTagNameInherited(0));
    utest = TR_FindTestGroupUTest("TestGroup_22");
    CHECK(utest);
    if (utest == nullptr) {
        errmsg << "TR_FindTestGroupUTest(\"TestGroup_22\") returned nullptr." << std::endl;
        return;
    }
    block = utest->GetBlock(0);
    CHECK(block);
    if (block == nullptr)
    {
        errmsg << "utest->GetBlock(0) returned nullptr." << std::endl;
        return;
    }
    CHECK(block->IsResultsProcessingTagNameInherited(0));

    // Change a tag in the parent and make sure it cascades to the inherited
    // child and not the other one.
    utest = TR_FindTestGroupUTest("TestGroup_20");
    CHECK(utest);
    if (utest == nullptr) {
        errmsg << "TR_FindTestGroupUTest(\"TestGroup_20\") returned nullptr." << std::endl;
        return;
    }
    block = utest->GetBlock(0);
    CHECK(block);
    if (block == nullptr)
    {
        errmsg << "utest->GetBlock(0) returned nullptr." << std::endl;
        return;
    }
    CHECK(block->SetResultsProcessingTagName(0, "RP4"));
    CHECK(strcmp(block->GetResultsProcessingTagName(0), "RP4") == 0);
    utest = TR_FindTestGroupUTest("TestGroup_21");
    CHECK(utest);
    if (utest == nullptr) {
        errmsg << "TR_FindTestGroupUTest(\"TestGroup_21\") returned nullptr." << std::endl;
        return;
    }
    block = utest->GetBlock(0);
    CHECK(block);
    if (block == nullptr)
    {
        errmsg << "utest->GetBlock(0) returned nullptr." << std::endl;
        return;
    }
    // This is the one that was not inherited, so it should retain its original
    // tag name.
    CHECK(strcmp(block->GetResultsProcessingTagName(0), "RP1") == 0);
    utest = TR_FindTestGroupUTest("TestGroup_22");
    CHECK(utest);
    if (utest == nullptr) {
        errmsg << "TR_FindTestGroupUTest(\"TestGroup_22\") returned nullptr." << std::endl;
        return;
    }
    block = utest->GetBlock(0);
    CHECK(block);
    if (block == nullptr)
    {
        errmsg << "utest->GetBlock(0) returned nullptr." << std::endl;
        return;
    }
    // This one is inherited.  It should have been updated when we changed the
    // parent and should have remained inherited.
    CHECK(strcmp(block->GetResultsProcessingTagName(0), "RP4") == 0);
    CHECK(block->IsResultsProcessingTagNameInherited(0));

    // If we run the flow and check TestGroup_22.Block1.Result.RP4, we should
    // (a) get a valid expression and (b) the value of that expression should
    // be TM_PASS.
    flow->Execute();
    const char *outputExpressionName = "TestGroup_22.Block1.Result.RP4";
    Expr *outputExpression = BaseSymbol::ExprLookup(outputExpressionName)
        ?: Expr::ExprLookup(outputExpressionName);
    CHECK(outputExpression);
    if (outputExpression == nullptr)
    {
        errmsg << "Could not find expression " << outputExpressionName << "." << std::endl;
        return;
    }
    int returnValue = outputExpression->GetIntValue();
    CHECK(returnValue == EnumM<TM_RESULT>(TM_PASS));
    if (returnValue != EnumM<TM_RESULT>(TM_PASS))
    {
        errmsg << "Expected " << outputExpressionName << " to be TM_PASS, found " << returnValue << "." << std::endl;
        return;
    }
    debugOstream << outputExpressionName << " was TM_PASS as expected." << std::endl;

    // If we change the name of the RP to "RP5", the tag should become local,
    // the name result expression should automatically update, and we should
    // be able to get the value again.
    CHECK(block->SetResultsProcessingTagName(0, "RP5"));
    CHECK(strcmp(block->GetResultsProcessingTagName(0), "RP5") == 0);
    CHECK(!block->IsResultsProcessingTagNameInherited(0));
    outputExpressionName = "TestGroup_22.Block1.Result.RP5";
    outputExpression = BaseSymbol::ExprLookup(outputExpressionName)
        ?: Expr::ExprLookup(outputExpressionName);
    CHECK(outputExpression);
    if (outputExpression == nullptr)
    {
        errmsg << "Could not find expression " << outputExpressionName << "." << std::endl;
        return;
    }
    returnValue = outputExpression->GetIntValue();
    CHECK(returnValue == EnumM<TM_RESULT>(TM_PASS));
    if (returnValue != EnumM<TM_RESULT>(TM_PASS))
    {
        errmsg << "Expected " << outputExpressionName << " to be TM_PASS, found " << returnValue << "." << std::endl;
        return;
    }
    debugOstream << outputExpressionName << " was TM_PASS as expected." << std::endl;
}


TEST(ResultsProcessingInputOutputParameters)
{
    CHECK(rpUnoLoadStatus);
    if (!rpUnoLoadStatus)
    {
        errmsg
            << "Could not load ResultsProcessing.uno.  "
            << "Cannot run ResultsProcessingInputOutputParameters test."
            << std::endl;
        return;
    }

    // Get the flow that has RP objects that cascade parameters.
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("OldFlow_1", EV_NEW_FLOW));
    CHECK(flow);
    if (flow == nullptr)
    {
        errmsg << "TR_FindSymbol(\"OldFlow_1\", EV_NEW_FLOW) returned nullptr." << std::endl;
        return;
    }
    debugOstream << "Found flow with cascading parameter ResultsProcessing objects." << std::endl;
    EV_CURTP->SetActiveNewFlow(flow);
    const char *outputExpressionName = nullptr;
    Expr *outputExpression = nullptr;
    const char *inputExpressionName = nullptr;
    Expr *inputExpression = nullptr;
    int returnValue = 0;

    flow->Execute();

    // The overall result of the test group should be a pass.
    outputExpressionName = "TestGroup_10.Result";
    outputExpression = BaseSymbol::ExprLookup(outputExpressionName)
        ?: Expr::ExprLookup(outputExpressionName);
    CHECK(outputExpression);
    if (outputExpression == nullptr)
    {
        errmsg << "Could not find expression " << outputExpressionName << "." << std::endl;
        return;
    }
    returnValue = outputExpression->GetIntValue();
    CHECK(returnValue == EnumM<TM_RESULT>(TM_PASS));
    if (returnValue != EnumM<TM_RESULT>(TM_PASS))
    {
        errmsg << "Expected " << outputExpressionName << " to be TM_PASS, found " << returnValue << "." << std::endl;
        return;
    }
    debugOstream << outputExpressionName << " was TM_PASS as expected." << std::endl;

    // Since the parameters cascade, if we change something at the top to fail,
    // the whole rest of the chain should fail.  We'll have to test each RP in
    // the chain to be sure.
    inputExpressionName = "TestGroup_10.Block1.myInt.RP1";
    inputExpression = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(inputExpression);
    if (inputExpression == nullptr)
    {
        errmsg << "Could not find expression " << inputExpressionName << "." << std::endl;
        return;
    }
    inputExpression->Change("9");

    flow->Execute();

    // The test group and every RP in the chain should now be failed.
    returnValue = outputExpression->GetIntValue();
    CHECK(returnValue == EnumM<TM_RESULT>(TM_FAIL));
    if (returnValue != EnumM<TM_RESULT>(TM_FAIL))
    {
        errmsg << "Expected " << outputExpressionName << " to be TM_FAIL, found " << returnValue << "." << std::endl;
        return;
    }
    debugOstream << outputExpressionName << " was TM_FAIL as expected." << std::endl;

    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), Expression("TestGroup_10.Block1.Result.RP1").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), Expression("TestGroup_10.Block1.Result.RP2").GetValue());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), Expression("TestGroup_10.Block1.Result.RP3").GetValue());

    // Restore things and make sure we pass again.
    inputExpression->Change("8");

    flow->Execute();

    outputExpressionName = "TestGroup_10.Result";
    outputExpression = BaseSymbol::ExprLookup(outputExpressionName)
        ?: Expr::ExprLookup(outputExpressionName);
    CHECK(outputExpression);
    if (outputExpression == nullptr)
    {
        errmsg << "Could not find expression " << outputExpressionName << "." << std::endl;
        return;
    }
    returnValue = outputExpression->GetIntValue();
    CHECK(returnValue == EnumM<TM_RESULT>(TM_PASS));
    if (returnValue != EnumM<TM_RESULT>(TM_PASS))
    {
        errmsg << "Expected " << outputExpressionName << " to be TM_PASS, found " << returnValue << "." << std::endl;
        return;
    }
    debugOstream << outputExpressionName << " was TM_PASS as expected." << std::endl;

    // If we change a parameter in the second RP, it and everything after it
    // shoudl fail, but RP1 should continue to pass.
    inputExpressionName = "TestGroup_10.Block1.myInt.RP2";
    inputExpression = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(inputExpression);
    if (inputExpression == nullptr)
    {
        errmsg << "Could not find expression " << inputExpressionName << "." << std::endl;
        return;
    }
    inputExpression->Change("2");

    flow->Execute();

    returnValue = outputExpression->GetIntValue();
    CHECK(returnValue == EnumM<TM_RESULT>(TM_FAIL));
    if (returnValue != EnumM<TM_RESULT>(TM_FAIL))
    {
        errmsg << "Expected " << outputExpressionName << " to be TM_FAIL, found " << returnValue << "." << std::endl;
        return;
    }
    debugOstream << outputExpressionName << " was TM_FAIL as expected." << std::endl;
}


TEST(ResultsProcessing)
{
    CHECK(rpUnoLoadStatus);
    if (!rpUnoLoadStatus)
    {
        errmsg
            << "Could not load ResultsProcessing.uno.  "
            << "Cannot run ResultsProcessing test."
            << std::endl;
        return;
    }

    const char *inputExpressionName = NULL;
    Expr *inputExpression = NULL;

    // Find the flow with the ResultsProcessing object in a block.
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("OldFlow_0", EV_NEW_FLOW));
    CHECK(flow);
    if (flow == nullptr)
    {
        errmsg << "TR_FindSymbol(\"OldFlow_0\", EV_NEW_FLOW) returned nullptr." << std::endl;
        return;
    }
    debugOstream << "Found flow with ResultsProcessing object." << std::endl;
    EV_CURTP->SetActiveNewFlow(flow);

    // Execute it.
    inputExpressionName = "TestGroup_0.Block1.myInt.RP1";
    inputExpression = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(inputExpression);
    if (inputExpression == nullptr)
    {
        errmsg << "Could not find expression " << inputExpressionName << "." << std::endl;
        return;
    }
    debugOstream << "Found ResultsProcessing input integer expression." << std::endl;
    // myInt is 8 in the .uno, which is what's expected by the function.
    // Reset it to 8 from anything it was changed to above.
    inputExpression->Change("8");
    boolean executeStatus = flow->Execute();
    CHECK(executeStatus);
    if (!executeStatus)
    {
        errmsg << "flow->Execute() failed." << std::endl;
        return;
    }
    debugOstream << "Successfully executed flow." << std::endl;

    // Get the expression for the ResultsProcessing Result value.
    Expression outputExpression("TestGroup_0.Block1.Result.RP1");
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), outputExpression.GetValue());

    // Change one of the input parameters and verify failure.
    inputExpressionName = "TestGroup_0.Block1.myInt.RP1";
    inputExpression = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(inputExpression);
    if (inputExpression == nullptr)
    {
        errmsg << "Could not find expression " << inputExpressionName << "." << std::endl;
        return;
    }
    debugOstream << "Found ResultsProcessing input integer expression." << std::endl;
    // myInt is 8 in the .uno, which is what's expected by the function.  Change it to 7.
    inputExpression->Change("7");
    flow->Execute();

    // Verify that the return value is TM_FAIL.
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), outputExpression.GetValue());
    
    // Change the expression value back to 8.
    inputExpression->Change("8");

    UTL_UTest *utest = TR_FindTestGroupUTest("TestGroup_0");
    UUT_Block *block = utest->GetBlock(0);
    UUT_ResultsProcessing *rp = block->GetResultsProcessing(0);

    // Attempt to set the tag to something invalid.  The .uno defines a row
    // with a tag of "MyRow" so use that.
    bool successful = rp->SetTag("MyRow");
    CHECK(!successful);
    if (successful == true)
    {
        errmsg << "Setting the ResultsProcessing tag to \"MyRow\" succeeded and should not have."
            << std::endl;
        return;
    }
    debugOstream << "Naming ResultsProcessing to \"MyRow\" failed as expected." << std::endl;

    // Attempt to set an ArrayOf row tag to the name of our ResultsProcessing
    // object.  Row 1 doesn't have a tag, so set that.
    successful = block->SetArrayOfGroupTagName(0, 1, "RP1");
    CHECK(!successful);
    if (successful == true)
    {
        errmsg << "Setting an ArrayOf tag to \"RP1\" succeeded and should not have."
            << std::endl;
        return;
    }
    debugOstream << "Naming second row to \"RP1\" failed as expected." << std::endl;

    // Attempt to set the tag name of a row other than the first row to the
    // tag name of the first row.
    successful = block->SetArrayOfGroupTagName(0, 1, "MyRow");
    CHECK(!successful);
    if (successful == true)
    {
        errmsg << "Setting an ArrayOf tag to \"MyRow\" succeeded and should not have."
            << std::endl;
        return;
    }
    debugOstream << "Naming second row to \"MyRow\" failed as expected." << std::endl;

    // Attempt to set the tag name of the first row to it's current name.  This
    // should succeed.
    successful = block->SetArrayOfGroupTagName(0, 0, "MyRow");
    CHECK(successful);
    if (successful == false)
    {
        errmsg << "Setting an ArrayOf tag to \"MyRow\" failed and should not have."
            << std::endl;
        return;
    }
    debugOstream << "Naming first row to \"MyRow\" succeeded as expected." << std::endl;

    // GetResultsProcessing will create a new instance if it doesn't exist.
    // There is no ResultsProcessing at index 1, so this creates a new one.
    // It should get a default name of "RP0" since that was released when
    // RP1 was named during construction.
    CHECK(block->InsertResultsProcessingRow(1, "resultsProcessingFunction"));
    UUT_ResultsProcessing *rpNext = block->GetResultsProcessing(1);
    std::string tagName = rpNext->GetTag();
    CHECK_EQUAL("RP0", tagName);
    if (tagName != "RP0")
    {
        errmsg << "Expected new ResultsProcessing object to be named RP0, found "
            << tagName << "." << std::endl;
        return;
    }
    debugOstream << "Name of new ResultsProcessing object was RP0 as expected." << std::endl;

    // The next ResultsProcessing should be RP2 since RP1 is the name of the
    // one in in the .uno
    CHECK(block->InsertResultsProcessingRow(2, "resultsProcessingFunction"));
    rpNext = block->GetResultsProcessing(2);
    tagName = rpNext->GetTag();
    CHECK_EQUAL("RP2", tagName);
    if (tagName != "RP2")
    {
        errmsg << "Expected new ResultsProcessing object to be named RP2, found "
            << tagName << "." << std::endl;
        return;
    }
    debugOstream << "Name of new ResultsProcessing object was RP2 as expected." << std::endl;

    // Index 1 is named RP0.  If we deallocate it, that should release that tag.
    // If we then get a new one, we should get RP0 again.
    block->DeallocateResultsProcessing(1); // Free RP0
    CHECK(block->InsertResultsProcessingRow(2, "resultsProcessingFunction"));
    rpNext = block->GetResultsProcessing(2); // Get RP0
    tagName = rpNext->GetTag();
    CHECK_EQUAL("RP0", tagName);
    if (tagName != "RP0")
    {
        errmsg << "Expected new ResultsProcessing object to be named RP0, found "
            << tagName << "." << std::endl;
        return;
    }
    debugOstream << "Name of new ResultsProcessing object was RP0 as expected." << std::endl;

    // The next one should now be RP3.
    CHECK(block->InsertResultsProcessingRow(3, "resultsProcessingFunction"));
    rpNext = block->GetResultsProcessing(3);
    tagName = rpNext->GetTag();
    CHECK_EQUAL("RP3", tagName);
    if (tagName != "RP3")
    {
        errmsg << "Expected new ResultsProcessing object to be named RP3, found "
            << tagName << "." << std::endl;
        return;
    }
    debugOstream << "Name of new ResultsProcessing object was RP3 as expected." << std::endl;

    // There should be two rows in the .uno by default.
    int numRows = UUT_Block::GetStaticNumRows();
    successful = block->EditArrayOf(
      /*editAction=*/ UUT_Block::INSERT_ROW,
      /*row=*/ numRows + 1, /*col=*/ 1, nullptr, /*argIndex=*/ 1, /*labelRow=*/ 0);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "block->EditArrayOf() on __Block[0] failed." << std::endl;
        return;
    }

    tagName
        = (block->GetArrayOfGroupTagName(/*paramIndex=*/0, /*arrayOfIndex=*/0));
    CHECK(tagName == "MyRow");
    if (tagName != "MyRow")
    {
        errmsg << "Expected tag name \"MyRow\" on SureTest method, but found \"" << tagName << "\"."
            << std::endl;
        return;
    }
    debugOstream << "Tag of existing row on SureTest method was \"MyRow\" as expected." << std::endl;

    tagName
        = (block->GetArrayOfGroupTagName(/*paramIndex=*/0, /*arrayOfIndex=*/1));
    CHECK(tagName == "MyOtherRow");
    if (tagName != "MyOtherRow")
    {
        errmsg << "Expected tag name \"MyOtherRow\" on SureTest method, but found \"" << tagName << "\"."
            << std::endl;
        return;
    }
    debugOstream << "Tag of existing row on SureTest method was \"MyOtherRow\" as expected." << std::endl;

    tagName
        = (block->GetArrayOfGroupTagName(/*paramIndex=*/0, /*arrayOfIndex=*/2))
        ?: "";
    CHECK(tagName == "ER0");
    if (tagName != "ER0")
    {
        errmsg << "Expected tag name \"ER0\" on SureTest method, but found \"" << tagName << "\"."
            << std::endl;
        return;
    }
    debugOstream << "Tag of new row on SureTest method was \"ER0\" as expected." << std::endl;

    block = utest->GetBlock(1);
    CHECK(block);
    if (!block)
    {
        errmsg << "Could not get __Block[1] from utest." << std::endl;
        return;
    }

    numRows = 2;
    successful = block->EditArrayOf(
      /*editAction=*/ UUT_Block::INSERT_ROW,
      /*row=*/ numRows + 1, /*col=*/ 1, nullptr, /*argIndex=*/ 0, /*labelRow=*/ 0);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "block->EditArrayOf() on __Block[1] failed." << std::endl;
        return;
    }

    tagName
        = (block->GetArrayOfGroupTagName(/*paramIndex=*/0, /*arrayOfIndex=*/0));
    CHECK(tagName == "MyRow");
    if (tagName != "MyRow")
    {
        errmsg << "Expected tag name \"MyRow\" on non-SureTest method, but found \"" << tagName << "\"."
            << std::endl;
        return;
    }
    debugOstream << "Tag of existing on non-SureTest method row was \"MyRow\" as expected." << std::endl;

    tagName
        = (block->GetArrayOfGroupTagName(/*paramIndex=*/0, /*arrayOfIndex=*/1));
    CHECK(tagName == "MyOtherRow");
    if (tagName != "MyOtherRow")
    {
        errmsg << "Expected tag name \"MyOtherRow\" on non-SureTest method, but found \"" << tagName << "\"."
            << std::endl;
        return;
    }
    debugOstream << "Tag of existing on non-SureTest method row was \"MyOtherRow\" as expected." << std::endl;

    tagName
        = (block->GetArrayOfGroupTagName(/*paramIndex=*/0, /*arrayOfIndex=*/2));
    CHECK(tagName == "");
    if (tagName != "")
    {
        errmsg << "Expected tag name \"\" on non-SureTest method, but found \"" << tagName << "\"."
            << std::endl;
        return;
    }
    debugOstream << "Tag of new row on non-SureTest method was \"\" as expected." << std::endl;
}


TEST(ResultsProcessingConcatenation)
{
    CHECK(rpUnoLoadStatus);
    if (!rpUnoLoadStatus)
    {
        errmsg
            << "Could not load ResultsProcessing.uno.  "
            << "Cannot run ResultsProcessingConcatenation test."
            << std::endl;
        return;
    }

    UTL_UTest *utest = TR_FindTestGroupUTest("TestGroup_0");
    CHECK(utest);
    UUT_Block *block = utest->GetBlock(0);
    CHECK(block);

    CHECK(block->DeallocateResultsProcessing(3));
    CHECK(block->DeallocateResultsProcessing(2));
    CHECK(block->DeallocateResultsProcessing(1));
    CHECK(block->DeallocateResultsProcessing(0));

    // Create new ResultsProcessing objects.
    CHECK(block->InsertResultsProcessingRow(0, "resultsProcessingFunction"));
    CHECK(block->InsertResultsProcessingRow(1, "resultsProcessingFunction"));
    CHECK(block->InsertResultsProcessingRow(2, "resultsProcessingFunction"));
    CHECK(block->InsertResultsProcessingRow(3, "resultsProcessingFunction"));

    Expr *intExpressions[4] = { 0 };
    Expr *floatExpressions[4] = { 0 };
    std::vector<Expression> resultExpressions = { 
        Expression("TestGroup_0.Block1.Result.RP0"),
        Expression("TestGroup_0.Block1.Result.RP1"),
        Expression("TestGroup_0.Block1.Result.RP2"),
        Expression("TestGroup_0.Block1.Result.RP3")
    };
    const char *inputExpressionName = NULL;

    inputExpressionName = "TestGroup_0.Block1.myInt.RP0";
    intExpressions[0]
        = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(intExpressions[0]);
    intExpressions[0]->Change("7");
    intExpressions[0]->Change("8");
    CHECK(intExpressions[0]->GetIntValue() == 8);
    if (intExpressions[0]->GetIntValue() != 8) {
        errmsg << "Expected intExpressions[0]->GetIntValue() to be 8, found "
            << intExpressions[0]->GetValue() << std::endl;
        return;
    }

    inputExpressionName = "TestGroup_0.Block1.myInt.RP1";
    intExpressions[1]
        = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(intExpressions[1]);
    intExpressions[1]->Change("7");
    intExpressions[1]->Change("8");
    CHECK(intExpressions[1]->GetIntValue() == 8);
    if (intExpressions[1]->GetIntValue() != 8) {
        errmsg << "Expected intExpressions[1]->GetIntValue() to be 8, found "
            << intExpressions[1]->GetValue() << std::endl;
        return;
    }

    inputExpressionName = "TestGroup_0.Block1.myInt.RP2";
    intExpressions[2]
        = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(intExpressions[2]);
    intExpressions[2]->Change("7");
    intExpressions[2]->Change("8");
    CHECK(intExpressions[2]->GetIntValue() == 8);
    if (intExpressions[2]->GetIntValue() != 8) {
        errmsg << "Expected intExpressions[2]->GetIntValue() to be 8, found "
            << intExpressions[2]->GetValue() << std::endl;
        return;
    }

    inputExpressionName = "TestGroup_0.Block1.myInt.RP3";
    intExpressions[3]
        = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(intExpressions[3]);
    intExpressions[3]->Change("7");
    intExpressions[3]->Change("8");
    CHECK(intExpressions[3]->GetIntValue() == 8);
    if (intExpressions[3]->GetIntValue() != 8) {
        errmsg << "Expected intExpressions[3]->GetIntValue() to be 8, found "
            << intExpressions[3]->GetValue() << std::endl;
        return;
    }

    inputExpressionName = "TestGroup_0.Block1.myFloat.RP0";
    floatExpressions[0]
        = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(floatExpressions[0]);
    floatExpressions[0]->Change("5.0");
    floatExpressions[0]->Change("4.0");
    CHECK(floatExpressions[0]->GetValue() == 4.0);
    if (floatExpressions[0]->GetValue() != 4.0) {
        errmsg << "Expected floatExpressions[0]->GetValue() to be 4.0, found "
            << floatExpressions[0]->GetValue() << std::endl;
        return;
    }

    inputExpressionName = "TestGroup_0.Block1.myFloat.RP1";
    floatExpressions[1]
        = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(floatExpressions[1]);
    floatExpressions[1]->Change("5.0");
    floatExpressions[1]->Change("4.0");
    CHECK(floatExpressions[1]->GetValue() == 4.0);
    if (floatExpressions[1]->GetValue() != 4.0) {
        errmsg << "Expected floatExpressions[1]->GetValue() to be 4.0, found "
            << floatExpressions[1]->GetValue() << std::endl;
        return;
    }

    inputExpressionName = "TestGroup_0.Block1.myFloat.RP2";
    floatExpressions[2]
        = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(floatExpressions[2]);
    floatExpressions[2]->Change("5.0");
    floatExpressions[2]->Change("4.0");
    CHECK(floatExpressions[2]->GetValue() == 4.0);
    if (floatExpressions[2]->GetValue() != 4.0) {
        errmsg << "Expected floatExpressions[2]->GetValue() to be 4.0, found "
            << floatExpressions[2]->GetValue() << std::endl;
        return;
    }

    inputExpressionName = "TestGroup_0.Block1.myFloat.RP3";
    floatExpressions[3]
        = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(floatExpressions[3]);
    floatExpressions[3]->Change("5.0");
    floatExpressions[3]->Change("4.0");
    CHECK(floatExpressions[3]->GetValue() == 4.0);
    if (floatExpressions[3]->GetValue() != 4.0) {
        errmsg << "Expected floatExpressions[3]->GetValue() to be 4.0, found "
            << floatExpressions[3]->GetValue() << std::endl;
        return;
    }

    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("OldFlow_0", EV_NEW_FLOW));
    CHECK(flow);
    EV_CURTP->SetActiveNewFlow(flow);
        
    // Execute it.
    boolean executeStatus = flow->Execute();
    CHECK(executeStatus);

    const char *outputExpressionName = NULL;
    int returnValue = 0;

    Expression blockResultExpression("TestGroup_0.Block1.Result");
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), blockResultExpression.GetValue());

    floatExpressions[0]->Change("5.0");
    CHECK(flow->Execute());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), blockResultExpression.GetValue());

    floatExpressions[0]->Change("4.0");
    floatExpressions[1]->Change("5.0");
    CHECK(flow->Execute());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), blockResultExpression.GetValue());

    floatExpressions[1]->Change("4.0");

    floatExpressions[2]->Change("5.0");
    CHECK(flow->Execute());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), blockResultExpression.GetValue());

    floatExpressions[2]->Change("4.0");

    floatExpressions[3]->Change("5.0");
    CHECK(flow->Execute());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), blockResultExpression.GetValue());

    floatExpressions[3]->Change("4.0");

    CHECK(flow->Execute());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), blockResultExpression.GetValue());


    // Clear out leftovers from above.  Leave RP1.
    CHECK(block->DeallocateResultsProcessing(3));
    CHECK(block->DeallocateResultsProcessing(2));
    CHECK(block->DeallocateResultsProcessing(0));
}


TEST(ConflictingRpNames)
{
    CHECK(rpUnoLoadStatus);
    if (!rpUnoLoadStatus)
    {
        errmsg
            << "Could not load ResultsProcessing.uno.  "
            << "Cannot run ConflictingRpNames test."
            << std::endl;
        return;
    }

    debugOstream << "Testing that setting a ResultsProcessing tag name in a child that "
        << "conflicts with a name in a parent fails." << std::endl;
    UTL_UTest *utest = TR_FindTestGroupUTest("TestGroup_1");
    CHECK(utest);
    UUT_Block *block = utest->GetBlock(0);
    CHECK(block);
    UUT_ResultsProcessing *childRp = block->GetResultsProcessing(1);
    CHECK(childRp);
    CHECK(!childRp->SetTag("RP1"));

    debugOstream << "Testing that setting a ResultsProcessing tag name in a parent "
        << "that conflicts with a name in a child results in the child tag "
        << "becoming local." << std::endl;
    CHECK(!childRp->IsTagLocal());

    utest = TR_FindTestGroupUTest("TestGroup_0");
    CHECK(utest);
    block = utest->GetBlock(0);
    CHECK(block);
    UUT_ResultsProcessing *parentRp = block->GetResultsProcessing(1);
    CHECK(parentRp);
    CHECK(parentRp->SetTag("RP1_1"));
    CHECK(!childRp->IsTagLocal());
}


TEST(ResultsProcessingCellTest)
{
    UTL_UTest *utest = TR_FindTestGroupUTest("ResultsProcessingCellTest");
    CHECK(utest);

    auto block = utest->GetBlock(0);
    CHECK(block);

    int startRpRow = 10;
    CHECK(block->GetNumResultsProcessing() == 1);
    int rpIndex = 0;
    // Tag field
    {
        std::string temp = block->GetResultsProcessingTagName(rpIndex);
        CHECK_EQUAL("RP1", temp);
        CHECK(block->SetResultsProcessingTagName(rpIndex, "RP44"));
        temp = block->GetResultsProcessingTagName(rpIndex);
        CHECK_EQUAL("RP44", temp);
    }

    // Enable field
    {
        std::string temp = block->GetResultsProcessingEnableStr(rpIndex);
        CHECK(temp == "TRUE");
        CHECK((block->GetCellData(startRpRow, 1).GetCellAttributes() & UTL_ToolCellInfo::DISABLED) == false);

        // disable and validate cell
        CHECK(block->SetResultsProcessingEnableExpr(rpIndex, "FALSE") != 0);
        temp = block->GetResultsProcessingEnableStr(rpIndex);
        CHECK(temp == "FALSE");
        CHECK(block->GetCellData(startRpRow, 1).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // Tag
        CHECK(block->GetCellData(startRpRow, 3).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // Exec
        CHECK(block->GetCellData(startRpRow, 4).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // Result
        CHECK(block->GetCellData(startRpRow, 4).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // Comment

        CHECK(block->GetCellData(startRpRow + 2, 2).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // myFloat
        CHECK(block->GetCellData(startRpRow + 2, 3).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // myInt
    }

    CHECK(block->SetResultsProcessingEnableExpr(rpIndex, "TRUE") != 0); // Set back to true

    // Comment field
    {
        std::string temp = block->GetResultsProcessingComment(rpIndex);
        CHECK_EQUAL(std::string("Good ResultsProcessing function."), temp);
        CHECK(block->SetResultsProcessingComment(rpIndex, "Changed"));
        temp = block->GetResultsProcessingComment(rpIndex);
        CHECK_EQUAL(std::string("Changed"), temp);
    }

    // Exec field
    {
        CHECK(block->GetResultsProcessingExec(rpIndex));
        CHECK_EQUAL(false, block->GetResultsProcessingExecIsInherited(rpIndex));
        CHECK_EQUAL("resultsProcessingFunction", block->GetResultsProcessingExecName(rpIndex));

        CHECK_EQUAL("myFloat", block->GetResultsProcessingExecParamLabel(rpIndex, 0));
        CHECK_EQUAL("myInt", block->GetResultsProcessingExecParamLabel(rpIndex, 1));

        // CHECK_EQUAL("4", block->GetResultsProcessingExecParamStr(0, 0));
        // CHECK_EQUAL("8", block->GetResultsProcessingExecParamStr(0, 1));

        CHECK(block->SetResultsProcessingExecExpr(rpIndex, "resultsProcessingFunction2"));
        CHECK(block->GetResultsProcessingExec(rpIndex));
        CHECK_EQUAL("resultsProcessingFunction2", block->GetResultsProcessingExecName(rpIndex));

        CHECK_EQUAL("myFloat2", block->GetResultsProcessingExecParamLabel(rpIndex, 0));
        CHECK_EQUAL("myInt2", block->GetResultsProcessingExecParamLabel(rpIndex, 1));

        CHECK(block->SetResultsProcessingExecParamExpr(rpIndex, 0, "22"));
        CHECK(block->SetResultsProcessingExecParamExpr(rpIndex, 1, "11"));

        CHECK_EQUAL("22", block->GetResultsProcessingExecParamStr(rpIndex, 0));
        CHECK_EQUAL(true, block->IsResultsProcessingParamLocal(rpIndex, 0));
        CHECK_EQUAL("11", block->GetResultsProcessingExecParamStr(rpIndex, 1));
        CHECK_EQUAL(true, block->IsResultsProcessingParamLocal(rpIndex, 1));
    }

    // Insert InsertResultsProcessing
    startRpRow += 4;
    CHECK(block->SetCellValue(startRpRow, 3, "resultsProcessingFunction2"));
    CHECK_EQUAL(2, block->GetNumResultsProcessing());

    // delete it
    CHECK(block->DeleteResultsProcessingRow(startRpRow, 3));
    CHECK_EQUAL(1, block->GetNumResultsProcessing());

    // re-insert and validate cell data
    CHECK(block->SetCellValue(startRpRow, 3, "resultsProcessingFunction2"));
    CHECK_EQUAL(2, block->GetNumResultsProcessing());
    ++rpIndex; // Increment index
    // Tag field
    {
        std::string temp = block->GetResultsProcessingTagName(rpIndex);
        CHECK_EQUAL("RP0", temp);
    }

    // Enable field
    {
        std::string temp = block->GetResultsProcessingEnableStr(rpIndex);
        CHECK(temp == "TRUE");
        CHECK((block->GetCellData(startRpRow, 1).GetCellAttributes() & UTL_ToolCellInfo::DISABLED) == false);

        // disable and validate cell
        CHECK(block->SetResultsProcessingEnableExpr(rpIndex, "FALSE") != 0);
        temp = block->GetResultsProcessingEnableStr(rpIndex);
        CHECK(temp == "FALSE");
        CHECK(block->GetCellData(startRpRow, 1).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // Tag
        CHECK(block->GetCellData(startRpRow, 3).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // Exec
        CHECK(block->GetCellData(startRpRow, 4).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // Result
        CHECK(block->GetCellData(startRpRow, 4).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // Comment

        CHECK(block->GetCellData(startRpRow + 2, 2).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // myFloat
        CHECK(block->GetCellData(startRpRow + 2, 3).GetCellAttributes() & UTL_ToolCellInfo::DISABLED); // myInt
    }

    CHECK(block->SetResultsProcessingEnableExpr(rpIndex, "TRUE") != 0); // Set back to true

    // Comment field
    {
        CHECK(block->SetResultsProcessingComment(rpIndex, "New RP"));
        std::string temp = block->GetResultsProcessingComment(rpIndex);
        CHECK_EQUAL(std::string("New RP"), temp);
    }

    // Exec field
    {
        CHECK(block->GetResultsProcessingExec(rpIndex));
        CHECK_EQUAL(false, block->GetResultsProcessingExecIsInherited(rpIndex));
        CHECK_EQUAL("resultsProcessingFunction2", block->GetResultsProcessingExecName(rpIndex));

        CHECK_EQUAL("myFloat2", block->GetResultsProcessingExecParamLabel(rpIndex, 0));
        CHECK_EQUAL("myInt2", block->GetResultsProcessingExecParamLabel(rpIndex, 1));

        // CHECK_EQUAL("4", block->GetResultsProcessingExecParamStr(0, 0));
        // CHECK_EQUAL("8", block->GetResultsProcessingExecParamStr(0, 1));

        CHECK(block->SetResultsProcessingExecExpr(rpIndex, "resultsProcessingFunction"));
        CHECK(block->GetResultsProcessingExec(rpIndex));
        CHECK_EQUAL("resultsProcessingFunction", block->GetResultsProcessingExecName(rpIndex));

        CHECK_EQUAL("myFloat", block->GetResultsProcessingExecParamLabel(rpIndex, 0));
        CHECK_EQUAL("myInt", block->GetResultsProcessingExecParamLabel(rpIndex, 1));

        CHECK(block->SetResultsProcessingExecParamExpr(rpIndex, 0, "55"));
        CHECK(block->SetResultsProcessingExecParamExpr(rpIndex, 1, "33"));

        CHECK_EQUAL("55", block->GetResultsProcessingExecParamStr(rpIndex, 0));
        CHECK_EQUAL(true, block->IsResultsProcessingParamLocal(rpIndex, 0));
        CHECK_EQUAL("33", block->GetResultsProcessingExecParamStr(rpIndex, 1));
        CHECK_EQUAL(true, block->IsResultsProcessingParamLocal(rpIndex, 1));
    }
}


TEST(ResultsProcessingInheritance)
{
    debugOstream << "Testing ResultsProcessing inheritance." << std::endl;

    bool (*rpFunctionCalled)(int rpFunctionIndex)
        = reinterpret_cast<bool (*)(int)>(dlsym(dlOpenHandle, "_Z16rpFunctionCalledi"));
    CHECK(rpFunctionCalled);
    void (*clearRpFunctionCalls)()
        = reinterpret_cast<void (*)()>(dlsym(dlOpenHandle, "_Z20clearRpFunctionCallsv"));
    CHECK(clearRpFunctionCalls);

    // Get the flow that has RP objects that cascade parameters.
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("OldFlow_1", EV_NEW_FLOW));
    CHECK(flow);
    if (flow == nullptr)
    {
        errmsg << "TR_FindSymbol(\"OldFlow_1\", EV_NEW_FLOW) returned nullptr." << std::endl;
        return;
    }

    UTL_UTest *utest = TR_FindTestGroupUTest("TestGroup_10");
    CHECK(utest);

    auto parentBlock = utest->GetBlock(0);
    CHECK(parentBlock);

    utest = TR_FindTestGroupUTest("TestGroup_11");
    CHECK(utest);

    auto childBlock1 = utest->GetBlock(0);
    CHECK(childBlock1);

    utest = TR_FindTestGroupUTest("TestGroup_12");
    CHECK(utest);

    auto childBlock2 = utest->GetBlock(0);
    CHECK(childBlock2);

    // Verify baseline
    CHECK(!parentBlock->IsResultsProcessingTagNameInherited(1));
    CHECK( childBlock1->IsResultsProcessingTagNameInherited(1));
    CHECK( childBlock2->IsResultsProcessingTagNameInherited(1));
    CHECK(!parentBlock->GetResultsProcessingEnableIsInherited(1));
    CHECK( childBlock1->GetResultsProcessingEnableIsInherited(1));
    CHECK( childBlock2->GetResultsProcessingEnableIsInherited(1));
    CHECK(!parentBlock->GetResultsProcessingExecIsInherited(1));
    CHECK( childBlock1->GetResultsProcessingExecIsInherited(1));
    CHECK( childBlock2->GetResultsProcessingExecIsInherited(1));
    CHECK(!parentBlock->IsResultsProcessingCommentInherited(1));
    CHECK( childBlock1->IsResultsProcessingCommentInherited(1));
    CHECK( childBlock2->IsResultsProcessingCommentInherited(1));


    // Tag inheritance
    // No need to verify inheritance here since we just did it.
    // Starting with, the two children should be inherited.
    CHECK(!parentBlock->IsResultsProcessingTagNameInherited(1));
    CHECK( childBlock1->IsResultsProcessingTagNameInherited(1));
    CHECK( childBlock2->IsResultsProcessingTagNameInherited(1));

    // We should not be able to set a tag to the tag of another RP in the parent
    // or either child.
    CHECK(!parentBlock->SetResultsProcessingTagName(1, "RP1"));
    CHECK(!childBlock1->SetResultsProcessingTagName(1, "RP1"));
    CHECK(!childBlock2->SetResultsProcessingTagName(1, "RP1"));
    CHECK(!parentBlock->IsResultsProcessingTagNameInherited(1));
    CHECK( childBlock1->IsResultsProcessingTagNameInherited(1));
    CHECK( childBlock2->IsResultsProcessingTagNameInherited(1));

    // If we change the tag in the parent, the tag should update in both
    // children and both children should remain inherited.
    CHECK(parentBlock->SetResultsProcessingTagName(1, "RP4"));
    CHECK(!parentBlock->IsResultsProcessingTagNameInherited(1));
    CHECK( childBlock1->IsResultsProcessingTagNameInherited(1));
    CHECK( childBlock2->IsResultsProcessingTagNameInherited(1));

    // Executive inheritance
    CHECK(!parentBlock->GetResultsProcessingExecIsInherited(1));
    CHECK( childBlock1->GetResultsProcessingExecIsInherited(1));
    CHECK( childBlock2->GetResultsProcessingExecIsInherited(1));

    // The parent block only uses resultsProcessingFunction,
    // resultsProcessingFunctionWithOutputParameter, and
    // resultsProcessingFunctionWithTmResultInputParameter and child blocks
    // do not override anything.  Verify this base state.
    clearRpFunctionCalls();
    flow->Execute();
    CHECK( rpFunctionCalled(0)); // resultsProcessingFunction
    CHECK(!rpFunctionCalled(1)); // resultsProcessingFunction2
    CHECK( rpFunctionCalled(2)); // resultsProcessingFunctionWithOutputParameter
    CHECK( rpFunctionCalled(3)); // resultsProcessingFunctionWithTmResultInputParameter
    CHECK(!rpFunctionCalled(4)); // resultsProcessingNoTestFunction
    CHECK(!rpFunctionCalled(5)); // resultsProcessingReplacementFunction

    // If we change the executive in one of the parent block ResultsProcessing
    // objects, that should reflect in the children.  Again, all blocks should
    // use the same set of functions, this time replacing
    // resultsProcessingFunction with resultsProcessingReplacementFunction.
    // The executives in the two child blocks should remain inherited.
    CHECK( parentBlock->SetResultsProcessingExecExpr(1, "resultsProcessingReplacementFunction"));
    CHECK(!parentBlock->GetResultsProcessingExecIsInherited(1));
    CHECK( childBlock1->GetResultsProcessingExecIsInherited(1));
    CHECK( childBlock2->GetResultsProcessingExecIsInherited(1));
    clearRpFunctionCalls();
    flow->Execute();
    CHECK(!rpFunctionCalled(0)); // resultsProcessingFunction
    CHECK(!rpFunctionCalled(1)); // resultsProcessingFunction2
    CHECK( rpFunctionCalled(2)); // resultsProcessingFunctionWithOutputParameter
    CHECK( rpFunctionCalled(3)); // resultsProcessingFunctionWithTmResultInputParameter
    CHECK(!rpFunctionCalled(4)); // resultsProcessingNoTestFunction
    CHECK( rpFunctionCalled(5)); // resultsProcessingReplacementFunction

    // If we change the executive in one of the child blocks back to
    // resultsProcessingFunction, then we should see that executed in addition
    // to resultsProcessingReplacementFunction specified in the parent.  The
    // executive in the child block we set should no longer be inherited, but it
    // should remain inherited in the other child block.
    CHECK( childBlock1->SetResultsProcessingExecExpr(1, "resultsProcessingFunction"));
    CHECK(!parentBlock->GetResultsProcessingExecIsInherited(1));
    CHECK(!childBlock1->GetResultsProcessingExecIsInherited(1));
    CHECK( childBlock2->GetResultsProcessingExecIsInherited(1));
    clearRpFunctionCalls();
    flow->Execute();
    CHECK( rpFunctionCalled(0)); // resultsProcessingFunction
    CHECK(!rpFunctionCalled(1)); // resultsProcessingFunction2
    CHECK( rpFunctionCalled(2)); // resultsProcessingFunctionWithOutputParameter
    CHECK( rpFunctionCalled(3)); // resultsProcessingFunctionWithTmResultInputParameter
    CHECK(!rpFunctionCalled(4)); // resultsProcessingNoTestFunction
    CHECK( rpFunctionCalled(5)); // resultsProcessingReplacementFunction
}


TEST(BlockDebugMethods)
{
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("OldFlow_0", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    EV_CURTP->SetActiveNewFlow(flow);
    // UTL_UTest *utest = TR_FindTestGroupUTest("TestGroup_0");
    // UUT_Block *block = utest ? utest->GetBlock(0) : nullptr;
    // CHECK_ABORT_FAIL(block);

    // ResultsProcessing at index 1 is disabled in the .uno.  It's configured
    // with parameters that should cause the test group (and groups that inherit
    // from it) to fail if enabled.  First, verify passing status with the RP
    // disabled (default behavior), then enable it and verify that everything
    // fails as expected.
    flow->Execute();


    UTL_UTest *utest = TR_FindTestGroupUTest("TestGroup_0");
    CHECK_ABORT_FAIL(utest);
    UUT_Block *block = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block);
    // 1.0 for MyRow and 1.5 for MyOtherRow are the values the normal Execute stuffs in there
    CHECK_EQUAL(IntS(2), Expression("TestGroup_0.Block1.NumAverages.MyRow").GetValue().GetIntS());
    CHECK_EQUAL(FloatM(1.0), Expression("TestGroup_0.Block1.Value.MyRow").GetValue().GetFloatM());
    CHECK_EQUAL(4, Expression("TestGroup_0.Block1.NumAverages.MyOtherRow").GetValue().GetIntS());
    CHECK_EQUAL(FloatM(1.5), Expression("TestGroup_0.Block1.Value.MyOtherRow").GetValue().GetFloatM());

    // Execute the first row. MyRow result changes, but not MyOtherRow
    block->DebugExecuteRow(0);
    CHECK_EQUAL(FloatM(4.0), Expression("TestGroup_0.Block1.Value.MyRow").GetValue().GetFloatM());
    CHECK_EQUAL(FloatM(1.5), Expression("TestGroup_0.Block1.Value.MyOtherRow").GetValue().GetFloatM());

    // Execute the second row. MyRow result changes, but not MyOtherRow
    block->DebugExecuteRow(1);
    CHECK_EQUAL(FloatM(4.0), Expression("TestGroup_0.Block1.Value.MyRow").GetValue().GetFloatM());
    CHECK_EQUAL(FloatM(8.0), Expression("TestGroup_0.Block1.Value.MyOtherRow").GetValue().GetFloatM());


    // Modify the input expression, parameter 2 (NumAverages), row 0
    CHECK(block->ChangeArgExpr("3.0", 2, 0));
    // Execute the row and make sure the new parameter was used
    block->DebugExecuteRow(0);
    CHECK_EQUAL(FloatM(6.0), Expression("TestGroup_0.Block1.Value.MyRow").GetValue().GetFloatM());


    // EXECUTE RESULTS PROCESSING ROW
    CHECK_EQUAL(4.0, Expression("TestGroup_0.Block1.myFloat.RP1").GetValue().GetFloatS());
    CHECK_EQUAL(8, Expression("TestGroup_0.Block1.myInt.RP1").GetValue().GetIntS());
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_0.Block1.Result.RP1").GetValue());

    // CHANGE PARAMETER AND RE-EXECUTE, SHOULD FAIL
    CHECK(block->SetResultsProcessingExecParamExpr(0, 0, "16.0"));
    CHECK_EQUAL(16.0, Expression("TestGroup_0.Block1.myFloat.RP1").GetValue().GetFloatS());
    block->DebugExecuteResultsProcessingRow(0);
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), Expression("TestGroup_0.Block1.Result.RP1").GetValue());
    // CHANGE OTHER PARAMTER AND EXECUTE, SHOULD PASS
    CHECK(block->SetResultsProcessingExecParamExpr(0, 1, "2"));
    CHECK_EQUAL(16.0, Expression("TestGroup_0.Block1.myFloat.RP1").GetValue().GetFloatS());
    block->DebugExecuteResultsProcessingRow(0);
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), Expression("TestGroup_0.Block1.Result.RP1").GetValue());
}

///////////////////////////////////////////////////////////////////////////////
// BUG:  Once UpdateResultsProcessing runs, the parameter expressions for the
// results processing objects are no longer correct and cannot be relied upon.
///////////////////////////////////////////////////////////////////////////////

TEST(UpdateResultsProcessing)
{
    CHECK(rpUnoLoadStatus);
    if (!rpUnoLoadStatus)
    {
        errmsg
            << "Could not load ResultsProcessing.uno.  "
            << "Cannot run UpdateResultsProcessing test."
            << std::endl;
        return;
    }

    // Find the flow with the ResultsProcessing object in a block.
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("OldFlow_0", EV_NEW_FLOW));
    CHECK(flow);
    if (flow == nullptr)
    {
        errmsg << "TR_FindSymbol(\"OldFlow_0\", EV_NEW_FLOW) returned nullptr." << std::endl;
        return;
    }
    debugOstream << "Found flow with ResultsProcessing object." << std::endl;
    EV_CURTP->SetActiveNewFlow(flow);

    UTL_ApplicationLibrary* appl = new(BASE_SHMINFO) UTL_ApplicationLibrary;
    appl->setLibraryName("ResultsProcessing1");
    appl->setLibraryPath(".");
    bool successful = appl->loadLibrary();
    CHECK(successful);
    if (!successful)
    {
        errmsg << "appl->loadLibrary() of ResultsProcessing1 failed." << std::endl;
        return;
    }

    flow->Execute();

    // Get the expression for the ResultsProcessing Result value.
    Expression outputExpression("TestGroup_0.Block1.Result.RP1");

    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), outputExpression.GetValue());

    const char *inputExpressionName = "TestGroup_0.Block1.myInt.RP1";
    Expr *intExpression = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(intExpression);
    if (intExpression == nullptr)
    {
        errmsg << "Could not find expression " << inputExpressionName << "." << std::endl;
        return;
    }
    intExpression->Change("9");

    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), outputExpression.GetValue());
    // Reset the expression value.
    intExpression->Change("8");

    appl->unloadLibrary();
    appl->clearDependsOn();

    appl = new(BASE_SHMINFO) UTL_ApplicationLibrary;
    appl->setLibraryName("ResultsProcessing2");
    appl->setLibraryPath(".");
    successful = appl->loadLibrary();
    CHECK(successful);
    if (!successful)
    {
        errmsg << "appl->loadLibrary() of ResultsProcessing2 failed." << std::endl;
        return;
    }

    // Setup the new parameters
    inputExpressionName = "TestGroup_0.Block1.myFloat2.RP1";
    Expr *floatExpression = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(floatExpression);
    if (floatExpression == nullptr)
    {
        errmsg << "Could not find expression " << inputExpressionName << "." << std::endl;
        return;
    }
    floatExpression->Change("4.0");

    inputExpressionName = "TestGroup_0.Block1.myInt2.RP1";
    intExpression = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(intExpression);
    if (intExpression == nullptr)
    {
        errmsg << "Could not find expression " << inputExpressionName << "." << std::endl;
        return;
    }
    intExpression->Change("8");

    inputExpressionName = "TestGroup_0.Block1.myBool2.RP1";
    Expr *boolExpression = BaseSymbol::ExprLookup(inputExpressionName)
        ?: Expr::ExprLookup(inputExpressionName);
    CHECK(boolExpression);
    if (boolExpression == nullptr)
    {
        errmsg << "Could not find expression " << inputExpressionName << "." << std::endl;
        return;
    }
    boolExpression->Change("TRUE");

    // Run the flow and verify the results.
    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), outputExpression.GetValue());

    // Run through expression updates and verifications.  A product of 32 is
    // passing unless the bool is FALSE.
    boolExpression->Change("FALSE");
    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), outputExpression.GetValue());

    boolExpression->Change("TRUE");
    intExpression->Change("9");
    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_FAIL), outputExpression.GetValue());

    boolExpression->Change("FALSE");
    flow->Execute();
    CHECK_EQUAL(EnumM<TM_RESULT>(TM_PASS), outputExpression.GetValue());

    appl->unloadLibrary();
    appl->clearDependsOn();

    if (dlOpenHandle)
    {
        if (dlclose(dlOpenHandle) == 0)
        {
            dlOpenHandle = NULL;
        }
        else
        {
            errmsg << "Could not close dlOpenHandle." << std::endl;
        }
    }

    appl->setLibraryName("UTestSource");
    appl->setLibraryPath(".");
    successful = appl->loadLibrary();
    CHECK(successful);
    if (!successful)
    {
        errmsg << "appl->loadLibrary() of UTestSource failed." << std::endl;
        return;
    }
}

bool MyPreSetup()
{
  const char* sourceFile = "./libUTestSource.un.so";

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
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("UTest.uno", MyPreSetup)

//==============================================================================
