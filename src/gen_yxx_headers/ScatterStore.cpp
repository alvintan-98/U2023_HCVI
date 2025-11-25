// Scatter Storage Base Classes
// rrvt 3/15/04


#include <ScatterStore.hxx>
#include <primitives.h>
#include <string.h>
#include <stdio.h>



// Hash table sizes benefit from the size being a prime number (consult Knuth for the 
// reason should you doubt this assertion).  This table governs the size of the table 
// during the expansion process and every number is a prime number and approximately 
// twice the size as the number before it.

static unsigned characteristics[] = {     3,      7,     13,     31,     61,    127,  
                                        251,    509,   1021,   2039,   4093,   8191,  
                                      16381,  32749,  65537, 131071, 262147, 524287,  
                                    1048573, 
                                    };


// Initialize the table without actually creating any storage for the hash table.
ScatterStoreBase::ScatterStoreBase(unsigned thresholdPercent, unsigned x)
  : maxEntries(0), noEntries(0), threshold(0), index(0),
    fixedTable(false),
    table(0)
{
  percent = 0 < thresholdPercent && thresholdPercent < 100 ? thresholdPercent : 75;

  if (x < EV_DIM(characteristics))
    index = x - 1;
  else
    printf("Initial index, %i, is out of range, must be between 0 and %lu\n",
	   x, EV_DIM(characteristics));
}


// Initialize a descriptor of a scatter store from a compiled hash table.
ScatterStoreBase::ScatterStoreBase(NodeBase** t, unsigned n, unsigned x)
   : noEntries(n), index(x), fixedTable(true), table(t)
{
  maxEntries = characteristics[index];
  threshold  = maxEntries * 80 / 100;
}


// Find an entry in the hash table from its key (i.e. HashId).
NodeBase* ScatterStoreBase::findBaseNode(HashId id) const
{
  unsigned  i;

  if (maxEntries)
    for (NodeBase* node = table[i = hash(id)]; node; node = table[i = inc(i)])
      if (*node == id)
	return node;
  
  return 0;
}



// Insert node into table with name given.
//   id   -- It is assumed that the node contains the id that is passed separately!
//   node -- must be a pointer to a "new" (i.e. heap allocated) entity based on a class
//           derived from NodeBase.  The node is linked into the hash table and 
//           therefore must not be released by the user!
bool ScatterStoreBase::insertBase(HashId id, NodeBase* Node)
{
  if (fixedTable)
    return false;

  if (noEntries >= threshold)
    expandTable();

  unsigned  i;
  for (NodeBase* node = table[i = hash(id)]; node; node = table[i = inc(i)]) 
    if (*node == id)
      return false;
  
  table[i] = Node;
  noEntries++;
  return true;
}



// Expand the table to approximately twice the size of the current table using the 
// characterics table above.  Re-insert all entries in the current table into the
// new table.
void ScatterStoreBase::expandTable()
{
  unsigned   n = maxEntries;
  NodeBase** t = table;
  NodeBase*  node;

  index++;
  
  if (index >= EV_DIM(characteristics)) {
    printf("Scatter Store Table overflow\n");
    index = EV_DIM(characteristics) - 1;
  }

  noEntries  = 0; 
  maxEntries = characteristics[index];
  threshold  = maxEntries * percent / 100;

  if (!threshold) {
    threshold = maxEntries * 3 / 4;
    if (!threshold) threshold = maxEntries - 1;
  }

  if (threshold >= maxEntries)
    threshold = maxEntries * 3 / 4;

  table = new NodeBase*[maxEntries]; 
  memset(table, 0, sizeof(NodeBase*) * maxEntries);

  for (unsigned i = 0; i < n; i++) {
    node = t[i];
    if (node) insertBase(node->id(), node);
    t[i] = 0;
  }

  delete [] t;
}


// Delete (i.e. return to heap) all entries in the table and zero the array.
void ScatterStoreBase::clear()
{
  if (fixedTable)
    return;

  for (unsigned i = 0; i < maxEntries; i++)
    if (table[i]) {
      delete table[i];
      table[i] = 0;
    }

  delete [] table;
  maxEntries = 0;
}


// A default hash algorithm that may be overridden.  This one treats the HashId as a 
// character string.  It keeps all bits created during the hash as an approximately 
// 28 bit positive number.  The final value is reduced to the size of the table by 
// the modulo operation.
unsigned ScatterStoreBase::hash(HashId name) const
{
  const char* p = (const char*) name;
  unsigned    h = 0;
  unsigned    k;
  char        ch;

  while ((ch = *p++) != 0) {
    h = (h << 4) + ch;
    if (h & 0xf0000000) {
      k = h >> 28;
      h = (h ^ k) & 0x0fffffff;
    }
  }

  return h % maxEntries;
}
