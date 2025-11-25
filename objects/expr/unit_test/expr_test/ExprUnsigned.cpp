//
// Copyright (C) LTX Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprUnsigned.cpp
// Created: Mar 17, 2009
// Description:
//    This is the unit test for the addition of unsigned support in expressions. The
//    tests for both EXPR_UNSIGNED as well as EXPR_ARRAY whose data is EXPR_UNSIGNED
//    are here. These tests are intended to test only the fundemental expression
//    functionality, and the expression functions and expression array functions that 
//    are relevant for unsigned.
//
//    The expression<-->BV translations for the unsigned types are tested in
//    BVIntfTest.cpp, and the testing of the interface between expressions and
//    method/functions for th unsigned types are tested in
//       /vobs/objects/method_interface/unit_test/MidTest.cpp and 
//       /vobs/objects/utest/unit_test/UTest.cpp
//
//    Also, I'm not testing multiSite unsigned in here because I successfully used
//    the Site function in the unsigned tests in BVIntTest.
//


#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>


TEST(UnsignedExpr)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *exprU1 = prog->CreateGlobalExpr(BASE_SHMINFO, "U1"); // unsigned vals
  Expr *exprU2 = prog->CreateGlobalExpr(BASE_SHMINFO, "U2");
  Expr *exprI1 = prog->CreateGlobalExpr(BASE_SHMINFO, "I1"); // integer vals
  Expr *exprI2 = prog->CreateGlobalExpr(BASE_SHMINFO, "I2");
  Expr *exprR1 = prog->CreateGlobalExpr(BASE_SHMINFO, "R1"); // real vals
  Expr *exprR2 = prog->CreateGlobalExpr(BASE_SHMINFO, "R2");

  // make the unsigned vals with the "U" syntax and the "unsigned" casting function
  exprU1->Change("1700123123U");
  exprU2->Change("unsigned(1700456456)");

  // make the ints and reals
  exprI1->Change("int(1000000)"); // gets added to U2
  exprI2->Change("int(2000000)"); // gets added to U1
  exprR1->Change("-1701456456"); // gets added to U2
  exprR2->Change("-1702123123"); // gets added to U1

  // addition between all the types
  // only unsigned + unsigned produces an unsigned
  Expr addUs("evTP.U1 + evTP.U2");
  CHECK_EQUAL(EXPR_UNSIGNED, addUs.GetFundementalType());
  unsigned32 addedVal;
  bool addedStatus = addUs.GetUnsignedValue(addedVal);
  CHECK(addedStatus);
  CHECK_EQUAL(3400579579U, addedVal);

  // unsigned + integer produces an integer
  Expr addUtoI1("evTP.I1 + evTP.U2");
  CHECK_EQUAL(EXPR_INTEGER, addUtoI1.GetFundementalType());
  CHECK_EQUAL(1701456456, addUtoI1.GetIntValue());

  Expr addUtoI2("evTP.U1 + evTP.I2");
  CHECK_EQUAL(EXPR_INTEGER, addUtoI2.GetFundementalType());
  CHECK_EQUAL(1702123123, addUtoI2.GetIntValue());

  // unsigned + real produces a real
  Expr addUtoR1("evTP.R1 + evTP.U2");
  CHECK_EQUAL(EXPR_REAL, addUtoR1.GetFundementalType());
  CHECK_EQUAL(-1000000, addUtoR1.GetValue());

  Expr addUtoR2("evTP.U1 + evTP.R2");
  CHECK_EQUAL(EXPR_REAL, addUtoR2.GetFundementalType());
  CHECK_EQUAL(-2000000, addUtoR2.GetValue());

  // multiply
  Expr multUs("evTP.U1 * 2U");
  CHECK_EQUAL(EXPR_UNSIGNED, multUs.GetFundementalType());
  unsigned32 multVal;
  bool multStatus = multUs.GetUnsignedValue(multVal);
  CHECK(multStatus);
  CHECK_EQUAL(3400246246U, multVal);

  exprI1->Change("int(2)");
  Expr multUtoI("evTP.I1 * 20000U");
  CHECK_EQUAL(EXPR_INTEGER, multUtoI.GetFundementalType());
  CHECK_EQUAL(40000, multUtoI.GetIntValue());

  exprR1->Change("-4");
  Expr multUtoR("evTP.R1 * 20000U");
  CHECK_EQUAL(EXPR_REAL, multUtoR.GetFundementalType());
  CHECK_EQUAL(-80000, multUtoR.GetValue());


  // I don't think it is necessary to test subtraction and division because the code
  // that decides what the resulting type will be for subtraction is common with
  // addition and similarly for multiplication/division.

}


