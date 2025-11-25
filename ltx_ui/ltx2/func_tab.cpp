/* 
 * func_tab.c   - Contains the built-in function and procedure table 
 *                for LTX2 
 *          Copyright 1988 - 1991, LTX Corporation
 */ 
/* 
 *  REVISION HISTORY : most recent first 
 * 
 *
 *  08-12-18    Albert  Added complex_to_real and real_to_complex BIFs
 *  08-11-07    Albert  Added output_summary, summary_event, end_of_lot_event, end_of_wafer_event BIFs
 *  08-07-21    Albert  Added dut_eeprom_read and dut_eeprom_write functions
 *  08-07-02    Albert  Added p_chmod BIF
 *  07/11/16    son     Added ecps_ptc BIF
 *  06/02/01    krg     Added FXTMU
 *  05/03/15    mrl     Added DIGHSB
 *  05/03/15    mrl     Added HCOVI
 *  07-12-04    krg     Added sigma 
 *  03-10-03    son     Added tester_type
 *  03-10-01    son     Added get_hw_baseline
 *  03-05-30    ll      Added meas_freq
 *  03-04-02    son     Added set_sites
 *  02-11-22    ll      Added expand_segments bif
 *  02-10-22    son     Alignment project: removed unsuported and unused bifs
 *  02-08-18    son     Added ADC and DAC functions(LTXun22649)
 *  02-07-29    son     Added snap_timer(LTXun20699)
 *  02-06-20    son     Moved polar_to_cartesian and cartesian_to_polar to
 *                      spec_proc_tab(LTXun21639)
 *  02-09-26    bkd     Added dpro ptc bif
 *  02-09-13    aday    LTXun23285 : ramp -> generate_ramp, triangle -> generate_triangle
 *  02-06-14    aday    Changed sine_bin and sine_frequency to float and double versions
 *  02-05-08    aday    Changed float_to_int to float_to_lword, added double_to_lword
 *  02-04-16    bji     Added get_swbins bif
 *  02-08-18    son     Added ADC and DAC functions(LTXun22649)
 *  02-07-29    son     Added snap_timer(LTXun20699)
 *  02-06-20    son     Moved polar_to_cartesian and cartesian_to_polar to
 *                      spec_proc_tab(LTXun21639)
 *  02-03-28    son     Added pack_words_into_lword and split_lword_into_word BIFs
 *  00-11-25    bji     Added dlog_text and debug_text bifs
 *  01-11-16    aday    Added float_to_int under DSP Send 3GL+
 *  01-11-12    aday    Added ramp, triangle, sine_bin and sine_frequency under DSP Send 3GL+
 *  01-02-23    ll      Added make_<window_name>_window() BIFs
 *  00-11-02    jjl     Added pick_segments bif
 *  00-09-21    dlr     Fixed SPR LTXun13365 rfmp_ptc
 *  00-08-23    jjl     Added linear_regression bif
 *  00-08-14    jjl     Added pick_elements bif
 *  00-08-07    dlr     Added rfmp support
 *  99-11-16    pssm    Added cps_ptc BIF
 *  99-08-18    aday    Added tc_type bif.
 *  98-07-24    ken     Added evx_breakpoint BIF
 *  97-01-31    gjr     Added restricted_board_chans
 *  97-01-31    gjr     Added restricted_board_filter
 *  97-01-27    gjr     Changed restricted_get_board to restricted_get_boards
 *  96-11-06    gjr     Changed Cadence all_chans() to inventory_all_chans()
 *  96-08-12    gjr     Added updated names and formats for inventory bifs.
 *  96-05-29    gjr     Added new bifs for inventory project.
 *  96-04-26    bnk     Added new bifs for pif.
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  95-09-12    jec     Added support for virtual_inventory_mode:
 *                      p_inq_virtual_inventory, n_inq_virtual_inventory,
 *                      p_set_virtual_inventory, n_set_virtual_inventory,
 *                      inq_virtual_inventory, set_virtual_inventory to proc_tab[].
 *  03/07/95    dano    Added nic_shell_command entry back in again (got lost somehow).
 *  02/10/95    rjn     Added functions for CSPI vp and removed all vp_80 stuff
 *  02/10/95    rjn     SPR 5331- Removed comments from vp_corr, vp_conv, and vp_dot
 *                          that Jeff had put in.
 *  02/06/95    dano    Added wait_for_nic_shell_command entries.
 *  01/17/95    bkd     Changed tester_is_sim() bif to tester_simulated(), as
 *                          per request of marketing.
 *  01/10/95    bkd     Added tester_is_sim bif.
 *  03/01/94    alski   Changed new_lcalloc to calloc.
 *  12/14/93    jhp     Commented out functions that are not working and tested
 *                      in vp_ck.  Functions that do not work at all are commented
 *                      out of the bif table.  Functions that are just missing types
 *                      are modified to only accept valid types.  All of these are
 *                      marked by jhp comments 
 *  12/08/93    jhp     Changed the vp typecast functions to make words/shorts
 *                      and integers/lwords interchangeable
 *  12/08/93    jhp     Changed mxml (matrix multiply) to accept accumulators on
 *                      each parameter
 *  12/05/93    jhp     Added typecast built-ins
 *  11/23/93    bkd     fixed n_vp_sadd[] to contain trailing NULL.
 *  11/22/93    pk/bkd  merge VP80 functions into 4.5
 *  10/25/93    pk      SPR #540 - xtrm() tables aren't handling shorts
 *                          correctly                                  
 *  11-oct-93   Sherryl SPR 3868,3867 - added F_SITE1_CHANS
 *  21-jun-93   tga     Added BIF vp_mxml.
 *  05/21/93    pk      fix args to cpiv,scml,cpiv,mxml,trans
 *  05/18/93    pk      add more VP80 bifs
 *  04/23/93    pk      add some new VP80 bifs
 *  13-nov-92   Sherryl SPR 3489 - p_dlist_inq_io,  p_dlist_inq_printer
 *                          p_dlist_inq_part_per_page
 *  04-sep-92   Sherryl SPR 3119 - Added pin_number_mc. 
 *                      SPR 2698 - Changed pin_name bif to pin_name_mc. 
 *  16-jul-92   Sherryl Added dlog bifs: dlog_mc_sort, dlog_inq_mc_sort
 *  15-apr-92   FLB     Added all_tm_list and tm_list to support system_stored_states.
 *  13-mar-92   Sherryl Added dlog/dlist bifs:
 *                          p_dlog_fails_or_alarms_filter, p_dlog_skip_n_filter
 *                          p_dlog_test_name_filter, p_dlog_clear_filter
 *                          p_dlist_clear_filter
 *  28-jan-92   Ken     Re inserted the change described below which was lost
 *                  [ 05-15-91    AMM     Added p_program_load_path and n_program_name_path.]
 *                  [        Modififed proc_tab[] to contain new bif.                       ]
 *  12-Dec-91   judd    ANSI Task Force: renamed 'polar' to 'sbif_polar'.
 *  11-05-91    judd    ANSI Task Force
 *  10-04-91    SKIP    Added p_dp_cpm_offset, and n_dp_cpm_offset, and added new bif
 *                      dp_cpm_offset to proc_tab[].
 *  07-16-91    Sherryl Added dlog multi channel support:
 *                          p_set_map, p_multi_site_chans, p_site_chan, p_site_num,
 *                          p_pin_name, p_site_fail, p_active_sites_set
 *  05-09-91    EYM     Deleted set_reduce as not called
 *  12-14-90    EYM     Converted into C++
 *  09/26/90    JHP     Added dlog_new_file
 *  08/04/90    JHP     added scatter_1d, gather_1d, and transpose
 *  08/01/90    JHP     added dlist built-ins
 *  06-15-90    FLB     Added "20-Jan-89    JFS     Added ocs_menu."
 *  05-18-90    JHP     Added conformant array and slice bifs.  Most are only 
 *                      use internally, and thus don't appear in the table.
 *  01-03-90    ALEX    Added vp_type 
 *  11-29-89  ALEX+NDG  Fixed a problem with new Pacemaker bifs in "integ"
 *  11-27-89    NDG     Add {0} to the end of n_ structures so that they initialized
 *                      correctly 
 *  11-22-89    NDG     Changed the place F_PM_ADD_JUMP_LABEL_HI, F_PM_ADD_JUMP_LABEL_LO in the table
 *                      from 19 to 21 
 *  11-17-89    ALEX    Changed F_PM_ADD_COND_LOOP_END, F_PM_ADD_JUMP_LABEL, F_PM_ADD_JUMP_ID
 *                      to F_PM_ADD_COND_LOOP_END_HI, F_PM_ADD_JUMP_LABEL_HI, F_PM_ADD_JUMP_ID_HI
 *                      and added the corresponding ones with '?*_LO' for the pmfct.c.
 *  11-14-89    FLB     Changed return value of crate_number and slot_number from
 *                          ST_SHORT to ST_WORD since all other routines requiring
 *                          crate and/or slot numbers expect them to be of type WORD.
 *  10-20-89    ALEX    Removed "dim1by2" and "dim1by3" DIM_LIST's.
 *  10-02-89    NDG     Changed second parameter of p_send_ap and rcv_data from
 *                          ST_INTEGER to ST_TMID.  Also changed first parameter to 
 *                          allow an expression.
 *  10-02-89    FLB     Changed name of crate_num and slot_num to crate_number and
 *                          slot_number respectively.
 *  09-28-89    FLB     Added F_PM_ADD_JUMP_ID and changed F_PM_JUMP_LABEL 
 *                          to F_PM_ADD_JUMP_LABEL.
 *  09-26-89    ALEX    Added "dim1by2", "dim2_3" and "dim1by3" DIM_LIST's.
 *  09-26-89    FLB     Added F_PM_ADD_LABEL and F_PM_JUMP_LABEL.
 *  09-14-89    FLB     Added F_CRATE_NUM, F_SLOT_NUM, F_CARD_ADDR.
 *  04/24/89    JTM     Added F_PMGR_DP_CPM_MAP, F_PMGR_DP_DPM_MAP, F_PMGR_DP_DSPI_MAP,
 *                       F_PMGR_DP_DSPO_MAP, F_PMGR_DP_LOAD_PATTERN, F_PMGR_DP_UNLOAD_PATTERN
 *  03/09/89    JTM     Added bif_to_sym to map bif number to symbol table entry
 *  15-Feb-89   ALEX    Removed quote from "p_vp_i2sp[]" and "n_vp_i2sp[]" to
 *                       accept SHORT.
 *  10-Feb-89   JTM     Added vp_dot, vp_piv, vp_poly, vp_ramp, and vp_spiv to
 *                       list of supported vector processor functions
 *  01-Feb-89   JTM     Added laser_function F_LAS_FCT for Bob Kathman
 *  27-Jan-89   JTM     Added vp_corr to the list of vector processor bifs
 *  24-Jan-89   JTM     Added halt_on_math_error and math_error occured TEMPORARILY!!!
 *  17-Jan-89   JTM     Added vp_conv to vector processor BIF's
 *  03-JAN-89           change seek to accept filexpr as parameter
 *  07-Dec-88   JTM     Added dlog_set_max_devices and dlog_inq_max_devices
 *  06-Dec-88   JTM     Fixed F_V_D_SADD and F_V_D_SSUB to be double precision
 *  08-Nov-88   JTM     Fixed return type for summary BIF to be NULL
 *  28-Oct-88   JTM     Added BIF calls for summary and CADENCE internal
 *                      functions for lists and strings
 *  01-SEP-88          Added dlog_on, dlog_inq_on, dget_rewind, dlog_sublot_header,
 *                     summary_lot_header, summary_sublot_header to the BIF tables
 *  12-JUL-88          change inquire,truncate,flush,locate
 *                     to accept filexpr as parameter
 *  31-MAY-88           Fixed change below for BIF type conversion
 *  26-May-88   JFS    changed the names of format_cond_loop, 
 *                          format_end_cond_loop, add_cond_loop and add_end_cond_loop
 *                          to *clock*
 *  
 *  24-may-88   NDG comment TypeCast functions out of  proc_tab
 *                   since  they are operators now.
 *
 *                   ************** NOTE ************
 *                   We also have to comment all the code that follows 
 *                   them i.e. word_reduce e.t.c.
 *
 *  28-apr-88   NDG Add SHORT integers
 * 
 *  06-apr-88   NDG The range of lword values should be
 *                  MIN_LWORD .. MAX_LWORD in function unsigned_reduce
 *                  Also change the range of word values  in function
 *                  word_reduce to be MIN_WORD .. MAX_WORD
 *                          
 *
 */

#include <util/ltx_trans_path.h>

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <errno.h>

#include "include/func_tab.h"
#include "include/mathfct.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/ltx2_error.h"
#include "include/bif.h"
#include "include/ftab.h"
#include "include/reduce.h"
#include "include/statement.h"
#include "include/strlib.h"
#include "include/panic.h"
#include "include/iostmt.h"
#include "include/listlib.h"
#include "include/sbif.h"
#include "include/evx_stmts.ph"
#include "include/tmethod.hxx"

/************************************************************************************/
/*               external declarations                                              */
/************************************************************************************/

/* two element dimlist (for result of fvm) */ 
EXPORT DIM_LIST dim1_2 = {2, 0, NULL};

/* Three element dimlist */ 
EXPORT DIM_LIST dim1_3  = {3, 0, NULL};

/* four element dimlist (for result of xtrm) */ 
EXPORT DIM_LIST dim1_4 = {4, 0, NULL};

/* 6 element dimlist (for result of xtrm) */ 
EXPORT DIM_LIST dim1_6 = {6, 0, NULL};

/* 9 element dimlist (for result of meas_freq) */
/* 16 element list for restricted_board_eeprom */
EXPORT DIM_LIST dim1_16 = {16, 0, NULL};

/* 17 element list for read_eeprom */
EXPORT DIM_LIST dim1_17 = {17, 0, NULL};

/* 1 element list for dut_eeprom_write and dut_eeprom_write_header */
EXPORT DIM_LIST dim1_1 = {1, 0, NULL};

/* one dimensional dimlist of anysize */
EXPORT DIM_LIST dim1_anysize = {ANY_HI, 0, NULL};

/* two dimensional dimlist of anysize */ 
EXPORT DIM_LIST dim2_anysize = {ANY_HI, 0, &dim1_anysize};

/* dimlist of any size and any number of dimensions */ 
EXPORT DIM_LIST dimx_anysize = {ANY_DIM, 0, NULL};

/* two dimensional dimlist of size [N,2] for complex arrays */
EXPORT DIM_LIST dim2_any_2 = {ANY_HI, 0, &dim1_2};

/* multisite dimlist */
EXPORT DIM_LIST dim_multisite = {MAX_SITES, 1, NULL};

/* numeric limits */
#ifndef MIN_INT
#define MIN_INT (-MAX_INT - 1)
#endif      

/* 06-apr-88 define MIN_LWORD, MIN_WORD                */       
#ifndef MAX_LWORD
#define MAX_LWORD   (2.0 * ((double) MAX_INT) + 1.0)
#endif      

#ifndef MIN_LWORD
#define MIN_LWORD   ( - MAX_LWORD - 1 )          
#endif      

#ifndef MIN_WORD
#define MIN_WORD   ( -MAX_WORD - 1 )          
#endif      




/*-p-   The Built-in Procedure and Function Descriptor Table 
 * 
 *      Each procedure has an array of formal parameter descriptions
 *      terminated by a parameter with type 0.  Each parameter 
 *      consists of the following two values: 
 * 
 *      TDEF   type         - A type descriptor.  Multiple base 
 *                            types are allowed.  Arrays can be 
 *                            specified, a hi dimension value 
 *                            of zero accepts any dimension, otherwise
 *                            the dimension must match exactly.  In 
 *                            all cases the number of dimensions must                    
 *                            match exactly.  Type describes the 
 *                            acceptable set of types
 *
 *      WORD   flags        - Set of flags that describe how the  
 *                            argument should be parsed and passed 
 *                            to the built-in.  The flags are described 
 *                            in ftab.h.  As this field used to be a 
 *                            boolean, arguments that have no flags 
 *                            or need to specify only FT_EXPR, may 
 *                            still use YES or NO to initialize this
 *                            field.
 * 
 *      TDEF    rtype       - Desired result type.  If rtype is 
 *                            different from the actual argument 
 *                            found the argument will be cast to 
 *                            rtype.  Currently this will only 
 *                            work between scalar numeric types. 
 *                            A base type of zero indicates that 
 *                            no cast should be performed.  Valid 
 *                            only with expressions.
 * 
 * 
 *      In addition, each procedure and function has a function 
 *      number that is used to identify  the function to the  
 *      backend.  In the case of functions that handle multiple 
 *      types, there is a seperate number for each type.  The 
 *      numbers are stored in an array where each element consists 
 *      of the base type and the corresponding function number.   
 *      The type stored is not the result type of the function -- 
 *      it is the type of the first argument of the function.  This 
 *      allows the table to handle functions that always return 
 *      the same type but accept different types of arguments. 
 *      This will only work for the first parameter of any function 
 *      or procedure.  If more than one parameter needs to have 
 *      multiple types, the function will have to be hardcoded.
 * 
 *      Functions that can be reduced will also have a function 
 *      for that purpose associated with them.  The function should 
 *      accept two arguments:  the expression term that the resultant
 *      constant should be placed into, and the list of arguments 
 *      for the function.  It is safe for these functions to assume 
 *      that these arguments are constants of a valid type.
 */ 

/*-p-   Set and read address built-ins.  These routines allow 
 *      the user to access specific hardware addresses in the 
 *      TC.   
 */

PRIVATE PARM p_complex_multiply[] = {
  {{ST_REAL, &dim1_anysize, NULL}, 0, NULL_INIT_TDEF},
  {{ST_REAL, &dim1_anysize, NULL}, FT_XFER_TYP, NULL_INIT_TDEF},
  NULL_INIT_PARM,
  };

PRIVATE FNUM n_complex_multiply[] = {
  {F_COMPLEX_MULTIPLY_FLOAT, ST_FLOAT},
  {F_COMPLEX_MULTIPLY_DOUBLE, ST_DOUBLE},
  NULL_INIT_FNUM,
  };

PRIVATE PARM p_complex_divide[] = {
  {{ST_REAL, &dim1_anysize, NULL}, 0, NULL_INIT_TDEF},
  {{ST_REAL, &dim1_anysize, NULL}, FT_XFER_TYP, NULL_INIT_TDEF},
  NULL_INIT_PARM,
  };

PRIVATE FNUM n_complex_divide[] = {
  {F_COMPLEX_DIVIDE_FLOAT, ST_FLOAT},
  {F_COMPLEX_DIVIDE_DOUBLE, ST_DOUBLE},
  NULL_INIT_FNUM,
  };

PRIVATE PARM p_get_tag_array[] = {
  {{ST_NUMERIC, &dim1_anysize, NULL}, 0, NULL_INIT_TDEF},
  {{ST_LWORD | ST_INTEGER}, 0, NULL_INIT_TDEF},       
  NULL_INIT_PARM,
  };

PRIVATE FNUM n_get_tag_array[] = {
  {F_GET_TAG_ARRAY_FLOAT, ST_FLOAT},
  {F_GET_TAG_ARRAY_DOUBLE, ST_DOUBLE},
  {F_GET_TAG_ARRAY_WORD, ST_WORD},
  {F_GET_TAG_ARRAY_LWORD, ST_LWORD},
  NULL_INIT_FNUM,
  };

PRIVATE PARM p_get_tag_array_keep[] = {
  {{ST_INT, &dim1_anysize, NULL}, 0, NULL_INIT_TDEF},
  {{ST_LWORD | ST_INTEGER}, 0, NULL_INIT_TDEF},       
  NULL_INIT_PARM,
  };

PRIVATE FNUM n_get_tag_array_keep[] = {
  {F_GET_TAG_ARRAY_KEEP_WORD, ST_WORD},
  {F_GET_TAG_ARRAY_KEEP_LWORD, ST_LWORD},
  NULL_INIT_FNUM,
  };

PRIVATE PARM p_mag_to_dbc[] = {
  {{ST_REAL, &dim1_anysize, NULL}, 0, NULL_INIT_TDEF},
  {{ST_REAL, &dim1_anysize, NULL}, FT_XFER_TYP, NULL_INIT_TDEF},
  NULL_INIT_PARM,
  };

PRIVATE FNUM n_mag_to_dbc[] = {
  {F_MAG_TO_DBC_FLOAT, ST_FLOAT},
  {F_MAG_TO_DBC_DOUBLE, ST_DOUBLE},
  };

