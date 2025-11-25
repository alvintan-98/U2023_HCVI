////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      BitMapTest.cpp
// Created:     Sep 12, 2007
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/09/12       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <iostream>
#include <iomanip>
#include <sys/types.h>                  // for getpid()
#include <unistd.h>                     // for getpid()

using namespace std;

// IMPORT -- ENVISION LIBRARIES ***********************************************
#include <MemoryBitMap.hxx>
#include <dev/UTLDriverManager.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <VarSupport.h>

// CONSTANT DECLARATION ********************************************************

const char* SHIRLEY_DEBUG = getenv( "SHIRLEY_DEBUG" );
// SPR 137261 - Can't use the same filename for every run.

// GLOBAL VARIABLE DECLARATION *************************************************

struct StuckInfo
{
      bool my_yOriented;  // false    true
      int  my_ref;        // x        y
      int  my_from;       // y        x
      int  my_to;
      int  my_z;
      int  my_q;
} MyLogStuck[] = { { true,    1,   1,  30, 0, 0 },
                   { false,   0,  22,  36, 0, 0 },
                   { true,  150,   6,  19, 0, 0 },
                   { true,  201,   1,  10, 0, 0 },
                   { true,   34,  53,  60, 0, 0 },
                   { false,   1,   1,  99, 1, 0 },
                   { false,  63, 121, 135, 1, 0 } };

StuckInfo MyMarkLogStuck[] = { { false, 10, 20, 31, 1, 3 },
                               {  true, 15,  2, 12, 1, 3 },
                               {  true, 16,  8, 12, 3, 3 },
                               { false, 10, 20, 31, 3, 7 } };

struct SparseInfo
{
      int my_x;
      int my_y;
      int my_z;
      int my_q;
} MySparse[] = { { 45, 106, 1, 1 },
                 {  0, 222, 2, 1 },
                 { 11,  49, 3, 1 },
                 {  9,  47, 2, 2 },
                 { 50,  62, 3, 2 },
                 { 24, 255, 3, 2 },
                 { 50,  47, 3, 3 },
                 {  0, 175, 3, 5 },
                 { 38, 178, 2, 6 },
                 { 38, 178, 3, 7 } };

SparseInfo MyMarkSparse[] = { {  3,  9, 0, 0 },
                              {  1,  1, 1, 1 },
                              {  5,  7, 3, 1 },
                              {  1, 12, 1, 2 },
                              { 14, 27, 2, 2 },
                              { 10,  1, 1, 3 },
                              { 10,  2, 2, 4 },
                              { 10,  2, 2, 5 } };

int Fails = 0;

// CLASS IMPLEMENTATION ********************************************************