// use this in the next three tests
static unsigned uarrExpected1[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
static unsigned uarrExpected2[] = { 10, 20, 30, 40, 50, 60, 70, 80, 90 };
static unsigned uarrExpected3[] = 
  { 3294967291U, 3294967292U, 3294967293U, 3294967294U, 3294967295U, 3294967296U, 3294967297U, 3294967298U,3294967299U };

static unsigned uarrSub3and2[] =
  { 3294967281U, 3294967272U, 3294967263U, 3294967254U, 3294967245U, 3294967236U, 3294967227U, 3294967218U,3294967209U };
static unsigned uarrMult1and2[] = { 10, 40, 90, 160, 250, 360, 490, 640, 810 };

TEST(UnsignedExprArray)
{
  // I use these again in the next test below
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *expr = prog->CreateGlobalExpr(BASE_SHMINFO, "UA1"); // unsigned vals
  Expr *expr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "UA2");
  Expr *expr3 = prog->CreateGlobalExpr(BASE_SHMINFO, "UA3"); // integer vals

  expr->Change("UnsignedArray(1,2,3,4,5,6,7,8,9)");
  printf ("my unsigned array: %s\n", expr->GetValue(NATURAL_FORMAT));
  const ExprType *arrDataType = expr->GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());

  ev_ArrayId arrId = expr->GetArrayId();
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, arrId.GetPrimitiveDataType());
  unsigned *uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(uarrExpected1, uarr, 9);

  expr2->Change("Array(10U,20U,30U,40U,50U,60U,70U,80U,90U)");
  printf ("my unsigned array2: %s\n", expr2->GetValue(NATURAL_FORMAT));
  arrDataType = expr->GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, expr2->GetArrayId().GetPrimitiveDataType());
  arrId = expr2->GetArrayId();
  uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(uarrExpected2, uarr, 9);

  expr3->Change("UnsignedArray(3294967291, 3294967292, 3294967293, 3294967294, 3294967295, 3294967296, 3294967297, 3294967298,3294967299)");
  printf ("my unsigned array3: %s\n", expr3->GetValue(NATURAL_FORMAT));
  arrDataType = expr3->GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, expr3->GetArrayId().GetPrimitiveDataType());
  arrId = expr3->GetArrayId();
  uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(uarrExpected3, uarr, 5);

}


TEST(UnsignedArrayOperations)
{
  // Use the three named expr (in evTP) made in the UnsignedExprArray test above 
  // UA1 is UnsignedArray(1,2,3,4,5,6,7,8,9)
  // UA2 is Array(10U,20U,30U,40U,50U,60U,70U,80U,90U)
  // UA3 is UnsignedArray(3294967295, 3294967296, 3294967297, 3294967298,3294967299)

  Expr expr1("evTP.UA3 - evTP.UA2");
  const ExprType *arrDataType = expr1.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, expr1.GetArrayId().GetPrimitiveDataType());
  ev_ArrayId arrId = expr1.GetArrayId();
  unsigned *uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(uarrSub3and2, uarr, 9);

  Expr expr2("evTP.UA1 * evTP.UA2");
  arrDataType = expr2.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, expr2.GetArrayId().GetPrimitiveDataType());
  arrId = expr2.GetArrayId();
  uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(uarrMult1and2, uarr, 9);

  static unsigned bits1[] = { 0x1111, 0x2222, 0x3333, 0x4444 };
  static unsigned bits2[] = { 0x3333, 0x6666, 0x5555, 0x8888 };
  static unsigned andRes[] ={ 0x1111, 0x2222, 0x1111, 0x0000 };
  static unsigned orRes[] = { 0x3333, 0x6666, 0x7777, 0xCCCC };
  Expr logAnd("UnsignedArray(0x1111, 0x2222, 0x3333, 0x4444) AND UnsignedArray(0x3333, 0x6666, 0x5555, 0x8888)");
  arrDataType = logAnd.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, logAnd.GetArrayId().GetPrimitiveDataType());
  arrId = logAnd.GetArrayId();
  uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(andRes, uarr, 4);

  Expr logOr("UnsignedArray(0x1111, 0x2222, 0x3333, 0x4444) OR UnsignedArray(0x3333, 0x6666, 0x5555, 0x8888)");
