///////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVO_ExternalRef.cxx
// Created:     May 01, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/01/00  rst  Initial implementation by rajanee
//              07/03/03  JT   spr#75828 When an external ref object being saved
//                             isn't part of an external ref, warn user that
//                             he/she can't save something that isn't part of an
//                             external ref.
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <HPObj4Shm.hxx>
#include <EVSOExtRef.hxx>
#include <PatternExtRef.hxx>
#include <EVO_ExternalRef.hxx>
#include <filestuff.h>
#include <object_load.hxx>
#include <TIPattern.hxx>
#include <stdlib.h>
#include <EVSODescription.hxx>
#include <UTL_ApplicationLibrary.h>
#include <UTL_LimitTable.h>
#include "Source_Selection.hxx"

// in LoadFile.cxx
HP_ObjectList* LoadExternalRef( HP_ObjectList* the_list,
                                const char*    the_from_file,
                                BaseSymbol*    the_ext );

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

PointerQueue<void>* my_saved = NULL;
static uid_t        my_uid   = getuid();
static gid_t        my_gid   = getgid();

// CLASS IMPLEMENTATION ********************************************************
EVO_ExternalRef::EVO_ExternalRef( boolean the_append_top_level )
   : BaseSymbol( EV_EXTERNAL_REF ),
     my_multiple( 1 ),
     my_external_type( EVO ),
     my_name(),
     my_special_info(),
     my_cache_file(),
     my_cache_path(),
     my_source_path(),
     my_file_list( BASE_SHARED_SHMINFO ),
     my_parent()
{
   autobin_state = 1;  // for backcompatibility, default is autobin on

   if( !the_append_top_level ) removing_object( this );
} // EVO_ExternalRef::EVO_ExternalRef */

//------------------------------------------------------------------------------
EVO_ExternalRef::~EVO_ExternalRef()
{
   my_name.free();
   my_special_info.free();
   my_cache_file.free();
   my_cache_path.free();
   my_source_path.free();

   int numFiles = total_source_files() ;
   for (int file = 0; file < numFiles; ++file) {
      ObjectFileRef *ref = my_file_list[file].dref();
      if (ref) {
         for (BaseSymbol *obj = ref->get_object(); obj; obj = obj->GetNextEvaObject())
            obj->SetExternalRef(0);
         delete ref;
      }
   }
   my_file_list.Zap();
} // EVO_ExternalRef::~EVO_ExternalRef */

//------------------------------------------------------------------------------
// RETURNS: the external reference version string of file at the index
const char* EVO_ExternalRef::get_version( int the_index ) const
{
   const ObjectFileRef* ref = get_object_file( the_index );
   return( ref ? ref->get_version() : "" );
} // EVO_ExternalRef::get_version */

//------------------------------------------------------------------------------
// RETURNS: the external reference type string
const char* EVO_ExternalRef::get_external_type( void ) const
{
   return type_string();
} // EVO_ExternalRef::get_external_type */
//------------------------------------------------------------------------------
// RETURNS: the cache path of the external reference field
// RECEIVE: the_resolve - to resolve the path into an absolute path
//          the_from    - to resolve using the from path otherwise resolve from
//                        where the file is loaded from
const char* EVO_ExternalRef::get_cache_path( int         the_resolved,
                                             const char* the_from ) const
{
   const char* path = my_cache_path.GetStringSafe();
   const char* from = (( the_from && the_from[0] )
                       ? the_from
                       : dir_part( get_load_from_file() ));
   return ( the_resolved ? expanding_path( path, from ) : path );
} // EVO_ExternalRef::get_cache_path */

//------------------------------------------------------------------------------
// RETURNS: the path of the external reference field
// RECIEVE: the_resolve - to resolve the path into an absolute path
//          the_from    - to resolve using the from path otherwise resolve from
//                        where the file is loaded from
const char* EVO_ExternalRef::get_source_path( int         the_resolved,
                                              const char* the_from ) const
{
   const char* path = my_source_path.GetStringSafe();
   const char* from = (( the_from && the_from[0] )
                       ? the_from
                       : dir_part( get_load_from_file() ));
   return ( the_resolved ? expanding_path( path, from ) : path );
} // EVO_ExternalRef::get_source_path */

//------------------------------------------------------------------------------
// RETURNS: the file[x] item in the list
// RECEIVE: the_index - the position in the array
const char* EVO_ExternalRef::get_source_file( int the_index ) const
{
   if( !validate_index( the_index )) return "";

   const ObjectFileRef* ref = get_object_file( the_index );
   return( ref ? ref->get_filename() : "" );
} // EVO_ExternalRef::get_source_file */

//------------------------------------------------------------------------------
// RETURNS: the cache filename including the path
// RECIEVE: the_resolve - to resolve the path into an absolute path
//          the_from    - to resolve using the from path otherwise resolve from
//                        where the file is loaded from
const char* EVO_ExternalRef::get_cache_fullname( int         the_resolved,
                                                 const char* the_from ) const
{
   if( !is_cache_file_given() ) return "";

   static char* buffer = NULL;
   const char*  path   = ( is_cache_path_given()
                           ? get_cache_path( the_resolved, the_from )
                           : get_source_path( the_resolved, the_from ));

   // get correct filename based on external ref type
   char* file = NULL;
   char* ext = NULL;
   if (get_external_type_val() != PATTERN)
      file = strdup((char*)get_cache_file());
   else
   {
      file = strdup( file_part( get_source_file( 0 )));
      ext  = strchr( file, '.' );
      if( ext && ext[0] ) ext[0] = 0;
   }
   int          len    = strlen( path ) + strlen( file ) + 2;
   int          length = ( buffer ? strlen( buffer ) : 0 );

   if(( buffer == NULL ) || ( length < len ))
   {
      if( buffer ) delete[] buffer;
      buffer = new char[len];
      length = len;
   } // if no buffer or too small

   const char* slash = "/";
   if( path && ( path[strlen(path)-1] == '/' )) slash = "";

   memset( buffer, 0, sizeof( char ) * length );
   sprintf( buffer, "%s%s%s", path, slash, file );
   if (file) free( file );
   return buffer;
} // EVO_ExternalRef::get_cache_fullname */

//------------------------------------------------------------------------------
// RETURNS: the file[x] item in the list including the path
// RECEIVE: the_index   - the position in the array
//          the_resolve - to resolve the path into an absolute path
//          the_from    - to resolve using the from path otherwise resolve from
//                        where the file is loaded from
const char* EVO_ExternalRef::get_source_fullname( int         the_index,
                                                  int         the_resolved,
                                                  const char* the_from ) const
{
   if( total_source_files() <= 0 ) return "";
   if( !validate_index( the_index )) return "";

   static char* buffer = NULL;
   const char*  path   = (( is_source_path_given() ||
                            ( get_external_type_val() == PATTERN ))
                          ? get_source_path( the_resolved, the_from )
                          : get_cache_path( the_resolved, the_from ));
   const char*  file   = get_source_file( the_index );
   int          len    = strlen( path ) + strlen( file ) + 2;
   int          length = ( buffer ? strlen( buffer ) : 0 );

   if(( buffer == NULL ) || ( length < len ))
   {
      if( buffer ) delete[] buffer;
      buffer = new char[len];
      length = len;
   } // if no buffer or too small

   const char* slash = "/";
   if( path && ( path[strlen(path)-1] == '/' )) slash = "";

   memset( buffer, 0, sizeof( char ) * length );
   sprintf( buffer, "%s%s%s", path, slash, file );
   return buffer;
} // EVO_ExternalRef::get_source_fullname */
//------------------------------------------------------------------------------
// PURPOSE: To rename the source file of the given index
// RECEIVE: the_index    - the position of the file in the array
//          the_filename - the new name of the file
int EVO_ExternalRef::rename_source_file( int         the_index,
                                         const char* the_filename )
{
   if( !validate_index( the_index )) return 0;
   ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( the_index );
   if( ref == NULL ) return 0;
   ref->set_filename( the_filename );
   return 1;
} // EVO_ExternalRef::rename_source_file */

//------------------------------------------------------------------------------
// PURPOSE: To set the copy mode of each file in the array
// RECEIVE: the_mode - the mode to be set
int EVO_ExternalRef::set_copymode( const CopyModeEnum the_mode )
{
   for( int ii = 0; ii < total_source_files(); ii++ )
      set_copymode( ii, the_mode );
   return 1;
} // EVO_ExternalRef::set_copymode */

//------------------------------------------------------------------------------
// PURPOSE: To set the copy mode of the index given.
// RECEIVE: the_index - the position of the file in the array
//          the_mode  - the mode to be set
// NOTES:   If the filename given is of type EVSO, check to see if the .tmk
//          version is found in the array.  If not, then all sources are to be
//          set the the mode given
int EVO_ExternalRef::set_copymode( int the_index, const CopyModeEnum the_mode )
{
   if(( get_external_type_val() == EVSO ) && ( total_files() != total_source_files() ))
   {
      for( int ii = 0; ii < total_source_files(); ii++ )
      {
         ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( ii );
         if( ref ) ref->set_copymode( the_mode );
      }
      return 1;
   } // if EVSO, and all sources are .cxx

   if( !validate_index( the_index )) return 0;
   ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( the_index );
   if( ref == NULL ) return 0;
   ref->set_copymode( the_mode );
   return 1;
} // EVO_ExternalRef::set_copymode */

//------------------------------------------------------------------------------
// RETURNS: the mode of the file[x]
// RECEIVE: the_index - the position of the file in the array
EVO_ExternalRef::CopyModeEnum EVO_ExternalRef::get_source_copymode( int the_index ) const
{
   if( !validate_index( the_index )) return UNKNOWN;
   ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( the_index );
   if( ref ) return ref->get_copymode();;
   return UNKNOWN;
} // EVO_ExternalRef::get_copymode */

//------------------------------------------------------------------------------
int EVO_ExternalRef::set_permission( int the_index, const PathAccess the_access )
{
   if(( get_external_type_val() == EVSO ) && ( total_files() != total_source_files() ))
   {
      for( int ii = 0; ii < total_source_files(); ii++ )
      {
         ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( ii );
         if( ref ) ref->set_permission( the_access );
      }
      return 1;
   } // if EVSO, and all sources are .cxx

   if( !validate_index( the_index )) return 0;
   ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( the_index );
   if( ref == NULL ) return 0;
   ref->set_permission( the_access );
   return 1;
} // EVO_ExternalRef::set_permission */

//------------------------------------------------------------------------------
// RETURNS: the mode of the file[x]
// RECEIVE: the_index - the position of the file in the array
EVO_ExternalRef::PathAccess EVO_ExternalRef::access_permission( int the_index ) const
{
   if( !validate_index( the_index )) return NO_ACCESS;
   ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( the_index );
   if( ref ) return ref->access_permission();;
   return NO_ACCESS;
} // EVO_ExternalRef::access_permission */

//------------------------------------------------------------------------------
// PURPOSE: To set the external reference type to the type given
// RECEIVE: the_type - the string representing the type
void EVO_ExternalRef::set_external_type( const char* the_type )
{
   my_external_type = get_type( the_type );
} // EVO_ExternalRef::set_external_type */

//------------------------------------------------------------------------------
// PURPOSE: To set the name field of the external reference
// RECEIVE: the_name - the string
void EVO_ExternalRef::set_name_string( const char* the_name )
{
   if( the_name && the_name[0] )
      my_name.strcpy( the_name, BASE_SHARED_SHMINFO );
} // EVO_ExternalRef::set_name_string */

//------------------------------------------------------------------------------
// PURPOSE: To set the special information of the external reference
// RECEIVE: the_info - the string
void EVO_ExternalRef::set_special_info( const char* the_info )
{
   if( the_info && the_info[0] )
      my_special_info.strcpy( the_info, BASE_SHARED_SHMINFO );
} // EVO_ExternalRef::set_special_info */

