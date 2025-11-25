////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Function_List.hxx
// Created:     Nov 01, 1996
//
// Description: A list of a region timer EVENT, and ENTRY & EXIT event.
//              It is a double pointer list.  All the ENTRY & EXIT events append
//              to the tail of the list.  All EVENT events are stored in the
//              event list in that function information.  For a pair of ENTRY
//              and EXIT event of a region, i.e. a function measured, that event
//              will be stored in Region info.  This is an insertion list.  No
//              operation for removal.
//              For the function information, the class contains a function and
//              a list of events measured within that function.
//
// History:     Date      INIT  Comments
//              --------  ----  ------------------------------------------------
//              11/01/96   RST  Initial implementation by rajanee
//              02/10/98   RST  LTXtr15172 -- adding member function for
//                              accessing total number of events in
//                              Function_Info.
//______________________________________________________________________________
//
// Definition for member function for Function_Info class:
//    constructor      creates a Function_Info object.  If no argument is given,
//                     an empty is created.  If an argument of type Region_Info
//                     is given, the constructor will create an object
//                     containing that info, if and only if the info is an ENTRY
//                     event.
//
//    destructor       destroys the function's event list.
//
//    operator=        does the function information assignment only, not the
//                     event list, FOR NOW.
//
//    operator==       checks for equality on the function information, not the
//                     event list, FOR NOW.
//
//    operator!=       checks for inequality.
//
//    is_empty         returns TRUE if the function information is empty, not
//                     the event list since the EVENT event can be appended to
//                     the list if info is not empty.
//
//    append           adds time stop to the function information if Region_Info
//                     given is an EXIT event and both function info and
//                     region timer info are the same; or appends the EVENT
//                     Region_Info given to the event list, if info is not
//                     empty.
//
//    get_info         returns the function information.
//
//    get_events       returns the EVENT event list.
//
//    cardinality      returns the num of events in EVENTS list.
//
//    dscp             returns the description of the region information.
//
//    file             returns the filename of the region informaiton.
//
//    line             returns the line number.
//
//    time             returns the time.
//
//    instance_number  returns the instance number.
//
//    object           returns the base symbol object.
//
//    operator <<      prints out the Function_Info information.
//______________________________________________________________________________
//
// Definition for member functions for Function_List class:
//    constructor      creates a Function_List object.  If no argument is given,
//                     an empty is created.  If an argument of type Region_Info
//                     is given, the constructor will create one node containing
//                     that info, if and only if the info is an ENTRY event.
//
//    destructor       recycles the memory.
//
//    cardinality      returns number of functions in the list.
//
//    get              returns ith function in the list, i must be within range.
//                     If i given is out of the range, an empty Function_Info is
//                     returned.
//
//    first            returns the first function in the list, if exists,
//                     otherwise an empty Function_Info is returned.
//
//    last             returns the last function in the list, if exists,
//                     otherwise an empty Function_Info is returned.
//
//    is_member        returns TRUE, if and only if Function_Info given is in
//                     the list.
//
//    is_empty         returns TRUE, if and only if list is empty.
//
//    make_empty       makes the object empty, i.e. destroys the list.
//
//    append           appends the given Region_Info to the tail of the list, if
//                     and only if the Region_Info given is of ENTRY event.
//                     Other event is being added to tail's information.
//
//    create_iterator  returns newly created iterator corresponding the
//                     Function_List type.  It is more appropriate to do the
//                     following:
//       Intertor_Ptr iterator = object.create_iterator();
//       for( iterator->beginning(); !iterator->at_end(); !iterator->forward() )
//           do something with iterator->current_item();
//
//    operator<<       prints out the function list
//______________________________________________________________________________
//
// Definition for member functions for Function List Iterator class:
//    beginning        moves to the beginning of the function list.
//
//    ending           moves to the ending of the function list.
//
//    forward          moves one node forward.
//
//    backward         moves one node backward.
//
//    advance          moves n nodes forward, if n is positive.
//                     moves n nodes backward, if n is negative.
//
//    beyond_begin     returns TRUE if and only if move beyond the beginning of
//                     the function list.
//
//    at_end           returns TRUE if and only if go beyond the end of the
//                     function list.
//
//    current_item     returns void* for pointing to the current function info.
//                     Don't forget to cast to Function_Info.  If there is no
//                     current event, a null pointer is returned.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/Function_List.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef FUNCTION_LIST_HXX
#define FUNCTION_LIST_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Event_List.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class Function_Info
// A function information and a list of EVENT events occured within that
// function.  Both ENTRY and EXIT events of a same function are stored as one
// region timer with start and stop time.
{
   public:
      Function_Info( void );                    // empty info
      Function_Info( const Region_Info& the_info );   // create info
      ~Function_Info( void );

      Function_Info& operator=( const Function_Info& the_info );  // assigment
      boolean operator==( const Function_Info& the_info ) const;  // equality
      boolean operator!=( const Function_Info& the_info ) const;  // inequality

      boolean is_empty( void ) const;                          // chk for empty
      boolean append( const Region_Info& the_info );

      const Region_Info& get_info( void ) const;      // returns function info
      const Event_List*  get_events( void ) const;    // gets event list
      unsigned int       cardinality( void ) const;   // num of events in EVENTS

      const char*       dscp( void ) const;            // get description
      const char*       file( void ) const;            // get filename
      int               line( void ) const;            // get line number
      const RT_Timer&   time( void ) const;            // get time
      unsigned int     instance_number( void ) const; // get instance number
      const void*       object( void ) const;          // get object
      const char*         full_dscp( void ) const;
   private:
      void destroy( void );         // destroy info

      const Region_Info* my_info;       // for storing function information
      RT_Timer           my_time;       // time for the function
      Event_List*        my_events;     // list of events

}; // class Function_Info */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class Function_Node
// Function node for the linked list.  Private, so only Function_List can access
// its private data. 
{
   public:
      Function_Node( void );                     // empty node
      Function_Node( const Region_Info& the_info,
                     Function_Node*      the_prev_ptr,
                     Function_Node*      the_next_ptr
                   );          // construct with information

      Function_Node* prev_ptr( void ) const;                 // get the prev ptr
      Function_Node* next_ptr( void ) const;                 // get the next ptr
      void           set_prev_ptr( Function_Node* the_ptr ); // set the prev ptr
      void           set_next_ptr( Function_Node* the_ptr ); // set the next ptr

      const Function_Info& info( void ) const;           // get the info
      boolean append( const Region_Info& the_info );     // append the info

   private:
      Function_Info  my_info;     // event information to be stored
      Function_Node* my_prev_ptr; // point to func. before current function info
      Function_Node* my_next_ptr; // point to func. after current function info
}; // class Function_Node */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class Function_List : public AbstractList
                      // List of EVENT, ENTRY, EXIT event of the region timer.  Both ENTRY and EXIT
                      // events of a same function are stored as one region timer with start and stop
                      // time.
{
   public:
      Function_List( void );                         // for null list
      Function_List( const Region_Info& the_info );  // create list with event
      virtual ~Function_List( void );

      unsigned int   cardinality( void ) const;        // num of functions
      const Function_Info& get( unsigned int the_index ) const;
      const Function_Info& first( void ) const;
      const Function_Info& last( void ) const;

      boolean is_member( const Function_Info& the_info ) const;  // chk member
      boolean is_empty( void ) const;           // chk if list is empty
      void    make_empty( void );               // make the object empty

      boolean append( const Region_Info& the_info );         // any event
      virtual Iterator* create_iterator( void ) const; // iterate function list

   private:
      void destroy( void );                     // destroy the list

      unsigned int   my_nodes;              // number of functions in the list
      Function_Node* my_head;               // head of the list
      Function_Node* my_tail;               // tail of the list

      // For Function List Iterator class only ====================================
      friend class FL_Iterator;

      Function_Node* get_head( void ) const;  // get the head of the lsit
      Function_Node* get_tail( void ) const;  // get the tail of the list
}; // class Function_List */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class FL_Iterator : public Iterator
                    // Supporting multiple traversals of Function List.
{
   public:
      FL_Iterator( const Function_List* the_list );  // create interface to list
      // moved this method to Function_List.cxx
      // to avoid WS6.2 warning inline function
      virtual ~FL_Iterator( void );

      virtual void beginning( void );     // go to the first node in the list
      virtual void ending( void );        // go to the last node in the list

      virtual void forward( void );          // move forward 1 node
      virtual void backward( void );         // move backward 1 node
      virtual void advance( int the_step );  // move n nodes forward/backward

      virtual boolean beyond_begin( void ) const;  // if go beyond first node
      virtual boolean at_end( void ) const;        // if go after last node

      virtual void* current_item( void ) const;    // get current item

   private:
      const Function_List* my_list;          // Function list to be iterated
      int                  my_cur_index;     // index point to the current item

      int                  my_cur_pos;       // current position
      Function_Node*       my_cur_ptr;       // current pointer

      // number of items in the list at the time when creating this iterator.
      // Due to the list is able to append during the process of iterating, this
      // variable will be imposed as the stop point for the list.  This variable
      // is to ensure that any insertions after the iterator has been created
      // will not interfere with traversal.  The caution must be taken into
      // consideration when removal is possible in the list.
      unsigned int         my_num_items;
}; // class FL_Iterator */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const Function_Info& the_info );
std::ostream& operator<<( std::ostream& os, const Function_Info* the_info );

