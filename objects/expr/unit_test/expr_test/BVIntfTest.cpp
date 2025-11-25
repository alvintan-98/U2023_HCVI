//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: BVIntfTest.cpp
// Created: Nov 27, 2007
// Description:
//   Unit test for BasicVarInterface.cpp
//

#include <unit_test/LtxSutMacros.h>

#include <UnisonVars.h>
#include <TestProg.hxx>

#include <Axis.hxx>
#include <Device.hxx>
#include <EVO_Mask.hxx>
#include <EVO_Search.hxx>
#include <EVO_Spec.hxx>
#include <MemoryBitMap.hxx>
#include <PatternGroup.hxx>
#include <TIPattern.hxx>
#include <WaferDescriptor.hxx>
#include <UNO_WaveformTable.h>
#include "UNO_Margin.h"
#include <VarSupport.h>

// there is no accessor for this -- this is to make sure translation of this into
// Object gives me UTL_VOID
#include <PatternDebug.hxx>

#include <UTL_MidData.h>
#include <UTL_FunctionCall.h>
#include <UTL_UTest.h>

#include <BasicVarInterface.h>
//for dlopen
#include <dlfcn.h>
#include <unistd.h>
#include <templates/Traits.h>

using namespace std;
using namespace UTL;

namespace {
    // dump helper to debug on tester
    bool isDumpDebug()
    {
        static bool debug = !!::getenv("DUMP_DEBUG");
        return debug;
    }

    /////////////////////////////////////////////////////////////
    //
    // This fixture is used to create the output expressions
    // for all of the BV2Expr tests below.
    //
    struct MyExprFixture
    {
        MyExprFixture()
            : expr()
        {
            expr.SetOutputExpr();
            expr.Change("#");
            expr.SetStatusFlag(NEEDS_PARSE);
        }
        ~MyExprFixture() {}

        Expr expr;
    };

}

/////////////////////////////////////////////////////////////
TEST(InstallTable)
{
    CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}

/////////////////////////////////////////////////////////////
// SPR 182915
// This needs to be the first test as this bug happens only
// on the first few executions after loading the program.

#if 0
TEST(SPR182915)
{
  ExprProcessType save_process_type = Expr::GetProcessType();
  if (save_process_type != EXPR_PROC_EXEC)
    Expr::SetProcessType(EXPR_PROC_EXEC);

  EVO_Spec* spec = (EVO_Spec *)TR_FindSymbol("SpecGlobal", EV_SPEC);
  if (spec != NULL) {
    EVO_Mask *mask = (EVO_Mask *)TR_FindSymbol("SpecSelectorGlobal", EV_MASK);
    if (mask != NULL)
      spec -> SetActiveMask(mask);
  }
    
  Expr expr_1, expr_2, expr_3;
  StringM strM_1, strM_2, strM_3;

  expr_1.JamType(EXPR_STRING);
  expr_1.SetOutputExpr();
  expr_1.Change("# -> EfuseCode");

  expr_2.JamType(EXPR_STRING);
  expr_2.SetOutputExpr();
  expr_2.Change("#");

  expr_3.Change("EfuseCode");

  Parameter efuse("EfuseCode");
  Expression efuse_ee = efuse.GetExpression(PARAM_SELECTED);

  strM_1[SITE_1] = "00000001"; strM_1[SITE_2] = "00000002"; strM_1[SITE_3] = "00000003"; strM_1[SITE_4] = "00000004"; strM_1[SITE_5] = "00000005";
  std::cout << "strM_1 = " << strM_1 << std::endl;
  BasicVarToOutputExpr(strM_1, expr_1);

  RunTime.SetActiveSites(SITE_2 + SITE_3 + SITE_4 + SITE_5);
  
//  std::cout << "Sites = " << ActiveSites << ", expr_3 = " << expr_3.GetValue(NATURAL_FORMAT) << std::endl;
  ExprToBasicVar(expr_3, strM_3, NULL);
  std::cout << "strM_3 = " << strM_3 << std::endl;
  std::cout << "efuse = " << efuse_ee.GetStringValue() << std::endl;
  std::cout << "expr_3 = " << expr.DisplayCell(ev_ShowMultiValue) << std::endl;
  
  RunTime.SetActiveSites(SITE_1 + SITE_2 + SITE_3 + SITE_4 + SITE_5);

  Expr::SetProcessType(save_process_type);
}
#endif

/////////////////////////////////////////////////////////////
//
//     IntS, IntM
//
TEST_FIXTURE(MyExprFixture, IntS2Expr)
{
    expr.JamType(EXPR_INTEGER);

    IntS intS(42);
    BasicVarToOutputExpr(intS, expr);
    CHECK_EQUAL("42", expr.GetValue(NATURAL_FORMAT));
}


TEST_FIXTURE(MyExprFixture, IntM2Expr)
{
    expr.JamType(EXPR_INTEGER);
    IntM intM;
    intM[SITE_1] = 10;
    intM[SITE_2] = 20;
    intM[SITE_3] = 30;
    intM[SITE_4] = 40;
    intM[SITE_5] = 50;

    BasicVarToOutputExpr(intM, expr);
    CHECK_EQUAL("10,20,30,40,50", expr.DisplayCell(ev_ShowMultiValue));
}


TEST(Expr2IntS)
{
    Expr expr;
    expr.FixType(EXPR_INTEGER);
    expr.Change("24");

    IntS intS;
    ExprToBasicVar(expr, intS, NULL);
    CHECK_EQUAL(24, (int)intS);
}


TEST(Expr2IntM)
{
    Expr expr;
    expr.FixType(EXPR_INTEGER);
    expr.Change("Site(50, 40, 30, 20, 10)");

    IntM intM;
    ExprToBasicVar(expr, intM, NULL);
    CHECK_EQUAL(50, (int)intM[SITE_1]);
    CHECK_EQUAL(40, (int)intM[SITE_2]);
    CHECK_EQUAL(30, (int)intM[SITE_3]);
    CHECK_EQUAL(20, (int)intM[SITE_4]);
    CHECK_EQUAL(10, (int)intM[SITE_5]);
}


/////////////////////////////////////////////////////////////
//
//     UnsignedS, UnsignedM
//
TEST_FIXTURE(MyExprFixture, UnsignedS2Expr)
{
    expr.JamType(EXPR_UNSIGNED);

    UnsignedS unsignedS(3294967295U);
    BasicVarToOutputExpr(unsignedS, expr);
    CHECK_EQUAL("3294967295", expr.GetValue(NATURAL_FORMAT));
}


TEST_FIXTURE(MyExprFixture, UnsignedM2Expr)
{
    expr.JamType(EXPR_UNSIGNED);
    UnsignedM unsM;
    unsM[SITE_1] = 3294967295U;
    unsM[SITE_2] = 3294967296U;
    unsM[SITE_3] = 3294967297U;
    unsM[SITE_4] = 3294967298U;
    unsM[SITE_5] = 3294967299U;

    BasicVarToOutputExpr(unsM, expr);
    CHECK_EQUAL("3294967295,3294967296,3294967297,3294967298,3294967299",
                expr.DisplayCell(ev_ShowMultiValue));
}


TEST(Expr2UnsignedS)
{
    Expr expr;
    expr.FixType(EXPR_UNSIGNED);
    expr.Change("unsigned(3294967295)");

    UnsignedS unsS;
    ExprToBasicVar(expr, unsS, NULL);
    CHECK_EQUAL(3294967295U, (unsigned)unsS);
}


TEST(Expr2UnsignedM)
{
    Expr expr;
    expr.FixType(EXPR_UNSIGNED);
    expr.Change("Site(unsigned(3294967295),unsigned(3294967296),unsigned(3294967297),unsigned(3294967298),unsigned(3294967299))");

    UnsignedM unsM;
    ExprToBasicVar(expr, unsM, NULL);
    CHECK_EQUAL(3294967295U, (unsigned)unsM[SITE_1]);
    CHECK_EQUAL(3294967296U, (unsigned)unsM[SITE_2]);
    CHECK_EQUAL(3294967297U, (unsigned)unsM[SITE_3]);
    CHECK_EQUAL(3294967298U, (unsigned)unsM[SITE_4]);
    CHECK_EQUAL(3294967299U, (unsigned)unsM[SITE_5]);
}


/////////////////////////////////////////////////////////////
//
//     FloatS, FloatM
//
TEST_FIXTURE(MyExprFixture, FloatS2Expr)
{
    expr.JamType(EXPR_REAL);

    FloatS floatS(42.42);
    BasicVarToOutputExpr(floatS, expr);
    CHECK_EQUAL("42.42", expr.GetValue(NATURAL_FORMAT));
}


TEST_FIXTURE(MyExprFixture, FloatM2Expr)
{
    expr.JamType(EXPR_REAL);
    FloatM floatM;
    floatM[SITE_1] = 10.1;
    floatM[SITE_2] = 20.2;
    floatM[SITE_3] = 30.3;
    floatM[SITE_4] = 40.4;
    floatM[SITE_5] = 50.5;

    BasicVarToOutputExpr(floatM, expr);
    CHECK_EQUAL("10.1,20.2,30.3,40.4,50.5", expr.DisplayCell(ev_ShowMultiValue));
}


TEST(Expr2FloatS)
{
    Expr expr;
    expr.Change("24.24");

    FloatS floatS;
    ExprToBasicVar(expr, floatS, NULL);
    CHECK_EQUAL(24.24, (double)floatS);
}


TEST(Expr2FloatM)
{
    Expr expr;
    expr.Change("Site(50.5, 40.4, 30.3, 20.2, 10.1)");

    FloatM floatM;
    ExprToBasicVar(expr, floatM, NULL);
    CHECK_EQUAL(50.5, (double)floatM[SITE_1]);
    CHECK_EQUAL(40.4, (double)floatM[SITE_2]);
    CHECK_EQUAL(30.3, (double)floatM[SITE_3]);
    CHECK_EQUAL(20.2, (double)floatM[SITE_4]);
    CHECK_EQUAL(10.1, (double)floatM[SITE_5]);
}


/////////////////////////////////////////////////////////////
//
//     StringS, StringM
//
TEST_FIXTURE(MyExprFixture, StringS2Expr)
{
    expr.JamType(EXPR_STRING);

    StringS stringS("foofoo");
    BasicVarToOutputExpr(stringS, expr);
    CHECK_EQUAL("foofoo", expr.GetValue(NATURAL_FORMAT));
}


TEST_FIXTURE(MyExprFixture, StringM2Expr)
{
    expr.JamType(EXPR_STRING);
    StringM stringM;
    stringM[SITE_1] = "one";
    stringM[SITE_2] = "two";
    stringM[SITE_3] = "three";
    stringM[SITE_4] = "four";
    stringM[SITE_5] = "five";

    BasicVarToOutputExpr(stringM, expr);
    CHECK_EQUAL("one,two,three,four,five", expr.DisplayCell(ev_ShowMultiValue));
}


TEST(Expr2StringS)
{
    Expr expr;
    expr.Change("'barbar'");

    StringS stringS;
    ExprToBasicVar(expr, stringS, NULL);
    CHECK_EQUAL("barbar", (const char*)stringS);
}


TEST(Expr2StringM)
{
    Expr expr;
    expr.Change("Site('five', 'four', 'three', 'two', 'one')");

    StringM stringM;
    ExprToBasicVar(expr, stringM, NULL);
    CHECK_EQUAL("five", stringM[SITE_1]);
    CHECK_EQUAL("four", stringM[SITE_2]);
    CHECK_EQUAL("three", stringM[SITE_3]);
    CHECK_EQUAL("two", stringM[SITE_4]);
    CHECK_EQUAL("one", stringM[SITE_5]);
}


/////////////////////////////////////////////////////////////
//
//     BoolS,  BoolM
//
TEST_FIXTURE(MyExprFixture, BoolS2Expr)
{
    expr.JamType(EXPR_BOOLEAN);

    BoolS boolS(true);
    BasicVarToOutputExpr(boolS, expr);
    CHECK_EQUAL("TRUE", expr.GetValue(NATURAL_FORMAT));
}


TEST_FIXTURE(MyExprFixture, BoolM2Expr)
{
    expr.JamType(EXPR_BOOLEAN);
    BoolM boolM;
    boolM[SITE_1] = true;
    boolM[SITE_2] = false;
    boolM[SITE_3] = false;
    boolM[SITE_4] = true;
    boolM[SITE_5] = true;

    BasicVarToOutputExpr(boolM, expr);
    CHECK_EQUAL("TRUE,FALSE,FALSE,TRUE,TRUE", expr.DisplayCell(ev_ShowMultiValue));
}


TEST(Expr2BoolS)
{
    Expr expr;
    expr.FixType(EXPR_BOOLEAN);
    expr.Change("FALSE");

    BoolS boolS;
    ExprToBasicVar(expr, boolS, NULL);
    CHECK(!(bool)boolS);
}


TEST(Expr2BoolM)
{
    Expr expr;
    expr.FixType(EXPR_BOOLEAN);
    expr.Change("Site(TRUE,FALSE,FALSE,TRUE,TRUE)");

    BoolM boolM;
    ExprToBasicVar(expr, boolM, NULL);
    CHECK((bool)boolM[SITE_1]);
    CHECK(!(bool)boolM[SITE_2]);
    CHECK(!(bool)boolM[SITE_3]);
    CHECK((bool)boolM[SITE_4]);
    CHECK((bool)boolM[SITE_5]);
}


/////////////////////////////////////////////////////////////
//
//     PinM and PinML
//
TEST_FIXTURE(MyExprFixture, PinML2Expr)
{
    expr.JamType(EXPR_PIN);

    PinML pinML("P01");
    BasicVarToOutputExpr(pinML, expr);
    CHECK_EQUAL("P01", expr.GetValue(NATURAL_FORMAT));
}

TEST_FIXTURE(MyExprFixture, PinM2Expr)
{
    expr.JamType(EXPR_PIN);

    PinM pinM("P02");
    BasicVarToOutputExpr(pinM, expr);
    CHECK_EQUAL("P02", expr.GetValue(NATURAL_FORMAT));
}