//------------------------------------------------------------------------------
// PURPOSE: To set the cache path field of the external reference
// RECEIVE: the_path - the cache path
void EVO_ExternalRef::set_cache_path( const char* the_path )
{
   if( the_path && the_path[0] )
      my_cache_path.strcpy( strip_spaces( the_path ), BASE_SHARED_SHMINFO );
} // EVO_ExternalRef::set_cache_path */

//------------------------------------------------------------------------------
// PURPOSE: To set the cache file field of the external reference
// RECEIVE: the_file - the cache filename, just the name
void EVO_ExternalRef::set_cache_file( const char* the_file )
{
   if( the_file && the_file[0] )
      my_cache_file.strcpy( strip_spaces( the_file ), BASE_SHARED_SHMINFO );
} // EVO_ExternalRef::set_cache_file */

//------------------------------------------------------------------------------
// PURPOSE: To set the path field of the external reference
// RECEIVE: the_path - the path
void EVO_ExternalRef::set_source_path( const char* the_path )
{
   if( the_path && the_path[0] )
      my_source_path.strcpy( strip_spaces( the_path ), BASE_SHARED_SHMINFO );
} // EVO_ExternalRef::set_source_path */

//------------------------------------------------------------------------------
// PURPOSE: To resolve both the path and cache path of external reference
// RECEIVE: the_from - the new path that now the file is loaded from
void EVO_ExternalRef::resolve_external_path( const char* the_from,
                                             const char* the_cfrom )
{
   EV_String path( the_from );
   EV_String resolve( resolve_source_path( path ));
   EV_String absPath( get_source_path( 1 ));

   if(( resolve != absPath ) && strcmp( resolve, get_source_path() ))
   {
      set_source_path( resolve );
      SetNeedsSave();
   }

   if( the_cfrom ) path = the_cfrom;
   resolve = resolve_cache_path( path );
   absPath = get_cache_path( 1 );

   if(( resolve != absPath ) && strcmp( resolve, get_cache_path() ))
   {
      set_cache_path( resolve );
      SetNeedsSave();
   }
} // EVO_ExternalRef::resolve_external_path */

//------------------------------------------------------------------------------
// PURPOSE: To set the parent of myself
// RECEIVE: the_ptr - the pointer to the parent
void EVO_ExternalRef::set_parent_extref( BaseSymbol* the_ptr )
{
   if( the_ptr ) my_parent = *the_ptr; else my_parent.SetNull();
} // EVO_ExternalRef::set_parent_extref */

//------------------------------------------------------------------------------
// PURPOSE: To set the first object for filename[x]
// RECEIVE: the_index  - the position of the file in the array
//          the_object - the head of the list of the object
void EVO_ExternalRef::set_first_object( int         the_index,
                                        BaseSymbol* the_object )
{
   if( the_object && ( the_object->GetExternalRef() == this ))
      set_evo_object( the_index, the_object );
} // EVO_ExternalRef::set_first_object */

//------------------------------------------------------------------------------
// PURPOSE: To set the head list of the object and the version string
//          corresponding to filename[x]
// RECEIVE: the_index   - the position of the file in the array
//          the_head    - the head of the list of the object
//          the_version - the version string from the first line inside the evo
//          the_force   - forcing the setting of ExternalRef
void EVO_ExternalRef::set_object_list( int         the_index,
                                       BaseSymbol* the_head,
                                       const char* the_version,
                                       int         the_force )
{
   ObjectFileRef* obj = get_object_file( the_index );
   if( obj )
   {
      obj->set_object( the_head );
      obj->set_version( the_version );
   }

   update_internal( the_index, the_head, the_force );
} // EVO_ExternalRef::set_object_list */

//------------------------------------------------------------------------------
// PURPOSE: To set the File, Path, Cache, CachePath for each object in the list
// RECEIVE: the_index - the position of the file in the array
//          the_head  - the head of the list of the object
//          the_force - forcing the setting of ExternalRef
void EVO_ExternalRef::update_internal( int the_index, BaseSymbol* the_head,
                                       int the_force )
{
   for( BaseSymbol* node = the_head; node; node = node->GetNextEvaObject() )
      node->SetExternalRef( this, the_index, the_force ); // do other part too
} // EVO_ExternalRef::update_internal */

//------------------------------------------------------------------------------
void EVO_ExternalRef::update_internal( EVSODescription* the_dscp )
{
   if(( get_external_type_val() != EVSO ) || ( the_dscp == NULL )) return;
   the_dscp->SetExternalRef( this );

   if( !is_multiple() )
   {
      my_multiple = 0;
      return; // using .tmk -- so dont neet to update
   }

   for( int ii = the_dscp->total_methods(); ii < total_source_files(); ii++ )
   {
      ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( ii );
      if( ref ) delete ref;
      my_file_list.Zap( ii );
   }

   for( int jj = 0; jj < the_dscp->total_methods(); jj++ )
   {
      const char* file = the_dscp->get_method_filename( jj );
      insert_source_file( jj, file );
   }
   my_multiple = 1;
} // EVO_ExternalRef::update_internal */

//------------------------------------------------------------------------------
void EVO_ExternalRef::unlink_method( void )
{
   if( get_external_type_val() != EVSO ) return;
   my_multiple = ( is_multiple() ? -2 : -1 );
} // EVO_ExternalRef::unlink_method */

//------------------------------------------------------------------------------
int EVO_ExternalRef::is_unlink_method( void ) const
{
   return(( get_external_type_val() == EVSO ) && ( my_multiple < 0 ));
} // EVO_ExternalRef::is_unlink_method */

//------------------------------------------------------------------------------
// PURPOSE: To add the source file into the array
// RECEIVE: the_file - the name of the file
int EVO_ExternalRef::add_source_file( const char* the_file )
{
   return insert_source_file( total_source_files(), the_file );
} // EVO_ExternalRef::add_source_file */

//------------------------------------------------------------------------------
// RETURNS: the position of the file if found, otherwize -1 is returned
// RECEIVE: the_file     - the name of the file
//          the_fullpath - indicating if the file given is a fullname or not
int EVO_ExternalRef::find_source_file( const char* the_file, int the_fullpath ) const
{
   if(( the_file == NULL ) || ( the_file[0] == 0 )) return -1;
   for( int ii = 0; ii < total_source_files(); ii++ )
   {
      const char* file = ( the_fullpath
                           ? get_source_fullname( ii, the_fullpath )
                           : get_source_file( ii ));
      if( strcmp( the_file, file ) == 0 ) // found
         return ii;
   }
   return -1;
} // EVO_ExternalRef::find_source_file */

//------------------------------------------------------------------------------
// RETURNS: Total files the external reference has
int EVO_ExternalRef::total_source_files( void ) const
{
   return( my_file_list.LargestDefined() + 1 );
} // EVO_ExteranlRef::total_source_files */

//------------------------------------------------------------------------------
// RETURNS: Actual total files -- not the source files in the array
// NOTES:   Because of the complexity of the EVSO, the file fields may contain
//          source code which compile into one cache file, hence the actual
//          total files is 1.  On the other hand, the file fields may contain
//          the .tmk, hence, one .tmk if one .evso, so the actual total files is
//          the total_source_files.
int EVO_ExternalRef::total_files( void ) const
{
   if( get_external_type_val() == EVO ) return total_source_files();
   if( get_external_type_val() == PATTERN ) return total_source_files();

   if( chk_extension( get_source_file( 0 ), txt_mk_extension() ))
      return total_source_files();

   return 1;
} // EVO_ExternalRef::total_files */

//------------------------------------------------------------------------------
// RETURNS: the file name of the index given if the type is not EVSO.  If the
//          type is EVSO, depending whether the source is listed as .cxx or
//          .tmk.  If listed as .cxx, then show the cache filename.  If listed
//          as .tmk, change the extension of file[x] to .evso.
// RECEIVE: the_index - the position of the file
const char* EVO_ExternalRef::get_saved_file( int the_index ) const
{
   if( get_external_type_val() == EVO ) return get_source_file( the_index );
   if( get_external_type_val() == PATTERN ) return get_source_file( the_index );
   if( get_external_type_val() == UTSO )
      return get_source_file( the_index );

   // All the source is a list of .cxx files
   if( total_files() != total_source_files() ) return get_cache_file();
   return( change_extension( get_source_file( the_index ), dll_extension()));
} // EVO_ExternalRef::get_saved_file */

//------------------------------------------------------------------------------
// RETURNS: Total objects in the ExternalRef, recursively calculated all objects
//          in the ExternalRef within ExternalRef.
int EVO_ExternalRef::objects_in_total( void ) const
{
   int total = 0;
   for( int ii = 0; ii < total_source_files(); ii++ )
   {
      total = total + total_object_list( ii );
      for( BaseSymbol* obj = ( BaseSymbol* )get_object_list( ii ); obj;
           obj = obj->GetNextEvaObject() )
         if( obj->GetType() == EV_EXTERNAL_REF )
            total = total + (( EVO_ExternalRef* )obj )->objects_in_total();
   }
   return total;
} // EVO_ExternalRef::objects_in_total */

#if LEGACY_ASCII
//------------------------------------------------------------------------------
void EVO_ExternalRef::Save__vtl( FILE* the_file, int )
{
    int x = total_source_files();

   if(( total_source_files() <= 0 ) && !is_cache_file_given() ) return;
   if( is_unlink_method() ) return;   // EVSO is unlinked dont save.
   CopyModeEnum mode = check_modes();

   // Create ExternalRef for all other type, except PATTERN
   if( get_external_type_val() == PATTERN )       return;

    fprintf( the_file, "%s {\n", EV_NS( ev_GetAsciiTypeStr( GetType() )));
    if( is_special_type() )
        fprintf( the_file, "   __Type = %s;\n", get_external_type() );
    if( is_cache_file_given() )
        fprintf( the_file, "   __Cache = %s;\n", get_cache_file() );
    if( is_cache_path_given() )
        fprintf( the_file, "   __CachePath = \"%s\";\n", get_cache_path() );
    if( is_source_path_given() )
        fprintf( the_file, "   __Path = \"%s\";\n", get_source_path() );
    if( total_source_files() > 0 )
    {
        if( only_one_external_file() )
        fprintf( the_file, "   __File = \"%s\";\n", get_source_file( 0 ));
        else
        for( int ii = 0; ii < total_source_files(); ii++ )
            fprintf( the_file, "   __File[%d] = \"%s\";\n", ii+1, get_source_file( ii ));
    }
    if( is_special_info_given() )
        fprintf( the_file, "   __ObjectInfo = \"%s\";\n", get_special_info() );
    fprintf( the_file, "}\n" );

   if( my_saved == NULL ) my_saved = new PointerQueue<void>;
   if( my_saved ) my_saved->push( this );
} // EVO_ExternalRef::Save__vtl */

#endif
boolean
EVO_ExternalRef::ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType)
{
   if (sessionType == EVX_UNISON_SESSION_TYPE) {
       ExternalRefType extType = get_external_type_val();
       if ( (extType == EVO) || (extType == UTSO) ) {
          return true;
       }
       return false;
   } else  // if sessionType is LEGACY
       return true;  // all extType will be valid in legacy sesstiontype
}


//------------------------------------------------------------------------------
boolean EVO_ExternalRef::ParseAndLoad__vtl( void )
{
  return TRUE;
} // EVO_ExternalRef::ParseAndLoad__vtl */

