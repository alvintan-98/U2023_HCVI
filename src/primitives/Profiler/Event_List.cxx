////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Event_List.cxx
// Created:     Oct 31, 1996
//
// Description: A list of a region timer EVENT, excluding ENTRY and EXIT event.
//              It is a double pointer list.  All the EVENT events append to the
//              tail of the list.  This is an insertion list.  No operation for
//              removal.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              10/31/96    Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Event_List.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

const Region_Info& Event_Node::info( void ) const
// RETURNS: get the info if one exists, otherwise an empty Region_Info is
//          returned.
{
   static Region_Info item;
   return ( my_info ? *my_info : item );
} // Event_Node::info */





//------------------------------------------------------------------------------

boolean Event_List::append( const Region_Info& the_info )
// PURPOSE: appends the given Region_Info to the tail of the list, if and only
//          if the Region_Info given is an EVENT event.  Other event is ignored.
// RECEIVE: the_info - region timer information to be appended in the event
//                     list. 
{
   TR_DEBUG0( PROFILER, BIT_13, FALSE, "Event_List::append -- Beginning\n" );

   if( !the_info.event() ) return FALSE; // no info or not an event
   TR_DEBUG7( PROFILER, BIT_13, FALSE, "Event_List::append - Info given\n"
              " ==> %20s %20s %4d %12.5f %12.5f %10s 0x%x", the_info.dscp(),
              the_info.file(), the_info.line(), the_info.time().get_stamp(),
              the_info.time().get_start(), the_info.type(), the_info.object() );

   if( my_head == 0 )                             // no head, i.e. no list
   {
      TR_DEBUG3( PROFILER, BIT_13, FALSE, "Event_List::append - no head\n"
                 " ==> Used: %2d;  Head: 0x%x;  Tail: 0x%x",
                 my_nodes, my_head, my_tail );
      my_head = new Event_Node( the_info, 0, 0 );
      EV_ASSERT0( my_head, "Unable to create the head of EVENT list" );
      my_tail = my_head;
   } // if
   else
   {
      TR_DEBUG3( PROFILER, BIT_13, FALSE, "Event_List::append - append tail\n"
                 " ==> Used: %2d;  Head: 0x%x;  Tail: 0x%x",
                 my_nodes, my_head, my_tail );
      my_tail->set_next_ptr( new Event_Node( the_info, my_tail, 0 ));
      EV_ASSERT0( my_tail->next_ptr(), "Unable to create another EVENT node" );
      my_tail       = my_tail->next_ptr();
   } // else

   my_nodes++;                            // one more node is created

   TR_DEBUG3( PROFILER, BIT_13, FALSE, "Event_List::append - after adding info"
              "\n ==> Used: %2d;  Head: 0x%x;  Tail: 0x%x",
              my_nodes, my_head, my_tail );
   return TRUE;
} // Event_List::append */

//------------------------------------------------------------------------------

Iterator* Event_List::create_iterator( void ) const
// PURPOSE: creates newly iterator interface to event list.
{
   return new EL_Iterator( this );
} // Event_List::create_iterator */

//------------------------------------------------------------------------------

void Event_List::destroy( void )
// PURPOSE: destroy the whole list.
{
   while( my_head )
   {
      Event_Node* killed = my_head;                 // node to be recycled
      my_head            = my_head->next_ptr();
      if( killed ) delete killed;
   } // while
   my_head  = my_tail = 0;
   my_nodes = 0;
} // Event_List::destroy */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Event_List& the_info )
// PURPOSE: prints out the Region_Info list
// RECEIVE: os       - output stream where the event list is to be shown.
//          the_info - a list of region timer EVENT information.
{
   if( the_info.is_empty() ) return os;

   Iterator_Ptr it( the_info.create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
      (( Region_Info* )it->current_item() )->show_as_level( os );
   return os;
} // overload operator<< for Event_List */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Event_List* the_info )
// PURPOSE: prints out the Region_Info list
// RECEIVE: os       - output stream where the event list is to be shown.
//          the_info - a list of region timer EVENT information.
{
   if( the_info == 0 ) return os;
   return operator<<( os, *the_info );
} // overload operator<< for Event_List */

//------------------------------------------------------------------------------
//Moved this method from Event_List.hxx to prevent the Warning from WS6.2

EL_Iterator::EL_Iterator( const Event_List* the_list )
   : my_list( the_list ),
     my_cur_index( 0 ),
     my_cur_pos( 0 ),
     my_cur_ptr( the_list->get_head() ),
     my_num_items( the_list->cardinality() )
{} // EL_Iterator::EL_Iterator */

//==============================================================================

