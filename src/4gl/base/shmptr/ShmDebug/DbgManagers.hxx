//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: DbgManagers.hxx
// Created: Aug 30, 2004
// Description:
//   This file contains the debug version of the subclasses for the shared memory
//   segment and free managers. ShmMakeInstances.cxx (one directory up) will make these
//   debug versions of the managers whenever any debug options were initialized in the
//   setup file. In addition, the DbgManagerData class is used to hold data and
//   control information that the debug features need to share between processes. 
//   The shared memory data segment will add an instance of DbgManagerData to its
//   segment whenever debug options are initialized.
//

#ifndef DBGMANAGERS_HXX
#define DBGMANAGERS_HXX

#include "../ShmData.hxx"
#include "ShmDebugInfoTable.hxx"
#include "ShmTraceRecords.hxx"

class DbgFreeManager;

class DbgManagerData
{
private:
  // data for AllocCounters
  unsigned32 drefCount;
  unsigned32 allocCount;
  unsigned32 reallocCount;
  unsigned32 reallocInPlaceCount;
  unsigned32 freeCount;
  unsigned32 splitCount;
  unsigned32 mergeCount;
  unsigned32 numFreeBlocks[ShmFreeList::NUM_BLOCK_SIZES];
  unsigned32 numFreeListInserts[ShmFreeList::NUM_BLOCK_SIZES];
  unsigned32 numFreeListRemoves[ShmFreeList::NUM_BLOCK_SIZES];
  unsigned32 maxFreeListEntries[ShmFreeList::NUM_BLOCK_SIZES];

  // data for AllocTrace
  bool allocTraceOn;
  ShmFlushableBuffer<AllocTraceRecord> allocTraceTable;

  // data for FreeListTrace
  ShmFlushableBuffer<FreeListTraceRecord> freeListTraceTable;
  
  // data for RequestedSize/InternalFrag
  unsigned32 totalRequestedSize;
  bool reqSizeRealFooter;
  
  // data for DebugInfo
  // NOTE: at one point it was important for this data to be last because it
  // allocates data in our regular shared memory and there was some dependencies
  // between the construction of DbgManagerData and ShmDebugFeature entry
  // points. This dependency was eliminated by postponing the shared memory
  // allocation used by the tables below until the first time something is added to
  // these tables instead of when the table is constructed.
  int debugInfoCounter;
  ShmDebugInfoTable infoTable;
  ShmNameHashTable fileNameTable;
  

  // data for Allocation PStack
  bool allocPStackOn;
  bool allocPStackFirstRun;
  bool allocPStackKey[ShmSegmentData::MAX_NUM_SEGMENTS];
  char allocPStackPath[PATH_MAX];

  // this is a friend because it is the only class allowed to call our overloaded new
  // and our constructor
  friend class ShmData;
  DbgManagerData();
  void* operator new(size_t, void *addr) { return addr; }

  // not implemented to ensure that it cannot be called
  void* operator new(size_t);

  static DbgManagerData* instance;
  
  bool isWithinAllocPStackKeys( int t_index ) const
      { return(( 0 <= t_index ) &&
               ( t_index < ShmSegmentData::MAX_NUM_SEGMENTS )); }

public:
  
  ~DbgManagerData();

  static DbgManagerData* Instance()
  {
    if (instance == NULL)
      instance = ShmData::DebugManagerData();
    return instance;
  }

  static void DeleteInstance()
  {
    // delete our instance, set the instance pointer to null
    // tell our other instances to do the same
    delete instance;
    instance = NULL;
    ShmDebugInfoTable::DeleteInstance();
  }
  
  // accessors for AllocCounters data
  unsigned32 DrefCount() const { return drefCount; }
  unsigned32 AllocCount() const { return allocCount; }
  unsigned32 ReallocCount() const { return reallocCount; }
  unsigned32 ReallocInPlaceCount() const { return reallocInPlaceCount; }
  unsigned32 FreeCount() const { return freeCount; }
  unsigned32 SplitCount() const { return splitCount; }
  unsigned32 MergeCount() const { return mergeCount; }
  void IncDrefCount() { drefCount++; }
  void IncAllocCount() { allocCount++; }
  void IncReallocCount() { reallocCount++; }
  void IncReallocInPlaceCount() { reallocInPlaceCount++; }
  void IncFreeCount() { freeCount++; }
  void IncSplitCount() { splitCount++; }
  void IncMergeCount() { mergeCount++; }

  void UpdateFreeListCounts(const DbgFreeManager *freeManager);
  unsigned32 NumFreeListInserts(ShmFreeList::BlockSize whichList)
  { return (whichList < ShmFreeList::NUM_BLOCK_SIZES ?
            numFreeListInserts[whichList] : 0); }
  
