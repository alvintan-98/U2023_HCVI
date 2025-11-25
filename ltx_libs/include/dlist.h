/*  dlist.h - header file for dlist functions
 */
/* 
 *          Copyright 1988 - 1990, LTX Corporation
 */ 
/*
 *  Assumes:
 * 
 *      #include "include/dlog_file.h"
 *      #include "include/dlog.h"
 */
/*
 *  Revision History:   
 * 
 *  12-jun-92   sherryl - Changed DLIST_IN_FILE from 3 to 4 because is it &'d in the code.
 *  01-mar-92   sherryl - added DLIST_SRVR_MARK for marking filtered dlog records
 *  24-jan-92   sherryl - changed DLIST_INFO and other items to match new dlog server
 *  12-20-91    Blitz   - added conditional compilation
 *  07-10-90    Alla    - changed DLIST_OUTPUT_INFO structure
 *                         (added BOOL printer)
 *  07-09-90    Alla    - added DLIST_FMT_PART_PAGE (5),previously 5 was used
 *                         for DLIST_FMT_SHORT (not currently implemented)  
                        - added DLIST_FMT_CONT (6),previously 6 was used
 *                         for DLIST_FMT_DLOG (not currently implemented) 
 *  12-20-89    Dick    - added 'bin' to default equation
 *  12-12-89    Dick    - added support for quick filter syntax
 *  06-22-89    Dick    - trimmed down label structs
 *  06-13-89    Dick    - corrected spelling of seperate -> separate
 *  02-28-89    Dick    - changed DLOG_INFO to UI_DLOG_INFO
 *  01-17-89    Dick    - updated DLOG_EQUATION_1 to be more correct 
 *  01-12-89    ajb     - added support for dlog on-off, summary sheets
 *  12-22-88    Dick    - changed tfile buffer from MAX_FNAME to MAX_PNAME
 *  04-18-88    Dick    - original
 */

#ifndef DLIST_H
#define DLIST_H

#include "include/dlog_filter.h"
#include "include/dlist_cl.h"
#include "util/ltx_trans_path.h"
#include "include/dlist.h"
#include "mtplib/mtp_boolean.h"
#include "include/dp.h"
#include "include/ap_global_defs.h"

/* Dlist current state */
                            
#define DLIST_IN_NONE       0
#define DLIST_IN_IMMED      1
#define DLIST_IN_TFILE      2
#define DLIST_IN_FILE       4 

#define DLIST_OUT_TYPES     4
#define DLIST_OUT_NONE      0
#define DLIST_OUT_DLIST     BIT0
#define DLIST_OUT_IO        BIT1
#define DLIST_OUT_PRINTER   BIT2 
#define DLIST_OUT_FILE      BIT3 

#define DLIST_FMT_LONG      4
#define DLIST_FMT_PART_PAGE 5 
#define DLIST_FMT_CONT      6
#define DLIST_FMT_CDF       7 
           
#define DLIST_MATCH_BOOLEAN 8
#define DLIST_MATCH_PATTERN 9
#define DLIST_MATCH_NUMERIC 10 
#define DLIST_MATCH_EXPR    11
#define DLIST_MATCH_ALL     12  
               
#define DPLOT_IN_NONE       0
#define DPLOT_IN_DLIST      13
#define DPLOT_IN_IMMED      14
#define DPLOT_IN_TFILE      15
#define DPLOT_IN_FILE       16
                              
#define DPLOT_OUT_NONE      0
#define DPLOT_OUT_DPLOT     17
#define DPLOT_OUT_EZSTAT    18

#define DPLOT_PLOT_HISTO    19
#define DPLOT_PLOT_XY       20
#define DPLOT_PLOT_SCATTER  21
#define DPLOT_PLOT_WAFER    22
                              
#define DPLOT_MODE_SEPARATE 23
#define DPLOT_MODE_COMBINE  24
#define DPLOT_MODE_CORRELATE 25

#define DPLOT_PR_GRAPHICAL  26
#define DPLOT_PR_STATS      27
#define DPLOT_PR_PRINTER    28
#define DPLOT_PR_FILE       29

#define DPLOT_LBL_TITLE     30
#define DPLOT_LBL_SUBTITLE  31
#define DPLOT_LBL_LABELS    32

#define DLIST_SIGNAL_STS    0x7f7fffff   
                               
