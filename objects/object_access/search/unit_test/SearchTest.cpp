////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  SearchTest.cpp
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include "EVO_Variance.hxx"
#include "EVO_Parameter.hxx"

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
// TESTINT IMPLEMENTATION ******************************************************
TEST(Loaded)
{
   EVO_Axis* axis = (EVO_Axis*)TR_FindSymbol( "Hold_axis" );
   CHECK( axis );
}

TEST(Search)
{
   const StringS s1("Search1");
   Search sch = Search::Create( "Search2" );
   CHECK( sch.Valid() );

   Search sr1 = Search::Create( s1 );
   CHECK( sr1.Valid() );

   Axis axis = Axis::Find( "Hold_axis" );
   CHECK( axis.Valid() );

   sch.SetAxis( axis );

   CHECK_EQUAL( axis, sch.GetAxis() );

   CHECK_EQUAL( "No errors.", sch.GetErrorString( SEARCH_NO_ERRORS ));
   CHECK_EQUAL( "This site was not executed.", sch.GetErrorString( SEARCH_NO_EXEC ));
   
   CHECK_EQUAL( 0, sch.GetNumberOfDependants() );
   CHECK_EQUAL( 10000, sch.GetNumberOfSteps() );

   SearchErrorsM error = sch.Execute( SEARCH_BINARY );
   CHECK_EQUAL( 7, error[SITE_1] );
   CHECK_EQUAL( -1, sch.GetPresentStep( SITE_1 ) );
   CHECK_EQUAL( -1, sch.GetLastPassStep() );
   CHECK_EQUAL( -1, sch.GetLastFailStep() );
   CHECK_EQUAL( UTL_FAIL_VALUE, sch.GetValue() );
   CHECK_EQUAL( UTL_FAIL_VALUE, sch.GetLastPass() );
   CHECK_EQUAL( UTL_FAIL_VALUE, sch.GetLastFail() );

   axis = Axis::Find( "Iil_axis" );
   CHECK( axis.Valid() );

   sch.SetAxis( axis );
   CHECK_EQUAL( axis, sch.GetAxis() );

   CHECK_EQUAL( 0, sch.GetNumberOfDependants() );
   CHECK_EQUAL( 50, sch.GetNumberOfSteps() );

   error = sch.Execute( SEARCH_BINARY );
   CHECK_EQUAL( 7, error[SITE_1] );
   CHECK_EQUAL( -1, sch.GetPresentStep( SITE_1 ) );
   CHECK_EQUAL( -1, sch.GetLastPassStep() );
   CHECK_EQUAL( -1, sch.GetLastFailStep() );
   CHECK_EQUAL( UTL_FAIL_VALUE, sch.GetValue() );
   CHECK_EQUAL( UTL_FAIL_VALUE, sch.GetLastPass() );
   CHECK_EQUAL( UTL_FAIL_VALUE, sch.GetLastFail() );
   
   SearchErrorsS ee = sch.ExecuteStep( 10 );
   CHECK_EQUAL( 7, ee );
   CHECK_EQUAL( -1, sch.GetPresentStep( SITE_1 ) );

   Search sch1;
   sch1 = Search::Create();
   CHECK( sch1.Valid() );
   Search sch2 = Search::Create();
   CHECK( sch2.Valid() );
}

TEST(Temp)
{
    Parameter Param = "Per";
    StringS SearchName = "MySearch";
    IntS NumberSteps = 100;
    FloatM StartAt(1),EndAt(100);
    Search Src = Search::Create(SearchName);
    StringS AxisName = SearchName;
    AxisName += "_Axis";
    Axis AX1 = Axis::Create(AxisName);
    EVO_Axis* axis = (EVO_Axis*)TR_FindSymbol( (const char *)AxisName );

    CHECK(AX1.Valid());

    AX1.SetParameter(Param);
    AX1.SetNumberOfSteps(NumberSteps);
    AX1.SetStartValue(StartAt);
    AX1.SetStopValue(EndAt);
    Src.SetAxis(AX1);

    CHECK(Src.Valid());

    EVO_Parameter* param = (EVO_Parameter*)TR_FindSymbol( "Per" );
    CHECK(param);
    Expr* paramee = param->GetMaskedExpr();
    CHECK(paramee);

    /* cannot test like this since parameter variance is converted to expression variance
    axis->SaveState();
    CHECK_EQUAL("1s", paramee->GetValue(NATURAL_FORMAT));
    paramee->Jam(10.0);
    CHECK_EQUAL("10s", paramee->GetValue(NATURAL_FORMAT));
    Src.Restore(true);
    axis->SaveState();
    CHECK_EQUAL("1s", paramee->GetValue(NATURAL_FORMAT));
    paramee->Jam(10.0);
    CHECK_EQUAL("10s", paramee->GetValue(NATURAL_FORMAT));
    Src.Restore(false);
    CHECK_EQUAL("1s", paramee->GetValue(NATURAL_FORMAT));
    */
}

TEST(CreateSearch)
{
   Search sch1;
   sch1 = CreateSearch();
   CHECK( sch1.Valid() );
   Search sch2 = CreateSearch();
   CHECK( sch2.Valid() );

   const StringS s1("Search3");
   Search sch = CreateSearch( "Search4" );
   CHECK( sch.Valid() );

   Search sr1 = CreateSearch( s1 );
   CHECK( sr1.Valid() );
}

// *****************************************************************************

TEST(CallConstructors)
{
    const char * name = "Search1";
    const StringS s1(name);
    Search o1;
    Search o2(name);
    Search o3(s1);
    Object obj(name);
    o1 = o2;
    CHECK_EQUAL(o1,o2);
    o1 = obj;
    CHECK_EQUAL(o1,obj);

    Search o4(Search::Find(name));
    Search o5(Search::Find(s1));

    CHECK_EQUAL(o4,o2);
    CHECK_EQUAL(o5,o2);

    Search o6(UTL_VOID);
    CHECK(!o6.Valid());
}

// *****************************************************************************
#include <dev/UTLDriverManager.h>
bool PreSetup(void)
{
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();

    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP( "./axis.uno", PreSetup );

