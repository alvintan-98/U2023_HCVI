////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      SoftwareTest.cpp
// Created:     Jul 12, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/12/07       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <string>
#include <iostream>
#include <cstring>

using namespace std;

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <unit_test/LtxSutMacros.h>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

TEST(DoingGeneralCheck)
{
   CHECK( true );
   CHECK( 1 );
   CHECK( 1.0 );
   CHECK( "A String" );

   string* sss = NULL;
   CHECK( sss == NULL );
}

//------------------------------------------------------------------------------
TEST(DoingCheckEqual)
{
   CHECK_EQUAL( 1, 1 );
   CHECK_EQUAL( 1.24, 1.24 );
   CHECK_EQUAL( true, 1 );

   // String section of check equal
   const char* str_const = "a string";
   char* just_str = strdup( str_const );
   CHECK_EQUAL( str_const[0], just_str[0] );

   CHECK_EQUAL( "bool", "bool" );
   CHECK_EQUAL( just_str, just_str );
   CHECK_EQUAL( just_str, str_const );
   CHECK_EQUAL( str_const, just_str );

   if( just_str ) free( just_str );
}

//------------------------------------------------------------------------------
TEST(DoingRangeCheck)
{
   CHECK_CLOSE( 5, 7, 3 );
   CHECK_CLOSE( 1.00, 0.96, 0.05 );
   CHECK_CLOSE( 'f', 'a', 10 );
}

//------------------------------------------------------------------------------
TEST(DoingAbortCheckPass)
{
    CHECK_ABORT_FAIL(true);
}

//==============================================================================

SIMPLE_RUN_ALL()
