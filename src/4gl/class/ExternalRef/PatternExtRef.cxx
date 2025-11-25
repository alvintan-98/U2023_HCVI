//////////////////////////////////////////////////////////////////////////////// 
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      PatternExtRef.cxx
// Created:     Jun 05, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/05/00  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <PatternExtRef.hxx>
#include <Source_Selection.hxx>
#include "include/DLLFileStatus.hxx"
#include <filestuff.h>
#include "HP_Object.hxx"
#include <object_load.hxx>
#include <EVO_ExternalRef.hxx>
#include <TIPattern.hxx>

using namespace std;


// CONSTANT DECLARATION ********************************************************

const char* PatternExtRef::EPF_EXTENSION      = ".upf";
const char* PatternExtRef::EVO_COMPRESS       = "EVO_COMPRESS";
const char* PatternExtRef::EVO_UNCOMPRESS     = "EVO_UNCOMPRESS";
const char* PatternExtRef::EVO_COMPRESS_EXT   = "EVO_COMPRESS_EXT";

// GLOBAL VARIABLE DECLARATION *************************************************

PointerKeeper<PatternExtRef> all_my_patterns;

// CLASS IMPLEMENTATION ********************************************************
PatternExtRef::PatternExtRef( const char* the_source, const char* the_cache,
                              BaseSymbol* the_extref )
   : my_status( NO_FILE_EXIST ),
     my_lockfile( NO_LOCK_EXISTS ),
     my_ascii( 0 ),
     my_cache( 0 ),
     my_name( 0 ),
     my_compress( 0 ),
     my_ascii_fullname( 0 ),
     my_cache_fullname( 0 ),
     my_info( 0  ),
     my_ascii_time( 0 ),
     my_cache_time( 0 ),
     my_ascii_size( 0 ),
     my_pattern_group( 0 ),
     my_external_ref( the_extref ),
     my_epf_format( TRUE )
{
   set_filename( the_source, the_cache );
} // PatternExtRef::PatternExtRef */

//------------------------------------------------------------------------------
PatternExtRef::~PatternExtRef( void )
{
   if( my_ascii )          free( my_ascii );          my_ascii          = NULL;
   if( my_cache )          free( my_cache );          my_cache          = NULL;
   if( my_name  )          free( my_name  );          my_name           = NULL;

   if( my_ascii_fullname ) free( my_ascii_fullname ); my_ascii_fullname = NULL;
   if( my_cache_fullname ) free( my_cache_fullname ); my_cache_fullname = NULL;

   if( my_info )           free( my_info );           my_info           = NULL;

   if( my_ascii_time )     free( my_ascii_time );     my_ascii_time     = NULL;
   if( my_cache_time )     free( my_cache_time );     my_cache_time     = NULL;
   my_pattern_group = NULL;
   my_external_ref  = NULL;
} // PatternExtRef::~PatternExtRef */

//------------------------------------------------------------------------------
void PatternExtRef::set_filename( const char* the_source, const char* the_cache )
{
   TR_DEBUG2( EXTERNAL_REF, BIT_4, 0, "PatternExtRef::set_fileanme(the_source<%s>,"
              "the_cache<%s>)", EV_NS( the_source ), EV_NS( the_cache ));
   if( the_source && the_source[0] )
   {
      set_ascii_fullname( the_source );
      set_ascii_file( the_source );
   }

   if( the_cache && the_cache[0] )
   {
      // Not the same, so need to use the source first and then the cache
      // Dont ask me why, I just cut/paste the logic of the code for pattern
      char* filename = ( char* )the_cache;
      int   fr_ascii = 0;
      if( the_source && the_source[0] )
      {
         char* source = strdup( file_part( the_source ));
         char* ext    = ( source ? strchr( source, '.' ) : 0 );
         if( ext && ext[0] ) ext[0] = 0;
         if( strcmp( EV_NS( file_part( the_cache )), EV_NS( source )))
         {
            fr_ascii = 1;
            int  len = ( strlen( the_cache ) * 2 ) + 1;
            filename = new char[ len ];
            memset( filename, 0, sizeof( char ) * len );
            sprintf( filename, "%s/%s", dir_part( the_cache ),
                     file_part( the_source ));
         } // if not same name
         if( source ) free( source );
      } // if the_soruce
      set_cache_fullname( filename );
      set_cache_file( filename );

      if( fr_ascii && filename ) delete[] filename;

      // the external ref does not exist if saving a pattern group.  Name is not
      // necessary in this case.
      if( my_external_ref )
         set_name((( EVO_ExternalRef* )my_external_ref )->get_cache_file() );
      // setting name for epf format and for case of FlexCpg and Pattern Map (no .upf)
      else if( is_epf_format() || (EV_CURTP->GetActivePatternMap()))
	set_name( file_part( the_cache ) );
   }

   evaluate_status();
   TR_DEBUG3( EXTERNAL_REF, BIT_4, 0, "   DONE setting filename:MyAscii<%s>; "
              "MyCache<%s>; MyName<%s>", get_ascii_file(), get_cache_file(),
              get_cache_name() );
} // PatternExtRef::set_filename */


