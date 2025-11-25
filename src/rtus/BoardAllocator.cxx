/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: BoardAllocator.cxx

	Created: 02-07-30 .Niraj.

	Purpose:

	History:

 ***************************************************************************/

#include <pattern_load.h>
#include <BoardAllocator.hxx>

/* ***************************************************************************** */

int32 BoardAllocator::CurrentPatternId = -1;
int32 BoardAllocator::CurrentContigPatternId = -1;
int32 BoardAllocator::CachedLastUsedBlockIndex = -1;

/* ***************************************************************************** */

BoardAllocator::
BoardAllocator () :
    BlocksArray (BASE_SHARED_SHMINFO, sizeof (BLOCK), 100, 1),
    BoardId (-1),
    OverflowFlag (FALSE),
    LargestNextFreeIndex (1),
    CachedNextFreeIndexBlock (EVr_PT_INVALID_INDEX),
    FirstBlockIndex (0),
    LastBlockIndex (0),
    CachedMaxSize (0)
{
    // Create the 1st block with all the memory as fee memory
    BLOCK *blockPtr = (*this) [0];
    blockPtr -> start_address = 0;
    blockPtr -> block_size = 0;
    blockPtr -> pattern_id = EVr_PT_FREE_BLOCK;
    blockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
    blockPtr -> exec_mode = EVP_ExecuteNormal;
    blockPtr -> free_block = TRUE;
    blockPtr -> vseg_id = EVr_PT_INVALID_VSEGID;
    blockPtr -> next_block_index = EVr_PT_INVALID_INDEX;
    blockPtr -> prev_block_index = EVr_PT_INVALID_INDEX;
}

/* ***************************************************************************** */

BoardAllocator::
BoardAllocator (int32 board, int32 total_memory_size) :
    BlocksArray (BASE_SHARED_SHMINFO, sizeof (BLOCK), 100, 1),
    BoardId (board),
    OverflowFlag (FALSE),
    LargestNextFreeIndex (1),
    CachedNextFreeIndexBlock (EVr_PT_INVALID_INDEX),
    FirstBlockIndex (0),
    LastBlockIndex (0),
    CachedMaxSize (total_memory_size)
{
    // Create the 1st block with all the memory as fee memory
    BLOCK *blockPtr = (*this) [0];
    blockPtr -> start_address = 0;
    blockPtr -> block_size = total_memory_size;
    blockPtr -> pattern_id = EVr_PT_FREE_BLOCK;
    blockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
    blockPtr -> exec_mode = EVP_ExecuteNormal;
    blockPtr -> free_block = TRUE;
    blockPtr -> vseg_id = EVr_PT_INVALID_VSEGID;
    blockPtr -> next_block_index = EVr_PT_INVALID_INDEX;
    blockPtr -> prev_block_index = EVr_PT_INVALID_INDEX;
}

/* ***************************************************************************** */

BoardAllocator::
~BoardAllocator()
{
}

/* ***************************************************************************** */

BoardAllocator &BoardAllocator::
operator= (const BoardAllocator &other)
{
    BlocksArray		     = other.BlocksArray;
    BoardId 		     = other.BoardId;
    OverflowFlag	     = other.OverflowFlag;
    LargestNextFreeIndex     = other.LargestNextFreeIndex;
    CachedNextFreeIndexBlock = other.CachedNextFreeIndexBlock;
    CachedMaxSize	     = other.CachedMaxSize;
    FirstBlockIndex	     = other.FirstBlockIndex;
    LastBlockIndex	     = other.LastBlockIndex;
    return (*this);
}

/* ***************************************************************************** */

void BoardAllocator::
AssignmentExceptBoardId (const BoardAllocator &other)
{
    // Cache the BoardId
    int cached_BoardId = GetBoardId ();
    (*this) = other;	// Assignment from 'other' to 'this'
    // Restore back the BoardId
    SetBoardId (cached_BoardId);
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetNextFreeBlockIndex ()
{
    int32 return_index = EVr_PT_INVALID_INDEX;
    // If there exist any unused index block, return that
    if ((return_index = GetCachedNextFreeIndexBlock ()) != EVr_PT_INVALID_INDEX) {
	BLOCK *blockPtr = (*this) [return_index];
	SetCachedNextFreeIndexBlock (blockPtr -> next_block_index);
    }
    else {
	// return index to allocate block at the end
	return_index = LargestNextFreeIndex++;
    }
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "GetNextFreeBlockIndex () - return_index = %d", return_index);
    return (return_index);
}

/* ***************************************************************************** */

BLOCK *BoardAllocator::
operator[] (int32 index)
{
    return (BLOCK *) &BlocksArray[index];
}

/* ***************************************************************************** */

BLOCK *BoardAllocator::
operator[] (int32 index) const
{
    BoardAllocator *non_const_this = (BoardAllocator *) this;
    return (BLOCK *) &(non_const_this -> BlocksArray)[index];
}

/* ***************************************************************************** */

short BoardAllocator::
GetBoardId () const
{
    return BoardId;
}

/* ***************************************************************************** */

short BoardAllocator::
GetOverflowFlag () const
{
    return OverflowFlag;
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetTotalFreeSpace () const
{
    TR_DEBUG0 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::GetTotalFreeSpace ()");
    int32 return_free_size = 0;
    int32 index = GetFirstBlockIndex ();
    while (index != EVr_PT_INVALID_INDEX) {
	BLOCK *blockPtr = (*this) [index];
	if ((blockPtr -> free_block == TRUE) && (blockPtr -> contig_pattern_id == EVr_PT_NO_PMID)) {
	    return_free_size += blockPtr -> block_size;
	}
	index = blockPtr -> next_block_index;
    }
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::GetTotalFreeSpace () = %d", return_free_size);
    return (return_free_size);
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetLargestFreeSpace () const
{
    TR_DEBUG0 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::GetLargestFreeSpace ()");
    int32 return_largest_free_size = 0;
    int32 index = GetFirstBlockIndex ();
    while (index != EVr_PT_INVALID_INDEX) {
	BLOCK *blockPtr = (*this) [index];
	if ((blockPtr -> free_block == TRUE) && (blockPtr -> contig_pattern_id == EVr_PT_NO_PMID)) {
	    if (blockPtr -> block_size > return_largest_free_size) {
		return_largest_free_size = blockPtr -> block_size;
	    }
	}
	index = blockPtr -> next_block_index;
    }
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::GetLargestFreeSpace () = %d", return_largest_free_size);
    return (return_largest_free_size);
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetCachedNextFreeIndexBlock () const
{
    return CachedNextFreeIndexBlock;
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetFirstBlockIndex () const
{
    return FirstBlockIndex;
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetLastBlockIndex () const
{
    return LastBlockIndex;
}

/* ***************************************************************************** */

void BoardAllocator::
SetBoardId (short board)
{
    BoardId = board;
}

/* ***************************************************************************** */

void BoardAllocator::
SetTotalMemorySize (int32 size)
{
    if (GetLastBlockIndex () != GetFirstBlockIndex ())
	return;
    // Create the 1st block with all the memory as free memory
    BLOCK *blockPtr = (*this) [GetFirstBlockIndex ()];
    if ((blockPtr -> free_block == TRUE) && (blockPtr -> block_size == 0)) {
	blockPtr -> block_size = CachedMaxSize = size;
    }
}

/* ***************************************************************************** */

void BoardAllocator::
SetCachedNextFreeIndexBlock (int32 index)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "SetCachedNextFreeIndexBlock (index = %d)", index);
    CachedNextFreeIndexBlock = index;
}

/* ***************************************************************************** */

void BoardAllocator::
SetFirstBlockIndex (int32 index)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "SetFirstBlockIndex (index = %d)", index);
    FirstBlockIndex = index;
}

/* ***************************************************************************** */

void BoardAllocator::
SetLastBlockIndex (int32 index)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "SetLastBlockIndex (index = %d)", index);
    LastBlockIndex = index;
}

