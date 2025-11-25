//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmFreeManager.cxx
// Created: Apr 29, 2004
// Description:
//   This file contains the source code for all the classes needed to manage the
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

#include "ShmFreeManager.hxx"
#include "ShmData.hxx"
#include "ShmSegmentManager.hxx"

#include "ShmDebug/ShmDebugFeatures.hxx"

#include <string.h>



////////////////////////////////////////////////////////////////////////////////
//
//    class ShmFreeNode
//
//

inline void ShmFreeNode::InitPrevNextPointers()
{
  // instead of calling SetNull I am doing a memset because if reference counting is
  // added to ShmHeader as a memory leak detector, then I cannot use the SetNull API
  // as it will assume that its initial data is valid and that is not the case when
  // creating a new free node from either a newly allocated segment or a previously
  // allocated block
  memset(reinterpret_cast<void*>(&next), 0, sizeof(ShmFreeNodePtr));
  memset(reinterpret_cast<void*>(&previous), 0, sizeof(ShmFreeNodePtr));
}


void ShmFreeNode::Initialize(ShmSegmentKey key, int blockSize)
{
  shmHeader.InitData(key, blockSize);
  InitPrevNextPointers();
}


inline void ShmFreeNode::Initialize()
{
  shmHeader.ResetAllocated();
  shmHeader.ResetHasFooter();
  InitPrevNextPointers();
}


// These Inserts assume that the node being passed in is not currently a free node,
// i.e it has no valid previous and next pointers to start with
void ShmFreeNode::InsertBefore(ShmFreeNode *node)
{
  if (node == NULL)
    return;

  // use a vanilla shmptr so we can call its Set method 
  // (I don't want to add that API to the shmptr templates)
  // note that the direct use of Set is done for performance reasons
  shmptr nodePtr;
  ShmFreeNodePtr &freeNodePtr = (ShmFreeNodePtr &)nodePtr;
  
  // we are inserting node between my current previous and myself
  // point node's previous to my current previous and node's next to me
  node->previous = previous;  // same assignment if previous is null or not

  nodePtr.Set(GetKey(), BaseSegmentManager::instance->CalcOffset(GetKey(),this));
  node->next = freeNodePtr;
  
  // my current previous's next to node and point my previous to node
  nodePtr.Set(node->GetKey(),
              BaseSegmentManager::instance->CalcOffset(node->GetKey(), node));
  if (!previous.IsNull())
    previous->next = freeNodePtr;
  previous = freeNodePtr;
}


void ShmFreeNode::Remove()
{
  // Remove myself by pointing my previous to my next...
  if (!previous.IsNull())
    previous->next = next;

  // and my next's previous to my previous...
  if (!next.IsNull())
    next->previous = previous;

  // and setting my next and previous to null
  previous.SetNull();
  next.SetNull();
}


ShmFreeNode* ShmFreeNode::Split(unsigned32 topSize)
{
  // this should only be called on a free block that has already been removed from
  // its list, so its next and previous pointers should be null
  // if not then remove myself first
  if (!previous.IsNull() || !next.IsNull())
    Remove();

  ShmFreeNode *bottomBlock = (ShmFreeNode *)shmHeader.Split(topSize);
  bottomBlock->InitPrevNextPointers();

  return bottomBlock;
}




////////////////////////////////////////////////////////////////////////////////
//
//    class ShmFreeNodeList
//
//

inline void ShmFreeNodeList::SetHead(ShmFreeNode *node)
{
  // This is more efficient than doing "head = node", which has to "Locate" by
  // looking through all the segments. The free node already knows its key, 
  // so save some Locate overhead by using it
  ShmSegmentKey key = node->GetKey();
  head.Set(key, BaseSegmentManager::instance->CalcOffset(key, node));
}


void ShmFreeNodeList::Insert(ShmFreeNode *node)
{
  // insert at the head of the list
  // eventually we might want to be able to configure this to insert in different ways
  if (head.IsNull())
    SetHead(node);
  else {
    head->InsertBefore(node);
    SetHead(node);
  }
}


