////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen 
// Module:      UTestPerf.cpp
// Created:     Thursday 28, 2009
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/28/09       Initial implementation, dnguyen_UTL_125649
//
////////////////////////////////////////////////////////////////////////////////


#include <unit_test/LtxSutMacros.h>
#include <UTL_FunctionCall.h>
#include <UTL_UTest.h>
#include <RunTimeData.hxx>

#include <dlfcn.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

using namespace std;

static clock_t start_t, stop_t;

static void START_TIMER() { 
  start_t = clock();  
} 

static void STOP_TIMER() { 
  stop_t = clock();
} 

static double ELAPSE_TIME(const char *str, int numLoops) { 
  double elapsedTime;
  elapsedTime = (double)(stop_t - start_t) / (double)CLOCKS_PER_SEC;
  // 32_to_64_porting 
  printf("Total clock cycles for %d runs of %s is %ld, %ld each \n", 
         numLoops, str, (stop_t - start_t), (stop_t - start_t)/numLoops); 
  printf("Total clock time for %d runs of %s is %lf Sec, %lf Sec each \n", 
         numLoops, str, elapsedTime, elapsedTime/numLoops); 
  return elapsedTime;
} 
  

TEST(MyPowerFunc)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());

  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("MyPowerFuncCall");

  funcCall->PutFuncDescriptor("MyPowerFunc");

  int numParams = funcCall->GetNumParams();
  // There should be 2 args
  CHECK_EQUAL(2, numParams);
  CHECK_EQUAL("arg1", funcCall->GetParamName(0));
  CHECK_EQUAL("arg2", funcCall->GetParamName(1));

  // Set arg1 to 2
  CHECK(funcCall->ChangeParamExpr("2", 0));
  const Expr* arg1 = funcCall->GetParam(0);
  CHECK_EQUAL("2", arg1->GetValue(NATURAL_FORMAT));

  UTL_TMBaseExec::SetForceTranslation(false);

  // Execute the very first time
  funcCall->Execute();

  const Expr* retVal = funcCall->GetReturnValueExpr();
  CHECK_EQUAL(2, retVal->GetIntValue());   // 2^1

  const Expr* arg2 = funcCall->GetParam(1);
  CHECK_EQUAL("2", arg2->GetValue(NATURAL_FORMAT));
  funcCall->Execute();
  CHECK_EQUAL(4, retVal->GetIntValue());  // 2^2
  const int numLoops = 1000;
  printf("Performance Test start\n");
  printf("Looping MyPowerFunc %d times with different power", numLoops);
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
      if (i % 100 == 0)	printf(".");
  }
  printf("\n");
  STOP_TIMER();
  ELAPSE_TIME("MyPowerFunc", numLoops);
  
  CHECK(funcCall->ChangeParamExpr("100", 1));
  printf("Looping MyPowerFunc %d times with same power", numLoops);
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
      if (i % 100 == 0) printf(".");
  }

  printf("\n");
  STOP_TIMER();
  ELAPSE_TIME("MyPowerFunc", numLoops);

  funcCall->Destruct();
}



// this FunctionCall object is used as an arg in the method execution tested below
TEST(ComplexFunc)
{
  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("ComplexFuncCall");

  funcCall->PutFuncDescriptor("ComplexFunc");

  int numParams = funcCall->GetNumParams();
  CHECK_EQUAL(6, numParams);
  CHECK_EQUAL("int1", funcCall->GetParamName(0));
  CHECK_EQUAL("int2", funcCall->GetParamName(1));
  CHECK_EQUAL("iarr", funcCall->GetParamName(2));
  CHECK_EQUAL("f1", funcCall->GetParamName(3));
  CHECK_EQUAL("f2", funcCall->GetParamName(4));
  CHECK_EQUAL("iarr2", funcCall->GetParamName(5));
  
  CHECK(funcCall->ChangeParamExpr("2", 0));
  CHECK(funcCall->ChangeParamExpr("3", 1));
  CHECK(funcCall->ChangeParamExpr("IntArray(1,2,3,4,5)",2));
  CHECK(funcCall->ChangeParamExpr("2.0", 3));
  CHECK(funcCall->ChangeParamExpr("3.0", 4));
  CHECK(funcCall->ChangeParamExpr("IntArray(1,2,3,4,5)",5));


  funcCall->Execute();
  const Expr* retVal = funcCall->GetReturnValueExpr();
  CHECK_EQUAL(5625, retVal->GetIntValue());  

  CHECK_EQUAL(0, UTL_TMBaseExec::GetForceTranslation());

  UTL_TMBaseExec::SetForceTranslation(true);
  const int numLoops = 40000;
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  //double saveElapsedTime = ELAPSE_TIME("ComplexFunc with ForceTranslation", numLoops);
  UTL_TMBaseExec::SetForceTranslation(false);
  CHECK_EQUAL(0, UTL_TMBaseExec::GetForceTranslation());

  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  //double elapsed = ELAPSE_TIME("ComplexFunc with No ForceTranslation", numLoops);
  
  // diana - this continues to fail intermittently so I will have to take this out
  // until I can think of a way to test this in some repeatable way.
  //CHECK(saveElapsedTime > elapsed);


  // This version does nothing in the body of the function
  funcCall->PutFuncDescriptor("ComplexArgsDoNothing");
  CHECK(funcCall->ChangeParamExpr("2", 0));
  CHECK(funcCall->ChangeParamExpr("3", 1));
  CHECK(funcCall->ChangeParamExpr("SimpleIntArray(1000, 5)",2));
  CHECK(funcCall->ChangeParamExpr("2.0", 3));
  CHECK(funcCall->ChangeParamExpr("3.0", 4));
  CHECK(funcCall->ChangeParamExpr("SimpleArray(2000, 10.1)",5));

  printf("ArrayVal = %s\n", funcCall->GetParam(5)->GetValue(NATURAL_FORMAT));

  UTL_TMBaseExec::SetForceTranslation(true);
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  //saveElapsedTime = ELAPSE_TIME("ComplexArgsDoNothing with ForceTranslation", numLoops);
  UTL_TMBaseExec::SetForceTranslation(false);
  CHECK_EQUAL(0, UTL_TMBaseExec::GetForceTranslation());

  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  //elapsed = ELAPSE_TIME("ComplexArgsDoNothing with No ForceTranslation", numLoops);

  // diana - this continues to fail intermittently so I will have to take this out
  // until I can think of a way to test this in some repeatable way.
  //CHECK(saveElapsedTime > elapsed);

  funcCall->Destruct();
}


