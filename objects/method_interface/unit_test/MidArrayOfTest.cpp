//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: MidArrayOfTest.cpp
// Created: Jun 10, 2008
// Description:
//

#include <unit_test/LtxSutMacros.h>
#include <UTL_TMBaseExec.h>
#include <UTL_UTest.h>
#include <RunTimeData.hxx>


#include <dlfcn.h>
#include <unistd.h>
#include <iostream>

using namespace std;
using namespace UTL; 

TEST(AssignArrayOf)
{
  ArrayOfIntS myArr1;
  CHECK_EQUAL(SV_SCALAR_S, myArr1.GetArrayConfig());
  CHECK_EQUAL(SV_INT, myArr1.GetArrayType());
  

  BasicVar bv = ArrayOfIntS();
  SV_TYPE type = bv.GetType();
  SV_CONFIG config = bv.GetConfig();
  CHECK_EQUAL(SV_ARRAY_OF, type);
  CHECK_EQUAL(SV_CONFIG_NONE, config);

  type = bv.GetArrayType();
  config = bv.GetArrayConfig();
  CHECK_EQUAL(SV_SCALAR_S, config);
  CHECK_EQUAL(SV_INT, type);

  ArrayOfFloatS myArr2;
  CHECK_EQUAL(SV_SCALAR_S, myArr2.GetArrayConfig());
  CHECK_EQUAL(SV_FLOAT, myArr2.GetArrayType());

  bv = ArrayOfFloatS();
  type = bv.GetType();
  config = bv.GetConfig();
  CHECK_EQUAL(SV_ARRAY_OF, type);
  CHECK_EQUAL(SV_CONFIG_NONE, config);

  type = bv.GetArrayType();
  config = bv.GetArrayConfig();
  CHECK_EQUAL(SV_SCALAR_S, config);
  CHECK_EQUAL(SV_FLOAT, type);
}

TEST(InstallTable)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}


TEST(InputArrayOfIntS)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetArrayOfIntSElem", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  EVO_FlowNode *flowNode = new(BASE_SHARED_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DummyNode");
  flowNode->CreateTestGroup();
  UTL_UTest *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  CHECK_EQUAL(2, execObject->GetNumParams());
  CHECK_EQUAL("myArrayOf", execObject->GetParamName(0));

  // append one elem 
  execObject->AppendParamArrayElem(0);
  CHECK(execObject->ChangeParamExpr("40", 0, 0));
  Expr *elem1 = execObject->GetParam(0,0);
  CHECK_EQUAL("40", elem1->GetValue(NATURAL_FORMAT));
  
  // now insert above the first
  execObject->InsertParamArrayElem(0, 0);
  CHECK(execObject->ChangeParamExpr("50", 0, 0));
  elem1 = execObject->GetParam(0,0);
  Expr *elem2 = execObject->GetParam(0,1);
  CHECK_EQUAL("50", elem1->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("40", elem2->GetValue(NATURAL_FORMAT));

  // the second arg is the index used to retrieve the return value, get index 0
  CHECK(execObject->ChangeParamExpr("0", 1));
  execObject->Execute();

  Expr retValue;
  retValue.SetOutputExpr();
  retValue.Change("#");
  retValue.JamType(EXPR_INTEGER);
  execObject->JamReturnValue(&retValue);
  CHECK_EQUAL("50", retValue.GetValue(NATURAL_FORMAT));

  // now get index 1
  CHECK(execObject->ChangeParamExpr("1", 1));
  execObject->Execute();

  retValue.SetOutputExpr();
  retValue.Change("#");
  retValue.JamType(EXPR_INTEGER);
  execObject->JamReturnValue(&retValue);
  CHECK_EQUAL("40", retValue.GetValue(NATURAL_FORMAT));

  execObject->Destruct();
}


