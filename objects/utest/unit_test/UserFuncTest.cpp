//
// Copyright (C) LTX Corporation 2011
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UserFuncTest.cpp
// Created: Feb 07, 2011
// Description:
//   This unit test was written to verify changes that were put in when it was
//   discovered in SPR133184 that user functions called in the Enable expression were 
//   getting called multiple times per execution.  At the same time I looked at
//   calling them in a block argument expression and there was one extra call for
//   thos too.  Fixed all that and added this to make sure we don't do something in
//   the future to regress this.
//

#include <unit_test/LtxSutMacros.h>
#include <UTL_UTest.h>
#include "symtab.hxx"
#include "UTL_MidData.h"
#include "UnisonGlobals.h"
#include "Chrptr1dArray.hxx"
#include "ShmBaseMid.hxx"
#include <RunTimeData.hxx>

#include <dlfcn.h>
#include <unistd.h>
#include <iostream>

using namespace std;

TEST(InstallTable)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());

  // Make an active flownode to keep block execute happy... it needs an active
  // flownode to get its breakpoints now.
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "MyActiveFlowNode");  
  ev_RunTime.RegisterFlowNode(flowNode);

  // tell Expr that this is an exec process or else it won't call the user functions
  Expr::SetProcessType(EXPR_PROC_EXEC);

}


TEST(SPR133184TooManyUserFuncExecutions)
{
  EVO_FlowNode *flowNode = (EVO_FlowNode *)TR_FindDisplaySymbol("MyActiveFlowNode", EV_UTEST);
  flowNode->CreateTestGroup("DianaFuncM");
  UTL_UTest *utest    = flowNode->GetTestGroupExecObj(); CHECK(utest);
  UUT_Block *newBlock = utest->GetBlock(0);              CHECK(newBlock);

  // put a user function in the enabled expression and in the first argument
  newBlock->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE, 
                                 "DianaBoolFunc(Site(TRUE,TRUE,TRUE,TRUE,TRUE))");
  newBlock->ChangeArgExpr("DianaIntFunc(Site(10,20,30,40,50))", 0);
  utest->Execute();

  // My Bool and Int functions keep track of how many times they were called.
  // Each should be called only once per site for a given execution,
  // but note that in an actual session, when run via the flow node (which I tried to 
  // do but couldn't get to work in a unit test), on the first execution, ParamCheck
  // will be called, and that looks at the enable expr.  

  // This is number of calls into the bool func used by the enable expr
  Expr *outArg = newBlock->GetArg(1);
  CHECK_EQUAL("5", outArg->DisplayCell(ev_ShowMultiValue));

  // this is number of calls into the int func
  Expr *value =
    newBlock->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::VALUE);
  CHECK_EQUAL("1,2,3,4,5", value->DisplayCell(ev_ShowMultiValue));

  // Execute again
  utest->Execute();
  CHECK_EQUAL("10", outArg->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("6,7,8,9,10", value->DisplayCell(ev_ShowMultiValue));

  // Once more for good measure
  utest->Execute();
  CHECK_EQUAL("15", outArg->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("11,12,13,14,15", value->DisplayCell(ev_ShowMultiValue));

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

bool LoadMyUnso()
{
  const char* sourceFile = "./libUserFuncSource.un.so";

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


LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("AdapterBoard5Sites.uno", MyPreSetup, LoadMyUnso)

