/*  names.h - header file for names.c
 */
/* 
 *          Copyright 1988, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  11-13-89    Dick    - added NAMES_DCP
 *  11-26-88    Dick    - added names_default_printer ()
 *  10-14-88    Dick    - changed 'cpm' text to 'tcm'
 *  08-08-88    Dick    - original
 */

#ifndef NAMES_H
#define NAMES_H

#include "include/ltx_std.h"

/* 
 * Note: Constants added here should be reflected in changes to names_text ()
 *       in names.c
 */

#define NAMES_NONE          0                  
#define NAMES_DLOG_DIR      1
#define NAMES_LOG_DIR       2
#define NAMES_MBOX_DIR      3
#define NAMES_PLOT_DIR      4  
#define NAMES_PROC_DIR      5
#define NAMES_PWRUP_DIR     6
#define NAMES_SYS_DIR       7
#define NAMES_SUMMARY_DIR   8
#define NAMES_TMP_DIR       9
#define NAMES_USER_DIR      10
#define NAMES_UIF_DIR       11

#define NAMES_BROWSER       21
#define NAMES_TCM           22
#define NAMES_DEBUGGER      23
#define NAMES_DLIST         24
#define NAMES_DGTERM        25
#define NAMES_EDITOR        26
#define NAMES_IO            27
#define NAMES_LTX_SHELL     28
#define NAMES_MINIBUG       29
#define NAMES_PLOT          30
#define NAMES_NCP           31

#define NAMES_TESTER        32
#define NAMES_PRINTER       33

#define NAMES_DCP           34

#define NAMES_SIM_TEXT          "sim"

#define NAMES_DLOG_DIR_TEXT     "dlog"
#define NAMES_LOG_DIR_TEXT      "log"
#define NAMES_MBOX_DIR_TEXT     "mbox"
#define NAMES_PLOT_DIR_TEXT     "plot"
#define NAMES_PROC_DIR_TEXT     "proc_dir"
#define NAMES_PWRUP_DIR_TEXT    "unison_pwrup"
#define NAMES_APWRUP_DIR_TEXT   "pwrup"
#define NAMES_SYS_DIR_TEXT      "sys"
#define NAMES_SUMMARY_DIR_TEXT  "summary"
#define NAMES_TMP_DIR_TEXT      "tmp"
#define NAMES_USER_DIR_TEXT     "user_data"
#define NAMES_UIF_DIR_TEXT      "ltx_uif"

/* #define NAMES_UIF_DIR_PNAME     "`node_data/ltx_uif" */
#define NAMES_UIF_DIR_PNAME     "`node_data"

#define NAMES_DLIST_MBOX_NAME   "dlist_mbox"
#define NAMES_DLIST_MBOX_BSIZE  20000

#ifdef _LTX_CXX
extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern    TEXT *names_default_printer 
    (
    TEXT    *tester
    );
extern    TEXT *names_operator_tp 
    (
    TEXT    *tester
    );
extern    TEXT *names_printer_file 
    (
    TEXT    *printer
    );
extern    TEXT *names_tester_mbx 
    (
    TEXT    *tester
    );
extern    TEXT *names_tester_dir 
    (
    TEXT    *tester,
    WORD    directory
    );
extern    TEXT *names_uif_mbx 
    (
    WORD    type
    );
extern    TEXT *names_uif_dir 
    (
    WORD    directory
    );
extern    TEXT *names_text 
    (
    WORD    type
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    TEXT *names_default_printer ();
extern    TEXT *names_operator_tp ();
extern    TEXT *names_printer_file ();
extern    TEXT *names_tester_mbx ();
extern    TEXT *names_tester_dir ();
extern    TEXT *names_uif_mbx ();
extern    TEXT *names_uif_dir ();
extern    TEXT *names_text ();

#endif

#ifdef _LTX_CXX
    }
#endif

#endif
