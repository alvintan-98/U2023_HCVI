/* Symbol Table 
// rrvt 12/19/03

    The SymbolTable class implements an object that is capable of holding an arbitrary 
    number of Symbol objects.  The details of the hashing and expansion scheme are given in 
    the scatterStore module.  This modules allows only three significant features:
    
      1.  Insertion of a Symbol in the table
      2.  Finding a symbol, given its name
      3.  Indexing through the array that makes up the hash table, returning either zero or
          a pointer to the symbol in the array.
          
    The indexing feature is used to create a file containing the hash table in a form 
    suitable for compiling into object form.  This allows the program "gen" to create hash 
    tables a compile time that already in the proper arrangement without any 
    expensive initialization at run time (i.e. Only three values must be referenced to hook 
    up to the table).

*/


#ifndef SymbolTable_hxx
#define SymbolTable_hxx


#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"
#include <ScatterStore.hxx>
#include "tokenCodes.hxx"



struct Symbol : public NodeBase {

  enum Type {NilType, Reserved, Identifier};

  EV_String  name;
  Type       type;
  EV_String  stg;
  Token_Code code;
  unsigned   count;

  Symbol();
 ~Symbol() {}

  virtual void   id(HashId Name) { name = (const char*) Name; }
  virtual HashId id() const      { return (const char*) name; }
  virtual void   clear() {}
  virtual void   display() const {}
  virtual bool   operator ==(HashId rhs) const { return name == (const char*) rhs; }
};


// The symbol table class

struct SymbolTable : public ScatterStoreBase {

  SymbolTable(int x = 0) : ScatterStoreBase(80, x) {}
 ~SymbolTable() {}

  bool insert(Symbol* node)
  {
    const char* name = (const char*) node->id();
    return name && *name ? insertBase((HashId) name, node) : false;
  }


  bool find(const char* name, Symbol*& node) const
  {
    node = (Symbol*) (name && *name ? findBaseNode((HashId*) name) : 0);
    return node != 0;
  }
};


class SymbolTableIndexer : public ScatterStoreIndexer {

public:

  SymbolTableIndexer(SymbolTable& table) : ScatterStoreIndexer(table) {}

  bool startLoop(Symbol*& node)
  { return ScatterStoreIndexer::startLoop((NodeBase*&) node); }

  bool nextNode( Symbol*& node)
  { return ScatterStoreIndexer::nextNode((NodeBase*&) node); }
};

#endif
