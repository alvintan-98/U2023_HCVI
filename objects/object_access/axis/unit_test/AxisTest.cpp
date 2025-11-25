////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  AxisTest.cpp
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <Axis.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <sstream>

using namespace std;

// TESTINT IMPLEMENTATION ******************************************************
TEST(Axis)
{
   const char* name = "param_axis";
   Axis temp;
   CHECK( !temp.Valid() );
   Axis temp2(UTL_VOID);
   CHECK( !temp2.Valid() );
 
   Axis axis( name );

   CHECK_EQUAL(AXIS_EXPRESSION_VARIANCE, axis.GetVarianceType());
   CHECK_EQUAL(axis.GetVarianceType(0), axis.GetVarianceType());

   Axis axis2 = StringS(name);
   CHECK( axis.Valid() );
   CHECK( axis2.Valid() );
   Axis axis3(axis);
   CHECK_EQUAL(axis,axis3);

   temp = (Object)axis;
   temp2 = axis2;
   CHECK( temp.Valid() );
   CHECK( temp2.Valid() );

   CHECK_EQUAL( 1, axis.GetNumberOfVariances() );
   CHECK_EQUAL( 9, axis.GetNumberOfSteps() );
   CHECK_EQUAL( 1, axis.GetNumberOfParameters() );
   CHECK_EQUAL( axis.GetNumberOfParameters(), axis.GetNumberOfParameters( 0 ));

   Parameter param( axis.GetParameter() );
   CHECK( param.Valid() );

   CHECK_EQUAL( param, axis.GetParameter( 0 ));
   CHECK_EQUAL( param, axis.GetParameter( 0, 0 ));

   EVO_Axis* sAxis = ( EVO_Axis* )TR_FindSymbol( name, EV_AXIS );
   CHECK( sAxis );

   const char* title = "";
   if( sAxis ) title = sAxis->GetTitle();
   CHECK_EQUAL( title, axis.GetTitle() );

   axis.SetTitle("MyAxis");

   title = "";
   if( sAxis ) title = sAxis->GetTitle();
   CHECK_EQUAL( title, axis.GetTitle() );
   CHECK_EQUAL( "MyAxis", axis.GetTitle() );

   StringS tempTitle("MyAxis2");

   axis.SetTitle(tempTitle);
   title = "";
   if( sAxis ) title = sAxis->GetTitle();
   CHECK_EQUAL( title, axis.GetTitle() );
   CHECK_EQUAL( "MyAxis2", axis.GetTitle() );


   const char* unit = "";
   if( sAxis ) unit = sAxis->GetVarianceUnit( 0 );
   CHECK_EQUAL( unit, axis.GetUnits() );
   CHECK_EQUAL( axis.GetUnits(), axis.GetUnits( 0 ));

   FloatM beg( axis.GetStartValue() );
   CHECK( beg.Valid() );

   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
      CHECK_EQUAL( beg[*it], sAxis->GetStartValue( 0, *it ));

   {
      FloatM tmp( axis.GetStartValue( 0 ));
      CHECK( tmp.Valid() );
      CHECK_EQUAL( beg, tmp );
   }

   FloatM end( axis.GetStopValue() );
   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
      CHECK_EQUAL( end[*it], sAxis->GetStopValue( 0, *it ));

   {
      FloatM tmp( axis.GetStopValue( 0 ));
      CHECK( tmp.Valid() );
      CHECK_EQUAL( end, tmp );
   }

   CHECK_CLOSE( 1e+07,   axis.GetStartValue(0), 0.05);
   CHECK_CLOSE( 1e+06,    axis.GetStopValue(0), 0.05);

   int step = 5;
   FloatS1D values = axis.GetAllValues();

   FloatM val(values[step]);
   CHECK( val.Valid() );

   for(int it = 0; it < 8; ++it)
   {
      CHECK_CLOSE(1e+06, values[it] - values[it + 1], 0.05);
   }

   CHECK_EQUAL( -1, axis.GetPresentStep() );
   
//   EV_DebugDump( stdout, 0, EV_AXIS, name, TRUE );

   FloatM start;
   start[SITE_1] = 7;
   axis.SetStartValue( start );

   CHECK_EQUAL( start, axis.GetStartValue() );

   axis.SetStopValue( start );
   CHECK_EQUAL( start, axis.GetStopValue() );

   axis.SetStartValue( FloatM(0) );
   axis.SetStopValue(  FloatM(9) );

   CHECK_CLOSE( 0, axis.GetStartValue(), 0.05 );
   CHECK_CLOSE( 9, axis.GetStopValue(), 0.05 );
   CHECK_EQUAL("Hz",axis.GetUnits());

   values = axis.GetAllValues();
   for(int it = 0; it < 9; ++it)
   {
      CHECK_EQUAL(it, values[it]);
   }

   axis.SetStartValue("10Hz");
   axis.SetStopValue("19Hz");

   CHECK_CLOSE( 10, axis.GetStartValue(), 0.05 );
   CHECK_CLOSE( 19, axis.GetStopValue(), 0.05 );
   CHECK_EQUAL("Hz",axis.GetUnits());
}

