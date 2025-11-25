//
// Copyright (C) LTX Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: MidTestPromotion.cpp
// Created: Jan 13, 2009
// Description:
//  These tests check out value promotion. 
//  FloatPromotion tests promotion into FloatS2D and FloatM1D.
//  IntPromotion tests promotion into IntS1D and IntM2D
//  

#include <unit_test/LtxSutMacros.h>
#include <UTL_TMBaseExec.h>
#include <UTL_UTest.h>
#include <TestProg.hxx>

#include <Unison.h>

#include <dlfcn.h>
#include <unistd.h>
#include <iostream>

using namespace std;


TEST(InstallTable)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}


TEST(FloatPromotion)
{
  EVO_FlowNode *flowNode = new(BASE_SHARED_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DummyNode");
  flowNode->CreateTestGroup();
  UTL_UTest *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);

  // This function takes a FloatS2D and an IntS and returns the FloatS1D element at
  // the IntS index.
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetF2DElem", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  // First just try out the function without promotion
  CHECK(execObject->ChangeParamExpr("Array(Array(1.1,2.2,3.3,4.4,5.5), Array(10.1,20.2,30.3,40.4,50.5))", 0));
  CHECK(execObject->ChangeParamExpr("1", 1));
  execObject->Execute();

  Expr expr;
  expr.SetOutputExpr();
  expr.JamType(EXPR_ARRAY);
  expr.Change("#");
  execObject->JamReturnValue(&expr);
  CHECK_EQUAL("10.1 .. 50.5[5]", expr.GetValue(NATURAL_FORMAT));

  // Make sure I can enter different types
  CHECK(execObject->ChangeParamExpr("Array(Array(1.1V,2.2V,3.3V,4.4V,5.5V), Array(10.1V,20.2V,30.3V,40.4V,50.5V))", 0));
  CHECK(execObject->ChangeParamExpr("0", 1));
  execObject->Execute();
  execObject->JamReturnValue(&expr);
  CHECK_EQUAL("1.10V .. 5.50V[5]", expr.GetValue(NATURAL_FORMAT));

  // this was to see if BV propagates the units and you'll see from the output they don't
  FloatS f1 = 5.1;
  f1.SetUnits("V");
  FloatS f2 = f1 * 2;
  printf("f1 units = %s, f2 units = %s\n", (const char*)f1.GetUnits(), 
         (const char*)f2.GetUnits());


  // Now Test value promotion -- put in a single value and make sure it got promoted
  // to a 2d array
  CHECK(execObject->ChangeParamExpr("10A", 0));
  Expr *arrParam = execObject->GetParam(0);
  CHECK_EQUAL("10.0A[1][1]", arrParam->GetValue(NATURAL_FORMAT));

  execObject->Execute();
  execObject->JamReturnValue(&expr);
  CHECK_EQUAL("10.0A[1]", expr.GetValue(NATURAL_FORMAT));

  // Now put in a 1d array and make sure it gets promoted to the 2d array
  // notice I'm also making sure I can still change units
  CHECK(execObject->ChangeParamExpr("Array(4s, 5s)", 0));
  CHECK_EQUAL("4.00s .. 5.00s[1][2]", arrParam->GetValue(NATURAL_FORMAT));
  execObject->Execute();
  execObject->JamReturnValue(&expr);
  CHECK_EQUAL("4.00s .. 5.00s[2]", expr.GetValue(NATURAL_FORMAT));

  execObject->Destruct();

  /////////////////////////////////////////////////////////////////////////////
  // Multi-site

  // This function takes and FloatM1D and returns the FloatM element at given IntS index
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetFM1DElem", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  // As before, first just try out the function without promotion
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *perSiteV1 = prog->CreateGlobalExpr(BASE_SHMINFO, "PerSiteV1");
  perSiteV1->Change("Site(1.1s,2.2s,3.3s,4.4s,5.5s)");
  Expr *perSiteV2 = prog->CreateGlobalExpr(BASE_SHMINFO, "PerSiteV2");
  perSiteV2->Change("Site(6.6s,7.7s,8.8s,9.9s,10.10s)");

  CHECK(execObject->ChangeParamExpr("Array(evTP.PerSiteV1, evTP.PerSiteV2)", 0));
  CHECK(execObject->ChangeParamExpr("1", 1));
  execObject->Execute();

  Expr expr2;
  expr2.SetOutputExpr();
  expr2.JamType(EXPR_ANY_REAL);
  expr2.Change("#");
  execObject->JamReturnValue(&expr2);
  CHECK_EQUAL("6.6s,7.7s,8.8s,9.9s,10.1s", expr2.DisplayCell(ev_ShowMultiValue));

  // now change to one multi-value which should get promoted
  CHECK(execObject->ChangeParamExpr("evTP.PerSiteV1", 0));
  CHECK(execObject->ChangeParamExpr("0", 1));
  arrParam = execObject->GetParam(0);
  CHECK_EQUAL("1.10s[1],2.20s[1],3.30s[1],4.40s[1],5.50s[1]", arrParam->DisplayCell(ev_ShowMultiValue));

  execObject->Execute();
  execObject->JamReturnValue(&expr2);
  CHECK_EQUAL("1.1s,2.2s,3.3s,4.4s,5.5s", expr2.DisplayCell(ev_ShowMultiValue));

  execObject->Destruct(); // to fix valgrind issue
}


