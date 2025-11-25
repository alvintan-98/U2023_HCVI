////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Integer_List.hxx
// Created:     Nov 03, 1997
//
// Description: A list of integer and unsigned integer.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              11/03/97    Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: $ms/4gl/class/dll_method/Integer_List.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(INTEGER_LIST_HXX)
#define INTEGER_LIST_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <mtplib/ev_iostream.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/List_Template.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class Integer_Node
{
   public:
      Integer_Node( void );
      Integer_Node( int           the_value,
                    Integer_Node* the_prev_ptr,
                    Integer_Node* the_next_ptr );

      Integer_Node* prev_ptr( void ) const;
      Integer_Node* next_ptr( void ) const;
      void          set_prev_ptr( Integer_Node* the_ptr );
      void          set_next_ptr( Integer_Node* the_ptr );

      int           value( void ) const;

   private:
      int            my_integer;
      Integer_Node*  my_prev_ptr;
      Integer_Node*  my_next_ptr;
}; // class Integer_Node */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class UnsignedInt_Node
{
   public:
      UnsignedInt_Node( void );
      UnsignedInt_Node( unsigned int      the_value,
                        UnsignedInt_Node* the_prev_ptr,
                        UnsignedInt_Node* the_next_ptr );

      UnsignedInt_Node* prev_ptr( void ) const;
      UnsignedInt_Node* next_ptr( void ) const;
      void              set_prev_ptr( UnsignedInt_Node* the_ptr );
      void              set_next_ptr( UnsignedInt_Node* the_ptr );

      unsigned int      value( void ) const;

   private:
      unsigned int       my_integer;
      UnsignedInt_Node*  my_prev_ptr;
      UnsignedInt_Node*  my_next_ptr;
}; // class UnsignedInt_Node */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class Integer_List : public AbstractList
{
   public:
      Integer_List( void );
      ~Integer_List( void );

      unsigned int  cardinality( void ) const;
      int           is_member( int the_integer ) const;
      short         is_empty( void ) const;

      virtual Iterator* create_iterator( void ) const;

   private:
      void destroy( void );

      unsigned int   my_total_nodes;
      Integer_Node*  my_head;
      Integer_Node*  my_tail;

      Integer_Node*  my_curr;
      Integer_Node*  my_prev;

   // For Integer Iterator class only ============================================
      friend class Integer_Iterator;

      Integer_Node* get_head( void ) const;
      Integer_Node* get_tail( void ) const;
      Integer_Node* get_curr( void ) const;
      Integer_Node* get_prev( void ) const;
}; // class Integer_List */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class UnsignedInt_List : public AbstractList
{
   public:
      UnsignedInt_List( void );
      ~UnsignedInt_List( void );

      unsigned int  cardinality( void ) const;
      void          append( unsigned int the_integer );
      int           is_member( unsigned int the_integer ) const;
      short         is_empty( void ) const;

      virtual Iterator* create_iterator( void ) const;

   private:
      void destroy( void );

      unsigned int       my_total_nodes;
      UnsignedInt_Node*  my_head;
      UnsignedInt_Node*  my_tail;

      UnsignedInt_Node*  my_curr;
      UnsignedInt_Node*  my_prev;

   // For UnsignedInt Iterator class only ======================================
      friend class UnsignedInt_Iterator;

      UnsignedInt_Node* get_head( void ) const;
      UnsignedInt_Node* get_tail( void ) const;
      UnsignedInt_Node* get_curr( void ) const;
      UnsignedInt_Node* get_prev( void ) const;
}; // class UnsignedInt_List */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class Integer_Iterator : public Iterator
// Supporting multiple traversals of Integer_List.
{
   public:
      Integer_Iterator( const Integer_List* the_list ); // create interface
      ~Integer_Iterator( void );

      virtual void beginning( void );     // go to the first item in the list
      virtual void ending( void );        // go to the last item in the list

      virtual void forward( void );           // move forward 1 item
      virtual void backward( void );          // move backward 1 item
      virtual void advance( int the_step );   // move n items forward/backward

      virtual boolean beyond_begin( void ) const;  // if go beyond first node
      virtual boolean at_end( void ) const;        // if go after last node

      virtual void* current_item( void ) const;    // get current item

   private:
      const Integer_List* my_list;          // the list to be iterated
      int                 my_cur_index;     // index point to the current item

      int                 my_cur_pos;       // current item not necessary node
      Integer_Node*       my_cur_ptr;       // current pointer

      // number of items in the list at the time when creating this iterator.
      // Due to the list is able to append during the process of iterating, this
      // variable will be imposed as the stop point for the list.  This variable
      // is to ensure that any insertions after the iterator has been created
      // will not interfere with traversal.  The caution must be taken into
      // consideration when removal is possible in the list.
      unsigned int   my_num_items;
}; // class Integer_Iterator

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class UnsignedInt_Iterator : public Iterator
// Supporting multiple traversals of UnsignedInt_List.
{
   public:
      UnsignedInt_Iterator( const UnsignedInt_List* the_list );
      ~UnsignedInt_Iterator( void );

      virtual void beginning( void );     // go to the first item in the list
      virtual void ending( void );        // go to the last item in the list

      virtual void forward( void );           // move forward 1 item
      virtual void backward( void );          // move backward 1 item
      virtual void advance( int the_step );   // move n items forward/backward

      virtual boolean beyond_begin( void ) const;  // if go beyond first node
      virtual boolean at_end( void ) const;        // if go after last node

      virtual void* current_item( void ) const;    // get current item

   private:
      const UnsignedInt_List* my_list;        // the list to be iterated
      int                     my_cur_index;   // index point to the current item

      int                     my_cur_pos;     // current item not necessary node
      UnsignedInt_Node*       my_cur_ptr;     // current pointer

      // number of items in the list at the time when creating this iterator.
      // Due to the list is able to append during the process of iterating, this
      // variable will be imposed as the stop point for the list.  This variable
      // is to ensure that any insertions after the iterator has been created
      // will not interfere with traversal.  The caution must be taken into
      // consideration when removal is possible in the list.
      unsigned int   my_num_items;
}; // class UnsignedInt_Iterator

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const Integer_List& the_list );
std::ostream& operator<<( std::ostream& os, const Integer_List* the_list );

