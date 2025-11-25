////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      RT_List.hxx
// Created:     Oct 29, 1996
//
// Description: A list of a region timer EVENT, ENTRY, and EXIT event.
//              It is a double pointer list.  All the events append to the tail
//              of the list.  This is an insertion list.  No operation for
//              removal, except for reset.  This list keeps track of event as it
//              occurs.  In addition, the first element in the list is always an
//              ENTRY event.  Also, since there must be exactly one instance of
//              RT_List class, the constructor is protected and hence, member
//              function instance() is provided.
//
// NOTES:       Since there is a memory limitation under TPA_040, for
//              simplicity, a constant MAX_EVENTS_WANTED is created.  The value
//              of MAX_EVENTS_WANTED is different under TPA_040, TPA_SIM, and
//              TC.  Hence, the client in TPA_040 can call instance() without
//              supplied an argument for the memory limitation.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              10/29/96    Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for RT_List class:
//    instance         returns a unique RT_List object.
//
//    constructor      creates an region timer event list object.  The
//                     constructor creates a list containing one node without
//                     any information.
//
//    destructor       destroys and recycles the memory of the whole list.
//
//    cardinality      returns number of events in the list, not node in use.
//
//    num_node_create  returns number of nodes created in the list.
//
//    num_max_events   returns number of maximum events to be in the list.
//
//    get_first_event_time  returns the stamp time of the first event in list.
//                          This is the time when the first event occured.
//
//    get              returns ith event in the list, i must be within range.
//                     If i given is out of the range, an empty Region_Info is
//                     returned.
//
//    first            returns the first event in the list, if exists,
//                     otherwise an empty Region_Info is returned.
//
//    last             returns the last event in the list, if exists,
//                     otherwise an empty Region_Info is returned.
//
//    is_member        returns TRUE, if and only if Region_Info given is in the
//                     list.
//
//    is_empty         returns TRUE, if and only if list is empty.
//
//    make_empty       makes the object empty, i.e. same as constructor
//
//    set_event        appends the given information associated with Region_Info
//                     to the tail of the list.
//
//    append           appends the given Region_Info to the tail of the list.
//
//    reset            reset the tail pointer to the beginning.  No deletion
//                     occurs in this function.
//
//    next_available_slot  returns the next available slot to be filled by the
//                         client.  The number of events in the list is
//                         incremented as this function is being called.
//
//    create_iterator  returns newly created iterator corresponding the
//                     RT_List type.  It is more appropriate to do the
//                     following:
//       Intertor_Ptr iterator = object.create_iterator();
//       for( iterator->beginning(); !iterator->at_end(); !iterator->forward() )
//           do something with iterator->current_item();
//
//    operator<<       prints out the region timer list
//______________________________________________________________________________
//
// Definition for member functions for Region Timer Event List Iterator class:
//    beginning        moves to the beginning of the event list.
//
//    ending           moves to the ending of the event list.
//
//    forward          moves one item forward.
//
//    backward         moves one item backward.
//
//    advance          moves n items forward, if n is positive.
//                     moves n items backward, if n is negative.
//
//    beyond_begin     returns TRUE if and only if move beyond the beginning of
//                     the region timer list.
//
//    at_end           returns TRUE if and only if go beyond the end of the
//                     region timer list.
//
//    current_item     returns void* for pointing to the current event info.
//                     Don't forget to cast to Region_Info.  If there is no
//                     current event, a null pointer is returned.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/RT_List.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(RT_LIST_HXX)
#define RT_LIST_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <vector>
// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Region_Info.hxx>
#include <Profiler/List_Template.hxx>

// CONSTAND DECLARATION ********************************************************

const unsigned int MAX_REGION_STORAGE = 1500;

const unsigned int MAX_EVENTS_WANTED  = 0;       // unlimited events

// CLASS DECLARATION ***********************************************************

