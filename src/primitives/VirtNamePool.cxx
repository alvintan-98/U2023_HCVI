////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      VirtNamePool.cxx
// Created:     Jan 28, 1999
//
// Description: This class is a compressed name pool.  It keeps an array of
//              strings in a contiguous memory with an array of indexes that
//              keep the byte offset from the begining of the name pool to the
//              start of the string of that index. This is done to create arrays
//              of names that can directly be cached to file and back.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/28/99  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <VirtNamePool.hxx>
#include <CompileUnderSystem.hxx>

using namespace std;


// CONSTANT DECLARATION ********************************************************

const int NAME_ALLOC_STEP  = 256;       // step size for allocating string
const int INDEX_ALLOC_STEP = 8;         // step size for allocating index

#if defined(SYSV)
static const char* ARCH_ENV = "sun4";
#else
static const char* ARCH_ENV = "i686";
#endif

const char* EnVisionSetup::LTXPATH  = "LTXPATH";
const char* EnVisionSetup::SUN4_ENV = ARCH_ENV;
const char* EnVisionSetup::PHASE_TM = "PHASE_TM";
const char* EnVisionSetup::LD_PATH  = "LD_LIBRARY_PATH";
const char* EnVisionSetup::LTXHOME  = "LTXHOME";

// GLOBAL VARIABLE DECLARATION *************************************************

static char* unique_strings = 0;        // for sorting purpose

const char* expanding_path( const char* the_relative_path,
                            const char* the_startup         = 0,
                            int         the_relative_a_file = 0,
                            int         the_startup_a_file  = 0,
                            int         the_expand_each     = 0 );

int listing_colon_style_path( const char* the_path_of_colon,
                              VNamePool&  the_pool,
                              int         the_expand_path = 0 );

// CLASS IMPLEMENTATION ********************************************************

VNamePool::VNamePool( void )
   : my_num_indexes( 0 ),
     my_alloc_indexes( 0 ),
     my_alloc_strings( 0 ),
     my_next_string( 0 ),
     my_strings( 0 ),
     my_indexes( 0 )
{} // VNamePool::VNamePool */

//------------------------------------------------------------------------------
// PURPOSE: constructs from the strings and the indexes given.
// RECIEVE: the_strings    -- array of strings.
//          the_indexes    -- array of offset.
//          the_array_size -- number of strings in the array.
VNamePool::VNamePool( const char* the_strings, const int* the_indexes,
                      int         the_array_size )
   : my_num_indexes( 0 ),
     my_alloc_indexes( 0 ),
     my_alloc_strings( 0 ),
     my_next_string( 0 ),
     my_strings( 0 ),
     my_indexes( 0 )
{
   initialize( the_strings, the_indexes, the_array_size );
} // VNamePool::VNamePool */

//------------------------------------------------------------------------------
// PURPOSE: constructs from the pool given.
// RECEIVE: the_pool - the pool to be copied from.
VNamePool::VNamePool( const VNamePool& the_pool )
   : my_num_indexes( 0 ),
     my_alloc_indexes( 0 ),
     my_alloc_strings( 0 ),
     my_next_string( 0 ),
     my_strings( 0 ),
     my_indexes( 0 )
{
   if( the_pool.NumNames() > 0 )
      initialize( the_pool.GetNameArray(), the_pool.GetIndexArray(),
                  the_pool.NumNames() );
} // VNamePool::VNamePool */

//------------------------------------------------------------------------------
VNamePool::~VNamePool( void )
{
   Zap();
} // VNamePool::~VNamePool */

//------------------------------------------------------------------------------
// RETURNS: the strings of the index given.
// RECIEVE: the_index -- the position of the string.
const char* VNamePool::GetName( int the_index ) const
{
   // the index given is not within the range, so empty string is returned
   if( ValidIndex( the_index ) == 0 ) return "";

   int offset = my_indexes[ the_index ];
   if( offset >= 0 ) return my_strings + offset;

   return "";
} // VNamePool::GetName */

//------------------------------------------------------------------------------
const char* VNamePool::operator[]( int the_index ) const
{
   return GetName( the_index );
} // VNamePool::operator[] */

