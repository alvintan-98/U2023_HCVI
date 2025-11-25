//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tm_support.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef TM_SUPPORT_HXX
#define TM_SUPPORT_HXX

#include "include/sms.h"

#define TC_EVEN(x) (((x)&1)?((x)+1):(x))


/* This struct is used to track whether the tm data is already in TC memory
 * and where/how much it is.
 */
typedef struct
    {
    BYTE   *array_begin;
    LWORD  bytes_copied;
    BOOL   tmid_already_seen;
    }    TMID_TC_ARRAY_STRUCT;


/* The following is a quick lookup array.  If there is more than one
 * channel per bank, just add more columns, one for every channel on the bank.
 */
extern WORD sms_list [MAX_SMS_COUNT];

#ifdef UNUSED_CADENCE
extern void cmd_read_sms_var(DSP_HDR *command);
#endif // UNUSED_CADENCE


#define need_swap(tmid) (NO)
BOOL need_swap2 (WORD tmid);


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

