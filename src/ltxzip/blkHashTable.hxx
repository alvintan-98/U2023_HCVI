// Generic Expanding Hash Table Module
// rrvt 6/24/02

// Use this module to create hash tables with real content.


#ifndef expandingHashTable_hxx
#define expandingHashTable_hxx


#include "newString.hxx"
#include <stdio.h>


struct Block {
unsigned  realLng;
unsigned  noWords;
unsigned* p;
unsigned  crc;

  Block() {noWords = 0; p = 0;}
 ~Block() {}


  void outputClassDecl(const char* name, int i, FILE* lu);
  void outputDataDecl( const char* name, int i, FILE* lu);

  };


// Hash Node Base Class

class HashNode {

unsigned descriptor;                            // Added by insert function

public:

Block    blk;

  HashNode() {descriptor = 0;};
 ~HashNode() {}

  void clear();
  friend class BlkHashTable;
  friend bool operator==(HashNode& lhs, HashNode& rhs);
  };


bool operator==(HashNode& lhs, HashNode& rhs);


// Expanding Hash Table Base Class

class BlkHashTable {

unsigned maxEntries;
unsigned noEntries;
unsigned threshold;
unsigned index;

HashNode** table;

public:

  BlkHashTable();
 ~BlkHashTable() {clear();}

  bool find(HashNode& target, HashNode*& rslt);

  bool insert(HashNode* node);

  void clear();

private:

  void     expandTable();
  unsigned hash(Block& blk, unsigned& descriptor);    // Returns index and descriptor of blk
  };


#endif
