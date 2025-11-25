////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerTimer.cxx
// Created:     Feb 28, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/28/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <stdlib.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/ProfilerTimer.hxx>
#include <Profiler/RT_List.hxx>

#include <Profiler/Etic_Region_Info.hxx>
#include <Profiler/Expr_Region_Info.hxx>
#include <Profiler/String_Region_Info.hxx>
#include <Profiler/Symbol_Region_Info.hxx>


    #include "cosmlib/thread_support/Mutex.h"	  // SPR_161155
    using namespace LTXC;
    Cosmos::Mutex      _mutex;
    
// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

bool ProfilerTimer::my_unique_enable_flag = false;
bool ProfilerTimer::my_enable_instrument_collection = false;
EV_RefString ProfilerTimer::my_globalInstrumentList;

bool IsEnableMCLSet()
{
   return getenv("LTXC_PROFILE_MCL") != 0;
}
bool ProfilerTimer::my_enable_profile_mcl = IsEnableMCLSet();

namespace LTXC
{
    __thread bool bProfilerTimerEnabled = false;
}

//------------------------------------------------------------------------------
void ProfilerTimer::add_an_event_to_list( bool        the_entry,
                                          const char* the_comment,
                                          bool        the_id_given,
                                          int         the_id )
// PURPOSE: add either an ENTER or EXIT event the the region timer list.
// RECEIVE: the_entry - bool indicating whether to add an ENTER or not.
// NOTES:   No deletion for the info when using placement new.  The destructor
//          of the list that supplies the buffer will recycle the memory.
{
  	   Cosmos::Mutex::Lock lockit(_mutex);	  // SPR_161155 01Mar2016 
	   
   if( !ProfilerControl::isEnabled() ) return;
   // If PUT is enabled, but we are not within the collection area (Whole Program start and end),
   // do not collect the event
   if( ProfilerControl::PUTControl::enabled() && !ProfilerControl::PUTControl::collect_data() )
      return;

   RT_List* rtList = ProfilerControl::RegionTimer( my_end_user );
   if( rtList == NULL ) return;

   if( the_entry ) my_instance_number = ProfilerControl::updateInstanceNumber();
   if( my_instance_number <= 0 ) return;

   Region_Info*                 info = NULL;
   double                       time = ev_GetTime();      // get stamp time
   Region_Info::event_enum entryType = Region_Info::EXIT;
   if( the_entry )         entryType = Region_Info::ENTER;
   if( the_comment )
   {
      EV_String str( the_comment );
      if( the_id_given ) str.concatSprintf( " - Phase %d", the_id );
      my_comment = strdup( str );
   }

   // If we are on the first PUT run or if PUT is disabled
   if( ProfilerControl::PUTControl::current_runs() == 0 )
   {
      switch( my_tag )
      {
         case UNKNOWN:
         {
            info = new( &( rtList->next_available_slot() ))
               Region_Info( my_description,
                            my_filename,
                            my_linenumber,
                            entryType,
                            my_object,
                            my_instance_number,
                            my_comment,
                            my_end_user );
         }
         break;

         case SYMBOL:
         {
            info = new( &( rtList->next_available_slot() ))
               Symbol_Region_Info( my_description,
                                   my_filename,
                                   my_linenumber,
                                   entryType,
                                   ( BaseSymbol* )my_object,
                                   my_instance_number,
                                   my_comment,
                                   my_end_user );
         }
         break;

         case ETIC:
         {
            info = new( &( rtList->next_available_slot() ))
               Etic_Region_Info( my_description,
                                 my_filename,
                                 my_linenumber,
                                 entryType,
                                 ( EVe_BaseEtic* )my_object,
                                 my_instance_number,
                                 my_comment,
                                 my_end_user );
         }
         break;

         case EXPR:
         {
            info = new( &( rtList->next_available_slot() ))
               Expr_Region_Info( my_description,
                                 my_filename,
                                 my_linenumber,
                                 entryType,
                                 ( Expr* )my_object,
                                 my_instance_number,
                                 my_comment,
                                 my_end_user );
         }
         break;

         case STRING:
         {
            info = new( &( rtList->next_available_slot() ))
               String_Region_Info( my_description,
                                   my_filename,
                                   my_linenumber,
                                   entryType,
                                   my_comment,
                                   my_instance_number,
                                   my_end_user );
         }
         break;
      } // switch

      info->start( time );
   }
   else
   {
      ProfilerControl::PUTControl::insert_event(time,
                                                my_description,
                                                my_filename,
                                                my_linenumber,
                                                my_comment);
   }

   if( my_comment && !the_entry )
   {
      free( my_comment );
      my_comment = NULL;
   }
} // ProfilerTimer::add_an_event_to_list */


//==============================================================================
