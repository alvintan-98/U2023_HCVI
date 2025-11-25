// Generic Expanding Hash Table Module
// rrvt 6/24/02

// Use this module to create hash tables with real content.


#include "blkHashTable.hxx"
#include <stdio.h>


struct Characteristic {
unsigned maxEntries;
unsigned threshold;
};


static Characteristic characteristics[] = {
                                    {   0,    0}, {   3,    2}, {   7,    3}, {  13,    7}, 
                                    { 31,    18}, {  61,   36}, { 127,   76}, { 251,  150}, 
                                    {509,   305}, {1021,  612}, {2039, 1223}, {4093, 2455}, 
                                    {8191, 4914}
                                    };


BlkHashTable::BlkHashTable() 
              {maxEntries = noEntries = threshold = 0; table = 0; index = 0;}



bool BlkHashTable::find(HashNode& target, HashNode*& rslt) {
unsigned  i;
HashNode* node;

  if (maxEntries) {

    i = hash(target.blk, target.descriptor);

    for (node = table[i]; node; node = table[i = (i + 1) % maxEntries])
                                             if (*node == target) {rslt= node; return true;}
    }

  return false;
  }



// Insert node into table with name given.
//   node -- must be a pointer to a "new" (i.e. heap allocated) entity based on a class
//           derived from BlkHashTable.  The node is linked into the hash table and 
//           therefore must not be released by the user!
//   name -- The name is copied into the sym node for the user upon insertion

bool BlkHashTable::insert(HashNode* nd) {
unsigned  i;
HashNode* node;

  if (noEntries >= threshold) expandTable();

  i = hash(nd->blk, nd->descriptor);

  for (node = table[i]; node; node = table[i = (i + 1) % maxEntries]) 
                                                             if (*node == *nd) return false;
  table[i] = nd; noEntries++; 
  
  return true;
  }



bool operator==(HashNode& lhs, HashNode& rhs) {
unsigned  i;
unsigned  n;
unsigned* p;
unsigned* q;

  if (lhs.descriptor  != rhs.descriptor)  return false;
  if (lhs.blk.crc     != rhs.blk.crc)     return false;
  if (lhs.blk.noWords != rhs.blk.noWords) return false;
  if (lhs.blk.realLng != rhs.blk.realLng) return false;

  p = lhs.blk.p; q = rhs.blk.p; n = lhs.blk.noWords;  

  for (i = 0; i < n; i++) if (*p++ != *q++) return false;

  return true;
  }



void BlkHashTable::clear() {
  }



void BlkHashTable::expandTable() {
unsigned   n = maxEntries;
HashNode** t = table;
HashNode*  node;
unsigned   i;

  index++;

  noEntries  = 0;
  maxEntries = characteristics[index].maxEntries;
  threshold  = characteristics[index].threshold;

  table = new HashNode*[maxEntries];
  
  memset(table, 0, sizeof(HashNode*) * maxEntries);

  for (i = 0; i < n; i++) {node = t[i]; if (node) insert(node); t[i] = 0;}

  delete [] t;
  }


unsigned BlkHashTable::hash(Block& blk, unsigned& descriptor) {
unsigned* p = blk.p;
unsigned  n = blk.noWords;
unsigned  i;
unsigned  h = blk.realLng ^ blk.crc;
unsigned  k;
unsigned  b;

  for (i = 0; i < n; i++) {

    b = *p++;
    
    h = (h << 4) + b;

    if (h & 0xf0000000) {k = h >> 28; h = (h ^ k) & 0x0fffffff;}
    }

  descriptor = h; return h % maxEntries;
  }