//------------------------------------------------------------------------------
const char* PatternExtRef::get_ascii_name( void ) const
{
   if( my_ascii )
   {
      const char* file = file_part( my_ascii );
      return( file ? file : "" );
   }

   if( my_ascii_fullname )
   {
      const char* file = file_part( my_ascii_fullname );
      return( file ? file : "" );
   }

   return "";
} // PatternExtRef::get_ascii_name */

//------------------------------------------------------------------------------
const char* PatternExtRef::get_ascii_path( void ) const
{
   if( my_ascii_fullname )
   {
      const char* dir = dir_part( my_ascii_fullname );
      return( dir ? dir : "" );
   }

   return "";
} // PatternExtRef::get_ascii_path */

//------------------------------------------------------------------------------
const char* PatternExtRef::get_cache_file( void ) const
{
   if( my_cache ) return my_cache;
   return change_extension( get_cache_fullname(), EPF_EXTENSION);
} // PatternExtRef::get_cache_file */

//------------------------------------------------------------------------------
const char* PatternExtRef::get_cache_name( void ) const
{
   return( my_name ? my_name : "" );
} // PatternExtRef::get_cache_name */

//------------------------------------------------------------------------------
const char* PatternExtRef::get_cache_path( void ) const
{
   if( my_cache_fullname )
   {
      const char* dir = dir_part( my_cache_fullname );
      return( dir ? dir : "" );
   }

   return "";
} // PatternExtRef::get_cache_path */

//------------------------------------------------------------------------------
const char* PatternExtRef::get_cache_lockfile( void ) const
{
   return NULL;
} // PatternExtRef::get_cache_lockfile */

//------------------------------------------------------------------------------
void PatternExtRef::set_info( const char* the_info )
{
   TR_DEBUG1( EXTERNAL_REF, BIT_4, 0, "PatternExtRef::set_info(Info<%s>)",
              EV_NS( the_info ));
   if( my_info ) free( my_info );    my_info = NULL;
   if( my_pattern_group )   my_pattern_group = NULL;
   if( the_info && the_info[0] )
   {
      my_info = strdup( the_info );
      set_pattern_group();
   }
} // PatternExtRef::set_info */

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
int PatternExtRef::chk_N_copy_cache( const char* the_from,
                                     BaseSymbol* the_pattern,
                                     const char* the_cache_from ) const
{
   if( access( get_cache_file(), F_OK ) == -1 )
   {
      char* old = strdup( get_resolve_cache_fullname( the_from ));
      if( access( old, F_OK ) == 0 )
         copying_a_file( old, get_cache_file(), "-f" );
      else if( the_cache_from && the_cache_from[0] )
      {
         char* orig = strdup( change_extension( the_cache_from, EPF_EXTENSION));
         if( access( orig, F_OK ) == 0 )
            copying_a_file( orig, get_cache_file(), "-f" );
         if( orig ) free( orig );
      }
      else if( the_pattern )
      {
         const char* from = the_pattern->GetAioPathEvc();
         const char* file = file_part( get_cache_file() );
         char  orig[1024] = "";
         sprintf( orig, "%s/%s", from, file );
         if( access( orig, F_OK ) == 0 )
            copying_a_file( orig, get_cache_file(), "-f" );
      }
      if( old ) free( old );
   }

   return ( access( get_cache_file(), F_OK ) == 0 );
   
} // PatternExtRef::chk_N_copy_cache */