std::ostream& operator<<( std::ostream& os, const UnsignedInt_List& the_list );
std::ostream& operator<<( std::ostream& os, const UnsignedInt_List* the_list );

// INLINE DEFINITIONS **********************************************************
inline Integer_Node::Integer_Node( void )
   : my_integer( -1 ),
     my_prev_ptr( 0 ),
     my_next_ptr( 0 )
{} // Integer_Node::Integer_Node */

//------------------------------------------------------------------------------
inline Integer_Node* Integer_Node::prev_ptr( void ) const
{
   return my_prev_ptr;
} // Integer_Node::prev_ptr */

//------------------------------------------------------------------------------
inline Integer_Node* Integer_Node::next_ptr( void ) const
{
   return my_next_ptr;
} // Integer_Node::next_ptr */

//------------------------------------------------------------------------------
inline void Integer_Node::set_prev_ptr( Integer_Node* the_ptr )
{
   my_prev_ptr = the_ptr;
} // Integer_Node::set_prev_ptr */

//------------------------------------------------------------------------------
inline void Integer_Node::set_next_ptr( Integer_Node* the_ptr )
{
   my_next_ptr = the_ptr;
} // Integer_Node::set_next_ptr */

//------------------------------------------------------------------------------
inline int Integer_Node::value( void ) const
{
   return my_integer;
} // Integer_Node::value */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline UnsignedInt_Node::UnsignedInt_Node( void )
   : my_integer( 0 ),
     my_prev_ptr( 0 ),
     my_next_ptr( 0 )
{} // UnsignedInt_Node::UnsignedInt_Node */

//------------------------------------------------------------------------------
inline UnsignedInt_Node* UnsignedInt_Node::prev_ptr( void ) const
{
   return my_prev_ptr;
} // UnsignedInt_Node::prev_ptr */

//------------------------------------------------------------------------------
inline UnsignedInt_Node* UnsignedInt_Node::next_ptr( void ) const
{
   return my_next_ptr;
} // UnsignedInt_Node::next_ptr */

