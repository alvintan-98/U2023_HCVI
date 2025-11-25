//
// Copyright (C) LTX Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: SVFloatsToInts.cpp
// Created: Jul 02, 2010
// Description:
//

#include <iostream>

#include <unit_test/LtxSutMacros.h>
#include <BasicVarInterface.h>

#include <Unison.h>

using namespace std;

TEST(AssignSVTypes)
{
  // First assign float, int and unsigned SVs to each other. Note that it was always
  // possible to find one way to get the assignment done between each of these types,
  // and the resulting behavior is what we expect. But for all of them there were
  // some forms that would not compile. For example: 
  // This works:
  //    IntS intS = floatS;  // floatS previously declared as FloatS
  // but this is ambiguous
  //    intS = floatS;       // intS/floatS previously declared as IntS/FloatS resp.

  // 1. Assign FloatS to IntS
  FloatS floatS(4.8);
  IntS intS = floatS; 
  cout << "\nIntS intS = floatS, floatS = " << floatS << " intS = " << intS << endl;
  CHECK_EQUAL(4, (int)intS);

  // 2. Assign FloatS to an Unsigned
  UnsignedS unsignedS = floatS; 
  cout << "\nUnsignedS unsignedS = floatS, floatS = " << floatS 
       << " unsignedS = " << unsignedS << endl;
  CHECK_EQUAL(4, (unsigned)unsignedS);

  // 3. Assign an IntS to a FloatS
  FloatS floatS2 = intS;
  cout << "\nFloatS floatS2 = intS, floatS2 = " << floatS2 << " intS = " << intS << endl;
  CHECK_EQUAL(4, (double)floatS2);

  // 4. Assign an UnsignedS to a FloatS
  unsignedS = 3400579579U;
  FloatS floatS3 = unsignedS; 
  cout << "\nFloatS floatS3 = unsignedS, floatS3 = " << floatS3
       << " unsignedS = " << unsignedS << endl;
  double expectedU = 3400579579U;
  CHECK_EQUAL(expectedU, (double)floatS3);

  // 5. Assign a negative IntS to an UnsignedS
  IntS intS3(-3);
  unsignedS = intS3; 
  cout << "\nunsignedS = intS3, intS3 = " << intS3 << " unsignedS = " << unsignedS << endl;
  CHECK_EQUAL(4294967293U, (unsigned)unsignedS);

  // 6. Assign big UnsignedS to an IntS
  IntS intS5 = unsignedS; 
  cout << "\nIntS intS5 = unsignedS, intS5 =" << intS5 
       << " unsignedS = " << unsignedS << endl;
  CHECK_EQUAL(-3, (int)intS5);
}


