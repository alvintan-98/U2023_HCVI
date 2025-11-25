//
// Copyright (C) LTX Corporation 2014
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprToSingleSite.cpp
// Created: Dec 18, 2014
// Description:
//


#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>

#include <iostream>

using namespace std;

TEST(ExprToSingleSite)
{
  Expr e;
  e.JamType(EXPR_REAL);

  // not multi-valued
  boolean flag = e.IsStatusFlagSet(MULTI_VALUED);
  CHECK(!flag);

  // still not multi-valued
  e.Change("1");
  cout << "After e.Change(\"1\") e is " << e.GetValue() << endl;
  flag = e.IsStatusFlagSet(MULTI_VALUED);
  CHECK(!flag);

  // still not multi-valued
  e.Jam(2);
  cout << "After e.Jam(2) e.GetValue(1) is " << e.GetValue(1) << endl;
  cout << "After e.Jam(2) e.GetValue(2) is " << e.GetValue(2) << endl;
  flag = e.IsStatusFlagSet(MULTI_VALUED);
  CHECK(!flag);

  // now it should become multi-valued
  e.Jam(3,1);
  cout << "After e.Jam(3,1) e.GetValue(1) is " << e.GetValue(1) << endl;
  cout << "After e.Jam(3,1) e.GetValue(2) is " << e.GetValue(2) << endl;
  flag = e.IsStatusFlagSet(MULTI_VALUED);
  CHECK(flag);

  e.Jam(4,2);
  cout << "After e.Jam(4,2) e.GetValue(1) is " << e.GetValue(1) << endl;
  cout << "After e.Jam(4,2) e.GetValue(2) is " << e.GetValue(2) << endl;
  flag = e.IsStatusFlagSet(MULTI_VALUED);
  CHECK(flag);


  // Should no longer be multi-valued from new code added to parse
  e.Change("2");
  cout << "After e.Change(\"2\") e.GetValue() e is " << e.GetValue() << endl;
  cout << "After e.Change(\"2\") e.GetValue(1) e is " << e.GetValue(1) << endl;
  cout << "After e.Change(\"2\") e.GetValue(2) e is " << e.GetValue(2) << endl;
  flag = e.IsStatusFlagSet(MULTI_VALUED); 
  CHECK(!flag);


}

TEST(MakeSureDependentsWork1)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);

  Expr *e1 = prog->CreateGlobalExpr(BASE_SHMINFO, "E1_2");
  Expr *e2 = prog->CreateGlobalExpr(BASE_SHMINFO, "E2_2");
  Expr *e3 = prog->CreateGlobalExpr(BASE_SHMINFO, "E3_2");

  e1->Change("Site(1,2)");

  e2->Change("Site(3,4)");

  e3->Change("evTP.E1_2 + evTP.E2_2");

  CHECK(e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(e3->IsStatusFlagSet(MULTI_VALUED));

  cout << endl << endl;
  cout << "E1 is " << e1->GetValue(1) << endl;
  cout << "E1 is " << e1->GetValue(2) << endl;

  cout << "E2 is " << e2->GetValue(1) << endl;
  cout << "E2 is " << e2->GetValue(2) << endl;

  cout << "E3 is " << e3->GetValue(1) << endl;
  cout << "E3 is " << e3->GetValue(2) << endl;

  cout << endl;

  // After these are Changed with these values they should become
  // single-valued and so should their dependents
  e1->Change("1");
  e2->Change("2");


  // All of these should no longer be multi-valued
  CHECK(!e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e3->IsStatusFlagSet(MULTI_VALUED));

  cout << "E1 is " << e1->GetValue(1) << endl;
  cout << "E1 is " << e1->GetValue(2) << endl;

  cout << "E2 is " << e2->GetValue(1) << endl;
  cout << "E2 is " << e2->GetValue(2) << endl;

  cout << "E3 is " << e3->GetValue(1) << endl;
  cout << "E3 is " << e3->GetValue(2) << endl;

  delete e1;
  delete e2;
  delete e3;

}

