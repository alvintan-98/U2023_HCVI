/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 */                 
/* 
 * sds_sts.h  -- Contains defines for SDC/SDS status information
 */
/* Assumes:
 *
 *  "include/status.h"
 *
 *  Revision History:
 *  
 *  12-20-89    FLB     Created file from /user/bet/sds_tm/include/sds_sts.h in 
 *                          preparation for STE being able to become co-resident
 *                          in the system software.  Messages were geussed at for
 *                          now, they will have to be corrected when they start being
 *                          used.
 */

#define STE_NOT_ENTRY       (STE_STS + 0x02)
#define STE_NOT_ENTRY_M     "not an entry point (ltx/ste)"
#define STE_BAD_LEN         (STE_STS + 0x03)
#define STE_BAD_LEN_M       "bad length (ltx/ste)"
#define STE_BAD_BOUNDS      (STE_STS + 0x04)
#define STE_BAD_BOUNDS_M    "out of bounds (ltx/ste)"
#define STE_NO_PATTERN      (STE_STS + 0x05)
#define STE_NO_PATTERN_M    "no pattern found (ltx/ste)"
#define STE_BAD_PATTERN     (STE_STS + 0x06)
#define STE_BAD_PATTERN_M   "bad pattern (ltx/ste)"
#define STE_NOT_LOADED      (STE_STS + 0x07)
#define STE_NOT_LOADED_M    "not loaded (ltx/ste)"
#define STE_NOT_LOOPING     (STE_STS + 0x08)
#define STE_NOT_LOOPING_M   "not looping (ltx/ste)"
#define STE_TM_TIMEOUT      (STE_STS + 0x09)
#define STE_TM_TIMEOUT_M    "tm timeout (ltx/ste)"
