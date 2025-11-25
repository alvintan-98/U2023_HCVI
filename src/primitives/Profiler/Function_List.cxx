////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Function_List.cxx
// Created:     Nov 01, 1996
//
// Description: A list of a region timer EVENT, and ENTRY & EXIT event.
//              It is a double pointer list.  All the ENTRY & EXIT events append
//              to the tail of the list.  All EVENT events are stored in the
//              event list in that function information.  For a pair of ENTRY
//              and EXIT event of a region, i.e. a function measured, that event
//              will be stored in Event info.  This is an insertion list.  No
//              operation for removal.
//              For the function information, the class contains a function and
//              a list of events measured within that function.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              11/01/96    Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Function_List.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
FL_Iterator::FL_Iterator( const Function_List* the_list )
   : my_list( the_list ),
     my_cur_index( 0 ),
     my_cur_pos( 0 ),
     my_cur_ptr( the_list->get_head() ),
     my_num_items( the_list->cardinality() )
{} // FL_Iterator::FL_Iterator */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Function_Info::Function_Info( const Region_Info& the_info )
// PURPOSE: creates a function information from Region_Info if the event is an
//          entrance.
// RECEIVE: the_info - a region timer information.
   : my_events( 0 )
{
   if( the_info.entrance() )
   {
      my_info = &the_info;
      my_time.start( the_info.time() );     // update the time start
   } // if
} // Function_Info::Function_Info */

//------------------------------------------------------------------------------

Function_Info::~Function_Info( void )
// PURPOSE: destroys the function information.
{
   destroy();
} // Function_Info::~Function_Info */

//------------------------------------------------------------------------------

const Region_Info& Function_Info::get_info( void ) const
// RETURNS: get the region information if exists, otherwise an empty Region_Info
//          is returned
{
   static Region_Info item;
   return ( my_info ? *my_info : item );
} // Function_Info::get_info */

//------------------------------------------------------------------------------

Function_Info& Function_Info::operator=( const Function_Info& the_info )
// PURPOSE: does the assignment.
// RECEIVE: the_info - function information to be assigned.
{
   if(this == &the_info)
       return *this;
   if( this != &the_info )
      my_info = the_info.my_info;
   return *this;
} // Function_Info::opeartor= */

//------------------------------------------------------------------------------

boolean Function_Info::operator==( const Function_Info& the_info ) const
// RETURNS: TRUE if and only if the info of *this and fi is the same.
// RECEIVE: the_info - function information to be checked against.
{
   return (( get_info() == the_info.get_info() ) ? TRUE : FALSE );
} // Function_Info::operator== */

//------------------------------------------------------------------------------

boolean Function_Info::append( const Region_Info& the_info )
// RETURNS: TRUE if and only if the Region_Info given is added to the function
//          info or appended to the event list.
// RECEIVE: the_info - a region timer information.
{
   if( my_info->is_empty() ) return FALSE;
   if( the_info.exit() )                    // an EXIT event of function
   {
      // Want to set the EXIT event, make sure the last info and ri are the
      // same.  Since the RT_List is a sequential event array, the EXIT event
      // given is always correponded to the last info in the function list.  If
      // the last info and ri aren't the same, the EXIT event is not recorded.
      if( get_info() != the_info ) return FALSE;
      my_time.stop( ( the_info.time() ).get_start() );
      if (my_info)
      {
         const_cast<Region_Info*>(my_info)->calculate_stats(the_info); // calculate PUT stats
          const_cast<Region_Info*>(my_info)->set_instrument(the_info.instrument()); // copy instrument field from the exit event
      }
   }

   if( the_info.event() )                   // an EVENT event of function
   {
      if( my_events == 0 ) my_events = new Event_List;
      return my_events->append( the_info );
   }

   return TRUE;
} // Function_Info::append */

//------------------------------------------------------------------------------

void Function_Info::destroy( void )
// PURPOSE: destroys the event list in the function.
{
   if( my_events ) delete my_events;
   my_events = 0;
} // Function_Info::destroy */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Function_Info& the_info )
// PURPOSE: prints out the function information and all the EVENT events.
// RECEIVE: os       - output stream where the function list is to be shown.
//          the_info - a function information.
{
   if( the_info.is_empty() ) return os;
   ( the_info.get_info() ).show_as_level( os, the_info.time() );
   if( the_info.get_events() != 0 ) os << the_info.get_events();
   return os;
} // overload operator<< for Function_Info */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Function_Info* the_info )
// PURPOSE: prints out the function information and all the EVENT events.
// RECEIVE: os       - output stream where the function list is to be shown.
//          the_info - a function information.
{
   if( the_info == 0 ) return os;
   return operator<<( os, *the_info );
} // overload operator<< for Function_Info */

//------------------------------------------------------------------------------

