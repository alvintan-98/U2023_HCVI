////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Function_Level.cxx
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
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Function_Level.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Level_Iterator::Level_Iterator( const Function_Level* the_list )
   : my_list( the_list ),
     my_cur_index( 0 ),
     my_cur_pos( 0 ),
     my_cur_ptr( the_list->get_head() ),
     my_num_items( the_list->cardinality() )
{} // Level_Iterator::Level_Iterator */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Function_Level::Function_Level( const RT_List& the_list )
   : my_nodes_used( 0 ),
     my_head( NULL ),
     my_tail( NULL ),
     my_cur_pos( -1 ),
     my_cur_ptr( NULL )
{
   transfer( the_list );
} // Function_Level::Function_Level */


//------------------------------------------------------------------------------

Function_Level::Function_Level( const RT_List* the_list )
   : my_nodes_used( 0 ),
     my_head( NULL ),
     my_tail( NULL ),
     my_cur_pos( -1 ),
     my_cur_ptr( NULL )
{
   transfer( *the_list );
} // Function_Level::Function_Level */

//------------------------------------------------------------------------------

Function_Level::Function_Level( const PointerKeeper<Region_Info>& the_list )
   : my_nodes_used( 0 ),
     my_head( NULL ),
     my_tail( NULL ),
     my_cur_pos( -1 ),
     my_cur_ptr( NULL )
{
   transfer( the_list );
} // Function_Level::Function_Level */

//------------------------------------------------------------------------------

const Function_List* Level_Info::get_function( void ) const
// RETURNS: function list if exists, otherwise an empty Function_List.
{
   static Function_List list;          // auxiliary for no function list
   if( my_function ) return my_function;
   return &list;
} // Level_Info::get_function */

//------------------------------------------------------------------------------

unsigned int Level_Info::cardinality( void ) const
// RETURNS: total number of events within this level -- number of ENTRYs +
//          number of EXITs + number of EVENTs in each function.
{
   if(( my_function == 0 ) || ( my_function->is_empty() )) return 0;

   Iterator_Ptr iter( my_function->create_iterator() );
   unsigned int total_events = 0;
   for( iter->beginning(); !iter->at_end(); iter->forward() )
   {
      total_events = total_events + 2;  // the ENTRY and EXIT of each function
      const Function_Info* event = ( Function_Info* )iter->current_item();
      if( event ) total_events = total_events + event->cardinality();
   }
   return total_events;
} // Level_Info::cardinality */

//------------------------------------------------------------------------------

boolean Level_Info::is_empty( void ) const
// RETURNS: TRUE, if and only if, function list is empty.
{
   return ( (( my_function == 0 ) || my_function->is_empty() )
            ? TRUE
            : FALSE );
} // Level_Info::is_empty */

//------------------------------------------------------------------------------

boolean Level_Info::append( const Region_Info& the_info )
// RETURNS: TRUE, if and only if, able to append the region timer information
//          into the function list.
// RECEIVE: the_info - a region timer information.
{
   if( the_info.unknown() ) return FALSE;

   if( my_function == 0 )
   {
      my_function = new Function_List;
      EV_ASSERT0( my_function, "Unable to create a list of function" );
   } // if no function
   return my_function->append( the_info );
} // Level_Info::append */

//------------------------------------------------------------------------------

void Level_Info::destroy( void )
// PURPOSE: destroy the function list.
{
   if( my_function ) delete my_function;
   my_function = 0;
} // Level_Info::destroy */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Level_Info& the_info )
// PURPOSE: prints out the level information.
// RECEIVE: os       - ouput stream where the function level is to be shown.
//          the_info - a level information.
{
   if( the_info.get_function() != 0 ) os << the_info.get_function();
   return os;
} // overload operator<< for Level_Info */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Level_Info* the_info )
// PURPOSE: prints out the level information.
// RECEIVE: os       - ouput stream where the function level is to be shown.
//          the_info - a level information.
{
   if( the_info == 0 ) return os;
   return operator<<( os, *the_info );
} // overload operator<< for Level_Info */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

