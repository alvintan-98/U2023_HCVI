/*
 * dlog_access.h - include file, defining access routines used to access
 *          the binary dlog stream.
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *   OS        date      
 *  rev.   (yy-mm-dd)   engineer    comments
 *
 *  10.1    99-03-31    alam        Removed  <util/ltx_trans_path.h>
 *  5.5     97-04-04    jtao        Added U_DBC, U_DBM, and U_PCT to units table.
 *  5.4     96-10-10    sherryl     Changed Revision History format, updated comments.
 *  5.4     96-04-04    sherryl SPR 4422 - moved items common to dlog_access 
 *                          and tester_access out of here and into ltx_lib.h, 
 *                          included ltx_lib.h
 *  96-02-28    sherryl Added dl_free_keys() to prevent memory leaks.
 *  95-10-16    nonny   Changed dl_version to dl_file_version
 *  95-09-20    nonny   Added more access routines to handle summary records
 *  95-08-15    nonny   Addes DL_SUM_DESC and new record types:
 *                      DL_SUBLOT_SUMMARY_T and DL_LOT_SUMMARY_T
 *  95-03-27    sherryl Added "extern" to sts_buf and explained the reason.
 *  95-03-24    sherryl Added void to signature of dl_revision(void);
 *  95-03-24    sherryl Added void to signature of dl_revision(void);
 *  94-06-29    sherryl Added struct_NAME to structures to facilitate debugging.
 *  94-06-24    dano    Changed definition of sts_buf to static so that the compiler
 *                          would not complain about 'multiply defined globals'.
 *  92-10-29    sherryl SPR 3406 - took out standard format record types
 *  91-07-10    sherryl SPR 2868 - added dl_revision
 *  91-10-25    sherryl Added new standard format record types
 *                      Added prototypes for dl_open_server and dl_reopen_server routines
 *                      Added error codes for DL_NO_TESTER, DL_NO_HEAD, DL_NO_CHANS
 *  91-10-24    DRE     Added U_UM, U_J, U_MJ, U_UJ to units table.
 *  91-10-08    sherryl Changed ifndef from DLOG_H to DLOG_ACCESS_H
 *  91-07-11    JHP     Added dl_key_widths()
 *  91-06-13    sherryl Added DL_INTERNAL_ERROR code for use with signal handlers.
 *  91-05-28    sherryl Added status to dl_unit_factor and dl_unit_text
 *  91-04-18    JHP     Added dl_close() and dl_free_rec() 
 *                      Changed the opaque definitions of DLG_REC and DL_ID so 
 *                          ansi C enforces type checking
 *  91-04-04    JHP     Created
 */

#ifndef DLOG_ACCESS_H
#define DLOG_ACCESS_H  

#include "ltx_std.h"
#include "ltx_lib.h"

