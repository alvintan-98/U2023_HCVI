//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmDebugInfoTable.cxx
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

#include "DbgManagers.hxx"
#include "DebugInfo.hxx"


////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                       class ShmptrHashTable
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
void ShmptrHashTable::Remove(ShmSegmentKey key, ShmSegmentOffset off, 
                             ShmptrHashTableNode &node, int nodeIndex, 
                             ShmptrHashTableNode &prevNode)
{
  unsigned32 offsetMSB = off >> 12;
  int listHead = hashTable[key][offsetMSB];

  if (nodeIndex == listHead)
    hashTable[key][offsetMSB] = node.Next();
  else
    prevNode.Next(node.Next());

  node.SetEmpty();
}




////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                       class ShmDebugInfoRegistration
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

void ShmDebugInfoRegistration::Set(ShmSegmentKey key, ShmSegmentOffset off,
                                   const ev_ShmDebugInfo &info)
{
  ShmptrHashTableNode::Set(key, off);

  line = info.GetLineNumber();
  objectType = info.GetObjectType();
  
  const char *fname = info.GetFileName();
  if (fname && *fname)
    fileNameIndex = DbgManagerData::Instance()->AddFileName(fname);
  else 
    fileNameIndex = -1;
  
  const char *oname = info.GetObjectName();
  if (oname && *oname) {
    // don't need to copy this - the object name is in shared memory so just
    // point to the same place
    shmptr namePtr((void*)oname);
    objectName = sm_chrptr(namePtr);
  }
  else 
    objectName.SetNull();
}


void ShmDebugInfoRegistration::SetDebugInfo(ev_ShmDebugInfo &info)
{
  info.Set(DbgManagerData::Instance()->GetFileName(fileNameIndex),
           line, objectType, objectName.GetString());
}
                                           



////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                       class ShmDebugInfoTable
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

ShmDebugInfoTable* ShmDebugInfoTable::instance = NULL;

void ShmDebugInfoTable::SetInstance()
{
  instance = &(DbgManagerData::Instance()->InfoTable());
}

unsigned32 ShmDebugInfoTable::ComputeMaxCacheSize()
{
  // I don't have access to the exact footer size from here. If it only contains the
  // ShmDebugInfo then it is sizeof(ShmDebugInfoStorage).  Just allow a healthy
  // cushion and that should be fine.
  unsigned32 cushion = (sizeof(ShmHeader) + sizeof(ShmDebugInfoStorage))  * 10;

  // I also need to add the block align size to the cushion so that when it rounds up
  // we still fit in the segment.  I don't have access to that either, but right now
  // the largest allignment size is 256, so use that
  cushion = cushion + 256;
  
  unsigned32 segSize = EV_SharedMemory::SegmentSize();

  unsigned32 maxCache = (segSize-cushion)/sizeof(ShmDebugInfoRegistration);

  return maxCache;
}


void ShmDebugInfoTable::CacheSize(unsigned32 sz)
{
  // Don't let the cache size be set bigger than what will fit in a segment
  if (sz <= ComputeMaxCacheSize())
    cacheSize = sz;
}


ShmDebugInfoTable::ShmDebugInfoTable()
  : numCaches(0), cacheSize(ComputeMaxCacheSize()),
    nextCacheIndex(0), cacheOverflow(0), numEmptySlots(0), infoTables(BASE_SHMINFO, 1, 0)
{
  // Note: I only set the step size of nodeCache above to 1 because as written 
  // this code will not exceed cacheSize entries.
  //
  // Also, it is important NOT to presize the nodeCache array at construction time
  // because this table is a member variable of DbgManagerData. If the array were to
  // be presized here, then shared memory would be allocated from within the
  // DbgManagerData constructor. But that means we could find ourselves in debug
  // feature entry points trying to access data in DbgManagerData before it is
  // finished contructing - that would be very bad.
}


