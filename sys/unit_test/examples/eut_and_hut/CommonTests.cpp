//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: CommonTests.cpp
// Created: Oct 22, 2007
// Description:
//   An example of using the same external test sources for an EUT and for an HUT.
//   This is the common external tests.
//


#include <unit_test/LtxUtso.h>

TEST(ExternalLib)
{
   CHECK( true );
   CHECK_EQUAL( 1, 1 );
}

TEST(ExternalFail)
{
   CHECK_EQUAL( 2, 2 );
}