//------------------------------------------------------------------------------
inline void UnsignedInt_Node::set_prev_ptr( UnsignedInt_Node* the_ptr )
{
   my_prev_ptr = the_ptr;
} // UnsignedInt_Node::set_prev_ptr */

//------------------------------------------------------------------------------
inline void UnsignedInt_Node::set_next_ptr( UnsignedInt_Node* the_ptr )
{
   my_next_ptr = the_ptr;
} // UnsignedInt_Node::set_next_ptr */

//------------------------------------------------------------------------------
inline unsigned int UnsignedInt_Node::value( void ) const
{
   return my_integer;
} // UnsignedInt_Node::value */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline Integer_List::Integer_List( void )
   : my_total_nodes( 0 ),
     my_head( 0 ),
     my_tail( 0 ),
     my_curr( 0 ),
     my_prev( 0 )
{} // Integer_List::Integer_List */

//------------------------------------------------------------------------------
inline Integer_List::~Integer_List( void )
{
   destroy();
} // Integer_List::~Integer_List */

//------------------------------------------------------------------------------
inline unsigned int Integer_List::cardinality( void ) const
{
   return my_total_nodes;
} // Integer_List::cardinality */

//------------------------------------------------------------------------------
inline short Integer_List::is_empty( void ) const
{
   return( my_head == 0 );
} // Integer_List::is_empty */

//------------------------------------------------------------------------------
inline Integer_Node* Integer_List::get_head( void ) const
{
   return my_head;
} // Integer_List::get_head */

//------------------------------------------------------------------------------
inline Integer_Node* Integer_List::get_tail( void ) const
{
   return my_tail;
} // Integer_List::get_tail */

//------------------------------------------------------------------------------
inline Integer_Node* Integer_List::get_curr( void ) const
{
   return my_curr;
} // Integer_List::get_curr */

//------------------------------------------------------------------------------
inline Integer_Node* Integer_List::get_prev( void ) const
{
   return my_prev;
} // Integer_List::get_prev */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline UnsignedInt_List::UnsignedInt_List( void )
   : my_total_nodes( 0 ),
     my_head( 0 ),
     my_tail( 0 ),
     my_curr( 0 ),
     my_prev( 0 )
{} // UnsignedInt_List::UnsignedInt_List */

//------------------------------------------------------------------------------
inline UnsignedInt_List::~UnsignedInt_List( void )
{
   destroy();
} // UnsignedInt_List::~UnsignedInt_List */

//------------------------------------------------------------------------------
inline unsigned int UnsignedInt_List::cardinality( void ) const
{
   return my_total_nodes;
} // UnsignedInt_List::cardinality */

//------------------------------------------------------------------------------
inline short UnsignedInt_List::is_empty( void ) const
{
   return( my_head == 0 );
} // UnsignedInt_List::is_empty */

//------------------------------------------------------------------------------
inline UnsignedInt_Node* UnsignedInt_List::get_head( void ) const
{
   return my_head;
} // UnsignedInt_List::get_head */

//------------------------------------------------------------------------------
inline UnsignedInt_Node* UnsignedInt_List::get_tail( void ) const
{
   return my_tail;
} // UnsignedInt_List::get_tail */

//------------------------------------------------------------------------------
inline UnsignedInt_Node* UnsignedInt_List::get_curr( void ) const
{
   return my_curr;
} // UnsignedInt_List::get_curr */

//------------------------------------------------------------------------------
inline UnsignedInt_Node* UnsignedInt_List::get_prev( void ) const
{
   return my_prev;
} // UnsignedInt_List::get_prev */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline Integer_Iterator::~Integer_Iterator( void )
{
   my_cur_index = -1;
   my_list      = 0;          // since a pointer copier, can't delete
   my_cur_ptr   = 0;
   my_num_items = 0;
   my_cur_pos   = -1;
} // Integer_Iterator::~Integer_Iterator */

//------------------------------------------------------------------------------
inline void Integer_Iterator::beginning( void )
{
   my_cur_index = 0;
   my_cur_ptr   = my_list->get_head();
   my_cur_pos   = 0;
} // Integer_Iterator::beginning */

