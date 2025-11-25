////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      AnotherExternalLib.cpp
// Created:     Jul 12, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/12/07       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <unit_test/LtxUtso.h>

// Test implimentation *********************************************************

TEST(AnotherExternalLib)
{
   CHECK( true );
   CHECK_EQUAL( 1, 1 );
}

TEST(AnotherExternalLib2)
{
   int fortyTwo = 42;
   CHECK( fortyTwo == 42 );
}

//==============================================================================