#define DLIST_MAX_EQN_LEN   512
#define DLIST_MAX_EXPR_LEN  512
#define DLIST_MAX_KEY_LEN   DL_MAX_KEY_LEN /* this value is defined in dlog_const.h */

#define DLIST_EQUATION_1    "lot * sublot * condition * (dnum * bin * test * value + alarm + fail)"
                            
#define DPLOT_X_AUTO_TEXT   "auto"
#define DPLOT_ALARM_KEY     "alarm"
#define DPLOT_FAIL_KEY      "fail"
#define DPLOT_VALUE_KEY     "value"
#define DPLOT_X_DIE_KEY     "x_die"
#define DPLOT_Y_DIE_KEY     "y_die"

#define DLOG_SUMMARY_SUBLOT 11
#define DLOG_SUMMARY_LOT    12

#define DLOG_REPORT_PARTIAL 21
#define DLOG_REPORT_FINAL   22

#define DLOG_OUTPUT_PRINTER 31
#define DLOG_OUTPUT_IO      32
#define DLOG_OUTPUT_FILE    33

#define DL_MAX_LABEL_LEN 256
#define DL_MAX_TEST_LEN  DL_MAX_TNAME_LEN /* this value is defined in dlog_const.h */

// Specify the mark value for marking records that passed the filter.
const WORD DLIST_SRVR_MARK = 0x0001;

/* Internal Dlist data structures */

typedef struct 
    {
    WORD    input;                  /* DLIST_IN_ .. IMMED, TFILE, FILE */
    TEXT    tfile[MAX_PNAME + 2];
    TEXT    file[MAX_PNAME + 2];
    } DLIST_INPUT_INFO;

typedef struct
    {
    LWORD   output; 
    WORD    format;  
    BOOL    printer; 
    TEXT    file[MAX_PNAME + 2];
    } DLIST_OUTPUT_INFO;
           
typedef struct
    {   
    WORD    key;                            /* Key number           */
    BOOL    boolean;                        /* Key of Boolean type? */
    TEXT    name[DL_MAX_KEY_LEN + 2];    /* Textual name         */
    } DLIST_KEY_REC;

typedef struct
    {
    TEXT    expr[DLIST_MAX_EXPR_LEN + 2];   /* *expr = EOS means match all */
    } DLIST_EXPR_STR;

typedef struct 
    {
    WORD        match_type;
    TEXT        *expr;
    COUNT       repeat;
    COUNT       skip;
    } DLIST_EXPR_VALS;

typedef struct
    {
    WORD            cur_key;
    TEXT            cur_key_name[DL_MAX_KEY_LEN + 2];
    WORD            keys;           /* key_tab size is keys + 1         */
    DLIST_KEY_REC   *key_tab;       /* array of key recs (0 unused)     */ 
    DLIST_EXPR_STR  *expr_tab;      /* Array of key expressions         */
    DLIST_EXPR_VALS *vals_tab;      /* Array containing key match info  */
    } DLIST_KEY_INFO;

typedef struct
    {
    TEXT    equation[DLIST_MAX_EQN_LEN + 2];
    TEXT    optimized[DLIST_MAX_EQN_LEN + 2];
    } DLIST_MEQN_INFO;
      
typedef struct
    {
    BOOL    on;     /* Yes if on, NO if not */
    } DLIST_DISPLAY_INFO;

typedef struct
    {
    DLIST_INPUT_INFO    input;
    DLIST_OUTPUT_INFO   output;
    DLIST_DISPLAY_INFO  display;
    DLIST_KEY_INFO      keys;
    DLIST_MEQN_INFO     eqn;
    DQF_FILTER          qfilter;   
    } DLIST_INFO;

/* Internal Dplot data structures */

typedef struct
    {
    WORD    input;                  /* DPLOT_IN_  DLIST, IMMED, TFILE, FILE */
    TEXT    tfile[MAX_FNAME + 2];
    TEXT    file[MAX_PNAME + 2];
    } DPLOT_INPUT_INFO;

typedef struct
    {
    WORD    output;                 /* DPLOT_OUT .. NONE, DPLOT, EZSTAT */
    BOOL    enabled;                /* YES if enabled, NO if disabled   */
    } DPLOT_OUTPUT_INFO;
    