TEST(IntPromotion)
{
  // This function takes and IntS1D and returns the IntS element at given IntS index
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetI1DElem", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  // First try out the function without promotion
  CHECK(execObject->ChangeParamExpr("IntArray(42,43)", 0));
  CHECK(execObject->ChangeParamExpr("0", 1));
  execObject->Execute();

  Expr expr;
  expr.SetOutputExpr();
  expr.JamType(EXPR_INTEGER);
  expr.Change("#");
  execObject->JamReturnValue(&expr);
  CHECK_EQUAL("42",expr.GetValue(NATURAL_FORMAT));

  // Now test value promotion
  CHECK(execObject->ChangeParamExpr("44", 0));
  Expr *param = execObject->GetParam(0);

  // make sure the value was promoted
  CHECK_EQUAL("44[1]", param->GetValue(NATURAL_FORMAT));

  execObject->Execute();
  execObject->JamReturnValue(&expr);
  CHECK_EQUAL("44",expr.GetValue(NATURAL_FORMAT));

  execObject->Destruct();

  // This function takes and IntM2D and returns the IntM1D element at given IntS index
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetIM2DSite", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  // As before, first just try out the function without promotion
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *perSiteV1 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntPerSiteV1");
  perSiteV1->Change("Site(1,2,3,4,5)");
  Expr *perSiteV2 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntPerSiteV2");
  perSiteV2->Change("Site(6,7,8,9,10)");
  Expr *mIntArr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "MultiIntArr1");
  mIntArr1->Change("IntArray(evTP.IntPerSiteV1, evTP.IntPerSiteV2)");

  Expr *perSiteV3 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntPerSiteV3");
  perSiteV3->Change("Site(10,20,30,40,50)");
  Expr *perSiteV4 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntPerSiteV4");
  perSiteV4->Change("Site(60,70,80,90,100)");
  Expr *mIntArr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "MultiIntArr2");
  mIntArr2->Change("IntArray(evTP.IntPerSiteV3, evTP.IntPerSiteV4)");

  CHECK(execObject->ChangeParamExpr("Array(evTP.MultiIntArr1, evTP.MultiIntArr2)", 0));
  CHECK(execObject->ChangeParamExpr("3", 1));
  Expr *arrParam = execObject->GetParam(0);
  printf("myparam = %s\n", arrParam->DisplayCell(ev_ShowMultiValue));

  execObject->Execute();

  Expr expr2;
  expr2.SetOutputExpr();
  expr2.JamType("INTEGER[INTEGER][INTEGER]");
  expr2.Change("#");
  execObject->JamReturnValue(&expr2);
  printf("myvals = %s\n", expr2.DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("3 .. 80[2][2]", expr2.DisplayCell(ev_ShowMultiValue));

  execObject->Destruct(); // to fix valgrind issue
}



bool LoadMyUnso()
{
  const char *sourceFile = "./libMidTestSource2.un.so";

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

  return dlstat;
}

// updated this so the object table gets setup
//SIMPLE_RUN_ALL_WITH_SETUP(LoadMyUtso)
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("AdapterBoard5Sites.uno", LoadMyUnso)
