////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  OpVarTest.cpp
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TestProg.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

// TESTINT IMPLEMENTATION ******************************************************
TEST(OpVarSetup)
{
   EVO_Option* op = (EVO_Option*)TR_FindSymbol( "Disable_Microflow_tests",
                                                EV_TEST_OPTIONS );
   CHECK( op );
}

//------------------------------------------------------------------------------
TEST( OpVar )
{
   StringS name( "Characterize_device" );
   OpVar opvar( name );
   CHECK( opvar != UTL_VOID );
   
   CHECK_EQUAL( opvar.GetDirection(),  OPVAR_INPUT );
   opvar.SetDirection( OPVAR_OUTPUT );
   CHECK_EQUAL( opvar.GetDirection(),  OPVAR_OUTPUT );

   CHECK_EQUAL( opvar.GetMode(), OPVAR_PROD );
   opvar.SetMode( OPVAR_ENG );
   CHECK_EQUAL( opvar.GetMode(), OPVAR_ENG );

   const char* nn( "Disable_Microflow_tests" );
   OpVar dmt( nn );
   CHECK( dmt != UTL_VOID );
   
   CHECK_EQUAL( dmt.GetMode(), OPVAR_PROD );
   CHECK_EQUAL( nn, dmt.GetName() );
   
   opvar = dmt;
   CHECK_EQUAL( nn, opvar.GetName() );

   Expression ex = opvar.GetContent();
   CHECK_EQUAL( "0", ex.GetValue().GetText() );

   opvar.SetContent( StringS( "TRUE" ));
   CHECK_EQUAL( "1", ex.GetValue().GetText() );
   
   Expression expr( "1=4" );
   opvar.SetContent( expr );
   CHECK_EQUAL( "0", ex.GetValue().GetText() );

   expr.SetValue( "1=1" );
   opvar.SetContent( expr );
   CHECK_EQUAL( "1", ex.GetValue().GetText() );
}

TEST(Create)
{
    {
        OpVar b1(OpVar::Create());
        CHECK(b1.Valid());
        OpVar b2(OpVar::Create("MyOpVar"));
        CHECK(b2.Valid());
        OpVar b3(OpVar::Create(StringS("MyOpVar2")));
        CHECK(b3.Valid());
    }

    {
        OpVar b1(CreateOpVar());
        CHECK(b1.Valid());
        OpVar b2(CreateOpVar("MyOpVar3"));
        CHECK(b2.Valid());
        OpVar b3(CreateOpVar(StringS("MyOpVar4")));
        CHECK(b3.Valid());
    }
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL( "./opvar.uno" )

