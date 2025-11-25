/* dlog.h  - header file interface to dlog routines
 */ 
/* 
 *          Copyright 1988 - 1991, LTX Corporation
 */
/*
 *  Assumes:
 *
#include <util/ltx_trans_path.h>
 *      #include "include/base.h"
 *      #include "include/ios.h"
 *      #include "include/dlog_file.h"
 *      #include "include/head_util.h"
 */
/*  Revision History:            
 *
 *  03-11-94    Alski   - Removed the prototypes which were here for ltx2/dlog.h
 *                        and moved them to dlog.ph (new). Removed some OBSOLETE
 *                        code.
 *  02-01-94    Alski   - Unobsoleted dump_dlog_keys and dump_dlog_format_recs
 *                        since they are used by the batch compiler.
 *  12-27-93    Alski   - Obsoleted some stuff according to what Sherryl had to
 *                        say about the functions, records, etc. We need to
 *                        rewrite the send_[new_]dlog_[frecs | keys] for use by
 *                        the debugger to use the IPC_MSG class. This is
 *                        because IPC_MSG is the basis for our communication.
 *                        Obsolete code is wrapped by #ifdef OBSOLETE.
 *  12-21-93    Alski   - removed #include "include/ios.h"
 *  10-16-92    Sherryl - added name_dlog_key routine
 *  11-15-91    Ruth    - ANSI TASK FORCE
 *  11-07-91    sherryl - changed dlog_info to dlog_info_t
 *  11-03-91    EYM     - Added is_dlog_key(TEXT *key_name); 
 *  07-23-91    Sherryl - fixed error in declation of send_new_dlog_keys
 *  02-06-91    EYM     - Modified for ansi c and c++                
 *  06-22-90    ALB     - added IMMED1 and IMMED2 files for immediate mode dlist
 *                         to the printer
 *  12-14-89    Dick    - added dlog quick filter definitions
 *  02-17-89    Dick    - changed data record structure to be 1 byte stream
 *  02-04-89    Dick    - changed DLOG_ID to be a pointer to DLOG_INFO
 *  01-24-89    Dick    - added 'parent' field to DL_GEN_REC
 *  10-21-88    Dale    - added summary report DEFINE
 *  08-29-88    Dick    - header re-built from dlog_if.h, dlog_file.h
 *  07-15-88    Dick    - original
 */                                                  

#ifndef DLOG_H 
#define DLOG_H 

#include "include/dlog_file.h" 
#include "include/ltx2_dlog.h" 
/* #include "include/ios.h" */

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


/* General dlog routines interface */
                       
typedef struct dlog_info_t DLOG_INFO;

typedef DLOG_INFO   *DLOG_ID;       /* Main dlog id for all calls   */
#define DL_READ     1               /* Read only                    */
#define DL_WRITE    2               /* Write only                   */
#define DL_RD_WR    3               /* Read and write               */
                 
/* Dlog filter interface */
                
#define DLOG_MAX_PAT_LEN    128

#define DLOG_MATCH_ALL      1
#define DLOG_MATCH_BOOLEAN  2
#define DLOG_MATCH_PATTERN  3
#define DLOG_MATCH_NUMERIC  4
                             
/* Results obtainable after sending a run header through filter */

#define DLOG_COMPLETE       1       /* Handle all based on hdr pass or fail */
#define DLOG_INCOMPLETE     2       /* Pass header iff any dlog rec passes  */

/* Key expression data structures */

typedef struct dlog_num_rec DLOG_NUM_REC;
typedef struct dlog_pat_rec DLOG_PAT_REC;

typedef struct                  /* For DLOG_MATCH_BOOLEAN  */
    {
    BOOL    val;                /* YES - true, NO - false   */
    } DLOG_BOOL_REC;

struct dlog_num_rec             /* For DLOG_MATCH_NUMERIC                  */
    {
    DLOG_NUM_REC   *next;       /* For a list of matches                    */ 
    BOOL            range;      /* No if single match, YES if range match   */
    BOOL            vals_flt;   /* Yes if float, NO if integer              */ 
    DOUBLE          val;        /* used if range = NO                       */
    DOUBLE          max_val;    /* used if range = YES                      */
    DOUBLE          min_val;    /* used if range = YES                      */
    };
        
