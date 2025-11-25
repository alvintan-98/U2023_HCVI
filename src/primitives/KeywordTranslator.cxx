/* Yacc++ Keyword Translation
// rrvt 12/10/03

   Description:
   
    During the construction of enVision several different hash tables are created by the
    gen program, one for each parser.  Before the parser is run, one instance of the 
    KeywordTranslator class is created.  The object links the find function to the hash 
    table produced by gen.
    
    Only one instance of the keyword table may be instantiated at any given moment.
*/


#include <KeywordTranslator.hxx>
#include <primitives.h>
#include <stdio.h>

const KeywordTranslator* KeywordTranslator::current = 0;

KeywordTranslator* KeywordTranslator::stack[stack_size];
int KeywordTranslator::stack_top = -1;


// Make the hash table given by Table, tableSize and Index the current keyword hash table.
KeywordTranslator::KeywordTranslator(KeywordPair** Table, unsigned tableSize, 
				     unsigned Index)
  : ScatterStoreBase((NodeBase**) Table, tableSize, Index)
{
  stack_top++;
  EV_ASSERT1(stack_top < stack_size,
	     "*** Fatal Error: Stack overflow in KeywordTranslator.  Increase stack_size.\n*** stack_size is currently set to %d in /vobs/src/include/KeywordTranslator.hxx.\n", stack_size);
  stack[stack_top] = this;
  current          = this;
}


// Translate the key to a user friendly explanation or keyword, or the input key if no
// other value is found in the table.
const char* KeywordTranslator::lookup(const char* key)
{
  const KeywordPair* node;

  return current && current->find(key, node) ? (node->literal ? node->literal : key) : key;
}


// Find the node in the current hash table that corresponds to name.  Returns true and a 
// pointer to the KeywordPair node if the name is found in the table, otherwise returns 
// false.
bool KeywordTranslator::find(const char* name, const KeywordPair*& node) const
{
  HashId*      id = (HashId*) name;
  unsigned     i;
  KeywordPair* n;

  if (getNoEntries())
    for (n = (KeywordPair*) entry(i = hash(id)); n; n = (KeywordPair*) entry(i = inc(i)))
      if (!strcmp(name, n->key)) {
	node = n;
	return true;
      }
  
  return false;
}