ShmFreeNode* ShmFreeNodeList::Remove(const ShmFreeNode *node)
{
  // return null if head is null
  if (head.IsNull())
    return NULL;

  ShmFreeNode *freeNode = NULL;
  bool isHead = false;
  if (node == NULL) {
    // if node is null, return the head of the list
    // this means that we are reusing the most-recently freed block of this size
    // eventually we may want to have other options, e.g. the tail of the list,
    // that are customizable with ShmPolicy parameters
    freeNode = head.dref();
    isHead = true;
  }
  else {
    // node is not null so it is the one we are suppose to remove, search for it
    // let find tell us if this is the head - this avoids dref'ing it twice
    // from this context we always want our own find, so call it explicitly
    freeNode = ShmFreeNodeList::Find(node, isHead);
  }

  // reset the head pointer if that's the node we are returning
  // and remove the node from the list
  if (freeNode != NULL) {
    if (isHead)
      head = freeNode->Next();

    freeNode->Remove();
  }
    
  return freeNode;
}


ShmFreeNode* ShmFreeNodeList::Find(const ShmFreeNode *node, bool &isHead)
{
  isHead = false;
  
  ShmFreeNode *headPtr = head.dref();
  ShmFreeNode *nextNode = headPtr; 
  while (nextNode != node  &&  nextNode != NULL)
    nextNode = nextNode->Next().dref();

  // nextNode will be null if we didn't find it
  if (nextNode != NULL  &&  nextNode == headPtr)
    isHead = true;

  return nextNode;
}


unsigned32 ShmFreeNodeList::NumBlocksAvailable(unsigned32 blockSize, unsigned32 numHave,
                                               unsigned32 maxNeeded) const
{
  // we were passed in the number of blocks we have already so we can stop
  // counting when we find the maxNeeded
  unsigned32 totalAvail = numHave;

  ShmFreeNode *nextNode = head.dref();
  while (nextNode != NULL  && totalAvail < maxNeeded) {
    totalAvail += nextNode->GetFullSize()/blockSize;
    nextNode = nextNode->Next().dref();
  }

  return totalAvail;
}


unsigned32 FreeListSizeData::ComputeLog2(unsigned32 val)
{  // We added this function because in linux the statement
   // (unsigned32)(log(double(alignedSize))/log(2.0)) returns a round-down
   // value, i.e. when alignedSize is 8, it returns 2 instead of 3.
   int32 logval = -1;
   while( val ) 
   {
      logval++;
      val = val >> 1;
   }
   
   return logval;
}

////////////////////////////////////////////////////////////////////////////////
//
//    Constructors for ShmFreeList and its subclasses
//
//    Note: The ShmFreelist methods are next after these constructors,
//          and the ShmMasterFreeList methods are after that.
//          There is no additional code for either the ShmSmallFreeList
//          or the ShmLargeFreeList other than their constructors
//
ShmFreeList::ShmFreeList(ShmFreeNodeList *lists, FreeListSizeData *sizes,
                         ShmFreeManager *mgr)
  : freeLists(lists), sizeData(sizes), shmFreeManager(mgr)
{
}

ShmSmallFreeList::ShmSmallFreeList(ShmFreeManager *mgr)
  : ShmFreeList(ShmData::SmallFreeList(), ShmData::SmallFreeListSizeData(), mgr)
{
}

ShmLargeFreeList::ShmLargeFreeList(ShmFreeManager *mgr)
  : ShmFreeList(ShmData::LargeFreeList(), ShmData::LargeFreeListSizeData(), mgr)
{
}

ShmMasterFreeList::ShmMasterFreeList(ShmFreeManager *mgr)
  : ShmFreeList(ShmData::MasterFreeList(), ShmData::MasterFreeListSizeData(), mgr)
{
}




////////////////////////////////////////////////////////////////////////////////
//
//    Methods for ShmFreeList
//

int ShmFreeList::Index(unsigned32 blockSize) const
{
  // don't even try to compute the index if the size is smaller than our blocks
  // because the index calculation will be wrong in that case
  // if the size is bigger than this list's blocks the index will be bigger than our size
  int index = -1;
  if (blockSize >= SmallestBlockSize()) {
    index = (blockSize - SmallestBlockSize()) >> AlignedSizeLog2();
    if (index >= ListSize())
      index = -1;
  }
  return index;
}


void ShmFreeList::ResetLargestFreeBlock()
{
  int index = LargestFreeBlockIndex();

  // if we don't have any blocks at that index, then we just removed the last one, so
  // search for the next largest spot in the list that has blocks
  if (index >= 0  &&  freeLists[index].IsEmpty()  &&  NumEntries() > 0) {

    for (index = index - 1; index >= 0 && freeLists[index].IsEmpty(); index--);

    // don't call the accessor to set this because we don't need to do the
    // computation twice...
    if (index < 0)
      sizeData->largestFreeBlock = 0;
    else
      sizeData->largestFreeBlock = MinSizeAtIndex(index);
  }
}


