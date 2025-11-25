//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmSegmentManager.cxx
// Created: Apr 27, 2004
// Description:
//   This file contains the source code for all the classes needed to manage the
//   shared memory segments. 
//
//   Each shared memory segment that has been allocated from the system has two keys
//   associated with it, its system key (this is the value passed to the shmget
//   system call to create/map segments) and its internal key (this is the key stored
//   in the shmptr). The ShmSegmentData class manages the system keys and contains
//   the mapping between the internal key and its corresponding system key. It also
//   provides the API for allocating new segments, mapping existing segments, and
//   removing segments. The primary user of this class is the ShmSegmentManager.
//
//   The BaseSegmentManager is the abstract base class for managing the shared memory
//   segments and the ShmSegmentManager is the default implementation of this class.
//   The ShmSegmentManager provides the mapping between the internal segment keys and
//   the segment's per-process virtual address. This class provides the following
//   primary services:
//     1) Mapping segments -- map all existing segments for this EnVision session
//     into this process space
//     2) New segments -- shared memory allocation requests that require more space
//     than currently available request new segment allocations from this manager
//     3) The dref operation -- shared memory segment key and offset values are
//     translated into their per-process virtual address
//     4) Locating virtual addresses -- translate virtual addresses that point into a
//     shared memory segment into their corresponding key and offset 
//
//   The ShmSegmentManager is a per-process singleton that resides in virtual memory
//   whereas the ShmSegmentData class is a per-EnVision session singleton that 
//   resides in a shared memory segment (its segment is managed by the ShmData
//   class). This makes sense if you think about it -- the ShmSegmentManager contains
//   the mapping between segment numbers and the per-process virtual address of each
//   segment (hence it must be per-process). But the ShmSegmentData class contains
//   the system keys for all the segments being shared across all processes in the
//   EnVision session (hence must itself be in shared memory).
//

#include "ShmSegmentManager.hxx"
#include "ShmData.hxx"
#include "ShmFreeManager.hxx"

#include <sys/sem.h>
#include <sys/shm.h>
#include <string.h>

#include <envdebug/ENVDebugOption.hxx>


// This is the old code from shmem_struct.h -- surely there is a more
// straight forward way to do this....
//
// Also, I don't really understand that comment about 16M - there is no reason I can
// think of why a full 16MB segment should not work - will revisit this later when we
// can experiment with 16MB segments.
static const int MBYTE = 1048576;
static const int MAX_SEGS = 16;
static unsigned32 ev_CalculateSegmentSize ()
{
  int seg_id = 0;
  for ( int ii=MAX_SEGS; ii>0; ii--) {
    if ((seg_id = shmget (IPC_PRIVATE, ii * MBYTE, 0666 | IPC_CREAT)) != -1) {
      (void) shmctl (seg_id, IPC_RMID, NULL);
      if (ii == MAX_SEGS)
        return (ii * MBYTE) - sizeof (int);     /* We can't really run all the way to 16M so if
                                                   the segment size is 16M, we subtract a single
                                                   word to insure that a shmptr representive of
                                                   the top of a segment can be understood. */
      return ii * MBYTE;
    }
  }
  return MBYTE;
}

unsigned32 ShmSegmentData::GetMaximumSupportedSegmentSize()
{
  // see comment above about maxing at (16M - 1 word)
  return (MAX_SEGS * MBYTE) - sizeof(int);
}


//////////////////////////////////////////////////////////////////////////////////
//
//    class ShmSegmentData
//
//

ShmSegmentData::ShmSegmentData()
  : numKeys(1),
    nextSystemKey((EVX_START_TCID + MAX_NUM_SESSIONS + 1) * EVX_MAX_KEYS_PER_TCID),
    segmentSize(ev_CalculateSegmentSize())
{

  // notes :
  // 1. numKeys is initialized to 1 because we intentionally skip segment 0
  //    so that shm:0:anything will be NULL
  // 2. segmentSize is being initialized by calling the old ev_CalculateSegmentSize
  //    I want to try and find a more direct way of doing that

  memset(segmentKeys, 0, sizeof(ShmSysSegmentKey) * MAX_NUM_SEGMENTS);
}


ShmSegmentData* ShmSegmentData::Instance()
{
  return ShmData::SegmentData();
}


void ShmSegmentData::DeleteInstance()
{
  ShmData::DeleteInstance();
}


// for using errno below...
#include <errno.h>

