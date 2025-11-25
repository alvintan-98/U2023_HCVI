/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1985, LTX Corporation
 */
/*
 * pm_opcodes.h -- opcode definitions for the PaceMaker driver
 * 
 * assumes:
 *          include/global_opcodes.h
 */
/*
 *  Revision History:
 *
 *  02-05-16    phu     Disabled ALIGN_WORD/ALIGN_BYTE macros from struct defs
 *  99-06-09    jlogan  Added  PM_SQA_MODE
 *
 *  98-08-10    cheil   Added PM_SET_REGISTER and PM_READ_REGISTER.
 *  96-09-10    rtp     SPR 7273 add syntax to use pm ext clk and enable pm int clk
 *  03-30-94    alski   Added ALIGN_WORD to structs.
 *  02-13-91    FLB     Added DDS_ILLEGAL so that the compiler would have a guaranteed
 *                          token identifier to help identify illegal parsing paths.
 *  09-21-90    FLB     Added opcode PM_CONFIG_DUT_MUX and structure
 *                          definition PM_DUT_MUX_CONFIG_T.
 *                      Added definition of PM_MAX_STATES to support stored states.
 *  09-19-90    FLB     Deleted duplicate opcodes PM_ST_STATE_SZ, PM_STORE_STATE and
 *                          PM_LOAD_STATE since the generic 'TM' versions are to be
 *                          used.
 *                      Deleted definitions for FIRST_DUT_MUX_OP and MAX_DUT_MUX_OP
 *                          since they are no longer needed.
 *  09-17-90    FLB     Added opcodes PM_CLK_TO_DUT, PM_DIS_CLK_TO_DUT,
 *                          PM_DUT_TO_CLK, PM_DIS_DUT_TO_CLK, FIRST_DUT_MUX_OP and
 *                          MAX_DUT_MUX_OP so that the DUT_MUX driver can be merged 
 *                          with that of the PM.
 *                      Added definition of PM_ALL_HW_DEV, PM_REF_DEV, PM_DUT_DEV, 
 *                          PM_TO_DUT_DEV and PM_FROM_DUT_DEV to help with store and 
 *                          restore states.
 *                      Deleted definitions obsoleted 02-28-90.
 *  04-30-90    FLB     Added opcodes PM_BIDIR_DRIVE and PM_BIDIR_RELEASE along with
 *                          struct typedef PM_BIDIR_DRIVE_T and associated definitions.
 *  04-18-90    FLB     Added definitions for PM_READ_CLK_I and PM_READ_CLKS so 
 *                          that the th_connect_ck can use an action packet
 *                          rather than bit-push logic easily broken by system changes.
 *  04-02-90    FLB     Added definitions for resource bits to help ensure that the
 *                          compiler and the driver agree upon which is which.
 *  03-15-90    FLB     Changed from using PM_OP_BASE to using TM_MAX_GLOBAL_OP per
 *                          standard TMs since if TM_MAX_GLOBAL_OP were to ever be
 *                          changed greater than PM_OP_BASE, problems will occur.
 *                          Changes made should result in the same opcode values for
 *                          all opcodes.  This adds the assumption of
 *                          include/global_opcodes.h prior to this header.
 *                      Deleted definition of PM_OP_BASE, which was 64, since it is no 
 *                          longer needed.  First opcode (PM_RESET) was PM_OP_BASE + 0x02
 *                          changed to TM_MAX_GLOBAL_OP + 3 since TM_MAX_GLOBAL_OP is 63.
 *                      Changed definition of PM_EOP from 0x01 to TM_EOAP so that it
 *                          will track with all other TMs automatically.
 *  02-28-90    FLB     OBSOLETED temporary opcodes not used anymore.
 *                      Added comments indicating function to be called for each
 *                          opcode so that the dispatch table can be built in a 
 *                          manner similar to that of the external TMs.
 *                          Piping
 *                          chpat -o "#define {PM_[~ ]*} *PM_OP_BASE + {0x[0-9a-fA-F]*}" "@2 @1" <include/pm_opcodes.h
 *                          into
 *                          /user/tools/com/bld_ftab -os max_global_opcode pm_illop VOID DTAB pm_disp_tab include/ltx_std.h include/pm_defs.h
 *                          fails because the tool assumes decimal and PM_OP_BASE
 *                          is not the same as TM_MAX_GLOBAL_OP.  These problems will
 *                          be solved at a later date, pm_disp_tab.c will continue
 *                          to be used for now.
 *  ??-??-??    ???     Original code.
 */

#include "include/head_util.h"

#define PM_MAX_STATES   200

/*  opcodes                   
 */                     