class RT_Node
// Event node for the linked list.  RT_Node's element is an array of region to
// minimize the time creating a node.
{
   public:
      RT_Node( void );
      RT_Node( RT_Node* the_prev_ptr, RT_Node* the_next_ptr );
      RT_Node( const Region_Info& the_info,
               RT_Node*           the_prev_ptr,
               RT_Node*           the_next_ptr
             );                                 // constructor with information

      unsigned int total_usage( void ) const;      // get total usage
      void         reset_total_usage( void );      // reset total usage
      void         increment_total_usage( void );  // total usage + 1

      RT_Node* prev_ptr( void ) const;             // get the prev ptr
      RT_Node* next_ptr( void ) const;             // get the next ptr
      void     set_prev_ptr( RT_Node* the_ptr );   // set the prev ptr
      void     set_next_ptr( RT_Node* the_ptr );   // set the prev ptr

      bool updateNameNId( void );

      const Region_Info& operator[]( unsigned int the_index ) const;
      const Region_Info& get_info( unsigned int the_index ) const;
      Region_Info& next_available_slot( void );

      bool push_time(double time)
      {
         if( my_times.size() < my_times.capacity() )
            my_times.push_back(time);
         else
            return false;
         return true;
      }

      void reserve_times()
      {
         my_times.reserve(my_total_usage * ProfilerControl::PUTControl::num_runs());
      }
      void reset_times()
      {
         std::vector<double> empty;
         my_times.swap(empty);
      }

      const std::vector<double> & times() const
      {
         return my_times;
      }

   private:
      unsigned int my_total_usage;                 // number of elements in used
      Region_Info  my_info[ MAX_REGION_STORAGE ];  // array of info
      RT_Node*     my_prev_ptr;                    // pointer to next array
      RT_Node*     my_next_ptr;                    // pointer to previous array
      std::vector<double> my_times;                // PUT storage - will be # of entries * # of runs big
}; // class RT_Node

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class RT_List : public AbstractList
                // List of event of the region timer.
{
   public:
      RT_List( unsigned int the_size = MAX_EVENTS_WANTED );  // create node with empty info
      virtual ~RT_List( void );

      unsigned int cardinality( void ) const;       // num of events, not nodes
      unsigned int num_nodes_create( void ) const;   // number of nodes created
      unsigned int num_max_events( void ) const;    // number of max events
      double       get_first_event_time( void ) const;    // time of 1st event
      double       get_last_event_time( void ) const;     // time of last event

      const Region_Info& get( unsigned int the_index ) const; // get ith event
      const Region_Info& first( void ) const;             // get the first event
      const Region_Info& last( void ) const;              // get the last event

      boolean is_member( const Region_Info& the_info ) const; // chk for member
      boolean is_empty( void ) const;                     // chk empty object
      void    make_empty( void );                         // make empty object
      void reset( void );                     // reset the list, don't delete
      bool updateNameNId( void );

      Region_Info&      next_available_slot( void );
      virtual Iterator* create_iterator( void ) const;  // iterate event list

//   protected:
      // moved this method to RT_List.cxx
      // to avoid WS6.2 warning inline function

   private:
      void     goto_tail( void );                 // tail node that is in used
      RT_Node* tail_node( void ) const;           // return the tail node
      void     destroy( void );                   // destroy the list
      unsigned int num_nodes_used( void ) const;

      unsigned int my_nodes_used;             // total nodes used in the list
      unsigned int my_nodes_create;           // total nodes created in the list
      unsigned int my_max_events;             // maximum number events wanted.

      RT_Node* my_head;    // head of the list
      RT_Node* my_tail;    // points to the tail node IN USE, not tail of list

//      static RT_List* my_unique_list;       // unique instance

      // For RT Event Iterator class only =========================================
      friend class RT_Iterator;
      // For PUT support - used to call reserve_times()
      friend class ProfilerControl;

      RT_Node* get_head( void ) const;    // get the head of the list
      RT_Node* get_tail( void ) const;    // get the tail of the list
}; // class RT_List

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class RT_Iterator : public Iterator
                    // Supporting multiple traversals of RT_List.
{
   public:
      RT_Iterator( const RT_List* the_list ); // create interface to event list
                                              // moved this method to RT_List.cxx
      // to avoid WS6.2 warning inline function
      virtual ~RT_Iterator( void );

      virtual void beginning( void );     // go to the first item in the list
      virtual void ending( void );        // go to the last item in the list

      virtual void forward( void );           // move forward 1 item
      virtual void backward( void );          // move backward 1 item
      virtual void advance( int the_step );   // move n items forward/backward

      virtual boolean beyond_begin( void ) const;  // if go beyond first node
      virtual boolean at_end( void ) const;        // if go after last node

      virtual void* current_item( void ) const;    // get current item

      RT_Node * current_node() const { return my_cur_ptr; } // Get the current node
      int current_position() const { return my_cur_pos; } // Current position in current node
   private:
      const RT_List* my_list;               // region timer list to be iterated
      int            my_cur_index;          // index point to the current item

      int            my_cur_pos;            // current item not necessary node
      RT_Node*       my_cur_ptr;            // current pointer

      // number of items in the list at the time when creating this iterator.
      // Due to the list is able to append during the process of iterating, this
      // variable will be imposed as the stop point for the list.  This variable
      // is to ensure that any insertions after the iterator has been created
      // will not interfere with traversal.  The caution must be taken into
      // consideration when removal is possible in the list.
      unsigned int   my_num_items;
}; // class RT_Iterator

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const RT_List& the_list );
std::ostream& operator<<( std::ostream& os, const RT_List* the_list );