//------------------------------------------------------------------------------
void EVO_ExternalRef::DebugDump__vtl( FILE* the_file, unsigned int the_indent,
                                      const char* ) const
{
   BaseSymbol::DebugDump__vtl(the_file, the_indent + 1);

   const char* indent = Indent( the_indent + 1 );
   fprintf( the_file, "%sType      = %s\n", indent, get_external_type() );
   fprintf( the_file, "%sPath      = %s\n", indent, my_source_path.GetStringSafe() );
   fprintf( the_file, "%sCachePath = %s\n", indent, my_cache_path.GetStringSafe() );
   fprintf( the_file, "%sCacheFile = %s\n", indent, my_cache_file.GetStringSafe() );
   fprintf( the_file, "%sInfo      = %s\n", indent, get_special_info() );
   BaseSymbol* ptr = my_parent.dref();
   fprintf( the_file, "%sParent    = <%s>%s\n", indent,
            ( ptr ? EV_NS( ptr->GetFullName() ) : "" ), where_parent_locate() );
   fprintf( the_file, "%sLoad from = %s\n", indent, EV_NS( GetAioLoadFromFile() ));

   if( get_external_type_val() != EVSO )
   {
      fprintf( the_file, "%sOrigPath  = %s\n", indent, EV_NS( GetAioPathName() ));
      fprintf( the_file, "%sOrigFile  = %s\n", indent, EV_NS( GetAioFileName() ));
      fprintf( the_file, "%sOrigCPath = %s\n", indent, EV_NS( GetAioPathEvc() ));
      fprintf( the_file, "%sOrigCache = %s\n", indent, EV_NS( GetAioCacheFile() ));
   }

   fprintf( the_file, "%sNeed save = %s\n", Indent( the_indent + 1 ),
            ( Status_NeedSave() ? "YES" : "NO" ));
   fprintf( the_file, "%sLoaded    = %s\n", Indent( the_indent + 1 ),
            ( IsLoaded() ? "YES" : "NO" ));
   fprintf( the_file, "%sTotal Source Files = %d\n", Indent( the_indent + 1 ),
            total_source_files() );

   for( int ii = 0; ii < total_source_files(); ii++ )
      if( get_object_file( ii ) )
         get_object_file( ii )->DebugDump( the_file, the_indent + 1 );
   fprintf( the_file, "\n" );
} // EVO_ExternalRef::DebugDump__vtl */

//------------------------------------------------------------------------------
const char* EVO_ExternalRef::access_init_string( PathAccess the_access )
{
   switch( the_access )
   {
      case NO_ACCESS: return "NO";
      case NO_WRITE:  return "RO";
      case PERMIT:    return "RW";
      case LOCKED:    return "LK";
   } // switch
   return "";
} // EVO_ExternalRef::access_init_string */

//------------------------------------------------------------------------------
// RETURNS: positive if the path given is accessible and writable
//          negative if the path given is accessible
//          zero     if the path given is not accessible after attempt to create
// RECEIVE: the_path - the path to be checked
// NOTES:   If the path is not accessible, it will try to create and returns
//          non-zero if successfully created
EVO_ExternalRef::PathAccess EVO_ExternalRef::check_N_make_path( const char* the_path )
{
   if(( the_path == 0 ) || ( the_path[0] == 0 )) return NO_ACCESS;

   const char* resolved = expanding_path( the_path, NULL, 0, 0, 1 );
   if( access( resolved, ( R_OK | W_OK | X_OK )) == -1 )
      if( access( resolved, R_OK ) == -1 )
      {
	 char buffer[2048] = "";
	 sprintf( buffer, "mkdir -p %s", resolved );

     system( buffer ); // run command

      }

   if( access( resolved, ( R_OK | W_OK | X_OK )) == 0 ) return PERMIT;
   if( access( resolved, ( R_OK | X_OK )) == 0 ) return NO_WRITE;
   return NO_ACCESS;
} // EVO_ExternalRef::check_N_make_path */

//------------------------------------------------------------------------------
// PURPOSE: Going into the ExternalRef Queue to do a save of each file, so to
//          avoid limitation on the opening number of files
int EVO_ExternalRef::saved_extref( void )
{
   if( my_saved == NULL ) return 1;
   EVO_ExternalRef* obj = ( EVO_ExternalRef* )my_saved->pop();
   while( obj )
   {
      obj->save_helper( obj->mode_all_files() );
      obj = ( EVO_ExternalRef* )my_saved->pop();
   }

   delete my_saved;    my_saved = NULL;
   return 1;
} // EVO_ExternalRef::saved_extref */

//------------------------------------------------------------------------------
// RETURNS: the_object after adding into the list
// RECEIVE: the_object   - must be a single object, both next & prev must be NULL
//          the_next     - the position where the object to be added before.
//                         If the_next is NULL, append to the end of EV_CURTP.
//                         If the_next is extref, append to the end of ExtRef.
BaseSymbol* EVO_ExternalRef::adding_object( BaseSymbol* the_object,
                                            BaseSymbol* the_next )
{
   TR_DEBUG2 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::adding_object(%X,%X)", the_object, the_next );
   if( the_object == NULL ) return NULL;
   if( part_of_eva_list( the_object->GetType() ) == FALSE ) return NULL;

   if( the_next == NULL )
   {
      EV_CURTP->AppendObjectInEva( the_object );
      return the_object;
   }

   BaseSymbol* prev = the_next->GetPrevEvaObject();
   EVO_ExternalRef* ext = (( the_next->GetType() == EV_EXTERNAL_REF )
                           ? ( EVO_ExternalRef* )the_next
                           : ( EVO_ExternalRef* )the_next->GetExternalRef());
   TR_DEBUG2 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::adding_object() prev %X, ext %X",
	      prev, ext );

   if((( prev == NULL ) && ext ) || ( the_next->GetType() == EV_EXTERNAL_REF ))
   {
      int pos = 0;
      if( ext && ( pos >= 0 ) && ( ext->get_external_type_val() == EVO ))
      {
         if( the_next->GetType() == EV_EXTERNAL_REF )
	   {
   TR_DEBUG2 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::adding_object() append[%d] = %X",  pos, the_object );
            ext->append_object( pos, the_object );
	   }
         else if( prev == NULL )
	   {
   TR_DEBUG2 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::adding_object() prepend[%d] = %X",  pos, the_object );
            ext->prepend_object( pos, the_object );
	   }
         return the_object;
      }
      return NULL;
   }

  TR_DEBUG2 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::adding_object() EVA next %X, prev %X",
   the_next, prev );

   the_object->SetNextEvaObject( the_next );
   the_object->SetPrevEvaObject( prev );
   the_object->SetExternalRef( ext, 0 );

   the_next->SetPrevEvaObject( the_object );
   if( prev )
   {
      prev->SetNextEvaObject( the_object );
      return the_object;
   }

   EV_CURTP->SetFirstObjectInEva( *the_object );
   return the_object;
} // EVO_ExternalRef::adding_object */

//------------------------------------------------------------------------------
// RETURNS: The object given, but reset all the next, prev
BaseSymbol* EVO_ExternalRef::removing_object( BaseSymbol* the_object )
{
   if( the_object == NULL ) return NULL;
   BaseSymbol*      prev = the_object->GetPrevEvaObject();
   BaseSymbol*      next = the_object->GetNextEvaObject();
   EVO_ExternalRef* ext  = ( EVO_ExternalRef* )the_object->GetExternalRef();

   TR_DEBUG9( EXTERNAL_REF, BIT_19, 0, "EVO_ExternalRef::removing_object( "
              "object<%x,%s,%s> -- Prev(%x,%s); Next(%x,%s); ExtRef(%x,%s)",
              the_object, EV_NS( ev_GetTypeStr( the_object->GetType() )),
              the_object->GetFullName(), prev, ( prev ? prev->GetFullName() : "" ),
              next, ( next ? next->GetFullName() : "" ), ext,
              ( ext ? ext->GetFullName()  : "" ));

   the_object->SetNextEvaObject( NULL );
   the_object->SetPrevEvaObject( NULL );
   the_object->SetExternalRef( NULL );

   if( next ) next->SetPrevEvaObject( prev );
   if( prev )
   {
      prev->SetNextEvaObject( next );
      return the_object;
   } // the_object is within the list

   // the_object is the first item in the list
   if( ext == 0 )
   {
      if( next && EV_CURTP->GetFirstObjectInEva() == the_object )
         EV_CURTP->SetFirstObjectInEva( *next );
      return the_object;
   } // if first item in .eva

   int pos = -1;
   for( int ii = 0; ( pos < 0 ) && ( ii < ext->total_source_files()); ii++ )
   {
      BaseSymbol* obj = ext->get_object_list( ii );
      if( obj && ( the_object == obj )) pos = ii; // found
   }

   if( pos < 0 ) return the_object;  // this can't be

   TR_DEBUG4( EXTERNAL_REF, BIT_19, 0, "          -- ExtRef(%x,%s,%s,%d)", ext,
              ext->get_external_type(), ext->get_source_file( pos ), pos );

   ext->set_evo_object( pos, next );
   return the_object;
} // EVO_ExternalRef::removing_object */

//------------------------------------------------------------------------------
bool EVO_ExternalRef::MoveObject(BaseSymbol *obj, BaseSymbol *to)
{
   if (!obj || !to || obj == to)
      return false;

   // check if obj is parent of to
   if (obj->GetType() == EV_EXTERNAL_REF && to->GetType() == EV_EXTERNAL_REF) {
      EVO_ExternalRef *ext = (EVO_ExternalRef *)to->GetExternalRef();
      while (ext) {
         if (ext == obj)
            return false;
         ext = (EVO_ExternalRef *)ext->GetExternalRef();
      }
   }

   // remove obj from the current position
   removing_object(obj);

   // then add it into "to" if "to" is ExternalRef or add it before "to" otherwise
   adding_object(obj, to);

   // update path of application library
   if (obj->GetType() == EV_APPL_LIB)
      ((UTL_ApplicationLibrary *)obj)->updatePath(obj->GetAioPathName(), obj->GetAioFileName());

   // update path of limit table
   if (obj->GetType() == EV_LIMIT_TABLE)
      ((UTL_LimitTable *)obj)->UpdatePath(obj->GetAioPathName(), obj->GetAioFileName());

   return true;
}

//------------------------------------------------------------------------------
bool EVO_ExternalRef::MoveObjectToBegin(BaseSymbol *obj)
{
   if (!obj)
      return false;

   // remove obj from the current position
   removing_object(obj);

   // then set it as the first one in the list
   BaseSymbol *first = EV_CURTP->GetFirstObjectInEva();
   first->SetPrevEvaObject(obj);
   obj->SetNextEvaObject(first);
   EV_CURTP->SetFirstObjectInEva(*obj);

   // update path of external ref
   if (obj->GetType() == EV_EXTERNAL_REF)
      ((EVO_ExternalRef *)obj)->update_internal(0, GetAIODefaultPath(), GetAIODefaultPath());

   // update path of application library
   if (obj->GetType() == EV_APPL_LIB)
      ((UTL_ApplicationLibrary *)obj)->updatePath(GetAIODefaultPath(), GetAIODefaultFile());

   // update path of limit table
   if (obj->GetType() == EV_LIMIT_TABLE)
      ((UTL_LimitTable *)obj)->UpdatePath(GetAIODefaultPath(), GetAIODefaultFile());

   return true;
}

//------------------------------------------------------------------------------
bool EVO_ExternalRef::NeedsAdjust(BaseSymbol *obj, EVO_ExternalRef *target)
{
   // check if any path in appl lib needs to be adjusted when obj moves to target
   // if target is null, it means move to the begin of the test program

   if (!obj || obj->GetType() != EV_APPL_LIB)
      return false;

   EVO_ExternalRef *extref = (EVO_ExternalRef *)obj->GetExternalRef();
   if (extref == target)
      return false;

   UTL_ApplicationLibrary *appl = (UTL_ApplicationLibrary *)obj;
   const char *applPath   = appl->getLoadFromPath();
   const char *targetPath = (target ? target->get_source_path(1) : GetAIODefaultPath());
   if (strcmp(applPath, targetPath) == 0)
      return false;

   return appl->hasRelativePath();
}

//------------------------------------------------------------------------------

