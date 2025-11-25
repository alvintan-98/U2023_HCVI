/*************************************************************************\    
* (c) Copyright 2006-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "BitMaskMemPool.h" // Assure can build standalone
#include <string>
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/thread_support/Mutex.h"
#include <iostream>

using namespace LTXC;
using Cosmos::BitMaskMemPool;

namespace {
	//! Lock for thread-safe access
	Cosmos::Mutex _memPoolLock;

	//-------------------------------------------------
	typedef BitMaskMemPool::MemUnit MemUnit;
	const long MEM_ALLOC_SIZE(1024);
	//------------------------------------------
	// BitMask memory is managed in two stages.
	//  For initial allocation, memory is managed by the MemPool object.
	//  This allocates memory in MEM_ALLOC_SIZE chunks and breaks this 
	//   up to pieces it hands out to the BitMask.
	class MemPool;
	//------------------------------------------
	// When a BitMask releases its memory, this is managed by the RecyclePool.
	//  The recyle pool manages memory in fixed-sized chunks based on the 
	//  original size request. 
	class RecyclePool;
	//------------------------------------------
	// Together this provides a very efficent mechanism for the runtime
	//  usage of bitmasks.  This is because a testProgram will cycle through
	//  bitmasks in the production execution of the program over and over.
	//  Re-using the same bitMask sizes over and over.

	//------------------------------------------------------
	//------------------------------------------------------
	//! A Bucket contains a table of recycled memory block, buckets can be linked in a list
	class Bucket {
		enum { TableSize = 14 };
		MemUnit *_table[TableSize]; // array of block pointers
		signed int _numUsed;	    // number of available blocks in _block[]
		Bucket *_next;		// for linking buckets into a list
	public:
		Bucket(): _numUsed(0), _next(0) {}
		~Bucket() {}
		MemUnit *getBlock() {
			_numUsed -= 1;
			MemUnit *blk(_table[_numUsed]);
			_table[_numUsed] = NULL;
			return blk;
		}
		void addBlock(MemUnit *blk) {
			_table[_numUsed] = blk;
			_numUsed++;
		}
		bool empty()   const { return _numUsed <= 0; }
		bool isFull()  const { return _numUsed >= TableSize; }
		Bucket *next() const { return _next; }
		Bucket *link(Bucket *n) { _next = n; return this; }
		Bucket *unLink() { Bucket *n(_next); _next = 0; _numUsed=0; return n; }
	private: // Disallow copies of any kind
		Bucket(const Bucket&);
		Bucket &operator=(const Bucket&);
	};
	// Bucket table contains free buckets for each bitMask size recycled.
	// Defined here so can be (MUST BE) initialize from bss dll image space at dll load time. 
	static Bucket *_bucketArray[BitMaskMemPool::MAX_UNITS] = { NULL, };
	// Current free list of buckets.
	static Bucket *_freeBuckets = NULL;
	//------------------------------------------------------
	//! ChunkOfBuckets used for efficent bucket allocation
	class ChunkOfBuckets {
		ChunkOfBuckets *_next;     // for linking Chunks into a list

		enum { GrowSize = 32 };
		Bucket _table[GrowSize]; // array of Buckets allocated in 1 shot.
	public:
		ChunkOfBuckets();
		~ChunkOfBuckets() {}
		Bucket *first() { return &_table[0]; }
	private: // Disallow copies of any kind.
		ChunkOfBuckets(const ChunkOfBuckets&);
		ChunkOfBuckets &operator=(const ChunkOfBuckets&);
	};
	// Allocate list to maintain allocation list.  Will never be free'd.
	static ChunkOfBuckets *_chunkAllocList = NULL;
	//------------------------------------------------------
	ChunkOfBuckets::ChunkOfBuckets(): _next(_chunkAllocList) {
		_chunkAllocList = this;
		Bucket *next(0); // Link table together First->[1]->[2]->..->Last.
		for(int i(GrowSize); --i >= 0; ) 
			next = _table[i].link(next);
	}
	//------------------------------------------------------
	//------------------------------------------------------
	// Recycle pool manages recycled memory blocks, maintaining original size.
	class RecyclePool {
		static Bucket *getBucket() {
			if (!_freeBuckets) {
				// Allocate more buckets . This is done in big chunks for best performance.
				ChunkOfBuckets *chunk = new ChunkOfBuckets;
				if (!chunk)
					COSMOS_THROW(Cosmos::OutOfMemory, 
								 "Failed to get memory for bit mask storage.", 
								 "Could not allocate memory for a BucketVectorPool object.");
				_freeBuckets = chunk->first();
			}
			Bucket *bucket = _freeBuckets;
			_freeBuckets = bucket->unLink();
			return bucket;
		}

	public:
		//------------------------------------------------------
		static MemUnit *getBlock(int size) {
			Bucket *bucket = _bucketArray[size-1];
			if (!bucket) return 0; // No bucket == no memory.
			// Have a bucket for this size memoryBlock.
			//  It is guarenteed to have atleast 1 block in it.
			//  Pop the top block out of the table.
			MemUnit *block(bucket->getBlock());
			if (bucket->empty()) {
				// This Bucket is now empty - unlink and return to the free list
				_bucketArray[size-1] = bucket->next();
				_freeBuckets = bucket->link(_freeBuckets);
			}
			return block;
		}
		
		static void recycleBlock(MemUnit *blk, int size) {
			// Push an entry on to the top of the first bucket of free blocks for this size
			Bucket *bucket = _bucketArray[size-1];
			if (!bucket || bucket->isFull()) {
				bucket = getBucket(); // Need to allocate a new bucket vector and link it in
				_bucketArray[size-1] = bucket->link(_bucketArray[size-1]);
			}
			bucket->addBlock(blk);
		}
	private: // Disallow any creation, Recycle pool is simply for organization.
		RecyclePool();
		~RecyclePool();
	};

	//------------------------------------------------------
	//------------------------------------------------------
	class MemBuffer {
		MemUnit _units[MEM_ALLOC_SIZE];	//! memory storage buffer
		signed int _freeSize;	  //! how much unused space remains in this buffer
		MemBuffer *_next; //! for linking buffers into a list
	public:
		MemBuffer(): _freeSize(MEM_ALLOC_SIZE), _next(0) {}
		~MemBuffer() {}
		MemBuffer *link(MemBuffer *n) { _next = n; return this; }
		MemBuffer *next()      const { return _next; }
		bool hasRoom(int size) const { return _freeSize >= size; }
		bool isFull()          const { return _freeSize <= 0; }
		MemUnit *alloc(int size) { 
			MemUnit *b(&_units[MEM_ALLOC_SIZE-_freeSize]); 
			_freeSize-=size; 
			return b;
		}

	private: // Disallow copies of any kind.
		MemBuffer(const MemBuffer&);
		MemBuffer &operator=(const MemBuffer&);
	};
	//! List of buffers with some available space memory
	static MemBuffer *_availList = NULL;
	//! List of buffers that are completely used up
	static MemBuffer *_fullList  = NULL;
	//------------------------------------------------------
	// Mem pool manages new allocation of bitmask memory maintaining original size.
	class MemPool {
	public:
		static MemUnit *getBlock(int size) {
			// First find a buffer with enough unused space in it
			MemBuffer *buff, *prev(0);
			for(buff = _availList; buff != NULL; prev = buff, buff = prev->next())
				if (buff->hasRoom(size)) break;

			if (!buff) {
				// Allocate more memory. This is done in big chunks for best performance.
				buff = new MemBuffer;
				if (!buff)
					COSMOS_THROW(Cosmos::OutOfMemory, 
								 "Failed to get memory for bit mask storage.", 
								 "Could not allocate memory for a MemBuffer object.");
				prev = 0;
				_availList = buff->link(_availList);
			}
			MemUnit *newBlock(buff->alloc(size));

			// If buffer is full, transfer it from the available list to the full list
			if (buff->isFull()) {
				if (buff == _availList)
					_availList = buff->next();
				else 
					if ((prev != 0) && (prev->next() == buff))
						prev->link(buff->next());
					else
						COSMOS_THROW(Cosmos::RuntimeError,
									 "Mismatch in BitMaskPool handling.", 
									 "Unexpected error condition detected in bitmask memory management.");

				_fullList = buff->link(_fullList);
			}
			return newBlock;
		}

	private: // Disallow any creation, Mem pool is simply for organization.
		MemPool();
		~MemPool();
	};
}

//-----------------------------------------------------------------------------
/*! Get a memory block from the pool.
*
* @param size the size of the block in "units"
* @return a pointer to the allocated memory block
*/
//-----------------------------------------------------------------------------
MemUnit *BitMaskMemPool::get(signed int size)
{
	if (size <= 0)
		return NULL;

	if (size > BitMaskMemPool::MAX_UNITS)
		COSMOS_THROW(RuntimeError, 
					 "Failed to free memory for bit mask storage.", 
					 "Block size is out of range.");

	Mutex::Lock lock(_memPoolLock);
	MemUnit *memBlock(RecyclePool::getBlock(size)); // First try to get a previously free'd block.
	if (!memBlock)
		memBlock = MemPool::getBlock(size);	// No luck, get a new one from the memPool
	return memBlock;
}

//-----------------------------------------------------------------------------
/*! Release a memory block back into the pool.
*
* @param blk pointer to the block to be freed
* @param size the size of the block in "units"
*/
//-----------------------------------------------------------------------------
void BitMaskMemPool::release(MemUnit *blk, signed int size)
{
	if (size <= 0)
		return;

	if (size > BitMaskMemPool::MAX_UNITS)
		COSMOS_THROW(RuntimeError, 
					 "Failed to free memory for bit mask storage.",
					 "Block size is out of range.");
	if (!blk)
		COSMOS_THROW(AssertionFailure, 
					 "Failed to free memory for bit mask storage.", 
					 "Attempt to free null block pointer");

	Mutex::Lock lock(_memPoolLock);
	RecyclePool::recycleBlock(blk, size); // Put block into the bucket pool for re-use.
}

//-----------------------------------------------------------------------------
