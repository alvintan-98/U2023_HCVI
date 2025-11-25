/* 
**  This header file is the property of LTX Corporation.
**
**          Copyright 1987-1994, LTX Corporation
**
**
**  TM_STATUS_PAGE.H -- generic status page information for all tm's
**  
** Revision History:
**
**  01-04-95    JEC     Removed all alignment macros.
**  01-04-95    JEC     Correct error in alignment macros.
**  11-18-94    JEC     Modified BYTE elements to use ALIGN_BYTE
**  10-12-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
**                          struct alignment on SUNs.
**  11-14-91    skip    ANSI TASK FORCE
**  11-08-89    blk     removed tm data types. 
**  10-10-88    BLK     Create file.
**     
**
*/
#ifndef TM_STATUS_PAGE_H 
#define TM_STATUS_PAGE_H 

#include "include/ltx_std.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


/*----- Union Definitions  -----*/
/* JEC


typedef union
    {
    BYTE     *b ALIGN_WORD;
    WORD     *w ALIGN_WORD;
    LWORD    *l ALIGN_WORD;
    FLOAT    *f ALIGN_WORD;
    DOUBLE   *d ALIGN_WORD;
    INT      *i ALIGN_WORD; 
    BOOL     *bl ALIGN_WORD;
    LCOUNT   *lc ALIGN_WORD;
    BYTE    **bp ALIGN_WORD;
    WORD    **wp ALIGN_WORD;
    LWORD   **lp ALIGN_WORD;
    FLOAT   **fp ALIGN_WORD;
    DOUBLE  **dp ALIGN_WORD;
    INT     **ip ALIGN_WORD;
    BOOL    **blp ALIGN_WORD;
    LCOUNT  **lcp ALIGN_WORD;
    LWORD     val ALIGN_WORD;
    } PTR;    


*/

#ifdef _LTX_CXX
    }
#endif

#endif /* TM_STATUS_PAGE_H  */

