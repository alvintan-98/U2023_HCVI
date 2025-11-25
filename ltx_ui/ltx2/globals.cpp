/* globals.cxx - File for all the globals used in ltx2.
 * Copyright 1988 - 1991, LTX Corporation
 *
 *  REVISION HISTORY : most recent first
 *       
 *  00-03-28    pssm    SPR LTXun09978 - added lwd_array_typ.
 *  98-11-04    bkd     Added set_list_word_pin_typ
 *  97-07-31    rice    Added new TDEF dbl_array_typ
 *  94-Jan-28   RTP     Added new TDEF's int_lwrd_wrd_array_typ for integer, lword, or word arrays
 *  92-July-08  RTP     Added new TDEF's int_wrd_typ for integer or word
 *                          int_wrd_array_typ for integer or word arrays
 *  10-09-91    DRE   : Added "flt_arr4_typ" TDEF.
 *  03-Aug-91   pk      added pvi_set_size, included pvi.h
 *  17-Jul-91   Sherryl Added std_num_array_typ
 *  03-18-91    Lynn    Added bool_set_typ
 *  10-11-90    FLB     Added tmid_typ
 *  09-05-90    FLB     Added set_int_typ for use by sync_ports load/store state syntax.
 *  27-Jul-90   Ken   : Added "flt_word_typ" 
 *  17-May-90   ALEX  : Added "th_mtx_set_size" and "th_mtx_set_bsize" for the
 *                      Test Head Matrix.
 *  16-Apr-90   NDG   : Added flag debug_signals, signal_names[] 
 *  21-Dec-89   ALEX  : Introduced "short_arr2_typ" TDEF.
 *  07-Dec-89   ALEX  : Introduced "bwlifd_arr_typ" TDEF (accepts boolean, word,
 *                      lword, integer, float and double scalar or any dim array
 *                      and "bool_arr_anydim_typ" TDEF.
 *  24-Oct-89   ALEX  : Introduced "lword_typ" TDEF.
 *  20-Oct-89   ALEX  : Changed "flt_ar1x2_typ" and "flt_ar1x3_typ" TDEF's to
 *                      "flt_arr2_typ" and "flt_arr3_typ" TDEF's respectively.
 *  16-Oct-89   ALEX  : Added "wd_bool_typ" TDEF.
 *  26-Sep-89   ALEX  : Added "flt_ar1x2_typ" and "flt_ar1x3_typ" TDEF's.
 *  21-apr-88   NDG   : Add K_SHORT 
 */


#include <util/ltx_trans_path.h>
#include <stdio.h> 
#include <stdarg.h>

#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"
#include "include/symbol.h"
#include "include/lex.h"                  
#include "include/ltx2.h"
#include "include/func_tab.h"
#include "include/dseg.h"
#include "include/globals.h"
#include "include/proc_num.h"
#include "include/version.h"
#include "include/ap.h"
#include "include/pvi.h"
#include "include/tp.h"

/********************************************************************************/

/* Version Number Globals -- Compiler and Editor */
EXPORT WORD release_no  = RELEASE_NO;    /* major release number */ 
EXPORT WORD version_no  = VERSION_NO;    /* minor release number */

/* compiler/editor debug flags */ 
EXPORT BOOL debug_els  = NO;
EXPORT BOOL debug_stmt = NO;
EXPORT BOOL debug_stack = NO;
EXPORT BOOL debug_signals = NO; /* debug unix signals */

/* list of mode variables */ 
SYM_LIST *mode_vars = NULL; 
 
/* compiler flags  
 */ 
BOOL force_use_stmts = YES;      /* YES => that use statements are necessary */

/* the segment offset counters
 */
LWORD ap_seg     = 0;           /* action packet segment */
LWORD data_seg   = 0;           /* constants, globals and statics */
LWORD proc_num   = FIRST_USER_PROC; /* next procedure number to use */ 
LWORD local_seg  = 0;           /* current local data segment */

/* Editor flags 
 */ 
BOOL  data_seg_change = NO;     /* Yes implies that the data segment
                                   has changed */

/* Current procedure block information 
 */ 
PROC_INFO   *pinfo = NULL;

/* multi-line statement matches 
 */     
