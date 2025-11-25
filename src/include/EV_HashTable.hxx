//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: EV_HashTable.hxx
// Created: Aug 30, 2006
// Description:
//   This is a template for a shared memory resident hash table. It has two template
//   parameters, Key and Data. Both Key and Data are expected to be subclasses of
//   BaseSharedObject. The class Key must have a default constructor and the
//   following functions: 
//      bool Key::MatchesHashKey(const Key& key) const;
//      void Key::CopyHashKey(const Key& key, const ev_ShmDebugInfo &debugInfo)
//      unsigned Key::ComputeHashValue() const;
//      void Key::free();
//   Note that free() should free any memory associated with the key. This allows for
//   the case where the destructor does not free the memory because the given object
//   may not be the only be the only one referring to it (as in the case of
//   sm_chrptr).
//
//   In addition, both Key and Data must have the DebugDump function:
//     void DebugDump(FILE *fout, int indent) const;
//
//   The initial user of this table is the EV_GlobalExpressionTable and the initial
//   user of the EV_GlobalExpressionTable is the EVO_DecisionTable to hold the names
//   of its row expressions. I am not sure how large the DecisionTables will get, so
//   for now the hashing implementation is simplistic. It is a fixed size table -- the
//   default is currently 5000, but a different value can be passed in to the
//   constructor. The hash value obtained for the key is mod'ed with the size to
//   produce an index into the array. All collisions are then contained in a link
//   list at that location.  This will do for the initial implementation until we
//   have a good reason to believe it needs to be more efficient. 
//
//   

#ifndef EV_HASHTABLE_HXX
#define EV_HASHTABLE_HXX

#include <shmptr_template.hxx>

template <class Key, class Data> class EV_HashTableNode : public BaseSharedObject
{
  
public:
  EV_HashTableNode(const Key &k, Data &d)
    : key(), data(d), next()
  { key.CopyHashKey(k, BASE_SHMINFO); }

  virtual ~EV_HashTableNode() { key.free(); }

  const Key& GetKey() const { return key; }
  BaseSharedShmP<Data>& GetData() { return data; }
  
  const BaseSharedShmP< EV_HashTableNode<Key,Data> >& Next() const { return next; }
  void Next(const BaseSharedShmP< EV_HashTableNode<Key,Data> >& n) { next = n; }
  
  bool IsMatch(const Key &k) const { return k.MatchesHashKey(key); }
  
  void DebugDump(FILE *fout, int indent) const
  {
    fprintf(fout, "%sHash Key = ", BaseSharedObject::Indent(indent));
    key.DebugDump(fout, 0);
    fprintf(fout, ", Hash Data = ");
    data->DebugDump(fout, 0);
  }
    
  

private:
  Key key;
  BaseSharedShmP<Data> data;

  BaseSharedShmP< EV_HashTableNode<Key,Data> > next;
};


// If this ever needs to be new'd into shared memory, then it needs to be derived
// from BaseSharedObject. For now its only consumer is EV_GlobalExprTable, for which
// is it a member variable. So it is not necessary to derive it from BaseSharedObject
// at this time.
template <class Key, class Data> class EV_HashTable
{
  
public:
  EV_HashTable(int size = 5000)
    : table(BASE_SHMINFO, size), tableSize(size) { }

  ~EV_HashTable();

  // Returns NULL if key not found
  Data* Lookup(const Key &k) const;

  // fails if an entry for the given key is already in the table
  bool Insert(const Key &k, Data &d);

  // returns the entry for the given key if found and removed
  // otherwise returns NULL
  Data* Remove(const Key &k);

  void DebugDump(FILE *fout, int indent) const;
  
private:
  BaseSharedShm1D< EV_HashTableNode<Key,Data> > table;

  int tableSize;

  unsigned Index(const Key &k) const { return (k.ComputeHashValue() % tableSize); }
  
  BaseSharedShmP< EV_HashTableNode<Key,Data> > &GetFirstNode(const Key &k)
    { return table[Index(k)]; }
  const BaseSharedShmP< EV_HashTableNode<Key,Data> > &GetFirstNode(const Key &k) const
    { return table[Index(k)]; }
};



template <class Key, class Data>
EV_HashTable<Key,Data>::~EV_HashTable()
{
  for (int i = 0; i < tableSize; i++) {
    EV_HashTableNode<Key,Data> *next = table[i].dref();
    while (next != NULL) {
      EV_HashTableNode<Key,Data> *node = next;
      next = node->Next().dref();
      delete node;
    }
  }
}


template <class Key, class Data>
Data* EV_HashTable<Key,Data>::Lookup(const Key &k) const
{
  BaseSharedShmP< EV_HashTableNode<Key,Data> > entryPtr = GetFirstNode(k);

  while(!entryPtr.IsNull()) {
    if (entryPtr->IsMatch(k))
      return entryPtr->GetData().dref();
    entryPtr = entryPtr->Next();
  }

  return NULL;
}


template <class Key, class Data>
bool EV_HashTable<Key,Data>::Insert(const Key &k, Data &d)
{
  // make sure key is not already in the table
  Data *exists = Lookup(k);
  if (exists != NULL) return false;

  // make a new hash table node for this entry
  EV_HashTableNode<Key,Data> *newEntry =
    new(BASE_SHMINFO) EV_HashTableNode<Key,Data>(k, d);
  
  // insert the new entry at the beginning of the list at the index for this key
  BaseSharedShmP< EV_HashTableNode<Key,Data> > &firstEntry = GetFirstNode(k);
  newEntry->Next(firstEntry);
  firstEntry = newEntry;

  return true;
}


template <class Key, class Data>
Data* EV_HashTable<Key,Data>::Remove(const Key &k)
{
  BaseSharedShmP< EV_HashTableNode<Key,Data> > &firstEntry = GetFirstNode(k);

  BaseSharedShmP< EV_HashTableNode<Key,Data> > entryPtr = firstEntry;
  BaseSharedShmP< EV_HashTableNode<Key,Data> > prevPtr;
  
  while(!entryPtr.IsNull()) {
    if (entryPtr->IsMatch(k)) {
      // we found it - reset the necessary pointers for removing this entry
      if (prevPtr.IsNull())
        // this is the head of the list - so point the head to the next entry
        firstEntry = entryPtr->Next();
      else
        // not the head - so point previous to the one after this
        // entryPtr->Next() might be null, but then this is still what we want to do
        prevPtr->Next(entryPtr->Next());
      
      EV_HashTableNode<Key,Data> *entry = entryPtr.dref();
      Data *data = entry->GetData().dref();
      delete entry;
      return data;
    }
    prevPtr = entryPtr;
    entryPtr = entryPtr->Next();
  }

  return NULL;
}


template <class Key, class Data>
void EV_HashTable<Key,Data>::DebugDump(FILE *fout, int indent) const
{
  int entryNum = 0;
  for (int i = 0; i < tableSize; i++) {
    EV_HashTableNode<Key,Data> *next = table[i].dref();
    while (next != NULL) {
      EV_HashTableNode<Key,Data> *node = next;
      fprintf(fout, "%sHashTable entry %d: \n", BaseSharedObject::Indent(indent),
              entryNum++);
      node->DebugDump(fout, indent + 1);
      next = node->Next().dref();
    }
  }
}


#endif

