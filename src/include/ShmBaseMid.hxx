////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ShmBaseMid.hxx
// Created:     Apr 26, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/26       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/ShmBaseMid.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SHMBASEMID_HXX)
#define SHMBASEMID_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <SM_String.hxx>
#include <pointer_typedefs.hxx>

#include "symtab.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class ShmBaseMid : public BaseSymbol
{
   public:
      ShmBaseMid( const char* the_name, ev_type the_type,
                  const char* the_specialStr = NULL )
         : BaseSymbol( the_name, the_type, the_specialStr ),
           my_link_status( 0 ),
           my_dll_path(),
           my_application()
      {}
      ShmBaseMid( ev_type the_type )
         : BaseSymbol( the_type ),
           my_link_status( 0 ),
           my_dll_path(),
           my_application()
      {}

      ~ShmBaseMid( void ) {}

      const char*  get_dll_path( void ) const { return my_dll_path.getSafeString(); }
      SM_RefString getDllPath( void ) const { return my_dll_path; }

      void set_dll_path( const char* the_path ) { my_dll_path = the_path; }
      void set_dll_path( const SM_RefString& the_path ) { my_dll_path = the_path; }
      int  linking_status( void ) const { return my_link_status; }
      void link_method( void )      { my_link_status = 1; }
      void unlink_method( void )    { my_link_status = -1; }
      void done_link_method( void ) { my_link_status = 0; }

      const BaseSymbol* get_application( void ) const { return my_application.dref(); }
      BaseSymbol* get_application( void ) { return my_application.dref(); }

      void set_application( const BaseSymbol* the_ptr )
      {
         if( the_ptr )
            my_application = *the_ptr;
         else
            my_application.SetNull();
      }

      void DebugDump( FILE* the_file = stderr, int the_indent = 0,
                      const char* /*the_str*/ = NULL) const
      {
         const BaseSymbol* sym = get_application();
         fprintf( the_file, "%sLinkStatus<%d>, Path<%s>, Application<%p,%s>\n",
                  Indent( the_indent ), my_link_status,
                  my_dll_path.getSafeString(),
                  sym,
                  ( sym ? ev_GetTypeStr( sym->GetType() ) : "" ));
      }

   private:
      int           my_link_status;  // when unlink, -1; newly link, 1
      SM_RefString  my_dll_path;
      BaseSymbolPtr my_application;  // the appl lib associated with
};


// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // SHMBASEMID_HXX