// INLINE DEFINITIONS **********************************************************

inline RT_Node::RT_Node( void )
   : my_total_usage( 0 ), my_prev_ptr( 0 ), my_next_ptr( 0 ), my_times()
{} // RT_Node::RT_Node */

//------------------------------------------------------------------------------

inline RT_Node::RT_Node( RT_Node* the_prev_ptr, RT_Node* the_next_ptr )
   : my_total_usage( 0 ),
     my_prev_ptr( the_prev_ptr ),
     my_next_ptr( the_next_ptr ),
     my_times()
{} // RT_Node::RT_Node */

//------------------------------------------------------------------------------

inline RT_Node::RT_Node( const Region_Info& the_info,
                         RT_Node*           the_prev_ptr,
                         RT_Node*           the_next_ptr )
   : my_total_usage( 1 ),
     my_prev_ptr( the_prev_ptr ),
     my_next_ptr( the_next_ptr ),
     my_times()
{
   my_info[ 0 ] = the_info;
} // RT_Node::RT_Node */

//------------------------------------------------------------------------------
inline unsigned int RT_Node::total_usage( void ) const
{
   return my_total_usage;
} // RT_Node::total_usage */

//------------------------------------------------------------------------------
inline void RT_Node::reset_total_usage( void )
{
   my_total_usage = 0;
   reset_times();
} // RT_Node::reset_total_usage */

//------------------------------------------------------------------------------
inline RT_Node* RT_Node::prev_ptr( void ) const
{
   return my_prev_ptr;
} // RT_Node::prev_ptr */

//------------------------------------------------------------------------------
inline RT_Node* RT_Node::next_ptr( void ) const
{
   return my_next_ptr;
} // RT_Node::next_ptr */

//------------------------------------------------------------------------------
inline void RT_Node::set_prev_ptr( RT_Node* the_ptr )
{
   my_prev_ptr = the_ptr;
} // RT_Node::set_prev_ptr */

//------------------------------------------------------------------------------
inline void RT_Node::set_next_ptr( RT_Node* the_ptr )
{
   my_next_ptr = the_ptr;
} // RT_Node::set_next_ptr */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


inline RT_List::~RT_List( void )
{
   destroy();
} // RT_List::~RT_List */

//------------------------------------------------------------------------------

inline unsigned int RT_List::cardinality( void ) const
// Since each node's element is an array of events, that kind of structure must
// be taken into a consideration.
{
   return (( my_head == 0 )
           ? 0
           : ( (( my_nodes_used - 1 ) * MAX_REGION_STORAGE )
               + my_tail->total_usage() ));
} // RT_List::cardinality */

//------------------------------------------------------------------------------

inline unsigned int RT_List::num_nodes_create( void ) const
{
   return my_nodes_create;
} // RT_List::num_nodes_create */

//------------------------------------------------------------------------------

inline unsigned int RT_List::num_max_events( void ) const
{
   return my_max_events;
} // RT_List::num_max_events */

//------------------------------------------------------------------------------

inline double RT_List::get_first_event_time( void ) const
{
   return( is_empty() ? -1.0 : ( first().time() ).get_start() );
} // RT_List::get_first_event_time */

//------------------------------------------------------------------------------
inline double RT_List::get_last_event_time( void ) const
{
   const RT_Timer& time = last().time();
   return (( time.get_stop() < 0 ) ? time.get_start() : time.get_stop() );
}

//------------------------------------------------------------------------------

inline unsigned int RT_List::num_nodes_used( void ) const
{
   return my_nodes_used;
} // RT_List::num_nodes_used */

//------------------------------------------------------------------------------

inline RT_Node* RT_List::get_head( void ) const
{
   return my_head;
} // RT_List::get_head */

//------------------------------------------------------------------------------

