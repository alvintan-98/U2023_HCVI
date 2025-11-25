////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      List_Template.hxx
// Created:     Oct 31, 1996
//
// Description: This file is for List and Iterator implementation.  There is an
//              Iterator proxy.  The Iterator proxy is an iterator pointer for
//              making sure that iterator pointer created get deleted.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              10/31/96    Initial implementation by rajanee
//______________________________________________________________________________
//
// NOTES:       When creating an iterator class, take into a consideration the
//              danger of modifying a list object while traversing it.  One
//              example is inserting an element into a list while traversing
//              that list.  The effect is an infinite loop of traversing because
//              of no ending.
//______________________________________________________________________________
//
// Definition for member functions for Iterator abstract class:
//    beginning        moves to the beginning of the object.
//
//    ending           moves to the ending of the object.
//
//    forward          moves one step forward.
//
//    backward         moves one step backward.
//
//    advance          moves n steps forward or backward.
//
//    beyond_begin     checks if move beyond the beginning of the object.
//
//    at_end           checks if go beyond the end of the object.
//
//    current_item     returns void* for pointing to the current object.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: No source file because this is an abstract class.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef LIST_TEMPLATE_HXX
#define LIST_TEMPLATE_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <stddef.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <mtplib/mtp_boolean.h>

// CLASS DECLARATION ***********************************************************

class Iterator
// Abstract class for supporting multiple traversals of list.
{
   public:
      virtual ~Iterator() {}
      virtual void beginning( void ) = 0;        // point to the beginning
      virtual void ending( void )    = 0;        // point to the end

      virtual void forward( void )  = 0;         // move forward
      virtual void backward( void ) = 0;         // move backward
      virtual void advance( int the_step ) = 0;  // move forward/backard n steps

      virtual boolean beyond_begin( void ) const = 0;  // if go beyond beginning
      virtual boolean at_end( void ) const       = 0;  // if go after ending

      virtual void* current_item( void ) const = 0;    // get current item
}; // class Iterator

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class Iterator_Ptr
// This class is a proxy for the Iterator pointer to make sure iterator get
// deleted.
{
   public:
      Iterator_Ptr( Iterator* the_iterator_ptr = NULL );  // create a pointer copy
      ~Iterator_Ptr( void );                       // clean up pointer

      Iterator* operator->( void );           // overload reference
      Iterator& operator*( void );            // overload reference

      void set(Iterator * ptr)
      {
         delete my_iterator;
         my_iterator = ptr;
      }
      Iterator * get() const { return my_iterator; }
   private:
      // to avoid multiple of iteration
      Iterator_Ptr( const Iterator_Ptr& );
      Iterator_Ptr& operator=( const Iterator_Ptr& );
      
      Iterator* my_iterator;
}; // class Iterator_Ptr

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class AbstractList
// Abstract class for list for having an iterator interface.
{
   public:
      virtual ~AbstractList() {}
      virtual Iterator* create_iterator( void ) const = 0;
}; // class AbstractList

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

inline Iterator_Ptr::Iterator_Ptr( Iterator* the_iterator_ptr )
   : my_iterator( the_iterator_ptr )
{} // Iterator_Ptr::Iterator_Ptr */

//------------------------------------------------------------------------------

inline Iterator_Ptr::~Iterator_Ptr( void )
{
   delete my_iterator;           // make sure it gets deleted properly
} // Iterator_Ptr::~Iterator_Ptr */

//------------------------------------------------------------------------------

inline Iterator* Iterator_Ptr::operator->( void )
{
   return my_iterator;
} // Iterator_Ptr::operator-> */

//------------------------------------------------------------------------------

inline Iterator& Iterator_Ptr::operator*( void )
{
   return *my_iterator;
} // Iterator_Ptr::operator* */

//------------------------------------------------------------------------------

#endif // LIST_TEMPLATE_HXX
