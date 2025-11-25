// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: RR Van Tuyl
// Module: DiagParser
// Created: October 2001
// Description:
// History:


#ifndef diagParser_hxx
#define diagParser_hxx


#include <cstdint>
#include "mtplib/mtp_boolean.h"
#include <vector>


class Symbol {

public:

int attributes;
void* pattern;
int   labelLoc;

    Symbol(): attributes(0), pattern(0), labelLoc(0) {}

  friend class SymbolTable;
  };


class SymbolTable;


extern SymbolTable* symTbl;


// The symbol table must be created outside of a specific parser and released (kill'ed)
// outside of the specific parser.  This means that the symbol table must be created before
// the timing loader or pattern loader is invoked.  Furthermore, the symbol table must be
// in place while both loaders are running, so the kill must be called after both loaders
// have completed.

class SymbolTable {

static SymbolTable*  symbolTable;


  SymbolTable();

public:

  static void create() {if (!symbolTable) {symTbl = symbolTable = new SymbolTable;}}

  static void kill() {if (symbolTable) {delete symbolTable; symTbl = symbolTable = 0;}}

 ~SymbolTable();
    std::vector<void*> patternList;

  int submitPatternObj(void* pat);
  boolean find(  const char* name, Symbol& sym);
};



// Parse Pattern File -- Returns true if successful

boolean parsePatternFile(const char* file_name);

#endif
