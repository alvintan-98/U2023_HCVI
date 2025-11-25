//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmSegmentManager.hxx
// Created: Apr 27, 2004
// Description:
//   This file contains the declarations for all the classes needed to manage the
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

#ifndef SEGMENTMANAGER_HXX
#define SEGMENTMANAGER_HXX



#include "ShmHeader.hxx"

// this is for EVX_MAX_TCID_PER_SESSION
#include <mtplib/tcid.hxx>



class ShmSegmentData {
public:
  enum MaxSegments { MAX_NUM_SEGMENTS = 256 };
  
private:

  // this is a friend because it is the only class allowed to call our overloaded new
  // and our constructor
  friend class ShmData;

  // setting this to the value defined in tcid.hxx
  enum MaxSessions { MAX_NUM_SESSIONS = EVX_MAX_TCID_PER_SESSION };
  
  ShmSysSegmentKey segmentKeys[MAX_NUM_SEGMENTS];
  unsigned32 numKeys;

  ShmSysSegmentKey nextSystemKey;

  unsigned32 segmentSize;

  
  ShmSegmentData();

  void* operator new(size_t, void *addr) { return addr; }

  // not implemented to ensure that they cannot be called
  void* operator new(size_t);
  void operator delete(void *);

public:

  ~ShmSegmentData() { }
  
  static ShmSegmentData* Instance();
  static void DeleteInstance();

  static unsigned32 GetMaximumSupportedSegmentSize();

  unsigned32 SegmentSize() const { return segmentSize; }
  unsigned32 NumKeys() const { return numKeys; }

  // this expects a segment with this key to exist
  // so there should be a key for it already, and it just needs to be mapped
  void* Lookup(ShmSegmentKey key);

  // this makes a new segment and returns its address and its key
  void* Allocate(ShmSegmentKey &key);

  // remove all of the shared memory segments managed by this class as well as
  // all of the segments in the range 
  //    SHMEM_BASE(tcid) through (SHMEM_BASE(tcid) + EVX_MAX_KEYS_PER_TCID)
  // if there are segments in the latter range that should not be deleted, the
  // optional exclusion array argument can be provided to specify which ones to keep.
  void RemoveSharedMemory(int tcid, int num, int* exc_array);

  // API for ART test
  void Test();
};



class ShmHeader;
class ShmFreeNode;

class BaseSegmentManager {
  
protected:

  static BaseSegmentManager *instance;

  ShmSegmentData *segmentData;

  BaseSegmentManager();
  virtual ~BaseSegmentManager() { }
  
  unsigned32 NumSegments() const { return segmentData->NumKeys(); }
  unsigned32 MaxSegments() const { return ShmSegmentData::MAX_NUM_SEGMENTS; }
  
  // remember key 0 is not used, so we have actually mapped 1 less than NumSegments()
  unsigned32 NumSegmentsMapped() const { return NumSegments() - 1; }

  static void MakeInstance();

public:
  friend class sm_chrptr;
  friend class shmptr;
  friend class ShmFreeManager;
  friend class ShmFreeNode;
  friend class ShmFreeNodeList;
  friend class ShmMasterFreeList;
  friend class BaseFreeManager;

  static BaseSegmentManager* Instance()
  {
    if (instance == NULL)
      MakeInstance();

    return instance;
  }

  static bool IsValid() { return instance; }

  // This API will check if a key is mapped or not yet
  // If it isn't, it'll call MapAll to map it and any other missing segments.
  // It does nothing for virtual memory, so defined here as empty but virtual.
  virtual void CheckMapped(unsigned32) {}

  static void DeleteInstance();
  
  virtual void MapAll(bool force = false) = 0;

  unsigned32 SegmentSize() const { return segmentData->SegmentSize(); }

  unsigned32 NumSegmentsRemaining() const { return MaxSegments() - NumSegments(); }

  virtual void *dref(ShmSegmentKey key, ShmSegmentOffset offset) = 0;
  
  virtual bool Locate(const void *ptr, ShmSegmentKey &key, ShmSegmentOffset &offset) const = 0;

  virtual ShmSegmentOffset CalcOffset(ShmSegmentKey key, const void *ptr) const = 0;
  
  virtual ShmFreeNode* Allocate() { return NULL; }