EXPORT LEX_VAL private_begin[]          = { BEGIN_PRIVATE, 0 };
EXPORT LEX_VAL private_end[]            = { K_END_PRIVATE, 0 };
EXPORT LEX_VAL static_begin[]           = { BEGIN_STATIC, 0 };
EXPORT LEX_VAL static_end[]             = { K_END_STATIC, 0 };
EXPORT LEX_VAL global_begin[]           = { BEGIN_GLOBAL, 0 };
EXPORT LEX_VAL global_end[]             = { K_END_GLOBAL, 0 }; 
EXPORT LEX_VAL const_begin[]            = { BEGIN_CONST, 0 };
EXPORT LEX_VAL const_end[]              = { K_END_CONST, 0 }; 
EXPORT LEX_VAL mode_begin[]             = { BEGIN_MODE, 0 };
EXPORT LEX_VAL mode_end[]               = { K_END_MODE, 0 }; 
EXPORT LEX_VAL local_begin[]            = { BEGIN_LOCAL, 0 };
EXPORT LEX_VAL local_end[]              = { K_END_LOCAL, 0 }; 

EXPORT LEX_VAL tmethod_args_begin[]     = { BEGIN_TMETHOD_ARGS, 0 };
EXPORT LEX_VAL args_end[]               = { END_ARGS, 0 }; 
EXPORT LEX_VAL class_begin[]            = { BEGIN_CLASS, 0 };
EXPORT LEX_VAL class_end[]              = { END_CLASS, 0 }; 
EXPORT LEX_VAL enum_begin[]             = { BEGIN_ENUM, 0 };
EXPORT LEX_VAL enum_end[]               = { K_END_ENUM, 0 }; 
EXPORT LEX_VAL struct_begin[]           = { BEGIN_STRUCT, 0 };
EXPORT LEX_VAL struct_end[]             = { END_STRUCT, 0 }; 

EXPORT LEX_VAL for_end[]                = {K_END_FOR, 0}; 
EXPORT LEX_VAL for_begin[]              = {K_FOR, 0}; 
EXPORT LEX_VAL while_end[]              = {K_END_WHILE, 0}; 
EXPORT LEX_VAL while_begin[]            = {K_WHILE, 0};
EXPORT LEX_VAL term_set[]               = {K_END_FOR, K_END_WHILE, K_END_IF, 
                                           L_EOF, K_ELSE, K_ELSEIF, 0};
EXPORT LEX_VAL open_set[]               = {K_MAIN, K_FOR, K_WHILE, K_IF, 
                                           K_ELSEIF, K_ELSE, 0};
EXPORT LEX_VAL if_begin[]               = {K_IF, K_ELSEIF, K_ELSE, 0};
EXPORT LEX_VAL elseif_begin[]           = {K_IF, K_ELSEIF, 0};
EXPORT LEX_VAL else_begin[]             = {K_IF, K_ELSEIF, 0};
EXPORT LEX_VAL body_begin[]             = {K_PROCEDURE, K_FUNCTION, 0}; 
EXPORT LEX_VAL end_body_begin[]         = {K_BODY, 0};
EXPORT LEX_VAL end_timeline_begin[]     = {K_DEFINE_PM_TIMELINE, 0};
EXPORT LEX_VAL end_test_begin[]         = {K_TEST, 0};
 
/* Valid Scopes for various statements */
//EXPORT LEX_VAL storage_classes[] = {BEGIN_CONST, BEGIN_STATIC, BEGIN_GLOBAL,
//                                    BEGIN_LOCAL, BEGIN_MODE, 0};

//EXPORT LEX_VAL decl_scopes[] = {K_PROCEDURE, K_FUNCTION, BEGIN_CONST, BEGIN_STATIC,  
//                                BEGIN_GLOBAL, BEGIN_LOCAL, BEGIN_MODE, 0}; 

EXPORT LEX_VAL exec_scopes[] = {K_MAIN, K_BODY, K_FOR, K_WHILE,  
                                K_TEST, K_IF, K_ELSE, K_ELSEIF, 0}; 

/* valid type names for format command */
EXPORT LEX_VAL type_names [] = {K_BOOLEAN, K_INTEGER, K_SHORT, K_WORD, K_UNSIGNED,
                                K_FLOAT, K_DOUBLE, K_STRING, K_SET, K_LIST, 0};

EXPORT LEX_VAL int_types[] = {K_BOOLEAN, K_INTEGER, K_SHORT,
                              K_UNSIGNED, K_WORD, 0 };

EXPORT LEX_VAL real_types[] = {K_FLOAT, K_DOUBLE, 0 };

 
/* Compiler/editor/debugger mode variables */ 
EXPORT BOOL editor = NO;        /* YES if in the editor or debugger */
EXPORT BOOL debugger = NO;      /* YES if in the debugger */ 
EXPORT BOOL prog_loaded = NO;   /* YES if program has been initially
                                   loaded in the debugger */ 
 
