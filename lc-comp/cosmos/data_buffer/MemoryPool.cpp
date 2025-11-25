/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include "MemoryPool.h" // Assure can build standalone.
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include <iomanip>

//#define MEMPOOL_DIRECT // direct usage of glibc new/delete
#define MEMPOOL_FREELIST

// <0: header
//  0: header + memusage
//  1: header + memusage + all internals
//#define DEBUG_MEMORYPOOL 1
#ifdef DEBUG_MEMORYPOOL
#include "testerbus/hwaccess/HWContext.h"
#endif

using namespace LTXC;
using NamedBuffer::MemoryPool;

namespace {
  class PoolRoot {
  public:
    static PoolRoot &get() {
      static PoolRoot *self(new PoolRoot); // Compiler assures thread safe one-time allocation
      return *self;
    }

    Cosmos::Mutex _mu;

  private:
    PoolRoot() {}
    ~PoolRoot() {}
  };

  template<int Thousand, char const *Prefixes, char const *Unit>
  class MetricPrefix {
  public:
    friend std::ostream &operator<<(std::ostream &stm, MetricPrefix const &self) {
      double const thousand(Thousand);
      std::size_t sdx(0);
      double dval(self._val);
      while (dval >= thousand && sdx < sizeof(Prefixes)) {
        ++sdx;
        dval /= thousand;
      }
      stm << dval;
      if (sdx)
        stm << Prefixes[sdx];
      stm << Unit;
      return stm;
    }
    MetricPrefix(long val) :
      _val(val) {}
    ~MetricPrefix() {}

  private:
    long const _val;
  };
  char BytePrefixes[] = " KMGTPEZY", ByteUnit[] = "B";
  char  IntPrefixes[] = " kMGTPEZY",  IntUnit[] = "";
  typedef MetricPrefix<1024, BytePrefixes, ByteUnit> Byte;
  typedef MetricPrefix<1000, IntPrefixes, IntUnit> Int;
}

//------------------------------------------------------------------------------------------
namespace {
  // direct usage of glibc new/delete, no extra pooling other than the one in glibc
  class MemoryPoolNull : public MemoryPool {
  public:
    MemoryPoolNull() : MemoryPool()
#ifdef DEBUG_MEMORYPOOL
      , alloc(0), allocMax(0)
#endif
    {
    }
    virtual ~MemoryPoolNull() {}

    unsigned resizeIfNeeded(void *&, unsigned reqBytes, unsigned curBytes);
    void releaseData(void*, unsigned);

    std::ostream &display(std::ostream &stm, int) const {
#ifdef DEBUG_MEMORYPOOL
      PoolRoot &root(PoolRoot::get());
      Cosmos::Mutex::Lock lockit(root._mu);
      return stm << "allocated," << Byte(alloc) << ", allocatedMax," << Byte(allocMax);
#else
      return stm << " ";
#endif
    }

#ifdef DEBUG_MEMORYPOOL
  private:
    unsigned long long alloc;
    unsigned long long allocMax;
#endif

    MemoryPoolNull(MemoryPoolNull const &) = delete; // no copies
    MemoryPoolNull(MemoryPoolNull &&) = delete; // no move
    MemoryPoolNull &operator=(MemoryPoolNull const &) = delete; // no assignment
  };
}

