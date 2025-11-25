//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmDebugInfoTable.hxx
// Created: Nov 10, 2004
// Description:
//   ShmDebugInfoTable is used to store the debug info for arrays. Arrays are passed
//   their debug info when they are constructed, but need to reference it when they
//   allocate their array of data. ShmDebugInfoTable is a rudimentary hash table. The
//   key we use to store and retrieve a specific array's debug info is the shared
//   memory address of the shmptr member variable in the array (NOT the address
//   pointed to by this shmptr, but its own shared memory address). Hence it is
//   important to note that we cannot store any info for arrays that are not
//   themselves in shared memory. 
//

#ifndef SHMDEBUGINFOTABLE_HXX
#define SHMDEBUGINFOTABLE_HXX

#include "ShmptrHashTable.hxx"
#include <sm_chrptr.hxx>
#include <ObjectArray.hxx>


// The ShmDebugInfoTable below contains an array of these
class ShmDebugInfoRegistration : public ShmptrHashTableNode {
private:
  int fileNameIndex;
  int line;
  sm_chrptr objectName;
  ev_type objectType;
  
public:
  ShmDebugInfoRegistration()
    : ShmptrHashTableNode(), fileNameIndex(-1), line(-1),
      objectName(), objectType(EV_NOTHING) {}
  
  void Set(ShmSegmentKey, ShmSegmentOffset, const ev_ShmDebugInfo &info);

  // Set the debug info passed in with the info stored in this registration object
  void SetDebugInfo(ev_ShmDebugInfo &);

  // tasatrya, SPR158552, 7/3/2015
  // ObjectArray needs for compilation
  int destroy( void ){ return 0; }
};



class ShmDebugInfoTable {
private:
  // the cache array is in regular shared memory -- did this to help keep size of
  // ShmData segment small enough to fit in one segment
  // diana, 8/2007 -- this is not nearly big enough to store all the array data in
  // large programs, and that is where we are usually trying to debug memory leaks
  // so I changed this to be an array of arrays (not a 2d array, because I will need
  // each array to be in its own segment) -- it grows as needed
  typedef ObjectArray<ShmDebugInfoRegistration> NodeCache;

  enum MaxCaches { MAX_CACHES = 50 };
  NodeCache nodeCaches[MAX_CACHES];
  int numCaches;
  
  unsigned32 cacheSize;      // this is the size of each of the infoTables in the array
  
  unsigned32 nextCacheIndex; // this is the index into the current table

  unsigned32 cacheOverflow; // keep track if we run out of cache so can report how much

  unsigned32 numEmptySlots; // total number of empty slots in all of the tables

  unsigned32 totalInserts;
  unsigned32 totalNotInShmem;
  
  // this is our hash table - its key is an shmptr, and its value is an index into
  // our node cache
  // diana, 8/2007 -- Also now an array of tables to support the array of nodeCaches
  // Use to be this:   ShmptrHashTable infoTable;
  Shm1D<ShmptrHashTable> infoTables;

  // only the debug manager data should have an instance of this class
  friend class DbgManagerData;
  ShmDebugInfoTable();

  static ShmDebugInfoTable *instance;
  static void SetInstance();

  bool AddNewCache();
  
public:
  static ShmDebugInfoTable* Instance(bool makeInstance = true)
  {
    if (instance == NULL  &&  makeInstance) SetInstance();
    return instance;
  }

  static void DeleteInstance()
  {
    // this object lives in the DbgManagerData class - the instance just points to it
    // so all we need to do here is set the instance pointer to NULL
    instance = NULL;
  }

  unsigned32 CacheOverflow() const { return cacheOverflow; }
  unsigned32 NumEmptySlots() const { return numEmptySlots; }
  unsigned32 TotalInsertsRequested() const { return totalInserts; }
  unsigned32 TotalNotInShmem() const { return totalNotInShmem; }
  unsigned32 TotalInfoPresentlyStored() const
  { return (cacheSize * (numCaches - 1)) - numEmptySlots + nextCacheIndex; }
  
  void AddDebugInfo(const shmptr&, const ev_ShmDebugInfo&);
  const ev_ShmDebugInfo& FindDebugInfo(const shmptr&, bool remove = false);

  unsigned32 CacheSize() { return cacheSize; }
  void CacheSize(unsigned32 sz);

  int NumCacheTables() { return numCaches; }
  
  static unsigned32 ComputeMaxCacheSize();
};



//
// This is a hash table of file names. It is used by ShmDebugInfoRegistration node
// above as well as by the ShmDebugInfoStorage node. We use this so that we only have
// one copy of any given filename in shared memory - that way each registration node
// and each storage node doesn't have their own copy. 
//
class ShmNameHashTable : public BaseSharedObject {

private:
  unsigned32 tableSize;
  unsigned32 maxNameLen;
  unsigned32 nameStringSize;
  unsigned32 numCollisions; // for statistics
  
  shmptr tablePtr;   // points to:   char table[tableSize][maxNameLen+1]

  char *Table() const { return (char*)tablePtr.dref(); }
  
public:

  ShmNameHashTable(unsigned32 size = 30000, unsigned32 nameLen = 50);

  // add name to table, return its index
  int AddName(const char*);

  const char* GetName(int index) const;

  unsigned32 GetNumCollisions() const { return numCollisions; }
};

#endif