/* Enviroment dependent variables
*/
EXPORT WORD ap_set_size = AP_MAX_CHAN_NO; /* Must be multiple of 16 & 24 [word
                                               Aligned 24 * # of controllers] */
EXPORT WORD dps_set_size = 48;      /* Must be multiple of 16 & 24 [word
                                       Aligned 24 * # of controllers] */
EXPORT WORD cbits_set_size = 64;    /* Must be multiple of 16 & 24 [word
                                       Aligned 24 * # of controllers] */
EXPORT WORD th_mtx_set_size = 64;   /* Must be multiple of 16 [word
                                       Aligned 4 * # of controllers] */

EXPORT WORD dp_set_size = NO_DIG_PINS; 
EXPORT WORD pvi_set_size = PVI_MAX_CHAN;
                               
EXPORT FP_LIST *fp_bank = NULL;        /* Function packet with bank select   */
EXPORT FP_LIST *fp_dev = NULL;         /* Function packet with device id     */
EXPORT FP_LIST *fp_end = NULL;         /* Function packet with GBL_EOAP      */

/* Type definitions 
 */
DIM_LIST array = {ANY_HI, 0, NULL};

EXPORT TDEF integer_array_typ      = {ST_INTEGER, &array};
EXPORT TDEF flt_lword_typ          = {ST_FLOAT + ST_LWORD};
EXPORT TDEF flt_word_typ           = {ST_FLOAT + ST_WORD};
EXPORT TDEF flt_int_typ            = {ST_FLOAT + ST_INTEGER}; 
EXPORT TDEF flt_array_typ          = {ST_FLOAT, &array};
EXPORT TDEF dbl_array_typ          = {ST_DOUBLE, &array};
EXPORT TDEF real_array_typ         = {ST_REAL, &array};
EXPORT TDEF short_array_typ        = {ST_SHORT,  &array};
EXPORT TDEF int_array_typ          = {ST_INT, &array};
EXPORT TDEF unsgn_array_typ        = {ST_UNSIGNED, &array};
EXPORT TDEF wd_array_typ           = {ST_WORD, &array};
EXPORT TDEF lwd_array_typ          = {ST_LWORD, &array};
EXPORT TDEF wd_lwd_array_typ       = {ST_LWORD + ST_WORD, &array};
EXPORT TDEF long_array_typ         = {ST_LONG, &array};
EXPORT TDEF string_array_typ       = {ST_STRING, &array};
EXPORT TDEF bool_set_typ           = {ST_BOOLEAN + ST_SET};
EXPORT TDEF bool_set_list_typ      = {ST_BOOLEAN + ST_SET + ST_LIST};
EXPORT TDEF bool_array_typ         = {ST_BOOLEAN, &array};
EXPORT TDEF bool_arr1_typ          = {ST_BOOLEAN, &dim1_anysize};
EXPORT TDEF bool_unsgn_ar_typ      = {ST_UNSIGNED + ST_BOOLEAN, &dim1_anysize};
EXPORT TDEF ap_chan_typ            = {ST_SET + ST_LIST + ST_WORD};
EXPORT TDEF chid_typ               = {ST_WORD + ST_SET + ST_LIST};
EXPORT TDEF float_typ              = {ST_FLOAT};
EXPORT TDEF double_typ             = {ST_DOUBLE};
EXPORT TDEF real_typ               = {ST_REAL};
EXPORT TDEF bool_typ               = {ST_BOOLEAN};
EXPORT TDEF unsigned_typ           = {ST_UNSIGNED};
EXPORT TDEF short_typ              = {ST_SHORT};
EXPORT TDEF tmid_typ               = {ST_TMID};
EXPORT TDEF word_typ               = {ST_WORD};
EXPORT TDEF integer_typ            = {ST_INTEGER };
EXPORT TDEF int_typ                = {ST_INT};
EXPORT TDEF uns_typ                = {ST_UNS};
EXPORT TDEF int_wrd_typ            = {ST_INTEGER | ST_WORD};
EXPORT TDEF int_lwrd_wrd_array_typ = {ST_INTEGER | ST_LWORD | ST_WORD, &array};
EXPORT TDEF int_lwrd_wrd_typ       = {ST_INTEGER | ST_LWORD | ST_WORD};
EXPORT TDEF int_wrd_array_typ      = {ST_INTEGER | ST_WORD, &array};
EXPORT TDEF int_flt_array_typ      = {ST_INT + ST_FLOAT, &array};
EXPORT TDEF integer_flt_array_typ  = {ST_INTEGER + ST_FLOAT, &array};
EXPORT TDEF wd_flt_array_typ       = {ST_WORD + ST_FLOAT, &array};
EXPORT TDEF lwrd_flt_array_typ     = {ST_LWORD + ST_FLOAT, &array};
EXPORT TDEF num_typ                = {ST_NUMERIC}; 
EXPORT TDEF num_bool_typ           = {ST_NUMERIC + ST_BOOLEAN};
EXPORT TDEF string_typ             = {ST_STRING};
EXPORT TDEF set_unsgn_typ          = {ST_SET + ST_UNSIGNED};
EXPORT TDEF set_short_typ          = {ST_SET + ST_SHORT};
EXPORT TDEF set_word_typ           = {ST_SET + ST_WORD};
EXPORT TDEF set_int_typ            = {ST_SET + ST_INT};
EXPORT TDEF set_list_typ           = {ST_SET + ST_LIST};
EXPORT TDEF set_list_word_typ      = {ST_SET + ST_LIST + ST_WORD};
EXPORT TDEF list_long_typ          = {ST_LIST + ST_LONG};
EXPORT TDEF list_short_typ         = {ST_LIST + ST_SHORT};
EXPORT TDEF list_word_typ          = {ST_LIST + ST_WORD};
EXPORT TDEF list_word_pin_typ      = {ST_LIST | ST_WORD | ST_PIN_LIST | ST_PIN};
EXPORT TDEF set_typ                = {ST_SET};
EXPORT TDEF list_typ               = {ST_LIST};
EXPORT TDEF all_typ                = {ST_ALL};
EXPORT TDEF long_typ               = {ST_LONG};
EXPORT TDEF lng_st_typ             = {ST_LONG + ST_SET};
EXPORT TDEF int_str_typ            = {ST_INT + ST_STRING};
EXPORT TDEF no_typ                 = {0};
EXPORT TDEF all_typ_plus_vp_acc    = {ST_ALL + ST_VP_ACC };
EXPORT TDEF flt_arr2_typ           = {ST_FLOAT, &dim1_2};
EXPORT TDEF flt_arr3_typ           = {ST_FLOAT, &dim1_3};
EXPORT TDEF flt_arr4_typ           = {ST_FLOAT, &dim1_4};
EXPORT TDEF flt_arr_any_2_typ      = {ST_FLOAT, &dim2_any_2};
EXPORT TDEF wd_bool_typ            = {ST_WORD + ST_BOOLEAN};
EXPORT TDEF int_bool_typ           = {ST_INTEGER + ST_BOOLEAN};
EXPORT TDEF lword_typ              = {ST_LWORD};
EXPORT TDEF short_arr2_typ         = {ST_SHORT, &dim1_2};
EXPORT TDEF std_num_array_typ      = {ST_FLOAT + ST_DOUBLE + ST_INTEGER, &dim1_anysize};
EXPORT TDEF std_num_arrayx_typ     = {ST_FLOAT + ST_DOUBLE + ST_INTEGER, &dimx_anysize};
EXPORT TDEF wd_lword_typ           = {ST_UNS};
EXPORT TDEF real_uns_typ           = {ST_REAL + ST_UNS};
EXPORT TDEF pin_typ                = {ST_PIN};
EXPORT TDEF word_pin_typ           = {ST_WORD | ST_PIN};
EXPORT TDEF pin_group_typ          = {ST_PIN_GROUP};
EXPORT TDEF all_pin_typ            = {ST_PIN_TYPE};
EXPORT TDEF pin_group_arr_typ      = {ST_PIN_GROUP, &array};
EXPORT TDEF string_pin_group_typ   = {ST_STRING | ST_PIN_GROUP};