  unsigned32 NumFreeListRemoves(ShmFreeList::BlockSize whichList)
  { return (whichList < ShmFreeList::NUM_BLOCK_SIZES ?
            numFreeListRemoves[whichList] : 0); }
  
  unsigned32 MaxFreeListEntries(ShmFreeList::BlockSize whichList)
  { return (whichList < ShmFreeList::NUM_BLOCK_SIZES ?
            maxFreeListEntries[whichList] : 0); }
  
  // accessors for AllocTrace data
  bool AllocTraceIsOn() const { return allocTraceOn; }
  void SetAllocTraceOn() { allocTraceOn = true; }
  void SetAllocTraceOff() { allocTraceOn = false; }
  void AddAllocTraceData(const AllocTraceRecord &rec) { allocTraceTable.AddEntry(rec); }
  const char* FlushAllocTraceTable() { return allocTraceTable.FlushBuffer(); }
  
  // accessors for FreeListTrace data
  void AddFreeListTraceData(const FreeListTraceRecord &rec)
  { freeListTraceTable.AddEntry(rec); }
  
  const char* FlushFreeListTraceTable()
  { return freeListTraceTable.FlushBuffer(); }

  // data for RequestedSize/InternalFrag
  unsigned32 TotalRequestedSize() { return totalRequestedSize; }
  void TotalRequestedSizePlus(unsigned32 size) { totalRequestedSize += size; }
  void TotalRequestedSizeMinus(unsigned32 size) { totalRequestedSize -= size; }
  void ReqSizeUseRealFooter() { reqSizeRealFooter = true; }
  bool ReqSizeHasRealFooter() const { return reqSizeRealFooter; }
  
  // accessors for DebugInfo data
  int DebugInfoCounter() const { return debugInfoCounter; }
  int IncrementDebugInfoCounter() { return ++debugInfoCounter; }
  ShmDebugInfoTable& InfoTable() { return infoTable; }
  int AddFileName(const char *name) { return fileNameTable.AddName(name); }
  const char* GetFileName(int index) const { return fileNameTable.GetName(index); }
  unsigned32 NumFileNameCollisions() const { return fileNameTable.GetNumCollisions(); }

  // accessors for AllocPStack data
  bool isAllocPStackKeySet( int t_index ) const
      { return( isWithinAllocPStackKeys( t_index ) ? allocPStackKey[t_index] : false ); }

  void setAllocPStackKeyOn( int t_index )
      { if( isWithinAllocPStackKeys( t_index )) allocPStackKey[t_index] = true; }

  void setAllocPStackKeyOff( int t_index )
      { if( isWithinAllocPStackKeys( t_index )) allocPStackKey[t_index] = false; }

  void resetAllocPStackAllKey( void ) { memset( allocPStackKey, 0, sizeof( allocPStackKey )); }
  void resetAllocPStackAll( void )
      {
         setAllocPStackFirstRunOff();
         resetAllocPStackAllKey();
         resetAllocPStackPath();
      }

  bool isAllocPStackFirstRun( void ) const { return allocPStackFirstRun; }
  void setAllocPStackFirstRunOn( void ) { allocPStackFirstRun = true; }
  void setAllocPStackFirstRunOff( void ) { allocPStackFirstRun = false; }

  bool isAllocPStackPathGiven( void ) const
      { return( allocPStackPath && allocPStackPath[0] ); }
      
  void setAllocPStackPath( const char* t_path );
  const char* getAllocPStackPath( void ) const { return allocPStackPath; }
  void resetAllocPStackPath( void )   { memset( allocPStackPath, 0, sizeof( allocPStackPath )); }

  bool isAllocPStackOn( void ) const { return allocPStackOn; }
  void setAllocPStackOn( void )      { allocPStackOn = true; }
  void setAllocPStackOff( void )     { allocPStackOn = false; }
};



class DbgSegmentManager : public ShmSegmentManager {
public:
  DbgSegmentManager();
  
  virtual ~DbgSegmentManager() { DbgManagerData::DeleteInstance(); }

  virtual void *dref(ShmSegmentKey key, ShmSegmentOffset offset);
};



class DbgFreeManager : public ShmFreeManager {
protected:
  virtual unsigned32 GetFooterSize() const;

public:
  DbgFreeManager();
  virtual ~DbgFreeManager() {}

  virtual void* ReallocateBlock(shmptr&, int newSize,
                                const ev_ShmDebugInfo &debugInfo);
  virtual void* AllocateBlock(shmptr&, int requestedSize,
                              const ev_ShmDebugInfo &debugInfo);
  virtual void ReleaseBlock(ShmHeader*, bool calledForSplit = false);
  virtual unsigned32 BlockSize(const ShmHeader *hdr) const;
};

#endif



