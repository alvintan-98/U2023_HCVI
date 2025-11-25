////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Source_Selection.hxx
// Created:     Aug 31, 1998
//
// Description: The Dynamic-Linked method interface.
//
// History:     Date           Comments
//              --------  ---  -------------------------------------------------
//              06/25/97  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: $ms/primitives/dll_method/Source_Selection.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SOURCE_SELECTION_HXX)
#define SOURCE_SELECTION_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <sys/types.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "vector"
#include "string"
#include "EV_StrArray.hxx"

// CONSTANT DECLARATION ********************************************************

const unsigned int  DEFAULT_MAX_FILES = 500;

// CLASS DECLARATION ***********************************************************

class VNamePool;

class Source_Selection
{
   public:
      static const char*  CUSTOMER_TM;
      static const char*  COMMON_TM;

      enum type_select { UNKNOWN, DYNAMIC, UNLINK };

      static Source_Selection* instance( void );

      int total_max_files( void ) const;
      int total_files( void ) const;
      int total_select( void ) const;
      int total_dynamic( void ) const;
      int total_static( void ) const;
      int total_unlink( void ) const;

      int is_dynamic( int the_index ) const;
      int is_static( int the_index ) const;
      int is_select( int the_index ) const;
      int is_unselect( int the_index ) const;
      int is_unlink( int the_index ) const;

      type_select type_of( int the_index ) const;
      void reset_all( void );


      const char* filename( int the_index ) const;
      const char* get_fullname( int the_index ) const;
      const char* get_subdir_fullname( int the_index, unsigned the_level = 1 ) const;
      int         correct_type( int the_index, type_select the_type ) const;

      int  validate( int the_index ) const;

      void set_evso_fullname( const char* the_filename );
      void set_evso_file( const char* the_filename );
      void set_evso_dir( const char* the_path );
      void set_working_dir( const char* the_path );

      const char* evso_fullname( void ) const;
      const char* evso_subdir_fullname( unsigned the_level = 1 ) const;
      const char* evso_filename( void ) const;
      const char* evso_dir( void ) const;
      const char* evso_subdir( unsigned the_level = 1 ) const;
      const char* working_dir( void ) const;
      const char* startup_dir( void ) const;
      const char* path_as_in_eva( void ) const;

      int  total_dynamic_from_build( void ) const;
      void set_total_dynamic_from_build( int the_total );

      int  relink_ev_exec( void ) const;
      void set_relink_ev_exec( void );
      void set_relink_ev_exec( int the_relink );
      void reset_relink_ev_exec( void );

      int  makefile_is_edited( void ) const;
      void remove_all_files( void );
      const char* chk_path_accessible( int the_write = 0 ) const;
      int         chk_N_copy_files( const char* the_from ) const;
      // This two functions are for listing the contents in the list (only those
      // that are selected or unlinked) for displaying in the error tool.
      const char* error_result( void ) const;
      void        list_error( const char* the_error, int the_notes = 1 );

      EV_RefString getFlavor( void ) const { return my_flavor; }
      void         setFlavor( const char* the_str ) { my_flavor = the_str; }

      static const char* STATIC_FLAG( void );
      static const char* DYNAMIC_FLAG( void );
      static const char* UNLINKED_FLAG( void );
      // the time of the_first file minus the time of the_second file
      static int check_file_date( const char* the_first,
                                  const char* the_second );
      static void update_TESTER_TYPE( void );
      static bool        isTesterTypeEmpty( void );
      static const char* get_TESTER_TYPE( void );
      static const char* get_SYSTEM_TYPE( void );
      static unsigned get_subdirEVSOLevels( void );

      // the_environment -- the name of environment instead of the architecture anme
      static EV_RefString get_justSubdir( unsigned the_level       = 1,
                                          bool     the_individual  = true,
                                          bool     the_environment = false );
      static EV_RefString createSubdirEVSO( const char* the_evso,
                                            unsigned    the_level         = 1,
                                            bool        the_subdir_ignore = false,
                                            bool        the_environment   = false );

   protected:
      Source_Selection( unsigned int the_size = DEFAULT_MAX_FILES );

   private:
      ~Source_Selection();