TEST(Expr2Pin)
{
    Expr pin01;
    pin01.FixType(EXPR_PIN);
    pin01.Change("P01");

    PinML pinML;
    ExprToBasicVar(pin01, pinML, NULL);
    CHECK_EQUAL("P01", (const char*)pinML.GetName());

    Expr pin01plus02;
    pin01plus02.FixType(EXPR_PIN);
    pin01plus02.Change("P01 + P02");
    ExprToBasicVar(pin01plus02, pinML, NULL);
    CHECK_EQUAL("PinML[2] = P01,P02", (const char*)pinML.GetText());

    PinML expectedPinML("P01 + P02");
    CHECK_EQUAL(expectedPinML, pinML);

    PinM pinM;
    ExprToBasicVar(pin01, pinM, NULL);
    CHECK_EQUAL("P01", (const char*)pinM.GetName());

    // A PinM must be a single pin -- make sure ExprToBasicVar complains
    ExprToBasicVar(pin01plus02, pinM, NULL);
    CHECK_EQUAL("UTL_VOID", (const char*)pinM.GetName());

    // Also make sure multi-site EXPR_PINs don't work for either
    Expr multiPin("Site(P01, P02, P03, P02, P01)");
    CHECK_EQUAL("P01,P02,P03,P02,P01", multiPin.DisplayCell(ev_ShowMultiValue));

    ExprToBasicVar(multiPin, pinM, NULL);
    CHECK_EQUAL("UTL_VOID", (const char*)pinM.GetName());
    ExprToBasicVar(multiPin, pinML, NULL);
    CHECK_EQUAL("UTL_VOID", (const char*)pinML.GetText());
}


/////////////////////////////////////////////////////////////
//
//     EnumS, EnumM
//

TEST_FIXTURE(MyExprFixture, Enum2Expr)
{
    expr.JamType("TM_RESULT:");

    // test EnumS to expression
    TMResultS tmRsltS(TM_NOTEST);
    BasicVarToOutputExpr(tmRsltS, expr);
    CHECK_EQUAL("TM_RESULT:TM_NOTEST", expr.GetValue(NATURAL_FORMAT));

    TMResultM tmRsltM;
    tmRsltM[SITE_1] = TM_PASS;
    tmRsltM[SITE_2] = TM_FAIL;
    tmRsltM[SITE_3] = TM_NOTEST;
    tmRsltM[SITE_4] = TM_PARAM_FAIL;
    tmRsltM[SITE_5] = TM_REPAIRABLE;

    // test EnumM to expression
    BasicVarToOutputExpr(tmRsltM, expr);
    CHECK_EQUAL("TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_NOTEST,TM_RESULT:TM_PARAM_FAIL,TM_RESULT:TM_REPAIRABLE", expr.DisplayCell(ev_ShowMultiValue));
}

TEST_FIXTURE(MyExprFixture, EnumArray2Expr)
{
    ExprType enumType("TM_RESULT:");
    ExprType intType(EXPR_INTEGER);
    ExprType arrType;
    arrType.SetIndirectType(enumType);
    arrType.SetArrayIndexType(intType);

    expr.JamType(arrType);

    const int   size = 6;
    TMResultS1D tmRsltS1D1(size);
    tmRsltS1D1[0] = TM_REPAIRABLE;
    tmRsltS1D1[1] = TM_NOTEST;
    tmRsltS1D1[2] = TM_FAIL;
    tmRsltS1D1[3] = TM_PASS;
    tmRsltS1D1[4] = TM_TIMEOUT;
    tmRsltS1D1[5] = TM_PARAM_FAIL;

    TMResultS1D tmRsltS1D2(size);
    tmRsltS1D2[0] = TM_PASS;
    tmRsltS1D2[1] = TM_FAIL;
    tmRsltS1D2[2] = TM_NOTEST;
    tmRsltS1D2[3] = TM_PARAM_FAIL;
    tmRsltS1D2[4] = TM_REPAIRABLE;
    tmRsltS1D2[5] = TM_TIMEOUT;

    int expected1[size];
    int expected2[size];
    for (int i = 0; i < size; i++)
    {
        expected1[i] = tmRsltS1D1[i];
        expected2[i] = tmRsltS1D2[i];
    }

    // test EnumS1D to expression
    BasicVarToOutputExpr(tmRsltS1D1, expr);

    ev_ArrayId aid = expr.GetArrayId();
    CHECK(aid.IsValid());
    CHECK_EQUAL(size, aid.GetNumPoints());
    const int* arr = aid.GetIntArray();
    CHECK_ARRAY_EQUAL(expected1, arr, size);

    TMResultM1D tmRsltM1D(size);
    tmRsltM1D[SITE_1] = tmRsltS1D1;
    tmRsltM1D[SITE_2] = tmRsltS1D2;
    tmRsltM1D[SITE_3] = tmRsltS1D1;
    tmRsltM1D[SITE_4] = tmRsltS1D2;
    tmRsltM1D[SITE_5] = tmRsltS1D1;

    // test EnumM1D to expression
    BasicVarToOutputExpr(tmRsltM1D, expr);
    aid = expr.GetArrayId();
    CHECK(aid.IsValid());
    CHECK_EQUAL(size, aid.GetNumPoints());

    const ev_SiteNumber* siteList = EV_CURTP->GetLoadedSites().GetSiteList();
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++)
    {
        if (siteIndex == 1 || siteIndex == 3)
            CHECK_ARRAY_EQUAL(expected2, aid.GetIntArray(siteList[siteIndex]), size);
        else
            CHECK_ARRAY_EQUAL(expected1, aid.GetIntArray(siteList[siteIndex]), size);
    }
}


TEST(Expr2Enum)
{
    // test expr to EnumS
    Expr expr;
    expr.Change("TM_RESULT:TM_PARAM_FAIL");
    TMResultS tmRsltS;
    ExprToBasicVar(expr, tmRsltS, &typeid(TM_RESULT));
    CHECK_EQUAL(TM_PARAM_FAIL, tmRsltS.GetIntVal());


    // test expr to EnumM
    expr.Change("Site(TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_NOTEST,TM_RESULT:TM_PARAM_FAIL,TM_RESULT:TM_REPAIRABLE)");
    TMResultM tmRsltM;
    ExprToBasicVar(expr, tmRsltM, &typeid(TM_RESULT));
    CHECK_EQUAL(TM_PASS, tmRsltM[SITE_1].GetIntVal());
    CHECK_EQUAL(TM_FAIL, tmRsltM[SITE_2].GetIntVal());
    CHECK_EQUAL(TM_NOTEST, tmRsltM[SITE_3].GetIntVal());
    CHECK_EQUAL(TM_PARAM_FAIL, tmRsltM[SITE_4].GetIntVal());
    CHECK_EQUAL(TM_REPAIRABLE, tmRsltM[SITE_5].GetIntVal());
}

TEST(Expr2EnumArray)
{
    EV_TestProg* prog     = EV_GetTestProgPtr(0);
    Expr*        exprArr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "EnumArr1");
    exprArr1->Change("Array(TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_NOTEST,TM_RESULT:TM_PARAM_FAIL,TM_RESULT:TM_REPAIRABLE,TM_RESULT:TM_TIMEOUT)");
    Expr* exprArr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "EnumArr2");
    exprArr2->Change("Array(TM_RESULT:TM_REPAIRABLE,TM_RESULT:TM_NOTEST,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_TIMEOUT,TM_RESULT:TM_PARAM_FAIL)");

    // test expr array to EnumS1D and EnumSL
    TMResultS1D tmRsltS1D;
    ExprToBasicVar(*exprArr1, tmRsltS1D, &typeid(TM_RESULT));
    CHECK_EQUAL(TM_PASS, tmRsltS1D[0]);
    CHECK_EQUAL(TM_FAIL, tmRsltS1D[1]);
    CHECK_EQUAL(TM_NOTEST, tmRsltS1D[2]);
    CHECK_EQUAL(TM_PARAM_FAIL, tmRsltS1D[3]);
    CHECK_EQUAL(TM_REPAIRABLE, tmRsltS1D[4]);
    CHECK_EQUAL(TM_TIMEOUT, tmRsltS1D[5]);

    EnumSL<TM_RESULT> tmRsltSL;
    ExprToBasicVar(*exprArr1, tmRsltSL, &typeid(TM_RESULT));
    CHECK_EQUAL(TM_PASS, tmRsltSL[0]);
    CHECK_EQUAL(TM_FAIL, tmRsltSL[1]);
    CHECK_EQUAL(TM_NOTEST, tmRsltSL[2]);
    CHECK_EQUAL(TM_PARAM_FAIL, tmRsltSL[3]);
    CHECK_EQUAL(TM_REPAIRABLE, tmRsltSL[4]);
    CHECK_EQUAL(TM_TIMEOUT, tmRsltSL[5]);

    // EnumS2D
    Expr               expr2d("Array(evTP.EnumArr1, evTP.EnumArr2)");
    EnumS2D<TM_RESULT> tmRsltS2D;
    ExprToBasicVar(expr2d, tmRsltS2D, &typeid(TM_RESULT));
    CHECK_EQUAL(TM_PASS, tmRsltS2D[0][0]);
    CHECK_EQUAL(TM_FAIL, tmRsltS2D[0][1]);
    CHECK_EQUAL(TM_NOTEST, tmRsltS2D[0][2]);
    CHECK_EQUAL(TM_PARAM_FAIL, tmRsltS2D[0][3]);
    CHECK_EQUAL(TM_REPAIRABLE, tmRsltS2D[0][4]);
    CHECK_EQUAL(TM_TIMEOUT, tmRsltS2D[0][5]);
    CHECK_EQUAL(TM_REPAIRABLE, tmRsltS2D[1][0]);
    CHECK_EQUAL(TM_NOTEST, tmRsltS2D[1][1]);
    CHECK_EQUAL(TM_FAIL, tmRsltS2D[1][2]);
    CHECK_EQUAL(TM_PASS, tmRsltS2D[1][3]);
    CHECK_EQUAL(TM_TIMEOUT, tmRsltS2D[1][4]);
    CHECK_EQUAL(TM_PARAM_FAIL, tmRsltS2D[1][5]);


    // test expr array to EnumM1D, EnumM2D and EnumML
    Expr expr;
    expr.Change("Site(evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1)");
    TMResultM1D tmRsltM1D;
    ExprToBasicVar(expr, tmRsltM1D, &typeid(TM_RESULT));
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        if (fmod((double)(*site), (double)2) == 0)
        {
            CHECK_EQUAL(TM_REPAIRABLE, tmRsltM1D[*site][0]);
            CHECK_EQUAL(TM_NOTEST, tmRsltM1D[*site][1]);
            CHECK_EQUAL(TM_FAIL, tmRsltM1D[*site][2]);
            CHECK_EQUAL(TM_PASS, tmRsltM1D[*site][3]);
            CHECK_EQUAL(TM_TIMEOUT, tmRsltM1D[*site][4]);
            CHECK_EQUAL(TM_PARAM_FAIL, tmRsltM1D[*site][5]);
        }
        else
        {
            CHECK_EQUAL(TM_PASS, tmRsltM1D[*site][0]);
            CHECK_EQUAL(TM_FAIL, tmRsltM1D[*site][1]);
            CHECK_EQUAL(TM_NOTEST, tmRsltM1D[*site][2]);
            CHECK_EQUAL(TM_PARAM_FAIL, tmRsltM1D[*site][3]);
            CHECK_EQUAL(TM_REPAIRABLE, tmRsltM1D[*site][4]);
            CHECK_EQUAL(TM_TIMEOUT, tmRsltM1D[*site][5]);
        }
    }

    Expr               exprM2D("Array(Site(evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1),Site(evTP.EnumArr2, evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1, evTP.EnumArr2))");
    EnumM2D<TM_RESULT> tmRsltM2D;
    ExprToBasicVar(exprM2D, tmRsltM2D, &typeid(TM_RESULT));
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        EnumS2DRef<TM_RESULT> s2d = tmRsltM2D[*site];
        for (int i = 0; i < 2; i++)
        {
            if ((i == 0 && fmod((double)(*site), (double)2) == 0) || (i == 1 && fmod((double)(*site), (double)2) != 0))
            {
                CHECK_EQUAL(TM_REPAIRABLE, s2d[i][0]);
                CHECK_EQUAL(TM_NOTEST, s2d[i][1]);
                CHECK_EQUAL(TM_FAIL, s2d[i][2]);
                CHECK_EQUAL(TM_PASS, s2d[i][3]);
                CHECK_EQUAL(TM_TIMEOUT, s2d[i][4]);
                CHECK_EQUAL(TM_PARAM_FAIL, s2d[i][5]);
            }
            else
            {
                CHECK_EQUAL(TM_PASS, s2d[i][0]);
                CHECK_EQUAL(TM_FAIL, s2d[i][1]);
                CHECK_EQUAL(TM_NOTEST, s2d[i][2]);
                CHECK_EQUAL(TM_PARAM_FAIL, s2d[i][3]);
                CHECK_EQUAL(TM_REPAIRABLE, s2d[i][4]);
                CHECK_EQUAL(TM_TIMEOUT, s2d[i][5]);
            }
        }
    }

    Expr               exprM3D("Array(Array(Site(evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1),Site(evTP.EnumArr2, evTP.EnumArr1, evTP.EnumArr2, evTP.EnumArr1, evTP.EnumArr2)))");
    EnumM3D<TM_RESULT> tmRsltM3D;
    ExprToBasicVar(exprM3D, tmRsltM3D, &typeid(TM_RESULT));
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        EnumS3DRef<TM_RESULT> s3d = tmRsltM3D[*site];
        for (int i = 0; i < 2; i++)
        {
            if ((i == 0 && fmod((double)(*site), (double)2) == 0) || (i == 1 && fmod((double)(*site), (double)2) != 0))
            {
                CHECK_EQUAL(TM_REPAIRABLE, s3d[0][i][0]);
                CHECK_EQUAL(TM_NOTEST, s3d[0][i][1]);
                CHECK_EQUAL(TM_FAIL, s3d[0][i][2]);
                CHECK_EQUAL(TM_PASS, s3d[0][i][3]);
                CHECK_EQUAL(TM_TIMEOUT, s3d[0][i][4]);
                CHECK_EQUAL(TM_PARAM_FAIL, s3d[0][i][5]);
            }
            else
            {
                CHECK_EQUAL(TM_PASS, s3d[0][i][0]);
                CHECK_EQUAL(TM_FAIL, s3d[0][i][1]);
                CHECK_EQUAL(TM_NOTEST, s3d[0][i][2]);
                CHECK_EQUAL(TM_PARAM_FAIL, s3d[0][i][3]);
                CHECK_EQUAL(TM_REPAIRABLE, s3d[0][i][4]);
                CHECK_EQUAL(TM_TIMEOUT, s3d[0][i][5]);
            }
        }
    }

    EnumML<TM_RESULT> tmRsltML;
    ExprToBasicVar(expr, tmRsltML, &typeid(TM_RESULT));
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        if (fmod((double)(*site), (double)2) == 0)
        {
            CHECK_EQUAL(TM_REPAIRABLE, tmRsltML[*site][0]);
            CHECK_EQUAL(TM_NOTEST, tmRsltML[*site][1]);
            CHECK_EQUAL(TM_FAIL, tmRsltML[*site][2]);
            CHECK_EQUAL(TM_PASS, tmRsltML[*site][3]);
            CHECK_EQUAL(TM_TIMEOUT, tmRsltML[*site][4]);
            CHECK_EQUAL(TM_PARAM_FAIL, tmRsltML[*site][5]);
        }
        else
        {
            CHECK_EQUAL(TM_PASS, tmRsltML[*site][0]);
            CHECK_EQUAL(TM_FAIL, tmRsltML[*site][1]);
            CHECK_EQUAL(TM_NOTEST, tmRsltML[*site][2]);
            CHECK_EQUAL(TM_PARAM_FAIL, tmRsltML[*site][3]);
            CHECK_EQUAL(TM_REPAIRABLE, tmRsltML[*site][4]);
            CHECK_EQUAL(TM_TIMEOUT, tmRsltML[*site][5]);
        }
    }
}


