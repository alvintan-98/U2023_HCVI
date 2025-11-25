/* 
 *  use_set.cxx  --  implementation of routines that keep track of bits used 
 *                    to identify declarations 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732 
 *  11-30-93    alb     changed alloc_bit to allow growing of use_set by
 *                      more than 16 bits
 *  08-Mar-92   JHP     added dump()
 *  05-Nov-91   EYM     Made alloc_bit() allocate the use_bit from DECL.
 *  13-May-91   JHP     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/sts.hxx"
#include "include/use_set.hxx" 
#include "include/pat_buff.hxx"
 
/*-h-   INT USE_SET::alloc_bit () 
 * 
 *      alloc_bit allocates a free bit and returns it.  If the bit will not  
 *      fit in the use set in each vector, the size of the use set is increased  
 *      so that it will fit.
 */ 
 
INT USE_SET::alloc_bit (DECL *decl) 
{
    INT bit; 

    STS sts(STS_DIE);
  //allocate the bit for this declaration
    if ( (bit = decl->u_bit()) )
        tbl.alloc(bit, sts);
    else
        bit = (INT) tbl.alloc(sts); 

    tbl.set (bit, decl, sts);
 
  //if the use set size has been exceeded 
    while (bit > max_vect_bit) 
        { 
        max_vect_bit += GROW_VECT_SIZE; 
        pat_buff->resize_vect_use_set (GROW_VECT_SIZE/8); 
        }

    return (bit); 
}
          
/*-h-   VOID USE_SET::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      Dumps the use set information to the specified strm.  This consists of 
 *      the bit to decl correspondence 
 */ 
 
VOID USE_SET::dump (STRM &strm) 
{ 
    LCOUNT      i; 
 
    for (i = 0; i <= tbl.max_alloc(); i++) 
        { 
        if (tbl[i]) 
            strm.printf ("Bit %3d - %s\n", i, tbl[i]->decl_txt()); 
        } 
    strm.printf ("\nmax_vect_bit = %d\n\n", max_vect_bit); 
}