      class Source_Node
      {
         public:
            Source_Node( void );
            Source_Node( const char* the_filename, type_select the_type );
            ~Source_Node( void );

            int is_dynamic( void ) const;
            int is_static( void ) const;
            int is_select( void ) const;
            int is_unselect( void ) const;
            int is_unlink( void ) const;
            int correct_type( type_select the_type ) const;

            type_select get_type( void ) const;
            void        set_type( type_select the_type );

            const char* filename( void ) const;

         private:
            char*        my_filename;
            type_select  my_type;
      };

      void set_error_result( const char* the_error, int the_list = 0,
                             const int*  the_array = 0,
                             int         the_notes = 0 );
      void decrement_type( type_select the_type );
      int  chk_source_existence( int         the_date_chk,
                                 int         the_array[],
                                 const char* the_path,
                                 int&        the_out_of_date,
                                 int&        the_diff_build ) const;
      int  copy_source_file( int         the_index, const char* the_from,
                             const char* the_to ) const;

      char*           my_evso_filename;
      char*           my_evso_directory;
      char*           my_working_directory;     // where source code is from
      char*           my_startup_directory;     // where the tool startup
      char*           my_path_as_in_eva;

      Source_Node**   my_source_list;
      EV_RefString    my_error_buf;     // string to be displayed on error tool.

      unsigned int    my_max_files;
      int             my_total_files;
      int             my_total_dynamic;
      int             my_total_static;
      int             my_total_unlink;

      // when my_working_directory is a build dir, and some of the files are
      // selected as DYNAMIC.
      int             my_build_dynamic;
      int             my_relink_ev_exec;     // if ev_exec needs to be rebuilt
      int             my_makefile_edit;      // 0 if makefile has been written

      EV_RefString    my_flavor;

      static Source_Selection* my_unique_selection; // unique instance

      static EV_RefString TESTER_TYPE; 
}; // class Source_Selection */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

const char* change_extension( const char* the_file, const char* the_extension );
const char* dll_extension( void );
const char* txt_mk_extension( void );

// Resolving the path_to_be_resolved into a relative path from the from_path
// If either the from_path or the_resolved_path is a file, the filename will be
// ignored when reloving the path.  However, the filename from the resolved_path
// will be appended to that relative path.
const char* resolving_path( const char* the_from_path,
                            const char* the_resolved_path,
                            int         the_from_a_file     = 0,
                            int         the_resolved_a_file = 0 );

// Expanding the relative path into an absolute path, using the_startup as a
// starting path.
// If either the relative_path or the_startup is a file, the filename will be
// ignored when expanding the path.  However, the filename from the
// relative_path will be appended to that expanded path.
const char* expanding_path( const char* the_relative_path,
                            const char* the_startup         = 0,
                            int         the_relative_a_file = 0,
                            int         the_startup_a_file  = 0,
			    int         the_expand_each     = 0 );

const char* strip_spaces( const char* the_string );
int removing_a_file( const char* the_from, int the_directory = 0, int the_force = 1 );

// Will add each path into the pool
int listing_colon_style_path( const char* the_path_of_colon,
                              VNamePool&  the_pool,
			      int         the_expand_path = 0 );

// Prepending the environment variable given;  the path can be absolute or
// relative.  If the expand_path is non-zero implies that the path given has to
// be expanded relatively to the startup.  The style in putting into the
// environment is the same as path.
int prepend_anypath_env_variable( const char* the_path,
                                  const char* the_env_variable,
                                  const char* the_startup     = 0,
                                  int         the_expand_path = 0 );

int chk_extension( const char* the_filename, const char* the_extension );
int chk_enVision_dll( const char* the_filename );
int chk_enVision_tmk( const char* the_filename );
void assertion( void* the_ptr, const char* the_str );

// These functions are in makefile_creation.cxx
int invoke_make( void );

// Search all the path given for the file_or_ext, if found will be added to the
// list.  This function will check the last part of the file for exact match.
// For example, if the_file_or_ext is '.cxx', then will search for all the files
// end with '.cxx', but not '.cxx*'.
int find_all_files( const char* the_colon_path, const char* the_file_or_ext,
                    VNamePool&  the_list );

