//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmFreeManager.hxx
// Created: Apr 27, 2004
// Description:
//   This file contains the declarations for all the classes needed to manage the
//   shared memory freelists. All shared memory allocations and all shared memory
//   frees are handled by the ShmFreeManager, a subclass of the abstract base class,
//   BaseFreeManager. 
//
//   The ShmFreeManager consists of a series of free lists, subclasses of
//   ShmFreeList, where each list contains free blocks in a specific size range.
//
//   A ShmFreeList is an array of ShmFreeNodeLists, each ShmFreeNodeList is a linked
//   list of ShmFreeNodes. So a ShmFreeList is an array of linked lists of
//   ShmFreeNodes. Each element in the array is linked list of free blocks of a
//   specific size. A ShmFreeList also contains a FreeListSizeData section that
//   contains all the information it needs to know to manage its array of free
//   blocks, such as its array size, the alignment size of the blocks it contains,
//   the minimum block size in its list, etc.
//
//   The ShmFreeManager is a per-process singleton that resides in virtual
//   memory. But the actual lists of free blocks must be shared across all EnVision
//   processes, so the array storage and FreeListSizeData sections of each of
//   its ShmFreeLists are per-EnVision session singletons that reside in a shared
//   memory segment. That segment is managed by the ShmData class.
//

#ifndef SHMFREEMANAGER_HXX
#define SHMFREEMANAGER_HXX

#include "ShmHeader.hxx"

#include <math.h>



class ShmFreeNode {
private:
  ShmHeader shmHeader;
  ShmFreeNodePtr next;
  ShmFreeNodePtr previous;

  void InitPrevNextPointers();
  
public:
  // Use this to initialize the free node at the start of a newly allocated shared
  // memory segment. There are no previous/next blocks in this case, so we only need
  // to know the key and blocks size for initializing our ShmHeader.
  void Initialize(ShmSegmentKey key, int blockSize);

  // Use this to initialize the free node at the start of a previously allocated block.
  // The ShmHeader is already in place in the existing block, but its allocated bit
  // will be set to false. The previous and next free nodes will be set to NULL.
  void Initialize();

  const ShmFreeNodePtr& Next() const { return next; }
  const ShmFreeNodePtr& Previous() const { return previous; }

  // Insert the given node before this one
  // (we have no need to insert after so not adding that API)
  void InsertBefore(ShmFreeNode *node);

  // remove this node and update its neighbor's links
  void Remove();

  // Split free block into two pieces, return a pointer to the bottom block
  // caller already has "this" which is the top block
  ShmFreeNode* Split(unsigned32 topSize);

  // node must be the block after this one otherwise does nothing 
  void Merge(ShmFreeNode *node) { shmHeader.Merge(node->shmHeader); }

  void SetAllocated() { shmHeader.SetAllocated(); }
  unsigned32 GetFullSize() const { return shmHeader.GetFullSize(); }
  ShmSegmentKey GetKey() const { return shmHeader.GetKey();}
  
  ShmHeader* PreviousIfFree() { return shmHeader.PreviousIfFree(); }
  ShmHeader* NextIfFree() { return shmHeader.NextIfFree(); }

  // API for ART test
  void TestHeaderInList( ShmHeader*, int, int );
  void TestPreviousSize( int, int );
  bool IsHeaderInList( ShmHeader* );

  // These are declared but not implemented - ShmFreeNodes are never constructed via
  // a new or as a variable declaration, they merely subsume other existing memory.
  // Note: they had to be made public to keep gcc happy.
  ShmFreeNode();
  ~ShmFreeNode();

};



class ShmFreeNodeList {
private:
  // this is a friend because it is the only one allowed to call our new and constructor
  friend class ShmData;
  
  ShmFreeNodePtr head;
  ShmFreeNodePtr tail;
  
  ShmFreeNodeList() : head(), tail()
  { /*printf("I'm constructing a ShmFreeNodeList\n");*/ }

  void SetHead(ShmFreeNode *node);
  
  void *operator new[](size_t, void *addr)   { return addr; }

  // these are declared but not implemented to ensure they cannot be called
  void *operator new(size_t);
  void *operator new[](size_t);
  void operator delete(void*);
  void operator delete[](void*);

public:

  // for now insert at the head of the list
  void Insert(ShmFreeNode *node);

  // if node is not NULL, searches the list for that node and removes it
  // otherwise, removes the head of the list
  ShmFreeNode* Remove(const ShmFreeNode *node = NULL);

  // searches the list for the given node, returns it if found, otherwise returns null
  // sets the bool reference to indicate if this node is the head of the list
  ShmFreeNode* Find(const ShmFreeNode *node, bool &isHead);

  // this is an empty list if the head pointer is null
  bool IsEmpty() const { return head.IsNull(); }

