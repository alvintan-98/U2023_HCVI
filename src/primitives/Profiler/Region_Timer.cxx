////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Region_Timer.cxx
// Created:     Oct 30, 1996
//
// Description: The class, Region_Timer, provides the user with a way of
//              analyzing the performance of their program.  At run-time, a very
//              large array is filled with timer values and pointers to Region
//              Timer Information objects.  This very large array is RT_List
//              object called event.  The array, event, can be reset for
//              re-analyzing the performance.  When resetting, the information
//              in the array is wiped out.  Hence, unable to retrieve it.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              10/30/96    Initial implementation by rajanee
//______________________________________________________________________________
//
// NOTES:       The class, Region_Timer, never copies the string.  Just do the
//              pointer copier.  A caution must be taken in implementing this
//              class. 
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Region_Timer.hxx>
#include <Profiler/RT_List.hxx>
#include <Profiler/Symbol_Region_Info.hxx>
#include <Profiler/Etic_Region_Info.hxx>
#include <Profiler/Expr_Region_Info.hxx>
#include <Profiler/String_Region_Info.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

const int  DSCP_WIDTH = 40;       // description field in region timer
const int  FILE_WIDTH = 30;       // filename field in region timer
const int  LINE_WIDTH =  5;       // line number field in region timer

// GLOBAL VARIABLE DECLARATION *************************************************

//------------------------------------------------------------------------------
void Region_Timer::add_an_event_to_list( bool the_entry, const char* the_comment )
// PURPOSE: add either an ENTER or EXIT event the the region timer list.
// RECEIVE: the_entry - bool indicating whether to add an ENTER or not.
// NOTES:   No deletion for the info when using placement new.  The destructor
//          of the list that supplies the buffer will recycle the memory.
{
   // If PUT is enabled, but we are not within the collection area (Whole Program start and end),
   // do not collect the event
   if( ProfilerControl::PUTControl::enabled() && !ProfilerControl::PUTControl::collect_data() )
      return;
   RT_List* rtList = ProfilerControl::RegionTimer( my_end_user );
   if( rtList == NULL ) return;

   Region_Info*                 info = NULL;
   double                       time = ev_GetTime();      // get stamp time
   Region_Info::event_enum entryType = Region_Info::EXIT;
   if( the_entry )         entryType = Region_Info::ENTER;
   if( the_comment )      my_comment = the_comment;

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
} // Region_Timer::add_an_event_to_list */

//------------------------------------------------------------------------------
void Region_Timer::add_event_event_to_list( const char* the_description,
                                            const char* the_filename,
                                            int         the_linenumber,
                                            unsigned    the_end_user )
// PURPOSE: add an EVENT event the the region timer list.
// RECEIVE: the_description - the description to be added.
//          the_filename    - the filename to be added.
//          the_linenumber  - the linenumber to be added.
// NOTES:   No deletion for the info when using placement new.  The destructor
//          of the list that supplies the buffer will recycle the memory.
{
   RT_List* rtList = ProfilerControl::RegionTimer( the_end_user );
   if( rtList == NULL ) return;

   double       time = ev_GetTime();            // get stamp time
   Region_Info* info = NULL;

   switch( my_tag )
   {
      case UNKNOWN:
      {
         info = new( &( rtList->next_available_slot() ))
            Region_Info( the_description,
                         the_filename,
                         the_linenumber,
                         Region_Info::EVENT,
                         my_object,
                         my_instance_number,
                         my_comment,
                         the_end_user );
      }
      break;

      case SYMBOL:
      {
         info = new( &( rtList->next_available_slot() ))
            Symbol_Region_Info( the_description,
                                the_filename,
                                the_linenumber,
                                Region_Info::EVENT,
                                ( BaseSymbol* )my_object,
                                my_instance_number,
                                my_comment,
                                the_end_user );
      }
      break;

      case ETIC:
      {
         info = new( &( rtList->next_available_slot() ))
            Etic_Region_Info( the_description,
                              the_filename,
                              the_linenumber,
                              Region_Info::EVENT,
                              ( EVe_BaseEtic* )my_object,
                              my_instance_number,
                              my_comment,
                              the_end_user );
      }
      break;

      case EXPR:
      {
         info = new( &( rtList->next_available_slot() ))
            Expr_Region_Info( the_description,
                              the_filename,
                              the_linenumber,
                              Region_Info::EVENT,
                              ( Expr* )my_object,
                              my_instance_number,
                              my_comment,
                              the_end_user );
      }
      break;

      case STRING:
      {
         info = new( &( rtList->next_available_slot() ))
            String_Region_Info( the_description,
                                the_filename,
                                the_linenumber,
                                Region_Info::EVENT,
                                my_comment,
                                my_instance_number,
                                the_end_user );
      }
      break;
   } // switch

   info->start( time );
} // Region_Timer::add_event_event_to_list */

// FUNCTION & PROCEDURE IMPLEMENTATION *****************************************

ostream& operator<<( ostream& os, const Region_Timer& the_info )
// PURPOSE: prints out the region information.
// RECEIVE: os       - output stream where the region timer is to be shown.
//          the_info - region timer.
{
   if( the_info.is_empty() ) return os << endl;
   os.setf( ios::left );

   os << setw( DSCP_WIDTH ) << the_info.dscp()
      << setw( FILE_WIDTH ) << the_info.file()
      << setw( LINE_WIDTH ) << the_info.line();

   if( ProfilerControl::isEnabled() )
   {
      os << "Region timer is enabled" << endl;
   }
   else
   {
      os << "Region timer is disabled" << endl;
   }
   os.unsetf( ios::left );
   return os;
} // overload opertor<< for Region Timer */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Region_Timer* the_info )
// PURPOSE: prints out the region information.
// RECEIVE: os       - output stream where the region timer is to be shown.
//          the_info - region timer.
{
   if( the_info == 0 ) return os << endl;
   return operator<<( os, *the_info );
} // overload operator<< for Region Timer */


bool Region_Timer::isSameThread()
{
	static pthread_t first = pthread_self();

	return pthread_equal(pthread_self(), first);
}


//==============================================================================
