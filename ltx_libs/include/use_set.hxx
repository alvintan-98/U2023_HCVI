#ifdef CLASS_DOC 
 
NAME
    USE_SET - manages the bits used to describe commonly used declarations
 
BASE CLASS 
    none

SYNOPSIS 
    USE_SET 
            USE_SET() 
        INT             alloc_bit (DECL *decl) 
        VOID            dealloc_bit (INT bit) 
        DECL            *find_decl (INT bit)
        VOID            init_vector_size (INT bit) 
        INT             byte_size() 
        VOID            dump (STRM &strm)

DESCRIPTION
    In the incremental compiler it is necessary to keep track of all of the 
    statements that use a declaration.  Certain declarations (such as formats) 
    are used so often in vectors that a list of statement pointers is too  
    memory intensive to be practical.   
 
    To reduce the memory used, commonly used declarations are identified by 
    a bit within a set included with each vector.  The USE_SET class keeps track 
    of what bits are allocated and to which DECL they are allocated

    The use_set is stored within the varying data portion of each vector.  The 
    use_set is initially size to provide a fair amount of free bits, but it 
    may well fill up.  When this happens, alloc_bit() uses the resize_vect_use_set() 
    method of PAT_BUFF to resize the use_set. 
 
    For the purpose of this class, bits are numbered 1 through N.  0 is not a 
    valid bit number.

METHODS 
    USE_SET() 
 
        Initializes an empty use_set.  All bits are assummed to be available 
        for allocation.
     
    INT alloc_bit (DECL *decl)
 
        Allocates a bit to identify the specified declaration.  If the bit  
        will not fit in the set allocated in each vector, changes the size of  
        each vector in PAT_BUFF to accomodate the new bit.
 
    VOID dealloc_bit (INT bit) 
 
        Deallocates the specified bit and makes it available for future calls 
 
    DECL *find_decl (INT bit) 
 
        Finds the declaration that corresponds to bit.  Returns NULL if bit 
        is not currently used 
 
    INT init_vector_size (INT bit) 
 
        Sets the initial size of the use set for each vector to bit.  bit 
        will be rounded up to a multiple of 16 (so that the set will be word 
        aligned).  init_vector_size() should only be called before any vectors 
        have been allocated.  If a vector has already been allocated, it will  
        not have the correct size.
     
    INT byte_size() 
 
        returns the size in bytes of the use_set in each vector.

    VOID dump (STRM &strm) 
 
        dumps the use set to the specified strm.

SEE ALSO 
    lman decl 
    lman pat_info

KEYWORDS 
    use_set     - use set declarations statements 

REVISION HISTORY 

    08-Mar-92   JHP     Added dump()
    13-May-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef USE_SET_HXX 
#define USE_SET_HXX
 
 
#include <util/ltx_trans_path.h>
#include "include/kset.hxx" 
#include "include/decl.hxx"
#include "include/decl_tbl.hxx"
 
const INT INIT_VECT_SIZE    = 16;       // initialize size (bits) of vector use set 
const INT GROW_VECT_SIZE    = 16;       // number of bits to grow vector by  

class USE_SET { 
    DECL_TBL    tbl;            // table indexed by bit number of declarations
    INT         max_vect_bit;   // maximum bit that will fit in each vector 
public: 
    USE_SET() : tbl (1024, 32, 32, SKIP_INDEX_0)
                    { max_vect_bit = INIT_VECT_SIZE; }
    INT         alloc_bit (DECL *decl);
    VOID        dealloc_bit (INT bit)  
                    { STS sts; tbl.free (bit, sts); } 
    DECL        *find_decl (INT bit) 
                    { return (tbl[bit]); } 
    VOID        init_vector_size (INT bit) 
                    { max_vect_bit = ((bit + 31) & 0xFFF0); } 
    INT         byte_size()     \
                    { return (max_vect_bit / 8); }
    VOID        dump (STRM &strm);
}; 
 
#endif