//------------------------------------------------------------------------------
int PatternExtRef::chk_N_copy_ascii( const char* the_from,
				     BaseSymbol* the_pattern,
                                     const char* the_ascii_from ) const
{
   if( access( get_ascii_fullname(), F_OK ) == 0 ) return 1;
   char* old = strdup( get_resolve_ascii_fullname( the_from ));

   if( access( old, F_OK ) == 0 )
   {
      copying_a_file( old, get_ascii_fullname(), "-pf" );
      if( old ) free( old );
      return ( access( get_ascii_fullname(), F_OK ) == 0 );
   }

   if( the_ascii_from && the_ascii_from[0] &&
       ( access( the_ascii_from, F_OK ) == 0 ))
   {
      copying_a_file( the_ascii_from, get_ascii_fullname(), "-pf" );
      if( old ) free( old );
      return ( access( get_ascii_fullname(), F_OK ) == 0 );
   }

   if( the_pattern == NULL )
   {
       if( old ) free( old );
       return -1;
   }
   EVO_TIPattern* obj = NULL;
   if( the_pattern->GetType() == EV_TI_PATTERN )
       obj = ( EVO_TIPattern* )the_pattern;
   else
   {
   const char* name = the_pattern->GetName();
   obj = ( EVO_TIPattern* )TR_FindSymbol( EV_NS(name), EV_TI_PATTERN );
   }
   
   if( obj && obj->GetEVOCompress() )
   {
      char* evo_compress_ext = getenv( EVO_COMPRESS_EXT );
      if( evo_compress_ext && evo_compress_ext[0] )
      {
         char old_compress[2048] = "";
         snprintf( old_compress, 2048, "%s.%s", old, evo_compress_ext );

         if( access( old_compress, F_OK ) == -1 )
            sprintf( old_compress, "%s.%s", EV_NS( the_ascii_from ),
                     evo_compress_ext );

         if( access( old_compress, F_OK ) == -1 )
         {
            if( old ) free( old );
            return 0;
         }

         char fullname[2048] = "";
         snprintf( fullname, 2048, "%s.%s", get_ascii_fullname(), evo_compress_ext );
         copying_a_file( old_compress, fullname, "-f" );
      }
   }

   if( old ) free( old );
   return ( access( get_ascii_fullname(), F_OK ) == 0 );
} // PatternExtRef::chk_N_copy_ascii */

//------------------------------------------------------------------------------
int PatternExtRef::postprocess_pattern( BaseSymbol* the_pattern ) const
{
   if( my_status == EVO_WON_OVER_CACHE )
   {
      int len = strlen( my_cache ) + 10;
      char* buf = new char[len];  memset( buf, 0, sizeof( char ) * len );
      sprintf( buf, "touch %s", my_cache );

      system( buf ); // run command


      if( buf ) delete[] buf;
   }

   return chk_N_compress_evo( the_pattern );
} // PatternExtRef::postprocess_pattern */

//------------------------------------------------------------------------------
void PatternExtRef::set_ascii_file( const char* the_fullname )
{
   static int never_report_error = 0;

   if( my_ascii ) free( my_ascii );  my_ascii = NULL;
   if( the_fullname && the_fullname[0] )
   {
      char* file = strdup(the_fullname);
      if( access( the_fullname, F_OK ) == -1 ) // no filename on the disk
      {
         check_compression( the_fullname, NULL );
	 free(file);
         file = NULL;
         char* evo_compress     = getenv( EVO_COMPRESS );
         char* evo_uncompress   = getenv( EVO_UNCOMPRESS );
         char* evo_compress_ext = getenv( EVO_COMPRESS_EXT );
         if(( evo_compress     && evo_compress[0] ) &&
            ( evo_uncompress   && evo_uncompress[0] ) &&
            ( evo_compress_ext && evo_compress_ext[0] ))
         {
            char fullname[2048] = "";
            sprintf( fullname, "%s.%s", the_fullname, evo_compress_ext );
            if (fullname[0] && ( access( fullname, F_OK ) == 0 ))
            {
               my_compress = 1;
               file = strdup( fullname );
            }
            else if( never_report_error )
            {
               if( tr_error_handler( ERR_SEVERE, EV_OBJLOAD, TR,
                                     "PATLV_COMPRESS_EVO_LOAD_ERROR", 0,
                                     __FILE__, __LINE__, get_ascii_path(),
                                     get_ascii_name(), get_cache_path(),
                                     EV_NS( fullname )))
                  never_report_error = 0;
            }
         } // if compress
      } // if no source

      // If compress, already do a strdup, so don't do it again
      my_ascii = ( file && file[0]
  //                 ? ( my_compress ? file : strdup( file ))
                     ? file
                   : NULL );
      if( my_compress && file && file[0] ) set_ascii_fullname( file );
   } // if

   set_ascii_time();
   set_ascii_size();
} // PatternExtRef::set_ascii_file */