#define PM_EOP             TM_EOAP

#define PM_ALLOT_HW        TM_MAX_GLOBAL_OP +  1        /* pm_allot_hw  */
#define PM_CONFIG_DUT_MUX  TM_MAX_GLOBAL_OP +  2        /* pm_dut_mux_config */
#define PM_RESET           TM_MAX_GLOBAL_OP +  3        /* pm_init      */
#define PM_SET             TM_MAX_GLOBAL_OP +  4        /* pm_set       */
#define PM_ENABLE          TM_MAX_GLOBAL_OP +  5        /* pm_enable    */
#define PM_DISABLE         TM_MAX_GLOBAL_OP +  6        /* pm_disable   */
#define PM_CONNECT         TM_MAX_GLOBAL_OP +  7        /* pm_connect   */
#define PM_START_LINE      TM_MAX_GLOBAL_OP +  8        /* pm_l_start   */
#define PM_START_GATE      TM_MAX_GLOBAL_OP +  9        /* pm_g_start   */
#define PM_STOP            TM_MAX_GLOBAL_OP + 10        /* pm_clk_stop  */
#define PM_READ_CLKS       TM_MAX_GLOBAL_OP + 11        /* pm_clk_read  */
#define PM_STATUS          TM_MAX_GLOBAL_OP + 12        /* pm_status    */
#define PM_DIAGNOSTICS     TM_MAX_GLOBAL_OP + 13        /* pm_diag      */

#define PM_BIDIR_DRIVE     TM_MAX_GLOBAL_OP + 14        /* pm_bidir_drive */
#define PM_BIDIR_RELEASE   TM_MAX_GLOBAL_OP + 15        /* pm_bidir_relse */

#define PM_CLK_TO_DUT      TM_MAX_GLOBAL_OP + 16        /* pm_mux_con_to_dut */
#define PM_DIS_CLK_TO_DUT  TM_MAX_GLOBAL_OP + 17        /* pm_mux_dis_fm_dut */
#define PM_DUT_TO_CLK      TM_MAX_GLOBAL_OP + 18        /* pm_dut_con_to_mux */
#define PM_DIS_DUT_TO_CLK  TM_MAX_GLOBAL_OP + 19        /* pm_dut_dis_fm_mux */

#define PM_SET_I           TM_MAX_GLOBAL_OP + 20        /* pm_i_set     */
#define PM_ENABLE_I        TM_MAX_GLOBAL_OP + 21        /* pm_i_enable  */
#define PM_DISABLE_I       TM_MAX_GLOBAL_OP + 22        /* pm_i_disable */
#define PM_CONNECT_I       TM_MAX_GLOBAL_OP + 23        /* pm_i_conn    */
#define PM_START_LINE_I    TM_MAX_GLOBAL_OP + 24        /* pm_il_start  */
#define PM_START_GATE_I    TM_MAX_GLOBAL_OP + 25        /* pm_ig_start  */
#define PM_STOP_I          TM_MAX_GLOBAL_OP + 26        /* pm_iclk_stop */

#define PM_READ_CLK_I      TM_MAX_GLOBAL_OP + 27        /* pm_iclk_read */

                        /* TM_MAX_GLOBAL_OP + 28 */     /* pm_status    */
#define PM_SQA_MODE        TM_MAX_GLOBAL_OP + 29        /* pm_sqa_mode   */
                        /* TM_MAX_GLOBAL_OP + 30 */     /* pm_illop     */
#define PM_SET_REGISTER    TM_MAX_GLOBAL_OP + 31        /* pm_set_register */
#define PM_READ_REGISTER   TM_MAX_GLOBAL_OP + 32        /* pm_set_register */

    /* EVENT SEQUENCER FUNCTIONS */  

#define PM_RESET_ES        TM_MAX_GLOBAL_OP + 33        /* pm_es_init   */
#define PM_LOAD_SEQ        TM_MAX_GLOBAL_OP + 34        /* pm_ld_seq    */
#define PM_START_ES        TM_MAX_GLOBAL_OP + 35        /* pm_es_start  */
#define PM_WAIT_SEQ        TM_MAX_GLOBAL_OP + 36        /* pm_wait      */
#define PM_ABORT_ES        TM_MAX_GLOBAL_OP + 37        /* pm_es_abort  */
#define PM_EVENT_GEN       TM_MAX_GLOBAL_OP + 38        /* pm_gen_evt   */
#define PM_REST_DIS        TM_MAX_GLOBAL_OP + 39        /* pm_dis_rest  */

                        /* TM_MAX_GLOBAL_OP + 40 */     /* pm_illop     */
                        /* TM_MAX_GLOBAL_OP + 41 */     /* pm_illop     */
                        /* TM_MAX_GLOBAL_OP + 42 */     /* pm_illop     */
                        /* TM_MAX_GLOBAL_OP + 43 */     /* pm_illop     */
                        /* TM_MAX_GLOBAL_OP + 44 */     /* pm_illop     */
                        /* TM_MAX_GLOBAL_OP + 45 */     /* pm_illop     */
                        /* TM_MAX_GLOBAL_OP + 46 */     /* pm_illop     */
                        /* TM_MAX_GLOBAL_OP + 47 */     /* pm_illop     */
                        /* TM_MAX_GLOBAL_OP + 48 */     /* pm_illop     */
 
   /* EVENT RAM FUNCTIONS */