off_t  get_file_size( const char* the_filename );

// INLINE DEFINITIONS **********************************************************

inline Source_Selection::Source_Node::Source_Node( void )
   : my_filename( 0 ),
     my_type( UNKNOWN )
{} // Source_Node::Source_Node */

//------------------------------------------------------------------------------

inline int Source_Selection::Source_Node::is_dynamic( void ) const
{
   return( my_type == DYNAMIC );
} // Source_Node::is_dynamic */

//------------------------------------------------------------------------------

inline int Source_Selection::Source_Node::is_static( void ) const
{
   return 0;//( my_type == STATIC );
} // Source_Node::is_static */

//------------------------------------------------------------------------------

inline int Source_Selection::Source_Node::is_select( void ) const
{
   return( is_dynamic() || is_static() );
} // Source_Node::is_select */

//------------------------------------------------------------------------------

inline int Source_Selection::Source_Node::is_unselect( void ) const
{
   return( my_type == UNKNOWN );
} // Source_Node::is_unselect */

//------------------------------------------------------------------------------

inline int Source_Selection::Source_Node::is_unlink( void ) const
{
   return( my_type == UNLINK );
} // Source_Node::is_unlink */

//------------------------------------------------------------------------------

inline int Source_Selection::Source_Node::correct_type( Source_Selection::type_select the_type )
   const
{
   return( my_type == the_type );
} // Source_Node::correct_type */

//------------------------------------------------------------------------------

inline Source_Selection::type_select Source_Selection::Source_Node::get_type( void ) const
{
   return my_type;
} // Source_Node::get_type */

//------------------------------------------------------------------------------

inline void Source_Selection::Source_Node::set_type( Source_Selection::type_select the_type )
{
   my_type = the_type;
} // Source_Node::set_type */

//------------------------------------------------------------------------------

inline const char* Source_Selection::Source_Node::filename( void ) const
{
   return( my_filename ? my_filename : "" );
} // Source_Node::filename */

//------------------------------------------------------------------------------

inline int Source_Selection::total_max_files( void ) const
{
   return my_max_files;
} // Source_Selection::total_max_files */

//------------------------------------------------------------------------------

inline int Source_Selection::total_files( void ) const
{
   return my_total_files;
} // Source_Selection::total_file */

//------------------------------------------------------------------------------

inline int Source_Selection::total_select( void ) const
{
   return ( total_dynamic() + total_static() );
} // Source_Selection::total_select */

//------------------------------------------------------------------------------

inline int Source_Selection::total_dynamic( void ) const
{
   return my_total_dynamic;
} // Source_Selection::total_dynamic */

//------------------------------------------------------------------------------

inline int Source_Selection::total_static( void ) const
{
   return my_total_static;
} // Source_Selection::total_static */

//------------------------------------------------------------------------------

inline int Source_Selection::total_unlink( void ) const
{
   return my_total_unlink;
} // Source_Selection::total_unlink */

//------------------------------------------------------------------------------

inline int Source_Selection::is_dynamic( int the_index ) const
{
   return ( validate( the_index )
            ? my_source_list[ the_index ]->is_dynamic()
            : 0 ); 
} // SOurce_Selection::is_dynamic */

//------------------------------------------------------------------------------

inline int Source_Selection::is_static( int the_index ) const
{
   return ( validate( the_index )
            ? my_source_list[ the_index ]->is_static()
            : 0 ); 
} // Source_Selection::is_static */

//------------------------------------------------------------------------------

inline int Source_Selection::is_unselect( int the_index ) const
{
   return( validate( the_index )
           ? my_source_list[ the_index ]->is_unselect()
           : 0 ); 
} // Source_Selection::is_unselect */

//------------------------------------------------------------------------------

inline int Source_Selection::is_unlink( int the_index ) const
{
   return( validate( the_index )
           ? my_source_list[ the_index ]->is_unlink()
           : 0 );
} // Source_Selection::is_unlink */

//------------------------------------------------------------------------------

inline Source_Selection::type_select Source_Selection::type_of( int the_index )
   const
{
   return( validate( the_index )
           ? my_source_list[ the_index ]->get_type()
           : UNKNOWN );
} // Source_Selection::type_of */

