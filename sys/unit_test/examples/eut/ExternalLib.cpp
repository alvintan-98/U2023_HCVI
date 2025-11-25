////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      ExternalLib.cpp
// Created:     Jul 12, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/12/07       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <unit_test/LtxUtso.h>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

TEST(ExternalLib)
{
   CHECK( true );
   CHECK_EQUAL( 1, 1 );
}

TEST(ExternalLib2)
{
   int fortyTwo = 42;
   CHECK( fortyTwo == 42 );
}

TEST(DoingAbortCheckPass)
{
    CHECK_ABORT_FAIL(true);
}

//==============================================================================