inline RT_Node* RT_List::get_tail( void ) const
{
   return my_tail;
} // RT_List::get_tail */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline RT_Iterator::~RT_Iterator( void )
{
   my_cur_index = -1;
   my_list      = 0;          // since a pointer copier, can't delete
   my_cur_ptr   = 0;
   my_num_items = 0;
   my_cur_pos   = -1;
} // RT_Iterator::~RT_Iterator */

//------------------------------------------------------------------------------

inline void RT_Iterator::beginning( void )
{
   my_cur_index = 0;
   my_cur_ptr   = my_list->get_head();
   my_cur_pos   = 0;
} // RT_Iterator::beginning */

//------------------------------------------------------------------------------

inline void RT_Iterator::ending( void )
{
   unsigned int items = my_list->cardinality();
   if( items <= my_num_items ) 
   {  // items in list <= items counted at time of creating iterator
      my_cur_index = items - 1;
      my_cur_pos   = my_cur_index % MAX_REGION_STORAGE;
      my_cur_ptr   = my_list->get_tail();
   }
   else
   {  // items in list > items counted at time of creating iterator
      items = my_num_items - 1;
      while( my_cur_index < (int)items )
         if((( ++my_cur_index % MAX_REGION_STORAGE ) == 0 ) && my_cur_ptr )
            my_cur_ptr = my_cur_ptr->next_ptr();
      while( my_cur_index > (int)items )
         if((( --my_cur_index % MAX_REGION_STORAGE ) == 0 ) && my_cur_ptr )
            my_cur_ptr = my_cur_ptr->prev_ptr();
      my_cur_index = items;                      // to make sure
      my_cur_pos   = my_cur_index % MAX_REGION_STORAGE;
   } // else
} // RT_Iterator::ending */

//------------------------------------------------------------------------------

inline void RT_Iterator::forward( void )
{
   my_cur_index++;
   if( my_cur_index && (( my_cur_index % MAX_REGION_STORAGE ) == 0 )
       && my_cur_ptr )
      my_cur_ptr = my_cur_ptr->next_ptr();
   my_cur_pos = my_cur_index % MAX_REGION_STORAGE;
} // RT_Iterator::forward */

//------------------------------------------------------------------------------

inline void RT_Iterator::backward( void )
{
   my_cur_index--;
   if( my_cur_index &&
       (( my_cur_index % MAX_REGION_STORAGE ) == ( MAX_REGION_STORAGE - 1 )) &&
       my_cur_ptr )
      my_cur_ptr = my_cur_ptr->prev_ptr();
   my_cur_pos = my_cur_index % MAX_REGION_STORAGE;
} // RT_Iterator::backward */

//------------------------------------------------------------------------------

inline void RT_Iterator::advance( int the_step )
{
   if( the_step > 0 )
   {
      for( int i = 0; i < the_step; i++ )
         if( ++my_cur_index && (( my_cur_index % MAX_REGION_STORAGE ) == 0 )
             && my_cur_ptr )
            my_cur_ptr = my_cur_ptr->next_ptr();
   }
   else if( the_step < 0 )
   {
      for( int j = 0; j < the_step; j++ )
         if( --my_cur_index && (( my_cur_index % MAX_REGION_STORAGE ) == 0 )
             && my_cur_ptr )
            my_cur_ptr = my_cur_ptr->prev_ptr();
   }
   my_cur_pos = my_cur_index % MAX_REGION_STORAGE;
} // RT_Iterator::advance */

//------------------------------------------------------------------------------

inline boolean RT_Iterator::beyond_begin( void ) const
{
   return (( my_cur_index < 0 ) ? TRUE : FALSE );
} // RT_Iterator::beyond_beg */

//------------------------------------------------------------------------------

inline boolean RT_Iterator::at_end( void ) const
{
   unsigned int items = my_list->cardinality();
   items = ( items < my_num_items ) ? items : my_num_items;
   return (( my_cur_index >= (int)items ) ? TRUE : FALSE );
} // RT_Iterator::at_end */

//------------------------------------------------------------------------------

inline void* RT_Iterator::current_item( void ) const
{
   return (( !beyond_begin() && !at_end())
           ? ( my_cur_ptr
               ? (void*)( &( my_cur_ptr->get_info( my_cur_pos ))) : 0 )
           : 0 );
} // RT_Iterator::current_item */

//------------------------------------------------------------------------------

#endif // RT_LIST_HXX