#ifdef  _LTX_CXX
    extern "C" {
#endif

/* 
 *  Access routines data types:
 * 
 *      The internal structure of these types is not accessible to the user. 
 *      The structure definitions themselves exist simply to give a name to 
 *      the type.  The 'rec' and 'id' fields should never be used.  The types 
 *      are declared in this fashion rather than as voids to provide greater 
 *      type checking.  If they were simply declared as voids, the compiler will 
 *      allow anything to be passed, which is not desirable 
 */ 
   
typedef struct struct_DLG_REC {        /* opaque type for dlog records */
    void    *rec;
    } DLG_REC;
                  
typedef struct struct_DL_ID {        /* opaque type for dlog input streams */
    void    *id; 
    } *DL_ID; 

typedef LTX_STAT DL_STAT;    /* access routine status (see defines below) */

/* Map the value types from LTX_VAL_TYP to DL_VAL_TYP names.  This is done as of
 * LTX OS 5.4 when the LTX_VAL_TYP was introduced.
 */
#define DL_WORD         LTX_WORD
#define DL_LWORD        LTX_LWORD
#define DL_INTEGER      LTX_INTEGER
#define DL_SHORT        LTX_SHORT
#define DL_SET          LTX_SET
#define DL_LIST         LTX_LIST
#define DL_FLOAT        LTX_FLOAT
#define DL_DOUBLE       LTX_DOUBLE
#define DL_STRING       LTX_STRING
#define DL_BOOLEAN      LTX_BOOLEAN
#define DL_CONSTR       LTX_CONSTR
#define DL_WORD_ARR     LTX_WORD_ARR
#define DL_LWORD_ARR    LTX_LWORD_ARR
#define DL_INT_ARR      LTX_INT_ARR
#define DL_SHORT_ARR    LTX_SHORT_ARR
#define DL_FLT_ARR      LTX_FLT_ARR
#define DL_DBL_ARR      LTX_DBL_ARR
#define DL_SET_ARR      LTX_SET_ARR
#define DL_LIST_ARR     LTX_LIST_ARR
#define DL_BOOL_ARR     LTX_BOOL_ARR
#define DL_STR_ARR      LTX_STR_ARR

/* 
 *  Key table: 
 * 
 *      The key table is an array of pointers to char.  The array is indexed 
 *      by key number and each entry is the corresponding key name.  If a key 
 *      number does not exist (such as key number 0), its entry is NULL
 * 
 *      The key table is allocated by calloc(3C).  It should be freed by 
 *      calling dl_free_keys() when it is no longer needed.
 */ 

typedef struct struct_DL_KEY_TAB {
    int         max_entry;          /* maximum valid entry in table         */
    char        *tbl[1];            /* table of keys (indexed by key number)*/
} DL_KEY_TAB;

/* record types */ 
 
enum _DL_TYPES  
    { 
    DL_NO_TYPE_T,          /* unknown record type   */
    DL_FILE_HDR_T,         /* file hdr record type  */       
    DL_SUBLOT_HDR_T,       /* sublot hdr record type*/      
    DL_RUN_HDR_T,          /* run hdr record type   */        
    DL_DATA_T ,            /* data record type      */ 
    DL_KEY_T  ,            /* key record  type      */
    DL_SUBLOT_SUMMARY_T,   /* sublot summary record */
    DL_LOT_SUMMARY_T       /*  lot summary record:  */
    } ;
typedef enum _DL_TYPES DL_TYPES; 

/* Map names originally specified as "DL_" to the new equivalent "LTX_" */
typedef enum _LTX_VAL_TYP DL_VAL_TYP;
typedef LTX_SET_TYP DL_SET_TYP; 
typedef LTX_LIST_TYP DL_LIST_TYP; 
typedef LTX_STR_TYP DL_STR_TYP; 
typedef LTX_VAL DL_VAL; 


/*  Summary record structure */

typedef struct struct_DL_SUM_DESC
{
    float test_min;             /* Lowest test result value             */
    float test_max;             /* Highest test result value            */
    float test_sums;            /* Sum of test result values            */
    float test_sqrs;            /* Sum of squares of test result values */
    long execs;                 /* Number of test executions            */
    long fails;                 /* Number of test failures              */
    long alarms;                /* Number of test alarms                */
    unsigned long test_num;     /* Test number                          */
    int min_max_valid;          /* test_min and test_max values valid   */
    int stats_valid;            /* If YES then mean,sums,sqrs valid     */
    char *test_name;            /* Test name                            */
    char *seq_name;             /* Reserve for LTX use                  */
} DL_SUM_DESC;

typedef struct struct_DL_TEST_SUM_TAB
{
    long max_rec;                /* maximum number of records */
    DL_SUM_DESC *table;          /* summary record table */
} DL_TEST_SUM_TAB;

/* Error codes and msg */

/* The following is the declaration for the error message status buffer.
 * The buffer itself is defined (allocated storage) in the dlog access routine
 * library.  You should not have a variable "sts_buf" in your program.
 * See the section of the Dlog Access Routine document "Error Handling"
 * for additional information.
 */
extern char    sts_buf[];

#define DL_OK               0x0000      /* status ok*/
#define DL_UNIX_ERR         0x0001      /* unix errors, error code from errno */
#define DL_UNEXP_ERR        0x0002      /* unexpected error*/
#define DL_NO_KEY_TAB       0x0003      /* no key table error */
#define DL_TESTER_DOWN      0x0004      /* tester down error */
#define DL_FMT_ERR          0x0005      /* format error */
#define DL_BAD_REC          0x0006      /* unknown or bad record */
#define DL_NO_KEY           0x0007      /* the specified key is not present */ 
#define DL_UNEXPECTED_REC   0x0008      /* a record of an unexpected type was encountered */
#define DL_BAD_SIGNATURE    0x0009      /* bad signature in dlog file header, probably 
                                           not a dlog file */ 
#define DL_BAD_FORMAT       0x000A      /* unsupported dlog file format */ 
#define DL_BAD_VERSION      0x000B      /* unsupported dlog file version */
#define DL_BAD_CONVERSION   0x000C      /* unsupported type conversion */
#define DL_NO_REC           0x000D      /* a record pointer of NULL was passed */
#define DL_NO_ID            0x000E      /* a DL_ID of 0 was passed */
#define DL_INVALID_UNIT     0x000F      /* an invalid unit was passed */
#define DL_NO_TESTER        0x0010      /* no such tester exists */
#define DL_NO_HEAD          0x0011      /* the specified head does not exist */
#define DL_NO_CHANS         0x0012      /* all channels currently in use ( max is 5 ) */
#define DL_NO_SUM_DESC      0x0013      /* NULL summary data structure was passed */
#define DL_NO_SUM_TAB       0x0014      /* NULL summary table was passed */
#define DL_NO_TNAME_TAB     0x0015      /* No test name table */

/* 
 * 
 * DL_INTERNAL_ERROR is for use with signal handlers.  If a signal
 * handler is reached and the code is DL_INTERNAL_ERROR then the
 * error occurred in the dlog_access software.  Other codes are
 * Unix specific codes. 
 * 
 */
/*
 * NOTE TO LTX SOFTWARE DEVELOPERS:  This code is based on an internal ltx software
 * code.  If that is changed this must also be changed to match it.
 *
 */
#define DL_INTERNAL_ERROR   0x7F000001  /* an internal error occurred */

/* 
 *  Unit Modifiers: 
 * 
 *      The following are the constants used for each of the unit modifiers 
 *      in cadence 
 *  NOTE:  The units here should have the same information as those in the file
 *                     include/units.h
 *         A change to one necessitates a change to the other!  
 */ 
 
#ifndef U_NONE
/*    Constant    Value         Cadence keyword(s)      Scale Factor    */
#define U_NONE      0       /*-   no unit modifier                      */
#define U_A         1       /*-   a amp amps                1.0         */
#define U_F         2       /*-   f                         1.0         */
#define U_H         3       /*-   h                         1.0         */
#define U_S         4       /*-   s sec secs                1.0         */
#define U_V         5       /*-   v volt volts              1.0         */
#define U_DB        6       /*-   db                        1.0         */
#define U_DG        7       /*-   dg deg dgr                1.0         */
#define U_FA        8       /*-   fa                        1.0e-15     */
#define U_HZ        9       /*-   hz                        1.0         */
#define U_KV        10      /*-   kv                        1.0e3       */
#define U_MA        11      /*-   ma                        1.0e-3      */
#define U_MF        12      /*-   mf                        1.0e-3      */
#define U_MH        13      /*-   mh                        1.0e-3      */
#define U_MM        14      /*-   mm                        1.0e-3      */
#define U_MS        15      /*-   ms                        1.0e-3      */
#define U_MV        16      /*-   mv                        1.0e-3      */
#define U_MW        17      /*-   mw                        1.0e-3      */
#define U_NA        18      /*-   na                        1.0e-9      */
#define U_NF        19      /*-   nf                        1.0e-9      */
#define U_NH        20      /*-   nh                        1.0e-9      */
#define U_NS        21      /*-   ns                        1.0e-9      */
#define U_NV        22      /*-   nv                        1.0e-9      */
#define U_PA        23      /*-   pa                        1.0e-12     */
#define U_PF        24      /*-   pf                        1.0e-12     */
#define U_PS        25      /*-   ps                        1.0e-12     */
#define U_UA        26      /*-   ua                        1.0e-6      */
#define U_UF        27      /*-   uf                        1.0e-6      */
#define U_UH        28      /*-   uh                        1.0e-6      */
#define U_US        29      /*-   us                        1.0e-6      */
#define U_UV        30      /*-   uv                        1.0e-6      */
#define U_UW        31      /*-   uw                        1.0e-6      */
#define U_GHZ       32      /*-   ghz                       1.0e9       */
#define U_KHZ       33      /*-   khz                       1.0e3       */
#define U_LSB       34      /*-   lsb                       1.0         */
#define U_MHZ       35      /*-   mhz                       1.0e6       */
#define U_OHM       36      /*-   ohm ohms                  1.0         */
#define U_PPM       37      /*-   ppm                       1.0e-6      */
#define U_RAD       38      /*-   rad                       1.0         */
#define U_RPM       39      /*-   rpm                       1.0         */
#define U_V_V       40      /*-   v_v v/v                   1.0         */
#define U_GOHM      41      /*-   gohm gohms                1.0e9       */
#define U_KOHM      42      /*-   kohm kohms                1.0e3       */
#define U_MDGR      43      /*-   mdgr mdeg                 1.0e-3      */
#define U_MM_S      44      /*-   mm_s mm/s mm_sec          1.0e-3      */
#define U_MOHM      45      /*-   mohm mohms                1.0e6       */
#define U_MRAD      46      /*-   mrad                      1.0e-3      */
#define U_TOHM      47      /*-   tohm tohms                1.0e12      */
#define U_V_MS      48      /*-   v_ms v/ms                 1.0e3       */
#define U_V_MV      49      /*-   v_mv v/mv                 1.0e3       */
#define U_V_NS      50      /*-   v_ns v/ns                 1.0e9       */
#define U_V_US      51      /*-   v_us v/us                 1.0e6       */
#define U_V_SEC     52      /*-   v_sec v/s                 1.0         */
#define U_WATTS     53      /*-   watts w                   1.0         */
#define U_UM_S      54      /*-   um_s um_sec               1.0e-6      */
#define U_UM        55      /*-   um                        1.0e-6      */
#define U_J         56      /*-   j                         1.0         */
#define U_MJ        57      /*-   mj                        1.0e-3      */
#define U_UJ        58      /*-   uj                        1.0e-6      */
#define U_DBM       59      /*-   dbm                       1.0         */
#define U_DBC       60      /*-   dbc                       1.0         */
#define U_PCT       61      /*-   pct                       1.0e-2      */
#define U_MILLIOHM  62      /*-   milliohm milliohms        1.0e-3      */
 
#define LAST_UNIT   U_MILLIOHM     

#endif

/*************************/
/* Access routines       */
/*************************/
   
extern  DL_ID           dl_open_file (char *fname, DL_STAT *status ); 
extern  DL_KEY_TAB      *dl_all_keys (DL_ID id, DL_STAT *status );
extern  void            dl_free_keys ( DL_KEY_TAB **key_tab, DL_STAT *status) ;
extern  DLG_REC         *dl_next_rec (DL_ID id, DL_STAT *status);
extern  char            *dl_format (DLG_REC *dl_rec, DL_STAT *status );
extern  DL_TYPES        dl_rec_type (DLG_REC *dl_rec, DL_STAT *status);
extern  char            *dl_format_key (DLG_REC *dl_rec, int key, DL_STAT *status);
extern  unsigned short  *dl_rec_keys (DLG_REC *dl_rec, DL_STAT *status);
extern  int             dl_key_present (DLG_REC *dl_rec, int key, DL_STAT *status);
extern  LTX_VAL         dl_key_val (DLG_REC *dl_rec, int key, DL_STAT *status);
extern  LTX_VAL_TYP     dl_key_typ (DLG_REC *dl_rec, int key, DL_STAT *status );
extern  int             dl_key_bool (DLG_REC *dl_rec, int key, DL_STAT *status );
extern  long            dl_key_long (DLG_REC *dl_rec, int key, DL_STAT *status );
extern  float           dl_key_float (DLG_REC *dl_rec, int key, DL_STAT *status );
extern  double          dl_key_double (DLG_REC *dl_rec, int key, DL_STAT *status );
extern  char            *dl_key_string (DLG_REC *dl_rec, int key, DL_STAT *status );
extern  int             dl_key_unit (DLG_REC *dl_rec, int key, DL_STAT *status );
extern  double          dl_unit_factor (int unit, DL_STAT *status); 
extern  char            *dl_unit_text (int unit, DL_STAT *status); 
extern  void            dl_close (DL_ID *id, DL_STAT *status);
extern  void            dl_free_rec (DLG_REC **dl_rec, DL_STAT *status);
extern  void            dl_key_widths (DLG_REC *dl_rec, int key, int *fwidth,  
                                       int *prec, DL_STAT *status);
extern  DL_ID           dl_open_server ( char *tester, int head, DL_STAT *status );
extern  void            dl_reopen_server ( DL_ID id, DL_STAT *status );
extern  char            *dl_revision (void);
extern  DL_TEST_SUM_TAB *dl_summary_rec (DLG_REC *dl_rec, DL_STAT *status);
extern  long            dl_bin_dev_sum (DLG_REC *dl_rec, long bin_no, DL_STAT *status);
extern  long            dl_dev_sum (DLG_REC *dl_rec, DL_STAT *status);
extern  DL_SUM_DESC     *dl_testnum_sum_rec (DLG_REC *dl_rec, long testnum, DL_STAT *status);
extern  DL_SUM_DESC     *dl_testnam_sum_rec (DLG_REC *dl_rec, char *testnam, DL_STAT *status);
extern  long            dl_sum_rec_site_num (DLG_REC *dl_rec, DL_STAT *status);
extern  void            dl_free_sum_desc (DL_SUM_DESC **sum_desc, DL_STAT *status);
extern  void            dl_free_sum_tab (DL_TEST_SUM_TAB **sum_tab, DL_STAT *status);
extern  long            dl_file_version (DL_ID dl_id, DL_STAT *status);
#ifdef  _LTX_CXX
    }
#endif

#endif