EXPORT TDEF word_str_typ           = {ST_STRING | ST_WORD};
EXPORT TDEF short_wd_typ           = {ST_SHORT  | ST_WORD};
EXPORT TDEF short_wd_array_typ     = {ST_SHORT  | ST_WORD, &array};

EXPORT TDEF all_typ_arrays      = {ST_ALL,               &dimx_anysize};
EXPORT TDEF bool_arr_anydim_typ = {ST_BOOLEAN,           &dimx_anysize};
EXPORT TDEF str_arr_anydim_typ  = {ST_STRING,            &dim1_anysize};
EXPORT TDEF all_num_array_typ   = {ST_NUMERIC,           &dimx_anysize};
EXPORT TDEF real_uns_array_typ  = {ST_REAL | ST_UNS,     &dimx_anysize};
EXPORT TDEF real_uns_int_array_typ  = {ST_REAL | ST_UNS | ST_INTEGER,     &dimx_anysize};
EXPORT TDEF num_str_bool_array_typ   = {ST_NUMERIC|ST_STRING|ST_BOOLEAN,           &dimx_anysize};
EXPORT TDEF all_num_1arr_typ    = {ST_NUMERIC,           &dim1_anysize};
EXPORT TDEF all_num_bool_array_typ = {ST_NUMERIC | ST_BOOLEAN ,           &dimx_anysize};
EXPORT TDEF std_flt_array_typ   = {ST_FLOAT,             &dimx_anysize};
EXPORT TDEF std_lwd_array_typ   = {ST_LWORD,             &dimx_anysize};
EXPORT TDEF std_dbl_array_typ   = {ST_DOUBLE,            &dimx_anysize};
EXPORT TDEF flt_wrd_anydim_typ  = {ST_FLOAT   | ST_WORD, &dimx_anysize};
EXPORT TDEF word_arr_anydim_typ = {             ST_WORD, &dimx_anysize};
EXPORT TDEF bwlifd_arr_typ      = {ST_BOOLEAN | ST_WORD | ST_LONG | ST_REAL, &dimx_anysize};

