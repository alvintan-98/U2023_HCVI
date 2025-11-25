/* dlog_file.h - dlog file format definition
 *
 *          Copyright 1985 - 1994, LTX Corporation
 *
 * Revision History:            
 *
 *      10/10/94    bkd     - Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
 *                            enable correct struct alignment on SUNs.
 *      07/31/91    Sherryl - added DLOG_DEFINE_MAP, DLOG_SETMAP, DLOG_SETUP_MC
 *                            and DLOG_MC
 *      07/01/91    Sherryl - changed DLOG_REC to DLOG_OLD_REC and added DLOG_REC
 *                            which is the new format DLOG data record, type 14
 *      06/29/89    Dick    - added DL_DREC_LEN to run header comments, set
 *                            file version number to 2
 *      02/27/89    Dale    - added test name length field  to test result rec
 *      02/18/89    Dick    - added DL_HREC_LEN for lengths of hdr record data
 *      09/07/88    Dick    - made TIMESTAMP work!!!!
 *      09/06/88    Dick    - changed #ifndef TIMESTAMP to BASE_H
 *      08/29/88    Dick    - header re-built from dlog.h, added DLOG_FILE_HDR
 */
         
/*
 *  The first n bytes of the dlog file is of type DLOG_FILE_HDR.  This contains
 *  the signature, time created and dlog file version and format.
 *
 *  The dlog file consists of various records of information.  Each record is
 *  identified by its record type, which is the first word in the record.  The 
 *  records vary in length depending upon their exact content.  Most, but not  
 *  all, contain some lenth information at the beginning. 
 * 
 *  The file contains the binary representations of the dlogged values and the 
 *  formatting information necessary to print these values as specified by the 
 *  user.  The formatting information is stored in format records as defined in
 *  fiofct.h.  The arguments are represented as they are in binary files.  An 
 *  appendix of the language manual describes these formats in detail.
 * 
 *  All of the printing records can contain keys.  Keys give names to any of the
 *  values in the record.  The dlist program uses these names to allow the user
 *  to refer to specific values in the file.
 */ 

/* NOTE: The numbers assigned to the record types in the file should match those
         assigned in the file include/dlog.hxx.
 */
 
/* Various types and constants used within Dlog records */ 

#ifndef DLOG_FILE_H 
#define DLOG_FILE_H 
#include "ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

/* Constants have been moved to include/dlog_const.h, make sure it has been included. */
#include "include/dlog_const.h"

typedef LWORD   DL_DREC_LEN;        /* length of dlog record            */ 
typedef INT     DL_FREC_LEN;        /* length of format records         */ 
typedef LWORD   DL_HREC_LEN;        /* length of header record data     */
typedef LWORD   DL_FREC_OFFSET;     /* format rec offset (format id #)  */
typedef WORD    DL_RECTYP;          /* record identifier - preceeds     */
                                    /* each record                      */ 

/* Remove dependency on base.h or util.h for TIMESTAMP  */        



typedef struct
    {
    LWORD   high ALIGN_WORD;
    WORD    low ALIGN_WORD;
    } APOLLO_TIME_CLOCK;



#ifndef TIMESTAMP       
#define TIMESTAMP   APOLLO_TIME_CLOCK
#endif



typedef struct
    {
    LWORD       signature ALIGN_WORD;      /* Signature constant               */
    WORD        version ALIGN_WORD;        /* Current format version           */
    WORD        format ALIGN_WORD;         /* DL_DLOG_FORMAT or DL_CDF_FORMAT  */
    TIMESTAMP   time ALIGN_WORD;           /* Date first created               */
    } DLOG_FILE_DESC;



/* The various record types */

/*  DLOG_KEY_REC 
 * 
 *  Dlog_key_rec defines a new key.  This is added to the list of currently
 *  valid keys.  The key record consists of:
 *
 *      (DL_RECTYP)     DLOG_KEY_REC
 *      (DL_KEY_REC)    key record
 *
 *  Data values are associated with key names by having the appropriate key
 *  number in the format which describes the data value.
 *
 *  The key table is defined as a contiguous set of key records with no other
 *  intervening records in between.  It is valid until another key table is 
 *  encountered.
 */

#define DLOG_KEY_REC    1        



typedef struct 
    { 
    TEXT    name[DL_MAX_KEY_LEN+2] ALIGN_BYTE;         /* key name (C style string)    */ 
    WORD    num ALIGN_WORD;                            /* key number                   */ 
    } DL_KEY_REC;



