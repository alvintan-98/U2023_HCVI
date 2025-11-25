/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include <cstring> // Compatibility with GCC 4.3 (memset,etc...)

#include "StringPoolMem.h"
#include "lookup3.h"

#include "cosmlib/exception/Exceptions.h"

using namespace LTXC;
using Cosmos::StringPoolMem;

//-----------------------------------------------------------------------------
/*!
* No special action is needed in the constructor.
*/
//-----------------------------------------------------------------------------
StringPoolMem::StringPoolMem() :
	_stringPoolLock(__FILE__),
 	_hashTable(NULL),
	_oldHashTableListHead(NULL),
	_availableStringBufferListHead(NULL),
	_fullStringBufferListHead(NULL),
	_bucketVectorPoolListHead(NULL),
	_freeBucketVectorListHead(NULL)
{
}

//-----------------------------------------------------------------------------
/*!
* The destructor deletes all allocated memory.
*/
//-----------------------------------------------------------------------------
StringPoolMem::~StringPoolMem()
{
	// Delete any old hash tables
	GarbageCollector();

	// Delete the current hash table
	delete _hashTable;

	// Free the pools of bucket vectors
	BucketVectorPool *nextPool = NULL;
	for (BucketVectorPool *pool = _bucketVectorPoolListHead; pool != NULL; pool = nextPool) {
		nextPool = pool->_nextPool;
		delete pool;
	}
	// Free the buffers for string storage
	StringBuffer *nextBuffer = NULL;
	for (StringBuffer *buffer = _availableStringBufferListHead; buffer != NULL; buffer = nextBuffer) {
		nextBuffer = buffer->_nextBuffer;
		delete[] buffer->_strings;
		delete buffer;
	}

	for (StringBuffer *buffer = _fullStringBufferListHead; buffer != NULL; buffer = nextBuffer) {
		nextBuffer = buffer->_nextBuffer;
		delete[] buffer->_strings;
		delete buffer;
	}
}

void StringPoolMem::displayInfo(std::ostream &ostr)
{
	unsigned int numHashs(0);
	unsigned int oldHashs(0);
	unsigned int growLim(0);
	for(HashTable *ptr(_hashTable); ptr!=0; ptr=ptr->_nextTable) {
		++numHashs;
		growLim = ptr->GetGrowLimit();
	}
	for(HashTable *ptr(_oldHashTableListHead); ptr!=0; ptr=ptr->_nextTable)
		++oldHashs;

	unsigned int numBPools(0);
	for(BucketVectorPool *bptr(_bucketVectorPoolListHead); bptr!=0; bptr=bptr->_nextPool)
		++numBPools;

	unsigned int numABufs(0);
	unsigned int numFBufs(0);
	unsigned int usedSize(0);
	unsigned int freeSize(0);
	unsigned int wastSize(0);
	for(StringBuffer *bptr(_availableStringBufferListHead); bptr!=0; bptr=bptr->_nextBuffer) {
		++numABufs;
		usedSize += bptr->_nextFreePos;
		freeSize += bptr->_numFreeBytes;
	}
	for(StringBuffer *bptr(_fullStringBufferListHead); bptr!=0; bptr=bptr->_nextBuffer) {
		++numFBufs;
		usedSize += bptr->_nextFreePos;
		wastSize += bptr->_numFreeBytes; // This will never be used and is wasted.
	}

	ostr<<"PooledString: #Strings="<<_numPooledStrings.get()
		<<", size="<<usedSize
		<<", aval="<<freeSize
		<<", wast="<<wastSize
		<<", GLim="<<growLim
		<<", Pols="<<numBPools
		<<", Bufs="<<numABufs<<"+"<<numFBufs
		<<", Hash="<<numHashs<<"/"<<oldHashs
		<<", refs="<<_refCount.get()
		<<std::endl;		
}

