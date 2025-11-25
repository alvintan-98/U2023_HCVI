////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Event_List.hxx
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
//______________________________________________________________________________
//
// Definition for member functions for Event_List class:
//    constructor      creates an event list object.  If no argument is given,
//                     the constructor creates an empty list.  If an argument is
//                     given, that argument must be of type Region_Info; and the
//                     constructor will create one node containing that info, if
//                     and only if that info is an EVENT event.
//
//    destructor       recycles the memory.
//
//    cardinality      returns number of events in the list.
//
//    get              returns ith event in the list, i must be within range.
//                     If i given is out of the range, an empty Region_Info is
//                     returned.
//
//    first            returns the first event in the list, if exists, otherwise
//                     an empty Region_Info is returned.
//
//    last             returns the last event in the list, if exists, otherwise
//                     an empty Region_Info is returned.
//
//    is_member        returns TRUE, if and only if Region_Info given is in the
//                     list.
//
//    is_empty         returns TRUE, if and only if list is empty.
//
//    make_empty       makes the object empty, i.e. destroys the list.
//
//    append           appends the given Region_Info to the tail of the list, if
//                     and only if the Region_Info given is an EVENT event.
//                     Other event is ignored.
//
//    create_iterator  returns newly created iterator corresponding the
//                     Event_List type.  It is more appropriate to do the
//                     following:
//       Intertor_Ptr iterator = object.create_iterator();
//       for( iterator->beginning(); !iterator->at_end(); !iterator->forward() )
//           do something with iterator->current_item();
//
//    operator<<       prints out the event list
//______________________________________________________________________________
//
// Definition for member functions for Event List Iterator class:
//    beginning        moves to the beginning of the event list.
//
//    ending           moves to the ending of the event list.
//
//    beyond_begin     returns TRUE if and only if move beyond the beginning of
//                     the event list.
//
//    at_end           returns TRUE if and only if go beyond the end of the
//                     event list.
//
//    advance          moves n nodes forward, if n is positive.
//                     moves n nodes backward, if n is negative.
//
//    beyond_begin     checks if move beyond the beginning of the event list.
//
//    at_end           checks if go beyond the end of the event list.
//
//    current_item     returns void* for pointing to the current event info.
//                     Don't forget to cast to Region_Info.  If there is no
//                     current event, a null pointer is returned.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/Event_List.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef EVENT_LIST_HXX
#define EVENT_LIST_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <primitives.h>
#include <Profiler/Region_Info.hxx>
#include <Profiler/List_Template.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class Event_Node
// Event node for the linked list.
{
   public:
      Event_Node( const Region_Info& the_info,
                  Event_Node*         the_prev_ptr,
                  Event_Node*         the_next_ptr
                );                         // construct with information
      ~Event_Node( void );

      Event_Node* prev_ptr( void ) const;               // get the prev ptr
      Event_Node* next_ptr( void ) const;               // get the next ptr
      void        set_prev_ptr( Event_Node* the_ptr );  // set the prev ptr
      void        set_next_ptr( Event_Node* the_ptr );  // set the next ptr

      const Region_Info& info( void ) const;            // get the info

   private:
      const Region_Info* my_info;    // event information to be stored
      Event_Node*        my_prev_ptr;// point to event before current event info
      Event_Node*        my_next_ptr;// point to event after current event info
}; // class Event_Node */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class Event_List : public AbstractList
                   // List of EVENT event of the region timer.
{
   public:
      Event_List( void );                        // for null list
      Event_List( const Region_Info& the_info ); // create list with EVENT event
      virtual ~Event_List( void );

      unsigned int cardinality( void ) const;          // num of events in list
      const Region_Info& get( unsigned int the_index ) const; // ith event
      const Region_Info& first( void ) const;                 // get first event
      const Region_Info& last( void ) const;                  // get last event

      boolean is_member( const Region_Info& the_info ) const; // chk for member
      boolean is_empty( void ) const;                  // check for empty object
      void    make_empty( void );                      // make empty object

      boolean append( const Region_Info& the_info );   // append to the tail
      virtual Iterator* create_iterator( void ) const; // iterate event list

   private:
      void destroy( void );                            // destroy the list

      unsigned int my_nodes;        // number of events in the list
      Event_Node*  my_head;         // head of the list
      Event_Node*  my_tail;         // tail of the list

      // For Event List Iterator class only =======================================
      friend class EL_Iterator;

      Event_Node* get_head( void ) const;        // get the head of the list
      Event_Node* get_tail( void ) const;        // get the tail of the list
}; // class Event_List */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class EL_Iterator : public Iterator
                    // Supporting multiple traversals of Event List.
{
   public:
      EL_Iterator( const Event_List* the_list );  // interface to Event List
      virtual ~EL_Iterator( void );

      virtual void beginning( void );     // go to the first node in the list
      virtual void ending( void );        // go to the last node in the list

      virtual void forward( void );       // move forward 1 node
      virtual void backward( void );      // move backward 1 node
      virtual void advance( int the_step );   // move n nodes forward/backward

      virtual boolean beyond_begin( void ) const;  // if go beyond first node
      virtual boolean at_end( void ) const;        // if go after last node

      virtual void* current_item( void ) const;    // get current item

   private:
      const Event_List* my_list;            // event list to be iterated
      int               my_cur_index;       // index point to the current item

      int               my_cur_pos;         // current position
      Event_Node*       my_cur_ptr;         // current pointer

      // number of items in the list at the time when creating this iterator.
      // Due to the list is able to append during the process of iterating, this
      // variable will be imposed as the stop point for the list.  This variable
      // is to ensure that any insertions after the iterator has been created
      // will not interfere with traversal.  The caution must be taken into
      // consideration when removal is possible in the list.
      unsigned int      my_num_items;
}; // class EL_Iterator */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const Event_List& el );
std::ostream& operator<<( std::ostream& os, const Event_List* el );