TEST(ComplexArgsDoNothingMethodTest)
{
  EVO_FlowNode *flowNode = new(BASE_SHARED_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaFlowNode");  
  flowNode->CreateTestGroup("ComplexArgsDoNothingMethod");
  UTL_UTest *utest  = flowNode->GetTestGroupExecObj(); CHECK(utest);
  UUT_Block *ublock = utest->GetBlock(0);              CHECK(ublock);
  ev_RunTime.RegisterFlowNode(flowNode);

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());

  ublock->ExecParamCheck(activeSites);
  ublock->ExecInitialize(activeSites);


  const int numLoops = 40000;
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
    ublock->Execute(activeSites);
  }

  STOP_TIMER();
  double elapsed = ELAPSE_TIME("ComplexArgsDoNothingMethod with No ForceTranslation", numLoops);



}


TEST(AddArrayOfIntMult)
{
  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("AddArrayOfIntMultCall");

  funcCall->PutFuncDescriptor("AddArrayOfIntMult");

  int numParams = funcCall->GetNumParams();
  CHECK_EQUAL(2, numParams);
  CHECK_EQUAL("arg1", funcCall->GetParamName(0));
  CHECK_EQUAL("myArrayOf", funcCall->GetParamName(1));
 
  int numRows = funcCall->GetNumCellRows();
  printf("Original NumRows = %d\n", numRows);
  int numCol = funcCall->GetNumCellCols(1);
  printf("Original numCols = %d\n", numCol);

  funcCall->AppendArrayOfElem(1, 2); 
  funcCall->AppendArrayOfElem(1, 2);
  funcCall->AppendArrayOfElem(1, 2);
  numRows = funcCall->GetNumCellRows();
  printf("Update NumRows = %d\n", numRows);
  numCol = funcCall->GetNumCellCols(1);
  printf("Update numCols = %d\n", numCol);

  CHECK_EQUAL(7, numRows);

  CHECK(funcCall->ChangeParamExpr("2", 0));    // arg1 is integer
  const Expr* arg1 = funcCall->GetParam(0);
  CHECK_EQUAL("2", arg1->GetValue(NATURAL_FORMAT));

  
  funcCall->SetCellValue(3, 2, "11");
  funcCall->SetCellValue(4, 2, "22");
  funcCall->SetCellValue(5, 2, "33");
  Expr *expr = funcCall->GetParam(1, 0);
  printf("Check first expr\n");
  CHECK(expr != NULL);
  CHECK_EQUAL("11", expr->GetValue(NATURAL_FORMAT));
  expr = funcCall->GetParam(1, 1);
  printf("Check 2nd expr\n");
  CHECK(expr != NULL);
  CHECK_EQUAL("22", expr->GetValue(NATURAL_FORMAT));

  expr = funcCall->GetParam(1, 2);
  printf("Check 3nd expr\n");
  CHECK(expr != NULL);
  CHECK_EQUAL("33", expr->GetValue(NATURAL_FORMAT));


  UTL_TMBaseExec::SetForceTranslation(true);
  const int numLoops = 40000;
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  double saveElapseTime = ELAPSE_TIME("AddArrayOfIntMult with ForceTranslation", numLoops);

  UTL_TMBaseExec::SetForceTranslation(false);
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  double elapsed = ELAPSE_TIME("AddArrayOfIntMult with NO ForceTranslation", numLoops);

  // diana - this continues to fail intermittently so I will have to take this out
  // until I can think of a way to test this in some repeatable way.
  //CHECK(saveElapseTime > elapsed);

  const Expr* retVal = funcCall->GetReturnValueExpr();
  CHECK_EQUAL(132, retVal->GetIntValue());  

  funcCall->Destruct();
}

