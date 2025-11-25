/*
 *
 *  This source file is the property of LTX Corporation.
 *
 *           Copyright 1985, LTX Corporation
 */
/*
 *  tc_dbg_macros.h - defines macros for conditional compilation of debug code
 */
/*
 *  Revision History:
 *  
 *  02-06-00    cheil   No longer automatically defining DEBUG if Sun TC is
 *                      being built (i.e. when SUNTC_OS is defined)
 *  04-01-93    JHP     Added DEBUG_ON (see explanation below)
 *  09-27-90    AMM     Added _TC_DBG_MACROS_H_ to prevent multiple definition
 *  09-18-90    AMM     Original Coding
 */

#ifndef _TC_DBG_MACROS_H_

/*
 *  Signal that this include is already available to calling file
 */

#define _TC_DBG_MACROS_H_

 
/*
 *  PR_DBG_MSG macro is used to filter out in-house debug code
 * 
 *  The DEBUG_ON macro is intended for use in if statements.  Since it is a 
 *  compile time constant, the microtek compiler will simply remove the 
 *  entire if statement (and its contents) if it is 0.  This allows for a 
 *  simpler and more readable style of debug statements that will use up 
 *  no code space in the non-debuggable versions.  For example: 
 * 
 *      if (DEBUG_ON && debug_pmgr) 
 *          { 
 *          printf ... 
 *          : 
 *          } 
 * 
 *  The above will produce no code if DEBUG_ON == 0
 */

/* 04-28-2003: yux - changed the conditional debug code to depend on DEBUG_ON macro, not
   the debuggable compilation macro ($DEBUG)
*/
/* #define DEBUG_ON 0 */
#if (DEBUG_ON == 1)
#define DEBUG_CODE( c )  c
#else
#define DEBUG_CODE( c )  /* (c) */
#endif

#endif