//-----------------------------------------------------------------------------
/*! Get the pooled version of a string.
*
* This method finds the entry for the given string in the pool and returns a pointer
* to it. If there is no entry, one is added.
*
* The returned pointer is a unique pointer to the pooled version of a string. It remains
* valid for the life of the process and is thread-safe to access. Normal string comparison
* methods like strcmp() can be used to compare the pooled string to another non-pooled string,
* and it is also possible to simply compare the pointer with another PooledString because
* they are unique for any given string.
*/
//-----------------------------------------------------------------------------
const char *StringPoolMem::PoolString(const char *str)
{
	size_t len = strlen(str);
	unsigned int fullHashValue = hashlittle(str, len, 0);
	len += 1; // also count null terminator from now on

	AutoRefCounter(*this); // Record that we are using the string pool
	signed int oldNumPooledStrings = _numPooledStrings.get();

	// Check if this string is already pooled. The pool is designed to allow
	// this to be done without locking it. First take a copy of the current
	// master hash table pointer, because a writer may update _hashTable while
	// we are reading it if it needs to grow the table.
	const HashTable *curHashTable = _hashTable;
	const char *pooledString = (curHashTable == NULL) ? NULL : curHashTable->Find(str, fullHashValue);
	if (pooledString != NULL)
		return pooledString;

	// TAKE CARE if you change this code - only take the lock if there is really
	// something to do. Normal reads of the pool should be lock-free.
	Mutex::Lock writeLock(_stringPoolLock);

	if (_numPooledStrings.get() != oldNumPooledStrings) {
		// The table has been updated while we were waiting for the write lock so we
		// must re-check for the string
		pooledString = (_hashTable == NULL) ? NULL : _hashTable->Find(str, fullHashValue);
		if (pooledString != NULL)
			return pooledString;
	}

	// Add the string to the string storage area
	pooledString = StoreString(str, len);

	// Grow the hash table if it is getting too full
	if (_hashTable == NULL) {
		// Create an initial empty hash table
		HashTable *newHashTable = new HashTable(INIT_BUCKET_COUNT, *this);
		if (newHashTable == NULL) 
			COSMOS_THROW(OutOfMemory, 
						 "Failed to create the XTOS string pool.", 
						 "Could not allocate memory for a HashTable object.");

		// Switch over to the new table in a thread-safe but lock-free way
		_hashTable = newHashTable; // Should be atomic so is thread-safe.
	}
	else if (_numPooledStrings.get() >= _hashTable->GetGrowLimit()) {
		// Create a new hash table with double the number of buckets and rehash all the old
		// entries into the new table.
		HashTable *newHashTable = _hashTable->IncreaseSize();

		// Now switch the pool over to the new hash table in a thread-safe lock-free way
		HashTable *oldHashTable(_hashTable);
		_hashTable = newHashTable;

		// We can't delete the old hash table right away as there may be readers using it. Add
		// it the "old" list. It will be deleted when the reference count for the string pool
		// gets to zero.
		oldHashTable->_nextTable = _oldHashTableListHead;
		_oldHashTableListHead = oldHashTable;
	}

	// Add the pooled string to the right bucket in the hash table
	_hashTable->Add(pooledString, fullHashValue);

	_numPooledStrings.inc();
	return pooledString;
}