unsigned MemoryPoolNull::resizeIfNeeded(void *&dptr, unsigned reqBytes, unsigned curBytes)
{
#ifdef DEBUG_MEMORYPOOL
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  hwc.getCOut()<<'\n'<<std::hex<<pthread_self()<<std::dec<<" > MemoryPoolNull::resizeIfNeeded, dptr,"<<dptr<<", reqBytes,"<<Byte(reqBytes)<<','<<Int(reqBytes>>3)<<", curBytes,"<<curBytes<<",    "<<*this<<std::endl;
#endif
  if (dptr != 0) {
    if (reqBytes > (curBytes>>1) && reqBytes <= curBytes)
      return curBytes; // dont resize if within 1/2 of actual size.
#ifdef DEBUG_MEMORYPOOL
    hwc.getCOut()<<std::hex<<pthread_self()<<std::dec<<"   releaseData";
#endif
    releaseData(dptr, curBytes);
  }
  unsigned const asize((reqBytes+7)/sizeof(void*)); // Turn into array of pointers to assure 64bit alignment
  unsigned const asizeByte(asize<<3);
  PoolRoot &root(PoolRoot::get());
  Cosmos::Mutex::Lock lockit(root._mu);
  dptr = (!asize) ? 0 : new void*[asize];
#ifdef DEBUG_MEMORYPOOL
  if (dptr) {
    alloc += asizeByte;
    if (alloc > allocMax)
      allocMax = alloc;
  }
  hwc.getCOut()<<std::hex<<pthread_self()<<std::dec<<" < MemoryPoolNull::resizeIfNeeded, dptr,"<<dptr<<", actualBytes,"<<Byte(asizeByte)<<','<<Int(asize)<<",    "<<*this<<std::endl;
#endif
  return asizeByte;
}

void MemoryPoolNull::releaseData(void *blk, unsigned sizeByte)
{
  if (!blk) {
#ifdef DEBUG_MEMORYPOOL
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    hwc.getCOut()<<'\n'<<std::hex<<pthread_self()<<std::dec<<" ><MemoryPoolNull::releaseData, blk,"<<blk<<", sizeByte,"<<Byte(sizeByte)<<','<<Int(sizeByte>>3)<<std::endl;
#endif
    return;
  }

#ifdef DEBUG_MEMORYPOOL
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  hwc.getCOut()<<'\n'<<std::hex<<pthread_self()<<std::dec<<" > MemoryPoolNull::releaseData, blk,"<<blk<<", sizeByte,"<<Byte(sizeByte)<<','<<Int(sizeByte>>3)<<",    "<<*this<<std::endl;
#endif
  PoolRoot &root(PoolRoot::get());
  Cosmos::Mutex::Lock lockit(root._mu);
  void **ptr((void**)blk); // Convert to array of pointers type for proper deletion.
  delete[] ptr;
#ifdef DEBUG_MEMORYPOOL
  alloc -= sizeByte;
  hwc.getCOut()<<std::hex<<pthread_self()<<std::dec<<" < MemoryPoolNull::releaseData"<<",    "<<*this<<std::endl;
#endif
}

//------------------------------------------------------------------------------------------
namespace {
  /*!
   * Datalink free list memory is managed in two stages.
   * For initial allocation, memory is managed by MemPool. This allocates memory
   * in MEM_ALLOC_SIZE chunks and breaks this up to pieces it hands out to the Datalink.
   *
   * When a Datalink releases its memory, this is managed by the RecyclePool.
   * The recyle pool manages memory in fixed-sized chunks based on the original size request.
   *
   * Together this provides a very efficent mechanism for the runtime usage of Datalinks.
   * This is because a testProgram will cycle through Datalinks in the production execution
   * of the program over and over. Re-using the same Datalink sizes over and over.
   */
  const long _256MWORDS(256L * 1000L * 1000L); // 256M word_t
//  const long _128MWORDS(128L * 1000L * 1000L); // 128M word_t
  const long  _64MWORDS( 64L * 1000L * 1000L); // 64M word_t
  long  MEM_ALLOC_SIZE; // (_256MWORDS);  
  std::size_t allocSizeWidth;
  
  class MemoryPoolFreeList : public MemoryPool {
  public:
    MemoryPoolFreeList() : MemoryPool() 
    {
      MEM_ALLOC_SIZE = _256MWORDS;
      if (getenv("DO_VALGRIND"))
        MEM_ALLOC_SIZE = _64MWORDS; 
      allocSizeWidth = std::to_string(MEM_ALLOC_SIZE).size();
    }
    virtual ~MemoryPoolFreeList() {}

    unsigned resizeIfNeeded(void *&, unsigned reqBytes, unsigned curBytes);
    void releaseData(void*, unsigned);

    std::ostream &display(std::ostream &stm, int) const;

