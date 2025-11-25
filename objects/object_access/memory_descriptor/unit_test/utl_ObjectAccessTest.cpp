////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      utl_ObjectAccessTest.cpp
// Created:     Oct 02, 2007
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/10/02       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <iostream>
#include <iomanip>
#include <sys/time.h>
using namespace std;

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <object_load.hxx>
#include <TestProg.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>             // global definitions
#include <utl_ObjectAccessor.h>

// CONSTANT DECLARATION ********************************************************
const char* SHIRLEY_DEBUG = getenv( "SHIRLEY_DEBUG" );
const char* SHIRLEY_SHOW  = getenv( "SHIRLEY_SHOW" );
const char* LocalVirtTest = "MyLocalVirtMemMemDscp";

// GLOBAL VARIABLE DECLARATION *************************************************
#if defined(QUANTIFY_BUILD)
#define NUM_LOOPS 1
#else
#define NUM_LOOPS 900000
#endif

// FORWARD REFERENCE ***********************************************************
const char* GetObjectTypeName( OBJECT_TYPE the_type );

//------------------------------------------------------------------------------
double ev_GetTime( void )
{
   double ret = 0.0;
#if !defined(QUANTIFY_BUILD)
   struct timeval value;
   if( gettimeofday( &value, NULL ) == 0 )
      ret = (( double )value.tv_sec + ((( double )value.tv_usec * 1e-6 )));
#endif
   return ret;
}

// UNIT TEST IMPLEMENTATION ****************************************************
void dumpDebugStuff( const char* the_line,
                     bool        the_display = false,
                     ev_type     the_type    = EV_NOTHING )
{
   if( !the_display && ( SHIRLEY_DEBUG == NULL )) return;

   if( the_line ) // the_line must be a single char string.
   {
      for( int ii = 0; ii < 79; ++ii ) cout << the_line;
      cout << endl;
   }

   utl_ObjectAccessor::instance().DebugDump( cout );

   if( the_type != EV_NOTHING )
   {
      cout << "========================================"
           << "========================================"
           << endl;
      EV_DebugDump( stdout, 0, the_type );
   }
}

//------------------------------------------------------------------------------
void displayResult( const char* the_title, double the_beg, double the_end,
                    const char* the_result = NULL,
                    unsigned    the_loops  = NUM_LOOPS )
{
#if !defined(QUANTIFY_BUILD)
   cout.setf( ios::fixed );
   cout.precision( 8 );

   cout.setf( ios::left );
   cout << "  " << setw( 33 ) << the_title << ": Took ";
   cout.unsetf( ios::left );

   double took = the_end - the_beg;
   double each = ( took / NUM_LOOPS ) * 1e9;

   cout << setw( 12 ) << took << "S ("
        << setw( 15 ) << each << "nS each)";
   if( the_result ) cout << the_result;
   cout << endl;

   cout.unsetf( ios::fixed );
#endif
}

//------------------------------------------------------------------------------
void displayResult( const char* the_title, double the_beg, double the_end,
                    bool        the_result,
                    unsigned    the_loops = NUM_LOOPS )
{
   std::stringstream str;
   str << " Result: " << ( the_result ? "success" : "FAILED" );
   displayResult( the_title, the_beg, the_end, str.str().c_str(), the_loops );
}

//------------------------------------------------------------------------------
void displayResult( const char*    the_title, double the_beg, double the_end,
                    hdr_index_type the_index,
                    const char*    the_name,
                    unsigned       the_loops = NUM_LOOPS )
{
   std::stringstream str;
   str << " Index[" << setw( 3 ) << the_index << "] = " << the_name;
   displayResult( the_title, the_beg, the_end, str.str().c_str(), the_loops );
}

//------------------------------------------------------------------------------
void displayResult( const char* the_title, double the_beg, double the_end,
                    OBJECT_TYPE the_type,
                    const char* the_name,
                    unsigned    the_loops = NUM_LOOPS )
{
   std::stringstream str;
   str << " Type[" << setw( 3 ) << the_type << ","
       << setw( 16 ) << GetObjectTypeName( the_type ) << "] = " << the_name;
   displayResult( the_title, the_beg, the_end, str.str().c_str(), the_loops );
}