  const ShmFreeNodePtr& Head() const { return head; }

  // this utility function is used only via a call to EV_SharedMemory::NumBlocksAvailable
  unsigned32 NumBlocksAvailable(unsigned32 blockSize, unsigned32 numHave,
                                unsigned32 maxNeeded) const;

};



class FreeListSizeData {
private:
  // this is a friend because it is the only one allowed to call our new and constructor
  friend class ShmData;

  // this is the only consumer of the FreeListSizeData
  friend class ShmFreeList;

  const unsigned32 listSize;
  const unsigned32 alignedBlockSize;
  const unsigned32 alignedSizeMinusOne;
  const unsigned32 alignedSizeLog2;   // aligned size as a power of two
  const unsigned32 smallestBlockSize; // size of free blocks in list in freeLists[0]
  unsigned32 largestFreeBlock;
  unsigned32 numEntries;

  FreeListSizeData(unsigned32 size, unsigned32 alignedSize,
                   unsigned32 smallestSize)
    : listSize(size), alignedBlockSize(alignedSize), 
      alignedSizeMinusOne(alignedSize - 1),
      alignedSizeLog2(ComputeLog2(alignedSize)),
      smallestBlockSize(smallestSize),
      largestFreeBlock(0), numEntries(0)
  {   }

  void *operator new(size_t, void *addr)   { return addr; }

  // these are declared but not implemented to ensure they cannot be called
  void *operator new(size_t);
  void operator delete(void*);

  unsigned32 ComputeLog2(unsigned32);

};



class ShmFreeManager;

class ShmFreeList {
protected:

  enum Sizes {
    ALIGN_SIZE = 8,
    SMALL_FREE_LIST_SIZE = 128,
    LARGE_FREE_LIST_SIZE = 128,
    MASTER_FREE_LIST_SIZE = 2
  };
  enum Boundaries {
    SMALL_ROUNDUP = ALIGN_SIZE, 
    SMALL_BOUNDARY = SMALL_ROUNDUP * SMALL_FREE_LIST_SIZE, 
    LARGE_ROUNDUP  = 256, 
    LARGE_BOUNDARY = SMALL_BOUNDARY + LARGE_ROUNDUP * LARGE_FREE_LIST_SIZE
  };

  ShmFreeNodeList *freeLists;
  FreeListSizeData *sizeData;
  ShmFreeManager *shmFreeManager;
  
  ShmFreeList(ShmFreeNodeList *lists, FreeListSizeData *sizes, ShmFreeManager *mgr);

  // Accessors for the data stored in FreeListSizeData
  unsigned32 ListSize() const { return sizeData->listSize; }
  unsigned32 AlignedSizeMinusOne() const { return sizeData->alignedSizeMinusOne; }
  unsigned32 AlignedSizeLog2() const { return sizeData->alignedSizeLog2; }
  unsigned32 SmallestBlockSize() const { return sizeData->smallestBlockSize; }
  unsigned32 LargestFreeBlock() const { return sizeData->largestFreeBlock; }
  void IncNumEntries() { sizeData->numEntries++; }
  void DecNumEntries() { sizeData->numEntries--; }

  // the master list needs to implement these differently
  virtual int Index(unsigned32 blockSize) const;
  virtual void ResetLargestFreeBlock();
  
  unsigned32 MinSizeAtIndex(int index) const
  { return (index < 0 ? 0 : index * AlignedBlockSize() + SmallestBlockSize()); }

  int LargestFreeBlockIndex() const { return Index(LargestFreeBlock()); }

  void LargestFreeBlock(unsigned32 size)
  {
    // I have two choices - if I store the actual block size, then I must traverse
    // the list at its index looking for it when I want a block to split - otherwise
    // I could end up with a block as much as AlignedBlockSize() less than the largest.
    // Plus, when removing the largest block, you would then have to traverse the
    // blocks at that index to find the next largest.
    //
    // The alternative is to store the smallest block size at the index where the
    // largest block lives. You're guaranteed to get a block of at least that size and
    // as long as there are blocks left at that index, you don't have to do any
    // traversing. This a little more efficient and it has less bookkeeping, so its
    // the one I've chosen. 
    sizeData->largestFreeBlock = MinSizeAtIndex(Index(size));
  }
  

  // Note that this is not correct for the master list, but since it is not called for
  // the master list I am not making it virtual. Do that later if the master list
  // needs it at some point.
  ShmFreeNode* GetLargestFreeBlock();

public:
  enum BlockSize { SMALL = 0, LARGE = 1, MASTER = 2, NUM_BLOCK_SIZES = 3 };
  static BlockSize WhichList(unsigned32 size)
  {
    if (size < SMALL_BOUNDARY) return SMALL;
    if (size < LARGE_BOUNDARY) return LARGE;
    return MASTER;
  }
  
