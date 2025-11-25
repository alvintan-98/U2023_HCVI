//
// Copyright (C) LTX Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprMtoBasicVarS.cpp
// Created: Feb 01, 2010
// Description:
//
#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>

#include <BasicVarInterface.h>
#include <UTL_MidData.h>

#include <Unison.h>

using namespace std;

TEST(InstallTable) 
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}


TEST(ExprM2IntS)
{
  Expr expr;
  expr.FixType(EXPR_INTEGER);
  expr.Change("Site(5,4,3,2,1)");

  // this is not valid
  IntS intS;

  printf("\nExpect FAILURE -- Multi-site expr with different values into IntS:\n");
  ExprToBasicVar(expr, intS, NULL);
  printf("End FAILURE\n\n");

  CHECK(!intS.Valid());

  // change the expr so all of its values are the same and now it should be valid
  expr.Change("Site(4,4,4,4,4)");
  ExprToBasicVar(expr, intS, NULL);
  CHECK_EQUAL(4, (int)intS);
}


TEST(Expr2UnsignedS)
{
  Expr expr;
  expr.FixType(EXPR_UNSIGNED);
  expr.Change("Site(3294967295U,3294967296U,3294967297U,3294967298U,3294967299U)");

  // this is not valid
  UnsignedS unsS;

  printf("\nExpect FAILURE -- Multi-site expr with different values into UnsignedS:\n");
  ExprToBasicVar(expr, unsS, NULL);
  printf("End FAILURE\n\n");

  CHECK(!unsS.Valid());

  // change the expr so all of its values are the same and now it should be valid
  expr.Change("Site(3294967295U,3294967295U,3294967295U,3294967295U,3294967295U)");
  ExprToBasicVar(expr, unsS, NULL);
  CHECK_EQUAL(3294967295U, (unsigned)unsS);
}


TEST(Expr2FloatS)
{
  Expr expr;
  expr.Change("Site(1.1,1.2,1.3,1.4,1.5)");

  // this is not valid
  FloatS floatS;

  printf("\nExpect FAILURE -- Multi-site expr with different values into FloatS:\n");
  ExprToBasicVar(expr, floatS, NULL);
  printf("End FAILURE\n\n");

  CHECK(!floatS.Valid());

  // change the expr so all of its values are the same and now it should be valid
  expr.Change("Site(1.1,1.1,1.1,1.1,1.1)");
  ExprToBasicVar(expr, floatS, NULL);
  CHECK_EQUAL(1.1,(double)floatS);
}


TEST(ExprM2StringS)
{
  Expr expr;
  expr.Change("Site('five', 'four', 'three', 'two', 'one')");

  // this is not valid
  StringS stringS;

  printf("\nExpect FAILURE -- Multi-site expr with different values into StringS:\n");
  ExprToBasicVar(expr, stringS, NULL);
  printf("End FAILURE\n\n");

  CHECK(!stringS.Valid());

  // change the expr so all of its values are the same and now it should be valid
  expr.Change("Site('three', 'three', 'three', 'three', 'three')");
  ExprToBasicVar(expr, stringS, NULL);
  CHECK(stringS.Valid());
  CHECK_EQUAL("three", (const char*)stringS);

}


TEST(ExprMToIntArrayS)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *exprArr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArr1");
  exprArr1->Change("IntArray(0, 2, 4, 6, 8, 10, 12, 14, 16, 18)");
  Expr *exprArr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArr2");
  exprArr2->Change("IntArray(0, 1, 4, 9, 16, 25, 36, 49, 64, 81)");

  Expr *exprIntMArr = prog->CreateGlobalExpr(BASE_SHMINFO, "IntMArr");
  exprIntMArr->Change("Site(evTP.IntArr2,evTP.IntArr1,evTP.IntArr2,evTP.IntArr1,evTP.IntArr2)");

  IntS1D intS1D;

  printf("\nExpect FAILURE -- Multi-site expr with different values into IntS1D:\n");
  ExprToBasicVar(*exprIntMArr, intS1D, NULL);
  printf("End FAILURE\n\n");

  CHECK(!intS1D.Valid());

  // change the expr so all of its values are the same and now it should be valid
  exprIntMArr->Change("Site(evTP.IntArr1,evTP.IntArr1,evTP.IntArr1,evTP.IntArr1,evTP.IntArr1)");
  ExprToBasicVar(*exprIntMArr, intS1D, NULL);
  for (int i = 0; i < 10; i++)
    CHECK_EQUAL(i*2, intS1D[i]);

  // Now try it when the arrays have only one value
  IntS1D intS1D2;
  exprArr1->Change("IntArray(42)");
  exprArr2->Change("IntArray(42)");
  exprIntMArr->Change("Site(evTP.IntArr2,evTP.IntArr1,evTP.IntArr2,evTP.IntArr1,evTP.IntArr2)");
  ExprToBasicVar(*exprIntMArr, intS1D2, NULL);
  CHECK_EQUAL(42, intS1D2.GetScalarValue());

  // make the values different to test the error case
  exprArr1->Change("IntArray(41)");

  printf("\nExpect FAILURE -- Multi-site expr with different single values into IntS1D:\n");
  ExprToBasicVar(*exprIntMArr, intS1D2, NULL);
  printf("End FAILURE\n\n");

  CHECK(!intS1D2.Valid());
}


