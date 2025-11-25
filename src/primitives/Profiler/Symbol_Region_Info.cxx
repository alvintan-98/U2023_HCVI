////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Symbol_Region_Info.cxx
// Created:     Jun 19, 1997
//
// Description: Region information for storing base symbol object.  This class
//              is derived from Region_Info.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              06/19/97    Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Symbol_Region_Info.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
void Symbol_Region_Info::set_nameNid( void )
{
   // The actual code for setting name and id is in RI_nameNid.cxx
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const Symbol_Region_Info& the_info )
// PURPOSE: prints out the Symbol_Region_Info information.
// RECEIVE: os       - output stream where the region timer information is to be
//                     shown.
//          the_info - base symbol region timer information.
// OUTPUT:  as of Symbol_Region_Info::show_as_list() by supplying the
//          description.
{
   if( the_info.is_empty() ) return os;
   if( !ProfilerControl::withinTimeFrame( the_info.time() )) return os;

   the_info.show_as_list( os, the_info.get_full_dscp() );
   return os;
} // overload operator<< for Symbol_Region_Info */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const Symbol_Region_Info* the_info )
// PURPOSE: prints out the Symbol_Region_Info information.
// RECEIVE: os       - output stream where the region timer information is to be
//                     shown.
//          the_info - base symbol region timer information.
// OUTPUT:  as of Symbol_Region_Info::show_as_list() by supplying the
//          description.
{
   if( the_info == 0 ) return os;
   return operator<<( os, *the_info );
} // overload operator<< for Symbol_Region_Info */

//==============================================================================
