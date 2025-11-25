////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  MemoryDescriptorTest.cpp
// Created: Friday June 29, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/06/29       Initial implementation, rajanee_UTL_114804
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <object_load.hxx>
#include <TestProg.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <VarSupport.h>

// GLOBAL VARIABLES ************************************************************
const char*      MD_Name = "memDescMZE08192047161";
MemoryDescriptor MemDscp( MD_Name );

// TESTINT IMPLEMENTATION ******************************************************
TEST(LoadboardSetup)
{
   Loadboard* lb = ( Loadboard* )TR_FindSymbol( "FT_GHT_490", EV_LOADBOARD );
   CHECK( lb );

   if( lb )
   {
      EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
      CHECK_EQUAL( SITE_1, LoadedSites.GetLargestSite() );
   }
}

//------------------------------------------------------------------------------
TEST(MemoryDescriptor)
{
   StringS name( "memDescBRYE01024009080" );
   MemoryDescriptor md( name );

   CHECK( md.GetIdentifier() >= 0 );
   CHECK_EQUAL( 9215, md.GetMaxFailSetting() );
   CHECK_EQUAL(    0, md.GetLatency() );
   CHECK_EQUAL(    7, md.GetRowSize() );
   CHECK_EQUAL(    7, md.GetColumnSize() );

   int numBuses = md.GetNumberOfBusses();
   CHECK_EQUAL( numBuses, 3 );

   int      numPins[] = { 7, 3, 9 };
   char     busName[] = { 'X', 'Y', 'Q' };
   unsigned numVals[] = { 128, 8, 9 };
   const char* pinName[] = { "dummyAddrX0", "dummyAddrY0", "dummyDataQ000" };
   for( int ii = 0; ii < numBuses; ++ii )
   {
      MemoryBusInfo busInfo = md.GetBusInfo( ii );
      CHECK_EQUAL( numPins[ii], busInfo.NumberOfPins );
      CHECK_EQUAL( busName[ii], busInfo.BusName );
      CHECK_EQUAL( numVals[ii], busInfo.NumberOfValues );
      CHECK_EQUAL( numPins[ii], busInfo.Pins.GetNumPins() );
      CHECK_EQUAL( pinName[ii], busInfo.Pins[0] );
   }

   Object obj( Object::Find( name ));
   CHECK_EQUAL(      false, obj.GetTypeLock() );
   CHECK_EQUAL( OBJ_MEMORY, obj.GetType() );

   md = obj;
   CHECK( md.GetTypeLock() );

   md.SetMaxFailSetting( 8000 );
   CHECK_EQUAL( 8000, md.GetMaxFailSetting() );
}

//------------------------------------------------------------------------------
TEST(GlobalMemDesc)
{
   CHECK( MemDscp.GetIdentifier() >= 0 );
   CHECK_EQUAL( 385023, MemDscp.GetMaxFailSetting() );
   CHECK_EQUAL(      0, MemDscp.GetLatency() );
   CHECK_EQUAL(      9, MemDscp.GetRowSize() );
   CHECK_EQUAL(     10, MemDscp.GetColumnSize() );

   int numBuses = MemDscp.GetNumberOfBusses();
   CHECK_EQUAL( numBuses, 3 );

   int      numPins[] = { 9, 4, 47 };
   char     busName[] = { 'X', 'Y', 'Q' };
   unsigned numVals[] = { 512, 16, 47 };
   const char* pinName[] = { "dummyAddrX1", "dummyAddrY1", "dummyDataQ001" };
   for( int ii = 0; ii < numBuses; ++ii )
   {
      MemoryBusInfo busInfo = MemDscp.GetBusInfo( busName[ii] );
      CHECK_EQUAL( numPins[ii], busInfo.NumberOfPins );
      CHECK_EQUAL( busName[ii], busInfo.BusName );
      CHECK_EQUAL( numVals[ii], busInfo.NumberOfValues );
      CHECK_EQUAL( numPins[ii], busInfo.Pins.GetNumPins() );
      CHECK_EQUAL( pinName[ii], busInfo.Pins[1] );
   }

   MemoryDescriptor md( MemoryDescriptor::Find( MD_Name ));
   CHECK( md.Valid() ); // Check to see if the object found

   md = MemoryDescriptor::Find( "NonExist" );
   CHECK( !md.Valid() ); // Check to see if the object found
   CHECK( Object::Find( MD_Name ) == MemDscp );
}

//------------------------------------------------------------------------------
TEST(MemDescCopyConstructor)
{
   MemoryDescriptor md( MemDscp );
   CHECK_EQUAL( MemDscp.GetIdentifier(), md.GetIdentifier() );
   CHECK_EQUAL( 385023, md.GetMaxFailSetting() );
   CHECK_EQUAL(      0, md.GetLatency() );
   CHECK_EQUAL(      9, md.GetRowSize() );
   CHECK_EQUAL(     10, md.GetColumnSize() );

   int numBuses = md.GetNumberOfBusses();
   CHECK_EQUAL( numBuses, 3 );

   int      numPins[] = { 9, 4, 47 };
   char     busName[] = { 'X', 'Y', 'Q' };
   unsigned numVals[] = { 512, 16, 47 };
   const char* pinName[] = { "dummyAddrX0", "dummyAddrY0", "dummyDataQ000" };
   for( int ii = 0; ii < numBuses; ++ii )
   {
      MemoryBusInfo busInfo = md.GetBusInfo( busName[ii] );
      CHECK_EQUAL( numPins[ii], busInfo.NumberOfPins );
      CHECK_EQUAL( busName[ii], busInfo.BusName );
      CHECK_EQUAL( numVals[ii], busInfo.NumberOfValues );
      CHECK_EQUAL( numPins[ii], busInfo.Pins.GetNumPins() );
      CHECK_EQUAL( pinName[ii], busInfo.Pins[0] );
   }
}