TEST(InputArrayOfIntM)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetArrayOfIntMElem", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  CHECK_EQUAL(2, execObject->GetNumParams());
  CHECK_EQUAL("myArrayOf", execObject->GetParamName(0));

  // append one elem 
  execObject->AppendParamArrayElem(0);
  CHECK(execObject->ChangeParamExpr("Site(40, 41, 42, 43, 44)", 0, 0));  // this should have changed newElem2
  Expr *elem1 = execObject->GetParam(0,0);
  CHECK_EQUAL("41", elem1->GetValueConst(NATURAL_FORMAT, 2));
  
  // now insert above the first
  execObject->InsertParamArrayElem(0, 0);
  CHECK(execObject->ChangeParamExpr("Site(50, 51, 52, 53, 54)", 0, 0));  // this should have changed newElem1
  elem1 = execObject->GetParam(0,0);
  Expr *elem2 = execObject->GetParam(0,1);
  CHECK_EQUAL("54", elem1->GetValueConst(NATURAL_FORMAT, 5));
  CHECK_EQUAL("41", elem2->GetValueConst(NATURAL_FORMAT, 2));

  // the second arg is the index used to retrieve the return value, get index 0
  CHECK(execObject->ChangeParamExpr("0", 1));
  execObject->Execute();

  Expr retValue;
  retValue.SetOutputExpr();
  retValue.Change("#");
  retValue.JamType(EXPR_INTEGER);
  execObject->JamReturnValue(&retValue);
  const char* multiValue = retValue.DisplayCell(ev_ShowMultiValue);
  CHECK_EQUAL("50,51,52,53,54", multiValue);

  // now get index 1
  CHECK(execObject->ChangeParamExpr("1", 1));
  execObject->Execute();

  retValue.SetOutputExpr();
  retValue.Change("#");
  retValue.JamType(EXPR_INTEGER);
  execObject->JamReturnValue(&retValue);
  multiValue = retValue.DisplayCell(ev_ShowMultiValue);
  CHECK_EQUAL("40,41,42,43,44", multiValue);

  execObject->Destruct();
}


TEST(InputArrayOfIntS1D)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetArrayOfIntS1DElem", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  // append two elements
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  CHECK(execObject->ChangeParamExpr("IntArray(1,2,3,4,5)", 0, 0));
  CHECK(execObject->ChangeParamExpr("IntArray(10,20,30,40,50)", 0, 1));

  CHECK(execObject->ChangeParamExpr("0", 1));
  execObject->Execute();

  Expr retValue;
  retValue.SetOutputExpr();
  retValue.JamType("INTEGER[INTEGER]");
  retValue.Change("#");
  execObject->JamReturnValue(&retValue);
  ev_ArrayId arrId = retValue.GetArrayId();
  for (int i = 0; i < 5; i++)
    CHECK_EQUAL(i+1, arrId.GetIntValue(i));

  // now get index 1
  CHECK(execObject->ChangeParamExpr("1", 1));
  execObject->Execute();

  retValue.SetOutputExpr();
  retValue.JamType("INTEGER[INTEGER]");
  execObject->JamReturnValue(&retValue);
  arrId = retValue.GetArrayId();
  for (int i = 0; i < 5; i++)
    CHECK_EQUAL((i+1)*10, arrId.GetIntValue(i));

  execObject->Destruct();
}


