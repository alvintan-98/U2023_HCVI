#include <unit_test/LtxSutMacros.h>
#include <UTL_UTest.h>
#include <UTL_MidData.h>
#include <TestProg.hxx>

//for dlopen
#include <dlfcn.h>
#include <unistd.h>

// If I want to use make the quantify calls below to start and stop the recording
// I need this include file.  I hard coded it like this because I wasn't sure how to
// use the make system to build a quantified test or if it would add the correct path
// for me.  Also, to use the calls below use the quantify option -record-data=no 
//#include </opt/pure/releases/quantify.i386_linux2.7.0.0.0-014/quantify.h>

/*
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
  printf("Total clock cycles for %d runs of %s is %d, %d each (clocks/sec = %d\n", 
         numLoops, str, stop_t - start_t, (stop_t - start_t)/numLoops, CLOCKS_PER_SEC); 
  printf("Total clock time for %d runs of %s is %lf Sec, %lf Sec each \n", 
         numLoops, str, elapsedTime, elapsedTime/numLoops); 
  return elapsedTime;
} 
*/

static double start_t, stop_t;

double getTime()
{
  struct timeval value;
  double ret = 0.0;
  if (gettimeofday(&value, NULL) == 0)
      ret = ((double)value.tv_sec + ((double)value.tv_usec * 1e-6));
  return ret;
}


static void START_TIMER() { 
  start_t = getTime();  
} 

static void STOP_TIMER() { 
  stop_t = getTime();
} 

static double ELAPSE_TIME(const char *str, int numLoops) { 
  double elapsedTime;
  elapsedTime = stop_t - start_t;

  printf("Total elapsed time for %d runs of %s is %lf Sec, %lf Sec each \n", 
         numLoops, str, elapsedTime, elapsedTime/numLoops); 
  printf("Start time was %lf Sec, Stop time was %lf Sec\n", start_t, stop_t);

  return elapsedTime;
} 


/*
TEST(InstallTable) 
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}
*/


Expr *SPR149366_expr9 = NULL;
TEST(PreSetupForSPR149366)
{
  // make a named expr that refers to the MultiSite array loaded in from the uno file
  // at this point it will be single valued because the default load board had no sites
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *expr0 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr0");
  expr0->Change("DianaTestFor149366.Block0.inArray");

  // PAR - after the loadboard refactor, I can no longer create the artificial condition
  // that this test was using.
  //printf("\nSPR149366_expr0 = %s\n\n", expr0->DisplayCell(ev_ShowMultiValue));
  //  CHECK_EQUAL("1.00[1]", expr0->DisplayCell(ev_ShowMultiValue));

  // make 9 more expr each dependent on the last
  Expr *expr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr1");
  expr1->Change("evTP.SPR149366_expr0");

  Expr *expr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr2");
  expr2->Change("evTP.SPR149366_expr1");

  Expr *expr3 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr3");
  expr3->Change("evTP.SPR149366_expr2");

  Expr *expr4 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr4");
  expr4->Change("evTP.SPR149366_expr3");

  Expr *expr5 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr5");
  expr5->Change("evTP.SPR149366_expr4");

  Expr *expr6 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr6");
  expr6->Change("evTP.SPR149366_expr5");

  Expr *expr7 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr7");
  expr7->Change("evTP.SPR149366_expr6");

  Expr *expr8 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr8");
  expr8->Change("evTP.SPR149366_expr7");

  // This one is global above so test below can check it after the MultiSite
  // conversion and propagation should have taken place
  SPR149366_expr9 = prog->CreateGlobalExpr(BASE_SHMINFO, "SPR149366_expr9");
  SPR149366_expr9->Change("evTP.SPR149366_expr8");

  //printf("\nSPR149366_expr9 = %s\n\n", SPR149366_expr9->DisplayCell(ev_ShowMultiValue));
  //  CHECK_EQUAL("1.00[1]", SPR149366_expr9->DisplayCell(ev_ShowMultiValue));


}


TEST(ChangeAdapterBoard)
{
  // The first AdapterBoard in AdapterBoard128Sites.uno is empty.  I did this for
  // SPR149366 so I could emulate the conditions of the idd test program.  With no
  // sites at load time, the multi-site expressions will not convert themselves to
  // multi-site. Then change the load board here, which will bump the generation
  // counter and then they will parse and convert when their value is asked for next.
  BaseSymbol *lb = TR_FindSymbol("Site128",EV_LOADBOARD);
  EV_CURTP->SetActiveLBNoExec(lb, false);
}


