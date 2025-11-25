////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      RT_List.cxx
// Created:     Oct 29, 1996
//
// Description: A list of a region timer EVENT, ENTRY, and EXIT event.
//              It is a double pointer list.  All the events append to the tail
//              of the list.  This is an insertion list.  No operation for
//              removal, except for reset.  This list keeps track of event as it
//              occurs.  In addition, the first element in the list is always an
//              ENTRY event.  Since there must be exactly one instance of
//              RT_List class, the constructor is protected and hence, member
//              function instance() is provided.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              10/29/96    Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <primitives.h>
#include <Profiler/RT_List.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
bool RT_Node::updateNameNId( void )
{
   for( unsigned ii = 0; ii < total_usage(); ii++ )
      my_info[ii].set_nameNid();
   return true;
}

//------------------------------------------------------------------------------
const Region_Info& RT_Node::operator[]( unsigned int the_index ) const
// RETURNS: the ith item in the Node if within the range.  Otherwise an empty
//          Region_Info is returned.
// RECEIVS: the_index - integer indicating the position.   
{
   if( the_index < total_usage() )
      return my_info[ the_index ];
   static Region_Info item;
   return item;
} // RT_Node::operator[] */

//------------------------------------------------------------------------------

const Region_Info& RT_Node::get_info( unsigned int the_index ) const
// RETURNS: the ith item in the Node if within the range.  Otherwise an empty
//          Region_Info is returned.
// RECEIVS: the_index - integer indicating the position.   
{
   return ( operator[]( the_index ));
} // RT_Node::get_info */

//------------------------------------------------------------------------------

Region_Info& RT_Node::next_available_slot( void )
// RETURNS: the next available slot.  No check occurs here.  The client needs to
//          check it before calling this member function.
// POSTCON: the value my_total_usage is incremented indicating one more slot is
//          being filled.
{
   return my_info[ my_total_usage++ ];
} // RT_Node::next_available_slot */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

RT_Iterator::RT_Iterator( const RT_List* the_list )
   : my_list( the_list ),
     my_cur_index( 0 ),
     my_cur_pos( 0 ),
     my_cur_ptr( the_list->get_head() ),
     my_num_items( the_list->cardinality() )
{} // RT_Iterator::RT_Iterator */
 
//------------------------------------------------------------------------------
RT_List::RT_List( unsigned int the_size )
   : my_nodes_used( 1 ),
     my_nodes_create( 1 ),
     my_max_events( the_size ),
     my_head( new RT_Node ),
     my_tail( NULL )
{
   EV_ASSERT0( my_head, "Unable to create the head of Region Timer list" );
   my_tail = my_head;
} // RT_List::RT_List */

//------------------------------------------------------------------------------

const Region_Info& RT_List::first( void ) const
// RETURNS: the first event in the list, if exists, otherwise an empty
//          Region_Info is returned. 
{
   static Region_Info item;          // auxiliary item for the item not found
   if( my_head == 0 ) return item;      // no list of items
   if( my_head->total_usage() > 0 ) return (( *my_head )[ 0 ]);
   return item;                             // no items
} // RT_List::first */

//------------------------------------------------------------------------------

const Region_Info& RT_List::last( void ) const
// RETURNS: the last event in the list, if exists, otherwise an empty
//          Region_Info is returned. 
{
   static Region_Info item;           // auxiliary item for the item not found
   RT_Node* tmp = tail_node();           
   if( tmp == 0 ) return item;        // no tail item
   if( tmp->total_usage() > 0 ) return (( *tmp )[ tmp->total_usage() - 1 ]);
   return item;                  // tail is pointed to head, no item in the list
} // RT_List::last */


//------------------------------------------------------------------------------

boolean RT_List::is_empty( void ) const
// RETURNS: TRUE, if and only if the list has no item.
{
   if( my_head == 0 ) return TRUE;
   if( num_nodes_used() > 1 ) return FALSE;             // more than one node
   
   // here nodes_used is 1, check that item in the head node is none.
   return (( my_head->total_usage() <= 0 ) ? TRUE : FALSE );
} // RT_List::is_empty */

//------------------------------------------------------------------------------