void* ShmSegmentData::Lookup(ShmSegmentKey key)
{
  void *segment = NULL;

  // reset the system error number so I can pass it tr_error_handler
  // if tr_get_shmem_ptr fails it will have the error number for the system failure
  errno = 0;
  
  if (key > MAX_NUM_SEGMENTS || segmentKeys[key] == 0) {
    tr_error_handler(FATAL,SHMPTR,TR,"SHMEM_SEGMENT_NOT_EXIST",0,__FILE__,
                     __LINE__, key);
  }
  else {
    boolean isNewSegment = FALSE;
    segment = tr_get_shmem_ptr(segmentKeys[key], segmentSize, &isNewSegment);
    if (isNewSegment)
      tr_error_handler( FATAL, SHMPTR, TR, "SHMEM_SEGMENT_FATAL", 0, __FILE__,
                        __LINE__ );
  }
  
  if (segment == NULL)
  {
    char szError[1024];
    tr_error_handler(FATAL,SHMPTR,TR,"SHMEM_SEGMENT_ERROR",0,__FILE__,__LINE__,
                     "Lookup", key, segmentKeys[key], strerror_r(errno, szError, 1024), segmentSize);
  }
  
  return segment;
}


void* ShmSegmentData::Allocate(ShmSegmentKey &key)
{
  if (numKeys == MAX_NUM_SEGMENTS)
    tr_error_handler(FATAL,SHMPTR,TR,"OUT_OF_SHMEM",0,__FILE__,__LINE__, 
                     MAX_NUM_SEGMENTS);

  ShmSegmentKey keyToTry = nextSystemKey;
  void *segment = NULL;
  boolean isNewSegment = FALSE;

  // reset the system error number so I can check it and pass it to tr_error_handler
  // if tr_get_shmem_ptr fails it will have the error number for the system failure
  errno = 0;
  
  while(segment == NULL) {
    segment = tr_get_shmem_ptr(keyToTry, segmentSize, &isNewSegment, true);
    
    if (segment == NULL) {
      
      if (!isNewSegment  &&  errno == EEXIST) {
        // This status means a shared memory identifier existed for the given key but 
        // both IPC_CREATE and IPC_EXCL were passed to shmget -- this is our expected
        // normal status when the key already belongs to another process so just keep
        // looking for an available key.
        keyToTry++;
        errno = 0;
      }
      else {
        // We were unable to allocate a new segment at what presumably is an
        // available key. Note that if segment is null but isNewSegment is true,
        // then the shmget to create the segment worked, but the shmat failed.
        // But I am not going to handle that as a separate error.
        char szError[1024];
        tr_error_handler(FATAL,SHMPTR,TR,"SHMEM_SEGMENT_ERROR",0,__FILE__,__LINE__,
                         "Allocate", keyToTry, 0, strerror_r(errno, szError, 1024), segmentSize);
      }
      
    }
  }
  
  segmentKeys[numKeys] = keyToTry;
  key = numKeys++;
  nextSystemKey = keyToTry + 1;

  return segment;
}


static bool isOffsetInArray(int offset, int num, int* array)
{
  for (int ii = 0; ii < num; ii++)
    if (array && array[ii] == offset) return true;
  return false;
}


void ShmSegmentData::RemoveSharedMemory(int tcid, int num_exc, int* exc_array)
{
  // Delete these before we remove shared memory so they can access their data if
  // they need to, e.g. DbgManagerData wants to flush its buffers.
  // Note that the free manager is deleted first because when the segment manager is
  // deleted the ShmSegmentData instance will also be deleted - this way the free
  // manager can access its data if it needs to
  BaseFreeManager::DeleteInstance();
  BaseSegmentManager::DeleteInstance();
  ENVDebugOptionCallback::ResetCallOption();

  int key = SHMEM_BASE(tcid);
  int system_id = 0;
  int ii = 0;
  for (ii = 0; ii < EVX_MAX_KEYS_PER_TCID; ii++) {
    // loop thru the whole 256 keys
    // if there's an exclusion of any offset, it should be in exc_array
    // and num_exc is the number of elements in the array
    if (!num_exc  ||  exc_array == NULL  ||  !isOffsetInArray(ii, num_exc, exc_array))
      if ((system_id = shmget(key + ii, 1, 0)) != -1)
        shmctl(system_id, IPC_RMID, 0);
  }

  for (ii = 1; ii < numKeys; ii++)
    if ((system_id = shmget( segmentKeys[ii], 1, 0 )) != -1)
      shmctl(system_id, IPC_RMID, 0);
}





////////////////////////////////////////////////////////////////////////////////
//
//    class BaseSegmentManager
//
//
BaseSegmentManager* BaseSegmentManager::instance = NULL;

BaseSegmentManager::BaseSegmentManager()
  : segmentData(ShmSegmentData::Instance())
{
}


