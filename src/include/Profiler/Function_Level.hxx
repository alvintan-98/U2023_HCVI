////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Function_Level.hxx
// Created:     Nov 14, 1996
//
// Description: A list of function level.  It is a double pointer.  This list is
//              for differentiating the nested level of function called.  This
//              is an insertion list.  No operation for removal.
//              For the level information.  The class contains a function list.
//
// History:     Date      INIT  Comments
//              --------  ----  _-----------------------------------------------
//              11/14/96   RST  Initial implementation by rajanee
//              02/10/98   RST  LTXtr15172 -- adding member function for
//                              accessing total number of events in Level_Info.
//______________________________________________________________________________
//
// Definition for member functions for Level_Info class:
//    constructor      creates a Level_Info object.  If no argument is given, an
//                     empty object is created.  If an argument of type
//                     Region_Info is given, the object will contains the
//                     event.
//
//    destructor       recycles the memory.
//
//    get_function     returns the function list, if exists, otherwise an empty
//                     Function_List is returned.
//
//    cardinality      returns total events -- number of ENTRYs + number of
//                     EXITs + for each function, number of EVENTS in that
//                     function.
//
//    is_empty         returns TRUE if and only if there is no level info.
//
//    append           appends any region timer information to the function
//                     list.
//
//    operator<<       prints out the level information.
//______________________________________________________________________________
//
// Definition for member functions for Function_Level class:
//    constructor      creates a Function_Level object.  If no argument is
//                     given, an empty object is created.  If an argument is
//                     given, that argument must be of type RT_List.  The
//                     construct will create a Function_Level containing events,
//                     that are in the RT_List.
//
//    destructor       recycles the memory.
//
//    cardinality      returns number of level in the array.
//
//    get              returns ith level in the array, i must be within range.
//                     If i given is out of the range, an empty Level_Info is
//                     returned.
//
//    first            returns the first level in the array, if exists,
//                     otherwise an empty Level_Info is returned.
//
//    last             returns the last level in the array, if exists,
//                     otherwise an empty Level_Info is returned.
//
//    is_empty         returns TRUE if and only if there is no function level.
//
//    make_empty       makes the object empty.
//
//    transfer         transfers the sequential event list in RT_List into a
//                     level function list.
//
//    append           appends the region timer information into the appropriate
//                     level given.
//
//    create_iterator  returns newly created iterator corresponding the
//                     Function_Level type.  It is more appropriate to do the
//                     following:
//       Intertor_Ptr iterator = object.create_iterator();
//       for( iterator->beginning(); !iterator->at_end(); !iterator->forward() )
//           do something with iterator->current_item();
//
//    operator<<       prints out the function level
//______________________________________________________________________________
//
// Definition for member functions for Function Level Iterator class:
//    beginning        moves to the beginning of the function level.
//
//    ending           moves to the ending of the function level.
//
//    forward          moves one index forward.
//
//    backward         moves one index backward.
//
//    advance          moves n indexes forward, if n is positive.
//                     moves n indexes backward, if n is negative.
//
//    beyond_begin     returns TRUE if and only if move beyond the beginning of
//                     the function level.
//
//    at_end           returns TRUE if and only if go beyond the end of the
//                     function level.
//
//    current_item     returns void* for pointing to the current function list.
//                     Don't forget to cast to Function_Level.  If there is no
//                     current event, a null pointer is returned.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/Function_Level.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef FUNCTION_LEVEL_HXX
#define FUNCTION_LEVEL_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Function_List.hxx>
#include <Profiler/RT_List.hxx>

// CONSTANT DECLARATION ********************************************************

const unsigned int MAX_LEVEL_DEPTH = 10;       // number of level in each node

// CLASS DECLARATION ***********************************************************