// Note that this is not correct for the master list, but since it is not called for
// the master list I am not making it virtual. Do that later if the master list
// needs it at some point.
ShmFreeNode* ShmFreeList::GetLargestFreeBlock()
{
  int index = LargestFreeBlockIndex();
  ShmFreeNode *freeNode = NULL;
  if (index >= 0)
    freeNode = freeLists[index].Remove();

  // this checks to see if we just removed the last LargestFreeBlock() and finds
  // the next largest if we did
  ResetLargestFreeBlock();
  
  return freeNode;
}


inline unsigned32 ShmFreeList::Roundup(unsigned32 size) const
{
  // roundup to the next aligned block size
  // the bit manipulation below is how the old code did the calculation...
  // Because alignedSize is a power of 2, the end result of this is
  // if (remainder(size/alignedSize) == 0) then
  //   requiredAlignedSize = size;
  // else
  //   requiredAlignedSize = (size/alignedSize + 1) * alignedSize
  //
  return  (size + AlignedSizeMinusOne()) & ~AlignedSizeMinusOne();
}


void ShmFreeList::Insert(ShmFreeNode* node)
{
  unsigned32 blockSize = node->GetFullSize();
  int index = Index(blockSize);
    
  if (index >= 0) {
    freeLists[index].Insert(node);
    if (blockSize > LargestFreeBlock())
      LargestFreeBlock(blockSize);
    IncNumEntries();
  }
  else
    //  Index() returns -1 if the given blockSize is not contained in this list
    // should I do something about this error condition
    ;
}


// This method expects that the size passed in
//  1) includes enough for the header, and
//  2) has been aligned
ShmFreeNode* ShmFreeList::Remove(unsigned32 blockSize)
{
  ShmFreeNode *freeNode = NULL;

  // see if we have an exact match
  //
  // this routine might be called for a block size smaller than the ones in this
  // list if we are looking for a bigger block to split - but Index() handles that
  // by returning -1 if the given blockSize is not contained in this list
  //
  int index = Index(blockSize);
  if (index >= 0)
    freeNode = freeLists[index].Remove();

  // if we didn't have an exact match, use the largest block if it is big enough
  // eventually we may want which block is chosen to split to be configurable...
  bool usingLargest = false;
  if (freeNode == NULL  &&  blockSize < LargestFreeBlock()) {
    freeNode = GetLargestFreeBlock();
    usingLargest = true;
  }
  
  // if we are using the largest block call Split - it will decide if the block
  // should be split
  //
  // NOTE: this is one place where internal fragmentation could be reduced by
  // splitting even if it is not the largest - this would only help internal
  // fragmentation in large blocks (because their alignment is 256) and at least at
  // present most of the fragmentation is in small blocks
  if (freeNode != NULL  &&  usingLargest)
    Split(freeNode, blockSize);

  if (freeNode != NULL)
    DecNumEntries();
  
  return freeNode;
}


ShmFreeNode* ShmFreeList::Remove(ShmFreeNode *node)
{
  int index = Index(node->GetFullSize());

  ShmFreeNode *freeNode = NULL;
  if (index >= 0) {
    freeNode = freeLists[index].Remove(node);

    // if we removed one of the largest blocks, then we may need to find the
    // next largest if we removed the last one in that list
    if (freeNode != NULL  &&  index == LargestFreeBlockIndex())
      ResetLargestFreeBlock();
  }
  else
    //  Index() returns -1 if the given blockSize is not contained in this list
    // should I do something about this error condition
    ;

  if (freeNode != NULL)
    DecNumEntries();

  // this will be null if we did not find the given node
  return freeNode;
}


ShmFreeNode* ShmFreeList::Find(const ShmFreeNode *node)
{
  int index = Index(node->GetFullSize());

  ShmFreeNode *freeNode = NULL;
  bool isHead;
  if (index >= 0)
    freeNode = freeLists[index].Find(node, isHead);

  return freeNode;
}


bool ShmFreeList::Split(ShmFreeNode *topNode, unsigned32 size, bool removeNode)
{
  // if we were asked to remove the node, and it is not in this list, return false
  ShmFreeNode *top = topNode;
  if (removeNode)  
    top = Remove(topNode);
  if (top == NULL)
    return false;

  // split the block only if there is at least minimum block size left over
  if ((top->GetFullSize() - size)  >=  ShmFreeManager::MinimumBlockSize()) {
    ShmFreeNode *bottom = top->Split(size);

    // Call the free manager to put the bottom back on the appropriate free list
    // Tell it it's being called from split so that it does not try to merge anything
    // and so it does not check the allocated bit
    BaseFreeManager::Instance()->ReleaseBlock((ShmHeader*)bottom, true);
  }

  return true;
}