EXPORT TDEF pin_list_typ        = {ST_PIN_LIST};
EXPORT TDEF list_pin_typ        = {ST_PIN_LIST | ST_PIN};
EXPORT TDEF set_list_word_pin_typ   = {ST_SET | ST_LIST | ST_WORD | ST_PIN_LIST | ST_PIN};

EXPORT TDEF object_typ          = {ST_OBJECT};
EXPORT TDEF object_anydim_typ   = {ST_OBJECT, &dim1_anysize};

EXPORT TDEF struct_typ          = {ST_STRUCT};
EXPORT TDEF struct_anydim_typ   = {ST_STRUCT, &dim1_anysize};

EXPORT TDEF typecast_array_typ  = {ST_NUMERIC | ST_STRING | ST_SET | ST_BOOLEAN | ST_VP_ACC, &dim1_anysize};

EXPORT  const char *signal_names[] = 
             { 
               " ",             /* 0 */
               "SIGHUP",        /* 1     hangup                                           */
               "SIGINT",        /* 2*    interrupt (rubout)                               */
               "SIGQUIT",       /* 3*    quit (ASCII FS)                                  */
               "SIGILL",        /* 4*    illegal instruction (not reset when caught)      */
               "SIGTRAP",       /* 5*    trace trap (not reset when caught)               */
               "SIGIOT",        /* 6     used by abort(SIGABRT), replace SIGIOT in the  future     */
               "SIGEMT",        /* 7*    EMT instruction                                  */
               "SIGFPE",        /* 8*    floating point exception                         */
               "SIGKILL",       /* 9     kill (cannot be caught or ignored)               */
               "SIGBUS",        /* 10*    bus error                                       */
               "SIGSEGV",       /* 11*   segmentation violation                           */
               "SIGSYS",        /* 12*   bad argument to system call                      */
               "SIGPIPE",       /* 13    write on a pipe with no one to read it           */
               "SIGALRM",       /* 14    alarm clock                                      */
               "SIGTERM",       /* 15    software termination signal from kill            */
               "SIGUSR1",       /* 16    user defined signal 1                            */
               "SIGUSR2",       /* 17    user defined signal 2                            */
               "SIGCLD",        /* 18*  **  death of a child                              */
               "SIGAPOLLO",     /* 19*   Apollo-specific fault                            */
               "SIGSTOP",       /* 20   /stop, cannot be caught, held, or ignored         */
               "SIGTSTP",       /* 21    stop signal generated from keyboard              */
               "SIGCONT",       /* 22    continue after stop                              */
               "SIGCHLD",       /* 23    child status has changed                         */
               "SIGTTIN",       /* 24    background read attempted from control terminal  */
               "SIGTTOU",       /* 25    background write attempted to control terminal   */
               "SIGPOLL",       /* 26    -pollable event occured or SIGIO i/o is possible on a descriptor or SIGTINT input record is available at control terminal */
               "SIGXCPU",       /* 27    cpu time limit exceeded                          */
               "SIGXFSZ",       /* 28    file size limit exceeded                         */
               "SIGVTALRM",     /* 29    virtual time alarm                               */
               "SIGPROF",       /* 30    profiling timer alarm                            */
               "SIGURG",        /* 31    urgent condition present on socket               */
               "SIGWINCH"       /* 32    window size changes                              */
              }  ;  