//------------------------------------------------------------------------------
void displayResult( const char*    the_title, double the_beg, double the_end,
                    OBJECT_TYPE    the_type,
                    hdr_index_type the_index,
                    unsigned       the_loops = NUM_LOOPS )
{
   std::stringstream str;
   str << " Type[" << setw( 3 ) << the_type << ","
       << setw( 16 ) << GetObjectTypeName( the_type ) << "] = " << the_index;
   displayResult( the_title, the_beg, the_end, str.str().c_str(), the_loops );
}

//------------------------------------------------------------------------------
void displayResult( const char* the_title, double the_beg, double the_end,
                    BaseSymbol* the_object,
                    const char* the_name,
                    unsigned    the_loops = NUM_LOOPS )
{
   std::stringstream str;
   // 32_to_64_porting
   str << " Object[" << setw( 2 + (sizeof(BaseSymbol*) << 1) ) << the_object << ","
       << setw( 20 ) << ( the_object ? the_object->Id() : "" )
       << "] = " << the_name;
   displayResult( the_title, the_beg, the_end, str.str().c_str(), the_loops );
}

//------------------------------------------------------------------------------
void displayResult( const char*    the_title, double the_beg, double the_end,
                    BaseSymbol*    the_object,
                    hdr_index_type the_index,
                    unsigned       the_loops = NUM_LOOPS )
{
   std::stringstream str;
   // 32_to_64_porting
   str << " Object[" << setw( 2 + (sizeof(BaseSymbol*) << 1) ) << the_object << ","
       << setw( 20 ) << ( the_object ? the_object->Id() : "" )
       << "] = " << the_index;
   displayResult( the_title, the_beg, the_end, str.str().c_str(), the_loops );
}

//==============================================================================
void testCheckHandle( const char* the_name[] )
{
   double beg     = 0.0;
   bool   success = true;

   MemoryDescriptor fr( the_name[0] );
   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      success = utl_ObjectAccessor::instance().CheckHandle_Constructor( fr,
                                                                        OBJ_MEMORY );
   displayResult( "CheckHandle( object, type )", beg, ev_GetTime(), success );

   MemoryDescriptor to( the_name[1] );
   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      success = utl_ObjectAccessor::instance().CheckHandle_Constructor( fr,
                                                                        OBJ_MEMORY,
                                                                        to );
   displayResult( "CheckHandle( fr, type, to )", beg, ev_GetTime(), success );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      success = utl_ObjectAccessor::instance().CheckHandle_Assignment( fr,
                                                                       OBJ_MEMORY,
                                                                       to );
   displayResult( "CheckAssignment( fr, type, to )", beg, ev_GetTime(), success );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      success = utl_ObjectAccessor::instance().CheckHandle_Assignment( fr,
                                                                       OBJ_MEMORY );
   displayResult( "CheckAssignment( name, type )", beg, ev_GetTime(), success );

   MemoryDescriptor tmp( MemoryDescriptor::Find( the_name[2] ));
   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      success = utl_ObjectAccessor::instance().CheckHandle_Method(( const Object& )tmp,
                                                                  OBJ_MEMORY );
   displayResult( "CheckConstMethod( name, type )", beg, ev_GetTime(), success );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      success = utl_ObjectAccessor::instance().CheckHandle_Method( tmp,
                                                                   OBJ_MEMORY );
   displayResult( "CheckNonConstMethod( name, type )", beg, ev_GetTime(), success );
}