TEST(TestArrayOfInt2D)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("ArrayOfIntS2DFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  // append two elements to each array-of
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(1);
  execObject->AppendParamArrayElem(1);
  CHECK(execObject->ChangeParamExpr("Array(IntArray(1,2,3,4,5),IntArray(10,20,30,40,50))", 0, 0));
  // Intentionally has different size cause that should not be a problem
  CHECK(execObject->ChangeParamExpr("Array(IntArray(6,7,8,9),IntArray(60,70,80,90),IntArray(600,700,800,900))", 0, 1));

  execObject->Execute();

  // Get the output ArrayOfIntS2D
  Expr *expr = execObject->GetParam(1, 0);
  CHECK_EQUAL("1 .. 50[2][5]", expr->GetValue(NATURAL_FORMAT));
  expr = execObject->GetParam(1, 1);
  CHECK_EQUAL("6 .. 900[3][4]", expr->GetValue(NATURAL_FORMAT));


  // Now do IntM2D
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("ArrayOfIntM2DFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  UTL_FuncCallExec *execObject2 =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  execObject2->AppendParamArrayElem(0);
  execObject2->AppendParamArrayElem(0);
  execObject2->AppendParamArrayElem(1);
  execObject2->AppendParamArrayElem(1);

  CHECK(execObject2->ChangeParamExpr("Site(Array(IntArray(1,2),IntArray(10,20)),Array(IntArray(3,4),IntArray(30,40)),Array(IntArray(5,6),IntArray(50,60)),Array(IntArray(7,8),IntArray(70,80)),Array(IntArray(9,10),IntArray(90,100)))", 0, 0));
  CHECK(execObject2->ChangeParamExpr("Site(Array(IntArray(10,20),IntArray(100,200)),Array(IntArray(30,40),IntArray(300,400)),Array(IntArray(50,60),IntArray(500,600)),Array(IntArray(70,80),IntArray(700,800)),Array(IntArray(90,100),IntArray(900,1000)))", 0, 1));

  execObject2->Execute();

  expr = execObject2->GetParam(1, 0);
  CHECK_EQUAL("1 .. 20[2][2],3 .. 40[2][2],5 .. 60[2][2],7 .. 80[2][2],9 .. 100[2][2]", 
              expr->DisplayCell(ev_ShowMultiValue));
  expr = execObject2->GetParam(1, 1);
  CHECK_EQUAL("10 .. 200[2][2],30 .. 400[2][2],50 .. 600[2][2],70 .. 800[2][2],90 .. 1000[2][2]",
              expr->DisplayCell(ev_ShowMultiValue));

  execObject2->Destruct();
  execObject->Destruct();
}


TEST(TestArrayOfIntLs)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("ArrayOfIntSLOutput", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  // append two elements -- this is an ArrayOfIntSL
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(1);
  execObject->AppendParamArrayElem(1);
  CHECK(execObject->ChangeParamExpr("IntArray(1,2,3,4,5)", 0, 0));
  CHECK(execObject->ChangeParamExpr("IntArray(10,20,30,40,50)", 0, 1));

  execObject->Execute();

  // the second arg is an output ArrOfIntSL -- if we get the values back then it
  // worked in both directions
  Expr *expr = execObject->GetParam(1, 0);
  CHECK_EQUAL("1 .. 5[5]", expr->GetValue(NATURAL_FORMAT));
  expr = execObject->GetParam(1, 1);
  CHECK_EQUAL("10 .. 50[5]", expr->GetValue(NATURAL_FORMAT));

  execObject->Destruct();
}


TEST(TestArrayOfPinMandML)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyArrayOfPinMLFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(1);
  execObject->AppendParamArrayElem(1);
  CHECK(execObject->ChangeParamExpr("P02+P03", 0, 0));
  CHECK(execObject->ChangeParamExpr("P01", 0, 1));

  execObject->Execute();

  // the second arg is an output ArrOfPinML -- if we get the values back then it
  // worked in both directions
  Expr *expr = execObject->GetParam(1, 0);
  CHECK_EQUAL("P02+P03", expr->GetValue(NATURAL_FORMAT));
  expr = execObject->GetParam(1, 1);
  CHECK_EQUAL("P01", expr->GetValue(NATURAL_FORMAT));

  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyArrayOfPinMFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  UTL_FuncCallExec *execObject2 =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  execObject2->AppendParamArrayElem(0);
  execObject2->AppendParamArrayElem(0);
  execObject2->AppendParamArrayElem(1);
  execObject2->AppendParamArrayElem(1);
  CHECK(execObject2->ChangeParamExpr("P03", 0, 0));
  CHECK(execObject2->ChangeParamExpr("P02", 0, 1));

  execObject2->Execute();
  
  // the second arg is an output ArrOfPinM -- if we get the values back then it
  // worked in both directions
  expr = execObject2->GetParam(1, 0);
  CHECK_EQUAL("P03", expr->GetValue(NATURAL_FORMAT));
  expr = execObject2->GetParam(1, 1);
  CHECK_EQUAL("P02", expr->GetValue(NATURAL_FORMAT));

  execObject->Destruct();
  execObject2->Destruct();
}