/////////////////////////////////////////////////////////////
//
//     ARRAYS...
//

template <SV_TYPE TYPE>
struct ExprString;
template <>
struct ExprString<SV_UINT>
{
    static const char* value() { return "UNSIGNED"; }
};
template <>
struct ExprString<SV_INT>
{
    static const char* value() { return "INTEGER"; }
};
template <>
struct ExprString<SV_FLOAT>
{
    static const char* value() { return "SCALAR"; }
};
template <>
struct ExprString<SV_BOOL>
{
    static const char* value() { return "BOOLEAN"; }
};

template <SV_TYPE>
struct GetArray;
template <>
struct GetArray<SV_UINT>
{
    static const unsigned* get(ev_ArrayId const& aid) { return aid.GetUnsignedArray(); }
    template <class T1>
    static const unsigned* get(ev_ArrayId const& aid, T1 const& t1) { return aid.GetUnsignedArray(t1); }
    template <class T1, class T2>
    static const unsigned* get(ev_ArrayId const& aid, T1 const& t1, T2 const& t2) { return aid.GetUnsignedArray(t1, t2); }
};
template <>
struct GetArray<SV_INT>
{
    static const int* get(ev_ArrayId const& aid) { return aid.GetIntArray(); }
    template <class T1>
    static const int* get(ev_ArrayId const& aid, T1 const& t1) { return aid.GetIntArray(t1); }
    template <class T1, class T2>
    static const int* get(ev_ArrayId const& aid, T1 const& t1, T2 const& t2) { return aid.GetIntArray(t1, t2); }
};
template <>
struct GetArray<SV_FLOAT>
{
    static const double* get(ev_ArrayId const& aid) { return aid.GetFloatArray(); }
    template <class T1>
    static const double* get(ev_ArrayId const& aid, T1 const& t1) { return aid.GetFloatArray(t1); }
    template <class T1, class T2>
    static const double* get(ev_ArrayId const& aid, T1 const& t1, T2 const& t2) { return aid.GetFloatArray(t1, t2); }
};
template <>
struct GetArray<SV_BOOL>
{
    static const int* get(ev_ArrayId const& aid) { return aid.GetIntArray(); }
    template <class T1>
    static const int* get(ev_ArrayId const& aid, T1 const& t1) { return aid.GetIntArray(t1); }
    template <class T1, class T2>
    static const int* get(ev_ArrayId const& aid, T1 const& t1, T2 const& t2) { return aid.GetIntArray(t1, t2); }
};

template <SV_TYPE TYPE>
struct TestSML
{
    template <class T, size_t size>
    static void execute(Expr& expr, T const (&expected1)[size], T const (&expected2)[size])
    {
        IMPORT_UT_CONTEXT();
        typedef sv_traits::types<TYPE, SV_LIST_S>  sl_traits;
        typedef sv_traits::types<TYPE, SV_LIST_M>  ml_traits;
        typedef typename sl_traits::external_type  EXT_SL;
        typedef typename ml_traits::external_type  EXT_ML;
        typedef typename sl_traits::reference_type EXT_SLR;
        const ev_SiteNumber*                       siteList = EV_CURTP->GetLoadedSites().GetSiteList();

        // test SL here too (ML is below)
        EXT_SL SL(size);
        EXT_SL SL2(size); // for ML testing below
        for (unsigned i = 0; i < size; i++)
        {
            SL[i]  = expected1[i];
            SL2[i] = expected2[i];
        }
        BasicVarToOutputExpr(SL, expr);
        ev_ArrayId aid = expr.GetArrayId();
        CHECK(aid.IsValid());
        CHECK_EQUAL(size, aid.GetNumPoints());
        T const* arr = GetArray<TYPE>::get(aid);
        CHECK_ARRAY_EQUAL(expected1, arr, size);

        // test UnsignedML
        EXT_ML ML(size);
        for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
        {
            if (*site % 2 == 0)
            {
                ML[*site] = SL;
            }
            else
            {
                ML[*site] = SL2;
            }
        }
        BasicVarToOutputExpr(ML, expr);
        aid = expr.GetArrayId();
        CHECK(aid.IsValid());
        CHECK_EQUAL(size, aid.GetNumPoints());
        for (unsigned siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++)
        {
            T const* expArray = NULL;
            if (siteList[siteIndex] % 2 == 0)
                expArray = expected1;
            else
                expArray = expected2;
            CHECK_ARRAY_EQUAL(expArray, GetArray<TYPE>::get(aid, siteList[siteIndex]), size);
        }

        // now UnsignedML with diff sizes across the sites
        unsigned diffSizes[] = {3, 2, 5, 4, 6};
        unsigned i           = 0;
        EXT_ML   diffSizesML;
        for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site, ++i)
        {
            EXT_SLR  newSL    = diffSizesML[*site];
            unsigned thisSize = diffSizes[i];
            newSL.Resize(thisSize);
            for (unsigned j = 0; j < thisSize; j++)
                newSL[j] = i + j;
        }
        BasicVarToOutputExpr(diffSizesML, expr);
        aid = expr.GetArrayId();
        CHECK(aid.IsValid());
        for (unsigned st = 1; st <= 5; st++)
        {
            CHECK_EQUAL(diffSizes[st - 1], aid.GetNumPointsInSite(st));
            arr = GetArray<TYPE>::get(aid, st);
            for (unsigned j = 0; j < diffSizes[st - 1]; j++)
                CHECK_EQUAL(st + j - 1, arr[j]);
        }

        EXT_ML diffSizes2ML;
        ExprToBasicVar(expr, diffSizes2ML);
        i = 0;
        for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site, ++i)
        {
            EXT_SLR newSL = diffSizes2ML[*site];
            CHECK_EQUAL(diffSizes[i], newSL.GetSize());
            for (unsigned j = 0; j < diffSizes[i]; j++)
                CHECK_EQUAL(i + j, newSL[j]);
        }
    }
};
// Bool has no SL/ML class
template <>
struct TestSML<SV_BOOL>
{
    template <class T, size_t size>
    static void execute(Expr& expr, T const (&expected1)[size], T const (&expected2)[size]) {}
};


template <SV_TYPE TYPE, class T, size_t size>
void TestSM1D(Expr& expr, T const (&expected1)[size], T const (&expected2)[size])
{
    IMPORT_UT_CONTEXT();
    typedef sv_traits::types<TYPE, SV_ARRAY_S1D> s1d_traits;
    typedef sv_traits::types<TYPE, SV_ARRAY_M1D> m1d_traits;
    typedef sv_traits::types<TYPE, SV_ARRAY_S2D> s2d_traits;
    typedef sv_traits::types<TYPE, SV_ARRAY_M2D> m2d_traits;
    typedef sv_traits::types<TYPE, SV_ARRAY_S3D> s3d_traits;
    typedef sv_traits::types<TYPE, SV_ARRAY_M3D> m3d_traits;
    typedef typename s1d_traits::external_type   EXT_S1D;
    typedef typename m1d_traits::external_type   EXT_M1D;
    typedef typename s2d_traits::external_type   EXT_S2D;
    typedef typename m2d_traits::external_type   EXT_M2D;
    typedef typename s3d_traits::external_type   EXT_S3D;
    typedef typename m3d_traits::external_type   EXT_M3D;

    T const*             arr      = NULL;
    const ev_SiteNumber* siteList = EV_CURTP->GetLoadedSites().GetSiteList();
    std::string          jamType  = ExprString<TYPE>::value();

    // two unsigned 1D arrays corresponding to primitive unsigned arrays above
    // one is used to test UnsignedS1D to expr below,
    // the other is used to initialize other arrays
    EXT_S1D S1D1(size);
    EXT_S1D S1D2(size);
    for (int i = 0; i < size; i++)
    {
        S1D1[i] = expected1[i];
        S1D2[i] = expected2[i];
    }

    jamType += "[INTEGER]";
    expr.JamType(jamType.c_str());

    TestSML<TYPE>::execute(expr, expected1, expected2);

    // test UnsignedS1D to Expr
    BasicVarToOutputExpr(S1D1, expr);
    ev_ArrayId aid = expr.GetArrayId();
    CHECK(aid.IsValid());
    CHECK_EQUAL(size, aid.GetNumPoints());
    arr = GetArray<TYPE>::get(aid);
    CHECK(arr != NULL);
    if (arr != NULL)
        CHECK_ARRAY_EQUAL(expected1, arr, size);

    // two M1D arrays, initialize values of each site from the two S1D
    // arrays above one of these is used to test M1D to expr, the other is used
    // to initialize the M2D below
    EXT_M1D M1D1(size);
    EXT_M1D M1D2(size);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        // alternate the 2 S1D arrays over the sites
        if ((*site) % 2 == 0)
        {
            M1D1[*site] = S1D1;
            M1D2[*site] = S1D2;
        }
        else
        {
            M1D1[*site] = S1D2;
            M1D2[*site] = S1D1;
        }
    }

    // test M1D to expr
    BasicVarToOutputExpr(M1D1, expr);
    aid = expr.GetArrayId();
    CHECK(aid.IsValid());
    CHECK_EQUAL(size, aid.GetNumPoints());
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++)
    {
        T const* expArray = NULL;
        if (siteList[siteIndex] % 2 == 0)
            expArray = expected1;
        else
            expArray = expected2;

        arr = GetArray<TYPE>::get(aid, siteList[siteIndex]);
        CHECK(arr != NULL);
        if (arr != NULL)
            CHECK_ARRAY_EQUAL(expArray, arr, size);
    }


    // Make two S2D array using S1D arrays to initialize the values
    // the first is used to test S2D to expr
    // the second is used to initialize M2D below
    int     dim1 = 2;
    EXT_S2D S2D1(dim1, size);
    S2D1[0] = S1D1;
    S2D1[1] = S1D2;
    EXT_S2D S2D2(dim1, size);
    S2D2[0] = S1D2;
    S2D2[1] = S1D1;

    // test S2D to expr
    jamType += "[INTEGER]";
    expr.JamType(jamType.c_str());
    BasicVarToOutputExpr(S2D1, expr);
    aid = expr.GetArrayId();
    CHECK(aid.IsValid());
    CHECK_EQUAL(size * dim1, aid.GetNumPoints());
    arr = GetArray<TYPE>::get(aid, ev_ArrayCoordinate(0));
    CHECK(arr != NULL);
    if (arr != NULL)
        CHECK_ARRAY_EQUAL(expected1, arr, size);
    arr = GetArray<TYPE>::get(aid, ev_ArrayCoordinate(1));
    CHECK(arr != NULL);
    if (arr != NULL)
        CHECK_ARRAY_EQUAL(expected2, arr, size);

    // test M2D to expr
    EXT_M2D M2D(dim1, size);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        // alternate the 2 IntS2D arrays over the sites
        if (*site % 2 == 0)
        {
            M2D[*site] = S2D1;
        }
        else
        {
            M2D[*site] = S2D2;
        }
    }
    BasicVarToOutputExpr(M2D, expr);
    aid = expr.GetArrayId();
    CHECK(aid.IsValid());
    CHECK_EQUAL(size * dim1, aid.GetNumPoints());
    for (int i = 0; i < 2; i++)
        for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++)
        {
            T const* expArray;
            if (siteList[siteIndex] % 2 == 0)
            {
                if (i == 0)
                    expArray = expected1;
                else
                    expArray = expected2;
            }
            else
            {
                if (i == 0)
                    expArray = expected2;
                else
                    expArray = expected1;
            }
            arr = GetArray<TYPE>::get(aid, ev_ArrayCoordinate(i), siteList[siteIndex]);
            CHECK(arr != NULL);
            if (arr != NULL)
                CHECK_ARRAY_EQUAL(expArray, arr, size);
        }


    // 3D:


    // Make two S3D array using S2D arrays to initialize the values
    // the first is used to test S3D to expr
    // the second is used to initialize M3D below
    int     dim2 = 2;
    EXT_S3D S3D1(dim2, dim1, size);
    S3D1[0] = S2D1;
    S3D1[1] = S2D2;
    EXT_S3D S3D2(dim2, dim1, size);
    S3D2[0] = S2D2;
    S3D2[1] = S2D1;

    // test S3D to expr
    jamType += "[INTEGER]";
    expr.JamType(jamType.c_str());
    BasicVarToOutputExpr(S3D1, expr);
    aid = expr.GetArrayId();
    CHECK(aid.IsValid());
    CHECK_EQUAL(size * dim1 * dim2, aid.GetNumPoints());
    arr = GetArray<TYPE>::get(aid, ev_ArrayCoordinate(0, 0));
    CHECK(arr != NULL);
    if (arr != NULL)
        CHECK_ARRAY_EQUAL(expected1, arr, size);
    arr = GetArray<TYPE>::get(aid, ev_ArrayCoordinate(1, 0));
    CHECK(arr != NULL);
    if (arr != NULL)
        CHECK_ARRAY_EQUAL(expected2, arr, size);

    // test M3D to expr
    EXT_M3D M3D(dim2, dim1, size);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        // alternate the 2 S3D arrays over the sites
        if (*site % 2 == 0)
        {
            M3D[*site] = S3D1;
        }
        else
        {
            M3D[*site] = S3D2;
        }
    }
    BasicVarToOutputExpr(M3D, expr);
    aid = expr.GetArrayId();
    CHECK(aid.IsValid());
    CHECK_EQUAL(size * dim1 * dim2, aid.GetNumPoints());
    for (int i = 0; i < 2; i++)
        for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++)
        {
            T const* expArray;
            if (siteList[siteIndex] % 2 == 0)
            {
                if (i == 0)
                    expArray = expected1;
                else
                    expArray = expected2;
            }
            else
            {
                if (i == 0)
                    expArray = expected2;
                else
                    expArray = expected1;
            }
            arr = GetArray<TYPE>::get(aid, ev_ArrayCoordinate(i, 0), siteList[siteIndex]);
            CHECK(arr != NULL);
            if (arr != NULL)
                CHECK_ARRAY_EQUAL(expArray, arr, size);
        }
}

