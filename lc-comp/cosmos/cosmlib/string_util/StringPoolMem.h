/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *	class StringPoolMem
 *
 *  This class stores a unique copy of strings in a hash table. It is designed to
 *  optimize memory use while still being fast. In particular it does not use STL
 *  and it allocates memory for strings and hash buckets in reasonable size chunks
 *  to avoid large numbers of memory allocations.
 *
 *  Strings in the pool are referenced with the PooledString object. See the comments
 *  in PooledString.h for more usage information.
 *
 *  The string pool is intentionally not designed to allow strings to be removed
 *  from the pool to make it more efficient and a bit simpler.
 *
 *  The string pool is designed to allow lookups to be thread-safe WITHOUT the
 *  need for a critical section lock. A lock is only used when a new string is
 *  added to the pool. [Making both read and write lock-free is a difficult problem
 *  involving complex code; see the literature on "lock-free" and "wait-free"
 *  algorithms. This class goes half way by doing lock-free reads but using a
 *  lock for writes as reading is what we really need to be fast in XTOS.]
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "cosmlib/thread_support/Mutex.h"
#include <string>

namespace LTXC
{
	namespace Cosmos {

		class StringPoolMem {
			friend class TestStringPool;
		public:
			StringPoolMem();
			~StringPoolMem();

			//! Get the pooled version of a string, add to the pool if not already there.
			// The returned pointer is a unique pointer to the pooled version of a string. It remains
			// valid for the life of the process and is thread-safe to access. Normal string comparison
			// methods like strcmp() can be used to compare the pooled string to another non-pooled string,
			// and it is also possible to simply compare the pointer with another PooledString because
			// they are unique for any given string.
			const char *PoolString(const char *str);

			void displayInfo(std::ostream&);

		private:
			// ===== Hash Table Structure and Parameters =====
			enum { 
				//! Initial number of buckets in the hash table, doubled each time we grow the table
				INIT_BUCKET_COUNT = 512, // must be a power of 2
				//! Grow the hash table when there are more that this number of entries per bucket on average
				HASH_GROW_THRESHOLD = 4,
				//! The strings are stored in large buffers to reduce the number of memory allocations
				STRING_STORAGE_BUFFER_DEFAULT_SIZE = 4096,
				//! A string buffer is considered full when less than this number of bytes are left in it
				STRING_STORAGE_BUFFER_FULL_THRESHOLD = 8,
				// Each bucket points to a series of vectors of strings, allocated from a pool
				//! Number of strings in each bucket vector
				BUCKET_VECTOR_SIZE = 7,
				//! Number of bucket vectors to allocate in one go
				BUCKET_VECTOR_INCR = 512
			};
			//! A vector of string pointers, vectors can be linked into a list
			struct BucketVector {
				const char *_string[BUCKET_VECTOR_SIZE];	// array of string pointers
				BucketVector *_nextVector;					// for linking vectors into a list
			};
			//! Pool of bucket vectors allocated in one go for efficiency
			struct BucketVectorPool {
				BucketVector _vectors[BUCKET_VECTOR_INCR];
				BucketVectorPool *_nextPool;	// for linking pools into a list
			};

			//! Buffer for storing strings allocated in one go for efficiency
			struct StringBuffer {
				char *_strings;				// pointer to the actual storage space
				size_t _nextFreePos;		// index for writing the next string in this buffer
				size_t _numFreeBytes;		// how much free space remains in this buffer
				StringBuffer *_nextBuffer;	// for linking buffers into a list
			};

			//! Hash Table indexing the strings
			// Of course there is only really one hash table for the string pool.
			// It is a separate nested class to allow multiple tables to exist temporarily
			// while the hash table is being increased in size. This allows readers
			// to continue accessing the string pool during this operation without the
			// need to lock them.
			class HashTable {
				StringPoolMem & _parent;
				//! Size of hash table (number of buckets)
				signed int _numBuckets;
				//! Need to grow the table when this number of strings is reached
				signed int _growLimit;
				//! The hash table: array of buckets, each one is a vector of strings
				BucketVector **_buckets;

			public:
				//! For linking tables into a list
				HashTable *_nextTable;

				HashTable(signed int numBuckets, StringPoolMem & parent);
				~HashTable();

				//! Look up an entry in the table
				const char *Find(const char *str, unsigned int fullHashValue) const;
				//! Add a string to the table
				void Add(const char *pooledString, unsigned int fullHashValue);
				//! Get the number of strings beyond which we should increase the table size
				signed int GetGrowLimit() const { return _growLimit; }
				//! Increase the size of the hash table
				HashTable *IncreaseSize() const;

			private: // Disallow copies of any kind.
				HashTable(const HashTable &rhs);
				HashTable &operator=(const HashTable &rhs);
			};
			
			//! Nested helper class to record the use of the pool and do garbage collection
			class AutoRefCounter {
				StringPoolMem & _parent;
			public:
				AutoRefCounter(StringPoolMem & parent);
				~AutoRefCounter();
			};

			//! Copy constructor - disallowed, not implemented
			StringPoolMem(const StringPoolMem &rhs);
			//! Assignment operator - disallowed, not implemented
			StringPoolMem &operator=(const StringPoolMem &rhs);

			//! Store a string to create the unique pooled version
			const char *StoreString(const char *str, size_t len);
			//! Get a new bucket vector
			BucketVector *GetNewBucketVector();
			//! Free a list of bucket vectors
			void FreeBucketVectors(BucketVector *bucketVectors);
			//! Delete old hash tables
			void GarbageCollector();

		private:
			//! Reference count of clients reading or writing the table
			AtomicCounter _refCount;
			//! Lock for thread-safe access when updating the StringPool
			// The StringPool is designed so it no lock is needed when reading
			// it, even while it is being updated. The lock is just to prevent
			// more than one thread updating it at the same time.
			Mutex _stringPoolLock;

			// ===== Hash Table Variables =====
			//! Pointer to the current hash table
			HashTable *_hashTable;
			//! List of old hash tables - can't be deleted until all readers have finished
			HashTable *_oldHashTableListHead;
			//! Number of entries in the string pool
			AtomicCounter _numPooledStrings;
			//! Linked list of buffers with space for string storage
			StringBuffer *_availableStringBufferListHead;
			//! Linked list of full buffers for string storage
			StringBuffer *_fullStringBufferListHead;
			//! Linked list of pools for bucket vector storage.
			BucketVectorPool *_bucketVectorPoolListHead;
			//! List of free bucket vectors
			BucketVector *_freeBucketVectorListHead;
		};
	}
}