TEST(ArrayOfOutputArg)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("FillOutArrayOf", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);

  CHECK_EQUAL(3, execObject->GetNumParams());
  CHECK_EQUAL("myArrayOf", execObject->GetParamName(0));
  CHECK_EQUAL("numElem", execObject->GetParamName(1));
  CHECK_EQUAL("factor", execObject->GetParamName(2));

  // 10 elements, mutiplication factor 100
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);

  CHECK(execObject->ChangeParamExpr("10", 1));
  CHECK(execObject->ChangeParamExpr("100", 2));
  execObject->Execute();

  // the return value is the number of elements
  Expr retValue;
  retValue.SetOutputExpr();
  retValue.Change("#");
  retValue.JamType(EXPR_INTEGER);
  execObject->JamReturnValue(&retValue);
  CHECK_EQUAL("10", retValue.GetValue(NATURAL_FORMAT));

  // check each entry in the returned array-of 1st arg
  for (int i = 0; i < 10; i++) {
    Expr *expr = execObject->GetParam(0, i);
    CHECK_EQUAL(i * 100, expr->GetIntValue());
  }

  execObject->Destruct();
}


TEST(ArrayOfOutputArg2)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("FillOutArrayOfArray", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);

  CHECK_EQUAL(4, execObject->GetNumParams());
  CHECK_EQUAL("myArrayOf", execObject->GetParamName(0));
  CHECK_EQUAL("numElem", execObject->GetParamName(1));
  CHECK_EQUAL("firstElem", execObject->GetParamName(2));
  CHECK_EQUAL("factor", execObject->GetParamName(3));

  // 5 elements, mutiplication factor 10
  execObject->AppendParamArrayElem(0);
  CHECK(execObject->ChangeParamExpr("5", 1));
  CHECK(execObject->ChangeParamExpr("IntArray(1,2,3,4,5)", 2));
  CHECK(execObject->ChangeParamExpr("10", 3));
  execObject->Execute();

  // the return value is the number of elements
  Expr retValue;
  retValue.SetOutputExpr();
  retValue.JamType(EXPR_INTEGER);
  retValue.Change("#");
  execObject->JamReturnValue(&retValue);
  CHECK_EQUAL("5", retValue.GetValue(NATURAL_FORMAT));

  // each entry in the returned array-of 1st arg is an IntS1D
  for (int i = 0; i < 5; i++) {
    Expr *expr = execObject->GetParam(0, i);
    CHECK(expr != NULL);
    if (expr != NULL) {
      ev_ArrayId arrId = expr->GetArrayId();
      CHECK(arrId.IsValid());
      if (arrId.IsValid()) {
        for (int j = 0; j < 5; j++)
          CHECK_EQUAL((i+1) * (j+1) * 10, arrId.GetIntValue(j));
      }
    }
  }

  execObject->Destruct();
}


TEST(TestArrayOfUnsigned)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("ArrayOfUnsignedSFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  // append two elements -- this is an ArrayOfUnsignedS
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(1);
  execObject->AppendParamArrayElem(1);
  CHECK(execObject->ChangeParamExpr("3294967295U", 0, 0));
  CHECK(execObject->ChangeParamExpr("3294967296U", 0, 1));

  execObject->Execute();

  // the second arg is an output ArrOfUnsignedS -- if we get the values back then it
  // worked in both directions
  Expr *expr = execObject->GetParam(1, 0);
  CHECK_EQUAL("3294967295", expr->GetValue(NATURAL_FORMAT));
  expr = execObject->GetParam(1, 1);
  CHECK_EQUAL("3294967296", expr->GetValue(NATURAL_FORMAT));

  execObject->Destruct();
}