TEST(ExprMultiSitePerf)  // for changes made in SPR145561
{
  const int numSites = 128;
  int *siteArray = new int[numSites];
  for (int site = 0; site < numSites; site++)
    siteArray[site] = site + 1;  // values are 1,...,128

  EV_String siteExpr("Site(");
  for (int site = 1; site < numSites; site++)
    siteExpr.concatSprintf("%d,", siteArray[site-1]);
  siteExpr.concatSprintf("%d)", siteArray[numSites-1]);

  // Make named expr with the 128 site values
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *expr0 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr0");
  expr0->Change(siteExpr.getString());

  // now make 10 more expr each dependent on the last
  Expr *expr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr1");
  expr1->Change("evTP.expr0");
  Expr *expr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr2");
  expr2->Change("evTP.expr1");
  Expr *expr3 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr3");
  expr3->Change("evTP.expr2");
  Expr *expr4 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr4");
  expr4->Change("evTP.expr3");
  Expr *expr5 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr5");
  expr5->Change("evTP.expr4");
  Expr *expr6 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr6");
  expr6->Change("evTP.expr5");
  Expr *expr7 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr7");
  expr7->Change("evTP.expr6");
  Expr *expr8 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr8");
  expr8->Change("evTP.expr7");
  Expr *expr9 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr9");
  expr9->Change("evTP.expr8");
  Expr *expr10 = prog->CreateGlobalExpr(BASE_SHMINFO, "expr10");
  expr10->Change("evTP.expr9");

  //printf("\nsiteExpr = %s\n", expr10->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128", 
              expr10->DisplayCell(ev_ShowMultiValue));

  // now change expr 0 and make sure it propagates
  for (int site = 0; site < numSites; site++)
    siteArray[site] = siteArray[site] * 2;  // these values are 2,...,256
  EV_String siteExpr2("Site(");
  for (int site = 1; site < numSites; site++)
    siteExpr2.concatSprintf("%d,", siteArray[site-1]);
  siteExpr2.concatSprintf("%d)", siteArray[numSites-1]);

  for (int site = 0; site < numSites; site++)
    siteArray[site] = siteArray[site] * 3; 
  EV_String siteExpr3("Site(");
  for (int site = 1; site < numSites; site++)
    siteExpr3.concatSprintf("%d,", siteArray[site-1]);
  siteExpr3.concatSprintf("%d)", siteArray[numSites-1]);

  /*
  quantify_start_recording_data();
  expr0->Change(siteExpr2.getString());
  quantify_stop_recording_data();
  */

  Expr::SetProcessType(EXPR_PROC_EXEC);

  START_TIMER();
  expr0->Change(siteExpr2.getString());
  expr0->Change(siteExpr3.getString());
  STOP_TIMER();
  ELAPSE_TIME("Expr 10 dependents", 2);

  //printf("\nsiteExpr = %s\n", expr10->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("6,12,18,24,30,36,42,48,54,60,66,72,78,84,90,96,102,108,114,120,126,132,138,144,150,156,162,168,174,180,186,192,198,204,210,216,222,228,234,240,246,252,258,264,270,276,282,288,294,300,306,312,318,324,330,336,342,348,354,360,366,372,378,384,390,396,402,408,414,420,426,432,438,444,450,456,462,468,474,480,486,492,498,504,510,516,522,528,534,540,546,552,558,564,570,576,582,588,594,600,606,612,618,624,630,636,642,648,654,660,666,672,678,684,690,696,702,708,714,720,726,732,738,744,750,756,762,768",
              expr10->DisplayCell(ev_ShowMultiValue));
  delete []siteArray;
}



TEST(CircularDependencySPR149366)
{
  // SPR149366 reported an expr circular dependency.  I wrote this test first to make
  // sure I could duplicate the problem.  It turned out that my initial analysis of
  // the issue was way over-simplified so this was indeed a good exercise. 
  //
  // The circular dependency in SPR149366 happened under this scenario:
  // 1. Load program: loads all blocks and all block expressions are loaded and do
  //    not need parse. At this point, the AdapterBoard has only 1 site, so when 
  //    MAX195_Shutdown_VIS16.ActiveIdd.SimulatedPerPinMeasurements is parsed,
  //    ConvertToMultiValued does not do anything.
  // 2. OnLoad Flow runs: this changes the Adapterboard which increments the expr
  //    generation counter. This will make all expr NeedsParse.
  // 3. The flow is walked and param check run on all enabled blocks.
  // 4. But MAX195_Shutdown_VIS16.ActiveIdd is not enabled so its ParamCheck is not
  //    run and therefore its expr are not evaluated and remain in a NeedsParse
  //    state.
  // 5. After program is loaded, open this test.  It does a GetValue on this block's
  //    expressions. In evaluate of SimulatedPerPinMeasurements, it sees it
  //    NeedsParse and calls Parse. At the end of Parse, it calls ConvertToMultiValued
  //    and if not EXPR_PROC_EXEC, ConvertToMultiValued calls UpdateDependents and
  //    that first checks NeedsEval and calls evaluate on itself if it is needed.
  // 6. That call to evaluate now detects circularity.
  // 
  // Once I had the above figured out I was duplicating the problem.  Then after I
  // put in my fixes this test no longer issued the error.

  // We need to be in UI mode because in EXEC mode ConvertToMultiValued 
  // does not call UpdateDependents.  
  Expr::SetProcessType(EXPR_PROC_UI);

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestFor149366");
  CHECK(utest);

  UUT_Block *block = utest->GetBlock(0);
  CHECK(block);

  /*const char *exprVal =*/ block->GetArgExprStr(0,ev_ShowMultiValue);
  //cout << "Block0 got multivalue = " << exprVal << endl;
  CHECK_EQUAL("1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1]",
              block->GetArgExprStr(0,ev_ShowMultiValue));

  block = utest->GetBlock(1);
  CHECK(block);

  /*exprVal =*/ block->GetArgExprStr(0,ev_ShowMultiValue);
  //cout << "Block1 got multivalue = " << exprVal << endl;
  CHECK_EQUAL("1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1]",
              block->GetArgExprStr(0,ev_ShowMultiValue));

  // Make sure the MultiSite conversion got properly propagated
  // This expr was created in the first test above
  //printf("\nSPR149366_expr9 = %s\n\n", SPR149366_expr9->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1],9.00[1],0.00[1],1.00[1],2.00[1],3.00[1],4.00[1],5.00[1],6.00[1],7.00[1],8.00[1]",
              SPR149366_expr9->DisplayCell(ev_ShowMultiValue));

}




bool LoadMyUnso()
{
  extern int ev_i_am_object_mgr;
  ev_i_am_object_mgr = 1;

  const char *unso = "./libExprSource.un.so";
  bool dlstat = true;

  if (access(unso, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(unso, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << unso << ", RTLD_NOW): "
           << dlerror() << endl;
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


LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("AdapterBoard128Sites.uno", LoadMyUnso)