TEST_FIXTURE(MyExprFixture, UnsignedArraysToExpr)
{
    const int  size = 10;
    unsigned32 expected1[size];
    unsigned32 expected2[size];
    unsigned32 bigVal = 3294967200U;
    for (unsigned i = 0; i < size; i++)
    {
        expected1[i] = bigVal + i;
        expected2[i] = bigVal + (i * 10);
    }

    TestSM1D<SV_UINT>(expr, expected1, expected2);
    // I looked at this and it looks good
    //aid.DebugDump();
}

TEST(ExprToUnsignedArrays)
{
    // two primitive unsigned arrays for use to initialize and compare values
    const int  size = 10;
    unsigned32 expected1[size];
    unsigned32 expected2[size];
    unsigned32 bigVal = 3294967200U;
    for (unsigned i = 0; i < size; i++)
    {
        expected1[i] = bigVal + i;
        expected2[i] = bigVal + (i * 10);
    }

    // put same values as expected 1 and 2 into UArr1 and UArr2
    EV_TestProg* prog     = EV_GetTestProgPtr(0);
    Expr*        exprArr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "UArr1");
    exprArr1->Change("UnsignedArray(3294967200,3294967201,3294967202,3294967203,3294967204,3294967205,3294967206,3294967207,3294967208,3294967209)");
    Expr* exprArr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "UArr2");
    exprArr2->Change("UnsignedArray(3294967200,3294967210,3294967220,3294967230,3294967240,3294967250,3294967260,3294967270,3294967280,3294967290)");

    // test expr-->UnsignedS1D
    UnsignedS1D uS1D;
    ExprToBasicVar(*exprArr1, uS1D, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], uS1D[i]);

    // make 2D expr unsigned from 1D arrays above
    Expr* exprArrS2D1 = prog->CreateGlobalExpr(BASE_SHMINFO, "UArrS2D1");
    exprArrS2D1->Change("Array(evTP.UArr1, evTP.UArr2)");
    Expr* exprArrS2D2 = prog->CreateGlobalExpr(BASE_SHMINFO, "UArrS2D2");
    exprArrS2D2->Change("Array(evTP.UArr2, evTP.UArr1)");

    //exprArrS2D1->GetArrayId().DebugDump();

    // test expr-->UnsignedS2D
    UnsignedS2D uS2D;
    ExprToBasicVar(*exprArrS2D1, uS2D, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], uS2D[0][i]);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected2[i], uS2D[1][i]);

    // make 3D expr unsigned from 2D arrays above
    Expr* exprArrS3D1 = prog->CreateGlobalExpr(BASE_SHMINFO, "UArrS3D1");
    exprArrS3D1->Change("Array(evTP.UArrS2D1, evTP.UArrS2D2)");
    Expr* exprArrS3D2 = prog->CreateGlobalExpr(BASE_SHMINFO, "UArrS3D2");
    exprArrS3D2->Change("Array(evTP.UArrS2D2, evTP.UArrS2D1)");

    // test expr-->UnsignedS3D
    UnsignedS3D uS3D;
    ExprToBasicVar(*exprArrS3D1, uS3D, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], uS3D[0][0][i]);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected2[i], uS3D[1][0][i]);

    // Make unsigned multi-site array and test expr-->UnsignedM1D
    Expr*       expr = new (BASE_SHMINFO) Expr("Site(evTP.UArr2,evTP.UArr1,evTP.UArr2,evTP.UArr1,evTP.UArr2)");
    UnsignedM1D uM1D;
    ExprToBasicVar(*expr, uM1D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
        for (int i = 0; i < size; i++)
            // Note that uM1D[*site] gives me an UnsignedS1D
            if (fmod((double)(*site), (double)2) == 0)
                CHECK_EQUAL(expected1[i], uM1D[*site][i]);
            else
                CHECK_EQUAL(expected2[i], uM1D[*site][i]);

    // expr-->UnsignedM2D test
    expr->Change("Site(evTP.UArrS2D2, evTP.UArrS2D1, evTP.UArrS2D2, evTP.UArrS2D1, evTP.UArrS2D2)");
    UnsignedM2D uM2D;
    ExprToBasicVar(*expr, uM2D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        UnsignedS2DRef uS2D = uM2D[*site];
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < size; j++)
                // Note that uM2D[*site] gives me an UnsignedS2D
                if (fmod((double)(*site), (double)2) == 0)
                {
                    if (i == 0)
                        CHECK_EQUAL(expected1[j], uS2D[i][j]);
                    else
                        CHECK_EQUAL(expected2[j], uS2D[i][j]);
                }
                else
                {
                    if (i == 0)
                        CHECK_EQUAL(expected2[j], uS2D[i][j]);
                    else
                        CHECK_EQUAL(expected1[j], uS2D[i][j]);
                }
    }

    // expr-->UnsignedM3D test
    expr->Change("Site(evTP.UArrS3D2, evTP.UArrS3D1, evTP.UArrS3D2, evTP.UArrS3D1, evTP.UArrS3D2)");
    UnsignedM3D uM3D;
    ExprToBasicVar(*expr, uM3D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        UnsignedS3DRef uS3D = uM3D[*site];
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                for (int k = 0; k < size; k++)
                    // Note that uM3D[*site] gives me an UnsignedS3D
                    if (fmod((double)(*site), (double)2) == 0)
                    {
                        if (i == j)
                            CHECK_EQUAL(expected1[k], uS3D[i][j][k]);
                        else
                            CHECK_EQUAL(expected2[k], uS3D[i][j][k]);
                    }
                    else
                    {
                        if (i == j)
                            CHECK_EQUAL(expected2[k], uS3D[i][j][k]);
                        else
                            CHECK_EQUAL(expected1[k], uS3D[i][j][k]);
                    }
    }

    delete expr;
}

TEST_FIXTURE(MyExprFixture, IntArraysToExpr)
{
    // two primitive int arrays for use to initialize and compare values
    const int size = 10;
    int       expected1[size];
    int       expected2[size];
    for (int i = 0; i < size; i++)
    {
        expected1[i] = i * 2;
        expected2[i] = i * i;
    }
    TestSM1D<SV_INT>(expr, expected1, expected2);

    //aid.DebugDump();
}


TEST(ExprToIntArrays)
{
    // two primitive int arrays for use to initialize and compare values
    const int size = 10;
    int       expected1[size];
    int       expected2[size];
    for (int i = 0; i < size; i++)
    {
        expected1[i] = i * 2;
        expected2[i] = i * i;
    }

    // put same values as expected 1 and 2 into IntArr1 and IntArr2
    EV_TestProg* prog     = EV_GetTestProgPtr(0);
    Expr*        exprArr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArr1");
    exprArr1->Change("IntArray(0, 2, 4, 6, 8, 10, 12, 14, 16, 18)");
    Expr* exprArr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArr2");
    exprArr2->Change("IntArray(0, 1, 4, 9, 16, 25, 36, 49, 64, 81)");

    IntS1D intS1D;
    ExprToBasicVar(*exprArr1, intS1D, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], intS1D[i]);

    Expr* exprArrS2D1 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArrS2D1");
    exprArrS2D1->Change("Array(evTP.IntArr1, evTP.IntArr2)");
    Expr* exprArrS2D2 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArrS2D2");
    exprArrS2D2->Change("Array(evTP.IntArr2, evTP.IntArr1)");

    // make 3D expr unsigned from 2D arrays above
    Expr* exprArrS3D1 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArrS3D1");
    exprArrS3D1->Change("Array(evTP.IntArrS2D1, evTP.IntArrS2D2)");
    Expr* exprArrS3D2 = prog->CreateGlobalExpr(BASE_SHMINFO, "IntArrS3D2");
    exprArrS3D2->Change("Array(evTP.IntArrS2D2, evTP.IntArrS2D1)");

    // Do IntSL testing here - note that I am not testing the float or unsigned,
    // versions of SL because the SL translation for all of these uses the same code as
    // their corresponding S1D (and ditto for ML/M1D), so if it works for one of these
    // it will work for everything.
    // Note that there is no Bool[S/M]L and the enums are tested in the enum test above.
    IntSL intSL;
    ExprToBasicVar(*exprArr1, intSL, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], intSL[i]);

    IntS2D intS2D;
    ExprToBasicVar(*exprArrS2D1, intS2D, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], intS2D[0][i]);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected2[i], intS2D[1][i]);

    Expr*  expr = new (BASE_SHMINFO) Expr("Site(evTP.IntArr2,evTP.IntArr1,evTP.IntArr2,evTP.IntArr1,evTP.IntArr2)");
    IntM1D intM1D;
    ExprToBasicVar(*expr, intM1D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
        for (int i = 0; i < size; i++)
            // Note that intM1D[*site] gives me an IntS1D
            if (fmod((double)(*site), (double)2) == 0)
                CHECK_EQUAL(expected1[i], intM1D[*site][i]);
            else
                CHECK_EQUAL(expected2[i], intM1D[*site][i]);

    IntML intML;
    ExprToBasicVar(*expr, intML, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
        for (int i = 0; i < size; i++)
            if (fmod((double)(*site), (double)2) == 0)
                CHECK_EQUAL(expected1[i], intML[*site][i]);
            else
                CHECK_EQUAL(expected2[i], intML[*site][i]);

    expr->Change("Site(evTP.IntArrS2D2, evTP.IntArrS2D1, evTP.IntArrS2D2, evTP.IntArrS2D1, evTP.IntArrS2D2)");
    IntM2D intM2D;
    ExprToBasicVar(*expr, intM2D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        IntS2DRef iS2D = intM2D[*site];
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < size; j++)
                // Note that intM2D[*site] gives me an IntS2D
                if (fmod((double)(*site), (double)2) == 0)
                {
                    if (i == 0)
                        CHECK_EQUAL(expected1[j], iS2D[i][j]);
                    else
                        CHECK_EQUAL(expected2[j], iS2D[i][j]);
                }
                else
                {
                    if (i == 0)
                        CHECK_EQUAL(expected2[j], iS2D[i][j]);
                    else
                        CHECK_EQUAL(expected1[j], iS2D[i][j]);
                }
    }

    // test expr-->IntS3D
    IntS3D iS3D;
    ExprToBasicVar(*exprArrS3D1, iS3D, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], iS3D[0][0][i]);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected2[i], iS3D[1][0][i]);

    // expr-->IntM3D test
    expr->Change("Site(evTP.IntArrS3D2, evTP.IntArrS3D1, evTP.IntArrS3D2, evTP.IntArrS3D1, evTP.IntArrS3D2)");
    IntM3D iM3D;
    ExprToBasicVar(*expr, iM3D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        IntS3DRef iS3D = iM3D[*site];
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                for (int k = 0; k < size; k++)
                    // Note that iM3D[*site] gives me an IntS3D
                    if (fmod((double)(*site), (double)2) == 0)
                    {
                        if (i == j)
                            CHECK_EQUAL(expected1[k], iS3D[i][j][k]);
                        else
                            CHECK_EQUAL(expected2[k], iS3D[i][j][k]);
                    }
                    else
                    {
                        if (i == j)
                            CHECK_EQUAL(expected2[k], iS3D[i][j][k]);
                        else
                            CHECK_EQUAL(expected1[k], iS3D[i][j][k]);
                    }
    }

    delete expr;
}


TEST_FIXTURE(MyExprFixture, FloatArraysToExpr)
{
    //expr.JamType("SCALAR[INTEGER]");

    const int     size = 10;
    ev_ArrayFloat expected1[size];
    ev_ArrayFloat expected2[size];
    for (int i = 0; i < size; i++)
    {
        expected1[i] = i * 2.1;
        expected2[i] = i * i;
    }

    TestSM1D<SV_FLOAT>(expr, expected1, expected2);
}