/* ***************************************************************************** */

int32 BoardAllocator::
CheckUnusedMemory (int32 addr, int32 size, short contig_patid, short /* exec_mode */, boolean from_top, int32 modulo, int32 &free_block_index) const
{
    TR_DEBUG5 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::CheckUnusedMemory (addr = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d)", addr, size, contig_patid, from_top, modulo);
    switch (contig_patid) {
	case EVr_PT_ALLOCATE_CONTIG_PATTERN_ID:	// To allocate new Contig Pattern Id
	case EVr_PT_NO_PMID:			// Normal pattern (Not part of Contig Pattern)
	case EVr_PT_DPM_MEM_ADDR:		// Normal pattern (Force allocation at specified DPM address)
	case EVr_PT_CPM_MEM_ADDR:		// Normal pattern (Force allocation at specified CPM address)
	{
	    // Ensure that "addr" is starting at mod "modulo"
	    if ((addr % modulo) != 0) {
		// Modify addr to next mod address
		if (from_top == TRUE) {
		    addr = (addr / modulo) * modulo;
		}
		else {
		    addr = ((addr + modulo) / modulo) * modulo;
		}
	    }
	    TR_DEBUG1 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::CheckUnusedMemory (...), Modified addr = %d", addr);
	    int32 extra_vectors = 0;
	    if (from_top == TRUE) {
		// If invalid free_block_index, start from last block,
		// else continue search for free block stating from free_block_index
		if (free_block_index == EVr_PT_INVALID_INDEX) {
		    free_block_index = GetLastBlockIndex ();
		    TR_DEBUG1 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::CheckUnusedMemory (...), Modified free_block_index = %d", free_block_index);
		}
		// Search for free block
		while (free_block_index != EVr_PT_INVALID_INDEX) {
		    BLOCK *blockPtr = (*this) [free_block_index];
		    if (modulo > 1) {
			int remainder = blockPtr -> start_address % modulo;
			extra_vectors = ((remainder > 0) ? (modulo - remainder) : 0);
		    }
		    if ((blockPtr -> free_block == TRUE) &&
			(((blockPtr -> start_address <= addr) && (blockPtr -> block_size >= (size + extra_vectors))) ||
			 ((blockPtr -> start_address <= addr) && ((addr + size) <= (blockPtr -> start_address + blockPtr -> block_size))))) {
			// Found a free block
			int32 allocated_addr = blockPtr -> start_address + blockPtr -> block_size - size;
			if (modulo > 1) {
			    allocated_addr = ((allocated_addr / modulo) * modulo);
			}
			// return start of the address where pattern could be loaded
			TR_DEBUG6 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::CheckUnusedMemory (addr = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d) = %d", addr, size, contig_patid, from_top, modulo, ((allocated_addr >= addr) ? addr : allocated_addr));
			return ((allocated_addr >= addr) ? addr : allocated_addr);
		    }
		    else {
			// Try previous block
			free_block_index = blockPtr -> prev_block_index;
			TR_DEBUG1 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::CheckUnusedMemory (...), Modified free_block_index = %d", free_block_index);
		    }
		}
	    }
	    else {
		// If invalid free_block_index, start from first block,
		// else continue search for free block stating from free_block_index
		if (free_block_index == EVr_PT_INVALID_INDEX) {
		    free_block_index = GetFirstBlockIndex ();
		    TR_DEBUG1 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::CheckUnusedMemory (...), Modified free_block_index = %d", free_block_index);
		}
		// Search for free block
		while (free_block_index != EVr_PT_INVALID_INDEX) {
		    BLOCK *blockPtr = (*this) [free_block_index];
		    if (modulo > 1) {
			int remainder = blockPtr -> start_address % modulo;
			extra_vectors = ((remainder > 0) ? (modulo - remainder) : 0);
		    }
		    if ((blockPtr -> free_block == TRUE) &&
			(((blockPtr -> start_address >= addr) && (blockPtr -> block_size >= (size + extra_vectors))) ||
			 ((blockPtr -> start_address <= addr) && ((addr + size) <= (blockPtr -> start_address + blockPtr -> block_size))))) {
			// Found a free block
			// return start of the address where pattern could be loaded
			TR_DEBUG6 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::CheckUnusedMemory (addr = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d) = %d", addr, size, contig_patid, from_top, modulo, ((blockPtr -> start_address < addr) ? addr : (blockPtr -> start_address + extra_vectors)));
			return ((blockPtr -> start_address < addr) ? addr : (blockPtr -> start_address + extra_vectors));
		    }
		    else {
			// Try next block
			free_block_index = blockPtr -> next_block_index;
			TR_DEBUG1 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::CheckUnusedMemory (...), Modified free_block_index = %d", free_block_index);
		    }
		}
	    }
	}
	break;
	default:		// Normal pattern (Part of Contig Pattern)
	{
	    if (contig_patid >= 0) {
		// Search memory out of the contigous block allocated earlier
		if (from_top == TRUE) {
		    // If invalid free_block_index, start from last block,
		    // else continue search for free block stating from free_block_index
		    if (free_block_index == EVr_PT_INVALID_INDEX) {
			free_block_index = GetLastBlockIndex ();
			TR_DEBUG1 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::CheckUnusedMemory (...), Modified free_block_index = %d", free_block_index);
		    }
		    // Search for free contig block
		    while (free_block_index != EVr_PT_INVALID_INDEX) {
			BLOCK *blockPtr = (*this) [free_block_index];
			if ((blockPtr -> free_block == TRUE) &&
			    (blockPtr -> contig_pattern_id == contig_patid) &&
			    ((blockPtr -> start_address <= addr) && (size <= blockPtr -> block_size))) {
			    // Found a free block
			    int32 allocated_addr = blockPtr -> start_address + blockPtr -> block_size - size;
			    // return start of the address where pattern could be loaded
			    TR_DEBUG6 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::CheckUnusedMemory (addr = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d) = %d", addr, size, contig_patid, from_top, modulo, ((allocated_addr >= addr) ? addr : allocated_addr));
			    return ((allocated_addr >= addr) ? addr : allocated_addr);
			}
			else {
			    // Try previous block
			    free_block_index = blockPtr -> prev_block_index;
			    TR_DEBUG1 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::CheckUnusedMemory (...), Modified free_block_index = %d", free_block_index);
			}
		    }
		}
		else {
		    // If invalid free_block_index, start from first block,
		    // else continue search for free block stating from free_block_index
		    if (free_block_index == EVr_PT_INVALID_INDEX) {
			free_block_index = GetFirstBlockIndex ();
			TR_DEBUG1 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::CheckUnusedMemory (...), Modified free_block_index = %d", free_block_index);
		    }
		    // Search for free block
		    while (free_block_index != EVr_PT_INVALID_INDEX) {
			BLOCK *blockPtr = (*this) [free_block_index];
			if ((blockPtr -> free_block == TRUE) &&
			    (blockPtr -> contig_pattern_id == contig_patid) &&
			    (((blockPtr -> start_address >= addr) && (blockPtr -> block_size >= size)) ||
			     ((blockPtr -> start_address < addr) && ((addr - blockPtr -> start_address + size) <= blockPtr -> block_size)))) {
			    // Found a free block
			    // return start of the address where pattern could be loaded
			    TR_DEBUG6 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::CheckUnusedMemory (addr = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d) = %d", addr, size, contig_patid, from_top, modulo, ((blockPtr -> start_address < addr) ? addr : (blockPtr -> start_address)));
			    return ((blockPtr -> start_address < addr) ? addr : (blockPtr -> start_address));
			}
			else {
			    // Try next block
			    free_block_index = blockPtr -> next_block_index;
			    TR_DEBUG1 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::CheckUnusedMemory (...), Modified free_block_index = %d", free_block_index);
			}
		    }
		}
	    }
	}
    }
    // Running out of memory
    TR_DEBUG6 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::CheckUnusedMemory (addr = %d, size = %d, contig_patid = %d, from_top = %d, modulo = %d) = %d", addr, size, contig_patid, from_top, modulo, EVe_PT_MEM_FULL);
    return (EVe_PT_MEM_FULL);
}

