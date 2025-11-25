//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprContext.cpp
// Created: Jan 29, 2013
// Description:
//


#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>
#include <UTL_ExprContextID.h>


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

  printf("Total elapsed time for %d runs of %s is %g Sec, %g Sec each \n", 
         numLoops, str, elapsedTime, elapsedTime/numLoops); 
  printf("Start time was %g Sec, Stop time was %g Sec\n", start_t, stop_t);

  return elapsedTime;
} 






TEST(ExprContextID)
{
  EVO_Spec *DianaSpec1 = (EVO_Spec *)TR_FindSymbol("DianaSpec1", EV_SPEC);
  CHECK(DianaSpec1);
  EVO_Spec *DianaSpec2 = (EVO_Spec *)TR_FindSymbol("DianaSpec2", EV_SPEC);
  CHECK(DianaSpec2);
  EVO_Mask *DianaSpec1Mask1 = (EVO_Mask*)TR_FindSymbol("DianaSpec1Mask1", EV_MASK);
  CHECK(DianaSpec1Mask1);
  DianaSpec1Mask1->Setup();
  EVO_Mask *DianaSpec1Mask2 = (EVO_Mask*)TR_FindSymbol("DianaSpec1Mask2", EV_MASK);
  CHECK(DianaSpec1Mask2);
  EVO_Mask *DianaSpec1Mask3 = (EVO_Mask*)TR_FindSymbol("DianaSpec1Mask3", EV_MASK);
  CHECK(DianaSpec1Mask3);
  EVO_Mask *DianaSpec2Mask1 = (EVO_Mask*)TR_FindSymbol("DianaSpec2Mask1", EV_MASK);
  CHECK(DianaSpec2Mask1);
  EVO_Mask *DianaSpec2Mask2 = (EVO_Mask*)TR_FindSymbol("DianaSpec2Mask2", EV_MASK);
  CHECK(DianaSpec2Mask2);  
  EVO_Mask *DianaSpec2Mask3 = (EVO_Mask*)TR_FindSymbol("DianaSpec2Mask3", EV_MASK);
  CHECK(DianaSpec2Mask3);

  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *expr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "Expr1");
  Expr *expr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "Expr2");
  Expr *expr3 = prog->CreateGlobalExpr(BASE_SHMINFO, "Expr3");
  Expr *expr4 = prog->CreateGlobalExpr(BASE_SHMINFO, "Expr4");
  Expr *expr5 = prog->CreateGlobalExpr(BASE_SHMINFO, "Expr5");

  // Category will be 0 by default, but need to setup the masks
  // Setup first mask in each spec
  DianaSpec1Mask1->Setup();
  DianaSpec2Mask1->Setup();

  // this only uses DianaSpec1
  expr1->Change("DianaSpec1P1 + DianaSpec1P2");

  // this only uses DianaSpec2
  expr2->Change("DianaSpec2P3 + DianaSpec2P2");

  // these two use DianaSpec1 and DianaSpec2
  expr3->Change("DianaSpec1P2 + DianaSpec2P2");
  expr4->Change("DianaSpec1P2 + DianaSpec2P2 + DianaSpec1P1");

  // this has DianaSpec1 and DianaSpec2 because it uses expr1 and expr2
  expr5->Change("evTP.Expr1 + evTP.Expr2");

  UTL_ExprContextID cid;

  cid.AddExpr(expr1);
  int id = cid.GetContextID();
  int id1 = id;
  cid.AddExpr(expr2);
  int id2 = cid.GetContextID();
  CHECK(id != id2);

  // now since these expr use the two specs already in the context, the id should be
  // the same
  cid.AddExpr(expr3);
  id = cid.GetContextID();
  CHECK_EQUAL(id2, id);

  cid.AddExpr(expr4);
  id = cid.GetContextID();
  CHECK_EQUAL(id2, id);

  id = cid.GetContextID();
  cid.AddExpr(expr5);
  CHECK_EQUAL(id2, id);

  // should still be the same id
  cid.RemoveExpr(expr2);
  id = cid.GetContextID();
  CHECK_EQUAL(id2, id);

  // remove everything but the first one
  cid.RemoveExpr(expr3);
  cid.RemoveExpr(expr4);
  cid.RemoveExpr(expr5);
  id = cid.GetContextID();
  // CHECK_EQUAL(id1, id);	// Commented out under ERT 152973 as per Diana

  // put everything back
  cid.AddExpr(expr2);
  cid.AddExpr(expr3);
  cid.AddExpr(expr4);
  cid.AddExpr(expr5);
  id = cid.GetContextID();
  CHECK_EQUAL(id2, id);


  // now switch categories and masks
  // the one we have now is Spec1, Cat0, Mask1, Spec2, Cat0, Mask1
  const int numIds = 17;
  int ids[numIds];
  ids[0] = id;

  // Spec1, Cat0, Mask2, Spec2, Cat0, Mask1
  DianaSpec1Mask2->Setup();
  ids[1] = cid.GetContextID();

  // Spec1, Cat0, Mask3, Spec2, Cat0, Mask1
  DianaSpec1Mask3->Setup();
  ids[2] = cid.GetContextID();

  //Spec1, Cat1, Mask3, Spec2, Cat0, Mask1
  DianaSpec1->SetActiveCategory(1);
  id = cid.GetContextID();
  ids[3] = cid.GetContextID();

  //Spec1, Cat1, Mask2, Spec2, Cat0, Mask1
  DianaSpec1Mask2->Setup();
  ids[4] = cid.GetContextID();

  //Spec1, Cat1, Mask1, Spec2, Cat0, Mask1
  DianaSpec1Mask1->Setup();
  ids[5] = cid.GetContextID();

  //Spec1, Cat2, Mask1, Spec2, Cat0, Mask1
  DianaSpec1->SetActiveCategory(2);
  ids[6] = cid.GetContextID();

  //Spec1, Cat2, Mask2, Spec2, Cat0, Mask1
  DianaSpec1Mask2->Setup();
  ids[7] = cid.GetContextID();

  //Spec1, Cat2, Mask3, Spec2, Cat0, Mask1
  DianaSpec1Mask3->Setup();
  ids[8] = cid.GetContextID();

  //Spec1, Cat2, Mask3, Spec2, Cat0, Mask2
  DianaSpec2Mask2->Setup();
  ids[9] = cid.GetContextID();

  //Spec1, Cat2, Mask3, Spec2, Cat0, Mask3
  DianaSpec2Mask3->Setup();
  ids[10] = cid.GetContextID();

  //Spec1, Cat2, Mask3, Spec2, Cat1, Mask3
  DianaSpec2->SetActiveCategory(1);
  ids[11] = cid.GetContextID();

  //Spec1, Cat2, Mask3, Spec2, Cat1, Mask2
  DianaSpec2Mask2->Setup();
  ids[12] = cid.GetContextID();

  //Spec1, Cat2, Mask3, Spec2, Cat1, Mask1
  DianaSpec2Mask1->Setup();
  ids[13] = cid.GetContextID();

  //Spec1, Cat2, Mask3, Spec2, Cat2, Mask1
  DianaSpec2->SetActiveCategory(2);
  ids[14] = cid.GetContextID();

  //Spec1, Cat2, Mask3, Spec2, Cat2, Mask2
  DianaSpec2Mask2->Setup();
  ids[15] = cid.GetContextID();

  //Spec1, Cat2, Mask3, Spec2, Cat2, Mask3
  DianaSpec2Mask3->Setup();
  ids[16] = cid.GetContextID();

  // context ids start at 0 and increment for there for each unique context
  // we used id 0 when only expr 1 was in the context, so these should start at 1
  // and increment from there
  for (int i = 0; i < numIds; i++)
    CHECK_EQUAL(i + 1, ids[i]);



  //
  // Performance testing
  // 
  EVO_Spec *DianaSpec3 = (EVO_Spec *)TR_FindSymbol("DianaSpec3", EV_SPEC);
  CHECK(DianaSpec3);
  EVO_Spec *DianaSpec4 = (EVO_Spec *)TR_FindSymbol("DianaSpec4", EV_SPEC);
  CHECK(DianaSpec4);
  EVO_Mask *DianaSpec3Mask1 = (EVO_Mask*)TR_FindSymbol("DianaSpec2Mask2", EV_MASK);
  CHECK(DianaSpec3Mask1);  
  EVO_Mask *DianaSpec4Mask1 = (EVO_Mask*)TR_FindSymbol("DianaSpec2Mask3", EV_MASK);
  CHECK(DianaSpec4Mask1);

  DianaSpec3->SetActiveCategory(1);
  DianaSpec4->SetActiveCategory(1);
  DianaSpec3Mask1->Setup();
  DianaSpec4Mask1->Setup();
  Expr *expr6 = prog->CreateGlobalExpr(BASE_SHMINFO, "Expr6");
  expr6->Change("DianaSpec3P1 + DianaSpec4P2");


  UTL_ExprContextID cid2;
  START_TIMER();
  cid2.AddExpr(expr1);
  cid2.AddExpr(expr2);
  cid2.AddExpr(expr3);
  cid2.AddExpr(expr4);
  cid2.AddExpr(expr5);

  STOP_TIMER();
  ELAPSE_TIME("ExprContextIDConstruction", 1);

  //int id3 = -1;
  int numLoops = 100;
  START_TIMER();
  for (int loop = 0; loop < numLoops; loop++)
    /*id3 =*/ cid2.GetContextID();
  STOP_TIMER();
  ELAPSE_TIME("ExprContextIDGetID, 2specs", numLoops);

  cid2.AddExpr(expr6);
  START_TIMER();
  for (int loop = 0; loop < numLoops; loop++)
    /*id3 =*/ cid2.GetContextID();
  STOP_TIMER();
  ELAPSE_TIME("ExprContextIDGetID, 4specs", numLoops);

}
#if 0
TBD - Diana will re-enable the test after fixing the issue.
TEST(DeleteExpr)
{
    Expr* expr1 = new (BASE_SHARED_SHMINFO) Expr("DianaSpec1P1");
    Expr* expr2 = new (BASE_SHARED_SHMINFO) Expr("DianaSpec2P2");
  UTL_ExprContextID *cid3 = new(BASE_SHARED_SHMINFO) UTL_ExprContextID;
  cid3->AddExpr(expr1);
  cid3->AddExpr(expr2);

  const char*specName = NULL;
  CHECK_EQUAL (strcmp( cid3->GetSpecName(0), "DianaSpec1"), 0);
  CHECK_EQUAL (strcmp( cid3->GetSpecName(1), "DianaSpec2"), 0);
  CHECK (cid3->GetSpecName(2) == NULL);

  delete expr1;

  CHECK_EQUAL (strcmp( cid3->GetSpecName(0), "DianaSpec2"), 0);
  CHECK (cid3->GetSpecName(1) == NULL);

  delete expr2;

  CHECK (cid3->GetSpecName(0) == NULL);
}
#endif

