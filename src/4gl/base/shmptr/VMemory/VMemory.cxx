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

#include "VMemory.hxx"
#include <dev/VirtArray.h>
#include <shmem_struct.h>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

const char*         VMEMORY = getenv( "VMEMORY" );
VIntArray           my_keys;
VMemDisplay         my_display;   // For showing and calculating number of pointers

VMem*               VMem::my_head = NULL;
VMem*               VMem::my_tail = NULL;
StringKeeper        VMem::my_memory( StringKeeper::DUP_ALLOW,
                                     "SharedMemory", 5000 );

extern int          tr_sw_test_vmemory;


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int using_VMemory( void )
{
   return( VMEMORY || tr_sw_test_vmemory );
}

//------------------------------------------------------------------------------
void* get_VMemory( int key, int offset )
{
   return VMem::memory( key, offset );
} // get_VMemory */

// CLASS IMPLEMENTATION ********************************************************

VMem::VMem( void )
   : my_prev( 0 ),
     my_next( 0 ),
     my_size( 0 ),
     my_indx( -1 )
{} // VMem::VMem */

//------------------------------------------------------------------------------
VMem::VMem( unsigned the_size, int the_index )
   : my_prev( 0 ),
     my_next( 0 ),
     my_size( the_size ),
     my_indx( the_index )
{
   if( my_tail )
   {
      my_tail->my_next = this;
      my_prev          = my_tail;
   }
   else
   {
      my_head = this;
   }
   my_tail = this;
} // VMem::VMem */

//------------------------------------------------------------------------------
VMem::~VMem( void )
{
   my_prev = 0;
   my_next = 0;
   my_size = 0;
   my_indx = -1;
} // VMem::~VMem */

//------------------------------------------------------------------------------
void VMem::removeMemory( void )
{
   if( my_indx >= 0 )
      my_memory.nullout_pointer_address( my_indx );

   if( my_prev ) my_prev->my_next = my_next; else my_head = my_next;
   if( my_next ) my_next->my_prev = my_prev; else my_tail = my_prev;

   my_prev = 0;
   my_next = 0;
   my_size = 0;
   my_indx = -1;
} // VMem::removeMemory */

//------------------------------------------------------------------------------
// RETURNS: The index into the main array of pointer created
// RECEIVE: the_size - the size of memory requested
void* VMem::create( unsigned the_size, int the_added_array )
{
   char* ptr = new char[ the_size + sizeof( VMem ) ];
   memset( ptr, 0, sizeof( char ) * ( the_size + sizeof( VMem )));
// fprintf( stderr, "VMem::create( the_size<%d>, the_array<%d> ) Sizeof( ptr<%d> ) Sizeof( new<%d> )\n",
// the_size, the_added_array, sizeof( ptr ), sizeof( char ) * ( the_size + sizeof( VMem )));
   int pos = -1;
   if( the_added_array )
   {
      pos = my_memory.add_pointer_address( ptr );
      if( pos < 0 ) // unable to add into the array
      {
	 delete[] ptr;
	 return NULL;
      }
   }

   VMem* vmem = new( ptr )VMem( the_size, pos );
   ++my_display;
   return(( void*)( ptr + sizeof( VMem )));
} // VMem::create */

//------------------------------------------------------------------------------
// RECEIVE: the_index - the position in the main array
void* VMem::memory( int the_index )
{
   char* vmem = my_memory[the_index];
   return ( vmem ? ( vmem + sizeof( VMem )) : NULL );
} // VMem::memory */

//------------------------------------------------------------------------------
// RETURNS: The memory section from the key and the offset given
// RECEIVE: the_key    - the key to tell whether it is in main or sub array.
//          the_offset - the index into the main array
//   As in ev_ShmAddr:
//       key+offset has a size of 32 bits, 8 for key, 24 for offset
//   So if key is zero, imply a null pointer
//   Anything else refers to the address in the memory
//   Address of Pointer:   31 - 24  23 - 0
//                       +--------+--------+
//                       |  KEY   | OFFSET |
//                       +--------+--------+
//   Subtracting one to prevent the key being zero
void* VMem::memory( int the_key, int the_offset )
{
   if((( the_key == 0 ) || ( the_key == 66 )) && ( the_offset == 0 ))
      return NULL;
   unsigned long address = ((( the_key ^ 0xFF ) << 24 ) | the_offset );
   return (( void* )address );
} // VMem::memory */