boolean Function_List::append( const Region_Info& the_info )
// RETURNS: TRUE, if and only if, able to append the given Region_Info to the
//          tail of the list and the Region_Info given is an ENTRY event.
//          TRUE, if and only if, an EXIT or EVENT event is being appended to
//          tail's info.
// RECEIVE: the_info - region timer information to be appended to the function
//                     list. 
{
   TR_DEBUG0( PROFILER, BIT_12, FALSE, "Function_List::append -- Beginning\n" );

   if( the_info.unknown() ) return FALSE;  // no info 
   TR_DEBUG7( PROFILER, BIT_12, FALSE, "Function_List::append - Info given\n"
              " ==> %20s %20s %4d %12.5f %12.5f %10s 0x%x", the_info.dscp(),
              the_info.file(), the_info.line(), the_info.time().get_stamp(),
              the_info.time().get_start(), the_info.type(), the_info.object() );

   if( my_head == 0 )                          // no head, i.e. no list
   {
      TR_DEBUG3( PROFILER, BIT_12, FALSE, "Function_List::append - no head\n"
                 " ==> Used: %2d;  Head: 0x%x;  Tail: 0x%x",
                 my_nodes, my_head, my_tail );
      if( !the_info.entrance() ) return FALSE;

      my_head = new Function_Node( the_info, 0, 0 );
      EV_ASSERT0( my_head, "Unable to create the head of ENTRY/EXIT list" );
      my_tail = my_head;
      my_nodes = 1;                         // one more node is created
      TR_DEBUG3( PROFILER, BIT_12, FALSE, "Function_List::append - create head"
                 "\n ==> Used: %2d;  Head: 0x%x;  Tail: 0x%x",
                 my_nodes, my_head, my_tail );
      return TRUE;
   } // if no list yet

   if( the_info.entrance() )        // an ENTRY event, create new node
   {
      TR_DEBUG3( PROFILER, BIT_12, FALSE,
                 "Function_List::append - entrance event\n"
                 " ==> Used: %2d;  Head: 0x%x;  Tail: 0x%x",
                 my_nodes, my_head, my_tail );
      my_tail->set_next_ptr( new Function_Node( the_info, my_tail, 0 ));
      EV_ASSERT0( my_tail->next_ptr(), "Unable to create another ENTRY/EXIT node" );
      my_tail = my_tail->next_ptr();
      my_nodes++;                              // one more node is created
      TR_DEBUG3( PROFILER, BIT_12, FALSE,
                 "Function_List::append - adding to tail\n"
                 " ==> Used: %2d;  Head: 0x%x;  Tail: 0x%x",
                 my_nodes, my_head, my_tail );
      return TRUE;
   } // if it is ENTER

   TR_DEBUG7( PROFILER, BIT_12, FALSE,
              "Function_List::append - befoer modifying tail\n"
              " ==> %20s %20s %4d %12.5f %12.5f %12.5f 0x%x",
              ( my_tail->info() ).dscp(), ( my_tail->info() ).file(),
              ( my_tail->info() ).line(), ( my_tail->info() ).time().get_stamp(),
              ( my_tail->info() ).time().get_start(),
              ( my_tail->info() ).time().get_stop(), ( my_tail->info() ).object() );

   boolean result = my_tail->append( the_info );
   TR_DEBUG7( PROFILER, BIT_12, FALSE,
              "Function_List::append - after modifying tail\n"
              " ==> %20s %20s %4d %12.5f %12.5f %12.5f 0x%x",
              ( my_tail->info() ).dscp(), ( my_tail->info() ).file(),
              ( my_tail->info() ).line(), ( my_tail->info() ).time().get_stamp(),
              ( my_tail->info() ).time().get_start(),
              ( my_tail->info() ).time().get_stop(), ( my_tail->info() ).object() );
   return result;
} // Function_List::append */

//------------------------------------------------------------------------------

Iterator* Function_List::create_iterator( void ) const
// PURPOSE: creates an iterator interface to the function list.
{ 
   return new FL_Iterator( this );
} // Function_List::create_iterator */

//------------------------------------------------------------------------------

void Function_List::destroy( void )
// PURPOSE: destroy the whole list.
{
   while( my_head )
   {
      Function_Node* killed = my_head;              // node to be recycled
      my_head               = my_head->next_ptr();
      if( killed ) delete killed;
   } // while
   my_head = my_tail = 0;
   my_nodes = 0;
} // Function_List::destroy */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Function_List& the_list )
// PURPOSE: prints out the list of Function_List information.
// RECEIVE: os       - output stream where the function list is to be shown.
//          the_list - a list of function information.
{
   if( the_list.is_empty() ) return os;

   Iterator_Ptr it( the_list.create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
      os << ( Function_Info* )it->current_item();
   return os;
} // overload operator<< for Function_List */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Function_List* the_list )
// PURPOSE: prints out the list of Function_List information.
// RECEIVE: os       - output stream where the function list is to be shown.
//          the_list - a list of function information.
{
   if( the_list == 0 ) return os;
   return operator<<( os, *the_list );
} // overload operator<< for Function_List */

//==============================================================================

