#ifdef CLASS_DOC 
 
NAME
    EXPR_TABLE
 
BASE CLASS 
    TBL 

SYNOPSIS 
    EXPR_TABLE  LABEL_TABLE() 
                LCOUNT      add_expr (E_REF_LIST *er, STS &sts) 
                VOID        add_expr (LCOUNT index, E_REF_LIST *er, STS &sts) 
                VOID        free (LCOUNT index, STS &sts) 
                VOID        dump (STRM &strm); 
                VOID        mod() 
                VOID        clear_mod() 
                VOID        write (STRM &strm, STS &sts) 
                VOID        incr_load (STRM &strm, STS &sts)
 
    TBL 
                E_REF_LIST  *operator[] (LCOUNT index) 
                VOID        set (LCOUNT index, E_REF_LIST *val, STS &sts)
                VOID        order_free_list() 
                LCOUNT      max_alloc() 

DATA TYPES 
    E_REF_LIST  - list of expression opcodes (see e_ref.hxx)

DESCRIPTION
    The expression table stores all of the expressions used within a pattern. 
    There is one expression table for each pattern.  Each expression is 
    identified by an index into the expression table provided by alloc().  This 
    index is used to identify the expression wherever it is used.

    Many of the methods are inherited from the TBL class.  More information on 
    each of these methods can be found there.

METHODS 
    EXPR_TABLE() 
 
        Creates an empty expression table.   
 
    LCOUNT add_expr (E_REF_LIST *er, STS &sts) 
 
        Adds the specified expression to the table and returns its index.  Marks the 
        table as modified.  This should be called rather than TBL::alloc().
 
    VOID add_expr (LCOUNT index, E_REF_LIST *er, STS &sts) 
 
        Adds the specified expression to the table at the specified index.  It is an  
        error for this index to have been previously allocated.  Marks the table as 
        modfified. 
 
    VOID free (LCOUNT index, STS &sts) 
 
        Frees up the specified index for future use.  Marks the table as  
        modified. 
 
    VOID dump (STRM &strm); 
 
        dumps information about the table to the specified strm 
 
    VOID mod() 
 
        Returns YES if the table has been modified since it was last loaded, 
        NO otherwise. 
 
    VOID clear_mod() 
 
        Clears the modified flag.  Should be used when the table is loaded.

    VOID write (STRM &strm, STS &sts)

        Writes the expression table to the specified strm in the form of a  
        EXPR_TBL_TYPE_REC (as described in object_file.hxx) 
 
    VOID incr_load (STRM &strm, STS &sts) 
 
        If the label table has been modified, writes the expression table exactly 
        as write().  Otherwise does nothing.

SEE ALSO 

KEYWORDS 
 
REVISION HISTORY 
 
    02-07-93    alb     initialized member num_expr_elem to 0 in constructor
    03-Mar-92   JHP     Created

    Copyright 1990-1992, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef EXPR_TABLE_HXX 
#define EXPR_TABLE_HXX
 
#include <util/ltx_trans_path.h>
#include "include/e_ref.hxx"
#include "include/tbl.hxx" 
#include "include/sts.hxx" 
#include "include/strm.hxx"
 
class EXPR_TABLE : public E_REF_LIST_TBL 
    { 
    BOOL    modified;           // YES when table has been modified since its  
                                // last load 
    LCOUNT  num_expr_elem;      // number of expression elements in the table
public: 
    EXPR_TABLE() : E_REF_LIST_TBL ((64 * 1024), 100, 100, SKIP_INDEX_0)
                    { modified = YES; num_expr_elem = 0;}  
    LCOUNT      add_expr (E_REF_LIST *er, STS &sts)
                    { 
                    modified = YES; 
                    num_expr_elem += er->len();
                    LCOUNT index = E_REF_LIST_TBL::alloc (sts); 
                    if (sts.ok()) 
                        set (index, er, sts); 
                    return (index);
                    }
    VOID        add_expr (LCOUNT index, E_REF_LIST *er, STS &sts)
                    { 
                    modified = YES; 
                    num_expr_elem += er->len();
                    E_REF_LIST_TBL::alloc (index, sts);
                    if (sts.ok()) 
                        set (index, er, sts); 
                    }
    LCOUNT      alloc (STS &sts) 
                    {  
                    sts.error (STS_ERROR, "Call to EXPR_TABLE::alloc() rather than add_expr()"); 
                    return (0); 
                    }
    VOID        alloc (LCOUNT, STS &sts) 
                    { sts.error (STS_ERROR, "Call to EXPR_TABLE::alloc() rather than add_expr()"); }
    VOID        free (LCOUNT index, STS &sts) 
                    { 
                    modified = YES; 
                    num_expr_elem -= operator[] (index)->len();
                    E_REF_LIST_TBL::free (index, sts); 
                    }
    VOID        dump (STRM &strm); 
    BOOL        mod() 
                    { return (modified); } 
    VOID        clear_mod() 
                    { modified = NO; }
    VOID        write (STRM &strm, STS &sts); 
    VOID        incr_load (STRM &strm, STS &sts);
    };                     
 
#endif  // EXPR_TABLE