BaseSymbol* EVO_ExternalRef::create_list( const char_list* the_list )
{
   if( the_list == NULL ) return NULL;

   int  total = (( char_list* )the_list )->list_length();
   if( total <= 0 ) return NULL;

   BaseSymbol* head = NULL;
   BaseSymbol* prev = NULL;
   for( int ii = 0; ii < total; ii++ )
   {
      const char* name = (( char_list* )the_list )->get_entry( ii );
      if( name && name[0] )
      {
         BaseSymbol* obj = TR_FindSymbol( name );
         if( obj && (( obj->GetType() == EV_TEST_PROG ) ||
                     part_of_eva_list( obj->GetType() )))
         {
            removing_object( obj );
            if( head == NULL ) head = obj;
            if( prev ) prev->SetNextEvaObject( obj );
            obj->SetPrevEvaObject( prev );
            prev = obj;
         } // if obj
      }
   } // for

   return head;
} // EVO_ExternalRef::create_list */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// RETURNS: position of the file inserted
// RECEIVE: the_index - the position where the file to be inserted
//          the_file  - the name of the file to be inserted
int EVO_ExternalRef::insert_source_file( int the_index, const char* the_file )
{
   int total = total_source_files();
   TR_DEBUG4( EXTERNAL_REF, BIT_1, 0, "EVO_ExternalRef::insert_source_file(%d,"
              "%s) - type(%s), totals(%d)", the_index, EV_NS( the_file ),
              get_external_type(), total );
   if(( the_file == 0 ) || ( the_file[0] == 0 )) return -1;

   if( validate_index( the_index ))
   {
      ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( the_index );
      ref->set_filename( the_file );
      ref->reset_object();
      return the_index;
   }

   // Only EVSO, not the .tmk extension is allowed for multiple files
   // This will detect when .tmk is in mix with .cxx -- .tmk is not the first
   // However, if .tmk is the first one, follows by .cxx, that's again is not
   // allowed, so checks the total sources files as well
   int a_tmk = chk_extension( the_file, txt_mk_extension() );
   if(( get_external_type_val() == EVSO ) && ( is_multiple() || ( total <= 0 )))
      my_multiple = (( total > 0 ) ? ( !a_tmk ) : 1 );

   // ExternalRef is a one-to-one correspond with the filename, except EVSO.
   // Initially, my_multiple is TRUE, so one file can be added without error
   // message.
   if( !is_multiple() )
   {
#if defined(PHASE_EV_LIB)
      tr_error_handler( ERR_CONTINUE, EV_OBJLOAD, TR, "EXTREF_TOO_MANY_FILES",
                        0, __FILE__, __LINE__, GetEvaLineNumber(),
                        get_load_from_file(), the_file );
#endif
      return -1;
   }

   // After inserting one item, needs to be FALSE, so cant add anymore, unless
   // it is EVSO, depending whether the first one is tmk or not.
   // Only cxx will be falling into this case after the first item, and hence it
   // is always TRUE.
   my_multiple = (( get_external_type_val() != EVSO ) ? 0 : !a_tmk );

   my_file_list[the_index] = new( BASE_SHARED_SHMINFO )ObjectFileRef( the_file );

   TR_DEBUG5( EXTERNAL_REF, BIT_1, 0, "           Done  insert_source_file(%d,"
              "%s) - type(%s), totals(%d), multiple(%d)", the_index, EV_NS( the_file ),
              get_external_type(), total_source_files(), is_multiple() );
   return the_index;
} // EVO_ExternalRef::insert_source_file */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the cache filename is given
int EVO_ExternalRef::is_cache_file_given( void ) const
{
   const char* file = get_cache_file();
   return( file && file[0] );
} // EVO_ExternalRef::is_cache_file_given */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the cache pathname is given
int EVO_ExternalRef::is_cache_path_given( void ) const
{
   const char* path = get_cache_path();
   return( path && path[0] );
} // EVO_ExternalRef::is_cache_path_given */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the pathname is given
int EVO_ExternalRef::is_source_path_given( void ) const
{
   const char* path = get_source_path();
   return( path && path[0] );
} // EVO_ExternalRef::is_source_path_given */


//------------------------------------------------------------------------------
// RETURNS: non-zero if the special info is given
int EVO_ExternalRef::is_special_info_given( void ) const
{
   const char* info = get_special_info();
   return( info && info[0] );
} // EVO_ExternalRef::is_special_info_given */

//------------------------------------------------------------------------------
void EVO_ExternalRef::prepend_object( int the_index, BaseSymbol* the_object )
{
   ObjectFileRef* obj = get_object_file( the_index );
   TR_DEBUG3 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef:: prepend_object(%d %X ) obj = %X",
	      the_index, the_object, obj );
   if( obj == NULL ) return;

   BaseSymbol* next = obj->get_object();
   TR_DEBUG1 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef:: prepend_object() next = %X",
	     next  );
   the_object->SetNextEvaObject( next );
   if( next ) next->SetPrevEvaObject( the_object );
   obj->set_object( the_object );

   // Update all in the list, may be the_object is a list and not a stand-alone.
   update_internal( the_index, obj->get_object() );
   if( the_object->GetType() == EV_EXTERNAL_REF )
      (( EVO_ExternalRef* )the_object )->update_internal( this,
                                                          get_source_path( 1 ),
                                                          get_cache_path( 1 ));
} // EVO_ExternalRef::prepend_object */

//------------------------------------------------------------------------------
void EVO_ExternalRef::append_object( int the_index, BaseSymbol* the_object )
{
   ObjectFileRef* obj = get_object_file( the_index );
   TR_DEBUG3 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::append_object(%d %X ) obj = %X",
	      the_index, the_object, obj );
   if( obj ) obj->append_object( the_object );

   // Update all in the list, may be the_object is a list and not a stand-alone.
   update_internal( the_index, obj->get_object() );
   if( the_object->GetType() == EV_EXTERNAL_REF )
      (( EVO_ExternalRef* )the_object )->update_internal( this,
                                                          get_source_path( 1 ),
                                                          get_cache_path( 1 ));
} // EVO_ExternalRef::append_object */

//------------------------------------------------------------------------------
void EVO_ExternalRef::DeleteAllObjects()
{
   // recursively delete all objects
   int numFiles = total_source_files() ;
   for (int file = 0; file < numFiles; ++file) {
      for (BaseSymbol *obj = get_object_list(file); obj; ) {
         if (obj->GetType() == EV_EXTERNAL_REF)
            ((EVO_ExternalRef *)obj)->DeleteAllObjects();

         BaseSymbol *next = obj->GetNextEvaObject();
         obj->Destruct();
         obj = next;
      }
   }
}

//------------------------------------------------------------------------------
void EVO_ExternalRef::update_internal( BaseSymbol* the_parent,
                                       const char* the_from,
                                       const char* the_cfrom )
{
   string from  = the_from ;
   string cfrom = the_cfrom ;
   string path  = get_source_path() ;
   resolve_external_path( from.c_str(), cfrom.c_str() );
   if( path == get_source_path() ) // Only if changed
   {
      set_parent_extref( the_parent );
      update_internal( 0, get_object_list( 0 ));
   }
} // EVO_ExternalRef::update_internal */

//------------------------------------------------------------------------------
// RETURNS: the resolved source path
// RECEIVE: the_from - the path
// NOTES:   Resolve the absolute source path against the new path given.
//    EX:   path   /net/abc/not_sure/from/where
//          from   /net/abc/not_sure/is_another_path
//          result ../../is_another_path
//          Even the content of the path is "./where", but because the startup
//          path is chance, need to chande the source path
const char* EVO_ExternalRef::resolve_source_path( const char* the_from ) const
{
   if( total_source_files() <= 0 ) return "";
   //if( !is_source_path_given() ) return "";

   char*       path     = strdup( get_source_path( 1 ));
   const char* resolved = resolving_path( the_from, path );
   if( path ) free( path );
   return resolved;
} // EVO_ExternalRef::resolve_source_path */

//------------------------------------------------------------------------------
// RETURNS: the resolved cache path
// RECEIVE: the_from - the path
// NOTES:   Resolve the absolute cache path against the new path given.
//    EX:   path   /net/abc/not_sure/from/where
//          from   /net/abc/not_sure/is_another_path
//          result ../../is_another_path
//          Even the content of the path is "./where", but because the startup
//          path is chance, need to chande the source path
const char* EVO_ExternalRef::resolve_cache_path( const char* the_from ) const
{
   if( !is_cache_file_given() ) return "";
   if( !is_cache_path_given() ) return "";

   char*       path     = strdup( get_cache_path( 1 ));
   const char* resolved = resolving_path( the_from, path );
   if( path ) free( path );
   return resolved;
} // EVO_ExternalRef::resolve_cache_path */

//------------------------------------------------------------------------------
const char* EVO_ExternalRef::get_load_from_file( void ) const
{
   const char* from = GetAioLoadFromFile();
   if( from && from[0] ) return from;
   return GetAIODefaultFullFilename();
} // EVO_ExternalRef::get_load_from_file */

//------------------------------------------------------------------------------
char* EVO_ExternalRef::original_source_fullname( const char* the_from ) const
{
   const char* path = GetAioPathName();
   if( path == NULL ) path = get_source_path( 1, the_from );

   const char* file = GetAioFileName();
   if( file == NULL ) file = get_source_file( 0 );

   int   len  = strlen( path ) + strlen( file ) + 2;
   char* full = new char[len];
   memset( full, 0, sizeof( char ) * len );
   sprintf( full, "%s/%s", path, file );
   return full;
} // EVO_ExternalRef::original_source_fullname */

//------------------------------------------------------------------------------
char* EVO_ExternalRef::original_cache_fullname( const char* the_from ) const
{
   const char* path = GetAioPathEvc();
   if( path == NULL ) path = get_cache_path( 1, the_from );

   const char* file = GetAioCacheFile();
   if( file == NULL ) file = get_cache_file();

   int   len  = strlen( path ) + strlen( file ) + 2;
   char* full = new char[len];
   memset( full, 0, sizeof( char ) * len );
   sprintf( full, "%s/%s", path, file );
   return full;
} // EVO_ExternalRef::original_cache_fullname */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the index given is within range
// RECEIVE: the_index - the index to be checked
int EVO_ExternalRef::validate_index( int the_index ) const
{
   return(( 0 <= the_index ) && ( the_index < total_source_files() ));
} // EVO_ExternalRef::validate_index */

//------------------------------------------------------------------------------
// RETURNS: non-zero if there is only one source file
int EVO_ExternalRef::only_one_external_file( void ) const
{
   return( total_source_files() <= 1 );
} // EVO_ExternalRef::only_one_external_file */

//------------------------------------------------------------------------------
// RETURNS: non-zero if expanded source path and expanded cache path has
//          problem.  It is being expanded from where the path of parent
//          located.
// NOTES:   Due to Task# 75872 -- Path can be part of file field.
//          Example:  File = "./MyPath/MyFile.evo";
unsigned EVO_ExternalRef::check_or_create_path( void ) const
{
   char* path = strdup( get_source_path( 1, where_parent_locate() ));
   unsigned success = 0;
   switch( check_N_make_path( path ))
   {
      case NO_ACCESS: success = ( unsigned )NO_PATH; break;
      case NO_WRITE:  success = ( unsigned )NO_WRITE_PATH; break;
   }

   for( int ii = 0; ii < total_source_files(); ii++ )
   {
      EV_RefString file( get_source_file( ii ));
      int pos = file.locate( '/', 0, 1 );
      if( pos >= 0 )
      {
	 file.replace( pos, '\x0' );
	 file = path + ( "/" + file );
	 switch( check_N_make_path( file ))
	 {
	    case NO_ACCESS: success = ( unsigned )NO_PATH; break;
	    case NO_WRITE:  success = ( unsigned )NO_WRITE_PATH; break;
	 }
      }
   }

   if( is_cache_path_given() )
   {
      if( path ) free( path );
      path = strdup( get_cache_path( 1, where_parent_locate() ));
      switch( check_N_make_path( path ))
      {
         case NO_ACCESS:
         {
            success = success | ( unsigned )NO_CPATH;
         }
         break;
         case NO_WRITE:
         {
            success = success | ( unsigned )NO_WRITE_CPATH;
         }
         break;
      }
   } // if

   if( path ) free( path );
   return success;
} // EVO_ExternalRef::check_or_create_path */