  static unsigned32 SmallFreeListSize() { return SMALL_FREE_LIST_SIZE; }
  static unsigned32 LargeFreeListSize() { return LARGE_FREE_LIST_SIZE; }
  static unsigned32 MasterFreeListSize() { return MASTER_FREE_LIST_SIZE; }

  static unsigned32 SmallFreeListAlignment() { return SMALL_ROUNDUP; }
  static unsigned32 LargeFreeListAlignment() { return LARGE_ROUNDUP; }
  static unsigned32 MasterFreeListAlignment() { return LARGE_ROUNDUP; }

  static unsigned32 SmallFreeListBoundary() { return SMALL_BOUNDARY; }
  static unsigned32 LargeFreeListBoundary() { return LARGE_BOUNDARY; }

  // round up the given size as needed for this list's alignment requirements
  unsigned32 Roundup(unsigned32 size) const;
  
  // insert the given node into this free list
  void Insert(ShmFreeNode *node);

  // removes a node of the requested size and returns it
  // if an exact match is not on this list, uses the largest block on this list if it 
  // is big enough in which case it may decide to split off any excess
  virtual ShmFreeNode* Remove(unsigned32 size);

  // removes the given node and returns it
  // if the given node is not on this free list, returns null
  ShmFreeNode* Remove(ShmFreeNode*);

  // searches the list for the given node, returns it if found, otherwise returns null
  virtual ShmFreeNode* Find(const ShmFreeNode *node);

  // if remove is true, first removes node from this list, otherwise assumes it has
  // already been removed, then splits off the indicated size and puts the bottom
  // back into the appropriate list 
  // returns true if there are no inconsistencies
  virtual bool Split(ShmFreeNode *node, unsigned32 size, bool removeNode = false);

  // removes the bottom node from the free list and merges it with the top, 
  // reinserts the result into the appropriate free list 
  // if bottom is not in this list, does nothing
  virtual void Merge(ShmFreeNode *top, ShmFreeNode *bottom);

  unsigned32 AlignedBlockSize() const { return sizeData->alignedBlockSize; }
  unsigned32 NumEntries() const { return sizeData->numEntries; }
  unsigned32 TotalFreeBytes(EV_RefString *out = NULL) const;

  // this utility function is used only via a call to EV_SharedMemory::NumBlocksAvailable
  unsigned32 NumBlocksAvailable(unsigned32 blockSize, unsigned32 numHave,
                                unsigned32 maxNeeded) const;
 
  // debug help - print block sizes and addresses
  void PrintBlocks(EV_RefString *out = NULL) const;
  
  // API for ART test
  void TestHeaderInList( ShmHeader*, int, int );
  void TestNumberOfEntries( int, int );
  void TestPreviousSize( ShmHeader*, int, int );
};



class ShmSmallFreeList : public ShmFreeList {
public:
  ShmSmallFreeList(ShmFreeManager *mgr);
};



class ShmLargeFreeList : public ShmFreeList {
public:
  ShmLargeFreeList(ShmFreeManager *mgr);
};



class ShmMasterFreeList : public ShmFreeList {
private:
  virtual int Index(unsigned32 blockSize) const;
  
  virtual void ResetLargestFreeBlock();
  
  int MasterSegmentIndex() const
  { 
    // The master segment is the only block in the last entry of this list
    return 1; 
  }

  ShmFreeNode* GetMasterSegment() const
  {
    return freeLists[MasterSegmentIndex()].Head().dref();
  }

  ShmFreeNode* GetBlockFromMasterSegment(unsigned32 size);

  bool SplitMasterSegment(ShmFreeNode *masterSegment, unsigned32 size);
  
public:
  ShmMasterFreeList(ShmFreeManager *mgr);

  virtual ShmFreeNode* Remove(unsigned32 size);

  // I have to implement this due to hiding
  ShmFreeNode* Remove(ShmFreeNode *node) { return ShmFreeList::Remove(node); }

  virtual ShmFreeNode* Find(const ShmFreeNode *node);

  virtual bool Split(ShmFreeNode *node, unsigned32 size, bool removeNode = false);
  virtual void Merge(ShmFreeNode *top, ShmFreeNode *bottom);

  unsigned32 MasterSegmentBytes() const;

};



class BaseFreeManager {
protected:
  static BaseFreeManager *instance;

  BaseFreeManager() { }
  virtual ~BaseFreeManager() { }

  // These are for subclasses to call so only BaseFreeManager needs to 
  // be a friend of shmptr
  void SetShmptr(shmptr &ptr, unsigned32 key, unsigned32 off) { ptr.Set(key, off); }
  ShmHeader* GetShmHeader(shmptr &ptr) { return ptr.Header(); }
  
  static void MakeInstance();

public:

