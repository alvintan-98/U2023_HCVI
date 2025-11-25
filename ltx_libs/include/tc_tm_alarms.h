/* 
**      This source file is the property of LTX Corporation.
**              Copyright 1993-1994, LTX Corporation, Westwood, MA.
**
**  tc_tm_alarms.h -- definitions for the common TC/TM alarm interface
**
** Revision History:
**
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  11/19/93    pk      SPR #2807, created
**  
*/
#ifndef TC_TM_ALARMS_H
#define TC_TM_ALARMS_H                    

#include "include/ltx_std.h"

/* SPR #2807 - change boolean status type to an LWORD */

#define TC_SHORT_ALARM_STATUS       0
#define TC_LONG_ALARM_STATUS        1
#define TC_LONG_ALARM_CHAN_STATUS   2



typedef struct
    {
    LWORD alarm_code ALIGN_WORD;
    OLD_BOOL channels_present ALIGN_WORD;
    WORD  length ALIGN_WORD;
    } TC_TM_ALARM_DATA;



#endif  /* TC_TM_ALARMS_H */