/* ***************************************************************************** */

int32 BoardAllocator::
AllocatePattern (int32 vsegment_id, int32 addr, int32 size, short contig_patid, short exec_mode, boolean from_top, int32 modulo)
{
    TR_DEBUG6 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::AllocatePattern (addr = %d, size = %d, contig_patid = %d, exec_mode = %d, from_top = %d, modulo = %d)", addr, size, contig_patid, exec_mode, from_top, modulo);
    int32 return_pid = EVe_PT_MEM_FULL;
    int32 free_block_index = EVr_PT_INVALID_INDEX;
    int32 allocated_addr = CheckUnusedMemory (addr, size, contig_patid, exec_mode, from_top, modulo, free_block_index);
    if (allocated_addr != EVe_PT_MEM_FULL) {
	boolean UpdateLastBlockIndex  = (free_block_index == GetLastBlockIndex ());
	boolean UpdateFirstBlockIndex = (free_block_index == GetFirstBlockIndex ());
	// Allocate pattern at current free_block_index
	BLOCK *freeBlockPtr = (*this) [free_block_index];
	// Cache the freeBlock values for later use
	BLOCK cachedFreeBlock = *freeBlockPtr;

	if (from_top == TRUE) {
	    int32 next_block_index = EVr_PT_INVALID_INDEX;
	    int32 used_block_index = EVr_PT_INVALID_INDEX;
	    if ((cachedFreeBlock.start_address + cachedFreeBlock.block_size) == (allocated_addr + size)) {
		next_block_index = cachedFreeBlock.next_block_index;
		used_block_index = free_block_index;
	    }
	    else {
		next_block_index = free_block_index;
		used_block_index = GetNextFreeBlockIndex ();
	    }
	    TR_DEBUG2 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::AllocatePattern (...), next_block_index = %d, used_block_index = %d",
		       next_block_index, used_block_index);
	    // Update last block for any spare memory at the end
	    if ((allocated_addr + size) < (cachedFreeBlock.start_address + cachedFreeBlock.block_size)) {
		// Update current free block for ending unused memory
		int32 spare_memory_at_end = (cachedFreeBlock.start_address + cachedFreeBlock.block_size) - (allocated_addr + size);
		// NOTE : Recache pointer after GetNextFreeBlockIndex(), as it could reallocate the BlocksArray
		freeBlockPtr = (*this) [free_block_index];
		freeBlockPtr -> start_address = allocated_addr + size;
		freeBlockPtr -> block_size = spare_memory_at_end;
		freeBlockPtr -> prev_block_index = used_block_index;
		TR_DEBUG3 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::AllocatePattern (...), Updating last block for spare memory, start_address = %d, block_size = %d, prev_block_index = %d",
			   freeBlockPtr -> start_address, freeBlockPtr -> block_size, freeBlockPtr -> prev_block_index);
	    }
	    // Create used block for pattern (also cache the index value)
	    BLOCK *usedBlockPtr = (*this) [BoardAllocator::CachedLastUsedBlockIndex = used_block_index];
	    usedBlockPtr -> start_address = allocated_addr;
	    usedBlockPtr -> block_size = size;
	    usedBlockPtr -> pattern_id = ((contig_patid == EVr_PT_ALLOCATE_CONTIG_PATTERN_ID) ? EVr_PT_FREE_BLOCK : (return_pid = BoardAllocator::GetPatternId ()));
	    usedBlockPtr -> contig_pattern_id = ((contig_patid == EVr_PT_ALLOCATE_CONTIG_PATTERN_ID) ? (return_pid = BoardAllocator::GetContigPatternId ()) : contig_patid);
	    usedBlockPtr -> exec_mode = exec_mode;
	    usedBlockPtr -> free_block = ((contig_patid == EVr_PT_ALLOCATE_CONTIG_PATTERN_ID) ? TRUE : FALSE);
	    usedBlockPtr -> vseg_id = vsegment_id;
	    usedBlockPtr -> next_block_index = next_block_index;
	    usedBlockPtr -> prev_block_index = cachedFreeBlock.prev_block_index;
	    TR_DEBUG8 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::AllocatePattern (...), Updating Used block, start_address = %d, block_size = %d, pattern_id = %d, contig_pattern_id = %d, exec_mode = %d, free_block = %d, next_block_index = %d, prev_block_index = %d",
		       usedBlockPtr -> start_address, usedBlockPtr -> block_size, usedBlockPtr -> pattern_id, usedBlockPtr -> contig_pattern_id, usedBlockPtr -> exec_mode, usedBlockPtr -> free_block, usedBlockPtr -> next_block_index, usedBlockPtr -> prev_block_index);
	    if (cachedFreeBlock.prev_block_index != EVr_PT_INVALID_INDEX) {
		// Need to update previous blocks to point to this new used block
		BLOCK *prevBlockPtr = (*this) [cachedFreeBlock.prev_block_index];
		prevBlockPtr -> next_block_index = used_block_index;
	    }
	    // Update the first block index to point to current used block index
	    if (UpdateFirstBlockIndex == TRUE) {
		SetFirstBlockIndex (used_block_index);
	    }
	    // Check if there is unused memory at the beginning of allocated pattern
	    if (allocated_addr > cachedFreeBlock.start_address) {
		// Create an unused block for remaining memory
		int32 prev_unused_block_index = GetNextFreeBlockIndex ();
		BLOCK *prevUnusedBlockPtr = (*this) [prev_unused_block_index];
		prevUnusedBlockPtr -> start_address = cachedFreeBlock.start_address;
		prevUnusedBlockPtr -> block_size = allocated_addr - cachedFreeBlock.start_address;
		prevUnusedBlockPtr -> pattern_id = EVr_PT_FREE_BLOCK;
		prevUnusedBlockPtr -> contig_pattern_id = cachedFreeBlock.contig_pattern_id;
		prevUnusedBlockPtr -> exec_mode = EVP_ExecuteNormal;
		prevUnusedBlockPtr -> free_block = TRUE;
		prevUnusedBlockPtr -> vseg_id = EVr_PT_INVALID_VSEGID;
		prevUnusedBlockPtr -> next_block_index = used_block_index;
		prevUnusedBlockPtr -> prev_block_index = cachedFreeBlock.prev_block_index;
		TR_DEBUG8 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::AllocatePattern (...), Updating Previous Unused block, start_address = %d, block_size = %d, pattern_id = %d, contig_pattern_id = %d, exec_mode = %d, free_block = %d, next_block_index = %d, prev_block_index = %d",
			   prevUnusedBlockPtr -> start_address, prevUnusedBlockPtr -> block_size, prevUnusedBlockPtr -> pattern_id, prevUnusedBlockPtr -> contig_pattern_id, prevUnusedBlockPtr -> exec_mode, prevUnusedBlockPtr -> free_block, prevUnusedBlockPtr -> next_block_index, prevUnusedBlockPtr -> prev_block_index);
		// NOTE : Recache pointer after GetNextFreeBlockIndex(), as it could reallocate the BlocksArray
		usedBlockPtr = (*this) [used_block_index];
		// Update the previous block to point to this block
		usedBlockPtr -> prev_block_index = prev_unused_block_index;
		if (cachedFreeBlock.prev_block_index != EVr_PT_INVALID_INDEX) {
		    // Need to update previous blocks to point to this new unused block
		    BLOCK *prevBlockPtr = (*this) [cachedFreeBlock.prev_block_index];
		    prevBlockPtr -> next_block_index = prev_unused_block_index;
		}
		// Update the first block index to point to current unused block index
		if (UpdateFirstBlockIndex == TRUE) {
		    SetFirstBlockIndex (prev_unused_block_index);
		}
	    }
	}
	else {
	    int32 prev_block_index = EVr_PT_INVALID_INDEX;
	    int32 used_block_index = EVr_PT_INVALID_INDEX;
	    if (cachedFreeBlock.start_address == allocated_addr) {
		prev_block_index = cachedFreeBlock.prev_block_index;
		used_block_index = free_block_index;
	    }
	    else {
		prev_block_index = free_block_index;
		used_block_index = GetNextFreeBlockIndex ();
	    }
	    TR_DEBUG2 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::AllocatePattern (...), prev_block_index = %d, used_block_index = %d",
		       prev_block_index, used_block_index);
	    // Update 1st block for any spare memory at the beginning
	    if (cachedFreeBlock.start_address < allocated_addr) {
		// Update current free block for starting unused memory
		int32 spare_memory_at_beginning = allocated_addr - cachedFreeBlock.start_address;
		// NOTE : Recache pointer after GetNextFreeBlockIndex(), as it could reallocate the BlocksArray
		freeBlockPtr = (*this) [free_block_index];
		freeBlockPtr -> block_size = spare_memory_at_beginning;
		freeBlockPtr -> next_block_index = used_block_index;
		TR_DEBUG2 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::AllocatePattern (...), Updating current block for starting spare memory, block_size = %d, next_block_index = %d",
			   freeBlockPtr -> block_size, freeBlockPtr -> next_block_index);
	    }
	    // Create used block for pattern
	    BLOCK *usedBlockPtr = (*this) [BoardAllocator::CachedLastUsedBlockIndex = used_block_index];
	    usedBlockPtr -> start_address = allocated_addr;
	    usedBlockPtr -> block_size = size;
	    usedBlockPtr -> pattern_id = ((contig_patid == EVr_PT_ALLOCATE_CONTIG_PATTERN_ID) ? EVr_PT_FREE_BLOCK : (return_pid = BoardAllocator::GetPatternId ()));
	    usedBlockPtr -> contig_pattern_id = ((contig_patid == EVr_PT_ALLOCATE_CONTIG_PATTERN_ID) ? (return_pid = BoardAllocator::GetContigPatternId ()) : contig_patid);
	    usedBlockPtr -> exec_mode = exec_mode;
	    usedBlockPtr -> free_block = ((contig_patid == EVr_PT_ALLOCATE_CONTIG_PATTERN_ID) ? TRUE : FALSE);
	    usedBlockPtr -> vseg_id = vsegment_id;
	    usedBlockPtr -> next_block_index = cachedFreeBlock.next_block_index;
	    usedBlockPtr -> prev_block_index = prev_block_index;
	    TR_DEBUG8 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::AllocatePattern (...), Updating Used block, start_address = %d, block_size = %d, pattern_id = %d, contig_pattern_id = %d, exec_mode = %d, free_block = %d, next_block_index = %d, prev_block_index = %d",
		       usedBlockPtr -> start_address, usedBlockPtr -> block_size, usedBlockPtr -> pattern_id, usedBlockPtr -> contig_pattern_id, usedBlockPtr -> exec_mode, usedBlockPtr -> free_block, usedBlockPtr -> next_block_index, usedBlockPtr -> prev_block_index);
	    if (cachedFreeBlock.next_block_index != EVr_PT_INVALID_INDEX) {
		// Need to update next blocks to point to this new used block
		BLOCK *nextBlockPtr = (*this) [cachedFreeBlock.next_block_index];
		nextBlockPtr -> prev_block_index = used_block_index;
	    }
	    // Update the last block index to point to current used block index
	    if (UpdateLastBlockIndex == TRUE) {
		SetLastBlockIndex (used_block_index);
	    }
	    // Check if there is unused memory at the end of allocated pattern
	    if ((allocated_addr + size) < (cachedFreeBlock.start_address + cachedFreeBlock.block_size)) {
		// Create an unused block for remaining memory
		int32 next_unused_block_index = GetNextFreeBlockIndex ();
		BLOCK *nextUnusedBlockPtr = (*this) [next_unused_block_index];
		nextUnusedBlockPtr -> start_address = allocated_addr + size;
		nextUnusedBlockPtr -> block_size = (cachedFreeBlock.start_address + cachedFreeBlock.block_size) - (allocated_addr + size);
		nextUnusedBlockPtr -> pattern_id = EVr_PT_FREE_BLOCK;
		nextUnusedBlockPtr -> contig_pattern_id = cachedFreeBlock.contig_pattern_id;
		nextUnusedBlockPtr -> exec_mode = EVP_ExecuteNormal;
		nextUnusedBlockPtr -> free_block = TRUE;
		nextUnusedBlockPtr -> vseg_id = EVr_PT_INVALID_VSEGID;
		nextUnusedBlockPtr -> next_block_index = cachedFreeBlock.next_block_index;
		nextUnusedBlockPtr -> prev_block_index = used_block_index;
		TR_DEBUG8 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::AllocatePattern (...), Updating Next Unused block, start_address = %d, block_size = %d, pattern_id = %d, contig_pattern_id = %d, exec_mode = %d, free_block = %d, next_block_index = %d, prev_block_index = %d",
			   nextUnusedBlockPtr -> start_address, nextUnusedBlockPtr -> block_size, nextUnusedBlockPtr -> pattern_id, nextUnusedBlockPtr -> contig_pattern_id, nextUnusedBlockPtr -> exec_mode, nextUnusedBlockPtr -> free_block, nextUnusedBlockPtr -> next_block_index, nextUnusedBlockPtr -> prev_block_index);
		// NOTE : Recache pointer after GetNextFreeBlockIndex(), as it could reallocate the BlocksArray
		usedBlockPtr = (*this) [used_block_index];
		// Update the previous block to point to this block
		usedBlockPtr -> next_block_index = next_unused_block_index;
		if (cachedFreeBlock.next_block_index != EVr_PT_INVALID_INDEX) {
		    // Need to update next blocks to point to this new unused block
		    BLOCK *nextBlockPtr = (*this) [cachedFreeBlock.next_block_index];
		    nextBlockPtr -> prev_block_index = next_unused_block_index;
		}
		// Update the last block index to point to current unused block index
		if (UpdateLastBlockIndex == TRUE) {
		    SetLastBlockIndex (next_unused_block_index);
		}
	    }
	}
    }
    TR_DEBUG7 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::AllocatePattern (addr = %d, size = %d, contig_patid = %d, exec_mode = %d, from_top = %d, modulo = %d) = %d", addr, size, contig_patid, exec_mode, from_top, modulo, return_pid);
    return (return_pid);
}