const Level_Info& Level_Node::operator[]( unsigned int the_index ) const
// PURPOSE: gets the ith item in the level if within the range.  If not, an
//          empty Level_Info is returned.
// RECEIVE: the_index - integer indicating the position 
{
   if( the_index < total_level() )
      return my_info[ the_index ];
   static Level_Info item;
   return item;
} // Level_Node::opeartor[] */

//------------------------------------------------------------------------------
const Level_Info& Level_Node::get_info( unsigned int the_index ) const
// PURPOSE: gets the ith item in the level if within the range.  If not, an
//          empty Level_Info is returned.
// RECEIVE: the_index - integer indicating the position 
{
   return ( operator[]( the_index ));
} // Level_Node::get_info */

//------------------------------------------------------------------------------

boolean Level_Node::append( const Region_Info& the_info,
                            unsigned int       the_index )
// RETURNS: appends the given info into the appropriate index given.  If the
//          index is out of range or unable to add the info, FALSE is returned.
// RECEIVE: the_info  - the region information to be appended.
//          the_index - integer indeicating the position.
{
   boolean appendable = FALSE;
   if( the_index < MAX_LEVEL_DEPTH )
   {
      appendable = my_info[ the_index ].append( the_info );
      if( appendable && ( the_index >= total_level() ))
         set_total_level( the_index + 1 );
   } // if within

   return appendable;
} // Level_Node::append */

//------------------------------------------------------------------------------

boolean Function_Level::is_empty( void ) const
// RETURNS: TRUE, if and only if the array has no item.
{
   if( my_head == 0 ) return TRUE;
   if( my_nodes_used > 1 ) return FALSE;       // more than one node
   return (( my_head->total_level() <= 0 ) ? TRUE : FALSE );
} // Function_Level::is_empty */

//------------------------------------------------------------------------------

