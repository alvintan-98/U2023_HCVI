////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      ConsecutivePtr.cxx
// Created:     Aug 03, 2004
//
// Description: Using in ART only
//    create_5_consecutive_sm_chrptr and looking_for_consecutive_ptr have a
//    pretty specific way of finding a consecutive chunk of memory.  Shared
//    memory and virtual memory with/without purify have a different method of
//    allocating memory and overhead size.  For allocating specification, please
//    see description of these 2 functions.
//    Overhead Size:
//      - shared memory with or without purify is 8 bytes for ev_ShmInfo
//      - virtual memory without purify is 8 bytes for ev_ShmInfo and 16 bytes
//        for VMem
//      - virtual memory with purify is 8 bytes for ev_ShmInfo, 16 bytes for
//        VMem and 136 bytes for purify.  Notes: the alignment is a little
//        different too
//
// History:
//   Date           Comments
// --------  ---  --------------------------------------------------------------
// 08/03/04   jt   Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

#include <ShmSegmentManager.hxx>

// IMPORT -- STANDARD LIBRARIES ************************************************

//------------------------------------------------------------------------------
// This is looking in the the_list BACKWARD starting at the_list_max, trying to
// find consecutive sm_chrptr*.
// the_chrptr_array is the container for 5 consecutive sm_chrptr*
// the_at is the container for index of those 5 consecutive pointers in the_list
// the_overhead is vary between shared memory and virtual memory with/without
// purify.  With purify, the padding for alignment is different too.
int looking_for_consecutive_ptr( sm_chrptr** the_chrptr_array, int* the_at,
				 unsigned the_overhead, int the_list_max,
				 sm_chrptr** the_list, int the_is_purify )
{
   int        ii       = 0;
   int        got_5    = 0;
   sm_chrptr* next_ptr = NULL;
   char*      next_str = NULL;
   sm_chrptr* prev_ptr = the_list[the_list_max];
   char*      prev_str = prev_ptr->dref();
   unsigned   size     = (unsigned)prev_ptr->get_size();
   if( tr_sw_test_vmemory )
   {  // if it's virtual memory with purify, the padding is different
      size += ( the_is_purify ? 11 : 15 );
      size  = ( size / 8 ) * 8 + the_overhead;
   }
   else size += the_overhead;
#if defined(JULIET)
   printf( "         looking at %d with %s purify : size of ptr = %d\t",
           the_list_max, ( the_is_purify ? "  " : "no" ), size );
#endif
   for( ii = the_list_max - 1; ( ii >= 0 ) && ( got_5 < 5 ); ii-- )
   {
      next_ptr = the_list[ii];
      next_str = next_ptr->dref();

      // I calculate the size of the object each time because in shared memory
      // the size of each object with the same requested size maybe vary due to
      // the available chunk of memory in the free list.
      // 32_to_64_porting
      if( reinterpret_cast<uintptr_t>(prev_str) == ( reinterpret_cast<uintptr_t>(next_str) + size ))
      {
         if( got_5 == 0 )
         {
            *(the_chrptr_array[4]) = *prev_ptr;
            the_at[4] = the_list_max;
            got_5++;
         }
         *(the_chrptr_array[4 - got_5]) = *next_ptr;
         the_at[4 - got_5] = ii;
         got_5++;
         prev_str = next_str;
         if( tr_sw_test_vmemory )
         {
            size  = (unsigned)prev_ptr->get_size();
            size += ( the_is_purify ? 11 : 15 );
            size  = ( size / 8 ) * 8 + the_overhead;
         }
         else size = (unsigned)prev_ptr->get_size() + the_overhead;
      }
   }

   if( got_5 != 5 )
   {
      for( ii = 0; ii < got_5; ii++ ) the_at[ii] = 0;
      got_5 = 0;
   }
#if defined(JULIET)
   printf( "         %s\n", ( got_5 == 5 ? "GOT IT" : "NOT" ));
#endif
   return got_5;
}
//------------------------------------------------------------------------------
// This will try to find 5 consecutive sm_chrptr's of the_size bytes block
// return 0 means give up, 1 means successfully get 5 consecutive pointers
// the_chrptr_array is the container for the 5 sm_chrptr*, at index 0 is the
// start of the memory chunk.  There are bytes added to the_size for
// alignment, so the real size of memory is bigger than the_size
int create_5_consecutive_sm_chrptr( sm_chrptr** the_chrptr_array,
				    unsigned the_size )
{  // I figured in 100 elements allocated there should be at least 5 of them
   // that are consecutive.  But to be efficient, I created 5 and check.  If not
   // yet found, create sixth and check and so on.
   sm_chrptr* sm_chrptr_array[100];
   int overhead = 0;
   int got_5    = 0;
   int index    = 0;
   int ii       = 0;
   int at[5]    = { 0,0,0,0,0 };
   sm_chrptr* sm_ptr   = NULL;
   sm_chrptr* prev_ptr = NULL;
   sm_chrptr* next_ptr = NULL;
   char*      prev_str = NULL;
   char*      next_str = NULL;
   
   do
   {
      if( index == 0 )
	 for( ii = 0; ii < 4; ii++ )
	 {
	    sm_ptr = new sm_chrptr( the_size, BASE_SHMINFO );
 	    if( sm_ptr )
 	    {  // this will return sizeof( ev_ShmInfo ) for shared memory and
	       // sizeof( ev_ShmInfo ) + sizeof( VMem ) for virtual memory
	       //if( ii == 0 ) overhead += sm_ptr->HeaderSize();
	       if( ii == 0 ) 
		 overhead += BaseSegmentManager::Instance()->BlockHeaderSize();
	       sm_chrptr_array[ii] = sm_ptr;
	       index++;
 	    }
#if defined(JULIET)
            if( ii == 0 ) 
               printf( "         the_size = %d, overhead = %d\n", the_size, 
                       overhead );
	    printf( "         at %2d : ptr = %x\n", ii, sm_ptr->dref() );
#endif
	 }

      sm_ptr = new sm_chrptr( the_size, BASE_SHMINFO );
      sm_chrptr_array[index] = sm_ptr;
#if defined(JULIET)
      printf( "         at %2d : %x \tdiff with previous ptr = %d\n", index,
	      sm_ptr->dref(), (unsigned)sm_ptr->dref() -
 	      (unsigned)sm_chrptr_array[index-1]->dref() );
#endif
      // overhead size already know whether it's using virtual or shared memory
      got_5 = looking_for_consecutive_ptr( the_chrptr_array, at, overhead,
					   index, sm_chrptr_array, 0 );
      // it's difficult to know whether this is purify or not and purify has a
      // different overhead size, so if we couldn't get the consecutive pointers
      // from the above call with the normal overhead size, try it with purify
      // overhead size
      // Notes: I put this here because when using virtual memory with purify,
      // even if we deallocate the memory, it never gets used again.  And the
      // size that got allocated becomes weird (haven't really had time to look
      // into it.  i.e. for a 10 bytes string, the first 90 allocations are of
      // size 176 bytes including overhead, but the next 90 are of size 320
      // bytes).  So putting it here does slow the ART a bit to have to do the
      // looking twice, but this is ART.
      if( got_5 != 5 )
	 got_5 = looking_for_consecutive_ptr( the_chrptr_array, at, 
					      overhead + 136, index, 
					      sm_chrptr_array, 1 );
      index++;
   } while(( got_5 == 0 ) && ( index < 100 ));

   if( got_5 == 5 )
      for( ii = 0; ii < 5; ii++ )
	 sm_chrptr_array[at[ii]]->SetNull();
   for( ii = 0; ii < index; ii++ )
   { 
//       if( sm_chrptr_array[ii]->IsNull() != NULL )
      if( !sm_chrptr_array[ii]->IsNull() )
      {
  	 sm_chrptr_array[ii]->free();
	 sm_chrptr_array[ii]->SetNull();
      }
      if( sm_chrptr_array[ii] ) delete sm_chrptr_array[ii];
   }
#if defined(JULIET)
   printf( "         GOT 5 consecutive ptrs : %x %x %x %x %x\n",
	   the_chrptr_array[0]->dref(), the_chrptr_array[1]->dref(),
	   the_chrptr_array[2]->dref(), the_chrptr_array[3]->dref(),
	   the_chrptr_array[4]->dref() );
#endif
   if( got_5 == 5 ) return 1;
   return 0;
}

//==============================================================================