//------------------------------------------------------------------------------
int EVO_ExternalRef::save_helper( const CopyModeEnum the_mode )
{
   if(( the_mode == RESOLVE ) && !need_saved() ) return 1;

   // Unable to find/create path, then check to see if required to save.  If
   // need save, since path is unable to write, then the process cant write the
   // file, so zero is returned.
   if(( the_mode != AS_IS ) && check_or_create_path() )
      return( save_no_access( the_mode, 1 ) ? 0 : 1 );

   int success = 0;
   switch( get_external_type_val() )
   {
      case PATTERN:
      case EVO:
         success = save_enVision();
      break;

      case UTSO:
      case EVSO:     // considering there is not Save__vtl corresponding
         success = save_non_enVision();
      break;
   } // switch

   return success;
} // EVO_ExternalRef::save_helper */

//------------------------------------------------------------------------------
int EVO_ExternalRef::save_non_enVision( void )
{
   int success = 0;


   if( get_external_type_val() == UTSO )
   {
      if( is_cache_file_given() )
      {
         char binary[1024] = "";
         strcpy( binary, get_cache_fullname( 1, where_parent_locate() ));
         if( strcmp( binary, get_cache_fullname( 1 )) != 0 )
            success = copying_a_file( get_cache_fullname( 1 ), binary );
      }
   }

   if( get_external_type_val() == EVSO )
   {
      EVSOExtRef evso(( is_cache_file_given()
                        ? get_cache_fullname( 1, where_parent_locate() )
                        : 0 ),
                      this );

      char* spath = strdup( get_source_path( 1 ));
      char* cpath = strdup( is_cache_path_given() ? get_cache_path( 1 ) : spath );

      for( int ii = 0; ii < total_source_files(); ii++ )
      {
         const char* source = get_source_fullname( ii, 1,
                                                   where_parent_locate() );
         if( get_source_copymode( ii ) == COPY )
            evso.add_source( source, spath, cpath );
      }

      success = evso.saving_evso_file( spath, cpath );
      if( spath ) free( spath );       spath = NULL;
      if( cpath ) free( cpath );       cpath = NULL;
   }

   if( success ) PutAioLoadFromFile( where_parent_locate( 1 ));
   return success;
} // EVO_ExternalRef::save_non_enVision */

//------------------------------------------------------------------------------
int EVO_ExternalRef::save_enVision( void )
{
   int success = 0;
   char* from = strdup( dir_part( get_load_from_file() ));
   PutAioLoadFromFile( where_parent_locate( 1 ));
   for( int ii = 0; ii < total_source_files(); ii++ )
   {
      char* file = strdup( get_source_fullname( ii, 1 ));
      char* orig_ascii = original_source_fullname( from );
      char* orig_cache = original_cache_fullname( from );
      int   save = need_saved( ii );

      TR_DEBUG3( EXTERNAL_REF, BIT_10, 0, "EVO_ExternalRef::save_enVision -- "
                 "NeedSave(%d): %s to %s", save, from, file );
      if( save || strcmp( file, orig_ascii ))
      {
         char* cache_to = strdup( get_cache_fullname( 1 ));
         success = ( Saving_enVisionObject( file, from, save,
                                            get_object_list( ii ),
                                            ( get_external_type_val() == PATTERN ),
                                            get_version( ii ), cache_to,
                                            orig_ascii, orig_cache,
                                            get_special_info(), ii, this )
                     && success );
         if( cache_to ) free( cache_to );
      } // if need save somehow

      if( file ) free( file );
      if( orig_ascii ) delete[] orig_ascii;
      if( orig_cache ) delete[] orig_cache;
   } // for
   if( from ) free( from );

   if( success )
   {
      PutAioPathName( get_source_path( 1 ));
      PutAioFileName( get_source_file( 0 ));
      if( is_cache_path_given() ) PutAioPathEvc( get_cache_path( 1 ));
      PutAioCacheFile( get_cache_file() );
   }

   return success;
} // EVO_ExternalRef::save_enVision */

//------------------------------------------------------------------------------
EVO_ExternalRef::CopyModeEnum EVO_ExternalRef::mode_all_files( void )
{
   int total = total_source_files();
   VIntArray resolve(BASE_SHMINFO, -1, total );
   VIntArray copy(BASE_SHMINFO, -1, total );
   VIntArray as_is(BASE_SHMINFO, -1, total );
   for( int ii = 0; ii < total; ii++ )
   {
      const ObjectFileRef* ref  = get_object_file( ii );
      CopyModeEnum         mode = ( ref ? ref->get_copymode() : UNKNOWN );
      switch( mode )
      {
         case RESOLVE:
         {
            resolve[ resolve.FindEmpty() ] = ii;
            break;
         }

         case COPY:
         {
            copy[ copy.FindEmpty() ] = ii;
            break;
         }

         case AS_IS:
         {
            as_is[ as_is.FindEmpty() ] = ii;
            break;
         }
      } // switch
   } // for

   if(( resolve.LargestDefined() + 1 ) == total ) return RESOLVE;
   BaseSymbol* obj = ( BaseSymbol* )create_ExtRef_4_resolve( resolve );
   if( obj ) SetNextEvaObject( obj );

   if(( copy.LargestDefined() + 1 )    == total_source_files() ) return COPY;
   if(( as_is.LargestDefined() + 1 )   == total_source_files() ) return AS_IS;
   return UNKNOWN;
} // EVO_ExternalRef::mode_all_files */

//------------------------------------------------------------------------------
int EVO_ExternalRef::is_same_access( unsigned the_first, unsigned the_second ) const
{
   return(( the_first & the_second ) == the_second );
} // EVO_ExternalRef::is_same_access */

//------------------------------------------------------------------------------
EVO_ExternalRef::CopyModeEnum EVO_ExternalRef::check_modes_helper( CopyModeEnum the_change_dir )
{
   CopyModeEnum mode  = mode_all_files();
   CopyModeEnum pmode = mode;
   CopyModeEnum cmode = mode;

   // So parent path is different from Original and Current, check if it is
   // resolved into the same
   if(( the_change_dir != AS_IS ) && ( mode != RESOLVE ) && is_source_path_given() )
   {
      char* curr = strdup( get_source_path( 1, where_parent_locate() ));
      char* orig = strdup( get_source_path( 1 ));
      const char* resolved = resolving_path( curr, orig );
      if(( resolved == 0 ) || ( resolved[0] == 0 )) pmode = AS_IS;
      if( curr ) free( curr );
      if( orig ) free( orig );
   }

   if(( the_change_dir != AS_IS ) && ( mode != RESOLVE ) && is_cache_path_given() )
   {
      char* curr = strdup( get_cache_path( 1, where_parent_locate() ));
      char* orig = strdup( get_cache_path( 1 ));
      const char* resolved = resolving_path( curr, orig );
      if(( resolved == 0 ) || ( resolved[0] == 0 )) cmode = AS_IS;
      if( curr ) free( curr );
      if( orig ) free( orig );
   }

   if( the_change_dir == AS_IS ) return mode;

   // So parent path is different from Original and Current
   switch( get_external_type_val() )
   {
      case EVO:
      {
         if( pmode == AS_IS )
         {
            set_copymode( RESOLVE );
            mode = RESOLVE;
         }
      }
      break;

      case UTSO:
      case PATTERN:
      case EVSO:
      {
         if(( pmode == AS_IS ) && ( cmode == AS_IS ))
         {
            set_copymode( RESOLVE );
            mode = RESOLVE;
         }
      }
      break;
   } // switch

   return mode;
} // EVO_ExternalRef::check_modes_helper */

//------------------------------------------------------------------------------
EVO_ExternalRef::CopyModeEnum EVO_ExternalRef::check_modes( void )
{
   // Original path and Current path is the same or not
   const char* from     = dir_part( get_load_from_file() );
   const char* parent   = where_parent_locate();
   const char* resolved = resolving_path( parent, from );

   CopyModeEnum chg_dir = COPY;
   if(( resolved == 0 ) || ( resolved[0] == 0 )) chg_dir = AS_IS;

   CopyModeEnum mode = check_modes_helper( chg_dir );

   // Save into a different directory, however, the user doesn't request to do
   // either a copy nor resolve the path, so prompt a warning.
   static int report_already = 0;
   if( !report_already && ((( chg_dir != AS_IS ) &&
                            (( mode == AS_IS ) || ( mode == UNKNOWN )))))
   {
      tr_error_handler( ERR_CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                        __FILE__, __LINE__, "Saving without resolving path "
                        "or copy into appropriate directory" );
      report_already = 1;
   }

   // Not permission to write into that directory and request a copy
   if( mode == COPY )
   {
      mode = ask_to_change_modes( from );
      if( mode != COPY ) set_copymode( mode );
   }

   // Modify the path and cache path to reflect the new resolved path
   if( mode == RESOLVE )
   {
      char* path = strdup( where_parent_locate() );
      char* cpath = strdup( get_cache_path( 1, where_parent_locate() ));
      resolve_external_path( path, cpath );
      if( path )  free( path );
      if( cpath ) free( cpath );
   }
   return mode;
} // EVO_ExternalRef::check_modes */

//------------------------------------------------------------------------------
EVO_ExternalRef* EVO_ExternalRef::create_ExtRef_4_resolve( const VIntArray& the_indices )
{
   if( the_indices.LargestDefined() < 0 ) return NULL;

   EVO_ExternalRef* ext = new( BASE_SHMINFO )EVO_ExternalRef( FALSE );
   if( ext == NULL ) return NULL;

   ext->set_external_type( get_external_type_val() );
   ext->set_name_string( get_name_string() );
   ext->set_special_info( get_special_info() );
   ext->set_cache_file( get_cache_file() );
   ext->set_cache_path( get_cache_path() );
   ext->set_source_path( get_source_path() );
   ext->PutAioLoadFromFile( GetAioLoadFromFile() );
   ext->SetNextEvaObject( GetNextEvaObject() );
   ext->my_parent = my_parent;
   ext->SetNeedsSave();

   for( int jj = 0; jj <= the_indices.LargestDefined(); jj++ )
   {
      ObjectFileRef* ref = ( ObjectFileRef* )get_object_file( the_indices[jj] );
      ext->my_file_list[jj] = ref;
      my_file_list.Zap( the_indices[jj] );
   }
   my_file_list.Compress();
   SetNeedsSave();

   return ext;
} // EVO_ExternalRef::create_ExtRef_4_resolve */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void EVO_ExternalRef::ObjectFileRef::set_filename( const char* the_file )
{
   if( the_file && the_file[0] )
      my_source_file.strcpy( strip_spaces( the_file ), BASE_SHARED_SHMINFO );
} // EVO_ExternalRef::ObjectFileRef::set_filename */

//------------------------------------------------------------------------------
void EVO_ExternalRef::ObjectFileRef::set_version( const char* the_version )
{
   if( the_version && the_version[0] )
      my_version.strcpy( the_version, BASE_SHARED_SHMINFO );
} // EVO_ExternalRef::ObjectFileRef::set_version */

//------------------------------------------------------------------------------
EVO_ExternalRef::ObjectFileRef* EVO_ExternalRef::get_object_file( int the_index )
{
   return( validate_index( the_index ) ? my_file_list[the_index].dref() : NULL );
} // EVO_ExternalRef::get_object_file */

//------------------------------------------------------------------------------
const EVO_ExternalRef::ObjectFileRef* EVO_ExternalRef::get_object_file( int the_index ) const
{
   return( validate_index( the_index ) ? my_file_list[the_index].dref() : NULL );
} // EVO_ExternalRef::get_object_file */

//------------------------------------------------------------------------------
void EVO_ExternalRef::set_evo_object( int the_index, BaseSymbol* the_ptr )
{
   ObjectFileRef* obj = get_object_file( the_index );
   if( obj ) obj->set_object( the_ptr );
} // EVO_ExternalRef::set_evo_object */