    MemoryPoolFreeList(MemoryPoolFreeList const &) = delete; // no copies
    MemoryPoolFreeList(MemoryPoolFreeList &&) = delete; // no move
    MemoryPoolFreeList &operator=(MemoryPoolFreeList const &) = delete; // no assignment

  };

  using word_t = uintptr_t; //! machine word

  enum {
    //MAX_UNITS = 1023, //! max Buckets
    TableSize = 14, //! Bucket max tables
    GrowSize = 32, //! ChunkOfBuckets max tables
  };

  /*! Machine word alignment. We allocate always by the machine word boundary, 8 (64 bit) bytes alignment.
   * @param reqBytes the requested bytes to allocate
   * @return the aligned requested bytes
   */
  inline size_t align(size_t reqBytes) {
    return (reqBytes + sizeof(word_t) - 1) & ~(sizeof(word_t) - 1);
  }

  //------------------------------------------------------
  // MemPool

  //! Allocated block of memory. Contains the object header structure and the actual payload pointer.
  class MemBuffer {
  public:
    friend std::ostream &operator<<(std::ostream &stm, MemBuffer const &self);

    MemBuffer() : _next(0) {
    _freeSize = MEM_ALLOC_SIZE;
    _units = new word_t[MEM_ALLOC_SIZE];
    }
    ~MemBuffer() { delete _units; }
    MemBuffer *link(MemBuffer *ptr) { _next = ptr; return this; }
    MemBuffer *next()       const { return _next; }
    bool hasRoom(long size) const { return _freeSize >= size; }
    bool isFull()           const { return _freeSize <= 0L; }
    long freeSize()         const { return _freeSize; }
    word_t *alloc(long size) {
      word_t *ptr(&_units[MEM_ALLOC_SIZE - _freeSize]);
      _freeSize -= size;
      return ptr;
    }

  private:
    //! user data // 1st for simplier address dump
    word_t *_units; // [MEM_ALLOC_SIZE];  //! payload memory storage block
    //! object header
    signed long _freeSize; //! how much unused space remains in this block
    MemBuffer *_next; //! next MemBuffer block in linked list

    // Disallow copies of any kind.
    MemBuffer(MemBuffer const &) = delete;
    MemBuffer(MemBuffer &&) = delete;
    MemBuffer &operator=(MemBuffer const &) = delete;
  };

  MemBuffer *_availList = nullptr; //! list of buffers with some available space memory
  MemBuffer *_fullList  = nullptr; //! list of buffers that are completely used up

  /*!
   * MemPool manages new allocation of data memory maintaining original size.
   * Datalink memory is managed in two stages.
   * For initial allocation, memory is managed by the MemPool object. This allocates
   * memory in MEM_ALLOC_SIZE chunks and breaks this up to pieces it hands out to the Datalink.
   */
  class MemPool {
  public:
    static word_t *getBlock(long size) {
      if (size <= 0)
        return 0;
      // first find a buffer with enough unused space in it
      MemBuffer *best(0), *prevBest(0);
      // using first fit search, O(n) search
      //for (best = _availList; best != nullptr; prevBest = best, best = prevBest->next())
      //  if (best->hasRoom(size)) break;
      // using best fit search
      for (MemBuffer *buff(_availList), *prev(0); buff != nullptr; prev = buff, buff = prev->next())
        if (buff->hasRoom(size))
          if (!best || buff->freeSize() < best->freeSize()) {
            best = buff; prevBest = prev;
            if (size == best->freeSize())
              break;
          }

      if (!best) {
        // allocate more memory. This is done in big chunks for best performance
        try { best = new MemBuffer; }
        catch (std::bad_alloc const &exc) {
#ifdef DEBUG_MEMORYPOOL
          Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
          std::ostringstream stm;
          stm<<std::hex<<pthread_self()<<std::dec<<"    MemPool::getBlock, size,"<<size<<", bad_alloc,"<<exc.what()<<", sizeof(MemBuffer),"<<Byte(sizeof(MemBuffer))<<','<<Int(sizeof(MemBuffer)>>3)<<'\n'<<MemoryPool::get();
          hwc.getCOut()<<stm.str()<<std::endl;
#endif
          COSMOS_USER_THROW(Cosmos::OutOfMemory, "Failed to get memory for DataLink storage", "Could not allocate memory for a MemBuffer object");
        }
        prevBest = 0;
        _availList = best->link(_availList);
      }
      word_t *newBlock(best->alloc(size));

      // if buffer is full, transfer it from the available list to the full list
      if (best->isFull()) {
        if (best == _availList)
          _availList = best->next();
        else {
          if (!prevBest || prevBest->next() != best)
            COSMOS_USER_THROW(Cosmos::RuntimeError, "Mismatch in MemoryPool handling", "Unexpected error condition detected in DataLink memory management");
          prevBest->link(best->next());
        }
        _fullList = best->link(_fullList);
      }
      return newBlock;
    }

