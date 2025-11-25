//
// Copyright (C) Xcerra Corporation 2016
//               ALL RIGHTS RESERVED
//
// Author: Kyle Mccartney
// Module: FormatValueRange.cpp
// Created: Jan 6, 2016
// Description:
//   Unit test for Expr::FormatValue and Expr::FormatRange
//

#include <unit_test/LtxSutMacros.h>
#include <UTL_MidData.h>
#include <TestProg.hxx>

//for dlopen
#include <dlfcn.h>
#include <unistd.h>

using namespace std;
using namespace UTL;

TEST(InstallTable) 
{
    CHECK(UTL_MidData::InstallTableIntoSharedMemory());
    EV_TestProg *prog = EV_GetTestProgPtr(0);
    prog->AddUserDefinedUnit("VHz");
    prog->AddUserDefinedUnit("MOO");
    prog->AddUserDefinedUnit("Foo");
}

TEST(EmptyExpr)
{
    Expr expr;
    CHECK_EQUAL("", expr.DisplayCell(ev_ShowValue) ? : "");
    CHECK_EQUAL("", expr.FormatValue());
}

TEST(FormatValueScalar)
{
    Expr expr;
    expr.Change("Site(1V)");
    CHECK_EQUAL("1V", expr.FormatValue(1));

    expr.Change("5V");
    CHECK_EQUAL("5V", expr.FormatValue());

    expr.Change("2.0000000000000000e+01Foo");
    CHECK_EQUAL("20Foo", expr.FormatValue());

    expr.Change("5MOO");
    CHECK_EQUAL("5MOO", expr.FormatValue());

    expr.Change("5VHz");
    CHECK_EQUAL("5VHz", expr.FormatValue());

    expr.Change("TM_RESULT:TM_PASS");
    CHECK_EQUAL("TM_RESULT:TM_PASS", expr.FormatValue());

    expr.Change("FALSE");
    CHECK_EQUAL("FALSE", expr.FormatValue());

    expr.Change("100");
    CHECK_EQUAL("100", expr.FormatValue());

    expr.Change("100U");
    CHECK_EQUAL("100", expr.FormatValue());

    expr.Change("unsigned(100)");
    CHECK_EQUAL("100", expr.FormatValue());

    expr.Change("55.5");
    CHECK_EQUAL("55.5", expr.FormatValue());

    expr.Change("P01");
    CHECK_EQUAL("P01", expr.FormatValue());

    expr.Change("P02");
    CHECK_EQUAL("P02", expr.FormatValue());

    expr.Change("P01+P02");
    CHECK_EQUAL("P01+P02", expr.FormatValue());
}

TEST(FormatValueString)
{
    Expr expr;
    expr.Change("'hello'");
    CHECK_EQUAL("hello", expr.FormatValue());

    expr.Change("'this is a long string with multiple words'");
    CHECK_EQUAL("this is a long string with multiple words", expr.FormatValue());
}

TEST(FormatValueMultisite)
{
    Expr expr;
    expr.Change("Site(TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL, TM_RESULT:TM_NOTEST, TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL)");
    CHECK_EQUAL("TM_RESULT:TM_PASS", expr.FormatValue(4));
    CHECK_EQUAL("TM_RESULT:TM_FAIL", expr.FormatValue(5));

    expr.Change("Site(1V, 2V, 3V)");
    CHECK_EQUAL("2V", expr.FormatValue(2));
}

TEST(FormatValueArrays)
{
    Expr expr;
    expr.Change("Array(3V,2V,1V)");
    CHECK_EQUAL("2V", expr.FormatValue(ev_NoSite, {1}));
    
    expr.Change("Array(TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL, TM_RESULT:TM_NOTEST, TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL)");
    CHECK_EQUAL("TM_RESULT:TM_PASS", expr.FormatValue(ev_NoSite, {0}));
    CHECK_EQUAL("TM_RESULT:TM_FAIL", expr.FormatValue(ev_NoSite, {4}));

    expr.Change("Array(FALSE, TRUE, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE)");
    CHECK_EQUAL("FALSE", expr.FormatValue(ev_NoSite, {0}));
    CHECK_EQUAL("TRUE", expr.FormatValue(ev_NoSite, {1}));
    CHECK_EQUAL("TRUE", expr.FormatValue(ev_NoSite, {2}));
    CHECK_EQUAL("FALSE", expr.FormatValue(ev_NoSite, {3}));
    CHECK_EQUAL("FALSE", expr.FormatValue(ev_NoSite, {4}));
    CHECK_EQUAL("TRUE", expr.FormatValue(ev_NoSite, {5}));
    CHECK_EQUAL("FALSE", expr.FormatValue(ev_NoSite, {6}));
    CHECK_EQUAL("TRUE", expr.FormatValue(ev_NoSite, {7}));

    expr.Change("Array(4,5,6,7)");
    CHECK_EQUAL("6", expr.FormatValue(ev_NoSite, {2}));

    expr.Change("Array(Site(1V,2V),3V)");
    CHECK_EQUAL("1V", expr.FormatValue(1, {0}));

    expr.Change("Array(Site(1V,2V),3V)");
    CHECK_EQUAL("2V", expr.FormatValue(2, {0}));

    expr.Change("Array(Site(1V,2V),3V)");
    CHECK_EQUAL("3V", expr.FormatValue(1, {1}));

    expr.Change("Array(Site(1V,2V),3V)");
    CHECK_EQUAL("3V", expr.FormatValue(2, {1}));
}

