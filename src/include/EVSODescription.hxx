////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVSODescription.hxx
// Created:     Jul 08, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/07/08       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/dll_method/dll_description.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVSODESCRIPTION_HXX)
#define EVSODESCRIPTION_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <sm_chrptr.hxx>
#include <SM_String.hxx>
#include <SMemArray.hxx>
#include <EV_AryBase.hxx>
#include "mtplib/ev_iostream.hxx"
#include <BaseSharedObject.hxx>
#include <pointer_typedefs.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class EVSODescription : public BaseSharedObject
{
   public:
      EVSODescription( const char* the_filename = 0 );
      EVSODescription( const EVSODescription& the_descriptor );
      ~EVSODescription( void );

      int         total_methods( void ) const;
      const char* get_dll_filename( void ) const;
      const char* get_dll_tempname( void ) const;

      bool using_tempname( void ) const
      { return( my_dll_tempname.IsNull() ? false : true ); }

      const char*  get_method_filename( int the_index ) const;
      SM_RefString get_method_filenameString( int the_index ) const;

      const char*  get_method_name( int the_index ) const;
      SM_RefString get_method_nameString( int the_index ) const;

      ev_type     get_method_type( int the_index ) const;

      int        is_method_installed( const char* the_name ) const;
      int        is_method_installed( int the_index ) const;

      void adding_dll_filename( const char* the_filename );
      void adding_method( const char* the_name, const char* the_source,
                          int         the_installed = 0 );
      void adding_method( const SM_RefString& the_name,
                          const SM_RefString& the_source,
                          ev_type             the_type,
                          bool                the_install );

      void        saved_dll_filename( int         the_save = 0,
                                      const char* the_path_as_in_eva = 0 );
      void        saved_dll_filename( BaseSymbol* the_extref );
      int         is_dll_filename_saved( void ) const;
      const char* dll_eva_pathname( void ) const;

      void adding_handle_address( void*        the_address,
                                  const char* the_tempname = NULL );
      void* get_handle_address( void ) const;

      void updating_installed_method( void );
      void DebugDump( FILE* the_os = stderr, int the_indent = 0 ) const;

      void        SetExternalRef( BaseSymbol* the_ptr );
      BaseSymbol* GetExternalRef( void ) const;

      // In the case of enumeration type, please use EV_NOTHING as it types.
      // When there is not type associate, EV_BEGIN_TYPES is used instead.

   private:
      inline int validate_position( int the_index ) const;
      int method_position( const SM_RefString& the_name ) const;
      void adding_dll_tempname( const char* the_filename );

      void updateApplicationLibrary( bool the_remove = true );

      sm_chrptr      my_dll_fullname;   // the full-path name of .evso
      sm_chrptr      my_path_as_in_eva; // the path as shown in .eva
      int            my_saved_in_eva;   // integer indicating to be saved
      void*          my_handle_address; // address of evso handle
      sm_chrptr      my_dll_tempname;   // temporary evso filename
      BaseSymbolPtr  my_extref;         // For OP, use EVO_ExternalRef

      struct MethodInfo
      {
            MethodInfo( const char* the_name   = NULL,
                        const char* the_source = NULL,
                        bool       the_install = false )
               : my_method( the_name ),
                 my_source( the_source ),
                 my_type( EV_BEGIN_TYPES ),
                 my_install( the_install )
            {}

            MethodInfo( const SM_RefString& the_name )
               : my_method( the_name ),
                 my_source(),
                 my_type( EV_BEGIN_TYPES ),
                 my_install( false )
            {}

            MethodInfo( const SM_RefString& the_name,
                        const SM_RefString& the_source,
                        bool                the_install = false )
               : my_method( the_name ),
                 my_source( the_source ),
                 my_type( EV_BEGIN_TYPES ),
                 my_install( the_install )
            {}

            ~MethodInfo( void ) {}

            MethodInfo( const MethodInfo& the_mth )
               : my_method( the_mth.my_method ),
                 my_source( the_mth.my_source ),
                 my_type( the_mth.my_type ),
                 my_install( the_mth.my_install )
            {}

            MethodInfo& operator=( const MethodInfo& the_mth )
            {
               my_method  = the_mth.my_method;
               my_source  = the_mth.my_source;
               my_type    = the_mth.my_type;
               my_install = the_mth.my_install;
               return *this;
            }

            bool operator==( const MethodInfo& the_mth ) const
            {
               return( my_method == the_mth.my_method );
            }

            void DebugDump( FILE* the_os, unsigned the_pos,
                            bool the_title ) const;

            SM_RefString my_method;
            SM_RefString my_source;
            ev_type      my_type;
            bool         my_install;
      };

      EV_AryBase<SMemArray, MethodInfo> my_methods;
}; // class EVSODescription */

// FUNCTION & PROCEUDRE DECLARATION ********************************************
std::ostream& operator<<( std::ostream& os, const EVSODescription& the_descriptor );
std::ostream& operator<<( std::ostream& os, const EVSODescription* the_descriptor );

// INLINE DEFINITIONS **********************************************************
inline const char* EVSODescription::get_dll_filename( void ) const
{
   return( my_dll_fullname.GetStringSafe() );
} // EVSODescription::get_dll_filename */

//------------------------------------------------------------------------------
inline const char* EVSODescription::get_dll_tempname( void ) const
{
   return( my_dll_tempname.GetStringSafe() );
} // EVSODescription::get_dll_tempname */

//------------------------------------------------------------------------------
inline const char* EVSODescription::get_method_filename( int the_index ) const
{
   return( get_method_filenameString( the_index ).getSafeString() );
} // EVSODescription::get_method_filename */

//------------------------------------------------------------------------------
inline const char* EVSODescription::get_method_name( int the_index ) const
{
   return( get_method_nameString( the_index ).getSafeString() );
} // EVSODescription::get_method_name */

//------------------------------------------------------------------------------
inline int EVSODescription::is_method_installed( const char* the_name ) const
{
   return( is_method_installed( method_position( the_name )));
} // EVSODescription::is_method_installed */

//------------------------------------------------------------------------------
/*inline const IntArray& EVSODescription::get_method_installed( void ) const
{
   return my_installed;
} // EVSODescription::get_method_installed */

//------------------------------------------------------------------------------
inline int EVSODescription::is_dll_filename_saved( void ) const
{
   return my_saved_in_eva;
} // EVSODescription::is_dll_filename_saved */

//------------------------------------------------------------------------------
inline const char* EVSODescription::dll_eva_pathname( void ) const
{
   return my_path_as_in_eva.GetStringSafe();
} // EVSODescription::dll_eva_pathname */

//------------------------------------------------------------------------------
inline void EVSODescription::adding_handle_address( void*        the_address,
                                                    const char* the_tempname )
{
   my_handle_address = the_address;
   adding_dll_tempname( the_tempname );
} // EVSODescription::adding_handle_addres */

//------------------------------------------------------------------------------
inline void* EVSODescription::get_handle_address( void ) const
{
   return my_handle_address;
} // EVSODescription::get_handle_address */

//------------------------------------------------------------------------------
inline int EVSODescription::validate_position( int the_index ) const
{
   return(( 0 <= the_index ) && ( the_index < total_methods() ));
} // EVSODescription::validate_position */

//------------------------------------------------------------------------------

#endif // EVSODESCRIPTION_HXX