/* ***************************************************************************** */

int32 BoardAllocator::
ForceAddPatternAtEnd (int32 vsegment_id, int32 size, int32 pat_id, short contig_patid, short exec_mode)
{
    TR_DEBUG4 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::ForceAddPatternAtEnd (size = %d, pat_id = %d, contig_patid = %d, exec_mode = %d)", size, pat_id, contig_patid, exec_mode);
    OverflowFlag = TRUE;
    int32 used_block_index = GetNextFreeBlockIndex ();
    int32 last_block_index = GetLastBlockIndex ();
    TR_DEBUG2 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::ForceAddPatternAtEnd (...), used_block_index = %d, last_block_index = %d", used_block_index, last_block_index);
    // Get the current last block
    BLOCK *lastBlockPtr = (*this) [last_block_index];
    // Create used block for pattern
    BLOCK *usedBlockPtr = (*this) [BoardAllocator::CachedLastUsedBlockIndex = used_block_index];
    usedBlockPtr -> start_address = lastBlockPtr -> start_address + lastBlockPtr -> block_size;
    usedBlockPtr -> block_size = size;
    usedBlockPtr -> pattern_id = pat_id;
    usedBlockPtr -> contig_pattern_id = contig_patid;
    usedBlockPtr -> exec_mode = exec_mode;
    usedBlockPtr -> free_block = FALSE;
    usedBlockPtr -> vseg_id = vsegment_id;
    usedBlockPtr -> next_block_index = lastBlockPtr -> next_block_index;
    usedBlockPtr -> prev_block_index = last_block_index;
    TR_DEBUG8 (EV_PT_ALLOC, BIT_14, 0, "Inside   BA::ForceAddPatternAtEnd (...), Updating Used block, start_address = %d, block_size = %d, pattern_id = %d, contig_pattern_id = %d, exec_mode = %d, free_block = %d, next_block_index = %d, prev_block_index = %d",
	       usedBlockPtr -> start_address, usedBlockPtr -> block_size, usedBlockPtr -> pattern_id, usedBlockPtr -> contig_pattern_id, usedBlockPtr -> exec_mode, usedBlockPtr -> free_block, usedBlockPtr -> next_block_index, usedBlockPtr -> prev_block_index);
    // Update the previous last block to point to this block
    lastBlockPtr -> next_block_index = used_block_index;
    // Update the last block index to point to current used block index
    SetLastBlockIndex (used_block_index);
    TR_DEBUG5 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::ForceAddPatternAtEnd (size = %d, pat_id = %d, contig_patid = %d, exec_mode = %d) = %d", size, pat_id, contig_patid, exec_mode, usedBlockPtr -> start_address);
    return (usedBlockPtr -> start_address);
}
/* ***************************************************************************** */