TEST(BitMapTest)
{
   BitMap fr( "Bitmap000" );
   fr.SetMemoryDescriptor( MemoryDescriptor::Find( "Mem1" ));
 
   MemoryDescriptor md = fr.GetMemoryDescriptor();
   CHECK_EQUAL( StringS( "Mem1" ), md.GetName() );

   fr.Reset();
   Fails = 0;
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( BITMAP_LOGICAL ));

   fr.SetConfiguration( 6, 8, 2, 8 );
   BitMapConfiguration config = fr.GetConfiguration();
   CHECK( config.Mem.Valid() );
   CHECK( config.Mem.GetTypeLock() );
   CHECK_EQUAL( StringS( "Mem1" ), config.Mem.GetName() );
   CHECK_EQUAL(                64, config.NumXValues );
   CHECK_EQUAL(               256, config.NumYValues );
   CHECK_EQUAL(                 4, config.NumZValues );
   CHECK_EQUAL(                 8, config.NumQValues );
   CHECK_EQUAL(               512, config.NumRowValues );
   CHECK_EQUAL(              1024, config.NumColValues );

   for( int ii = 0; ii < EV_DIM( MySparse ); ++ii )
      CHECK_EQUAL( ++Fails, fr.AddFail( SITE_1,
                                        MySparse[ii].my_x,
                                        MySparse[ii].my_y,
                                        MySparse[ii].my_z,
                                        MySparse[ii].my_q ));

   for( int ii = 0; ii < EV_DIM( MyLogStuck ); ++ii )
      for( int jj = MyLogStuck[ii].my_from; jj <= MyLogStuck[ii].my_to; ++jj )
         if( MyLogStuck[ii].my_yOriented )
            CHECK_EQUAL( ++Fails, fr.AddFail( SITE_1,
                                              jj,
                                              MyLogStuck[ii].my_ref,
                                              MyLogStuck[ii].my_z,
                                              MyLogStuck[ii].my_q ));
         else
            CHECK_EQUAL( ++Fails, fr.AddFail( SITE_1,
                                              MyLogStuck[ii].my_ref,
                                              jj,
                                              MyLogStuck[ii].my_z,
                                              MyLogStuck[ii].my_q ));

   IntM FailsM(0);
   FailsM[SITE_1] = Fails;

   CHECK_EQUAL( 0, fr.GetNumberOfRawFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

   CHECK_EQUAL( 0, fr.GetNumberOfRawFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL( FailsM, fr.GetNumberOfRawFails( BITMAP_LOGICAL ));

   CHECK_EQUAL(  0, fr.GetNumberOfSparseFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL(  EV_DIM( MySparse ), fr.GetNumberOfSparseFails( SITE_1, BITMAP_LOGICAL ));

   IntM SparseM(0);
   SparseM[SITE_1] = EV_DIM ( MySparse );

   CHECK_EQUAL(  0, fr.GetNumberOfSparseFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL(  SparseM, fr.GetNumberOfSparseFails( BITMAP_LOGICAL ));

   CHECK_EQUAL(   0, fr.GetNumberOfStuckFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( 184, fr.GetNumberOfStuckFails( SITE_1, BITMAP_LOGICAL ));

   IntM StuckM(0);
   StuckM[SITE_1] = 184;

   CHECK_EQUAL(   0, fr.GetNumberOfStuckFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL( StuckM, fr.GetNumberOfStuckFails( BITMAP_LOGICAL ));

   char bitmapFileName[30];
   snprintf(bitmapFileName, 30, "bitmap.%d.bmap", getpid());

   // Save in current directory
   CHECK( fr.SaveToCache( bitmapFileName ));
   CHECK( fr.LoadFromCache( bitmapFileName ));

   // Delete it
   unlink(bitmapFileName);

   // Save in /tmp
   CHECK( fr.SaveToCache( bitmapFileName, "/tmp" ));

   // Delete it
   char bitmapPathName[34];
   snprintf(bitmapPathName, 34, "/tmp/%s", bitmapFileName);
   unlink(bitmapPathName);
}

//------------------------------------------------------------------------------
TEST(BitMapCopy)
{
   BitMap fr( "Bitmap000" );
   BitMapConfiguration config = fr.GetConfiguration();

   BitMap to( "Bitmap001" );
   CHECK_EQUAL( 6, to.GetIdentifier() );

   to.SetMemoryDescriptor( config.Mem );
   to.SetConfiguration( 6,
                        8,
                        2,
                        config.NumQValues );
   to.AccumulateFails( fr );

   IntM FailsM(0);
   FailsM[SITE_1] = Fails;

   CHECK_EQUAL(     0, to.GetNumberOfRawFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( Fails, to.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

   CHECK_EQUAL(     0, to.GetNumberOfRawFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL( FailsM, to.GetNumberOfRawFails( BITMAP_LOGICAL ));

   CHECK_EQUAL(  0, to.GetNumberOfSparseFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL(  EV_DIM( MySparse ), to.GetNumberOfSparseFails( SITE_1, BITMAP_LOGICAL ));

   IntM SparseM(0);
   SparseM[SITE_1] = EV_DIM ( MySparse );

   CHECK_EQUAL(  0, to.GetNumberOfSparseFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL(  SparseM, to.GetNumberOfSparseFails( BITMAP_LOGICAL ));

   CHECK_EQUAL(   0, to.GetNumberOfStuckFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( 184, to.GetNumberOfStuckFails( SITE_1, BITMAP_LOGICAL ));

   IntM StuckM(0);
   StuckM[SITE_1] = 184;

   CHECK_EQUAL(   0, to.GetNumberOfStuckFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL( StuckM, to.GetNumberOfStuckFails( BITMAP_LOGICAL ));

   BitMapSparseFailS sparse = to.GetRawFails( SITE_1, BITMAP_LOGICAL, -1 );
   CHECK_EQUAL( Fails, sparse.NumRecords );

   for( int ii = 0; ii < 30; ++ii )
   {
      if( SHIRLEY_DEBUG )
         cout << setw( 4 ) << ii << ") "
              << setw( 4 ) << sparse.XVals[ii]
              << setw( 4 ) << sparse.YVals[ii]
              << setw( 4 ) << sparse.ZVals[ii]
              << setw( 4 ) << sparse.QVals[ii]
              << endl;

      CHECK_EQUAL( ii+1, sparse.XVals[ii] );
      CHECK_EQUAL(    1, sparse.YVals[ii] );
      CHECK_EQUAL(    0, sparse.ZVals[ii] );
      CHECK_EQUAL(    0, sparse.QVals[ii] );
   }

   sparse = to.GetSparseFails( SITE_1, BITMAP_LOGICAL );
   CHECK_EQUAL( EV_DIM( MySparse ), ( int )sparse.NumRecords );
   for( int ii = 0; ii < sparse.NumRecords; ++ii )
   {
      int jj = ii;
      if( ii == 4 ) jj++;
      if( ii == 5 ) jj--;

      if( SHIRLEY_DEBUG )
         cout << setw( 4 ) << ii << ") "
              << "X[" << setw( 4 ) << MySparse[jj].my_x << "," << setw( 4 ) << sparse.XVals[ii] << "] "
              << "Y[" << setw( 4 ) << MySparse[jj].my_y << "," << setw( 4 ) << sparse.YVals[ii] << "] "
              << "Z[" << setw( 4 ) << MySparse[jj].my_z << "," << setw( 4 ) << sparse.ZVals[ii] << "] "
              << "Q[" << setw( 4 ) << MySparse[jj].my_q << "," << setw( 4 ) << sparse.QVals[ii] << "] "
              << endl;

      CHECK_EQUAL( MySparse[jj].my_x, sparse.XVals[ii] );
      CHECK_EQUAL( MySparse[jj].my_y, sparse.YVals[ii] );
      CHECK_EQUAL( MySparse[jj].my_z, sparse.ZVals[ii] );
      CHECK_EQUAL( MySparse[jj].my_q, sparse.QVals[ii] );
   }

   BitMapStuckFailS stuck = to.GetStuckFails( SITE_1, BITMAP_LOGICAL );
   CHECK_EQUAL( EV_DIM( MyLogStuck ), ( int )stuck.NumRecords );

   for( int ii = 0; ii < stuck.NumRecords; ++ii )
   {
      if( SHIRLEY_DEBUG )
         cout << setw( 4 ) << ii << ") "
              << "Y[" << MyLogStuck[ii].my_yOriented << "," << stuck.YOriented[ii] << "] "
              << "R[" << setw( 4 ) << MyLogStuck[ii].my_ref << "," << setw( 4 ) << stuck.Ref[ii] << "] "
              << "F[" << setw( 4 ) << MyLogStuck[ii].my_from << "," << setw( 4 ) << stuck.From[ii] << "] "
              << "T[" << setw( 4 ) << MyLogStuck[ii].my_to << "," << setw( 4 ) << stuck.To[ii] << "] "
              << "Z[" << setw( 4 ) << MyLogStuck[ii].my_z << "," << setw( 4 ) << stuck.ZVals[ii] << "] "
              << "Q[" << setw( 4 ) << MyLogStuck[ii].my_q << "," << setw( 4 ) << stuck.QVals[ii] << "] "
              << endl;

      CHECK_EQUAL( MyLogStuck[ii].my_yOriented, stuck.YOriented[ii] );
      CHECK_EQUAL(       MyLogStuck[ii].my_ref, stuck.Ref[ii] );
      CHECK_EQUAL(      MyLogStuck[ii].my_from, stuck.From[ii] );
      CHECK_EQUAL(        MyLogStuck[ii].my_to, stuck.To[ii] );
      CHECK_EQUAL(         MyLogStuck[ii].my_z, stuck.ZVals[ii] );
      CHECK_EQUAL(         MyLogStuck[ii].my_q, stuck.QVals[ii] );
   }
}

//------------------------------------------------------------------------------
TEST(PhysicalBitMap)
{
   BitMap fr( "xbitmap6" );
   CHECK_EQUAL( 13, fr.GetIdentifier() );
   fr.SetMemoryDescriptor( MemoryDescriptor::Find( "Mark1" ));
 
   MemoryDescriptor md = fr.GetMemoryDescriptor();
   CHECK_EQUAL( StringS( "Mark1" ), md.GetName() );

   EV_MemoryDescriptor* mm = ( EV_MemoryDescriptor* )TR_FindSymbol( "Mark1" );
   if( mm )
   {
      mm->GenerateLookups();
      ev_VMBitMap& map  = ev_MemDescBitMaps[13];
      map.Config( LoadedSites.GetLargestSite(), mm->GetPackedAddrs() );
   }

   fr.Reset();
   Fails = 0;
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( BITMAP_LOGICAL ));

   fr.SetConfiguration( 4, 5, 2, 8 );
   BitMapConfiguration config = fr.GetConfiguration();
   CHECK( config.Mem.Valid() );
   CHECK( config.Mem.GetTypeLock() );
   CHECK_EQUAL( StringS( "Mark1" ), config.Mem.GetName() );
   CHECK_EQUAL(                 16, config.NumXValues );
   CHECK_EQUAL(                 32, config.NumYValues );
   CHECK_EQUAL(                  4, config.NumZValues );
   CHECK_EQUAL(                  8, config.NumQValues );
   CHECK_EQUAL(                128, config.NumRowValues );
   CHECK_EQUAL(                128, config.NumColValues );
   CHECK_EQUAL( false, fr.SaveToCache( "nosuchfile.bmap", "/garbage/no.such.directory" ));

   for( int ii = 0; ii < EV_DIM( MyMarkLogStuck ); ++ii )
      for( int jj = MyMarkLogStuck[ii].my_from; jj <= MyMarkLogStuck[ii].my_to; ++jj )
         if( MyMarkLogStuck[ii].my_yOriented )
            CHECK_EQUAL( ++Fails, fr.AddFail( SITE_1,
                                              jj,
                                              MyMarkLogStuck[ii].my_ref,
                                              MyMarkLogStuck[ii].my_z,
                                              MyMarkLogStuck[ii].my_q ));
         else
            CHECK_EQUAL( ++Fails, fr.AddFail( SITE_1,
                                              MyMarkLogStuck[ii].my_ref,
                                              jj,
                                              MyMarkLogStuck[ii].my_z,
                                              MyMarkLogStuck[ii].my_q ));

   for( int ii = 0; ii < EV_DIM( MyMarkSparse ); ++ii )
      CHECK_EQUAL( ++Fails, fr.AddFail( SITE_1,
                                        MyMarkSparse[ii].my_x,
                                        MyMarkSparse[ii].my_y,
                                        MyMarkSparse[ii].my_z,
                                        MyMarkSparse[ii].my_q ));

   IntM FailsM(0);
   FailsM[SITE_1] = Fails;

   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

   CHECK_EQUAL( FailsM, fr.GetNumberOfRawFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL( FailsM, fr.GetNumberOfRawFails( BITMAP_LOGICAL ));

   IntM SparseM(0);
   SparseM[SITE_1] = 8;

   CHECK_EQUAL(  8, fr.GetNumberOfSparseFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL(  EV_DIM( MyMarkSparse ), fr.GetNumberOfSparseFails( SITE_1, BITMAP_LOGICAL ));

   CHECK_EQUAL(  SparseM, fr.GetNumberOfSparseFails( BITMAP_PHYSICAL ));
   SparseM[SITE_1] = EV_DIM( MyMarkSparse );
   CHECK_EQUAL(  SparseM, fr.GetNumberOfSparseFails( BITMAP_LOGICAL ));

   IntM StuckM(0);
   StuckM[SITE_1] = 36;

   CHECK_EQUAL( 36, fr.GetNumberOfStuckFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( 36, fr.GetNumberOfStuckFails( SITE_1, BITMAP_LOGICAL ));

   CHECK_EQUAL( StuckM, fr.GetNumberOfStuckFails( BITMAP_PHYSICAL ));
   CHECK_EQUAL( StuckM, fr.GetNumberOfStuckFails( BITMAP_LOGICAL ));

   int max = 10;
   BitMapSparseFailS sparse = fr.GetRawFails( SITE_1, BITMAP_PHYSICAL, max );
   CHECK_EQUAL( max, sparse.NumRecords );

   for( int ii = 3; ii < max; ++ii )
   {
      if( SHIRLEY_DEBUG )
         cout << setw( 4 ) << ii << ") "
              << setw( 4 ) << sparse.XVals[ii]
              << setw( 4 ) << sparse.YVals[ii]
              << endl;

      CHECK_EQUAL(      64, sparse.XVals[ii] );
      CHECK_EQUAL( ii + 47, sparse.YVals[ii] );
   }

   sparse = fr.GetRawFails( SITE_1, BITMAP_LOGICAL, -1 );
   CHECK_EQUAL( Fails, sparse.NumRecords );
   for( int ii = 15; ii <= 26; ++ii )
   {
      if( SHIRLEY_DEBUG )
         cout << setw( 4 ) << ii << ") "
              << setw( 4 ) << sparse.XVals[ii]
              << setw( 4 ) << sparse.YVals[ii]
              << setw( 4 ) << sparse.ZVals[ii]
              << setw( 4 ) << sparse.QVals[ii]
              << endl;

      CHECK_EQUAL(     10, sparse.XVals[ii] );
      CHECK_EQUAL( ii + 5, sparse.YVals[ii] );
      CHECK_EQUAL(      1, sparse.ZVals[ii] );
      CHECK_EQUAL(      3, sparse.QVals[ii] );
   }

   sparse = fr.GetSparseFails( SITE_1, BITMAP_LOGICAL );
   CHECK_EQUAL( EV_DIM( MyMarkSparse ), ( int )sparse.NumRecords );
   for( int ii = 0; ii < sparse.NumRecords; ++ii )
   {
      if( SHIRLEY_DEBUG )
         cout << setw( 4 ) << ii << ") "
              << "X[" << setw( 4 ) << MyMarkSparse[ii].my_x << "," << setw( 4 ) << sparse.XVals[ii] << "] "
              << "Y[" << setw( 4 ) << MyMarkSparse[ii].my_y << "," << setw( 4 ) << sparse.YVals[ii] << "] "
              << "Z[" << setw( 4 ) << MyMarkSparse[ii].my_z << "," << setw( 4 ) << sparse.ZVals[ii] << "] "
              << "Q[" << setw( 4 ) << MyMarkSparse[ii].my_q << "," << setw( 4 ) << sparse.QVals[ii] << "] "
              << endl;

      CHECK_EQUAL( MyMarkSparse[ii].my_x, sparse.XVals[ii] );
      CHECK_EQUAL( MyMarkSparse[ii].my_y, sparse.YVals[ii] );
      CHECK_EQUAL( MyMarkSparse[ii].my_z, sparse.ZVals[ii] );
      CHECK_EQUAL( MyMarkSparse[ii].my_q, sparse.QVals[ii] );
   }

   int RowSparse[] = { 27, 34, 34, 9, 78, 78, 72, 67 };
   int ColSparse[] = { 97, 69, 85, 3, 17, 58, 90, 33 };

   sparse = fr.GetSparseFails( SITE_1, BITMAP_PHYSICAL );
   CHECK_EQUAL( EV_DIM( MyMarkSparse ), ( int )sparse.NumRecords );
   for( int ii = 0; ii < sparse.NumRecords; ++ii )
   {
      if( SHIRLEY_DEBUG )
         cout << setw( 4 ) << ii << ") "
              << "R[" << setw( 4 ) << RowSparse[ii] << "," << setw( 4 ) << sparse.XVals[ii] << "] "
              << "C[" << setw( 4 ) << ColSparse[ii] << "," << setw( 4 ) << sparse.YVals[ii] << "] "
              << endl;

      CHECK_EQUAL( RowSparse[ii], sparse.XVals[ii] );
      CHECK_EQUAL( ColSparse[ii], sparse.YVals[ii] );
   }

   BitMapStuckFailS stuck = fr.GetStuckFails( SITE_1, BITMAP_LOGICAL );
   CHECK_EQUAL( EV_DIM( MyMarkLogStuck ), ( int )stuck.NumRecords );

   for( int ii = 0; ii < stuck.NumRecords; ++ii )
   {
      if( SHIRLEY_DEBUG )
         cout << setw( 4 ) << ii << ") "
              << "Y[" << MyMarkLogStuck[ii].my_yOriented << "," << stuck.YOriented[ii] << "] "
              << "R[" << setw( 4 ) << MyMarkLogStuck[ii].my_ref << "," << setw( 4 ) << stuck.Ref[ii] << "] "
              << "F[" << setw( 4 ) << MyMarkLogStuck[ii].my_from << "," << setw( 4 ) << stuck.From[ii] << "] "
              << "T[" << setw( 4 ) << MyMarkLogStuck[ii].my_to << "," << setw( 4 ) << stuck.To[ii] << "] "
              << "Z[" << setw( 4 ) << MyMarkLogStuck[ii].my_z << "," << setw( 4 ) << stuck.ZVals[ii] << "] "
              << "Q[" << setw( 4 ) << MyMarkLogStuck[ii].my_q << "," << setw( 4 ) << stuck.QVals[ii] << "] "
              << endl;

      CHECK_EQUAL( MyMarkLogStuck[ii].my_yOriented, stuck.YOriented[ii] );
      CHECK_EQUAL(       MyMarkLogStuck[ii].my_ref, stuck.Ref[ii] );
      CHECK_EQUAL(      MyMarkLogStuck[ii].my_from, stuck.From[ii] );
      CHECK_EQUAL(        MyMarkLogStuck[ii].my_to, stuck.To[ii] );
      CHECK_EQUAL(         MyMarkLogStuck[ii].my_z, stuck.ZVals[ii] );
      CHECK_EQUAL(         MyMarkLogStuck[ii].my_q, stuck.QVals[ii] );
   }

   StuckInfo MyMarkPhyStuck[] = { {  true,  58,  80,  91, 0, 0 },
                                  {  true, 117, 112, 123, 0, 0 },
                                  { false,  64,  50,  60, 0, 0 },
                                  { false,  95, 115, 119, 0, 0 } };

   stuck = fr.GetStuckFails( SITE_1, BITMAP_PHYSICAL );
   CHECK_EQUAL( EV_DIM( MyMarkLogStuck ), ( int )stuck.NumRecords );

   for( int ii = 0; ii < stuck.NumRecords; ++ii )
   {
      if( SHIRLEY_DEBUG )
         cout << setw( 4 ) << ii << ") "
              << "Y[" << MyMarkPhyStuck[ii].my_yOriented << "," << stuck.YOriented[ii] << "] "
              << "R[" << setw( 4 ) << MyMarkPhyStuck[ii].my_ref << "," << setw( 4 ) << stuck.Ref[ii] << "] "
              << "F[" << setw( 4 ) << MyMarkPhyStuck[ii].my_from << "," << setw( 4 ) << stuck.From[ii] << "] "
              << "T[" << setw( 4 ) << MyMarkPhyStuck[ii].my_to << "," << setw( 4 ) << stuck.To[ii] << "] "
              << endl;
   }

   CHECK_EQUAL( false, fr.LoadFromCache( "nosuchfile.bmap", "/nowhere" ));

   fr.Reset();
   Fails = 0;
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));
}

//------------------------------------------------------------------------------
TEST(MSiteBitMap)
{
   BitMap fr( "BMem1" );
   fr.SetMemoryDescriptor( MemoryDescriptor::Find( "MemDscp1" ));

   MemoryDescriptor md = fr.GetMemoryDescriptor();
   CHECK_EQUAL( StringS( "MemDscp1" ), md.GetName() );

   Fails = 0;
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_PHYSICAL ));
   CHECK_EQUAL( Fails, fr.GetNumberOfRawFails( SITE_1, BITMAP_LOGICAL ));

   fr.SetConfiguration( 4, 2, 0, 8 );
   BitMapConfiguration config = fr.GetConfiguration();
   CHECK( config.Mem.Valid() );
   CHECK( config.Mem.GetTypeLock() );
   CHECK_EQUAL( StringS( "MemDscp1" ), config.Mem.GetName() );
   CHECK_EQUAL(                    16, config.NumXValues );
   CHECK_EQUAL(                     4, config.NumYValues );
   CHECK_EQUAL(                     0, config.NumZValues );
   CHECK_EQUAL(                     8, config.NumQValues );
   CHECK_EQUAL(                    32, config.NumRowValues );
   CHECK_EQUAL(                    16, config.NumColValues );

   StuckInfo memDscpStuck[] = { { false, 15,  0,  3, 0, 4 },
                                {  true,  0, 12, 15, 0, 5 },
                                {  true,  3,  0, 10, 0, 5 },
                                { false, 10,  0,  3, 0, 4 },
                                {  true,  2,  6,  9, 0, 5 } };

   int failsSite[] = { 0, 0 };
   for( int ii = 0; ii < EV_DIM( memDscpStuck ); ++ii )
      for( int jj = memDscpStuck[ii].my_from; jj <= memDscpStuck[ii].my_to; ++jj )
         if( memDscpStuck[ii].my_yOriented )
            CHECK_EQUAL( ++failsSite[ii%2],
                         fr.AddFail( (( ii % 2 ) == 0 ? SITE_1 : SITE_2 ),
                                     jj,
                                     memDscpStuck[ii].my_ref,
                                     memDscpStuck[ii].my_z,
                                     memDscpStuck[ii].my_q ));
         else
            CHECK_EQUAL( ++failsSite[ii%2],
                         fr.AddFail( (( ii % 2 ) == 0 ? SITE_1 : SITE_2 ),
                                     memDscpStuck[ii].my_ref,
                                     jj,
                                     memDscpStuck[ii].my_z,
                                     memDscpStuck[ii].my_q ));
   SparseInfo memDscpSparse[] = {
                                  {  7, 3, 0, 1 },
                                  { 11, 1, 0, 1 },
                                  {  5, 2, 0, 1 },
                                  {  0, 1, 0, 2 },
                                  {  3, 1, 0, 2 },
                                  {  9, 1, 0, 2 },
                                  {  7, 1, 0, 3 },
                                  {  6, 3, 0, 4 } };

   for( int ii = 0; ii < EV_DIM( memDscpSparse ); ++ii )
      CHECK_EQUAL( ++failsSite[ii%2],
                   fr.AddFail( (( ii % 2 ) == 0 ? SITE_1 : SITE_2 ),
                               memDscpSparse[ii].my_x,
                               memDscpSparse[ii].my_y,
                               memDscpSparse[ii].my_z,
                               memDscpSparse[ii].my_q ));

   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
   {
      CHECK_EQUAL(                  0, fr.GetNumberOfRawFails( *it, BITMAP_PHYSICAL ));
      CHECK_EQUAL( failsSite[*it - 1], fr.GetNumberOfRawFails( *it, BITMAP_LOGICAL ));

      CHECK_EQUAL(  0, fr.GetNumberOfSparseFails( *it, BITMAP_PHYSICAL ));
      CHECK_EQUAL(  4, fr.GetNumberOfSparseFails( *it, BITMAP_LOGICAL ));

      CHECK_EQUAL(  0, fr.GetNumberOfStuckFails( *it, BITMAP_PHYSICAL ));
      CHECK_EQUAL((( *it == SITE_1 ) ? 16 : 6 ),
                  fr.GetNumberOfStuckFails( *it, BITMAP_LOGICAL ));
   }

   BitMapSparseFailM sparse = fr.GetRawFails( BITMAP_LOGICAL, -1 );
   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
   {
      CHECK_EQUAL( failsSite[*it - 1], sparse.NumRecords[*it] );

      for( int ii = 4; ii < 7; ++ii )
      {
         if( SHIRLEY_DEBUG )
            cout << setw( 4 ) << *it << ":"
                 << setw( 4 ) << ii << ") "
                 << setw( 4 ) << sparse.XVals[*it][ii]
                 << setw( 4 ) << sparse.YVals[*it][ii]
                 << setw( 4 ) << sparse.ZVals[*it][ii]
                 << setw( 4 ) << sparse.QVals[*it][ii]
                 << endl;

            CHECK_EQUAL( (( *it == SITE_1 ) ? 15 : 10 ), sparse.XVals[*it][ii] );
            CHECK_EQUAL( ii - 4, sparse.YVals[*it][ii] );
            CHECK_EQUAL(      0, sparse.ZVals[*it][ii] );
            CHECK_EQUAL(      4, sparse.QVals[*it][ii] );
      }
   }

   sparse = fr.GetSparseFails( BITMAP_LOGICAL );
   for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
   {
      CHECK_EQUAL( 4, sparse.NumRecords[*it] );

      for( int ii = 0; ii < sparse.NumRecords[*it]; ++ii )
      {
         int jj = ii * 2 + (( *it == SITE_1 ) ? 0 : 1 );
         if( SHIRLEY_DEBUG )
            cout << setw( 2 ) << *it << ":"
                 << setw( 2 ) << jj << ","
                 << setw( 2 ) << ii << ") "
                 << setw( 4 ) << sparse.XVals[*it][ii]
                 << setw( 4 ) << sparse.YVals[*it][ii]
                 << setw( 4 ) << sparse.ZVals[*it][ii]
                 << setw( 4 ) << sparse.QVals[*it][ii]
                 << endl;

         CHECK_EQUAL( memDscpSparse[jj].my_x, sparse.XVals[*it][ii] );
         CHECK_EQUAL( memDscpSparse[jj].my_y, sparse.YVals[*it][ii] );
         CHECK_EQUAL( memDscpSparse[jj].my_z, sparse.ZVals[*it][ii] );
         CHECK_EQUAL( memDscpSparse[jj].my_q, sparse.QVals[*it][ii] );
      }
   }

   BitMapStuckFailM stuck = fr.GetStuckFails( BITMAP_LOGICAL );
   CHECK_EQUAL( 2, stuck.NumRecords[SITE_2] );

   for( int ii = 0; ii < stuck.NumRecords[SITE_1]; ++ii )
   {
      int jj = ii * 2;
      if( SHIRLEY_DEBUG )
         cout << setw( 2 ) << jj << ","
              << setw( 2 ) << ii << ") "
              << "Y[" << memDscpStuck[ii].my_yOriented << "," << stuck.YOriented[SITE_1][ii] << "] "
              << "R[" << setw( 4 ) << memDscpStuck[jj].my_ref  << "," << setw( 4 ) << stuck.Ref  [SITE_1][ii] << "] "
              << "F[" << setw( 4 ) << memDscpStuck[jj].my_from << "," << setw( 4 ) << stuck.From [SITE_1][ii] << "] "
              << "T[" << setw( 4 ) << memDscpStuck[jj].my_to   << "," << setw( 4 ) << stuck.To   [SITE_1][ii] << "] "
              << "Q[" << setw( 4 ) << memDscpStuck[jj].my_q    << "," << setw( 4 ) << stuck.QVals[SITE_1][ii] << "] "
              << endl;

      CHECK_EQUAL( memDscpStuck[jj].my_yOriented, stuck.YOriented[SITE_1][ii] );
      CHECK_EQUAL(       memDscpStuck[jj].my_ref, stuck.Ref      [SITE_1][ii] );
      CHECK_EQUAL(      memDscpStuck[jj].my_from, stuck.From     [SITE_1][ii] );
      CHECK_EQUAL(        memDscpStuck[jj].my_to, stuck.To       [SITE_1][ii] );
      CHECK_EQUAL(         memDscpStuck[jj].my_q, stuck.QVals    [SITE_1][ii] );
   }
}

TEST(Create)
{
    {
        BitMap b1(BitMap::Create());
        CHECK(b1.Valid());
        BitMap b2(BitMap::Create("MyBitmap"));
        CHECK(b2.Valid());
        BitMap b3(BitMap::Create(StringS("MyBitmap2")));
        CHECK(b3.Valid());
    }

    {
        BitMap b1(CreateBitMap());
        CHECK(b1.Valid());
        BitMap b2(CreateBitMap("MyBitmap3"));
        CHECK(b2.Valid());
        BitMap b3(CreateBitMap(StringS("MyBitmap4")));
        CHECK(b3.Valid());
    }
}

//------------------------------------------------------------------------------
bool setupVMBitMap( void )
{
   SharedMemory::lock shmLock;

   if( SHIRLEY_DEBUG ) EV_DebugDump( stdout, 0, EV_MEMORY_DESCRIPTOR, NULL, true );

   int total = TR_GetNumOfNames( EV_MEMORY_DESCRIPTOR );
   BaseSymbol** obj = new BaseSymbol*[total+1];
   memset( obj, 0, sizeof( BaseSymbol* ) * total );

   int num = EV_GetObjectPtrList( obj, total, EV_MEMORY_DESCRIPTOR );
   for( int ii = 0; ii < num; ++ii )
      if( obj[ii] ) (( EV_MemoryDescriptor* )obj[ii] )->GenerateLookups();

   if( obj ) delete[] obj;
   return true;
}

bool PreSetup(void)
{
#if 0
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();
#endif

    return true;
}


//==============================================================================
const char* files[] = { "./bitmap.uno",
                        "./MSiteBitMap.uno",
                        NULL };
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP( "./bitmap.uno", PreSetup, setupVMBitMap );
