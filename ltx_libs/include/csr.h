/*  csr.h   -   header for csr.c
 */ 
/* 
 *          Copyright 1987 - 1988, LTX Corporation
 */
/*
 *  Assumes:
 *
#include <util/ltx_trans_path.h>
 *      #include "include/util.h"
 */

/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  02-06-91    Ruth    - modified for ansi and c++
 *  07-28-88    Dick    - added IMPORTs
 *  07-23-87    Dick    - original
 */

#ifndef CSR_H 
#define CSR_H 

#include "include/util.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

typedef struct csr_info CSR_INFO;

/* Note - This sructure is for internal CSR use only -- use subroutine calls
 *        to get at it.
 */

struct csr_info
    {
    FLIST   *paths;     /* list of path names   */ 
    FLIST   *tail;      /* last elem in list    */
    };  

#ifdef _LTX_PROTOTYPES
#else
        /* _LTX_PROTOTYPES not defined */
#ifdef UTIL_LIB
#endif

#endif
#ifdef  _LTX_CXX
    }
#endif          

#endif

