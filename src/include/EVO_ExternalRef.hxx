////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVO_ExternalRef.hxx
// Created:     May 01, 2000
//
// Description: To deal with external reference to the cadence test program.
//              When it is an external reference, it make sure that only one
//              instance of the cadence test program.  Any extra external
//              reference to the cadence test program will generate a warning
//              message.
//              This is also responding for creating any related cadebce flow,
//              subflow in the shared memory.
//              Also it deals with both overlaying or loading a stand-alone
//              cadence test program.  When it is an overlaying or loading of a
//              stand-alone, an external reference object will be created.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/01/00  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/ExternalRef/EVO_ExternalRef.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVO_EXTERNALREF_HXX)
#define EVO_EXTERNALREF_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <symtab.hxx>

// CLASS DECLARATION ***********************************************************

class VIntArray;
class VNamePool;
class HP_ObjectList;
class char_list;
class EVSODescription;

class EVO_ExternalRef : public BaseSymbol
{
   public:
      // When adding new type, also modify type_string(), get_type(), Parse(),
      // and save_helper().
      enum ExternalRefType { EVO, EVSO, PATTERN, UTSO };
      static const char*     type_string( ExternalRefType the_type );

      enum CopyModeEnum { UNKNOWN, RESOLVE, COPY, AS_IS };
      static const char*  copymode_string( CopyModeEnum the_enum );

      enum PathAccess { NO_ACCESS, NO_WRITE, PERMIT, LOCKED };
      static const char* path_access_string( PathAccess the_access );
      static const char* access_init_string( PathAccess the_access );
      static PathAccess  check_N_make_path( const char* the_path );

      EVO_ExternalRef( boolean the_append_top_level = TRUE );

      HP_ObjectList* Parse( void );

      const char* get_version( int the_index ) const;
      const char* get_external_type( void ) const;
      const char* get_name_string( void ) const;
      const char* get_special_info( void ) const;
      const char* get_cache_file( void ) const;
      const char* get_cache_path( int         the_resolved = 0,
                                  const char* the_from     = 0 ) const;
      const char* get_source_path( int         the_resolved = 0,
                                   const char* the_from     = 0 ) const;
      const char* get_source_file( int the_index ) const;

      const char* get_cache_fullname( int         the_resolved = 0,
                                      const char* the_from     = 0 ) const;
      const char* get_source_fullname( int         the_index,
                                       int         the_resolved = 0,
                                       const char* the_from     = 0 ) const;
      int get_autobin_state ( void ) const;

      ExternalRefType get_external_type_val( void ) const
      {   return my_external_type; }

      int  rename_source_file( const char* the_lookup, const char* the_replace );
      int  rename_source_file( int the_index, const char* the_filename );

      int  set_copymode( const CopyModeEnum the_mode );
      int  set_copymode( int the_index, const CopyModeEnum the_mode );

      CopyModeEnum get_source_copymode( const char* the_filename ) const
      {   return get_source_copymode( find_source_file( the_filename )); }

      CopyModeEnum get_source_copymode( int         the_index ) const;

      int        set_permission( int the_index, const PathAccess the_access );

      PathAccess access_permission( const char* the_filename ) const
      { return access_permission( find_source_file( the_filename )); }

      PathAccess access_permission( int the_index ) const;

      void set_external_type( const char* the_type );
      void set_external_type( const ExternalRefType the_type );
      void set_name_string( const char* the_name );
      void set_special_info( const char* the_info );
      void set_cache_file( const char* the_file );
      void set_cache_path( const char* the_path );
      void set_source_path( const char* the_path );
      void resolve_external_path( const char* the_from,
                                  const char* the_cfrom = NULL );
      void set_parent_extref( BaseSymbol* the_ptr );
      void set_internal_object( int the_index, BaseSymbol* the_object ) const;
      void set_first_object( int the_index, BaseSymbol* the_object );
      void set_object_list( int         the_index, BaseSymbol* the_head,
                            const char* the_version = NULL,
                            int         the_force   = 0 );
      void set_autobin_state( int the_state );
      void update_internal( int the_index, BaseSymbol* the_head,
                            int the_force = 0 );

      // This is for updating EVSO ExtRef only for .cxx
      void update_internal( EVSODescription* the_dscp );
      void unlink_method( void );
      int  is_unlink_method( void ) const;

      int add_source_file( const char* the_file );
      int find_source_file( const char* the_file, int the_fullpath = 0 ) const;

      int         total_files( void ) const;
      const char* get_saved_file( int the_index ) const;
      const char* get_saved_path( void ) const;
      int         objects_in_total( void ) const;

      BaseSymbol*       get_object_list( int the_index );
      const BaseSymbol* get_object_list( int the_index ) const;

      // Can only rearrange when ExtRef is of type EVO.
      int rearrange_object( const char_list* the_list );
      
      static int LoadGivenObjects( int the_total, const char** the_list,
                                   int the_autocompile = 0, int auto_bins = 0 );
      static int SaveGivenObjects( int the_total, const char** the_list );