// INLINE DEFINITIONS **********************************************************

inline Event_Node::Event_Node( const Region_Info&  the_info,
                               Event_Node*         the_prev_ptr,
                               Event_Node*         the_next_ptr
                             )
   : my_info( &the_info ),
     my_prev_ptr( the_prev_ptr ),
     my_next_ptr( the_next_ptr )
{} // Event_Node::Event_Node */

//------------------------------------------------------------------------------
inline Event_Node::~Event_Node( void )
{
   my_info = 0;
} // Event_Node::~Event_Node */

//------------------------------------------------------------------------------
inline Event_Node* Event_Node::prev_ptr( void ) const
{
   return my_prev_ptr;
} // Event_Node::prev_ptr */

//------------------------------------------------------------------------------
inline Event_Node* Event_Node::next_ptr( void ) const
{
   return my_next_ptr;
} // Event_Node::next_ptr */

//------------------------------------------------------------------------------
inline void Event_Node::set_prev_ptr( Event_Node* the_ptr )
{
   my_prev_ptr = the_ptr;
} // Event_Node::set_prev_ptr */

//------------------------------------------------------------------------------
inline void Event_Node::set_next_ptr( Event_Node* the_ptr )
{
   my_next_ptr = the_ptr;
} // Event_Node::set_next_ptr */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline Event_List::Event_List( void )
   : my_nodes( 0 ),
     my_head( 0 ),
     my_tail( 0 )
{} // Event_List::Event_List */

//------------------------------------------------------------------------------

inline Event_List::Event_List( const Region_Info& the_info )
   : my_nodes( 0 ),
     my_head( 0 ),
     my_tail( 0 )
{
   append( the_info );              // appending ri to the list
} // Event_List::Event_List */

//------------------------------------------------------------------------------

inline Event_List::~Event_List( void )
{
   destroy();
} // Event_List::~Event_List */

//------------------------------------------------------------------------------

inline unsigned int Event_List::cardinality( void ) const
{
   return my_nodes;
} // Event_List::cardinality */

//------------------------------------------------------------------------------

inline boolean Event_List::is_empty( void ) const
{
   return (( my_head == 0 ) ? TRUE : FALSE );
} // Event_List::is_empty */


//------------------------------------------------------------------------------

inline Event_Node* Event_List::get_head( void ) const
{
   return my_head;
} // Event_List::get_head */

//------------------------------------------------------------------------------

inline Event_Node* Event_List::get_tail( void ) const
{
   return my_tail;
} // Event_List::get_tail */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