class Level_Info
// An information containing a function list of the same level.
{
   public:
      Level_Info( void );                           // empty information
      Level_Info( const Region_Info& the_info );    // create info
      ~Level_Info( void );

      const Function_List* get_function( void ) const;  // get function list

      // total events -- number of ENTRYs + number of EXITs + for each function,
      // number of EVENTs in that function.
      unsigned int cardinality( void ) const;

      boolean is_empty( void ) const;                   // chk for empty
      boolean append( const Region_Info& the_info );    // append any event

   private:
      void destroy( void );                    // destroy the level

      Function_List* my_function;              // function list
}; // class Level_Info

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class Level_Node
// Function level node for the linked list.
{
   public:
      Level_Node( void );
      Level_Node( Level_Node* the_prev_ptr,
                  Level_Node* the_next_ptr
                );               // construct just the pointer

      Level_Node( const Region_Info& the_info,
                  Level_Node*        the_prev_ptr,
                  Level_Node*        the_next_ptr
                );               // construct just the pointer

      unsigned int total_level( void ) const;                 // get total level
      void         set_total_level( unsigned int the_usage ); // set total level

      Level_Node* prev_ptr( void ) const;              // get the prev ptr
      Level_Node* next_ptr( void ) const;              // get the next ptr
      void        set_prev_ptr( Level_Node* the_ptr ); // set the prev ptr
      void        set_next_ptr( Level_Node* the_ptr ); // set the next ptr

      const Level_Info& operator[]( unsigned int the_index ) const;
      const Level_Info& get_info( unsigned int the_index ) const;
      boolean append( const Region_Info& the_info, unsigned int the_index );

   private:
      unsigned int  my_level_used;                  // number of level in used
      Level_Info    my_info[ MAX_LEVEL_DEPTH ];     // array of info
      Level_Node*   my_prev_ptr;                    // pointer to next array
      Level_Node*   my_next_ptr;                    // pointer to previous array
}; // class Level_Node

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class Function_Level : public AbstractList
                       // Array of levels.
{
   public:
      Function_Level( void );                       // create empty level

      //moved these methods belowed to Function_Level.cxx to avoid WS6.2 warning inline function
      Function_Level( const RT_List& the_list );    // create function level

      Function_Level( const RT_List* the_list );    // create function level
      Function_Level( const PointerKeeper<Region_Info>& the_list );


      Function_Level( const PointerKeeper<Region_Info>* the_list );
      virtual ~Function_Level( void );

      unsigned int cardinality( void ) const;         // num of levels in array
      const Level_Info& get( unsigned int the_index ) const;  // get ith func.
      const Level_Info& first( void ) const;                  // get first func.
      const Level_Info& last( void ) const;                   // get last func.

      boolean is_empty( void ) const;            // check for empty level
      void    make_empty( void );                // make the object empty

      void transfer( const RT_List& the_list );   // transfer list into level
      void transfer( const RT_List* the_list );   // transfer list into level
      void transfer( const PointerKeeper<Region_Info>& the_list );
      void transfer( const PointerKeeper<Region_Info>* the_list );
      boolean append( const Region_Info& the_info,
                      unsigned int       the_level_index
         );   // add ri into the array according to the level given

      virtual Iterator* create_iterator( void ) const; // iterate function level

   private:
      Level_Node* get_cur( unsigned int  the_index,
                           unsigned int& the_pos,
                           int&          the_cur_node
         ) const;   // get the node where the index given is in

      void       destroy( void );                 // destroy the list

      unsigned int  my_nodes_used;    // total nodes used in the list
      Level_Node*   my_head;          // head of the list
      Level_Node*   my_tail;          // point to the tail node

      int           my_cur_pos;       // index of the current node
      Level_Node*   my_cur_ptr;       // point to the current node in the list

      // For Function Level Iterator class only ===================================
      friend class Level_Iterator;

      Level_Node* get_head( void ) const;     // get the head of the list
      Level_Node* get_tail( void ) const;     // get the tail of the list
}; // class Function_Level

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class Level_Iterator : public Iterator
                       // Supporting multiple traversals of Function Level List.
{
   public:
      Level_Iterator( const Function_Level* the_list ); // interface to list
      // moved this method to Function_Level.cxx
      // to avoid WS6.2 warning inline function
      virtual ~Level_Iterator( void );

      virtual void beginning( void );     // go to the first level in the list
      virtual void ending( void );        // go to the last level in the list

      virtual void forward( void );          // move forward 1 level
      virtual void backward( void );         // move backward 1 level
      virtual void advance( int the_step );  // move n levels forward/backward

      virtual boolean beyond_begin( void ) const;  // if go beyond first node
      virtual boolean at_end( void ) const;        // if go after last node

      virtual void* current_item( void ) const;    // get current item

   private:
      const Function_Level* my_list;         // Function level to be iterated
      int                   my_cur_index;    // index point to the current item

      int                   my_cur_pos;      // current level not necessary node
      Level_Node*           my_cur_ptr;      // current pointer

      // number of items in the list at the time when creating this iterator.
      // Due to the list is able to append during the process of iterating, this
      // variable will be imposed as the stop point for the list.  This variable
      // is to ensure that any insertions after the iterator has been created
      // will not interfere with traversal.  The caution must be taken into
      // consideration when removal is possible in the list.
      unsigned int          my_num_items;
}; // class Level_Iterator */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const Level_Info& the_info );
std::ostream& operator<<( std::ostream& os, const Level_Info* the_info );

std::ostream& operator<<( std::ostream& os, const Function_Level& the_level );
std::ostream& operator<<( std::ostream& os, const Function_Level* the_level );

// INLINE DEFINITIONS **********************************************************

inline Level_Info::Level_Info( void )
   : my_function( 0 )
{} // Level_Info::Level_Info */

//------------------------------------------------------------------------------

inline Level_Info::Level_Info( const Region_Info& the_info )
   : my_function( 0 )
{
   append( the_info );
} // Level_Info::Level_Info */

