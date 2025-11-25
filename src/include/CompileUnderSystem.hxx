////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      CompileUnderSystem.hxx
// Created:     Aug 17, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/17/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/dll_method/CompileUnderSystem.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(COMPILEUNDERSYSTEM_HXX)
#define COMPILEUNDERSYSTEM_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class CompileUnderSystem
{
   public:
      enum SystemEnum
      {
         NONE         = 0x000,
         USER_DEFINED = 0x001,
         SPARC        = 0x002,
         X86          = 0x004,
         ALL_SYS      = ( X86 | SPARC ),
         ALL_ENUMS    = ( ALL_SYS | USER_DEFINED )
      };

      CompileUnderSystem( void )
         : my_status( 0x0 ),
           my_subdir()
      {}
      CompileUnderSystem( const CompileUnderSystem& the_status )
         : my_status( the_status.my_status ),
           my_subdir( the_status.my_subdir )
      {}
      CompileUnderSystem( unsigned            the_status,
                          const EV_RefString& the_subdir = "" )
         : my_status( the_status ),
           my_subdir( the_subdir )
      {}

      ~CompileUnderSystem( void ) { my_status = 0x0; }

      bool operator==( const CompileUnderSystem& the_status ) const
      {
         return bool(( my_status == the_status.my_status ) &&
                     ( my_subdir == the_status.my_subdir ));
      }

      const CompileUnderSystem& operator=( const CompileUnderSystem& the_status )
      {
         my_status = the_status.my_status;
         my_subdir = the_status.my_subdir;
         return ( *this );
      }

      CompileUnderSystem operator+( const CompileUnderSystem& the_status ) const
      {
         return( CompileUnderSystem( my_status | the_status.my_status ));
      }

      CompileUnderSystem operator-( const CompileUnderSystem& the_status ) const
      {
         return( CompileUnderSystem( my_status & ( ~the_status.my_status )));
      }

      const CompileUnderSystem& operator+=( const CompileUnderSystem& the_status )
      {
         my_status |= the_status.my_status;
         return ( *this );
      }

      const CompileUnderSystem& operator-=( const CompileUnderSystem& the_status )
      {
         my_status &= ( ~the_status.my_status );
         return ( *this );
      }

      bool isNoSystem( void ) const { return bool( my_status <= NONE ); }
      bool isAllSystem( void ) const { return bool( my_status >= ALL_SYS ); }
      bool isUserDefined( void ) const { return isSystemSet( USER_DEFINED ); }
      bool isSystemSpecific( void ) const
      {
         return bool(( NONE < my_status ) && ( my_status < ALL_SYS ));
      }

      bool isSystemSet( const CompileUnderSystem& the_status ) const
      {
         return bool(( my_status & the_status.my_status ) == the_status.my_status );
      }

      bool isSystemSet( SystemEnum the_status ) const
      {
         return bool( unsigned( my_status & the_status ) == unsigned( the_status ));
      }

      operator const unsigned( void ) const { return my_status; }
      EV_RefString archName( void ) const;
      EV_RefString userDefinedArch( void ) const { return my_subdir; }
      EV_RefString archNameReplacement( const char* the_path ) const;

      static const EV_RefString SystemName( SystemEnum the_enum );
      static const EV_RefString SystemName( const CompileUnderSystem& the_status )
      { return SystemName( SystemEnum( the_status.my_status )); }

      static CompileUnderSystem SystemSubdirLookup( const char* the_name );
      static const EV_RefString SystemSubdir( SystemEnum the_enum );

      static const EV_RefString SystemSubdir( const CompileUnderSystem& the_status )
      { return SystemSubdir( SystemEnum( the_status.my_status )); }

      static const char* TargetExtension( SystemEnum the_enum );
      static const char* TargetExtension( const CompileUnderSystem& the_status )
      { return TargetExtension( SystemEnum( the_status.my_status )); }

      static const char* LinkerOption4Compiler( SystemEnum the_enum );
      static const char* LinkerOption4Compiler( const CompileUnderSystem& the_status )
      { return LinkerOption4Compiler( SystemEnum( the_status.my_status )); }

      static const EV_RefString CurSystemSubdir( void )
      { return SystemSubdir( SystemEnum( my_curSys.my_status )); }

      static CompileUnderSystem CurrentSystem( void ) { return my_curSys; }

      static bool SameSystem( const CompileUnderSystem& the_status )
      { return the_status.isSystemSet( my_curSys ); }

      static const EV_RefString ArchNameEnv( void ) { return my_archName; }
      static bool isUnifiedBuild( const char* the_path );
      static bool isUnifiedBuild( const EV_RefString& the_path );

   private:
      unsigned     my_status;
      EV_RefString my_subdir;  // what is the system subdir look like

      static EV_RefString        my_archName;
      static EV_RefString        my_x86Legacy;
      static CompileUnderSystem  my_curSys;
};

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class CUSIterator
{
   public:
      CUSIterator( void )
         : my_loop( 0x2 ),
           my_ctrl( CompileUnderSystem::ALL_SYS ) {}

      ~CUSIterator( void ) { my_loop = my_ctrl = 0x0; }

      CompileUnderSystem next( void );
      CompileUnderSystem curr( void ) const { return CompileUnderSystem( my_loop ); }
      bool               more( void ) const { return my_ctrl; }

   private:
      unsigned my_loop;
      unsigned my_ctrl;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************
// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // COMPILEUNDERSYSTEM_HXX