//------------------------------------------------------------------------------
void PatternExtRef::set_cache_file( const char* the_fullname )
{
   if( my_cache ) free( my_cache );  my_cache = NULL;
   if( the_fullname && the_fullname[0] )
   {
      const char* extension = EPF_EXTENSION;
      my_epf_format = 1;

      const char* file = change_extension( the_fullname, extension );
      if( access( file, F_OK ) == 0 )
         my_cache = strdup( file );
      else
      {
         EVO_ExternalRef::check_N_make_path( get_cache_path() );
         if( my_external_ref && access( get_cache_path(), F_OK | W_OK ))
         {
            EVO_ExternalRef* ext = ( EVO_ExternalRef* )my_external_ref;
	    if (ext->GetEvaLineNumber() == 0)
	      tr_error_handler( EVERROR, EV_OBJLOAD, TR,
				"AIO_SCAN_NO_WRITE_ACCESST",
				0, __FILE__, __LINE__, 
				get_cache_path());
	    else
	      tr_error_handler( EVERROR, EV_OBJLOAD, TR,
				"AIO_SCAN_NO_WRITE_ACCESS",
				0, __FILE__, __LINE__, 
				get_cache_path(), 
				EV_NS( ext->GetAioLoadFromFile() ),
				ext->GetEvaLineNumber() );

	    ObjectProcess::get_log_stream()
	       << endl
	       << "        No ascii nor cache: " << get_cache_name() << endl
	       << "           " << get_ascii_fullname() << endl
	       << "           " << get_cache_file() << endl;
         }
      }
   }
   set_cache_time();
} // PatternExtRef::set_cache_file */

//------------------------------------------------------------------------------
void PatternExtRef::set_name( const char* the_name )
{
   if( my_name ) free( my_name );  my_name = NULL;
   if( the_name && the_name[0] ) my_name = strdup( the_name );
} // PatternExtRef::set_name */

//------------------------------------------------------------------------------
void PatternExtRef::set_status( void )
{
   if( my_ascii ) my_status = EVO_WON_OVER_NO_CACHE;

   if( my_cache ) my_status = CACHE_WON_OVER_NO_EVO;
   if( my_ascii && my_cache )
     my_status = (( Source_Selection::check_file_date( my_cache, my_ascii ) < 0 )
		  ? EVO_WON_OVER_CACHE : CACHE_WON_OVER_EVO );

   set_lockfile();
} // PatternExtRef::set_status */

//------------------------------------------------------------------------------
void PatternExtRef::set_lockfile( void )
{
  if(get_cache_lockfile() == NULL)
    return;
   if( access( get_cache_lockfile(), F_OK ) == 0 ) my_lockfile = LOCK_EXISTS;

} // PatternExtRef::set_lockfile */

//------------------------------------------------------------------------------
void PatternExtRef::set_ascii_fullname( const char* the_fullname )
{
   if( my_ascii_fullname ) free( my_ascii_fullname ); my_ascii_fullname = NULL;
   if( the_fullname && the_fullname[0] )
      my_ascii_fullname = strdup( the_fullname );
} // PatternExtRef::set_ascii_fullname */

//------------------------------------------------------------------------------
void PatternExtRef::set_cache_fullname( const char* the_fullname )
{
   if( my_cache_fullname ) free( my_cache_fullname ); my_cache_fullname = NULL;
   if( the_fullname && the_fullname[0] )
      my_cache_fullname = strdup( the_fullname );
} // PatternExtRef::set_cache_fullname */

//------------------------------------------------------------------------------
void PatternExtRef::set_pattern_group( void )
{
   BaseSymbol* obj = NULL;
   if(( my_pattern_group == NULL ) && ( my_info && my_info[0] ))
      obj = TR_FindSymbol( my_info, EV_PATTERN_GROUP );

   // When pattern group is created on the fly instead of loading/creating by user.
   if( obj && ( obj->GetNextEvaObject() || obj->GetPrevEvaObject() ||
                obj->GetExternalRef() ))
      my_pattern_group = obj;

   if( my_pattern_group )
   {
      char* path = strdup( expanding_path( my_pattern_group->GetAioPathEvc(),
                                           GetAIODefaultPath() ));
      EVO_ExternalRef::check_N_make_path( path );
      if( path ) free( path );
   }
} // PatternExtRef::set_pattern_group */