void ShmFreeList::Merge(ShmFreeNode *top, ShmFreeNode *bottom)
{
  ShmFreeNode *bottomRemoved = Remove(bottom);
    
  if (top  &&  bottomRemoved) {
    top->Merge(bottom);

    shmFreeManager->InsertFreeNode(top);
  }
  // else -- error reporting is now done only in the Assert debug feature    
}


unsigned32 ShmFreeList::TotalFreeBytes(EV_RefString *out) const
{
  unsigned32 totalBytes = 0;

  for (int i = 0; i < ListSize(); i++) {
    ShmFreeNode *head = freeLists[i].Head().dref();
    if ((head != NULL) && (out != NULL) && (head -> Previous ().IsNull () == false)) {
      out->concatSprintf("\n**********\n");
      out->concatSprintf("**********Head at %d looks corrupted. It has Non-Null Previous pointer!!\n", i);
      out->concatSprintf("**********\n\n");
    }
    for (ShmFreeNode *next = head;   next != NULL; next = next->Next().dref())
      totalBytes += next->GetFullSize();
  }

  return totalBytes;
}


void ShmFreeList::PrintBlocks(EV_RefString *output) const
{
  // the input string is optional - if it is null use our own local string
  EV_RefString localOutput;
  EV_RefString *out = output;
  if (out == NULL) out = &localOutput;

  for (int i = 0; i < ListSize(); i++) {
    ShmFreeNode *head = freeLists[i].Head().dref();
    for (ShmFreeNode *next = head;   next != NULL; next = next->Next().dref())
      out->concatSprintf("Free Block at %x has size %d\n", next, next->GetFullSize());
  }

  // if we were not passed an output string then print to standard out
  if (output == NULL)
    printf("%s", out->getString());
}


unsigned32 ShmFreeList::NumBlocksAvailable(unsigned32 blockSize, unsigned32 numHave,
                                           unsigned32 maxNeeded) const
{
  if (NumEntries() == 0) return numHave;

  // we were passed in the number of blocks we have already so we can stop
  // counting when we find the maxNeeded
  unsigned32 totalAvail = numHave;

  // get the index where the given block size resides - if index is -1,
  // then the block is smaller than what this list holds, so start at 0
  int startIndex = Index(blockSize);
  if (startIndex < 0) startIndex = 0;
  
  // interate starting with the index that contains the given block size, continue
  // through the end of the list -- note that I am intentionally NOT using the 
  // LargestFreeBlockIndex() function to determine where to stop the iteration
  // because the master list does not maintain this value - it will cost us a little
  // more to iterate the entire list but I think this will not be substantial in the
  // context in which this is called
  for (int i = startIndex; i < ListSize()  &&  totalAvail < maxNeeded; i++)
    totalAvail = freeLists[i].NumBlocksAvailable(blockSize, totalAvail, maxNeeded);

  return totalAvail;
}



////////////////////////////////////////////////////////////////////////////////
//
//    Methods for ShmMasterFreeList
//

int ShmMasterFreeList::Index(unsigned32 blockSize) const
{
  int index = -1;
  if (blockSize >= SmallestBlockSize())
    index = 0;
  return index;
}


void ShmMasterFreeList::ResetLargestFreeBlock()
{
  // since the master list has to traverse its list anyway in order to find the
  // largest block, there is not much point to maintaining this - so don't
  //
  // note that Insert will still be setting the size but it is only really used by
  // Remove and this master list has its own version of that
  //
  // what would be nice is if I could eliminate the virtual overhead for this
  // function but can't with the present code - revisit later...
}


