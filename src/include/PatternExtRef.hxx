////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      PatternExtRef.hxx
// Created:     Jun 05, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/05/00  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/ExternalRef/PatternExtRef.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(PATTERNEXTREF_HXX)
#define PATTERNEXTREF_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <stddef.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class BaseSymbol;
class EVO_TIPattern;
class HP_ObjectList;
class EVO_ExternalRef;

class PatternExtRef
{
   public:
      enum PatternFileStatus { NO_FILE_EXIST		= 0x0,
                               CACHE_WON_OVER_EVO	= 0x1,
                               CACHE_WON_OVER_NO_EVO	= 0x2,
                               EVO_WON_OVER_CACHE	= 0x4,
                               EVO_WON_OVER_NO_CACHE	= 0x8 };

      enum LockFileStatus { NO_LOCK_EXISTS        = 0x0,
                            LOCK_EXISTS           = 0x1,
                            DEPENDENT_LOCK_EXISTS = 0x2 };

      ~PatternExtRef( void );
      void set_filename( const char* the_source, const char* the_cache );

      PatternFileStatus get_status( void ) const
      { return my_status ; } 

      LockFileStatus    get_lockfile( void ) const
      { return my_lockfile ; }

      int  to_compile( void ) const;
      int  is_lockfile( void ) const;
      int  is_lockfile_only( void ) const;
      int  is_compress( void ) const;


      const char* get_ascii_file( void ) const;
      const char* get_ascii_name( void ) const;
      const char* get_ascii_path( void ) const;
      const char* get_ascii_fullname( void ) const;
      const char* get_ascii_time( void ) const;
      signed int        get_ascii_size( void ) const;

      const char* get_cache_file( void ) const;
      const char* get_cache_name( void ) const;
      const char* get_cache_path( void ) const;
      const char* get_cache_fullname( void ) const;
      const char* get_cache_lockfile( void ) const;
      const char* get_cache_time( void ) const;

      void        set_info( const char* the_info );
      const char* get_info( void ) const;

      void        set_extref( BaseSymbol* the_extref );
      int         chk_N_copy_cache( const char* the_from,
                                    BaseSymbol* the_pattern,
                                    const char* the_cache_from = NULL ) const;
      int         chk_N_copy_ascii( const char* the_from,
				    BaseSymbol* the_pattern,
                                    const char* the_ascii_from = NULL ) const;

      int         postprocess_pattern( BaseSymbol* the_pattern ) const;

      static int  add_patterns( const char* the_source, const char* the_cache,
                                BaseSymbol* the_extref );
      static int  find_patterns( const PatternExtRef* the_pattern );
      static int  del_patterns( int the_index );
      static int  del_patterns( const PatternExtRef* the_pattern );
      static int  pattern_dirty( BaseSymbol* the_pattern);
      static int  updating_required( BaseSymbol* the_pattern, int the_save );

      static const char* EPF_EXTENSION;
      static const char* EVO_COMPRESS;
      static const char* EVO_UNCOMPRESS;
      static const char* EVO_COMPRESS_EXT;
      static const char* COMPRESS_PROGRAM[][3];

      static const char* GET_STATUS_STR( PatternFileStatus the_status );
      static const char* GET_LOCKFILE_STR( LockFileStatus the_status );

      static PatternExtRef* get_patterns( int the_index );
      static char* get_SyntaxString( BaseSymbol* the_object, int& the_line );
      static void  cleanup_compress_file( const BaseSymbol* the_object );
      static void  cleanup_temporary_files( void );
      static int   check_compression( const char* the_filename,
                                      BaseSymbol* the_object );

      EVO_ExternalRef* get_external_ref() { return (EVO_ExternalRef*) my_external_ref; }

   protected:
      PatternExtRef( const char* the_source = 0, const char* the_cache = 0,
                     BaseSymbol* the_extref = 0 );

   private:
      static const char* COMPRESS_TEMPPATH( void );
      static const char* PATTERN_TO_REMOVE_FILE( void );
      static const char* PATTERN_TO_COMPILE_FILE( void );
      static const char* PATTERN_TO_RECOMPILE_FILE( void );
      static const char* get_compress_filename( const BaseSymbol* the_object,
                                                int               the_compress = 0 );

