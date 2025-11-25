////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      dll_save_method.cxx
// Created:     Dec 08, 1997
//
// Description: The save mechanism for the dynamic-linked.  Also include those
//              function for the objectManagerTool.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              12/08/97    Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Mid_internal.hxx>

#include <dll_method.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

//------------------------------------------------------------------------------
// RETURNS: non-zero if the symbo given is of type "ApplicationMethods".
// RECEIVE: the_symbol - the base symbol object.
int is_application_method( const BaseSymbol* the_symbol )
{
   if( the_symbol == 0 ) return 0;

   ev_type type = the_symbol->GetType();
   if(( type == EV_MID_TEST_METHOD ) || ( type == EV_MID_DLOG_FORMAT ) ||
      ( type == EV_MID_USER_FUNC ) ||
      ( type == EV_MID_EXT_INTF ))
      return 1;
   return 0;
} // is_application_method */

//------------------------------------------------------------------------------
// RETURNS: String about the condition of the symbol if the symbol is of type
//          "ApplicatioNMethod".  An empty string is returned if the symbol is
//          not of type "ApplicationMethod".
// RECEIVE: the_symbol - the base symbol object.
const char* dynamic_static_method_string( const BaseSymbol* the_symbol )
{
   if( is_application_method( the_symbol ) == 0 ) return "";

   EVO_BaseMid* evo_mid = ( EVO_BaseMid* )the_symbol;
   const char* dll_path = evo_mid->get_dll_path();
   if(( dll_path == 0 ) || ( dll_path[0] == 0 )) return Source_Selection::STATIC_FLAG();

   if(( evo_mid->GetMidPtr() == NULL ))
       return Source_Selection::UNLINKED_FLAG();
   if(!evo_mid->GetExtFileRef() )
       return Source_Selection::STATIC_FLAG();
   return Source_Selection::DYNAMIC_FLAG();
} // dynamic_static_method_string */

//------------------------------------------------------------------------------
// RETURNS: String containing the pathname of the dynamic-linked method if the
//          symbol is dynamic-linked mid.
// RECEIVE: the_symbol - the base symbol object.
const char* dll_method_pathname( const BaseSymbol* the_symbol )
{
   if( is_application_method( the_symbol ) == 0 ) return "";

   EVO_BaseMid* evo_mid = ( EVO_BaseMid* )the_symbol;
   const char* dll_path = evo_mid->get_dll_path();
   if(( dll_path == 0 ) || ( dll_path[0] == 0 )) return "";

   static char buffer[ 256 ];
   strcpy( buffer, dll_path );
   const char* filename = strrchr( buffer, '/' );
   buffer[ strlen( buffer ) - strlen( filename ) ] = 0;
   return buffer;
} // dll_method_pathname */

//------------------------------------------------------------------------------
// RETURNS: String containing the filename of the dynamic-linked method if the
//          symbol is dynamic-linked mid.
// RECEIVE: the_symbol - the base symbol object.
const char* dll_method_filename( const BaseSymbol* the_symbol )
{
   if( is_application_method( the_symbol ) == 0 ) return "";

   EVO_BaseMid* evo_mid = ( EVO_BaseMid* )the_symbol;
   const char* dll_path = evo_mid->get_dll_path();
   if(( dll_path == 0 ) || ( dll_path[0] == 0 )) return "";

   const char* filename = strrchr( dll_path, '/' );
   return ( filename + 1 );
} // dll_method_filename */

