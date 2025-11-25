/*
 * pm_disp_tab.c    -- PaceMaker driver dispatch table
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 */
/*
 *  Revision History:
 *  99-06-09    jlogan  Added PM_SET_SQA_MODE
 *  98-08-10    cheil   Added PM_SET_REGISTER and PM_READ_REGISTER.
 *  98-03-25    cheil   Adding support for TM_CONFIGURATION.
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *                      Changed pm_disp_tab to a static pm_disp_table and then
 *                          exported pm_disp_tab as a pointer to the table.
 *  10-23-90    AMM     Changed all VOID functions that return values to LWORDs
 *  09-21-90    FLB     Added support for opcodes PM_CONFIG_DUT_MUX
 *                      Replaced use of routine pm_dut_mux with new set of dut_mux
 *                          opcode support routines.
 *                      Added support for STORE and RESTORE states opcodes.
 *  09-17-90    FLB     Added support for opcodes PM_CLK_TO_DUT, PM_DIS_CLK_TO_DUT,
 *                          PM_DUT_TO_CLK, PM_DIS_DUT_TO_CLK, FIRST_DUT_MUX_OP and
 *                          MAX_DUT_MUX_OP so that the DUT_MUX driver can be merged 
 *                          with that of the PM.
 *  08-31-90    FLB     Added use pm_allot_ss so that the data would not confuse the
 *                          dispatcher.
 *  05-09-90    FLB     Added entries for pm_bidir_drive and pm_bidir_release since
 *                          they need to be supported.
 *  04-18-90    FLB     Added entries for pm_clk_read and pm_iclk_read since they need
 *                          to be supported.
 *  03-28-90    FLB     Added entry for pm_allot_mem().
 *  03-22-90    FLB     Added entry for pm_allot_hw().
 *  03-20-90    FLB     Changed opcode PM_RESET to call new routine pm_reset
 *                          rather than routine pm_init since pm_init will clear
 *                          information loaded from the program's environment page.
 *  03-16-90    FLB     Added entry for pm_set_hd().
 *  03-15-90    FLB     Changed from including <ltx_std.h> to "include/ltx_std.h"
 *                          per latest standards.
 *                      Changed from using &<routine name> to just <routine name>
 *                          since the previous method causes warnings indicating
 *                          that the '&' is unnecessary.
 *                      Changed format to have the OPCODE names in comments after
 *                          each table entry to document how each routine is used.
 */
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/head_util.h"      
#include "include/pm_defs.h" 
#include "include/pm_status_page.h" 
#include "include/tc_tm_ss.h"  
#include "include/pm_data.h"

#include "include/ev_force.ph"
#include "include/ev_ram_lib.ph"
#include "include/event_seq_cd.ph"
#include "include/event_seq_lib.ph"
#include "include/pm_bidir.ph"  
#include "include/pm_clk_gen.ph"
#include "include/pm_diag.ph"
#include "include/pm_dut_mux.ph"
#include "include/pm_muxing.ph"
#include "include/pm_ops.ph" 
#include "include/pm_resources.ph"
#include "include/pm_ss_ops.ph"
#include "include/pm_status.ph"
#include "include/pm_disp_tab.ph"


