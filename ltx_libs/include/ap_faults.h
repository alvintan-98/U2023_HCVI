/*
 *                 ap_faults.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1988, LTX Corporation
 *
 *
 * ap_faults.H -- Contains fault codes index's to the fault table for the 
 *                ap driver
 *
 *                NOTE: This file is only to be used by the tool that creates 
 *                      ap_sts.h header file.
 *
 *  Revision: 
 *      97-03-14    rice    Changed AP_BAD_FV_ARRAY_SIZE to AP_BAD_F_ARRAY_SIZE
 *				 for use with both FV and FI faults.
 *      07-17-92    tga     Added AP_BAD_FV_ARRAY_SIZE.
 *      10-02-90    yur     Added AP_HA_ZERO_AVER and AP_HA_ZERO_SEC_PASSES
 *      11-20-89    DST     Changes for <tm>_alarm_init.blt.c functionality
 *      11-14-88    pbr     Created file.
 *
 */

/*     User TM  Driver Specific Fault Error Code indexs  */

/*  Status code name    -- FAULT_INFO = <tc_flag value> */
/*                                       (see tm_flt.h) */

AP_BAD_GB_DATA          -- FAULT_INFO = FLT_NO_RELOAD
AP_ONLY_CTRL1           -- FAULT_INFO = FLT_NO_RELOAD
AP_BAD_AVERAGE          -- FAULT_INFO = FLT_NO_RELOAD
AP_PINCARD_FAULT        -- FAULT_INFO = FLT_NO_RELOAD
AP_BAD_DPAT_LEN         -- FAULT_INFO = FLT_NO_RELOAD
AP_UNEXPECTED_CMD       -- FAULT_INFO = FLT_NO_RELOAD
AP_ILL_CMD_F_MODE       -- FAULT_INFO = FLT_NO_RELOAD 
AP_HA_ZERO_AVER         -- FAULT_INFO = FLT_NO_RELOAD 
AP_HA_ZERO_SEC_PASSES   -- FAULT_INFO = FLT_NO_RELOAD 
AP_BAD_F_ARRAY_SIZE     -- FAULT_INFO = FLT_NO_RELOAD 

/*     User TM Driver Specific Fault Error Messages  */


AP_BAD_GB_DATA_M        "bad global mode command (ltx/ap)"
AP_ONLY_CTRL1_M         "illegal operation for chans > 24 (intern/ap)"
AP_BAD_AVERAGE_M        "attempt to average 0 times (ltx/ap)"
AP_PINCARD_FAULT_M      "mixed old/new pincards in system (ltx/ap)"
AP_BAD_DPAT_LEN_M       "illegal ap digital pattern length (ltx/ap)"
AP_UNEXPECTED_CMD_M     "bad ap digital protocol, expecting timeline (ltx/ap)"
AP_ILL_CMD_F_MODE_M     "illegal command in fast mode,expecting clear ap (ltx/ap)"
AP_HA_ZERO_AVER_M       "zero averages is illegal (ltx/ap)"
AP_HA_ZERO_SEC_PASSES_M "zero second passes is illegal (ltx/ap)"   
AP_BAD_F_ARRAY_SIZE_M   "number of channels > size of float array (ltx/ap)" 


