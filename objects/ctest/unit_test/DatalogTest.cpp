////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "TestProg.hxx"
#include "mtplib/evx_arch_name.hxx"
#include "stdlib.h"
#include "dlfcn.h"
#include "UTL_MidData.h"
#include "UtlDatalogMethod.h"

//-----------------------------------------------------------------------------
TEST(Datalog)
{
  EVO_FlowNode *ctest =
      static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("CTest_1", EV_CTEST));
  CHECK(ctest);

  // enable datalog
  EV_CURTP->SetDlogFilter(EV_FILTER_ON);
  UTLDatalogMethod::EnableDatalogMethod(0, true, false);

  freopen("dlog.txt", "w", stderr); // redirect datalog output to a file
  ctest->Execute();                 // execute test
  fclose(stderr);                   // close redirect

  // compare the datalog output
  CHECK(system("diff dlog.gold dlog.txt") == 0);
}


//-----------------------------------------------------------------------------
bool init()
{
  // load my .un.so
  const char *unso = "./libCTestLib.un.so";
  void *uptr = dlopen(unso, RTLD_NOW);
  if (!uptr) {
    std::cout << "FAILED: dlopen(" << unso << ", RTLD_NOW): " << dlerror() << std::endl;
    return false;
  }

  if (!UTL_MidData::InstallTableIntoSharedMemory()) {
    std::cout << "FAILED: UTL_MidData::InstallTableIntoSharedMemory()" << std::endl;
    return false;
  }

  return true;
}

//-----------------------------------------------------------------------------
bool setupDlog()
{
  // load UnisonDatalog
  char filename[512];
  sprintf(filename, "%s/unison/ltx/methods/%s/libLTXCDatalogMethods.un.so",
          getenv("CUSTOMER_DIR"), evx_arch_name());
  void *fptr = dlopen(filename, RTLD_NOW);
  if (!fptr) {
    std::cout << "FAILED: dlopen(" << filename << ", RTLD_NOW): " << dlerror() << std::endl;
    return false;
  }
  if (!UTL_MidData::InstallTableIntoSharedMemory()) {
    std::cout << "FAILED: UTL_MidData::InstallTableIntoSharedMemory()" << std::endl;
    return false;
  }

  // setup UnisonDatalog:ASCII datalog
  BaseSymbol *mid = TR_FindSymbol("UnisonDatalog", EV_MID_DATALOG_METHOD);
  if (!mid) {
    std::cout << "Cannot find 'UnisonDatalog'" << std::endl;
    return false;
  }
  EV_CURTP->GetUTLDlogImmediate()[0] = *(UTL_DatalogMethod *)mid;
  EV_CURTP->GetUTLDlogFormatNames()[0].strcpy("ASCII", BASE_SHMINFO);

  // sync datalog records setup above
  extern void utl_install_dlmid();
  utl_install_dlmid();

  return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("dlog.uno", init, setupDlog)
