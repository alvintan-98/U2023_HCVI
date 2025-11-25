/*
 *                 tm_perm_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 * tm_perm_alarms.h -- Contains permanemt alarm codes index's to the permanent alarm
 *                     table for tm's.  Must be included when using 'tm_alarms.h' or
 *                     tm_sys_alarms.h
 *
 *  Revision History:
 *  
 *  Mar-06-92   FLB     Moved TM_MANY_USE_STATES and TM_LARGE_USE_MEM to
 *                          tm_tran_alarms so that they can be cleared.  Otherwise
 *                          the user cannot setup to use the other head's areas.
 *  May-03-90   ejg     Updates for microtek compiler
 *  Jul-01-88   jez     Created real thing.
 *  May-27-88   pbr     Created.
 */

/*     tm_tbox's generic Permanent alarms Error Codes  */

TM_ILLEGAL_TIMER_PERIOD    
TM_ILLEGAL_ALARM_STS_CODE


/*     tm_tbox's generic Permanent alarms Error Messages  */

TM_ILLEGAL_TIMER_PERIOD_M       "illegal timer period (ltx/tm)"
TM_ILLEGAL_ALARM_STS_CODE_M     "illegal alarm status code (ltx/tm)"
