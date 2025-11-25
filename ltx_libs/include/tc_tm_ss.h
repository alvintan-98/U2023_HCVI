/*
**      This source file is the property of LTX Corporation.
**              Copyright 1990-1994, LTX Corporation, Westwood, MA.
**
**  include/tc_tm_ss.h  ---  Header file for TC drivers' stored states.
**  
** Revision History:
**
**  02-04-19    phu     Removed ALIGN_WORD/ALIGN_BYTE from sturcture defs.
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  12-10-91    FLB     Added multiple inclusion protection.
**  09-04-90    FLB     Originated file to provide TC drivers with stored states.
*/
#ifndef TC_TM_SS_H
#define TC_TM_SS_H

#include "include/ltx_std.h"

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 

typedef struct
    {
        WORD    state_rec_size ;
        WORD    number_of_states ;
        WORD    table[1] ;      /* actually many more than 1 */
    } TC_TM_SS_T ;


/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* TC_TM_SS_H */