std::ostream& operator<<( std::ostream& os, const Function_List& the_info );
std::ostream& operator<<( std::ostream& os, const Function_List* the_info );

// INLINE DEFINITIONS **********************************************************

inline Function_Info::Function_Info( void )
   : my_info( NULL ),
     my_time(),
     my_events( NULL )
{} // Function_Info::Function_Info */

//------------------------------------------------------------------------------

inline boolean Function_Info::operator!=( const Function_Info& the_info ) const
{
   return ( operator==( the_info ) ? FALSE : TRUE );
} // Function_Info::operator!= */

//------------------------------------------------------------------------------

inline boolean Function_Info::is_empty( void ) const
{
   return ( my_info ? ( my_info->is_empty() ? TRUE : FALSE ) : TRUE );
} // Function_Info::is_empty */

//------------------------------------------------------------------------------

inline const Event_List* Function_Info::get_events( void ) const
{
   return my_events;
} // Function_Info::get_events */

//------------------------------------------------------------------------------

inline unsigned int Function_Info::cardinality( void ) const
{
   return( my_events ? my_events->cardinality() : 0 );
} // Function_Info::cardinality */

//------------------------------------------------------------------------------

inline const char* Function_Info::dscp( void ) const
{
   return ( my_info ? my_info->dscp() : "" );
} // Function_Info::dscp */