/*  DLOG_FORMAT_REC 
 * 
 *  Dlog_format_rec defines a format record for later use by DLOG_REC.  The
 *  format record constists of:
 *
 *      (DL_RECTYP)         DLOG_FORMAT_REC
 *      (DL_FREC_OFFSET)    format offset number
 *      (DL_FREC_LEN)       length of the format record in BUTEs
 *                          formats terminated by IO_EOR
 *
 *  The format record describes the non-setup data of a dlog record.  The dlog
 *  record constains for format offset number of the format with which it is
 *  associated.
 *
 *  The table of format records is defined as a contiguous set of format records
 *  with no other intervening records in between.  It is valid until another
 *  format table is encountered.
 */ 

#define DLOG_FORMAT_REC 2        
 


typedef struct 
    { 
    DL_FREC_OFFSET  offset ALIGN_WORD;     /* offset of format record                  */ 
    DL_FREC_LEN     len ALIGN_WORD;        /* length of format record (bytes)          */ 
    WORD            frec[1] ALIGN_WORD;    /* first word of record - rest to follow    */ 
    } DL_FORMAT_REC; 


 


typedef struct 
    {        
    DL_FREC_OFFSET  offset ALIGN_WORD;     /* offset of format record          */ 
    DL_FREC_LEN     len ALIGN_WORD;        /* length of format record (bytes)  */ 
    } DL_FORMAT_REC_H; 


 
/*  DLOG_FILE_HDR_REC 
 * 
 *  Dlog_file_hdr_rec defines the file header of the dlog file.  It is the first
 *  record printed.  The record consists of:
 *
 *      (DL_RECTYP)     DLOG_FILE_HDR_REC
 *      (DL_FREC_LEN)   length of the format record in BYTEs
 *        <formats>     formats terminated by IO_EOR
 *      (DL_HREC_LEN)   length of the arguments in BYTEs
 *       <arguments>    the actual arguments
 *
 *  Multiple DLOG_FILE_HDR_RECs without any other intervening records (of other
 *  types) constitutes a multiple line header and is treated as one record.
 *
 *  Dlog_file_hdr_rec contains information associated with the lot number.  Only
 *  one file header is valid within a dlog file.
 */ 

#define DLOG_FILE_HDR_REC   3        

/*  DLOG_RUN_HDR_REC 
 * 
 *  Dlog_run_hdr_rec defines the header for each run of the program (each part).
 *  In the original data stream (from TC) it comes after all of the other 
 *  information for a run, but is put in the dlog file and printed before
 *  all the dlog records for the run.  The record consists of:
 *
 *
 *      (DL_RECTYP)     DLOG_RUN_HDR_REC
 *      (DL_DREC_LEN)   length of all DLOG_RECs for this run hdr in BYTEs
 *      (DL_FREC_LEN)   length of the format record in BYTEs
 *        <formats>     formats terminated by IO_EOR
 *      (DL_HREC_LEN)   length of the arguments in BYTEs
 *       <arguments>    the actual arguments
 *                                          
 *  Unlike DLOG_FILE_HDR_REC however, DLOG_RUN_HDR_REC is a single line record.
 *  Multiple line run header records are not supported.  (This is because two
 *  program runs with no dlog records in between could be interpreted as a
 *  single header if multiple line records were valid)
 *
 *  The DLOG_RECs len is to allow all of the data to be skipped easily for
 *  a run header.  (Useful for data listing when the run header doesn't pass
 *  the dlog filter.)
 */

#define DLOG_RUN_HDR_REC    4

/*  DLOG_SUBLOT_HDR_REC 
 * 
 *  Dlog_sublot_hdr_rec defines the header which contains information pertaining
 *  to the current sublot.  Whereas, dlog_file_hdr_rec contains lot information.
 *  More than one sublot header is valid within a file.  All run headers
 *  following the sublot header until the next sublot header is defined to be
 *  associated with it.  The record consists of:
 *
 *      (DL_RECTYP)     DLOG_SUBLOT_HDR_REC
 *      (DL_FREC_LEN)   length of the format record in BYTEs
 *        <formats>     formats terminated by IO_EOR
 *      (DL_HREC_LEN)   length of the arguments in BYTEs
 *       <arguments>    the actual arguments
 *
 *  Multiple DLOG_SUBLOT_HDR_RECs without any other intervening records (of other
 *  types) constitutes a multiple line header and is treated as one record.
 */ 

#define DLOG_SUBLOT_HDR_REC     9

/*  DLOG_SETUP_REC 
 * 
 *  Dlog_setup_rec specifies the format record for the common information in 
 *  each DLOG_REC.   Certain information is printed with each DLOG_REC.  The 
 *  actual arguments are sent with DLOG_REC but the format record is specified
 *  in DLOG_SETUP_REC.  The format record remains valid until a new
 *  DLOG_SETUP_REC is encountered.  The record consists of:   
 * 
 *      (DL_RECTYP)     DLOG_SETUP_REC
 *      (DL_FREC_LEN)   length of the format record in BYTEs
 *                      formats terminated by IO_EOR
 * 
 *  (See DLOG_SETUP_REC_MC below) 
 */

