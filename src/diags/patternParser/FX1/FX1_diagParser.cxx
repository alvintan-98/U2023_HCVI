// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: RR Van Tuyl
// Module: DiagParser
// Created: October 2001
// Description:
// History:


#include "yy_ast.h"
#include "yy_err.h"
#include "yy_sym.h"
#include "yy_myref.h"
#include "yy_psrsm.h"
#include "pat_yy_err.tbl"
#include "yy_errst.h"
#include "yy_inpfi.h"
#include <ErrorMgmt.hxx>
#include <SourceInfo.hxx>
#include "diagFindFile.hxx"
#include <time.h>
#include "tm_globals.hxx"

extern void SetDiagErr();                               // Should be in an include file
extern void ResetDiagErr();                             // somewhere!
extern void InitParseErrorProcessing();
extern int  ReportParseErrors(char *phase);



SymbolTable*                SymbolTable::symbolTable = 0;
SymbolTable*                symTbl                   = 0;
static yy_symtab_dflt_obj*  symtbl                   = 0;

static char tmpFileName[4096] ;
static time_t seconds = -1 ;

static bool processIncludeFile(const char* s1, FILE* ofp)
{
	FILE* includePf ;
	char s[1000] ;
	bool status = true ;
	char* filename;
	strcpy(s, s1);
	NewString fname ;
    char* l;
	strtok_r(s, " \t\"<>", &l);
	filename = strtok_r(NULL, " \t\"<>", &l);
	// printf("file to be included is %s\n", filename) ;
	if (  getenv("DIAGENGR") || diagFindFile(filename, fname) == false ) {
		fname = "/tmp/" ; fname += filename ;
		// printf("\nin processIncludeFile attempting to open %s\n", *fname ) ;
	}
	includePf = fopen(*fname, "r");
	if ( includePf == NULL ) return false ;
	do{
		if ( fgets(s, 1000, includePf ) != NULL ) {
			if ( fputs(s, ofp ) < 0 ) {status = false ; break ;}
		}
	}
	while ( feof(includePf) == 0 ) ;
	fclose(includePf);
	return status ;
}
static bool parseInclusions(const char* infile, char* outfile )
{
	FILE* ofp ;
	FILE* ifp ;
	char s[1000] ;
	bool status = true ;
	if ( infile == NULL ) return false ;
	if ( ( ofp = fopen(outfile, "w") ) == NULL ) return false ;
	if ( ( ifp = fopen(infile, "r") ) == NULL ) return false ;
	do {
		if ( fgets(s, 1000, ifp ) != NULL ) {
			if ( !strncmp(s,"#include", strlen("#include")) ){
				if ( false == processIncludeFile(s, ofp ) ) {status = false ; break ;}
			}
			else
				if ( fputs(s, ofp ) < 0 ) {status = false ; break ;}
		}
	}
	while ( feof(ifp) == 0 ) ;
	fclose(ofp); fclose(ifp);
	return status ;
}

static bool
getTmpFileName()
{
  int i = 10000000 ;
  tmpFileName[0]='\0' ;
  while ( i-- && ( seconds == time(NULL) ) )
  	EVt_delay(50.0e-6,"",__FILE__,__LINE__); //can be invoked twice or more in a second...
  if ( !i ) return false ;
  seconds = time(NULL) ;
  int lseconds = seconds - 1250000000 ;
  lseconds -= 32000000  ;
  lseconds -= 78000  ;
  lseconds -= 795000  ;
  sprintf(tmpFileName, "/tmp/Dcv%d.pat", lseconds ) ;
  // printf("tmp file name %s\n", tmpFileName );
  return true ;
}
//-------------------------------------------------------
// Parse the specified file, fill in the data container
// as the parsing is done. Returns the number of errors
// found.
// Note:  symbol table is deleted in destructor.
//-------------------------------------------------------
boolean parsePatternFile(const char* file_name) {
yy_err_stream_obj errObj(pat_yy_err_tbl, pat_yy_err_tbl_max_);
yy_inp_file_obj   file(&errObj);


  bool status = getTmpFileName(); //build a unique file name, use time stamp...
  if ( (status==false) || (false == parseInclusions(file_name, tmpFileName ) ) ){
  	printf("\nfailed to process inclusion\n");
	//try the old way;
	if (!file_name || !file.yy_inp_is_file(file_name, 0)) return FALSE;
  }
  else
	if (!file_name || !file.yy_inp_is_file(tmpFileName, 0)) return FALSE;


  SymbolTable::create();                          // Initialize symtbl

  yy_lex_dflt_obj lexObj(&file, symtbl);          // create a lexer

  yy_psr_dflt_obj prsObj(&lexObj);                // create a parser

  ErrorMgmt errorMgmt("Parse of DiagPattern file");

  SourceInfo info("DiagPattern");

  yy_psr(&prsObj);                                 // lex and parse the input file

  file.yy_inp_close(FALSE);
  if ( !getenv("DCV_KEEP_TMP_PAT_FILE") && strlen(tmpFileName) ) {
  	//if file is there and envvar is not preventing it, rm the tmp file
	char cmd[1000] ;
	snprintf(cmd, sizeof(cmd), "rm %s", tmpFileName);
	system(cmd);
  }
  return (errorMgmt.errorCount() == 0);
  }


// Create the yacc++ symbol table as a module private entity (i.e. static in this file)

SymbolTable::SymbolTable() {symtbl = new yy_symtab_dflt_obj();}


SymbolTable::~SymbolTable() {if (symtbl) delete symtbl;}





boolean SymbolTable::find(const char* symbol, Symbol& sym) {
yy_sym_obj* yySym =  symtbl->yy_symtab_lookup_only(symbol, strlen(symbol),
                                                      yy_lex_PatternClass_obj::Identifier_);
  if (!yySym) return FALSE;
  sym.pattern = NULL;
  sym.labelLoc = 0;
  sym.attributes = yySym->yy_sym_flags(); 
  if ((sym.attributes & DiagPatternSym) == DiagPatternSym) {
      int patIndex = yySym->yy_sym_type();
      if (patIndex >= patternList.size()) return FALSE;
      sym.pattern = patternList[patIndex];
  }
  else if ((sym.attributes & DiagLabelSym) == DiagLabelSym) {
      sym.labelLoc = yySym->yy_sym_type();
  }

  return TRUE;
  }


int SymbolTable::
submitPatternObj(void* pat)
{

    // check to see if the pattern exist in the list
    int index = 0;
    std::vector<void*>::iterator iter = std::find(patternList.begin(), patternList.end(), pat);
    if (iter != patternList.end()) {
	index = iter - patternList.begin();
    }
    else {
	patternList.push_back(pat);
	index = patternList.size()-1;
    }
	
    return index;
}