//------------------------------------------------------------------------------

inline const char* Function_Info::file( void ) const
{
   return ( my_info ? my_info->file() : "" );
} // Function_Info::file */

//------------------------------------------------------------------------------

inline int Function_Info::line( void ) const
{
   return ( my_info ? my_info->line() : 0 );
} // Function_Info::line */

//------------------------------------------------------------------------------

inline const RT_Timer& Function_Info::time( void ) const
{
   return my_time;
} // Function_Info::time */

//------------------------------------------------------------------------------

inline unsigned int Function_Info::instance_number( void ) const
{
   return ( my_info ? my_info->instance_number() : 0 );
} // Function_Info::instance_number */

//------------------------------------------------------------------------------

inline const void* Function_Info::object( void ) const
{
   return ( my_info ? my_info->object() : 0 );
} // Function_Info::object */

//------------------------------------------------------------------------------

inline const char* Function_Info::full_dscp( void ) const
{
   return ( my_info ? my_info->full_dscp() : 0 );
} // Function_Info::full_dscp */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline Function_Node::Function_Node( void )
   : my_info( Function_Info() ),
     my_prev_ptr( 0 ),
     my_next_ptr( 0 )
{} // Function_Node::Function_Node */

//------------------------------------------------------------------------------

inline Function_Node::Function_Node( const Region_Info& the_info,
                                     Function_Node*      the_prev_ptr,
                                     Function_Node*      the_next_ptr
                                   )
   : my_info( the_info ),
     my_prev_ptr( the_prev_ptr ),
     my_next_ptr( the_next_ptr )
{} // Function_Node::Function_Node */

//------------------------------------------------------------------------------
inline Function_Node* Function_Node::prev_ptr( void ) const
{
   return my_prev_ptr;
} // Function_Node::prev_ptr */

//------------------------------------------------------------------------------
inline Function_Node* Function_Node::next_ptr( void ) const
{
   return my_next_ptr;
} // Function_Node::next_ptr */

//------------------------------------------------------------------------------
inline void Function_Node::set_prev_ptr( Function_Node* the_ptr )
{
   my_prev_ptr = the_ptr;
} // Function_Node::set_prev_ptr */

//------------------------------------------------------------------------------
inline void Function_Node::set_next_ptr( Function_Node* the_ptr )
{
   my_next_ptr = the_ptr;
} // Function_Node::set_next_ptr */

//------------------------------------------------------------------------------
inline const Function_Info& Function_Node::info( void ) const
{
   return my_info;
} // Function_Node::info */

//------------------------------------------------------------------------------
inline boolean Function_Node::append( const Region_Info& the_info )
{
   return my_info.append( the_info );
} // Function_Node::append */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline Function_List::Function_List( void )
   : my_nodes( 0 ),
     my_head( 0 ),
     my_tail( 0 )
{} // Function_List::Function_List */

//------------------------------------------------------------------------------

