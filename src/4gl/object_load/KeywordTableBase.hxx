// Symbol Table Base Class for use with Lexical Analyser
// rrvt 12/18/03


#ifndef KeywordTableBase_hxx
#define KeywordTableBase_hxx


#include "tokenCodes.hxx"


class Symbol;


struct KeywordTableBase {

               KeywordTableBase() {}
  virtual     ~KeywordTableBase() = 0;

  // This function returns true if the identifier is a keyword and sets the token_code to
  // the identifier's keyword value in the Token_Code enum, otherwise returns false and 
  // sets the node value to the symbol table entry pointer, if any.  If no symbol was found
  // the value of node is unchanged.

  virtual bool find(const char* identifier, Token_Code& code, Symbol*& node) = 0;
  };


inline KeywordTableBase::~KeywordTableBase() {}

#endif