#define DLOG_SETUP_REC  5

/*  DLOG_OLD_REC 
 * 
 *  Dlog_old_rec defines the old standard dlog record.  Each record consists of:
 *
 *      (DL_RECTYP)     DLOG_REC
 *      (DL_DREC_LEN)   length of the remainder of the record in BYTEs
 *        <formats>     formats terminated by IO_EOR
 *      (DL_HREC_LEN)   length of the arguments in BYTEs
 *       <arguments>    the actual arguments
 *
 *  The first set of arguments correspond to the currently defined setup
 *  record.  The remaining are associated with the format record corresponding
 *  to the format record offset.
 */

#define DLOG_OLD_REC    6

/*  DLOG_SAVE_REC 
 * 
 *  Dlog_save_rec indicates that all previous information since the last
 *  DLOG_SAVE_REC or DLOG_DISCARD_REC is now valid.  The record constists of:
 *
 *      (DL_RECTYP)     DLOG_SAVE_REC
 */ 

#define DLOG_SAVE_REC   7
 
/*  DLOG_DISCARD_REC 
 * 
 *  Dlog_discard_rec indicates that all previous information since the last
 *  DLOG_SAVE_REC or DLOG_DISCARD_REC is to be discarded (as a result of a 
 *  restart).  The record constists of:
 *
 *      (DL_RECTYP)     DLOG_DISCARD_REC
 */

#define DLOG_DISCARD_REC    8

/*  DLOG_SUM_LOT_HDR_REC 
 * 
 *  Dlog_sum_lot_hdr_rec defines the summary sheet lot header which is printed
 *  at the top of a lot summary report.  Its format is similiar to the other 
 *  header records:
 *
 *      (DL_RECTYP)     DLOG_SUM_LOT_HDR_REC
 *      (DL_FREC_LEN)   length of the format record in BYTEs
 *        <formats>     formats terminated by IO_EOR
 *      (DL_HREC_LEN)   length of the arguments in BYTEs
 *       <arguments>    the actual arguments
 *
 *  Multiple DLOG_SUM_LOT_HDR_RECs without any other intervening records (of 
 *  other types) constitutes a multiple line header and is treated as one record.
 */ 

#define DLOG_SUM_LOT_HDR_REC    10        

/*  DLOG_SUM_SUBLOT_HDR_REC 
 * 
 *  Dlog_sum_sublot_hdr_rec defines the summary sheet sublot header which is
 *  printed at the top of a sublot summary report.  Its format is similiar to 
 *  the other header records:
 *
 *      (DL_RECTYP)     DLOG_SUM_SUBLOT_HDR_REC
 *      (DL_FREC_LEN)   length of the format record in BYTEs
 *        <formats>     formats terminated by IO_EOR
 *      (DL_HREC_LEN)   length of the arguments in BYTEs
 *       <arguments>    the actual arguments
 *
 *  Multiple DLOG_SUM_SUBLOT_HDR_RECs without any other intervening records (of
 *  other types) constitutes a multiple line header and is treated as one record.
 */ 

#define DLOG_SUM_SUBLOT_HDR_REC     11 

/*  DLOG_LOT_RESULTS_REC 
 * 
 *  Dlog_lot_results_rec
 */ 

#define DLOG_LOT_RESULTS_REC    12



typedef struct 
    {
    LWORD   device_cnt ALIGN_WORD;
    LWORD   bin_len ALIGN_WORD;
    LWORD   bin_cnt[DL_MAX_BIN+1] ALIGN_WORD;
    LWORD   test_cnt ALIGN_WORD;
    } DL_LOT_RESULTS;





typedef struct
    {
    LWORD   execute_cnt ALIGN_WORD;     /* # of times a test was executed */
    LWORD   fail_cnt ALIGN_WORD;        /* # of times a test has failed   */
    LWORD   name_len ALIGN_WORD;        /* test name length */
    } DL_H_LOT_TEST_REC;





typedef struct
    {
    LWORD   execute_cnt ALIGN_WORD;                 /* # of times a test was executed */
    LWORD   fail_cnt ALIGN_WORD;                    /* # of times a test has failed   */
    LWORD   name_len ALIGN_WORD;                    /* test name length */
    TEXT    name[DL_MAX_TNAME_LEN + 2] ALIGN_BYTE;  /* Name of test */
    } DL_LOT_TEST_REC;



/*  DLOG_SUBLOT_RESULTS_REC 
 * 
 *  Dlog_sublot_results_rec
 */ 

#define DLOG_SUBLOT_RESULTS_REC 13