PRIVATE PARM p_set_adr[] = { 
    {{ST_UNSIGNED}, YES, NULL_INIT_TDEF},   /* address */ 
    {{ST_WORD}, YES, NULL_INIT_TDEF},       /* value to set address to */ 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_set_adr[] = {F_SET_ADR, ST_UNSIGNED}; 
 
PRIVATE PARM p_read_adr[] = { 
    {{ST_UNSIGNED}, YES, NULL_INIT_TDEF},   /* address */ 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_read_adr[] = {F_READ_ADR, ST_UNSIGNED};

PRIVATE PARM p_ltx_set_adr[] = { 
    {{ST_UNSIGNED}, YES, NULL_INIT_TDEF},   /* address */ 
    {{ST_WORD}, YES, NULL_INIT_TDEF},       /* value to set address to */ 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_ltx_set_adr[] = {F_LTX_SET_ADR, ST_UNSIGNED}; 

PRIVATE PARM p_ltx_read_adr[] = { 
    {{ST_UNSIGNED}, YES, NULL_INIT_TDEF},   /* address */ 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_ltx_read_adr[] = {F_LTX_READ_ADR, ST_UNSIGNED};

PRIVATE PARM p_ltx_set_l_adr[] = {
    {{ST_UNSIGNED}, YES, NULL_INIT_TDEF},
    {{ST_LWORD | ST_INTEGER}, YES, NULL_INIT_TDEF},       /* value to set address to */ 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_ltx_set_l_adr[] = {F_LTX_SET_L_ADR, ST_UNSIGNED};

PRIVATE PARM p_ltx_read_l_adr[] = { 
    {{ST_UNSIGNED}, YES, NULL_INIT_TDEF},   /* address */ 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_ltx_read_l_adr[] = {F_LTX_READ_L_ADR, ST_UNSIGNED};

PRIVATE PARM p_ltx_is_mem[] = { 
    {{ST_UNSIGNED}, YES, NULL_INIT_TDEF},   /* address */ 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_ltx_is_mem[] = {F_LTX_IS_MEM, ST_UNSIGNED};

PRIVATE PARM p_chk_hd_sts[] = { 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_chk_hd_sts[] = {F_CHK_HD_STS, 0};

PRIVATE PARM p_chk_sa_sts[] = { 
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_chk_sa_sts[] = {F_CHK_SA_STS, 0};

PRIVATE PARM p_set_sites[] = {
  {{ST_BOOLEAN, &dim_multisite, NULL}, 0, NULL_INIT_TDEF},
  NULL_INIT_PARM,
  };

PRIVATE FNUM n_set_sites[] = {
  {F_SET_SITES, 0},
  };

/*-p-   Set_priority allows the user to set the processor  
 *      priority so that certain interrupts can be masked out
 *      or allowed for 
 */ 

PRIVATE PARM p_set_priority[] = { 
    {{ST_INTEGER}, YES, NULL_INIT_TDEF},      /* priority level (0 -7) */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_set_priority[] = {F_SET_PRIORITY, ST_INTEGER};

/*-p-   I/O built-ins 
 * 
 *      The more complex built-ins (such as print and input) 
 *      are too complex for this table and are parsed by hand -- 
 *      They can be found in iostmt.c 
 */

PRIVATE PARM p_seek[] = { 
    {{ST_INTEGER}, FT_EXPR, NULL_INIT_TDEF},     /* filexpr */ 
    {{ST_INTEGER}, YES, NULL_INIT_TDEF},    /* seek key (bytes) */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_seek[] = {F_SEEK, ST_INTEGER};

PRIVATE PARM p_locate[] = { 
    {{ST_INTEGER}, FT_EXPR, NULL_INIT_TDEF},     /* filexpr */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_locate[] = {F_LOCATE, ST_INTEGER};

PRIVATE PARM p_truncate[] = { 
    {{ST_INTEGER}, FT_EXPR, NULL_INIT_TDEF},     /* filexpr */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_truncate[] = {F_TRUNCATE, ST_INTEGER};

PRIVATE PARM p_flush[] = { 
    {{ST_INTEGER}, FT_EXPR, NULL_INIT_TDEF},     /* filexpr */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_flush[] = {F_FLUSH, ST_INTEGER};

PRIVATE PARM p_inquire[] = { 
    {{ST_INTEGER}, FT_EXPR, NULL_INIT_TDEF},     /* filexpr */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_inquire[] = {F_INQUIRE, ST_INTEGER};

PRIVATE PARM p_delete[] = { 
    {{ST_STRING}, YES, NULL_INIT_TDEF},    /* pathname */ 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_delete[] = {F_DELETE, ST_STRING};

PRIVATE PARM p_exist[] = { 
    {{ST_STRING}, YES, NULL_INIT_TDEF},     /* pathname */
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_exist[] = {F_EXIST, ST_STRING}; 

PRIVATE PARM p_io_errnum[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_io_errnum[] = { 
    {F_IO_ERRNUM, 0},
    NULL_INIT_FNUM, 
    };



/*-p-   Error/fault built-ins 
 */

PRIVATE PARM p_errnum[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_errnum[] = {
    {F_GET_ERRNUM, 0}, 
    NULL_INIT_FNUM,
    }; 


PRIVATE PARM p_clear_errnum[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_clear_errnum[] = {
    {F_CLR_ERRNUM, 0}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_errnum_text[] = { 
    {{ST_LWORD}, YES, NULL_INIT_TDEF},    /* error number */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_errnum_text[] = {F_ERRNUM_TEXT, ST_LWORD};


PRIVATE PARM p_report_fault_text[] = { 
      NULL_INIT_PARM, 
      }; 

PRIVATE FNUM n_report_fault_text[] = {F_REPORT_FAULT_TEXT};

/*-p-   Internal String built-ins 
 */

EXPORT PARM p_str_index[] = { 
    {{ST_STRING},  NO},    /* string */ 
    {{ST_INTEGER}, YES, NULL_INIT_TDEF},    /* index */
    NULL_INIT_PARM, 
    };
EXPORT FNUM n_str_index[] = {F_STR_INDEX, ST_STRING};
                 
EXPORT PARM p_substring[] = {
    {{ST_STRING}, NO},      /* String */
    {{ST_INTEGER},FT_EXPR, NULL_INIT_TDEF}, /* Start index */
    {{ST_INTEGER},FT_EXPR, NULL_INIT_TDEF}, /* End index */
    NULL_INIT_PARM,
    };
EXPORT FNUM n_substring[] = {F_SUBSTRING, ST_STRING};

EXPORT PARM p_insert_string[] = {
    {{ST_STRING}, NO},      /* String */
    {{ST_INTEGER},FT_EXPR, NULL_INIT_TDEF}, /* Index */
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF}, /* string to insert */
    NULL_INIT_PARM,
    };
EXPORT FNUM n_insert_string[] = {F_INSERT_STRING,0};

EXPORT PARM p_len_string[] = {
    {{ST_STRING},NO},       /* String */
    NULL_INIT_PARM,
    };
EXPORT FNUM n_len_string[] = {F_LEN_STRING,0};

/*-p-   Internal List Built-ins 
 */

EXPORT PARM p_list_index[] = { 
    {{ST_LIST_TYPE},  NO},  /* list */ 
    {{ST_INTEGER}, YES, NULL_INIT_TDEF},    /* index */
    NULL_INIT_PARM, 
    };
EXPORT FNUM n_list_index[] = {F_LIST_INDEX, ST_LIST};

EXPORT PARM p_sublist[] = {
    {{ST_LIST_TYPE},     NO},   /* List */
    {{ST_INTEGER},  FT_EXPR, NULL_INIT_TDEF},   /* start index */
    {{ST_INTEGER},  FT_EXPR, NULL_INIT_TDEF},   /* end index */
    NULL_INIT_PARM,
    };
EXPORT FNUM n_sublist[] = {F_SUBLIST, ST_LIST};

EXPORT PARM p_insert_list[] = {
    {{ST_LIST_TYPE},     NO},   /* List */
    {{ST_INTEGER},  FT_EXPR, NULL_INIT_TDEF},   /* index expression */
    {{ST_WORD | ST_PIN}, FT_EXPR, NULL_INIT_TDEF},   /* value to insert */
    NULL_INIT_PARM,
    };

EXPORT FNUM n_insert_list[] = {
    {F_INSERT_LIST, ST_LIST},
    {F_INSERT_LIST, ST_PIN_LIST},
    NULL_INIT_FNUM,
    }; 
                           
EXPORT PARM p_len_list[] = {
    {{ST_LIST_TYPE}, FT_EXPR, NULL_INIT_TDEF},  /* List */
    NULL_INIT_PARM,
    };
EXPORT FNUM n_len_list[] = {F_LEN_LIST, 0 };


EXPORT PARM p_open_c_library[]={
  {{ST_STRING},FT_EXPR, NULL_INIT_TDEF}, /* library name */
    NULL_INIT_PARM,
    };
EXPORT FNUM n_open_c_library[]={F_OPEN_C_LIBRARY,0};

EXPORT PARM p_close_c_library[]={
  {{ST_INTEGER},FT_EXPR, NULL_INIT_TDEF}, /* library name */
    NULL_INIT_PARM,
    };
EXPORT FNUM n_close_c_library[]={F_CLOSE_C_LIBRARY,0};
 
EXPORT PARM p_get_c_library_function[]={
  {{ST_STRING},FT_EXPR, NULL_INIT_TDEF}, /* library name */
    NULL_INIT_PARM,
    };
EXPORT FNUM n_get_c_library_function[]={F_GET_C_LIBRARY_FUNCTION,0};
 
/*-p-   Internal conformant array and slice built-ins
 */ 
 
 
EXPORT PARM p_conf_offset[] = { 
    {{ST_ALL, &dimx_anysize, NULL},   NO},        /* array lval */ 
    {{ST_INTEGER},              FT_EXPR, NULL_INIT_TDEF},   /* first index */
    {{ST_INTEGER},              FT_EXPR, NULL_INIT_TDEF},   /* second index */
    {{ST_INTEGER},              FT_EXPR, NULL_INIT_TDEF},   /* third index */
    /*    :                        :               :    */ 
    NULL_INIT_PARM, 
    };
EXPORT FNUM n_conf_offset[] = {F_CONF_OFFSET, 0}; 
 
EXPORT PARM p_n_elem[] = { 
    {{ST_ALL, &dimx_anysize, NULL},   NO},        /* array lval */ 
    {{ST_INTEGER},              FT_EXPR, NULL_INIT_TDEF},   /* dimension number */ 
    {{ST_INTEGER},              FT_EXPR, NULL_INIT_TDEF},   /* lower index */ 
    {{ST_INTEGER},              FT_EXPR, NULL_INIT_TDEF},   /* upper index */
    NULL_INIT_PARM, 
    }; 
EXPORT FNUM n_n_elem[] = {F_N_ELEM, 0}; 
 
EXPORT PARM p_conf_size[] = { 
    {{ST_ALL, &dimx_anysize, NULL},   NO},        /* array lval */ 
    {{ST_INTEGER},              FT_EXPR, NULL_INIT_TDEF},   /* dimension number */ 
    NULL_INIT_PARM, 
    }; 
EXPORT FNUM n_conf_size[] = {F_CONF_SIZE, 0}; 
 
EXPORT PARM p_get_dim_size[] = { 
    {{ST_ALL, &dimx_anysize, NULL},   NO},        /* array lval */ 
    {{ST_INTEGER},              FT_EXPR, NULL_INIT_TDEF},   /* dimension number */ 
    NULL_INIT_PARM, 
    };
EXPORT FNUM n_get_dim_size[] = {F_GET_DIM_SIZE, 0};


/* Concurrent Test Phase BIF */
PRIVATE PARM p_get_cct_phase[] = { 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_get_cct_phase[] = {F_GET_CCT_PHASE, 0};



extern "C"
{


/*-h-   VOID asc_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      Asc_reduce reduces a convert to ascii built-in call. 
 */

PRIVATE VOID asc_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 

    expr = arg->arg.xpr;
    reduce_int_term (term, L_ICON, *(expr->value.vals.str.sptr));
 
}

PRIVATE PARM p_asc[] = { 
    {{ST_STRING}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_asc[] = { 
    {F_ASC, ST_STRING}, 
    NULL_INIT_FNUM,
    }; 
 
/*-h-   VOID chr_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      Chr_reduce reduces an ascii integer to str built-in call. 
 */

PRIVATE VOID chr_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 
    LSTR    lstr;

    memset(&lstr, 0, sizeof(LSTR));
    expr = arg->arg.xpr;
    if ((expr->value.vals.val > 255) || (expr->value.vals.val < 0))
        p_error_pos (BAD_BIF_VAL, expr->ch_pos, "chr");

    lstr.slen = 1; 
    lstr.sptr = (TEXT *) calloc(1, 2);
    *(lstr.sptr) = (TEXT) expr->value.vals.val;
    reduce_str_term (term, L_SCON, &lstr);
 
}

PRIVATE PARM p_chr[] = { 
    {{ST_INT}, YES, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_chr[] = { 
    {F_CHR_SHORT,    ST_SHORT}, 
    {F_CHR_UNSIGNED, ST_UNSIGNED}, 
    {F_CHR_WORD,     ST_WORD}, 
    {F_CHR_INTEGER,  ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 
 
/*-h-   VOID len_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      len_reduce reduces a length of string or list built-in call. 
 */

PRIVATE VOID len_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 

    expr = arg->arg.xpr;
    if (expr->typ.base_typ == ST_SET)
        reduce_int_term (term, L_ICON, expr->value.vals.str.slen);
    else /* must be list constant */ 
        reduce_int_term (term, L_ICON, expr->value.vals.list.list_len);
 
}

PRIVATE PARM p_len[] = { 
    {{ST_STRING + ST_LIST_TYPE}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_len[] = { 
    {F_LEN_STRING, ST_STRING}, 
    {F_LEN_LIST, ST_LIST},
    {F_LEN_LIST, ST_PIN_LIST},
    NULL_INIT_FNUM,
    }; 
 
/*-h-   VOID pos_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      pos_reduce reduces a pos of string in string built-in call. 
 */

PRIVATE VOID pos_reduce (E_TERM *term, ARG_LIST *args)
{ 

    LSTR    *str1; 
    LSTR    *str2;
    COUNT   pos;

    str1 = &(args->arg.xpr->value.vals.str); 
    str2 = &(args->next->arg.xpr->value.vals.str); 
 
    if      (str2->slen == 0) pos = 0;
    else if (str1->slen == 0) pos = 1;
    else
        {
        pos = strpos (str2->sptr, str1->sptr) + 1; 
        if (pos > str2->slen) 
            pos = 0;
        }
    reduce_int_term (term, L_ICON, pos);
}

PRIVATE PARM p_pos[] = { 
    {{ST_STRING}, YES, NULL_INIT_TDEF}, 
    {{ST_STRING}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_pos[] = { 
    {F_POS_STRING, ST_STRING}, 
    NULL_INIT_FNUM,
    }; 
 
/*-p-   maxlen returns the declared maximum length of a parameter 
 *      passed by reference 
 */

PRIVATE PARM p_maxlen[] = { 
    {{ST_STRING + ST_LIST_TYPE + ST_SET}, NO}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_maxlen[] = { 
    {F_MAXLEN_STRING,   ST_STRING}, 
    {F_MAXLEN_LIST,     ST_LIST}, 
    {F_MAXLEN_LIST,     ST_PIN_LIST}, 
    {F_MAXLEN_SET,      ST_SET},
    NULL_INIT_FNUM,
    };
 
/*-p- array functions -- None of the array functions can be reduced 
 *                       since we don't have any constant arrays (yet)
 */ 
 
PRIVATE PARM p_avg[] = { 
    {{ST_NUMERIC, &dimx_anysize, NULL}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_avg[] = { 
    {F_AVG_UNSIGNED, ST_UNSIGNED}, 
    {F_AVG_WORD,     ST_WORD}, 
    {F_AVG_INTEGER,  ST_INTEGER}, 
    {F_AVG_FLOAT,    ST_FLOAT}, 
    {F_AVG_DOUBLE,   ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_rms[] = { 
    {{ST_NUMERIC, &dimx_anysize, NULL}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_rms[] = { 
    {F_RMS_UNSIGNED, ST_UNSIGNED}, 
    {F_RMS_WORD,     ST_WORD}, 
    {F_RMS_INTEGER,  ST_INTEGER}, 
    {F_RMS_FLOAT,    ST_FLOAT}, 
    {F_RMS_DOUBLE,   ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };
 
PRIVATE PARM p_sum[] = { 
    {{ST_NUMERIC, &dimx_anysize, NULL}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_sum[] = { 
    {F_SUM_UNSIGNED, ST_UNSIGNED}, 
    {F_SUM_WORD,     ST_WORD}, 
    {F_SUM_INTEGER,  ST_INTEGER}, 
    {F_SUM_FLOAT,    ST_FLOAT}, 
    {F_SUM_DOUBLE,   ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_sumsq[] = { 
    {{ST_REAL + ST_LONG, &dimx_anysize, NULL}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_sumsq[] = { 
    {F_SUMSQ_LWORD,    ST_LWORD}, 
    {F_SUMSQ_INTEGER,  ST_INTEGER}, 
    {F_SUMSQ_FLOAT,    ST_FLOAT}, 
    {F_SUMSQ_DOUBLE,   ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };
    
PRIVATE PARM p_sigma[] = { 
    {{ST_REAL + ST_LONG, &dimx_anysize, NULL}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_sigma[] = {  
    {F_SIGMA_INTEGER,  ST_INTEGER}, 
    {F_SIGMA_FLOAT,    ST_FLOAT}, 
    {F_SIGMA_DOUBLE,   ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };
    
PRIVATE PARM p_xtrm[] = { 
    {{ST_NUMERIC, &dimx_anysize, NULL}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_xtrm[] = { 
    {F_XTRM_SHORT,  ST_SHORT}, 
    {F_XTRM_UNSIGNED, ST_UNSIGNED}, 
    {F_XTRM_WORD,     ST_WORD}, 
    {F_XTRM_INTEGER,  ST_INTEGER}, 
    {F_XTRM_FLOAT,    ST_FLOAT}, 
    {F_XTRM_DOUBLE,   ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_gather_1d[] = { 
    {{ST_ALL, &dim2_anysize, NULL}, YES, NULL_INIT_TDEF},         /* array to gather from */
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},      /* index to gather */
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_gather_1d[] = {F_GATHER_1D, 0}; 

PRIVATE PARM p_scatter_1d[] = { 
    {{ST_ALL, &dim1_anysize, NULL}, FT_EXPR, NULL_INIT_TDEF},         /* source array */
    {{ST_ALL, &dim2_anysize, NULL}, FT_XFER_SCLR},    /* destination array */
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},          /* index into destination array */
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_scatter_1d[] = {F_SCATTER_1D, 0}; 
 
PRIVATE PARM p_dsp_ramp[] = {
    {{ ST_INT,   NULL, NULL }, YES, {ST_LWORD, NULL, NULL} }, 	/* total number of samples */
    {{ ST_FLOAT, NULL, NULL }, YES, {ST_FLOAT, NULL, NULL} }, 	/* starting value of ramp */
    {{ ST_FLOAT, NULL, NULL }, YES, {ST_FLOAT, NULL, NULL} }, 	/* ending value of ramp */
    NULL_INIT_PARM
    }; 
PRIVATE FNUM n_dsp_ramp[] = {
    {F_DSP_RAMP,  ST_LWORD}, 
    {F_DSP_RAMP,  ST_INTEGER}, 
    {F_DSP_RAMP,  ST_SHORT}, 
    {F_DSP_RAMP,  ST_WORD}, 
    NULL_INIT_FNUM
    };

PRIVATE PARM p_dsp_triangle[] = {
    {{ ST_INT,   NULL, NULL }, YES, {ST_LWORD, NULL, NULL} }, 	/* total number of samples */
    {{ ST_FLOAT, NULL, NULL }, YES, NULL_INIT_TDEF}, 	/* starting value of triangle */
    {{ ST_FLOAT, NULL, NULL }, YES, NULL_INIT_TDEF}, 	/* peak value of triangle */
    {{ ST_INT,   NULL, NULL }, YES, {ST_LWORD, NULL, NULL} }, 	/* sample number of peak value for triangle */
    NULL_INIT_PARM
    }; 
PRIVATE FNUM n_dsp_triangle[] = {
    {F_DSP_TRIANGLE,  ST_LWORD}, 
    {F_DSP_TRIANGLE,  ST_INTEGER}, 
    {F_DSP_TRIANGLE,  ST_SHORT}, 
    {F_DSP_TRIANGLE,  ST_WORD}, 
    NULL_INIT_FNUM
    };

PRIVATE FNUM n_complex_to_real[] = {
  {F_COMPLEX_TO_REAL_F,  ST_FLOAT},
  {F_COMPLEX_TO_REAL_D, ST_DOUBLE},
  NULL_INIT_FNUM,
  };

PRIVATE PARM p_complex_real_xform[] = {
  {{ST_REAL, &dim1_anysize, NULL}, 0, NULL_INIT_TDEF},				//	in complex
  {{ST_REAL, &dim1_anysize, NULL}, FT_XFER_SCLR, NULL_INIT_TDEF},	//	out real
  {{ST_REAL, &dim1_anysize, NULL}, FT_XFER_SCLR, NULL_INIT_TDEF},	//	out imaginary
  NULL_INIT_PARM,
  };

PRIVATE FNUM n_real_to_complex[] = {
  {F_REAL_TO_COMPLEX_F,  ST_FLOAT},
  {F_REAL_TO_COMPLEX_D, ST_DOUBLE},
  NULL_INIT_FNUM,
  };

PRIVATE PARM p_real_complex_xform[] = {
  {{ST_REAL, &dim1_anysize, NULL}, 0, NULL_INIT_TDEF},				//	in real
  {{ST_REAL, &dim1_anysize, NULL}, FT_XFER_SCLR, NULL_INIT_TDEF},	//	in imaginary
  {{ST_REAL, &dim1_anysize, NULL}, FT_XFER_SCLR, NULL_INIT_TDEF},	//	out complex
  NULL_INIT_PARM,
  };


/*-p-   CODEC Functions 
 * 
 *      No reduce because no constant arrays 
 */ 
 
PRIVATE PARM p_mudec[] = { 
    {{(ST_WORD + ST_LWORD), &dim1_anysize, NULL}, YES, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_mudec[] = { 
    {F_MUDEC_WORD,  ST_WORD}, 
    {F_MUDEC_LWORD, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_adec[] = { 
    {{(ST_WORD + ST_LWORD), &dim1_anysize, NULL}, YES, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_adec[] = { 
    {F_ADEC_WORD,  ST_WORD}, 
    {F_ADEC_LWORD, ST_LWORD}, 
    NULL_INIT_FNUM,
    };
 
PRIVATE PARM p_mucode[] = { 
    {{ST_REAL, &dim1_anysize, NULL}, YES, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_mucode[] = { 
    {F_MUCODE_FLOAT,    ST_FLOAT}, 
    {F_MUCODE_DOUBLE,   ST_DOUBLE},
    NULL_INIT_FNUM,
    };
 
PRIVATE PARM p_acode[] = { 
    {{ST_REAL, &dim1_anysize, NULL}, YES, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_acode[] = { 
    {F_ACODE_FLOAT,    ST_FLOAT}, 
    {F_ACODE_DOUBLE,   ST_DOUBLE},
    NULL_INIT_FNUM,
    };

/*-p-   Digital Filtering Functions 
 * 
 *      No reduce because no constant arrays 
 */ 
 
PRIVATE PARM p_cpcm[] = { 
    {{ST_REAL, &dim1_anysize, NULL}, YES, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_cpcm[] = { 
    {F_CPCM_FLOAT,    ST_FLOAT}, 
    {F_CPCM_DOUBLE,   ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_ppcm[] = { 
    {{ST_REAL, &dim1_anysize, NULL}, YES, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_ppcm[] = { 
    {F_PPCM_FLOAT,    ST_FLOAT}, 
    {F_PPCM_DOUBLE,   ST_DOUBLE},
    NULL_INIT_FNUM,
    };

/*-h-   VOID word_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      Word_reduce reduces a typecast to word built-in call. 
 *      Since word constants are always compatible with integers 
 *      we really change these to ICONs
 */          

/*
                
PRIVATE VOID word_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 
    DOUBLE  dn;
    TEXT    *str;
    SET     *set;

    expr = arg->arg.xpr;
    if (expr->e_type == L_SCON) 
        { 
        str = expr->value.vals.str.sptr;
        if (!str || !*str || !sscanf (str, "%le", &dn))
            p_error_pos (BAD_BIF_VAL, expr->ch_pos, "word");
        }
    else if (expr->e_type == K_VP_ACC)
        {
        reduce_vp_acc_term (term, word_typ);
        return; 
        }
    else if (expr->e_type == X_SETCON) 
        {
        set = &(expr->value.vals.set);
        dn = set->setptr[((set->setlen + 15) / 16) - 1];
        }
    else 
        dn = dbl (expr);

    reduce_int_term (term, L_ICON, (LWORD) dn);
 
}
*/
/*
PRIVATE PARM p_word[] = { 
    {{ST_NUMERIC - ST_WORD + ST_STRING + ST_SET + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_word[] = { 
    {F_SHTOW, ST_SHORT}, 
    {F_ITOW, ST_INTEGER}, 
    {F_UTOW, ST_UNSIGNED}, 
    {F_FTOW, ST_FLOAT}, 
    {F_DTOW, ST_DOUBLE}, 
    {F_STOW, ST_STRING},
    {F_SET_TO_WORD, ST_SET},
    NULL_INIT_FNUM,
    };
  */                

PRIVATE PARM p_word[] = { 
    {{ ST_STRING + ST_SET + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_word[] = { 
    {F_STOW, ST_STRING},
    {F_SET_TO_WORD, ST_SET},
    NULL_INIT_FNUM,
    };



/*-h-   VOID integer_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      Integer_reduce reduces a typecast to integer built-in call. 
 */
      
             
/*
PRIVATE VOID integer_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 
    LCOUNT  val;
    TEXT    *str;
    WORD    index;
    SET     *set;

    expr = arg->arg.xpr;
    if (expr->e_type == L_SCON) 
        { 
        str = expr->value.vals.str.sptr;
        if (!str || !*str || !sscanf (str, "%ld", &val))
            p_error_pos (BAD_BIF_VAL, expr->ch_pos, "integer");
        reduce_int_term (term, L_ICON, val);
        }
    else if (expr->e_type == K_VP_ACC) 
        reduce_vp_acc_term (term, integer_typ);
    else if (expr->e_type == X_SETCON) 
        {
        set = &(expr->value.vals.set);
        index = ((set->setlen + 15) / 16) - 1;
        val = set->setptr[index];
        if (index) 
            val |= set->setptr[index-1] << 16;
        reduce_int_term (term, L_ICON, val);
        }
    else 
        reduce_int_term (term, L_ICON, (LWORD) (dbl (expr)));

 
} 
*/      
/*
PRIVATE PARM p_integer[] = { 
    {{ST_NUMERIC - ST_INTEGER + ST_STRING + ST_SET + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_integer[] = { 
    {F_SHTOI, ST_SHORT}, 
    {F_WTOI, ST_WORD}, 
    {F_UTOI, ST_UNSIGNED}, 
    {F_FTOI, ST_FLOAT}, 
    {F_DTOI, ST_DOUBLE}, 
    {F_STOI, ST_STRING},
    {F_SET_TO_INTEGER, ST_SET},
    NULL_INIT_FNUM,
    };
    
 */

PRIVATE PARM p_integer[] = { 
    {{ ST_STRING + ST_SET + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_integer[] = { 
    {F_STOI, ST_STRING},
    {F_SET_TO_INTEGER, ST_SET},
    NULL_INIT_FNUM,
    };


/*-h-   VOID short_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      short_reduce reduces a typecast to short built-in call. 
 */
             
/*
PRIVATE VOID short_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 
    LCOUNT  val;
    TEXT    *str;
    WORD    index;
    SET     *set;

    expr = arg->arg.xpr;
    if (expr->e_type == L_SCON) 
        { 
        str = expr->value.vals.str.sptr;
        if (!str || !*str || !sscanf (str, "%ld", &val))
            p_error_pos (BAD_BIF_VAL, expr->ch_pos, "short");
        reduce_int_term (term, L_ICON, val);
        }
    else if (expr->e_type == K_VP_ACC) 
        reduce_vp_acc_term (term, integer_typ);
    else if (expr->e_type == X_SETCON) 
        {
        set = &(expr->value.vals.set);
        index = ((set->setlen + 15) / 16) - 1;
        val = set->setptr[index];
        if (index) 
            val |= set->setptr[index-1] << 16;
        reduce_int_term (term, L_ICON, val);
        }
    else 
        reduce_int_term (term, L_ICON, (LWORD) (dbl (expr)));

 
}        
*/
/*
PRIVATE PARM p_short[] = { 
    {{ST_NUMERIC - ST_SHORT + ST_STRING + ST_SET + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_short[] = { 
    {F_ITOSH, ST_INTEGER},
    {F_WTOSH, ST_WORD}, 
    {F_UTOSH, ST_UNSIGNED}, 
    {F_FTOSH, ST_FLOAT}, 
    {F_DTOSH, ST_DOUBLE}, 
    {F_STOSH, ST_STRING},
    {F_SET_TO_SHORT, ST_SET},
    NULL_INIT_FNUM,
    };
 */  

PRIVATE PARM p_short[] = { 
    {{ ST_STRING + ST_SET + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_short[] = { 
    {F_STOSH, ST_STRING},
    {F_SET_TO_SHORT, ST_SET},
    NULL_INIT_FNUM,
    };
 




/*-h-   VOID unsigned_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      Unsigned_reduce reduces a typecast to unsigned built-in call. 
 *      Since unsigned constants are always compatible with integers 
 *      we really change these to ICONs
 *      
 *  revision
 *         06-apr-88    NDG The range of lword values should be
 *                          0 .. MAX_LWORD in function unsigned_reduce
 */
             
/*
PRIVATE VOID unsigned_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 
    DOUBLE  dn;
    LWORD   val;
    TEXT    *str;
    SET     *set; 
    WORD    index;

    expr = arg->arg.xpr;
    if (expr->e_type == L_SCON) 
        { 
        str = expr->value.vals.str.sptr;
        if (!str || !*str || !sscanf (str, "%le", &dn))
            p_error_pos (BAD_BIF_VAL, expr->ch_pos, "lword");
        }
    else if (expr->e_type == K_VP_ACC)
        {
        reduce_vp_acc_term (term, unsigned_typ); 
        return;
        }
    else if (expr->e_type == X_SETCON) 
        {
        set = &(expr->value.vals.set);
        index = ((set->setlen + 15) / 16) - 1;
        val = set->setptr[index];
        if (index) 
            val |= set->setptr[index-1] << 16;
        reduce_int_term (term, L_ICON, val); 
        return;
        }
    else
        dn = dbl (expr);
 
    reduce_int_term (term, L_ICON, (LWORD) dn);
 
}       
*/

                            
/*
PRIVATE PARM p_unsigned[] = { 
    {{ST_NUMERIC - ST_UNSIGNED + ST_STRING + ST_SET + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_unsigned[] = { 
    {F_SHTOU, ST_SHORT}, 
    {F_ITOU, ST_INTEGER}, 
    {F_WTOU, ST_WORD}, 
    {F_FTOU, ST_FLOAT}, 
    {F_DTOU, ST_DOUBLE}, 
    {F_STOU, ST_STRING},
    {F_SET_TO_LWORD, ST_SET},
    NULL_INIT_FNUM,
    };      
 */           


PRIVATE PARM p_unsigned[] = { 
    {{ ST_STRING + ST_SET + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_unsigned[] = { 
    {F_STOU, ST_STRING},
    {F_SET_TO_LWORD, ST_SET},
    NULL_INIT_FNUM,
    };      



/*-h-   VOID float_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      float_reduce reduces a typecast to float built-in call. 
 */
             
/*
PRIVATE VOID float_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 
    DOUBLE  val;
    TEXT    *str;

    expr = arg->arg.xpr;
    if (expr->e_type == L_SCON) 
        {
        str = expr->value.vals.str.sptr;
        if (!str || !*str || !sscanf (str, "%le", &val)) 
            p_error_pos (BAD_BIF_VAL, expr->ch_pos, "float");
        reduce_real_term (term, L_FCON, val);
        }
    else if (expr->e_type == K_VP_ACC) 
        reduce_vp_acc_term (term, float_typ);
    else 
        reduce_real_term (term, L_FCON, dbl(expr));
 
}        
*/
/*
PRIVATE PARM p_float[] = { 
    {{ST_NUMERIC - ST_FLOAT + ST_STRING + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_float[] = { 
    {F_SHTOF, ST_SHORT}, 
    {F_ITOF, ST_INTEGER}, 
    {F_UTOF, ST_UNSIGNED}, 
    {F_WTOF, ST_WORD}, 
    {F_DTOF, ST_DOUBLE}, 
    {F_STOF, ST_STRING},
    NULL_INIT_FNUM,
    };
 */

PRIVATE PARM p_float[] = { 
    {{ ST_STRING + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_float[] = { 
    {F_STOF, ST_STRING},
    NULL_INIT_FNUM,
    };


/*-h-   VOID double_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      double_reduce reduces a typecast to double built-in call. 
 */
             
/*
PRIVATE VOID double_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 
    DOUBLE  val;
    TEXT    *str;

    expr = arg->arg.xpr;
    if (expr->e_type == L_SCON) 
        {
        str = expr->value.vals.str.sptr;
        if (!str || !*str || !sscanf (str, "%le", &val)) 
            p_error_pos (BAD_BIF_VAL, expr->ch_pos, "double");
        reduce_real_term (term, L_FCON, val);
        }
    else if (expr->e_type == K_VP_ACC) 
        reduce_vp_acc_term (term, double_typ);
    else  
        reduce_real_term (term, L_FCON, dbl(expr));

} 
*/       

/*
PRIVATE PARM p_double[] = { 
    {{ST_NUMERIC - ST_DOUBLE + ST_STRING + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_double[] = { 
    {F_SHTOD, ST_SHORT}, 
    {F_ITOD, ST_INTEGER}, 
    {F_UTOD, ST_UNSIGNED}, 
    {F_FTOD, ST_FLOAT}, 
    {F_WTOD, ST_WORD}, 
    {F_STOD, ST_STRING},
    NULL_INIT_FNUM,
    };
 */

PRIVATE PARM p_double[] = { 
    {{ ST_STRING + ST_VP_ACC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_double[] = { 
    {F_STOD, ST_STRING},
    NULL_INIT_FNUM,
    };




/*-h-   VOID string_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      string_reduce reduces a typecast to string built-in call. 
 */

PRIVATE VOID string_reduce (E_TERM *term, ARG_LIST *arg)
{ 

    E_TERM  *expr; 
    LSTR    str; 
    TEXT    buffer[255];    

    expr = arg->arg.xpr;
    switch (expr->e_type) 
        { 
        case L_ICON: 
        case L_WCON: 
        case L_UCON: 
            sprintf (buffer, "%d", (int)expr->value.vals.val); 
            str.slen = strlen (buffer); 
            str.sptr = strmake (buffer);
            reduce_str_term (term, L_SCON, &str);
            break; 
 
        case L_FCON: 
        case L_DCON: 
            sprintf (buffer, "%6.5g", expr->value.vals.dn);
            str.slen = strlen (buffer); 
            str.sptr = strmake (buffer);
            reduce_str_term (term, L_SCON, &str);
            break; 

        default: 
            panic ("unexpected constant (%d) in string_reduce", expr->e_type);
            break;
        } 

}

PRIVATE PARM p_string[] = { 
    {{ST_NUMERIC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_string[] = { 
    {F_SHTOS, ST_SHORT}, 
    {F_ITOS, ST_INTEGER}, 
    {F_UTOS, ST_UNSIGNED}, 
    {F_FTOS, ST_FLOAT}, 
    {F_WTOS, ST_WORD}, 
    {F_DTOS, ST_DOUBLE},
    NULL_INIT_FNUM,
    };
     

/*-h-   VOID round_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      Round_reduces a typecast to round built-in call. 
 */

/*JIM
PRIVATE VOID round_reduce (term, arg)
 
E_TERM *term; 
ARG_LIST *arg; 
{ 

    E_TERM  *expr; 
    DOUBLE  dn;
    TEXT    *str;

    expr = arg->arg.xpr;
    if (expr->e_type == L_SCON) 
        { 
        str = expr->value.vals.str.sptr;
        if (!str || !*str || !sscanf (str, "%le", &dn))
            p_error_pos (BAD_BIF_VAL, expr->ch_pos, "round");
        }
    else
        dn = dbl (expr);

    reduce_int_term (term, L_ICON, (LWORD) (dn + 0.5));
 
}       
 */

/*
PRIVATE PARM p_round[] = { 
    {{ST_REAL + ST_STRING}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_round[] = { 
    {F_FTORI, ST_FLOAT}, 
    {F_DTORI, ST_DOUBLE}, 
    {F_STORI, ST_STRING},
    NULL_INIT_FNUM,
    };
*/

/*-h-   VOID set_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      Set_reduce reduces a typecast to set built-in call. 
 */

/*PRIVATE VOID set_reduce (E_TERM * term, ARG_LIST *arg)
 *{ 
 *
 *    E_TERM  *expr; 
 *    SET     set;
 *
 *    expr = arg->arg.xpr;
 *    if (expr->e_type == X_LISTCON) 
 *        reduce_set_term (expr, X_SETCON, &expr->value.vals.set); 
 *    else
 *        { 
 *        set.extend = NO; 
 *        set.setlen = 32; 
 *        set.setptr = (WORD *) calloc (1, 4); 
 *        * ((LWORD *) set.setptr) = expr->value.vals.val; 
 *        reduce_set_term (expr, X_SETCON, &expr->value.vals.set); 
 *        }
 * 
 *}
 */

PRIVATE PARM p_set[] = { 
    {{ST_INT + ST_LIST}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_set[] = { 
    {F_LIST_TO_SET, ST_LIST}, 
    {F_SHORT_TO_SET,  ST_SHORT}, 
    {F_NUM_TO_SET,  ST_INTEGER}, 
    {F_NUM_TO_SET,  ST_UNSIGNED},
    {F_WORD_TO_SET, ST_WORD},
    NULL_INIT_FNUM,
    };

/*-h-   VOID list_reduce (term, arg) 
 * 
 *      E_TERM      *term       - expression term to reduce into 
 *      ARG_LIST    *arg        - argument list to function
 * 
 *      list_reduce reduces a typecast to list built-in call. 
 */

PRIVATE VOID list_reduce (E_TERM *term, ARG_LIST *arg)
{ 
    E_TERM  *expr; 

    expr = arg->arg.xpr;
    reduce_list_term (term, X_LISTCON, list_set (&expr->value.vals.set));
 
}

PRIVATE PARM p_list[] = { 
    {{ST_SET}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_list[] = { 
    {F_SET_TO_LIST, ST_SET},
    NULL_INIT_FNUM,
    };

} /* end extern "C" */
/*-p-   General Purpose Functions 
 * 
 */ 
 
PRIVATE PARM p_set_virtual_inventory[] = { 
    {{ST_BOOLEAN}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_set_virtual_inventory[] = {F_SET_VIRTUAL_INVENTORY, ST_BOOLEAN}; 

PRIVATE PARM p_inq_virtual_inventory[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_inq_virtual_inventory[] = {
    {F_INQ_VIRTUAL_INVENTORY, 0},
    NULL_INIT_FNUM,
    };         
 
PRIVATE PARM p_rnd[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_rnd[] = {
    {F_RND, 0}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_randomize[] = { 
    {{ST_INTEGER}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_randomize[] = { 
    {F_RANDOMIZE, ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 
 

PRIVATE PARM p_wait[] = { 
    {{ST_NUMERIC}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_wait[] = { 
    {F_SHORT_WAIT,      ST_SHORT}, 
    {F_INTEGER_WAIT,    ST_INTEGER}, 
    {F_WORD_WAIT,       ST_WORD}, 
    {F_LWORD_WAIT,      ST_UNSIGNED}, 
    {F_FLOAT_WAIT,      ST_FLOAT}, 
    {F_DOUBLE_WAIT,     ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_time[] = { 
    {{ST_INTEGER}, NO}, 
    {{ST_INTEGER}, NO},
    {{ST_INTEGER}, NO},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_time[] = { 
    {F_TIME, ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_date[] = { 
    {{ST_INTEGER}, NO}, 
    {{ST_INTEGER}, NO},
    {{ST_INTEGER}, NO},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_date[] = { 
    {F_DATE, ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 
             
PRIVATE PARM p_copy_data[] = { 
    {{ST_ALL}, NO}, 
    {{ST_ALL}, NO}, 
    {{ST_INTEGER}, YES, NULL_INIT_TDEF}, 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_copy_data[] = { 
    {F_COPY_DATA, 0}, 
    NULL_INIT_FNUM,
    };
PRIVATE PARM p_dlog_text[] = {
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_dlog_text[] = {
    {F_DLOG_TEXT, 0},
    NULL_INIT_FNUM,
    };
PRIVATE PARM p_debug_text[] = { 
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_debug_text[] = { 
    {F_DEBUG_TEXT, 0}, 
    NULL_INIT_FNUM,
    };

/*-p-   Generic Action Packet Functions 
 */ 
 
PRIVATE PARM p_send_ap[] = { 
    {{ST_WORD, &dim1_anysize, NULL}, FT_EXPR, NULL_INIT_TDEF}, 
    {{ST_TMID}, FT_EXPR, NULL_INIT_TDEF},        
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_send_ap[] = { 
    {F_SEND_AP, ST_WORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_rcv_data[] = { 
    {{ST_WORD, &dim1_anysize, NULL}, FT_EXPR, NULL_INIT_TDEF}, 
    {{ST_TMID}, FT_EXPR, NULL_INIT_TDEF},         
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_rcv_data[] = { 
    {F_RCV_DATA, ST_WORD}, 
    NULL_INIT_FNUM,
    };

/*-p-   Timer functions 
 */ 
 
PRIVATE PARM p_start_timer[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_start_timer[] = { 
    {F_START_TIMER, ST_ALL}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_stop_timer[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_stop_timer[] = { 
    {F_STOP_TIMER, ST_ALL}, 
    NULL_INIT_FNUM,
    };
PRIVATE PARM p_snap_timer[] = {
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_snap_timer[] = {
    {F_SNAP_TIMER, ST_ALL},
    NULL_INIT_FNUM,
    };


/*-p-   Pacemaker related functions 
 */ 
 
PRIVATE PARM p_clear_timeline[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    NULL_INIT_PARM,
    }; 
PRIVATE FNUM n_clear_timeline[] = { 
    {F_PM_CLR_TIMELINE, ST_LWORD}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_add_event[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    {{ST_INT}, YES, {ST_LWORD}}, 
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_add_event[] = { 
    {F_PM_ADD_EVENT, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_add_wait[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    {{ST_NUMERIC}, YES, {ST_DOUBLE}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_add_wait[] = { 
    {F_PM_ADD_D_TIME, ST_LWORD},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_add_clock_wait[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    {{ST_INT}, YES, {ST_LWORD}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_add_clock_wait[] = { 
    {F_PM_ADD_CLK, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_format_event[] = { 
    {{ST_INT}, YES, {ST_LWORD}}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_format_event[] = { 
    {F_PM_FMT_EVENT, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_format_wait[] = { 
    {{ST_NUMERIC}, YES, {ST_DOUBLE}}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_format_wait[] = { 
    {F_PM_FMT_D_TIME, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_format_clock_wait[] = { 
    {{ST_INT}, YES, {ST_LWORD}}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_format_clock_wait[] = { 
    {F_PM_FMT_CLK, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_add_loop[] = {
    {{ST_LWORD, &dim1_anysize, NULL}, NO},
    {{ST_NUMERIC}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_add_loop[] = {
    {F_PM_ADD_LOOP, ST_LWORD},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_add_end_loop[] = {
    {{ST_LWORD, &dim1_anysize, NULL}, NO},
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_add_end_loop[] = {
    {F_PM_ADD_LOOP_END, ST_LWORD},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_format_loop[] = {
    {{ST_NUMERIC}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_format_loop[] = {
    {F_PM_FMT_LOOP, ST_INTEGER},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_format_end_loop[] = {
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_format_end_loop[] = {
    {F_PM_FMT_LOOP_END, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_add_clock_loop[] = {
    {{ST_LWORD, &dim1_anysize, NULL}, NO},
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_add_clock_loop[] = {
    {F_PM_ADD_COND_LOOP, ST_LWORD},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_add_end_clock_loop_hi[] = {
    {{ST_LWORD, &dim1_anysize, NULL}, NO},
    {{ST_NUMERIC}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_add_end_clock_loop_hi[] = {
    {F_PM_ADD_COND_LOOP_END_HI, ST_LWORD},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_add_end_clock_loop_lo[] = {
    {{ST_LWORD, &dim1_anysize, NULL}, NO},
    {{ST_NUMERIC}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_add_end_clock_loop_lo[] = {
    {F_PM_ADD_COND_LOOP_END_LO, ST_LWORD},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_format_clock_loop[] = {
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_format_clock_loop[] = {
    {F_PM_FMT_COND_LOOP, ST_INTEGER},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_format_end_clock_loop[] = {
    {{ST_NUMERIC}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_format_end_clock_loop[] = {
    {F_PM_FMT_COND_LOOP_END, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_pm_add_label[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    {{ST_INT, NULL}, FT_EXPR, {ST_LWORD, NULL}},  /* LWORD expression autocast */
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_pm_add_label[] = { 
    {F_PM_ADD_LABEL, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_pm_add_jump_label_hi[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    {{ST_INT, NULL}, FT_EXPR, {ST_LWORD, NULL}}, /* LWORD expression autocast */
    {{ST_NUMERIC, NULL}, FT_EXPR, {ST_INTEGER, NULL}},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_pm_add_jump_label_hi[] = { 
    {F_PM_ADD_JUMP_LABEL_HI, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_pm_add_jump_label_lo[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    {{ST_INT, NULL}, FT_EXPR, {ST_LWORD, NULL}},
    {{ST_NUMERIC, NULL}, FT_EXPR, {ST_INTEGER, NULL}},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_pm_add_jump_label_lo[] = { 
    {F_PM_ADD_JUMP_LABEL_LO, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_pm_add_jump_id_hi[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    {{ST_INT, NULL}, FT_EXPR, {ST_LWORD, NULL}}, /* LWORD expression autocast */
    {{ST_NUMERIC, NULL}, FT_EXPR, {ST_INTEGER, NULL}},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_pm_add_jump_id_hi[] = { 
    {F_PM_ADD_JUMP_ID_HI, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_pm_add_jump_id_lo[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    {{ST_INT, NULL}, FT_EXPR, {ST_LWORD, NULL}},
    {{ST_NUMERIC, NULL}, FT_EXPR, {ST_INTEGER, NULL}},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_pm_add_jump_id_lo[] = { 
    {F_PM_ADD_JUMP_ID_LO, ST_LWORD}, 
    NULL_INIT_FNUM,
    };


/*-p-   Test block related built-ins 
 */ 
 
PRIVATE PARM p_test_set_name[] = { 
    {{ST_STRING}, NO}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_test_set_name[] = { 
    {F_TEST_SET_NAME, ST_STRING}, 
    NULL_INIT_FNUM,
    };

/*-p-   Vector Processor Built-ins 
 */ 
 
PRIVATE PARM p_vp_abs[] = { 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_abs[] = { 
    {F_V_I_ABS, ST_INTEGER}, 
    {F_V_F_ABS, ST_FLOAT}, 
    {F_V_D_ABS, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_add[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_add[] = { 
    {F_V_I_ADD, ST_INTEGER}, 
    {F_V_L_ADD, ST_LWORD}, 
    {F_V_F_ADD, ST_FLOAT}, 
    {F_V_D_ADD, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_tblk[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_tblk[] = { 
    {F_V_I_TBLK, ST_INTEGER}, 
    {F_V_L_TBLK, ST_LWORD}, 
    {F_V_F_TBLK, ST_FLOAT}, 
    {F_V_D_TBLK, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_hist[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_hist[] = { 
    {F_V_I_HIST, ST_INTEGER}, 
    {F_V_L_HIST, ST_LWORD}, 
    {F_V_F_HIST, ST_FLOAT}, 
    {F_V_D_HIST, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_rl4v[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE PARM p_vp_ri4v[] = { 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE PARM p_vp_r4v[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE PARM p_vp_f4v[] = { 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_merge[] = {
    {F_V_I_MERG, ST_INTEGER},
    {F_V_F_MERG, ST_FLOAT}, 
    {F_V_D_MERG, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_rl3v[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE PARM p_vp_r3v[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE PARM p_vp_f3v[] = { 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_atn2[] = { 
    {F_V_F_ATN2, ST_FLOAT}, 
    {F_V_D_ATN2, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };
PRIVATE FNUM n_vp_cdiv[] = { 
    {F_V_F_CDIV, ST_FLOAT}, 
    {F_V_D_CDIV, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_cmul[] = { 
    {F_V_F_CMUL, ST_FLOAT}, 
    {F_V_D_CMUL, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_compress[] = {
    {F_V_I_COMP, ST_INTEGER},
    {F_V_L_COMP, ST_LWORD},
    {F_V_F_COMP, ST_FLOAT},
    {F_V_D_COMP, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_compare_eq[] = {
    {F_V_I_CMPEQ, ST_INTEGER},
    {F_V_L_CMPEQ, ST_LWORD},
    {F_V_F_CMPEQ, ST_FLOAT}, 
    {F_V_D_CMPEQ, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_compare_ge[] = {
    {F_V_I_CMPGE, ST_INTEGER},
    {F_V_L_CMPGE, ST_LWORD},
    {F_V_F_CMPGE, ST_FLOAT}, 
    {F_V_D_CMPGE, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_compare_gt[] = {
    {F_V_I_CMPGT, ST_INTEGER},
    {F_V_L_CMPGT, ST_LWORD},
    {F_V_F_CMPGT, ST_FLOAT}, 
    {F_V_D_CMPGT, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_rl2v[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE PARM p_vp_r2v[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE PARM p_vp_f2v[] = { 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };


PRIVATE FNUM n_vp_arcsin[] = {
    {F_V_F_ASIN, ST_FLOAT}, 
    {F_V_D_ASIN, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_envelope[] = {
    {F_V_F_ENVE,ST_FLOAT},
    NULL_INIT_FNUM,
    }; 
    
PRIVATE FNUM n_vp_reciprocal[] = {
    {F_V_I_RECP, ST_INTEGER}, 
    {F_V_L_RECP, ST_LWORD}, 
    {F_V_F_RECP, ST_FLOAT}, 
    {F_V_D_RECP, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_rectangular[] = {
    {F_V_F_RECT, ST_FLOAT}, 
    {F_V_D_RECT, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_acc_pick[] = { 
    {{ST_LONG + ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_LONG + ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_acc_pick[] = {
    {F_V_F_APICK,ST_FLOAT},
    {F_V_F_APICK,ST_INTEGER},
    {F_V_F_APICK,ST_LWORD},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_gather[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_gather[] = {
    {F_V_I_GATH, ST_INTEGER}, 
    {F_V_L_GATH, ST_LWORD}, 
    {F_V_F_GATH, ST_FLOAT}, 
    {F_V_D_GATH, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_index[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_FLOAT  + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_index[] = {
    {F_V_D_INDX, ST_DOUBLE}, 
    {F_V_F_INDX, ST_FLOAT}, 
    {F_V_I_INDX, ST_INTEGER}, 
    {F_V_L_INDX, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_scatter[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_scattered_add[] = {
    {F_V_I_SCADD, ST_INTEGER}, 
    {F_V_L_SCADD, ST_LWORD}, 
    {F_V_F_SCADD, ST_FLOAT}, 
    {F_V_D_SCADD, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_scatter[] = {
    {F_V_I_SCATT, ST_INTEGER}, 
    {F_V_L_SCATT, ST_LWORD}, 
    {F_V_F_SCATT, ST_FLOAT}, 
    {F_V_D_SCATT, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_mxml[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_mxml[] = { 
    {F_V_F_MXML, ST_FLOAT}, 
    {F_V_D_MXML, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_i3v[] = { 
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_and[] = { 
    {F_V_L_AND, ST_INTEGER}, 
    {F_V_L_AND, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_iadd[] = { 
    {F_V_I_ADD, ST_INTEGER}, 
    {F_V_I_ADD, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_imul[] = { 
    {F_V_I_MUL, ST_INTEGER}, 
    {F_V_I_MUL, ST_LWORD}, 
    NULL_INIT_FNUM,
    };
PRIVATE FNUM n_vp_isub[] = { 
    {F_V_I_SUB, ST_INTEGER}, 
    {F_V_I_SUB, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_xor[] = { 
    {F_V_L_XOR, ST_INTEGER}, 
    {F_V_L_XOR, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_or[] = { 
    {F_V_L_OR, ST_INTEGER}, 
    {F_V_L_OR, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_i2v[] = { 
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_ineg[] = { 
    {F_V_INEG, ST_INTEGER}, 
    {F_V_INEG, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_2v_s_i[] = { 
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_LONG}, NO}, 
    NULL_INIT_PARM, 
    }; 

PRIVATE PARM p_vp_i_s_2v[] = { 
    {{ST_LONG}, NO}, 
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_left_shift[] = { 
    {F_V_I_LSHIFT, ST_INTEGER}, 
    {F_V_I_LSHIFT, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_rshift[] = { 
    {F_V_I_NRSHIFT, ST_INTEGER}, 
    {F_V_L_NRSHIFT, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_right_shift[] = { 
    {F_V_I_RSHIFT, ST_INTEGER}, 
    {F_V_I_RSHIFT, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_right_shift_ar[] = { 
    {F_V_I_RSHIFTA, ST_INTEGER}, 
    {F_V_I_RSHIFTA, ST_LWORD}, 
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_rl_2s_1v[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG}, FT_XFER_SCLR}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE PARM p_vp_r_2s_1v[] = { 
    {{ST_REAL}, NO}, 
    {{ST_REAL}, NO}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE PARM p_vp_f_2s_1v[] = { 
    {{ST_FLOAT}, NO}, 
    {{ST_FLOAT}, NO}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_line[] = { 
    {F_V_I_LINE, ST_INTEGER}, 
    {F_V_L_LINE, ST_LWORD}, 
    {F_V_F_LINE, ST_FLOAT}, 
    {F_V_D_LINE, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_ramp[] = {             
    {F_V_I_RAMP, ST_INTEGER},
    {F_V_L_RAMP, ST_LWORD},
    {F_V_F_RAMP, ST_FLOAT},
    {F_V_D_RAMP, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_cosine_gen[] = { 
    {F_V_F_COSGEN, ST_FLOAT}, 
    {F_V_D_COSGEN, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };         


PRIVATE PARM p_vp_rl_s_2v[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE PARM p_vp_r_s_2v[] = { 
    {{ST_REAL}, NO}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE PARM p_vp_f_s_2v[] = { 
    {{ST_FLOAT}, NO}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_sdiv[] = { 
    {F_V_I_SDIV, ST_INTEGER}, 
    {F_V_L_SDIV, ST_LWORD}, 
    {F_V_F_SDIV, ST_FLOAT}, 
    {F_V_D_SDIV, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };         

PRIVATE FNUM n_vp_simpsons[] = {
    {F_V_F_SIMPS,ST_FLOAT},
    {F_V_D_SIMPS,ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_vp_trapezoidal[] = { 
    {F_V_F_TRAP, ST_FLOAT}, 
    {F_V_D_TRAP, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };         

PRIVATE FNUM n_vp_phase_unwrap[] = { 
    {F_V_F_PUWRAP, ST_FLOAT}, 
    {F_V_D_PUWRAP, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };         

PRIVATE FNUM n_vp_phase_unwrap_rad[] = { 
    {F_V_F_PUWRAPRAD, ST_FLOAT}, 
    {F_V_D_PUWRAPRAD, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };         



PRIVATE PARM p_vp_r_s_1v[] = { 
    {{ST_REAL}, NO}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE PARM p_vp_f_s_1v[] = { 
    {{ST_FLOAT}, NO}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_random[] = { 
    {F_V_F_RAND, ST_FLOAT}, 
    {F_V_D_RAND, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };         

PRIVATE PARM p_vp_atn[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_atn[] = { 
    {F_V_F_ATAN, ST_FLOAT}, 
    {F_V_D_ATAN, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_bnd[] = { 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM
    };    

PRIVATE FNUM n_vp_bnd[] = { 
    {F_V_I_BND, ST_INTEGER}, 
    {F_V_F_BND, ST_FLOAT}, 
    {F_V_D_BND, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_clip[] = { 
    {{ST_REAL + ST_INTEGER}, NO}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_clip[] = { 
    {F_V_I_CLIP, ST_INTEGER}, 
    {F_V_F_CLIP, ST_FLOAT}, 
    {F_V_D_CLIP, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 


PRIVATE PARM p_vp_conv[] = {
/*  {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, jhp 12/14/93 -- not supported for doubles */
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},  /* no doubles */
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},  /* no doubles */
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_vp_conv[] = {
    {F_V_F_CONV, ST_FLOAT},
    {F_V_D_CONV, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_corr[] = {
/*  {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, jhp 12/14/93 -- doubles no work */
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, /* doubles no work */
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, /* doubles no work */
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_vp_corr[] = {
    {F_V_F_CORR, ST_FLOAT},
    {F_V_D_CORR, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_cos[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_cos[] = { 
    {F_V_F_COS, ST_FLOAT}, 
    {F_V_D_COS, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_div[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM
    };    
PRIVATE FNUM n_vp_div[] = { 
    {F_V_I_DIV, ST_INTEGER}, 
    {F_V_L_DIV, ST_LWORD}, 
    {F_V_F_DIV, ST_FLOAT}, 
    {F_V_D_DIV, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_dot[] = {
    {{ST_REAL + ST_LONG}, NO },
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_dot[] = {
    {F_V_I_DOT, ST_INTEGER},
    {F_V_L_DOT, ST_LWORD},
    {F_V_F_DOT, ST_FLOAT},
    {F_V_D_DOT, ST_DOUBLE},
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_expe[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_expe[] = { 
    {F_V_F_EXPE, ST_FLOAT}, 
    {F_V_D_EXPE, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };
                              
PRIVATE PARM p_vp_fr_f[] = {
    {{ST_WORD  + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM,
    };         
PRIVATE FNUM n_vp_fr_f[] = {
    {F_V_S_SFR2SP, ST_WORD},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_f_fr[] = {
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_WORD  + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM,
    };         
PRIVATE FNUM n_vp_f_fr[] = {
    {F_V_F_SP2SFR, ST_FLOAT},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_ibnd[] = { 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM
    };    
PRIVATE FNUM n_vp_ibnd[] = { 
    {F_V_I_IBND, ST_INTEGER}, 
    {F_V_F_IBND, ST_FLOAT}, 
    {F_V_D_IBND, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 


PRIVATE PARM p_vp_integer_to_float[] = {
    {{ST_INTEGER + ST_LWORD + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    

PRIVATE FNUM n_vp_integer_to_float[] = { 
    {F_V_I_I2SP, ST_INTEGER}, 
    {F_V_I_I2SP, ST_LWORD}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_round[] = {
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    

PRIVATE FNUM n_vp_round[] = { 
    {F_V_F_ROUND, ST_FLOAT}, 
    {F_V_D_ROUND, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_double_to_float[] = {
    {{ST_DOUBLE + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    
PRIVATE FNUM n_vp_double_to_float[] = { 
    {F_V_D_DPSP, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_fraction_to_float[] = {
    {{ST_WORD + ST_SHORT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    
PRIVATE FNUM n_vp_fraction_to_float[] = { 
    {F_V_S_SFR2SP, ST_WORD},
    {F_V_S_SFR2SP, ST_SHORT},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_short_to_float[] = {
    {{ST_SHORT + ST_WORD + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    
PRIVATE FNUM n_vp_short_to_float[] = { 
    {F_V_S_I2SP, ST_SHORT},
    {F_V_S_I2SP, ST_WORD},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_float_to_integer[] = {
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INTEGER + ST_LWORD + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    
PRIVATE FNUM n_vp_float_to_integer[] = { 
    {F_V_F_SP2I, ST_FLOAT},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_float_to_fraction[] = {
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_WORD + ST_SHORT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    
PRIVATE FNUM n_vp_float_to_fraction[] = { 
    {F_V_F_SP2SFR, ST_FLOAT},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_float_to_short[] = {
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_SHORT + ST_WORD + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    
PRIVATE FNUM n_vp_float_to_short[] = { 
    {F_V_F_SP2S, ST_FLOAT},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_trunc[] = {
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    
PRIVATE FNUM n_vp_trunc[] = { 
    {F_V_F_TRUNC, ST_FLOAT},
    {F_V_D_TRUNC, ST_DOUBLE},
    NULL_INIT_FNUM,
    };
 
PRIVATE PARM p_vp_float_to_double[] = {
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_DOUBLE + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };    
PRIVATE FNUM n_vp_float_to_double[] = { 
    {F_V_F_SPDP, ST_FLOAT},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_i2sp[] = {
    {{ST_WORD + ST_SHORT + ST_LWORD + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_vp_i2sp[] = {
    {F_V_S_I2SP, ST_WORD},
    {F_V_S_I2SP, ST_SHORT},
    {F_V_I_I2SP, ST_LWORD},
    {F_V_I_I2SP, ST_INTEGER},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_logd[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_logd[] = { 
    {F_V_F_LOGD, ST_FLOAT}, 
    {F_V_D_LOGD, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_loge[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_loge[] = { 
    {F_V_F_LOGE, ST_FLOAT}, 
    {F_V_D_LOGE, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_max[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM
    };    
PRIVATE FNUM n_vp_max[] = { 
    {F_V_I_MAX, ST_INTEGER}, 
    {F_V_L_MAX, ST_LWORD}, 
    {F_V_F_MAX, ST_FLOAT}, 
    {F_V_D_MAX, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_nmaxi[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INTEGER}, NO}, 
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_nmaxi[] = { 
    {F_V_I_NMAXI, ST_INTEGER}, 
    {F_V_L_NMAXI, ST_LWORD}, 
    {F_V_F_NMAXI, ST_FLOAT}, 
    {F_V_D_NMAXI, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_maxi[] = { 
    {{ST_INTEGER}, NO}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_maxi[] = { 
    {F_V_F_MAXI, ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 


PRIVATE PARM p_vp_maxv[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_maxv[] = { 
    {F_V_I_MAXV, ST_INTEGER}, 
    {F_V_L_MAXV, ST_LWORD}, 
    {F_V_F_MAXV, ST_FLOAT}, 
    {F_V_D_MAXV, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_min[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM
    };    

PRIVATE FNUM n_vp_min[] = { 
    {F_V_I_MIN, ST_INTEGER}, 
    {F_V_L_MIN, ST_LWORD}, 
    {F_V_F_MIN, ST_FLOAT}, 
    {F_V_D_MIN, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_nmini[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INTEGER}, NO}, 
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_nmini[] = { 
    {F_V_I_NMINI, ST_INTEGER}, 
    {F_V_L_NMINI, ST_LWORD}, 
    {F_V_F_NMINI, ST_FLOAT}, 
    {F_V_D_NMINI, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_mini[] = { 
    {{ST_INTEGER}, NO}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_mini[] = { 
    {F_V_F_MINI, ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 


PRIVATE PARM p_vp_minv[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_minv[] = { 
    {F_V_I_MINV, ST_INTEGER}, 
    {F_V_L_MINV, ST_LWORD}, 
    {F_V_F_MINV, ST_FLOAT}, 
    {F_V_D_MINV, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_mgsq[] = {
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_vp_mgsq[] = {
    {F_V_F_MGSQ, ST_FLOAT},
    {F_V_D_MGSQ, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_mov[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    };               
PRIVATE FNUM n_vp_mov[] = { 
    {F_V_I_MOV, ST_INTEGER},
    {F_V_L_MOV, ST_LWORD}, 
    {F_V_F_MOV, ST_FLOAT}, 
    {F_V_D_MOV, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_nmnmi[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INTEGER}, NO}, 
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_nmnmi[] = { 
    {F_V_I_NMNMI, ST_INTEGER}, 
    {F_V_L_NMNMI, ST_LWORD}, 
    {F_V_F_NMNMI, ST_FLOAT}, 
    {F_V_D_NMNMI, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_mnmi[] = { 
    {{ST_INTEGER}, NO}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_mnmi[] = { 
    {F_V_F_MNMI, ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_mnmv[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_mnmv[] = { 
    {F_V_I_MNMV, ST_INTEGER}, 
    {F_V_L_MNMV, ST_LWORD}, 
    {F_V_F_MNMV, ST_FLOAT}, 
    {F_V_D_MNMV, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_mul[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_mul[] = { 
    {F_V_I_MUL, ST_INTEGER}, 
    {F_V_L_MUL, ST_LWORD}, 
    {F_V_F_MUL, ST_FLOAT}, 
    {F_V_D_MUL, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_nmxmi[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INTEGER}, NO}, 
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_nmxmi[] = { 
    {F_V_I_NMXMI, ST_INTEGER}, 
    {F_V_L_NMXMI, ST_LWORD}, 
    {F_V_F_NMXMI, ST_FLOAT}, 
    {F_V_D_NMXMI, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_mxmi[] = { 
    {{ST_INTEGER}, NO}, 
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_mxmi[] = { 
    {F_V_F_MXMI, ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_mxmv[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_mxmv[] = { 
    {F_V_I_MXMV, ST_INTEGER}, 
    {F_V_L_MXMV, ST_LWORD}, 
    {F_V_F_MXMV, ST_FLOAT}, 
    {F_V_D_MXMV, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_neg[] = { 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_INTEGER + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_neg[] = { 
    {F_V_I_NEG, ST_INTEGER}, 
    {F_V_F_NEG, ST_FLOAT}, 
    {F_V_D_NEG, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_nop[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_nop[] = { 
    {F_VP_NOP, 0},
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_vp_pick[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    };               
PRIVATE FNUM n_vp_pick[] = { 
    {F_V_I_PICK, ST_INTEGER},
    {F_V_L_PICK, ST_LWORD},
    {F_V_F_PICK, ST_FLOAT}, 
    {F_V_D_PICK, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_npoly[] = {
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER} },
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER} },
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER} },
    {{ST_INT}, FT_EXPR, {ST_INTEGER} },
    {{ST_LONG}, NO },                 /* order */
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_npoly[] = {
    {F_V_F_NPOLY, ST_FLOAT},
    {F_V_D_NPOLY, ST_DOUBLE},
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_poly[] = {
    {{ST_LONG}, NO },                 /* order */
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER} },
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER} },
    {{ST_FLOAT + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER} },
    {{ST_INT}, FT_EXPR, {ST_INTEGER} },
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_poly[] = {
    {F_V_F_POLY, 0},
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_reverse[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_reverse[] = {             
    {F_V_L_REVR, ST_LWORD   },
    {F_V_I_REVR, ST_INTEGER },
    {F_V_F_REVR, ST_FLOAT   },
    {F_V_D_REVR, ST_DOUBLE  },
    NULL_INIT_FNUM,
    };
                             

/**************************************************
 */

PRIVATE PARM p_vp_sadd[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_sadd[] = { 
    {F_V_I_SADD, ST_INTEGER},
    {F_V_L_SADD, ST_LWORD},
    {F_V_F_SADD, ST_FLOAT}, 
    {F_V_D_SADD, ST_DOUBLE},
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_set[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_set[] = { 
    {F_V_I_SET, ST_INTEGER},
    {F_V_L_SET, ST_LWORD},
    {F_V_F_SET, ST_FLOAT}, 
    {F_V_D_SET, ST_DOUBLE},
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_vp_sift[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_sift[] = { 
    {F_V_F_SIFT, ST_FLOAT}, 
    {F_V_D_SIFT, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_sin[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_sin[] = { 
    {F_V_F_SIN, ST_FLOAT}, 
    {F_V_D_SIN, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_sfft[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_vp_sfft[] = { 
    {F_V_F_SFFT, ST_FLOAT}, 
    {F_V_D_SFFT, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_smax[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_smax[] = { 
    {F_V_I_SMAX, ST_INTEGER},
    {F_V_L_SMAX, ST_LWORD},
    {F_V_F_SMAX, ST_FLOAT}, 
    {F_V_D_SMAX, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_smin[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_smin[] = { 
    {F_V_I_SMIN, ST_INTEGER},
    {F_V_L_SMIN, ST_LWORD},
    {F_V_F_SMIN, ST_FLOAT}, 
    {F_V_D_SMIN, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_smul[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_vp_smul[] = { 
    {F_V_I_SMUL, ST_INTEGER},
    {F_V_L_SMUL, ST_LWORD},
    {F_V_F_SMUL, ST_FLOAT}, 
    {F_V_D_SMUL, ST_DOUBLE},
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_vp_sqr[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_sqr[] = { 
    {F_V_F_SQR, ST_FLOAT}, 
    {F_V_D_SQR, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_sqrt[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_sqrt[] = { 
    {F_V_F_SQRT, ST_FLOAT}, 
    {F_V_D_SQRT, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_sub[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_sub[] = { 
    {F_V_I_SUB, ST_INTEGER}, 
    {F_V_L_SUB, ST_LWORD}, 
    {F_V_F_SUB, ST_FLOAT}, 
    {F_V_D_SUB, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_sum[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_sum[] = { 
    {F_V_I_SUM, ST_INTEGER},
    {F_V_L_SUM, ST_LWORD},
    {F_V_F_SUM, ST_FLOAT}, 
    {F_V_D_SUM, ST_DOUBLE},
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_vp_sumsq[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_sumsq[] = { 
    {F_V_I_SUMSQ, ST_INTEGER},
    {F_V_L_SUMSQ, ST_LWORD},
    {F_V_F_SUMSQ, ST_FLOAT}, 
    {F_V_D_SUMSQ, ST_DOUBLE},
    NULL_INIT_FNUM,
    }; 
    
PRIVATE PARM p_vp_sigma[] = { 
    {{ST_REAL + ST_LONG}, NO}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_sigma[] = { 
    {F_V_I_SIGMA, ST_INTEGER},
    {F_V_F_SIGMA, ST_FLOAT}, 
    {F_V_D_SIGMA, ST_DOUBLE},
    NULL_INIT_FNUM,
    }; 
     
PRIVATE PARM p_vp_swap[] = { 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_LONG + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_swap[] = { 
    {F_V_L_SWAP, ST_LWORD}, 
    {F_V_I_SWAP, ST_INTEGER}, 
    {F_V_F_SWAP, ST_FLOAT}, 
    {F_V_D_SWAP, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_tan[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL},  FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_tan[] = { 
    {F_V_F_TAN, ST_FLOAT}, 
    {F_V_D_TAN, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_xpwy[] = { 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_REAL + ST_VP_ACC, &dimx_anysize, NULL}, FT_XFER_SCLR + FT_VP_ACC}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    {{ST_INT}, FT_EXPR, {ST_INTEGER}}, 
    NULL_INIT_PARM,
    };    
PRIVATE FNUM n_vp_xpwy[] = { 
    {F_V_F_XPWY, ST_FLOAT}, 
    {F_V_D_XPWY, ST_DOUBLE}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_vp_wait[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_vp_wait[] = { 
    {F_VP_WAIT, 0}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_use_vp[] = {
    {{ST_BOOLEAN}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_PARM
    };

PRIVATE FNUM n_use_vp[] = {
    {F_USE_VP, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_present[] = {
    NULL_INIT_PARM
    };

PRIVATE FNUM n_vp_present[] = {
    {F_VP_PRESENT, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_set_acc_size[] = {
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM
    };

PRIVATE FNUM n_vp_set_acc_size[] = {
    {F_VP_SET_ACC, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_read_acc_size[] = {
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM
    };

PRIVATE FNUM n_vp_read_acc_size[] = {
    {F_VP_READ_ACC, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_fvm[] = {
    {{ST_REAL, &dimx_anysize}},
    {{ST_NUMERIC}, FT_EXPR, {ST_INTEGER}},
    {{ST_NUMERIC}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM ,
    };

PRIVATE FNUM n_fvm[] = {
    {F_FVM_FLOAT, ST_FLOAT},
    {F_FVM_DOUBLE, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_vp_type[] = { 
    {{ST_INTEGER}, NO}, 
    {{ST_INTEGER}, NO}, 
    {{ST_INTEGER}, NO}, 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_vp_type[] = { 
    {F_VP_TYPE, ST_INTEGER}, 
    NULL_INIT_FNUM,
    };



/*-p-   Alarm built-ins 
 */ 
 
PRIVATE PARM p_read_alarm_stats[] = { 
    {{ST_LWORD, &dim1_anysize, NULL}, NO}, 
    {{ST_INTEGER}, NO}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_read_alarm_stats[] = { 
    {F_RD_ALARMS_ARRAY, ST_LWORD}, 
    NULL_INIT_FNUM,
    };
 
PRIVATE PARM p_read_alarms[] = { 
    {{ST_BOOLEAN}, NO}, 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_read_alarms[] = { 
    {F_RD_ALARMS_BOOL, ST_BOOLEAN}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_alarms_on[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_alarms_on[] = { 
    {F_RD_ALARMS_BFUNC, 0}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_enable_alarms[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_enable_alarms[] = { 
    {F_ENABLE_ALARMS, 0}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_disable_alarms[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_disable_alarms[] = { 
    {F_DISABLE_ALARMS, 0}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_clear_alarms[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_clear_alarms[] = { 
    {F_CLEAR_ALARMS, 0}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_open_alarm_window[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_open_alarm_window[] = { 
    {F_OPEN_ALARM_WINDOW, 0}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_close_alarm_window[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_close_alarm_window[] = { 
    {F_CLOSE_ALARM_WINDOW, 0}, 
    NULL_INIT_FNUM,
    }; 
 


/* Tester Archive bifs */
PRIVATE PARM p_archive_dlog_file[] = { 
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_BOOLEAN}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_archive_dlog_file[] = { 
    {F_ARCHIVE_DLOG_FILE, ST_STRING}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_archive_enabled[] = {
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_archive_enabled[] = {
    {F_ARCHIVE_ENABLED, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_archive_log_event[] = { 
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_archive_log_event[] = { 
    {F_ARCHIVE_LOG_EVENT, 0}, 
    NULL_INIT_FNUM,
    };

/*  Environment built-ins  */

PRIVATE PARM p_apollo_cmd[] = {
    {{ST_STRING}, FT_EXPR, NULL_INIT_FNUM},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_apollo_cmd[] = {
    {F_APOLLO_CMD, ST_STRING},
    NULL_INIT_FNUM,
    };

//########################################
// AWT Bifs
//########################################
 
PRIVATE PARM p_awt_pathname[] = {
    {{ST_STRING}, FT_EXPR, NULL_INIT_FNUM},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_awt_pathname[] = {
    {F_AWT_PATHNAME, ST_STRING},
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_nic_shell_command[] = {
    {{ST_STRING}, FT_EXPR, NULL_INIT_FNUM},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_nic_shell_command[] = {
    {F_NIC_SHELL_COMMAND, ST_STRING},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_wait_for_nic_shell_command[] = {
    {{ST_STRING}, FT_EXPR, NULL_INIT_FNUM},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_wait_for_nic_shell_command[] = {
    {F_WAIT_FOR_NIC_SHELL_COMMAND, ST_STRING},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_tester_os[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_tester_os[] = {
    {F_TESTER_OS, 0},
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_tester_name[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_tester_name[] = {
    {F_TESTER_NAME, 0},
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_tester_type[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_tester_type[] = {
    {F_TESTER_TYPE, 0},
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_program_name[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_program_name[] = {
    {F_PROGRAM_NAME, 0},
    NULL_INIT_FNUM,
    };
               
PRIVATE PARM p_tester_simulated[] = {
    NULL_INIT_PARM,
    }; 

PRIVATE FNUM n_tester_simulated[] = { 
    {F_SIM_QUERY, 0}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_tc_type[] = {
    NULL_INIT_PARM,
    }; 

PRIVATE FNUM n_tc_type[] = { 
    {F_TC_TYPE, 0}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_testhead_type[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_testhead_type[] = {
    {F_TESTHEAD_TYPE, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_digital_use_model[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_digital_use_model[] = {
    {F_DIGITAL_USE_MODEL, 0},
    NULL_INIT_FNUM,
    };


PRIVATE PARM p_ltx_dmpstk[] = {
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_ltx_dmpstk[] = { 
    {F_LTX_DMPSTK, 0}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_ltx_setdbg[] = {
    {{ST_SHORT}, FT_EXPR, NULL_INIT_TDEF}, 
    {{ST_WORD}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_PARM, 
    };

PRIVATE FNUM n_ltx_setdbg[] = { 
    {F_LTX_SETDBG, 0}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_program_load_path[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_program_load_path[] = {
    {F_PROGRAM_LOAD_PATH, 0},
    NULL_INIT_FNUM,
    };

/*  JFS ocs_menu (title, str_a[], choices, init_choice)
 */


PRIVATE PARM p_program_time[] = { 
    {{ST_INTEGER}, NO}, 
    {{ST_INTEGER}, NO},
    {{ST_INTEGER}, NO},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_program_time[] = { 
    {F_PROGRAM_TIME, ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 
 
PRIVATE PARM p_program_date[] = { 
    {{ST_INTEGER}, NO}, 
    {{ST_INTEGER}, NO},
    {{ST_INTEGER}, NO},
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_program_date[] = { 
    {F_PROGRAM_DATE, ST_INTEGER}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_head_number[] = {
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_head_number[] = {
    {F_HEAD_NUMBER, 0},
    NULL_INIT_FNUM,
    };

/*  EEPROM read functions  */

PRIVATE PARM p_crate_list[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_crate_list[] = {
    {F_CRATES_PRESENT, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_module_list[] = {
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_module_list[] = {
    {F_BOARDS_PRESENT, 0},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_read_eeprom[] = {
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_read_eeprom[] = {
    {F_READ_EEPROM, ST_INTEGER}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_dut_eeprom_read[] = {
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_dut_eeprom_read[] = {
    {F_DUT_EEPROM_READ, ST_INTEGER}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_dut_eeprom_write[] = {
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_WORD, &dim1_anysize, NULL}, 0, NULL_INIT_TDEF},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_dut_eeprom_write[] = {
    {F_DUT_EEPROM_WRITE, 0}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_dut_eeprom_write_header[] = {
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_dut_eeprom_write_header[] = {
    {F_DUT_EEPROM_WRITE_HEADER, 0}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_read_ee_addr[] = { 
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM, 
    }; 
 
PRIVATE FNUM n_read_ee_addr[] = { 
    {F_READ_EE_ADDR, 0}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_set_ee_addr[] = { 
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM, 
    }; 
 
PRIVATE FNUM n_set_ee_addr[] = { 
    {F_SET_EE_ADDR, 0}, 
    NULL_INIT_FNUM,
    };


/*  Prober/Handler Interface functions
 */         
   

/**************** INVENTORY ******************/

PRIVATE PARM p_all_chans[] = {
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_all_chans[] = {
    {F_ALL_CHANS, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_select_boards[] = {
    {{ST_LIST}, FT_EXPR, NULL_INIT_TDEF}, 
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_select_boards[] = {
    {F_RESTRICTED_SELECT_BOARDS, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_base_addr[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_base_addr[] = {
    {F_RESTRICTED_BOARD_BASE_ADDR, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_name[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_name[] = {
    {F_RESTRICTED_BOARD_NAME, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_filter[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_filter[] = {
    {F_RESTRICTED_BOARD_FILTER, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_crate[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_crate[] = {
    {F_RESTRICTED_BOARD_CRATE, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_slot[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_slot[] = {
    {F_RESTRICTED_BOARD_SLOT, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_part[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_part[] = {
    {F_RESTRICTED_BOARD_PART, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_rev[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_rev[] = {
    {F_RESTRICTED_BOARD_REV, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_serial[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_serial[] = {
    {F_RESTRICTED_BOARD_SERIAL, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_var[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_var[] = {
    {F_RESTRICTED_BOARD_VAR, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_mfg[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_mfg[] = {
    {F_RESTRICTED_BOARD_MFG, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_restricted_board_eeprom[] = {
    {{ST_INT}, FT_EXPR, {ST_WORD}},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_restricted_board_eeprom[] = {
    {F_RESTRICTED_BOARD_EEPROM, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_check_socket_adapter_pwr[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_check_socket_adapter_pwr[] = {
    {F_CHECK_SOCKET_ADAPTER_PWR, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_check_testhead_pwr[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_check_testhead_pwr[] = {
    {F_CHECK_TESTHEAD_PWR, 0},
    NULL_INIT_FNUM,    
    };



/**************** END INVENTORY **************/

/**************** BEGIN TM BASELINES ***********/
PRIVATE PARM p_get_tm_baseline[] = {
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},          /* TM name */
    {{ST_INT}, FT_EXPR, {ST_WORD}},  /* bank    */
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},          /* IU name */
    {{ST_INT}, FT_EXPR, {ST_WORD}},  /* IU chan */
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_get_tm_baseline[] = {
    {F_GET_TM_BASELINE, 0},
    NULL_INIT_FNUM,    
    };


PRIVATE PARM p_disable_tm_baseline[] = {
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},          /* TM name */
    {{ST_INT}, FT_EXPR, {ST_WORD}},  /* bank    */
    {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF},          /* IU name */
    {{ST_INT}, FT_EXPR, {ST_WORD}},  /* IU chan */
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_disable_tm_baseline[] = {
    {F_DISABLE_TM_BASELINE, 0},
    NULL_INIT_FNUM,    
    };
/**************** END   TM BASELINES ***********/



PRIVATE PARM p_halt_on_math_error[] = {
    {{ST_BOOLEAN}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_FNUM
    }; 

PRIVATE FNUM n_halt_on_math_error[] = {
    {F_HALT_ON_MATH_ERROR,  0},
    NULL_INIT_FNUM
    };

PRIVATE PARM p_math_error_occurred[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_math_error_occurred[] = {
    {F_MATH_ERROR_OCCURRED,  0},
    NULL_INIT_FNUM,
    };                                                                

/* Dig RF Bifs  */

PRIVATE PARM p_generate_digrf_header_word[] = {
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_BOOLEAN}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_generate_digrf_header_word[] = {
    {F_DIGRF_GEN_HDR_WORD, 0},
    NULL_INIT_FNUM,    
    };

/* Removed laser_function because Bob Kathman no longer needs it. 

PRIVATE PARM p_laser_function[] = {
    {{ST_WORD}, FT_EXPR, NULL_INIT_TDEF},
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_laser_function[] = {
    {F_LASER_FUNCTION, 0 },
    NULL_INIT_FNUM,
    };
*/
     

/*-p-   RRT Built-ins
 */ 
 
PRIVATE PARM p_crate_num[] = { 
    {{ST_STRING, NULL},  FT_EXPR, {NO, NULL}},    /* string expression, no auto cast */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_crate_num[] = { 
    {F_CRATE_NUM, ST_STRING}, 
    NULL_INIT_FNUM,
    };
 
PRIVATE PARM p_slot_num[] = { 
    {{ST_STRING, NULL},  FT_EXPR, {NO, NULL}},    /* string expression, no auto cast */ 
    {{ST_STRING, NULL},  FT_EXPR, {NO, NULL}},    /* string expression, no auto cast */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_slot_num[] = { 
    {F_SLOT_NUM, ST_STRING}, 
    NULL_INIT_FNUM,
    };
 
PRIVATE PARM p_card_base_addr[] = { 
    {{ST_INT, NULL},  FT_EXPR, {ST_SHORT, NULL}},    /* short expression, auto cast */ 
    {{ST_INT, NULL},  FT_EXPR, {ST_SHORT, NULL}},    /* short expression, auto cast */ 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_card_base_addr[] = { 
    {F_CARD_BASE_ADDR, ST_SHORT}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_all_tm_list[] = {
    NULL_INIT_PARM,
    };

PRIVATE FNUM n_all_tm_list[] = {
    {F_ALL_TM_LIST, 0},
    NULL_INIT_FNUM,
    };
/******************************************************/
/*************   Some EnVision++ simple BIFs **********/
/******************************************************/
PRIVATE PARM p_evx_bkpt[] = { 
    NULL_INIT_PARM, 
    }; 
PRIVATE FNUM n_evx_bkpt[] = {
    {F_EVX_BREAKPOINT, 0}, 
    NULL_INIT_FNUM,
    }; 

PRIVATE PARM p_get_swbins[] = {               
    NULL_INIT_PARM, 
    }; 

PRIVATE FNUM n_get_swbins[] = {
    {F_EVX_GET_SWBINS, 0}, 
    NULL_INIT_FNUM,
    }; 

/******************************************************/


// "pin" builtins...

PRIVATE PARM p_pin_resource[] = {{{ST_PIN}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin, no auto cast.
PRIVATE FNUM n_pin_resource[] = {F_PIN_RESOURCE, ST_PIN};

PRIVATE PARM p_pin_connection[] = {{{ST_PIN}, FT_EXPR, NULL_INIT_TDEF}, // Original pin, no auto cast.
                                   {{ST_STRING}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Connect name.
PRIVATE FNUM n_pin_connection[] = {F_PIN_CONNECTION, ST_PIN};

PRIVATE PARM p_pin_instrument[] = {{{ST_PIN}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin, no auto cast.
PRIVATE FNUM n_pin_instrument[] = {F_PIN_INSTRUMENT, ST_PIN};

PRIVATE PARM p_get_pinname[] = {{{ST_PIN}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin, no auto cast.
PRIVATE FNUM n_get_pinname[] = {F_GET_PINNAME, ST_PIN};

// Temporary 'Pin-to-channel' functions: (I wonder if these could share a PARM
// structure... since these are temp, I won't test to see...).
PRIVATE PARM p_ap_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_ap_ptc[]={{F_AP_PTC, ST_PIN}, {F_AP_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM, };

PRIVATE PARM p_apcbits_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM,}; // Pin.
PRIVATE FNUM n_apcbits_ptc[]={{F_APCBITS_PTC,ST_PIN},{F_APCBITS_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_fxcbits_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM,}; // Pin.
PRIVATE FNUM n_fxcbits_ptc[]={{F_FXCBITS_PTC,ST_PIN},{F_FXCBITS_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_aws_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_aws_ptc[]={{F_AWS_PTC, ST_PIN}, {F_AWS_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM, };

PRIVATE PARM p_cbits_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM,}; // Pin.
PRIVATE FNUM n_cbits_ptc[]={{F_CBITS_PTC,ST_PIN},{F_CBITS_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_dp_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_dp_ptc[]={{F_DP_PTC, ST_PIN}, {F_DP_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM, };

PRIVATE PARM p_dps_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_dps_ptc[]={{F_DPS_PTC, ST_PIN}, {F_DPS_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_pps_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_pps_ptc[]={{F_PPS_PTC, ST_PIN}, {F_PPS_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_sms_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_sms_ptc[]={{F_SMS_PTC, ST_PIN}, {F_SMS_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM, };

PRIVATE PARM p_vref_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_vref_ptc[]={{F_VREF_PTC,ST_PIN},{F_VREF_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_servo_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_servo_ptc[]={{F_SERVO_PTC,ST_PIN},{F_SERVO_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_sampvm_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_sampvm_ptc[]={{F_SAMPVM_PTC,ST_PIN},{F_SAMPVM_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_qdcl_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_qdcl_ptc[]={{F_QDCL_PTC,ST_PIN},{F_QDCL_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_hsdvr_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_hsdvr_ptc[]={{F_HSDVR_PTC,ST_PIN},{F_HSDVR_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_dfilter_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_dfilter_ptc[]={{F_DFILTER_PTC,ST_PIN},{F_DFILTER_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_dcload_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_dcload_ptc[]={{F_DCLOAD_PTC,ST_PIN},{F_DCLOAD_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_ag_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_ag_ptc[]={{F_AG_PTC,ST_PIN},{F_AG_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_rfp_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_rfp_ptc[]={{F_RFP_PTC,ST_PIN},{F_RFP_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_rfmp_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_rfmp_ptc[]={{F_RFMP_PTC,ST_PIN},{F_RFMP_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_cps_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_cps_ptc[]={{F_CPS_PTC, ST_PIN}, {F_CPS_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_ecps_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_ecps_ptc[]={{F_ECPS_PTC, ST_PIN}, {F_ECPS_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_vxgto_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_vxgto_ptc[]={{F_VXGTO_PTC, ST_PIN}, {F_VXGTO_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_ovi_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_ovi_ptc[]={{F_OVI_PTC,ST_PIN},{F_OVI_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_hcovi_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_hcovi_ptc[]={{F_HCOVI_PTC,ST_PIN},{F_HCOVI_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_fx1tmu_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_fx1tmu_ptc[]={{F_FX1TMU_PTC,ST_PIN},{F_FX1TMU_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_awg_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_awg_ptc[]={{F_AWG_PTC,ST_PIN},{F_AWG_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_dig_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_dig_ptc[]={{F_DIG_PTC,ST_PIN},{F_DIG_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_cxrf_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_cxrf_ptc[]={{F_CXRF_PTC,ST_PIN},{F_CXRF_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_ddp_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_ddp_ptc[]={{F_DDP_PTC,ST_PIN},{F_DDP_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_ovicb_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_ovicb_ptc[]={{F_OVICBIT_PTC,ST_PIN},{F_OVICBIT_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_hcovicb_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_hcovicb_ptc[]={{F_HCOVICBIT_PTC,ST_PIN},{F_HCOVICBIT_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_vi16_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_vi16_ptc[]={{F_VI16_PTC,ST_PIN},{F_VI16_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_vi16b_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_vi16b_ptc[]={{F_VI16B_PTC,ST_PIN},{F_VI16B_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_ppvi_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_ppvi_ptc[]={{F_PPVI_PTC,ST_PIN},{F_PPVI_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_dighr_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_dighr_ptc[]={{F_DIGHR_PTC,ST_PIN},{F_DIGHR_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_awghr_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_awghr_ptc[]={{F_AWGHR_PTC,ST_PIN},{F_AWGHR_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_dighs_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_dighs_ptc[]={{F_DIGHS_PTC,ST_PIN},{F_DIGHS_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_dighsb_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_dighsb_ptc[]={{F_DIGHSB_PTC,ST_PIN},{F_DIGHSB_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_awghs_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_awghs_ptc[]={{F_AWGHS_PTC,ST_PIN},{F_AWGHS_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_awghsb_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_awghsb_ptc[]={{F_AWGHSB_PTC,ST_PIN},{F_AWGHSB_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_swghsb_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_swghsb_ptc[]={{F_SWGHSB_PTC,ST_PIN},{F_SWGHSB_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_hvvi_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_hvvi_ptc[]={{F_HVVI_PTC,ST_PIN},{F_HVVI_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_cxhvdp_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_cxhvdp_ptc[]={{F_CXHVDP_PTC,ST_PIN},{F_CXHVDP_PTC_LIST,ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_dpro_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_dpro_ptc[]={{F_DPRO_PTC, ST_PIN}, {F_DPRO_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_sia_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_sia_ptc[]={{F_SIA_PTC, ST_PIN}, {F_SIA_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_fcs_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_fcs_ptc[]={{F_FCS_PTC, ST_PIN}, {F_FCS_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_gtom_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_gtom_ptc[]={{F_GTOM_PTC, ST_PIN}, {F_GTOM_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_gpcb_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_gpcb_ptc[]={{F_GPCB_PTC, ST_PIN}, {F_GPCB_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_qfvi_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_qfvi_ptc[]={{F_QFVI_PTC, ST_PIN}, {F_QFVI_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_vs1k_ptc[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_vs1k_ptc[]={{F_VS1K_PTC, ST_PIN}, {F_VS1K_PTC_LIST, ST_PIN_LIST}, NULL_INIT_FNUM,};

PRIVATE PARM p_pin_list[]={{{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Pin.
PRIVATE FNUM n_pin_list[]={{F_PIN_TO_PINLIST, ST_PIN}, {F_PIN_LIST_TO_PINLIST, ST_PIN_LIST}, NULL_INIT_FNUM,};


// User instrument functions:

PRIVATE PARM p_user_instrument_ptc[]={{{ST_INTEGER}, FT_EXPR, NULL_INIT_TDEF}, // Id.
                                      {{ST_PIN | ST_PIN_LIST}, FT_EXPR, NULL_INIT_TDEF},NULL_INIT_PARM,};
PRIVATE FNUM n_user_instrument_ptc[]={{F_USER_INSTRUMENT_PTC, ST_PIN},
                                      {F_USER_INSTRUMENT_PTC_LIST, ST_PIN_LIST},NULL_INIT_FNUM,};

PRIVATE PARM p_user_instrument_id[] = {{{ST_STRING}, FT_EXPR, NULL_INIT_TDEF}, NULL_INIT_PARM, }; // Name.
PRIVATE FNUM n_user_instrument_id[] = {F_USER_INSTRUMENT_ID, ST_STRING};

// Site BIFs:
PRIVATE PARM p_get_active_sites[] = {NULL_INIT_PARM, };   // No parameters.
PRIVATE FNUM n_get_active_sites[] = {F_GET_ACTIVE_SITES, 0};

PRIVATE PARM p_get_expr_site[] = {NULL_INIT_PARM, };   // No parameters.
PRIVATE FNUM n_get_expr_site[] = {F_GET_EXPR_SITE, 0};

PRIVATE PARM p_get_b_passing_sites[] = {NULL_INIT_PARM, };   // No parameters.
PRIVATE FNUM n_get_b_passing_sites[] = {F_GET_B_PASSING_SITES, 0};

PRIVATE PARM p_summary_event[] = {NULL_INIT_PARM, };   // No parameters.
PRIVATE FNUM n_summary_event[] = {F_EVX_SUMMARY_EVENT, 0};

PRIVATE PARM p_end_of_lot_event[] = {NULL_INIT_PARM, };   // No parameters.
PRIVATE FNUM n_end_of_lot_event[] = {F_EVX_END_OF_LOT_EVENT, 0};

PRIVATE PARM p_end_of_wafer_event[] = {NULL_INIT_PARM, };   // No parameters.
PRIVATE FNUM n_end_of_wafer_event[] = {F_EVX_END_OF_WAFER_EVENT, 0};

PRIVATE PARM p_cum_hist[] = {
  { {ST_NUMERIC, &dim1_anysize, NULL}, 0, NULL_INIT_TDEF },
  NULL_INIT_PARM,
  };
PRIVATE FNUM n_cum_hist[] = {
    {F_CUM_HIST_W, ST_WORD},
    {F_CUM_HIST_LW, ST_LWORD},
    {F_CUM_HIST_S, ST_SHORT},
    {F_CUM_HIST_F, ST_FLOAT}, 
    {F_CUM_HIST_D, ST_DOUBLE}, 
    {F_CUM_HIST_I, ST_INTEGER}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_best_fit_line[] = {
  {ST_FLOAT | ST_DOUBLE | ST_INTEGER, &dim1_anysize, NULL},
   NULL_INIT_PARM,
  };
PRIVATE FNUM n_best_fit_line[] = {
    {F_BEST_FIT_LINE_F, ST_FLOAT}, 
    {F_BEST_FIT_LINE_D, ST_DOUBLE}, 
    {F_BEST_FIT_LINE_I, ST_INTEGER}, 
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_make_window[] = {
    { {ST_REAL, &dim1_anysize, NULL}, 0,       NULL_INIT_TDEF },
    NULL_INIT_PARM
    };

PRIVATE FNUM n_bartlett_window[] = {
    {F_BARTLETT_WND_F,  ST_FLOAT},
    {F_BARTLETT_WND_D, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_hann_window[] = {
    {F_HANN_WND_F,  ST_FLOAT},
    {F_HANN_WND_D, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_hamming_window[] = {
    {F_HAMMING_WND_F,  ST_FLOAT},
    {F_HAMMING_WND_D, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_blackman_window[] = {
    {F_BLACKMAN_WND_F,  ST_FLOAT},
    {F_BLACKMAN_WND_D, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_blackman_3term_window[] = {
    {F_BLACKMAN_3TERM_WND_F,  ST_FLOAT},
    {F_BLACKMAN_3TERM_WND_D, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_blackman_harris_window[] = {
    {F_BLACKMAN_HARRIS_WND_F,  ST_FLOAT},
    {F_BLACKMAN_HARRIS_WND_D, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE FNUM n_rosenfeld_window[] = {
    {F_ROSENFELD_WND_F,  ST_FLOAT},
    {F_ROSENFELD_WND_D, ST_DOUBLE},
    NULL_INIT_FNUM,
    };

PRIVATE PARM p_expand_segments[] = {
    {{ST_NUMERIC, &dim1_anysize, NULL}, FT_EXPR },
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_NUMERIC, &dim1_anysize, NULL}, FT_XFER_SCLR},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    {{ST_INT}, FT_EXPR, {ST_INTEGER}},
    NULL_INIT_PARM
};

PRIVATE FNUM n_expand_segments[] = {
    {F_EXPAND_SEGMENTS_F, ST_FLOAT},
    {F_EXPAND_SEGMENTS_D, ST_DOUBLE},
    {F_EXPAND_SEGMENTS_I, ST_INTEGER},
    {F_EXPAND_SEGMENTS_I, ST_LWORD},
    {F_EXPAND_SEGMENTS_S, ST_SHORT},
    {F_EXPAND_SEGMENTS_S, ST_WORD},
    NULL_INIT_FNUM
};

//##################################################
// Some Background Cadence BIFS
//##################################################

PRIVATE PARM p_is_background[] = {NULL_INIT_PARM, };   // No parameters.
PRIVATE FNUM n_is_background[] = {F_IS_BACKGROUND, 0};

PRIVATE PARM p_is_background_enabled[] = {NULL_INIT_PARM, };   // No parameters.
PRIVATE FNUM n_is_background_enabled[] = {F_IS_BACKGROUND_ENABLED, 0};

PRIVATE PARM p_prof_marker[] = { 
    {{ST_STRING}, YES, NULL_INIT_TDEF},    /* comment */ 
    NULL_INIT_PARM, 
    };
PRIVATE FNUM n_prof_marker[] = {F_PROFILER_MARK, ST_STRING};






/*-h-   VOID ln_reduce (term, arg)
 *
 *      E_TERM      *term       - expression term to reduce into
 *      ARG_LIST    *arg        - argument list to function
 *
 *      Ln_reduce reduces a natural log built-in call.
 */

extern "C" /*PRIVATE*/ VOID ln_reduce (E_TERM *term, ARG_LIST *arg)
{

    E_TERM  *expr;

    expr = arg->arg.xpr;
    errno = 0;
    reduce_real_term (term, L_FCON, (log10 (dbl(expr)) * FACTOR));
    if (errno)
        {
        errno = 0;
        p_error_pos (BAD_BIF_VAL, expr->ch_pos, "ln");
        }

}

PRIVATE PARM p_ln[] = {
    {{ST_REAL}, YES, NULL_INIT_TDEF},
    NULL_INIT_PARM,
    };
PRIVATE FNUM n_ln[] = {
    {F_LN_FLOAT,  ST_FLOAT},
    {F_LN_DOUBLE, ST_DOUBLE},
    NULL_INIT_FNUM,
    };


/*-p- 
 *      The Proc table describes each of the regular built-in  
 * procedures and functions.  It is in alphabetical order by 
 * routine name.  Each element consists of five items: 
 * 
 *      TEXT    *name       - Name of the routine.  The first  
 *                            character contains the length of 
 *                            the name 
 * 
 *      FNUM    *fnum       - The array that specifies the function 
 *                            number for each particular type of 
 *                            the function.  The format of this 
 *                            array is defined above
 *
 *      TDEF    result      - The result type of the function. 
 *                            This type is of the same form as 
 *                            the one for parameters described above.
 *                            An empty result type implies a  
 *                            procedure.
 * 
 *      WORD    flags       - Flags the control the processing of the
 *                            built-in functions.  Possible flags are:
 * 
 *              RES_TYP     - indicates that the type of the 
 *                            function is the same as that of the 
 *                            first argument.   
 *
 *              SCLR_RES    - Same as RES_TYP except that the result
 *                            type is forced to be a scalar.
 * 
 *              SCLR_XFER   - Same as RES_TYP except that the specified
 *                            dimension in the result type is not changed.
 *
 *              ARR_XFER    - Same as RES_TYP except that the specified 
 *                            base type in the result type is not changed. 
 *
 *                            If neither RES_TYP or SCLR_RES is 
 *                            selected, only one base type and explicit 
 *                            dimensions on any arrays must be used to specify 
 *                            the result.
 * 
 *      PARM    *parms      - List of parameters to the function. 
 *                            The format of this list is described 
 *                            above. 
 * 
 *      VOID    (*reduce)() - function (if any) to reduce the built-in 
 *                            The function should accept two arguments:
 *                            the term that the function should reduce to, 
 *                            and a list of arguments to the function.
 *
 *      BOOL    background  - Determines whether or not the function is allowed 
 *                            to be executed in the background.                        
 *                            
 */  

EXPORT FUNC_DESCR proc_tab[] = { 
    {"\03asc",              n_asc,              {ST_INTEGER},              NO,          p_asc, asc_reduce, TRUE}, 
    {"\03avg",              n_avg,              {ST_NUMERIC},              SCLR_RES,    p_avg, NULL, TRUE}, 
    {"\03chr",              n_chr,              {ST_STRING},               NO,          p_chr, chr_reduce, TRUE}, 
    {"\03fvm",              n_fvm,              {ST_REAL, &dim1_2},        SCLR_XFER,   p_fvm, NULL, TRUE},
    {"\03len",              n_len,              {ST_INTEGER},              NO,          p_len, len_reduce, TRUE}, 
    {"\03msm",              n_copy_data,        {0},                       NO,          p_copy_data, NULL, FALSE},
    {"\03pos",              n_pos,              {ST_INTEGER},              NO,          p_pos, pos_reduce, TRUE}, 
    {"\03rms",              n_rms,              {ST_NUMERIC},              SCLR_RES,    p_rms, NULL, TRUE}, 
    {"\03rnd",              n_rnd,              {ST_FLOAT},                NO,          p_rnd, NULL, TRUE},
    {"\03set",              n_set,              {ST_SET},                  NO,          p_set, NULL, TRUE}, 
    {"\03sum",              n_sum,              {ST_NUMERIC},              SCLR_RES,    p_sum, NULL, TRUE}, 
    {"\04adec",             n_adec,             {ST_FLOAT},                ARR_XFER,    p_adec, NULL, TRUE},
    {"\04cpcm",             n_cpcm,             {ST_REAL},                 RES_TYP,     p_cpcm, NULL, TRUE},
    {"\04date",             n_date,             {0},                       NO,          p_date, NULL, TRUE},
    {"\04list",             n_list,             {ST_LIST},                 NO,          p_list, list_reduce, TRUE}, 
    {"\04ppcm",             n_ppcm,             {ST_REAL},                 RES_TYP,     p_ppcm, NULL, TRUE},
    {"\04seek",             n_seek,             {0},                       NO,          p_seek, NULL, TRUE},
    {"\04time",             n_time,             {0},                       NO,          p_time, NULL, TRUE},
    {"\04wait",             n_wait,             {0},                       NO,          p_wait, NULL, TRUE},
    {"\04word",             n_word,             {ST_WORD},                 NO,          p_word, NULL, TRUE},     
    {"\04xtrm",             n_xtrm,             {ST_NUMERIC, &dim1_4},     SCLR_XFER,   p_xtrm, NULL, TRUE}, 
    {"\05acode",            n_acode,            {ST_WORD},                 ARR_XFER,    p_acode, NULL, TRUE},
    {"\05exist",            n_exist,            {ST_BOOLEAN},              NO,          p_exist, NULL, TRUE}, 
    {"\05float",            n_float,            {ST_FLOAT},                NO,          p_float, NULL, TRUE},      
    {"\05flush",            n_flush,            {0},                       NO,          p_flush, NULL, FALSE},
    {"\05lword",            n_unsigned,         {ST_UNSIGNED},             NO,          p_unsigned, NULL, TRUE},   
    {"\05mudec",            n_mudec,            {ST_FLOAT},                ARR_XFER,    p_mudec, NULL, TRUE},
/* ndg   {"\05round",            n_round,            {ST_INTEGER},              NO,          p_round, round_reduce, TRUE},      */
    {"\05short",            n_short,            {ST_SHORT},                NO,          p_short,  NULL, TRUE},  
    {"\05sumsq",            n_sumsq,            {ST_REAL + ST_LONG},       SCLR_RES,    p_sumsq, NULL, TRUE},
    {"\05sigma",            n_sigma,            {ST_REAL + ST_LONG},       SCLR_RES,    p_sigma, NULL, TRUE}, 
    {"\05vp_or",            n_vp_or,            {0},                       NO,          p_vp_i3v,  NULL, TRUE},
    {"\06ag_ptc",           n_ag_ptc,           {ST_LIST},                 NO,          p_ag_ptc, NULL, TRUE}, 
    {"\06ap_ptc",           n_ap_ptc,           {ST_LIST},                 NO,          p_ap_ptc, NULL, TRUE}, 
    {"\06delete",           n_delete,           {0},                       NO,          p_delete, NULL, TRUE}, 
    {"\06double",           n_double,           {ST_DOUBLE},               NO,          p_double, NULL, TRUE}, 
    {"\06dp_ptc",           n_dp_ptc,           {ST_LIST},                 NO,          p_dp_ptc, NULL, TRUE}, 
    {"\06errnum",           n_errnum,           {ST_LWORD},                NO,          p_errnum, NULL, TRUE},
    {"\06locate",           n_locate,           {ST_INTEGER},              NO,          p_locate, NULL, TRUE},
    {"\06maxlen",           n_maxlen,           {ST_INTEGER},              NO,          p_maxlen, NULL, TRUE}, 
    {"\06mucode",           n_mucode,           {ST_WORD},                 ARR_XFER,    p_mucode, NULL, TRUE},
    {"\06string",           n_string,           {ST_STRING},               NO,          p_string, string_reduce, TRUE},
    {"\06use_vp",           n_use_vp,           {0},                       NO,          p_use_vp, NULL, FALSE},
    {"\06vp_abs",           n_vp_abs,           {0},                       NO,          p_vp_abs, NULL, TRUE},
    {"\06vp_add",           n_vp_add,           {0},                       NO,          p_vp_add, NULL, TRUE},
    {"\06vp_and",           n_vp_and,           {0},                       NO,          p_vp_i3v, NULL, TRUE},
    {"\06vp_atn",           n_vp_atn,           {0},                       NO,          p_vp_atn, NULL, TRUE},
    {"\06vp_bnd",           n_vp_bnd,           {0},                       NO,          p_vp_bnd, NULL, TRUE},
    {"\06vp_cos",           n_vp_cos,           {0},                       NO,          p_vp_cos, NULL, TRUE},
    {"\06vp_div",           n_vp_div,           {0},                       NO,          p_vp_div, NULL, TRUE},
    {"\06vp_dot",           n_vp_dot,           {0},                       NO,          p_vp_dot, NULL, TRUE},
    {"\06vp_max",           n_vp_max,           {0},                       NO,          p_vp_max, NULL, TRUE},
    {"\06vp_min",           n_vp_min,           {0},                       NO,          p_vp_min, NULL, TRUE},
    {"\06vp_mov",           n_vp_mov,           {0},                       NO,          p_vp_mov, NULL, TRUE},
    {"\06vp_mul",           n_vp_mul,           {0},                       NO,          p_vp_mul, NULL, TRUE},
    {"\06vp_neg",           n_vp_neg,           {0},                       NO,          p_vp_neg, NULL, TRUE},
    {"\06vp_nop",           n_vp_nop,           {0},                       NO,          p_vp_nop, NULL, FALSE},
    {"\06vp_set",           n_vp_set,           {0},                       NO,          p_vp_set, NULL, TRUE},
    {"\06vp_sin",           n_vp_sin,           {0},                       NO,          p_vp_sin, NULL, TRUE},
    {"\06vp_sqr",           n_vp_sqr,           {0},                       NO,          p_vp_sqr, NULL, TRUE},
    {"\06vp_sub",           n_vp_sub,           {0},                       NO,          p_vp_sub, NULL, TRUE},
    {"\06vp_sum",           n_vp_sum,           {0},                       NO,          p_vp_sum, NULL, TRUE},
    {"\06vp_tan",           n_vp_tan,           {0},                       NO,          p_vp_tan, NULL, TRUE},
    {"\06vp_xor",           n_vp_xor,           {0},                       NO,          p_vp_i3v, NULL, TRUE},
    {"\07awg_ptc",          n_awg_ptc,          {ST_LIST},                 NO,          p_awg_ptc, NULL, TRUE}, 
    {"\07aws_ptc",          n_aws_ptc,          {ST_LIST},                 NO,          p_aws_ptc, NULL, TRUE},
    {"\07cps_ptc",          n_cps_ptc,          {ST_LIST},                 NO,          p_cps_ptc, NULL, TRUE},
    {"\07ddp_ptc",          n_ddp_ptc,          {ST_LIST},                 NO,          p_ddp_ptc, NULL, TRUE}, 
    {"\07dig_ptc",          n_dig_ptc,          {ST_LIST},                 NO,          p_dig_ptc, NULL, TRUE}, 
    {"\07dps_ptc",          n_dps_ptc,          {ST_LIST},                 NO,          p_dps_ptc, NULL, TRUE}, 
    {"\07fcs_ptc",          n_fcs_ptc,          {ST_LIST},                 NO,          p_fcs_ptc, NULL, TRUE}, 
    {"\07inquire",          n_inquire,          {ST_INTEGER},              NO,          p_inquire, NULL, TRUE},
    {"\07integer",          n_integer,          {ST_INTEGER},              NO,          p_integer, NULL, TRUE},   
    {"\07ovi_ptc",          n_ovi_ptc,          {ST_LIST},                 NO,          p_ovi_ptc, NULL, TRUE}, 
    {"\07pps_ptc",          n_pps_ptc,          {ST_LIST},                 NO,          p_pps_ptc, NULL, TRUE}, 
    {"\07rfp_ptc",          n_rfp_ptc,          {ST_LIST},                 NO,          p_rfp_ptc, NULL, TRUE}, 
    {"\07send_ap",          n_send_ap,          {0},                       NO,          p_send_ap, NULL, FALSE},
    {"\07set_adr",          n_set_adr,          {0},                       NO,          p_set_adr, NULL, FALSE}, 
    {"\07sia_ptc",          n_sia_ptc,          {ST_LIST},                 NO,          p_sia_ptc, NULL, TRUE},
    {"\07sms_ptc",          n_sms_ptc,          {ST_LIST},                 NO,          p_sms_ptc, NULL, TRUE}, 
    {"\07tc_type",          n_tc_type,          {ST_INTEGER},              NO,          p_tc_type, NULL, TRUE},
    {"\07vp_atn2",          n_vp_atn2,          {0},                       NO,          p_vp_r3v, NULL, TRUE}, 
    {"\07vp_cdiv",          n_vp_cdiv,          {0},                       NO,          p_vp_r3v, NULL, TRUE}, 
    {"\07vp_clip",          n_vp_clip,          {0},                       NO,          p_vp_clip, NULL, TRUE},
    {"\07vp_cmul",          n_vp_cmul,          {0},                       NO,          p_vp_r3v, NULL, TRUE}, 
    {"\07vp_conv",          n_vp_conv,          {0},                       NO,          p_vp_conv, NULL, TRUE},
    {"\07vp_corr",          n_vp_corr,          {0},                       NO,          p_vp_corr, NULL, TRUE},
    {"\07vp_expe",          n_vp_expe,          {0},                       NO,          p_vp_expe, NULL, TRUE},
    {"\07vp_f_fr",          n_vp_f_fr,          {0},                       NO,          p_vp_f_fr, NULL, TRUE},
    {"\07vp_fr_f",          n_vp_fr_f,          {0},                       NO,          p_vp_fr_f, NULL, TRUE},
    {"\07vp_i2sp",          n_vp_i2sp,          {0},                       NO,          p_vp_i2sp, NULL, TRUE},
    {"\07vp_iadd",          n_vp_iadd,          {0},                       NO,          p_vp_i3v, NULL, TRUE},
    {"\07vp_ibnd",          n_vp_ibnd,          {0},                       NO,          p_vp_ibnd, NULL, TRUE},
    {"\07vp_imul",          n_vp_imul,          {0},                       NO,          p_vp_i3v, NULL, TRUE},
    {"\07vp_ineg",          n_vp_ineg,          {0},                       NO,          p_vp_i2v, NULL, TRUE},
    {"\07vp_isub",          n_vp_isub,          {0},                       NO,          p_vp_i3v, NULL, TRUE},
    {"\07vp_line",          n_vp_line,          {0},                       NO,          p_vp_rl_2s_1v, NULL, TRUE},
    {"\07vp_logd",          n_vp_logd,          {0},                       NO,          p_vp_logd, NULL, TRUE},
    {"\07vp_loge",          n_vp_loge,          {0},                       NO,          p_vp_loge, NULL, TRUE},
    {"\07vp_maxi",          n_vp_maxi,          {0},                       NO,          p_vp_maxi, NULL, TRUE},
    {"\07vp_maxv",          n_vp_maxv,          {0},                       NO,          p_vp_maxv, NULL, TRUE},
    {"\07vp_mgsq",          n_vp_mgsq,          {0},                       NO,          p_vp_mgsq, NULL, TRUE}, 
    {"\07vp_mini",          n_vp_mini,          {0},                       NO,          p_vp_mini, NULL, TRUE},
    {"\07vp_minv",          n_vp_minv,          {0},                       NO,          p_vp_minv, NULL, TRUE},
    {"\07vp_mnmi",          n_vp_mnmi,          {0},                       NO,          p_vp_mnmi, NULL, TRUE},
    {"\07vp_mnmv",          n_vp_mnmv,          {0},                       NO,          p_vp_mnmv, NULL, TRUE},
    {"\07vp_mxmi",          n_vp_mxmi,          {0},                       NO,          p_vp_mxmi, NULL, TRUE},
    {"\07vp_mxml",          n_vp_mxml,          {0},                       NO,          p_vp_mxml, NULL, TRUE},
    {"\07vp_mxmv",          n_vp_mxmv,          {0},                       NO,          p_vp_mxmv, NULL, TRUE},
    {"\07vp_pick",          n_vp_pick,          {0},                       NO,          p_vp_pick, NULL, TRUE},
    {"\07vp_ramp",          n_vp_ramp,          {0},                       NO,          p_vp_rl_2s_1v, NULL, TRUE},
    {"\07vp_sadd",          n_vp_sadd,          {0},                       NO,          p_vp_sadd, NULL, TRUE},
    {"\07vp_sdiv",          n_vp_sdiv,          {0},                       NO,          p_vp_rl_s_2v, NULL, TRUE},
    {"\07vp_sfft",          n_vp_sfft,          {0},                       NO,          p_vp_sfft, NULL, TRUE},
    {"\07vp_sift",          n_vp_sift,          {0},                       NO,          p_vp_sift, NULL, TRUE},
    {"\07vp_smax",          n_vp_smax,          {0},                       NO,          p_vp_smax, NULL, TRUE},
    {"\07vp_smin",          n_vp_smin,          {0},                       NO,          p_vp_smin, NULL, TRUE},
    {"\07vp_smul",          n_vp_smul,          {0},                       NO,          p_vp_smul, NULL, TRUE},
    {"\07vp_sqrt",          n_vp_sqrt,          {0},                       NO,          p_vp_sqrt, NULL, TRUE},
    {"\07vp_swap",          n_vp_swap,          {0},                       NO,          p_vp_swap, NULL, TRUE}, 
    {"\07vp_type",          n_vp_type,          {0},                       NO,          p_vp_type, NULL, FALSE},
    {"\07vp_wait",          n_vp_wait,          {0},                       NO,          p_vp_wait, NULL, FALSE},
    {"\07vp_xpwy",          n_vp_xpwy,          {0},                       NO,          p_vp_xpwy, NULL, TRUE},
    {"\10add_loop",         n_add_loop,         {0},                       NO,          p_add_loop, NULL, FALSE},
    {"\10add_wait",         n_add_wait,         {0},                       NO,          p_add_wait, NULL, FALSE}, 
    {"\10cxrf_ptc",         n_cxrf_ptc,         {ST_LIST},                 NO,          p_cxrf_ptc, NULL, TRUE}, 
    {"\10cum_hist",         n_cum_hist,         {ST_NUMERIC, NULL, NULL},  RES_TYP,     p_cum_hist, NULL, TRUE}, 
    {"\10dpro_ptc",         n_dpro_ptc,         {ST_LIST},                 NO,          p_dpro_ptc, NULL, TRUE},
    {"\10ecps_ptc",         n_ecps_ptc,         {ST_LIST},                 NO,          p_ecps_ptc, NULL, TRUE},
    {"\10gpcb_ptc",         n_gpcb_ptc,         {ST_LIST},                 NO,          p_gpcb_ptc, NULL, TRUE},
    {"\10gtom_ptc",         n_gtom_ptc,         {ST_LIST},                 NO,          p_gtom_ptc, NULL, TRUE},
    {"\10hvvi_ptc",         n_hvvi_ptc,         {ST_LIST},                 NO,          p_hvvi_ptc, NULL, TRUE},
    {"\10ppvi_ptc",         n_ppvi_ptc,         {ST_LIST},                 NO,          p_ppvi_ptc, NULL, TRUE}, 
    {"\10qdcl_ptc",         n_qdcl_ptc,         {ST_LIST},                 NO,          p_qdcl_ptc, NULL, TRUE}, 
    {"\10qfvi_ptc",         n_qfvi_ptc,         {ST_LIST},                 NO,          p_qfvi_ptc, NULL, TRUE}, 
    {"\10rcv_data",         n_rcv_data,         {0},                       NO,          p_rcv_data, NULL, FALSE},
    {"\10read_adr",         n_read_adr,         {ST_WORD},                 NO,          p_read_adr, NULL, FALSE}, 
    {"\10rfmp_ptc",         n_rfmp_ptc,         {ST_LIST},                 NO,          p_rfmp_ptc, NULL, TRUE},  
    {"\10truncate",         n_truncate,         {0},                       NO,          p_truncate, NULL, TRUE},
    {"\10unsigned",         n_unsigned,         {ST_UNSIGNED},             NO,          p_unsigned, NULL, TRUE}, 
    {"\10vi16_ptc",         n_vi16_ptc,         {ST_LIST},                 NO,          p_vi16_ptc, NULL, TRUE}, 
    {"\10vp_index",         n_vp_index,         {0},                       NO,          p_vp_index, NULL, TRUE}, 
    {"\10vp_merge",         n_vp_merge,         {0},                       NO,          p_vp_ri4v, NULL, TRUE}, 
    {"\10vp_nmaxi",         n_vp_nmaxi,         {0},                       NO,          p_vp_nmaxi, NULL, TRUE},
    {"\10vp_nmini",         n_vp_nmini,         {0},                       NO,          p_vp_nmini, NULL, TRUE},
    {"\10vp_nmnmi",         n_vp_nmnmi,         {0},                       NO,          p_vp_nmnmi, NULL, TRUE},
    {"\10vp_nmxmi",         n_vp_nmxmi,         {0},                       NO,          p_vp_nmxmi, NULL, TRUE},
    {"\10vp_round",         n_vp_round,         {0},                       NO,          p_vp_round, NULL, TRUE},
    {"\10vp_sumsq",         n_vp_sumsq,         {0},                       NO,          p_vp_sumsq, NULL, TRUE},
    {"\10vp_sigma",         n_vp_sigma,         {0},                       NO,          p_vp_sigma, NULL, TRUE},
    {"\10vref_ptc",         n_vref_ptc,         {ST_LIST},                 NO,          p_vref_ptc, NULL, TRUE}, 
    {"\10vs1k_ptc",         n_vs1k_ptc,         {ST_LIST},                 NO,          p_vs1k_ptc, NULL, TRUE}, 
    {"\11add_event",        n_add_event,        {0},                       NO,          p_add_event, NULL, FALSE},
    {"\11add_label",        n_pm_add_label,     {0},                       NO,          p_pm_add_label, NULL, FALSE},
    {"\11alarms_on",        n_alarms_on,        {ST_BOOLEAN},              NO,          p_alarms_on, NULL, FALSE},
    {"\11awghr_ptc",        n_awghr_ptc,        {ST_LIST},                 NO,          p_awghr_ptc, NULL, TRUE},
    {"\11awghs_ptc",        n_awghs_ptc,        {ST_LIST},                 NO,          p_awghs_ptc, NULL, TRUE},
    {"\11cbits_ptc",        n_cbits_ptc,        {ST_LIST},                 NO,          p_cbits_ptc, NULL, TRUE}, 
    {"\11copy_data",        n_copy_data,        {0},                       NO,          p_copy_data, NULL, FALSE},
    {"\11dighr_ptc",        n_dighr_ptc,        {ST_LIST},                 NO,          p_dighr_ptc, NULL, TRUE},
    {"\11dighs_ptc",        n_dighs_ptc,        {ST_LIST},                 NO,          p_dighs_ptc, NULL, TRUE},
    {"\11dlog_text",        n_dlog_text,        {0},                       NO,          p_dlog_text, NULL, TRUE},
    {"\11gather_1d",        n_gather_1d,        {ST_ALL, &dim1_anysize},   SCLR_XFER,   p_gather_1d, NULL, TRUE},
    {"\11hcovi_ptc",        n_hcovi_ptc,        {ST_LIST},                 NO,          p_hcovi_ptc, NULL, TRUE}, 
    {"\11hsdvr_ptc",        n_hsdvr_ptc,        {ST_LIST},                 NO,          p_hsdvr_ptc, NULL, TRUE}, 
    {"\11io_errnum",        n_io_errnum,        {ST_LWORD},                NO,          p_io_errnum, NULL, TRUE},
    {"\11tester_os",        n_tester_os,        {ST_STRING},               NO,          p_tester_os, NULL, FALSE},
    {"\11randomize",        n_randomize,        {0},                       NO,          p_randomize, NULL, TRUE},
    {"\11servo_ptc",        n_servo_ptc,        {ST_LIST},                 NO,          p_servo_ptc, NULL, TRUE}, 
    {"\11set_sites",        n_set_sites,        {0},                       NO,          p_set_sites, NULL, FALSE},
    {"\11vi16b_ptc",        n_vi16b_ptc,        {ST_LIST},                 NO,          p_vi16b_ptc, NULL, TRUE},
    {"\11vp_gather",        n_vp_gather,        {0},                       NO,          p_vp_gather, NULL, TRUE}, 
    {"\11vp_random",        n_vp_random,        {0},                       NO,          p_vp_r_s_1v, NULL, TRUE}, 
    {"\11vp_rshift",        n_vp_rshift,        {0},                       NO,          p_vp_2v_s_i, NULL, TRUE},
    {"\11vxgto_ptc",        n_vxgto_ptc,        {ST_LIST},                 NO,          p_vxgto_ptc, NULL, TRUE},
    {"\12fx1tmu_ptc",       n_fx1tmu_ptc,       {ST_LIST},                 NO,          p_fx1tmu_ptc, NULL, TRUE},  
    {"\12apollo_cmd",       n_apollo_cmd,       {ST_LWORD},                NO,          p_apollo_cmd, NULL, FALSE},
    {"\12awghsb_ptc",       n_awghsb_ptc,       {ST_LIST},                 NO,          p_awghsb_ptc, NULL, TRUE},
    {"\12crate_list",       n_crate_list,       {ST_LIST},                 NO,          p_crate_list, NULL, TRUE},
    {"\12cxhvdp_ptc",       n_cxhvdp_ptc,       {ST_LIST},                 NO,          p_cxhvdp_ptc, NULL, TRUE},
    {"\12dcload_ptc",       n_dcload_ptc,       {ST_LIST},                 NO,          p_dcload_ptc, NULL, TRUE}, 
    {"\12debug_text",       n_debug_text,       {0},                       NO,          p_debug_text, NULL, TRUE},
    {"\12dighsb_ptc",       n_dighsb_ptc,       {ST_LIST},                 NO,          p_dighsb_ptc, NULL, TRUE},
    {"\12get_swbins",       n_get_swbins,       {ST_INTEGER, &dim_multisite}, NO,       p_get_swbins, NULL, FALSE},
    {"\12ln_DSP_56k",       n_ln,               {ST_REAL},                 SCLR_RES,    p_ln, ln_reduce, TRUE},   
    {"\12mag_to_dbc",       n_mag_to_dbc,       {0},                       NO,          p_mag_to_dbc, NULL, TRUE},
    {"\12sa_pwr_sts",       n_chk_sa_sts,       {ST_INTEGER},              NO,          p_chk_sa_sts, NULL, FALSE},
    {"\12sampvm_ptc",       n_sampvm_ptc,       {ST_LIST},                 NO,          p_sampvm_ptc, NULL, TRUE}, 
    {"\12scatter_1d",       n_scatter_1d,       {0},                       NO,          p_scatter_1d, NULL, TRUE},
    {"\12snap_timer",       n_snap_timer,       {ST_FLOAT},                NO,          p_snap_timer, NULL, TRUE},
    {"\12stop_timer",       n_stop_timer,       {ST_FLOAT},                NO,          p_stop_timer, NULL, TRUE},
    {"\12swghsb_ptc",       n_swghsb_ptc,       {ST_LIST},                 NO,          p_swghsb_ptc, NULL, TRUE},
    {"\12vp_arcsine",       n_vp_arcsin,        {0},                       NO,          p_vp_r2v, NULL, TRUE}, 
    {"\12vp_present",       n_vp_present,       {ST_BOOLEAN},              NO,          p_vp_present, NULL, FALSE},
    {"\12vp_reverse",       n_vp_reverse,       {0},                       NO,          p_vp_reverse, NULL, TRUE},
    {"\12vp_scatter",       n_vp_scatter,       {0},                       NO,          p_vp_scatter, NULL, TRUE},
    {"\13all_tm_list",      n_all_tm_list,      {ST_LIST},                 NO,          p_all_tm_list, NULL, FALSE},
    {"\13apcbits_ptc",      n_apcbits_ptc,      {ST_LIST},                 NO,          p_apcbits_ptc, NULL, TRUE},
    {"\13dfilter_ptc",      n_dfilter_ptc,      {ST_LIST},                 NO,          p_dfilter_ptc, NULL, TRUE}, 
    {"\13errnum_text",      n_errnum_text,      {ST_STRING},               NO,          p_errnum_text, NULL, TRUE},
    {"\13format_loop",      n_format_loop,      {ST_LWORD},                NO,          p_format_loop, NULL, FALSE},
    {"\13format_wait",      n_format_wait,      {ST_LWORD},                NO,          p_format_wait, NULL, FALSE},
    {"\13fxcbits_ptc",      n_fxcbits_ptc,      {ST_LIST},                 NO,          p_fxcbits_ptc, NULL, TRUE},
    {"\13head_number",      n_head_number,      {ST_INTEGER},              NO,          p_head_number, NULL, TRUE},
    {"\13module_list",      n_module_list,      {ST_LIST},                 NO,          p_module_list, NULL, TRUE},
    {"\13read_alarms",      n_read_alarms,      {0},                       NO,          p_read_alarms, NULL, FALSE},
    {"\13read_eeprom",      n_read_eeprom,      {ST_WORD, &dim1_17},       NO,          p_read_eeprom, NULL, FALSE},
    {"\13set_ee_addr",      n_set_ee_addr,      {0},                       NO,          p_set_ee_addr, NULL, FALSE}, 
    {"\13slot_number",      n_slot_num,         {ST_WORD},                 NO,          p_slot_num, NULL, FALSE},
    {"\13start_timer",      n_start_timer,      {0},                       NO,          p_start_timer, NULL, TRUE}, 
    {"\13tester_name",      n_tester_name,      {ST_STRING},               NO,          p_tester_name, NULL, TRUE},
    {"\13tester_type",      n_tester_type,      {ST_STRING},               NO,          p_tester_type, NULL, FALSE},
    {"\13vp_acc_pick",      n_vp_acc_pick,      {0},                       NO,          p_vp_acc_pick, NULL, FALSE},
    {"\13vp_compress",      n_vp_compress,      {0},                       NO,          p_vp_rl3v, NULL, TRUE},
    {"\13vp_envelope",      n_vp_envelope,      {0},                       NO,          p_vp_f2v, NULL, FALSE},
    {"\13vp_simpsons",      n_vp_simpsons,      {0},                       NO,          p_vp_r_s_2v, NULL, TRUE},
    {"\13vp_truncate",      n_vp_trunc,         {0},                       NO,          p_vp_trunc, NULL, TRUE},
    {"\14add_end_loop",     n_add_end_loop,     {0},                       NO,          p_add_end_loop, NULL, FALSE},
    {"\14clear_alarms",     n_clear_alarms,     {0},                       NO,          p_clear_alarms, NULL, FALSE},
    {"\14clear_errnum",     n_clear_errnum,     {0},                       NO,          p_clear_errnum, NULL, TRUE},
    {"\14crate_number",     n_crate_num,        {ST_WORD},                 NO,          p_crate_num, NULL, FALSE},
    {"\14format_event",     n_format_event,     {ST_LWORD},                NO,          p_format_event, NULL, FALSE},
    {"\14get_pin_name",     n_get_pinname,      {ST_STRING},               NO,          p_get_pinname, NULL, FALSE},
    {"\14head_pwr_sts",     n_chk_hd_sts,       {ST_INTEGER},              NO,          p_chk_hd_sts, NULL, FALSE},
    {"\14ovicbits_ptc",     n_ovicb_ptc,        {ST_LIST},                 NO,          p_ovicb_ptc, NULL, TRUE}, 
    {"\14pin_resource",     n_pin_resource,     {ST_INTEGER},              NO,          p_pin_resource, NULL, FALSE},
    {"\14program_date",     n_program_date,     {0},                       NO,          p_program_date, NULL, FALSE},
    {"\14program_name",     n_program_name,     {ST_STRING},               NO,          p_program_name, NULL, FALSE},
    {"\14program_time",     n_program_time,     {0},                       NO,          p_program_time, NULL, FALSE},
    {"\14read_ee_addr",     n_read_ee_addr,     {ST_WORD},                 NO,          p_read_ee_addr, NULL, FALSE},
    {"\14set_priority",     n_set_priority,     {0},                       NO,          p_set_priority, NULL, FALSE}, 
    {"\14vp_histogram",     n_vp_hist,          {0},                       NO,          p_vp_hist, NULL, TRUE},
    {"\15awt_wave_path",    n_awt_pathname,     {0},                       NO,          p_awt_pathname, NULL, FALSE},
    {"\15best_fit_line",    n_best_fit_line,    {ST_NUMERIC, NULL, NULL} , RES_TYP,     p_best_fit_line, NULL, TRUE},
    {"\15enable_alarms",    n_enable_alarms,    {0},                       NO,          p_enable_alarms, NULL, FALSE},
    {"\15generate_ramp",    n_dsp_ramp,         {ST_FLOAT, &dim1_anysize}, NO,          p_dsp_ramp,      NULL, TRUE}, 
    {"\15get_expr_site",    n_get_expr_site,    {ST_INTEGER},              NO,          p_get_expr_site, NULL, FALSE},
    {"\15get_tag_array",    n_get_tag_array,    {0},                       NO,          p_get_tag_array, NULL, TRUE},
    {"\15is_background",    n_is_background,    {ST_BOOLEAN},              NO,          p_is_background, NULL, TRUE},
    {"\15summary_event",    n_summary_event,    {ST_LWORD},                 NO,          p_summary_event, NULL, FALSE},
    {"\15test_set_name",    n_test_set_name,    {0},                       NO,          p_test_set_name, NULL, FALSE},
    {"\15vp_compare_eq",    n_vp_compare_eq,    {0},                       NO,          p_vp_rl3v, NULL, TRUE},
    {"\15vp_compare_ge",    n_vp_compare_ge,    {0},                       NO,          p_vp_rl3v, NULL, TRUE},
    {"\15vp_compare_gt",    n_vp_compare_gt,    {0},                       NO,          p_vp_rl3v, NULL, TRUE},
    {"\15vp_cosine_gen",    n_vp_cosine_gen,    {0},                       NO,          p_vp_r_2s_1v, NULL, TRUE},
    {"\15vp_left_shift",    n_vp_left_shift,    {0},                       NO,          p_vp_i_s_2v, NULL, TRUE},
    {"\15vp_polynomial",    n_vp_poly,          {0},                       NO,          p_vp_poly, NULL, FALSE}, 
    {"\15vp_reciprocal",    n_vp_reciprocal,    {0},                       NO,          p_vp_rl2v, NULL, TRUE},
    {"\16add_clock_loop",   n_add_clock_loop,   {0},                       NO,          p_add_clock_loop, NULL, FALSE},
    {"\16add_clock_wait",   n_add_clock_wait,   {0},                       NO,          p_add_clock_wait, NULL, FALSE},
    {"\16add_jump_id_hi",   n_pm_add_jump_id_hi,{0},                       NO,          p_pm_add_jump_id_hi, NULL, FALSE},
    {"\16add_jump_id_lo",   n_pm_add_jump_id_lo,{0},                       NO,          p_pm_add_jump_id_lo, NULL, FALSE},
    {"\16card_base_addr",   n_card_base_addr,   {ST_LONG},                 NO,          p_card_base_addr, NULL, FALSE},
    {"\16clear_timeline",   n_clear_timeline,   {0},                       NO,          p_clear_timeline, NULL, FALSE},
    {"\16complex_divide",   n_complex_divide,   {ST_REAL},                 RES_TYP,     p_complex_divide, NULL, TRUE},
    {"\16disable_alarms",   n_disable_alarms,   {0},                       NO,          p_disable_alarms, NULL, FALSE},
    {"\16evx_breakpoint",   n_evx_bkpt,         {0},                       NO,          p_evx_bkpt, NULL,FALSE},
    {"\16get_test_phase",   n_get_cct_phase,    {ST_INTEGER},              NO,          p_get_cct_phase, NULL, FALSE},
    {"\16hcovicbits_ptc",   n_hcovicb_ptc,      {ST_LIST},                 NO,          p_hcovicb_ptc, NULL, TRUE},
    {"\16open_c_library",   n_open_c_library,   {ST_INTEGER},              NO,          p_open_c_library, NULL, FALSE},
    {"\16pin_connection",   n_pin_connection,   {ST_PIN},                  NO,          p_pin_connection,  NULL, FALSE},
    {"\16pin_instrument",   n_pin_instrument,   {ST_STRING},               NO,          p_pin_instrument, NULL, TRUE},
    {"\16test_head_type",   n_testhead_type,    {ST_STRING},               NO,          p_testhead_type, NULL, FALSE},
    {"\16vp_npolynomial",   n_vp_npoly,         {0},                       NO,          p_vp_npoly, NULL, TRUE}, 
    {"\16vp_rectangular",   n_vp_rectangular,   {0},                       NO,          p_vp_r2v, NULL, TRUE},
    {"\16vp_right_shift",   n_vp_right_shift,   {0},                       NO,          p_vp_i_s_2v, NULL, TRUE},
    {"\16vp_trapezoidal",   n_vp_trapezoidal,   {0},                       NO,          p_vp_r_s_2v, NULL, TRUE},
    {"\17archive_enabled",  n_archive_enabled,  {ST_BOOLEAN},              NO,          p_archive_enabled, NULL, FALSE},
    {"\17close_c_library",  n_close_c_library,  {0},                       NO,          p_close_c_library, NULL, FALSE},
    {"\17complex_to_real",  n_complex_to_real,  {0},                       NO,          p_complex_real_xform, NULL, FALSE},
    {"\17dut_eeprom_read",  n_dut_eeprom_read,  {ST_WORD, &dim1_anysize},NO/*ARR_XFER*/,          p_dut_eeprom_read, NULL, FALSE},
    {"\17expand_segments",  n_expand_segments,  {0},                       NO,          p_expand_segments, NULL, TRUE},
    {"\17format_end_loop",  n_format_end_loop,  {ST_LWORD},                NO,          p_format_end_loop, NULL, FALSE},
    {"\17pin_to_pin_list",  n_pin_list,         {ST_PIN_LIST},             NO,          p_pin_list, NULL, TRUE}, 
    {"\17profiler_marker",  n_prof_marker,      {0},                       NO,          p_prof_marker, NULL, TRUE}, 
    {"\17real_to_complex",  n_real_to_complex,  {0},                       NO,          p_real_complex_xform, NULL, FALSE},
    {"\17vp_phase_unwrap",  n_vp_phase_unwrap,  {0},                       NO,          p_vp_r_s_2v, NULL, TRUE},
    {"\17vp_set_acc_size",  n_vp_set_acc_size,  {ST_BOOLEAN},              NO,          p_vp_set_acc_size, NULL, FALSE},
    {"\17vp_table_lookup",  n_vp_tblk,          {0},                       NO,          p_vp_tblk, NULL, TRUE},
    {"\20complex_multiply", n_complex_multiply, {ST_REAL},                 RES_TYP,     p_complex_multiply, NULL, TRUE},
    {"\20dut_eeprom_write",  n_dut_eeprom_write,  {ST_WORD, &dim1_1},       NO,          p_dut_eeprom_write, NULL, FALSE},
    {"\20end_of_lot_event", n_end_of_lot_event, {ST_LWORD},                 NO,          p_end_of_lot_event, NULL, FALSE},
    {"\20get_active_sites", n_get_active_sites, {ST_LIST},                 NO,          p_get_active_sites, NULL, TRUE},
    {"\20make_hann_window", n_hann_window,      {0},                       NO,          p_make_window,      NULL, TRUE},
    {"\20read_alarm_stats", n_read_alarm_stats, {0},                       NO,          p_read_alarm_stats, NULL, FALSE},
    {"\20tester_simulated", n_tester_simulated, {ST_BOOLEAN},              NO,          p_tester_simulated, NULL, TRUE},
    {"\20vp_read_acc_size", n_vp_read_acc_size, {ST_INTEGER},              NO,          p_vp_read_acc_size, NULL, FALSE},
    {"\20vp_scattered_add", n_vp_scattered_add, {0},                       NO,          p_vp_scatter, NULL, TRUE},
    {"\21report_fault_text", n_report_fault_text, {ST_STRING},             NO,          p_report_fault_text, NULL, FALSE},
    {"\21add_jump_label_hi",
                       n_pm_add_jump_label_hi,  {0},                       NO,          p_pm_add_jump_label_hi, NULL, FALSE},
    {"\21add_jump_label_lo",
                       n_pm_add_jump_label_lo,  {0},                       NO,          p_pm_add_jump_label_lo, NULL, FALSE},
    {"\21archive_dlog_file", n_archive_dlog_file, {ST_BOOLEAN},            NO,          p_archive_dlog_file, NULL, FALSE},
    {"\21format_clock_loop",n_format_clock_loop, {ST_LWORD},               NO,          p_format_clock_loop, NULL, FALSE},
    {"\21format_clock_wait",n_format_clock_wait,{ST_LWORD},                NO,          p_format_clock_wait, NULL, FALSE},
    {"\21generate_triangle",n_dsp_triangle,     {ST_FLOAT, &dim1_anysize}, NO,          p_dsp_triangle,      NULL, TRUE}, 
    {"\21nic_shell_command",n_nic_shell_command,{ST_LWORD},                NO,          p_nic_shell_command, NULL, FALSE},
    {"\21open_alarm_window",n_open_alarm_window,{0},                       NO,          p_open_alarm_window, NULL, FALSE},
    {"\21program_load_path",n_program_load_path,{ST_STRING},               NO,          p_program_load_path, NULL, FALSE},
    {"\21vp_float_to_short",n_vp_float_to_short,{0},                       NO,          p_vp_float_to_short, NULL, TRUE},
    {"\21vp_right_shift_ar",n_vp_right_shift_ar,{0},                       NO,          p_vp_i_s_2v, NULL, TRUE},
    {"\21vp_short_to_float",n_vp_short_to_float,{0},                       NO,          p_vp_short_to_float, NULL, TRUE},
    {"\21digital_use_model",n_digital_use_model,{ST_STRING},               NO,          p_digital_use_model, NULL, FALSE},
    {"\22check_testhead_pwr", 
                             n_check_testhead_pwr,{ST_BOOLEAN},            NO,          p_check_testhead_pwr, NULL, FALSE},
    {"\22close_alarm_window", 
                             n_close_alarm_window,{0},                     NO,          p_close_alarm_window, NULL, FALSE},
    {"\22end_of_wafer_event", n_end_of_wafer_event, {ST_LWORD},             NO,          p_end_of_wafer_event, NULL, FALSE},
    {"\22get_tag_array_keep",n_get_tag_array_keep,{0},                     NO,          p_get_tag_array_keep, NULL, TRUE},
    {"\22halt_on_math_error",n_halt_on_math_error,{0},                     NO,          p_halt_on_math_error, NULL, FALSE},
    {"\22user_instrument_id",n_user_instrument_id,{ST_INTEGER},            NO,          p_user_instrument_id, NULL, FALSE},
    {"\22vp_double_to_float",n_vp_double_to_float,{0},                     NO,          p_vp_double_to_float, NULL, TRUE},
    {"\22vp_float_to_double",n_vp_float_to_double,{0},                     NO,          p_vp_float_to_double, NULL, TRUE},
    {"\23inventory_all_chans",n_all_chans,      {ST_SET},                  NO,          p_all_chans, NULL, FALSE},
    {"\23make_hamming_window",n_hamming_window, {0},                       NO,          p_make_window,         NULL, TRUE},
    {"\23math_error_occurred",n_math_error_occurred,{ST_LWORD},            NO,          p_math_error_occurred, NULL, TRUE},
    {"\23user_instrument_ptc",
                        n_user_instrument_ptc,  {ST_LIST},                 NO,          p_user_instrument_ptc, NULL, TRUE},
    {"\23vp_float_to_integer",
                        n_vp_float_to_integer,  {0},                       NO,          p_vp_float_to_integer, NULL, TRUE},
    {"\23vp_integer_to_float",
                       n_vp_integer_to_float,   {0},                       NO,          p_vp_integer_to_float, NULL, TRUE},
    {"\23vp_phase_unwrap_rad",  
                       n_vp_phase_unwrap_rad,   {0},                       NO,          p_vp_r_s_2v, NULL, TRUE},
    {"\24make_bartlett_window",   n_bartlett_window,      {0},             NO,          p_make_window,  NULL, TRUE},
    {"\24make_blackman_window",   n_blackman_window,      {0},             NO,          p_make_window,  NULL, TRUE},
    {"\24restricted_board_mfg",   
                                  n_restricted_board_mfg,   {ST_LIST},     NO,          p_restricted_board_mfg, NULL, FALSE},
    {"\24restricted_board_rev",
                       n_restricted_board_rev,  {ST_STRING},               NO,          p_restricted_board_rev, NULL, FALSE},
    {"\24restricted_board_var",    
                       n_restricted_board_var,  {ST_WORD},                 NO,          p_restricted_board_var, NULL, FALSE},
    {"\24vp_fraction_to_float",
                        n_vp_fraction_to_float, {0},                       NO,          p_vp_fraction_to_float, NULL, TRUE},
    {"\24vp_float_to_fraction",
                        n_vp_float_to_fraction, {0},                       NO,          p_vp_float_to_fraction, NULL, TRUE},
    {"\25add_end_loop_clock_hi",
                            n_add_end_clock_loop_hi,{0},                   NO,          p_add_end_clock_loop_hi, NULL, FALSE},
    {"\25add_end_loop_clock_lo",
                            n_add_end_clock_loop_lo,{0},                   NO,          p_add_end_clock_loop_lo, NULL, FALSE},
    {"\25create_digrf3g_header",
                             n_generate_digrf_header_word,  {ST_WORD},    NO,          p_generate_digrf_header_word, NULL, FALSE},
    {"\25format_end_clock_loop",
                       n_format_end_clock_loop,  {ST_LWORD},               NO,          p_format_end_clock_loop, NULL, FALSE},
    {"\25inq_virtual_inventory",
                       n_inq_virtual_inventory,  {ST_BOOLEAN},             NO,          p_inq_virtual_inventory, NULL, FALSE},
    {"\25is_background_enabled",
                       n_is_background_enabled,  {ST_BOOLEAN},             NO,          p_is_background_enabled, NULL, TRUE},
    {"\25make_rosenfeld_window",
                       n_rosenfeld_window,       {0},                      NO,          p_make_window,           NULL, TRUE},
    {"\25restricted_board_name",
                       n_restricted_board_name,  {ST_STRING},              NO,          p_restricted_board_name, NULL, FALSE},
    {"\25restricted_board_part",  
                       n_restricted_board_part,   {ST_WORD},               NO,          p_restricted_board_part, NULL, FALSE},
    {"\25restricted_board_slot",   
                       n_restricted_board_slot,   {ST_WORD},               NO,          p_restricted_board_slot, NULL, FALSE},
    {"\25set_virtual_inventory",
                       n_set_virtual_inventory,  {0},                      NO,          p_set_virtual_inventory, NULL, FALSE},
    {"\26get_c_library_function",  
                       n_get_c_library_function,  {ST_INTEGER},            NO,          p_get_c_library_function, NULL, FALSE},
    {"\26restricted_board_crate",  
                       n_restricted_board_crate, {ST_WORD},                NO,          p_restricted_board_crate, NULL, FALSE},
    {"\27dut_eeprom_write_header",  n_dut_eeprom_write_header,  {ST_WORD, &dim1_1},       NO,          p_dut_eeprom_write_header, NULL, FALSE},
    {"\27restricted_board_eeprom", 
                             n_restricted_board_eeprom,{ST_WORD, &dim1_16},NO,          p_restricted_board_eeprom, NULL, FALSE},
    {"\27restricted_board_filter",
                       n_restricted_board_filter,  {ST_STRING},            NO,          p_restricted_board_filter, NULL, FALSE},
    {"\27restricted_board_serial", 
                             n_restricted_board_serial, {ST_STRING},       NO,          p_restricted_board_serial, NULL, FALSE},
    {"\30check_socket_adapter_pwr",
                             n_check_socket_adapter_pwr,  {ST_BOOLEAN},    NO,          p_check_socket_adapter_pwr, NULL, FALSE},
    {"\30restricted_select_boards",
                             n_restricted_select_boards,{ST_LIST},         NO,          p_restricted_select_boards, NULL, FALSE},
    {"\31get_boolean_passing_sites",n_get_b_passing_sites,{ST_BOOLEAN, &dim_multisite},                 NO,          p_get_b_passing_sites, NULL, FALSE},
    {"\32restricted_board_base_addr",
                             n_restricted_board_base_addr,  {ST_LWORD},    NO,          p_restricted_board_base_addr, NULL, FALSE},
    {"\32restricted_get_tm_baseline",
                             n_get_tm_baseline,  {ST_WORD},                NO,          p_get_tm_baseline, NULL, FALSE},
    {"\32wait_for_nic_shell_command",
                             n_wait_for_nic_shell_command,  {ST_LWORD},    NO,          p_wait_for_nic_shell_command, NULL, FALSE},
    {"\33make_blackman_3_term_window",
                       n_blackman_3term_window,       {0},                 NO,          p_make_window,                NULL, TRUE},
    {"\33make_blackman_harris_window",
                       n_blackman_harris_window,      {0},                 NO,          p_make_window,                NULL, TRUE},
    {"\34ltx_internal_use_only_dmpstk",     n_ltx_dmpstk,            {0},    NO,          p_ltx_dmpstk, NULL, FALSE},
    {"\34ltx_internal_use_only_is_mem",     n_ltx_is_mem,   {ST_BOOLEAN},    NO,          p_ltx_is_mem, NULL, FALSE},
    {"\34ltx_internal_use_only_setdbg",     n_ltx_setdbg,            {0},    NO,          p_ltx_setdbg, NULL, FALSE},
    {"\35ltx_internal_use_only_set_adr",    n_ltx_set_adr,           {0},    NO,          p_ltx_set_adr, NULL, FALSE},
    {"\36ltx_internal_use_only_read_adr",   n_ltx_read_adr,    {ST_WORD},    NO,          p_ltx_read_adr, NULL, FALSE},
    {"\36restricted_disable_tm_baseline",   n_disable_tm_baseline,   {0},    NO,          p_disable_tm_baseline, NULL, FALSE}, 
    {"\37ltx_internal_use_only_log_event",    
                             n_archive_log_event,              {ST_LWORD},   NO,          p_archive_log_event, NULL, FALSE},
    {"\37ltx_internal_use_only_set_l_adr",  n_ltx_set_l_adr,          {0},   NO,          p_ltx_set_l_adr, NULL, FALSE},
    {"\40ltx_internal_use_only_read_l_adr", n_ltx_read_l_adr,  {ST_LWORD},   NO,          p_ltx_read_l_adr, NULL, FALSE},          

    };



EXPORT COUNT nprocs = (sizeof (proc_tab) / sizeof (FUNC_DESCR)); 
 
/*-p- 
 *      Some built-in procedures and functions have a more 
 *      complex syntax than can be handled by the above table. 
 *      These routines are placed in the special proc table 
 *      that contains a pointer to the routine that will parse 
 *      them.  
 *
 *      Fields:
 *                  TEXT*  name          - proc name (1st char contains name length)
 *         SPEC_PROC_FUNC  function_ptr  - pointer to special proc function
 *
 *                   BOOL  background    - indicates whether or not the function may
 *                                         be executed in the background
 */ 
 
EXPORT SPEC_PROC spec_proc_tab [] = { 
    {"\02ln",                              (SPEC_PROC_FUNC)  cadence_ln,    TRUE},
    {"\03abs",                             (SPEC_PROC_FUNC)  cadence_abs,   TRUE},
    {"\03acs",                             (SPEC_PROC_FUNC)  cadence_acs,   TRUE},
    {"\03asn",                             (SPEC_PROC_FUNC)  cadence_asn,   TRUE},
    {"\03atn",                             (SPEC_PROC_FUNC)  cadence_atn,   TRUE},
    {"\03cos",                             (SPEC_PROC_FUNC)  cadence_cos,   TRUE},
    {"\03deg",                             (SPEC_PROC_FUNC)  cadence_deg,   TRUE},
    {"\03dft",                             (SPEC_PROC_FUNC)  dft,           TRUE},
    {"\03exp",                             (SPEC_PROC_FUNC)  cadence_exp,   TRUE},
    {"\03fft",                             (SPEC_PROC_FUNC)  fft,           TRUE},
    {"\03log",                             (SPEC_PROC_FUNC)  cadence_log,   TRUE},
    {"\03max",                             (SPEC_PROC_FUNC)  cadence_max,   TRUE},
    {"\03min",                             (SPEC_PROC_FUNC)  cadence_min,   TRUE},
    {"\03rad",                             (SPEC_PROC_FUNC)  cadence_rad,   TRUE},
    {"\03sgn",                             (SPEC_PROC_FUNC)  cadence_sgn,   TRUE},
    {"\03sin",                             (SPEC_PROC_FUNC)  cadence_sin,   TRUE},
    {"\03sqr",                             (SPEC_PROC_FUNC)  cadence_sqr,   TRUE},
    {"\03tan",                             (SPEC_PROC_FUNC)  cadence_tan,   TRUE},
    {"\04atn2",                            (SPEC_PROC_FUNC)  cadence_atn2,  TRUE},
    {"\04open",                            (SPEC_PROC_FUNC)  p_open,        TRUE},
    {"\04read",                            (SPEC_PROC_FUNC)  p_read,        TRUE},
    {"\05aread",                           (SPEC_PROC_FUNC)  p_aread,       TRUE},
    {"\05chmod",                           (SPEC_PROC_FUNC)  p_chmod,       TRUE},
    {"\05close",                           (SPEC_PROC_FUNC)  p_close,       TRUE},
    {"\05input",                           (SPEC_PROC_FUNC)  p_input,       FALSE},
    {"\05polar",                           (SPEC_PROC_FUNC)  sbif_polar,    TRUE},
    {"\05print",                           (SPEC_PROC_FUNC)  p_print,       TRUE},
    {"\05tally",                           (SPEC_PROC_FUNC)  p_tally,       TRUE},
    {"\05write",                           (SPEC_PROC_FUNC)  p_write,       TRUE},
    {"\06awrite",                          (SPEC_PROC_FUNC)  p_awrite,      TRUE},
    {"\06sinput",                          (SPEC_PROC_FUNC)  sinput,        TRUE},
    {"\06sprint",                          (SPEC_PROC_FUNC)  sprint,        TRUE},
    {"\06weight",                          (SPEC_PROC_FUNC)  p_weight,      TRUE},
    {"\07dimsize",                         (SPEC_PROC_FUNC)  p_dimsize,     TRUE}, 
    {"\07mag_fft",                         (SPEC_PROC_FUNC)  mag_fft,       TRUE},
    {"\07println",                         (SPEC_PROC_FUNC)  p_println,     TRUE},
    {"\07set_arr",                         (SPEC_PROC_FUNC)  set_arr,       FALSE}, 
    {"\07tm_list",                         (SPEC_PROC_FUNC)  p_f_tm_list,   FALSE},
    {"\10decimate",                        (SPEC_PROC_FUNC)  p_decimate,    TRUE},
    {"\10get_expr",                        (SPEC_PROC_FUNC)  p_get_expr,    FALSE},
    {"\10ofdm_evm",                        (SPEC_PROC_FUNC)  p_ofdm_evm,    FALSE},
    {"\10mag_cfft",                        (SPEC_PROC_FUNC)  mag_cfft,      TRUE},
    {"\10read_arr",                        (SPEC_PROC_FUNC)  read_arr,      FALSE},
    {"\10set_expr",                        (SPEC_PROC_FUNC)  p_set_expr,    FALSE},
    {"\10sine_bin",                        (SPEC_PROC_FUNC)  p_sine_bin,    TRUE},
    {"\11flip_bits",                       (SPEC_PROC_FUNC)  p_flip_bits,   TRUE},
    {"\11power_fft",                       (SPEC_PROC_FUNC)  power_fft,     TRUE},
    {"\11transpose",                       (SPEC_PROC_FUNC)  transpose,     TRUE},
    {"\11mask_bits",                       (SPEC_PROC_FUNC)  p_mask_bits,   TRUE},
    {"\11up_sample",                       (SPEC_PROC_FUNC)  p_up_sample,   TRUE},
    {"\12correlated",                      (SPEC_PROC_FUNC)  correlated,    TRUE},
    {"\12fir_filter",                      (SPEC_PROC_FUNC)  fir_filter,    TRUE},
    {"\12iu_present",                      (SPEC_PROC_FUNC)  p_iu_present,  FALSE},
    {"\12ofdm_evm_2",                      (SPEC_PROC_FUNC)  p_ofdm_evm_2,  FALSE},
    {"\12power_cfft",                      (SPEC_PROC_FUNC)  power_cfft,    TRUE},
    {"\13complex_fft",                     (SPEC_PROC_FUNC)  complex_fft,   TRUE},
    {"\13correlation",                     (SPEC_PROC_FUNC)  correlation,   TRUE},
    {"\13find_object",                     (SPEC_PROC_FUNC)  p_find_object, FALSE},
    {"\13inverse_fft",                     (SPEC_PROC_FUNC)  inverse_fft,   TRUE}, 
    {"\13utp_average",                     (SPEC_PROC_FUNC)  p_utp_averaged,     TRUE},
    {"\14calc_eye_ddj",                    (SPEC_PROC_FUNC)  p_calc_eye_ddj, TRUE},
    {"\14char_eye_ddj",                    (SPEC_PROC_FUNC)  p_char_eye_ddj, TRUE},
    {"\14dbm_to_volts",                    (SPEC_PROC_FUNC)  p_dbm_to_volts,     TRUE},
    {"\14log_find_row",                    (SPEC_PROC_FUNC)  p_log_find_row,     TRUE}, 
    {"\14tm_load_file",                    (SPEC_PROC_FUNC)  p_tm_load_file,     FALSE}, 
    {"\14valid_object",                    (SPEC_PROC_FUNC)  p_valid_object,     FALSE},
    {"\14volts_to_dbm",                    (SPEC_PROC_FUNC)  p_volts_to_dbm,     TRUE},
    {"\15awt_read_wave",                   (SPEC_PROC_FUNC)  p_awt_read,         FALSE},
    {"\15dsp_meas_freq",                   (SPEC_PROC_FUNC)  dsp_meas_frequency, TRUE},
    {"\15eval_pin_expr",                   (SPEC_PROC_FUNC)  p_eval_pin_expr,    FALSE},
    {"\15float_to_frac",                   (SPEC_PROC_FUNC)  p_float_to_frac,    TRUE},
    {"\15frac_to_float",                   (SPEC_PROC_FUNC)  p_frac_to_float,    TRUE},
    {"\15get_test_pins",                   (SPEC_PROC_FUNC)  p_get_test_pins,    TRUE},
    {"\15log_read_real",                   (SPEC_PROC_FUNC)  p_log_read_real,    TRUE},
    {"\15log_read_text",                   (SPEC_PROC_FUNC)  p_log_read_text,    TRUE},
    {"\15pick_elements",                   (SPEC_PROC_FUNC)  pick_elements_func, TRUE},
    {"\15pick_segments",                   (SPEC_PROC_FUNC)  pick_segments_func, TRUE},
    {"\15get_scm_chans",                   (SPEC_PROC_FUNC)  p_get_scm_chans,    FALSE},
    {"\16awt_write_wave",                  (SPEC_PROC_FUNC)  p_awt_write,        FALSE},
    {"\16call_c_library",                  (SPEC_PROC_FUNC)  p_call_c_library,   FALSE},
    {"\16double_to_frac",                  (SPEC_PROC_FUNC)  p_double_to_frac,   TRUE},
    {"\16dsp_chan_imbal",                  (SPEC_PROC_FUNC)  dsp_chan_imbalance, TRUE},
    {"\16float_to_lword",                  (SPEC_PROC_FUNC)  p_float_to_lword,   TRUE},
    {"\16frac_to_double",                  (SPEC_PROC_FUNC)  p_frac_to_double,   TRUE},
    {"\16get_expr_slice",                  (SPEC_PROC_FUNC)  p_get_expr_slice,   FALSE},
    {"\16log_write_real",                  (SPEC_PROC_FUNC)  p_log_write_real,   TRUE},
    {"\16log_write_text",                  (SPEC_PROC_FUNC)  p_log_write_text,   TRUE},
    {"\16output_summary",                  (SPEC_PROC_FUNC)  evx_exec_output_summary,   FALSE},
    {"\16sine_frequency",                  (SPEC_PROC_FUNC)  p_sine_frequency,   TRUE},
    {"\17average_every_n",                 (SPEC_PROC_FUNC)  p_average_every_n,  TRUE},
    {"\17correlated_open",                 (SPEC_PROC_FUNC)  correlated_open,    TRUE},
    {"\17db_to_mag_ratio",                 (SPEC_PROC_FUNC)  p_db_to_mag_ratio,  TRUE},
    {"\17double_to_lword",                 (SPEC_PROC_FUNC)  p_double_to_lword,  TRUE},
    {"\17fir_filter_open",                 (SPEC_PROC_FUNC)  fir_filter_open,    TRUE},
    {"\17get_hw_baseline",                 (SPEC_PROC_FUNC)  p_get_hw_baseline,  FALSE},
    {"\17log_find_column",                 (SPEC_PROC_FUNC)  p_log_find_column,  TRUE},
    {"\17log_param_error",                 (SPEC_PROC_FUNC)  p_log_param_error,  TRUE},
    {"\17mag_ratio_to_db",                 (SPEC_PROC_FUNC)  p_mag_ratio_to_db,  TRUE},
    {"\17running_average",                 (SPEC_PROC_FUNC)  p_running_average,  TRUE},
    {"\20eval_double_expr",                (SPEC_PROC_FUNC)  p_eval_double_expr, FALSE},   
    {"\20log_read_integer",                (SPEC_PROC_FUNC)  p_log_read_integer, TRUE},
    {"\20ltx_open_calfile",                (SPEC_PROC_FUNC)  p_ltx_open_calfile, FALSE},
    {"\20phase_noise_calc",                (SPEC_PROC_FUNC)  p_phase_noise,      TRUE},
    {"\21calc_total_jitter",               (SPEC_PROC_FUNC)  p_calc_tj_ber,      TRUE},
    {"\21convert_multisite",               (SPEC_PROC_FUNC)  p_convert_multisite,  TRUE},
    {"\21db_to_power_ratio",               (SPEC_PROC_FUNC)  p_db_to_power_ratio,  TRUE},
    {"\21linear_regression",               (SPEC_PROC_FUNC)  linear_regression,    TRUE},
    {"\21log_write_integer",               (SPEC_PROC_FUNC)  p_log_write_integer,  TRUE},
    {"\21power_ratio_to_db",               (SPEC_PROC_FUNC)  p_power_ratio_to_db,  TRUE},
    {"\22calc_random_jitter",              (SPEC_PROC_FUNC)  p_calc_rand_jit,      TRUE},
    {"\22cartesian_to_polar",              (SPEC_PROC_FUNC)  cartesian_to_polar,   TRUE},
    {"\22char_random_jitter",              (SPEC_PROC_FUNC)  p_char_rand_jit,      TRUE},
    {"\22eval_pin_list_expr",              (SPEC_PROC_FUNC)  p_eval_pin_list_expr, FALSE},
    {"\22float_to_word_frac",              (SPEC_PROC_FUNC)  p_float_to_word_frac, TRUE},
    {"\22get_socket_adapter",              (SPEC_PROC_FUNC)  p_get_socket_adapter, FALSE},
    {"\22polar_to_cartesian",              (SPEC_PROC_FUNC)  polar_to_cartesian,   TRUE},    
    {"\22settling_time_calc",              (SPEC_PROC_FUNC)  p_settling_time_calc, TRUE},
    {"\23calc_subrate_jitter",             (SPEC_PROC_FUNC)  p_calc_subrate_jit, TRUE},
    {"\23calc_wave_ac_params",             (SPEC_PROC_FUNC)  p_calc_wave_ac_params, TRUE},
    {"\23char_wave_ac_params",             (SPEC_PROC_FUNC)  p_char_wave_ac_params, TRUE},
    {"\23demodulation_80211b",             (SPEC_PROC_FUNC)  demodulation_80211b,  TRUE},
    {"\23double_to_word_frac",             (SPEC_PROC_FUNC)  p_double_to_word_frac,   TRUE},
    {"\23eval_pin_group_expr",             (SPEC_PROC_FUNC)  p_eval_pin_group_expr,   FALSE},
    {"\23float_to_lword_frac",             (SPEC_PROC_FUNC)  p_float_to_lword_frac,   TRUE},
    {"\23inverse_complex_fft",             (SPEC_PROC_FUNC)  inverse_complex_fft,     TRUE}, 
    {"\23ltx_write_calfactor",             (SPEC_PROC_FUNC)  p_ltx_write_calfactor,   FALSE},
    {"\24calc_eye_ddj_with_eq",            (SPEC_PROC_FUNC)  p_calc_eq_eye_ddj, TRUE},
    {"\24calc_jitter_spectrum",            (SPEC_PROC_FUNC)  p_calc_jit_spectrm,      TRUE},
    {"\24call_c_library_qsafe",            (SPEC_PROC_FUNC)  p_call_c_library_qsafe,  TRUE},
    {"\24char_eye_ddj_with_eq",            (SPEC_PROC_FUNC)  p_char_eq_eye_ddj, TRUE},
    {"\24char_jitter_spectrum",            (SPEC_PROC_FUNC)  p_char_jit_spectrm, TRUE},
    {"\24double_to_lword_frac",            (SPEC_PROC_FUNC)  p_double_to_lword_frac,  TRUE},
    {"\24is_calfactor_present",            (SPEC_PROC_FUNC)  p_is_calfactor_present,  FALSE},
    {"\24ltx_get_cal_age_days",            (SPEC_PROC_FUNC)  p_ltx_get_cal_age_days,  FALSE},
    {"\25adc_best_fit_analysis",           (SPEC_PROC_FUNC)  p_adc_best_fit_analysis, TRUE},
    {"\25adc_endpoint_analysis",           (SPEC_PROC_FUNC)  p_adc_endpoint_analysis, TRUE},
    {"\25call_c_library_handle",           (SPEC_PROC_FUNC)  p_call_c_library_handle,   FALSE},
    {"\25dac_best_fit_analysis",           (SPEC_PROC_FUNC)  p_dac_best_fit_analysis, TRUE},
    {"\25dac_endpoint_analysis",           (SPEC_PROC_FUNC)  p_dac_endpoint_analysis, TRUE},
    {"\25ltx_add_cal_inventory",           (SPEC_PROC_FUNC)  p_ltx_add_cal_inventory, FALSE},
    {"\25ltx_get_user_calspecs",           (SPEC_PROC_FUNC)  p_ltx_get_user_calspecs, FALSE},
    {"\25pack_words_into_lword",           (SPEC_PROC_FUNC)  pack_words_into_lword,   TRUE},
    {"\25restricted_get_boards",           (SPEC_PROC_FUNC)  p_restricted_get_boards,  FALSE},
    {"\26adc_end_point_analysis",          (SPEC_PROC_FUNC)  p_adc_endpoint_analysis,  TRUE},
    {"\26dac_end_point_analysis",          (SPEC_PROC_FUNC)  p_dac_endpoint_analysis,  TRUE},
    {"\26restricted_board_chans",          (SPEC_PROC_FUNC)  p_restricted_board_chans, FALSE},
    {"\26split_lword_into_words",          (SPEC_PROC_FUNC)  split_lword_into_words,   TRUE},
    {"\27get_scm_connected_chans",         (SPEC_PROC_FUNC)  p_get_scm_connected_chans,  FALSE},
    {"\27ltx_get_append_calspecs",         (SPEC_PROC_FUNC)  p_ltx_get_append_calspecs,  FALSE},
    {"\27ltx_get_loaded_calspecs",         (SPEC_PROC_FUNC)  p_ltx_get_loaded_calspecs,  FALSE},
    {"\30ltx_get_calfile_calspecs",        (SPEC_PROC_FUNC)  p_ltx_get_calfile_calspecs, FALSE},
    {"\31create_digrf3g_iq_packets",       (SPEC_PROC_FUNC)  p_create_dig_rf_packets, FALSE},
    {"\33calc_wave_ac_params_with_eq",     (SPEC_PROC_FUNC)  p_calc_eq_wave_ac_params, TRUE},
    {"\33char_wave_ac_params_with_eq",     (SPEC_PROC_FUNC)  p_char_eq_wave_ac_params, TRUE},
    {"\35adc_best_fit_characterization",   (SPEC_PROC_FUNC)  p_adc_best_fit_characterization,   TRUE},
    {"\35adc_endpoint_characterization",   (SPEC_PROC_FUNC)  p_adc_endpoint_characterization,   TRUE},
    {"\35dac_best_fit_characterization",   (SPEC_PROC_FUNC)  p_dac_best_fit_characterization,   TRUE},
    {"\35dac_endpoint_characterization",   (SPEC_PROC_FUNC)  p_dac_endpoint_characterization,   TRUE},
    {"\36adc_end_point_characterization",  (SPEC_PROC_FUNC)  p_adc_endpoint_characterization,   TRUE},
    {"\36dac_end_point_characterization",  (SPEC_PROC_FUNC)  p_dac_endpoint_characterization,   TRUE},
    {"\36ltx_internal_use_only_digrf_iq",  (SPEC_PROC_FUNC)  p_debug_dig_rf_packets, FALSE},
    }; 


EXPORT COUNT nsprocs = (sizeof (spec_proc_tab) / sizeof (SPEC_PROC)); 
/*-h-   SYMBOL *bif_to_sym( bif_number )
 *
 *      COUNT   bif_number;
 *
 *  Returns the symbol for the given BIF number.  This is necessary for all
 *  BIF calls that appear in the DSP56000 extractor.  Currently the only BIF
 *  used is F_LN_DOUBLE.  If this list ever gets to large, a more efficient
 *  mechanism should be used to perform the mapping.
 *
 *  Revision History:
 *      03/09/89    JTM     Added a routine to return the symbol given the
 *                          BIF number.
 * 
 */

SYMBOL *bif_to_sym(COUNT bif_number)
    {                                            
    switch (bif_number) 
        {
        case F_LN_DOUBLE:   return(lookup("ln_DSP_56k"));
        default:    return(NULL);
        }
    }