/* #define DLOG_MAX_PAT_LEN   128 */

struct dlog_pat_rec                             /* For DLOG_MATCH_PATTERN  */ 
    {
    DLOG_PAT_REC    *next;                      /* For a list of matches    */ 
    TEXT            val[DLOG_MAX_PAT_LEN + 2];  /* Ascii pattern            */
    };

typedef union   /* no endian issue */         /* For pointing to any expr record type     */
    {
    BYTE            *ptr;       
    DLOG_BOOL_REC   *bool_expr;
    DLOG_NUM_REC    *num_expr;
    DLOG_PAT_REC    *pat_expr;
    } DLOG_EXPR_P;

/* Often used key names */
             
#define DLOG_ALARM_KEY_TEXT     "alarm"
#define DLOG_BIN_KEY_TEXT       "bin"
#define DLOG_DNUM_KEY_TEXT      "dnum"
#define DLOG_FAIL_KEY_TEXT      "fail"
#define DLOG_TEST_KEY_TEXT      "test"

/* Dlog Quick Filter */

#define DQF_DLIST           1
#define DQF_DLOG            2
#define DQF_DPLOT           3
                  
#define DQF_UNDEFINED       0
#define DQF_ALL             1
#define DQF_EXPR            2

#define DQF_ALL_FAILS       1
#define DQF_FAILS_ONLY      2
#define DQF_ANY_FAILS       3
#define DQF_NO_FAILS        4

#define DQF_ALL_ALARMS      1
#define DQF_ALARMS_ONLY     2
#define DQF_ANY_ALARMS      3
#define DQF_NO_ALARMS       4
#define DQF_ALARM_OR_FAIL   5

#define DQF_PATTERN         1
#define DQF_NUMERIC         2
                               
#define DQF_INIT            1
#define DQF_CLEAR           2

#define DQF_MAX_EXPR_LEN    256
           
typedef struct
    {
    WORD    val;                        /* DQF_UNDEFINED, DQF_ALL, DQF_EXPR */
    WORD    type;                       /* DQF_PATTERN DQF_NUMERIC          */
    TEXT    expr[DQF_MAX_EXPR_LEN + 2];
    } DQF_EXPR_DATA;

typedef struct
    {
    BOOL            initialized;
    DQF_EXPR_DATA   devices;                    
    WORD            sample;
    DQF_EXPR_DATA   bins;
    DQF_EXPR_DATA   tests;                      
    WORD            fails;
    WORD            alarms;
    } DQF_FILTER;

/* Dlog record interface */

typedef struct dl_dlog_rec      DL_DLOG_REC;
typedef struct dl_fmt_rec       DL_FMT_REC;
typedef struct dl_fptr_rec      DL_FPTR_REC;
typedef struct dl_gen_rec       DL_GEN_REC;
typedef struct dl_hdr_rec       DL_HDR_REC;
typedef struct dl_gen_blk       DL_GEN_BLK;
typedef struct dl_results_rec   DL_RESULTS_REC;
typedef struct dl_run_blk       DL_RUN_BLK;
typedef struct df_filter        DL_FILTER;

typedef DL_GEN_REC  *DL_GREC_PTR;
typedef DL_FMT_REC  *DL_FREC_PTR;
typedef DL_KEY_REC  *DL_KREC_PTR;
                     
typedef struct
    {     
    DL_FREC_OFFSET  fmt_tab_size;
    DL_GEN_REC      *fmt_recs;          /* list of format recs          */
    WORD            keys; 
    DL_GEN_REC      *key_recs;          /* list of key recs             */
    DL_GEN_REC      *setup_rec;         /* saved setup record           */
    DQF_FILTER      dlist_filter;       /* Dlist quick filter info      */
    } STATIC_INFO;                
#define IMMED1  "user_data/immed1" /* file, used for queueing to the printer*/ 
#define IMMED2  "user_data/immed2" /* file, used for writing data*/
                   

#ifdef  _LTX_CXX
    }
#endif

#endif /* dlog_h */

