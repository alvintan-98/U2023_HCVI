/* 
 * conf.h - conformant array constants and types used by the TC 
 */
/*
 *  Revision History:
 *
 *  04-22-02    phud    Removed ALIGN_WORD from struct defs.
 *  03-29-94    alski   Added ALIGN_WORD to structs.
 *  10-15-91    FLB     Removed unnecessary inclusions of files statpage.h and 
 *                          set_defs.h since they are not needed in this file and
 *                          are causing problems in the TCOS!
 */

#ifndef CONF_H
#define CONF_H

#include "ltx_std.h"
         
#ifdef  _LTX_CXX
    extern "C" {
#endif

 
typedef struct conf_descr CONF_DESCR;

struct conf_descr { 
    LWORD   size ;           /* total size of the conformant (bytes) */
    LWORD   elem_size ;      /* size of each element (bytes) */
    LWORD   num_dim ;        /* number of dimensions */
    LWORD   dim_sizes[1] ;   /* number of elements in the first dimension */
           /*    :         :              number of elements in additonal dimensions */
    }; 

#ifdef  _LTX_CXX
    }
#endif


#endif