void Function_Level::transfer( const RT_List& the_list )
// PURPOSE: transfers the region timer event, i.e. event in sequence, into the
//          region timer function level form.
// RECEIVE: the_list - a list of region timer event in which the event is stored
//                     in sequence.
{
   TR_DEBUG1( PROFILER, BIT_10, FALSE, "Function_Level::transfer - Info 0x%x",
              &the_list );
   if( the_list.is_empty() ) return;

   int levelnested = 0;                 // level curr info will be in

   TR_DEBUG0( PROFILER, BIT_10, FALSE, "Function_Level::transfer - creating "
              "iterator for events array" );
   Iterator_Ptr it( the_list.create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
   {
      // determine the level to be in & which level is.
      int in_level    = 0;                 // level curr info is in
      const Region_Info* ri = (( Region_Info* )it->current_item());
      if( ri->entrance() )
         in_level = levelnested++;
      else if( ri->exit() )
         in_level = (( levelnested > 0 ) ? ( --levelnested ) : 0 );
      else
         in_level = (( levelnested > 0 ) ? ( levelnested - 1 ) : 0 );

      TR_DEBUG8( PROFILER, BIT_10, FALSE, "Funcion_Level::transfer - Info to be"
                 " appended\n ==> %20s %20s %4d %12.5f %12.5f %10s 0x%x; %d",
                 ri->dscp(), ri->file(), ri->line(), ri->time().get_stamp(),
                 ri->time().get_start(), ri->type(), ri->object(), in_level );

      int     tmp_level = levelnested;
      boolean result    = FALSE;           // assume unable to append

      // If unable to append due to mismatch in the level, decrement the level.
      // The problem most likely to occur is in the EXIT event.
      while(( in_level >= 0 ) && (( result = append( *ri, in_level )) == FALSE ))
      {
         in_level--;                     // in wrong level
         if( ri->exit() ) --tmp_level;    // tmp level nested
      } // while

      // Here, 2 ENTRYs and 3 EXITs, as follows:
      //      ENTRY1, ENTRY2,         EXIT3, EXIT2, EXIT1 or
      //      ENTRY1,       , ENTRY3, EXIT3, EXIT2, EXIT1 or
      //              ENTRY2, ENTRY3, EXIT3, EXIT2, EXIT1.
      // so one of the EXIT is not in any level, hence unable to append to the
      // function level.
      // Because of preprocessing of the level (assume to be in), need to
      // increment for the correct level counted
      if( ( in_level < 0 ) && ( result == FALSE ) && ri->exit() &&
          ( levelnested > 0 ))
         levelnested++;

      // Here, 3 ENTRYs and 2 EXITs, as follows:
      //      ENTRY1, ENTRY2, ENTRY3, EXIT3,        EXIT1 or
      //      ENTRY1, ENTRY2, ENTRY3,        EXIT2, EXIT1.
      // One of the ENTRY doesn't have an EXIT event, hence able to append to
      // the function level because of creation in ENTRY event.  Due to the
      // preprocessing of the level (assume to be in), need to adjust the level
      // correctly.
      if(( in_level >= 0 ) && ( result == TRUE ) && ri->exit() )
         levelnested = tmp_level;
   } // for iterator
   TR_DEBUG0( PROFILER, BIT_10, FALSE, "Function_Level::transfer - done" );
} // Function_Level::transfer */

//------------------------------------------------------------------------------
void Function_Level::transfer( const PointerKeeper<Region_Info>& the_list )
// PURPOSE: transfers the region timer event, i.e. event in sequence, into the
//          region timer function level form.
// RECEIVE: the_list - a list of region timer event in which the event is stored
//                     in sequence.
{
   TR_DEBUG1( PROFILER, BIT_10, FALSE, "Function_Level::transfer - Info 0x%x",
              &the_list );
   if( the_list.get_last() < 0 ) return;

   int levelnested = 0;                 // level curr info will be in

   TR_DEBUG0( PROFILER, BIT_10, FALSE, "Function_Level::transfer - creating "
              "iterator for events array" );
   for( int ii = 0; ii <= the_list.get_last(); ii++ )
   {
      // determine the level to be in & which level is.
      int in_level    = 0;                 // level curr info is in
      const Region_Info* ri = the_list[ii];
      if( ri->entrance() )
         in_level = levelnested++;
      else if( ri->exit() )
         in_level = (( levelnested > 0 ) ? ( --levelnested ) : 0 );
      else
         in_level = (( levelnested > 0 ) ? ( levelnested - 1 ) : 0 );

      TR_DEBUG8( PROFILER, BIT_10, FALSE, "Funcion_Level::transfer - Info to be"
                 " appended\n ==> %20s %20s %4d %12.5f %12.5f %10s 0x%x; %d",
                 ri->dscp(), ri->file(), ri->line(), ri->time().get_stamp(),
                 ri->time().get_start(), ri->type(), ri->object(), in_level );

      int     tmp_level = levelnested;
      boolean result    = FALSE;           // assume unable to append

      // If unable to append due to mismatch in the level, decrement the level.
      // The problem most likely to occur is in the EXIT event.
      while(( in_level >= 0 ) && (( result = append( *ri, in_level )) == FALSE ))
      {
         in_level--;                     // in wrong level
         if( ri->exit() ) --tmp_level;    // tmp level nested
      } // while

      // Here, 2 ENTRYs and 3 EXITs, as follows:
      //      ENTRY1, ENTRY2,         EXIT3, EXIT2, EXIT1 or
      //      ENTRY1,       , ENTRY3, EXIT3, EXIT2, EXIT1 or
      //              ENTRY2, ENTRY3, EXIT3, EXIT2, EXIT1.
      // so one of the EXIT is not in any level, hence unable to append to the
      // function level.
      // Because of preprocessing of the level (assume to be in), need to
      // increment for the correct level counted
      if( ( in_level < 0 ) && ( result == FALSE ) && ri->exit() &&
          ( levelnested > 0 ))
         levelnested++;

      // Here, 3 ENTRYs and 2 EXITs, as follows:
      //      ENTRY1, ENTRY2, ENTRY3, EXIT3,        EXIT1 or
      //      ENTRY1, ENTRY2, ENTRY3,        EXIT2, EXIT1.
      // One of the ENTRY doesn't have an EXIT event, hence able to append to
      // the function level because of creation in ENTRY event.  Due to the
      // preprocessing of the level (assume to be in), need to adjust the level
      // correctly.
      if(( in_level >= 0 ) && ( result == TRUE ) && ri->exit() )
         levelnested = tmp_level;
   } // for iterator
   TR_DEBUG0( PROFILER, BIT_10, FALSE, "Function_Level::transfer - done" );
} // Function_Level::transfer */

//------------------------------------------------------------------------------

Iterator* Function_Level::create_iterator( void ) const
// PURPOSE: creates an iterator interface to the function level.
{
   return new Level_Iterator( this );
} // Function_Level::create_iterator */

//------------------------------------------------------------------------------

boolean Function_Level::append( const Region_Info& the_info,
                                unsigned int       the_level_index )
// RETURNS: TRUE, if able to append the given Region_Info to the correct level
//          that Region_Info is in.
// RECEIVE: the_info - region timer information to be stored in the function
//                     level array.
//          the_level_index - integer indicating the level in which the region
//                            timer information is to be stored.
{
   TR_DEBUG8( PROFILER, BIT_11, FALSE, "Funcion_Level::append - Info given\n"
              " ==> %20s %20s %4d %12.5f %12.5f %10s 0x%x; %d", the_info.dscp(),
              the_info.file(), the_info.line(), the_info.time().get_stamp(),
              the_info.time().get_start(), the_info.type(), the_info.object(),
              the_level_index );

   if( my_head == 0 )                               // no head, so creat one.
   {
      my_head = new Level_Node;
      EV_ASSERT0( my_head, "Unable to create the head of the LEVEL list" );
      my_tail = my_cur_ptr = my_head;
      my_nodes_used = 1;
      my_cur_pos   = 0;
   } // if no head

   unsigned int pos;                            // determine which level in node
   my_cur_ptr = get_cur( the_level_index, pos, my_cur_pos );// get current level
   TR_DEBUG5( PROFILER, BIT_11, FALSE,
              "Function_Level::append - which level in node\n"
              " ==> Used: %2d;  Level: %2d;  Curr: %2d 0x%x;  Pos: %2d",
              my_nodes_used, cardinality(), my_cur_pos, my_cur_ptr, pos );

   // unable to get current level due to the nodes created is not enough.
   if( my_cur_ptr == 0 )                
   {
      TR_DEBUG4( PROFILER, BIT_11, FALSE,
                 "Function_Level::append - not enough level so create more\n"
                 " ==> Used: %2d;  Tail: 0x%x;  Curr: %2d 0x%x",
                 my_nodes_used, my_tail, my_cur_pos, my_cur_ptr );

      unsigned int node_num = the_level_index / MAX_LEVEL_DEPTH;
      for( ; my_nodes_used <= node_num; my_nodes_used++ )       // create more nodes
      {
         my_tail->set_next_ptr( new Level_Node( my_tail, 0 ));
         EV_ASSERT0( my_tail->next_ptr(), "Unable to create another LEVEL node" );
         my_tail  = my_tail->next_ptr();
      } // for nodes to be created
      my_cur_ptr = my_tail;
      my_cur_pos = node_num;

      TR_DEBUG4( PROFILER, BIT_11, FALSE,
                 "Function_Level::append - new level after creating more node\n"
                 " ==> Used: %2d;  Tail: 0x%x;  Curr: %2d 0x%x",
                 my_nodes_used, my_tail, my_cur_pos, my_cur_ptr );
   } // if no cur

   boolean appendable = my_cur_ptr->append( the_info, pos );

   TR_DEBUG6( PROFILER, BIT_11, FALSE,
              "Function_Level::append - after adding info\n"
              " ==> Used: %2d;  Level: %2d;  Curr: %2d 0x%x;  Pos: %2d;  "
              " Success: %s", my_nodes_used, cardinality(), my_cur_pos,
              my_cur_ptr, pos, ( appendable ? "YES" : "NO" ));
   return appendable;
} // Function_Level::append */

//------------------------------------------------------------------------------

Level_Node* Function_Level::get_cur( unsigned int  the_index,
                                     unsigned int& the_pos,
                                     int&          the_cur_node
                                   ) const
// RETURNS: the level node in which the index given is.
// RECEIVE: the_index     - integer indicating which level node to be returned.
//          the_pos       - integer storing which position within the returned
//                          node is the correct position corresponds to the
//                          index given.  
//          the_cur_node - integer storing which position the returned node is
//                         relatively to the head of the list.
{
   the_pos = the_index % MAX_LEVEL_DEPTH;  // determine which level in node

   if( my_head == 0 )                       // no head, no current level
   {
      the_cur_node = -1;
      return 0;
   } // no head

   if( the_index < MAX_LEVEL_DEPTH )        // within the head itself
   {
      the_cur_node = 0;
      return my_head;
   } // if within the head node

   // index given is in one of nodes after head->next
   unsigned int node_num = the_index / MAX_LEVEL_DEPTH;  // which node for item
   if( node_num >= my_nodes_used )         // out of the range
   {
      the_cur_node = -1;
      return 0;
   } // if index given is out of range

   the_cur_node    = my_cur_pos;                 // get current node index
   Level_Node* cur = my_cur_ptr;                 // get current pointer

   // determine where to start -- from head or from tail.
   if(( cur == NULL ) && my_head )
   {
      the_cur_node = (( node_num < ( my_nodes_used / 2 )) ? 0 : my_nodes_used - 1 );
      cur          = (( the_cur_node == 0 ) ? my_head : my_tail );
   } // if no curr but has head

   for( ; (int)node_num > the_cur_node; the_cur_node++ ) cur = cur->next_ptr();
   for( ; (int)node_num < the_cur_node; the_cur_node-- ) cur = cur->prev_ptr();
   if( cur == NULL ) the_cur_node = -1;           // no nodes
   return cur;
} // Function_Level::get_cur */

//------------------------------------------------------------------------------

void Function_Level::destroy( void )
// PURPOSE: destroys the whole list.
{
   while( my_head )
   {
      Level_Node* killed = my_head;            // node to be recycled
      my_head            = my_head->next_ptr();
      if( killed ) delete killed;
   } // while
   
   my_head = my_tail = my_cur_ptr = 0;
   my_nodes_used = 0;                         // reset the node used
   my_cur_pos    = -1;                        // reset the current node number
} // Function_Level::destroy */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Function_Level& the_level )
// PURPOSE: prints out the level function.
// RECEIVE: os        - ouput stream where the function level is to be shown.
//          the_level - a list of function list.
// OUTPUT:  At level i-1
//            LEVEL INFO
//          End
//          At level i
//            LEVEL INFO
//          End
//          At level i+1
//            LEVEL INFO
//          End
{
   Iterator_Ptr it( the_level.create_iterator() );
   unsigned int level = 0;
   for( it->beginning(); !it->at_end(); it->forward() )
   {
      const Level_Info* li = ( Level_Info* )it->current_item();

      // check that level is not empty, skip any empty level, but the level
      // variable is not incremented.
      if( li != 0 && li->is_empty() == FALSE )
      {
         header_for_level( os );
         os << "At level " << level++ << endl;
         os << li << "End" << endl << endl;
      }
   } // for iterator
   return os;
} // overload operator<< for Function_Level */

//------------------------------------------------------------------------------

ostream& operator<<( ostream& os, const Function_Level* the_level )
// PURPOSE: prints out the level function.
// RECEIVE: os        - ouput stream where the function level is to be shown.
//          the_level - a list of function list.
// OUTPUT:  At level i-1
//            LEVEL INFO
//          End
//          At level i
//            LEVEL INFO
//          End
//          At level i+1
//            LEVEL INFO
//          End
{
   if( the_level == 0 ) return os;
   return operator<<( os, *the_level );
} // overload operator<< for Function_Level */

//==============================================================================