TEST(ExprToFloatArrays)
{
    // two primitive float arrays for use to initialize and compare values
    const int     size = 10;
    ev_ArrayFloat expected1[size];
    ev_ArrayFloat expected2[size];
    for (int i = 0; i < size; i++)
    {
        //expected1[i] = i * 2.1;
        expected2[i] = i * i;
    }
    // When this went to doubles there's a slight difference between entering the
    // number and computing it like I did above. So just type it in below.
    expected1[0] = 0;
    expected1[1] = 2.1;
    expected1[2] = 4.2;
    expected1[3] = 6.3;
    expected1[4] = 8.4;
    expected1[5] = 10.5;
    expected1[6] = 12.6;
    expected1[7] = 14.7;
    expected1[8] = 16.8;
    expected1[9] = 18.9;


    // put same values as expected 1 and 2 into Arr1 and Arr2
    EV_TestProg* prog     = EV_GetTestProgPtr(0);
    Expr*        exprArr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "FloatArr1");
    exprArr1->Change("Array(0, 2.1, 4.2, 6.3, 8.4, 10.5, 12.6, 14.7, 16.8, 18.9)");
    Expr* exprArr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "FloatArr2");
    exprArr2->Change("Array(0, 1, 4, 9, 16, 25, 36, 49, 64, 81)");

    FloatS1D floatS1D;
    ExprToBasicVar(*exprArr1, floatS1D, NULL);
    for (int i = 0; i < size; i++)
    {
        CHECK_EQUAL(expected1[i], floatS1D[i]);
        //if (isDumpDebug())
        //  printf("exp = %.18f, got = %.18f\n", expected1[i], floatS1D[i]);
    }

    Expr* exprArrS2D1 = prog->CreateGlobalExpr(BASE_SHMINFO, "FloatArrS2D1");
    exprArrS2D1->Change("Array(evTP.FloatArr1, evTP.FloatArr2)");
    Expr* exprArrS2D2 = prog->CreateGlobalExpr(BASE_SHMINFO, "FloatArrS2D2");
    exprArrS2D2->Change("Array(evTP.FloatArr2, evTP.FloatArr1)");

    // 1st row is expected1, second row is expected2
    FloatS2D floatS2D;
    ExprToBasicVar(*exprArrS2D1, floatS2D, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], floatS2D[0][i]);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected2[i], floatS2D[1][i]);

    Expr*    expr = new (BASE_SHMINFO) Expr("Site(evTP.FloatArr2,evTP.FloatArr1,evTP.FloatArr2,evTP.FloatArr1,evTP.FloatArr2)");
    FloatM1D floatM1D;
    ExprToBasicVar(*expr, floatM1D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
        for (int i = 0; i < size; i++)
            // Note that floatM1D[*site] gives me an IntS1D
            if (fmod((double)(*site), (double)2) == 0)
                CHECK_EQUAL(expected1[i], floatM1D[*site][i]);
            else
                CHECK_EQUAL(expected2[i], floatM1D[*site][i]);

    expr->Change("Site(evTP.FloatArrS2D2, evTP.FloatArrS2D1, evTP.FloatArrS2D2, evTP.FloatArrS2D1, evTP.FloatArrS2D2)");
    FloatM2D floatM2D;
    ExprToBasicVar(*expr, floatM2D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        FloatS2DRef fS2D = floatM2D[*site];
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < size; j++)
                // Note that floatM2D[*site] gives me an FloatS2D
                if (fmod((double)(*site), (double)2) == 0)
                {
                    if (i == 0)
                        CHECK_EQUAL(expected1[j], fS2D[i][j]);
                    else
                        CHECK_EQUAL(expected2[j], fS2D[i][j]);
                }
                else
                {
                    if (i == 0)
                        CHECK_EQUAL(expected2[j], fS2D[i][j]);
                    else
                        CHECK_EQUAL(expected1[j], fS2D[i][j]);
                }
    }

    delete expr;
}


TEST(ExprUnitsToFromFloatUnits)
{
    // Unit Translation EXPR_REAL -> FloatS/M
    Expr   fiveVolts("5V");
    FloatS floatS;
    ExprToBasicVar(fiveVolts, floatS, NULL);
    CHECK_EQUAL("V", (const char*)floatS.GetUnits());

    // Unit translation 1D-Array->FloatS1D
    EV_TestProg* prog        = EV_GetTestProgPtr(0);
    Expr*        exprArrS1D1 = prog->CreateGlobalExpr(BASE_SHMINFO, "FAS1D1");
    exprArrS1D1->Change("Array(1V, 2V, 3V, 4V, 5V)");
    FloatS1D floatS1D;
    ExprToBasicVar(*exprArrS1D1, floatS1D, NULL);
    CHECK_EQUAL("V", (const char*)floatS1D.GetUnits());

    FloatSL floatSL;
    ExprToBasicVar(*exprArrS1D1, floatSL, NULL);
    CHECK_EQUAL("V", (const char*)floatSL.GetUnits());

    // Unit translation 2D-Array->FloatS1D
    Expr* exprArrS2D = prog->CreateGlobalExpr(BASE_SHMINFO, "FAS2D1");
    exprArrS2D->Change("Array(Array(1A, 2A, 3A), Array(4A, 5A, 6A))");
    FloatS2D floatS2D;
    ExprToBasicVar(*exprArrS2D, floatS2D, NULL);
    CHECK_EQUAL("A", (const char*)floatS2D.GetUnits());
    CHECK_EQUAL("A", (const char*)floatS2D[0].GetUnits());
    CHECK_EQUAL("A", (const char*)floatS2D[1].GetUnits());

    // Unit translation 3D-Array->FloatS2D
    Expr* exprArrS3D = prog->CreateGlobalExpr(BASE_SHMINFO, "FAS3D1");
    exprArrS3D->Change("Array(Array(Array(1A, 2A, 3A), Array(4A, 5A, 6A)),Array(Array(7A, 8A, 9A), Array(10A, 11A, 12A)))");
    FloatS3D floatS3D;
    ExprToBasicVar(*exprArrS3D, floatS3D, NULL);
    CHECK_EQUAL("A", (const char*)floatS3D.GetUnits());
    CHECK_EQUAL("A", (const char*)floatS3D[0].GetUnits());
    CHECK_EQUAL("A", (const char*)floatS3D[0][0].GetUnits());
    CHECK_EQUAL("A", (const char*)floatS3D[0][1].GetUnits());
    CHECK_EQUAL("A", (const char*)floatS3D[1].GetUnits());
    CHECK_EQUAL("A", (const char*)floatS3D[1][0].GetUnits());
    CHECK_EQUAL("A", (const char*)floatS3D[1][1].GetUnits());

    // Unit translation multi-1D-Array->FloatM1D
    Expr* exprArrS1D2 = prog->CreateGlobalExpr(BASE_SHMINFO, "FAS1D2");
    exprArrS1D2->Change("Array(10V, 20V, 30V, 40V, 50V)");
    Expr     exprArrM1D("Site(evTP.FAS1D1, evTP.FAS1D2, evTP.FAS1D1, evTP.FAS1D2, evTP.FAS1D1)");
    FloatM1D floatM1D;
    ExprToBasicVar(exprArrM1D, floatM1D, NULL);
    CHECK_EQUAL("V", (const char*)floatM1D.GetUnits());

    FloatML floatML;
    ExprToBasicVar(exprArrM1D, floatML, NULL);
    CHECK_EQUAL("V", (const char*)floatML.GetUnits());


    // Unit translation multi-2D-Array->FloatM2D
    Expr     exprArrM2D("Site(evTP.FAS2D1, evTP.FAS2D1, evTP.FAS2D1, evTP.FAS2D1, evTP.FAS2D1)");
    FloatM2D floatM2D;
    ExprToBasicVar(exprArrM2D, floatM2D, NULL);
    CHECK_EQUAL("A", (const char*)floatM2D.GetUnits());

    // Unit translation multi-3D-Array->FloatM2D
    Expr     exprArrM3D("Site(evTP.FAS3D1, evTP.FAS3D1, evTP.FAS3D1, evTP.FAS3D1, evTP.FAS3D1)");
    FloatM3D floatM3D;
    ExprToBasicVar(exprArrM3D, floatM3D, NULL);
    CHECK_EQUAL("A", (const char*)floatM3D.GetUnits());

    // These don't work because of a problem with the FloatM2D::operator[]
    // The code is in place in BasicVarInterface, so when the operator gets fixed this
    // should work
    //CHECK_EQUAL("A", (const char*)floatM2D[0].GetUnits());
    //CHECK_EQUAL("A", (const char*)floatM2D[1].GetUnits());


    //
    // Now test the other direction
    //
    FloatS fiveAmpsS(5);
    fiveAmpsS.SetUnits("A");
    Expr exprOut;
    exprOut.SetOutputExpr();
    exprOut.Change("#");
    exprOut.JamType(EXPR_ANY_REAL);
    BasicVarToOutputExpr(fiveAmpsS, exprOut);
    CHECK_EQUAL("5A", exprOut.GetValue(NATURAL_FORMAT));

    Expr exprArrOut;
    exprArrOut.SetOutputExpr();
    exprArrOut.Change("#");
    exprArrOut.JamType("SCALAR[INTEGER]"); // the default, but the translator should change
                                           // it in this case

    BasicVarToOutputExpr(floatS1D, exprArrOut);
    CHECK_EQUAL("V[INTEGER]", exprArrOut.GetExprType().PrintAnyUnit());


    Expr exprArrOut2;
    exprArrOut2.SetOutputExpr();
    exprArrOut2.Change("#");
    exprArrOut2.JamType("SCALAR[INTEGER]"); // the default, but the translator should change
                                            // it in this case

    BasicVarToOutputExpr(floatSL, exprArrOut2);
    CHECK_EQUAL("V[INTEGER]", exprArrOut2.GetExprType().PrintAnyUnit());
}


TEST_FIXTURE(MyExprFixture, BoolArraysToExpr)
{
    //expr.JamType("BOOLEAN[INTEGER]");

    const int size = 10;
    int       expected1[size];
    int       expected2[size];
    for (int i = 0; i < size; i++)
    {
        if (fmod((float)i, (float)2) == 0)
        {
            expected1[i] = false;
            expected2[i] = true;
        }
        else
        {
            expected1[i] = true;
            expected2[i] = false;
        }
    }

    TestSM1D<SV_BOOL>(expr, expected1, expected2);
}


TEST(ExprToBoolArrays)
{
    // two primitive bool arrays for use to initialize and compare values
    const int size = 10;
    int       expected1[size];
    int       expected2[size];
    for (int i = 0; i < size; i++)
    {
        if (fmod((float)i, (float)2) == 0)
        {
            expected1[i] = false;
            expected2[i] = true;
        }
        else
        {
            expected1[i] = true;
            expected2[i] = false;
        }
    }

    // put same values as expected 1 and 2 into Arr1 and Arr2
    EV_TestProg* prog     = EV_GetTestProgPtr(0);
    Expr*        exprArr1 = prog->CreateGlobalExpr(BASE_SHMINFO, "BoolArr1");
    exprArr1->Change("Array(FALSE, TRUE, FALSE, TRUE, FALSE, TRUE, FALSE, TRUE, FALSE, TRUE)");
    Expr* exprArr2 = prog->CreateGlobalExpr(BASE_SHMINFO, "BoolArr2");
    exprArr2->Change("Array(TRUE, FALSE, TRUE, FALSE, TRUE, FALSE, TRUE, FALSE, TRUE, FALSE)");

    BoolS1D boolS1D;
    ExprToBasicVar(*exprArr1, boolS1D, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], boolS1D[i]);

    Expr* exprArrS2D1 = prog->CreateGlobalExpr(BASE_SHMINFO, "BoolArrS2D1");
    exprArrS2D1->Change("Array(evTP.BoolArr1, evTP.BoolArr2)");
    Expr* exprArrS2D2 = prog->CreateGlobalExpr(BASE_SHMINFO, "BoolArrS2D2");
    exprArrS2D2->Change("Array(evTP.BoolArr2, evTP.BoolArr1)");

    // 1st row is expected1, second row is expected2
    BoolS2D boolS2D;
    ExprToBasicVar(*exprArrS2D1, boolS2D, NULL);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected1[i], boolS2D[0][i]);
    for (int i = 0; i < size; i++)
        CHECK_EQUAL(expected2[i], boolS2D[1][i]);

    Expr*   expr = new (BASE_SHMINFO) Expr("Site(evTP.BoolArr2,evTP.BoolArr1,evTP.BoolArr2,evTP.BoolArr1,evTP.BoolArr2)");
    BoolM1D boolM1D;
    ExprToBasicVar(*expr, boolM1D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
        for (int i = 0; i < size; i++)
            // Note that boolM1D[*site] gives me an BoolS1D
            if (fmod((double)(*site), (double)2) == 0)
                CHECK_EQUAL(expected1[i], boolM1D[*site][i]);
            else
                CHECK_EQUAL(expected2[i], boolM1D[*site][i]);

    expr->Change("Site(evTP.BoolArrS2D2, evTP.BoolArrS2D1, evTP.BoolArrS2D2, evTP.BoolArrS2D1, evTP.BoolArrS2D2)");
    BoolM2D boolM2D;
    ExprToBasicVar(*expr, boolM2D, NULL);
    for (SiteIter site = LoadedSites.Begin(); !site.End(); ++site)
    {
        BoolS2DRef bS2D = boolM2D[*site];
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < size; j++)
                // Note that boolM2D[*site] gives me an BoolS2D
                if (fmod((double)(*site), (double)2) == 0)
                {
                    if (i == 0)
                        CHECK_EQUAL(expected1[j], bS2D[i][j]);
                    else
                        CHECK_EQUAL(expected2[j], bS2D[i][j]);
                }
                else
                {
                    if (i == 0)
                        CHECK_EQUAL(expected2[j], bS2D[i][j]);
                    else
                        CHECK_EQUAL(expected1[j], bS2D[i][j]);
                }
    }

    delete expr;
}


/////////////////////////////////////////////////////////////
//
//     OBJECTS...
//