arrDataType = logOr.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, logOr.GetArrayId().GetPrimitiveDataType());
  arrId = logOr.GetArrayId();
  uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(orRes, uarr, 4);
  
}


TEST(ExprArrayFuncsWithUnsigned)
{
  // Use the three named expr (in evTP) made in the UnsignedExprArray test above 
  // UA1 is UnsignedArray(1,2,3,4,5,6,7,8,9)
  // UA2 is Array(10U,20U,30U,40U,50U,60U,70U,80U,90U)
  // UA3 is UnsignedArray(3294967295, 3294967296, 3294967297, 3294967298,3294967299)

  // ArrayConcat function
  Expr expr1("ArrayConcat(evTP.UA1, evTP.UA2)");
  const ExprType *arrDataType = expr1.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, expr1.GetArrayId().GetPrimitiveDataType());
  ev_ArrayId arrId = expr1.GetArrayId();
  CHECK_EQUAL(1, arrId.GetNumDimensions());
  CHECK_EQUAL(18, arrId.GetNumPoints());
  unsigned *uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL) {
    CHECK_ARRAY_EQUAL(uarrExpected1, uarr, 9);
    CHECK_ARRAY_EQUAL(uarrExpected2, uarr+9, 9);
  }

  // Use Array function to make a 2D array
  Expr expr2("Array(evTP.UA1, evTP.UA2)");
  arrDataType = expr2.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, expr2.GetArrayId().GetPrimitiveDataType());
  arrId = expr2.GetArrayId();
  CHECK_EQUAL(2, arrId.GetNumDimensions());
  CHECK_EQUAL(2, arrId.GetNumPoints(0));
  CHECK_EQUAL(9, arrId.GetNumPoints(1));
  ev_ArrayCoordinate coord(0);
  uarr = arrId.GetUnsignedArray(coord);
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(uarrExpected1, uarr, 9);
  coord.SetCoord(0, 1);
  uarr = arrId.GetUnsignedArray(coord);
  CHECK(uarr != NULL);
  CHECK_ARRAY_EQUAL(uarrExpected2, uarr, 9);


  // make an unsigned Ramp(<num-points>, <start>, <stop>, <incr>)
  static unsigned expRamp[] = { 0, 2, 4, 6, 8, 10 };
  Expr expr3("Ramp(6, 0U, 10U, 2U)");
  arrDataType = expr3.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, expr3.GetArrayId().GetPrimitiveDataType());
  arrId = expr3.GetArrayId();
  CHECK_EQUAL(6, arrId.GetNumPoints());
  uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL) 
    CHECK_ARRAY_EQUAL(expRamp, uarr, 6);


  // Try out the various "Element" functions
  Expr expr4("SumElements(evTP.UA1, evTP.UA2)");
  CHECK_EQUAL(EXPR_UNSIGNED, expr4.GetFundementalType());
  unsigned32 uval;
  bool valStat = expr4.GetUnsignedValue(uval);
  CHECK(valStat);
  CHECK_EQUAL(495U, uval);  // 1 + 2 + .... + 9 + 10 + .... + 90

  Expr expr5("MeanElements(evTP.UA1, evTP.UA2)");
  CHECK_EQUAL(EXPR_UNSIGNED, expr5.GetFundementalType());
  valStat = expr5.GetUnsignedValue(uval);
  CHECK(valStat);
  CHECK_EQUAL(27U, uval);  // 495/18

  Expr expr6("MinElements(evTP.UA1, evTP.UA2)");
  CHECK_EQUAL(EXPR_UNSIGNED, expr6.GetFundementalType());
  valStat = expr6.GetUnsignedValue(uval);
  CHECK(valStat);
  CHECK_EQUAL(1U, uval); 

  Expr expr7("MaxElements(evTP.UA1, evTP.UA2)");
  CHECK_EQUAL(EXPR_UNSIGNED, expr7.GetFundementalType());
  valStat = expr7.GetUnsignedValue(uval);
  CHECK(valStat);
  CHECK_EQUAL(90U, uval);  // 495/18
}


SIMPLE_RUN_ALL()