//-----------------------------------------------------------------------------
/*! Add a string to the string storage buffers
*
* This creates the unique pooled copy of the given string. The caller must have
* checked that the string is not already pooled before calling this method.
*
* @param str the C string to be stored
* @param len the number of bytes to be stored, including the NULL terminator
* @return pointer to the new "pooled" version of the string
*/
//-----------------------------------------------------------------------------
const char *StringPoolMem::StoreString(const char *str, size_t len)
{
	// First find a buffer with enough space in it
	StringBuffer *buffer;
	for (buffer = _availableStringBufferListHead; buffer != NULL; buffer = buffer->_nextBuffer)
		if (buffer->_numFreeBytes >= len)
			break;

	if (buffer == NULL) {
		// Allocate more space for storing the pooled strings. This is done in big chunks for best performance.
		buffer = new StringBuffer;
		if (buffer == NULL)
			COSMOS_THROW(OutOfMemory, 
						 "Failed to store a string in the XTOS string pool.", 
						 "Could not allocate memory for a StringBuffer object.");

		size_t bufferSize(STRING_STORAGE_BUFFER_DEFAULT_SIZE);
		if (bufferSize < len) bufferSize = len;
		buffer->_strings = new char[bufferSize];
		if (buffer->_strings == NULL)
			COSMOS_THROW(OutOfMemory, 
						 "Failed to store a string in the XTOS string pool.", 
						 "Could not allocate memory for string storage space.");

		buffer->_nextFreePos = 0;
		buffer->_numFreeBytes = bufferSize;
		buffer->_nextBuffer = _availableStringBufferListHead;
		_availableStringBufferListHead = buffer;
	}
	char *ptr = &buffer->_strings[buffer->_nextFreePos];
	memcpy(ptr, str, len);
	buffer->_nextFreePos += len;
	buffer->_numFreeBytes -= len;
	const char *pooledString = ptr;

	// If buffer is full, transfer it from the available list to the full list
	if (buffer->_numFreeBytes < STRING_STORAGE_BUFFER_FULL_THRESHOLD) {
		if (buffer == _availableStringBufferListHead)
			_availableStringBufferListHead = buffer->_nextBuffer;
		else 
			for (StringBuffer *curBuffer = _availableStringBufferListHead; 
				 curBuffer != NULL; curBuffer = curBuffer->_nextBuffer)
				if (curBuffer->_nextBuffer == buffer) {
					curBuffer->_nextBuffer = buffer->_nextBuffer;
					break;
				}

		buffer->_nextBuffer = _fullStringBufferListHead;
		_fullStringBufferListHead = buffer;
	}

	return pooledString;
}

//-----------------------------------------------------------------------------
/*! Get a new bucket vector
*
* This method gets a new empty bucket vector for storing entries (pointers to
* pooled strings) in a bucket of the has table. For best performance bucket
* vectors are allocated in large chunks and a list of free bucket vectors is
* maintained.
*
* @return pointer to the new BucketVector object
*/
//-----------------------------------------------------------------------------
StringPoolMem::BucketVector *StringPoolMem::GetNewBucketVector()
{
	if (_freeBucketVectorListHead == NULL) {
		// Allocate more bucket vectors. This is done in big chunks for best performance.
		BucketVectorPool *pool = new BucketVectorPool;
		if (pool == NULL)
			COSMOS_THROW(OutOfMemory, 
						 "Failed to store a string in the XTOS string pool.",
						 "Could not allocate memory for a BucketVectorPool object.");

		pool->_nextPool = _bucketVectorPoolListHead;
		_bucketVectorPoolListHead = pool;
		for (int i = 0; i < BUCKET_VECTOR_INCR; ++i) {
			pool->_vectors[i]._nextVector = _freeBucketVectorListHead;
			_freeBucketVectorListHead = &pool->_vectors[i];
		}
	}
	BucketVector *bucketVector = _freeBucketVectorListHead;
	_freeBucketVectorListHead = bucketVector->_nextVector;
	for (int i = 0; i < BUCKET_VECTOR_SIZE; ++i)
		bucketVector->_string[i] = NULL;

	return bucketVector;
}

//-----------------------------------------------------------------------------
/*! Free a list of bucket vectors
*
* Return a linked list of bucket vectors to the free list.
*
* @param bucketVectors pointer to the head of the list of bucket vectors that are no longer used
*/
//-----------------------------------------------------------------------------
void StringPoolMem::FreeBucketVectors(BucketVector *bucketVectors)
{
	BucketVector *nextVec;
	for (BucketVector *vec = bucketVectors; vec != NULL; vec = nextVec) {
		nextVec = vec->_nextVector;
		vec->_nextVector = _freeBucketVectorListHead;
		_freeBucketVectorListHead = vec;
	}
}

//-----------------------------------------------------------------------------
/*! Delete old unused objects
*
* When the hash table is increased in size a copy is made and master pointer is
* switched to it, in order to allow lock-free reading of the pool. The old table
* is added to a list to be deleted when no more readers are using it.
*/
//-----------------------------------------------------------------------------
void StringPoolMem::GarbageCollector()
{
	// TAKE CARE if you change this code - only call this method if there is
	// really something to do. Normal reads of the pool should be lock-free.
	Mutex::Lock writeLock(_stringPoolLock);
	while (_oldHashTableListHead != NULL) {
		HashTable *hashTable = _oldHashTableListHead;
		_oldHashTableListHead = hashTable->_nextTable;
		delete hashTable;
	}
}

