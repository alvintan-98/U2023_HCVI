//
// Copyright (C) LTX Corporation 2012
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprInheritance.cpp
// Created: Oct 04, 2012
// Description:
//

#include <unit_test/LtxSutMacros.h>
#include <expr.hxx>


TEST(BasicStructure)
{
  // Both B and D inherit from A and C inherits from B
  Expr *exprA = new(BASE_SHMINFO) Expr;
  Expr *exprB = new(BASE_SHMINFO) Expr;
  Expr *exprC = new(BASE_SHMINFO) Expr;
  Expr *exprD = new(BASE_SHMINFO) Expr;

  exprB->Inherit(exprA);
  exprC->Inherit(exprB);
  exprD->Inherit(exprA);

  CHECK(!exprA->IsInherited());
  CHECK(exprB->IsInherited());
  CHECK(exprC->IsInherited());
  CHECK(exprD->IsInherited());

  CHECK_EQUAL(exprA, exprB->GetInheritsFrom());
  CHECK_EQUAL(exprA, exprD->GetInheritsFrom());
  CHECK_EQUAL(exprB, exprC->GetInheritsFrom());

  CHECK_EQUAL(2, exprA->NumInheritsFromMe());
  CHECK_EQUAL(exprB, exprA->GetInheritsFromMe(0));
  CHECK_EQUAL(exprD, exprA->GetInheritsFromMe(1));

  // delete B and make sure it tells A to remove from list and disinherits C
  delete exprB;
  CHECK_EQUAL(1, exprA->NumInheritsFromMe());
  CHECK_EQUAL(exprD, exprA->GetInheritsFromMe(0));
  CHECK(!exprC->IsInherited());

}


TEST(InheritedValues)
{
  // First make the expr and give them values
  Expr *exprA = new(BASE_SHMINFO) Expr;
  exprA->Change("5V");
  CHECK_EQUAL("5V", exprA->GetValue(NATURAL_FORMAT));
  CHECK(exprA->IsValueLocal());

  Expr *exprB = new(BASE_SHMINFO) Expr;
  exprB->Change("'foo'");
  CHECK_EQUAL("foo", exprB->GetValue(NATURAL_FORMAT));
  CHECK(exprB->IsValueLocal());

  Expr *exprC = new(BASE_SHMINFO) Expr;
  exprC->Change("Array(1,2,3)");
  CHECK_EQUAL("1.00 .. 3.00[3]", exprC->GetValue(NATURAL_FORMAT));
  CHECK(exprC->IsValueLocal());

  Expr *exprD = new(BASE_SHMINFO) Expr;
  exprD->Change("10%");
  CHECK_EQUAL("10%", exprD->GetValue(NATURAL_FORMAT));
  CHECK(exprD->IsValueLocal());


  // Now do the inheritance
  // Both B and D inherit from A and C inherits from B
  exprB->Inherit(exprA);
  CHECK_EQUAL("5V", exprB->GetValue(NATURAL_FORMAT));
  CHECK(!exprB->IsValueLocal());
  CHECK(exprB->IsStatusFlagSet(INHERITED));

  exprC->Inherit(exprB);
  CHECK_EQUAL("5V", exprC->GetValue(NATURAL_FORMAT));
  CHECK(!exprC->IsValueLocal());
  CHECK(exprC->IsStatusFlagSet(INHERITED));

  exprD->Inherit(exprA);
  CHECK_EQUAL("5V", exprD->GetValue(NATURAL_FORMAT));
  CHECK(!exprD->IsValueLocal());
  CHECK(exprD->IsStatusFlagSet(INHERITED));

  // now change B to override the inheritance, that should make it local again
  exprB->Change("'foo'");
  CHECK_EQUAL("foo", exprB->GetValue(NATURAL_FORMAT));
  CHECK(exprB->IsValueLocal());
  CHECK(exprB->IsStatusFlagSet(INHERITED)); // but still knows it is inherited

  // C should have B's new value but not be local
  CHECK_EQUAL("foo", exprC->GetValue(NATURAL_FORMAT));
  CHECK(!exprC->IsValueLocal());
  CHECK(exprC->IsStatusFlagSet(INHERITED));

  // Now clear B, and it should revert, and C should track it
  exprB->Change("");
  CHECK_EQUAL("5V", exprB->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("5V", exprC->GetValue(NATURAL_FORMAT));
  CHECK(!exprB->IsValueLocal());
  CHECK(!exprC->IsValueLocal());
}


SIMPLE_RUN_ALL();