      void set_ascii_file( const char* the_fullname );
      void set_cache_file( const char* the_fullname );
      void set_name( const char* the_name );

      void evaluate_status( void );
      void set_status( void );
      void set_lockfile( void );
      void set_ascii_fullname( const char* the_fullname );
      void set_cache_fullname( const char* the_fullname );
      void set_pattern_group( void );

      void set_ascii_time( void );
      void set_ascii_size( void );
      void set_cache_time( void );

      int  chk_N_compress_evo( BaseSymbol* the_pattern ) const;
      int  is_epf_format( void ) const;

      const char* get_resolve_ascii_path( const char* the_from = NULL ) const;
      const char* get_resolve_ascii_fullname( const char* the_from = NULL ) const;

      const char* get_resolve_cache_path( const char* the_from = NULL ) const;
      const char* get_resolve_cache_fullname( const char* the_from = NULL ) const;

      PatternFileStatus my_status;
      LockFileStatus    my_lockfile;

      char*             my_ascii;
      char*             my_cache;
      char*             my_name;            // Cache name from Cache Entry
      int               my_compress;

      char*             my_ascii_fullname;
      char*             my_cache_fullname;  // .flex fullname w/out extension
      char*             my_info;

      char*             my_ascii_time;
      char*             my_cache_time;
      signed int              my_ascii_size;

      BaseSymbol*       my_pattern_group;
      BaseSymbol*       my_external_ref;
      int               my_epf_format;

}; // PatternExtRef */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

inline int PatternExtRef::to_compile( void ) const
{
   return(( get_status() == EVO_WON_OVER_CACHE ) ||
          ( get_status() == EVO_WON_OVER_NO_CACHE ));
} // PatternExtRef::to_compile */

//------------------------------------------------------------------------------
inline int PatternExtRef::is_lockfile( void ) const
{
   return( get_lockfile() != NO_LOCK_EXISTS );
} // PatternExtRef::is_lockfile */

//------------------------------------------------------------------------------
inline int PatternExtRef::is_lockfile_only( void ) const
{
   return( is_lockfile() && ( get_lockfile() != DEPENDENT_LOCK_EXISTS ));
} // PatternExtRef::is_lockfile_only */

//------------------------------------------------------------------------------
inline int PatternExtRef::is_compress( void ) const
{
   return my_compress;
} // PatternExtRef::is_compress */

//------------------------------------------------------------------------------
inline const char* PatternExtRef::get_ascii_file( void ) const
{
   return( my_ascii ? my_ascii : "" );
} // PatternExtRef::get_ascii_file */

//------------------------------------------------------------------------------
inline const char* PatternExtRef::get_ascii_fullname( void ) const
{
   return( my_ascii_fullname ? my_ascii_fullname : "" );
} // PatternExtRef::get_ascii_fullname */

//------------------------------------------------------------------------------
inline const char* PatternExtRef::get_ascii_time( void ) const
{
   return( my_ascii_time ? my_ascii_time : "" );
} // PatternExtRef::get_ascii_time */

//------------------------------------------------------------------------------
inline signed int PatternExtRef::get_ascii_size( void ) const
{
   return my_ascii_size;
} // PatternExtRef::get_ascii_size */

//------------------------------------------------------------------------------
inline const char* PatternExtRef::get_cache_fullname( void ) const
{
   return( my_cache_fullname ? my_cache_fullname : "" );
} // PatternExtRef::get_cache_fullname */

//------------------------------------------------------------------------------
inline const char* PatternExtRef::get_cache_time( void ) const
{
   return( my_cache_time ? my_cache_time : "" );
} // PatternExtRef::get_ascii_time */

//------------------------------------------------------------------------------
inline const char* PatternExtRef::get_info( void ) const
{
   return( my_info ? my_info : "" );
} // PatternExtRef::get_info */

//------------------------------------------------------------------------------
inline int PatternExtRef::is_epf_format( void ) const
{
   return( my_epf_format );
} // PatternExtRef::is_epf_format */



//------------------------------------------------------------------------------
#endif // PATTERNEXTREF_HXX
