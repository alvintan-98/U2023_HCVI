////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Multi_Str.hxx
// Created:     Jul 31, 2002
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/31/02  rst  Initial implementation by rajanee
//              08/28/02  jt.  Add GetSafeString
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/MultiSite/Multi_Str.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(MULTI_STR_HXX)
#define MULTI_STR_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "Multisite.hxx"
#include "EV_String.hxx"
#include "VMemString.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class ev_multi_str
{
   public:
      static const ev_multi_str NIL;

      ev_multi_str( void );
      ev_multi_str( const ev_multi_str& the_array );

      ~ev_multi_str( void );

      ev_multi_str& operator=( const ev_multi_str& the_array );

      // added for open platform digital syntax
      ev_multi_str& operator=( const char* the_str );

      EV_String& operator[]( ev_SiteNumber the_stie );
      const EV_String& operator[]( ev_SiteNumber the_site ) const;

      const EV_String& GetValue( ev_SiteNumber the_site ) const;
      const char*      GetString( ev_SiteNumber the_site ) const;
      
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_EV_TOOLS) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_ART)
      void LoadedSitesDebugDump( FILE*           the_file   = stderr,
				 unsigned int    the_indent = 0 ) const;
#endif

   private:
      EV_String my_strings[ ev_MaxSite+1 ];
};


// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // MULTI_STR_HXX