//------------------------------------------------------------------------------
void PatternExtRef::set_ascii_time( void )
{
   if( my_ascii_time )     free( my_ascii_time );     my_ascii_time     = NULL;
   if(( my_ascii == NULL ) || ( my_ascii[0] == 0 )) return;

   time_t      time = get_file_time( my_ascii );
   const char* str  = ( time ? ev_GetTime(( double )time ) : NULL );
   if( str ) my_ascii_time = strdup( str );
} // PatternExtRef::set_ascii_time */

//------------------------------------------------------------------------------
void PatternExtRef::set_ascii_size( void )
{
   my_ascii_size = ( signed int )get_file_size( my_ascii );
} // PatternExtRef::set_ascii_size */

//------------------------------------------------------------------------------
void PatternExtRef::set_cache_time( void )
{
   if( my_cache_time )     free( my_cache_time );     my_cache_time     = NULL;
   if(( my_cache == NULL ) || ( my_cache[0] == 0 )) return;

   time_t      time = get_file_time( my_cache );
   const char* str  = ( time ? ev_GetTime(( double )time ) : NULL );
   if( str ) my_cache_time = strdup( str );
} // PatternExtRef::set_cache_time */
//------------------------------------------------------------------------------
int PatternExtRef::add_patterns( const char* the_source, const char* the_cache,
                                 BaseSymbol* the_extref )
{
   return all_my_patterns.add_pointer_address( new PatternExtRef( the_source,
                                                                  the_cache,
                                                                  the_extref ));
} // PatternExtRef::add_patterns */

//------------------------------------------------------------------------------
int PatternExtRef::find_patterns( const PatternExtRef* the_pattern )
{
   return all_my_patterns.locate_pointer_address( the_pattern );
} // PatternExtRef::find_patterns */

//------------------------------------------------------------------------------
int PatternExtRef::del_patterns( int the_index )
{
   return all_my_patterns.remove_pointer_address( the_index );
} // PatternExtRef::del_patterns */

//------------------------------------------------------------------------------
int PatternExtRef::del_patterns( const PatternExtRef* the_pattern )
{
   return del_patterns( find_patterns( the_pattern ));
} // PatternExtRef::del_patterns */

//------------------------------------------------------------------------------
int PatternExtRef::pattern_dirty( BaseSymbol* the_pattern)
{
   return( the_pattern
           ? (( EVO_TIPattern* )the_pattern )->PatternSegmentDirty()
           : 0 );
} // PatternExtRef::need_saved */

//------------------------------------------------------------------------------
int PatternExtRef::updating_required( BaseSymbol* the_pattern, int the_save )
{
   return( the_pattern
           ? (( EVO_TIPattern* )the_pattern )->PatternSegmentUpdateRequired()
           : the_save );
} // PatternExtRef::updating_required */

//------------------------------------------------------------------------------
const char* PatternExtRef::GET_STATUS_STR( PatternFileStatus the_status )
{
   switch( the_status )
   {
      case CACHE_WON_OVER_EVO:    return "Cache Over Evo";
      case CACHE_WON_OVER_NO_EVO: return "Cache Over No Evo";
      case EVO_WON_OVER_CACHE:    return "Evo Over Cache";
      case EVO_WON_OVER_NO_CACHE: return "Evo Over No Cache";
   } // switch
   return "NO FILE";
} // PatternExtRef::GET_STATUS_STR */

//------------------------------------------------------------------------------
const char* PatternExtRef::GET_LOCKFILE_STR( LockFileStatus the_status )
{
   switch( the_status )
   {
      case LOCK_EXISTS:           return "Flex Lock";
      case DEPENDENT_LOCK_EXISTS: return "Dependent Lock";
   } // switch
   return "NO LOCK";
} // PatternExtRef::GET_LOCKFILE_STR */

//------------------------------------------------------------------------------
const char* PatternExtRef::COMPRESS_TEMPPATH( void )
{
   static char path[1024] = "";
   if(( path == 0 ) || ( path[0] == 0 ))
      sprintf( path, "/tmp/enVisionPatternCompression_%d", getpid() );
   return path;
} // PatternExtRef::COMPRESS_TEMPPATH */