TEST(Axis_Create)
{
    Axis axis1 = CreateAxis();
    CHECK(axis1.Valid());
    Axis axis2 = CreateAxis("TestAX1");
    CHECK(axis2.Valid());
    Axis axis3 = CreateAxis(StringS("TestAX2"));
    CHECK(axis3.Valid());
    Axis axis4 = Axis::Create();
    CHECK(axis4.Valid());
    Axis axis5 = Axis::Create(StringS("TestAX2"));
    CHECK(axis5.Valid());

    Axis fAxis = Axis::Find(StringS("TestAX1"));
    CHECK_EQUAL(axis2,fAxis);

    Parameter Param = "zt5";
    if ( Param.Valid() )
    {
        Axis AX1 = Axis::Create( "MyAxis" );
        CHECK( AX1.Valid() );

        if ( AX1.Valid() )
        {
            CHECK_EQUAL( 0, AX1.GetNumberOfVariances() );
            CHECK_EQUAL(20, AX1.GetNumberOfSteps() );
            AX1.SetParameter(Param);
            CHECK_EQUAL(Param, AX1.GetParameter());
            CHECK_EQUAL(Param, AX1.GetParameter(0));
            CHECK_EQUAL(Param, AX1.GetParameter(0,0));
            AX1.SetParameter(0, Param);
            CHECK_EQUAL(Param, AX1.GetParameter());
            CHECK_EQUAL(Param, AX1.GetParameter(0));
            CHECK_EQUAL(Param, AX1.GetParameter(0,0));
            AX1.SetParameter(0, 0, Param);
            CHECK_EQUAL(Param, AX1.GetParameter());
            CHECK_EQUAL(Param, AX1.GetParameter(0));
            CHECK_EQUAL(Param, AX1.GetParameter(0,0));

            // TODO: these generates expr parse error when converted
            // from parameter to expression variance
            //AX1.SetStartValue(FloatM(0));
            //AX1.SetStopValue(FloatM(0));
            AX1.SetStartValue("0s");
            AX1.SetStopValue("0s");

            cout << "-- 3 expected errors --" << endl;
            CHECK_EQUAL(UTL_VOID, AX1.GetParameter(1));
            CHECK_EQUAL(UTL_VOID, AX1.GetParameter(0,1));
            CHECK_EQUAL(UTL_VOID, AX1.GetParameter(1,0));
            cout << "-----------------------" << endl;

            AX1.SetNumberOfSteps(100);
            CHECK_EQUAL( 100, AX1.GetNumberOfSteps() );
            AX1.SetStartValue("5s + 2s");
            AX1.SetStopValue("5ns * 1e9");
            CHECK_CLOSE( 7, AX1.GetStartValue(), 0.01 );
            CHECK_CLOSE( 5, AX1.GetStopValue(), 0.01 );
            AX1.SetStartValue("2s");
            AX1.SetStopValue("1ns");
            CHECK_CLOSE( 2, AX1.GetStartValue(), 0.01 );
            CHECK_CLOSE( 1e-9, AX1.GetStopValue(), 0.01 );
            AX1.SetStartValue(0, "5s + 2s");
            AX1.SetStopValue(0, "5ns * 1e9");
            CHECK_CLOSE( 7, AX1.GetStartValue(), 0.01 );
            CHECK_CLOSE( 5, AX1.GetStopValue(), 0.01 );
            AX1.SetStartValue(0, FloatM(15));
            AX1.SetStopValue(0, FloatM(25));
            CHECK_CLOSE( 15, AX1.GetStartValue(), 0.01 );
            CHECK_CLOSE( 25, AX1.GetStopValue(), 0.01 );

            cout << "-- 4 expected errors --" << endl;
            AX1.SetStartValue(1, FloatM(100));
            AX1.SetStopValue(1, FloatM(200));
            AX1.SetStartValue(1, "5s + 2s");
            AX1.SetStopValue(1, "5ns * 1e9");
            cout << "-----------------------" << endl;

            CHECK_CLOSE( 15, AX1.GetStartValue(), 0.01 );
            CHECK_CLOSE( 25, AX1.GetStopValue(), 0.01 );
            AX1.SetStartValue(FloatM(10));
            AX1.SetStopValue(FloatM(5));
            CHECK_CLOSE( 10, AX1.GetStartValue(), 0.01 );
            CHECK_CLOSE( 5, AX1.GetStopValue(), 0.01 );
        }
        Axis AX2("MyAxis");
        CHECK(AX2.Valid());
        CHECK_CLOSE( 10, AX2.GetStartValue(), 0.01 );
        CHECK_CLOSE( 5, AX2.GetStopValue(), 0.01 );
        CHECK_EQUAL( 100, AX2.GetNumberOfSteps() );
        CHECK_EQUAL(Param, AX2.GetParameter());

        AX2.SetParameter(Param);

        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter(0));
        PinML abus = "Abus";
        AX2.ChangePinFilter(abus);
        CHECK_EQUAL(abus, AX2.GetPinFilter());
        AX2.SavePinFilter();
        AX2.ChangePinFilter(StringS(""));
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        AX2.ChangePinFilter("");
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        AX2.ChangePinFilter(0, StringS("Hbus"));
        CHECK_EQUAL(PinML("Hbus"), AX2.GetPinFilter());
        AX2.ChangePinFilter(0, "Hbus");
        CHECK_EQUAL(PinML("Hbus"), AX2.GetPinFilter());
        AX2.ChangePinFilter(0,StringS(""));
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        AX2.ChangePinFilter(0,"");
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        AX2.RestorePinFilter();
        CHECK_EQUAL(abus, AX2.GetPinFilter());

        AX2.SavePinFilter(0);
        AX2.ChangePinFilter("");
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        AX2.RestorePinFilter(0);
        CHECK_EQUAL(abus, AX2.GetPinFilter());

        cout << "-- 6 expected errors --" << endl;
        PinML voidPg(UTL_VOID);
        AX2.SavePinFilter();
        AX2.ChangePinFilter(1,"");
        CHECK_EQUAL(abus, AX2.GetPinFilter());
        AX2.RestorePinFilter();
        AX2.SavePinFilter();
        AX2.ChangePinFilter("100");
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        AX2.RestorePinFilter();
        AX2.SavePinFilter();
        AX2.ChangePinFilter(0,"100");
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        AX2.RestorePinFilter();
        AX2.SavePinFilter();
        AX2.ChangePinFilter(voidPg);
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        AX2.RestorePinFilter();
        AX2.SavePinFilter();
        AX2.ChangePinFilter(0,voidPg);
        CHECK_EQUAL(UTL_VOID, AX2.GetPinFilter());
        AX2.RestorePinFilter();
        AX2.SavePinFilter();
        AX2.ChangePinFilter(1,voidPg);
        CHECK_EQUAL(abus, AX2.GetPinFilter());
        AX2.RestorePinFilter();
        cout << "-----------------------" << endl;

        AX2.SetTitle("TestAxis");
        CHECK_EQUAL("TestAxis",AX2.GetTitle());
        AX2.SetTitle(StringS("TestAxis2"));
        CHECK_EQUAL("TestAxis2",AX2.GetTitle());
    }
}

