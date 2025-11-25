//
// Copyright (C) LTX Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprArrayDoubles.cpp
// Created: Mar 08, 2010
// Description:
//   Added to test conversion of expression arrays from float to double
//
#include <unit_test/LtxSutMacros.h>

#include <BasicVarInterface.h>

#include <Unison.h>

void PrintFloatS1D(const FloatS1D &s1d, int size)\
{
  for (int i = 0; i < size; i++) {
    printf("[%d] = %.9f,", i, (double)s1d[i]);
  }
  printf("\n");
}

void PrintFloatArray(const ev_ArrayFloat *arr, int size)\
{
  for (int i = 0; i < size; i++) {
    printf("[%d] = %.9f,", i, arr[i]);
  }
  printf("\n");
}


TEST(ExprArrayDoubles)
{
  // I am intentionally not declaring this as ev_ArrayFloat because I want to be sure 
  // I put the double precision into the SV Array
  const int size = 10;
  double value = 0.111111111;
  double expected[size];
  FloatS1D s1d(size);
  for (int i = 0; i < size; i++) {
    expected[i] = value * (i + 1);
    s1d[i] = expected[i];
  }

  PrintFloatS1D(s1d, size);

  Expr expr;
  expr.SetOutputExpr();
  expr.Change("#"); 
  expr.JamType("SCALAR[INTEGER]");
  expr.SetStatusFlag(NEEDS_PARSE);

  BasicVarToOutputExpr(s1d, expr);

  ev_ArrayId aid = expr.GetArrayId();
  CHECK(aid.IsValid());
  CHECK_EQUAL(size, aid.GetNumPoints());
  const ev_ArrayFloat *arr = aid.GetFloatArray();
  
  PrintFloatArray(arr, size);
  for (int i = 0; i < size; i++) {
    CHECK_EQUAL(expected[i], arr[i]);
  }

  Expr expr2("Array(0.111111111, 0.222222222, 0.333333333, 0.444444444, 0.555555555, 0.666666666,0.777777777,0.888888888,0.999999999,1.111111110)");

  aid = expr2.GetArrayId();
  CHECK(aid.IsValid());
  CHECK_EQUAL(size, aid.GetNumPoints());
  arr = aid.GetFloatArray();
  PrintFloatArray(arr, size);

  FloatS1D anothers1d;
  ExprToBasicVar(expr2, anothers1d);
  PrintFloatS1D(anothers1d, size);
  for (int i = 0; i < size; i++) {
    CHECK_EQUAL(expected[i], (double)anothers1d[i]);
  }

}

SIMPLE_RUN_ALL()