//-----------------------------------------------------------------------------
/*!
* Hash Table - constructor
*/
//-----------------------------------------------------------------------------
StringPoolMem::HashTable::HashTable(signed int numBuckets, StringPoolMem & parent):
	_parent(parent),
	_numBuckets(numBuckets),
	_growLimit(_numBuckets * HASH_GROW_THRESHOLD),
	_buckets(new BucketVector *[_numBuckets]),
	_nextTable(NULL)
{
	if (_buckets == NULL) {
		const char *summary = (numBuckets == parent.INIT_BUCKET_COUNT) ?
			"Failed to create the XTOS string pool." : "Failed to increase the size of the XTOS string pool.";
		COSMOS_THROW(OutOfMemory, summary, 
					 "Could not allocate memory for an array of BucketVector pointers.");
	}
	// TBD: replace with memset or equivalent...
	for (signed int i = 0; i < numBuckets; ++i)
		_buckets[i] = NULL;
}

//-----------------------------------------------------------------------------
/*!
* Hash Table - destructor
*/
//-----------------------------------------------------------------------------
StringPoolMem::HashTable::~HashTable()
{
	// Return all the bucket vectors to the free pool
	for (signed int bucketNum = 0; bucketNum < _numBuckets; ++bucketNum)
		_parent.FreeBucketVectors(_buckets[bucketNum]);

	// Free the bucket array
	delete[] _buckets;
}

//-----------------------------------------------------------------------------
/*!
* Hash Table - find an entry in the table
*
* @param str the normal C string to find
* @param the full (unmasked) hash value of the string
* @return the unique pooled copy of the string, or NULL if the string is not yet pooled
*/
//-----------------------------------------------------------------------------
const char *StringPoolMem::HashTable::Find(const char *str, unsigned int fullHashValue) const
{
	// Note that the hash table is designed to allow lookups of existing pooled strings without
	// the need for locks. New entries may be added to this hash table while we are reading it,
	// but it is done in a way that makes it safe to read it.
	unsigned int bucketNum = fullHashValue & (_numBuckets - 1);
	BucketVector *bucketVector = _buckets[bucketNum];
	while (bucketVector != NULL) {
		for (int i = 0; i < BUCKET_VECTOR_SIZE; ++i) {
			const char *curString = bucketVector->_string[i];
			if (curString == NULL)
				break;

			if ( strcmp(curString, str) == 0)
				return curString;
		}
		bucketVector = bucketVector->_nextVector;
	}

	return NULL;
}

//-----------------------------------------------------------------------------
/*!
* Hash Table - add an entry to the table
*
* @param str pointer to the pooled string to add
* @param the full (unmasked) hash value of the string
*/
//-----------------------------------------------------------------------------
void StringPoolMem::HashTable::Add(const char *pooledString, unsigned int fullHashValue)
{
	unsigned int bucketNum = fullHashValue & (_numBuckets - 1);
	// Is there room for an entry in the first bucket?
	BucketVector *firstBucketVector = _buckets[bucketNum];
	if ( (firstBucketVector != NULL) && (firstBucketVector->_string[BUCKET_VECTOR_SIZE-1] == NULL) ) {
		// Add string to this bucket
		const char **pVectorEntry = &firstBucketVector->_string[0];
		for (int i = 0; i < BUCKET_VECTOR_SIZE; ++i, ++pVectorEntry)
			if (*pVectorEntry == NULL) {
				// Add the new entry to the hash table in a thread-safe but lock-free way
				*pVectorEntry = pooledString; // Should be atomic so is thread-safe.
				break;
			}
	}
	else {
		// Add a new vector to this bucket in a thread-safe lock-free way
		// First get a vector and add the string to it. The interlocked
		// setting of the pointer to the new vector must be done last, after
		// everything else has been set up.
		BucketVector *newBucketVector = _parent.GetNewBucketVector();
		newBucketVector->_string[0] = pooledString;
		newBucketVector->_nextVector = _buckets[bucketNum];

		BucketVector **bPtr = &_buckets[bucketNum];
		*bPtr = newBucketVector; // Should be atomic so is thread-safe.
	}
}