TEST(ExprAxis)
{
    Axis axis("expr_axis");

    CHECK_EQUAL(1, axis.GetNumberOfVariances());

    CHECK_EQUAL(AXIS_EXPRESSION_VARIANCE, axis.GetVarianceType());
    CHECK_EQUAL(axis.GetVarianceType(0), axis.GetVarianceType());

    CHECK_EQUAL("My Comment",axis.GetComment());
    axis.SetComment("comment");
    CHECK_EQUAL("comment",axis.GetComment());

    CHECK_EQUAL(1, axis.GetNumberOfExpressions());
    FloatM pval = axis.GetPresentValue();
    CHECK_EQUAL("V", pval.GetUnits());
    CHECK_CLOSE(1.8, pval, 0.001);
    
    axis.GetPresentValue(0,1); // expected error
    axis.GetPresentValue(1,0); // expected error

    {
        std::stringstream strm;
        strm << axis.GetFunction();
        CHECK_EQUAL("4V", strm.str());
    }
    axis.SetFunction("5V");
    {
        std::stringstream strm;
        strm << axis.GetFunction();
        CHECK_EQUAL("5V", strm.str());
    }

    {
        std::stringstream strm;
        strm << axis.GetExpression();
        CHECK_EQUAL("1.8V", strm.str());
    }
    Expression expr("diag_levels.Vol.lv_norm");
    Expression backup = axis.GetExpression();
    axis.SetExpression(expr);
    {
        std::stringstream strm;
        strm << axis.GetExpression();
        CHECK_EQUAL("1.2V", strm.str());
    }
    pval = axis.GetPresentValue();
    CHECK_EQUAL("V", pval.GetUnits());
    CHECK_CLOSE(1.2, pval, 0.001);
    axis.SetExpression(backup);
    {
        std::stringstream strm;
        strm << axis.GetExpression();
        CHECK_EQUAL("1.8V", strm.str());
    }
    pval = axis.GetPresentValue();
    CHECK_EQUAL("V", pval.GetUnits());
    CHECK_CLOSE(1.8, pval, 0.001);

    axis.GetFunction(1); // expected error
    axis.GetExpression(0,1); // expected error
    axis.GetExpression(1,0); // expected error

    axis.SetFunction(2, "3V"); // expected error
    CHECK_EQUAL(1, axis.GetNumberOfVariances());

    axis.SetFunction(1, "3V");
    CHECK_EQUAL(2, axis.GetNumberOfVariances());
    CHECK_EQUAL(0, axis.GetNumberOfExpressions(1));
    {
        std::stringstream strm;
        strm << axis.GetFunction(1);
        CHECK_EQUAL("3V", strm.str());
    }

    CHECK_EQUAL(0, axis.GetNumberOfExpressions(1));
    axis.GetPresentValue(0,1); // expected error
    axis.GetPresentValue(1,1); // expected error
    axis.SetExpression(2, "diag_levels.Vil.lv_norm"); // expected error
    axis.SetExpression(0, 2, "diag_levels.Vil.lv_norm"); // expected error
    axis.SetExpression(0, 1, "diag_levels.Vil.lv_norm");
    axis.GetPresentValue(1,0); // expected error
    CHECK_EQUAL(2, axis.GetNumberOfExpressions(0));
    {
        std::stringstream strm;
        strm << axis.GetExpression(0,1);
        CHECK_EQUAL("0V", strm.str());
    }
    pval = axis.GetPresentValue(0,1);
    CHECK_EQUAL("V", pval.GetUnits());
    CHECK_CLOSE(0, pval, 0.001);
    CHECK_EQUAL(0, axis.GetNumberOfExpressions(1));
    axis.SetExpression(1, 0, "diag_levels.Iol.lv_norm");
    CHECK_EQUAL(1, axis.GetNumberOfExpressions(1));
    {
        std::stringstream strm;
        strm << axis.GetExpression(1,0);
        CHECK_EQUAL("2mA", strm.str());
    }
    pval = axis.GetPresentValue(1,0);
    CHECK_EQUAL("A", pval.GetUnits());
    CHECK_CLOSE(0.002, pval, 0.001);
}

