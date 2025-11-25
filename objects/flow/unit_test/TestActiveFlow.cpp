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
#include <unistd.h>

// set this to 1 so that MyOtherFlow will be set as the active flow in ChooseFromFlowList
int whichFlow;
TEST(SPR149843)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("MyOtherFlowOnLoadTest");
  UUT_Block *block = utest->GetBlock(0);
  const char *result = block->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("??", result);

  whichFlow = 1;
  extern void doExecuteProgramLoad();
  doExecuteProgramLoad();

  // if this result is set now, then the onload flow was run
  result = block->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", result);

}


bool LoadMyUnso()
{  
  // create a symlink to environment variable, $CUSTOMER_DIR
  char linkpath[512];
  char dirlink[]= "./CUSTOMER_DIR_link";
 
  unlink(dirlink); 
  snprintf(linkpath, 512, "%s", getenv("CUSTOMER_DIR"));
  symlink(linkpath, dirlink);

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