//------------------------------------------------------------------------------

inline Level_Info::~Level_Info( void )
{
   destroy();
} // Level_Info::~Level_Info */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline Level_Node::Level_Node( void )
   : my_level_used( 0 ), my_prev_ptr( 0 ), my_next_ptr( 0 )
{} // Level_Node::Level_Node */

//------------------------------------------------------------------------------

inline Level_Node::Level_Node( Level_Node* the_prev_ptr,
                               Level_Node* the_next_ptr
                             )
   : my_level_used( 0 ),
     my_prev_ptr( the_prev_ptr ),
     my_next_ptr( the_next_ptr )
{} // Level_Node::Level_Node */

//------------------------------------------------------------------------------

inline Level_Node::Level_Node( const Region_Info& the_info,
                               Level_Node*        the_prev_ptr,
                               Level_Node*        the_next_ptr
                             )
   : my_level_used( 1 ),
     my_prev_ptr( the_prev_ptr ),
     my_next_ptr( the_next_ptr )
{
   my_info[ 0 ].append( the_info );
} // Level_Node::Level_Node */

//------------------------------------------------------------------------------
inline unsigned int Level_Node::total_level( void ) const
{
   return my_level_used;
} // Level_Node::total_level */

//------------------------------------------------------------------------------
inline void Level_Node::set_total_level( unsigned int the_usage )
{
   my_level_used = the_usage;
} // Level_Node::set_total_level */

//------------------------------------------------------------------------------
inline Level_Node* Level_Node::prev_ptr( void ) const
{
   return my_prev_ptr;
} // Level_Node::prev_ptr */

//------------------------------------------------------------------------------
inline Level_Node* Level_Node::next_ptr( void ) const
{
   return my_next_ptr;
} // Level_Node::next_ptr */

//------------------------------------------------------------------------------
inline void Level_Node::set_prev_ptr( Level_Node* the_ptr )
{
   my_prev_ptr = the_ptr;
} // Level_Node::set_prev_ptr */

//------------------------------------------------------------------------------
inline void Level_Node::set_next_ptr( Level_Node* the_ptr )
{
   my_next_ptr = the_ptr;
} // Level_Node::set_next_ptr */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline Function_Level::Function_Level( void )
   : my_nodes_used( 0 ),
     my_head( NULL ),
     my_tail( NULL ),
     my_cur_pos( -1 ),
     my_cur_ptr( NULL )
{} // Function_Level::Function_Level */

//------------------------------------------------------------------------------

inline Function_Level::Function_Level( const PointerKeeper<Region_Info>* the_list )
   : my_nodes_used( 0 ),
     my_head( NULL ),
     my_tail( NULL ),
     my_cur_pos( -1 ),
     my_cur_ptr( NULL )
{
   if( the_list ) transfer( *the_list );
} // Function_Level::Function_Level */

//------------------------------------------------------------------------------

inline Function_Level::~Function_Level( void )
{
   destroy();
} // Function_Level::~Function_Level */

//------------------------------------------------------------------------------

inline unsigned int Function_Level::cardinality( void ) const
// Each node is an array of levels.
{
   return
      (( my_head == 0 )
       ? 0
       : (( my_nodes_used - 1 ) * MAX_LEVEL_DEPTH ) + my_tail->total_level() );
} // Function_Level::cardinality */


//------------------------------------------------------------------------------

inline void Function_Level::transfer( const RT_List* the_list )
{
   transfer( *the_list );
} // Function_Level::transfer */

//------------------------------------------------------------------------------
inline void Function_Level::transfer( const PointerKeeper<Region_Info>* the_list )
{
   if( the_list ) transfer( *the_list );
} // Function_Level::transfer */

//------------------------------------------------------------------------------

inline Level_Node* Function_Level::get_head( void ) const
{
   return my_head;
} // Function_Level::get_head */

//------------------------------------------------------------------------------

inline Level_Node* Function_Level::get_tail( void ) const
{
   return my_tail;
} // Function_Level::get_tail */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline Level_Iterator::~Level_Iterator( void )
{
   my_cur_index = -1;
   my_list      = 0;          // since a pointer copier, can't delete
   my_cur_ptr   = 0;
   my_num_items = 0;
   my_cur_pos   = -1;
} // Level_Iterator::~Level_Iterator */

//------------------------------------------------------------------------------