//------------------------------------------------------------------------------
// RETURNS: the huge string that contains all the string in the pool
const char* VNamePool::GetOneBigString( void ) const
{
   static char* result = NULL;
   if( result ) delete[] result;
   int size = LastByte() + 1;
   result = new char[ size ];
   memset( result, 0, sizeof( char ) * size );

   for( int jj = 0; jj < NumNames(); jj++ )
   {
      strcat( result, GetName( jj ));
      strcat( result, "\n" );
   }

   return result;
} // VNamaePool::GetOneBigString */

//------------------------------------------------------------------------------
// RETURNS:  the index where the string is being added into the pool.  It will
//           append the pool, even there is an empty slot.
// RECEIVE:  the string -- the string of a NULL terminated or NULL string.
// POSTCOND: the number of strings is increased by one.
int VNamePool::AddName( const char* the_string )
{
   return( adding_offset( NumNames(), adding_strings( the_string )));
} // VNamePool::AddName */

//------------------------------------------------------------------------------
// PURPOSE: renames the string at the index given with the new string.  If the
//          index given is out of range (>= 0), it will be added.
// RECEIVE: the_index  -- non-negative integer indicating the position of the
//                        string. 
//          the string -- the string of a NULL terminated or NULL string.
void VNamePool::Rename( int the_index, const char* the_string )
{
   if( the_index < 0 ) return;
   if( is_empty_string( the_index ) == 0 ) DeleteName( the_index );
   adding_offset( the_index, adding_strings( the_string ));
} // VNamePool::Rename */

//------------------------------------------------------------------------------
// RETURNS: the index where the string is being inserted into the pool.  If the
//          index given is out of range (>= 0 ), it will be added.
// RECEIVE: the_index  -- non-negative integer indicating the position of the
//                        string. 
//          the string -- the string of a NULL terminated or NULL string.
int VNamePool::InsertName( int the_index, const char* the_string )
{
   if( the_index < 0 ) return -1;

   // the indexes array is too small, adding another offset.
   if( NumNames() >= NumIndexAllocated() )
   {
      adding_offset( NumNames(), -1 );
      my_num_indexes--;     // not adding another string.
   }

   // move every thing down, since inserting at the index requested
   for( int ii = NumNames(); ii > the_index; ii-- )
      my_indexes[ii] = my_indexes[ii-1];
   my_num_indexes++;

   return adding_offset( the_index, adding_strings( the_string ));
} // VNamePool::InsertName */

//------------------------------------------------------------------------------
// PURPOSE:  deletes the string at the index given and squeeze the array.
// RECEIVE:  the_index  -- a valid index
// POSTCOND: the number of strings is reduced by one.
void VNamePool::SqueezeName( int the_index )
{
   if( ValidIndex( the_index ) == 0 ) return;
   if( is_empty_string( the_index ) == 0 ) DeleteName( the_index );

   for( int ii = ( the_index + 1 ); ii < NumNames(); ii++ )
      my_indexes[ii-1] = my_indexes[ii];

   my_indexes[ NumNames() - 1 ] = -1;
   my_num_indexes--;
} // VNamePool::SqueezeName */

//------------------------------------------------------------------------------
// PURPOSE: deletes the string at the index given so it becomes an empty
//          string.  No reduction in the number of strings in the pool.
// RECEIVE: the_index  -- a valid index
void VNamePool::DeleteName( int the_index )
{
   if(( ValidIndex( the_index ) == 0 ) || is_empty_string( the_index )) return;

   const char* string = GetName( the_index );
   int         length = strlen( string ) + 1;
   int         start  = my_indexes[ the_index ];
   int         ii     = 0;

   // move all the char in my_strings up.
   for( ii = my_indexes[the_index]; ii < ( LastByte() - length ); ii++ )
      my_strings[ii] = my_strings[ii + length];

   // reset the my_next_string to points to new empty one
   my_next_string = my_next_string - length;
   memset( my_strings + LastByte(), 0, length );

   // recalculate all the offset since we move up
   for( int jj = 0; jj < NumIndexAllocated(); jj++ )
      if( my_indexes[jj] > start ) my_indexes[jj] = my_indexes[jj] - length;

   my_indexes[ the_index ] = -1;
} // VNamePool::DeleteName */

