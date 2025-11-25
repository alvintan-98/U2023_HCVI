////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      VMemArray.hxx
// Created:     Mar 21, 2008
//
// Description:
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

#if !defined(VMEMARRAY_HXX)
#define VMEMARRAY_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <string.h>

#include <mtplib/ev_iostream.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
// Class T -- must have both copy constructor and assigment operator
template<class T> class VMemArray 
{
   public:
      VMemArray( void );
      ~VMemArray( void ) { destroy(); }

      const T& operator[]( unsigned the_index ) const;

      void destroy( void );

      unsigned getAlloc( void ) const { return my_alloc; }

      bool isNull( unsigned the_index ) const;
      void setNull( unsigned the_index );

      void DebugDump( int the_indent = 0 ) const;

      static T*   copy( const T& the_obect );
      static T*   create( void );
      static void destruct( T*& the_killed );

   private:
      bool within( unsigned the_index ) const
      { return bool(( 0 <= the_index ) && ( the_index < my_alloc )); }

      void resize( unsigned the_required );

      T*  get( unsigned the_index ) const;
      T*& operator[]( unsigned the_index )
      {
         if( within( the_index )) return my_array[the_index];
         return my_empty;
      }

      unsigned   my_alloc;     // max number of elements
      T**        my_array;
      T*         my_empty;

      template<template<class F> class A, class F> friend class EV_AryBase;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
template<class T>
inline
VMemArray<T>::VMemArray( void )
   : my_alloc( 0 ),
     my_array( NULL ),
     my_empty( NULL )
{}

//------------------------------------------------------------------------------
template<class T>
inline
const T& VMemArray<T>::operator[]( unsigned the_index ) const
{
   if( within( the_index )) return *( my_array[the_index] );
   return *my_empty;
}

//------------------------------------------------------------------------------
template<class T>
inline
void VMemArray<T>::destroy( void )
{
   if( my_array )
   {
      for( unsigned ii = 0; ii < my_alloc; ++ii )
      {
         if( my_array[ii] ) delete my_array[ii];
         my_array[ii] = NULL;
      }
      delete[] my_array;
   }

   my_array = NULL;
   my_alloc = 0;
}

//------------------------------------------------------------------------------
template<class T>
inline
T* VMemArray<T>::get( unsigned the_index ) const
{
   return( within( the_index ) ? my_array[the_index] : NULL );
}

//------------------------------------------------------------------------------
template<class T>
inline
bool VMemArray<T>::isNull( unsigned the_index ) const
{
   return bool( within( the_index )
                ? my_array[the_index] == NULL
                : true );
}

//------------------------------------------------------------------------------
template<class T>
inline
void VMemArray<T>::setNull( unsigned the_index )
{
   if( within( the_index )) my_array[the_index] = NULL;
}

//------------------------------------------------------------------------------
template<class T>
inline
void VMemArray<T>::resize( unsigned the_required )
{
   if( the_required > my_alloc )
   {
      T** tmp = new T*[the_required];
      memset( tmp, 0, sizeof( T* ) * the_required );

      for( unsigned ii = 0; ii < my_alloc; ++ii )
      {
         tmp[ii] = my_array[ii];
         my_array[ii] = NULL;
      }

      if( my_array ) delete[] my_array;

      my_alloc = the_required;
      my_array = tmp;
   }
}

//------------------------------------------------------------------------------
template<class T>
inline
T* VMemArray<T>::copy( const T& the_object )
{
   return new T( the_object );
}

//------------------------------------------------------------------------------
template<class T>
inline
T* VMemArray<T>::create( void )
{
   return new T();
}

//------------------------------------------------------------------------------
template<class T>
inline
void VMemArray<T>::destruct( T*& the_killed )
{
   if( the_killed ) delete the_killed;
   the_killed = NULL;
}

//------------------------------------------------------------------------------
template<class T>
inline
void VMemArray<T>::DebugDump( int the_indent ) const
{
   int   len = ( the_indent * 3 ) + 1;
   char* buf = new char[len];
   memset( buf, 0, sizeof( char ) * len );
   for( int ii = 0; ii < the_indent; ++ii )
   {
      int jj = ii * 3;
      buf[jj]   = ' ';
      buf[jj+1] = ' ';
      buf[jj+2] = ' ';
   }

   std::cout << buf << "VMemArray<T><" << std::setw( 8 ) << std::hex << this
        << std::dec << "> size(" << sizeof( VMemArray<T> ) << "); "
        << "myAlloc<" << std::setw( 2 ) << my_alloc << ">," << std::endl;
   std::cout << buf << "   myEmpty<" << std::setw( 8 ) << std::hex << my_empty << std::dec << ">" << std::endl;
   std::cout << buf << "   myArray<" << std::setw( 8 ) << std::hex << my_array << std::dec << ">" << std::endl;
   for( unsigned ii = 0; ii < my_alloc; ++ii )
   {
      std::cout << buf << "   myArray[" << std::setw( 2 ) << ii << "]: <"
           << std::setw( 8 ) << std::hex << my_array[ii] << std::dec << "> ... " << std::endl;
      if( my_array[ii] ) my_array[ii]->DebugDump( the_indent + 2 );
   }
   if( buf ) delete[] buf;
}

//------------------------------------------------------------------------------

#endif // VMEMARRAY_HXX