#define PM_INTERRUPT       TM_MAX_GLOBAL_OP + 49        /* pm_int_tc    */
#define PM_DISABLE_EVENT   TM_MAX_GLOBAL_OP + 50        /* pm_ds_evt    */
#define PM_ENABLE_EVENT    TM_MAX_GLOBAL_OP + 51        /* pm_en_evt    */
#define PM_CLEAR_EVENTS    TM_MAX_GLOBAL_OP + 52        /* pm_all_clr   */
#define PM_CLEAR_EVT_LIST  TM_MAX_GLOBAL_OP + 53        /* pm_evs_clr   */
#define PM_CLEAR_EVT_INT   TM_MAX_GLOBAL_OP + 54        /* pm_ev_clr    */

    /* PLL FUNCTIONS */

#define PM_PLL_LOCK        TM_MAX_GLOBAL_OP + 55        /* pm_illop     */
#define PM_PLL_STOP        TM_MAX_GLOBAL_OP + 56        /* pm_illop     */

#define PM_CONN_CLOCK_REF  TM_MAX_GLOBAL_OP + 57        /* pm_cl_g_ref  */
#define PM_CONN_DDS_REF    TM_MAX_GLOBAL_OP + 58        /* pm_dds_ref   */
#define PM_CONN_PLL_REF    TM_MAX_GLOBAL_OP + 59        /* pm_pll_ref   */
#define PM_SET_DDS_FREQ    TM_MAX_GLOBAL_OP + 60        /* pm_set_freq  */
#define PM_PLL_RATIO       TM_MAX_GLOBAL_OP + 61        /* pm_pll_rat   */
#define PM_START_PLL_DDS   TM_MAX_GLOBAL_OP + 62        /* pm_start_g   */
#define PM_STOP_PLL_DDS    TM_MAX_GLOBAL_OP + 63        /* pm_stop_g    */
#define PM_ENABLE_OUTPUT   TM_MAX_GLOBAL_OP + 64        /* pm_en_out    */
#define PM_DISABLE_OUTPUT  TM_MAX_GLOBAL_OP + 65        /* pm_dis_out   */
#define PM_MEAS_COUNT_ON   TM_MAX_GLOBAL_OP + 66        /* pm_meas      */
#define PM_WAIT_COUNT      TM_MAX_GLOBAL_OP + 67        /* pm_illop     *//* wait_count */
#define PM_READ_COUNT      TM_MAX_GLOBAL_OP + 68        /* pm_illop     *//* read_count */

    /* ALARM FUNCTIONS */

#define PM_ALARM_EN        TM_MAX_GLOBAL_OP + 69        /* pm_illop     */
#define PM_ALARM_DIS       TM_MAX_GLOBAL_OP + 70        /* pm_illop     */
#define PM_CLEAR_ALARM     TM_MAX_GLOBAL_OP + 71        /* pm_illop     */
#define PM_READ_ALARM      TM_MAX_GLOBAL_OP + 72        /* pm_illop     */

    /* VXTRIG FUNCTIONS */

#define PM_CON_VXTRIG_TO_CLK TM_MAX_GLOBAL_OP + 73      /* pm_vxtrig_con_to_clk */
#define PM_DIS_VXTRIG_FM_CLK TM_MAX_GLOBAL_OP + 74      /* pm_vxtrig_dis_fm_clk */

#define PM_MAX_OPCODE      TM_MAX_GLOBAL_OP + 74

/* opcode structures
 */

//some structure has double in it, WORD pack it


typedef struct 
    {       
    WORD  set_sz ;
    WORD  to_line ;
    WORD  edge ;
    WORD  from_line ;
    WORD  line_no ;
    WORD  div_val ;
    WORD  init_val ;
    WORD  gate ;
    } CON_CMD;     



 typedef struct 
    {
    WORD  to_line ;
    WORD  edge ;
    WORD  from_line ;
    WORD  line_no ;
    WORD  div_val ;
    WORD  init_val ;
    WORD  gate ;
    } CON_I_CMD;     



 typedef struct
    {            
    WORD  set_sz ;
    WORD  lines ;
    WORD  state ;
    } SET_CMD;