ShmFreeNode* ShmMasterFreeList::GetBlockFromMasterSegment(unsigned32 size)
{
  ShmFreeNode *masterSegment = freeLists[MasterSegmentIndex()].Remove();
  if (masterSegment != NULL) DecNumEntries();
  
  // If there's a master segment, but it is not big enough, then insert it into the 
  // master free list (because we are going to allocate a new master segment)
  // Note that we know its size is appropriate for this list, because below we don't
  // keep it as the master segment once it is too small for this list
  if (masterSegment != NULL  &&  masterSegment->GetFullSize() < size) {
    freeLists[Index(masterSegment->GetFullSize())].Insert(masterSegment);
    IncNumEntries();
    masterSegment = NULL;
  }

  // If we don't have a freeNode, then either the master segment was null or else it
  // was not big enough and we released it -- in either case allocate a new segment
  //
  // Allocate() issues fatal errors if it fails to get a new segment, so we should be
  // safe to assume we will have a free node if it returns
  if (masterSegment == NULL)
    masterSegment = BaseSegmentManager::Instance()->Allocate();

  // split off what is left over if it is big enough - split decides that
  SplitMasterSegment(masterSegment, size);
  
  return masterSegment;
}


bool ShmMasterFreeList::SplitMasterSegment(ShmFreeNode *masterSegment, unsigned32 size)
{
  bool status = false;
  
  if ((masterSegment->GetFullSize()- size)  >=  ShmFreeManager::MinimumBlockSize()) {
    ShmFreeNode *bottom = masterSegment->Split(size);
    
    // The remaining piece is what is left of the current master segment
    // if it is at least as big as the smallest block that we store in the master list,
    // then keep it as the master segment, otherwise release it to its appropriate list
    if (bottom->GetFullSize() >= SmallestBlockSize()) {
      freeLists[MasterSegmentIndex()].Insert(bottom);
      IncNumEntries();
    }
    else
      BaseFreeManager::Instance()->ReleaseBlock((ShmHeader*)bottom, true);
    
    status = true;
  }
  
  return status;
}


ShmFreeNode* ShmMasterFreeList::Remove(unsigned32 blockSize)
{
  ShmFreeNode *freeNode = NULL;

  // Search for the first fit
  // Note that initially, we tried to find the best fit, but that was too costly
  ShmFreeNode *head = freeLists[0].Head().dref();
  for (ShmFreeNode *next = head;   next != NULL  &&  freeNode == NULL;
       next = next->Next().dref()) {
    if (blockSize <= next->GetFullSize())
      freeNode = next;
  }

  if (freeNode == NULL) {
    // there was no node big enough in the master free list
    // so split a block from the master segment
    freeNode = GetBlockFromMasterSegment(blockSize);
  }
  else {
    if (freeNode == head)  // tell the list to do the remove so that it resets its head
      freeLists[0].Remove(freeNode);
    else
      freeNode->Remove();   // just do the remove directly to avoid another traversal

    // split off what is left over if it is big enough - split decides that
    // also, we know we are not splitting off the master segment, so avoid extra
    // overhead and go straight to the base class version of Split
    ShmFreeList::Split(freeNode, blockSize);

    DecNumEntries();
  }
  
  return freeNode;
}


ShmFreeNode* ShmMasterFreeList::Find(const ShmFreeNode *node)
{
  ShmFreeNode *masterSegment = GetMasterSegment();

  ShmFreeNode *foundNode = NULL;
  if (node == masterSegment)
    foundNode = masterSegment;
  else
    foundNode = ShmFreeList::Find(node);

  return foundNode;
}


bool ShmMasterFreeList::Split(ShmFreeNode *topNode, unsigned32 size, bool removeNode)
{
  bool status = false;
  ShmFreeNode *masterSegment = GetMasterSegment();

  if (topNode != masterSegment)
    // If we are not splitting a block off the master segment, 
    // just call the base class version of split to do the job. 
    status = ShmFreeList::Split(topNode, size, removeNode);
  else {
    if (removeNode) {
      freeLists[MasterSegmentIndex()].Remove();
      DecNumEntries();
    }

    status = SplitMasterSegment(masterSegment, size);
  }

  return status;
}


void ShmMasterFreeList::Merge(ShmFreeNode *top, ShmFreeNode *bottom)
{
  ShmFreeNode *masterSegment = GetMasterSegment();
  if (bottom == masterSegment) {
    freeLists[MasterSegmentIndex()].Remove();
    top->Merge(bottom);
    freeLists[MasterSegmentIndex()].Insert(top);
  }  
  else
    ShmFreeList::Merge(top, bottom);
}


unsigned32 ShmMasterFreeList::MasterSegmentBytes() const
{ 
  ShmFreeNode *masterSegment = GetMasterSegment();
  return (masterSegment == NULL  ?  0  :  masterSegment->GetFullSize());
}



////////////////////////////////////////////////////////////////////////////////
//
//    class BaseFreeManager
//
//


BaseFreeManager* BaseFreeManager::instance = NULL;