    static void display(std::ostream &stm);

  private: // Disallow any creation, Mem pool is simply for organization
    MemPool() = delete;
    ~MemPool() = delete;
  };


  //------------------------------------------------------
  // RecyclePool

  //! A Bucket contains a table of recycled memory blocks, buckets can be linked in a list
  class Bucket {
  public:
    friend std::ostream &operator<<(std::ostream &stm, Bucket const &self);

    Bucket() : _numUsed(0), _next(0) {}
    ~Bucket() {}
    word_t *getBlock() {
      word_t *blk(_table[--_numUsed]);
      _table[_numUsed] = nullptr;
      return blk;
    }
    void addBlock(word_t *blk) { _table[_numUsed++] = blk; }
    bool empty()   const { return _numUsed <= 0; }
    bool isFull()  const { return _numUsed >= TableSize; }
    Bucket *next() const { return _next; }
    int numUsed()  const { return _numUsed; }
    Bucket *link(Bucket *ptr) { _next = ptr; return this; }
    Bucket *unLink() { Bucket *ptr(_next); _next = 0; _numUsed=0; return ptr; }

  private:
    //! object header
    signed int _numUsed; //! number of available blocks in _table[]
    Bucket *_next; //! for linking buckets into a list
    //! user data
    word_t *_table[TableSize]; //! array of block pointers

    // Disallow copies of any kind.
    Bucket(Bucket const &) = delete;
    Bucket(Bucket &&) = delete;
    Bucket &operator=(Bucket const &) = delete;
  };

  //! ChunkOfBuckets used for efficient bucket allocation
  class ChunkOfBuckets {
  public:
    friend std::ostream &operator<<(std::ostream &stm, ChunkOfBuckets const &self);

    inline ChunkOfBuckets();
    ~ChunkOfBuckets() {}
    Bucket *first() { return &_table[0]; }

  private:
    ChunkOfBuckets *_next; //! for linking Chunks into a list

    Bucket _table[GrowSize]; //! array of Buckets allocated in 1 shot

    // Disallow copies of any kind.
    ChunkOfBuckets(ChunkOfBuckets const &) = delete;
    ChunkOfBuckets(ChunkOfBuckets &&) = delete;
    ChunkOfBuckets &operator=(ChunkOfBuckets const &) = delete;
  };

  //! Bucket table contains free buckets for each Datalink size recycled.
  // Defined here so can be (MUST BE) initialized from bss dll image space at dll load time.
  // dynamic size segregated-list search
  typedef std::map<long, Bucket *> BucketMap; // [size]=Bucket *
  BucketMap _buckets;
  Bucket *_freeBuckets = nullptr; //! current free list of buckets.

  ChunkOfBuckets *_chunkBuckets = nullptr; //! allocate list to maintain allocation list. Will never be free'd

