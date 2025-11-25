////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      dll_description.hxx
// Created:     Feb 11, 1999
//
// Description: This is a list of all opened dynamic-linked library.  The array
//              is listed in the order of the opened library.  GUI needs this
//              information, and any changes to this need to be discussed with
//              GUI group.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/11/99  rst  Initial implementation by rajanee
//              07/07/08  rst  changes to the member data.  Instead of 3 arrays
//                             of information (name, source, install), the class
//                             will holds an array of struct with 4 member
//                             (name, source, type, and install).
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/dll_method/dll_description.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(DLL_DESCRIPTION_HXX)
#define DLL_DESCRIPTION_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <mtplib/ev_iostream.hxx>
#include <stdio.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <symtab.hxx>
#include <sm_chrptr.hxx>
#include <PrimitiveArrays.hxx>
#include <ShmptrNamePool.hxx>
#include <array_typedefs.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class BaseSharedObject;
class EVSODescription;

class EVSODscp_List : public BaseSharedObject
{
   public:
      EVSODscp_List( void );
      ~EVSODscp_List( void );

      int         total_dll_filename( void ) const;
      int         pos_dll_filename( const char* the_filename ) const;
      int         pos_dll_handle( const void* the_handle ) const;

      int         adding_dll_filename( const char* the_filename );

      int         removing_dll_filename( const char* the_filename );
      int         removing_dll_filename( int the_dll_position );

      int         saved_dll_filename( const char* the_filename,
                                      int         the_save,
                                      const char* the_path_as_in_eva = 0 );
      int         saved_dll_filename( int         the_dll_position,
                                      int         the_save,
                                      const char* the_path_as_in_eva = 0 );
      int         saved_dll_filename( const char* the_filename,
                                      BaseSymbol* the_extref );
      int         saved_dll_filename( int         the_dll_position,
                                      BaseSymbol* the_extref );

      const char* dll_filename( int the_dll_position ) const;
      const char* dll_eva_pathname( const char* the_filename ) const;
      const char* dll_eva_pathname( int the_dll_position ) const;

      const char* dll_tempname( const char* the_filename ) const;
      const char* dll_tempname( int the_dll_position ) const;
      bool        using_tempname( const char* the_filename ) const;
      bool        using_tempname( int the_dll_position ) const;

      int         is_dll_filename_saved( const char* the_filename ) const;
      int         is_dll_filename_saved( int the_dll_position ) const;
      int         total_dll_saved( void ) const;

      BaseSymbol* GetExternalRef_4_dll( const char* the_filename ) const;
      BaseSymbol* GetExternalRef_4_dll( int the_index ) const;

      const ShmptrNamePool* all_dll_filenames( void ) const;

      void        updating_installed_method( void );

      EVSODescription* get_evso_dscp( const char* the_filename );
      EVSODescription* get_evso_dscp( int the_dll_position );
      const EVSODescription* get_evso_dscp( const char* the_filename ) const;
      const EVSODescription* get_evso_dscp( int the_dll_position ) const;

      void DebugDump( FILE* the_os = stderr, int the_indent = 0 ) const;

   private:
      inline int  validate_dll_position( int the_dll_position ) const;
      int  total_dscp( void ) const;
      int  validate_dscp_position( int the_dll_position ) const;
      void destroy( int the_dll_position );

      ShmptrNamePool                   my_evso;
      EVSODescriptionArray             my_list;
}; // class EVSODscp_List */

// FUNCTION & PROCEUDRE DECLARATION ********************************************
std::ostream& operator<<( std::ostream& os, const EVSODscp_List& the_descriptor );
std::ostream& operator<<( std::ostream& os, const EVSODscp_List* the_descriptor );

// INLINE DEFINITIONS **********************************************************
inline int EVSODscp_List::total_dll_filename( void ) const
{
   return( my_evso.NumNames() );
} // EVSODscp_List::total_dll_filename */