TEST(ObjectToExpr)
{
    ExprType eType;
    eType.SetType(EXPR_OBJECT_REF);

    // this one is used for object specific tests
    Expr expr;
    expr.SetOutputExpr();
    expr.Change("#");

    // this one is used for plain Object tests -- just doing a few of these
    Expr exprPlainObj;
    exprPlainObj.SetOutputExpr();
    exprPlainObj.JamType(eType);
    exprPlainObj.Change("#");

    eType.SetObjectGroupType(EV_LOADBOARD);
    expr.JamType(eType);
    expr.FixType(eType);
    Loadboard*   A = new (BASE_SHMINFO) Loadboard("MyAdapterboard");
    Adapterboard B("MyAdapterboard");
    BasicVar&    bv1 = (BasicVar&)B;
    BasicVarToOutputExpr(bv1, expr);
    CHECK_EQUAL("MyAdapterboard", expr.GetValue(NATURAL_FORMAT));

    Object    B2("MyAdapterboard");
    BasicVar& obv1 = (BasicVar&)B2;
    BasicVarToOutputExpr(obv1, exprPlainObj);
    CHECK_EQUAL("MyAdapterboard", exprPlainObj.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_PIN_TYPE);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_PinType* C = new (BASE_SHMINFO) EVO_PinType("MyPinType");
    PinType      D("MyPinType");
    BasicVar&    bv2 = (BasicVar&)D;
    BasicVarToOutputExpr(bv2, expr);
    CHECK_EQUAL("MyPinType", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_BIN);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_Bin*  E = new (BASE_SHMINFO) EVO_Bin("MyBin");
    Bin       F("MyBin");
    BasicVar& bv3 = (BasicVar&)F;
    BasicVarToOutputExpr(bv3, expr);
    CHECK_EQUAL("MyBin", expr.GetValue(NATURAL_FORMAT));

    Object    F2("MyBin");
    BasicVar& obv3 = (BasicVar&)F2;
    BasicVarToOutputExpr(obv3, exprPlainObj);
    CHECK_EQUAL("MyBin", exprPlainObj.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_BIN_MAP);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_BinMap* G = new (BASE_SHMINFO) EVO_BinMap("MyBinMap");
    BinMap      H("MyBinMap");
    BasicVar&   bv4 = (BasicVar&)H;
    BasicVarToOutputExpr(bv4, expr);
    CHECK_EQUAL("MyBinMap", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_MASK);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_Mask* I = new (BASE_SHMINFO) EVO_Mask("MyMask");
    Mask      J("MyMask");
    BasicVar& bv5 = (BasicVar&)J;
    BasicVarToOutputExpr(bv5, expr);
    CHECK_EQUAL("MyMask", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_SPEC);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_Spec* M = new (BASE_SHMINFO) EVO_Spec("MySpec");
    Spec      N("MySpec");
    BasicVar& bv7 = (BasicVar&)N;
    BasicVarToOutputExpr(bv7, expr);
    CHECK_EQUAL("MySpec", expr.GetValue(NATURAL_FORMAT));

    Object    N2("MySpec");
    BasicVar& obv7 = (BasicVar&)N2;
    BasicVarToOutputExpr(obv7, exprPlainObj);
    CHECK_EQUAL("MySpec", exprPlainObj.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_PARAM);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_Parameter* K = M->AllocParameterNamed(0, "MyParameter"); // to fix valgrind issue
    Parameter      L("MyParameter");
    BasicVar&      bv6 = (BasicVar&)L;
    BasicVarToOutputExpr(bv6, expr);
    CHECK_EQUAL("MyParameter", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_WAFER_DESCRIPTOR);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_WaferDescriptor* O = new (BASE_SHMINFO) EVO_WaferDescriptor("MyWaferMap");
    WaferMap             P("MyWaferMap");
    BasicVar&            bv8 = (BasicVar&)P;
    BasicVarToOutputExpr(bv8, expr);
    CHECK_EQUAL("MyWaferMap", expr.GetValue(NATURAL_FORMAT));

    // skip this one because of "Log" ambiguities I don't want to deal with
    //EVO_Log *Q = new(BASE_SHMINFO) EVO_Log("MyLog");
    //Log R("MyLog");

    eType.SetObjectGroupType(EV_TEST_OPTIONS);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_Option* S = new (BASE_SHMINFO) EVO_Option("MyOpVar");
    OpVar       T("MyOpVar");
    BasicVar&   bv10 = (BasicVar&)T;
    BasicVarToOutputExpr(bv10, expr);
    CHECK_EQUAL("MyOpVar", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_NEW_FLOW);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_Flow* U = new (BASE_SHMINFO) EVO_Flow("MyFlow");
    Flow      V("MyFlow");
    BasicVar& bv11 = (BasicVar&)V;
    BasicVarToOutputExpr(bv11, expr);
    CHECK_EQUAL("MyFlow", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_FLOWNODE);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_FlowNode* W = new (BASE_SHMINFO) EVO_FlowNode("MyFlowNode");
    FlowNode      X(W->GetDisplayName());
    BasicVar&     bv12 = (BasicVar&)X;
    BasicVarToOutputExpr(bv12, expr);
    CHECK_EQUAL(W->GetName(), expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_SHARED_SUBFLOW);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_SubFlow* Y = new (BASE_SHMINFO) EVO_SubFlow("MySubFlow");
    SubFlow      Z(Y->GetDisplayName());
    BasicVar&    bv13 = (BasicVar&)Z;
    BasicVarToOutputExpr(bv13, expr);
    CHECK_EQUAL("MySubFlow", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_TESTGROUP);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_FlowNode* AA = new (BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "MyTest");
    AA->PutExecuteObj(new (BASE_SHMINFO) UTL_UTest(AA->GetSharedFlowNode()));
    UTL::TestGroup BB("MyTest");
    BasicVar&      bv14 = (BasicVar&)BB;
    BasicVarToOutputExpr(bv14, expr);
    CHECK_EQUAL("MyTest", expr.GetValue(NATURAL_FORMAT));

    Object    BB2("MyTest");
    BasicVar& obv14 = (BasicVar&)BB2;
    BasicVarToOutputExpr(obv14, exprPlainObj);
    CHECK_EQUAL("MyTest", exprPlainObj.GetValue(NATURAL_FORMAT));

    // skipping this because of namespace problems
    //Levels CC();
    //Levels DD();

    eType.SetObjectGroupType(EV_AXIS);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_Axis* EE = new (BASE_SHMINFO) EVO_Axis("MyAxis");
    Axis      FF("MyAxis");
    BasicVar& bv15 = (BasicVar&)FF;
    BasicVarToOutputExpr(bv15, expr);
    CHECK_EQUAL("MyAxis", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_MARGIN);
    expr.JamType(eType);
    expr.FixType(eType);
    UNO_Margin* GG = new (BASE_SHMINFO) UNO_Margin("MyMargin");
    Margin      HH("MyMargin");
    BasicVar&   bv16 = (BasicVar&)HH;
    BasicVarToOutputExpr(bv16, expr);
    CHECK_EQUAL("MyMargin", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_MEMORY_BITMAP);
    expr.JamType(eType);
    expr.FixType(eType);
    EV_BitMapContainer* KK = new (BASE_SHMINFO) EV_BitMapContainer("MyBitMap");
    BitMap              LL("MyBitMap");
    BasicVar&           bv18 = (BasicVar&)LL;
    BasicVarToOutputExpr(bv18, expr);
    CHECK_EQUAL("MyBitMap", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_MEMORY_DESCRIPTOR);
    expr.JamType(eType);
    expr.FixType(eType);
    EV_MemoryDescriptor* MM = new (BASE_SHMINFO) EV_MemoryDescriptor("MyMemoryDescriptor");
    MemoryDescriptor     NN("MyMemoryDescriptor");
    BasicVar&            bv19 = (BasicVar&)NN;
    BasicVarToOutputExpr(bv19, expr);
    CHECK_EQUAL("MyMemoryDescriptor", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_TI_PATTERN);
    expr.JamType(eType);
    expr.FixType(eType);
    EVO_TIPattern* OO = new (BASE_SHMINFO) EVO_TIPattern("MyPattern");
    Pattern        PP("MyPattern");
    BasicVar&      bv20 = (BasicVar&)PP;
    BasicVarToOutputExpr(bv20, expr);
    CHECK_EQUAL("MyPattern", expr.GetValue(NATURAL_FORMAT));

    // This is a "group" where EV_PAT_SETUP is the master
    eType.SetObjectGroupType(EV_PAT_SETUP);
    Expr expr2;
    expr2.SetOutputExpr();
    expr2.JamType(eType);
    expr2.FixType(eType);

    // The code that would auto-insert this for me won't get called since the jam types
    // will be incompatible, and if I don't have a string in the expr, then GetValue
    // returns NULL.
    expr2.Change("#");

    // First, make sure I can't put anything outside the group into the expr
    // bv23 is the pattern map above. I am doing this first before the expr has a good
    // value, because I when the type checking in Jam fails, it just returns and leaves
    // the old value in place.  That's probably not good, but not something I want to
    // change...
    if (isDumpDebug())
        printf("\nExpect FAILURE -- PatternMap and PatternSetup are Incompatible Jam types :\n");
    //  BasicVarToOutputExpr(bv23, expr2);
    if (isDumpDebug())
        printf("End FAILURE\n\n");

    CHECK_EQUAL("??", expr2.GetValue(NATURAL_FORMAT));

    EVO_PatSetup* XX = new (BASE_SHMINFO) EVO_PatSetup("MyPatSetup");
    PatternSetup  YY2("MyPatSetup");
    BasicVar&     bv25 = (BasicVar&)YY2;
    BasicVarToOutputExpr(bv25, expr2);
    CHECK_EQUAL("MyPatSetup", expr2.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_UWAVEFORM_TABLE);
    expr.JamType(eType);
    expr.FixType(eType);
    UNO_WaveformTable* BBB = new (BASE_SHMINFO) UNO_WaveformTable("MyWaveformTable");
    WaveformTable      CCC("MyWaveformTable");
    BasicVar&          bv27 = (BasicVar&)CCC;
    BasicVarToOutputExpr(bv27, expr);
    CHECK_EQUAL("MyWaveformTable", expr.GetValue(NATURAL_FORMAT));

    eType.SetObjectGroupType(EV_FUNCTION_CALL);
    expr.JamType(eType);
    expr.FixType(eType);
    UTL_FunctionCall* DDD = new (BASE_SHMINFO) UTL_FunctionCall("MyOtherFunctionCall");
    FunctionCall      EEE("MyOtherFunctionCall");
    BasicVar&         bv28 = (BasicVar&)EEE;
    BasicVarToOutputExpr(bv28, expr);
    CHECK_EQUAL("MyOtherFunctionCall", expr.GetValue(NATURAL_FORMAT));

    // Make sure the exprs get cleared
    FunctionCall noFunc;
    BasicVar&    bv29 = (BasicVar&)noFunc;
    BasicVarToOutputExpr(bv29, expr);
    CHECK_EQUAL("??", expr.GetValue(NATURAL_FORMAT));

    Object    noObj;
    BasicVar& bv30 = (BasicVar&)noObj;
    BasicVarToOutputExpr(bv30, exprPlainObj);
    CHECK_EQUAL("??", exprPlainObj.GetValue(NATURAL_FORMAT));
}


TEST(ObjectSToExpr)
{
    ExprType eType;
    eType.SetType(EXPR_OBJECT_REF);

    Expr expr;
    expr.SetOutputExpr();
    expr.JamType(eType);
    expr.Change("#");

    // I check all (almost) of the objects above so I really think if one ObjectS works
    // they all will...
    EVO_Spec* spec = new (BASE_SHMINFO) EVO_Spec("MySpec2");
    ObjectS   objS1("MySpec2");
    BasicVarToOutputExpr(objS1, expr);
    CHECK_EQUAL("MySpec2", expr.GetValue(NATURAL_FORMAT));

    EVO_Parameter* param = spec->AllocParameterNamed(0, "MyParameter2"); // to fix valgrind issue
    ObjectS        objS2("MyParameter");
    BasicVarToOutputExpr(objS2, expr);
    CHECK_EQUAL("MyParameter", expr.GetValue(NATURAL_FORMAT));

    // make sure the expr is cleared if the is no value in the object
    ObjectS noObjS;
    BasicVarToOutputExpr(noObjS, expr);
    CHECK_EQUAL("??", expr.GetValue(NATURAL_FORMAT));
}