TEST(GetFunction)
{
    Axis axis("FuncAxis");
    auto expr = axis.GetFunction();
    CHECK_EQUAL("selectx (#, 1.0V, 1.2V, 1.4V, 1.6V, 1.8V, 2.0V)", expr.GetInputString());
    axis.SetFunction("1V");
    CHECK_EQUAL("1V", expr.GetInputString());
    axis.SetFunction("selectx (#, 1.1V, 1.2V, 1.3V, 1.4V, 1.5V, 1.6V)");
    CHECK_EQUAL("selectx (#, 1.1V, 1.2V, 1.3V, 1.4V, 1.5V, 1.6V)", expr.GetInputString());
}

TEST(SetStartStopString)
{
    Axis axis("StartStopAxis");
    Expression start("StartStopAxis.V0.Start");
    Expression stop("StartStopAxis.V0.Stop");
    CHECK_EQUAL("0", start.GetInputString());
    CHECK_EQUAL("3", stop.GetInputString());

    StringM mval("1");
    axis.SetStartValue(mval);
    axis.SetStopValue(StringS("5"));
    CHECK_EQUAL("1", start.GetInputString());
    CHECK_EQUAL("5", stop.GetInputString());

    mval[SITE_2] = "2";
    mval[SITE_3] = "3";
    axis.SetStartValue(mval);
    CHECK_EQUAL("Site(1,2,3,1)", start.GetInputString());
}