  /*! RecyclePool recycled memory blocks, maintaining original size.
   *  When a Datalink releases its memory, this is managed by the RecyclePool.
   *  The recyle pool manages memory in fixed-sized chunks based on the original size request.
   */
  class RecyclePool {
  public:
    static word_t *getBlock(long size) {
      auto btr(_buckets.find(size));
      if (btr == _buckets.end()) return 0; // No bucket == no memory.
      // Have a bucket for this size memoryBlock.
      // It is guaranteed to have at least 1 block in it. Pop the top block out of the table.
      Bucket *bucket(btr->second);
      word_t *block(bucket->getBlock());
      if (bucket->empty()) {
        // this Bucket is now empty - unlink and return to the free list
        if (bucket->next())
          _buckets.at(size) = bucket->next();
        else
          _buckets.erase(size);
        _freeBuckets = bucket->link(_freeBuckets);
      }
      return block;
    }
    
    static void recycleBlock(word_t *blk, long size) {
      // Push an entry on to the top of the first bucket of free blocks for this size
      auto btr(_buckets.find(size));
      if (btr == _buckets.end() || btr->second->isFull()) {
        Bucket *bucket(getBucket()); // Need to allocate a new bucket vector and link it in
        _buckets[size] = bucket->link(_buckets[size]);
      }
      _buckets.at(size)->addBlock(blk);
#if defined(DEBUG_MEMORYPOOL) && (DEBUG_MEMORYPOOL == 1)
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      std::ostringstream stm;
      stm<<std::hex<<pthread_self()<<std::dec<<" >< RecyclePool::recycleBlock, blk,"<<blk<<", size,"<<size<<", _buckets["<<size<<"],"<<*(_buckets.at(size));
      hwc.getCOut()<<stm.str()<<std::endl;
#endif
    }

    static void display(std::ostream &stm);

  private:
    static Bucket *getBucket() {
      if (!_freeBuckets) {
        // Allocate more buckets. This is done in big chunks for best performance.
        ChunkOfBuckets *chunk = new ChunkOfBuckets;
        if (!chunk)
          COSMOS_USER_THROW(Cosmos::OutOfMemory, "Failed to get memory for Datalink storage.", "Could not allocate memory for a ChunkOfBuckets object.");
        _freeBuckets = chunk->first();
      }
      Bucket *bucket = _freeBuckets;
      _freeBuckets = bucket->unLink();
      return bucket;
    }

    // Disallow any creation, Recycle pool is simply for organization.
    RecyclePool() = delete;
    ~RecyclePool() = delete;
  };

}

ChunkOfBuckets::ChunkOfBuckets() : _next(_chunkBuckets)
{
  _chunkBuckets = this;
  Bucket *next(0); // Link table together First->[1]->[2]->..->Last.
  for (int idx(GrowSize); --idx >= 0; ) 
    next = _table[idx].link(next);
}

/*! Get a memory block from the pool.
 * @param dptr the pointer to the allocated memory block
 * @param reqBytes the requested bytes to allocate
 * @param curBytes the previously aligned allocated bytes
 * @return the new aligned allocated bytes
 */
