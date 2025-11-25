////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  BinMapTest.cpp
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
TEST( BinMapSetup )
{
   EVO_BinMap* binmap = (EVO_BinMap*)TR_FindSymbol( "Hand_test", EV_BIN_MAP );
   CHECK( binmap );

   if( binmap )
      EV_CURTP->SetActiveBinMap( binmap );
}

//------------------------------------------------------------------------------
TEST( BinMap )
{
   StringS name( "Hand_test" );
   BinMap binmap( name );

   CHECK_EQUAL( 26, binmap.GetNumberOfBins() );
   CHECK_EQUAL( 1,  binmap.GetBinNumber( binmap.GetBin( 0 )));
   CHECK_EQUAL( 2,  binmap.GetBinNumber( binmap.GetBin( 1 )));
   CHECK_EQUAL( 3,  binmap.GetBinNumber( binmap.GetBin( 2 )));
   CHECK_EQUAL( 4,  binmap.GetBinNumber( binmap.GetBin( 3 )));
   CHECK_EQUAL( 4,  binmap.GetBinNumber( binmap.GetBin( 4 )));
   CHECK_EQUAL( 5,  binmap.GetBinNumber( binmap.GetBin( 5 )));
   CHECK_EQUAL( 5,  binmap.GetBinNumber( binmap.GetBin( 6 )));
   CHECK_EQUAL( 7,  binmap.GetBinNumber( binmap.GetBin( 7 )));
   CHECK_EQUAL( 6,  binmap.GetBinNumber( binmap.GetBin( 8 )));
   CHECK_EQUAL( 7,  binmap.GetBinNumber( binmap.GetBin( 9 )));
   CHECK_EQUAL( 7,  binmap.GetBinNumber( binmap.GetBin( 10 )));
   CHECK_EQUAL( 6,  binmap.GetBinNumber( binmap.GetBin( 11 )));
   CHECK_EQUAL( 6,  binmap.GetBinNumber( binmap.GetBin( 12 )));
   CHECK_EQUAL( 7,  binmap.GetBinNumber( binmap.GetBin( 13 )));
   CHECK_EQUAL( 7,  binmap.GetBinNumber( binmap.GetBin( 14 )));
   CHECK_EQUAL( 8,  binmap.GetBinNumber( binmap.GetBin( 15 )));
   CHECK_EQUAL( 7,  binmap.GetBinNumber( binmap.GetBin( 16 )));
   CHECK_EQUAL( 6,  binmap.GetBinNumber( binmap.GetBin( 17 )));
   CHECK_EQUAL( 8,  binmap.GetBinNumber( binmap.GetBin( 18 )));
   CHECK_EQUAL( 8,  binmap.GetBinNumber( binmap.GetBin( 19 )));
   CHECK_EQUAL( 8,  binmap.GetBinNumber( binmap.GetBin( 20 )));
   CHECK_EQUAL( 1,  binmap.GetBinNumber( binmap.GetBin( 21 )));
   CHECK_EQUAL( 1,  binmap.GetBinNumber( binmap.GetBin( 22 )));
   CHECK_EQUAL( 8,  binmap.GetBinNumber( binmap.GetBin( 23 )));
   CHECK_EQUAL( 1,  binmap.GetBinNumber( binmap.GetBin( 24 )));
   CHECK_EQUAL( 0,  binmap.GetBinNumber( binmap.GetBin( 25 )));

   StringS binname( "My_new_bin" );
   Bin bin( binname );
   binmap.SetBinNumber( bin, 10 );
   CHECK_EQUAL( 10, binmap.GetBinNumber( binmap.GetBin( 26 )));
   CHECK_EQUAL( 27, binmap.GetNumberOfBins() );

   binmap.RemoveBinNumber( bin );
   CHECK_EQUAL( 26, binmap.GetNumberOfBins() );
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL( "./binmap.uno" )

