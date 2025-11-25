////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "EVO_CTest.hxx"
#include "stdlib.h"
#include "dlfcn.h"
#include "UTL_MidData.h"

namespace {
  EVO_FlowNode *flownode     = 0;
  EVO_CTest    *ctest        = 0;
  EVO_FlowNode *enablePrint  = 0;
  EVO_FlowNode *disablePrint = 0;

  void printTimes()
  {
    printf("-----------------< Run Values >-------------------------------\n");
    printf("Row    Wait    Duration    Elapsed            Test\n");
    printf("--------------------------------------------------------------\n");

    for (int row = 0; row < 16; ++row) {
      printf("%2d", row);
      const char *wait = ctest->GetExecEntryWaitTime(row);
      printf("    %5s",             wait ? wait : "");
      printf("     %5s",            ctest->GetExecEntryDuration(row));
      printf("       %5s",          ctest->GetExecEntryElapsedTime(row));
      printf("      %-18s Ph %d\n", ctest->GetExecEntryName(row),
                                    ctest->GetExecEntryPhaseNum(row));
    }

    printf("--------------------------------------------------------------\n");
  }

  void printExpectedTimes(int row, const char *wait, const char *duration,
                          const char *elapsed, const char *test)
  {
    if (row == 0) {
      printf("-----------------< Expected Values >--------------------------\n");
      printf("Row    Wait    Duration    Elapsed            Test\n");
      printf("--------------------------------------------------------------\n");
    }

    printf("%2d    %5s     %5s       %5s      %s\n",
           row, (wait ? wait : ""), duration, elapsed, test);

    if (row == 15) // last row
      printf("--------------------------------------------------------------\n");
  }
}

//-----------------------------------------------------------------------------
TEST(AutoSort)
{
  // check for non-serial mode
  CHECK(!ctest->SerialEnabled() && ctest->SupportsConcurrentExec());

  ctest->SetMetricsMode(EVO_CTest::METRICS_ON); // turn on metrics to collect times
  flownode->Execute();                          // execute test
  ctest->AutomaticSort();                       // auto sort
  flownode->Execute();                          // execute again

  CHECK_EQUAL(16, ctest->GetNumExecEntries());

  // NOTE: Just print out time values because they can not be compared.
  // During some nightly builds, the auto sort result got changed
  // because some tests took long time maybe due to some network issues.

  printf("\n------< These tables are for information only >---------------\n");

  printTimes();
  printExpectedTimes( 0,       0,  "2mS",   "2mS", "UPTests1.Core1     Ph 1");
  printExpectedTimes( 1,       0,  "1mS",   "4mS", "CacheTests1.Mem1   Ph 1");
  printExpectedTimes( 2,       0,  "4mS",   "8mS", "Codecs1.Linearity  Ph 1");
  printExpectedTimes( 3,  "66mS",  "4mS",  "78mS", "UPTests1.Core1     Ph 3");
  printExpectedTimes( 4,       0,  "2mS",  "80mS", "UPTests1.Core2     Ph 1");
  printExpectedTimes( 5,  "68mS",  "3mS", "151mS", "CacheTests1.Mem1   Ph 3");
  printExpectedTimes( 6,       0,  "1mS", "153mS", "CacheTests1.Mem2   Ph 1");
  printExpectedTimes( 7,  "27mS",  "4mS", "184mS", "UPTests1.Core2     Ph 3");
  printExpectedTimes( 8,       0,  "1mS", "185mS", "UPTests1.Core3     Ph 1");
  printExpectedTimes( 9, "120mS",  "3mS", "307mS", "UPTests1.Core3     Ph 3");
  printExpectedTimes(10,       0,  "1mS", "309mS", "UPTests1.Core4     Ph 1");
  printExpectedTimes(11,  "44mS",  "2mS", "354mS", "CacheTests1.Mem2   Ph 3");
  printExpectedTimes(12,       0,  "2mS", "356mS", "CacheTests1.Mem3   Ph 1");
  printExpectedTimes(13,  "51mS", "13mS", "419mS", "Codecs1.Linearity  Ph 3");
  printExpectedTimes(14,  "28mS",  "4mS", "451mS", "UPTests1.Core4     Ph 3");
  printExpectedTimes(15,  "54mS",  "3mS", "507mS", "CacheTests1.Mem3   Ph 3");

  // test sorted execution sequence
  enablePrint->Execute();           // enable print out
  freopen("exec.txt", "w", stderr); // redirect execution output to a file
  flownode->Execute();              // execute again
  fclose(stderr);                   // close redirect
  disablePrint->Execute();          // disable print out

  //CHECK(system("diff exec.gold exec.txt") == 0);
}