unsigned MemoryPoolFreeList::resizeIfNeeded(void *&dptr, unsigned reqBytes, unsigned curBytes)
{
#ifdef DEBUG_MEMORYPOOL
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  { std::ostringstream stm;
    stm<<'\n'<<std::hex<<pthread_self()<<std::dec<<" > MemoryPoolFreeList::resizeIfNeeded, dptr,"<<dptr<<", reqBytes,"<<Byte(reqBytes)<<','<<Int(reqBytes>>3)<<", curBytes,"<<curBytes;
#if DEBUG_MEMORYPOOL == 1
    stm<<'\n'<<*this;
#endif
    hwc.getCOut()<<stm.str()<<std::endl;}
#endif
  if ((reqBytes>>3) > MEM_ALLOC_SIZE) // 64 bits = 8=2^3 bytes
    COSMOS_USER_THROW(Cosmos::RuntimeError, "Failed to free memory for DataLink storage", "Block size is out of range");

  if (dptr != 0) {
    //if (reqBytes > (curBytes>>1) && reqBytes <= curBytes)
    //  return curBytes; // dont resize if within 1/2 of actual size.
#ifdef DEBUG_MEMORYPOOL
    std::ostringstream stm;
    stm<<std::hex<<pthread_self()<<std::dec<<"    releaseData";
    hwc.getCOut()<<stm.str();
#endif
    releaseData(dptr, curBytes);
  }
  unsigned const asizeByte(align(reqBytes)); // Turn into array of pointers to assure 64bit alignment
  unsigned const asize(asizeByte >> 3); // unit: byte -> word_t, 64 bits = 8=2^3 bytes
  PoolRoot &root(PoolRoot::get());
  Cosmos::Mutex::Lock lockit(root._mu);
  dptr = RecyclePool::getBlock(asize); // First try to get a previously free'd block.
#ifdef DEBUG_MEMORYPOOL
  if (dptr) {
    std::ostringstream stm;
    stm<<std::hex<<pthread_self()<<std::dec<<"    RecyclePool::getBlock("<<asize<<"),"<<dptr;
    hwc.getCOut()<<stm.str()<<std::endl;
  }
#endif
  if (!dptr) {
    dptr = MemPool::getBlock(asize); // No luck, get a new one from the memPool
#ifdef DEBUG_MEMORYPOOL
  { std::ostringstream stm;
    stm<<std::hex<<pthread_self()<<std::dec<<"    MemPool::getBlock("<<asize<<"),"<<dptr;
    hwc.getCOut()<<stm.str()<<std::endl;}
#endif
  }
#ifdef DEBUG_MEMORYPOOL
  { std::ostringstream stm;
    stm<<std::hex<<pthread_self()<<std::dec<<" < MemoryPoolFreeList::resizeIfNeeded, dptr,"<<dptr<<", actualBytes,"<<Byte(asizeByte)<<','<<Int(asizeByte>>3);
#if DEBUG_MEMORYPOOL >= 0
    display(stm<<'\n', DEBUG_MEMORYPOOL);
#endif
    hwc.getCOut()<<stm.str()<<std::endl;}
#endif
  return asizeByte;
}

/*! Release a memory block back into the pool.
 * @param blk pointer to the block to be freed
 * @param size the size of the block in "units" word_t
 */
void MemoryPoolFreeList::releaseData(void *blk, unsigned sizeByte)
{
  if (!blk) {
#ifdef DEBUG_MEMORYPOOL
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    std::ostringstream stm;
    stm<<'\n'<<std::hex<<pthread_self()<<std::dec<<" ><MemoryPoolFreeList::releaseData, blk,"<<blk<<", sizeByte,"<<Byte(sizeByte)<<','<<Int(sizeByte>>3);
    hwc.getCOut()<<stm.str()<<std::endl;
#endif
    return;
  }

#ifdef DEBUG_MEMORYPOOL
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  { std::ostringstream stm;
    stm<<'\n'<<std::hex<<pthread_self()<<std::dec<<" > MemoryPoolFreeList::releaseData, blk,"<<blk<<", sizeByte,"<<Byte(sizeByte)<<','<<Int(sizeByte>>3);
#if DEBUG_MEMORYPOOL == 1
    stm<<'\n'<<*this;
#endif
    hwc.getCOut()<<stm.str()<<std::endl;}
#endif
  sizeByte = align(sizeByte); // Turn into array of pointers to assure 64bit alignment
  unsigned size(sizeByte >> 3); // unit: byte -> word_t, 64 bits = 8=2^3 bytes
  if (size > MEM_ALLOC_SIZE) // 64 bits = 8=2^3 bytes
    COSMOS_USER_THROW(Cosmos::RuntimeError, "Failed to free memory for DataLink storage", "Block size is out of range");

  PoolRoot &root(PoolRoot::get());
  Cosmos::Mutex::Lock lockit(root._mu);
  RecyclePool::recycleBlock(static_cast<word_t *>(blk), size); // Put block into the bucket pool for re-use
#ifdef DEBUG_MEMORYPOOL
  { std::ostringstream stm;
    stm<<std::hex<<pthread_self()<<std::dec<<" < MemoryPoolFreeList::releaseData";
#if DEBUG_MEMORYPOOL >= 0
    display(stm<<'\n', DEBUG_MEMORYPOOL);
#endif
    hwc.getCOut()<<stm.str()<<std::endl;}
#endif
}

