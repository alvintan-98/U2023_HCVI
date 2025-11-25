//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmptrHashTable.hxx
// Created: Feb 08, 2005
// Description:
//   These classes provide the ability to keep a hash table of information using a
// shmptr as the key. The hash table implementation is a simplistic approach that
// uses the shmptr key and offset to compute an index into the hash table. Only the
// first half of the offset is used to reduce table size to something reasonable, and
// all collisions at that partial offset are then contained in a linked list at that
// index. There are at present two users of this hash table...
//
// The first is the ShmptrDebugInfoTable, which is used to store the debug info for
// arrays when the array is constructed, so that the information can be retrieved
// when the array is allocated or resized. In this case the shmptr used as the key is
// the address of the shmptr that points to the array's data storage in shared memory. 
// Hence, the array itself must also be in shared memory (otherwise the address of
// its shmptr will not itself be a valid shmptr). For those that are not, we simply
// cannot track their allocations using debug info.
//
// The second user is the AllocTrace feature. This feature provides the ability to 
// trace all allocs/reallocs/frees/etc and replay them in an isolated executable for
// debug and analysis. At replay time, this feature needs a way to store and retrieve
// information by shmptr addresses during its data preprocessing stage.
//
// Both of these users maintain their own cache of nodes that hold the information
// they care about, and the hash table merely stores an index into their table for
// a respective shmptr key. However, these information nodes must derive from
// the common ShmptrHashTableNode below. Even though the hash table is not actually
// storing these nodes (as the hashed data), it does use and manipulate the
// information in the nodes at insertion/lookup time.
//

#ifndef SHMPTRHASHTABLE_HXX
#define SHMPTRHASHTABLE_HXX

#include "../ShmSegmentManager.hxx"


class ShmptrHashTableNode {
private:
  shmptr ptr;
  int next;

public:
  ShmptrHashTableNode() : ptr(), next(-1) { }
  
  int Next() const { return next; }
  void Next(unsigned32 n) { next = n; }

  bool IsMatch(const shmptr &p) { return ptr == p; }
  bool IsMatch(ShmSegmentKey key, ShmSegmentOffset off) const
  {
    shmptr tmp;
    tmp.Set(key, off);
    return (ptr == tmp);
  }

  void Set(const shmptr &p) { ptr = p; }
  void Set(ShmSegmentKey key, ShmSegmentOffset off) { ptr.Set(key, off); }
  void SetEmpty() { ptr.SetNull(); next = -1; }

  bool IsEmpty() const { return ptr.IsNull(); }
};




class ShmptrHashTable {
private:
  enum TableSizes {
    MAX_NUM_SEGMENTS = ShmSegmentData::MAX_NUM_SEGMENTS,
    OFFSET_HALF = 4096
  };

  //
  // The user of this table keeps a nodeCache that contains the info they are storing 
  // for the shmptr which is used as a key into this hash table. 
  //
  // The shmptr hash table below is a two dimensional array  --  the first dimension
  // is indexed by the shmptr's segment key. Then, for each segment (the second
  // dimension), we have an array of 4096 which is indexed by the first 12 bits of
  // the shmptr's offset. 
  //
  // For an entry in the table say at hashTable[keyIndex][offsetIndex], we then need a
  // linked list for all the shmptrs whose key is keyIndex, and whose first half of
  // its offset (12 bits) is offsetIndex. 
  // Hence, the value at hashTable[keyIndex][offsetIndex] is the index into the
  // nodeCache of the head of this list. And each node in the cache contains the
  // index of the next node in the list.
  //

  int hashTable[MAX_NUM_SEGMENTS][OFFSET_HALF];

public:
  ShmptrHashTable() 
  { 
    for (int i = 0; i < MAX_NUM_SEGMENTS; i++)
      for (int j = 0; j < OFFSET_HALF; j++)
        hashTable[i][j] = -1;
  }

  void Insert(const shmptr &ptr, ShmptrHashTableNode &cacheNode, int cacheIndex)
  {
    unsigned32 key = (((unsigned32&)ptr) & 0xFF000000) >> 24;
    unsigned32 offset = (((unsigned32&)ptr) & 0x00FFFFFF);
    Insert(key, offset, cacheNode, cacheIndex);
  }

  void Insert(ShmSegmentKey key, ShmSegmentOffset off,
              ShmptrHashTableNode &cacheNode, int cacheIndex)
  {
    unsigned32 offsetMSB = off >> 12;

    int listHead = hashTable[key][offsetMSB];

    // if this is the first node in the list, then listHead is -1
    // either way we want to set the next pointer to that value
    cacheNode.Next(listHead);
      
    hashTable[key][offsetMSB] = cacheIndex;
  }

  int GetHead(const shmptr &ptr)
  {
    unsigned32 key = (((unsigned32&)ptr) & 0xFF000000) >> 24;
    unsigned32 offset = (((unsigned32&)ptr) & 0x00FFFFFF);
    return GetHead(key, offset);
  }

  int GetHead(ShmSegmentKey key, ShmSegmentOffset off)
  {
    unsigned32 offsetMSB = off >> 12;
    return hashTable[key][offsetMSB];
  }

  void Remove(const shmptr &ptr, ShmptrHashTableNode &node, int nodeIndex, 
              ShmptrHashTableNode &prevNode)
  {
    unsigned32 key = (((unsigned32&)ptr) & 0xFF000000) >> 24;
    unsigned32 offset = (((unsigned32&)ptr) & 0x00FFFFFF);
    Remove(key, offset, node, nodeIndex, prevNode);
  }

  void Remove(ShmSegmentKey key, ShmSegmentOffset off, 
              ShmptrHashTableNode &node, int nodeIndex, ShmptrHashTableNode &prevNode);


  // add this so ShmDebugInfoTable can malloc space in shared memory for this
  void* operator new(size_t, void *my_pointer) { return my_pointer; }
};

#endif

