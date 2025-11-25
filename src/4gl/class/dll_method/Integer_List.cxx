////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Integer_List.cxx
// Created:     Nov 03, 1997
//
// Description: A list of integer and unsigned integer.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              11/03/97    Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************


// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Integer_List.hxx>

using namespace std;


// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

Integer_Node::Integer_Node( int           the_value,
                            Integer_Node* the_prev_ptr,
                            Integer_Node* the_next_ptr )
   : my_integer( the_value ),
     my_prev_ptr( the_prev_ptr ),
     my_next_ptr( the_next_ptr )
{
   if( the_prev_ptr ) the_prev_ptr->set_next_ptr( this );
   if( the_next_ptr ) the_next_ptr->set_prev_ptr( this );
} // Integer_Node::Integer_Node */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
UnsignedInt_Node::UnsignedInt_Node( unsigned int      the_value,
                                    UnsignedInt_Node* the_prev_ptr,
                                    UnsignedInt_Node* the_next_ptr )
   : my_integer( the_value ),
     my_prev_ptr( the_prev_ptr ),
     my_next_ptr( the_next_ptr )
{
   if( the_prev_ptr ) the_prev_ptr->set_next_ptr( this );
   if( the_next_ptr ) the_next_ptr->set_prev_ptr( this );
} // UnsignedInt_Node::UnsignedInt_Node */


//------------------------------------------------------------------------------
Iterator* Integer_List::create_iterator( void ) const
{
   return new Integer_Iterator( this );
} // Integer_List::create_iterator */

//------------------------------------------------------------------------------
// PURPOSE: To recycle the list and set to an empty state.
void Integer_List::destroy( void )
{
   while( my_head )
   {
      Integer_Node* killed = my_head;
      my_head              = my_head->next_ptr();
      if( killed ) delete killed;
   }

   my_head = my_tail = 0;
   my_curr = my_prev = 0;
   my_total_nodes    = 0;
} // Integer_List::destroy */


//------------------------------------------------------------------------------
Iterator* UnsignedInt_List::create_iterator( void ) const
{
   return new UnsignedInt_Iterator( this );
} // UnsignedInt_List::create_iterator */

//------------------------------------------------------------------------------
// PURPOSE: To recycle the list and set to an empty state.
void UnsignedInt_List::destroy( void )
{
   while( my_head )
   {
      UnsignedInt_Node* killed = my_head;
      my_head                  = my_head->next_ptr();
      if( killed ) delete killed;
   }

   my_head = my_tail = 0;
   my_curr = my_prev = 0;
   my_total_nodes    = 0;
} // UnsignedInt_List::destroy */

//==============================================================================

ostream& operator<<( ostream& os, const Integer_List& the_list )
{
   if( the_list.is_empty() ) return os;

   Iterator_Ptr it( the_list.create_iterator() );
   os << (( Integer_Node* )it->current_item())->value();
   for( it->forward(); !it->at_end(); it->forward() )
      os << ", " << (( Integer_Node* )it->current_item())->value();
   return os;
} // overload operator<< for Integer_List */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const Integer_List* the_list )
{
   if( the_list == 0 ) return os;
   return operator<<( os, *the_list );
} // overload operator<< for Integer_List */

//==============================================================================

ostream& operator<<( ostream& os, const UnsignedInt_List& the_list )
{
   if( the_list.is_empty() ) return os;

   Iterator_Ptr it( the_list.create_iterator() );
      os << (( UnsignedInt_Node* )it->current_item())->value();
   for( it->forward(); !it->at_end(); it->forward() )
      os << ", " << (( UnsignedInt_Node* )it->current_item())->value();
   return os;
} // overload operator<< for UnsignedInt_List */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const UnsignedInt_List* the_list )
{
   if( the_list == 0 ) return os;
   return operator<<( os, *the_list );
} // overload operator<< for UnsignedInt_List */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Integer_Iterator::Integer_Iterator( const Integer_List* the_list )
   : my_cur_index( 0 ),
     my_list( the_list ),
     my_num_items( the_list->cardinality() ),
     my_cur_ptr( the_list->get_head() ),
     my_cur_pos( 0 )
{} // Integer_Iterator::Integer_Iterator */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
UnsignedInt_Iterator::UnsignedInt_Iterator( const UnsignedInt_List* the_list )
   : my_cur_index( 0 ),
     my_list( the_list ),
     my_num_items( the_list->cardinality() ),
     my_cur_ptr( the_list->get_head() ),
     my_cur_pos( 0 )
{} // UnsignedInt_Iterator::UnsignedInt_Iterator */