TEST(TestDependentTraversal)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *exprHasDependents = prog->CreateGlobalExpr(BASE_SHMINFO, "ExprHasDependents");
  Expr *exprUsedByHasDependents1 = prog->CreateGlobalExpr(BASE_SHMINFO, "ExprUsedByHasDependents1");
  Expr *exprUsedByHasDependents2 = prog->CreateGlobalExpr(BASE_SHMINFO, "ExprUsedByHasDependents2");


  // this only uses DianaSpec1
  exprUsedByHasDependents1->Change("DianaSpec1P1 + DianaSpec1P2");

  // this only uses DianaSpec2
  exprUsedByHasDependents2->Change("DianaSpec2P3 + DianaSpec2P2");

  // this has DianaSpec1 and DianaSpec2 because it uses exprUsedByHasDependents1 and
  // exprUsedByHasDependents2 
  exprHasDependents->Change("evTP.ExprUsedByHasDependents1 + evTP.ExprUsedByHasDependents2");

  UTL_ExprContextID *cid = new(BASE_SHARED_SHMINFO) UTL_ExprContextID;
  cid->AddExpr(exprHasDependents);
  int id1 = cid->GetContextID();

  // now change the second one to only use DianaSpec1
  exprUsedByHasDependents2->Change("DianaSpec1P2");
  int id2 = cid->GetContextID();
  // CHECK(id1 != id2);		// commented out as per Diana under ERT 152973

  UTL_ExprContextID *cid2 = new(BASE_SHARED_SHMINFO) UTL_ExprContextID;
  Expr *paramUsingOtherParams = prog->CreateGlobalExpr(BASE_SHMINFO, "ParamUsingOtherParams");
  paramUsingOtherParams->Change("DianaSpec2P4");
  cid2->AddExpr(paramUsingOtherParams);
  int id3 = cid2->GetContextID();
  CHECK(id3 != id1);
  CHECK(id3 != id2);

  EVO_Parameter *param = (EVO_Parameter *)TR_FindSymbol("DianaSpec2P4", EV_PARAM);
  CHECK(param != NULL);
  param->ChangeExpr(6, "DianaSpec1P1 + DianaSpec1P2");


  // IMPORTANT NOTE: I just changed DianaSpec2P4 to use parameters from Spec1 and
  // therefore the expression context ID should be different if it knows that it now
  // has a dependency on Spec 1 as well as Spec2. But there is a known hole in the
  // parameter dependencies.  
  //
  // If expression A uses parameter B and parameter B uses parameter C in one of
  // its columns, A knows nothing about that through its ancestors. That is
  // because the expression which represents B is always its select expression
  // which is what figures out which column is the current one in a given context,
  // i.e. A never directly uses any of the expressions in the columns for B.
  // The only way we could add the spec dependencies for the other parameters B
  // uses is to walk its columns and process all of those expressions. So long as
  // the parameters that B may reference are in the same spec as B we do not have
  // a hole. It is only if B references parameters in a differenct spec that we
  // could have a problem. We believe it is a corner case for parameters to
  // reference parameters in a different spec so we are not going to address
  // this until we have a use case that does this.  
  //
  // So for now the context ID will be the same.
  int id4 = cid2->GetContextID();
  CHECK(id4 == id3);
}



LOAD_OBJECTS_RUN_ALL("SpecForExprContext.uno")