//------------------------------------------------------------------------------
// RETURNS: the index of the found string.  If the instance is given, it will
//          return the index after the nth instance found.
// RECEIVE: the_string   -- the string to be searched for.
//          the_instance -- number of instances to be searched
int VNamePool::FindName( const char* the_string, int the_instance ) const
{
   int which = 0;
   for( int ii = 0; ii < NumNames(); ii++ )
      if( the_string && ( strcmp( the_string, GetName( ii )) == 0 ))
      {
         if( which == the_instance ) return ii;
         which++;       // go to next one
      }
   return -1;
} // VNamePool::FindName */

//------------------------------------------------------------------------------
void VNamePool::Zap( void )
{
   if( my_strings ) delete[] my_strings;
   if( my_indexes ) delete[] my_indexes;

   my_num_indexes    = 0;
   my_alloc_indexes  = 0;

   my_alloc_strings  = 0;
   my_next_string    = 0;

   my_strings        = 0;
   my_indexes        = 0;
} // VNamePool::Zap */

//------------------------------------------------------------------------------
// PURPOSE: to initialize the strings array, the offset array from the given
//          strings and indexes.
// RECIEVE: the_strings    -- array of strings.
//          the_indexes    -- array of offset.
//          the_array_size -- number of strings in the array.
void VNamePool::initialize( const char* the_strings,
                            const int*  the_indexes,
                            int         the_array_size )
{
   if(( the_strings == 0 ) || ( the_indexes == 0 )) return;

   int largest_offset       = -1;
   //int largest_offset_index = 0;
   int ii = 0;
   for( ii = 0; ii < the_array_size; ii++ )
      if( the_indexes[ii] > largest_offset )
      {
         largest_offset       = the_indexes[ii];
         //largest_offset_index = ii;
      }

   // calculate the last byte from the largest offset and the last string in
   // the_namepool.
   my_next_string   = ( strlen( the_strings+ largest_offset ) + 1 ) + largest_offset;
   my_alloc_strings = (( my_next_string / NAME_ALLOC_STEP ) + 1 ) * NAME_ALLOC_STEP;

   if( my_strings ) delete[] my_strings;
   my_strings = new char[ NumByteAllocated() ];
   memcpy( my_strings, the_strings, LastByte() );

   my_num_indexes   = the_array_size;
   my_alloc_indexes = (( NumNames() / INDEX_ALLOC_STEP ) + 1 ) * INDEX_ALLOC_STEP;

   if( my_indexes ) delete[] my_indexes;
   my_indexes = new int[ NumIndexAllocated() ];
   for( int jj = 0; jj < NumIndexAllocated(); jj++ )
      my_indexes[jj] = ( jj < NumNames() ? the_indexes[jj] : -1 );
} // VNamePool::initialize */

//------------------------------------------------------------------------------
// RETURNS: The offset from the start address of my_strings.  If the strings is
//          null, -1 is returned to indicate an empty string.
// RECEIVE: the string -- the string of a NULL terminated or NULL string.
int VNamePool::adding_strings( const char* the_string )
{
   if( the_string == 0 ) return -1;

   // the container is empty or too small to add one more string
   if(( my_strings == 0 ) ||
      ((signed)( strlen( the_string ) + 1 + LastByte() ) >= NumByteAllocated() ))
   {
      int   required   = ( strlen( the_string ) + 1 + LastByte() );
      my_alloc_strings = (( required / NAME_ALLOC_STEP ) + 1 ) * NAME_ALLOC_STEP;

      char* temporary  = new char[ NumByteAllocated() ];
      memset( temporary, 0, NumByteAllocated() );
      if( my_strings )
      {
         memcpy( temporary, my_strings, LastByte() );
         delete[] my_strings;
      }

      my_strings = temporary;
   }

   strcpy( my_strings + LastByte(), the_string );
   int previous   = LastByte();
   my_next_string = my_next_string + strlen( the_string ) + 1;

   return previous;
} // VNamePool::adding_strings */