TEST(ExprToObject)
{
    // use this to fix the type on the expressions to make sure all the type checking works
    ExprType eType;
    eType.SetType(EXPR_OBJECT_REF);

    Expr         expr("&MyAdapterboard");
    Adapterboard A;
    BasicVar&    bv1 = (BasicVar&)A;
    ExprToBasicVar(expr, bv1, NULL, true);
    CHECK_EQUAL("MyAdapterboard", (const char*)A.GetName());

    expr.Change("&MyPinType");
    PinType   D;
    BasicVar& bv2 = (BasicVar&)D;
    ExprToBasicVar(expr, bv2, NULL, true);
    CHECK_EQUAL("MyPinType", (const char*)D.GetName());

    // this one is used for plain Object tests -- just doing a few of these
    Expr      exprPlainObj("&MyPinType");
    Object    obj1;
    BasicVar& bvObj1 = (BasicVar&)obj1;
    ExprToBasicVar(exprPlainObj, bvObj1, NULL, true);
    CHECK_EQUAL("MyPinType", (const char*)obj1.GetName());

    expr.Change("&MyBin");
    Bin       F;
    BasicVar& bv3 = (BasicVar&)F;
    ExprToBasicVar(expr, bv3, NULL, true);
    CHECK_EQUAL("MyBin", (const char*)F.GetName());

    expr.Change("&MyBinMap");
    BinMap    H;
    BasicVar& bv4 = (BasicVar&)H;
    ExprToBasicVar(expr, bv4, NULL, true);
    CHECK_EQUAL("MyBinMap", (const char*)H.GetName());

    expr.Change("&MyMask");
    Mask      J;
    BasicVar& bv5 = (BasicVar&)J;
    ExprToBasicVar(expr, bv5, NULL, true);
    CHECK_EQUAL("MyMask", (const char*)J.GetName());

    expr.Change("&MySpec");
    Spec      N;
    BasicVar& bv7 = (BasicVar&)N;
    ExprToBasicVar(expr, bv7, NULL, true);
    CHECK_EQUAL("MySpec", (const char*)N.GetName());

    expr.Change("&MyParameter");
    Parameter L;
    BasicVar& bv6 = (BasicVar&)L;
    ExprToBasicVar(expr, bv6, NULL, true);
    CHECK_EQUAL("MyParameter", (const char*)L.GetName());

    exprPlainObj.Change("&MyParameter");
    Object    obj2;
    BasicVar& bvObj2 = (BasicVar&)obj2;
    ExprToBasicVar(exprPlainObj, bvObj2, NULL, true);
    CHECK_EQUAL("MyParameter", (const char*)obj2.GetName());

    expr.Change("&MyWaferMap");
    WaferMap  P;
    BasicVar& bv8 = (BasicVar&)P;
    ExprToBasicVar(expr, bv8, NULL, true);
    CHECK_EQUAL("MyWaferMap", (const char*)P.GetName());

    expr.Change("&MyOpVar");
    OpVar     T;
    BasicVar& bv10 = (BasicVar&)T;
    ExprToBasicVar(expr, bv10, NULL, true);
    CHECK_EQUAL("MyOpVar", (const char*)T.GetName());

    expr.Change("&MyFlow");
    Flow      V;
    BasicVar& bv11 = (BasicVar&)V;
    ExprToBasicVar(expr, bv11, NULL, true);
    CHECK_EQUAL("MyFlow", (const char*)V.GetName());

    // not doing flow or subflow because figuring out the actual name is messy

    expr.Change("&MyTest");
    UTL::TestGroup BB;
    BasicVar&      bv14 = (BasicVar&)BB;
    ExprToBasicVar(expr, bv14, NULL, true);
    CHECK_EQUAL("MyTest", (const char*)BB.GetName());

    expr.Change("&MyAxis");
    Axis      FF;
    BasicVar& bv15 = (BasicVar&)FF;
    ExprToBasicVar(expr, bv15, NULL, true);
    CHECK_EQUAL("MyAxis", (const char*)FF.GetName());

    exprPlainObj.Change("&MyAxis");
    Object    obj3;
    BasicVar& bvObj3 = (BasicVar&)obj3;
    ExprToBasicVar(exprPlainObj, bvObj3, NULL, true);
    CHECK_EQUAL("MyAxis", (const char*)obj3.GetName());

    expr.Change("&MyMargin");
    Margin    HH;
    BasicVar& bv16 = (BasicVar&)HH;
    ExprToBasicVar(expr, bv16, NULL, true);
    CHECK_EQUAL("MyMargin", (const char*)HH.GetName());

    expr.Change("&MyBitMap");
    BitMap    LL;
    BasicVar& bv18 = (BasicVar&)LL;
    ExprToBasicVar(expr, bv18, NULL, true);
    CHECK_EQUAL("MyBitMap", (const char*)LL.GetName());

    expr.Change("&MyMemoryDescriptor");
    MemoryDescriptor NN;
    BasicVar&        bv19 = (BasicVar&)NN;
    ExprToBasicVar(expr, bv19, NULL, true);
    CHECK_EQUAL("MyMemoryDescriptor", (const char*)NN.GetName());

    expr.Change("&MyPattern");
    Pattern   PP;
    BasicVar& bv20 = (BasicVar&)PP;
    ExprToBasicVar(expr, bv20, NULL, true);
    CHECK_EQUAL("MyPattern", (const char*)PP.GetName());

    // use a fixed type expr here so I can make sure below that I can't put in anything
    // outside the group
    eType.SetObjectGroupType(EV_PAT_SETUP);
    Expr expr2;
    expr2.FixType(eType);

    expr2.Change("&MyPatSetup");
    PatternSetup YY2;
    BasicVar&    bv25 = (BasicVar&)YY2;
    ExprToBasicVar(expr2, bv25, NULL, true);
    CHECK_EQUAL("MyPatSetup", (const char*)YY2.GetName());

    // make sure I can't put in anything outside the group
    //  if (isDumpDebug())
    //    printf("\nExpect FAILURE -- PatternMap and PatternSetup are Incompatible expr types :\n");
    //  expr2.Change("&MyPatternMap");
    //  if (isDumpDebug())
    //    printf("End FAILURE\n\n");

    //  CHECK_EQUAL("???", expr2.GetValue(NATURAL_FORMAT));
    //  ExprToBasicVar(expr2, bv25, NULL, true);
    //  CHECK(!bv25.Valid());
    //  CHECK_EQUAL("UTL_VOID", (const char*)YY2.GetName());

    expr.Change("&MyWaveformTable");
    WaveformTable CCC;
    BasicVar&     bv27 = (BasicVar&)CCC;
    ExprToBasicVar(expr, bv27, NULL, true);
    CHECK_EQUAL("MyWaveformTable", (const char*)CCC.GetName());

    expr.Change("&MyOtherFunctionCall");
    FunctionCall EEE;
    BasicVar&    bv28 = (BasicVar&)EEE;
    ExprToBasicVar(expr, bv28, NULL, true);
    CHECK_EQUAL("MyOtherFunctionCall", (const char*)EEE.GetName());

    // make sure the basic var is cleared if there is no object in the expr
    if (isDumpDebug())
        printf("\nExpect FAILURE -- Symbol NoObject is undefined:\n");
    expr.Change("&NoObject");
    if (isDumpDebug())
        printf("End FAILURE\n\n");

    ExprToBasicVar(expr, bv28, NULL, true);
    CHECK(!EEE.Valid());
    CHECK_EQUAL("UTL_VOID", (const char*)EEE.GetName());

    // make sure I get UTL_VOID if I put a BaseSymbol in here that has no object accessor
    EVO_PatternDebug* patDebug = new (BASE_SHMINFO) EVO_PatternDebug("MyPatternDebug");
    exprPlainObj.Change("&MyPatternDebug");
    CHECK_EQUAL("MyPatternDebug", exprPlainObj.GetValue(NATURAL_FORMAT));
    Object    noObj;
    BasicVar& bvNoObj = (BasicVar&)noObj;

    if (isDumpDebug())
        printf("\nExpect FAILURE -- Invalid Object type:\n");
    ExprToBasicVar(exprPlainObj, bvNoObj, NULL, true);
    if (isDumpDebug())
        printf("End FAILURE\n\n");

    CHECK_EQUAL("UTL_VOID", (const char*)noObj.GetName());
}


TEST(ExprToObjectS)
{
    // as with ObjectSToExpr, just test a few if any work they should all work
    ObjectS objS;

    Expr expr("&MyAdapterboard");
    ExprToBasicVar(expr, objS, NULL, false);
    Object obj1 = (UTL::Object)objS;
    CHECK_EQUAL("MyAdapterboard", (const char*)obj1.GetName());

    expr.Change("&MyPinType");
    ExprToBasicVar(expr, objS, NULL, false);
    Object obj2 = (UTL::Object)objS;
    CHECK_EQUAL("MyPinType", (const char*)obj2.GetName());

    expr.Change("&MyBin");
    ExprToBasicVar(expr, objS, NULL, false);
    Object obj3 = (UTL::Object)objS;
    CHECK_EQUAL("MyBin", (const char*)obj3.GetName());

    // make sure ObjectS is cleared if expr is bad
    if (isDumpDebug())
        printf("\nExpect FAILURE -- Symbol NoObject is undefined:\n");
    expr.Change("&NoObject");
    if (isDumpDebug())
        printf("End FAILURE\n\n");

    ExprToBasicVar(expr, objS, NULL, false);
    Object obj4 = (UTL::Object)objS;
    CHECK(!objS.Valid());
    CHECK_EQUAL("UTL_VOID", (const char*)obj4.GetName());

    // make sure I get UTL_VOID if I put a BaseSymbol in here that has no object accessor
    expr.Change("&MyPatternDebug");
    CHECK_EQUAL("MyPatternDebug", expr.GetValue(NATURAL_FORMAT));

    if (isDumpDebug())
        printf("\nExpect FAILURE -- Invalid Object type:\n");
    ExprToBasicVar(expr, objS, NULL, false);
    if (isDumpDebug())
        printf("End FAILURE\n\n");

    Object noObj = (UTL::Object)objS;
    CHECK(!noObj.Valid());
    CHECK_EQUAL("UTL_VOID", (const char*)noObj.GetName());
}


/////////////////////////////////////////////////////////////
//
//     single-valued expressions into M SV's
//     should only copy in one value
//
TEST(SingleValuedExprIntoScalarM)
{
    // Note: GetScalarValue (or ite equivalent) does not exist in the String or Object SVs
    // But the translator is written to treat these like it does all the other types,
    // i.e. if the expr is single valued, it does one assignment of that single value
    // into the M variable and does not iterate the sites.

    Expr expr;

    expr.Change("24.24");
    FloatM floatM;
    ExprToBasicVar(expr, floatM, NULL);
    CHECK_EQUAL(24.24, floatM.GetScalarValue());
    CHECK_EQUAL(SV_SCALAR_S, floatM.GetDataConfig());

    expr.Change("unsigned(3294967295)");
    UnsignedM unsM;
    ExprToBasicVar(expr, unsM, NULL);
    CHECK_EQUAL(3294967295U, unsM.GetScalarValue());
    CHECK_EQUAL(SV_SCALAR_S, unsM.GetDataConfig());

    expr.Change("TM_RESULT:TM_PARAM_FAIL");
    TMResultM tmRsltM;
    ExprToBasicVar(expr, tmRsltM, &typeid(TM_RESULT));
    TMResultS tmRsltS(TM_PARAM_FAIL);
    CHECK_EQUAL(tmRsltS, tmRsltM.GetScalarValue());
    CHECK_EQUAL(SV_SCALAR_S, tmRsltM.GetDataConfig());

    expr.Change("TRUE");
    BoolM boolM;
    ExprToBasicVar(expr, boolM, NULL);
    CHECK(boolM.GetScalarValue() == true);
    CHECK_EQUAL(SV_SCALAR_S, boolM.GetDataConfig());

    expr.FixType(EXPR_INTEGER);
    expr.Change("24");
    IntM intM;
    ExprToBasicVar(expr, intM, NULL);
    CHECK_EQUAL(24, intM.GetScalarValue());
    CHECK_EQUAL(SV_SCALAR_S, intM.GetDataConfig());
}

TEST(SingleValuedArrayIntoArraySorM)
{
    // all the primitive types go through the template so it should be sufficient to
    // test just int and float...
    Expr   expr1("IntArray(5)");
    IntS1D intS1D;
    ExprToBasicVar(expr1, intS1D, NULL);
    CHECK_EQUAL(5, intS1D.GetScalarValue());
    CHECK_EQUAL(SV_SCALAR_S, intS1D.GetDataConfig());

    Expr   expr1A("Array(IntArray(5))");
    IntS2D intS2D;
    ExprToBasicVar(expr1A, intS2D, NULL);
    CHECK_EQUAL(5, intS2D.GetScalarValue());
    CHECK_EQUAL(SV_SCALAR_S, intS2D.GetDataConfig());

    Expr     expr2("Array(4.2)");
    FloatS1D floatS1D;
    ExprToBasicVar(expr2, floatS1D, NULL);
    CHECK_CLOSE(4.2, floatS1D.GetScalarValue(), 1e-6);
    CHECK_EQUAL(SV_SCALAR_S, floatS1D.GetDataConfig());

    Expr     expr2A("Array(Array(4.2))");
    FloatS2D floatS2D;
    ExprToBasicVar(expr2A, floatS2D, NULL);
    CHECK_CLOSE(4.2, floatS2D.GetScalarValue(), 1e-6);
    CHECK_EQUAL(SV_SCALAR_S, floatS2D.GetDataConfig());

    // The enums are special cased so test them too...
    Expr        expr3("Array(TM_RESULT:TM_PASS)");
    TMResultS1D tmRsltS1D;
    ExprToBasicVar(expr3, tmRsltS1D, &typeid(TM_RESULT));
    CHECK_EQUAL(TM_PASS, tmRsltS1D.GetScalarValue());
    CHECK_EQUAL(SV_SCALAR_S, tmRsltS1D.GetDataConfig());
}


// When the expression passed to ExprToBasicVar has invalid data in it,
// then ExprToBasicVar needs to clear the data out of the BasicVar it is passed.
// But it wants the BasicVar to retain its type and config because the BasicVar cache
// in UTL_TMBaseExec is only set up once per method/function.
// The comment for the BasicVar::Clear function in UnisonVars.h says it clears
// type, config and data, but in fact it is only clearing the data. So for now I am
// going to use it in BasicVarInterface.cpp.  I am adding this test so that if the
// clear function is ever modified to behave the way its header file says, this unit
// test will catch it, at which point either it will need to be changed back, or the
// caller in BasicVarInterface will have to find some other way to do what it needs.
TEST(BasicVarClear)
{
    BasicVar var = IntS2D(5, 10);

    CHECK_EQUAL(SV_ARRAY_S2D, var.GetConfig());
    CHECK_EQUAL(SV_INT, var.GetType());
    CHECK(var.Valid());

    var.Clear(); // make sure this does not clear the config and type, see comment above

    CHECK_EQUAL(SV_ARRAY_S2D, var.GetConfig());
    CHECK_EQUAL(SV_INT, var.GetType());

    // But make sure that without its data it is no longer valid
    CHECK(!var.Valid());

    if (isDumpDebug())
        cout << "After Clear Called: " << var << endl;
}


TEST(SPR134921_EmptyCellFor_EXPR_STRING)
{
    // If the cell is empty for an arg that is a String SV, UTL_VOID should be passed
    // in.  SPR134921 discovered that instead an empty string was going in.  That was
    // because SetInternalValue has logic that sets the string value to "", a behavior
    // change that Eric introduced in 2004 when he refactored ExprValueType.  We
    // decided that it was too risky to change the Expr to contain NULL (like it use to).
    // So I updated the translator ExprValueIsGood for strings so that if the value
    // is "" it then gets the input string and if it is empty treats that as a bad value.

    Expr myStrExpr;
    myStrExpr.FixType(EXPR_STRING);

    myStrExpr.Change("'foo'");
    StringS stringS;
    ExprToBasicVar(myStrExpr, stringS, NULL);
    CHECK_EQUAL("foo", (const char*)stringS);

    // this should be an empty string
    myStrExpr.Change("''");
    ExprToBasicVar(myStrExpr, stringS, NULL);
    CHECK(stringS.Valid());
    CHECK_EQUAL("", (const char*)stringS);

    // this should be UTL_VOID
    myStrExpr.Change("");
    ExprToBasicVar(myStrExpr, stringS, NULL);
    CHECK(!stringS.Valid());
}

