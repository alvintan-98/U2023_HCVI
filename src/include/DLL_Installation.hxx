////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DLL_Installation.hxx
// Created:     Mar 02, 1999
//
// Description: Information for installing the dynamic-linked library file.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/02/99  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/dll_method/DLL_Installation.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(DLL_INSTALLATION_HXX)
#define DLL_INSTALLATION_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <vector>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <string_typedefs.hxx>
#include <EVSODescription.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class VNamePool;
class evm_FundementalMid;
class UTL_MidData;

class DLL_Installation
{
   public:
      enum link_type { UNKNOWN, LINK, UNLINK };

      DLL_Installation( const char* the_name         = 0,
                        const char* the_filename     = 0,
                        link_type   the_link         = UNKNOWN,
                        short       the_no_prompt    = 0,
                        short       the_no_resynch   = 0 );
      DLL_Installation( const char* the_filename,
                        link_type   the_link,
                        bool        copyTmpFile = true );

      ~DLL_Installation( void );

      static const char* CLOSE_ALL_DLLS;

      static const char* FR_OBJ_MGR( void );
      static const char* CLOSE_DLL_FILE( void );
      static const char* UNLINK_FROM_CONFIG( void );
      static const char* LINK_FROM_CONFIG( void );
      static const char* LINK_TYPE_STR( link_type the_type );
      static const char* LINK_TYPE_STR( short     the_type );

      // This depends on the current simulator name and/or username.
      static EV_RefString createTempEVSOname( const char* the_filename );
      static const char *getTemporaryPath(bool rmdir = false);

      const char* get_method( void ) const;
      const char* get_filename( void ) const;

      int is_linking( void ) const;
      int is_unlinking( void ) const;
      int is_prompting( void ) const;
      int is_from_objmgr( void ) const;
      int success_install( void ) const;

   private:
      int linking_N_unlinking( void );
      int link_dll_mid( void );
      int unlink_dll_mid( void );

      int getAllMethodsFrFile( VNamePool&     the_pool,
                               std::vector< int >& the_legacyPos,
                               std::vector< int >& the_unisonPos ) const;
//      int get_mid_of_same_file( VNamePool& the_pool, int the_pos_in_table[] ) const;
      int insure_install_correct_dll_mid( void );
      int linking_dll_mid( void );

      int unlinking_given_file( void );
      int unlinking_given_mid( void );

      int check_N_update_datalog_mid( evm_FundementalMid* the_mid ) const;
      int open_N_install_mid( void ) const;

      void* open_dll_file( void ) const; // return handle opened
      int close_dll_file( void* the_handle ) const;

      int  install_into_shmem( int the_pos_in_table ) const;
      int  install_mid_into_shmem( evm_FundementalMid* the_mid,
                                   int                 the_index ) const;

      int link_from_config( void );
      int unlink_from_config( void );

      // This depends on the current simulator name and/or username.
      static EV_RefString TEMPDIR4EVSO(bool rmdir = false);

      const char* my_method;
      const char* my_filename;
      link_type   my_link;
      int         my_no_prompt;
      int         my_from_objmgr;
      int         my_success;
      bool        my_resynch;
      bool        my_copyTmpFile;
}; // DLL_Installation */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// The implementation is in /vobs/src/4gl/class/ExternalRef/EVSOExtRef.cxx
bool isDifferentVersion( const char* the_evso,
                         bool        the_subdir_lookup,
                         char        the_id[],
                         bool        the_subdir_ignore = false );

// INLINE DEFINITIONS **********************************************************

inline const char* DLL_Installation::FR_OBJ_MGR( void )
{
   return "FR_OBJ_MGR";
} // DLL_Installation::FR_OBJ_MGR */

//------------------------------------------------------------------------------
inline const char* DLL_Installation::CLOSE_DLL_FILE( void )
{
   return "CLOSE_DLL_FILE";
} // DLL_Installation::CLOSE_DLL_FILE */

//------------------------------------------------------------------------------
inline const char* DLL_Installation::UNLINK_FROM_CONFIG( void )
{
   return "UNLINK_FROM_CONFIG";
} // DLL_Installation::UNLINK_FROM_CONFIG */

//------------------------------------------------------------------------------
inline const char* DLL_Installation::LINK_FROM_CONFIG( void )
{
   return "LINK_FROM_CONFIG";
} // DLL_Installation::LINK_FROM_CONFIG */

//------------------------------------------------------------------------------
inline const char* DLL_Installation::LINK_TYPE_STR( short the_type )
{
   return LINK_TYPE_STR(( link_type )the_type );
} // DLL_Installation::LINK_TYPE_STR */

//------------------------------------------------------------------------------
inline int DLL_Installation::linking_N_unlinking( void )
{
   switch( my_link )
   {
      case LINK:   return link_dll_mid();
      case UNLINK: return unlink_dll_mid();
      default:     break;
   }
   return 0;
} // DLL_Installation::linking_N_unlinking */

//------------------------------------------------------------------------------
inline const char* DLL_Installation::get_method( void ) const
{
   return( my_method ? my_method : "" );
} // DLL_Installation::get_method */

//------------------------------------------------------------------------------
inline const char* DLL_Installation::get_filename( void ) const
{
   return( my_filename ? my_filename : "" );
} // DLL_Installation::get_filename */

//------------------------------------------------------------------------------
inline int DLL_Installation::is_prompting( void ) const
{
   return ( my_no_prompt == 0 );
} // DLL_Installation::is_no_prompting */

//------------------------------------------------------------------------------
inline int DLL_Installation::is_from_objmgr( void ) const
{
   return my_from_objmgr;
} // DLL_Installation::is_from_objmgr */

//------------------------------------------------------------------------------
inline int DLL_Installation::success_install( void ) const
{
   return my_success;
} // DLL_Installation::success_install */

//------------------------------------------------------------------------------

#endif // DLL_INSTALLATION_HXX