//------------------------------------------------------------------------------
inline void Integer_Iterator::ending( void )
{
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
} // Integer_Iterator::ending */

//------------------------------------------------------------------------------
inline void Integer_Iterator::forward( void )
{
   my_cur_pos++;
   if( my_cur_ptr )
   {
      my_cur_ptr = my_cur_ptr->next_ptr();
      my_cur_index++;
   }
} // Integer_Iterator::forward */

//------------------------------------------------------------------------------
inline void Integer_Iterator::backward( void )
{
   my_cur_pos--;
   if( my_cur_ptr )
   {
      my_cur_ptr = my_cur_ptr->prev_ptr();
      my_cur_index--;
   }
} // Integer_Iterator::backward */

//------------------------------------------------------------------------------
inline void Integer_Iterator::advance( int the_step )
{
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
} // Integer_Iterator::advance */

//------------------------------------------------------------------------------
inline boolean Integer_Iterator::beyond_begin( void ) const
{
   return (( my_cur_index < 0 ) ? TRUE : FALSE );
} // Integer_Iterator::beyond_beg */

//------------------------------------------------------------------------------
inline boolean Integer_Iterator::at_end( void ) const
{
   unsigned int items = my_list->cardinality();
   items = ( items < my_num_items ) ? items : my_num_items;
   return (( my_cur_index >= items ) ? TRUE : FALSE );
} // Integer_Iterator::at_end */

//------------------------------------------------------------------------------
inline void* Integer_Iterator::current_item( void ) const
{
   return (( !beyond_begin() && !at_end() ) ? ( void* )my_cur_ptr : 0 );
} // Integer_Iterator::current_item */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

inline UnsignedInt_Iterator::~UnsignedInt_Iterator( void )
{
   my_cur_index = -1;
   my_list      = 0;          // since a pointer copier, can't delete
   my_cur_ptr   = 0;
   my_num_items = 0;
   my_cur_pos   = -1;
} // UnsignedInt_Iterator::~UnsignedInt_Iterator */

//------------------------------------------------------------------------------
inline void UnsignedInt_Iterator::beginning( void )
{
   my_cur_index = 0;
   my_cur_ptr   = my_list->get_head();
   my_cur_pos   = 0;
} // UnsignedInt_Iterator::beginning */

//------------------------------------------------------------------------------
inline void UnsignedInt_Iterator::ending( void )
{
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
} // UnsignedInt_Iterator::ending */

//------------------------------------------------------------------------------
inline void UnsignedInt_Iterator::forward( void )
{
   my_cur_pos++;
   if( my_cur_ptr )
   {
      my_cur_ptr = my_cur_ptr->next_ptr();
      my_cur_index++;
   }
} // UnsignedInt_Iterator::forward */

//------------------------------------------------------------------------------
inline void UnsignedInt_Iterator::backward( void )
{
   my_cur_pos--;
   if( my_cur_ptr )
   {
      my_cur_ptr = my_cur_ptr->prev_ptr();
      my_cur_index--;
   }
} // UnsignedInt_Iterator::backward */

//------------------------------------------------------------------------------
inline void UnsignedInt_Iterator::advance( int the_step )
{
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
} // UnsignedInt_Iterator::advance */

//------------------------------------------------------------------------------
inline boolean UnsignedInt_Iterator::beyond_begin( void ) const
{
   return (( my_cur_index < 0 ) ? TRUE : FALSE );
} // UnsignedInt_Iterator::beyond_beg */

//------------------------------------------------------------------------------
inline boolean UnsignedInt_Iterator::at_end( void ) const
{
   unsigned int items = my_list->cardinality();
   items = ( items < my_num_items ) ? items : my_num_items;
   return (( my_cur_index >= items ) ? TRUE : FALSE );
} // UnsignedInt_Iterator::at_end */

//------------------------------------------------------------------------------
inline void* UnsignedInt_Iterator::current_item( void ) const
{
   return (( !beyond_begin() && !at_end() ) ? ( void* )my_cur_ptr : 0 );
} // UnsignedInt_Iterator::current_item */

//------------------------------------------------------------------------------
#endif // INTEGER_LIST_HXX