namespace {
std::ostream &operator<<(std::ostream &stm, MemBuffer const &self)
{
  stm /*<< '@' << &self << ','*/ << &(self._units[0]) << ',' << self._freeSize;
  if (self._next)
    stm << "->";
  return stm;
}

std::ostream &operator<<(std::ostream &stm, Bucket const &self)
{
  stm << '@' << &self << ',' << std::setw(2) << self._numUsed;
  for (int idx(0); idx < self._numUsed; ++idx)
    stm << ",[" << idx << ']' << self._table[idx];
  if (self._next)
    stm << " -> " << *(self._next);
  return stm;
}

std::ostream &operator<<(std::ostream &stm, ChunkOfBuckets const &self)
{
  stm << '@' << &self<<'['<< GrowSize << ']';
  for (int idx(0); idx < GrowSize; ++idx)
    if (!self._table[idx].empty())
      stm << ',' << idx << ',' << &(self._table[idx]);
  if (self._next)
    stm << ", -> " << *(self._next);
  return stm;
}
}

void MemPool::display(std::ostream &stm)
{
  stm << "fullList, ";
  for (MemBuffer *buff = _fullList; buff != nullptr; buff = buff->next())
    stm << *buff;
  stm << "\navaiList, ";
  for (MemBuffer *buff = _availList; buff != nullptr; buff = buff->next())
    stm << *buff;
}

void RecyclePool::display(std::ostream &stm)
{
  stm << "freeBuckets, ";
  for (Bucket *bucket = _freeBuckets; bucket != nullptr; bucket = bucket->next())
    if (!bucket->empty())
      stm << *bucket;
  stm  << "\nbuckets["<< _buckets.size() << "],";
  for (auto const &bucket : _buckets)
    stm << "\n [" << std::setw(allocSizeWidth) << bucket.first << "]=" << *(bucket.second) << ',';
  stm << "\nchunkBuckets, ";
  if (_chunkBuckets) stm << *_chunkBuckets;
}

std::ostream &MemoryPoolFreeList::display(std::ostream &stm, int verboseLevel) const
{
  PoolRoot &root(PoolRoot::get());
  Cosmos::Mutex::Lock lockit(root._mu);

  if (verboseLevel) {
    MemPool::display(stm);
    stm << std::endl;
    RecyclePool::display(stm);
    stm << std::endl;
  }

  long alloc(0L), used(0L), avail(0L), potentialLost(0L), recycled(0L);
  for (MemBuffer *buff = _fullList; buff != nullptr; buff = buff->next()) {
    alloc += MEM_ALLOC_SIZE;
    used  += MEM_ALLOC_SIZE;
  }
  int cnt(-1);
  for (MemBuffer *buff = _availList; buff != nullptr; buff = buff->next()) {
    alloc += MEM_ALLOC_SIZE;
    used  += MEM_ALLOC_SIZE - buff->freeSize();
    avail += buff->freeSize();
    if (++cnt) potentialLost += buff->freeSize(); // because of first/best fit search model
  }
  for (auto const &bucketEntry : _buckets) {
    Bucket const *bucket(bucketEntry.second);
    int numUsed(bucket->numUsed());
    while ((bucket = bucket->next()))
      numUsed += bucket->numUsed();
    recycled += bucketEntry.first * numUsed;
  }
  used  -= recycled;
  avail += recycled;
  stm << "allocated," << Byte(alloc<<3) << ", used," << Byte(used<<3) << ", available," << Byte(avail<<3);
  if (potentialLost) stm << ", potentially lost," << Byte(potentialLost<<3);
  return stm;
}


//------------------------------------------------------------------------------------------
MemoryPool &MemoryPool::get()
{
#if   defined MEMPOOL_DIRECT
  static MemoryPool *self(new MemoryPoolNull);
#elif defined MEMPOOL_FREELIST
  static MemoryPool *self(new MemoryPoolFreeList);
#endif
  return *self;
}

namespace LTXC {
  namespace NamedBuffer { 
std::ostream &operator<<(std::ostream &stm, MemoryPool const &self)
{
  return self.display(stm, 1);
}
  }
}
