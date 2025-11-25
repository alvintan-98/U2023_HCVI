////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVSOToBeInstalled.hxx
// Created:     Mar 20, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/03/20       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/ExternalRef/EVSOToBeInstalled.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVSOTOBEINSTALLED_HXX)
#define EVSOTOBEINSTALLED_HXX

#include "pointer_base.hxx"

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class BaseSymbol;

class EVSOToBeInstalled
{
   public:
      EVSOToBeInstalled( void )
         : my_evso(),
           my_extref( NULL ),
           my_installed( 0 )
      {}

      EVSOToBeInstalled( const EV_RefString& the_evso,
                         BaseSymbol*         the_extref )
         : my_evso( the_evso ),
           my_extref( the_extref ),
           my_installed( 0 )
      {}

      ~EVSOToBeInstalled( void ) { my_extref = NULL; }

      const char* evso_filename( void ) const { return my_evso.getSafeString(); }
      const char* evso_name( void ) const;
      const EV_RefString& evso( void ) const { return my_evso; }
      BaseSymbol* extref( void ) const { return my_extref; }

      void installed( void ) { my_installed = 1; }
      int  is_installed( void ) const { return my_installed; }

      static void addLibrary( const char* the_lib, BaseSymbol* the_extref );

      static int loadAllLibraries(bool defaultOnly);
      static void addEVSOLoadingErrorMsg( const EV_RefString& the_filename );

      static void clearAll(); // added for unit test

   private:
      EV_RefString my_evso;
      BaseSymbol*  my_extref;
      int          my_installed;

      static PointerKeeper<EVSOToBeInstalled> my_evso4Loading;

      int check2SeeIfInstalled(bool updateAppLib);
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // EVSOTOBEINSTALLED_HXX