  // API for printing/accessing stats from the shmptr/SharedMemory classes
  unsigned32 TotalMemoryMapped() const
  {
    return NumSegmentsMapped() * SegmentSize();
  }

  void PrintStats(EV_RefString *out = NULL) const;

  virtual unsigned32 BlockHeaderSize() const = 0;

  // API for ART test
  void Test();
};



class ShmSegmentManager : public BaseSegmentManager
{
private:
  ShmHeader* segmentStart[ShmSegmentData::MAX_NUM_SEGMENTS];
  ::byte* segmentEnd[ShmSegmentData::MAX_NUM_SEGMENTS];

  friend class ShmSegmentIterator;

public:
  
  ShmSegmentManager();
  virtual ~ShmSegmentManager() { }

  virtual void CheckMapped(unsigned32 key)
  {
    if (segmentStart[key] == NULL)
      MapAll();
  }
  
  virtual void MapAll(bool force = false);

  virtual void *dref(ShmSegmentKey key, ShmSegmentOffset offset);
  
  virtual bool Locate(const void *ptr, ShmSegmentKey &key, ShmSegmentOffset &offset) const;

  // this function does NO bounds checking and should ONLY be called when it is known
  // that the ptr is in the segment of the given key
  virtual ShmSegmentOffset CalcOffset(ShmSegmentKey key, const void *ptr) const;

  virtual ShmFreeNode* Allocate();

  virtual unsigned32 BlockHeaderSize() const { return ShmHeaderSize(); }

  static unsigned32 ShmHeaderSize()  { return sizeof( ShmHeader ); }

  // this internal version of dref is so the dref entry points in debug features
  // can do the dref if they need to (otherwise they end up in an infinite loop)
  void *internal_dref(ShmSegmentKey key, ShmSegmentOffset offset);
};



inline void *ShmSegmentManager::internal_dref(ShmSegmentKey key, ShmSegmentOffset offset)
{
  return ((::byte*)segmentStart[key]) + offset;
}


inline void *ShmSegmentManager::dref(ShmSegmentKey key, ShmSegmentOffset offset)
{
  return internal_dref(key, offset);
}


inline
ShmSegmentOffset ShmSegmentManager::CalcOffset(ShmSegmentKey key, const void *ptr) const
{
  return (::byte*)ptr - (::byte*)segmentStart[key];
}




class ShmSegmentIterator
{
private:
  ShmSegmentManager *segmentMgr;
  int segmentIndex;
  
public:
  ShmSegmentIterator(ShmSegmentManager *mgr)
    : segmentMgr(mgr),
      segmentIndex(1)  // index starts at 1 because there is no segment 0
  {
    mgr->MapAll(); // make sure the segments are mapped
  }
  
  ~ShmSegmentIterator() {}

  ShmHeader* Segment(int index)
  {
    if (index < ShmSegmentData::MAX_NUM_SEGMENTS)
      return segmentMgr->segmentStart[index];
    else
      return NULL;
  }
  
  ShmHeader* Segment() { return Segment(segmentIndex); }

  void operator++() { segmentIndex++; }

  void Reset() { segmentIndex = 1; }

  int GetSegmentNumber() const { return segmentIndex; }
};


class ShmBlockIterator
{
public: 
  enum BlockType { FreeBlocks, AllocatedBlocks, AllBlocks };

private:
  ShmSegmentIterator segIter;
  BlockType whichBlocks;
  int whichSegment;
  int nextSegment;
  ShmHeader *block;

  void setupFirstBlock();
  bool blockMatchesType();
  
public:

  // if whichSegment == 0, iterate all segments
  // if whichSegment < 0, iterate no segments (may use this internally)
  // if whichSegment > 0, iterate only that segment
  ShmBlockIterator(ShmSegmentManager *mgr, BlockType whichB = AllBlocks, int whichS = 0)
    : segIter(mgr), whichBlocks(whichB), whichSegment(whichS),
      nextSegment(whichS), block(NULL)
  { setupFirstBlock(); }

  ~ShmBlockIterator() {}

  ShmHeader* Block() { return block; }
  
  void operator++();

  void Reset() { nextSegment = whichSegment; segIter.Reset(); setupFirstBlock(); }

  int GetSegmentNumber() const { return segIter.GetSegmentNumber(); }
};

#endif