int32 BoardAllocator::
GetPidAddress (int32 pat_id, int32 block_index) const
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::GetPidAddress (pat_id = %d)", pat_id);
    int32 return_addr = -1;
    if (block_index != -1) {
	// Use block_index to directly access the block
	BLOCK *blockPtr = (*this) [block_index];
	if (pat_id == blockPtr -> pattern_id) {
	    return_addr = blockPtr -> start_address;
	}
    }
    if (return_addr == -1) {
	// Go though all the blocks
	int32 index = GetFirstBlockIndex ();
	while (index != EVr_PT_INVALID_INDEX) {
	    BLOCK *blockPtr = (*this) [index];
	    if (pat_id == blockPtr -> pattern_id) {
		return_addr = blockPtr -> start_address;
		// Break out of the while loop, as pattern is found
		break;
	    }
	    else {
		index = blockPtr -> next_block_index;
	    }
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::GetPidAddress (pat_id = %d) = %d", pat_id, return_addr);
    return (return_addr);
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetPidSize (int32 pat_id, int32 block_index) const
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::GetPidSize (pat_id = %d)", pat_id);
    int32 return_size = 0;
    if (block_index != -1) {
	// Use block_index to directly access the block
	BLOCK *blockPtr = (*this) [block_index];
	if (pat_id == blockPtr -> pattern_id) {
	    return_size = blockPtr -> block_size;
	}
    }
    if (return_size == 0) {
	// Go though all the blocks
	int32 index = GetFirstBlockIndex ();
	while (index != EVr_PT_INVALID_INDEX) {
	    BLOCK *blockPtr = (*this) [index];
	    if (pat_id == blockPtr -> pattern_id) {
		return_size = blockPtr -> block_size;
		// Break out of the while loop, as pattern is found
		break;
	    }
	    else {
		index = blockPtr -> next_block_index;
	    }
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::GetPidSize (pat_id = %d) = %d", pat_id, return_size);
    return (return_size);
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetPidPmid (int32 pat_id, int32 block_index) const
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::GetPidPmid (pat_id = %d)", pat_id);
    int32 return_pmid = 0;
    if (block_index != -1) {
	// Use block_index to directly access the block
	BLOCK *blockPtr = (*this) [block_index];
	if (pat_id == blockPtr -> pattern_id) {
	    return_pmid = blockPtr -> contig_pattern_id;
	}
    }
    if (return_pmid == 0) {
	// Go though all the blocks
	int32 index = GetFirstBlockIndex ();
	while (index != EVr_PT_INVALID_INDEX) {
	    BLOCK *blockPtr = (*this) [index];
	    if (pat_id == blockPtr -> pattern_id) {
		return_pmid = blockPtr -> contig_pattern_id;
		// Break out of the while loop, as pattern is found
		break;
	    }
	    else {
		index = blockPtr -> next_block_index;
	    }
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::GetPidPmid (pat_id = %d) = %d", pat_id, return_pmid);
    return (return_pmid);
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetPidExecMode (int32 pat_id, int32 block_index) const
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::GetPidExecMode (pat_id = %d)", pat_id);
    int32 return_mode = EVP_END_EXECUTE_MODE;
    if (block_index != -1) {
	// Use block_index to directly access the block
	BLOCK *blockPtr = (*this) [block_index];
	if (pat_id == blockPtr -> pattern_id) {
	    return_mode = blockPtr -> exec_mode;
	}
    }
    if (return_mode == EVP_END_EXECUTE_MODE) {
	// Go though all the blocks
	int32 index = GetFirstBlockIndex ();
	while (index != EVr_PT_INVALID_INDEX) {
	    BLOCK *blockPtr = (*this) [index];
	    if (pat_id == blockPtr -> pattern_id) {
		return_mode = blockPtr -> exec_mode;
		// Break out of the while loop, as pattern is found
		break;
	    }
	    else {
		index = blockPtr -> next_block_index;
	    }
	}
    }
    // In case of invalid exec_mode, return EVP_ExecuteNormal
    if (return_mode == EVP_END_EXECUTE_MODE) {
	return_mode = EVP_ExecuteNormal;
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::GetPidExecMode (pat_id = %d) = %d", pat_id, return_mode);
    return (return_mode);
}
/* ***************************************************************************** */

boolean BoardAllocator::
GetPidDetailsFromAddr (int32 vsegment_id, int32 addr, int32 &pat_id, int32 &start_addr, int32 &end_addr, int32 &offset, int32 &exec_mode) const
{
    TR_DEBUG2 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::GetPidDetailsFromAddr (vsegment_id = %d, addr = %d)", vsegment_id, addr);
    int32 return_status = FALSE;
    int32 index = GetFirstBlockIndex ();
    while (index != EVr_PT_INVALID_INDEX) {
	BLOCK *blockPtr = (*this) [index];
	if ((addr >= blockPtr -> start_address) &&
	    (addr < (blockPtr -> start_address + blockPtr -> block_size)) &&
	    (blockPtr -> free_block == FALSE) &&
	    (((vsegment_id != EVr_PT_INVALID_VSEGID) && (vsegment_id == blockPtr -> vseg_id)) || (vsegment_id == EVr_PT_INVALID_VSEGID))) {
	    pat_id     = blockPtr -> pattern_id;
	    start_addr = blockPtr -> start_address;
	    end_addr   = blockPtr -> start_address + blockPtr -> block_size - 1;
	    offset     = addr - blockPtr -> start_address;
	    exec_mode  = addr - blockPtr -> exec_mode;
	    return_status = TRUE;
	    // Break out of the while loop, as pattern is found
	    break;
	}
	else {
	    index = blockPtr -> next_block_index;
	}
    }
    TR_DEBUG8 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::GetPidDetailsFromAddr (vsegment_id = %d, addr = %d, pat_id = %d, start_addr = %d, end_addr = %d, offset = %d, exec_mode = %d) = %d", vsegment_id, addr, pat_id, start_addr, end_addr, offset, exec_mode, return_status);
    return (return_status);
}

/* ***************************************************************************** */

boolean BoardAllocator::
DeletePattern (int32 pat_id)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::DeletePattern (pat_id = %d)", pat_id);
    int32 index = GetFirstBlockIndex ();
    while (index != EVr_PT_INVALID_INDEX) {
	BLOCK *blockPtr = (*this) [index];
	if (pat_id == blockPtr -> pattern_id) {
	    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Inside   BA::DeletePattern (...), Found pattern at index = %d", index);
	    // Free current block
	    blockPtr -> pattern_id = EVr_PT_FREE_BLOCK;
	    // Not to reset the contig_pattern_id, it would be reseted by DeleteCotigPattern() or
	    // when current block gets merged with another block with same contig_pattern_id
	    // blockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
	    blockPtr -> exec_mode = EVP_ExecuteNormal;
	    blockPtr -> free_block = TRUE;
	    blockPtr -> vseg_id = EVr_PT_INVALID_VSEGID;
	    // Check if next block is also free and is of same contig_pattern_id, if so combine it with current block
	    int32 next_block_index = blockPtr -> next_block_index;
	    if (next_block_index != EVr_PT_INVALID_INDEX) {
		BLOCK *nextBlockPtr = (*this) [next_block_index];
		if ((nextBlockPtr -> free_block == TRUE) && (blockPtr -> contig_pattern_id == nextBlockPtr -> contig_pattern_id)) {
		    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Inside   BA::DeletePattern (...), Found next block empty at index = %d", next_block_index);
		    nextBlockPtr -> start_address = 0;
		    blockPtr -> block_size += nextBlockPtr -> block_size;
		    nextBlockPtr -> block_size = 0;
		    nextBlockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
		    int32 next_to_next_block_index = nextBlockPtr -> next_block_index;
		    blockPtr -> next_block_index = next_to_next_block_index;
		    if (next_to_next_block_index != EVr_PT_INVALID_INDEX) {
			BLOCK *nextToNextBlockPtr = (*this) [next_to_next_block_index];
			nextToNextBlockPtr -> prev_block_index = index;
		    }
		    // Add the next block to free block index
		    nextBlockPtr -> next_block_index = GetCachedNextFreeIndexBlock ();
		    SetCachedNextFreeIndexBlock (next_block_index);
		    nextBlockPtr -> prev_block_index = EVr_PT_INVALID_INDEX;
		    if (next_block_index == GetLastBlockIndex ()) {
			SetLastBlockIndex (index);
		    }
		}
	    }
	    // Now check if previous block is also free and is of same contig_pattern_id, if so combine current block with previous block
	    int32 prev_block_index = blockPtr -> prev_block_index;
	    if (prev_block_index != EVr_PT_INVALID_INDEX) {
		BLOCK *prevBlockPtr = (*this) [prev_block_index];
		if ((prevBlockPtr -> free_block == TRUE) && (blockPtr -> contig_pattern_id == prevBlockPtr -> contig_pattern_id)) {
		    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Inside   BA::DeletePattern (...), Found previous block empty at index = %d", prev_block_index);
		    blockPtr -> start_address = 0;
		    prevBlockPtr -> block_size += blockPtr -> block_size;
		    blockPtr -> block_size = 0;
		    blockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
		    next_block_index = blockPtr -> next_block_index;
		    prevBlockPtr -> next_block_index = next_block_index;
		    if (next_block_index != EVr_PT_INVALID_INDEX) {
			BLOCK *nextBlockPtr = (*this) [next_block_index];
			nextBlockPtr -> prev_block_index = prev_block_index;
		    }
		    // Add the current block to free block index
		    blockPtr -> next_block_index = GetCachedNextFreeIndexBlock ();
		    SetCachedNextFreeIndexBlock (index);
		    blockPtr -> prev_block_index = EVr_PT_INVALID_INDEX;
		    if (index == GetLastBlockIndex ()) {
			SetLastBlockIndex (prev_block_index);
		    }
		}
	    }
	    TR_DEBUG2 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::DeletePattern (pat_id = %d) = %d", pat_id, TRUE);
	    return TRUE;
	}
	else {
	    index = blockPtr -> next_block_index;
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_15, 0, "Exiting  BA::DeletePattern (pat_id = %d) = %d", pat_id, FALSE);
    return FALSE;
}

/* ***************************************************************************** */

boolean BoardAllocator::
DeleteContigPattern (short contig_patid)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Entering BA::DeleteContigPattern (contig_patid = %d)", contig_patid);
    int return_status = FALSE;
    if (contig_patid >= 0) {
	int32 index = GetFirstBlockIndex ();
	while (index != EVr_PT_INVALID_INDEX) {
	    BLOCK *blockPtr = (*this) [index];
	    if (contig_patid == blockPtr -> contig_pattern_id) {
		TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Inside   BA::DeleteContigPattern (...), Found contig pattern block at index = %d", index);
		return_status = TRUE;
		int32 next_possible_index = blockPtr -> next_block_index;
		blockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
		if (blockPtr -> free_block == TRUE) {
		    // Check if next block is also free and is of same contig_pattern_id, if so combine it with current block
		    int32 next_block_index = blockPtr -> next_block_index;
		    if (next_block_index != EVr_PT_INVALID_INDEX) {
			BLOCK *nextBlockPtr = (*this) [next_block_index];
			if ((nextBlockPtr -> free_block == TRUE) && (blockPtr -> contig_pattern_id == nextBlockPtr -> contig_pattern_id)) {
			    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Inside   BA::DeleteContigPattern (...), Found next block of same contig_patid at index = %d", next_block_index);
			    nextBlockPtr -> start_address = 0;
			    blockPtr -> block_size += nextBlockPtr -> block_size;
			    nextBlockPtr -> block_size = 0;
			    nextBlockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
			    int32 next_to_next_block_index = nextBlockPtr -> next_block_index;
			    blockPtr -> next_block_index = next_to_next_block_index;
			    next_possible_index = next_to_next_block_index;
			    if (next_to_next_block_index != EVr_PT_INVALID_INDEX) {
				BLOCK *nextToNextBlockPtr = (*this) [next_to_next_block_index];
				nextToNextBlockPtr -> prev_block_index = index;
			    }
			    // Add the next block to free block index
			    nextBlockPtr -> next_block_index = GetCachedNextFreeIndexBlock ();
			    SetCachedNextFreeIndexBlock (next_block_index);
			    nextBlockPtr -> prev_block_index = EVr_PT_INVALID_INDEX;
			    if (next_block_index == GetLastBlockIndex ()) {
				SetLastBlockIndex (index);
			    }
			}
		    }
		    // Now check if previous block is also free and is of same contig_pattern_id, if so combine current block with previous block
		    int32 prev_block_index = blockPtr -> prev_block_index;
		    if (prev_block_index != EVr_PT_INVALID_INDEX) {
			BLOCK *prevBlockPtr = (*this) [prev_block_index];
			if ((prevBlockPtr -> free_block == TRUE) && (blockPtr -> contig_pattern_id == prevBlockPtr -> contig_pattern_id)) {
			    TR_DEBUG1 (EV_PT_ALLOC, BIT_15, 0, "Inside   BA::DeleteContigPattern (...), Found previous block of same contig_patid at index = %d", prev_block_index);
			    blockPtr -> start_address = 0;
			    prevBlockPtr -> block_size += blockPtr -> block_size;
			    blockPtr -> block_size = 0;
			    blockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
			    next_block_index = blockPtr -> next_block_index;
			    prevBlockPtr -> next_block_index = next_block_index;
			    next_possible_index = next_block_index;
			    if (next_block_index != EVr_PT_INVALID_INDEX) {
				BLOCK *nextBlockPtr = (*this) [next_block_index];
				nextBlockPtr -> prev_block_index = prev_block_index;
			    }
			    // Add the current block to free block index
			    blockPtr -> next_block_index = GetCachedNextFreeIndexBlock ();
			    SetCachedNextFreeIndexBlock (index);
			    blockPtr -> prev_block_index = EVr_PT_INVALID_INDEX;
			    if (index == GetLastBlockIndex ()) {
				SetLastBlockIndex (prev_block_index);
			    }
			}
		    }
		}
		// Update index to point to next block in order
		index = next_possible_index;
	    }
	    else {
		index = blockPtr -> next_block_index;
	    }
	}
    }
    return (return_status);
}

/* ***************************************************************************** */

void BoardAllocator::
DebugDump (FILE *fout, int32 indent) const
{
    BoardAllocator *non_const_this = (BoardAllocator *) this;
    fprintf (fout, "%sDebugDump of BoardAllocator (%d) :\n", EV_NS(ev_Indent (indent)), GetBoardId ());
    fprintf (fout, "%sCachedNextFreeIndexBlock = %d, LargestNextFreeIndex = %d, OverflowFlag = %s\n", EV_NS(ev_Indent (indent + 1)), GetCachedNextFreeIndexBlock (), LargestNextFreeIndex, EV_NS((OverflowFlag == TRUE) ? "True" : "False"));
    fprintf (fout, "%sFirstBlockIndex = %d, LastBlockIndex = %d\n", EV_NS(ev_Indent (indent + 1)), GetFirstBlockIndex (), GetLastBlockIndex ());
    int32 num_blocks = BlocksArray.LargestDefined() + 1;
    fprintf (fout, "%sNumber of blocks = %d\n", EV_NS(ev_Indent (indent + 1)), num_blocks);
    if (TR_DEBUG (EV_PT_ALLOC, BIT_19, 0)) {
	for (int32 index = 0; index < num_blocks; index++) {
	    BLOCK *blockPtr = (*non_const_this) [index];
	    fprintf (fout, "%sBlock[%d] ={\n", EV_NS(ev_Indent (indent + 1)), index);
	    fprintf (fout, "%sstart_address     = %d (0x%08x)\n", EV_NS(ev_Indent (indent + 2)), blockPtr -> start_address, blockPtr -> start_address);
	    fprintf (fout, "%sblock_size        = %d\n", EV_NS(ev_Indent (indent + 2)), blockPtr -> block_size);
	    fprintf (fout, "%spattern_id        = %d\n", EV_NS(ev_Indent (indent + 2)), blockPtr -> pattern_id);
	    fprintf (fout, "%scontig_pattern_id = %d\n", EV_NS(ev_Indent (indent + 2)), blockPtr -> contig_pattern_id);
	    fprintf (fout, "%sexec_mode         = %d\n", EV_NS(ev_Indent (indent + 2)), blockPtr -> exec_mode);
	    fprintf (fout, "%sfree_block        = %s\n", EV_NS(ev_Indent (indent + 2)), EV_NS((blockPtr -> free_block) ? "TRUE" : "FALSE"));
	    fprintf (fout, "%svseg_id           = %d\n", EV_NS(ev_Indent (indent + 2)), blockPtr -> vseg_id);
	    fprintf (fout, "%snext_block_index  = %d\n", EV_NS(ev_Indent (indent + 2)), blockPtr -> next_block_index);
	    fprintf (fout, "%sprev_block_index  = %d\n", EV_NS(ev_Indent (indent + 2)), blockPtr -> prev_block_index);
	    fprintf (fout, "%s}\n", EV_NS(ev_Indent (indent + 1)));
	}
    }
    fprintf (fout, "%sSorted by address :\n", EV_NS(ev_Indent (indent + 1)));
    fprintf (fout, "%s-----------------\n", EV_NS(ev_Indent (indent + 1)));
    fprintf (fout, "%s%8s %8s %8s %8s %8s %6s %4s %8s %4s %8s %8s\n", EV_NS(ev_Indent (indent + 1)), EV_NS("Index"), EV_NS("VSegId"), EV_NS("FromAddr"), EV_NS("ToAddr"), EV_NS("Size"), EV_NS("Pid"), EV_NS("PMid"), EV_NS("ExecMode"), EV_NS("Free"), EV_NS("Next"), EV_NS("Prev"));
    fprintf (fout, "%s%8s %8s %8s %8s %8s %6s %4s %8s %4s %8s %8s\n", EV_NS(ev_Indent (indent + 1)), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("------"), EV_NS("----"), EV_NS("--------"), EV_NS("----"), EV_NS("--------"), EV_NS("--------"));
    int32 index = GetFirstBlockIndex ();
    while (index != EVr_PT_INVALID_INDEX) {
	BLOCK *blockPtr = (*non_const_this) [index];
	fprintf (fout, "%s%8d %8d %8d %8d %8d %6d %4d %8s %4s %8d %8d\n", EV_NS(ev_Indent (indent + 1)), index, blockPtr -> vseg_id, blockPtr -> start_address, blockPtr -> start_address + blockPtr -> block_size - 1, blockPtr -> block_size, blockPtr -> pattern_id, blockPtr -> contig_pattern_id, EV_NS ((blockPtr -> exec_mode == EVP_ExecuteNormal) ? "SVM" : "DVM"), EV_NS ((blockPtr -> free_block == TRUE) ? "Free" : "Used"), blockPtr -> next_block_index, blockPtr -> prev_block_index);
	index = blockPtr -> next_block_index;
    }
    fprintf (fout, "%s%8s %8s %8s %8s %8s %6s %4s %8s %4s %8s %8s\n", EV_NS(ev_Indent (indent + 1)), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("------"), EV_NS("----"), EV_NS("--------"), EV_NS("----"), EV_NS("--------"), EV_NS("--------"));
    if (TR_DEBUG (EV_PT_ALLOC, BIT_18, 0)) {
	fprintf (fout, "%sFree indexes :\n", EV_NS(ev_Indent (indent + 1)));
	fprintf (fout, "%s------------\n", EV_NS(ev_Indent (indent + 1)));
	fprintf (fout, "%s%8s %8s %8s %8s %8s %6s %4s %8s %4s %8s %8s\n", EV_NS(ev_Indent (indent + 1)), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("------"), EV_NS("----"), EV_NS("--------"), EV_NS("----"), EV_NS("--------"), EV_NS("--------"));
	index = GetCachedNextFreeIndexBlock ();
	while (index != EVr_PT_INVALID_INDEX) {
	    BLOCK *blockPtr = (*non_const_this) [index];
	    fprintf (fout, "%s%8d %8d %8d %8d %8d %6d %4d %8s %4s %8d %8d\n", EV_NS(ev_Indent (indent + 1)), index, blockPtr -> vseg_id, blockPtr -> start_address, blockPtr -> start_address + blockPtr -> block_size - 1, blockPtr -> block_size, blockPtr -> pattern_id, blockPtr -> contig_pattern_id, EV_NS ((blockPtr -> exec_mode == EVP_ExecuteNormal) ? "SVM" : "DVM"), EV_NS ((blockPtr -> free_block == TRUE) ? "Free" : "Used"), blockPtr -> next_block_index, blockPtr -> prev_block_index);
	    index = blockPtr -> next_block_index;
	}
	fprintf (fout, "%s%8s %8s %8s %8s %8s %6s %4s %8s %4s %8s %8s\n", EV_NS(ev_Indent (indent + 1)), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("--------"), EV_NS("------"), EV_NS("----"), EV_NS("--------"), EV_NS("----"), EV_NS("--------"), EV_NS("--------"));
    }
}

/* ***************************************************************************** */

void BoardAllocator::
Zap ()
{
    int32 current_block_index = GetFirstBlockIndex ();
    // Leave the first block, later programmed to initial values
    if (current_block_index != EVr_PT_INVALID_INDEX) {
	BLOCK *blockPtr = (*this) [current_block_index];
	current_block_index = blockPtr -> next_block_index;
	// Remove all the remaining blocks and move them to free list
	while (current_block_index != EVr_PT_INVALID_INDEX) {
	    blockPtr = (*this) [current_block_index];
	    int32 saved_current_block_index = current_block_index;
	    blockPtr -> start_address = 0;
	    blockPtr -> block_size = 0;
	    blockPtr -> pattern_id = EVr_PT_FREE_BLOCK;
	    blockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
	    blockPtr -> exec_mode = EVP_ExecuteNormal;
	    blockPtr -> free_block = TRUE;
	    blockPtr -> vseg_id = EVr_PT_INVALID_VSEGID;
	    current_block_index = blockPtr -> next_block_index;
	    blockPtr -> next_block_index = GetCachedNextFreeIndexBlock ();
	    SetCachedNextFreeIndexBlock (saved_current_block_index);
	    blockPtr -> prev_block_index = EVr_PT_INVALID_INDEX;
	}
	current_block_index = GetFirstBlockIndex ();
	SetLastBlockIndex (current_block_index);
	blockPtr = (*this) [current_block_index];
	blockPtr -> start_address = 0;
	blockPtr -> block_size = CachedMaxSize;
	blockPtr -> pattern_id = EVr_PT_FREE_BLOCK;
	blockPtr -> contig_pattern_id = EVr_PT_NO_PMID;
	blockPtr -> exec_mode = EVP_ExecuteNormal;
	blockPtr -> free_block = TRUE;
	blockPtr -> vseg_id = EVr_PT_INVALID_VSEGID;
	blockPtr -> next_block_index = EVr_PT_INVALID_INDEX;
	blockPtr -> prev_block_index = EVr_PT_INVALID_INDEX;
	OverflowFlag = FALSE;
    }
}

/* ***************************************************************************** */

void BoardAllocator::
SetPatternId (int32 pat_id)
{
    CurrentPatternId = pat_id;
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetPatternId ()
{
    return CurrentPatternId;
}

/* ***************************************************************************** */

void BoardAllocator::
SetContigPatternId (int32 contig_patid)
{
    CurrentContigPatternId = contig_patid;
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetContigPatternId ()
{
    return CurrentContigPatternId;
}

/* ***************************************************************************** */

int32 BoardAllocator::
GetCachedLastUsedBlockIndex ()
{
    return CachedLastUsedBlockIndex;
}

/* ***************************************************************************** */