inline EL_Iterator::~EL_Iterator( void )
{
   my_cur_index = -1;
   my_list      = 0;          // since a pointer copier, can't delete
   my_cur_ptr   = 0;
   my_num_items = 0;
   my_cur_pos   = -1;
} // EL_Iterator::~EL_Iterator */

//------------------------------------------------------------------------------

inline void EL_Iterator::beginning( void )
{
   TR_DEBUG4( PROFILER, BIT_30, FALSE, "EL_Iterator::beginning -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_index = 0;
   my_cur_ptr   = my_list->get_head();
   my_cur_pos   = 0;
   TR_DEBUG4( PROFILER, BIT_30, FALSE, "EL_Iterator::beginning -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // EL_Iterator::beginning */

//------------------------------------------------------------------------------

inline void EL_Iterator::ending( void )
{
   TR_DEBUG4( PROFILER, BIT_30, FALSE, "EL_Iterator::ending -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   unsigned int items = my_list->cardinality();
   my_cur_pos = ( items < my_num_items ) ? ( items - 1 ) : ( my_num_items - 1 );
   if( my_cur_ptr )
   {
      for( ; my_cur_index < my_cur_pos; my_cur_index++ )
         my_cur_ptr = my_cur_ptr->next_ptr();
      for( ; my_cur_index > my_cur_pos; my_cur_index-- )
         my_cur_ptr = my_cur_ptr->prev_ptr();
   } // if
   my_cur_index = my_cur_pos;     // to make sure
   TR_DEBUG4( PROFILER, BIT_30, FALSE, "EL_Iterator::ending -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // EL_Iterator::ending */

//------------------------------------------------------------------------------

inline void EL_Iterator::forward( void )
{
   TR_DEBUG4( PROFILER, BIT_30, FALSE, "EL_Iterator::forward -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_pos++;
   if( my_cur_ptr )
   {
      my_cur_ptr = my_cur_ptr->next_ptr();
      my_cur_index++;
   }
   TR_DEBUG4( PROFILER, BIT_30, FALSE, "EL_Iterator::forward -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // EL_Iterator::forward */

//------------------------------------------------------------------------------

inline void EL_Iterator::backward( void )
{
   TR_DEBUG4( PROFILER, BIT_30, FALSE, "EL_Iterator::backward -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_pos--;
   if( my_cur_ptr )
   {
      my_cur_ptr = my_cur_ptr->prev_ptr();
      my_cur_index--;
   }
   TR_DEBUG4( PROFILER, BIT_30, FALSE, "EL_Iterator::backward -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // EL_Iterator::backward */

//------------------------------------------------------------------------------

inline void EL_Iterator::advance( int the_step )
{
   TR_DEBUG5( PROFILER, BIT_30, FALSE, "EL_Iterator::advance %d -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d", the_step,
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_pos = my_cur_pos + the_step;
   if( my_cur_ptr )
   {
      if( the_step > 0 )
         for( int i = 0; i < the_step; i++, my_cur_index++ )
            my_cur_ptr = my_cur_ptr->next_ptr();
      else if( the_step < 0 )
         for( int j = 0; j > the_step; j--, my_cur_index-- )
            my_cur_ptr = my_cur_ptr->prev_ptr();
   } // if
   TR_DEBUG5( PROFILER, BIT_30, FALSE, "EL_Iterator::advance %d -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d", the_step,
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // EL_Iterator::advance */

//------------------------------------------------------------------------------

inline boolean EL_Iterator::beyond_begin( void ) const
{
   return (( my_cur_index < 0 ) ? TRUE : FALSE );
} // EL_Iterator::beyond_begin */

//------------------------------------------------------------------------------

inline boolean EL_Iterator::at_end( void ) const
{
   unsigned int items = my_list->cardinality();
   items     = ( items < my_num_items ) ? items : my_num_items;
   return (( my_cur_index >= (int)items ) ? TRUE : FALSE );
} // EL_Iterator::at_end */

//------------------------------------------------------------------------------

inline void* EL_Iterator::current_item( void ) const
{
   return (( !beyond_begin() && !at_end() )
           ? ( my_cur_ptr ? (void*)( &my_cur_ptr->info() ) : 0 )
           : 0 );
} // EL_Iterator::current_item */

//------------------------------------------------------------------------------

#endif // EVENT_LIST_HXX