inline void Level_Iterator::beginning( void )
{
   TR_DEBUG4( PROFILER, BIT_28, FALSE, "Level_Iterator::beginning -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_index = 0;
   my_cur_ptr   = my_list->get_head();
   my_cur_pos   = 0;
   TR_DEBUG4( PROFILER, BIT_28, FALSE, "Level_Iterator::beginning -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // Level_Iterator::beginning */

//------------------------------------------------------------------------------

inline void Level_Iterator::ending( void )
{
   TR_DEBUG4( PROFILER, BIT_28, FALSE, "Level_Iterator::ending -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   unsigned int items = my_list->cardinality();
   if( items <= my_num_items ) 
   {  // items in list <= items counted at time of creating iterator
      my_cur_index = items - 1;
      my_cur_pos   = my_cur_index % MAX_LEVEL_DEPTH;
      my_cur_ptr   = my_list->get_tail();
   }
   else
   {  // items in list > items counted at time of creating iterator
      items = my_num_items - 1;
      while( my_cur_index < (int)items )
         if((( ++my_cur_index % MAX_LEVEL_DEPTH ) == 0 ) && my_cur_ptr )
            my_cur_ptr = my_cur_ptr->next_ptr();
      while( my_cur_index > (int)items )
         if((( --my_cur_index % MAX_LEVEL_DEPTH ) == 0 ) && my_cur_ptr )
            my_cur_ptr = my_cur_ptr->prev_ptr();
      my_cur_index = items;                      // to make sure
      my_cur_pos   = my_cur_index % MAX_LEVEL_DEPTH;
   } // else
   TR_DEBUG4( PROFILER, BIT_28, FALSE, "Level_Iterator::ending -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // Level_Iterator::ending */

//------------------------------------------------------------------------------

inline void Level_Iterator::forward( void )
{
   TR_DEBUG4( PROFILER, BIT_28, FALSE, "Level_Iterator::forward -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_index++;
   if( my_cur_index && (( my_cur_index % MAX_LEVEL_DEPTH ) == 0 )
       && my_cur_ptr )
      my_cur_ptr = my_cur_ptr->next_ptr();
   my_cur_pos = my_cur_index % MAX_LEVEL_DEPTH;
   TR_DEBUG4( PROFILER, BIT_28, FALSE, "Level_Iterator::forward -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // Level_Iterator::forward */

//------------------------------------------------------------------------------

inline void Level_Iterator::backward( void )
{
   TR_DEBUG4( PROFILER, BIT_28, FALSE, "Level_Iterator::backward -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   my_cur_index--;
   if( my_cur_index &&
       (( my_cur_index % MAX_LEVEL_DEPTH ) == ( MAX_LEVEL_DEPTH - 1 )) &&
       my_cur_ptr )
      my_cur_ptr = my_cur_ptr->prev_ptr();
   my_cur_pos = my_cur_index % MAX_LEVEL_DEPTH;
   TR_DEBUG4( PROFILER, BIT_28, FALSE, "Level_Iterator::backward -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d",
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // Level_Iterator::backward */

//------------------------------------------------------------------------------

inline void Level_Iterator::advance( int the_step )
{
   TR_DEBUG5( PROFILER, BIT_28, FALSE, "Level_Iterator::advance %d -- Before\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d", the_step,
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
   if( the_step > 0 )
   {
      for( int i = 0; i < the_step; i++ )
         if( ++my_cur_index && (( my_cur_index % MAX_LEVEL_DEPTH ) == 0 )
             && my_cur_ptr )
            my_cur_ptr = my_cur_ptr->next_ptr();
   }
   else if( the_step < 0 )
   {
      for( int j = 0; j < the_step; j++ )
         if( --my_cur_index && (( my_cur_index % MAX_LEVEL_DEPTH ) == 0 )
             && my_cur_ptr )
            my_cur_ptr = my_cur_ptr->prev_ptr();
   }
   my_cur_pos = my_cur_index % MAX_LEVEL_DEPTH;
   TR_DEBUG5( PROFILER, BIT_28, FALSE, "Level_Iterator::advance %d -- After\n"
              " ==> Curr: 0x%x;  Index: %d;  Pos: %d;  Items: %d", the_step,
              my_cur_ptr, my_cur_index, my_cur_pos, my_num_items );
} // Level_Iterator::advance */

//------------------------------------------------------------------------------

inline boolean Level_Iterator::beyond_begin( void ) const
{
   return (( my_cur_index < 0 ) ? TRUE : FALSE );
} // Level_Iterator::beyond_begin */

//------------------------------------------------------------------------------

inline boolean Level_Iterator::at_end( void ) const
{
   unsigned int items = my_list->cardinality();
   items = ( items < my_num_items ) ? items : my_num_items;
   return (( my_cur_index >= (int)items ) ? TRUE : FALSE );
} // Level_Iterator::at_end */

//------------------------------------------------------------------------------

inline void* Level_Iterator::current_item( void ) const
{
   return (( !beyond_begin() && !at_end())
           ? ( my_cur_ptr
               ? (void*)( &( my_cur_ptr->get_info( my_cur_pos ))) : 0 )
           : 0 );
} // Level_Iterator::current_item */

//------------------------------------------------------------------------------

#endif // FUNCTION_LEVEL_HXX