//-----------------------------------------------------------------------------
TEST(Resync)
{
  // resync to get the serial sequence
  ctest->ResyncExecuteTable(false);

  // turn off metrics
  ctest->SetMetricsMode(EVO_CTest::METRICS_OFF);

  enablePrint->Execute();              // enable print out
  freopen("execser.txt", "w", stderr); // redirect execution output to a file
  flownode->Execute();                 // execute
  fclose(stderr);                      // close redirect
  disablePrint->Execute();             // disable print out

  // compare the output
  CHECK(system("diff execser.gold execser.txt") == 0);
}

//-----------------------------------------------------------------------------
TEST(ActiveSites)
{
  // This test starts with 4 sites and fails site 1 in the first test of the first
  // section and fails site 4 in the first test of the second section.
  // The expected behavior is that the second test in the first section will be executed
  // for sites 2,3 and 4, and the second test in the second section will be executed
  // for sites 1, 2 and 3. The second test in the second section then fails site 3.
  // It should be noted that the entry/exit objects of all the tests are always
  // executed with all the sites that were active at the start of the CTest. This is
  // the intentional design of the current model.
  EVO_FlowNode *fnode =
      static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("CTest_MultiSite", EV_CTEST));
  CHECK(fnode);

  freopen("msite.txt", "w", stderr); // redirect execution output to a file
  fnode->Execute();                  // execute
  fclose(stderr);                    // close redirect

  // compare the output -- each entry/exit object and execution function is printing
  // what sites are active
  CHECK(system("diff msite.gold msite.txt") == 0);

  // check ctest result - it should be the cumulated results across both sections,
  // at the end of which only site 2 passed in both sections, 1 failed in the first
  // section and 3 and 4 failed in the second section
  EVO_CTest *test = fnode->GetCTestGroupExecObj(); CHECK(test);
  CHECK_EQUAL("TM_FAIL,TM_PASS,TM_FAIL,TM_FAIL",
              test->GetResultPtr()->GetEnumValueOnly(ev_AllSites));
}

//-----------------------------------------------------------------------------
TEST(AllSiteFail)
{
  // In this test we fail all sites in the first test of the second section.
  // We verify that the entry/exit objects of the second test in the second section
  // are still executed, but the execution of the test does not take place. 
  EVO_FlowNode *fnode =
      static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("CTest_AllSiteFail", EV_CTEST));
  CHECK(fnode);

  freopen("msitefail.txt", "w", stderr); // redirect execution output to a file
  fnode->Execute();                      // execute
  fclose(stderr);                        // close redirect

  // compare the output -- each entry/exit object and execution function is printing
  // what sites are active
  CHECK(system("diff msitefail.gold msitefail.txt") == 0);

  // check ctest result - since all sites failed in second section, overall result
  // should also have all sites failed
  EVO_CTest *test = fnode->GetCTestGroupExecObj(); CHECK(test);
  CHECK_EQUAL("TM_FAIL,TM_FAIL,TM_FAIL,TM_FAIL",
              test->GetResultPtr()->GetEnumValueOnly(ev_AllSites));
}


//-----------------------------------------------------------------------------
bool init()
{
  // load my .un.so
  const char *unso = "./libExecLib.un.so";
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
bool findSymbols()
{
  const char *name = "CTest_DigitalDominate_NonSorted";
  flownode = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol(name, EV_CTEST));
  if (!flownode) {
    std::cout << "Cannot find '" << name << "'" << std::endl;
    return false;
  }

  ctest = flownode->GetCTestGroupExecObj();
  if (!ctest) {
    std::cout << "Cannot get CTest from flownode'" << std::endl;
    return false;
  }

  enablePrint  = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("EnablePrint", EV_UTEST));
  disablePrint = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("DisablePrint", EV_UTEST));
  if (!enablePrint || !disablePrint) {
    std::cout << "Cannot find 'EnablePrint' or 'DisablePrint'" << std::endl;
    return false;
  }

  return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("exec.uno", init, findSymbols)