bool ShmDebugInfoTable::AddNewCache()
{
  if ((numCaches+1) == MAX_CACHES)
    return false;
  
  // Initialize a new nodeCache.
  // Note that the ObjectArray itself (the NodeCache) is in the debug shared memory
  // segment, but the storage of its internal array is shared memory. It is important
  // for the ObjectArray to not be in the general shared memory pool so that the
  // shmptr that points to its internal array is not itself in shared memory -- if it
  // were we would try and store its info in our table and end up in an infinite
  // recursion here when trying to allocate it's internal array.
  nodeCaches[numCaches].PreSize(cacheSize - 1);
  
  // Make the hash table for the new cache -- first malloc the space and then
  // pass it to its overloaded new so the constructor gets called
  ShmP<ShmptrHashTable> newPtr;
  newPtr.malloc(sizeof(ShmptrHashTable), BASE_SHMINFO);
  new(newPtr.dref()) ShmptrHashTable();

  infoTables[numCaches] = newPtr;

  numCaches++;

  return true;
}


void ShmDebugInfoTable::AddDebugInfo(const shmptr &ptr, const ev_ShmDebugInfo &info)
{
  totalInserts++;
  
  ShmSegmentKey ptrKey = 0;
  ShmSegmentOffset ptrOffset = 0;
  if (!ShmSegmentManager::Instance()->Locate(&ptr, ptrKey, ptrOffset)) {
    // if the shmptr passed in is not in shared memory then we can't store this info
    totalNotInShmem++;
    return;
  }

  if (numCaches == 0)
    if (!AddNewCache())
      // failed to make a new cache
      return;
  
  int tableIndex = numCaches - 1;
  NodeCache *nodeCache = &nodeCaches[tableIndex];
  
  // fill out each cache until we max it
  // if the last cache is full, use any empty slots first
  // make a new one if there are no empty slots
  int cacheIndex = nextCacheIndex++;
  if (cacheIndex >= cacheSize) {
    if (false /*numEmptySlots > 0*/) {
      // look for an empty slot
      // diana, 9/2007 I DISABLED THIS
      // for spr109565, the CornerStone leak I made this cache dynamically grow
      // in regular shared memory, so I had about 25, 14MB segments full of cache
      // and looking for an empty slot was so timeconsuming that the program needed
      // about 2 days to load. As a percentage of the total cache, the number of
      // empty slots was relatively small -- ~150,000 empty in total of 6MB slots
      // if we ever need to revive this, then need to keep track of which segment the
      // empty slots are in so we don't look through the ones that have no empties
      cacheIndex = -1;
      for (int t = 0; t < numCaches && cacheIndex == -1; t++) {
        nodeCache = &nodeCaches[t];
        for (int i = 0; i < cacheSize && cacheIndex == -1; i++)
          if ((*nodeCache)[i].IsEmpty()) {
            tableIndex = t;
            cacheIndex = i;
            numEmptySlots--;
          }
      }
    }
    else {
      if (AddNewCache()) {
        tableIndex = numCaches - 1;
        nodeCache = &nodeCaches[tableIndex-1];
        cacheIndex = 0;
        nextCacheIndex = 1;
      }
      else
        cacheIndex = -1;
    }
  }

  if (cacheIndex == -1) {
    // when I was using a single fixed size cache, this was our indicator that the
    // cache was not big enough - now this should not happen - if it does I still want
    // to know so it can be debugged - we put this in the report
    cacheOverflow++;
  }
  else {
    (*nodeCache)[cacheIndex].Set(ptrKey, ptrOffset, info);
    
    infoTables[tableIndex]->Insert(ptrKey, ptrOffset, (*nodeCache)[cacheIndex],
                                   cacheIndex);
  }
}