//------------------------------------------------------------------------------
void testObjectAPI( const char* the_name[], bool the_shared )
{
   double           beg   = 0.0;
   OBJECT_TYPE     type   = OBJ_NO_TYPE;
   BaseSymbol*   object   = NULL;
   const char*     name   = NULL;
   hdr_index_type index[] = { 0, 0, 0, 0 };

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      index[0] = utl_ObjectAccessor::instance().FindIndex( the_name[0], OBJ_MEMORY );
   displayResult( "FindIndex( name, type )", beg, ev_GetTime(), index[0], the_name[0] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      index[1] = utl_ObjectAccessor::instance().GetIndex( the_name[1], OBJ_MEMORY );
   displayResult( "GetIndex( name, type )", beg, ev_GetTime(), index[1], the_name[1] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      index[2] = utl_ObjectAccessor::instance().FindIndex( the_name[2] );
   displayResult( "FindIndex( name )", beg, ev_GetTime(), index[2], the_name[2] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      index[3] = utl_ObjectAccessor::instance().GetIndex( the_name[3] );
   displayResult( "GetIndex( name )", beg, ev_GetTime(), index[3], the_name[3] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      type = utl_ObjectAccessor::instance().FindType( the_name[4] );
   displayResult( "FindType( name )", beg, ev_GetTime(), type, the_name[4] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      type = utl_ObjectAccessor::instance().FindType( index[3] );
   displayResult( "FindType( index )", beg, ev_GetTime(), type, index[3] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      object = utl_ObjectAccessor::instance().FindSymbol( the_name[5] );
   displayResult( "FindSymbol( name )", beg, ev_GetTime(), object, the_name[5] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      object = utl_ObjectAccessor::instance().FindSymbol( the_name[6], OBJ_MEMORY );
   displayResult( "FindSymbol( name, type )", beg, ev_GetTime(), object, the_name[6] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      object = utl_ObjectAccessor::instance().FindSymbol( the_name[6], OBJ_MEMORY );
   displayResult( "FindSymbol( name, type )", beg, ev_GetTime(), object, the_name[6] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      object = utl_ObjectAccessor::instance().FindSymbol( index[1] );
   displayResult( "FindSymbol( index )", beg, ev_GetTime(), object, index[1] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      utl_ObjectAccessor::instance().NotifyDelete( the_name[7] );
   displayResult( "NotifyDelete( name )", beg, ev_GetTime() );

   beg = ev_GetTime();
#if defined(NEW_STUFF)
// change Create(OBJ_MEMORY) to Create(OBJ_AXIS)
// because we don't allow creation of OBJ_MEMORY any more
   int numLoops = 10;
   for( int ii = 0; ii < numLoops; ++ii )
   {
      Object obj( Object::Create( OBJ_AXIS ));
   }
   displayResult( "Object::Create( type )", beg, ev_GetTime(),
                  ( const char* ) NULL, numLoops );
   
   {
      beg = ev_GetTime();
      Object obj( Object::Create( OBJ_AXIS ));
      {
         Object ref( obj );
      }
      displayResult( "Object::Create( type )", beg, ev_GetTime(),
                     obj.GetType(), obj.GetName(), 1 );
   }

   {
      beg = ev_GetTime();
      name = the_name[11];
      Object obj( Object::Create( name, OBJ_AXIS ));
      displayResult( "Object::Create( name, type )", beg, ev_GetTime(),
                     obj.GetType(), obj.GetName(), 1 );
      beg = ev_GetTime();
      unsigned index = utl_ObjectAccessor::instance().FindIndex( name );
      displayResult( "FindIndex( name )", beg, ev_GetTime(), index, name );

      {
         Object ref( obj );
         Object::Delete( obj );
      }
   }
#else
   displayResult( "Object::Create( type )", beg, ev_GetTime(),
                  OBJ_NO_TYPE, "", 1 );
#endif

   if( !the_shared ) return;

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      name = utl_ObjectAccessor::instance().GetName( index[3] );
   displayResult( "GetName( index )", beg, ev_GetTime(), index[3], name );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      type = utl_ObjectAccessor::instance().GetType( the_name[8] );
   displayResult( "GetType( name )", beg, ev_GetTime(), type, the_name[8] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      type = utl_ObjectAccessor::instance().GetType( index[0] );
   displayResult( "GetType( index )", beg, ev_GetTime(), type, index[0] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      object = utl_ObjectAccessor::instance().GetSymbol( the_name[9] );
   displayResult( "GetSymbol( name )", beg, ev_GetTime(), object, the_name[9] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      object = utl_ObjectAccessor::instance().GetSymbol( the_name[10], OBJ_MEMORY );
   displayResult( "GetSymbol( name, type )", beg, ev_GetTime(), object, the_name[10] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      object = utl_ObjectAccessor::instance().GetSymbol( index[1] );
   displayResult( "GetSymbol( index )", beg, ev_GetTime(), object, index[1] );

   beg = ev_GetTime();
   for( int ii = 0; ii < NUM_LOOPS; ++ii )
      object = utl_ObjectAccessor::instance().GetSymbol( index[2], OBJ_MEMORY );
   displayResult( "GetSymbol( index, type )", beg, ev_GetTime(), object, index[2] );
}

//------------------------------------------------------------------------------
void testObjectRefCounting( const char* the_name )
{
   dumpDebugStuff( "-" );

   Object ref = Object::Find( the_name );
#if defined(NEW_STUFF)
// change Create(OBJ_MEMORY) to Create(OBJ_AXIS)
// because we don't allow creation of OBJ_MEMORY any more
   {
      Object obj( Object::Create( OBJ_AXIS ));
      {
         Object o1( obj );
         {
            Axis o2( obj );
            {
               Object o3 = o1;
               dumpDebugStuff( "-" );
            }
         }
         Object o3 = the_name;
      }
      Axis obj2;
      obj2 = Axis::Create();
      obj2.Valid();
   }

   Object::Delete( ref );
   Object obj( Object::Find( LocalVirtTest ));
   Object::Delete( obj );

   dumpDebugStuff( "~", SHIRLEY_SHOW,
                   ( SHIRLEY_DEBUG ? EV_MEMORY_DESCRIPTOR : EV_NOTHING ));
#endif
}

//------------------------------------------------------------------------------
#if !defined(QUANTIFY_BUILD)
TEST(ObjectAccessTestVirtMemory)
{
   cout << "Object Access Testing in Virtual Memory" << endl;
   const char* name4handle[] = { "Unknown",
                                 "NotSure",
                                 "FindMe",
                                 NULL };
   testCheckHandle( name4handle );

   const char* name4get[] = { "MeMe",
                              "YouYou",
                              "WhoWho",
                              "HeHe",
                              "SheShe",
                              "ItIt",
                              "WhomWhom",
                              name4handle[2],
                              NULL,
                              NULL,
                              NULL,
                              LocalVirtTest,
                              NULL };
   testObjectAPI( name4get, false );
   testObjectRefCounting( name4get[11] );
}
#endif
//------------------------------------------------------------------------------
TEST(ObjectAccessTestSharedMemory)
{
   cout << "________________________________________"
        << "________________________________________"
        << endl << endl
        << "Object Access Testing in Shared Memory" << endl;
   SharedMemory::lock shmLock;
   ObjectProcess::StandAloneLoading( "./device.uno" );
   ObjectProcess::StandAloneLoading( "./memdesc.uno" );
#if !defined(NEW_STUFF)
   utl_ObjectAccessor::instance().SetInitDone( true );
#endif
   const char* name4handle[] = { "memDescMZE08192001161",
                                 "memDescMZE08192024161",
                                 "memDescMZE08192028161",
                                 NULL };
   testCheckHandle( name4handle );

   const char* name4get[] = { "memDescBRYE01024009080",
                              "memDescBRYE01024064080",
                              "memDescBRYE01024036080",
                              "memDescBRYE00512005080",
                              "memDescBRYE01024050080",
                              "memDescBRYE00512047080",
                              "memDescBRYE02048018080",
                              name4handle[2],
                              "memDescBRYE04096010160",
                              "memDescBRYE04096009160",
                              "memDescBRYE04096032160",
                              "MyLocalShrdMemMemDscp",
                              NULL };

   testObjectAPI( name4get, true );
   testObjectRefCounting( name4get[11] );
}

//==============================================================================
SIMPLE_RUN_ALL();