//------------------------------------------------------------------------------
BaseSymbol* EVO_ExternalRef::get_object_list( int the_index )
{
   ObjectFileRef* obj = get_object_file( the_index );
   if( obj ) return obj->get_object();
   return NULL;
} // EVO_ExternalRef::get_object_list */

//------------------------------------------------------------------------------
const BaseSymbol* EVO_ExternalRef::get_object_list( int the_index ) const
{
   const ObjectFileRef* obj = get_object_file( the_index );
   if( obj ) return obj->get_object();
   return NULL;
} // EVO_ExternalRef::get_object_list */

//------------------------------------------------------------------------------
int EVO_ExternalRef::rearrange_object( const char_list* the_list )
{
   TR_DEBUG1 (EV_OBJLOAD, BIT_17, 0, "EVO_ExternalRef::rearrange_object(%X)", the_list );
   if( get_external_type_val() != EVO ) return 0;

   // When creating the object list, each item in the list is removed, so can
   // just append it
   BaseSymbol* head = create_list( the_list );
   if( head == NULL ) return 0;
   append_object( 0, head );
   return 1;
} // EVO_ExternalRef::rearrange_object */

//------------------------------------------------------------------------------
int EVO_ExternalRef::total_object_list( int the_index ) const
{
   const ObjectFileRef* obj = get_object_file( the_index );
   return ( obj ? obj->total_objects() : 0 );
} // EVO_ExternalRef::total_object_list */

//------------------------------------------------------------------------------
EVO_ExternalRef::ObjectFileRef::ObjectFileRef( const char* the_file )
   : my_source_file(),
     my_copy_mode( COPY ),
     my_head_object(),
     my_access( PERMIT )
{
   if( the_file && the_file[0] ) set_filename( the_file );
} // EVO_ExternalRef::ObjectFileRef::ObjectFileRef */

//------------------------------------------------------------------------------
EVO_ExternalRef::ObjectFileRef::~ObjectFileRef()
{
   my_version.free();
   my_source_file.free();
}

//------------------------------------------------------------------------------
void EVO_ExternalRef::ObjectFileRef::reset_object( void )
{
   BaseSymbol* ptr = my_head_object.dref();
   while( ptr )
   {
      BaseSymbol* nullout = ptr;
      ptr = ptr->GetNextEvaObject();
      nullout->SetNextEvaObject( NULL );
   } // while
} // EVO_ExternalRef::ObjectFileRef::reset_object */
//------------------------------------------------------------------------------
void EVO_ExternalRef::ObjectFileRef::set_copymode( CopyModeEnum the_enum )
{
   my_copy_mode = the_enum;
} // EVO_ExternalRef::ObjectFileRef::set_copymode */

//------------------------------------------------------------------------------
EVO_ExternalRef::CopyModeEnum EVO_ExternalRef::ObjectFileRef::get_copymode( void ) const
{
   return my_copy_mode;
} // EVO_ExternalRef::ObjectFileRef::get_copymode */

//------------------------------------------------------------------------------
void EVO_ExternalRef::ObjectFileRef::set_permission( PathAccess the_enum )
{
   my_access = the_enum;
   for( BaseSymbol* node = get_object(); node; node = node->GetNextEvaObject() )
      switch( the_enum )
      {
         case NO_WRITE:  node->SetReadOnly();      break;
         case LOCKED:    node->SetLockFile();      break;
         case NO_ACCESS:
         case PERMIT:    node->ResetPermission();  break;
      } // switch
} // EVO_ExternalRef::ObjectFileRef::set_permission */

//------------------------------------------------------------------------------
EVO_ExternalRef::PathAccess EVO_ExternalRef::ObjectFileRef::access_permission( void ) const
{
   return my_access;
} // EVO_ExternalRef::ObjectFileRef::access_permission */

//------------------------------------------------------------------------------
void EVO_ExternalRef::ObjectFileRef::set_object( BaseSymbol* the_ptr )
{
   if( the_ptr )
      my_head_object = *the_ptr;
   else
      my_head_object.SetNull();
} // EVO_ExternalRef::ObjectFileRef::set_object */

//------------------------------------------------------------------------------
void EVO_ExternalRef::ObjectFileRef::append_object( BaseSymbol* the_ptr )
{
   BaseSymbol* obj = get_object();
   BaseSymbol* prev = obj;
    TR_DEBUG2 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::ObjectFileRef::append_object(%X) %X ",
	     the_ptr, obj );
   if( obj == NULL )
   {
      set_object( the_ptr );
      return;
   }

   for( ; obj; obj = obj->GetNextEvaObject() ) prev = obj;
   TR_DEBUG1 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::ObjectFileRef::append_object() prev %X ",
 	      prev );
   if( prev ) prev->SetNextEvaObject( the_ptr );
   if( the_ptr ) the_ptr->SetPrevEvaObject( prev );
} // EVO_ExternalRef::ObjectFileRef::append_object */

//------------------------------------------------------------------------------
BaseSymbol* EVO_ExternalRef::ObjectFileRef::get_object( void )
{
   return my_head_object.dref();
} // EVO_ExternalRef::ObjectFileRef::get_object */

//------------------------------------------------------------------------------
const BaseSymbol* EVO_ExternalRef::ObjectFileRef::get_object( void ) const
{
   return my_head_object.dref();
} // EVO_ExternalRef::ObjectFileRef::get_object */

//------------------------------------------------------------------------------
int EVO_ExternalRef::ObjectFileRef::total_objects( void ) const
{
   int total = 0;
   for( BaseSymbol* obj = ( BaseSymbol* )get_object(); obj; obj = obj->GetNextEvaObject() )
      total++;
   return total;
} // EVO_ExternalRef::ObjectFileRef::total_objects */

//------------------------------------------------------------------------------
void EVO_ExternalRef::ObjectFileRef::DebugDump( FILE*        the_file,
                                                unsigned int the_indent ) const
{

   fprintf( the_file, "%s  [%4s,%2s,%2d] %-20s", Indent( the_indent ),
            copymode_string( get_copymode() ),
            access_init_string( access_permission() ), total_objects(),
            get_filename());

   BaseSymbol* node = ( BaseSymbol* )get_object();
   if( node )
   {
      fprintf( the_file, ": " );
      int item = 1;
      for( ; node; node = node->GetNextEvaObject(), item++ )
      {
         const char* name = node->GetFullName();
         if( node->GetType() == EV_TEST_PROG ) name = EV_CURTP->GetProgName();
         fprintf( the_file, "%s%s", EV_NS( name ),
                  ( node->GetNextEvaObject() ? ", " : "" ));
      }
   } // if
   fprintf( the_file, "\n" );
} // EVO_ExternalRef::ObjectFileRef::DebugDump */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
const char* EVO_ExternalRef::type_string( void ) const
{
   return type_string( get_external_type_val() );
} // EVO_ExternalRef::type_string */

//------------------------------------------------------------------------------
const char* EVO_ExternalRef::type_string( ExternalRefType the_type )
{
   switch( the_type )
   {
      case EVSO:    return "__DynamicLink";
      case PATTERN: return "__Pattern";
      case UTSO:    return "__UnitTestLibrary";
   }
   return "";
} // EVO_ExternalRef::type_string */

//------------------------------------------------------------------------------
EVO_ExternalRef::ExternalRefType EVO_ExternalRef::get_type( const char* the_type ) const
{
   if(( the_type == NULL ) || ( the_type[0] == 0 )) return EVO;
   if( strcmp( the_type, type_string( EVSO )) == 0 ) return EVSO;
   if( strcmp( the_type, type_string( PATTERN )) == 0 ) return PATTERN;
   if( strcmp( the_type, type_string( UTSO )) == 0 ) return UTSO;
   return EVO;
} // EVO_ExternalRef::get_type */

//------------------------------------------------------------------------------
int EVO_ExternalRef::is_special_type( void ) const
{
   return( get_external_type_val() != EVO );
} // EVO_ExternalRef::is_special_type */

//------------------------------------------------------------------------------
const char* EVO_ExternalRef::where_parent_locate( int the_filename ) const
{
   static char locate[2048] = "";
   EVO_ExternalRef* ptr = ( EVO_ExternalRef* )my_parent.dref();
   if( ptr )
   {
      if (locate[0]) memset( locate, 0, sizeof( char[2048] ));
      strcpy( locate , ( the_filename
                         ? ptr->get_source_fullname( 0, 1 )
                         : ptr->get_source_path( 1 )));
      return locate;
   }

   if( the_filename == 0 ) return GetAIODefaultPath();
   return GetAIODefaultFullFilename();
} // EVO_ExternalRef::where_parent_locate */

//------------------------------------------------------------------------------
int EVO_ExternalRef::need_saved( void ) const
{
   switch( get_external_type_val() )
   {
      case EVSO:    return 0;     // no need to save, always
      case UTSO:    return 0;
      case PATTERN:
      {
         for( int ii = 0; ii < total_source_files(); ii++ )
            if( need_saved( ii )) return 1;
      }
      break;

      case EVO:
      {
         for( int ii = 0; ii < total_source_files(); ii++ )
            if( need_saved( ii )) return 1;
      }
      break;
   } // switch

   return 0;
} // EVO_ExternalRef::need_saved */

//------------------------------------------------------------------------------
int EVO_ExternalRef::need_saved( int the_index ) const
{
   if( !validate_index( the_index )) return 0;

   switch( get_external_type_val() )
   {
      case EVSO:    return 0;     // no need to save, always
      case UTSO:    return 0;
      case PATTERN:
      {
         for( BaseSymbol* obj = ( BaseSymbol* )get_object_list( the_index ); obj;
              obj = obj->GetNextEvaObject() )
            if( PatternExtRef::pattern_dirty( obj )) return 1;
      }
      break;

      case EVO:
      {
         // to create an empty file for external ref with no object but filename
         // it's to prevent errors when the external ref is loaded
         if (!get_object_list(the_index)) return 1;

         for( BaseSymbol* obj = ( BaseSymbol* )get_object_list( the_index ); obj;
              obj = obj->GetNextEvaObject() )
         {
            if( obj->Status_NeedSave() ) return 1;
            if( obj->GetType() == EV_EXTERNAL_REF ) return 1;
         }
      }
      break;
   } // switch

   return 0;
} // EVO_ExternalRef::need_saved */

//------------------------------------------------------------------------------
const char* EVO_ExternalRef::copymode_string( CopyModeEnum the_enum )
{
   switch( the_enum )
   {
      case RESOLVE: return "Rslv";
      case COPY:    return "Copy";
      case AS_IS:   return "Asis";
   } // switch

   return "";
} // EVO_ExternalRef::copymode_string */

//------------------------------------------------------------------------------
HP_ObjectList* EVO_ExternalRef::ParseAndLoad( void )
{
    // PAR - TODO, this function no longer does what it says.
   Status_DoneSave();   // Hey, I'm done loading, so go to each file and load

   if( get_external_type_val() != EVSO )
   {
      PutAioPathName( get_source_path( 1 ));
      PutAioFileName( get_source_file( 0 ));
      if( is_cache_path_given() ) PutAioPathEvc( get_cache_path( 1 ));
      PutAioCacheFile( get_cache_file() );
   }

   return Parse();
} // EVO_ExternalRef::ParseAndLoad */

//------------------------------------------------------------------------------
void EVO_ExternalRef::check_N_set_permission( int         the_index,
                                              const char* the_filename )
{
   if( !validate_index( the_index )) return;
   if( the_filename == NULL ) the_filename = get_source_fullname( the_index, 1 );

   ResetPermission();
   if( access( the_filename, F_OK ) == -1 )       // No such file
   {
      set_permission( the_index, NO_ACCESS );
      return;
   }

   struct stat buf;
   if( stat( the_filename, &buf ) == -1 ) return;

   if( buf.st_uid == my_uid )
   {
      if(( buf.st_mode & S_IWUSR ) == S_IWUSR ) // Has write permission
         set_permission( the_index, PERMIT );
      else
      {
         SetReadOnly();
         set_permission( the_index, NO_WRITE );
      }
      return;
   }

   if( buf.st_gid == my_gid )
   {
      if(( buf.st_mode & S_IWGRP ) == S_IWGRP ) // Has write permission
      {
         set_permission( the_index, PERMIT );
         return;
      }
   }
   set_permission( the_index, LOCKED );
   SetLockFile();
} // EVO_ExternalRef::check_N_set_permission */

