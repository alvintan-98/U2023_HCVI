////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Rajaneekara Techasaratoole (rajanee)
// Module:      EVSOExtRef.hxx
// Created:     May 12, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/12/00  rst  Initial implementation by rajanee
//              05/06/04  rst  Changing "char*" to EV_RefString because I'll be
//                             using to store pointer for one big list to be
//                             sent to evtc.
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/ExternalRef/EVSOExtRef.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVSOEXTREF_HXX)
#define EVSOEXTREF_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <MethodToBeCompiled.hxx>
#include <VirtNamePool.hxx>
#include "include/VMemString.hxx"
#include "mtplib/ev_iostream.hxx"
#include "evxa/EVX_Types.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class BaseSymbol;
class Source_Selection;
class DLLFileStatus;

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class EVSOExtRef
{
   public:
      static int LoadAllEVSO( void );
      static int LoadDefaultUnso();

      EVSOExtRef( const char* the_evso_fullname  = 0,
                  BaseSymbol* the_extref         = NULL,
                  int         the_chk_parent_dir = 0 );
      ~EVSOExtRef( void );

      void set_evso( const char* the_fullname, int the_parent_dir = 0 );
      int  add_source( const char* the_fullname, const char* the_prev_path = 0,
                       const char* the_prev_cpath = 0 );
      int  compile_n_link( void );
      int  saving_evso_file( const char* the_prev_path,
                             const char* the_prev_cpath,
                             const char* the_tmk_file = 0 );

      const char* evso_fullname( void ) const;
      EV_RefString evso_subdir_fullname( unsigned the_level = 1 ) const;
      const char* evso_filename( void ) const;
      const char* evso_pathname( void ) const;
      const char* source_fullname( int the_index ) const;
      const char* source_pathname( void ) const;

      int total_files( void ) const;
      int is_compiled( void ) const;

      static int  auto_compilation( void );
      static void set_auto_compilation( int the_autocompilation );
      static void displayEVSOLoadingErrorMsg( void );

   private:
      int add_from_tmk( const char* the_fullname, const char* the_prev_path,
                        const char* the_prev_cpath );
      int add_source_file( const char* the_fullname );

      const DLLFileStatus  chk_exist_n_date( void ) const;
      const DLLFileStatus  chk_source_n_date( const DLLFileStatus& the_type, bool the_given = false ) const;
      const DLLFileStatus  chk_evso_only( const DLLFileStatus& the_type ) const;
      const DLLFileStatus  chk_sources_only( const DLLFileStatus& the_type,
                                             int         the_missing = 0,
                                             VNamePool*  the_buf     = 0,
                                             int         the_date    = 0 ) const;
      const DLLFileStatus  chk_diff_build( const DLLFileStatus& the_type, char the_id[] ) const;

      const char* make_subdirectory( void ) const;
      int compile_method( const DLLFileStatus& the_Type ) const;
      int link_method( void ) const;

      const char* given_evso_pathname( void ) const;
      EV_RefString given_evso_subdir_fullname( unsigned the_level = 1 ) const;

      EV_RefString       my_evso_file;
      int                my_linked;
      BaseSymbol*        my_extref;
      EV_RefString       my_given_evso;
      bool               my_using_given;  // No replace of the subdir when it is true
      MethodToBeCompiled my_method;
      bool               my_saved;
}; // class EVSOExtRef */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const EVSOExtRef& the_evso );
std::ostream& operator<<( std::ostream& os, const EVSOExtRef* the_evso );

// INLINE DEFINITIONS **********************************************************
inline const char* EVSOExtRef::evso_fullname( void ) const
{
   return ( my_evso_file.getSafeString() );
} // EVSOExtRef::evso_fullname */

//------------------------------------------------------------------------------
/*inline const char* EVSOExtRef::evso_subdir_fullname( void ) const
{
   return ( my_evso_subdir_file.getSafeString() );
} // EVSOExtRef::evso_fullname */

//------------------------------------------------------------------------------
inline int EVSOExtRef::total_files( void ) const
{
   return my_method.sources();
} // EVSOExtRef::total_files */

//------------------------------------------------------------------------------
inline int EVSOExtRef::is_compiled( void ) const
{
   return my_linked;
} // EVSOExtRef::is_compiled */

//------------------------------------------------------------------------------


// To generate the state notification to the optool about loading/saving.
int notify_optool( const EVX_PROGRAM_STATE the_state, const char* the_comment,
                   const char*             the_filename = "" );
int notify_nicif( const char* the_filename, int the_success );
int loging_event( const char* the_filename, int the_binary = 0,
                  int         the_overlay = 0 );


#endif // EVSOEXTREF_HXX