//------------------------------------------------------------------------------
// RETURNS: the index where the offset is being saved.
// RECEIVE: the_index  -- non-negative integer to save the offset.
//          the_offset -- the value to be saved in the array of indexes.
int VNamePool::adding_offset( int the_index, int the_offset )
{
   if( the_index < 0 ) return -1;     // wrong index, don't save

   if(( my_indexes == 0 ) || ( the_index >= NumIndexAllocated() ))
   {
      my_alloc_indexes = (( the_index / INDEX_ALLOC_STEP ) + 1 ) * INDEX_ALLOC_STEP;

      int*  temporary  = new int[ NumIndexAllocated() ];
      for( int ii = 0; ii < NumIndexAllocated(); ii++ )
         temporary[ii] = ( ValidIndex( ii ) ? my_indexes[ii] : -1 );

      if( my_indexes ) delete[] my_indexes;
      my_indexes = temporary;
   }

   my_indexes[ the_index ] = the_offset;
   if( the_index >= NumNames() ) my_num_indexes = the_index + 1;
   return( the_index );
} // VNamePool::adding_offset */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// PURPOSE: prints out the list of strings
// RECEIVE: os       -- output stream where the VNamePool is to be shown.
//          the_pool -- the namepool.
ostream& operator<<( ostream& os, const VNamePool& the_pool )
{
   os << "The total strings in the pool: " << the_pool.NumNames() << endl;
   for( int ii = 0; ii < the_pool.NumNames(); ii++ )
   {
      os << "  String[" << setw( 2 ) << ii << "] = " << the_pool.GetName( ii )
         << endl;
   }

   return os;
} // overload operator<< for VNamePool */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const VNamePool* the_pool )
{
   if( the_pool == 0 ) return os;
   return operator<<( os, *the_pool );
} // overload operator<< for VNamePool */

//==============================================================================
EnVisionSetup::EnVisionSetup( void )
   : my_target( NULL ),
     my_tester( NULL ),
     my_customer_dir( NULL ),
     my_ltx_tst( NULL ),
     my_ltx_sim( NULL ),
     my_sim_link( NULL ),
     my_arch_name( NULL ),
     my_ltxpath( NULL ),
     my_ld_path( NULL ),
     my_ltxhome( NULL ),
     my_ltxpath_pool(),
     my_ld_path_pool()
{} // EnVisionSetup::EnVisionSetup */

//------------------------------------------------------------------------------
EnVisionSetup::EnVisionSetup( const char* the_target,
                              const char* the_customer_dir,
                              const char* the_ltxpath,
                              const char* the_arch_name,
                              const char* the_tester )
   : my_target(( the_target && the_target[0] ) ? strdup( the_target ) : NULL ),
     my_tester(( the_tester && the_tester[0] ) ? strdup( the_tester ) : NULL ),
     my_customer_dir(( the_customer_dir && the_customer_dir[0] ) 
                     ? strdup( the_customer_dir ) 
                     : NULL ),
     my_ltx_tst( NULL ),
     my_ltx_sim( NULL ),
     my_sim_link( NULL ),
     my_arch_name(( the_arch_name && the_arch_name[0] )
                  ? strdup( the_arch_name )
                  : NULL ),
     my_ltxpath( the_ltxpath ),
     my_ld_path( getenv( LD_PATH )),
     my_ltxhome( getenv( LTXHOME )),
     my_ltxpath_pool(),
     my_ld_path_pool()
{
   put_target_name();
   put_envision();
   put_arch();
   put_phase();
   put_customer_dir();
   put_ltxtester();

   if( is_ltxpath_given() )
      listing_colon_style_path( get_ltxpath(), my_ltxpath_pool, 1 );

   if( is_ld_path_given() )
      listing_colon_style_path( get_ld_path(), my_ld_path_pool, 1 );

   if( the_tester && the_tester[0] ) env_setting( the_tester );
} // EnVisionSetup::EnVisionSetup */