//------------------------------------------------------------------------------
TEST(DestroyMemDesc)
{
   BaseSymbol* sym = TR_FindSymbol( MD_Name );
   sym->Rename( "shirley" );
   CHECK( MemDscp.Valid() );
//   sym->Destruct();
}

//------------------------------------------------------------------------------
bool setScramble( MemoryDescriptor& the_md, const unsigned the_vals[] )
{
   int       max = 6;
   unsigned size = 1;
   for( int ii = 0; ii < 4; ii++ ) size *= the_vals[ii];

   IntS1D ary[] = { IntS1D( size ),
                    IntS1D( size ),
                    IntS1D( size ),
                    IntS1D( size ),
                    IntS1D( size ),
                    IntS1D( size ) };

   for( int ii = 0; ii < max; ++ii )
   {
      int value = 1;
      int aSize = the_vals[ii];
      if( ii < 4 )
         for( int ll = 0; ll < ii; ++ll ) value *= the_vals[ll];
      else
      {
         aSize = 1 << the_vals[ii];
         if( ii == 4 ) value = 1 << the_vals[ii+1];
      }

      for( int jj = 0; jj < size; ++jj )
         ary[ii][jj] = aSize - (( jj / value ) % aSize ) - 1;
   }

   the_md.SetScrambleTable( the_vals[4], the_vals[5],
                        ary[0],
                        ary[1],
                        ary[2],
                        ary[3],
                        ary[4],
                        ary[5] );
   return true;
}

//------------------------------------------------------------------------------
TEST(MemDescScramble)
{
   ObjectProcess::StandAloneLoading( "./flm.uno" );
   const char* name = "ZF_mem";

   EV_MemoryDescriptor* obj = ( EV_MemoryDescriptor* )TR_FindSymbol( name );
   obj->GenerateLookups(); // Need to do this so I can get Row/Value

   MemoryDescriptor md( MemoryDescriptor::Find( name ));
   CHECK_EQUAL( OBJ_MEMORY, md.GetType() );

   unsigned numVals[] = { 8, 4, 2, 2, 3, 4 };

   int cc = 0;
   for( int qq = 0; qq < numVals[3]; ++qq )
      for( int zz = 0; zz < numVals[2]; ++zz )
         for( int yy = 0; yy < numVals[1]; ++yy, ++cc )
         {
            CHECK_EQUAL( 4, md.GetRowValue( 4, yy, zz, qq ));
            CHECK_EQUAL( cc, md.GetColumnValue( 4, yy, zz, qq ));
         }

   setScramble( md, numVals );

   int colValue[] = { 4, 12 };
   for( int qq = 0; qq < numVals[3]; ++qq )
      for( int zz = 0; zz < numVals[2]; ++zz )
         for( int yy = 0; yy < numVals[1]; ++yy )
         {
            int rr =  ( qq * 4 ) + ( zz * 2 ) + ( yy / 2 );
            int cc = colValue[ yy % 2 ];
            CHECK_EQUAL( rr, md.GetRowValue( 4, yy, zz, qq ));
            CHECK_EQUAL( cc, md.GetColumnValue( 4, yy, zz, qq ));
         }
}

// *****************************************************************************

TEST(CallConstructors)
{
    const char * name = "memDescBRYE01024009080";
    const StringS s1(name);
    MemoryDescriptor o1;
    MemoryDescriptor o2(name);
    MemoryDescriptor o3(s1);
    Object obj(name);
    o1 = o2;
    CHECK_EQUAL(o1,o2);
    o1 = obj;
    CHECK_EQUAL(o1,obj);

    MemoryDescriptor o4(MemoryDescriptor::Find(name));
    MemoryDescriptor o5(MemoryDescriptor::Find(s1));

    CHECK_EQUAL(o4,o2);
    CHECK_EQUAL(o5,o2);

    MemoryDescriptor o6(UTL_VOID);
    CHECK(!o6.Valid());
}

// *****************************************************************************
bool setupFunction()
{
   SharedMemory::lock shmLock;
   EV_CURTP->setSessionType( EVX_UNISON_SESSION_TYPE );
   ObjectProcess::StandAloneLoading( "./device.uno" );
   ObjectProcess::StandAloneLoading( "./memdesc.uno" );
//   EV_DebugDump( stdout, 0, EV_MEMORY_DESCRIPTOR, "memDescBRYE01024009080", TRUE );

   return true;
}

SIMPLE_RUN_ALL_WITH_SETUP( setupFunction );