typedef struct
    {            
    WORD set_sz ;
    WORD lines ;
    } GEN_CMD;                 



typedef struct
    {
    LWORD id ALIGN_WORD;
    FLOAT time ALIGN_WORD;
    OLD_BOOL  cont ALIGN_WORD;
    OLD_BOOL  restart ALIGN_WORD;  /*yur*/
    } START_ES_CMD;

    

typedef struct 
    {           
    WORD  set_sz ;
    WORD  lines ;
    WORD  pipeline ;
    WORD  start_from ;
    WORD  start_number ;
    WORD  stop_from ;
    WORD  stop_number ;
    } START_CMD;  



typedef struct 
    {           
    WORD  line ;
    WORD  pipeline ;
    WORD  start_from ;
    WORD  start_number ;
    WORD  stop_from ;
    WORD  stop_number ;
    } START_I_CMD;  



typedef struct
    {
    WORD event_no ;
    } EVENT_CMD;  



typedef struct         /*yury*/
    {                   
    WORD  clock_ref ;
    } PM_CL_G_REF_CMD;



typedef struct         /*yury*/
    {
    WORD dds_ref ;
    } PM_DDS_REF_CMD; 



typedef struct         /*yury*/
    {
    WORD pll_ref ;
    WORD line_no ;
    } PM_PLL_REF_CMD;  


/*typedef struct       
    {
    WORD    dds_no ALIGN_WORD;
    FLOAT   freq ALIGN_WORD;
    WORD    phase ALIGN_WORD;
    WORD    event_no ALIGN_WORD;
    } PM_SET_DDS_CMD; */ 

/* typedef struct       
    {
    OLD_BOOL second_dds ALIGN_WORD;
    WORD first_dds_no ALIGN_WORD;
    WORD data_type1 ALIGN_WORD;
    DOUBLE data1 ALIGN_WORD;
    WORD times_over1 ALIGN_WORD;
    WORD phase1 ALIGN_WORD;
    WORD data_type2 ALIGN_WORD;
    DOUBLE data2 ALIGN_WORD;
    WORD times_over2 ALIGN_WORD;
    WORD phase2 ALIGN_WORD;
    WORD event_no ALIGN_WORD;
    } PM_SET_DDS_CMD;*/


typedef struct
    {
    WORD    first_dds_no ALIGN_WORD;
    DOUBLE  data1 ALIGN_WORD;
    WORD    data_type1 ALIGN_WORD;
    WORD    times_over1 ALIGN_WORD;
    WORD    phase1 ALIGN_WORD;
    WORD    second_dds ALIGN_WORD;
    DOUBLE  data2 ALIGN_WORD;
    WORD    data_type2 ALIGN_WORD;
    WORD    times_over2 ALIGN_WORD;
    WORD    phase2 ALIGN_WORD;
    WORD    event_no ALIGN_WORD;
    } PM_SET_DDS_CMD;



typedef struct         /*yury*/
    {
    WORD mul ;
    WORD div ;
    WORD event_no ;
    } PM_PLL_RATIO_CMD; 



typedef struct        /*yury*/
    {
    WORD clock_type ;
    WORD event_no ;
    } PM_PLL_START_STOP_CMD; 



typedef struct
    {
    WORD clock_type ;
    } PM_PLL_EN_DIS_CMD; 



typedef struct
    {
    WORD clock_type ;
    WORD line_no ;
    LWORD fgate ; 
 /* WORD  read;    should be 0(if not read) or 1(if read) */
    WORD result_type;
    FLOAT timeout ALIGN_WORD;
    } PM_PLL_MEAS_CMD;    



typedef struct
    {
    FLOAT timeout ALIGN_WORD;
    } PM_PLL_WAIT_CMD;  



typedef struct
    {
    WORD result_type ;
    } PM_PLL_READ_CMD;  



typedef struct
    {
    WORD table_id ;
    } PM_STATUS_CMD;    



/* syntax constants
 */                            
#define PM_RISING             0
#define PM_FALLING            1
                               
#define PM_RTC_A              0
#define PM_EXT_CLK           15

#define PM_PIPELINE           0
#define PM_NON_PIPELINE       1 

#define PM_COMPUTER           0
#define PM_NO_STOP            0

#define PM_CLK                1
#define PM_EVENT              2