      static int saved_extref( void );

      // the_next is NULL or extref -- append to the end
      // the_next is BaseSymbol obj -- insert before the_next
      static BaseSymbol* adding_object( BaseSymbol* the_object,
                                        BaseSymbol* the_next     = NULL );
      static BaseSymbol* removing_object( BaseSymbol* the_object );
      static void arranging_object( const char_list* the_list,
                                    EVO_ExternalRef* the_extref = NULL );

      static bool MoveObject(BaseSymbol *obj, BaseSymbol *to);
      static bool MoveObjectToBegin(BaseSymbol *obj); // move to the begin of the object list
      static bool NeedsAdjust(BaseSymbol *obj, EVO_ExternalRef *target);

      static EVO_ExternalRef* search_extref( const char* the_fullname,
                                             int&        the_index );
      static EVO_ExternalRef* SearchExtref(const char *fullname);

      static EVO_ExternalRef* SetupExternalRef( const char*      the_filename,
                                                const VNamePool& the_list );
      static EVO_ExternalRef* SetupExternalRef( const char_list* the_list,
                                                const char*      the_filename,
                                                const char*      the_pathname,
                                                EVO_ExternalRef* the_parent = NULL );
      static EVO_ExternalRef* Create(const char      *filename,
                                     const char      *pathname,
                                     EVO_ExternalRef *parent      = 0,
                                     bool             loadFile    = false,
                                     bool             autoCompile = false);
      static int Saving_enVisionObject( const char* the_ascii_to,
                                        const char* the_from_path,
                                        int&        the_save,
                                        BaseSymbol* the_list,
                                        int         the_pattern  = 0,
                                        const char* the_version  = NULL,
                                        const char* the_cache_to = NULL,
                                        const char* the_ascii_fr = NULL,
                                        const char* the_cache_fr = NULL,
                                        const char* the_info     = NULL,
                                        int         the_index    = 0,
                                        BaseSymbol* the_extref   = NULL );

      HP_ObjectList* ParseAndLoad( void );  // should return the HP_ObjectList
      CopyModeEnum   mode_all_files( void );

      void prepend_object( int the_index, BaseSymbol* the_object );
      void append_object( int the_index, BaseSymbol* the_object );

      void deleteDuplicate(); // delete overlaid duplicate

      void DeleteAllObjects();

   protected:
      ~EVO_ExternalRef( void );
      virtual boolean ParseAndLoad__vtl( void );
      virtual void DebugDump__vtl( FILE*        the_file     = stderr,
                                   unsigned int the_indent   = 0,
                                   const char*  the_selector = NULL ) const;
      virtual boolean ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType);

   private:
      enum ResolveOverwriteType { NOT_ASK, INDIVIDUAL, ALL, ASIS };
      ResolveOverwriteType overwrite_file( const char* the_filename ) const;

      static BaseSymbol* create_list( const char_list* the_list );

      int total_source_files( void ) const;
      int is_multiple( void ) const;

      int insert_source_file( int the_index, const char* the_file );
      int is_cache_file_given( void ) const;
      int is_cache_path_given( void ) const;
      int is_source_path_given( void ) const;
      int is_type_given( void ) const;
      int is_name_given( void ) const;
      int is_special_info_given( void ) const;


      const char* resolve_source_path( const char* the_from ) const;
      const char* resolve_cache_path( const char* the_from ) const;
      const char* get_load_from_file( void ) const;
      char* original_source_fullname( const char* the_from ) const;
      char* original_cache_fullname( const char* the_from ) const;
      void update_internal( BaseSymbol* the_parent, const char* the_from,
                            const char* the_cfrom );

      enum AccessPath { NO_PATH        = 0x1,
                        NO_CPATH       = 0x2,
                        NO_WRITE_PATH  = 0x4,
                        NO_WRITE_CPATH = 0x8 };
      int      is_same_access( unsigned the_first, unsigned the_second ) const;
      unsigned check_or_create_path( void ) const;

      // If the filename is given, use it and set the permission at the index
      // given.  If the filename is not given, it will resolved using source
      // fullname of the index given
      void     check_N_set_permission( int         the_index,
                                       const char* the_filename = NULL );

      int validate_index( int the_index ) const;
      int only_one_external_file( void ) const;
      int save_helper( const CopyModeEnum the_mode );
      int save_no_access( const CopyModeEnum the_mode,
			  int                the_display_error = 0 ) const;
      int save_non_enVision( void );
      int save_enVision( void );

      CopyModeEnum     check_modes( void );
      CopyModeEnum     check_modes_helper( CopyModeEnum the_change_dir );
      CopyModeEnum     ask_to_change_modes( const char* the_from ) const;
      EVO_ExternalRef* create_ExtRef_4_resolve( const VIntArray& the_indices );

      // Because for each file there is a list of objects.
      struct ObjectFileRef : public BaseSharedObject
      {
            ObjectFileRef( const char* the_file = 0 );
            ~ObjectFileRef();

            const char* get_filename( void ) const;
            void        set_filename( const char* the_file );

            const char* get_version( void ) const;
            void        set_version( const char* the_version );

            void        reset_object( void );

            void         set_copymode( CopyModeEnum the_enum );
            CopyModeEnum get_copymode( void ) const;

            void              set_permission( PathAccess the_access );
            PathAccess        access_permission( void ) const;

            void              set_object( BaseSymbol* the_ptr );
            void              append_object( BaseSymbol* the_ptr );
            BaseSymbol*       get_object( void );
            const BaseSymbol* get_object( void ) const;
            int               total_objects( void ) const;

            void DebugDump( FILE*        the_file   = stderr,
                            unsigned int the_indent = 0 ) const;
            
            //Add this function to avoid hiding-base-function warning for workshop 6.0
            void DebugDump(FILE *file = stderr, int indent = 0) const;

            sm_chrptr     my_version;
            sm_chrptr     my_source_file;
            CopyModeEnum  my_copy_mode;      // To check if resolve or copy
            BaseSymbolPtr       my_head_object;    // the first object from this file
            PathAccess    my_access;
      };

      ObjectFileRef*       get_object_file( int the_index );
      const ObjectFileRef* get_object_file( int the_index ) const;
      void                 set_evo_object( int the_index, BaseSymbol* the_ptr );
      int                  total_object_list( int the_index ) const;

      const char*     type_string( void ) const;
      ExternalRefType get_type( const char* the_type ) const;
      int             is_special_type( void ) const;

      const char* where_parent_locate( int the_filename = 0 ) const;
      int         need_saved( void ) const;
      int         need_saved( int the_index ) const;

      // A helper to the error message, messages is as follows:
      //    <list name of file> in <resolve path>
      const char* get_file_in_path_list( const char* the_from = NULL ) const;

      ExternalRefType      my_external_type;

      // In EVSO, only .cxx can have multiple files.  However, if .evso is
      // unlinked, -1 if can't have multiple and -2 for unlinked of multiple
      // So the value within -1 to 0 means no multiple files
      int                  my_multiple;
      int                  autobin_state;
      sm_chrptr            my_name;
      sm_chrptr            my_special_info;
      sm_chrptr            my_cache_file;
      sm_chrptr            my_cache_path;
      sm_chrptr            my_source_path;
      Shm1D<ObjectFileRef> my_file_list;

      BaseSymbolPtr        my_parent;  // this is for multi-level ExternalRef
}; // EVO_ExternalRef */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// This function is a generated from /vobs/src/4gl/object_load/ev_type.info.
// Which type is part of eva/evo and which type is not.
boolean part_of_eva_list( ev_type the_type );