TEST(ArrayOfBasicVarIntoExpr)
{
    // This is the SV data we are going to convert to expressions
    ArrayOfBasicVar testData(6);
    FloatM          testFloatM("1.0V");
    testFloatM[SITE_2] = FloatS("1.5");
    testData[0]        = testFloatM;
    testData[1]        = FloatS(2);
    testData[2]        = BoolM(true);
    testData[3]        = IntS(10);
    testData[4]        = StringS("test");
    testData[5]        = TMResultM(TM_FAIL);

    // Create and initialize the output expression array
    EVO_Spec*      spec = (EVO_Spec*)TR_FindSymbol("Site5");
    ev_ArrayOfExpr exprArray(0, 6, EXPR_ANY, spec);
    for (int index = 0; index < 6; ++index)
    {
        Expr* expr = new (BASE_SHMINFO) Expr();
        expr->SetOutputExpr();
        expr->Change("#");
        exprArray.SetElement(index, expr);
    }
    // Call the function
    CHECK(BasicVarToArrayOfOutputExpr(testData, exprArray, EV_CURTP->GetActiveSites()));

    // Compare resulting expression data to string versions of the input data
    std::string              expectMultiValueString = "1V,1.5V,1V,1V,1V";
    std::vector<std::string> expectStrings({"1V",
                                            "2",
                                            "TRUE",
                                            "10",
                                            "test",
                                            "TM_RESULT:TM_FAIL"});
    for (size_t index = 0; index < expectStrings.size(); ++index)
    {
        if (index == 0)
            CHECK(expectMultiValueString == exprArray.GetElement(index)->DisplayCell(ev_ShowMultiValue));
        else
            CHECK(expectStrings[index] == exprArray.GetElement(index)->DisplayCell(ev_ShowValue));
    }
    // Resize the array and initialize the elements. This is what happens
    // when you add a new row to an ArrayOf group in a test method.
    testData.Resize(8);
    for (int i = 0; i < 8; i++)
        UTL_SV_Helpers::SetupBasicVar(testData[i], nullptr);

    exprArray.Resize(8);
    for (int index = 6; index < 8; ++index)
    {
        Expr* expr = new (BASE_SHMINFO) Expr();
        expr->SetOutputExpr();
        expr->Change("#");
        exprArray.SetElement(index, expr);
    }
    CHECK(BasicVarToArrayOfOutputExpr(testData, exprArray, EV_CURTP->GetActiveSites()));
    std::vector<std::string> expectStrings2({"0V",
                                             "0",
                                             "FALSE",
                                             "0",
                                             "",
                                             "TM_RESULT:TM_FAIL",
                                             "???",
                                             "???"});
    for (size_t index = 0; index < expectStrings2.size(); ++index)
    {
        if (expectStrings2[index] != exprArray.GetElement(index)->DisplayCell(ev_ShowValue))
            cout << index << ": " << expectStrings2[index] << " != " << exprArray.GetElement(index)->DisplayCell(ev_ShowValue) << endl;
        CHECK(expectStrings2[index] == exprArray.GetElement(index)->DisplayCell(ev_ShowValue));
    }
}

TEST(TestExprOutputRefCache)
{
    const char* enames[] = {"Test1.Block1.Result", "Test1.Block2.Result", "Test2.Block1.Result"};
    utl_OutputRefCache.ClearCache();
    CHECK_EQUAL(0, utl_OutputRefCache.GetCacheSize());

    BasicVar fval3;
    CHECK_EQUAL(false, utl_OutputRefCache.GetValue(enames[0], fval3));
    CHECK_EQUAL(UTL_VOID, fval3);
    BasicVar ival3;
    CHECK_EQUAL(false, utl_OutputRefCache.GetValue(enames[1], ival3));
    CHECK_EQUAL(UTL_VOID, ival3);
    BasicVar sval3;
    CHECK_EQUAL(false, utl_OutputRefCache.GetValue(enames[2], sval3));
    CHECK_EQUAL(UTL_VOID, sval3);
    CHECK_EQUAL(0, utl_OutputRefCache.GetCacheSize());

    FloatM1D fval(10, 2.0);
    utl_OutputRefCache.SetValue(enames[0], fval);
    IntS ival(23);
    utl_OutputRefCache.SetValue(enames[1], ival);
    StringS sval("MySVal");
    utl_OutputRefCache.SetValue(enames[2], sval);
    CHECK_EQUAL(3, utl_OutputRefCache.GetCacheSize());
    JamDisplayStringsToOutputRefs();
    BasicVar fval2;
    CHECK_EQUAL(true, utl_OutputRefCache.GetValue(enames[0], fval2));
    CHECK_EQUAL(fval, fval2);
    BasicVar ival2;
    CHECK_EQUAL(true, utl_OutputRefCache.GetValue(enames[1], ival2));
    CHECK_EQUAL(ival, ival2);
    BasicVar sval2;
    CHECK_EQUAL(true, utl_OutputRefCache.GetValue(enames[2], sval2));
    CHECK_EQUAL(sval, sval2);
    CHECK_EQUAL(3, utl_OutputRefCache.GetCacheSize());

    utl_OutputRefCache.ResetCache();
    CHECK_EQUAL(3, utl_OutputRefCache.GetCacheSize());

    // CHECK_EQUAL(false, utl_OutputRefCache.GetValue(enames[0], fval3)); // SPR189381
    utl_OutputRefCache.GetValue(enames[0], fval3); // SPR189381
    CHECK_EQUAL(UTL_VOID, fval3);
    // CHECK_EQUAL(false, utl_OutputRefCache.GetValue(enames[1], ival3)); // SPR189381
    utl_OutputRefCache.GetValue(enames[1], ival3); // SPR189381
    CHECK_EQUAL(UTL_VOID, ival3);
    utl_OutputRefCache.GetValue(enames[2], sval3); // SPR189381
    // CHECK_EQUAL(false, utl_OutputRefCache.GetValue(enames[2], sval3)); // SPR189381
    CHECK_EQUAL(UTL_VOID, sval3);

    utl_OutputRefCache.ClearCache();
    CHECK_EQUAL(0, utl_OutputRefCache.GetCacheSize());
}

static const SharedString* SubmitSS(const char* str)
{
    return EV_CURTP->GetSharedStringTable().Submit(EV_TEST_PROG, str);
}

TEST(TestOutputRefUI)
{
    ExprProcessType save_proc_type = Expr::GetProcessType();
    if (save_proc_type != EXPR_PROC_UI)
        Expr::SetProcessType(EXPR_PROC_UI);
    BaseSymbol* rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    CHECK(rt != nullptr);
    char buff[1024];
    if (rt != nullptr)
    {
        Expr* B1Value = new (BASE_SHMINFO) Expr(*rt, SubmitSS("Block1"), SubmitSS("Value"));
        CHECK(B1Value != nullptr);
        Expr* B1Return = new (BASE_SHMINFO) Expr(*rt, SubmitSS("Block1"), SubmitSS("Return"));
        CHECK(B1Return != nullptr);
        Expr* B2Value = new (BASE_SHMINFO) Expr(*rt, SubmitSS("Block2"), SubmitSS("Value"));
        CHECK(B2Value != nullptr);
        Expr* B2Return = new (BASE_SHMINFO) Expr(*rt, SubmitSS("Block2"), SubmitSS("Return"));
        CHECK(B2Return != nullptr);
        if ((B1Value != nullptr) && (B1Return != nullptr) && (B2Value != nullptr) && (B2Return != nullptr))
        {
            B1Value->Change("Array(1V,2V,3V)");
            B1Return->FixType("V");
            B1Return->SetOutputExpr();
            B1Return->Change("&#");
            B2Value->FixType("V");
            sprintf(buff, "%s.Block1.Return", EV_TP_RUNTIME_REC_NAME);
            B2Value->Change(buff);
            B2Return->SetOutputExpr();
            B2Return->JamType("V");
            B2Return->Change("#");
            CHECK_EQUAL("??", B1Return->GetValue(NATURAL_FORMAT)); // Not jammed yet. This should show ?? like # does when not jammed?
            CHECK_EQUAL("&#", B1Return->DisplayCell(ev_ShowExpr));
            CHECK_EQUAL("??", B1Return->DisplayCell(ev_ShowValue));
            CHECK_EQUAL("??", B1Return->DisplayCell(ev_ShowMultiValue));
            CHECK_EQUAL("??", B1Return->DisplayCell(ev_ShowMultiRange));
            delete B1Value;
            delete B1Return;
            delete B2Value;
            delete B2Return;
        }
    }
    Expr::SetProcessType(save_proc_type);
}

TEST(TestOutputRefExec)
{
    ExprProcessType save_proc_type = Expr::GetProcessType();
    if (save_proc_type != EXPR_PROC_EXEC)
        Expr::SetProcessType(EXPR_PROC_EXEC);
    BaseSymbol* rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    CHECK(rt != nullptr);
    char buff[1024];
    if (rt != nullptr)
    {
        Expr* B1Value = new (BASE_SHMINFO) Expr(*rt, SubmitSS("Block1"), SubmitSS("Value"));
        CHECK(B1Value != nullptr);
        Expr* B1Return = new (BASE_SHMINFO) Expr(*rt, SubmitSS("Block1"), SubmitSS("Return"));
        CHECK(B1Return != nullptr);
        Expr* B2Value = new (BASE_SHMINFO) Expr(*rt, SubmitSS("Block2"), SubmitSS("Value"));
        CHECK(B2Value != nullptr);
        Expr* B2Return = new (BASE_SHMINFO) Expr(*rt, SubmitSS("Block2"), SubmitSS("Return"));
        CHECK(B2Return != nullptr);
        if ((B1Value != nullptr) && (B1Return != nullptr) && (B2Value != nullptr) && (B2Return != nullptr))
        {
            B1Value->FixType("V[INTEGER]");
            B1Value->Change("Array(1V,2V,3V)");
            B1Return->SetOutputExpr();
            B1Return->FixType("V[INTEGER]");
            B1Return->Change("&#");
            ExprType& b1return_type = B1Return->GetExprType();
            CHECK_EQUAL(EXPR_OUTPUT_REF, b1return_type.GetType());
            const ExprType* b1return_ind_type = b1return_type.GetIndirectType();
            CHECK(b1return_ind_type != nullptr);
            if (b1return_ind_type != nullptr)
                CHECK_EQUAL(EXPR_ARRAY, b1return_ind_type->GetType());
            sprintf(buff, "%s.Block1.Return", EV_TP_RUNTIME_REC_NAME);
            B2Value->FixType("V[INTEGER]");
            B2Value->Change(buff);
            B2Return->SetOutputExpr();
            B2Return->JamType("V");
            B2Return->Change("#");
            BasicVar B1V;
            CHECK_EQUAL(true, ExprToBasicVar(*B1Value, B1V, nullptr, false, true));
            CHECK_EQUAL(true, BasicVarToOutputExpr(B1V, *B1Return, true));
            CHECK_EQUAL(buff, B1Return->GetStringValue());
            BasicVar B1Va;
            CHECK_EQUAL(true, utl_OutputRefCache.GetValue(B1Return->GetStringValue(), B1Va));
            CHECK_EQUAL(B1V, B1Va);
            BasicVar B2V;
            CHECK_EQUAL(true, ExprToBasicVar(*B2Value, B2V, nullptr, false, true));
            CHECK_EQUAL(true, BasicVarToOutputExpr(B2V, *B2Return, true));
            JamDisplayStringsToOutputRefs();
            CHECK_EQUAL(EXPR_ARRAY, B2Return->GetFundementalType());
            CHECK_EQUAL("evRT.Block1.Return", B1Return->GetValue(NATURAL_FORMAT));
            CHECK_EQUAL("&#", B1Return->DisplayCell(ev_ShowExpr));
            CHECK_EQUAL("1.00V .. 3.00V[3]", B1Return->DisplayCell(ev_ShowValue));
            CHECK_EQUAL("1.00V .. 3.00V[3]", B1Return->DisplayCell(ev_ShowMultiValue));
            CHECK_EQUAL("1.00V .. 3.00V[3]", B1Return->DisplayCell(ev_ShowMultiRange));
            // Do negative testing
            utl_OutputRefCache.ResetCache();
            // CHECK_EQUAL(false, ExprToBasicVar(*B2Value, B2V, nullptr, false, true)); // SPR189381
            ExprToBasicVar(*B2Value, B2V, nullptr, false, true); // SPR189381
            Expr* B2Value2 = new (BASE_SHMINFO) Expr(*rt, SubmitSS("Block2"), SubmitSS("Value2"));
            CHECK(B2Value2 != nullptr);
            if (B2Value2 != nullptr)
            {
                B2Value->FixType("INTEGER");
                B2Value->Change(buff);
            }
            B2Value->FixType("V[INTEGER]");
            B2Value->Change(buff);
            CHECK_EQUAL(true, BasicVarToOutputExpr(B1V, *B1Return, true));
            B1Return->Change("#");
            if (B2Value->NeedsParse())
                (void)B2Value->GetValue(NATURAL_FORMAT);
            CHECK_EQUAL(EXPR_ARRAY, B2Value->GetFundementalType());
            delete B1Value;
            delete B1Return;
            delete B2Value;
            delete B2Return;
        }
    }
    Expr::SetProcessType(save_proc_type);
}


#include <dev/UTLDriverManager.h>
bool PreSetup()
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
bool LoadMyUnso()
{
    const char* sourceFile = getUnso();

    bool dlstat = true;

    if (access(sourceFile, F_OK) == 0)
    {
        void* dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
        if (dlOpenPtr1 == NULL)
        {
            cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
                 << dlerror() << endl;
            dlstat = false;
        }
    }
    else
    {
        cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
        dlstat = false;
    }

    return dlstat;
}


// Note: used pre-setup, but there is no dependency between my object file and my
// setup function -- could have been post just as easily
// 4/22/08 -- see notes in 119854 about why I changed this to a post setup
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("AdapterBoard5Sites.uno", PreSetup, LoadMyUnso)
