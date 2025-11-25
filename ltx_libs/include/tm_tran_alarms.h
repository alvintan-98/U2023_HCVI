/*
 *                 tm_tran_alarms.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 * tm_tran_alarms.h -- Contains transient alarm codes index's to the transient alarm
 *                     table for tm's.  Must be included when using 'tm_alarms.h' or
 *                     tm_sys_alarms.h
 *
 *  Revision History:
 *  
 *  04/28/92    pk      fix message spelling errors found by Alan LaFleur
 *  03-06-92    FLB     Moved TM_MANY_USE_STATES and TM_LARGE_USE_MEM from
 *                          tm_perm_alarms so that they can be cleared.  Otherwise
 *                          the user cannot setup to use the other head's areas.
 *  09-11-90    FLB     Changed TM_INTERRUPT_HANDLER_NOT_INIT... to 
 *                          TM_INTR_HANDLER_NOT_INIT so that TMIDs can be 5 characters
 *                          rather than only 3 without the codes exceeding 32 characters.
 *  07-01-88    jez     Created real thing. 
 *  05-27-88    pbr     Created.
 */

/*     tm_tbox's generic Transient alarms Error Codes (not to exceed 27 char) */

TM_NESTED_EVENTS             
TM_INTR_HANDLER_NOT_INIT
TM_WATCHDOG_TIMEOUT          
TM_MANY_USE_STATES
TM_LARGE_USE_MEM


/*     tm_tbox's generic Transient alarms Error Messages  */

TM_NESTED_EVENTS_M              "nested events have occurred (ltx/tm)"
TM_INTR_HANDLER_NOT_INIT_M      "interrupt handler not initialized (ltx/tm)"
TM_WATCHDOG_TIMEOUT_M           "watchdog timer timed out (ltx/tm)"
TM_MANY_USE_STATES_M            "stored states number exceeded half of total (ltx/tm)"
TM_LARGE_USE_MEM_M              "desired dynamic memory exceeded half of total (ltx/tm)"


