////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      SMemArray.hxx
// Created:     Mar 24, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/03/24       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SMEMARRAY_HXX)
#define SMEMARRAY_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
#include "Shmptr.hxx"
#include <mtplib/ev_iostream.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************
template<template<class V> class T, class V> class EV_AryBase;

// CLASS DECLARATION ***********************************************************
// Class T -- must have both copy constructor and assigment operator
template<class T> class SMemArray
{
   public:
      SMemArray( void );
      ~SMemArray( void ) { destroy(); }

      const T& operator[]( unsigned the_index ) const;

      void destroy( void );

      unsigned getAlloc( void ) const { return my_alloc; }

      bool isNull( unsigned the_index ) const;
      void setNull( unsigned the_index );

      void DebugDump( int the_indent = 0 ) const;

      static T*   copy( const T& the_obect );
      static void destruct( T*& the_killed );
      static void destruct( shmptr& the_killed );

   private:
      bool within( unsigned the_index ) const
      { return bool(( 0 <= the_index ) && ( the_index < my_alloc )); }
      shmptr* getArray( void ) const { return ( shmptr* )my_array.dref(); }

      void resize( unsigned the_required );

      T*  get( unsigned the_index ) const;
      shmptr& operator[]( unsigned the_index )
      {
         if( within( the_index )) return ( shmptr& )( getArray()[the_index] );
         return ( shmptr& )my_empty;
      }

      unsigned   my_alloc;     // max number of elements
      shmptr     my_array;
      shmptr     my_empty;

      friend class EV_AryBase< ::SMemArray, T >;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
template<class T>
inline
SMemArray<T>::SMemArray( void )
   : my_alloc( 0 ),
     my_array(),
     my_empty()
{
   my_empty.malloc( sizeof( T ), BASE_SHMINFO );
   memset( my_empty.dref(), 0, sizeof( T ));
}

//------------------------------------------------------------------------------
template<class T>
inline
const T& SMemArray<T>::operator[]( unsigned the_index ) const
{
   if( within( the_index )) return *( get( the_index ));
   return *(( T* )my_empty.dref() );
}

//------------------------------------------------------------------------------
template<class T>
inline
void SMemArray<T>::destroy( void )
{
   if( !my_array.IsNull() )
   {
      shmptr* ary = getArray();
      for( unsigned ii = 0; ii < my_alloc; ++ii )
      {
         if( !ary[ii].IsNull() ) ary[ii].free();
         ary[ii].SetNull();
      }
      my_array.free();
   }

   my_array.SetNull();
   my_alloc = 0;
}

//------------------------------------------------------------------------------
template<class T>
inline
T* SMemArray<T>::get( unsigned the_index ) const
{
   return( within( the_index ) ? ( T* )( getArray()[the_index].dref() ) : NULL );
}

//------------------------------------------------------------------------------
template<class T>
inline
bool SMemArray<T>::isNull( unsigned the_index ) const
{
   return bool( within( the_index )
                ? ( getArray()[the_index] ).IsNull()
                : true );
}

//------------------------------------------------------------------------------
template<class T>
inline
void SMemArray<T>::setNull( unsigned the_index )
{
   if( within( the_index )) ( getArray()[the_index] ).SetNull();
}

//------------------------------------------------------------------------------
template<class T>
inline
void SMemArray<T>::resize( unsigned the_required )
{
   if( the_required > my_alloc )
   {
      shmptr tmp( the_required * sizeof( shmptr ), BASE_SHMINFO );
      memset( tmp.dref(), 0, sizeof( shmptr ) * the_required );

      if( my_alloc > 0 )
         memcpy( tmp.dref(), my_array.dref(), sizeof( shmptr ) * my_alloc );

      if( !my_array.IsNull() ) my_array.free();

      my_alloc = the_required;
      my_array = tmp;
   }
}

//------------------------------------------------------------------------------
template<class T>
inline
T* SMemArray<T>::copy( const T& the_object )
{
   shmptr sm( sizeof( T ), BASE_SHMINFO );
   T* obj = ( T* )sm.dref();
   memset( reinterpret_cast<void*>(obj), 0, sizeof( T ));
   *obj = the_object;
   return obj;
}

//------------------------------------------------------------------------------
template<class T>
inline
void SMemArray<T>::destruct( T*& the_killed )
{
   shmptr ptr( the_killed );
   destruct( ptr );
}

//------------------------------------------------------------------------------
template<class T>
inline
void SMemArray<T>::destruct( shmptr& the_killed )
{
   if( !the_killed.IsNull() )
   {
      (( T* )( the_killed.dref() ))->~T();
      the_killed.free();
   }
   the_killed.SetNull();
}

//------------------------------------------------------------------------------
template<class T>
inline
void SMemArray<T>::DebugDump( int the_indent ) const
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

   std::cout << buf << "SMemArray<T><" << std::setw( 8 ) << std::hex << this
        << std::dec << "> size(" << sizeof( SMemArray<T> ) << "); "
        << "myAlloc<" << std::setw( 2 ) << my_alloc << ">," << std::endl;
   std::cout << buf << "   myEmpty<" << std::setw( sizeof(uintptr_t) * 2 ) << std::hex << uintptr_t( my_empty.dref())  // 32_to_64_porting
        << std::dec << "," << my_empty.to_cmd_line() << ">" << std::endl;
   std::cout << buf << "   myArray<" << std::setw( sizeof(uintptr_t) * 2 ) << std::hex << uintptr_t( my_array.dref())  // 32_to_64_porting
        << std::dec << "," << my_array.to_cmd_line() << ">" << std::endl;
   for( unsigned ii = 0; ii < my_alloc; ++ii )
   {
      std::cout << buf << "   myArray[" << std::setw( 2 ) << ii << "]: <"
           << std::setw( 8 ) << std::hex << get( ii ) << std::dec << ","
           << getArray()[ii].to_cmd_line()  << "> ... " << std::endl;
      if( !isNull( ii ) ) get( ii )->DebugDump( the_indent + 2 );
   }

   if( buf ) delete[] buf;
}

//------------------------------------------------------------------------------
#endif // SMEMARRAY_HXX
