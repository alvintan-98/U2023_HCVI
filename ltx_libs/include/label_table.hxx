#ifdef CLASS_DOC 
 
NAME
    LABEL_TABLE
 
BASE CLASS 
    TBL 

SYNOPSIS 
    LABEL_TABLE LABEL_TABLE() 
                LCOUNT      alloc (STS &sts) 
                VOID        alloc (LCOUNT index, STS &sts) 
                VOID        free (LCOUNT index, STS &sts) 
                VOID        dump (STRM &strm); 
                VOID        mod() 
                VOID        clear_mod() 
                VOID        modify()
                VOID        write (STRM &strm, STS &sts) 
                VOID        incr_load (STRM &strm, STS &sts)
 
    TBL 
                PSYM_LABEL  *operator[] (LCOUNT index) 
                VOID        set (LCOUNT index, PSYM_LABEL *val, STS &sts)
                VOID        order_free_list() 
                LCOUNT      max_alloc() 

DATA TYPES 
    PSYM_LABEL  - pattern symbol label class.  See psym.hxx for complete description

DESCRIPTION
    The label table stores all of the labels defined within a pattern.  There 
    is one label table for each pattern.  Each label is identified by an index 
    provided through alloc().  This index is used to identify the label  
    throughout the pattern.

    Many of the methods are inherited from the TBL class.  More information on 
    each of these methods can be found there.

METHODS 
    LABEL_TABLE() 
 
        Creates an empty label table.   
 
    LCOUNT alloc (STS &sts) 
 
        Allocates and returns the next free label index in the table.  Marks 
        the table as modified 
 
    VOID alloc (LCOUNT index, STS &sts) 
 
        Allocates the specified index in the label table.  It is an error for 
        this index to have been previously allocated.  Marks the table as 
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

    VOID modify() 
 
        Sets the modified flag.  Set by a caller to insure that the label 
        table will get loaded on the next incremental load.  Currently called 
        when dpm cycle labels change value (which can happen without any vectors 
        that declare a label being touched

    VOID write (STRM &strm, STS &sts)

        Writes the label table to the specified strm in the form of a  
        LBL_TBL_TYPE_REC (as described in object_file.hxx) 
 
    VOID incr_load (STRM &strm, STS &sts) 
 
        If the label table has been modified, writes the label table exactly 
        as write().  Otherwise does nothing.

SEE ALSO 

KEYWORDS 
 
REVISION HISTORY 
 
    09-Apr-93   JHP     Added modify() method to mark the label table as 
                        modified for incremental load
    02-Mar-92   JHP     Created

    Copyright 1990-1992, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef LABEL_TABLE_HXX 
#define LABEL_TABLE_HXX
 
#include <util/ltx_trans_path.h>
#include "include/psym.hxx"
#include "include/tbl.hxx" 
#include "include/sts.hxx" 
#include "include/strm.hxx"
 
// create a table of pointers to PSYM_LABEL 
DEFINE_TBL (PSYM_LABEL); 
 
class LABEL_TABLE : public PSYM_LABEL_TBL 
    { 
    BOOL    modified;       // YES when table has been modified since its  
                            // last load 
public: 
    LABEL_TABLE() : PSYM_LABEL_TBL ((64 * 1024), 100, 100, SKIP_INDEX_0)
                    { modified = YES; }  
    LCOUNT      alloc (STS &sts) 
                    { 
                    modified = YES; 
                    return (PSYM_LABEL_TBL::alloc (sts)); 
                    } 
    VOID        alloc (LCOUNT index, STS &sts) 
                    { 
                    modified = YES; 
                    PSYM_LABEL_TBL::alloc (index, sts);  
                    } 
    VOID        free (LCOUNT index, STS &sts) 
                    { 
                    modified = YES; 
                    PSYM_LABEL_TBL::free (index, sts); 
                    }
    VOID        dump (STRM &strm); 
    BOOL        mod() 
                    { return (modified); } 
    VOID        clear_mod() 
                    { modified = NO; }
    VOID        modify() 
                    { modified = YES; }
    VOID        write (STRM &strm, STS &sts); 
    VOID        incr_load (STRM &strm, STS &sts);
    };                     
 
#endif  // LABEL_TABLE