//------------------------------------------------------------------------------
const char* PatternExtRef::PATTERN_TO_REMOVE_FILE( void )
{
   static char file[1024] = "";
   if(( file == 0 ) || ( file[0] == 0 ))
      sprintf( file, "/tmp/PatternsToRemove_%d.txt", getpid() );
   return file;
} // PatternExtRef::PATTERN_TO_REMOVE_FILE */

//------------------------------------------------------------------------------
const char* PatternExtRef::PATTERN_TO_COMPILE_FILE( void )
{
   static char file[1024] = "";
   if(( file == 0 ) || ( file[0] == 0 ))
      sprintf( file, "/tmp/PatternsToCompile_%d.txt", getpid() );
   return file;
} // PatternExtRef::PATTERN_TO_COMPILE_FILE */

//------------------------------------------------------------------------------
const char* PatternExtRef::PATTERN_TO_RECOMPILE_FILE( void )
{
   static char file[1024] = "";
   if(( file == 0 ) || ( file[0] == 0 ))
      sprintf( file, "/tmp/PatternsToRecompile_%d.txt", getpid() );
   return file;
} // PatternExtRef::PATTERN_TO_RECOMPILE_FILE */

//------------------------------------------------------------------------------
// RETURNS: the name of the uncompress file for the pattern
// RECEIVE: the_object     - the pattern object containing the filename, etc.
//          the_uncompress - non-zero indicating uncompress the file as well.
const char* PatternExtRef::get_compress_filename( const BaseSymbol* the_object,
                                                  int               the_uncompress )
{
   if( the_object == NULL ) return NULL;

   const EVO_ExternalRef* extref
      = ( const EVO_ExternalRef* )(( BaseSymbol* )the_object )->GetExternalRef();
   const char* fullname = extref->get_source_fullname( 0, 1 );
   check_compression( fullname, ( BaseSymbol* )the_object );

   if( !(( EVO_TIPattern* )the_object )->GetEVOCompress() ) return fullname;

   const char* tmp_path = COMPRESS_TEMPPATH();
   if( EVO_ExternalRef::check_N_make_path( tmp_path ) == 0 ) return NULL;

   const char* evo_compress_ext = getenv( EVO_COMPRESS_EXT );
   if(( evo_compress_ext == NULL ) || ( evo_compress_ext[0] == 0 ))
      return NULL;

   const char* filename = extref->get_source_file( 0 );
   static char full[2048] = "";
   memset( full, 0, sizeof( char[2048] ));
   snprintf( full, 2048, "%s/%s.%s", tmp_path, filename, evo_compress_ext );

   if( the_uncompress )
   {
      char from[2048] = "";
      snprintf( from, 2048, "%s.%s", fullname, evo_compress_ext );
      copying_a_file( from, full, "-pr" );

      const char* evo_uncompress = getenv( EVO_UNCOMPRESS );
      char tmp[4096] = "";
      snprintf( tmp, 4096, "%s %s", evo_uncompress, full );
      
      system( tmp ); // run command

   }

   char* ext = strrchr( full, '.' );
   if( ext && ext[0] ) ext[0] = 0;
   return full;
} // PatternExtRef::get_compress_filename */

//------------------------------------------------------------------------------
PatternExtRef* PatternExtRef::get_patterns( int the_index )
{
   return all_my_patterns[ the_index ];
} // PatternExtRef::get_patterns */

//------------------------------------------------------------------------------
char* PatternExtRef::get_SyntaxString( BaseSymbol* the_object, int& the_line )
{
   if( the_object == NULL ) return NULL;
   ev_type type_val = the_object->GetType();
   if( !(( type_val == EV_TI_PATTERN ) ||
         (( type_val == EV_NULL_SYMBOL ) &&
          ((( EVO_NullSymbol* )the_object )->GetOldType() == EV_TI_PATTERN ))))
      return NULL;

   const char* fullname = get_compress_filename( the_object, 1 );
   if(( fullname == NULL ) || ( fullname[0] == 0 )) return NULL;

   HP_ObjectList* list = ParseFile(fullname, the_object->GetExternalRef(), FALSE);

   if( list == NULL ) return NULL;
   
   if( list && list->GetHead() )
   {
      HP_ObjectNode* node = list->GetHead();
      the_line            = node->GetLineNumber();
      the_object->SetSyntaxInfo( node->GetComment().c_str(),
                                 node->GetComment().size(),
                                 NULL, 0, the_line );
   }

   FILE* file = fopen( fullname, "r" );
   char* str = NULL;
   if( file )
   {
      for( int ii = 1; ii < the_line; ii++ )
         while( getc( file ) != '\n' )     ;

      signed int  size = get_file_size( fullname );
      str = new char[ size + 1 ];
      memset( str, 0, sizeof( char ) * ( size + 1 ));
      signed int offset = ftell( file );
      if( fread( str, ( size - offset ), 1, file ) == 0 )
         tr_error_handler( ERR_SEVERE, EV_OBJLOAD, TR, "ERROR_2_STR", 0,
                           __FILE__, __LINE__, "Error reading file:",
                           fullname );
      fclose( file );
   }

   list->destroy();   // Here list is not null
   delete list;       // Here list is not null

   return str;
} // PatternExtRef::get_SyntaxString */

