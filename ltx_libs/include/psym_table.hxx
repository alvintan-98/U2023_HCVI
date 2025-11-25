#ifdef CLASS_DOC 
 
NAME
    PSYM_TABLE
 
BASE CLASS 
    HASH 

SYNOPSIS 
    PSYM_TABLE  PSYM_TABLE() 
                 ~PSYM_TABLE()
                PSYM        *decl(TEXT *name) 
                VOID        dump ()
 
    HASH 
                PSYM        *lookup (TEXT *name)
                PSYM        *rm (TEXT *name)
                PSYM        *iterate()
                PSYM        *next()
                VOID        dump_dist (STRM &strm)

DATA TYPES 
    PSYM        - pattern symbol class.  See psym.hxx for complete description

DESCRIPTION
    The pattern symbol table class provides a simple symbol table based on a 
    hash table.  All of the normal hash table functions (see hash.hxx) are  
    available.  In addition the decl() function is provided for declaring 
    pattern symbols. 
 
    The pattern symbol table is meant to be used with one pattern or the 
    module environment page.  It does not handle the problems that arise from 
    having multiple levels of symbol tables (pattern/module/use module). 
 
    The PAT_INFO and MOD_INFO classes provide methods for correctly declaring 
    pattern symbols.  PSYM_TABLE is used by those classes.  Other users should 
    make all calls through PAT_INFO and MOD_INFO.

METHODS 
    PSYM_TABLE()
         
        Creates a pattern symbol table with 64 buckets.  The table is initially 
        empty. 
 
    ~PSYM_TABLE() 
 
        Deletes the symbol table and all of its contents.  It is assummed that there 
        are no pointers into a symbol table once it is deleted.

    PSYM *decl (TEXT *name) 
 
        Declares a symbol named name.  If a symbol already exists, it returns 
        a pointer to the current symbol.  Otherwise, it creates a new symbol, 
        adds it to the table, and returns it.  The user must check the  
        DECL_DEFINED flag to determine if the symbol was already declared.
   
    VOID dump ()

        Dumps the contents of the table to standard out. 


SEE ALSO 
    lman    pat_info 
    lman    mod_info 
    lman    decl 
    lman    psym 

KEYWORDS 
    PSYM_TABLE        - pattern symbol table declaration 
 
REVISION HISTORY 
 
    02-02-93    alb     added dump
    09-Mar-92   JHP     changed name from psym_tbl to psym_table
    17-Jul-91   JHP     Added destructor (currently commented out)
    15-Feb-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef PSYM_TABLE_HXX 
#define PSYM_TABLE_HXX
 
#include <util/ltx_trans_path.h>
#include "include/psym.hxx"
#include "include/hash.hxx"
 
// create a hash table on the symbol type 
DEFINE_HASH (PSYM, PSYM_HASH); 
 
class PSYM_TABLE : public PSYM_HASH { 
public: 
    PSYM_TABLE() : PSYM_HASH (64) {}
//     ~PSYM_TABLE();
    PSYM *decl (TEXT *name); 
    VOID dump ();
    }; 

#endif  // PSYM_TABLE
