//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: DbgManagers.cxx
// Created: Aug 30, 2004
// Description:
//   This file contains the debug version of the subclasses for the shared memory
//   segment and free managers. ShmMakeInstances.cxx (one directory up) will make these
//   debug versions of the managers whenever any debug options are initialized in the
//   setup file. These debug managers implement the virtual functions which comprise
//   the major entry points of the shared memory managers, e.g. dref, AllocateBlock,
//   ReleaseBlock, etc. The debug version of these functions provide the basic
//   framework for the ShmDebugFeatures, calling the appropriate debug feature entry
//   points for the respective shared memory manager functionality, and then calling
//   the base class version of the function to do the real work. As a simple example,
//   DbgSegmentManager::dref() calls the BeforeDref debug feature entry points, then
//   calls ShmSegmentManager::dref() to do the actual dref, and then calls the
//   AfterDref entry points. 
//
//   In addition, the DbgManagerData class is used to hold data and
//   control information that the debug features need to share between processes. 
//   The shared memory data segment will add an instance of DbgManagerData to its
//   segment whenever debug options are initialized.
//

#include "DbgManagers.hxx"
#include "DebugInfo.hxx"


/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
//
//     class DbgManagerData
//
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
DbgManagerData* DbgManagerData::instance = NULL;

// this was the number of files under /vobs/src on 3/24/05
// make the hash table 3 times this big and see how bad the collisions are
static const int NumEnvisionFiles = 9150;

DbgManagerData::DbgManagerData()
  : drefCount(0),
    allocCount(0),
    reallocCount(0),
    freeCount(0),
    splitCount(0),
    mergeCount(0),
    allocTraceOn(false),
    allocTraceTable("ShmAllocTrace.log"),
    freeListTraceTable("ShmFreeListTrace.log"),
    reqSizeRealFooter(false),
    totalRequestedSize(0),
    debugInfoCounter(1),
    fileNameTable(NumEnvisionFiles*3, ShmDebugInfoStorage::MaxFileName),
    allocPStackOn(false),
    allocPStackFirstRun(false)
{
  for (int i = 0; i < ShmFreeList::NUM_BLOCK_SIZES; i++) {
    numFreeBlocks[i] = 0;
    numFreeListInserts[i] = 0;
    numFreeListRemoves[i] = 0;
    maxFreeListEntries[i] = 0;
  }

  resetAllocPStackAllKey();
  resetAllocPStackPath();
}



DbgManagerData::~DbgManagerData()
{
  // if the shared memory data segment still exists, then
  // flush the trace buffers
  if (ShmData::SegmentExists()) {
    FlushAllocTraceTable();
    FlushFreeListTraceTable();
  }
}



void DbgManagerData::UpdateFreeListCounts(const DbgFreeManager *freeManager)
{
  for (int i = 0; i < ShmFreeList::NUM_BLOCK_SIZES; i++) {
    unsigned32 currentFreeBlocks = freeManager->NumFreeBlocks(i);

    if (currentFreeBlocks > numFreeBlocks[i])
      numFreeListInserts[i] += currentFreeBlocks - numFreeBlocks[i];

    if (currentFreeBlocks < numFreeBlocks[i])
      numFreeListRemoves[i] += numFreeBlocks[i] - currentFreeBlocks;

    if (currentFreeBlocks > maxFreeListEntries[i])
      maxFreeListEntries[i] = currentFreeBlocks;
    
    numFreeBlocks[i] = currentFreeBlocks;
  }
  
}