//------------------------------------------------------------------------------
void PatternExtRef::cleanup_compress_file( const BaseSymbol* the_object )
{
   if( the_object == NULL ) return;
   ev_type type_val = the_object->GetType();
   if( !(( type_val == EV_TI_PATTERN ) ||
         (( type_val == EV_NULL_SYMBOL ) &&
          ((( EVO_NullSymbol* )the_object )->GetOldType() == EV_TI_PATTERN ))))
      return;

   const char* fullname = get_compress_filename( the_object );
   if(( fullname && fullname[0] ) && the_object &&
      (( EVO_TIPattern* )the_object )->GetEVOCompress() )
      removing_a_file( fullname );
} // PatternExtRef::cleanup_compress_file */

//------------------------------------------------------------------------------
void PatternExtRef::cleanup_temporary_files( void )
{
   if( access( COMPRESS_TEMPPATH(), F_OK )  == 0 )
      removing_a_file( COMPRESS_TEMPPATH(), 1 );
   if( access( PATTERN_TO_REMOVE_FILE(), F_OK ) == 0 )
      removing_a_file( PATTERN_TO_REMOVE_FILE() );
   if( access( PATTERN_TO_COMPILE_FILE(), F_OK ) == 0 )
      removing_a_file( PATTERN_TO_COMPILE_FILE() );
   if( access( PATTERN_TO_RECOMPILE_FILE(), F_OK ) == 0 )
      removing_a_file( PATTERN_TO_RECOMPILE_FILE() );
} // PatternExtRef::cleanup_temporary_files

//------------------------------------------------------------------------------
void PatternExtRef::evaluate_status( void )
{
   set_pattern_group();
   set_status();  // this will do the set_lockfile as well
   TR_DEBUG2( EXTERNAL_REF, BIT_4, 0, "PatternExtRef::evaluate_status() %s;%s",
              GET_STATUS_STR( my_status ), GET_LOCKFILE_STR( my_lockfile ));
} // PatternExtRef::evaluate_status */

//------------------------------------------------------------------------------
const char* PatternExtRef::get_resolve_ascii_fullname( const char* the_from ) const
{
   if( my_external_ref == NULL ) return get_ascii_fullname();
   EVO_ExternalRef* ext = ( EVO_ExternalRef* )my_external_ref;
   return( ext->get_source_fullname( 0, 1, the_from ));
} // PatternExtRef::get_resolve_ascii_fullname */

//------------------------------------------------------------------------------
const char* PatternExtRef::get_resolve_cache_fullname( const char* the_from ) const
{
   if( my_external_ref == NULL ) return get_cache_fullname();
   EVO_ExternalRef* ext = ( EVO_ExternalRef* )my_external_ref;
   const char* ascii = ext->get_source_file( 0 );
   const char* cache = ext->get_cache_file();
   char*    fullname = ( char* )ext->get_cache_fullname( 1, the_from );
   int      fr_ascii = 0;

   if( ascii && ascii[0] )
   {
      char* source    = strdup( ascii );
      char* extension = ( source ? strchr( source, '.' ) : 0 );
      if( extension && extension[0] ) extension[0] = 0;
      if( strcmp( EV_NS( cache ), EV_NS( source )))
      {
         fr_ascii = 1;
         int len  = ( strlen( fullname ) * 2 ) + 1;
         fullname = new char[ len ];
         memset( fullname, 0, sizeof( char ) * len );
         sprintf( fullname, "%s/%s", ext->get_cache_path( 1, the_from ), ascii );
      } // if not same name
      if( source ) free( source );
   } // if ascii

   const char* flex = change_extension( fullname, EPF_EXTENSION);
   if( fr_ascii && fullname ) delete[] fullname;
   return flex;
} // PatternExtRef::get_resolve_cache_fullname */