//------------------------------------------------------------------------------
EnVisionSetup::~EnVisionSetup( void )
{
   if( my_target )       { free( my_target );        my_target       = NULL; }
   if( my_tester )       { free( my_tester );        my_tester       = NULL; }
   if( my_customer_dir ) { free( my_customer_dir );  my_customer_dir = NULL; }
   if( my_ltx_tst )      { free( my_ltx_tst );       my_ltx_tst      = NULL; }
   if( my_arch_name )    { free( my_arch_name );     my_arch_name    = NULL; }

   if( my_sim_link )
   {
      if( my_ltx_sim && ( access( my_ltx_sim, R_OK ) == 0 ))
         unlink( my_sim_link );
      delete[] my_sim_link;
   }

   if( my_ltx_sim )
   {
      if( access( my_ltx_sim, R_OK ) == 0 )
      {
         char buf[200] = "";
         sprintf( buf, "''rm -rf %s", my_ltx_sim );
        
         system( buf ); // run command

      }
      free( my_ltx_sim );
   }

   my_ltx_sim  = NULL;
   my_sim_link = NULL;

   static char ltxpath_env[10000] = "";
   sprintf( ltxpath_env, "%s=%s", LTXPATH, get_ltxpath() );
   if( putenv( ltxpath_env ) != 0 )
      cerr << endl << "  Unable to putenv " << ltxpath_env << endl << endl;

   static char ldpath_name[10000] = "";
   sprintf( ldpath_name, "%s=%s", LD_PATH, get_ld_path() );
   if( putenv( ldpath_name ) != 0 )
      cerr << endl << "  Unable to putenv " << ldpath_name << endl << endl;

   static char ltxhome_name[10000] = "";
   sprintf( ltxhome_name, "%s=%s", LTXHOME, get_ltxhome() );
   if( putenv( ltxhome_name ) != 0 )
      cerr << endl << "  Unable to putenv " << ltxhome_name << endl << endl;

   my_ltxpath = NULL;
   my_ld_path = NULL;
   my_ltxhome = NULL;
} // EnVisionSetup::~EnVisionSetup */

//------------------------------------------------------------------------------
void EnVisionSetup::env_setting( const char the_tester[] )
{
   if( my_tester )       { free( my_tester );        my_tester       = NULL; }
   my_tester = strdup( the_tester );

   put_tester( the_tester );
   ltxpath_setup( the_tester );
   library_setup( the_tester );
} // EnVisionSetup::env_setting */

//------------------------------------------------------------------------------
void EnVisionSetup::put_target_name( void ) const
{
   const char* ENVIRONMENT_NAME = "TARGET_NAME";
   static char environment_name[ 256 ] = "";

   sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, get_target() );
   if( putenv( environment_name ) == 0 ) return;

   cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
        << get_target() << endl << endl;
   exit( 1 );
} // EnVisionSetup::put_target_name */

//------------------------------------------------------------------------------
void EnVisionSetup::put_envision( void ) const
{
   const char* ENVIRONMENT_NAME = "ENVISION";

   EV_String path( get_customer_dir() );
   int pos = path.locate( get_target() );
   if( pos >= 0 ) path.truncate( pos );

   if( !path.isEmpty() )
   {
      if( path[path.length() - 1] == '/' ) path.removeTail( 1 );

      static char environment_name[ 1024 ] = "";
      sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, path.getSafeString() );
      if( putenv( environment_name ) == 0 ) return;
   }

   cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
        << path << endl << endl;
   exit( 1 );
} // EnVisionSetup::put_envision */

//------------------------------------------------------------------------------
void EnVisionSetup::put_arch( void ) const
{
   const char* ENVIRONMENT_NAME = "ARCH";
   static char environment_name[ 256 ] = "";
   EV_String arch( SUN4_ENV );

   if( my_arch_name && my_arch_name[0] )
   {
      put_arch_name();
      arch = my_arch_name;
      arch.locate( "_" );
      arch.truncate( arch.locate( "_" ));
   }

   sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, arch.getSafeString() );
   if( putenv( environment_name ) == 0 ) return;

   cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
        << arch.getSafeString() << endl << endl;
   exit( 1 );
} // EnVisionSetup::put_arch */

//------------------------------------------------------------------------------
void EnVisionSetup::put_arch_name( void ) const
{
   const char* ENVIRONMENT_NAME = "ARCH_NAME";
   static char environment_name[ 256 ] = "";

   sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, my_arch_name );
   if( putenv( environment_name ) == 0 ) return;

   cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
        << my_arch_name << endl << endl;
   exit( 1 );
} // EnVisionSetup::put_arch_name */

//------------------------------------------------------------------------------
void EnVisionSetup::put_phase( void ) const
{
   const char* ENVIRONMENT_NAME = "EV_PHASE";
   static char environment_name[ 256 ] = "";

   sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, PHASE_TM );
   if( putenv( environment_name ) == 0 ) return;

   cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
        << PHASE_TM << endl << endl;
   exit( 1 );
} // EnVisionSetup::put_phase */