TEST(ExprMToEnumArrayS)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *exprArr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "EnumArr1");
  exprArr1->Change("Array(TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS)");
  Expr *exprArr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "EnumArr2");
  exprArr2->Change("Array(TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL)");

  Expr *exprEnumMArr = prog->CreateGlobalExpr(BASE_SHMINFO, "EnumMArr");
  exprEnumMArr->Change("Site(evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1)");

  EnumS1D<TM_RESULT> tmRsltS1D;

  printf("\nExpect FAILURE -- Multi-site expr with different values into EnumS1D:\n");
  ExprToBasicVar(*exprEnumMArr, tmRsltS1D, &typeid(TM_RESULT));
  printf("End FAILURE\n\n");

  CHECK(!tmRsltS1D.Valid());

  // change the expr so all of its values are the same and now it should be valid
  exprEnumMArr->Change("Site(evTP.EnumArr1, evTP.EnumArr1, evTP.EnumArr1, evTP.EnumArr1, evTP.EnumArr1)");
  ExprToBasicVar(*exprEnumMArr, tmRsltS1D, &typeid(TM_RESULT));
  CHECK_EQUAL(TM_PASS,tmRsltS1D[0]);
  CHECK_EQUAL(TM_FAIL,tmRsltS1D[1]);
  CHECK_EQUAL(TM_PASS,tmRsltS1D[2]);

  // Now try it when the arrays have only one value
  EnumS1D<TM_RESULT> tmRsltS1D2;
  exprArr1->Change("Array(TM_RESULT:TM_PASS)");
  exprArr2->Change("Array(TM_RESULT:TM_PASS)");
  exprEnumMArr->Change("Site(evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1)");
  ExprToBasicVar(*exprEnumMArr, tmRsltS1D2, &typeid(TM_RESULT));
  CHECK_EQUAL(TM_PASS, tmRsltS1D2.GetScalarValue());

  // make the values different to test the error case
  exprArr1->Change("Array(TM_RESULT:TM_FAIL)");
  printf("\nExpect FAILURE -- Multi-site expr with different single values into EnumS1D:\n");
  ExprToBasicVar(*exprEnumMArr, tmRsltS1D2, &typeid(TM_RESULT));
  printf("End FAILURE\n\n");

  CHECK(!tmRsltS1D2.Valid());
}


TEST(ExprMToObject)
{
  EVO_Spec *spec = new(BASE_SHMINFO) EVO_Spec("MySpec");
  EVO_Spec *spec2 = new(BASE_SHMINFO) EVO_Spec("MySpec2");

  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *objExprM = prog->CreateGlobalExpr(BASE_SHMINFO, "ObjExprM");
  objExprM->Change("Site(&MySpec, &MySpec, &MySpec, &MySpec, &MySpec2)");

  Object obj;
  BasicVar &bvObj = (BasicVar &)obj;

  printf("\nExpect FAILURE -- Multi-site expr with different values into Object:\n");
  ExprToBasicVar(*objExprM, bvObj, NULL, true);
  printf("End FAILURE\n\n");

  CHECK(!obj.Valid());

  objExprM->Change("Site(&MySpec, &MySpec, &MySpec, &MySpec, &MySpec)");
  ExprToBasicVar(*objExprM, bvObj, NULL, true);
  CHECK(obj.Valid());
  CHECK_EQUAL("MySpec", (const char*)obj.GetName());
}


#include <dev/UTLDriverManager.h>
bool MyPreSetup()
{
#if 0
  // Got this code from Mark for faster startup

  UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

  pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
  //      these are the only physical drivers we need
  //
  //		dmd_system must be loaded first
  //
  pDM->LoadDriver("dmd_system");
  if (pDM->GetDriver("dmd_system") == NULL) 
        fprintf(stdout, "\n    Driver dmd_system failed to load\n");
  pDM->LoadDriver("global_dmd_digital");
  if (pDM->GetDriver("global_dmd_digital") == NULL)
    fprintf(stdout, "\n    Driver global_dmd_digital failed to load\n");
  pDM->LoadDriver("dpin96_digital");
  if (pDM->GetDriver("dpin96_digital") == NULL)
    fprintf(stdout, "\n    Driver dpin96_digital failed to load\n");

  pDM->Initialize();
#endif

  return true;
}


#include "expr/unit_test/getUNSOFile.h"
bool LoadMyUtso()
{
  const char* sourceFile = getUnso();

  bool dlstat = true;

  if (access(sourceFile, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
           << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
    dlstat = false;
  }

  return dlstat;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("AdapterBoard5Sites.uno", MyPreSetup, LoadMyUtso)