/*  DLOG_REC 
 * 
 *  Dlog_rec defines the standard dlog record.  Each record consists of:
 *
 *      (DL_RECTYP)     DLOG_REC
 *      format_offset   the offset into the format table
 *      (DL_DREC_LEN)   length of the remainder of the record in BYTEs
 *      <arguments1>    the data that matches the current setup record
 *      <arguments2>    the actual arguments
 *
 *  The first set of arguments correspond to the currently defined setup
 *  record.  The remaining are associated with the format record corresponding
 *  to the format record offset.
 */

#define DLOG_REC    14

/*  NOTE: record types 15, 16, 17, 18 and 19 are created IN the dlog_server and need 
    not be defined here.
 */

/*  DLOG_SETUP_MC_REC 
 * 
 *  Dlog_setup_rec specifies the format record for the common information in 
 *  each DLOG_REC.  This is for the multichannel setup.
 *  Certain information is printed with each DLOG_REC.  The 
 *  actual arguments are sent with DLOG_REC but the format record is specified
 *  in DLOG_SETUP_MC_REC.  The format record remains valid until a new
 *  DLOG_SETUP_MC_REC is encountered.  The record consists of:   
 * 
 *      (DL_RECTYP)     DLOG_SETUP_REC
 *      (DL_FREC_LEN)   length of the format record in BYTEs
 *                      formats terminated by IO_EOR
 * 
 *  (See DLOG_SETUP_REC above) 
 *  NOTE:   this is defined to 20 as to be consistent with the numbering of
 *          dlog records in dlog.hxx.
 */

#define DLOG_SETUP_MC_REC  20

/*  DLOG_MC_REC 
 * 
 *  Dlog_mc_rec defines the multi-site dlog record.  Each record consists of:
 *
 *      (DL_RECTYP)     DLOG_MC_REC
 *      format_offset   the offset into the format table
 *      (DL_DREC_LEN)   length of the remainder of the record in BYTEs
 *      <arguments1>    the data that matches the current setup_mc record
 *      <arguments2>    the actual arguments
 *
 *  The first set of arguments correspond to the currently defined setup_mc
 *  record.  The remaining are associated with the format record corresponding
 *  to the format record offset.
 */

#define DLOG_MC_REC    21

/*  DLOG_DEFINE_MAP_REC
 * 
 *  Dlog_define_map defines a channel map that will be appended to the linked
 *  list of channel maps.  Each record consists of:
 *
 *      (DL_RECTYP)     DLOG_DEFINE_MAP_REC
 *      (INTEGER)       the map number
 *      (LWORD)         the number of pin names that will follow
 *      (DL_STR_TYP)    the pin names - number of them as specified above
 *      (INTEGER)       the number of sites that will follow
 *      (COUNT)         the highest channel number of all channels in all sites
 *      (WORD)          the site channels for each site, one after the other
 *      
 *      For instance, if there are 3 sites with 4 pins each:
 *          site1   - 1  2  3  4
 *          site2   - 5  6  7  8
 *          site3   - 9 10 11 12
 *      the stream of words will be:
 *          1 2 3 4 5 6 7 8 9 10 11 12
 *
 */

#define DLOG_DEFINE_MAP_REC    22

/*  DLOG_SETMAP_REC
 * 
 *  Dlog_setmap specifies that a previously defined channel map should now be
 *  used as the current map.  The record consists of:
 *
 *      (DL_RECTYP)     DLOG_SETMAP_REC
 *      (INTEGER)       the map number
 *
 */

#define DLOG_SETMAP_REC    23



typedef struct 
    {
    LWORD   device_cnt ALIGN_WORD;
    LWORD   bin_len ALIGN_WORD;
    LWORD   bin_cnt[DL_MAX_BIN+1] ALIGN_WORD;
    LWORD   test_cnt ALIGN_WORD;
    } DL_SUBLOT_RESULTS; 





typedef struct
    {
    LWORD   execute_cnt ALIGN_WORD;     /* # of times a test was executed   */
    LWORD   fail_cnt ALIGN_WORD;        /* # of times a test has failed     */
    LWORD   name_len ALIGN_WORD;        /* test name length */
    } DL_H_SUBLOT_TEST_REC;





typedef struct
    {
    LWORD   execute_cnt ALIGN_WORD;                 /* # of times a test was executed */
    LWORD   fail_cnt ALIGN_WORD;                    /* # of times a test has failed   */
    LWORD   name_len ALIGN_WORD;                    /* test name length */
    TEXT    name[DL_MAX_TNAME_LEN + 2] ALIGN_BYTE;  /* Name of test */
    } DL_SUBLOT_TEST_REC;



#ifdef  _LTX_CXX
    }
#endif
     
#endif /* DLOG_FILE_H */