//-----------------------------------------------------------------------------
/*!
* Hash Table - increase the size of the table
*
* This method creates a new copy of this hash table with more buckets.
*
* @return pointer to a new hash table with more buckets than this one
*/
//-----------------------------------------------------------------------------
StringPoolMem::HashTable *StringPoolMem::HashTable::IncreaseSize() const
{
	// Create a new hash table with double the number of buckets and rehash all the old
	// entries into the new table.
	signed int oldNumBuckets = _numBuckets;
	signed int newNumBuckets = oldNumBuckets * 2;
	HashTable *newHashTable = new HashTable(newNumBuckets, _parent);
	if (newHashTable == NULL)
		COSMOS_THROW(OutOfMemory, 
					 "Failed to increase the size of the XTOS string pool.",
					 "Could not allocate memory for a HashTable object.");

	for (signed int bucketNum = 0; bucketNum < oldNumBuckets; ++bucketNum) {
		// Rehash all the entries in this bucket into the new table. Note that entries in
		// old bucket <n> can only go into new bucket <n> or <n + oldNumBuckets> because
		// the hash number is masked according to the number of buckets.
		int alt_bucket = bucketNum + oldNumBuckets;
		BucketVector *vector = NULL;
		int vector_index = BUCKET_VECTOR_SIZE;
		BucketVector *alt_vector = NULL;
		int alt_vector_index = BUCKET_VECTOR_SIZE;
		BucketVector *nextBucketVector = NULL;
		for (BucketVector *bucketVector = _buckets[bucketNum];
			 bucketVector != NULL; bucketVector = nextBucketVector) {
			for (int i = 0; i < BUCKET_VECTOR_SIZE; ++i) {
				const char *pooledString = bucketVector->_string[i];
				if (pooledString == NULL)
					break;

				signed int newBucket = hashlittle(pooledString, strlen(pooledString), 0) & (newNumBuckets - 1);
				if (newBucket == bucketNum) {
					if (vector_index >= BUCKET_VECTOR_SIZE) {
						BucketVector *oldFirstBucketVector = vector;
						vector = _parent.GetNewBucketVector();
						vector->_nextVector = oldFirstBucketVector;
						vector_index = 0;
					}
					vector->_string[vector_index++] = pooledString;
				}
				else if (newBucket == alt_bucket) {
					if (alt_vector_index >= BUCKET_VECTOR_SIZE) {
						BucketVector *oldFirstBucketVector = alt_vector;
						alt_vector = _parent.GetNewBucketVector();
						alt_vector->_nextVector = oldFirstBucketVector;
						alt_vector_index = 0;
					}
					alt_vector->_string[alt_vector_index++] = pooledString;
				}
				else
					COSMOS_THROW(AssertionFailure, 
								 "Failed to increase the size of the XTOS string pool.", 
								 "The new hash value of a string is not one of the expected values.");
			}
			nextBucketVector = bucketVector->_nextVector;
		}
		newHashTable->_buckets[bucketNum] = vector;
		newHashTable->_buckets[alt_bucket] = alt_vector;
	}
	return newHashTable;
}

//-----------------------------------------------------------------------------
/*!
* AutoRefCounter - constructor
*/
//-----------------------------------------------------------------------------
StringPoolMem::AutoRefCounter::AutoRefCounter(StringPoolMem & parent) :
	_parent(parent)
{
	_parent._refCount.inc();
}

//-----------------------------------------------------------------------------
/*!
* AutoRefCounter - destructor
*/
//-----------------------------------------------------------------------------
StringPoolMem::AutoRefCounter::~AutoRefCounter()
{
	if ( _parent._refCount.dec() && (_parent._oldHashTableListHead != NULL) ) {
		// It's ok to delete any old hash tables now because nothing is using them
		// any more. Make sure we've got the write lock though for simplicity. Note
		// that it's possible that a writer could put something on the old hash table
		// list between us decrementing the reference counter and getting the lock
		// but it doesn't matter; the list will just be cleared the next time the
		// reference count gets to zero.
		_parent.GarbageCollector();
	}
}

//-----------------------------------------------------------------------------