typedef struct
    {
    WORD    plot;                   /* DPLOT_PLOT .. HISTO, XY, SCATTER, WAFER   */
    WORD    plot_mode;              /* DPLOT_MODE .. SEPARATE, COMBINE, CORRELATE */
    WORD    auto_x;                 /* YES if x is auto, NO if key      */

    TEXT    x[DL_MAX_KEY_LEN + 2];   /* x data key name if DPLOT_X_KEY   */
    TEXT    y[DL_MAX_KEY_LEN + 2];   /* y data key name                  */
    TEXT    z[DL_MAX_KEY_LEN + 2];   /* y data key name                  */
           
    TEXT    x_test[DL_MAX_TEST_LEN + 2];
    TEXT    y_test[DL_MAX_TEST_LEN + 2];

    TEXT    min_limit[DL_MAX_KEY_LEN + 2];   /* min limit data key name                  */
    TEXT    max_limit[DL_MAX_KEY_LEN + 2];   /* max limit data key name                  */
    } DPLOT_PLOT_INFO;
     
typedef struct
    {
    TEXT    title[DL_MAX_LABEL_LEN + 2];
    TEXT    subtitle[DL_MAX_LABEL_LEN + 2];
    TEXT    x_axis[DL_MAX_LABEL_LEN + 2];
    TEXT    y_axis[DL_MAX_LABEL_LEN + 2];
    } DPLOT_LABEL_INFO;
      
typedef struct
    {
    BOOL    on;         /* YES if on, NO if not */
    } DPLOT_PROCESS_INFO;

typedef struct
    {
    WORD    format;                 /* DPLOT_PR_GRAPHICAL, DPLOT_PR_STATS   */
    BOOL    pr_all;                 /* YES - all tests, NO - from list      */
    BOOL    output;                 /* DPLOT_PR_PRINTER, DPLOT_PR_FILE      */
    TEXT    test[MAX_PNAME + 2];    /* test list if !pr_all                 */
    TEXT    file[MAX_PNAME + 2];    /* file to print to                     */
    } DPLOT_PRINT_INFO;

typedef struct
    {
    DPLOT_INPUT_INFO    input;
    DPLOT_OUTPUT_INFO   output;
    DPLOT_PLOT_INFO     plot;   
    DPLOT_LABEL_INFO    label;
    DPLOT_PROCESS_INFO  process;
    DLIST_KEY_INFO      keys;
    DLIST_MEQN_INFO     eqn;
    DPLOT_PRINT_INFO    print;
    } DPLOT_INFO;

typedef struct
    {
    BOOL    on;                     /* YES = dlog on; NO = dlog off         */
    } DLOG_ON_INFO;

typedef struct
    {
    WORD    lot_type;               /* DLOG_SUMMARY_SUBLOT, _LOT            */
    WORD    report_type;            /* DLOG_REPORT_PARTIAL, _FINAL          */
    WORD    output_type;            /* DLOG_OUTPUT_PRINTER, _IO, _FILE      */
    TEXT    file[MAX_PNAME + 2];    /* file to output to                    */
    } DLOG_SUMMARY_INFO;

typedef struct
    {
    DLOG_ON_INFO        on;
    DLOG_SUMMARY_INFO   summary;
    } UI_DLOG_INFO;   
  
typedef struct
    {
    BOOL    changed;
    WORD    val;
    } WS_MENU;

typedef struct
    {
    BOOL    changed;
    TEXT    str[DL_MAX_TEST_LEN + 2];
    } WS_TEST;
           
typedef struct
    {       
    BOOL    changed;
    TEXT    str[DL_MAX_KEY_LEN + 2];      /* x data key name if DPLOT_X_KEY   */
    } WS_KEY;

typedef struct
    {       
    WS_MENU     dest;
    WS_MENU     enable;
    WS_MENU     plot;   /* DPLOT_PLOT .. HISTO, XY, SCATTER, WAFER   */
    WS_MENU     mode;   /* DPLOT_MODE .. SEPARATE, COMBINE, CORRELATE */

    WS_KEY      x;      /* x data key name if DPLOT_X_KEY   */
    WS_KEY      y;      /* y data key name                  */
    WS_KEY      z;      /* y data key name                  */
           
    WS_TEST     x_test;
    WS_TEST     y_test;
  
    WS_KEY      min_limit;  /* min limit                       */
    WS_KEY      max_limit;  /* max limit                       */
    } DPL_OUT_WS; 

#endif /* DLIST_H */
