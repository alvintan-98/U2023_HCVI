////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      VMemory.cxx
// Created:     Jul 14, 2003
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/14/03  rst  Initial implementation by rajanee
//              08/10/04  dls  Diana: Separated into header and source files
//                             added needed #includes
//
////////////////////////////////////////////////////////////////////////////////

#ifndef VMEMORY_HXX
#define VMEMORY_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <ptrKprTypeDefs.hxx>
#include <mtplib/evx_typedefs.hxx>

// CLASS DECLARATION ***********************************************************
class VMemDisplay
{
   public:
      VMemDisplay( void );
      ~VMemDisplay( void );
      const VMemDisplay& operator++( void ) { my_pointers++; return ( *this ); }
      const VMemDisplay& operator--( void ) { my_pointers--; return( *this ); }

   private:
      int my_pointers;
}; // class VMemDisplay */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class VMem
{
   public:
      VMem( void );
      ~VMem( void );

      static void* create( unsigned the_size, int the_added_array = 0 );
      static void* memory( int the_index );
      static void* memory( int the_key, int the_offset );
      static void  locate( const void* the_ptr, unsigned32 &the_key, 
                           unsigned32 &the_offset );
      static void  destroy( void* the_ptr );

      static int   position( void* the_ptr );

   private:
      VMem( unsigned the_size, int the_index );

      void* operator new( size_t, void* the_buf ) { return the_buf; }
      void  removeMemory( void );

      VMem*     my_prev;
      VMem*     my_next;
      unsigned  my_size;          // Size requested
      int       my_indx;

      static VMem*               my_head;
      static VMem*               my_tail;
      static StringKeeper        my_memory;

      friend VMemDisplay::~VMemDisplay( void );
      static void cleanupAllMemory( void );
}; // class VMem */


extern int using_VMemory( void );
extern void* get_VMemory( int key, int offset );

#endif