//------------------------------------------------------------------------------
HP_ObjectList* EVO_ExternalRef::Parse( void )
{
   TR_DEBUG5( EXTERNAL_REF, BIT_3, 0,
              "EVO_ExternalRef::Parse() Type<%s>, Total<%d>, Info<%s>, "
              "Path<%s>, CPath<%s>", get_external_type(), total_source_files(),
              get_special_info(), get_source_path(), get_cache_path() );

   HP_ObjectList* total = NULL;
   switch( get_external_type_val() )
   {
      case UTSO:
      {
         if( is_cache_file_given() )
            EV_CURTP->addUtso( get_cache_fullname( 1 ));
      }
      break;
      default: break;
   } // switch

   TR_DEBUG1( EXTERNAL_REF, BIT_3, 0, "           Done  Parse() = 0X%X", total );
   return total;
} // EVO_ExternalRef::Parse */

//------------------------------------------------------------------------------
void EVO_ExternalRef::deleteDuplicate()
{
   // check only if overlay of EVO
   if (!ObjectProcess::instance()->get_obj_load() ||
       get_external_type_val() != EVO_ExternalRef::EVO ||
       !GetAioFileName() ||
       !GetAioPathName() ||
       !GetAioLoadFromFile())
     return;

   int num = TR_GetNumOfNames(EV_EXTERNAL_REF, 0, 0, TRUE);
   if (num <= 0) num = 100;

   BaseSymbol** objects = new BaseSymbol*[num];
   int total = EV_GetObjectPtrList(objects, num, EV_EXTERNAL_REF, 0, TRUE);
   if (total == 0)
   {
     delete[] objects;
     return;
   }
   // remove duplicate extref
   // when the same file which has an anonymous extref is overlaid
   // a new extref object is created and replaces the original one
   // i.e. the original one is not part of the tp object list any more
   // this is to delete the original one

   const char *filename = GetAioFileName();
   const char *pathname = GetAioPathName();
   const char *loadfile = GetAioLoadFromFile();

   for (int idx = 0; idx < total ; ++idx) {
      EVO_ExternalRef *extref = (EVO_ExternalRef *)objects[idx];
      if (!extref || extref == this)
         continue;

      if (extref->GetAioFileName()     &&
          extref->GetAioPathName()     &&
          extref->GetAioLoadFromFile() &&
          strcmp(extref->GetAioFileName(),     filename) == 0 &&
          strcmp(extref->GetAioPathName(),     pathname) == 0 &&
          strcmp(extref->GetAioLoadFromFile(), loadfile) == 0) {
         extref->Destruct();
         break;
      }
   }

   delete[] objects;
}

//------------------------------------------------------------------------------
EVO_ExternalRef* EVO_ExternalRef::search_extref( const char* the_filename, int& the_index )
{
   int num  = TR_GetNumOfNames( EV_EXTERNAL_REF, NULL, NULL, TRUE );
   if( num <= 0 ) num = 100;

   BaseSymbol** objects = new BaseSymbol*[ num ];
   memset( objects, 0, sizeof( BaseSymbol* ) * num );
   int total = EV_GetObjectPtrList( objects, num, EV_EXTERNAL_REF, NULL, TRUE );

   EVO_ExternalRef* extref = NULL;
   for( int ii = 0; !extref && ( ii < total ); ii++ )
      if( objects[ii] )
      {
         EVO_ExternalRef* er = ( EVO_ExternalRef* )objects[ii];
         the_index = er->find_source_file( the_filename, 1 );
         if( the_index >= 0 )
            extref = er;
      } // if


   if( objects ) delete[] objects;
   if( extref == NULL ) the_index = -1;

   return extref;
} // EVO_ExternalRef::search_extref */

//------------------------------------------------------------------------------
EVO_ExternalRef* EVO_ExternalRef::SearchExtref(const char* fullname)
{
  int index;
  return search_extref(fullname, index);
}

//------------------------------------------------------------------------------
// This function is called during overlay to create an external ref around the
// objects within the file.  However, if the object is of type pattern, then
// the user is overlaying wrongly.
BaseSymbol* CreateExternalRef( HP_ObjectList* the_list, const char* the_filename )
{
   if(( the_list == NULL ) || ( the_list->GetHead() == NULL )) return NULL;
   BaseSymbol* head = (( HPObj4Shm* )( the_list->GetHead() ))->GetObjectPointer();
   for( BaseSymbol* node = head; node; node = node->GetNextEvaObject() )
   {
      ev_type atype = node->GetType();
      if( atype == EV_NULL_SYMBOL ) atype = (( EVO_NullSymbol* )node )->GetOldType();

      if( atype == EV_TI_PATTERN )
      {
	 tr_error_handler( EVERROR, EV_OBJLOAD, TR, "LOAD_PATTERN_MISS_EXTREF", 0,
			   __FILE__, __LINE__, EV_NS( node->GetFullName() ));
	 node->SetLoaded();
	 node->ResetOverlay();
	 if( node->GetType() == EV_TI_PATTERN ) node->SetParsedWithErrors();
      } // if Pattern
   } // for

   int              index = -1;
   EVO_ExternalRef* ext   = EVO_ExternalRef::search_extref( the_filename, index );

   if( ext == NULL )
   {
      ext = new( BASE_SHMINFO )EVO_ExternalRef();
      if( ext == NULL ) return NULL;
      ext->set_external_type( EVO_ExternalRef::EVO );
      ext->set_source_path( resolving_path( GetAIODefaultPath(),
                                            dir_part( the_filename )));
      ext->PutAioLoadFromFile( GetAIODefaultFullFilename() );
      index = ext->add_source_file( file_part( the_filename ));
      EV_CURTP->AppendObjectInEva( ext );
   }

   ext->set_object_list( index, head, the_list->GetFirstLine().c_str(), 1 );
   return ext;
} // CreateExternalRef */

//------------------------------------------------------------------------------
static BaseSymbol** GetObjectList( int the_total,    const char** the_list,
                                   int& the_objects, int          the_save = 0 )
{
   if( the_list == NULL ) return 0;

   BaseSymbol** obj = new BaseSymbol*[ the_total ];
   memset( obj, 0, sizeof( BaseSymbol* ) * the_total );
   int ii = 0;
   // search all the symbol first
   for( ii = 0; ii < the_total; ii++ )
      if( the_list[ii] && the_list[ii][0] )
      {
         obj[ii] = TR_FindSymbol( the_list[ii] );
	 if( the_save && obj[ii] ) obj[ii]->SetNeedsSave();
      }

   // remove any symbols that are from the same files because when overlaying
   // that files those symbol will get overlay.
   the_objects = 0;
   for( ii = 0; ii < the_total; ii++ )
   {
      if( obj[ii] && obj[ii]->GetNextEvaObject() )
         for( BaseSymbol* node = obj[ii]->GetNextEvaObject(); node; node = node->GetNextEvaObject() )
            for( int kk = ii + 1; kk < the_total; kk++ )
               if( obj[kk] && ( node == obj[kk] )) obj[kk] = NULL;
      if( obj[ii] && obj[ii]->GetExternalRef() )
         the_objects += (( EVO_ExternalRef* )obj[ii]->GetExternalRef() )->objects_in_total();
   }

   return obj;
} // GetObjectList */

//------------------------------------------------------------------------------
int EVO_ExternalRef::LoadGivenObjects( int the_total, const char** the_list,
                                       int the_autocompile, int auto_bins)
{
   int objects = 0;
   BaseSymbol** obj = GetObjectList( the_total, the_list, objects );
   ObjectProcess::instance( ObjectProcess::LOAD, NULL, 0, objects );
   for( int ii = 0; ii < the_total; ii++ )
      if( obj[ii] && obj[ii]->GetExternalRef() )
      {
         EVO_ExternalRef* extref = ( EVO_ExternalRef* )obj[ii]->GetExternalRef();
         int pos = extref->find_source_file( obj[ii]->GetAioFileName() );
         if( pos >= 0 )
         {
            char* file = strdup( extref->get_source_fullname( pos, 1 ) );
            ObjectProcess* op = ObjectProcess::instance( file, 1 );
            if( op ) op->load_file( the_autocompile, auto_bins );
            if( file ) free( file );
            obj[ii] = NULL;
         }
      } // for

   ObjectProcess::done();
   if( obj ) delete[] obj;
   return 1;
} // EVO_ExternalRef::LoadGivenObjects */

//------------------------------------------------------------------------------
const char* EVO_ExternalRef::get_file_in_path_list( const char* the_from ) const
{
   if( total_source_files() <= 1 )
   {
      static char buf[2048] = "";
      sprintf( buf, "File: %s in %s", get_source_file( 0 ),
               get_source_path( 1, the_from ));
      return buf;
   }

   VNamePool pool;
   char buf[2048] = "";
   sprintf( buf, "For the following files in %s", get_source_path( 1, the_from ));
   pool.AddName( buf );
   for( int ii = 0; ii < total_source_files(); ii++ )
      pool.AddName( get_source_file( ii ));
   return pool.GetOneBigString();
} // EVO_ExternalRef::get_file_in_path_list */

//------------------------------------------------------------------------------
EVO_ExternalRef* EVO_ExternalRef::SetupExternalRef( const char*      the_filename,
                                                    const VNamePool& the_list )
{
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return NULL;
   if( the_list.NumNames() <= 0 ) return NULL;

   int  total = the_list.NumNames();

   BaseSymbol* head = NULL;
   BaseSymbol* prev = NULL;
   for( int ii = 0; ii < total; ii++ )
      if( the_list[ii] && the_list[ii][0] )
      {
         BaseSymbol* obj = TR_FindSymbol( the_list[ii] );
         if( obj && part_of_eva_list( obj->GetType() ))
         {
            removing_object( obj );  // take out from the list
            if( head == NULL ) head = obj;
            if( prev ) prev->SetNextEvaObject( obj );
            obj->SetPrevEvaObject( prev );
            prev = obj;
         } // if obj
      }

   int              index = -1;
   EVO_ExternalRef* ext   = EVO_ExternalRef::search_extref( the_filename, index );

   if( ext == NULL )
   {
      ext = new( BASE_SHMINFO )EVO_ExternalRef();
      ext->set_external_type( EVO_ExternalRef::EVO );
      ext->PutAioLoadFromFile( GetAIODefaultFullFilename() );
      index = ext->add_source_file( file_part( the_filename ));
   }

   char* path = strdup( ext->where_parent_locate() );
   ext->set_source_path( resolving_path( path, dir_part( the_filename )));
   if( path ) free( path );

   ext->rename_source_file( index, file_part( the_filename ));
   ext->set_object_list( index, head );
//   if( obj ) delete[] obj;
   return ext;
} // EVO_ExternalRef::SetupExternalRef */

//------------------------------------------------------------------------------
EVO_ExternalRef* EVO_ExternalRef::SetupExternalRef( const char_list* the_list,
                                                    const char*      the_filename,
                                                    const char*      the_pathname,
                                                    EVO_ExternalRef* the_parent )
{
   TR_DEBUG4 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::SetupExternalRef(%X,%X,%X,%X) ",
              the_list, the_filename, the_pathname, the_parent );

   int  total = ( the_list ? (( char_list* )the_list )->list_length() : 0 );
   TR_DEBUG1 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::SetupExternalRef() total = %d ", total );

   EVO_ExternalRef* ext = new( BASE_SHMINFO )EVO_ExternalRef();
   ext->set_external_type( EVO_ExternalRef::EVO );

   const char* path = GetAIODefaultFullFilename();
   if( the_parent ) path = the_parent->get_source_fullname( 0, 1 );
   TR_DEBUG1 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::SetupExternalRef() path = %s",
	      path ? path : " NULL" );

   ext->PutAioLoadFromFile( path );
   ext->set_parent_extref( the_parent );
   ext->set_source_path( resolving_path( ext->GetAioLoadFromFile(),
                                         the_pathname, 1 ));

   int index = ext->add_source_file( the_filename );
   TR_DEBUG1 (EV_OBJLOAD, BIT_16, 0, "EVO_ExternalRef::SetupExternalRef() index = %d ", index );
   if( ext->rearrange_object( the_list ) == 0 )
   {
//       delete ext;
//       ext = NULL;
   };
   return ext;
} // EVO_ExternalRef::SetupExternalRef */