unsigned32 BaseFreeManager:: LargestSizeAllocable() const
{
  unsigned32 segSize = BaseSegmentManager::instance->SegmentSize();
  
  // I think I want this to have the same value for shared or virtual memory
  // so even though the virtual header is bigger, I don't want to account for that
  unsigned32 headerSize = sizeof(ShmHeader);

  unsigned32 footerSize = ShmDebugFeature::TotalFooterSize();

  unsigned32 size = segSize - headerSize - footerSize;

  // the segments are always divisible by any of the allignment sizes
  // so we do not need to do anything here to allow for that

  return size;
}


void* BaseFreeManager:: ReallocateBlock(shmptr &ptr, int newSize,
                                        const ev_ShmDebugInfo &debugInfo)
{
  ShmHeader *oldHeader = ptr.Header();
  unsigned32 oldSize = oldHeader->GetBlockSize();

  // if it is already big enough or if ReallocateInPlace succeeds, 
  // then just return the existing block pointer
  if (newSize <= oldSize  ||  ReallocateInPlace(oldHeader, newSize))
    return oldHeader->BlockPtr();

  // existing block is not big enough and reallocation-in-place could not be done, 
  // so alloc the new, copy the old block into it, and free the old memory
  shmptr newPtr;
  void *newBlockPtr = AllocateBlock(newPtr, newSize, debugInfo);
  
  memcpy(newBlockPtr, oldHeader->BlockPtr(), oldHeader->GetBlockSize());
  ptr = newPtr;

  ReleaseBlock(oldHeader);
  
  return newBlockPtr;
}



////////////////////////////////////////////////////////////////////////////////
//
//    class ShmFreeManager
//
//


ShmFreeManager::ShmFreeManager()
  : smallFreeList(this), largeFreeList(this), masterList(this)
{
  // this is for WhichList to use
  freeListPtr[ShmFreeList::SMALL] = &smallFreeList;
  freeListPtr[ShmFreeList::LARGE] = &largeFreeList;
  freeListPtr[ShmFreeList::MASTER] = &masterList;
  freeListPtr[ShmFreeList::MASTER + 1] = NULL;
}


unsigned32 ShmFreeManager::ComputeRequiredSize(int requestedSize) const
{
  // add header and footer to requested size
  unsigned32 requiredSize = 
    requestedSize + sizeof(ShmHeader) + GetFooterSize();

  // align the block size
  // the lists know their alignment size, so the list needs to do this 
  ShmFreeList *freeList = WhichList(requiredSize);

  return freeList->Roundup(requiredSize);
}


void ShmFreeManager::IssueErrorBlockTooLarge(int requestedSize, 
                                             unsigned32 requiredBlockSize) const
{
  // diana, SPR130415 - centralize this error message because it needs to be called
  // from multiple places.
  //
  // I thought about changing this to not assert and return NULL back instead
  // but I decided against it for now.
  //
  // If this is ever changed to not assert, then the logic where it is called needs
  // to be updated to return a NULL pointer from the allocation request.
  unsigned32 segSize = BaseSegmentManager::instance->SegmentSize();
  unsigned32 maxSize = ShmSegmentData::GetMaximumSupportedSegmentSize();

  EV_String segmentMsg;
  if (segSize == maxSize)
    segmentMsg.sprintf("and this is the maximum segment size currently supported.");
  else
    segmentMsg.sprintf("and the maximum segment size currently supported is %d.\n%s",
                       maxSize, 
                       "Consult your system administrator to increase the segment size.");

  EV_ASSERT4(false,
             "Shared memory allocation request for a block of size %d.\n"
             "This requires an internal block size of %d.\n"
             "This is a request for too large of a block,\n"
             "which may not exceed the shared memory segment size.\n"
             "Your current segment size is %d,\n"
             "%s\n",
             requestedSize, requiredBlockSize, 
             BaseSegmentManager::instance->SegmentSize(),
             segmentMsg.getString());
}


bool ShmFreeManager::IsValidBlockSize(unsigned32 totalRequiredSize) const
{
  // cache this so we only call it once (every allocation is checking this)
  static unsigned32 segSize = BaseSegmentManager::instance->SegmentSize();
  
  return (totalRequiredSize <= segSize);
}