// INLINE DEFINITIONS **********************************************************

inline const char* EVO_ExternalRef::get_name_string( void ) const
{
   return my_name.GetStringSafe();
} // EVO_ExternalRef::get_name_string */

//------------------------------------------------------------------------------
inline const char* EVO_ExternalRef::get_special_info( void ) const
{
   return my_special_info.GetStringSafe();
} // EVO_ExternalRef::get_special_info */

//------------------------------------------------------------------------------
inline const char* EVO_ExternalRef::get_cache_file( void ) const
{
   return my_cache_file.GetStringSafe();
} // EVO_ExternalRef::get_cache_file */

//------------------------------------------------------------------------------
inline void EVO_ExternalRef::set_external_type( const ExternalRefType the_type )
{
   my_external_type = the_type;
} // EVO_ExternalRef::set_external_type */

//------------------------------------------------------------------------------
inline int EVO_ExternalRef::rename_source_file( const char* the_lookup,
                                                const char* the_replace )
{
   return rename_source_file( find_source_file( the_lookup ), the_replace );
} // EVO_ExternalReff:rename_source_file */

//------------------------------------------------------------------------------
inline int EVO_ExternalRef::is_multiple( void ) const
{
   // If my_multiple is within -1 to 0 means no multiple files.
   return( !(( -1 <= my_multiple ) && ( my_multiple <= 0 )));
} // EVO_ExternalRef::is_multiple */

//------------------------------------------------------------------------------
inline const char* EVO_ExternalRef::ObjectFileRef::get_filename( void ) const
{
   return my_source_file.GetStringSafe();
} // EVO_ExternalRef::ObjectFileRef::get_filename */

//------------------------------------------------------------------------------
inline const char* EVO_ExternalRef::ObjectFileRef::get_version( void ) const
{
   return my_version.GetStringSafe();
} // EVO_ExternalRef::ObjectFileRef::get_version */

//------------------------------------------------------------------------------
inline void EVO_ExternalRef::set_autobin_state ( int the_state )
{
    autobin_state = the_state;
} // EVO_ExternalRef::set_external_type */

//------------------------------------------------------------------------------
inline int EVO_ExternalRef::get_autobin_state ( void ) const
{
    return autobin_state;
} // EVO_ExternalRef::set_external_type */

//------------------------------------------------------------------------------



#endif // EVO_EXTERNALREF_HXX