//------------------------------------------------------------------------------
EVO_ExternalRef *EVO_ExternalRef::Create(const char      *filename,
                                         const char      *pathname,
                                         EVO_ExternalRef *parent,
                                         bool             loadFile,
                                         bool             autoCompile)
{
   if (!filename)
      return 0;

   // build the full file name
   const char *srcPath = (parent ? parent->get_source_path(1) : GetAIODefaultPath());
   const char *path    = expanding_path(pathname, srcPath);
   char fullname[2048];
   sprintf(fullname, "%s%s%s", path, (path[strlen(path) - 1] == '/' ? "" : "/"), filename);

   // if the ext ref already exists
   if (SearchExtref(fullname))
      return 0;

   // create a new external ref
   EVO_ExternalRef *ext = SetupExternalRef((const char_list *)0, filename, pathname, parent);

   // move it into parent
   if (parent)
     MoveObject(ext, parent);

   // check if need to load the file
   const char *fullFilename = ext->get_source_fullname(0, 1);
   if (!loadFile || access(fullFilename, F_OK) == -1)
     return ext;

   // invoke object processor to load the file
   const char* objProc = ObjectProcessProcessName_Args(autoCompile, false, 1);
      char buf[2048];
      snprintf(buf, 2048, "%s -o %s", objProc, fullFilename);

   ObjectProcessorLauncher(buf);

   return ext;
}

//------------------------------------------------------------------------------
int EVO_ExternalRef::SaveGivenObjects( int the_total, const char** the_list )
{
   int objects = 0;
   BaseSymbol** obj = GetObjectList( the_total, the_list, objects, 1 );
   ObjectProcess::instance( ObjectProcess::SAVE, NULL, 0, objects );

   for( int ii = 0; ii < the_total; ii++ )
      if( obj[ii] && obj[ii]->IsNeedsSaveSet() )
      {
	 EVO_ExternalRef* extref = ( EVO_ExternalRef* )obj[ii]->GetExternalRef();
	 if(extref != NULL)
	 {
	   //Set the segment_index to 0 in SetSaveSegemnt if its a TIPattern

	   if(obj[ii]->GetType() == EV_TI_PATTERN){
	     EVO_TIPattern* tipat = (EVO_TIPattern*)obj[ii];
	     tipat->SetSaveSegment(0);
	   }
	   extref->save_helper( extref->mode_all_files() );
	 }
 	 else if( obj[ii]->GetType() == EV_EXTERNAL_REF )
 	 {
 	    EVO_ExternalRef* ext_ref = (EVO_ExternalRef*)obj[ii];
 	    tr_error_handler( ERR_EVERROR, EV_OBJLOAD, TR,
 			      "AIO_FILE_NOT_PART_EXTERNAL_REF", 0, __FILE__,
 			      __LINE__, ext_ref->get_source_file( 0 ));
 	 }
	 else
	 {
	    tr_error_handler( ERR_EVERROR, EV_OBJLOAD, TR, "AIO_NO_EXTERNAL_REF", 0, __FILE__, __LINE__, obj[ii]->GetFullName() );
	 }
      } // for

   ObjectProcess::done();
   if( obj ) delete[] obj;
   return 1;
} // EVO_ExternalRef::SaveGivenObjects */

//------------------------------------------------------------------------------
int EVO_ExternalRef::Saving_enVisionObject( const char* the_ascii_to,
                                            const char* the_from_path,
                                            int&        the_save,
                                            BaseSymbol* the_list,
                                            int         the_pattern,
                                            const char* the_version,
                                            const char* the_cache_to,
                                            const char* the_ascii_fr,
                                            const char* the_cache_fr,
                                            const char* the_info,
                                            int         the_index,
                                            BaseSymbol* the_extref )
{
   TR_DEBUG12( EXTERNAL_REF, BIT_10, 0,
               "Saving_enVisionObject -- AsciiTo<%s>\n"
               "                         FromDir<%s>\n"
               "                         Version<%s>\n"
               "                         CacheTo<%s>\n"
               "                         AsciiFr<%s>\n"
               "                         CacheFr<%s>\n"
               "                         Saved<%d>  List<%x>  Pattern<%d>\n"
               "                         Info<%s>   Index<%d>  ExtR<%x>\n",
               EV_NS( the_ascii_to ), EV_NS( the_from_path ),
               EV_NS( the_version ), EV_NS( the_cache_to ),
               EV_NS( the_ascii_fr ), EV_NS( the_cache_fr ),
               the_save, the_list, the_pattern,
               EV_NS( the_info ), the_index, the_extref );

   int success            = 0;
   PatternExtRef* pattern = NULL;
   ObjectProcess* op      = ObjectProcess::instance( the_ascii_to );

   if( the_pattern )
   {
      the_save = PatternExtRef::updating_required( the_list, the_save );
      if( the_save )
      {
         static int ask_evo = -1;  // not yet asking the pattern evo saving
         if( ask_evo < 0 )
            ask_evo = tr_error_handler( ERR_YES_NO, EV_OBJLOAD, TR,
                                        "AIO_PATTERN_EXTFILE_OVERLAY", 0,
                                        __FILE__, __LINE__ );
      }
      PatternExtRef::check_compression( the_ascii_fr, the_list );
      pattern
         = PatternExtRef::get_patterns( PatternExtRef::add_patterns( the_ascii_to,
                                                                     the_cache_to,
                                                                     the_extref ));
      if( pattern )
      {
         if( the_info ) pattern->set_info( the_info );
	 // copy the epf file to a new directory if it does not already exist in
	 // that directory. This is used when SaveAs is done to copy the program
	 // to a differnt directory.
         success = pattern->chk_N_copy_cache( the_from_path, the_list, the_cache_fr );


	 if (success == FALSE)
	   {
	     EVO_TIPattern* tipat = (EVO_TIPattern*)the_list;
	     int segment_id = tipat->GetSavedSegmentId();


	     // The chk_N_copy_cache method will fail if the pattern object is a newly
	     // created pattern. This occurs because its path is /tmp, but no epf exists
	     // yet. This code will set status TRUE, if chk_N_copy_cache failed and
	     // the pattern is a new pattern.
	     const char* epfpath = tipat->GetEpfPathName(segment_id);
	     if (epfpath != NULL && strcmp(epfpath,"/tmp") == 0)
	       success = TRUE;
	   }
      }
   }

   if( the_extref )
      (( EVO_ExternalRef* )the_extref )->update_internal( the_index, the_list );

   success = ((( the_save || !the_pattern )
               ? ( op ?
		   op->save_selected_objects(the_list)
		   : FALSE )
               : TRUE ) && success );

   if( the_pattern && pattern )
   {
      pattern->chk_N_copy_ascii( the_from_path, the_list, the_ascii_fr );
      pattern->set_filename( the_ascii_to, the_cache_to );
      pattern->postprocess_pattern( the_list );
      PatternExtRef::del_patterns( pattern );
      pattern = NULL;
   }

   TR_DEBUG1( EXTERNAL_REF, BIT_10, 0, "Saving_enVisionObject: success? %s\n",
              EV_NS( BooleanName( success )));
   return success;
} // EVO_ExternalRef::Saving_enVisionObject */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the file needs to be save but dont have permission to
//          the directory for writing.
int EVO_ExternalRef::save_no_access( const CopyModeEnum the_mode,
				     int                the_display_error ) const
{
   EV_RefString s_path( get_source_path( 1, where_parent_locate() ));
   EV_RefString b_path( get_cache_path( 1, where_parent_locate() ));
   EV_RefString from( dir_part( get_load_from_file() ));
   EV_RefString orig_s_path( get_source_path( 1, from ));
   EV_RefString orig_b_path( get_cache_path( 1, from ));

   // Since copy mode, and has no access to the path, if same directory and file
   // needs save, give error message about access problem
   int to_save = 1;
   if( the_mode == COPY )
   {
      if( s_path == orig_s_path )
         if( !is_cache_path_given() || ( b_path == orig_b_path ))
	    to_save = need_saved();
   }

   if( to_save ) // Check it is not a customer directory
   {
      EV_RefString dir( ev_GetTargetName() + SLASH + CompileUnderSystem::CurSystemSubdir() );
      if( orig_s_path.locate( dir )) to_save = 0;
   }

   if( the_display_error && to_save )
      tr_error_handler( ERR_CONTINUE, EV_OBJLOAD, TR, "EXTREF_NOWRITABLE_PATH",
			0, __FILE__, __LINE__, s_path.getSafeString(),
			b_path.getSafeString() );

   return to_save;
} // EVO_ExternalRef::save_no_access */

//------------------------------------------------------------------------------
EVO_ExternalRef::CopyModeEnum EVO_ExternalRef::ask_to_change_modes( const char* the_from ) const
{
   CopyModeEnum mode = COPY;

   unsigned unsuccess = check_or_create_path();
   if( !unsuccess ) return mode;

   // Problem with permission and need not to save the file
   if( !save_no_access( mode )) return AS_IS;

   const char* str = "Cannot access the path";

   if( is_same_access( unsuccess, ( NO_CPATH | NO_PATH )))
      str = "Cannot access both the path and the cache path";
   else if( is_same_access( unsuccess, NO_CPATH ))
      str = "Cannot access the cache path";
   else if( is_same_access( unsuccess, ( NO_WRITE_PATH | NO_WRITE_CPATH )))
      str = "No write permission to both the path and the cache path";
   else if( is_same_access( unsuccess, NO_WRITE_PATH ))
      str = "No write permission to the path";
   else if( is_same_access( unsuccess, NO_WRITE_CPATH ))
      str = "No write permission to the cache path";

   if( is_source_path_given() )
   {
      char* path = strdup( resolve_source_path( where_parent_locate() ));
      char* rslv = strdup( expanding_path( path, the_from ));
      if( path ) free( path );     path = NULL;

      // Same path, so dont ask to resolve
      if( strcmp( rslv, get_source_path( 1, where_parent_locate() )) == 0 )
	 unsuccess = ( unsuccess & ~(( unsigned )NO_PATH )) &
	    ( unsuccess & ~(( unsigned )NO_WRITE_PATH ));
      if( rslv ) free( rslv );     rslv = NULL;
   }

   if( is_cache_path_given() )
   {
      char* path = strdup( resolve_cache_path( where_parent_locate() ));
      char* rslv = strdup( expanding_path( path, the_from ));
      if( path ) free( path );     path = NULL;

      if( strcmp( rslv, get_cache_path( 1, where_parent_locate() )) == 0 )
	 unsuccess = ( unsuccess & ~(( unsigned )NO_CPATH )) &
	    ( unsuccess & ~(( unsigned )NO_WRITE_CPATH ));
      if( rslv ) free( rslv );     rslv = NULL;
   }

   if( unsuccess && tr_error_handler( ERR_YES_NO, EV_OBJLOAD, TR,
				      "EXTREF_NEED_PATH_RESOLVE", 0, __FILE__,
				      __LINE__, str, type_string(),
				      get_cache_file(),
				      get_cache_path( 1, where_parent_locate() ),
				      get_file_in_path_list( where_parent_locate() )))
      mode = RESOLVE;

   return mode;
} // EVO_ExternalRef::ask_to_change_modes */

//==============================================================================
