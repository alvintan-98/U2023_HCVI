// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: RR Van Tuyl
// Module: diagSequence
// Created: October 2001
// Description: Provides an interface between the Yacc++ parser and the diagnostic pattern
//              loader for the Vx4 sequence table information.


#include "yy_ast.h"
#include "yy_err.h"
#include "yy_sym.h"
#include "yy_myref.h"
#include "yy_psrsm.h"
#include "yy_lexsm.h"


// Returns attributes of symbol, if any

boolean Position::resolve(int& attributes) {
Symbol sym;

  attributes = 0;                       if (!*label) return TRUE;

  if (symTbl->find(label, sym) && (sym.attributes & DiagLabelSym)) {
    
    address = sym.labelLoc; attributes = sym.attributes;
    
    if (attributes & DiagCpmDualVectorPattern) address /= 2;
    
    return TRUE;
    }

  printf("************** Unable to resolve Sequence Position label: %s\n", *label); 
  
  return FALSE;
  }
  
Sequence::Sequence() {
   name = 0; loadAddress = 0; diagPatSelMode = DiagSeqNormal;
}

Sequence::~Sequence() {
  delete name;
}

PatternDesc::PatternDesc() {
  patternName = 0; 
  type = NilType; 
  stopCount = -1;
}