//------------------------------------------------------------------------------

inline int Source_Selection::correct_type( int                           the_index,
                                           Source_Selection::type_select the_type ) const
{
   return( validate( the_index )
           ? my_source_list[ the_index ]->correct_type( the_type )
           : 0 );
} // Source_Selection::correct_type */

//------------------------------------------------------------------------------

inline int Source_Selection::validate( int the_index ) const
{
   return ((( 0 <= the_index ) && ( the_index < total_files() ))
           ? ( my_source_list ? ( my_source_list[ the_index ] != 0 ) : 0 )
           : 0 );
} // Source_Selection::validate */

//------------------------------------------------------------------------------

inline const char* Source_Selection::evso_filename( void ) const
{
   return ( my_evso_filename ? my_evso_filename : "" );
} // Source_Selection::evso_filename */

//------------------------------------------------------------------------------

inline const char* Source_Selection::evso_dir( void ) const
{
   return ( my_evso_directory ? my_evso_directory : "" );
} // Source_Selection::evso_dir */

//------------------------------------------------------------------------------

inline const char* Source_Selection::working_dir( void ) const
{
   return ( my_working_directory ? my_working_directory : "" );
} // Source_Selection::working_dir */

//------------------------------------------------------------------------------

inline const char* Source_Selection::startup_dir( void ) const
{
   return ( my_startup_directory ? my_startup_directory : "" );
} // Source_Selection::startup_dir */

//------------------------------------------------------------------------------

inline const char* Source_Selection::path_as_in_eva( void ) const
{
   return ( my_path_as_in_eva ? my_path_as_in_eva : "" );
} // Source_Selection::path_as_in_eva */

//------------------------------------------------------------------------------

inline int Source_Selection::total_dynamic_from_build( void ) const
{
   return my_build_dynamic;   // #files from build is changed to dynamic
} // Source_Selection::total_dynamic_from_build */

//------------------------------------------------------------------------------

inline void Source_Selection::set_total_dynamic_from_build( int the_total )
{
   my_build_dynamic = the_total;
} // Source_Selection::set_total_dynamic_from_build */

//------------------------------------------------------------------------------

inline int Source_Selection::relink_ev_exec( void ) const
{
   return my_relink_ev_exec;
} // Source_Selection::relink_ev_exec */

//------------------------------------------------------------------------------

inline void Source_Selection::set_relink_ev_exec( void )
{
   my_relink_ev_exec = 1;
} // Source_Selection::set_relink_ev_exec */

//------------------------------------------------------------------------------

inline void Source_Selection::set_relink_ev_exec( int the_relink )
{
   if( my_relink_ev_exec != the_relink ) my_makefile_edit = 0;
   my_relink_ev_exec = the_relink;
} // Source_Selection::set_relink_ev_exec */

//------------------------------------------------------------------------------

inline void Source_Selection::reset_relink_ev_exec( void )
{
   my_relink_ev_exec = 0;
} // Source_Selection::reset_relink_ev_exec */

//------------------------------------------------------------------------------

inline int Source_Selection::makefile_is_edited( void ) const
{
   return my_makefile_edit;
} // Source_Selection::makefile_is_edited */

//------------------------------------------------------------------------------
inline const char* Source_Selection::STATIC_FLAG( void )
{
   return "Static";
} // Source_Selection::STATIC_FLAG */

//------------------------------------------------------------------------------
inline const char* Source_Selection::DYNAMIC_FLAG( void )
{
   return "Dynamic";
} // Source_Selection::DYNAMIC_FLAG */

//------------------------------------------------------------------------------
inline const char* Source_Selection::UNLINKED_FLAG( void )
{
   return "Unlinked";
} // Source_Selection::UNLINKED_FLAG */

//------------------------------------------------------------------------------
/*inline EV_RefString Source_Selection::getFlavor( void ) const
{
   return my_flavor;
} // Source_Selection:getFlavor */

//------------------------------------------------------------------------------
/*inline void Source_Selection::setFlavor( const char* the_str ) const
{
   my_flavor = the_str;
} // Source_Selection::setFlavor */

//------------------------------------------------------------------------------
#endif // SOURCE_SELECTION_HXX
