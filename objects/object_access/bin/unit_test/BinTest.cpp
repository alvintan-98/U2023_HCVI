////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  BinTest.cpp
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
#include <BaseObjSupport.h>

using namespace std;

// TESTINT IMPLEMENTATION ******************************************************
TEST(BinMapSetup)
{
   EVO_BinMap* binmap = (EVO_BinMap*)TR_FindSymbol( "Hand_test", EV_BIN_MAP );
   CHECK( binmap );

   if( binmap )
   {
      EV_CURTP->SetActiveBinMap( binmap );
   }

   EVO_Bin * bin = (EVO_Bin*)TR_FindSymbol("Pass_4MHz", EV_BIN );

   if (bin)
   {
       cout << "..." << endl;
       EV_RUNMODE run_mode = EV_CURTP->GetRunMode();
       EV_CURTP->SetRunMode(EV_TP_TEST);
       bin->IncPerSiteCount();
       bin->IncPerSiteCount();
       bin->IncPerSiteCount();
       EV_CURTP->SetRunMode(run_mode);
   }
}

//------------------------------------------------------------------------------
TEST(Bin)
{
   StringS name( "Pass_4MHz" );
   Bin bin( name );

   CHECK_EQUAL( 3, bin.GetBinNumber() );
   CHECK_EQUAL( PASS_BIN, bin.GetBinStatus() );
   CHECK_EQUAL( INT_MAX, bin.GetMaxCount() );
   CHECK_EQUAL( 3, bin.GetSoftBinNumber() );
   CHECK_EQUAL( 3, bin.GetTotalCount() );

   bin.SetSoftBinNumber( 22 );
   CHECK_EQUAL( 22, bin.GetSoftBinNumber() );

   bin.SetBinNumber( 23 );
   CHECK_EQUAL( 23, bin.GetBinNumber() );

   bin.SetBinStatus( FAIL_BIN );
   CHECK_EQUAL( FAIL_BIN, bin.GetBinStatus() );

   bin.SetMaxCount( 100 );
   CHECK_EQUAL( 100, bin.GetMaxCount() );
   
   CHECK_EQUAL( 3, bin.GetTotalCount() );

   Bin bin1 = bin;
   CHECK_EQUAL( 22, bin1.GetSoftBinNumber() );
   CHECK_EQUAL( 23, bin1.GetBinNumber() );
   CHECK_EQUAL( FAIL_BIN, bin1.GetBinStatus() );
   CHECK_EQUAL( 100, bin1.GetMaxCount() );
   CHECK_EQUAL( 3, bin1.GetTotalCount() );

   Bin bin2( "Pass_5MHz" );
   CHECK_EQUAL( 2, bin2.GetBinNumber() );
   CHECK_EQUAL( PASS_BIN, bin2.GetBinStatus() );
   CHECK_EQUAL( INT_MAX, bin2.GetMaxCount() );
   CHECK_EQUAL( 2, bin2.GetSoftBinNumber() );
   CHECK_EQUAL( 0, bin2.GetTotalCount() );

   CHECK_EQUAL(3, bin.GetBinCount());
   CHECK_EQUAL(3, bin1.GetBinCount());
   CHECK_EQUAL(0, bin2.GetBinCount());

   bin2 = bin1;
   CHECK_EQUAL( 22, bin2.GetSoftBinNumber() );
   CHECK_EQUAL( 23, bin2.GetBinNumber() );
   CHECK_EQUAL( FAIL_BIN, bin2.GetBinStatus() );
   CHECK_EQUAL( 100, bin2.GetMaxCount() );
   CHECK_EQUAL( 3, bin2.GetTotalCount() );


   CHECK_EQUAL(3, bin.GetBinCount());
   CHECK_EQUAL(3, bin1.GetBinCount());
   CHECK_EQUAL(3, bin2.GetBinCount());

   // shouldn't be able to set
//    bin2.SetBinNumber( -40 );
//    CHECK_EQUAL( 23, bin.GetBinNumber() );
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL( "./bin.uno" );