//------------------------------------------------------------------------------
// PURPOSE: To locate the key and the offset of the pointer given
// RECEIVE: the_ptr    - the pointer to be located
//          the_key    - the storage for the key
//          the_offset - the storage for the offset
//   Translate the address of the pointer given in the key and the offset, so
//   Address of Pointer:   31 - 24  23 - 0
//                       +--------+--------+
//                       |  KEY   | OFFSET |
//                       +--------+--------+
//   Ading one to prevent the key being zero
void VMem::locate( const void* the_ptr, unsigned32& the_key, unsigned32& the_offset )
{
   the_key = the_offset = 0;
   if( the_ptr == NULL ) return;

   // diana - I changed this from unsigned long to unsigned32 when I changed 
   // the input parameters (changing the input paramenters allowed me to 
   // eliminate the local variables in VirtSegmentManager::Locate)
   // I know that by declaring it long it will still be correct when we 
   // go to 64-bit, but the bit manipulation below probably won't be so might 
   // as well make it all consistent
   
   unsigned32 address = ( uintptr_t )the_ptr; // 32_to_64_porting    we need only bits 0 - 31  i.e. only lover four bytes of the_ptr 

   the_key    = (( address ^ 0xFF000000 ) >> 24 );
   the_offset = ( address & 0x00FFFFFF );
   
} // VMem::locate */

//------------------------------------------------------------------------------
// PURPOSE: To destroy the pointer created
// RECEIVE: the_ptr - the pointer to be search and destroy.  The pointer must be
//                    in the main only, can't destroy a memory in the subarray.
void VMem::destroy( void* the_ptr )
{
   if( the_ptr == NULL ) return;
   VMem* vmem = ( VMem* )(( char* )the_ptr - sizeof( VMem ));
   vmem->removeMemory();
   --my_display;

   delete[] (( char* )vmem );
} // VMem::destroy */


//------------------------------------------------------------------------------
int VMem::position( void* the_ptr )
{
   if( the_ptr == NULL ) return -1;
   VMem* vmem = (VMem*)(( char* )the_ptr - sizeof( VMem ));
   return vmem->my_indx;
} // VMem::position */

//------------------------------------------------------------------------------
void VMem::cleanupAllMemory( void )
{
	if (using_VMemory())
	{
		cout << "                              Removing Virtual Memory" << endl;
		while (my_head)
		{
			char *kill = (char *)my_head;
			my_head = my_head->my_next;
			delete [] kill;
		}
		my_head = my_tail = NULL;
	}
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
VMemDisplay::VMemDisplay( void )
   : my_pointers( 0 )
{
   if( using_VMemory() )
   {
      void displayUsingVMemory( void );
      displayUsingVMemory();
      tr_sw_test_vmemory = 1;
   }
} // VMemDisplay::VMemDisplay */

//------------------------------------------------------------------------------
VMemDisplay::~VMemDisplay( void )
{
   if( using_VMemory() && ( my_pointers > 0 ))
   {
      cout << "Total pointers created but never delete = " << my_pointers << endl;
      VMem::cleanupAllMemory();
	  ev_sid_ptr = NULL;
   }
} // VMemDisplay::~VMemDisplay */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
char* get_vmemory_ptr( int the_key, int the_size, boolean* the_new )
{
   if( !using_VMemory() ) return NULL;

   int pos = my_keys.FindValue( the_key );
   if( pos >= 0 )
   {
      if( the_new ) *the_new = false;
      return( char* )VMem::memory( pos );
   }

   if( the_new ) *the_new = true;
   char* ptr = ( char* )VMem::create( the_size, 1 );
   my_keys[VMem::position(( void* )ptr )] = the_key;

   return ptr;
} // get_vmemory_ptr */

//==============================================================================
