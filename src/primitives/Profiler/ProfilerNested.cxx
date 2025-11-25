////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerNested.cxx
// Created:     Feb 22, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/22/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Function_Level.hxx>
#include "ProfilerNested.hxx"

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

ProfilerNested::ProfilerNested( const Function_Info* the_info,
                                const char*          the_name,
                                unsigned             the_level )
   : my_level( the_level ),
     my_name( the_name ),
     my_info( the_info )
{}

//------------------------------------------------------------------------------
ProfilerNested::~ProfilerNested( void )
{
   my_level = 0;
   my_name  = NULL;
   my_info  = NULL;
}

//------------------------------------------------------------------------------
bool ProfilerNested::showNestedLvl( ostream& os, bool the_from ) const
{
   if(( my_info == NULL ) || ( my_info->is_empty() )) return false;
   bool rst = nestedDisplay( os, the_from, my_info->time(), my_info->get_info() );

   const Event_List* list = my_info->get_events();
   if( list == NULL ) return rst;

   Iterator_Ptr it( list->create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
   {
      const Region_Info* info = ( const Region_Info* )it->current_item();
      if( info )
         if( nestedDisplay( os, the_from, info->time(), *info )) rst = false;
   }

   return rst;
}

//==============================================================================