//------------------------------------------------------------------------------
void EnVisionSetup::put_customer_dir( void ) const
{
   const char* ENVIRONMENT_NAME = "CUSTOMER_DIR";
   static char environment_name[ 256 ] = "";

   EV_RefString path( get_customer_dir() );
   if( CompileUnderSystem::isUnifiedBuild( path ))
   {
      CompileUnderSystem cus( CompileUnderSystem::SystemSubdirLookup( get_arch_name() ));
      path = cus.archNameReplacement( path );
   }

   sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, path.getSafeString() );
   if( putenv( environment_name ) == 0 ) return;

   cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
        << get_customer_dir() << endl << endl;
   exit( 1 );
} // EnVisionSetup::put_customer_dir */

//------------------------------------------------------------------------------
void EnVisionSetup::put_ltxtester( void )
{
   if( my_ltx_tst )      { free( my_ltx_tst );       my_ltx_tst      = NULL; }
   const char* ENVIRONMENT_NAME = "LTX_TESTER";
   static char environment_name[ 256 ] = "";

   const char* sim_name = getenv( "USER" );
   if(( sim_name == NULL ) || ( sim_name[0] == 0 ))
      sim_name = getenv( "LOGNAME" );
   if(( sim_name == NULL ) || ( sim_name[0] == 0 ))
      sim_name = "user";

   char sim_random[100] = "";
   snprintf( sim_random, 100, "%s_StandAloneTool_%d_sim", sim_name, (int)getpid() );
   sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, sim_random );
   if( putenv( environment_name ) != 0 )
   {
      cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
           << sim_random << endl << endl;
      exit( 1 );
   }

   ENVIRONMENT_NAME = "TESTER_NAME";
   static char env_name[256] = "";
   sprintf( env_name, "%s=%s", ENVIRONMENT_NAME, sim_random );
   if( putenv( env_name ) == 0 )
   {
      my_ltx_tst = strdup( sim_random );
      return;
   }

   cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
        << sim_random << endl << endl;
   exit( 1 );
} // EnVisionSetup::put_ltxtester */

//------------------------------------------------------------------------------
void EnVisionSetup::put_tester( const char the_tester[] ) const
{
   const char* ENVIRONMENT_NAME = "TESTER";
   static char environment_name[ 256 ] = "";

   sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, the_tester );
   if( putenv( environment_name ) == 0 ) return;

   cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
        << the_tester << endl << endl;
   exit( 1 );
} // EnVisionSetup::put_tester */

//------------------------------------------------------------------------------
void EnVisionSetup::ltxpath_setup( const char the_tester[] )
{
   if( my_ltx_sim )      { free( my_ltx_sim );       my_ltx_sim      = NULL; }

   const char* ENVIRONMENT_NAME = LTXHOME;
   char* ltxhome = ( char* )get_ltxhome();

   if( !is_ltxhome_given() )
   {
      static char environment_name[256] = "";
      
      EV_RefString path( get_customer_dir() );
      int pos = path.locate( "/customer", 0, 1 );
      if( pos >= 0 ) path.truncate( pos );
      if( CompileUnderSystem::isUnifiedBuild( path ))
      {
         CompileUnderSystem cus( CompileUnderSystem::SystemSubdirLookup( get_arch_name() ));
         path = cus.archNameReplacement( path );
      }
      else
      {
         path += "/";
         path += the_tester;
      }

      sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, path.getSafeString() );
      if( putenv( environment_name ) != 0 )
      {
         cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " 
              << path << endl << endl;
         exit( 1 );
      }
      ltxhome = getenv( ENVIRONMENT_NAME );
   }

   EV_RefString envpath = adding_customer_path( the_tester, my_ltxpath_pool,
                                                get_ltxpath(), "bin", 1 );
   if( !envpath.isEmpty() )
   {
      ENVIRONMENT_NAME = LTXPATH;
      static char environment_name[10000] = "";
      sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, envpath.getSafeString() );
      if( putenv( environment_name ) != 0 )
      {
         cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " << envpath
              << endl << endl;
         exit( 1 );
      }
   }

   const char* ltxtst = get_ltx_tester();
   if(( ltxtst == NULL ) || ( ltxtst[0] == 0 )) return;

   char path[200] = "";
   sprintf( path, "/tmp/%s", ltxtst );

   int length = 12 + strlen( ltxhome ) + strlen( ltxtst );

   if( my_sim_link )
   {
      if( my_ltx_sim && ( access( my_ltx_sim, R_OK ) == 0 ))
         unlink( my_sim_link );
      delete[] my_sim_link;
      my_sim_link = NULL;
   }

   my_sim_link = new char[length];
   memset( my_sim_link, 0, sizeof( char ) * length );
   sprintf( my_sim_link, "%s/testers/%s", ltxhome, ltxtst );

   char buf[2000] = "";

   sprintf( buf, "mkdir -m 0777 -p %s/log", path );
   system( buf );
   sprintf( buf, "mkdir -m 0777 -p %s/user_data; touch %s/log/errlog.txt",
            path, path );
   system( buf );

   if( access( path, R_OK ) == 0 ) my_ltx_sim = strdup( path );
   symlink( my_ltx_sim, my_sim_link );
} // EnVisionSetup::ltxpath_setup */

