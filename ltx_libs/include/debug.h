/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1987 - 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/

/*  debug.h     - include file for debug.c
 */
/*
 *  Assumes:
 *      include "include/util.h"
 */   

/*
 *  Revision History:
 *  
 *  11-11-91    FLB     Added typedefs DBG_PR_FCT_PTR & DBG_PANIC_FCT_PTR and their uses.
 *  11-08-91    jfs     Altered prototype fo routines which can be set up in
 *                          dbg_set_panic.
 *  09-19-91    FLB     Altered prototype of dbg_pr to declare only the format parameter
 *                          since that is how the routine is meant to be used.
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *                      Moved function prototyypes installed here by EYM to new file
 *                          ltx2_debug.h where they actually belong.
 *  02-05-91    EYM     - modified for ansi c and c++
 *  04-10-90    JHP     - added DFLG_TIMING
 *  08-23-88    Dick    - added DFLG_BNR
 *  08-05-88    Dick    - added DFLG_GRI, DFLG_CALC, DFLG_SIZING, 
 *                        DFLG_EVENTS
 *  05-16-88    Dick    - added DFLG_DLOG, DFLG_ICM, DFLG_CL
 *  05-05-88    Dick    - added DFLG_ALL
 *  03-30-88    Dick    - added DFLG_RECS
 *  01-28-88    Dale    - added subsystem flags
 *  10-28-87    Dick    - added mm debug switch
 */

#pragma once

#include "ltx_std.h"
                                                         
#ifndef DEBUG_H
#define DEBUG_H


#define DBG_ON          0x01

/* Subsystem debug flag */
                                           
#define DFLG_CPR        BIT0    /* -dcpr   CPR              */
#define DFLG_MBX        BIT1    /* -dmbx   Mailbox           */
#define DFLG_TKN        BIT2    /* -dtkn   Token            */
#define DFLG_DPM        BIT3    /* -ddpm   Dialog Menus     */
#define DFLG_DLOG       BIT4    /* -ddlog  Dlog routines    */ 
#define DFLG_ICM        BIT5    /* -dicm   Icm calls        */
#define DFLG_CL         BIT6    /* -dcl    Command Line     */
#define DFLG_GRI        BIT7    /* -dgri   Graphics input   */
#define DFLG_BNR        BIT8    /* -dbnr   Banner routines  */
                                                                            
/* Debug flag bits */  

#define DFLG_DEBUG      BIT0    /* -d       general debug                   */
#define DFLG_ARGS       BIT1    /* -da      Print out arguments             */
#define DFLG_CMDS       BIT2    /* -dc      Command dispatcher              */
#define DFLG_DATA       BIT3    /* -dd      print data                      */ 
#define DFLG_MSGS       BIT4    /* -dm      messages sent and received      */
#define DFLG_NAMES      BIT5    /* -dn      Print out any pathnames used    */ 
#define DFLG_RTNS       BIT6    /* -dr      Routines called from Dispatcher */
#define DFLG_WARNINGS   BIT7    /* -dw      Warnings for other than /ltx/...*/
#define DFLG_MM         BIT8    /* -dmm     Memory Management               */
#define DFLG_INPUT      BIT9    /* -di      Input routines                  */
#define DFLG_OUTPUT     BIT10   /* -do      Output routines                 */
#define DFLG_PAD        BIT11   /* -dp      Create pad for debug output     */
#define DFLG_RECS       BIT12   /* -drec    Individual record information   */
#define DFLG_DP         BIT13   /* -ddp     Dialog Events etc.              */
#define DFLG_CALC       BIT14   /* -dC      Calculations (-dcalc)           */
#define DFLG_SIZING     BIT15   /* -ds      Sizing or re-sizing             */
#define DFLG_IDS        BIT16   /* -d?      MBX id alloc and lists          */  
#define DFLG_EVENTS     BIT17   /* -de      Events, event handlers          */
#define DFLG_TIMING     BIT18   /* -dt      Timing information              */
#define DFLG_HELP       BIT31   /* -d?      Print debug usage               */ 
#define DFLG_ALL        (~DFLG_HELP)

/* Convenient macros for testing for subsystem debug flags */

#define DEBUG_BNR       (dbg_sflags & DFLG_BNR)
#define DEBUG_CL        (dbg_sflags & DFLG_CL) 
#define DEBUG_CPR       (dbg_sflags & DFLG_CPR)
#define DEBUG_DLOG      (dbg_sflags & DFLG_DLOG)
#define DEBUG_DPM       (dbg_sflags & DFLG_DPM)
#define DEBUG_GRI       (dbg_sflags & DFLG_GRI)
#define DEBUG_ICM       (dbg_sflags & DFLG_ICM)
#define DEBUG_MBX       (dbg_sflags & DFLG_MBX)
#define DEBUG_TKN       (dbg_sflags & DFLG_TKN)   

/* Convenient macros for testing for debug flags */
             
