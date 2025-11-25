////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Multi_Str.cxx
// Created:     Jul 31, 2002
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/31/02  rst  Initial implementation by rajanee
//              08/28/02  jt.  Add GetSafeString
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Multi_Str.hxx>

// CONSTANT DECLARATION ********************************************************

const ev_multi_str ev_multi_str::NIL;

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
ev_multi_str::ev_multi_str( void )
{} // ev_multi_str::ev_multi_str */

//------------------------------------------------------------------------------
ev_multi_str::ev_multi_str( const ev_multi_str& the_array )
{
   operator=( the_array );
} // ev_multi_str::ev_multi_str */

//------------------------------------------------------------------------------
ev_multi_str::~ev_multi_str( void )
{} // ev_multi_str::~ev_multi_str */

//------------------------------------------------------------------------------
ev_multi_str& ev_multi_str::operator=( const ev_multi_str& the_array )
{
   for( int ii = 1; ii <= ev_MaxSite; ii++ )
      my_strings[ii] = the_array[ii];

   return( *this );
} // ev_multi_str::operator= */

//------------------------------------------------------------------------------
ev_multi_str& ev_multi_str::operator=( const char* the_str )
{
   for( int ii = 1; ii <= ev_MaxSite; ii++ )
      my_strings[ii] = the_str;

   return( *this );
} // ev_multi_str::operator= */

//------------------------------------------------------------------------------
EV_String& ev_multi_str::operator[]( ev_SiteNumber the_site )
{
   static EV_String AString;
   return( (( 1 <= the_site ) && ( the_site <= ev_MaxSite ))
	   ? my_strings[the_site]
	   : AString );
} // ev_multi_str::operator[] */

//------------------------------------------------------------------------------
const EV_String& ev_multi_str::operator[]( ev_SiteNumber the_site ) const
{
   static EV_String AString;
   return( (( 1 <= the_site ) && ( the_site <= ev_MaxSite ))
	   ? my_strings[the_site]
	   : AString );
} // ev_multi_str::operator[] */

//------------------------------------------------------------------------------
const EV_String& ev_multi_str::GetValue( ev_SiteNumber the_site ) const
{
   static EV_String AString;
   return( (( 1 <= the_site ) && ( the_site <= ev_MaxSite ))
	   ? my_strings[the_site]
	   : AString );
} // ev_multi_str::GetValue */

//------------------------------------------------------------------------------
const char* ev_multi_str::GetString( ev_SiteNumber the_site ) const
{
   return( (( 1 <= the_site ) && ( the_site <= ev_MaxSite ))
	   ? my_strings[the_site].getString()
	   : NULL );
} // ev_multi_str::GetString */
   
//------------------------------------------------------------------------------
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) 
#include <TestProg.hxx>
void ev_multi_str::LoadedSitesDebugDump( FILE* the_file, unsigned int ) const
{
   int max_site = EV_CURTP->GetLoadedSites().GetMaxSite();
   fprintf( the_file, "MultiValue:LoadedSites = %d\n", max_site );
   for( ev_SiteNumber ii = 1; ii <= max_site; ii++ )
      fprintf( the_file, "\tSite %2d: %s\n", ii,
	       my_strings[ii].getSafeString() );
} // ev_multi_str::LoadedSitesDebugDump */
#endif

//==============================================================================
