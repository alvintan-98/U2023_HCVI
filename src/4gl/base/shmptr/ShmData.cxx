//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmData.cxx
// Created: Apr 28, 2004
// Description:
//  The shared memory segment and free managers themselves contain data that needs to
//  be shared between all the EnVision processes. The ShmData class creates and
//  manages the shared memory segment that contains all the data for the shared
//  memory managers.
//


// so we can do the object creation in ShmData::Initialize
#include "ShmDebug/DbgManagers.hxx"

// for NULL
#include <stdlib.h>

// for IPC_EXCL and shmget
#include <sys/ipc.h>
#include <sys/shm.h>

// for tr_get_shmem_ptr

// so I can see if debug options are on
#include <envdebug/ENVDebugOption.hxx>


////////////////////////////////////////////////////////////////////////////////
//
// This utility computes C++ array overhead for ShmData::Initialize() to
// call so it knows how much extra space to allocate for its arrays
//
//
class ShmDummyBase {
public:
  ShmDummyBase( void ) : address( 0 ) {}
  ~ShmDummyBase( void ) {}

private:
  unsigned32 address;
};

template <class T> class DummyP : public ShmDummyBase {
public:
  DummyP( void ) : ShmDummyBase() {}
};

#define ShmDummyBasePtr DummyP<ShmDummyBase>
   
class ShmDummy {
  static unsigned32 lastAllocated;
  ShmDummyBasePtr head;
  
public:
  ShmDummy() : head() {}
  
  void *operator new[](size_t s, void *addr) { lastAllocated = s; return addr; }

  static unsigned32 GetLastAllocated() { return lastAllocated; }
};

unsigned32 ShmDummy::lastAllocated = 0;

unsigned32 ShmData::GetCArrayOverhead()
{
  static unsigned32 arrayHeaderSize = 0; // this can be zero after lookup
  static bool lookup = false;
  
  if (!lookup) {
    unsigned total = 2;
    unsigned asize = sizeof( ShmDummy ) * total;

    void *myMemory = malloc(asize + 100);
    ShmDummy *myArray = new(myMemory) ShmDummy[total];

    arrayHeaderSize = ShmDummy::GetLastAllocated() - asize;
    lookup = true;
    free(myMemory);
  }

  return arrayHeaderSize;
}





////////////////////////////////////////////////////////////////////////////////
//
//         class ShmData
//
////////////////////////////////////////////////////////////////////////////////

::byte* ShmData::segment = NULL;
bool ShmData::makeDebugData = false;
unsigned32 ShmData::SEGMENT_DATA_OFFSET = 0;
unsigned32 ShmData::SMALL_FREE_LIST_SIZE_DATA_OFFSET = 0;
unsigned32 ShmData::SMALL_FREE_LIST_OFFSET = 0;
unsigned32 ShmData::LARGE_FREE_LIST_SIZE_DATA_OFFSET = 0;
unsigned32 ShmData::LARGE_FREE_LIST_OFFSET = 0;
unsigned32 ShmData::MASTER_FREE_LIST_SIZE_DATA_OFFSET = 0;
unsigned32 ShmData::MASTER_FREE_LIST_OFFSET = 0;
unsigned32 ShmData::DEBUG_MANAGER_DATA_OFFSET = 0;
unsigned32 ShmData::TOTAL_SEGMENT_SIZE = 0;



static key_t GetShmDataKey()
{
  // sur_main sets this in shmemGlobalInitialization before initializing
  // ENVDebugOptions - using this instead of tr_sp->tcid because we may need to
  // initialize our ShmData segment before tr_sp is created.
  extern int enVisionSessionTCID;

  return SHMEM_BASE(enVisionSessionTCID) + SHMPTR_KEY_OFFSET;
}