#define DEBUG_GENERAL   (dbg_flags & DFLG_DEBUG)
#define DEBUG_MSGS      (dbg_flags & DFLG_MSGS)
#define DEBUG_DATA      (dbg_flags & DFLG_DATA) 
#define DEBUG_CMDS      (dbg_flags & DFLG_CMDS)
#define DEBUG_RTNS      (dbg_flags & DFLG_RTNS) 
#define DEBUG_WARNINGS  (dbg_flags & DFLG_WARNINGS)
#define DEBUG_NAMES     (dbg_flags & DFLG_NAMES)  
#define DEBUG_ARGS      (dbg_flags & DFLG_ARGS)
#define DEBUG_MM        (dbg_flags & DFLG_MM)
#define DEBUG_INPUT     (dbg_flags & DFLG_INPUT)
#define DEBUG_OUTPUT    (dbg_flags & DFLG_OUTPUT)
#define DEBUG_PAD       (dbg_flags & DFLG_PAD)
#define DEBUG_HELP      (dbg_flags & DFLG_HELP)
#define DEBUG_RECS      (dbg_flags & DFLG_RECS) 
#define DEBUG_DP        (dbg_flags & DFLG_DP)
#define DEBUG_IDS       (dbg_flags & DFLG_IDS)
#define DEBUG_CALC      (dbg_flags & DFLG_CALC)
#define DEBUG_EVENTS    (dbg_flags & DFLG_EVENTS)
#define DEBUG_SIZING    (dbg_flags & DFLG_SIZING)
#define DEBUG_TIMING    (dbg_flags & DFLG_TIMING)

/* 
 * Note DEBUG_DATA is intended to be used with another flag: 
 *      ie: if (DEBUG_MSGS && DEBUG_DATA)
 *              dump_msg_data ()
 */  


#ifdef OBSOLETE_4_4
/* This macro should not be needed now that prototypes are fully installed here */
#define IMPORT_DBG_GLOBALS  IMPORT (debug)  LWORD   dbg_flags;\
                            IMPORT (debug)  LWORD   dbg_sflags
#endif

#ifdef _LTX_CXX
extern "C" {
#endif

extern    LWORD   dbg_flags  ;
extern    LWORD   dbg_sflags ;

typedef VOID (*DBG_PR_FCT_PTR)
    (
    TEXT    *format,
    ...
    );
typedef VOID (*DBG_PANIC_FCT_PTR)
    (
    BOOL    fatal,
    TEXT    *routine,
    TEXT    *format,
    ...
    );

#ifdef _LTX_PROTOTYPES

extern    VOID dbg_pr 
    (
    TEXT    *format,
    ...
    );
extern    VOID dbg_set_pr 
    (
/*    VOID    (*routine) (...)*/
    DBG_PR_FCT_PTR  routine
    );
extern    VOID dbg_set_display 
    (
    BOOL   val
    );
extern    BOOL dbg_get_display ( void );
extern    VOID dbg_set_pad_pos 
    (
    COUNT   top,
    COUNT   left,
    COUNT   width,
    COUNT   height
    );
extern    VOID dbg_set_adj_pad_pos 
    (
    COUNT   top,
    COUNT   left,
    COUNT   width,
    COUNT   height
    );
extern    VOID dbg_add_flags 
    (
    LWORD   flags
    );
extern    VOID dbg_set_flags 
    (
    LWORD   value
    );
extern    LWORD dbg_get_flags ( void );
extern    VOID dbg_add_sflags 
    (
    LWORD   sflags
    );
extern    VOID dbg_set_sflags 
    (
    LWORD   value
    );
extern    LWORD dbg_get_sflags ( void );
extern    VOID dbg_set_mask 
    (
    LWORD   mask
    );
extern    LWORD dbg_get_mask ( void );
extern    VOID dbg_set_smask 
    (
    LWORD   mask
    );
extern    LWORD dbg_get_smask ( void );
extern    VOID dbg_set_default 
    (
    LWORD   bit,
    BOOL    val,
    LWORD   *flags
    );
extern    VOID dbg_set_sdefault 
    (
    LWORD   bit,
    BOOL    val,
    LWORD   *flags
    );
extern    VOID dbg_panic 
    (
    BOOL    fatal,
    const char *routine,
    const char *format,
    ...
    );
extern    VOID dbg_set_panic 
    (
/*    VOID    (*routine) (BOOL, TEXT *, TEXT *, ...)*/
    DBG_PANIC_FCT_PTR   routine
    );
extern    VOID dbg_add_options 
    (
    LWORD   *dflags,
    LWORD   *sflags
    );
extern    VOID dbg_usage ( void );
extern    VOID dbg_dump ( void );
extern    BOOL is_debug_arg 
    (
    LCOUNT  *argc,
    TEXT    **argv[]
    );
extern    VOID dbg_tb ( void );
extern    VOID dbg_set_pad_name 
    (
    TEXT    *name
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    VOID dbg_pr ();
extern    VOID dbg_set_pr ();
extern    VOID dbg_set_display ();
extern    BOOL dbg_get_display ();
extern    VOID dbg_set_pad_pos ();
extern    VOID dbg_set_adj_pad_pos ();
extern    VOID dbg_add_flags ();
extern    VOID dbg_set_flags ();
extern    LWORD dbg_get_flags ();
extern    VOID dbg_add_sflags ();
extern    VOID dbg_set_sflags ();
extern    LWORD dbg_get_sflags ();
extern    VOID dbg_set_mask ();
extern    LWORD dbg_get_mask ();
extern    VOID dbg_set_smask ();
extern    LWORD dbg_get_smask ();
extern    VOID dbg_set_default ();
extern    VOID dbg_set_sdefault ();
extern    VOID dbg_panic ();
extern    VOID dbg_set_panic ();
extern    VOID dbg_add_options ();
extern    VOID dbg_usage ();
extern    VOID dbg_dump ();
extern    BOOL is_debug_arg ();
extern    VOID dbg_tb ();
extern    VOID dbg_set_pad_name ();

#endif

#ifdef _LTX_CXX
}
#endif

#endif /* debug_h */
