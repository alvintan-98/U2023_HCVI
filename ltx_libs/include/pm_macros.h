/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1990, LTX Corporation
 */
/*
 * pm_macros.h    -- file which defines the global macros used by the pacemaker driver.
 * 
 *  assumes:
 */
/*
 *  Revision History:
 *  
 *  12-10-91    FLB     Added multiple inclusion protection.
 *  09-28-90    AMM     Because this file depends on DEBUG, and DEBUG is force
 *                          defined in tc_dbg_macros.h, I added a check to be
 *                          sure that tc_dbg_macros has been included.
 *  09-27-90    AMM     Added DEBUG and non-DEBUG versions of macros and defs
 *  09-21-90    FLB     Added PM_DBG_DUT_MUX, and DBG_PM_DUT_MUX to control debug
 *                          output for the dut_mux section of the driver.
 *  02-05-90    FLB     Original file.
 */
#ifndef PM_MACROS_H
#define PM_MACROS_H

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
/* The macros in this file were created so that the conditionals could easily be 
 * changed globally.
 */
/* The following definitions are meant to allow using various bits in the debug_pm
 * variable to modify the amount of debug output produced so that it will be easier
 * to read through it and to prevent excessive slowing of the code's execution.
 */

#ifdef DEBUG
#include <util/ltx_trans_path.h>
#include "include/tc_setdbg.ph"
#endif

#define PM_DBG_CLK_GEN      0x0002
#define PM_DBG_CNTRS        0x0004
#define PM_DBG_EVENTS       0x0008
#define PM_DBG_LINES        0x0010
#define PM_DBG_TIMELINES    0x0020
#define PM_DBG_STATUS       0x0040
#define PM_DBG_INTERRUPT    0x0080
#define PM_DBG_BIDIR        0x0100
#define PM_DBG_DUT_MUX      0x0200
#define PM_DBG_RESOURCES    0x0800
#define PM_DUMP_DATA        0x1000

/* The following macro is used to announce the call of a PM opcode or cookie routine
 * which is assumed to be called by the dispatcher.  Is takes a string used
 * to identify the routine, and conditionally prints it to STDOUT.
 */

#ifdef  DEBUG

#define Announce_PM_OP(opid_str)    \
    if (debug_pm)                            \
        printf(" PM: %s\n", (opid_str));

#define Announce_PM_Cookie(ckid)    \
    if (debug_pm)                            \
        printf(" PM: Exec Cookie 0x%02x\n", (ckid));

/* The following is used in place of an 'if' statement to check for a debug flag
 */
#define If_DBG_PM(f)    if (debug_pm & (f))

/* The following is used in place of an 'if' statement to check for a debug flag
 * indicating that output should come from the interrupt service routine.  It is
 * done this way in case another flag other than debug_pm should also be checked.
 */
#define If_DBG_PM_INTERRUPT if (debug_pm & (PM_DBG_INTERRUPT))

#define DBG_PM_CLK_GEN      (debug_pm & (PM_DBG_CLK_GEN))
#define DBG_PM_CNTRS        (debug_pm & (PM_DBG_CNTRS))
#define DBG_PM_EVENTS       (debug_pm & (PM_DBG_EVENTS))
#define DBG_PM_LINES        (debug_pm & (PM_DBG_LINES))
#define DBG_PM_TIMELINES    (debug_pm & (PM_DBG_TIMELINES))
#define DBG_PM_STATUS       (debug_pm & (PM_DBG_STATUS))
#define DBG_PM_INTERRUPT    (debug_pm & (PM_DBG_INTERRUPT))
#define DBG_PM_BIDIR        (debug_pm & (PM_DBG_BIDIR))
#define DBG_PM_DUT_MUX      (debug_pm & (PM_DBG_DUT_MUX))
#define DBG_PM_RESOURCES    (debug_pm & (PM_DBG_RESOURCES))
#define DUMP_PM_DATA        (debug_pm & (PM_DUMP_DATA))

#define DBG_PM_CLOCKS       (debug_pm & (PM_DBG_LINES || PM_DBG_CNTRS))

#else

#define Announce_PM_OP(opid_str)
#define Announce_PM_Cookie(ckid)
#define If_DBG_PM(f)
#define If_DBG_PM_INTERRUPT
#define DBG_PM_CLK_GEN      0
#define DBG_PM_CNTRS        0
#define DBG_PM_EVENTS       0
#define DBG_PM_LINES        0
#define DBG_PM_TIMELINES    0
#define DBG_PM_STATUS       0
#define DBG_PM_INTERRUPT    0
#define DBG_PM_BIDIR        0
#define DBG_PM_DUT_MUX      0
#define DBG_PM_RESOURCES    0
#define DUMP_PM_DATA        0

#define DBG_PM_CLOCKS       0

#endif

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* PM_MACROS_H */