#define PM_LOW                0
#define PM_HIGH               1 

#define PM_DBG_SS             1
#define PM_DBG_BRK            2
#define PM_CNT_NO_ARG         3
                               
/*
 *  These definitions must be mutually exclusive.  DAW
 */

#define PM_ALL_HW_DEV         0  /* used for TM_[RE]STORE_STATE (must be 0) */
#define PM_INTERNAL           1  /*yury*/   
#define PM_EXTERNAL           2  /*yury*/ 
#define PM_MASTER_CLOCK       3  /*yury*/ 
#define PM_PLL_DEV            4
#define PM_DDS1_DEV           5
#define PM_DDS2_DEV           6
#define PM_DDS_DEV            7
#define PM_PLL_REF_DEV        8
#define PM_LINE_DEV           9
#define PM_REF_DEV           10  /* used by store & load states */
#define PM_DUT_DEV           11  /* used by store & load states */
#define PM_TO_DUT_DEV        12  /* used by store & load states */
#define PM_FROM_DUT_DEV      13  /* used by store & load states */
#define PM_EXTERNAL_EN_INTERNAL 14    /* rtp */


#define PM_DDS_CL_G_REF       1  /*yury*/ 
#define PM_DDS_PLL_REF        2  /*yury*/

#define PM_PLL_CL_G_REF       2  /*yury*/
#define PM_PLL_CLK_LINE       1  /*yury*/

#define MIN_LINE_NO           1  /*yury*/
#define MAX_LINE_NO           8  /*yury*/

#define MUL_MIN               500   /*yury*/
#define MUL_MAX               1667  /*yury*/
#define DIV_MIN               1     /*yury*/
#define DIV_MAX               1667   /*yury*/
#define DDS_FREQ_LOW          1000.0  /*yury*/
#define DDS_FREQ_HIGH         20.1e6 /*yury*/


#define PM_COUNT_INTO         1
#define PM_FREQ_INTO          2
#define PM_MEAS_NOWAIT        3

#define PM_COS_OUT            1   
#define SEC_DDS_IN            1    /*yury*/
#define DDS_FREQ              0    /*yury*/
#define DDS_FREQ_TIMES        2    /*yury*/
#define DDS_PERIOD            1    /*yury*/
#define DDS_PERIOD_OVER       3    /*yury*/
#define DDS_ILLEGAL         0x1bad

/* All the definitions for a resource set are contained in pm_defs.h because they
 * must be shared with other include files.  Furthermore a complete structure
 * cannot be defined because it is of variable size.
 */

/* Definitions for PM_BIDIR_DRIVE and PM_BIDIR_RELEASE
 */
#define BIDIR_DISCONN_ALL       1
#define BIDIR_REPL_CUR          2
#define BIDIR_REPL_ALL          3
#define BIDIR_NO_DISCONN        4

#define BIDIR_RULE_MASK     0x00F
#define BIDIR_RULE_SIZE         4

#define BIDIR_TMID_R_SHIFT      0
#define BIDIR_CSYS_R_SHIFT      (BIDIR_TMID_R_SHIFT + BIDIR_RULE_SIZE)
#define BIDIR_CSRC_R_SHIFT      (BIDIR_CSYS_R_SHIFT + BIDIR_RULE_SIZE)

#define BIDIR_RULE(tmid_r,csys_r, csrc_r)  \
            ( (((tmid_r) & BIDIR_RULE_MASK) << BIDIR_TMID_R_SHIFT) \
                | (((csys_r) & BIDIR_RULE_MASK) << BIDIR_CSYS_R_SHIFT) \
                | (((csrc_r) & BIDIR_RULE_MASK) << BIDIR_CSRC_R_SHIFT) \
            )

#define GET_BIDIR_TMID_RULE(r)  (((r) >> BIDIR_TMID_R_SHIFT) & BIDIR_RULE_MASK)
#define GET_BIDIR_CSYS_RULE(r)  (((r) >> BIDIR_CSYS_R_SHIFT) & BIDIR_RULE_MASK)
#define GET_BIDIR_CSRC_RULE(r)  (((r) >> BIDIR_CSRC_R_SHIFT) & BIDIR_RULE_MASK)


typedef struct
    {
    WORD    line_set_size ;
    WORD    lines ;
    WORD    conn_rules ;
    WORD    tmid ;
    WORD    conn_sys ;
    WORD    conn_src ;
    } PM_BIDIR_DRIVE_T;



typedef struct
    {
    WORD           *base ALIGN_WORD;
    HEAD_ID_TYPE    head ALIGN_WORD;
    } PM_DUT_MUX_CONFIG_T;



