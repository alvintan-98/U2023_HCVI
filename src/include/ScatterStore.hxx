/* Scatter Storage Base Classes
// rrvt 3/15/04

   Description:
   
    It would be nice if a hash table (aka scatter store) would grow as required to keep the
    search time to a reasonable value.  This is easily achieved with a linked list style
    hash table where an array contains the head of linked lists.  Provided the array is made
    sufficiently large, the linked lists don't get too long.
    
    However, there are applications where linked lists are not possible due to other 
    constraints of the implementation.  This module produces a hash table that grows as 
    required but does not use linked lists.  The growth is fast as the array is allowed to
    double in size each time the criteria for growth is exceeded.  The array only keeps 
    pointers to the actual data, so the data is not copied during the growth process.
    
    The growth criteria is specified as the percentage of full table, that is when the 
    number of entries exceeds the percentage times the number of possible entries in the 
    table then the table is expanded.  The actual size of the table is never known by the 
    user.
    
    This module also includes classes that allow the user to iterate through all the data
    in the table and index through all the entries in the table.  So what is the difference
    between these two "iterators"?  The former only reports data that has been inserted into
    the table, while the latter reports every entry in the array (i.e. zero or pointer to
    a data node).  The indexer class allows a static form of the hash table to be created
    and stored as a declaration in a file that may be compiled and immediately searched for
    data (no insertions are required or allowed after compilation!).
*/



#ifndef scatterStore_hxx
#define scatterStore_hxx


// diana - including this means YACC++ has to have mtplib in its include path
// I don't need this for WS6 - so comment it out for now and discuss the bool issue
// with Bob and group
// #include <mtplib/mtp_boolean.h>
#include <string.h>


// This is an almost universal type and gives the flavor of constancy

typedef const void* HashId;


// Abstract Node Base Class

struct NodeBase {

                 NodeBase() {}
  virtual       ~NodeBase()      = 0;

  virtual void   id(HashId name) = 0;

  virtual HashId id() const      = 0;

  virtual void   clear()         = 0;
               
  virtual void   display() const = 0;

  virtual bool   operator ==(HashId rhs) const
  {
    const char* name = (const char*) id();
    return name && (const char*) rhs && !strcmp(name, (const char*) rhs);
  }
};




// This abstract base class implements an expanding hash table.  The derived classes must 
// implement an insert function that cannot be required in the class:
//
//    bool insert(MyNode* node) {
//
//      const char* name = (const char*) node->id();
//
//      return name && *name ? insertBase((HashId) name, node) : false;
//      }
//
// where: MyNode is derived from NodeBase above
//
// The findBase function can be used by the derived classes to find a node in the hash table 
// that contains the specied identifier.  However, the following function implemented in the
// derived classes works better in most situations:
//
//    bool find(const char* name, MyNode*& sym) 
//         {sym = (MyNode*) (name && *name ? findBaseNode(name) : 0); return sym != 0;}
//
// In this instance the identifier of the node is a character string, however that does not
// have to be the case.  Here is another example of find that uses an unsigned integer as
// the identifier:
//
//    bool find(unsigned addr, AddrNode*& sym) 
//        {sym = (AddrNode*) (addr ? findBaseNode((HashId) addr) : 0); return sym != 0;}
//
// In this case the default hash function will have to be replaced with a hash function for
// an unsigned integer which always returns a positive integer (i.e. bit 31 is 0).
//
// Note: in both finds that the identifier is not allowed to be zero and in the case of the
// string, the contents is not allowed to be a zero length string.  Zero and null strings 
// represent an empty node in the hash table.
//
// The form of the find member function above is such as to allow the following sort of if,
// for or while clause:
//
//    MyNode* node;
//
//    if (find("my node", node)) doSomethingWith(node);
//
// When the if clause fails, node will have zero in it.  When the if clause succeeds a node
// has been found and the doSomethingWith function has a pointer to the node where the name
// was found.
class ScatterStoreBase {

  unsigned   maxEntries;            // The size of the current table
  unsigned   noEntries;             // The current number of entries in the table
  unsigned   percent;               // Threshold percentage of maximum
  unsigned   threshold;             // The threshold at which the table is expanded
  unsigned   index;                 // The current characteristics table index
  bool       fixedTable;            // When true indicates table cannot be deleted!
  
  NodeBase** table;                 // An array containing a zero or a pointer to an
                                    // entry in the table.
public:

  // Constructor
  // thresholdPercent - value between 1 - 99, designates how full the table gets
  //                    before table is doubled in size.  Suggested values are
  //                    between 60 - 80.  The larger the number, the less effective 
  //                    the hashing becomes.
  // x                - index into table that defines initial size of the table

  ScatterStoreBase(unsigned thresholdPercent, unsigned x = 0);  

  virtual ~ScatterStoreBase() = 0;

  int       getNoEntries() const { return noEntries; }
  int       getIndex()     const { return index; }
  void      clear();

protected:

  // Link a table created by this class back to the class, where:
  //   t - pointer to table
  //   n - number of entries in table
  //   x - index into characteristics table

  ScatterStoreBase(NodeBase** t, unsigned n, unsigned x);

  NodeBase* findBaseNode(HashId id) const;
  bool      insertBase(HashId id, NodeBase* node);
  void      expandTable();

  // hash and inc always return a value in the range 0 <= index < maxEntries
  // There is no checking for maxEntries being zero --- BEWARE
  virtual  unsigned  hash(HashId id) const;

  unsigned  inc(unsigned x) const { return (x + 1) % maxEntries; }
  void*     entry(unsigned Index) const { return table[Index]; }

  friend class ScatterStoreIterator;
  friend class ScatterStoreIndexer;
};





class ScatterStoreIterator {
  
  ScatterStoreBase& ht;
  unsigned  int       rover;

public:

  ScatterStoreIterator(ScatterStoreBase& HashTable) : ht(HashTable) {}

  NodeBase* startLoop() { rover = 0xFFFFFFFF; return nextNode(); }

  NodeBase* nextNode()
  {
    NodeBase* node = 0;
    while (++rover < ht.maxEntries)
      if (ht.table[rover]) {
	node = ht.table[rover];
	break;
      }

    return node;
  }
};


// The Indexer class returns all entries in the hash table.  This is generally not useful
// except for outputing the entire hash table into a file for later use by another program.
// In this case, the internal structure of the hash table must be delivered to the file.
class ScatterStoreIndexer {

  ScatterStoreBase& ht;
  unsigned          rover;

public:

  ScatterStoreIndexer(ScatterStoreBase& HashTable) : ht(HashTable) {}

  bool startLoop(NodeBase*& node) { rover = 0xFFFFFFFF; return nextNode(node); }

  bool nextNode(NodeBase*& node) 
  {
    return ++rover < ht.maxEntries ? node = ht.table[rover], true : false;
  }

  // The following functions return the descriptor of the hash table

  // The size of the current table
  unsigned   maxEntries() const { return ht.maxEntries; }
  
  // The current number of entries in the table
  unsigned   noEntries() const { return ht.noEntries; }
  
  // The threshold at which the table is expanded
  unsigned   threshold() const { return ht.threshold; }
};


inline         NodeBase::~NodeBase()         {}
inline ScatterStoreBase::~ScatterStoreBase() { clear(); }


#endif
