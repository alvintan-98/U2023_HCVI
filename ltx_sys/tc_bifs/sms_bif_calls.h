/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * sms_bif_calls.h --
 *
 * 02-08-02  sumi move non-sms functions to include/bestfit.ph  
 *
 *
 * 02-10-22  kyo Moved ADC and DAC prototypes to calcfct.h
 * 02-08-18  son Added ADC and DAC prototypes
 * 00-11-02  jjl added pick_segments prototypes 
 * 00-08-25  jjl added pick_elements prototypes
 *
 * 00-08-23  jjl  Added linear_regression/best_fit_line bif
 *******************************************************************************
 */

#ifndef SMS_BIF_CALLS_H 
#define SMS_BIF_CALLS_H 

#include "include/ltx_std.h"

extern VOID wait_sms_ap_done(VOID);
#ifdef UNUSED_CADENCE
extern VOID cmd_read_sms_var(DSP_HDR *command);
#endif // UNUSED_CADENCE
extern VOID read_sms_array(VOID);
extern VOID query_sms_wait(VOID);
#endif