/*-p-*/
static PM_DTAB pm_disp_table[] = 
    {
    /* RESERVED  GLOBAL OPCODES */
        pm_nop,                         /* TM_BAD_OPCODE         0  */
        pm_nop,                         /* TM_EOAP               1  */
        pm_x_cookie,                    /* TM_EXEC_COOKIE        2  */
        pm_nop,                         /* TM_SET_WORD           3  */
        pm_nop,                         /* TM_SET_LWORD          4  */
        pm_nop,                         /* TM_SET_FLOAT          5  */
        pm_nop,                         /* TM_SET_DOUBLE         6  */
        pm_nop,                         /* TM_SET_ARRAY          7  */
        pm_nop,                         /* TM_READ_WORD          8  */
        pm_nop,                         /* TM_READ_LWORD         9  */
        pm_nop,                         /* TM_READ_FLOAT        10  */
        pm_nop,                         /* TM_READ_DOUBLE       11  */
        pm_nop,                         /* TM_READ_ARRAY        12  */
        pm_status,                      /* TM_RPT_STS_BIG       13  */
        pm_nop,                         /* TM_RPT_STS_HUGE      14  */
        pm_nop,                         /* TM_LOAD_CODE         15  */
        pm_nop,                         /* TM_EXEC_CODE         16  */
        pm_nop,                         /* TM_SET_LINE_FREQ     17  */
        pm_nop,                         /* TM_SET_CTRL_NO       18  */
        pm_nop,                         /* TM_ALARM_CLEAR       19  */
        pm_nop,                         /* TM_ALARM_READ        20  */
        pm_nop,                         /* TM_ALARM_ENABLE      21  */
        pm_nop,                         /* TM_ALARM_DISABLE     22  */
        pm_nop,                         /* TM_ALARM_IGNORE      23  */
        pm_nop,                         /* TM_ALARM_UPGRADE     24  */
        pm_nop,                         /* TM_FAULT_DNGRADE     25  */
        pm_nop,                         /* TM_ALARM_SET         26  */
        pm_ev_clr,                      /* TM_EV_CLEAR          27  */
        pm_evs_clr,                     /* TM_EV_LIST_CLEAR     28  */
        pm_nop,                         /* TM_EV_PREPARE_TO     29  */
        pm_i_enable,                    /* TM_PMCLK_ENABLE      30  */
        pm_i_disable,                   /* TM_PMCLK_DISABLE     31  */
        pm_i_set,                       /* TM_PMCLK_DRIVE       32  */
        pm_nop,                         /* TM_PMCLK_RELEASE     33  */
        pm_nop,                         /* TM_PMCLK_CONNECT     34  */
        pm_nop,                         /* TM_PMCLK_DISCONN     35  */
        pm_nop,                         /* TM_MX_CONN_LINE      36  */
        pm_nop,                         /* TM_MX_DSCON_LINE     37  */
        pm_nop,                         /* TM_MX_CONN_PIN       38  */
        pm_nop,                         /* TM_MX_DSCON_PIN      39  */
        pm_nop,                         /* TM_STORE_AP          40  */
        pm_store_state,                 /* TM_STORE_STATE       41  */
        pm_restore_state,               /* TM_RESTORE_STATE     42  */
        pm_nop,                         /* TM_XEQ_STORED_AP     43  */
        pm_set_hd,                      /* TM_SET_ACTIVE_HEAD   44  */
        pm_nop,                         /* TM_ASSIGN_HEAD       45  */
        pm_set_debug,                   /* TM_SET_DEBUG_FLAG    46  */
        pm_allot_ss,                    /* TM_ALLOT_SS          47  */
        pm_allot_mem,                   /* TM_ALLOT_MEM         48  */
        pm_nop,                         /* TM_ALLOT_PINS        49  */
        pm_hw_config,                   /* TM_CONFIGURATION     50  */
                                            /* TM_LAST_GLB_OP     50 */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
        pm_nop,                         /*  */
                                            /* TM_MAX_GLOBAL_OP   63 */
    /* CLOCK FUNCTIONS */
        pm_allot_hw,                    /* PM_ALLOT_HW       (+  1) */
        pm_dut_mux_config,              /* PM_CONFIG_DUT_MUX (+  2) */
        pm_reset,                       /* PM_RESET          (+  3) */
        pm_set,                         /* PM_SET            (+  4) */
        pm_enable,                      /* PM_ENABLE         (+  5) */
        pm_disable,                     /* PM_DISABLE        (+  6) */
        pm_connect,                     /* PM_CONNECT        (+  7) */
        pm_l_start,                     /* PM_START_LINE     (+  8) */
        pm_g_start,                     /* PM_START_GATE     (+  9) */
        pm_clk_stop,                    /* PM_STOP           (+ 10) */
        pm_clk_read,                    /* PM_READ_CLKS      (+ 11) */
        pm_status,                      /* PM_STATUS         (+ 12) */
        pm_diag,                        /* PM_DIAGNOSTICS    (+ 13) */

        pm_bidir_drive,                 /* PM_BIDIR_DRIVE    (+ 14) */
        pm_bidir_release,               /* PM_BIDIR_RELEASE  (+ 15) */

        pm_mux_con_to_dut,              /* PM_CLK_TO_DUT     (+ 16) */
        pm_mux_dis_fm_dut,              /* PM_DIS_CLK_TO_DUT (+ 17) */
        pm_dut_con_to_mux,              /* PM_DUT_TO_CLK     (+ 18) */
        pm_dut_dis_fm_mux,              /* PM_DIS_DUT_TO_CLK (+ 19) */

        pm_i_set,                       /* PM_SET_I          (+ 20) */
        pm_i_enable,                    /* PM_ENABLE_I       (+ 21) */
        pm_i_disable,                   /* PM_DISABLE_I      (+ 22) */
        pm_i_conn,                      /* PM_CONNECT_I      (+ 23) */
        pm_il_start,                    /* PM_START_LINE_I   (+ 24) */
        pm_ig_start,                    /* PM_START_GATE_I   (+ 25) */
        pm_iclk_stop,                   /* PM_STOP_I         (+ 26) */
        pm_iclk_read,                   /* PM_READ_CLK_I     (+ 27) */
        pm_status,                      /*  (+ 28) */
        pm_sqa_mode,                    /* PM_SET_SQA_MODE   (+ 29) */
        pm_illop,                       /*  (+ 30) */
        pm_set_register,                /* PM_SET_REGISTER   (+ 31) */
        pm_read_register,               /* PM_READ_REGISTER  (+ 32) */

      /* EVENT SEQUENCER FUNCTIONS */  
        pm_es_init,                     /* PM_RESET_ES       (+ 33) */
        pm_ld_seq,                      /* PM_LOAD_SEQ       (+ 34) */
        pm_es_start,                    /* PM_START_ES       (+ 35) */
        pm_wait,                        /* PM_WAIT_SEQ       (+ 36) */
        pm_es_abort,                    /* PM_ABORT_ES       (+ 37) */
        pm_gen_evt,                     /* PM_EVENT_GEN      (+ 38) */
        pm_dis_rest,                    /* PM_REST_DIS       (+ 39) */
        pm_illop,                       /*  (+ 40) */
        pm_illop,                       /*  (+ 41) */
        pm_illop,                       /*  (+ 42) */
        pm_illop,                       /*  (+ 43) */
        pm_illop,                       /*  (+ 44) */
        pm_illop,                       /*  (+ 45) */
        pm_illop,                       /*  (+ 46) */
        pm_illop,                       /*  (+ 47) */
        pm_illop,                       /*  (+ 48) */

    /* EVENT RAM FUNCTIONS */
        pm_int_tc,                      /* PM_INTERRUPT      (+ 49) */
        pm_ds_evt,                      /* PM_DISABLE_EVENT  (+ 50) */
        pm_en_evt,                      /* PM_ENABLE_EVENT   (+ 51) */
        pm_all_clr,                     /* PM_CLEAR_EVENTS   (+ 52) */
        pm_evs_clr,                     /* PM_CLEAR_EVT_LIST (+ 53) */
        pm_ev_clr,                      /* PM_CLEAR_EVT_INT  (+ 54) */

    /* PLL FUNCTIONS */
        pm_illop,                       /* PM_PLL_LOCK       (+ 55) */
        pm_illop,                       /* PM_PLL_STOP       (+ 56) */
        pm_cl_g_ref,                    /* PM_CONN_CLOCK_REF (+ 57) */
        pm_dds_ref,                     /* PM_CONN_DDS_REF   (+ 58) */
        pm_pll_ref,                     /* PM_CONN_PLL_REF   (+ 59) */
        pm_set_freq,                    /* PM_SET_DDS_FREQ   (+ 60) */
        pm_pll_rat,                     /* PM_PLL_RATIO      (+ 61) */
        pm_start_g,                     /* PM_START_PLL_DDS  (+ 62) */
        pm_stop_g,                      /* PM_STOP_PLL_DDS   (+ 63) */
        pm_en_out,                      /* PM_ENABLE_OUTPUT  (+ 64) */
        pm_dis_out,                     /* PM_DISABLE_OUTPUT (+ 65) */
        pm_meas,                        /* PM_MEAS_COUNT_ON  (+ 66) */
        wait_count,                     /* PM_WAIT_COUNT     (+ 67) */
        read_count,                     /* PM_READ_COUNT     (+ 68) */

      /* ALARM FUNCTIONS */
        pm_illop,                       /* PM_ALARM_EN       (+ 69) */
        pm_illop,                       /* PM_ALARM_DIS      (+ 70) */
        pm_illop,                       /* PM_CLEAR_ALARM    (+ 71) */
        pm_illop,                       /* PM_READ_ALARM     (+ 72) */

    /* VXTRIG FUNCTIONS */
        pm_vxtrig_con_to_clk,           /* PM_CON_VXTRIG_TO_CLK (+ 73) */
        pm_vxtrig_dis_fm_clk,           /* PM_DIS_VXTRIG_FM_CLK (+ 74) */
    }; 

PM_DTAB *pm_disp_tab = &(pm_disp_table[0]);