//------------------------------------------------------------------------------
void EnVisionSetup::library_setup( const char the_tester[] ) const
{
   EV_RefString envpath = adding_customer_path( the_tester, my_ld_path_pool,
                                                get_ld_path(), "lib", 1 );
   if( envpath.isEmpty() ) return;

   const char* ENVIRONMENT_NAME = LD_PATH;
   static char environment_name[10000] = "";
   sprintf( environment_name, "%s=%s", ENVIRONMENT_NAME, envpath.getSafeString() );
   if( putenv( environment_name ) == 0 ) return;

   cerr << endl << "  Unable to putenv " << ENVIRONMENT_NAME << ": " << envpath
        << endl << endl;
   exit( 1 );
} // EnVisionSetup::library_setup */

//------------------------------------------------------------------------------
EV_RefString EnVisionSetup::adding_customer_path( const EV_RefString the_tester,
                                                  const VNamePool&   the_pool,
                                                  const EV_RefString the_env_var,
                                                  const EV_RefString the_subdir,
                                                  int                the_append ) const
{
   const unsigned MAX = 3;
   EV_RefString path( expanding_path( get_customer_dir(), 0, 0, 0, 1 ));
   EV_RefString Path[MAX];
   for( unsigned jj = 0; jj < MAX; jj++ )
   {
      Path[jj] = path + "/" + the_subdir;
      for( unsigned kk = 0; kk < jj; kk++ ) Path[jj] += "/" + the_tester;
   }

   unsigned allFound = 0;
   for( unsigned ll = 0; ll < MAX; ll++ ) allFound |= ( 1 << ll );

   unsigned found = 0;
   for( int ii = 0; ii < the_pool.NumNames(); ii++ )
   {
      for( unsigned kk = 0; kk < MAX; kk++ )
         if( Path[kk] == the_pool[ii] ) found |= ( 1 << kk );
   }
   if(( found & allFound ) == allFound ) return "";

   path.destroy();
   if( the_append && !the_env_var.isEmpty() )
      path += the_env_var + ":";

   for( int kk = MAX - 1; kk >= 0; kk-- )
   {
      path += Path[kk];
      if( kk ) path += ":";
   }

   return path;
} // EnVisionSetup::adding_customer_path */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const EnVisionSetup& the_info )
{
   os << "Target       : " << the_info.get_target() << endl
      << "Tester       : " << the_info.get_tester() << endl
      << "Arch Name    : " << the_info.get_arch_name() << endl
      << "Customer Path: " << the_info.get_customer_dir() << endl
      << "LTXPath      : " << the_info.get_ltxpath() << endl
      << "LD_LIB_PATH  : " << the_info.get_ld_path() << endl
      << "==================================================" << endl << endl;

   char buf[100] = "";
   sprintf( buf, "env | grep %s", the_info.get_target() );
   os << "GettingEnv   : " << buf << endl;

   if( the_info.get_target()[0] ) system( buf );

   os << "--------------------------------------------------" << endl << endl;

   sprintf( buf, "env | grep %s", the_info.get_tester() );
   os << "GettingEnv   : " << buf << endl;
   if( the_info.get_tester()[0] ) system( buf );

   return os;
} // overload operator<< for EnVisionSetup */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const EnVisionSetup* the_info )
{
   if( the_info == NULL ) return os;
   return operator<<( os, *the_info );
} // overload operator<< for EnVisionSetup */

//==============================================================================