TEST(MakeSureDependentsWork2)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);

  Expr *e1 = prog->CreateGlobalExpr(BASE_SHMINFO, "E1_3");
  Expr *e2 = prog->CreateGlobalExpr(BASE_SHMINFO, "E2_3");
  Expr *e3 = prog->CreateGlobalExpr(BASE_SHMINFO, "E3_3");

  e1->Change("5");
  e2->Change("6");
  e3->Change("evTP.E1_3 + evTP.E2_3");

  // none are multivalued
  CHECK(!e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e3->IsStatusFlagSet(MULTI_VALUED));

  // jam a value into site 2 and e1 and e3 should become multivalued
  e1->Jam(10, 2);
  CHECK(e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(e3->IsStatusFlagSet(MULTI_VALUED));

  e1->Jam(1);
  e2->Jam(2);


  // All of these should no longer be multi-valued
  CHECK(!e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e3->IsStatusFlagSet(MULTI_VALUED));

  delete e1;
  delete e2;
  delete e3;
}


TEST(MakeSureDependentsWork3)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);

  Expr *e1 = prog->CreateGlobalExpr(BASE_SHMINFO, "E1_4");
  Expr *e2 = prog->CreateGlobalExpr(BASE_SHMINFO, "E2_4");
  Expr *e3 = prog->CreateGlobalExpr(BASE_SHMINFO, "E3_4");


  e1->Change("5");
  e2->Change("6");
  e3->Change("evTP.E1_4 + evTP.E2_4 + Site(1,2)");

  CHECK(!e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(e3->IsStatusFlagSet(MULTI_VALUED));

  e1->Jam(10, 2);
  CHECK(e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(e3->IsStatusFlagSet(MULTI_VALUED));


  e1->Jam(1);
  e2->Jam(2);


  // Now e3 should remain Multi-valued
  CHECK(!e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(e3->IsStatusFlagSet(MULTI_VALUED));

  cout << endl;
  cout << endl;
  cout << "E3 is " << e3->GetValue(1) << endl;
  cout << "E3 is " << e3->GetValue(2) << endl;

  delete e1;
  delete e2;
  delete e3;

}

TEST(CheckOutputExprDoesNotConvert)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);

  Expr *e1 = prog->CreateGlobalExpr(BASE_SHMINFO, "E1_5");
  Expr *e2 = prog->CreateGlobalExpr(BASE_SHMINFO, "E2_5");
  Expr *e3 = prog->CreateGlobalExpr(BASE_SHMINFO, "E3_5");

  e1->Change("5");
  e2->Change("6");

  e3->SetOutputExpr();
  e3->JamType(EXPR_REAL);
  e3->Change("evTP.E1_5 + evTP.E2_5 + #");
  e3->Jam(4,1);
  e3->Jam(5,2);
  cout << endl;
  cout << endl;
  cout << "E3 output expr is " << e3->GetValue(1) << endl;
  cout << "E3 output expr is " << e3->GetValue(2) << endl;

  CHECK(!e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(e3->IsStatusFlagSet(MULTI_VALUED));

  e1->Jam(10, 2);
  CHECK(e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));
  CHECK(e3->IsStatusFlagSet(MULTI_VALUED));


  e1->Jam(1);
  CHECK(e3->IsStatusFlagSet(MULTI_VALUED));

  e2->Jam(2);


  // All of these should no longer be multi-valued except e3
  CHECK(!e1->IsStatusFlagSet(MULTI_VALUED));
  CHECK(!e2->IsStatusFlagSet(MULTI_VALUED));

  CHECK(e3->IsStatusFlagSet(OUTPUT_EXPR));
  CHECK(e3->IsStatusFlagSet(MULTI_VALUED));

  cout << endl;
  cout << endl;
  cout << "E3 output expr is " << e3->GetValue(1) << endl;
  cout << "E3 output expr is " << e3->GetValue(2) << endl;

  delete e1;
  delete e2;
  delete e3;
}

LOAD_OBJECTS_RUN_ALL("AdapterBoard5Sites.uno")