void DbgManagerData::setAllocPStackPath( const char* t_path )
{
   if( t_path )
   {
      strcpy( allocPStackPath, t_path );
      if( strlen( t_path ) >= PATH_MAX ) allocPStackPath[PATH_MAX-1] = 0;
   }
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
//
//     class DbgSegmentManager
//
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

DbgSegmentManager::DbgSegmentManager()
{
  ShmDebugFeature::SetSegmentManager(this);
}


void* DbgSegmentManager::dref(ShmSegmentKey key, ShmSegmentOffset offset)
{
  ShmDebugFeature::BeforeDrefEntryPoints(key, offset);

  void *ptr = ShmSegmentManager::dref(key, offset);

  ShmDebugFeature::AfterDrefEntryPoints(ptr);

  return ptr;
}




/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
//
//     class DbgFreeManager
//
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

DbgFreeManager::DbgFreeManager()
{
  ShmDebugFeature::SetFreeManager(this);
}


unsigned32 DbgFreeManager::GetFooterSize() const
{
  return ShmDebugFeature::TotalFooterSize();
}


void* DbgFreeManager::AllocateBlock(shmptr &ptr, int requestedSize,
                                    const ev_ShmDebugInfo &debugInfo)
{
  void *newBlockPtr = NULL;
  
  if (requestedSize <= 0) {
    ptr.SetNull();
    return newBlockPtr;
  }

  // do before allocate entry points
  ShmDebugFeature::BeforeAllocateEntryPoints(ptr, requestedSize);

  // call the base class to allocate the block
  // we don't explicitly add the footer size here because
  // ShmFreeManager::ComputeRequiredSize takes care of that now
  newBlockPtr =
    ShmFreeManager::AllocateBlock(ptr, requestedSize, debugInfo);

  if (!ptr.IsNull()) {
    ShmHeader *header = GetShmHeader(ptr);

    // we set this bit here for all the footers which add space 
    // footers that use leftover space in the block have to take care of this themselves
    if (GetFooterSize() > 0)
      header->SetHasFooter();
    
    ShmDebugFeature::FooterInitEntryPoints(header, debugInfo);
  
    // do after allocate entry points
    ShmDebugFeature::AfterAllocateEntryPoints(header, requestedSize);
  }
  
  return newBlockPtr;
}


void* DbgFreeManager::ReallocateBlock(shmptr &ptr, int newSize,
                                      const ev_ShmDebugInfo &debugInfo)
{
  ShmHeader *oldHeader = GetShmHeader(ptr);
  
  // do before reallocate entry points
  ShmDebugFeature::BeforeReallocateEntryPoints(oldHeader, newSize);

  // call the base class to allocate the block
  void *newBlockPtr = ShmFreeManager::ReallocateBlock(ptr, newSize, debugInfo);

  if (!ptr.IsNull()) {
    ShmHeader *header = GetShmHeader(ptr);

    // we set this bit here for all the footers which add space 
    // footers that use leftover space in the block have to take care of this themselves
    if (GetFooterSize() > 0)
      header->SetHasFooter();

    // Note that for reallocs that are not in place, i.e. the realloc causes a new
    // allocation, the footer init points will happen twice. At least for the current
    // footers (requested size and debug info) I think this just means doing the work
    // twice - I'm willing to live with that extra overhead for now.
    ShmDebugFeature::FooterInitEntryPoints(header, debugInfo);
    ShmDebugFeature::AfterReallocateEntryPoints(header);
  }
  
  return newBlockPtr;
}


void DbgFreeManager::ReleaseBlock(ShmHeader *hdr, bool calledForSplit)
{
  ShmDebugFeature::BeforeReleaseEntryPoints( hdr, calledForSplit );

  ShmFreeManager::ReleaseBlock(hdr, calledForSplit);

  ShmDebugFeature::AfterReleaseEntryPoints();
}


unsigned32 DbgFreeManager::BlockSize(const ShmHeader *hdr) const
{
  // first get the size returned from the block size entry points
  // this part accounts for footers using the extra room in the actual block 
  unsigned32 blockSize = ShmDebugFeature::BlockSizeEntryPoints(hdr);

  // now adjust that with the size of footers that added space for themselves
  unsigned32 footerSize = ShmDebugFeature::TotalFooterSize();

  return blockSize - footerSize;
}