//------------------------------------------------------------------------------
static int found_compression( const char* the_filename, const char* the_compress_ext,
                              int         the_backup = 0 )
{
   int len = strlen( the_filename ) + 3;
   char* compressed = new char[len+1];
   sprintf( compressed, "%s.%s", the_filename, the_compress_ext );
   int readable = ( access( compressed, F_OK ) == 0 );
   if( readable && the_backup ) ObjectProcess::backup_a_file( compressed );
   if( compressed ) delete[] compressed;
   return readable;
} // found_compression */

//------------------------------------------------------------------------------
int PatternExtRef::chk_N_compress_evo( BaseSymbol* the_pattern ) const
{
   if( the_pattern == NULL )
       return -1;
   EVO_TIPattern* obj = NULL;
   if( the_pattern->GetType() == EV_TI_PATTERN )
       obj = ( EVO_TIPattern* )the_pattern;
   else
   {
   const char* name = the_pattern->GetName();
   obj = ( EVO_TIPattern* )TR_FindSymbol( EV_NS(name), EV_TI_PATTERN );
   }    

   // No object or object specified no compression
   if(( obj == NULL ) || !obj->GetEVOCompress() ) return 1;

   const char* evo_compress_ext = getenv( EVO_COMPRESS_EXT );
   const char* evo_compress     = getenv( EVO_COMPRESS );
   const char* fullname         = get_ascii_fullname();
   int         is_accessible    = access( fullname, F_OK );

   // Compress environment is not set, is there a file?
   if( !(( evo_compress && evo_compress[0] ) &&
         ( evo_compress_ext && evo_compress_ext[0] )))
      return( is_accessible == 0 );

   // From here on, compress environment is set, so check stuff.

   int is_compress_ext = chk_extension( fullname, evo_compress_ext );

   // File is already compress and found.
   if( is_compress_ext && ( is_accessible == 0 )) return 1;

   // FIle is not compress, and uncompress version is not found, so cant do the
   // compression, skip it.
   if( !is_compress_ext && ( is_accessible == -1 )) return 0;

   // No compress file found, but uncompress version is found -- so do the
   // compression.
   char* file = strdup( fullname );
   char* ext  = strrchr( file, '.' );
   if( ext && ext[0] && strstr( ext, evo_compress_ext )) ext[0] = 0;
   found_compression( fullname, evo_compress_ext, 1 );
   char tmp[4096] = "";
   snprintf( tmp, 4096, "%s %s", evo_compress, file );
   
   system( tmp ); // run command

   if( file ) free( file );

   return 1;
} // PatternExtRef::chk_N_compress_evo */

//------------------------------------------------------------------------------
const char* PatternExtRef::COMPRESS_PROGRAM[][3]
   = { { "gzip",	"gz",	"gzip -d" },
       { "compress",	"Z",	"uncompress" },
       { NULL,		NULL,	NULL } };

int PatternExtRef::check_compression( const char* the_filename,
                                       BaseSymbol* the_object )
{
   if( access( the_filename, F_OK ) == 0 ) return 1;  // found the file

   static char ENV_COMPRESS[3][120] = { "", "", "" };

   for( int ii = 0; COMPRESS_PROGRAM[ii][0]; ii++ )
      if( found_compression( the_filename, COMPRESS_PROGRAM[ii][1] ))
      {
         if( the_object ) (( EVO_TIPattern* )the_object )->SetEVOCompress(TRUE );

         sprintf( ENV_COMPRESS[0], "%s=%s", EVO_COMPRESS, COMPRESS_PROGRAM[ii][0] );
         sprintf( ENV_COMPRESS[1], "%s=%s", EVO_COMPRESS_EXT, COMPRESS_PROGRAM[ii][1] );
         sprintf( ENV_COMPRESS[2], "%s=%s", EVO_UNCOMPRESS, COMPRESS_PROGRAM[ii][2] );

         for( int jj = 0; jj < 3; jj++ ) putenv( ENV_COMPRESS[jj] );
         return 1;
      }

   return 0;
} // PatternExtRef::check_compression */

//==============================================================================