  static BaseFreeManager* Instance()
  {
    if (instance == NULL)
      MakeInstance();

    return instance;
  }

  static void DeleteInstance() { delete instance; instance = NULL; }
  
  unsigned32 LargestSizeAllocable() const;

  virtual void* AllocateBlock(shmptr&, int requestedSize,
                              const ev_ShmDebugInfo &debugInfo) = 0;
  virtual void ReleaseBlock(ShmHeader*, bool calledForSplit = false) = 0;

  virtual void* ReallocateBlock(shmptr&, int newSize,
                                const ev_ShmDebugInfo &debugInfo);

  virtual bool ReallocateInPlace(ShmHeader*, int) { return false; }
  
  // the debug manager's implementation of this subtracts out the size of the footer
  virtual unsigned32 BlockSize(const ShmHeader *hdr) const
  { return hdr->GetInternalBlockSize(); }

  // API for printing/accessing stats 
  virtual unsigned32 TotalFreeBytes(EV_RefString *out = NULL) const
  { return 0; }

  virtual void PrintStats(EV_RefString *out = NULL) const { }
  virtual void PrintFreeBlocks(EV_RefString *out = NULL) const { }

  // This utility function is called by EV_SharedMemory::NumBlocksAvailable
  // The shared memory free manager implements this - if we are not running in shared
  // memory then am just returning 0 for now - I don't think the caller of the
  // utility (which is related to waveform capture), will ever be executed in virtual
  // memory - if it is then this will have to be implemented somehow by the virtual
  // free manager as well.
  virtual unsigned32 NumBlocksAvailable(unsigned32, int) const { return 0; }

  // API for ART
  virtual void TestShmFreeManager( int, int )
  { /* default does nothing cause don't want to implement for virtual memory */ }
  virtual void TestSplitting( int, int )
  { /* default does nothing cause don't want to implement for virtual memory */ }
};




class ShmFreeManager : public BaseFreeManager {
private:
  ShmSmallFreeList smallFreeList;
  ShmLargeFreeList largeFreeList;
  ShmMasterFreeList masterList;

  // one extra cause this is a null terminated list
  ShmFreeList *freeListPtr[ShmFreeList::NUM_BLOCK_SIZES + 1];

  ShmFreeList* WhichList(unsigned32 size) const
  {
    int index = (int)ShmFreeList::WhichList(size);
    return freeListPtr[index];
  }

  unsigned32 ComputeRequiredSize(int requestedSize) const;

  // This is called to check the block size after header, footer, allignment, etc are 
  // accounted for.
  bool IsValidBlockSize(unsigned totalRequiredSize) const;
  void IssueErrorBlockTooLarge(int requestedSize, unsigned32 requiredBlockSize) const;
  
protected:
  virtual unsigned32 GetFooterSize() const { return 0; };

public:
  ShmFreeManager();
  virtual ~ShmFreeManager() { }

  // convenience functions that figure out which list to remove/insert from
  ShmFreeNode *RemoveFreeNode(ShmFreeNode *node)
  {
    ShmFreeList *freeList = WhichList(node->GetFullSize());
    return freeList->Remove(node);
  }
  
  ShmFreeNode *FindFreeNode(ShmFreeNode *node)
  {
    ShmFreeList *freeList = WhichList(node->GetFullSize());
    return freeList->Find(node);
  }


  void InsertFreeNode(ShmFreeNode *node)
  {
    ShmFreeList *freeList = WhichList(node->GetFullSize());
    freeList->Insert(node);
  }

  virtual void* AllocateBlock(shmptr&, int requestedSize,
                              const ev_ShmDebugInfo &debugInfo);
  virtual void ReleaseBlock(ShmHeader*, bool calledForSplit = false);

  virtual bool ReallocateInPlace(ShmHeader*, int);


  unsigned32 NumFreeBlocks(int whichList) const
  {
    return (whichList >= 0 &&  whichList < ShmFreeList::NUM_BLOCK_SIZES) ?
      freeListPtr[whichList]->NumEntries() : 0;
  }

  
  virtual unsigned32 TotalFreeBytes(EV_RefString *out = NULL) const;
  unsigned32 TotalFreeBlocks(EV_RefString *out = NULL) const;

  virtual void PrintStats(EV_RefString *out = NULL) const;
  virtual void PrintFreeBlocks(EV_RefString *out = NULL) const;

  // This utility function is called by EV_SharedMemory::NumBlocksAvailable
  virtual unsigned32 NumBlocksAvailable(unsigned32, int) const;

  // API for ART test
  void TestSpecificList( ShmHeader*, int, int );

  virtual void TestShmFreeManager( int, int );
  virtual void TestSplitting( int, int );


  // so use this as the minimum size for splitting 
  static unsigned32 MinimumBlockSize() 
  { return sizeof(ShmFreeNode); }

};

#endif