inline Function_List::Function_List( const Region_Info& the_info )
   : my_nodes( 1 ),
     my_head( 0 ),
     my_tail( 0 )
{
   if( the_info.entrance() )
   {
      my_head = new Function_Node( the_info, 0, 0 );
      EV_ASSERT0( my_head, "Unable to create the head of ENTRY/EXIT List" );
      my_tail = my_head;
   } // if entrance
} // Function_List::Function_List */

//------------------------------------------------------------------------------

inline Function_List::~Function_List( void )
{
   destroy();
} // Function_List::~Function_List */

//------------------------------------------------------------------------------

inline unsigned int Function_List::cardinality( void ) const
{
   return my_nodes;
} // Function_List::cardinality */

//------------------------------------------------------------------------------

inline boolean Function_List::is_empty( void ) const
{
   return (( my_head == 0 ) ? TRUE : FALSE );
} // Function_List::is_empty */


//------------------------------------------------------------------------------

inline Function_Node* Function_List::get_head( void ) const
{
   return my_head;
} // Function_List::get_head */

//------------------------------------------------------------------------------

inline Function_Node* Function_List::get_tail( void ) const
{
   return my_tail;
} // Function_List::get_tail */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline FL_Iterator::~FL_Iterator( void )
{
   my_cur_index = -1;
   my_list      = 0;          // since a pointer copier, can't delete
   my_cur_ptr   = 0;
   my_num_items = 0;
   my_cur_pos   = -1;
} // FL_Iterator::~FL_Iterator */

//------------------------------------------------------------------------------

inline void FL_Iterator::beginning( void )
{
   TR_DEBUG4( PROFILER, BIT_29, FALSE, "FL_Iterator::beginning -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_index = 0;
   my_cur_ptr   = my_list->get_head();
   my_cur_pos   = 0;
   TR_DEBUG4( PROFILER, BIT_29, FALSE, "FL_Iterator::beginning -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // FL_Iterator::beginning */

//------------------------------------------------------------------------------

inline void FL_Iterator::ending( void )
{
   TR_DEBUG4( PROFILER, BIT_29, FALSE, "FL_Iterator::ending -- Before\n"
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
   my_cur_index = my_cur_pos;      // to make sure
   TR_DEBUG4( PROFILER, BIT_29, FALSE, "FL_Iterator::ending -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // FL_Iterator::ending */

//------------------------------------------------------------------------------

inline void FL_Iterator::forward( void )
{
   TR_DEBUG4( PROFILER, BIT_29, FALSE, "FL_Iterator::forward -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_pos++;
   if( my_cur_ptr )
   {
      my_cur_ptr = my_cur_ptr->next_ptr();
      my_cur_index++;
   }
   TR_DEBUG4( PROFILER, BIT_29, FALSE, "FL_Iterator::forward -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // FL_Iterator::forward */

//------------------------------------------------------------------------------

inline void FL_Iterator::backward( void )
{
   TR_DEBUG4( PROFILER, BIT_29, FALSE, "FL_Iterator::backward -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_pos--;
   if( my_cur_ptr )
   {
      my_cur_ptr = my_cur_ptr->prev_ptr();
      my_cur_index--;
   }
   TR_DEBUG4( PROFILER, BIT_29, FALSE, "FL_Iterator::backward -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // FL_Iterator::backward */

//------------------------------------------------------------------------------

inline void FL_Iterator::advance( int the_step )
{
   TR_DEBUG5( PROFILER, BIT_29, FALSE, "FL_Iterator::advance %d -- Before\n"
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
   TR_DEBUG5( PROFILER, BIT_29, FALSE, "FL_Iterator::advance %d -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d", the_step,
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // FL_Iterator::advance */

//------------------------------------------------------------------------------

inline boolean FL_Iterator::beyond_begin( void ) const
{
   return (( my_cur_index < 0 ) ? TRUE : FALSE );
} // FL_Iterator::beyond_begin */

//------------------------------------------------------------------------------

inline boolean FL_Iterator::at_end( void ) const
{
   unsigned int items = my_list->cardinality();
   items     = ( items < my_num_items ) ? items : my_num_items;
   return (( my_cur_index >= (int)items ) ? TRUE : FALSE );
} // FL_Iterator::at_end */

//------------------------------------------------------------------------------

inline void* FL_Iterator::current_item( void ) const
{
   return (( !beyond_begin() && !at_end() )
           ? (void*)( &my_cur_ptr->info()) : 0 );
} // FL_Iterator::current_item */

//------------------------------------------------------------------------------

#endif // FUNCTION_LIST_HXX