TEST(FormatValueMultiDimArrays)
{
    Expr expr;
    expr.Change("Array(Array(3V, 2V, 1V), Array(30V, 20V, 10V))");
    CHECK_EQUAL("2V", expr.FormatValue(ev_NoSite, {0, 1}));
    CHECK_EQUAL("20V", expr.FormatValue(ev_NoSite, {1, 1}));
    CHECK_EQUAL("30V", expr.FormatValue(ev_NoSite, {1, 0}));
    CHECK_EQUAL("1V", expr.FormatValue(ev_NoSite, {0, 2}));

    expr.Change("Array(Array(3V, 2V, Site(0.9V, 1V)), Array(30V, 20V, 10V))");
    CHECK_EQUAL("1V", expr.FormatValue(2, {0, 2}));
    CHECK_EQUAL("900mV", expr.FormatValue(1, {0, 2}));
    CHECK_EQUAL("10V", expr.FormatValue(1, {1, 2}));
}

TEST(FormatRangeScalar)
{
    Expr expr;
    expr.Change("1V");
    CHECK_EQUAL("1V", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("5V");
    CHECK_EQUAL("5V", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("2.0000000000000000e+01Foo");
    CHECK_EQUAL("20Foo", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("5MOO");
    CHECK_EQUAL("5MOO", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("5VHz");
    CHECK_EQUAL("5VHz", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("TM_RESULT:TM_PASS");
    CHECK_EQUAL("TM_RESULT:TM_PASS", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("FALSE");
    CHECK_EQUAL("FALSE", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("100");
    CHECK_EQUAL("100", expr.FormatRange(EV_CURTP->GetLoadedSites()));
}

TEST(FormatRangeMultiSite)
{
    Expr expr;
    expr.Change("Site(1V)");
    CHECK_EQUAL("1V..1V", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Site(TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL, TM_RESULT:TM_NOTEST, TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL)");
    CHECK_EQUAL("TM_RESULT:TM_PASS..TM_RESULT:TM_NOTEST", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Site(1V, 2V, 3V)");
    CHECK_EQUAL("1V..3V", expr.FormatRange(EV_CURTP->GetLoadedSites()));
}

TEST(FormatRangeArrays)
{
    Expr expr;
    expr.Change("Array(3V,2V,1V)");
    CHECK_EQUAL("1V..3V[3]", expr.FormatRange(EV_CURTP->GetLoadedSites()));
    
    expr.Change("Array(TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL, TM_RESULT:TM_NOTEST, TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL)");
    CHECK_EQUAL("TM_RESULT:TM_PASS..TM_RESULT:TM_NOTEST[5]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(FALSE, TRUE, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE)");
    CHECK_EQUAL("FALSE..TRUE[8]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(4,5,6,7)");
    CHECK_EQUAL("4..7[4]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Site(1V),3V)");
    CHECK_EQUAL("1V..3V[2]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Site(1V,2V),3V)");
    CHECK_EQUAL("1V..3V[2]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Site(1V,2V),3V)");
    CHECK_EQUAL("1V..3V[2]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Site(1V,2V),3V)");
    CHECK_EQUAL("1V..3V[2]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Site(1V,2V),3V)");
    CHECK_EQUAL("1V..3V[2]", expr.FormatRange(EV_CURTP->GetLoadedSites()));
}

TEST(FormatRangeMultiArrays)
{
    Expr expr;
    expr.Change("Array(Array(1V,4V),Array(2V,3V),Array(3V, 1V))");
    CHECK_EQUAL("1V..4V[3][2]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Array(Array(1V,10V),Array(9V,2V)),Array(Array(11V,10V),Array(4V,6V)),Array(Array(11V,9V), Array(1V,1V)))");
    CHECK_EQUAL("1V..11V[3][2][2]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Array(Array(Array(67V,99V,87V),Array(44V,8V,155V)),Array(Array(164V,9V,8V),Array(111V,13V,100V))),"
                "Array(Array(Array(88V,89V,99V),Array(101V,110V,105V)),Array(Array(77V,77V,77V),Array(164V,164V,7V))),"
                "Array(Array(Array(99V,88V,77V),Array(33V,30V,82V)), Array(Array(100V,100V,100V),Array(15V,16V,17V))))");
    CHECK_EQUAL("7V..164V[3][2][2][3]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Array(400V,882V,364V,101V,100V),Array(202V,333V,889V,444V,999V),Array(1000V,879V,945V,234V,114V))");
    CHECK_EQUAL("100V..1KV[3][5]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Array(400V,Site(882V,333V,465V),364V,101V,100V),Array(202V,333V,Site(104V,100V,50V),444V,999V),Array(1000V,879V,945V,234V,114V))");
    CHECK_EQUAL("50V..1KV[3][5]", expr.FormatRange(EV_CURTP->GetLoadedSites()));

    expr.Change("Array(Array(11.7,44.897),Array(666.5,3.99999),Array(3.2,100.1))");
    CHECK_EQUAL("3.2..666.5[3][2]", expr.FormatRange(EV_CURTP->GetLoadedSites()));
}

bool MyPreSetup()
{
    return true;
}

#include "expr/unit_test/getUNSOFile.h"
bool LoadMyUnso()
{
    const char* sourceFile = getUnso();

    bool dlstat = true;

    if (access(sourceFile, F_OK) == 0)
    {
        void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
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

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("AdapterBoard5Sites.uno", MyPreSetup, LoadMyUnso)