const ev_ShmDebugInfo& ShmDebugInfoTable::FindDebugInfo(const shmptr &ptr,
                                                        bool remove)
{
  static ev_ShmDebugInfo debugInfo;
  
  ShmSegmentKey ptrKey = 0;
  ShmSegmentOffset ptrOffset = 0;
  if (!ShmSegmentManager::Instance()->Locate(&ptr, ptrKey, ptrOffset)) {
    // the shmptr passed in is not in shared memory 
    // so there's no way we stored info for it
    return ev_ShmDebugInfo::NIL;
  }

  NodeCache *nodeCache = NULL;
  int foundIndex = -1;
  int prevIndex = -1;
  int tableIndex = -1;
  for (int i = 0; i < numCaches && tableIndex == -1; i++) {
    ShmptrHashTable *infoTable = infoTables[i].dref();
    nodeCache = &nodeCaches[i];
    int listHead = infoTable->GetHead(ptrKey, ptrOffset);
    if (listHead != -1) {
      for (int next = listHead; next != -1;
           prevIndex = next, next = (*nodeCache)[next].Next())
        if ((*nodeCache)[next].IsMatch(ptrKey, ptrOffset)) {
          foundIndex = next;
          tableIndex = i;
          break;
        }
    }
  }
  
  if (foundIndex >= 0) {
    if (remove) {
      infoTables[tableIndex]->Remove(ptrKey, ptrOffset, (*nodeCache)[foundIndex],
                                     foundIndex, (*nodeCache)[prevIndex]);

      if (foundIndex == (nextCacheIndex - 1))
        nextCacheIndex--;
      else
        // this is so if we reach the end of the cache, we know we have some
        // empty ones in there somewhere to go and look for
        numEmptySlots++;
    }

    (*nodeCache)[foundIndex].SetDebugInfo(debugInfo);
    return debugInfo;
  }
  
  // couldn't find the info 
  return ev_ShmDebugInfo::NIL;
}




////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//                       class ShmNameHashTable
//
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

ShmNameHashTable::ShmNameHashTable(unsigned32 size, unsigned32 nameLen)
  : tableSize(size), maxNameLen(nameLen), nameStringSize(nameLen+1), numCollisions(0)
{
  // Note: the code that use to be here to malloc the table was moved to AddName
  // It is important NOT to presize the name table at construction time because
  // ShmNameHashTable is a member variable of DbgManagerData. If the table were to
  // be presized here, then shared memory would be allocated from within the
  // DbgManagerData constructor. But that means we could find ourselves in debug
  // feature entry points trying to access data in DbgManagerData before it is
  // finished contructing - that would be very bad.

}


const char* ShmNameHashTable::GetName(int index) const
{
  const char* name = NULL;

  if (index >= 0 && index < tableSize)
    name = (char*)(Table() + (index * nameStringSize));

  return name;
}


// add name to table, return its index
int ShmNameHashTable::AddName(const char *name)
{
  if (name == NULL  || *name == '\0') return -1;

  // if this is the first entry, malloc the table
  // I am intentionally passing NIL info here... if the info has a filename, then the
  // malloc will try to add the filename to this table which is not really here yet
  if (tablePtr.IsNull()) {
    tablePtr.malloc(tableSize * nameStringSize, ev_ShmDebugInfo::NIL);
    memset(tablePtr.dref(), 0, tableSize * nameStringSize);
  }
  
  unsigned32 hashKey = 0;
  int len = strlen(name);

  // add up all the characters in the name and mod it with the size of the table
  for(int i = 0; i < len; i++)
    hashKey += (unsigned32)name[i];
  hashKey = hashKey % tableSize;

  int index = -1;
  int firstKey = hashKey;
  while (index == -1) {
    char *tableEntry = (char*)(Table() + (hashKey * nameStringSize));
    if (*tableEntry == '\0') {
      index = hashKey;
      if (len < maxNameLen)
        strcpy(tableEntry, name);
      else {
        strncpy(tableEntry, name, maxNameLen);
        tableEntry[maxNameLen] = '\0';
      }
    }
    else if (strncmp(tableEntry, name, maxNameLen) == 0) {
      index = hashKey;
    }
    else {
      // just keep looking for an empty slot
      hashKey++;
      if (hashKey == tableSize) hashKey = 0;

      // this is so I can get some idea if I should rework this algorithm
      numCollisions++;
      
      // if we're back where we started, we didn't find it and there's no empty slots
      if (hashKey == firstKey)
        break;
    }
  }

  EV_ASSERT0(index != -1, "ShmNameHashTable is out of empty slots!!");

  return index;
}

  

