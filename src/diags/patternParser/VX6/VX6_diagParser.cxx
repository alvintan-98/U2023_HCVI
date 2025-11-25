// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: RR Van Tuyl
// Module: DiagParser
// Created: October 2001
// Description:
// History: 


#include "diagParser.hxx"
#include "VX6_diagPatLex.hxx"
#include "pat_yy_err.tbl"
#include "yy_errst.h"
#include "yy_inpfi.h"
#include "yy_sym.h"  
#include <ErrorMgmt.hxx>
#include <SourceInfo.hxx>

extern void SetDiagErr();                               // Should be in an include file
extern void ResetDiagErr();                             // somewhere!
extern void InitParseErrorProcessing();
extern int  ReportParseErrors(char *phase);



SymbolTable*                SymbolTable::symbolTable = 0;
SymbolTable*                symTbl                   = 0;
static yy_symtab_dflt_obj*  symtbl                   = 0;




//-------------------------------------------------------
// Parse the specified file, fill in the data container
// as the parsing is done. Returns the number of errors
// found.
// Note:  symbol table is deleted in destructor.
//-------------------------------------------------------

boolean parsePatternFile(const char* file_name) {
yy_err_stream_obj errObj(pat_yy_err_tbl, pat_yy_err_tbl_max_);
yy_inp_file_obj   file(&errObj);

  
  if (!file_name || !file.yy_inp_is_file(file_name, 0)) return FALSE;
  
  
  SymbolTable::create();                          // Initialize symtbl
  
  yy_lex_dflt_obj lexObj(&file, symtbl);          // create a lexer

  yy_psr_dflt_obj prsObj(&lexObj);                // create a parser
  
  ErrorMgmt errorMgmt("Parse of DiagPattern file");

  SourceInfo info("DiagPattern");
  
  yy_psr(&prsObj);                                 // lex and parse the input file
  
  file.yy_inp_close(FALSE); 

  return (errorMgmt.errorCount() == 0);
  }


// Create the yacc++ symbol table as a module private entity (i.e. static in this file)

SymbolTable::SymbolTable() {symtbl = new yy_symtab_dflt_obj();}


SymbolTable::~SymbolTable() {if (symtbl) delete symtbl;}





boolean SymbolTable::find(const char* symbol, Symbol& sym) {
yy_sym_obj* yySym =  symtbl->yy_symtab_lookup_only(symbol, strlen(symbol),
                                                      yy_lex_PatternClass_obj::Identifier_);
  if (!yySym) return FALSE;

  sym.attributes = yySym->yy_sym_flags(); sym.value = yySym->yy_sym_type();

  sym.handle     = yySym; return TRUE;
  }


  
void SymbolTable::insert(const char* name, Symbol& sym) {
yy_sym_obj* yySym = (yy_sym_obj*) sym.handle;
  
  if (!yySym) {
    
    yySym = symtbl->yy_symtab_lookup(name, strlen(name),
                                                      yy_lex_PatternClass_obj::Identifier_);
    sym.handle = yySym;

    if (!yySym){printf("Unable to enter %s into the Pattern Symbol Table\n", name); return;}
    }

  yySym->yy_sym_flags(sym.attributes); yySym->yy_sym_type( sym.value);
  }
  

void SymbolTable::setAttributes(Symbol& sym) {
yy_sym_obj* yySym = (yy_sym_obj*) sym.handle;

  if (!yySym) {printf("Unable to set symbol attributes 0x%08x\n", sym.attributes); return;}

  yySym->yy_sym_flags(sym.attributes);
  }
  

void SymbolTable::setValue(Symbol& sym) {
yy_sym_obj* yySym = (yy_sym_obj*) sym.handle;

  if (!yySym) 
        {printf("Unable to set symbol value 0x%08x (%i) \n", sym.value, sym.value); return;}

  yySym->yy_sym_type(sym.value);
  }