TEST(AddSite1ArrayIntM1DMult)
{
  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("AddSite1ArrayIntM1DMultCall");

  funcCall->PutFuncDescriptor("AddSite1ArrayIntM1DMult");

  int numParams = funcCall->GetNumParams();
  CHECK_EQUAL(2, numParams);
  CHECK_EQUAL("arg1", funcCall->GetParamName(0));
  CHECK_EQUAL("imarr", funcCall->GetParamName(1));
 
  CHECK(funcCall->ChangeParamExpr("2", 0));    // arg1 is integer
  const Expr* arg1 = funcCall->GetParam(0);
  CHECK_EQUAL("2", arg1->GetValue(NATURAL_FORMAT));
  CHECK(funcCall->ChangeParamExpr("IntArray(5,10,15,20,25)",1));

  UTL_TMBaseExec::SetForceTranslation(true);
  const int numLoops = 10000;
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  double saveElapsedTime = ELAPSE_TIME("AddSite1ArrayIntM1DMult with ForceTranslation", numLoops);

  UTL_TMBaseExec::SetForceTranslation(false);
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  double elapsed = ELAPSE_TIME("AddSite1ArrayIntM1DMult with NO ForceTranslation", numLoops);

  // diana - this continues to fail intermittently so I will have to take this out
  // until I can think of a way to test this in some repeatable way.
  //CHECK(saveElapsedTime > elapsed);

  const Expr* retVal = funcCall->GetReturnValueExpr();
  CHECK_EQUAL(150, retVal->GetIntValue());  

  funcCall->Destruct();
}

TEST(GetSite1ArrayOfIntMElem)
{
  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("GetSite1ArrayOfIntMElemCall");

  funcCall->PutFuncDescriptor("GetSite1ArrayOfIntMElem");

  int numParams = funcCall->GetNumParams();
  CHECK_EQUAL(2, numParams);
  CHECK_EQUAL("myArrayOf", funcCall->GetParamName(0));
  CHECK_EQUAL("index", funcCall->GetParamName(1));
 
  int numRows = funcCall->GetNumCellRows();
  printf("Original NumRows = %d\n", numRows);
  int numCol = funcCall->GetNumCellCols(0);
  printf("Original numCols = %d\n", numCol);

  funcCall->AppendArrayOfElem(1, 1); 
  funcCall->AppendArrayOfElem(1, 1);
  funcCall->AppendArrayOfElem(1, 1);
  numRows = funcCall->GetNumCellRows();
  printf("Update NumRows = %d\n", numRows);
  numCol = funcCall->GetNumCellCols(0);
  printf("Update numCols = %d\n", numCol);

  CHECK_EQUAL(7, numRows);

  CHECK(funcCall->ChangeParamExpr("2", 1));    // arg1 is integer
  const Expr* arg1 = funcCall->GetParam(1);
  CHECK_EQUAL("2", arg1->GetValue(NATURAL_FORMAT));

  
  funcCall->SetCellValue(3, 2, "5");
  funcCall->SetCellValue(4, 2, "10");
  funcCall->SetCellValue(5, 2, "15");
  UTL_TMBaseExec::SetForceTranslation(true);
  const int numLoops = 10000;
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  double saveElapsedTime = ELAPSE_TIME("GetSite1ArrayOfIntMElem with ForceTranslation", numLoops);

  UTL_TMBaseExec::SetForceTranslation(false);
  START_TIMER();
  for (int i = 0; i < numLoops; i++)
  {
      funcCall->Execute();
  }

  STOP_TIMER();
  double elapsed  =ELAPSE_TIME("GetSite1ArrayOfIntMElem with NO ForceTranslation", numLoops); 
  // diana - this continues to fail intermittently so I will have to take this out
  // until I can think of a way to test this in some repeatable way.
  //CHECK(saveElapsedTime > elapsed);

  funcCall->Destruct();
}

bool MyPreSetup()
{
#if 0
  // Got this code from Sean who got it from Mark
  // This only loads one driver so the test starts up faster

  UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

  pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
  //      these are the only physical drivers we need
  //
  //		dmd_system must be loaded first
  //
  pDM->LoadDriver("dmd_system");
  if (pDM->GetDriver("dmd_system") == NULL) 
        fprintf(stdout, "\n    Driver dmd_system failed to load\n");
  pDM->LoadDriver("global_dmd_digital");
  if (pDM->GetDriver("global_dmd_digital") == NULL)
    fprintf(stdout, "\n    Driver global_dmd_digital failed to load\n");
  pDM->LoadDriver("dpin96_digital");
  if (pDM->GetDriver("dpin96_digital") == NULL)
    fprintf(stdout, "\n    Driver dpin96_digital failed to load\n");

  pDM->Initialize();
#endif

  return true;
}


//#include "expr/unit_test/getUNSOFile.h"

bool LoadMyUnso()
{
  const char *sourceFile =  "./libPerfTestSource.un.so";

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

// I don't need this adapter board, but Shirley thinks loading in a uno
//  will make the object access array get setup
// 4/22/08 -- see notes in 119854 about why this is being done as a post setup
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("AdapterBoard5Sites.uno", MyPreSetup,LoadMyUnso)


