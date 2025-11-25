/*************************************************************************\    
* (c) Copyright 2006-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *! Bit Mask Memory Pool
 *!
 *  This class provides a specialized pool of small memory blocks for use by
 *  the XTOS BitMask object. It is designed to allocate memory in large chunks
 *  to minimize the number of mallocs, and then to provide "get" and "release"
 *  operations with no other memory allocation and frees. It is also designed
 *  to have a relatively small overhead above the actual amount of memory
 *  needed for the blocks themselves.
 *
 *  The pool memory is measured in "memory units" rather than bytes, in order to
 *  fit in easily with the BitMask needs. A memory unit is 4 bytes. Amounts of
 *  memory between 1 and 288 units can be allocated.
 *
 *  The pool consists of lists of free blocks of each available size. Memory
 *  is allocated in large chunks (MemBuffers). The next available piece is
 *  taken off when it is needed to fulfil a request for a given block size,
 *  if there is no free block of that size already in the pool. If this block
 *  is returned to the pool, it is put on the free list for its size, in other
 *  words it is only available for requests for the same size block and there
 *  is no attempt to re-merge free blocks together.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once


namespace LTXC
{
	namespace Cosmos {

		class BitMaskMemPool {
		public:
			//! The type of a "unit" of memory
			typedef unsigned int MemUnit;
			//! The maximum memory size supported in units
			static const long MAX_UNITS = 1023;

			//! Get a memory block, size in units
			static MemUnit *get(signed int size);
			//! Release a memory block
			static void release(MemUnit *blk, signed int size);

		private: // Disallow creation of any kind;
			BitMaskMemPool();
			~BitMaskMemPool();
		};
	}
}