void RT_List::reset( void )
// PURPOSE: reset the tail pointer to the beginning.  No deletion occurs in this
//          function.  Reset the number of nodes used and item used in each
//          node.  Reset the start_region_timer as well.
{
   TR_DEBUG5( PROFILER, BIT_0, FALSE, "RT_List::reset - Before Reset\n"
              " ==> %2d %2d %5d 0x%x 0x%x", num_nodes_used(),
              num_nodes_create(), cardinality(), get_head(), get_tail() );

   my_nodes_used = 1;
   for( RT_Node* tmp = my_head; tmp != 0; tmp = tmp->next_ptr() )
      tmp->reset_total_usage();
   my_tail = my_head;

   TR_DEBUG5( PROFILER, BIT_0, FALSE, "RT_List::reset - After Reset\n"
              " ==> %2d %2d %5d 0x%x 0x%x", num_nodes_used(),
              num_nodes_create(), cardinality(), get_head(), get_tail() );
} // RT_List::reset */

//------------------------------------------------------------------------------
bool RT_List::updateNameNId( void )
{
   for( RT_Node* tmp = my_head; tmp; tmp = tmp->next_ptr() )
      tmp->updateNameNId();
   return true;
}

//------------------------------------------------------------------------------
Region_Info& RT_List::next_available_slot( void )
// RETURNS: get the next available slot in the list.
{
   if( my_tail->total_usage() >= MAX_REGION_STORAGE )
   {
      if( num_nodes_create() <= num_nodes_used() )
      {
         my_nodes_create++;              // increment the nodes created
         RT_Node* ptr = new RT_Node( my_tail, 0 );
         EV_ASSERT0( ptr, "Unable to create another Region TImer node" );
         my_tail->set_next_ptr( ptr );
      } // if nodes created <= nodes used

      my_nodes_used++;                   // increment the nodes used
      my_tail = my_tail->next_ptr();     // get the next node
   } // if tail node is full
   return my_tail->next_available_slot();
} // RT_List::next_available_slot */

//------------------------------------------------------------------------------

Iterator* RT_List::create_iterator( void ) const
// PURPOSE: creates an iterator interface to the event list.
{
   return new RT_Iterator( this );
} // RT_List::create_iterator */


//------------------------------------------------------------------------------

RT_Node* RT_List::tail_node( void ) const
// RETURNS: the pointer where the last item is in the list.
{
   if( my_head == 0 ) return 0;
   RT_Node* node_tail = my_tail;             // start from the end 
   if( my_tail == 0 ) node_tail = my_head;   // no tail, so start from beginning

   // move to the next node if there is an item in the node and next node is not
   // null.  Continue until one of the condition is fail.
   while(( node_tail->total_usage() > 0 ) && ( node_tail->next_ptr() != 0 ))
      node_tail = node_tail->next_ptr();

   // Since there is no item in the node, move to the previous node if node is
   // not null and there is no item in the node.  Continue until one of the
   // condition is fail.
   if( node_tail->total_usage() <= 0 )
      while( node_tail && ( node_tail->total_usage() <= 0 ) &&
             ( node_tail->prev_ptr() != 0 ))
         node_tail = node_tail->prev_ptr();
   return node_tail;
} // RT_List::tail_node */

//------------------------------------------------------------------------------

void RT_List::destroy( void )
// PURPOSE: destroy the whole list.
{
   while( my_head )
   {
      RT_Node* killed = my_head;                    // node to be recycled
      my_head         = my_head->next_ptr();
      if( killed ) delete killed;
   } // while
   my_head = my_tail = 0;
   my_nodes_used = my_nodes_create = 0;
} // RT_List::destroy */

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const RT_List& the_list )
// PURPOSE: prints out the region timer information.
// RECEIVE: os       - output stream where the event list is to be shown.
//          the_list - a list of region timer information.
{
   if( the_list.is_empty() ) return os;
   
   header_for_sequence( os );
   Iterator_Ptr it( the_list.create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
      os << (( Region_Info* )it->current_item() );
   return os;
} // overload operator<< for RT_List */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const RT_List* the_list )
// PURPOSE: prints out the region timer information.
// RECEIVE: os       - output stream where the event list is to be shown.
//          the_list - a list of region timer information.
{
   if( the_list == 0 ) return os;
   return operator<<( os, *the_list );
} // overload operator<< for RT_List */

//==============================================================================
