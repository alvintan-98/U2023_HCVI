//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TestActiveFlow.cpp
// Created: Sep 04, 2013
// Description:
//

#include <unit_test/LtxSutMacros.h>

#include <UTL_MidData.h>
#include <UTL_UTest.h>

#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>


// set this to 0 so that MyFlow will be set as the active flow in ChooseFromFlowList
// PrintTestName will then change the active flow to MyOtherFlowOnLoadTest during
// the OnLoad flow of MyFlow 
int whichFlow;
TEST(SPR149843)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("MyFlowOnLoadTest");
  UUT_Block *block = utest->GetBlock(0);
  const char *result = block->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("??", result);

  UTL_UTest *utest2 = TR_FindTestGroupUTest("MyOtherFlowOnLoadTest");
  UUT_Block *block2 = utest2->GetBlock(0);
  const char *result2 = block2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("??", result2);

  whichFlow = 0;
  extern void doExecuteProgramLoad();
  doExecuteProgramLoad();

  // if both results are set now, then both onload flows were run
  result = block->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", result);

  result2 = block2->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", result2);


}


bool LoadMyUnso()
{
  // load system enums for TM_RESULT
  char filename[512];
  snprintf(filename, 512, "%s/unison/ltx/methods/%s/libLTXCSystemEnums.un.so",
          getenv("CUSTOMER_DIR"), evx_arch_name());
  void *fptr = dlopen(filename, RTLD_NOW);
  if (!fptr) {
    std::cout << "FAILED: dlopen(" << filename << ", RTLD_NOW): " << dlerror() << std::endl;
    return false;
  }

  // load my .un.so
  const char *unso = "./libTestActiveFlowSource.un.so";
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

  if (dlstat) {
    return UTL_MidData::InstallTableIntoSharedMemory();
  }

  return dlstat;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("TestActiveFlow.una", LoadMyUnso);
