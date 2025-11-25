#ifndef PPC603_FAULTS_H
#define PPC603_FAULTS_H

/*
 *                 ppc603_faults.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997, LTX Corporation
 *
 *
 * ppc603_faults.h -- Contains fault codes index's to the fault_table for tm's.
 *                Must be included when using 'tm_alarms.h' or
 *                tm_sys_alarms.h
 *
 *  Revision:
 *
 *      97-09-01    pk     dummy edit in an attempt to convince clearcase to check in this file
 *      97-07-30    pk     created
 */

/*     ppc603's Fault Error Codes  */

/*  Status code name    -- FAULT_INFO = <tc_flag value> */
/*                                       (see tm_flt.h) */

PPC603_BAD_GB_DATA                 -- FAULT_INFO = FLT_NO_RELOAD  
PPC603_BAD_LCL_VAR_MAX             -- FAULT_INFO = FLT_NO_RELOAD  
PPC603_INVALID_LCL_VAR             -- FAULT_INFO = FLT_NO_RELOAD
PPC603_BAD_CAL_FACTOR_OFFSET       -- FAULT_INFO = FLT_NO_RELOAD  
PPC603_MATH_BAD_FP_OPER            -- FAULT_INFO = FLT_NO_RELOAD
PPC603_MATH_DIV_BY_ZERO            -- FAULT_INFO = FLT_NO_RELOAD
PPC603_MATH_BAD_LOG_RNG            -- FAULT_INFO = FLT_NO_RELOAD
PPC603_LCL_VAR_DEPTH_EXCEEDED      -- FAULT_INFO = FLT_NO_RELOAD
PPC603_UNEXPECTED_ERROR            -- FAULT_INFO = FLT_RELOAD_DRVR 

/*     ppc603's fault Error Messages  */

PPC603_BAD_GB_DATA_M               "bad global mode command (ltx/ppc603)"
PPC603_BAD_LCL_VAR_MAX_M           "illegal max local var specified (ltx/ppc603)"
PPC603_INVALID_LCL_VAR_M           "invalid local variable number specified (ltx/ppc603)"
PPC603_BAD_CAL_FACTOR_OFFSET_M     "Cal Factor Offset < 0 || > MAX (ltx/ppc603)"
PPC603_MATH_BAD_FP_OPER_M          "FPU floating-point operand error (ltx/ppc603)"
PPC603_MATH_DIV_BY_ZERO_M          "FPU divide by zero detected (ltx/ppc603)"
PPC603_MATH_BAD_LOG_RNG_M          "bad log range (ltx/ppc603)"
PPC603_LCL_VAR_DEPTH_EXCEEDED_M    "indexed local variable depth exceeded (ltx/ppc603)"
PPC603_UNEXPECTED_ERROR_M          "fatal software error while handling alarms (ltx/ppc603)"

#endif  /* PPC603_FAULTS_H */