TEST(AssignExprTypes)
{
  // 7. Change EXPR_REAL to hold int and unsigned
  Expr f1;
  f1.FixType(EXPR_REAL);
  f1.Change("int(5)");
  FloatS floatS;
  ExprToBasicVar(f1, floatS);
  cout << "\nf1.Change(\"int(5)\"): " << f1.GetValue(NATURAL_FORMAT)
       << " floatS = " << floatS << endl;
  CHECK_EQUAL("5", f1.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(5, (double)floatS);

  f1.Change("4294967293U");
  ExprToBasicVar(f1, floatS);
  cout << "\nf1.Change(\"4294967293U\"): " << f1.GetValue(NATURAL_FORMAT) 
       << " floatS = " << floatS << endl;
  double expectedU = 4294967293U;
  CHECK_EQUAL("4.29497e+09", f1.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(expectedU, (double)floatS);

  // 8. Change EXPR_INTEGER to hold float and unsigned
  Expr i1;
  i1.FixType(EXPR_INTEGER);
  i1.Change("4.8");
  IntS intS;
  ExprToBasicVar(i1, intS);
  cout << "\ni1.Change(\"4.8\"): " << i1.GetValue(NATURAL_FORMAT) 
       << " intS = " << intS << endl;
  CHECK_EQUAL("4", i1.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(4, (int)intS);

  i1.Change("4294967293U");
  ExprToBasicVar(i1, intS);
  cout << "\ni1.Change(\"4294967293U\"): " << i1.GetValue(NATURAL_FORMAT) 
       << " intS = " << intS << endl;
  CHECK_EQUAL("-3", i1.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(-3, (int)intS);

  // 9. Change EXPR_UNSIGNED to hold int and float
  Expr u1;
  u1.FixType(EXPR_UNSIGNED);
  u1.Change("4.8");
  UnsignedS unsignedS;
  ExprToBasicVar(u1, unsignedS);
  cout << "\nu1.Change(\"4.8\"): " << u1.GetValue(NATURAL_FORMAT) 
       << " unsignedS = " << unsignedS << endl;
  CHECK_EQUAL("4", u1.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(4, (unsigned)unsignedS);

  u1.Change("-3");
  ExprToBasicVar(u1, unsignedS);
  cout << "\nu1.Change(\"-3\"): " << u1.GetValue(NATURAL_FORMAT) 
       << " unsignedS = " << unsignedS << endl;
  CHECK_EQUAL("4294967293", u1.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(4294967293U, (unsigned)unsignedS);

  u1.Change("int(5)");
  ExprToBasicVar(u1, unsignedS);
  cout << "\nu1.Change(\"int(5)\"): " << u1.GetValue(NATURAL_FORMAT) 
       << " unsignedS = " << unsignedS << endl;
  CHECK_EQUAL("5", u1.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(5, (unsigned)unsignedS);

}


TEST(AssignSVArrays)
{
  // Assign FloatS1D to IntS1D and UnsignedS1D
  FloatS1D floatS1D(2);
  floatS1D[0] = 4.2;
  floatS1D[1] = -3.8;

  IntS1D intS1D = floatS1D;
  cout << "\nintS1D = floatS1D; floatS1D = " << floatS1D << " intS1D = " << intS1D << endl;
  CHECK_EQUAL(4, intS1D[0]);
  CHECK_EQUAL(-3, intS1D[1]);

  UnsignedS1D unsignedS1D = floatS1D;
  cout << "\nunsignedS1D = floatS1D; floatS1D = " << floatS1D << " unsignedS1D = "
       << unsignedS1D << endl;
  CHECK_EQUAL(4, unsignedS1D[0]);
  CHECK_EQUAL(4294967293U, unsignedS1D[1]);

  // Assign IntS1D to FloatS1D and UnsignedS1D
  intS1D[0] = -3;
  intS1D[1] = 42;
  floatS1D = intS1D;
  cout << "\nfloatS1D = intS1D; intS1D = " << intS1D << " floatS1D = " 
       << floatS1D << endl;
  CHECK_EQUAL(-3, floatS1D[0]);
  CHECK_EQUAL(42, floatS1D[1]);

  unsignedS1D  = intS1D;
  cout << "\nunsignedS1D  = intS1D; intS1D = " << intS1D << " unsignedS1D = "
       << unsignedS1D << endl;
  CHECK_EQUAL(4294967293U, unsignedS1D[0]);
  CHECK_EQUAL(42, unsignedS1D[1]);

  // Assign UnsignedS1D to IntS1D and FloatS1D
  unsignedS1D[0] = 4294967293U;
  unsignedS1D[1] = 4294967294U;
  intS1D = unsignedS1D;
  cout << "\nintS1D = unsignedS1D; unsignedS1D = " << unsignedS1D << " intS1D = " 
       << intS1D << endl;
  CHECK_EQUAL(-3, intS1D[0]);
  CHECK_EQUAL(-2, intS1D[1]);

  floatS1D = unsignedS1D;
  cout << "\nfloatS1D = unsignedS1D; unsignedS1D = " << unsignedS1D << " floatS1D = " 
       << floatS1D << endl;
  double expectedU1 = 4294967293U;
  double expectedU2 = 4294967294U;
  CHECK_EQUAL(expectedU1, (double)floatS1D[0]);
  CHECK_EQUAL(expectedU2, (double)floatS1D[1]);

  // What does it do if I try to assign a BoolS1D or Enum1D to an IntS1D?
  // The bool assignment does not compile but the enum does and it works... 
  EnumS1D<TM_RESULT> enumS1D(2);
  enumS1D[0] = TM_PASS;
  enumS1D[1] = TM_FAIL;

  intS1D = enumS1D;
  cout << "\nintS1D = enumS1D; enumS1D = " << enumS1D << " intS1D = " << intS1D << endl;

  BoolS1D boolS1D(2);
  boolS1D[0] = false;
  boolS1D[1] = true;

  //intS1D = boolS1D; // this one does not compile

  // now try assigning those to a FloatS1D -- neither of these compile
  //floatS1D = enumS1D;
  //floatS1D = boolS1D;

  // since the enum into int worked, see if the other way around works -- No.
  intS1D[0] = 1;  //TM_FAIL
  intS1D[1] = 0;  //TM_PASS

  //enumS1D = intS1D;  // this one does not compile
}


TEST(AssignExprArrayTypes)
{
  // A note about the output from the expr vs the SVs for arrays.
  // When you cout an SV array, it writes out all of its values in order, but the
  // expr formatter only outputs 2 values as min .. max. In the arrays below I only
  // have two values, so in some case it looks like they are backwards in the expr
  // array because it prints the min, then the max.


  // put int and unsigned data into float arrays
  Expr floatArray;
  floatArray.FixType("SCALAR[INTEGER]");
  floatArray.Change("IntArray(4, -3)");
  FloatS1D floatS1D;
  ExprToBasicVar(floatArray, floatS1D);
  cout << "\nfloatArray.Change(\"IntArray(4, -3)\") = "
       << floatArray.GetValue(NATURAL_FORMAT) << " floatS1D = " << floatS1D << endl;
  CHECK_EQUAL("-3.00 .. 4.00[2]", floatArray.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(4, floatS1D[0]);
  CHECK_EQUAL(-3, floatS1D[1]);

  floatArray.Change("Array(4294967293U, 4294967294U)");
  ExprToBasicVar(floatArray, floatS1D);
  cout << "\nfloatArray.Change(\"Array(4294967293U, 4294967294U)\" = "
       << floatArray.GetValue(NATURAL_FORMAT) << " floatS1D = " << floatS1D << endl;
  CHECK_EQUAL("4.29G .. 4.29G[2]", floatArray.GetValue(NATURAL_FORMAT));
  double expectedU1 = 4294967293U;
  double expectedU2 = 4294967294U;
  CHECK_EQUAL(expectedU1, (double)floatS1D[0]);
  CHECK_EQUAL(expectedU2, (double)floatS1D[1]);

  // put float and unsigned data into int array
  Expr intArray;
  intArray.FixType("INTEGER[INTEGER]");
  intArray.Change("Array(4.2, -4.8)");
  IntS1D intS1D;
  ExprToBasicVar(intArray, intS1D);
  cout << "\nintArray.Change(\"Array(4.2, -4.8)\") = "
       << intArray.GetValue(NATURAL_FORMAT) << " intS1D = " << intS1D << endl;
  CHECK_EQUAL("-4 .. 4[2]", intArray.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(4, intS1D[0]);
  CHECK_EQUAL(-4, intS1D[1]);

  intArray.Change("Array(4294967293U, 4294967294U)");
  ExprToBasicVar(intArray, intS1D);
  cout << "\nintArray.Change(\"Array(4294967293U, 4294967294U)\") = "
       << intArray.GetValue(NATURAL_FORMAT) << " intS1D = " << intS1D << endl;
  CHECK_EQUAL("-3 .. -2[2]", intArray.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(-3, intS1D[0]);
  CHECK_EQUAL(-2, intS1D[1]);

  // put int and float data into unsigned array
  Expr unsignedArray;
  unsignedArray.FixType("UNSIGNED[INTEGER]");
  unsignedArray.Change("IntArray(4, -3)");
  UnsignedS1D unsignedS1D;
  ExprToBasicVar(unsignedArray, unsignedS1D);
  cout << "\nunsignedArray.Change(\"IntArray(4, -3)\") = "
       << unsignedArray.GetValue(NATURAL_FORMAT) << " unsignedS1D = " << unsignedS1D
       << endl;
  CHECK_EQUAL("4 .. 4294967293[2]", unsignedArray.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(4, unsignedS1D[0]);
  CHECK_EQUAL(4294967293U, unsignedS1D[1]);

  unsignedArray.Change("Array(4.2, -4.8)");
  ExprToBasicVar(unsignedArray, unsignedS1D);
  cout << "\nunsignedArray.Change(\"Array(4.2, -4.8)\") = "
       << unsignedArray.GetValue(NATURAL_FORMAT) << " unsignedS1D = " << unsignedS1D
       << endl;
  CHECK_EQUAL("4 .. 4294967292[2]", unsignedArray.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(4, unsignedS1D[0]);
  CHECK_EQUAL(4294967292U, unsignedS1D[1]);
}


TEST(AssignExprMultiArrayTypes)  // SPR131238
{
  Expr *exprArr = new(BASE_SHARED_SHMINFO) Expr;
  exprArr->FixType("UNSIGNED[INTEGER]");
  exprArr->Change("Parallel_1pin_PerSite_Array.Typ");

  UnsignedM1D unsignedM1D;
  ExprToBasicVar(*exprArr, unsignedM1D);

  UnsignedS1DRef unsignedS1D = unsignedM1D[SITE_1];
  CHECK_EQUAL(0, unsignedS1D[0]);
  CHECK_EQUAL(1, unsignedS1D[1]);
  CHECK_EQUAL(0, unsignedS1D[2]);
  CHECK_EQUAL(1, unsignedS1D[3]);

  unsignedS1D = unsignedM1D[SITE_2];
  CHECK_EQUAL(0, unsignedS1D[0]);
  CHECK_EQUAL(0, unsignedS1D[1]);
  CHECK_EQUAL(1, unsignedS1D[2]);
  CHECK_EQUAL(1, unsignedS1D[3]);

  unsignedS1D = unsignedM1D[SITE_3];
  CHECK_EQUAL(0, unsignedS1D[0]);
  CHECK_EQUAL(1, unsignedS1D[1]);
  CHECK_EQUAL(0, unsignedS1D[2]);
  CHECK_EQUAL(1, unsignedS1D[3]);

  unsignedS1D = unsignedM1D[SITE_4];
  CHECK_EQUAL(0, unsignedS1D[0]);
  CHECK_EQUAL(0, unsignedS1D[1]);
  CHECK_EQUAL(1, unsignedS1D[2]);
  CHECK_EQUAL(1, unsignedS1D[3]);

  unsignedS1D = unsignedM1D[SITE_5];
  CHECK_EQUAL(0, unsignedS1D[0]);
  CHECK_EQUAL(1, unsignedS1D[1]);
  CHECK_EQUAL(0, unsignedS1D[2]);
  CHECK_EQUAL(1, unsignedS1D[3]);

}



LOAD_OBJECTS_RUN_ALL("AdapterBoard5Sites.uno")
