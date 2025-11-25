////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2015
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <dlfcn.h>
#include <unistd.h>
#include "unit_test/LtxSutMacros.h"
#include "UNO_Shmoo.h"
#include "UTL_MidData.h"
#include "RunTimeData.hxx"

extern EVR_NestLevel evR_nest_level;

// This is to test Expr multi site values are restored correctly after shmoo is done.
// It checks the voh is restored to "2, 2.1" after shmoo.
// The bug was that the 2nd site was not restored when there are two active sites enabled.

//-----------------------------------------------------------------------------
TEST(MultiSiteExprRestore)
{
  EVO_FlowNode *node = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("TestGroup1", EV_UTEST));
  CHECK(node);

  // to disable the formatter output
  UNO_Shmoo *shmoo = static_cast<UNO_Shmoo *>(TR_FindSymbol("ShmooExpr", EV_SHMOO)); CHECK(shmoo);
  shmoo->SetByCharTool(true);
  evR_nest_level = 2; // to have breakpoint set

  FILE *file = freopen("multisiteexpr.txt", "w", stderr); // redirect execution output to a file

  // executes ShmooExpr
  std::cerr << "Execution 1:" << std::endl;
  node->Execute();
  std::cerr << std::endl << "Execution 2:" << std::endl;
  node->Execute();

  fclose(stderr); // close redirection

  // compare with the gold file
  CHECK(system("diff multisiteexpr.gold multisiteexpr.txt") == 0);
}

//-----------------------------------------------------------------------------
bool loadMyUnso()
{
  // load my .un.so
  const char *unso = "./libDCTestLib.un.so";
  bool dlstat = true;
  if (access(unso, F_OK) == 0) {
    if (!dlopen(unso, RTLD_LAZY)) {
      cout << "FAILED: dlopen(" << unso << ", RTLD_LAZY): " << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << unso << ", F_OK)" << endl;
    dlstat = false;
  }

  if (dlstat)
    return UTL_MidData::InstallTableIntoSharedMemory();

  return dlstat;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("multisiteexpr.uno", loadMyUnso);