void BaseSegmentManager::DeleteInstance()
{
  delete instance;
  instance = NULL;

  // delete this after we delete our instance so that the data still exists when we
  // are in the destructors
  ShmSegmentData::DeleteInstance();
}


void BaseSegmentManager::PrintStats(EV_RefString *output) const
{
  EV_RefString localOutput;
  EV_RefString *out = output;
  if (out == NULL) out = &localOutput;

  out->concatSprintf("Segment size=%u bytes\n", SegmentSize());
  out->concatSprintf("Number of Segments Mapped=%u\n", NumSegmentsMapped());
  
  unsigned32 memMapped = TotalMemoryMapped();
  out->concatSprintf("Total Memory Mapped=%u\n", memMapped);
  
  unsigned32 freeBytes = BaseFreeManager::Instance()->TotalFreeBytes();
  out->concatSprintf("Total Memory allocated=%u\n", memMapped - freeBytes);

  unsigned32 dataSegmentSize = ShmData::SegmentSize();
  out->concatSprintf("Size of the manager's data segment=%u bytes\n", dataSegmentSize);

  // if we were not passed an output string, then print to standard out
  if (output == NULL)
    printf("%s", out->getString());
}




////////////////////////////////////////////////////////////////////////////////
//
//    class ShmSegmentManager
//
//
ShmSegmentManager::ShmSegmentManager() : BaseSegmentManager()
{
  for (ShmSegmentKey key = 0; key < MaxSegments(); key++) {
    segmentStart[key] = NULL;
    segmentEnd[key] = NULL;
  }
  
  MapAll();
}


void ShmSegmentManager::MapAll(bool force)
{
  unsigned32 numKeys = NumSegments();
  for (ShmSegmentKey key = 1; key < numKeys; key++)
    if (segmentStart[key] == NULL  || force) {
      segmentStart[key] = (ShmHeader*)(segmentData->Lookup(key));
      
      // we should not ever get back NULL here, but handle it anyway
      if (segmentStart[key] != NULL)
        segmentEnd[key] = (::byte*)segmentStart[key] + SegmentSize();
    }
}


ShmFreeNode* ShmSegmentManager::Allocate()
{
  ShmSegmentKey newKey;

  // ShmSegmentData::Allocate issues a fatal error if it cannot allocate a new
  // segment. So we should be safe to assume that we never get back NULL.
  ShmFreeNode *segStart = (ShmFreeNode*)(segmentData->Allocate(newKey));

  segStart->Initialize(newKey, SegmentSize());
  
  segmentStart[newKey] = (ShmHeader*)segStart;
  segmentEnd[newKey] = (::byte*)segStart + SegmentSize();
  
  return segStart;
}


bool ShmSegmentManager::Locate(const void *vptr, ShmSegmentKey &key,
                               ShmSegmentOffset &offset) const
{
  unsigned32 numKeys = NumSegments();
  for (ShmSegmentKey k = 1; k < numKeys; k++) {
    ::byte *segStart = (::byte*)segmentStart[k];
    if (segStart  &&  vptr >= segStart  &&  vptr < segmentEnd[k]) {
      // I'm not calling CalcOffset because I already have the segment start and
      // don't want to retrieve it again
      key = k;
      offset = (::byte*)vptr - segStart;
      return true;
    }
  }
  
  return false;
}




////////////////////////////////////////////////////////////////////////////////
//
//    Iterator classes
//
//
void ShmBlockIterator::setupFirstBlock()
{
  if (nextSegment < 0) return;
  
  if (nextSegment > 0) {
    // iterate just the given segment
    block = segIter.Segment(nextSegment);
    nextSegment = -1;
  }
  else
    // we're iterating all segments
    block = segIter.Segment();

  // if the first block is not the type of block we are iterating, call ++
  if (!blockMatchesType())
    operator++();
}


bool ShmBlockIterator::blockMatchesType()
{
  if (block == NULL) return true;
  
  bool matches = true;
  switch (whichBlocks) {
  case FreeBlocks:
    matches = !block->IsAllocated();
    break;
  case AllocatedBlocks:
    matches = block->IsAllocated();
    break;
  default:
    break;
  }

  return matches;
}


void ShmBlockIterator::operator++()
{
  if (block == NULL) return; // we're done
  
  block = block->Next();
    
  // if we are done with this segment and we are iterating all segments
  // then go to the next segment
  if (block == NULL  &&  nextSegment == 0) {
    ++segIter;
    block = segIter.Segment();

    // if block is null, we're done
    if (block == NULL)
      nextSegment = -1;
  }

  // if the block is not the type of block we are iterating, call ++
  if (!blockMatchesType())
    operator++();
}


