////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EV_AryBase.hxx
// Created:     Mar 21, 2008
//
// Description: EV_AryBase is a template array class
//   Class T is the array class whose element is of class V.  The T will do it
//   own memory allocation and keeps track of how many has been allocated.
//
//   Class V must have copy constructor and assigment operator
//   Class T must have the following methods:
//      static V* copy*( const V& ) -- to allocate a memory for element V
//      static void destruct( V*& ) -- to reclai the memory space created by copy()
//      void destroy()              -- to destroy the array
//      unsigned getAlloc( void )   -- to return the num allocated elements
//      bool isNull( unsigned )     -- to check if the element is NULL pointer
//      void setNull( unsigned )    -- to set the element to NULL pointer
//      bool within( unsigned )     -- to check the index is within allocated size
//      void resize( unsigned )     -- to create an array for that num elements
//      V* get( unsigned )          -- to get the pointer to the element
//      T*& operator[]( unsigned )  -- to get the address that holds the element
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/03/21       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EV_ARYBASE_HXX)
#define EV_ARYBASE_HXX

#include <stddef.h>
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
// Class V -- must have both copy constructor and assigment operator
// Class T -- The array class whose element is of class V.
template<template<class V> class T, class V> class EV_AryBase
{
   public:
      EV_AryBase( unsigned the_step = 1, unsigned the_start = 0 );
      EV_AryBase( const EV_AryBase<T,V>& the_ary );
      ~EV_AryBase( void );

      EV_AryBase<T,V>& operator=( const EV_AryBase<T,V>& the_other );

      V& operator[]( unsigned the_index );
      const V& operator[]( unsigned the_index ) const;
      V* get( unsigned the_index ) const;

      bool destroy( void );  // delete the storage
      bool clear( void );    // delete all the element, not the storage
      bool isNull( unsigned the_index ) const;

      unsigned getAlloc( void ) const { return my_array.getAlloc(); }
      unsigned getTotal( void ) const { return my_total; }
      unsigned getStepSize( void ) const { return my_steps; }
      void     setStepSize( unsigned the_step ) { my_steps = the_step; }

      int largestDefined( void ) const { return my_last; }

      // Will look for NULL element within the allocated array. -1 means all
      // cells has element
      int findEmpty( unsigned the_start = 0 ) const;
      int findItem( const V& the_object ) const;

      // Add to the end of the array
      unsigned add( const V& the_object );
      V& create( void );  // class V must have default constructor

      // Insert at the index, all elements will be move one cells from the index.
      unsigned insert( unsigned the_index, const V& the_object );

      // Remove and destroy the element, and set to NULL
      bool remove( unsigned the_index );

      // Replace and destroy the element, and create a new element from the
      // object.
      bool replace( unsigned the_index, const V& the_object );

      // Move a total number of elements from the_from into the to
      bool move( unsigned the_from, unsigned the_num, unsigned the_to,
                 bool the_compress = false );

      // Remove but do not destory the element, and set to NULL.  The caller
      // needs to do the memory cleanup.
      V* nullout( unsigned the_index );
      V* setNull( unsigned the_index ) { return nullout( the_index ); }

      // To do the memory cleanup on the pointer returns by nullout()/setNull().
      static bool destruct( V*& the_ptr );

      // After remove & destroy the item at the_index, all the element will be
      // move one element up (i.e., item[the_index+1] will be at item[the_index]
      bool squeeze( unsigned the_index );

      // move all non-null element to the beginning, leaving no NULl element in
      // between.  The largestDefined() + 1 == total element.
      bool compress( void );

      // swap the two elements
      bool swap( unsigned the_left, unsigned the_right );

      // resize the array to the index given.  This can be use to grow the array
      // as well.
      void presize( unsigned the_index );

      void DebugDump( int the_indent = 0 ) const;

   private:
      bool within( unsigned the_index ) const
      { return bool(( 0 <= the_index ) && ( static_cast<int>( the_index ) <= my_last )); }

      unsigned requiredSize( unsigned the_ask ) const
      {
         return( (( my_steps > 1 ) && ( the_ask >= 0 ))
                 ? ((( the_ask / my_steps ) + 1 ) * my_steps )
                 : ( the_ask + 1 ));
      }

      unsigned my_total;
      unsigned my_steps;
      int      my_last;
      T<V>     my_array;
      V        my_empty;
};


// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
template<template<class V> class T, class V>
inline
EV_AryBase<T,V>::EV_AryBase( unsigned the_step, unsigned the_start )
   : my_total( 0 ),
     my_steps( the_step ),
     my_last( -1 ),
     my_array(),
     my_empty()
{
   my_array.resize( requiredSize( the_start ));
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
EV_AryBase<T,V>& EV_AryBase<T,V>::operator=( const EV_AryBase<T,V>& the_ary )
{
   if( this != &the_ary )
   {
      destroy();

      my_total = the_ary.my_total;
      my_steps = the_ary.my_steps;
      my_last  = the_ary.my_last;
      my_empty = the_ary.my_empty;

      my_array.resize( the_ary.getAlloc() );
      for( int ii = 0; ii <= my_last; ++ii )
         if( !the_ary.my_array.isNull( ii ))
            my_array[ii] = T<V>::copy( the_ary.my_array[ii] );
   }

   return( *this );
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
EV_AryBase<T,V>::EV_AryBase( const EV_AryBase<T,V>& the_ary )
   : my_total( 0 ),
     my_steps( 0 ),
     my_last( -1 ),
     my_array(),
     my_empty()
{
   operator=( the_ary );
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
EV_AryBase<T,V>::~EV_AryBase( void )
{
   my_total = 0;
   my_steps = 0;
   my_last  = -1;
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
const V& EV_AryBase<T,V>::operator[]( unsigned the_index ) const
{
   if( my_array.isNull( the_index )) return my_empty;
   return my_array[the_index];
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
V& EV_AryBase<T,V>::operator[]( unsigned the_index )
{
   if( my_array.isNull( the_index )) throw 1;
   return *( my_array.get( the_index ));
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
V* EV_AryBase<T,V>::get( unsigned the_index ) const
{
   return( my_array.isNull( the_index ) ? NULL : my_array.get( the_index ));
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
bool EV_AryBase<T,V>::destroy( void )
{
   my_total = 0;
   my_last  = -1;
   my_array.destroy();
   return true;
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
bool EV_AryBase<T,V>::clear( void )
{
   for( int ii = 0; ii <= my_last; ++ii )
      if( !my_array.isNull( ii ))
      {
         T<V>::destruct( my_array[ii] );
         my_array.setNull( ii );
      }

   my_total = 0;
   my_last  = -1;
   return true;
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
bool EV_AryBase<T,V>::isNull( unsigned the_index ) const
{
   return my_array.isNull( the_index );
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
int EV_AryBase<T,V>::findEmpty( unsigned the_start ) const
{
   if( my_last <= 0 ) return ( my_last + 1 );

   for( unsigned ii = the_start; ii < getAlloc(); ++ii )
      if( my_array.isNull( ii )) return ii;

   return -1;
}

//------------------------------------------------------------------------------
template<template<class E> class T, class V>
inline
int EV_AryBase<T,V>::findItem( const V& the_object ) const
{
   for( int ii = 0; ii <= my_last; ++ii )
      if( !my_array.isNull( ii ) && ( the_object == my_array[ii] ))
         return ii;

   return -1;
}

//------------------------------------------------------------------------------
template<template<class E> class T, class V>
inline
unsigned EV_AryBase<T,V>::add( const V& the_object )
{
   ++my_last;
   my_array.resize( requiredSize( my_last ));
   my_array[my_last] = T<V>::copy( the_object );
   ++my_total;
   return my_total;
}

//------------------------------------------------------------------------------
template<template<class E> class T, class V>
inline
V& EV_AryBase<T,V>::create( void )
{
   ++my_last;
   my_array.resize( requiredSize( my_last ));
   my_array[my_last] = T<V>::create();
   ++my_total;
   return *( my_array.get( my_last ));
}

//------------------------------------------------------------------------------
template<template<class E> class T, class V>
inline
unsigned EV_AryBase<T,V>::insert( unsigned the_index, const V& the_object )
{
   unsigned max = ( static_cast<int>( the_index ) < my_last ? ( my_last + 1 ) : the_index );
   my_array.resize( requiredSize( max ));

   // moving all element
   for( unsigned ii = my_last+1; ii > the_index; --ii )
      my_array[ii] = my_array.get( ii-1 );

   my_array[the_index] = T<V>::copy( the_object );
   ++my_last;  // because last is increment by one
   ++my_total;
   if(( int )the_index > my_last ) my_last = the_index;
   return my_total;
}

//------------------------------------------------------------------------------
template<template<class E> class T, class V>
inline
bool EV_AryBase<T,V>::remove( unsigned the_index )
{
   if( !my_array.within( the_index )) return false;
   if( my_array.isNull( the_index )) return true;

   V* ptr = nullout( the_index );
   T<V>::destruct( ptr );
   return true;
}

//------------------------------------------------------------------------------
template<template<class E> class T, class V>
inline
bool EV_AryBase<T,V>::replace( unsigned the_index, const V& the_object )
{
   if( !my_array.within( the_index )) return false;

   bool prevNull = my_array.isNull( the_index );
   if( !prevNull ) T<V>::destruct( my_array[the_index] );
   my_array[the_index] = T<V>::copy( the_object );
   if( prevNull ) ++my_total;

   // Because of replacing any index after the last element, that element will
   // definitely be the last one
   if( my_last < int( the_index )) my_last = the_index;
   return true;
}

//------------------------------------------------------------------------------
template<template<class E> class T, class V>
inline
bool EV_AryBase<T,V>::move( unsigned the_from, unsigned the_num,
                            unsigned the_to,   bool the_compress  )
{
   // Want to move array from the_from which is not within range.
   if( !my_array.within( the_from )) return false;

   // Request to move zero element, do nothing
   // Request to move into the same location, do nothing
   if(( the_num <= 0 ) || ( the_from == the_to ))
   {
      if( the_compress ) compress();
      return true;
   }

   // Request to move more element than there is, so change the_num to be upto
   // elements allowed.
   if(( the_from + the_num ) > my_array.getAlloc() )
      the_num = my_array.getAlloc() - the_from;

   // Request to move into location where array doesn't have enought space to
   // store, so resize the array.
   if(( the_to + the_num ) > my_array.getAlloc() )
      my_array.resize( the_to + the_num );

   unsigned from = the_from;
   unsigned into = the_to;
   unsigned amnt = the_num;

   // Request to move from lower index to higher index
   if( the_from < the_to )
   {
      from = the_from + the_num;
      into = the_from;
      amnt = the_to - the_from;
   }

   unsigned end = from + amnt;
   if( my_array.getAlloc() < end ) end = my_array.getAlloc();

   for( unsigned ii = from; ii < end; ++ii )
   {
      V* ptr = my_array.get( ii );
      unsigned to = ( ii - from ) + into;
      for( unsigned jj = ii; jj > to; --jj )
         my_array[jj] = my_array.get( jj - 1 );
      my_array[to] = ptr;
   }

   bool last = false;
   for( unsigned ii = my_array.getAlloc() - 1; !last; --ii )
      if( !my_array.isNull( ii ))
      {
         my_last = ii;
         last    = true;
      }

   if( the_compress ) compress();
   return true;
}

//------------------------------------------------------------------------------
template<template<class E> class T, class V>
inline
V* EV_AryBase<T,V>::nullout( unsigned the_index )
{
   if( !my_array.within( the_index )) return NULL;
   if( my_array.isNull( the_index )) return NULL;

   V* ptr = my_array.get( the_index );
   my_array.setNull( the_index );

   --my_total;
   for( int ii = my_last; ii >= 0; --ii )
      if( !my_array.isNull( ii ))
      {
         my_last = ii;
         return ptr;
      }

   my_last = -1;
   return ptr;
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
bool EV_AryBase<T,V>::destruct( V*& the_ptr )
{
   T<V>::destruct( the_ptr );
   the_ptr = NULL;
   return true;
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
bool EV_AryBase<T,V>::squeeze( unsigned the_index )
{
   if( remove( the_index ))
   {
      if( (int)the_index < my_last )
      {
         for( int ii = the_index; ii < my_last; ++ii )
            my_array[ii] = my_array.get( ii+1 );
         my_array.setNull( my_last );
         --my_last;
      }
      return true;
   }

   return false;
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
bool EV_AryBase<T,V>::compress( void )
{
   if( my_last <= 0 ) return true;

   for( int empty = 0; empty <= my_last; ++empty )
      if( my_array.isNull( empty ) )
      {
         bool found = false;
         for( int filled = empty + 1; !found && ( filled <= my_last ); ++filled )
            if( !my_array.isNull( filled ) )
            {
               my_array[empty] = my_array.get( filled );
               my_array.setNull( filled );
               found = true;
            }
      }

   int prev = my_last;
   my_last = -1;
   for( ; ( my_last < 0 ) && ( prev >= 0 ); --prev )
      if( !my_array.isNull( prev )) my_last = prev;

   return true;
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
bool EV_AryBase<T,V>::swap( unsigned the_left, unsigned the_right )
{
   if( !my_array.within( the_left ) || !my_array.within( the_right ))
      return false;

   V* tmp = my_array.get( the_left );
   my_array[the_left]  = my_array.get( the_right );
   my_array[the_right] = tmp;

   unsigned max = ( the_left < the_right ? the_right : the_left );

   if( my_last <= int( max ))
      for( int ii = max; ii >= 0; --ii )
         if( !my_array.isNull( ii ))
         {
            my_last = ii;
            return true;
         }

   return true;
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
void EV_AryBase<T,V>::presize( unsigned the_index )
{
   my_array.resize( requiredSize( the_index ));
}

//------------------------------------------------------------------------------
template<template<class V> class T, class V>
inline
void EV_AryBase<T,V>::DebugDump( int the_indent ) const
{
   EV_String indent( the_indent, "   " );
   std::cout << indent << "EV_AryBase<T,E><" << std::setw( 8 ) << std::hex << this
        << std::dec << "> size(" << sizeof( EV_AryBase<T,V> ) << ");" << std::endl
        << indent << "   myTotal(" << std::setw( 2 ) << my_total << ")," << std::endl
        << indent << "   mySteps(" << std::setw( 2 ) << my_steps << ")," << std::endl 
        << indent << "   myLast (" << std::setw( 2 ) << my_last  << ")," << std::endl
        << indent << "   myEmpty<" << std::setw( 8 ) << std::hex << &my_empty << std::dec << ">" << std::endl;
   my_empty.DebugDump( the_indent + 2 );
   std::cout << indent << "   myArray<" << std::setw( 8 ) << std::hex << &my_array << std::dec << ">" << std::endl;
   my_array.DebugDump( the_indent + 2 );
}

//==============================================================================
#endif // EV_ARYBASE_HXX