void* ShmFreeManager::AllocateBlock(shmptr &ptr, int requestedSize,
                                    const ev_ShmDebugInfo &)
{
  void *newBlockPtr = NULL;
  
  // return a NULL shmptr for sizes less than or equal to zero
  // Note: the assert debug feature throws an ASSERT for this
  if (requestedSize <= 0) {
    ptr.SetNull();
    return newBlockPtr;
  }

  // this adds the size needed for the header and footer and rounds up
  unsigned32 requiredAlignedSize = ComputeRequiredSize(requestedSize);
  if (!IsValidBlockSize(requiredAlignedSize)) 
    IssueErrorBlockTooLarge(requestedSize, requiredAlignedSize); // this asserts

  // Starting with the list that holds the required size, call each list in turn
  // looking for a block. For any given list, if an exact match is not found, that
  // list will use its largest block if it is big enough and split it as needed
  // Note that the master list manages new segment allocation so it will make a
  // new segment if we need one to satisfy this allocation request
  int nextList = (int)ShmFreeList::WhichList(requiredAlignedSize);
  ShmFreeList *freeList = freeListPtr[nextList];

  ShmFreeNode *freeNode = NULL;
  while(freeNode == NULL && freeList != NULL) {
    freeNode = freeList->Remove(requiredAlignedSize);
    if (freeNode == NULL)
      freeList = freeListPtr[++nextList];
  }

  // if found a block, set its allocated bit and
  // setup the key and offset in the shmptr we are returning
  // the offset is the beginning of the actual block after the ShmHeader
  if (freeNode != NULL) {
    ShmHeader *header = (ShmHeader *)freeNode;
    header->SetAllocated();
    
    newBlockPtr = header->BlockPtr();
    
    ShmSegmentKey key = header->GetKey();
    SetShmptr(ptr, key, BaseSegmentManager::instance->CalcOffset(key, newBlockPtr));
  }

  return newBlockPtr;
}



bool ShmFreeManager:: ReallocateInPlace(ShmHeader *hdr, int requestedSize)
{
  ShmHeader *nextBlock = hdr->NextIfFree();
  if (nextBlock) {

    unsigned32 requiredAlignedSize = ComputeRequiredSize(requestedSize);
    if (!IsValidBlockSize(requiredAlignedSize)) 
      IssueErrorBlockTooLarge(requestedSize, requiredAlignedSize); // this asserts

    unsigned32 existingSize = hdr->GetFullSize();
    unsigned32 nextSize = nextBlock->GetFullSize();
    unsigned32 totalAvail = existingSize + nextSize;
    
    if (totalAvail >= requiredAlignedSize) {

      ShmFreeList *freeList = WhichList(nextSize);
      bool splitStatus = freeList->Split((ShmFreeNode *)nextBlock, 
                                         requiredAlignedSize - existingSize,
                                         true);

      // if we don't get back good status from Split, let ReallocateInPlace fail
      if (splitStatus) {
        hdr->Merge(*nextBlock);
        return true;
      }
    }
  }
  
  return false;
}


void ShmFreeManager:: ReleaseBlock(ShmHeader *ptr, bool calledForSplit)
{
  if (!calledForSplit && !ptr->IsAllocated()) return;

  ShmFreeNode *freeNode = (ShmFreeNode *)ptr;
  freeNode->Initialize();

  // merge adjacent free blocks - in the future this may be a policy decision
  //
  // Note that if we are "releasing" the bottom of the split, then I know the 
  // adjacent blocks are not free - so don't check for it
  if (!calledForSplit) {
 
    // get a pointer to the previous block if it is free
    ShmHeader *prevBlock = freeNode->PreviousIfFree();
    if (prevBlock) {
      ShmFreeNode *prevFreeNode = RemoveFreeNode((ShmFreeNode *)prevBlock);
      if (prevFreeNode) {
        prevFreeNode->Merge(freeNode);
        freeNode = prevFreeNode;
      }
      //else -- the error checking for this is now only in the Assert ShmDebugFeature
    }

    // get a pointer to the next block if it is free
    ShmHeader *nextBlock = freeNode->NextIfFree();
    if (nextBlock) {
      // in the case of the next block, tell the list to do the merge
      // need this so that the master list can do the right thing if we are merging
      // with the master segment - this Merge inserts the result back into its free
      // list so set freeNode to NULL so that we don't do it again below
      ShmFreeList *freeList = WhichList(nextBlock->GetFullSize());
      freeList->Merge(freeNode, (ShmFreeNode *)nextBlock);
      freeNode = NULL;
    }

  }
  
  // insert the free block into the appropriate list if it wasn't already handled above
  if (freeNode)
    InsertFreeNode(freeNode);
}