void testLongNames(int nameSize)
{
    StringS marginSuffix = "";
    char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz1234567890_";
    
    int len = sizeof(letters);
    for (int it = 0; it < nameSize; ++it) {
        char nameLetter[2] = {letters[it % len], '\0'};
        marginSuffix += nameLetter;
    }
    
    Expression xParam = Expression::Create("MyXParam");
    Axis myXAxis = Axis::Create("XAxisName_" + marginSuffix);
    myXAxis.SetExpression("MyXParam");
    myXAxis.SetStartValue(0, "-1V");
    myXAxis.SetStopValue(0, "1V");
    myXAxis.SetNumberOfSteps(25);
    
    Expression yParam = Expression::Create("MyYParam");
    Axis myYAxis = Axis::Create("YAxisName_" + marginSuffix);
    myYAxis.SetExpression("MyYParam");
    myYAxis.SetStartValue(0, "-1V");
    myYAxis.SetStopValue(0, "1V");
    myYAxis.SetNumberOfSteps(25);
    
    Shmoo myShmoo = Shmoo::Create("ShmooName_" + marginSuffix);
    myShmoo.SetAxis(0, myXAxis);
    myShmoo.SetAxis(1, myYAxis);
    
    Margin myMargin = Margin::Create("MarginName_" + marginSuffix);
    myMargin.SetShmoo(0, myShmoo);
}
TEST(LongNames)
{
    int i = 0;
    static const int maxPassSize = 1 << 14;
    for (i = 1; i <= maxPassSize; i <<= 1)
    {
        std::cout << "Testing name " << i << " characters long (should pass)" << std::endl;
        testLongNames(i);
    }

    static const int maxFailParseSize = 1 << 16;
    for (; i <= maxFailParseSize; i <<= 1)
    {
        std::cout << "Testing name " << i << " characters long (should fail to parse)" << std::endl;
        testLongNames(i);
    }
}

TEST(GetAllValues) {
    Axis axis("expr_axis");

    double startValue = 4.0;
    double stopValue = 6.0;
    int numberOfSteps = 20;
    axis.SetFunction("");
    axis.SetStartValue(FloatM(startValue));
    axis.SetStopValue(FloatM(stopValue));
    axis.SetNumberOfSteps(numberOfSteps);

    // axis.GetValue is expected to fail because we're not in context.
    cout << "-- 1 expected error  --" << endl;
    FloatM stepValue = axis.GetValue(0);
    cout << "-----------------------" << endl;
    CHECK_EQUAL(UTL_VOID, stepValue);
    Expression expression = axis.GetExpression();
    ExprAttributeInfo expressionAttributes = expression.GetAttributes();
    CHECK_EQUAL(false, expressionAttributes.IsJammed);

    FloatS1D values = axis.GetAllValues();
    double expectedValue = startValue;
    double increment = (stopValue - startValue) / (double) numberOfSteps;
    double *start = NULL, *stop = NULL;
    values.GetPointers(start, stop);
    double *cur = start;
    for (int it = 0; it <= numberOfSteps; it++) {
        CHECK_CLOSE(((double) expectedValue), *cur, 0.001);
        expectedValue += increment;
        ++cur;
    }
}
 

// *****************************************************************************

bool PreSetup(void)
{
    Expr::SetProcessType(EXPR_PROC_EXEC); // for ExprVariance which does assignment
    return true;
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP( "./PWT.uno", PreSetup );