//------------------------------------------------------------------------------
inline int EVSODscp_List::pos_dll_filename( const char* the_filename ) const
{
   return( my_evso.FindName( the_filename ));
} // EVSODscp_List::pos_dll_filename */

//------------------------------------------------------------------------------
inline int EVSODscp_List::removing_dll_filename( const char* the_filename )
{
   return removing_dll_filename( pos_dll_filename( the_filename ));
} // EVSODscp_List::removing_dll_filename */

//------------------------------------------------------------------------------
inline int EVSODscp_List::saved_dll_filename( const char* the_filename,
                                              int         the_save,
                                              const char* the_path_as_in_eva )
{
   return saved_dll_filename( pos_dll_filename( the_filename ), the_save,
                              the_path_as_in_eva );
} // EVSODscp_List::saved_dll_filename */

//------------------------------------------------------------------------------
inline int EVSODscp_List::saved_dll_filename( const char* the_filename,
                                              BaseSymbol* the_extref )
{
   return saved_dll_filename( pos_dll_filename( the_filename ), the_extref );
} // EVSODscp_List::saved_dll_filename */

//------------------------------------------------------------------------------
inline const char* EVSODscp_List::dll_eva_pathname( const char* the_filename ) const
{
   return dll_eva_pathname( pos_dll_filename( the_filename ));
} // EVSODscp_List::dll_eva_pathname */

//------------------------------------------------------------------------------
inline const char* EVSODscp_List::dll_tempname( const char* the_filename ) const
{
   return( dll_tempname( pos_dll_filename( the_filename )));
} // EVSODscp_List::dll_tempname */

//------------------------------------------------------------------------------
inline bool EVSODscp_List::using_tempname( const char* the_filename ) const
{
   return( using_tempname( pos_dll_filename( the_filename )));
} // EVSODscp_List::using_tempname */

//------------------------------------------------------------------------------
inline int EVSODscp_List::is_dll_filename_saved( const char* the_filename ) const
{
   return is_dll_filename_saved( pos_dll_filename( the_filename ));
} // EVSODscp_List::is_dll_filename_saved */

//------------------------------------------------------------------------------
inline BaseSymbol* EVSODscp_List::GetExternalRef_4_dll( const char* the_filename ) const
{
   return GetExternalRef_4_dll( pos_dll_filename( the_filename ));
} // EVSODscp_List::GetExternalRef_4_dll */

//------------------------------------------------------------------------------
inline const ShmptrNamePool* EVSODscp_List::all_dll_filenames( void ) const
{
   return &my_evso;
} // EVSODscp_List::all_dll_filenames */

//------------------------------------------------------------------------------
inline EVSODescription* EVSODscp_List::get_evso_dscp( const char* the_filename )
{
   return get_evso_dscp( pos_dll_filename( the_filename ));
} // EVSODscp_List::get_evso_dscp */

//------------------------------------------------------------------------------
inline const EVSODescription* EVSODscp_List::get_evso_dscp( const char* the_filename ) const
{
   return get_evso_dscp( pos_dll_filename( the_filename ));
} // EVSODscp_List::get_evso_dscp */

//------------------------------------------------------------------------------
inline int EVSODscp_List::validate_dll_position( int the_dll_position ) const
{
   return(( 0 <= the_dll_position ) && ( the_dll_position < total_dll_filename() ));
} // EVSODscp_List::validate_dll_position */

//------------------------------------------------------------------------------
inline int EVSODscp_List::total_dscp( void ) const
{
   return( my_list.LargestDefined() + 1 );
} // EVSODscp_List::total_dscp */

//------------------------------------------------------------------------------
inline int EVSODscp_List::validate_dscp_position( int the_dll_position ) const
{
   return(( 0 <= the_dll_position ) && ( the_dll_position < total_dscp() ));
} // EVSODscp_List::validate_dscp_position */

//------------------------------------------------------------------------------

#endif // DLL_DESCRIPTION_HXX
