////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Expr_Region_Info.cxx
// Created:     Jun 24, 1997
//
// Description: Region information for storing expression object.  This class is
//              derived from Region_Info.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              06/24/97    Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Expr_Region_Info.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

void Expr_Region_Info::set_nameNid( void )
{
   // The actual code for setting name and id is in RI_nameNid.cxx
}

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Expr_Region_Info& the_info )
// PURPOSE: prints out the Expr_Region_Info information.
// RECEIVE: os       - output stream where the region timer information is to be
//                     shown.
//          the_info - base etic region timer information.
// OUTPUT:  as of Expr_Region_Info::show_as_list() by supplying the
//          description.
{
   if( the_info.is_empty() ) return os;
   if( !ProfilerControl::withinTimeFrame( the_info.time() )) return os;

   the_info.show_as_list( os, the_info.get_full_dscp() );
   return os;
} // overload operator<< for Expr_Region_Info */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const Expr_Region_Info* the_info )
// PURPOSE: prints out the Expr_Region_Info information.
// RECEIVE: os       - output stream where the region timer information is to be
//                     shown.
//          the_info - base etic region timer information.
// OUTPUT:  as of Expr_Region_Info::show_as_list() by supplying the
//          description.
{
   if( the_info == 0 ) return os;
   return operator<<( os, *the_info );
} // overload operator<< for Expr_Region_Info */

//==============================================================================