unsigned32 ShmFreeManager::TotalFreeBytes(EV_RefString *out) const
{
  unsigned32 smallBytes = smallFreeList.TotalFreeBytes(out);
  unsigned32 largeBytes = largeFreeList.TotalFreeBytes(out);
  unsigned32 masterBytes = masterList.TotalFreeBytes(out);
  unsigned32 masterSegmentBytes = masterList.MasterSegmentBytes();
  unsigned32 totalBytes = smallBytes + largeBytes + masterBytes;
  
  if (out)
    out->concatSprintf
      ("Total bytes on freelist = %u, (small=%u, large=%u, master=%u, masterSegment = %u)\n",
       totalBytes, smallBytes, largeBytes, masterBytes-masterSegmentBytes,
       masterSegmentBytes);

  return totalBytes;
}


unsigned32 ShmFreeManager::TotalFreeBlocks(EV_RefString *out) const
{
  unsigned32 total = 0;
  for (int i = 0; freeListPtr[i] != NULL; i++)
    total += freeListPtr[i]->NumEntries();

  if (out)
    out->concatSprintf
      ("Total blocks on the freelists = %u", total);

  return total;
}


void ShmFreeManager::PrintStats(EV_RefString *output) const
{
  EV_RefString localOutput;
  EV_RefString *out = output;
  if (out == NULL) out = &localOutput;
  
  unsigned32 smallBlocks = smallFreeList.NumEntries();
  unsigned32 largeBlocks = largeFreeList.NumEntries();
  unsigned32 masterBlocks = masterList.NumEntries();

  unsigned32 masterSegmentBlock = masterList.MasterSegmentBytes() > 0 ? 1 : 0;
  
  out->concatSprintf
    ("# blocks on free lists = %u (small=%u, large=%u, master=%u, masterSegment = %u)\n",
     smallBlocks+largeBlocks+masterBlocks, smallBlocks, largeBlocks,
     masterBlocks-masterSegmentBlock, masterSegmentBlock);

  TotalFreeBytes(out);

  // Note: to get address and size of each free block printed out,
  // use "envdebug ShmCountBlocks verbose"

  // if we were not passed an output string, then print to standard out
  if (output == NULL)
    printf("%s", out->getString());
}


void ShmFreeManager::PrintFreeBlocks(EV_RefString *output) const
{
  EV_RefString localOutput;
  EV_RefString *out = output;
  if (out == NULL) out = &localOutput;

  out->concatSprintf("Small Free Blocks:\n");
  smallFreeList.PrintBlocks(out);
  out->concatSprintf("\nLarge Free Blocks:\n");
  largeFreeList.PrintBlocks(out);
  out->concatSprintf("\nMaster Free Blocks:\n");
  masterList.PrintBlocks(out);

  // if we were not passed an output string, then print to standard out
  if (output == NULL)
    printf("%s", out->getString());
}


unsigned32 ShmFreeManager::NumBlocksAvailable(unsigned32 blockSize,
                                              int maxNeeded) const
{
  unsigned32 totalAvail = 0;
  
  // this adds the size needed for the header and footer and rounds up
  unsigned32 requiredAlignedSize = ComputeRequiredSize(blockSize);

  if (!IsValidBlockSize(requiredAlignedSize)) return 0;

  // Starting with the list that holds the required size, ask each list in turn how
  // many blocks of this size are available.
  int nextList = (int)ShmFreeList::WhichList(requiredAlignedSize);
  ShmFreeList *freeList = freeListPtr[nextList];
  while (freeList != NULL  &&  totalAvail < maxNeeded) {
    totalAvail =
      freeList->NumBlocksAvailable(requiredAlignedSize, totalAvail, maxNeeded);
    freeList = freeListPtr[++nextList];
  }

  // if we didn't find enough on the free lists, then compute how many are available
  // in as yet unallocated segments
  if (totalAvail < maxNeeded) {
    unsigned32 numSeg = BaseSegmentManager::instance->NumSegmentsRemaining();
    unsigned32 segSize = BaseSegmentManager::instance->SegmentSize();

    unsigned32 blocksInSeg = segSize/requiredAlignedSize;
    totalAvail += numSeg * blocksInSeg;
  }

  return totalAvail;
}



// I was getting link error if I didn't define these - guess its because they are
// virtual -- revisit this and think about whether or not there's a nicer solution
void ShmFreeManager::TestShmFreeManager( int, int )
{
}

void ShmFreeManager::TestSplitting( int, int )
{
}