TEST(TestArrayOfEnum)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("ArrayOfEnumSFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  EVO_FlowNode *flownode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flownode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  // append two elements -- this is an ArrayOfEnumS
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(0);
  execObject->AppendParamArrayElem(1);
  execObject->AppendParamArrayElem(1);
  CHECK(execObject->ChangeParamExpr("TM_RESULT:TM_FAIL", 0, 0));
  CHECK(execObject->ChangeParamExpr("TM_RESULT:TM_PASS", 0, 1));

  execObject->Execute();

  // the second arg is an output ArrOfEnumS -- if we get the values back then it
  // worked in both directions
  Expr *expr = execObject->GetParam(1, 0);
  CHECK_EQUAL("TM_RESULT:TM_FAIL", expr->GetValue(NATURAL_FORMAT));
  expr = execObject->GetParam(1, 1);
  CHECK_EQUAL("TM_RESULT:TM_PASS", expr->GetValue(NATURAL_FORMAT));

  // now in a test method
  EVO_FlowNode *flowNode = new(BASE_SHARED_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaFlowNodeForTM2");  
  flowNode->CreateTestGroup("MyArrOfEnumMethod");
  UTL_UTest *utest    = flowNode->GetTestGroupExecObj(); CHECK(utest);
  UUT_Block *newBlock = utest->GetBlock(0);              CHECK(newBlock);
  ev_RunTime.RegisterFlowNode(flowNode);

  int startRow = UUT_Block::GetStaticNumRows() + 1;
  newBlock->AppendArrayOfElem(startRow, 1);
  newBlock->AppendArrayOfElem(startRow, 1);
  newBlock->SetArrayOfGroupTagName(0, 0, "tag1");
  newBlock->SetArrayOfGroupTagName(0, 0, "tag2");

  newBlock->ChangeArgExpr("TM_RESULT:TM_PASS", 0, 0);
  newBlock->ChangeArgExpr("TM_RESULT:TM_FAIL", 0, 1);

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);

  CHECK_EQUAL("TM_RESULT:TM_PASS", newBlock->GetArg(1, 0)->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("TM_RESULT:TM_FAIL", newBlock->GetArg(1, 1)->GetValue(NATURAL_FORMAT));

  execObject->Destruct();
}

/*
In order to do this I have to make the return value in the block capable of being an
ev_ArrayOfExpr -- I don't want to do that unless I have to .... so hold off until I
get an answer to my email about whether they need this.
TEST(ArrayOfRetVal)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("FillOutArrayOfRetVal", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);


  UTL_UTest *dummyTest = new(BASE_SHMINFO) UTL_UTest;
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  CHECK_EQUAL(2, execObject->GetNumParams());
  CHECK_EQUAL("numElem", execObject->GetParamName(1));
  CHECK_EQUAL("factor", execObject->GetParamName(2));

  // 10 elements, mutiplication factor 100
  CHECK(execObject->ChangeParamExpr("10", 1));
  CHECK(execObject->ChangeParamExpr("100", 2));
  execObject->Execute();

  // the return value is the array of
  Expr retValue;
  retValue.SetOutputExpr();
  retValue.Change("#");
  retValue.JamType(EXPR_INTEGER);
  execObject->JamReturnValue(&retValue);
  CHECK_EQUAL("10", retValue.GetValue(NATURAL_FORMAT));

  // check each entry in the returned array-of 1st arg
  for (int i = 0; i < 10; i++) {
    Expr *expr = execObject->GetParam(0, i);
    CHECK_EQUAL(i * 100, expr->GetIntValue());
  }

  execObject->Destruct();
}
*/


bool LoadMyUnso()
{
  const char *sourceFile = "./libMidTestSource.un.so";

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
    cout << "FAILED: access(sourceFile, F_OK)" << endl;
    dlstat = false;
  }

  if (dlstat) {
    sourceFile = "./libMidTestSource2.un.so";

    if (access(sourceFile, F_OK) == 0) {
      void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
      if (dlOpenPtr1 == NULL) {
        cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
             << dlerror() << endl;
        dlstat = false;
      }
    }
    else {
      cout << "FAILED: access(sourceFile, F_OK)" << endl;
      dlstat = false;
    }
  }
  
  return dlstat;
}


LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("AdapterBoard5Sites.uno", LoadMyUnso)