void ShmData::Initialize()
{
  if (segment == NULL) {

    unsigned32 segmentDataSize = sizeof(ShmSegmentData);
    unsigned32 freeListDataSize = sizeof(FreeListSizeData);
    unsigned32 freeListSize = sizeof(ShmFreeNodeList);
    unsigned32 smallListSize = ShmFreeList::SmallFreeListSize();
    unsigned32 largeListSize = ShmFreeList::LargeFreeListSize();
    unsigned32 masterListSize = ShmFreeList::MasterFreeListSize();
    unsigned32 debugDataSize = sizeof(DbgManagerData);

    unsigned32 arrayOverhead = GetCArrayOverhead();

    // if debug options are initialized, then include the debug data in the segment
    if (ENVDebugOptionCallback::OptionsAreInitialized()) makeDebugData = true;

    // Initialize the offsets of the various objects that occupy this segment
    SEGMENT_DATA_OFFSET = 0;

    SMALL_FREE_LIST_SIZE_DATA_OFFSET = SEGMENT_DATA_OFFSET + segmentDataSize;

    SMALL_FREE_LIST_OFFSET = SMALL_FREE_LIST_SIZE_DATA_OFFSET + freeListDataSize;

    LARGE_FREE_LIST_SIZE_DATA_OFFSET =
      SMALL_FREE_LIST_OFFSET + (freeListSize * smallListSize) + arrayOverhead;

    LARGE_FREE_LIST_OFFSET = LARGE_FREE_LIST_SIZE_DATA_OFFSET + freeListDataSize;

    MASTER_FREE_LIST_SIZE_DATA_OFFSET =
      LARGE_FREE_LIST_OFFSET + (freeListSize * largeListSize) + arrayOverhead;

    MASTER_FREE_LIST_OFFSET = MASTER_FREE_LIST_SIZE_DATA_OFFSET + freeListDataSize;

    DEBUG_MANAGER_DATA_OFFSET =
      MASTER_FREE_LIST_OFFSET + (freeListSize * masterListSize) + arrayOverhead;
    
    TOTAL_SEGMENT_SIZE = DEBUG_MANAGER_DATA_OFFSET;
    if (makeDebugData) TOTAL_SEGMENT_SIZE += debugDataSize;

    // create and/or map the segment
    boolean isNewSegment = FALSE;
    key_t shmKey = GetShmDataKey();
    segment = (::byte*)tr_get_shmem_ptr(shmKey, TOTAL_SEGMENT_SIZE, &isNewSegment);

    EV_ASSERT1(segment, "ShmData::Initialize -- Creation of the shared memory "
               "manager's main data segment failed with size = %u!",
               TOTAL_SEGMENT_SIZE);

    // Call new for each of the objects in the segment - note that these classes all
    // have new or new[] overloaded to merely return the address being passed to it. 
    // This way we can get the constructor called for each of these objects
    if (isNewSegment) {
      new (segment + SEGMENT_DATA_OFFSET) ShmSegmentData();

      new (segment + SMALL_FREE_LIST_SIZE_DATA_OFFSET)
        FreeListSizeData(smallListSize, ShmFreeList::SmallFreeListAlignment(), 0);

      new (segment + SMALL_FREE_LIST_OFFSET) ShmFreeNodeList[smallListSize];
      
      new (segment + LARGE_FREE_LIST_SIZE_DATA_OFFSET)
        FreeListSizeData(largeListSize, ShmFreeList::LargeFreeListAlignment(),
                         ShmFreeList::SmallFreeListBoundary());
    
      new (segment + LARGE_FREE_LIST_OFFSET) ShmFreeNodeList[largeListSize];

      new (segment + MASTER_FREE_LIST_SIZE_DATA_OFFSET)
        FreeListSizeData(masterListSize, ShmFreeList::MasterFreeListAlignment(),
                         ShmFreeList::LargeFreeListBoundary());
    
      new (segment + MASTER_FREE_LIST_OFFSET) ShmFreeNodeList[masterListSize];

      if (makeDebugData)
        new (segment + DEBUG_MANAGER_DATA_OFFSET) DbgManagerData();
    }

    // fix up the array offsets to account for the array overhead space
    SMALL_FREE_LIST_OFFSET += arrayOverhead;
    LARGE_FREE_LIST_OFFSET += arrayOverhead;
    MASTER_FREE_LIST_OFFSET += arrayOverhead;
  }
}


void ShmData::DeleteInstance()
{
  // the shared memory segment itself is destroyed by ShmSegmentData::RemoveSharedMemory
  // all we need to do here is set the segment pointer to null
  segment = NULL;
}


inline ::byte* ShmData::Segment()
{
  if (segment == NULL)
    Initialize();
  
  return segment;
}


bool ShmData::SegmentExists()
{
  key_t shmKey = GetShmDataKey();
  return (shmget(shmKey, 1, 0 ) != -1);
}


ShmSegmentData* ShmData::SegmentData()
{
  return (ShmSegmentData*)(Segment() + SEGMENT_DATA_OFFSET);
}


unsigned32 ShmData::SegmentSize()
{
  return TOTAL_SEGMENT_SIZE;
}


FreeListSizeData* ShmData::SmallFreeListSizeData()
{
  return (FreeListSizeData*)(Segment() + SMALL_FREE_LIST_SIZE_DATA_OFFSET);
}


ShmFreeNodeList* ShmData::SmallFreeList()
{
  return (ShmFreeNodeList*)(Segment() + SMALL_FREE_LIST_OFFSET);
}


FreeListSizeData* ShmData::LargeFreeListSizeData()
{
  return (FreeListSizeData*)(Segment() + LARGE_FREE_LIST_SIZE_DATA_OFFSET);
}


ShmFreeNodeList* ShmData::LargeFreeList()
{
  return (ShmFreeNodeList*)(Segment() + LARGE_FREE_LIST_OFFSET);
}


FreeListSizeData* ShmData::MasterFreeListSizeData()
{
  return (FreeListSizeData*)(Segment() + MASTER_FREE_LIST_SIZE_DATA_OFFSET);
}


ShmFreeNodeList* ShmData::MasterFreeList()
{
  return (ShmFreeNodeList*)(Segment() + MASTER_FREE_LIST_OFFSET);
}


DbgManagerData* ShmData::DebugManagerData()
{
  // must always access this first in case it hasn't been initialized yet
  ::byte *seg = Segment();
  
  if (makeDebugData)
    return (DbgManagerData*)(seg + DEBUG_MANAGER_DATA_OFFSET);
  
  return NULL;
}

