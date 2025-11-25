#ifdef CLASS_DOC 
 
NAME
    DSP_FUNC - dsp functions (dsp_func.hxx)
 
BASE CLASS 
    DECL

SYNOPSIS 
    DSP_FUNC
            DSP_FUNC (TEXT *symbol_name) 
             ~DSP_FUNC() 
            TEXT    *name()
            VOID    name (TEXT *symbol_name) 
            TEXT    *decl_txt(); 
            DECL    *find_decl (PAT_INFO *pc_info);
            INT     compare (const char *str) 
            INT     compare (INT)       
            INT     compare (const LL_ENTRY *)  


    DSP_FUNC_TBL 
            DSP_FUNC_TBL() 
            DSP_FUNC *decl (TEXT *name)


DATA TYPES       
    FCT_INFO   - the structure with information about the user dsp 
                        function
    LL_ENTRY   - abstract base type used by LL.  The items in the hash 
                 table must be derived from LL_ENTRY.  They must also 
                 provide the compare() virtual functions.

    PAT_INFO   - global pattern information; see pat_info.hxx for details

DESCRIPTION

    The DSP_FUNC class is the class for dsp functions symbols.  It contains
    the name of the functions and a pointer to FCT_INFO structure for 
    that function. DSP_FUNC objects are created while processing
    'use dsp_function' statements. 
 
    DSP_FUNCs are stored and accessed through a DSP_FUNC_TBL symbol table.
    It provides calls to lookup and declare dsp functions symbols.  There will 
    be one dsp functions symbol table for each module .

METHODS 

    DSP_FUNC (TEXT *symbol_name) 
        
        Creates a dsp symbol with symbol_name.

     ~DSP_FUNC() 
    
        Deletes the dsp symbol name and FCT_INFO structure

    TEXT    *name()

        Returns a name of a dsp symbol

    VOID    name (TEXT *symbol_name) 

        Sets a name of a dsp symbol

    TEXT *decl_txt() 
 
        Returns a short (one line) description of the dsp function 
 
    DECL *find_decl (PAT_INFO *pc_info) 
 
        Looks up this dsp function in the pattern (or module) specified by 
        pc_info.

    INT     compare (const char *str)       
    INT     compare (INT)             
    INT     compare (const LL_ENTRY *)

        Compare routines  (defined in LL_ENTRY)

    DSP_FUNC_TBL() 

        Creates a dsp functions  symbol table with 64 buckets.  The table is initially 
        empty. 

    DSP_FUNC *decl (TEXT *name)

        Declares a dsp function symbol named name.  If a symbol already exists, it returns 
        a pointer to the current symbol.  Otherwise, it creates a new symbol, 
        adds it to the table, and returns it.  The user must check the  
        DECL_DEFINED flag to determine if the symbol was already declared.

EXAMPLES 

SEE ALSO 

KEYWORDS 
 
REVISION HISTORY 

    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    30-Jun-91   JHP     Added decl_txt and find_decl
    03-May-91   EYM     Created

    Copyright 1990 - 1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef DSP_FUNC_HXX 
#define DSP_FUNC_HXX
 
#include <util/ltx_trans_path.h>
#include <string.h> 

#include "include/decl.hxx"
#include "include/hash.hxx"
#include "include/io_blocks.hxx"
 
#ifndef 
#define 
#endif

#ifndef TYPECAST 
#define TYPECAST 
#endif

// 
//  Dsp functions Symbol Class 
// 
//      This class contains the pointer to FUNCTION_INFO  and the name 
//
class PAT_INFO;

class DSP_FUNC : public DECL 
    { 
    TEXT        *dsp_name;      // dsp function name 
public: 
    FCT_INFO    *finfo;           // pointer to FCT_INFO structure for the function  
   
  //constructors and destructors
    DSP_FUNC (TEXT *symbol_name) 
                    {
                    name (symbol_name);
                    finfo = (FCT_INFO *)NULL; 
                    }
     ~DSP_FUNC() 
                    { 
                    delete (dsp_name);
                    delete(finfo); finfo = (FCT_INFO *)NULL;
                    }

  //compare routine  (defined in LL_ENTRY)
    INT     compare (const char *str)         { return (strcmp(str, name())); } 
    INT     compare (INT)               { return (-1); }   // not supported
    INT     compare (const LL_ENTRY *)  { return (-1); }   // not supported
 
    //aln_rebase -- to get rid of WS6 warnings
    virtual INT compare (VOID *value, WORD num)
        {return LL_ENTRY::compare(value, num);}
        
  //symbol name routines
    TEXT    *name()
                { return (dsp_name); } 
    VOID    name (TEXT *symbol_name) 
                {
                dsp_name = new TEXT[strlen (symbol_name) + 1];
                strcpy (dsp_name, symbol_name); 
                }
 
    TEXT    *decl_txt(); 
    DECL    *find_decl (PAT_INFO *pc_info);
    };
               
// create a hash table on the dsp function type 

DEFINE_HASH (DSP_FUNC, DSP_FUNC_HASH); 
            
// symbol table for dsp functions

class DSP_FUNC_TBL : public DSP_FUNC_HASH { 
public: 
    DSP_FUNC_TBL() : DSP_FUNC_HASH (64) {}
    DSP_FUNC *decl (TEXT *name); 
    }; 
                        
#endif  // DSP_FUNC_HXX 
