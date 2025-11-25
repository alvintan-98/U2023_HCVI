/*
 *  dlog_filter.h - holds things that were in various dlog*.h files
 *                  that are used in the new dlog server.
 *
 *          Copyright 1991, LTX Corporation
 *
 *  NOTE:  the file dlog.h could not be included anywhere that dlog.hxx is included
 *  because some of the names are the same.  This file contains all information from
 *  the original dlog.h file that is needed in the new dlog server.
 *
 *  Revision History:            
 *
 *  08-May-02   phu     Removed ALIGN_WORD and ALIGN_BYTE from struct defs.
 *  21-feb-94   sherryl Added ALIGN_WORD to structures so will compile packed 
 *                          correctly on SUN.
 *                      Also added names to structures so can see them in GDB!
 *  04-Nov-92   Sherryl Linked size of DLOG_MAX_PAT_LEN to size of DL_MAX_TNAME_LEN.
 *  10-Sep-92   Sherryl Moved DF_MAX_PAT_LEN and DF_MAX_CMPLD_LEN from dl_equ_filter.hxx .
 *  17-Jul-92   Sherryl spr2891 - added DQF_ALARM_OR_FAIL
 *  28-Jan-92   Sherryl Brought in DLOG_<*>_KEY_TEXT from dlog.h .
 *  14-Jan-92   Sherryl Took out the sections copied from include/dlist.h and
 *                          include/dlist_cl.h and included the files here.  This is
 *                          the tcm/dlist_srvr... files can include this file and will
 *                          have all the necessary includes taken care of.  
 *                          NOTE:  the #include statements are at the END of the file,
 *                          not at the beginning as is usual, because the included
 *                          files need things that are defined in this file.
 *  08-Oct-91   Sherryl created
 */

#ifndef DLOG_NEW_H 
#define DLOG_NEW_H 

#include "include/dlog_const.h"
#include "ltx_std.h"
// NOTE: see more #includes below!!!

/* Results obtainable after sending a run header through filter */

#define DLOG_COMPLETE       1       /* Handle all based on hdr pass or fail */
#define DLOG_INCOMPLETE     2       /* Pass header iff any dlog rec passes  */


#define DLOG_MATCH_ALL      1
#define DLOG_MATCH_BOOLEAN  2
#define DLOG_MATCH_PATTERN  3
#define DLOG_MATCH_NUMERIC  4

#define DQF_MAX_EXPR_LEN    256
#define DLOG_MAX_PAT_LEN    DL_MAX_TNAME_LEN

// Constant for size of compiled patterns
#define DF_MAX_PAT_LEN      DLOG_MAX_PAT_LEN
#define DF_MAX_CMPLD_LEN    (DF_MAX_PAT_LEN * 2)
                             
/* Key expression data structures */

typedef struct dlog_num_rec DLOG_NUM_REC;
typedef struct dlog_pat_rec DLOG_PAT_REC;


typedef struct                  /* For DLOG_MATCH_BOOLEAN  */
    {
    BOOL    val ALIGN_WORD_UNPACKED;                /* YES - true, NO - false   */
    } DLOG_BOOL_REC;


struct dlog_num_rec             /* For DLOG_MATCH_NUMERIC                  */
    {
    DLOG_NUM_REC   *next ALIGN_WORD;       /* For a list of matches                    */ 
    BOOL            range ALIGN_WORD_UNPACKED;      /* No if single match, YES if range match   */
    BOOL            vals_flt ALIGN_WORD_UNPACKED;   /* Yes if float, NO if integer              */ 
    DOUBLE          val ALIGN_WORD;        /* used if range = NO                       */
    DOUBLE          max_val ALIGN_WORD;    /* used if range = YES                      */
    DOUBLE          min_val ALIGN_WORD;    /* used if range = YES                      */
    };
       

struct dlog_pat_rec                             /* For DLOG_MATCH_PATTERN  */ 
    {
    DLOG_PAT_REC    *next ALIGN_WORD;                      /* For a list of matches    */ 
    TEXT            val[DLOG_MAX_PAT_LEN + 2] ALIGN_BYTE;  /* Ascii pattern            */
    };


typedef union /* no endian issue */   /* For pointing to any expr record type     */
    {
    BYTE            *ptr ALIGN_BYTE;       
    DLOG_BOOL_REC   *bool_expr ALIGN_WORD;
    DLOG_NUM_REC    *num_expr ALIGN_WORD;
    DLOG_PAT_REC    *pat_expr ALIGN_WORD;
    } DLOG_EXPR_P;


/* Standard key names */
             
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


typedef struct struct_DQF_EXPR_DATA
    {
    WORD    val  ;        /* DQF_UNDEFINED, DQF_ALL, DQF_EXPR */
    WORD    type ;        /* DQF_PATTERN DQF_NUMERIC          */
    TEXT    expr[DQF_MAX_EXPR_LEN + 2] ;
    } DQF_EXPR_DATA;



typedef struct struct_DQF_FILTER
    {
    BOOL            initialized ;
    DQF_EXPR_DATA   devices     ;                    
    WORD            sample      ;
    DQF_EXPR_DATA   bins        ;
    DQF_EXPR_DATA   tests       ;                      
    WORD            fails       ;
    WORD            alarms      ;
    } DQF_FILTER;


#define IMMED1  "user_data/immed1" /* file, used for queueing to the printer*/ 
#define IMMED2  "user_data/immed2" /* file, used for writing data*/


// NOTE:  These files are included here because they depend on things that were in
//        include/dlog.h and now are in this file in the above lines.

/*--------------- from dsp80/dlog_main.h---------------------------------------------*/
/* Names for the temporary summary files */
#define SUMMARY_TMP_FILE    "/tmp/summary_output"
#define SUMMARY_TMP_STDOUT  "/tmp/summary_stdout"
#define SUMMARY_TMP_ERROUT  "/tmp/summary_errout"


#endif
