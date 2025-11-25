/*
**      This source file is the property of LTX Corporation.
**              Copyright 1998, LTX Corporation, Westwood, MA.
**
** Revision History:
**
** 03-07-15  jvf     SPR 76522      - removed 250MHz limitation for Master Clock.
** 02-09-09  dlr     SPR LTXun23152 - fixed sms_dist_conn_sync_port if slave not present
** 02-12-04  son     ALIGNMENT: removed TCOS-related codes
** 02-07-22  ming    ALIGNMENT: Replaced copy_bytes() with memcpy.
** 02-04-10  phud    Added CAST_OK to several pointer conversions.
** 01-06-14  pssm    SPR LTXun17257 - fixed unprepare mode in 'sms_dist_prepare'
** 00-10-16  pssm    SPR LTXun13727 - moved 'sms_working_ch_list' creation from 'sms_dist_start_wr' to 'sms_dist_hw_info'
**                                  - changed 'prepare' routine to send flag with prepare/unprepare flags
** 00-08-14  pssm    SPR LTXun11279 - 'start sms' now sends AP to SMS.
** 00-04-06  pssm    SPR LTXun10380 - changed routine sms_dist_status and
**                   sms_dist_send_data to count with pads in struct SMS_DIST_STATUS_BUF
** 00-01-28  pssm    SPR LTXun07345 - fixed sms_dist_conn_sync_port and
**                   sms_dist_disconn_sync_port
*/

#include  <stdio.h>
#include  <math.h>

#include "include/ltx_std.h"
#include "include/values.h"
#include "include/head_util.h"
#include "include/tm_types.h"
#include "include/tc_crate_data.ph"
#include "include/pwrup_types.h"
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/cctm_conv.h"
#include "include/tc_tm_ss.h"
#include "include/status.h"
#include "include/tc_sts.h"
#include "include/global_opcodes.h"
#include "include/rrt.h"
#include "include/rrt_conv.h"
#include "include/intp.h"
#include "include/tm_alarm.h"
#include "include/tc_util.h"
#include "include/apdisp.ph" 
#include "include/tc_mm.h"
#include "include/tc_main.ph"
#include "include/tc_runtimes.ph"
#include "include/tc_resources.ph"
#include "include/tmid.h"
#include "include/tc_rdd.ph"
#include "include/saps.h"
#include "include/tc_global_tm_lib.ph"
#include "include/tc_vct_rd.h"
#include "include/tc_setdbg.ph" 
#include "include/tc_drvr_misc.ph"
#include "include/tc_tm_ss.ph"
#include "include/tc_dbg_macros.h"
#include "include/cadence_set.h"
#include "include/tc_pinmap.h"
#include "include/tc_pinmap.ph"
#include "include/tc_delay.ph"
#include "include/sms.h"          
#include "include/sms_fcttab.h"          
#include "include/sms_status.h"
#include "include/sms_sts.blt.h"
#include "include/sms_dist_ops.h" 
#include "include/sms_dist.h"
#include "include/sms_dist.ph"
#include "include/sms_dist_sts.blt.h"
#include "evx_include/tester_resource.h"
#include "include/tc_pr.h"
#include "tc/tm_support.hxx"
#include "mtplib/bswap.h"
#include <sys/types.h>
#include "mtplib/mtp_swap.hxx"

/* #if defined( SUN_TCOS ) */
#include "include/tc_businit.ph"                     /** glbif_flag is defined here **/
/* #endif */ /** TCOS **/


/*
** Dispatch wrapper functions
*/
static VOID  sms_dist_hw_info            (DEV_ENT *dev);
static VOID  sms_dist_store_state_wr     (DEV_ENT *dev);
static VOID  sms_dist_restore_state_wr   (DEV_ENT *dev);
static VOID  sms_dist_allot_ss_wr        (DEV_ENT *dev);
static VOID  sms_dist_status             (DEV_ENT *dev);
static VOID  sms_dist_select_wr          (DEV_ENT *dev);
static VOID  sms_dist_prepare_wr         (DEV_ENT *dev);
static VOID  sms_dist_start_wr           (DEV_ENT *dev);
static VOID  sms_dist_set_lcl_clk_wr     (DEV_ENT *dev);
static VOID  sms_dist_set_clk_line_wr    (DEV_ENT *dev);
static VOID  sms_dist_wait_wr            (DEV_ENT *dev);
static VOID  sms_dist_get_clk_info_wr    (DEV_ENT *dev);
static VOID  tc_drvr_ch_word             (DEV_ENT *dev);
static VOID  tc_drvr_ch_set              (DEV_ENT *dev);
static VOID  tc_drvr_ch_clist            (DEV_ENT *dev);
static VOID  tc_drvr_ch_vd_list          (DEV_ENT *dev);
static VOID  tc_drvr_pin_clist           (DEV_ENT *dev);
static VOID  tc_drvr_pin_vlist           (DEV_ENT *dev);
static VOID  tc_drvr_pin_word            (DEV_ENT *dev);
static VOID  sms_dist_conn_sync_port     (DEV_ENT *dev);
static VOID  sms_dist_disconn_sync_port  (DEV_ENT *dev);
static VOID  sms_dist_execute_action     (DEV_ENT *dev);


/*
** SMS_DIST driver functions
*/
	VOID  sms_dist_disp(WORD *apk, DEV_ENT *dev);
static BOOL  sms_dist_global_ops(WORD opcode, DEV_ENT *dev);
static VOID  sms_dist_store_state(DEV_ENT *dev, WORD state_num);
static VOID  sms_dist_restore_state(DEV_ENT *dev, WORD state_num, BOOL systemState);
static VOID  sms_dist_allot_ss(DEV_ENT *dev, WORD state_count);
static BOOL  sms_dist_select(TEXT *pattern, DEV_ENT *dev);
static BOOL  sms_dist_prepare(WORD *chanlist, START_MODE async_mode, DEV_ENT *dev);
static BOOL  sms_dist_start(WORD *chanlist, BOOL on_action, WORD action_num, BOOL use_pm, WORD pmline, START_MODE async_mode, DEV_ENT *dev);
static BOOL  sms_dist_set_lcl_clk(DOUBLE freq, DEV_ENT *dev);
static BOOL  sms_dist_set_clk_line(WORD clk_line, WORD clk_src,
                                    WORD pmline , DEV_ENT *dev);
static BOOL  sms_dist_get_clk_info(TM_CLK_INFO clk_info, DEV_ENT *dev);
static VOID  send_sms_apk(WORD *apk, DEV_ENT *dev);
static VOID  read_sms_data(VOID *destbuf, WORD buflen, DEV_ENT *dev);
static LWORD sms_join(DEV_ENT *dev);
static DEV_ENT *get_sms_dev(DEV_ENT *dev);
	LWORD   *sms_dist_send_data(DEV_ENT *dev);
static DOUBLE  sms_dist_get_clk_rate(WORD clk_src, DEV_ENT *dev);
static BOOL sms_dist_choose_clocking(WORD *chanlist, SMS_CLKREQ *clkreq,
                                      SMS_CLKINFO *clk_line1, SMS_CLKINFO *clk_line2,
                                      DEV_ENT *dev);
static BOOL sms_dist_matchup_clockrate(SMS_CLKREQ clkreq, BOOL check_lcl_clk,
                                        BOOL *pm_connected,  BOOL *can_set_line1,
                                        BOOL *can_set_line2, DEV_ENT *dev);

/*
** Utility functions (to be moved to a more general place later) **
*/
static VOID check_chan_list_for_repeats ( WORD *in_list, DEV_ENT *dev );
static VOID pop_tc_any_string ( BOOL is_vd, STRING *str, DEV_ENT *dev );

/*
** Function pointer
*/
typedef VOID (*SMS_DIST_FPTR)(DEV_ENT *);


#define AP_WORD(src, dst)    (dst) = *src++
#define AP_LWORD(src, dst)   cpw(4, src++, &dst)
#define AP_FLOAT(src, dst)   cpw(4, src++, &dst)
#define AP_DOUBLE(src, dst)   cpw(8, src++, &dst)

#define IROUND( val )     (LWORD)floor( (val) + 0.5 )

/*
**  SMS DIST Function Dispatch Table
*/
static SMS_DIST_FPTR sms_dist_funcs [] =
    {
    (SMS_DIST_FPTR)NULL       ,  /*  0                                */
    sms_dist_init             ,  /* SMS_DIST_INIT          *  1  (64) */ 
    sms_dist_hw_info          ,  /* SMS_DIST_HW_INFO       *  2  (65) */ 
    sms_dist_store_state_wr   ,  /* SMS_DIST_STORE_ST      *  3  (66) */ 
    sms_dist_restore_state_wr ,  /* SMS_DIST_LOAD_ST       *  4  (67) */ 
    sms_dist_allot_ss_wr      ,  /* SMS_DIST_ALLOT_SS      *  5  (68) */ 
    sms_dist_status           ,  /* SMS_DIST_STATUS        *  6  (69) */ 
    sms_dist_select_wr        ,  /* SMS_DIST_SELECT        *  7  (70) */ 
    sms_dist_prepare_wr       ,  /* SMS_DIST_PREPARE       *  8  (71) */ 
    sms_dist_start_wr         ,  /* SMS_DIST_START         *  9  (72) */ 
    sms_dist_set_lcl_clk_wr   ,  /* SMS_DIST_SET_LCL_CLK   * 10  (73) */
    sms_dist_set_clk_line_wr  ,  /* SMS_DIST_SET_CLK_LINE  * 11  (74) */
    sms_dist_wait_wr          ,  /* SMS_DIST_WAIT          * 12  (75) */
    tc_drvr_ch_word           ,  /* SMS_DIST_CH_WORD       * 13  (76) */
    tc_drvr_ch_set            ,  /* SMS_DIST_CH_SET        * 14  (77) */
    tc_drvr_ch_clist          ,  /* SMS_DIST_CH_LIST       * 15  (78) */
    tc_drvr_ch_vd_list        ,  /* SMS_DIST_VD_LIST       * 16  (79) */
    sms_dist_get_clk_info_wr  ,  /* SMS_DIST_CLK_INFO      * 17  (80) */
    tc_drvr_pin_word          ,  /* SMS_DIST_CH_PIN        * 18  (81) */
    tc_drvr_pin_clist         ,  /* SMS_DIST_CH_PLIST      * 19  (82) */
    tc_drvr_pin_vlist         ,  /* SMS_DIST_VD_PLIST      * 20  (83) */
    sms_dist_conn_sync_port   ,  /* SMS_DIST_SYNC_CONN     * 21  (84) */
    sms_dist_disconn_sync_port,  /* SMS_DIST_SYNC_DISCONN  * 22  (85) */
    sms_dist_execute_action   ,  /* SMS_DIST_EXECUTE_ACTION* 23  (86) */
    };
    
/*
** For unifying TC simulator and tester libraries
*/
extern BOOL using_sim;

/*
** Global action packet pointer.
**     Used only by routines called from sms_dist_disp routine
**     and is only valid during the scope of that call.
*/
static DATA_PTR sms_dist_ap = {0};


/*
** contains the initial state information
** for use in quicky initializatizing stored states, etc.
*/
SMS_DIST_STATE  sms_dist_init_state = {0};


/*
** Global list
**     Used when a channel set/list/word is parsed
*/
static WORD   sms_dist_glbl_list[MAX_SMS_COUNT + 1];

static WORD   s_d_pm_src_ctrl   = 0;
static WORD   s_d_lcl_src_ctrl  = 0;
static WORD   s_d_gbl_src1_ctrl = 0;
static WORD   s_d_gbl_src2_ctrl = 0;

static BOOL   s_d_clk_running   = FALSE;

static WORD   s_d_action_sel    = 0x0000;

static WORD   s_d_action_ctrl = 0x0000;

static WORD   s_d_action_fifo_ctrl = 0x0000;

static WORD   s_d_start_action_val = 0x0000;

static DOUBLE pm1_frequency = 0.0;   /** store pm_frequency for line 1 **/
static DOUBLE pm2_frequency = 0.0;   /** store pm_frequency for line 2 **/

/** all sms chans **/
WORD   sms_ch_list_ss[MAX_SMS_COUNT + 1]={16,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};

/* all working sms channels */
static WORD sms_working_ch_list [MAX_SMS_COUNT + 1] = {0};

/*-h- VOID sms_dist_init(DEV_ENT *dev)
**
**  Initialization routine called from the TC at powerup.
*/
VOID sms_dist_init(DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE  *sms_dist_data;
    HEAD_ID_TYPE         head_num = NO_HEAD;
    HEAD_ID_TYPE         reinit_head_num = NO_HEAD;
    BOOL                 new_ds;
    //LWORD                ph_addr;

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,">SMS_DIST: Initialization\n");
        }
#endif

    dev->flt_code  = STS_OK ;

    /* 
    ** initialize sms_dist_glbl_list
    */
    sms_dist_glbl_list[0] = 0;

    /*
    ** Allocate the device's data space
    */
    if (!dev->data_space) /* if not already allocated */
        {
        dev->data_space = (BYTE *)tcalloc(sizeof(SMS_DIST_DATA_SPACE), 1);
        if (!dev->data_space)   /* did tcalloc fail? */
            {
            dev->flt_code = TC_OUT_OF_MEMORY;
            if (debug_sms_dist)
                pr (P_LOG,">sms_dist_init() returning with flt_code=0x%08lx\n",
                        dev->flt_code);
            return;
            }
        new_ds = TRUE;
        ((CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space))->sms_dist_hw_known = FALSE;
        ((CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space))->master_dist_bd_present = FALSE;

        /*  
        ** There is no head currently set, so we will initialize our
        ** sms_dist_data strct to reflect this
        */
        ((CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space))->cur_head = NO_HEAD;
        }
    else
        {
        new_ds = FALSE;
        reinit_head_num = ((CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space))->cur_head;
        }

    sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);

    /*
    ** Initialize the sms_data structure
    */
    sms_dist_data->assigned_heads = 1; //hard coded
    sms_dist_data->buffer_pointer = NULL;
    
    /*
    ** Initialize the remainder of the device entry
    */
    dev->ckdisp    = tctm_ckdisp;
    dev->apdisp    = sms_dist_disp;     
    dev->get_data  = sms_dist_send_data;   
    /* dev->rd_alarms =    NOT USED */  

    /*
    ** Initialize the pointers for the stored state table
    */
    if (!new_ds)
        {
        /*
        ** if the data space already existed, the stored state table must be
        ** freed before the pointers are NULLed.
        */
        if ((reinit_head_num == NO_HEAD) || (reinit_head_num == 1))
            tcfree(sms_dist_data->ss_table[1]);
        if (((reinit_head_num == NO_HEAD) || (reinit_head_num == 2)) &&
            MAX_HEAD_NUM >= 2)
            tcfree(sms_dist_data->ss_table[2]);
        }   
 
    /*
    ** Set all pointers to ss tables to NULL; memory will be allocated
    ** shortly for heads in hdset.  Thus, ss_table[0] (the NO_HEAD case)
    ** and any heads not it hdset will be NULL.
    ** Also, initialize all elements of cur_state array.
    */
    for (head_num = NO_HEAD; head_num <= MAX_HEAD_NUM; head_num++)
        {
        if ((reinit_head_num == NO_HEAD) || (reinit_head_num == head_num))
            {
            sms_dist_data->ss_table[head_num] = (TC_TM_SS_T *)NULL;
            }
        }

    /*
    ** Allocate the memory for the stored states.
    */
    head_num = 1; //just head 1
    /* for each head in head set */
        {
        if ((reinit_head_num == NO_HEAD) || (reinit_head_num == head_num))
            {
            if ((sms_dist_data->ss_table[head_num] 
                 = allot_tc_tm_ss_tbl(sizeof(SMS_DIST_STATE), SMS_DIST_MAX_STATES)) != NULL)
                {
                sms_dist_data->ss_table_ptr = sms_dist_data->ss_table[head_num];
                init_tc_tm_ss_table(sms_dist_data->ss_table_ptr, &sms_dist_init_state);
#ifdef DEBUG_ON
                if (debug_sms_dist)
                    {
                    pr (P_LOG,"sms_dist_init(): allotted %d states at 0x%08lx of size %d\n",
                            SMS_DIST_MAX_STATES, (LWORD)(sms_dist_data->ss_table_ptr),
                            (WORD)sizeof(SMS_DIST_STATE));
                    }
#endif /** DEBUG **/
                }
            else
                {                               
                dev->flt_code = SMS_DIST_OUT_OF_MEMORY ;  /* err occurred allocating table */
#ifdef DEBUG_ON
                if (debug_sms_dist)
                    {
                    pr (P_LOG,"sms_dist_init(): ERROR - out of memory while allocating sstable\n");
                    }
#endif /** DEBUG_ON **/
                }
            }
        }

    /* #if defined (SUN_TCOS) */
    /*
    ** If we don't know what hardware we have yet, skip this
    ** initialization.  When we do get the info, this routine will
    ** be called again and everything will be properly initialized.
    */
    if( !using_sim )
        {
        if (sms_dist_data->sms_dist_hw_known && sms_dist_data->master_dist_bd_present)
            {
            /*
            ** Do all hw initialization in here
            */

#ifdef WAKEUP_CRATES
            /*
            ** Wake up SMS crate controllers
            */
            if (glbif_flag == GLBIF_YES)
                {
                if( using_sim )
                    {
                    *SMS_DIST_SLEEP_REG_CR1_SIM = 0xffff;
                    *SMS_DIST_SLEEP_REG_CR2_SIM = 0xffff;
                    }
                else
                    {
                    *SMS_DIST_SLEEP_REG_CR1_SUN_TCOS = 0xffff;
                    *SMS_DIST_SLEEP_REG_CR2_SUN_TCOS = 0xffff;
                    }
                }
            else
                {
                if( using_sim )
                    {
                    *SMS_DIST_SLEEP_REG_CR1_SIM = 0xffff;
                    *SMS_DIST_SLEEP_REG_CR2_SIM = 0xffff;
                    }
                else
                    {
                    *SMS_DIST_SLEEP_REG_CR1_SUN_TCOS = 0xffff;
                    *SMS_DIST_SLEEP_REG_CR2_SUN_TCOS = 0xffff;
                    }
                }
#endif /* WAKEUP_CRATES */

            /*
            ** Disable all clock lines
            */
            *(sms_dist_data->crate1_base + S_D_CR1_CK1_CTR) = 0;
            *(sms_dist_data->crate1_base + S_D_CR1_CK2_CTR) = 0;
            *(sms_dist_data->crate1_base + S_D_CR2_CK1_CTR) = 0;
            *(sms_dist_data->crate1_base + S_D_CR2_CK2_CTR) = 0;

            /*
            ** Disable all clock sources
            */
            *(sms_dist_data->crate1_base + S_D_PM_SRC_CTR)   = s_d_pm_src_ctrl   = 0;  
            *(sms_dist_data->crate1_base + S_D_LCL_SRC_CTR)  = s_d_lcl_src_ctrl  = 0;
            *(sms_dist_data->crate1_base + S_D_GBL_SRC1_CTR) = s_d_gbl_src1_ctrl = 0;
            *(sms_dist_data->crate1_base + S_D_GBL_SRC2_CTR) = s_d_gbl_src2_ctrl = 0;

            /*
            ** Set up for TC-based actions
            */
            *(sms_dist_data->crate1_base + S_D_ACTION_SEL) = ASYNC_ACTION;

            /*
            ** initialize S_D_START_ACTION_VAL to 0; no action
            */
            *(sms_dist_data->crate1_base + S_D_START_ACTION_VAL) = s_d_start_action_val = 0x0000;

            /*
            ** enables the fifo's write and read clock
            */
            *(sms_dist_data->crate1_base + S_D_ACTION_FIFO_CTR) = s_d_action_fifo_ctrl = ( CLEAR_ACTION_FIFO 
                                                                                       | FIFO_WCLK_ENBL 
                                                                                       | FIFO_RCLK_ENBL );

            /** if the 2nd crate exists **/
            if ( sms_dist_data->slave_dist_bd_present )
                {
                /*
                ** Set up for TC-based actions
                */
                *(sms_dist_data->crate2_base + S_D_ACTION_SEL) = ASYNC_ACTION;

                /*
                ** initialize S_D_START_ACTION_VAL to 0; no action
                */
                *(sms_dist_data->crate2_base + S_D_START_ACTION_VAL) = s_d_start_action_val = 0x0000;
            
                /*
                ** enables the fifo's write and read clock
                */
                *(sms_dist_data->crate2_base + S_D_ACTION_FIFO_CTR) = s_d_action_fifo_ctrl = ( CLEAR_ACTION_FIFO 
                                                                                           | FIFO_WCLK_ENBL 
                                                                                           | FIFO_RCLK_ENBL );
                }

            }
        }
    /* #endif */

    /*
    ** init local pts rate to 1MHz
    */
    if (sms_dist_data->sms_dist_hw_known)
        {
        sms_dist_set_lcl_clk(1000000.0, dev);
        }

    /*
    ** init global clk rate to 0.0, dividers to 1
    ** (We don't know actual values of these yet)
    */
    sms_dist_data->gbl_clk_src_inf.source1_freq = 0.0;
    sms_dist_data->gbl_clk_src_inf.source2_freq = 0.0;
    sms_dist_data->gbl_clk_src_inf.pm_div_src1 = 1;
    sms_dist_data->gbl_clk_src_inf.pm_div_src2 = 1;
    sms_dist_data->gbl_clk_src_inf.aws_div = 1;
    sms_dist_data->gbl_clk_src_inf.src2_div = 1;
    sms_dist_data->pm_clk_line = 1;
    /*
    ** initialize clock lines to point to MC source 1
    */
    if (sms_dist_data->sms_dist_hw_known)
        {
        sms_dist_set_clk_line(SMS_CLK_LINE_1, MASTER_CLOCK_1, 0, dev);
        sms_dist_set_clk_line(SMS_CLK_LINE_2, MASTER_CLOCK_1, 0, dev);
        }

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        if (dev->flt_code)
            pr (P_LOG,">sms_dist_init() returning with flt_code=0x%08lx\n", dev->flt_code);
        else
            pr (P_LOG,">exiting sms_dist_init()\n");
        }
#endif
    }


/*-h- VOID sms_dist_disp(WORD *apk, DEV_ENT *dev)
**
**      DATA_PTR  ap,   pointer to action packet to be dispatched 
**      DEV_ENT  *dev   device to be used for execution 
**
**  SMS function dispatcher.  Receives all action packets.
*/
VOID sms_dist_disp(WORD *apk, DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    HEAD_ID_TYPE        hdnum = sms_dist_data->cur_head;
    WORD                ap_len;
    WORD                op;

    sms_dist_ap.wptr = apk;
    ap_len = *sms_dist_ap.wptr++;
    op = *sms_dist_ap.wptr++;

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"********** sms_dist: Action packet received\n");
        pr (P_LOG,"Current head settings:\n");
        // pr (P_LOG,"dev->head_set = 0x%x\n", dev->head_set);
        pr (P_LOG,"sms_dist_data->cur_head = 0x%x\n", hdnum);
        pr (P_LOG,"sms_dist_data->assigned_heads = 0x%x\n", sms_dist_data->assigned_heads);
        pr (P_LOG,"sms_dist_data->sms_dist_hw_known = %s\n",
               sms_dist_data->sms_dist_hw_known ? "TRUE" : "FALSE");
        show_ap(apk, ">SMS_DIST");
        }
#endif

    dev->flt_code = STS_OK ;   /* clear any previous fault */
    while (dev->flt_code == STS_OK)
        {
        /*
        ** First, check for EOAP
        */
        if (op == TM_EOAP)
            {
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"********** SMS_DIST: EOAP\n");
#endif
            break;
            }

        /*
        ** handle global opcodes here
        */
        else if (op <= TM_MAX_GLOBAL_OP)
            {
            if (!sms_dist_global_ops(op, dev))      
                {
                return ;
                }
            }

        /*
        ** handle SMS_DIST opcodes here
        */
        else 
            {
#ifdef DEBUG_ON
            if ( (debug_sms_dist) && (op <= SMS_DIST_MAX_OPCODE) )
                pr (P_LOG,"SMS_DIST: %s\n", sms_dist_txt(op));
#endif
            (*sms_dist_funcs[op - TM_MAX_GLOBAL_OP])(dev);
            }

        /*
        ** Now get next opcode
        */
        op = *sms_dist_ap.wptr++;

#ifdef DEBUG_ON
        if (debug_sms_dist)
            {
            pr (P_LOG,"next opcode is 0x%x (%d)\n\n\n", op, op);
            }
#endif /** DEBUG_ON **/    
        }
    }


/*-h- LWORD *sms_dist_send_data(DEV_ENT *dev)
**
**    Called by the TC to read data from the sms_dist driver.
**  Returns pointer to the data or status buffer pointed to
**  by buffer_pointer.
**    sms_dist_status() sets buffer_pointer to point to the status
**  buffer it has placed the status info in.  If there were
**  any other routines that needed to return data to the TC,
**  they would set buffer_pointer to point to their own data
**  buffers.
*/
	LWORD *sms_dist_send_data(DEV_ENT *dev)
    {
    LWORD *sms_dist_data_ptr =
        ((CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space))->buffer_pointer;

#ifdef DEBUG_ON
    LWORD size, i;
    WORD  *data;

    if (debug_sms_dist)
        {
        pr (P_LOG,">SMS_DIST: sms_dist_send_data() called.  sms_dist_data_ptr = 0x%lx\n",
               (LWORD)sms_dist_data_ptr);
        pr (P_LOG,">sms_dist_data: \n");
        pr (P_LOG,"     address:  0x%08lx\n", (LWORD)sms_dist_data_ptr);
        pr (P_LOG,"     size   :  %ld bytes\n", *sms_dist_data_ptr);
        pr (P_LOG,"     data (words):\n");
        /*
        ** print out info in buffer
        */
        size = *sms_dist_data_ptr/2;   /* size is in bytes, we print out words */
        data = (WORD *) (sms_dist_data_ptr+2);  /* move past size and pad to actual data */
        for (i=1; i <= size; i++)
            {
            pr (P_LOG,"\t%d", *data++);
            if (!(i % 8))
                pr (P_LOG,"\n");
            }
        pr (P_LOG,"\n");
        }
#endif

    return (sms_dist_data_ptr);
    }


/*-h- static BOOL sms_dist_global_ops(WORD opcode, DEV_ENT *dev)
**
**      WORD        opcode, opcode to be executed
**      DEV_ENT    *dev     device to be used for execution
**
** Global opcode dispatcher
**
*/
static BOOL sms_dist_global_ops(WORD opcode, DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    SMS_DIST_DATA_BUF   *sms_dist_data_buf_ptr = &(sms_dist_data->data_buf);
    WORD                cky, data;
    BOOL                result = YES;
    WORD                state, state_ct;
    WORD                *waddr, wdata;
    LWORD               *laddr, ldata, errsts;
    FLOAT               *faddr, fdata;
    DOUBLE              *daddr, ddata;
    
#ifdef DEBUG_ON
    if (debug_sms_dist)
        pr (P_LOG,">SMS_DIST: command is global opcode 0x%x (%d)\n", opcode, opcode);
#endif

    switch (opcode)
        {
        case TM_SET_WORD:
            AP_LWORD(sms_dist_ap.lptr, waddr);
            wdata = *sms_dist_ap.wptr++;
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_SET_WORD: Addr: 0x%lx    Word: 0x%x\n", (LWORD)waddr, wdata);
#endif
            errsts = tc_tm_set_word(waddr, wdata);
            /*
            ** routine returns the generic TM version of fault, so
            ** we can OR in our TM STS to make it specific to us
            */
            if (errsts)
                {
                gen_fault (SMS_DIST_STS | errsts, NO);
                dev->flt_code = SMS_DIST_STS | errsts;
                }
            break;
                
        case TM_SET_LWORD:
            AP_LWORD(sms_dist_ap.lptr, laddr);
            AP_LWORD(sms_dist_ap.lptr, ldata);
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_SET_LWORD: Addr: 0x%lx    Lword: 0x%lx\n", (LWORD)laddr, ldata);
#endif
            errsts = tc_tm_set_lword(laddr, ldata);
            /*
            ** routine returns the generic TM version of fault, so
            ** we can OR in our TM STS to make it specific to us
            */
            if (errsts)
                {
                gen_fault (SMS_DIST_STS | errsts, NO);
                dev->flt_code = SMS_DIST_STS | errsts;
                }
            break;
                
        case TM_SET_FLOAT:
            AP_LWORD(sms_dist_ap.lptr, faddr);
            AP_FLOAT(sms_dist_ap.fptr, fdata);
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_SET_FLOAT: Addr: 0x%lx    FLOAT: %f\n", (LWORD)faddr, fdata);
#endif
            errsts = tc_tm_set_float(faddr, fdata);
            /*
            ** routine returns the generic TM version of fault, so
            ** we can OR in our TM STS to make it specific to us
            */
            if (errsts)
                {
                gen_fault (SMS_DIST_STS | errsts, NO);
                dev->flt_code = SMS_DIST_STS | errsts;
                }
            break;
                
        case TM_SET_DOUBLE:
            AP_LWORD(sms_dist_ap.lptr, daddr);
            AP_DOUBLE(sms_dist_ap.dptr, ddata);
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_SET_DOUBLE: Addr: 0x%lx    DOUBLE: %e\n", (LWORD)daddr, ddata);
#endif
            errsts = tc_tm_set_double(daddr, ddata);
            /*
            ** routine returns the generic TM version of fault, so
            ** we can OR in our TM STS to make it specific to us
            */
            if (errsts)
                {
                gen_fault (SMS_DIST_STS | errsts, NO);
                dev->flt_code = SMS_DIST_STS | errsts;
                }
            break;

        case TM_READ_WORD:
            AP_LWORD(sms_dist_ap.lptr, waddr);
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_READ_WORD: Addr: 0x%lx\n", (LWORD)waddr);
#endif
            errsts = tc_tm_read_word(waddr, &wdata);
            /*
            ** routine returns the generic TM version of fault, so
            ** we can OR in our TM STS to make it specific to us
            */
            if (errsts)
                {
                gen_fault (SMS_DIST_STS | errsts, NO);
                dev->flt_code = SMS_DIST_STS | errsts;
                }
            else
                {
#ifdef DEBUG_ON
                if (debug_sms_dist)
                    pr (P_LOG,"                  Wdata: 0x%x\n", wdata);
#endif
                sms_dist_data_buf_ptr->size = sizeof(WORD);
                *(WORD *)(&sms_dist_data_buf_ptr->data[0]) = wdata;
                sms_dist_data->buffer_pointer = (CAST_OK LWORD *)sms_dist_data_buf_ptr;
                }
            break;
                
        case TM_READ_LWORD:
            AP_LWORD(sms_dist_ap.lptr, laddr);
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_READ_LWORD: Addr: 0x%lx\n", (LWORD)waddr);
#endif
            errsts = tc_tm_read_lword(laddr, &ldata);
            /*
            ** routine returns the generic TM version of fault, so
            ** we can OR in our TM STS to make it specific to us
            */
            if (errsts)
                {
                gen_fault (SMS_DIST_STS | errsts, NO);
                dev->flt_code = SMS_DIST_STS | errsts;
                }
            else
                {
#ifdef DEBUG_ON
                if (debug_sms_dist)
                    pr (P_LOG,"                  Ldata: 0x%lx\n", ldata);
#endif
                sms_dist_data_buf_ptr->size = sizeof(LWORD);
                *(CAST_OK LWORD *)(&sms_dist_data_buf_ptr->data[0]) = ldata;
                sms_dist_data->buffer_pointer = (CAST_OK LWORD *)sms_dist_data_buf_ptr;
                }
            break;
                
        case TM_READ_FLOAT:
            AP_FLOAT(sms_dist_ap.lptr, faddr);
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_READ_FLOAT: Addr: 0x%lx\n", (LWORD)faddr);
#endif
            errsts = tc_tm_read_float(faddr, &fdata);
            /*
            ** routine returns the generic TM version of fault, so
            ** we can OR in our TM STS to make it specific to us
            */
            if (errsts)
                {
                gen_fault (SMS_DIST_STS | errsts, NO);
                dev->flt_code = SMS_DIST_STS | errsts;
                }
            else
                {
#ifdef DEBUG_ON
                if (debug_sms_dist)
                    pr (P_LOG,"                  Fdata: %f\n", fdata);
#endif
                sms_dist_data_buf_ptr->size = sizeof(FLOAT);
                *(CAST_OK FLOAT *)(&sms_dist_data_buf_ptr->data[0]) = fdata;
                sms_dist_data->buffer_pointer = (CAST_OK LWORD *)sms_dist_data_buf_ptr;
                }
            break;
                
        case TM_READ_DOUBLE:
            AP_LWORD(sms_dist_ap.lptr, daddr);
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_READ_DOUBLE: Addr: 0x%lx\n", (LWORD)daddr);
#endif
            errsts = tc_tm_read_double(daddr, &ddata);
            /*
            ** routine returns the generic TM version of fault, so
            ** we can OR in our TM STS to make it specific to us
            */
            if (errsts)
                {
                gen_fault (SMS_DIST_STS | errsts, NO);
                dev->flt_code = SMS_DIST_STS | errsts;
                }
            else
                {
#ifdef DEBUG_ON
                if (debug_sms_dist)
                    pr (P_LOG,"                  Ddata: %e\n", ddata);
#endif
                sms_dist_data_buf_ptr->size = sizeof(DOUBLE);
                *(CAST_OK DOUBLE *)(&sms_dist_data_buf_ptr->data[0]) = ddata;
                sms_dist_data->buffer_pointer = (CAST_OK LWORD *)sms_dist_data_buf_ptr;
                }
            break;
                
        case TM_SET_ACTIVE_HEAD:
            data = *sms_dist_ap.wptr++;
            /* first check if active head is in set of heads assigned to us */

#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_SET_ACTIVE_HEAD: head %d    headset: 0x%x\n",
                       data , sms_dist_data->assigned_heads);
#endif

            if (data != sms_dist_data->assigned_heads)
                {
                sms_dist_data->cur_head = NO_HEAD;
#ifdef DEBUG_ON
                if (debug_sms_dist)
                    pr (P_LOG,"        Active head not in assigned headset: \n"
                           "            setting cur_head = NO_HEAD\n");
#endif
                }
            else
                {
                sms_dist_data->cur_head = (HEAD_ID_TYPE)data;
                }

            /*
            ** reset selection tracker since head change invalidates
            ** select state
            */
            sms_dist_data->pattern_selected = FALSE;

            /************************************************************/      
            /* set the stored state table pointer to corresponding head */
            /************************************************************/      
            sms_dist_data->ss_table_ptr =
                sms_dist_data->ss_table[sms_dist_data->cur_head];

            /***************************************/
            /* check if new active head is NO_HEAD */
            /***************************************/       
            if (sms_dist_data->cur_head == NO_HEAD)
                {
                sms_dist_data->cur_state_ptr = (SMS_DIST_STATE *)NULL;
                }         
            else
                {         
                sms_dist_data->cur_state_ptr = &sms_dist_data->cur_state[data];
                }       

#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"        cur_state_ptr = 0x%08lx    ss_table_ptr = 0x%08lx\n",
                       (LWORD)sms_dist_data->cur_state_ptr, (LWORD)sms_dist_data->ss_table_ptr);
#endif
            break;

        case TM_ASSIGN_HEAD:
            data = *sms_dist_ap.wptr++;
            sms_dist_data->assigned_heads = (HEAD_SET_TYPE)data;
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_ASSIGN_HEAD: head_set: 0x%x\n", data);
#endif
            break;

        case TM_EXEC_COOKIE:
            cky = *sms_dist_ap.wptr++;
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"    TM_EXEC_COOKIE: cookie: 0x%x\n", cky);
#endif
            
            switch (cky)
                {
                case CK_REINITIALIZE:
#ifdef DEBUG_ON
                    if (debug_sms_dist)
                        pr (P_LOG,"        (CK_REINITIALIZE)\n");
#endif
                    sms_dist_init(dev);
                    break;

                default:
#ifdef DEBUG_ON
                    if (debug_sms_dist)
                        pr (P_LOG,"        cookie (%d) not supported.\n", cky);
#endif                        
                    break;
                }
            break;

        case TM_ALLOT_SS:
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"        TM_ALLOT_SS\n");
#endif
            state_ct = *sms_dist_ap.wptr++;

            /* sms_dist_allot_ss() routine checks for cur_head==NO_HEAD case */
            sms_dist_allot_ss(dev, state_ct);
            break;

        case TM_SET_DEBUG_FLAG:
            debug_sms_dist = *sms_dist_ap.wptr++;
            print_debug_switch("debug_sms_dist", debug_sms_dist);
            break ;

        case TM_STORE_STATE:
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"        TM_STORE_STATE\n");
#endif
            state = *sms_dist_ap.wptr++;
            sms_dist_ap.wptr++;  /* skip past unused word in apk */

            /*
            ** sms_dist_store_state() routine checks for cur_head==NO_HEAD case.
            ** This is the system stored state case, so we do not send apk to
            ** SMS.
            */
            sms_dist_store_state(dev, state);
            break;
        
        case TM_RESTORE_STATE:
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,"        TM_RESTORE_STATE\n");
#endif
            state = *sms_dist_ap.wptr++;
            sms_dist_ap.wptr++;  /* skip past unused word in apk */

            sms_dist_restore_state(dev, state, TRUE);

            break;

        default:
#ifdef DEBUG_ON
            if (debug_sms_dist)
                pr (P_LOG,">SMS_DIST: global opcode (%d) not supported.\n", opcode);
#endif
            result = NO ; /* don't know if all data has been removed from apk */
            break;
        }
    return (result);
    }




/*
****************************************************************
**  Dispatch Wrappers
****************************************************************
*/



/*-h- static VOID sms_dist_store_state_wr(DEV_ENT *dev)
**
** Front end wrapper routine for handling:
**
**      store sms state <wexpr>
**
** - grabs state num data from apk,
**   then stores SMS_DIST state.
*/
static VOID sms_dist_store_state_wr(DEV_ENT *dev)
    {
    WORD state;

    DEBUG_CODE ( if (debug_sms_dist) pr (P_LOG,">sms_dist_store_state_wr() called.\n") );

    /* get which state to store */
    state = *sms_dist_ap.wptr++;

    sms_dist_store_state(dev, state);
    }


/*-h- static VOID sms_dist_restore_state_wr(DEV_ENT *dev)
**
** Front end wrapper routine for handling:
**
**      load sms state <wexpr>
**
** - grabs state num data from apk,
**   then stores SMS_DIST state.
*/
static VOID sms_dist_restore_state_wr(DEV_ENT *dev)
    {
    WORD state;

#ifdef DEBUG_ON
    if (debug_sms_dist)
        pr (P_LOG,">sms_dist_restore_state_wr() called.\n");
#endif

    /* get which state to load */
    state = *sms_dist_ap.wptr++;

    sms_dist_restore_state(dev, state, FALSE);
    }


/*-h- static VOID sms_dist_allot_ss_wr(DEV_ENT *dev)
**
** Front end wrapper routine for handling:
**
**      set sms stored state size to <wexpr>
**
** - grabs state_ct data from apk,
**   then sets SMS_DIST state table size.
*/
static VOID sms_dist_allot_ss_wr(DEV_ENT *dev)
    {
    WORD state_ct;

#ifdef DEBUG_ON
    if (debug_sms_dist)  pr (P_LOG,">sms_dist_allot_ss_wr() called.\n");
#endif

    /* get stored state table size */
    state_ct = *sms_dist_ap.wptr++;

    /* allocate SMS_DIST's stored state table to given size */
    sms_dist_allot_ss(dev, state_ct);
    }


/*-h- static VOID sms_dist_select_wr(DEV_ENT *dev)
**
**       *dev - 
**
**  This function picks up the syntax:
**
**      select sms |wexpr     | <pat_name>
**                 |set_expr  |
**                 |list_expr |
*/
static VOID sms_dist_select_wr (DEV_ENT *dev)
{
  STRING pat_name;
  BOOL   is_vd;

  if (IS_VD_DATA == *sms_dist_ap.wptr++)
    {
      is_vd = TRUE;
    }
  else
    {
      is_vd = FALSE;
    }
        
  pop_tc_any_string (is_vd, &pat_name, dev);

#ifdef DEBUG_ON
  if (debug_sms_dist) pr (P_LOG,">sms_dist_select( %s ) called.\n", pat_name.txt);
#endif

  sms_dist_select (pat_name.txt, dev);
}

/*-h- static VOID sms_dist_prepare_wr(DEV_ENT *dev) 
** 
**       *dev - 
**
**  This function picks up the syntax:
**
**      prepare sms |wexpr     |
**                  |set_expr  |
**                  |list_expr |
**     
*/
static VOID sms_dist_prepare_wr (DEV_ENT *dev)
{
  WORD async_mode;

  async_mode = *sms_dist_ap.wptr++;

#ifdef DEBUG_ON
  if (debug_sms_dist) pr (P_LOG,">sms_dist_prepare() called.\n");
#endif

  sms_dist_prepare (sms_dist_glbl_list, (START_MODE) async_mode, dev);
}

/*-h- static VOID sms_dist_start_wr(DEV_ENT *dev) 
** 
**       *dev -
** 
**  This function picks up the syntax:
**
**  start sms [[|wexpr     |] on pm line <wexpr>]
**              |set_expr  |
**              |list_expr |
*/
static VOID sms_dist_start_wr(DEV_ENT *dev)
{
  SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
  WORD  action_num;
  WORD  pm_line;
  WORD  pm_syntax_sts;      /* Whether the user put in the pm line or not */
  WORD  chan_syntax_sts;    /* Whether the user put in the channel or not */
  WORD  action_syntax_sts;  /* Whether the user put in the action number or not */
  WORD  async_mode;         /*   start source or measure asynchronously   */
  WORD  *chan_list = NULL;
  //WORD  i,j;

  action_num        = *sms_dist_ap.wptr++;
  action_syntax_sts = *sms_dist_ap.wptr++;
  pm_line           = *sms_dist_ap.wptr++;
  pm_syntax_sts     = *sms_dist_ap.wptr++;
  chan_syntax_sts   = *sms_dist_ap.wptr++;
  async_mode        = *sms_dist_ap.wptr++;

  if (SMS_CHANS_OMITTED == chan_syntax_sts)
    {
      chan_list = sms_working_ch_list;
    }
  else
    {
      chan_list = sms_dist_glbl_list;
    }
    
#ifdef DEBUG_ON
  if (debug_sms_dist)
    {
      pr (P_LOG,">sms_dist_start (%lx, %u %u %u, %u, %u, %lx) called.\n",
             (LWORD) chan_list, action_num, action_syntax_sts, pm_line, pm_syntax_sts, (START_MODE) async_mode, (LWORD) dev);
    }
#endif

  sms_dist_start (chan_list, (BOOL)action_syntax_sts, action_num, (BOOL)pm_syntax_sts, pm_line, (START_MODE) async_mode, dev);
}

/*-h- static VOID sms_dist_conn_sync_port(DEV_ENT *dev) 
** 
**       *dev -
** 
**  This function picks up the syntax:
**
**  connect sms <wexpr> |source  | to sync port <wexpr>
**                      |measure |
*/
static VOID sms_dist_conn_sync_port(DEV_ENT *dev)
    {
    WORD side, board, port, portOffset, channel;
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);

    if (*sms_dist_ap.wptr++ & MEASURE_SIDE)  /* which side? */
        {
        side = S_D_MEASURE_SIDE; /* select measure side */
        }
    else
        {
        side = S_D_SOURCE_SIDE; /* select source side */
        }
    
    switch (port = *sms_dist_ap.wptr++)  /* which port? */
        {
        case 1:
            portOffset = S_D_SYNCPORT1_SEL;
            break;

        case 2:
            portOffset = S_D_SYNCPORT2_SEL;
            break;

        case 3:
            portOffset = S_D_SYNCPORT3_SEL;
            break;

        case 4:
            portOffset = S_D_SYNCPORT4_SEL;
            break;

        default:
            /* fault - port out of range */
            gen_fault (SMS_DIST_BAD_SYNC_PORT, NO);
            dev->flt_code = SMS_DIST_BAD_SYNC_PORT;
            return;
        }

    if (sms_dist_glbl_list [0] >= 1)
        {
        channel = sms_dist_glbl_list [1]; /* use only the first channel */
        board   = sms_dist_data->channelMap[channel-1].boardNumber; /* 0-7 in a crate */

        switch (sms_dist_data->channelMap[channel-1].crateType) /* master/slave/not defined */
            {
            case SMS_MASTER_CRATE:
                /* #if defined (SUN_TCOS) */
                if( !using_sim )
                    {
                    *(sms_dist_data->crate1_base + portOffset) = side | board;
                    *(sms_dist_data->crate1_base + S_D_MAST_SLAVE_CTR) = 0x0000; /* connect master to sync outputs */
                    if ( sms_dist_data->slave_dist_bd_present )
                        {
                        *(sms_dist_data->crate2_base + S_D_MAST_SLAVE_CTR) = 0x0000;
                        }
                    }
                /* #endif */ /** SUN_TCOS **/
                break;

            case SMS_SLAVE_CRATE:
                /* #if defined (SUN_TCOS) */
                if( !using_sim )
                    {
                    *(sms_dist_data->crate2_base + portOffset) = side | board;

                    if ( sms_dist_data->master_dist_bd_present )
                        {
                        *(sms_dist_data->crate1_base + S_D_MAST_SLAVE_CTR) = 0x0001; /* connect slave to sync outputs */
                        }

                    *(sms_dist_data->crate2_base + S_D_MAST_SLAVE_CTR) = 0x0000;
                    }
                /* #endif */ /** SUN_TCOS **/
                break;
            }

#ifdef DEBUG_ON
        if (debug_sms_dist)
            {
            pr (P_LOG,">sms_dist_conn_sync_port (channel %u, %s, port %u) called.\n",
                   channel, side == S_D_MEASURE_SIDE ? "measure" : "source", port);
            }
#endif
        }
    }


/*-h- static VOID sms_dist_disconn_sync_port(DEV_ENT *dev) 
** 
**       *dev -
** 
**  This function picks up the syntax:
**
**  disconnect sms |wexpr     | |source  | from sync port
**                 |set_expr  | |measure |             
**                 |list_expr |                        
*/
static VOID sms_dist_disconn_sync_port(DEV_ENT *dev)
    {
    COUNT i;
    WORD side, board, channel;
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);

    if (*sms_dist_ap.wptr++ & MEASURE_SIDE)  /* which side? */
        {
        side = S_D_MEASURE_SIDE; /* select measure side */
        }
    else
        {
        side = S_D_SOURCE_SIDE; /* select source side */
        }
    
    for (i = 1; i <=  sms_dist_glbl_list [0]; i++)
        {
        channel = sms_dist_glbl_list [i];
        board   = sms_dist_data->channelMap[channel-1].boardNumber; /* 0-7 in a crate */

        switch (sms_dist_data->channelMap[channel-1].crateType) /* master/slave/not defined */
            {
            case SMS_MASTER_CRATE:
                /* #if defined (SUN_TCOS) */
                if( !using_sim )
                    *(sms_dist_data->crate1_base + S_D_SYNCPORT_OFF) = side | board;
                /* #endif */ /** TCOS **/
                break;

            case SMS_SLAVE_CRATE:
                /* #if defined (SUN_TCOS) */
                if( !using_sim )
                    *(sms_dist_data->crate2_base + S_D_SYNCPORT_OFF) = side | board;
                /* #endif */ /** TCOS **/
                break;
            }
    
#ifdef DEBUG_ON
        if (debug_sms_dist)
            {
            pr (P_LOG,">sms_dist_disconn_sync_port (channel %u, %s) called.\n",
                   channel, side == S_D_MEASURE_SIDE ? "measure" : "source");
            }
#endif
        }
    } 


/*-h- static VOID sms_dist_execute_action(DEV_ENT *dev) 
** 
**       *dev -
** 
**  This function picks up the syntax:
**
**  execute sms |wexpr     | action <action_word>
**              |set_expr  | 
**              |list_expr |                        
*/
static VOID sms_dist_execute_action(DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *) (dev->data_space);
    WORD                *c1adr = sms_dist_data->crate1_base;
    WORD                *c2adr = sms_dist_data->crate2_base;
    WORD                action_word;
    WORD                *chan_list = NULL;
    WORD                list_len = 0;

    action_word   = *sms_dist_ap.wptr++;

    chan_list = sms_dist_glbl_list;
    
    if (chan_list)
        list_len = chan_list[0];

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,">sms_dist_execute_action( %#06x ) called.\n",action_word);
        }
#endif

    if ( (action_word < 1) || (action_word > 0x7FFF) )
        {
        gen_fault(SMS_DIST_INVALID_ACTION, NO);
        }
    else
        {
        /* #if defined (SUN_TCOS) */
        if( !using_sim )
            {
            if ( sms_dist_data->master_dist_bd_present )
                {
                *(c1adr + S_D_ACTION_SEL)     = TC_ACTION;   	/** select tc action **/
                *(c1adr + S_D_TC_ACTION_CODE) = action_word; 	/** send action code **/
                }

            if ( sms_dist_data->slave_dist_bd_present )
                {
                *(c2adr + S_D_ACTION_SEL)     = TC_ACTION;   	/** select tc action **/
                *(c2adr + S_D_TC_ACTION_CODE) = action_word; 	/** send action code **/
                }
            }
	
        /* #endif */ /** TCOS **/
        }
    } 



/*-h- static VOID sms_dist_set_lcl_clk_wr(DEV_ENT *dev)
**  This function picks up the syntax:
**
**     set sms local clock to <dexpr>
*/
static VOID sms_dist_set_lcl_clk_wr(DEV_ENT *dev)
    {
    DOUBLE loc_clk_rate;

    AP_DOUBLE(sms_dist_ap.dptr, loc_clk_rate);

#ifdef DEBUG_ON
    if (debug_sms_dist)
        pr (P_LOG,">loc_clk_rate( %f ) called.\n", loc_clk_rate );
#endif

    sms_dist_set_lcl_clk ( loc_clk_rate, dev );
    }


/*-h- static VOID sms_dist_set_clk_line_wr(DEV_ENT *dev) 
** 
**       *dev -
** 
**      connect sms clock line |1 | to |master clock source1 |
**                             |2 | to |master clock source2 |
**                                     |local sms clock      |
**                                     |pm line <wexpr>      |
*/
static VOID sms_dist_set_clk_line_wr(DEV_ENT *dev)
    {
    WORD clk_line;
    WORD clk_src;
    WORD pm_line;

    clk_line = *sms_dist_ap.wptr++;
    clk_src  = *sms_dist_ap.wptr++;
    if ( clk_src == PACE_MAKER_CLOCK )    pm_line = *sms_dist_ap.wptr++;
    else                                  pm_line = 0;
    
#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,">sms_dist_set_clk_line( %d, %d, %d ) called.\n",
               clk_line, clk_src, pm_line );
        }
#endif

    sms_dist_set_clk_line ( clk_line, clk_src, pm_line, dev );
    }


/*-h- static VOID sms_dist_wait_wr(DEV_ENT *dev)
**
*/
static VOID sms_dist_wait_wr(DEV_ENT *dev)
    {
    }


/*-h- static VOID sms_dist_get_clk_info_wr(DEV_ENT *dev)
**
*/
static VOID sms_dist_get_clk_info_wr(DEV_ENT *dev)
    {
    TM_CLK_INFO clk_info;

    AP_DOUBLE(sms_dist_ap.dptr, clk_info.source1_freq);
    AP_DOUBLE(sms_dist_ap.dptr, clk_info.source2_freq);
    clk_info.pm_div_src1 = *sms_dist_ap.wptr++;
    clk_info.pm_div_src2 = *sms_dist_ap.wptr++;
    clk_info.aws_div = *sms_dist_ap.wptr++;
    clk_info.src2_div = *sms_dist_ap.wptr++;

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"> calling sms_dist_get_clk_info().\n");
        }
#endif

    sms_dist_get_clk_info(clk_info, dev);
    }


/*
****************************************************************
**  Driver Functions
****************************************************************
*/


/*-h- static VOID sms_dist_select(TEXT *pattern, DEV_ENT *dev)
**
** select sms |wexpr     | <pat_name>
**            |set_expr  |
**            |list_expr |
**
** sms_dist_select() tracks whether any selects have been done since
** the last prepare.  sms_dist_start uses this flag to determine
** if a prepare still needs to be done before starting.
**
** Currently, only a single pattern (per side) may be selected.  For Phase II (or
** earlier), several patterns may all be selected to be prepared at the same
** time.  One pattern (the last selected) will be chosen as the default, and 
** its hardware settings will prevail over the others, and it will be the pattern 
** started if the start statement does not specify another pattern. 
*/
static BOOL sms_dist_select (TEXT *pattern, DEV_ENT *dev)
{
  SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);

#ifdef DEBUG_ON
  if (debug_sms_dist) pr (P_LOG,"sms_dist_select() called: pattern = %s\n", pattern);
#endif

  sms_dist_data->pattern_selected = TRUE;

  return TRUE;
}

/*-h- static VOID sms_dist_prepare (WORD *chanlist, DEV_ENT *dev)
**
** prepare sms |wexpr     |
**             |set_expr  |
**             |list_expr |
**
** This function sends the prepare command to the SMS's (telling them to prepare
** their already-selected patterns), clears the select tracker, and queries all
** the SMS's for their required clocking info for the selected patterns.
** 
** It then uses this information to attempt to make the best choice for the clock
** line settings.  (It will fault if unable to satisfy all demands).  It then
** sends the set_clocking command to the SMS's telling them what the clock line
** settings are.  The SMS's choose the necessary clock lines and set their
** dividers, and then set up a return value for the SMS_DIST so it can determine
** when all the SMS's are finished with this.
** 
** Prepare also has the effect of stopping all currently executing waveforms on all 
** pins (even those not in the given set).  They will not be re-prepared unless they 
** have been re-selected since the last prepare.  Note also that preparing a pin that 
** has no current selected waveforms will actually un-prepare any waveforms that 
** might have been previously selected.
** 
** When dependencies are supported within the compiler, the prepare statement will 
** detect them and force a recompile as necessary before doing the actual prepare 
** work.
** 
** When multiple simultaneously prepared patterns are supported on a single pin,
** prepare will make sure all selected patterns are in place in sequencer memory,
** and prepare the rest of the hardware according to the default pattern
** requirements. 
*/
static BOOL sms_dist_prepare (WORD *chanlist, START_MODE async_mode, DEV_ENT *dev)
{
  SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
  WORD *c1adr = sms_dist_data->crate1_base;
  HEAD_ID_TYPE hdnum = sms_dist_data->cur_head;
  WORD ap[MAX_SMS_COUNT+51];
  WORD apind = 0, chind1 = 0, chind2 = 0;
  SMS_CLKREQ clk_request[ 3 * MAX_SMS_COUNT ] = { 0.0, 0.0, 0 };
  SMS_CLKINFO clk_line1 = { 0.0, 0, 0 }; 
  SMS_CLKINFO clk_line2 = { 0.0, 0, 0 }; 
  BOOL clock_set = FALSE;
  WORD clk_request_count = 0;
  WORD prepareFlags;

  BOOL endian_swap = FALSE;

  if(need_swap2(dev->tmid))
      endian_swap = TRUE;

  if (!sms_dist_data->sms_dist_hw_known)
    {
      if (debug_sms_dist) pr (P_LOG,"sms_dist_prepare() called - ignoring because hardware config is not yet known\n");
      return FALSE;
    }

  if (!sms_dist_data->master_dist_bd_present)
    {
      if (debug_sms_dist) pr (P_LOG,"sms_dist_prepare() called - faulting because master SMS clk dist is not present\n");
      gen_fault (SMS_DIST_NO_MASTER_CLKDIST, NO);
      dev->flt_code = SMS_DIST_NO_MASTER_CLKDIST;
      return FALSE;
    }

#ifdef DEBUG_ON
  if (debug_sms_dist) pr (P_LOG,"sms_dist_prepare() called.\n");
#endif

  async_mode = s_d_clk_running ? async_mode : SYNC_MODE;

  /*
  ** Triggers are not currently available, so instead we must
  ** use gating clocks on as our synchronization method,
  ** so we gate clocks off in prepare and get them on in start
  */
  /* #if defined (SUN_TCOS) */
  if( !using_sim )
      {
      if (!async_mode)
          {
          if ( sms_dist_data->master_dist_bd_present )
              {
              *(c1adr + S_D_GBL_SRC1_CTR) = s_d_gbl_src1_ctrl = SRC_CTR_CLK_DSABL;
              *(c1adr + S_D_GBL_SRC2_CTR) = s_d_gbl_src2_ctrl = SRC_CTR_CLK_DSABL;
              *(c1adr + S_D_LCL_SRC_CTR)  = s_d_lcl_src_ctrl  = SRC_CTR_CLK_DSABL;
              *(c1adr + S_D_PM_SRC_CTR)   = s_d_pm_src_ctrl   = SRC_CTR_CLK_DSABL;
              }
          }
      }
  /* #endif */

  /*
  ** build action packet to send to SMS to do prepare/unprepare there
  */
  DEBUG_CODE (print_tc_list ("chanlist", chanlist));
  apind = 1; 
  ap [apind++] = SMS_CH_LIST_RB;

  if (async_mode)
  {
    ap [apind++] = chanlist [0]; /* add list size */

    /* flag about prepare/unprepare */
    prepareFlags = 0;

    for (chind1 = 1; chind1 <= chanlist [0]; chind1++)
    {
      ap [apind++]  = chanlist [chind1];
      prepareFlags |= 1 << (chanlist [chind1] - 1);
    }
  }
  else
  {
    ap [apind++] = sms_working_ch_list [0]; /* add list size */

    /* send to all working channels, flag about prepare/unprepare */
    prepareFlags = 0;

    for (chind1 = 1; chind1 <= sms_working_ch_list [0]; chind1++)
    {
      ap [apind++] = sms_working_ch_list [chind1];

      for (chind2 = 1; chind2 <= chanlist [0]; chind2++)
      {
        if (chanlist [chind2] == sms_working_ch_list [chind1])
        {
          prepareFlags |= 1 << (chanlist [chind2] - 1);
          break;
        }
      }
    }
  }
  
  ap [apind++] = SMS_PREPARE;
  ap [apind++] = (WORD) async_mode;
  ap [apind++] = (WORD) prepareFlags;
  ap [apind++] = TM_EOAP;
  ap [0]       = apind;  /* (word) size of data that follows plus this word */

  if(endian_swap)
      {
      /* all data have the same type */
      AP_ISWAPSA( *ap, apbind );
      }
  while ((!clock_set) && (clk_request_count < 3))
    {
      /* send prepare command to SMS's */
      send_sms_apk (ap, dev);

      /*
      ** read clock requirement data back from prepared SMS's
      **
      ** Data is returned from each SMS as a trio of SMS_CLKREQ structs,
      ** for the src seq/samp, msr seq and msr samp (in that order).
      ** clk_request contains the structs for a bank as follows:
      **
      **      src samp:  3 * sms_banknum   
      **      msr seq : (3 * sms_banknum) + 1
      **      msr samp: (3 * sms_banknum) + 2
      */
#ifdef DEBUG_ON
      if (debug_sms_dist) pr (P_LOG,"sizeof(SMS_CLKREQ) = %d\n", sizeof(SMS_CLKREQ));
#endif
      read_sms_data (&clk_request, sizeof(clk_request), dev);
      if(endian_swap)
	  {
	  for(int criter=0; criter<3*MAX_SMS_COUNT; criter++)
	      {
	      swap_data(&clk_request[criter]);
	      }
	  }

      /*
      ** sms_dist_choose_clocking looks as all the requests, sets
      ** the lines as necessary, and returns the settings in clk_line1
      ** and clk_line2
      */
      clock_set = sms_dist_choose_clocking (chanlist, clk_request, &clk_line1, &clk_line2, dev);

      /*
      ** this is probably not necessary, however, in clocking failure, 1ms delay before the retry
      */
      if (!clock_set)
        {
          tc_ms_delay (1);
#ifdef DEBUG_ON
          pr (P_LOG,"prepare():re-requesting clock info\n");
#endif /** DEBUG **/
        }

      clk_request_count += 1;
    }

  /*
  ** if clock_set is still not true,
  ** then clocking requirement is not met
  */
  if (!clock_set)
    {
      gen_fault (SMS_DIST_CLK_OVERCONSTRAINT, NO);
      dev->flt_code = SMS_DIST_CLK_OVERCONSTRAINT;
      return FALSE;
    }

  if (chanlist [0] > 0)
    {
      apind = 1;  /* leave room for apk size count at ap[0] */
      ap [apind++] = SMS_CH_LIST;

      /* copy list length field plus all chans */
      for (chind2=0; chind2 <= chanlist[0]; chind2++)
        {
          ap[apind++] = chanlist[chind2];
        }    

      ap [apind++] = SMS_SET_CLOCKING;

      if(endian_swap)
          {
          /* all data have the same type */
	  AP_ISWAPSA( ap[1], apbind-1 );
          }
      /*      copy_bytes (sizeof (DOUBLE), (BYTE *) &clk_line1.clock_rate, (BYTE *) &ap [apind]);
       */
      if(endian_swap)
          {
          DOUBLE d;
          d = AP_SWAPD(clk_line1.clock_rate);
          memcpy ((BYTE *) &ap [apind], (BYTE *) &d, sizeof (DOUBLE));
          apind += (sizeof (DOUBLE) / sizeof (WORD));
          d = AP_SWAPD(clk_line2.clock_rate);
          memcpy ((BYTE *) &ap [apind], (BYTE *) &d, sizeof (DOUBLE));
          apind += (sizeof (DOUBLE) / sizeof (WORD));
          }
      else
          {
          memcpy ((BYTE *) &ap [apind], (BYTE *) &clk_line1.clock_rate, sizeof (DOUBLE));
      
          apind += (sizeof (DOUBLE) / sizeof (WORD));
          /*      copy_bytes (sizeof (DOUBLE), (BYTE *) &clk_line2.clock_rate, (BYTE *) &ap [apind]);
          */
          memcpy ((BYTE *) &ap [apind], (BYTE *) &clk_line2.clock_rate, sizeof (DOUBLE));

          apind += (sizeof (DOUBLE) / sizeof (WORD));
          }

      /*      copy_bytes (sizeof(WORD), (BYTE *) &clk_line1.clock_type, (BYTE *) &ap [apind]);
       */
      if(endian_swap)
          {
          WORD w;
          w = AP_SWAPS(clk_line1.clock_type);
          memcpy ((BYTE *) &ap [apind], (BYTE *) &w, sizeof(WORD));
          apind += (sizeof (WORD) / sizeof (WORD));
          w = AP_SWAPS(clk_line2.clock_type);
          memcpy ((BYTE *) &ap [apind], (BYTE *) &w, sizeof (WORD));
          apind += (sizeof (WORD) / sizeof (WORD));
          ap [apind++] = AP_SWAPS(TM_EOAP);  /* increment at end so index becomes size */
          ap [0]       = AP_SWAPS(apind);    /* store size of apk (include this word) in ap[0] */
          }
      else
          {
          memcpy ((BYTE *) &ap [apind], (BYTE *) &clk_line1.clock_type, sizeof(WORD));

          apind += (sizeof (WORD) / sizeof (WORD));
          /*      copy_bytes (sizeof (WORD), (BYTE *) &clk_line2.clock_type, (BYTE *) &ap [apind]);
          */
          memcpy ((BYTE *) &ap [apind], (BYTE *) &clk_line2.clock_type, sizeof (WORD));

          apind += (sizeof (WORD) / sizeof (WORD));

          ap [apind++] = TM_EOAP;  /* increment at end so index becomes size */
          ap [0]       = apind;    /* store size of apk (include this word) in ap[0] */
          }

      /* send set_clocking command to SMS's */
      send_sms_apk (ap, dev);
      sms_join (dev);
    }

  /* prepare has been done, clear out pattern_selected flag */
  sms_dist_data->pattern_selected = FALSE;

  return TRUE;
}

/*-h- static VOID sms_dist_start(WORD *chanlist, WORD pmline, WORD pm_syntax_sts, DEV_ENT *dev)
**
** start sms [[|wexpr     |] [ |source  | async ] on |pm     | line <wexpr>]
**             |set_expr  |    |measure |            |action |
**             |list_expr |
**
** Note: zero passed in for pmline in case where not specified in syntax 
**
** This function starts the specified waveform on the specified channels.  It is
** only used when the TC wants to start a waveform NOW, or to prime the SMS for
** starting from a PM line.  It is not used if the SMS is to be started from a
** pattern trigger.
** 
** Start will check to see if a prepare has already been done by checking if any
** selects have been executed since the last prepare/start .  If not, select will
** first call the sms_dist_prepare routine to perform the regular prepare
** functionality.  
** 
** Otherwise, start will just generate an action (trigger) to kick off the start
** of a pattern.  Currently, the pattern started will be the one prepared
** pattern.  
** 
** In the future, when multiple simultaneously prepared patterns are supported on
** a single pin, a start will start the "default" prepared pattern.  Another
** clause will also be added to the start statement allowing an already prepared
** pattern to be chosen (from among a group of already prepared patterns) for a
** group of pins, for multiple groups of pins, similar to the old prepare
** statement syntax.  This functionality requires that the specified patterns
** would be sent to the SMS's, whcih would adjust their trigger tables to call
** those patterns, before the action could be generated and the SMS's started.
** 
** If the "on pm line" clause is used, this function will preset the proper
** action (trigger) in the distribution board hardware, to be clocked in by the 
** PM.  If a channel set is also supplied along with this clause, the action
** tables in the SMS's will be modified so that only the given SMS channels will
** respond to the trigger.
*/
static BOOL sms_dist_start(WORD *chanlist, BOOL on_action, WORD action_num, BOOL use_pm, WORD pmline, START_MODE async_mode, DEV_ENT *dev)
{
  SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
  HEAD_ID_TYPE        hdnum = sms_dist_data->cur_head;
  WORD *c1adr = sms_dist_data->crate1_base;
  WORD *c2adr = sms_dist_data->crate2_base;
  WORD ap [MAX_SMS_COUNT+5];
  WORD apind = 0, chind = 0, listnum = 0;
  WORD sms_status[MAX_SMS_COUNT] = { 0 };

  if (!sms_dist_data->sms_dist_hw_known)
    {
      if (debug_sms_dist) pr (P_LOG,"sms_dist_start() called - ignoring because hardware config is not yet known\n");

      return FALSE;
    }

  if (!sms_dist_data->master_dist_bd_present)
    {
      if (debug_sms_dist) pr (P_LOG,"sms_dist_start() called - faulting because master SMS clk dist is not present\n");

      gen_fault (SMS_DIST_NO_MASTER_CLKDIST, NO);
      dev->flt_code = SMS_DIST_NO_MASTER_CLKDIST;
      return FALSE;
    }

#ifdef DEBUG_ON
  if (debug_sms_dist) pr (P_LOG,"sms_dist_start() called: pmline = %d\n", pmline);
#endif

  if (use_pm && ((pmline < 1) || (pmline > 8)))
    {
      gen_fault (SMS_DIST_BAD_PM_LINE, NO);
      dev->flt_code = SMS_DIST_BAD_PM_LINE;
      return FALSE;
    }

  if ( on_action && ((action_num < 1) || (action_num > 8)) )
    {
      gen_fault (SMS_DIST_INVALID_ACTION, NO);
      dev->flt_code = SMS_DIST_INVALID_ACTION;
      return FALSE;
    }

  /* if clock is not running, treat it as SYNC_MODE (start the clock) */
  async_mode = (s_d_clk_running) ? async_mode : SYNC_MODE;

  /* send 'start' command to SMSs */
  listnum = chanlist [0];

  if (listnum)
    {
      /*
      ** build action packet to send action packet SMS_START
      */
      DEBUG_CODE (print_tc_list("chanlist", chanlist));

      apind = 1;
      ap [apind++] = SMS_CH_LIST_RB;

      for (chind=0; chind <= listnum; chind++)
        {
          ap [apind++] = chanlist [chind];
        }

      DEBUG_CODE (print_tc_list ("ap[2]", &(ap[2])));
      ap [apind++] = SMS_START;
      ap [apind++] = (WORD) async_mode;
      ap [apind++] = TM_EOAP;
      ap [0]       = apind;  /* (word) size of data that follows plus this word */

      if(need_swap(dev->tmid))
          {
          /* all data have the same type */
          for (WORD ii=0; ii<apind; ii++)
              ap[ii] = SWAPS(ap[ii]);
          }
      /* send ap */
      send_sms_apk (ap, dev);

      /* wait response */
      read_sms_data (&sms_status, sizeof(WORD), dev);

#ifdef DEBUG_ON
      if (debug_sms_dist)
        {
          pr (P_LOG," sms_status ");

          for (apind=0; apind < MAX_SMS_COUNT; apind++)
            {
              pr (P_LOG," %d ", sms_status [apind]);
            }

          pr (P_LOG,"\n");
        }
#endif
    }


  /* async_mode is off */
  if (!async_mode)
    {
      /*
      ** Triggers are not currently available, so instead we must
      ** use gating clocks on as our synchronization method,
      ** so we gate clocks off in prepare and get them on in start
      */
      s_d_clk_running = TRUE;

      if( using_sim )
          return TRUE; /* following code only for tester, so nothing for simulator */
          
      /* #if defined (SUN_TCOS) */

      if ( sms_dist_data->master_dist_bd_present )
        {
          /* enables the fifo's write and read clock  */
          *(c1adr + S_D_ACTION_FIFO_CTR) = s_d_action_fifo_ctrl = ( CLEAR_ACTION_FIFO 
                                                                    | FIFO_WCLK_ENBL 
                                                                    | FIFO_RCLK_ENBL );
        }

      if ( sms_dist_data->slave_dist_bd_present )
        {
          /* enables the fifo's write and read clock  */
          *(c2adr + S_D_ACTION_FIFO_CTR) = s_d_action_fifo_ctrl = ( CLEAR_ACTION_FIFO 
                                                                    | FIFO_WCLK_ENBL 
                                                                    | FIFO_RCLK_ENBL );
        }

      if ( use_pm )
        {
          if ( sms_dist_data->master_dist_bd_present )
            {
              /* reset pm gate flop */
              *(c1adr + S_D_INIT_PM_GATE) = INIT_PM_GATE | BLOCK_PM_GATE; 
              
              /* set pm line used as gate trigger */
              *(c1adr + S_D_ACTION_SEL) = s_d_action_sel = ( ((pmline-1)<<2) | TC_ACTION_PM_SYNC );
              
              /* set S_D_START_ACTION_VAL to no action */
              *(c1adr + S_D_START_ACTION_VAL) = s_d_start_action_val = 0x0;
              
              /* set up head info for actions;  defaults to head 1 on pwr up  */
              *(c1adr + S_D_ACTION_CTR) = s_d_action_ctrl = ((2==hdnum) ? ACTION_HEAD_2 : ACTION_HEAD_1) ;
              
              /* reset pm gate flop */
              *(c1adr + S_D_INIT_PM_GATE) = 0x0;

              /* set all clk src gates to be gates by pm line */
              *(c1adr + S_D_GBL_SRC1_CTR) = s_d_gbl_src1_ctrl = SRC_CTR_PM_GATE;
              *(c1adr + S_D_GBL_SRC2_CTR) = s_d_gbl_src2_ctrl = SRC_CTR_PM_GATE;
              *(c1adr + S_D_LCL_SRC_CTR)  = s_d_lcl_src_ctrl  = SRC_CTR_PM_GATE;

              /* note that pm clk line must be set to clocking line #, not gating pm line # */
              *(c1adr + S_D_PM_SRC_CTR)   = s_d_pm_src_ctrl   = (((sms_dist_data->pm_clk_line-1) << 3) | SRC_CTR_PM_GATE);

            }

          /* piggy back the pmline info for status display purposes */
          s_d_gbl_src1_ctrl += pmline;
          s_d_gbl_src2_ctrl += pmline;
          s_d_lcl_src_ctrl  += pmline;
          s_d_pm_src_ctrl   = SRC_CTR_PM_GATE + pmline;

        }
      else if ( on_action )
        {
          if ( sms_dist_data->master_dist_bd_present )
            {
              /* reset pm gate flop */
              *(c1adr + S_D_INIT_PM_GATE) = INIT_PM_GATE | BLOCK_PM_GATE; 
              
              /* set to ASYNC_ACTION for start on action */
              *(c1adr + S_D_ACTION_SEL) = s_d_action_sel = ( ASYNC_ACTION );
              
              /* set S_D_START_ACTION_VAL */
              *(c1adr + S_D_START_ACTION_VAL) = s_d_start_action_val = ( (action_num-1) 
                                                                         | START_ON_ACTION_BIT);
              
              /* set up head info for actions;  defaults to head 1 on pwr up  */
              *(c1adr + S_D_ACTION_CTR) = s_d_action_ctrl = ( CLEAR_FOR_ACTIONS 
                                                              | ((2==hdnum) ? ACTION_HEAD_2 : ACTION_HEAD_1) );
              
              /* reset pm gate flop */
              *(c1adr + S_D_INIT_PM_GATE) = 0x0;
              
              /* set all clk src gates to be gates by pm line */
              *(c1adr + S_D_GBL_SRC1_CTR) = s_d_gbl_src1_ctrl = SRC_CTR_PM_GATE;
              *(c1adr + S_D_GBL_SRC2_CTR) = s_d_gbl_src2_ctrl = SRC_CTR_PM_GATE;
              *(c1adr + S_D_LCL_SRC_CTR)  = s_d_lcl_src_ctrl  = SRC_CTR_PM_GATE;

              /* note that pm clk line must be set to clocking line #, not gating pm line # */
              *(c1adr + S_D_PM_SRC_CTR)   = s_d_pm_src_ctrl   = (((sms_dist_data->pm_clk_line-1) << 3) | SRC_CTR_PM_GATE);

            }

          /* piggy back the pmline info for status display purposes */
          s_d_gbl_src1_ctrl += action_num;
          s_d_gbl_src2_ctrl += action_num;
          s_d_lcl_src_ctrl  += action_num;
          s_d_pm_src_ctrl   = SRC_CTR_ACTION_GATE + action_num;

        }
      else
        {
          if ( sms_dist_data->master_dist_bd_present )
            {
              /* enable all clocks now */
              *(c1adr + S_D_GBL_SRC1_CTR) = s_d_gbl_src1_ctrl = SRC_CTR_CLK_ENBL;
              *(c1adr + S_D_GBL_SRC2_CTR) = s_d_gbl_src2_ctrl = SRC_CTR_CLK_ENBL;
              *(c1adr + S_D_LCL_SRC_CTR)  = s_d_lcl_src_ctrl  = SRC_CTR_CLK_ENBL;

              /* note that pm clk line must be set to clocking line #, not gating pm line # */
              *(c1adr + S_D_PM_SRC_CTR)   = s_d_pm_src_ctrl   = (((sms_dist_data->pm_clk_line-1) << 3) | SRC_CTR_CLK_ENBL );
            }
	}
      /* #endif */
    }
    else
    {
      if( using_sim )
          return TRUE; /* following code only for tester, so nothing for simulator */

      if ( sms_dist_data->master_dist_bd_present )
      {
          /* enable all clocks now */
          *(c1adr + S_D_GBL_SRC1_CTR) = s_d_gbl_src1_ctrl = SRC_CTR_CLK_ENBL;
          *(c1adr + S_D_GBL_SRC2_CTR) = s_d_gbl_src2_ctrl = SRC_CTR_CLK_ENBL;
          *(c1adr + S_D_LCL_SRC_CTR)  = s_d_lcl_src_ctrl  = SRC_CTR_CLK_ENBL;

    	  /* note that pm clk line must be set to clocking line #, not gating pm line # */
    	  *(c1adr + S_D_PM_SRC_CTR)   = s_d_pm_src_ctrl   = (((sms_dist_data->pm_clk_line-1) << 3) | SRC_CTR_CLK_ENBL );
      }	  
    }
  return TRUE;
}

/*-h- static VOID sms_dist_set_lcl_clk(DOUBLE freq, DEV_ENT *dev)
**
** set sms local clock to <dexpr>   
**
** This function set the SMS local PTS to the specified value
*/
static BOOL sms_dist_set_lcl_clk(DOUBLE freq, DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    COUNT place;
    DOUBLE remainder, power=100000000000.0;
    WORD result;
    WORD digits[5] = {0};

    if (!sms_dist_data->sms_dist_hw_known)
        {
        if (debug_sms_dist)
            pr (P_LOG,"sms_dist_set_lcl_clk() called - ignoring because hardware config is not yet known\n");
        return FALSE;
        }

    if (!sms_dist_data->master_dist_bd_present)
        {
        if (debug_sms_dist)
            pr (P_LOG,"sms_dist_set_lcl_clk() called - faulting because master SMS clk dist is not present\n");
        gen_fault(SMS_DIST_NO_MASTER_CLKDIST, NO);
        dev->flt_code = SMS_DIST_NO_MASTER_CLKDIST;
        return FALSE;
        }

#ifdef DEBUG_ON
    if (debug_sms_dist)
        pr (P_LOG,"sms_dist_set_lcl_clk() called: freq = %e\n", freq);
#endif

    /*
    ** check that freq is not out of our range
    */
    if ((freq >= 10*power) || (freq <= 0.0))
        {
        pr (P_LOG,"Error: freq value out of range\n");
        gen_fault(SMS_DIST_BAD_FREQ, NO);
        dev->flt_code = SMS_DIST_BAD_FREQ;
        return FALSE;
        }

    sms_dist_data->pts_freq = freq;

    /*
    ** Convert freq to BCD format to send to registers
    */
    remainder = freq;
    for (place = 14; place >= 0; place--)
        {
        result = (WORD)(floor((remainder/power)));
        digits[place/3] |= (result<<(4*(place%3)));
        remainder -= (result*power);
        power /= 10.0;
        }

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"number: %f\n", freq);
        for (place = 0; place <= 4; place ++)
            {
            pr (P_LOG,"digits[%d] = %d (0x%03x)\n", place, digits[place], digits[place]);
            }
        }
#endif

    /* #if defined( SUN_TCOS ) */

    if( !using_sim )
        {
        if ( sms_dist_data->master_dist_bd_present )
            {
            *(sms_dist_data->crate1_base + S_D_LCL_PTS_mHz) = ~digits[0];  /* milliHertz */
            *(sms_dist_data->crate1_base + S_D_LCL_PTS_Hz)  = ~digits[1];  /* Hertz */
            *(sms_dist_data->crate1_base + S_D_LCL_PTS_kHz) = ~digits[2];  /* KiloHertz */
            *(sms_dist_data->crate1_base + S_D_LCL_PTS_MHz) = ~digits[3];  /* MegaHertz */
            *(sms_dist_data->crate1_base + S_D_LCL_PTS_GHz) = ~digits[4];  /* GigaHertz */
        
            *(sms_dist_data->crate1_base + S_D_LCL_PTS_LD) = 1;  /* clock value */
            *(sms_dist_data->crate1_base + S_D_LCL_PTS_LD) = 0;  /*  into PTS   */
        
            /* enable PTS clk input */
            *(sms_dist_data->crate1_base + S_D_LCL_SRC_CTR) = s_d_lcl_src_ctrl = SRC_CTR_CLK_ENBL;  
            }
        }
    /* #endif */ /* TCOS */

    return TRUE;
    }


/*-h- static BOOL sms_dist_set_clk_line(WORD clk_line, WORD clk_src,
**                                       WORD pmline, DEV_ENT *dev)
**
** connect sms clock line |1 | to |master clock source1 |
**                        |2 | to |master clock source2 |
**                                |local sms clock      |
**                                |pm line <wexpr>      |
**
** This function connects the chosen clock line to the chosen source.
** 
** Note: zero passed in for pmline in case where not specified in syntax 
*/
static BOOL sms_dist_set_clk_line(WORD clk_line, WORD clk_src,
                                   WORD pmline, DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    WORD *c1adr = sms_dist_data->crate1_base;
    WORD c1line_reg_offset, c2line_reg_offset;

    if (!sms_dist_data->sms_dist_hw_known)
        {
        if (debug_sms_dist)
            pr (P_LOG,"sms_dist_set_clk_line() called - ignoring because hardware config is not yet known\n");
        return FALSE;
        }

    if (!sms_dist_data->master_dist_bd_present)
        {
        if (debug_sms_dist)
            pr (P_LOG,"sms_dist_set_clk_line() called - faulting because master SMS clk dist is not present\n");
        gen_fault(SMS_DIST_NO_MASTER_CLKDIST, NO);
        dev->flt_code = SMS_DIST_NO_MASTER_CLKDIST;
        return FALSE;
        }

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"sms_dist_set_clk_line() called.\n");
        pr (P_LOG,"  clk_line = %d  clk_src = %d  pmline = %d\n", clk_line, clk_src, pmline);
        }
#endif

    if ((clk_line != SMS_CLK_LINE_1 && clk_line != SMS_CLK_LINE_2) ||
        (clk_src != MASTER_CLOCK_1 && clk_src != MASTER_CLOCK_2 &&
         clk_src != SMS_LOCAL_CLOCK && clk_src != PACEMAKER_CLOCK))
        {
        gen_fault(SMS_DIST_BAD_APK, NO);
        dev->flt_code = SMS_DIST_BAD_APK;
        return FALSE;
        }

    if ((clk_src == PACEMAKER_CLOCK) && ((pmline < 1) || (pmline > 8)))
        {
        gen_fault(SMS_DIST_BAD_PM_LINE, NO);
        dev->flt_code = SMS_DIST_BAD_PM_LINE;
        return FALSE;
        }

    sms_dist_data->clk_line[clk_line].clock_type = clk_src;

    if (clk_line == SMS_CLK_LINE_1)
        {
        c1line_reg_offset = S_D_CR1_CK1_CTR;
        c2line_reg_offset = S_D_CR2_CK1_CTR;
        }
    else  /* (clk_line = SMS_CLK_LINE_2) */
        {
        c1line_reg_offset = S_D_CR1_CK2_CTR;
        c2line_reg_offset = S_D_CR2_CK2_CTR;
        }

    switch (clk_src)
        {
        case MASTER_CLOCK_1:
            
            /* #if defined( SUN_TCOS ) */
            if( !using_sim )
                {
                if ( sms_dist_data->master_dist_bd_present )
                    {
                    *(c1adr + c1line_reg_offset) = (GBL_SOURCE1 | CR_CLK_CTR_ENBL);
                    }
                if ( sms_dist_data->slave_dist_bd_present )
                    {
                    *(c1adr + c2line_reg_offset) = (GBL_SOURCE1 | CR_CLK_CTR_ENBL);
                    }
                }
            /* #endif */
            break;
        case MASTER_CLOCK_2:
            /* #if defined( TCOS ) | defined( SUN_TCOS ) */
            if( !using_sim )
                {
                if ( sms_dist_data->master_dist_bd_present )
                    {
                    *(c1adr + c1line_reg_offset) = (GBL_SOURCE2 | CR_CLK_CTR_ENBL);
                    }
                if ( sms_dist_data->slave_dist_bd_present )
                    {
                    *(c1adr + c2line_reg_offset) = (GBL_SOURCE2 | CR_CLK_CTR_ENBL);
                    }
                }
            /* #endif */
            break;
        case SMS_LOCAL_CLOCK:
            /* #if defined( TCOS ) | defined( SUN_TCOS ) */
            if( !using_sim )
                {
                if ( sms_dist_data->master_dist_bd_present )
                    {
                    *(c1adr + c1line_reg_offset) = (LCL_PTS_SOURCE | CR_CLK_CTR_ENBL);
                    }
                if ( sms_dist_data->slave_dist_bd_present )
                    {
                    *(c1adr + c2line_reg_offset) = (LCL_PTS_SOURCE | CR_CLK_CTR_ENBL);
                    }
                }
            /* #endif */
            break;
        case PACEMAKER_CLOCK:
            sms_dist_data->pm_clk_line = pmline;
            /* #if defined( SUN_TCOS ) */
            if( !using_sim )
                {
                if ( sms_dist_data->master_dist_bd_present )
                    {
                    *(c1adr + c1line_reg_offset) = (PACEMAKER_SOURCE | CR_CLK_CTR_ENBL);
                    }
                if ( sms_dist_data->slave_dist_bd_present )
                    {
                    *(c1adr + c2line_reg_offset) = (PACEMAKER_SOURCE | CR_CLK_CTR_ENBL);
                    }
                }
            /* #endif */
            break;
        }

    return TRUE;
    }




/*-h- static BOOL sms_dist_get_clk_info(TM_CLK_INFO clk_info, DEV_ENT *dev)
**
*/
static BOOL sms_dist_get_clk_info(TM_CLK_INFO clk_info, DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);

#ifdef DEBUG_ON
    if (debug_sms_dist)
        pr (P_LOG,"sms_dist_get_clk_info() called.\n");
#endif

    sms_dist_data->gbl_clk_src_inf = clk_info;

    return TRUE;
    }


/*-h- static VOID sms_dist_restore_state(DEV_ENT *dev, WORD state_num)
**
*/
static VOID sms_dist_restore_state(DEV_ENT *dev, WORD state_num, BOOL systemState)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    SMS_DIST_STATE      *state_ptr;

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"sms_dist_restore_state(): state num %d\n", state_num);
        }
#endif /** DEBUG **/

    state_ptr = (CAST_OK SMS_DIST_STATE *)tc_tm_state(sms_dist_data->ss_table_ptr,
                                              state_num,
                                              TM_SMS_DIST);
      
    if (state_ptr)
        {
    /*
    **   *sms_dist_data->cur_state_ptr = *state_ptr; 
        */
        sms_dist_data->clk_line[SMS_CLK_LINE_1] = state_ptr->stored_line[SMS_CLK_LINE_1];
        sms_dist_data->clk_line[SMS_CLK_LINE_2] = state_ptr->stored_line[SMS_CLK_LINE_2];
        }
    else
        {
        dev->flt_code = tc_glb_err;
        }

    /*
    ** no need to prepare, if no sms is selected. 
    */
    if ( systemState )
    {
        sms_dist_prepare ( sms_ch_list_ss, SYNC_MODE, dev );
    }
    else
    {
        if ( sms_dist_glbl_list[0] )
        {
            /* setting async_mode to FALSE(=SYNC_MODE) */
            sms_dist_prepare ( sms_dist_glbl_list, SYNC_MODE, dev );    
        }
    }

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"sms_dist_restore_state(): done\n");
        }
#endif /** DEBUG_ON **/
    }


/*-h- static VOID sms_dist_store_state(DEV_ENT *dev, WORD state_num)
**
*/
static VOID sms_dist_store_state(DEV_ENT *dev, WORD state_num)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    SMS_DIST_STATE      *state_ptr = NULL;
      
#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"sms_dist_store_state(): state num %d\n", state_num);
        }
#endif /** DEBUG **/

    state_ptr = (CAST_OK SMS_DIST_STATE *)tc_tm_state(sms_dist_data->ss_table_ptr,
                                              state_num,
                                              TM_SMS_DIST);
    if (state_ptr)
        {
        /**   *state_ptr = *sms_dist_data->cur_state_ptr; **/
        state_ptr->stored_line[SMS_CLK_LINE_1] = sms_dist_data->clk_line[SMS_CLK_LINE_1];
        state_ptr->stored_line[SMS_CLK_LINE_2] = sms_dist_data->clk_line[SMS_CLK_LINE_2];
        }
    else
        {
        dev->flt_code = tc_glb_err;
        }
      
#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"sms_dist_store_state(): done\n");
        }
#endif /** DEBUG_ON **/
    }


/*-h- static VOID sms_dist_allot_ss(DEV_ENT *dev, WORD state_count)
**
*/
static VOID sms_dist_allot_ss(DEV_ENT *dev, WORD state_count)
    {
    }


/*-h- static VOID sms_dist_hw_info(DEV_ENT *dev)
**
** Takes info sent from finalize_rrt to set the board addresses and presence of
** the master and slave clk dist boards, also sets sms_dist_hw_known true and
** calls sms_dist_init to initialize the driver now that we know our hardware
*/
static VOID sms_dist_hw_info (DEV_ENT *dev)
{
  COUNT i, j;
  SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);

  sms_dist_data->master_dist_bd_present = *sms_dist_ap.wptr++;
  AP_LWORD (sms_dist_ap.lptr, sms_dist_data->crate1_base);

  sms_dist_data->slave_dist_bd_present =  *sms_dist_ap.wptr++;
  AP_LWORD (sms_dist_ap.lptr, sms_dist_data->crate2_base);

  for (i = 0, j = 0; i < MAX_SMS_COUNT; i++)
    {
      sms_dist_data->channelMap[i].crateType   = *sms_dist_ap.wptr++;
      sms_dist_data->channelMap[i].boardNumber = *sms_dist_ap.wptr++;

      switch (sms_dist_data->channelMap[i].crateType) /* master/slave/not defined */
        {
          case SMS_MASTER_CRATE:
          case SMS_SLAVE_CRATE:
            sms_working_ch_list [j+1] = i+1; /* save active channel */
            j++;
            break;

          case SMS_UNDEFINED_CRATE:
            break;
        }
    }

  sms_working_ch_list [0] = j; /* save number of working channels */
    
  /* #if !defined (SUN_TCOS) */
  if( using_sim )
      {

      sms_dist_data->crate1_base = (WORD *)NULL;
      sms_dist_data->crate2_base = (WORD *)NULL;
      }
  /* #endif */  /* !defined( SUN_TCOS ) */

#ifdef DEBUG_ON
  if (debug_sms_dist)
    {
      pr (P_LOG,">SMS_DIST: dist board 1 (master) info: (pres: %s)  addr: 0x%lx\n",
             sms_dist_data->master_dist_bd_present?"YES":"NO", (LWORD)sms_dist_data->crate1_base);
      pr (P_LOG,">SMS_DIST: dist board 2 (slave) info: (pres: %s)  addr: 0x%lx\n",
             sms_dist_data->slave_dist_bd_present?"YES":"NO", (LWORD)sms_dist_data->crate2_base);
    }
#endif

  sms_dist_data->sms_dist_hw_known = TRUE;

  /*
  ** Hardware information is now set up.  Initialize the driver.
  */
#ifdef DEBUG_ON
  if (debug_sms_dist) pr (P_LOG,">SMS_DIST: calling sms_dist_init() from sms_dist_hw_info()\n");
#endif
  sms_dist_init (dev);
}


/*-h- static VOID sms_dist_status(DEV_ENT *dev)
**
*/
static VOID sms_dist_status(DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    SMS_DIST_STATUS_BUF *sms_dist_status_buf_ptr = &(sms_dist_data->status_buf);
    SMS_DIST_BOARD_STATUS *sd_info = &(sms_dist_data->status_buf.sms_dist_status);
    WORD *c1adr = sms_dist_data->crate1_base;
    WORD action_fifo_status = 0x0;

    sd_info->clk_line_1.clock_line_num = SMS_CLK_LINE_1;
    sd_info->clk_line_1.clock_source = sms_dist_data->clk_line[SMS_CLK_LINE_1].clock_type;
    sd_info->clk_line_1.clock_rate  = ( ( sd_info->clk_line_1.clock_source == PACEMAKER_CLOCK ) ?
                    pm1_frequency : sms_dist_get_clk_rate(sd_info->clk_line_1.clock_source, dev) );
    sd_info->clk_line_1.clock_flt_rate = (FLOAT)sd_info->clk_line_1.clock_rate;
    sd_info->clk_line_1.clock_status = (WORD)0x04;
    if (c1adr)
        switch (sd_info->clk_line_1.clock_source)
            {
            case MASTER_CLOCK_1:
                sd_info->clk_line_1.clock_status = s_d_gbl_src1_ctrl;
                break;
            case MASTER_CLOCK_2:
                sd_info->clk_line_1.clock_status = s_d_gbl_src2_ctrl;
                break;
            case SMS_LOCAL_CLOCK:
                sd_info->clk_line_1.clock_status = s_d_lcl_src_ctrl;
                break;
            case PACEMAKER_CLOCK:
                sd_info->clk_line_1.clock_status = s_d_pm_src_ctrl;
                break;
            }

    sd_info->clk_line_2.clock_line_num = SMS_CLK_LINE_2;
    sd_info->clk_line_2.clock_source = sms_dist_data->clk_line[SMS_CLK_LINE_2].clock_type;
    sd_info->clk_line_2.clock_rate  = ( ( sd_info->clk_line_2.clock_source == PACEMAKER_CLOCK ) ?
                    pm2_frequency : sms_dist_get_clk_rate(sd_info->clk_line_2.clock_source, dev) );
    sd_info->clk_line_2.clock_flt_rate = (FLOAT)sd_info->clk_line_2.clock_rate;
    sd_info->clk_line_2.clock_status = (WORD)0x04;
    if (c1adr)
        switch (sd_info->clk_line_2.clock_source)
            {
            case MASTER_CLOCK_1:
                sd_info->clk_line_2.clock_status = s_d_gbl_src1_ctrl;
                break;
            case MASTER_CLOCK_2:
                sd_info->clk_line_2.clock_status = s_d_gbl_src2_ctrl;
                break;
            case SMS_LOCAL_CLOCK:
                sd_info->clk_line_2.clock_status = s_d_lcl_src_ctrl;
                break;
            case PACEMAKER_CLOCK:
                sd_info->clk_line_2.clock_status = s_d_pm_src_ctrl;
                break;
            }

    /* #if defined (TCOS) | defined (SUN_TCOS) */
    if( !using_sim )
        {
    /* read back the status of the action fifo from the register */
    if ( sms_dist_data->master_dist_bd_present )
      {
        action_fifo_status = *(c1adr + S_D_ACTION_FIFO_CTR);

        if ( action_fifo_status & SMS_DIST_ACTION_FIFO_EMPTY )
          {
            action_fifo_status = SMS_DIST_ACTION_FIFO_EMPTY;
          }
        else if ( action_fifo_status & SMS_DIST_ACTION_FIFO_FULL )
          {
            action_fifo_status = SMS_DIST_ACTION_FIFO_FULL;
          }
        else
          {
            action_fifo_status = 0x00;
          }
      }
        }
    /* #endif */ /** TCOS **/
    sd_info->action_fifo_status = action_fifo_status;

    /**************************************************/
    /** set up the pointers for sms_dist_send_data() **/
    /**************************************************/
    sms_dist_status_buf_ptr->size = sizeof (SMS_DIST_STATUS_BUF) - sizeof (LWORD); /* all but size field (includes pad) */
    sms_dist_data->buffer_pointer = (LWORD *)sms_dist_status_buf_ptr;
    }


/*-h- static VOID send_sms_apk(WORD *apk, DEV_ENT *dev)
**
** Sends action packet pointed to by apk to SMS.
*/
static VOID send_sms_apk(WORD *apk, DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    DEV_ENT *sms_dev;

    sms_dev = get_sms_dev(dev);
    if (!sms_dev)
        {
        if (debug_sms_dist)
            pr (P_LOG,"    SMS is not present!!!???\n");

        gen_fault(SMS_DIST_SMS_NOT_PRESENT, NO);
        dev->flt_code = SMS_DIST_SMS_NOT_PRESENT;
        return;
        }

    /*
    ** Send the action packet.
    */
    (*(sms_dev->apdisp))(apk, sms_dev);
    }


/*-h- static VOID read_sms_data(VOID *destbuf, WORD buflen, DEV_ENT *dev);
**
** Sends action packet pointed to by apk to SMS.
*/
static VOID read_sms_data(VOID *destbuf, WORD buflen, DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    DEV_ENT *sms_dev;

    sms_dev = get_sms_dev(dev);
    if (!sms_dev)
        {
        if (debug_sms_dist)
            pr (P_LOG,"    SMS is not present!!!???\n");

        gen_fault(SMS_DIST_SMS_NOT_PRESENT, NO);
        dev->flt_code = SMS_DIST_SMS_NOT_PRESENT;
        return;
        }

    /*
    ** Read the data from the SMS's
    */
    /* ENDIAN_ISSUE  - The swap flag should not always be zero */
    read_data(sms_dev, destbuf, buflen, NEW_RD_SPARSE_ARRAY, 0);
    }


/*-h- static LWORD sms_join(DEV_ENT *dev)
**
*/
static LWORD sms_join(DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    /*    DEV_ENT tm_dev_list[MAX_HEAD_NUM * TM_TABLE_SIZE];*/
    MC_LIST_MEMBER  tm_list [TM_TABLE_SIZE] ;
    WORD local_tmid_list[2];

    local_tmid_list[0] = 1;
    local_tmid_list[1] = TM_SMS;
    
    make_tm_list(local_tmid_list, tm_list);
    return 0;   // M64BIT_UNUSED_CODE ??
    }


/*-h- static DEV_ENT *get_sms_dev(DEV_ENT *dev)
**
*/
static DEV_ENT *get_sms_dev(DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    HEAD_ID_TYPE hdnum = sms_dist_data->cur_head;
    DEV_ENT *sms_dev;

#ifdef DEBUG_ON
    if (debug_sms_dist) 
        pr (P_LOG,">get_sms_dev() called: %s head %d\n", tmid_to_tmname(TM_SMS), hdnum);
#endif

    /*
    ** Look up SMS dev struct in TC resource table
    */
    sms_dev = &(resources.restab[TM_SMS]);
    if (!sms_dev)
        {
        if (debug_sms_dist)
            pr (P_LOG,"    SMS is not present!!!???\n");

        gen_fault(SMS_DIST_SMS_NOT_PRESENT, NO);
        dev->flt_code = SMS_DIST_SMS_NOT_PRESENT;
        return (DEV_ENT *)NULL;
        }

    /*
    ** Verify that TM_SMS is present.  (It should be since we aren't loaded otherwise)
    */
    if (!sms_dev->loaded)
        {
        if (debug_sms_dist)
            pr (P_LOG,"    SMS is not present!!!???\n");

        gen_fault(SMS_DIST_SMS_NOT_PRESENT, NO);
        dev->flt_code = SMS_DIST_SMS_NOT_PRESENT;
        return (DEV_ENT*)NULL;
        }

    return sms_dev;
    }


/*-h- static DOUBLE sms_dist_get_clk_rate(WORD clk_src, DEV_ENT *dev)
**
** returns clock rate setting for given clock source
*/
static DOUBLE sms_dist_get_clk_rate(WORD clk_src, DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    DOUBLE              rate;

    switch (clk_src)
        {
        case MASTER_CLOCK_1:
            return sms_dist_data->gbl_clk_src_inf.source1_freq;
        case MASTER_CLOCK_2:
	  if ( sms_dist_data->gbl_clk_src_inf.src2_div > 0 )
	    {
	      rate = sms_dist_data->gbl_clk_src_inf.source2_freq /
		sms_dist_data->gbl_clk_src_inf.src2_div;
	    }
	  else
	    {
	      rate = 0.0;
	    }
	  return rate;
        case SMS_LOCAL_CLOCK:
            return sms_dist_data->pts_freq;
        case PACEMAKER_CLOCK: /* don't know clk rate for PM */
            return 0.0;   /* unknown clk rate */
        default:
            return 0.0;   /* unknown src */
        }
    }


/*-h- static BOOL sms_dist_choose_clocking(WORD *chanlist, SMS_CLKREQ *clkreq,
**                                          SMS_CLKINFO *clk_line1, SMS_CLKINFO *clk_line2,
**                                          DEV_ENT *dev)
**
** For every channel in chanlist, look at its request data and try to match it
** to the available clocking choices
**
** TODO: put in divider check to make sure it doesn't go over 1,000,000
*/
static BOOL sms_dist_choose_clocking(WORD *chanlist, SMS_CLKREQ *clkreq,
                                      SMS_CLKINFO *clk_line1, SMS_CLKINFO *clk_line2,
                                      DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    WORD line1_type = sms_dist_data->clk_line[SMS_CLK_LINE_1].clock_type;
    WORD line2_type = sms_dist_data->clk_line[SMS_CLK_LINE_2].clock_type;
    WORD listct = chanlist[0];
    WORD chind = 0, bank;
    BOOL can_set_line1 = TRUE, can_set_line2 = TRUE;
    BOOL check_lcl_clk = FALSE;  /* is local PTS available? */
    BOOL pm_connected = FALSE;  /* is a pm line connected to us? */
    BOOL cant_match = FALSE;  /* set when we hit a request we can't handle */
    DOUBLE  actionBusRate = 200000000.0;
    WORD    actionBusDivider = 0;

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"sms_dist_choose_clocking() called.\n");
        pr (P_LOG,"    listct = %d\n", listct);
        }
#endif

    /*
    ** for both lines, we'll only set them if they are master clocks.
    ** We may want to extend this to the PTS at some point, but for
    ** now if a user selects the PTS or PM for a line, we'll lock in that line
    ** in...  To track this, (and clock lines as we choose them)
    ** we'll set the can_set_line* flags to FALSE in these cases.
    */

    switch (line1_type)
        {
        case SMS_LOCAL_CLOCK:
            check_lcl_clk = TRUE;
            can_set_line1 = FALSE;
            break;
        case PACEMAKER_CLOCK:
            pm_connected = TRUE;
            /* can_set_line1 = FALSE; */
            break;
        }

    switch (line2_type)
        {
        case SMS_LOCAL_CLOCK:
            check_lcl_clk = TRUE;
            can_set_line2 = FALSE;
            break;
        case PACEMAKER_CLOCK:
            pm_connected = TRUE;
            /* can_set_line2 = FALSE; */
            break;
        }

    /*
    ** Loop through all channels in chanlist, matching src and msr requests
    ** for each chan
    */
    for (chind=1; ((chind <= listct) && !cant_match); chind++)
        {
        bank = chanlist[chind] - 1;  /* bank is channel - 1 */

        /*
        ** match src samp rate request
        */
        if (!sms_dist_matchup_clockrate(clkreq[ 3 * bank ], 
                check_lcl_clk, &pm_connected, &can_set_line1, &can_set_line2, dev))
            {
            cant_match = TRUE;
            break;
            }

        /*
        ** match msr seq rate request
        */
        if (!sms_dist_matchup_clockrate(clkreq[ 3 * bank + 1 ], 
                check_lcl_clk, &pm_connected, &can_set_line1, &can_set_line2, dev))
            {
            cant_match = TRUE;
            break;
            }

	/*
	** find the min rate and set it to actionBusRate 
	*/

	if ( clkreq[3*bank].samp_rate > (DOUBLE)1.0 )
	{
	    /* make sure that sample_rate is not zero, by comparing */
	    /* against some small number: 1hz should be small enough */
	    actionBusRate = ( clkreq[3*bank].samp_rate < actionBusRate ) ? clkreq[3*bank].samp_rate : actionBusRate;
	}

	if ( clkreq[3*bank + 1].samp_rate > (DOUBLE)1.0 )
	{
	    /* make sure that sample_rate is not zero, by comparing */
	    /* against some small number: 1hz should be small enough */
	    actionBusRate = ( clkreq[3*bank + 1].samp_rate < actionBusRate ) ? clkreq[3*bank + 1].samp_rate : actionBusRate;
	}
	

        /*
        ** match msr samp rate request
        */
        if (!sms_dist_matchup_clockrate(clkreq[ 3 * bank + 2 ], 
                check_lcl_clk, &pm_connected, &can_set_line1, &can_set_line2, dev))
            {
            cant_match = TRUE;
            break;
            }
        }

    /*
    ** rate matching loop has exited ... did we fail to get any matches?
    */
    if (cant_match == TRUE)
        {
	  pr (P_LOG, "ch:%d  src_rate:%f  msr_rate:%f  msr_samp_rate:%f\n", 
		   bank+1, 
		   clkreq[3*bank].samp_rate, 
		   clkreq[3*bank+1].samp_rate, 
		   clkreq[3*bank+2].samp_rate);
          return (FALSE);
        }

    /*
    ** Fill in the clock line information sent to the SMS's
    ** Note that we continue on as normal here even if we failed
    ** to get a match.  This is so we will still send the apk
    ** the SMS expects so things remain sane.  (The fault will
    ** still happen, and execution will still stop)
    */
    clk_line1->line_num = SMS_CLK_LINE_1;
    clk_line1->clock_type = sms_dist_data->clk_line[SMS_CLK_LINE_1].clock_type;
    clk_line1->clock_rate = ( ( clk_line1->clock_type == PACEMAKER_CLOCK ) ?
                  pm1_frequency : sms_dist_get_clk_rate(clk_line1->clock_type, dev) );

    clk_line2->line_num = SMS_CLK_LINE_2;
    clk_line2->clock_type = sms_dist_data->clk_line[SMS_CLK_LINE_2].clock_type;
    clk_line2->clock_rate = ( ( clk_line2->clock_type == PACEMAKER_CLOCK ) ?
                  pm2_frequency : sms_dist_get_clk_rate(clk_line2->clock_type, dev) );

    /*
    ** clocks resolved successfully, now set up the action bus clk
    */
    if ( actionBusRate > (DOUBLE) 1.0 )
      {
	actionBusDivider = (WORD) ( IROUND(sms_dist_data->gbl_clk_src_inf.source1_freq / actionBusRate) - (LWORD)1 );

	/* to ensure, it is truely less than the min frequency */
	/* actionBusDivider += 1; */

#ifdef DEBUG_ON
	if (debug_sms_dist)
	  {
	    pr (P_LOG,"ActionBusClkRate : %f\n", actionBusRate);
	    pr (P_LOG,"loading divider : [0x84]0x%04x  [0x86]0x%04x\n", actionBusDivider, (actionBusDivider>>16));
	  }
#endif
        /* #if defined (TCOS) | defined (SUN_TCOS) */

        if( using_sim )
            return (TRUE); /* nothing for simulator */
        if ( sms_dist_data->master_dist_bd_present )
          {
            /* write the divider to register */
            *(sms_dist_data->crate1_base + S_D_SYNC_DIV_A) = actionBusDivider;
            *(sms_dist_data->crate1_base + S_D_SYNC_DIV_B) = (actionBusDivider >> 16);
            
            /* load the counter */
            *(sms_dist_data->crate1_base + S_D_SYNC_CTR)   = SYNC_DIV_STEP_SEL;
            *(sms_dist_data->crate1_base + S_D_SYNC_CTR)   = (SYNC_DIV_STEP_SEL | SYNC_DIV_STEP);
            *(sms_dist_data->crate1_base + S_D_SYNC_CTR)   = 0x0000;

            /* enable counter for run */
            *(sms_dist_data->crate1_base + S_D_SYNC_CTR)   = SYNC_DIV_LOAD;
          }

	if ( sms_dist_data->slave_dist_bd_present )
          {
            /* write the divider to register */
            *(sms_dist_data->crate2_base + S_D_SYNC_DIV_A) = actionBusDivider;
            *(sms_dist_data->crate2_base + S_D_SYNC_DIV_B) = (actionBusDivider >> 16);

            /* load the counter */
            *(sms_dist_data->crate2_base + S_D_SYNC_CTR)   = SYNC_DIV_STEP_SEL;
            *(sms_dist_data->crate2_base + S_D_SYNC_CTR)   = (SYNC_DIV_STEP_SEL | SYNC_DIV_STEP);
            *(sms_dist_data->crate2_base + S_D_SYNC_CTR)   = 0x0000;

            /* enable counter for run */
            *(sms_dist_data->crate2_base + S_D_SYNC_CTR)   = SYNC_DIV_LOAD;
          }
        /* #endif */ /** TCOS **/	
    
      }

    return (TRUE);

    }


/*-h- static BOOL sms_dist_matchup_clockrate(SMS_CLKREQ clkreq, BOOL check_lcl_clk,
**                                            BOOL *can_set_line1, BOOL *can_set_line2,
**                                            DEV_ENT *dev)
**
** Takes an individual sms clock request and tries to match it up
** with the available clock rates.  If a match is found, a clock line
** is set correspondingly
**
** Returns TRUE if a match is made, FALSE if it fails to find/create a match.
*/
static BOOL sms_dist_matchup_clockrate(SMS_CLKREQ clkreq, BOOL check_lcl_clk,
                                        BOOL *pm_connected,  BOOL *can_set_line1,
                                        BOOL *can_set_line2, DEV_ENT *dev)
    {
    SMS_DIST_DATA_SPACE *sms_dist_data = (CAST_OK SMS_DIST_DATA_SPACE *)(dev->data_space);
    WORD line1_type = sms_dist_data->clk_line[SMS_CLK_LINE_1].clock_type;
    WORD line2_type = sms_dist_data->clk_line[SMS_CLK_LINE_2].clock_type;
    DOUBLE gc1_rate;
    DOUBLE gc2_rate;
    DOUBLE pts_rate = sms_dist_data->pts_freq;
    LWORD divider;
    DOUBLE rate_req, tol_req, tol1, tol2, tol3;
    WORD pmline_req;

#ifdef DEBUG_ON
    if (debug_sms_dist)
        pr (P_LOG,"sms_dist_matchup_clockrate() called.\n");
#endif

    gc1_rate = sms_dist_data->gbl_clk_src_inf.source1_freq;

    /* rate seen for gc2 is source2_freq divided by src2_div */
    if ( sms_dist_data->gbl_clk_src_inf.src2_div > 0 )
      {
	gc2_rate = sms_dist_data->gbl_clk_src_inf.source2_freq /
	  sms_dist_data->gbl_clk_src_inf.src2_div;
      }
    else
      {
	gc2_rate = 0.0;
      }
    

    rate_req   = clkreq.samp_rate;
    tol_req    = clkreq.samp_tolerance;
    pmline_req = clkreq.pmline;

#ifdef DEBUG_ON
    if (debug_sms_dist)
        {
        pr (P_LOG,"clock request: rate: %f   tol: %f   pmline: %d\n",
               rate_req, tol_req, pmline_req);
        pr (P_LOG,"*can_set_line1 = %d   *can_set_line2 = %d   *pm_connected = %d\n",
               *can_set_line1, *can_set_line2, *pm_connected);
        pr (P_LOG,"line1_type = %d   line2_type = %d\n", line1_type, line2_type);
        pr (P_LOG,"sms_dist_data->pm_clk_line = %d\n", sms_dist_data->pm_clk_line);
        }
#endif

    /* if asking for 0 rate, then doesn't need a clock, just bail out */
    if (rate_req == 0.0)
        return TRUE;

    if (pmline_req)
        {
        if (!*pm_connected)
            {
#ifdef DEBUG_ON
            if (debug_sms_dist)
                {
                pr (P_LOG,"  pmline requested, no lines currently connected to pm\n");
                }
#endif
            if (*can_set_line1)
                {
#ifdef DEBUG_ON
                if (debug_sms_dist)
                    {
                    pr (P_LOG,"    setting line 1 to pmline %d\n", pmline_req);
                    }
#endif
                /* select PM for sms clock line 1 */
                sms_dist_set_clk_line(SMS_CLK_LINE_1, PACEMAKER_CLOCK, pmline_req, dev); 
                *can_set_line1 = FALSE;  /* this line is now dedicated */
                *pm_connected = TRUE;  /* pm line is now being used */
        pm1_frequency = clkreq.samp_rate;
                return TRUE;  /* made a match, move on to next request */
                }
            else if (*can_set_line2)
                {
#ifdef DEBUG_ON
                if (debug_sms_dist)
                    {
                    pr (P_LOG,"    setting line 2 to pmline %d\n", pmline_req);
                    }
#endif
                /* select PM for sms clock line 2 */
                sms_dist_set_clk_line(SMS_CLK_LINE_2, PACEMAKER_CLOCK, pmline_req, dev);
                *can_set_line2 = FALSE;  /* this line is now dedicated */
                *pm_connected = TRUE;  /* pm line is now being used */
        pm2_frequency = clkreq.samp_rate;
                return TRUE;  /* made a match, move on to next request */
                }
            }
        else  /* if (*pm_connected) */
            {
#ifdef DEBUG_ON
            if (debug_sms_dist)
                {
                pr (P_LOG,"  pmline requested; a line is already connected to pm\n");
                }
#endif
            if (line1_type == PACEMAKER_CLOCK)
                {
                if (*can_set_line1)  /* need to set which pmline */
                    {
#ifdef DEBUG_ON
                    if (debug_sms_dist)
                        {
                        pr (P_LOG,"    matching pmline %d to line 1\n", pmline_req);
                        }
#endif
                    if (pmline_req != sms_dist_data->pm_clk_line)
                        {
                        /*
                        ** requested pmline isn't the same, but we can change it here
                        */
                        sms_dist_set_clk_line(SMS_CLK_LINE_1, PACEMAKER_CLOCK, pmline_req, dev);
                        }
                    *can_set_line1 = FALSE;  /* this line is now dedicated */

            /*
            ** now, set the pm clock frequency, so it will show up in the status display
            */
            pm1_frequency = clkreq.samp_rate;

                    return TRUE;
                    }
                else  /* if (!*can_set_line1) */
                    {
                    /*
                    ** This line already is dedicated to the PM, check
                    ** to make sure the requested pmline is set
                    */
                    if (pmline_req != sms_dist_data->pm_clk_line)
                        {
#ifdef DEBUG_ON
                        if (debug_sms_dist)
                            {
                            pr (P_LOG,"    pmline %d does not match required pmline %d on line 1\n",
                                   pmline_req, sms_dist_data->pm_clk_line);
                            }
#endif
                        /*
                        ** if it isn't the same as we need, we can't change it
                        ** since this can_set_line is FALSE (and the pmline setting
                        ** is global to both lines).  So we can't match and fail out.
                        */
                        return FALSE;
                        }

                    return TRUE;
                    }
                }
            if (line2_type == PACEMAKER_CLOCK)
                {
                if (*can_set_line2)  /* need to set which pmline */
                    {
#ifdef DEBUG_ON
                    if (debug_sms_dist)
                        {
                        pr (P_LOG,"    matching pmline %d to line 2\n", pmline_req);
                        }
#endif
                    if (pmline_req != sms_dist_data->pm_clk_line)
                        {
                        /*
                        ** requested pmline isn't the same, but we can change it here
                        */
                        sms_dist_set_clk_line(SMS_CLK_LINE_2, PACEMAKER_CLOCK, pmline_req, dev);
                        }
                    *can_set_line2 = FALSE;  /* this line is now dedicated */

            /*
            ** now, set the pm clock frequency, so it will show up in the status display
            */
            pm2_frequency = clkreq.samp_rate;

                    return TRUE;
                    }
                else  /* if (!*can_set_line2) */
                    {
                    /*
                    ** This line already is dedicated to the PM, check
                    ** to make sure the requested pmline is set
                    */
                    if (pmline_req != sms_dist_data->pm_clk_line)
                        {
#ifdef DEBUG_ON
                        if (debug_sms_dist)
                            {
                            pr (P_LOG,"    pmline %d does not match required pmline %d on line 2\n",
                                   pmline_req, sms_dist_data->pm_clk_line);
                            }
#endif
                        /*
                        ** if it isn't the same as we need, we can't change it
                        ** since this can_set_line is FALSE (and the pmline setting
                        ** is global to both lines).  So we can't match and fail out.
                        */
                        return FALSE;
                        }

                    return TRUE;
                    }
                }
            }
        }
    
    if (check_lcl_clk)
        {
        divider = IROUND(pts_rate/rate_req);
        if (divider == 0)
            divider = 1;
        tol1 = fabs(rate_req - (pts_rate/divider))/rate_req;
        /*
        ** check if this fits within required tolerance
        ** if so, we know that the PTS is already set
        ** on a line (because otherwise the check_lcl_clk
        ** flag would not be set), so we can bail out
        ** here without need of further checking.
        */
        if (tol1 <= tol_req)
            return TRUE;
        }

    /*
    ** Check global clocks 1&2 for match
    ** For now, just take first one that matches
    ** and slot it into first available line.
    ** We could later implement a more complex
    ** scheme of testing both clocks for closest
    ** match, tracking which is best for all
    ** requests (or if both are equiv, or if
    ** only one satisfies request), and then
    ** making the final decision after checking
    ** all of them.
    */
    if (gc1_rate > 0.0)
        {
        divider = IROUND(gc1_rate/rate_req);
        if (divider == 0)
            divider = 1;
        tol2 = fabs(rate_req - (gc1_rate/divider))/rate_req;
        if (tol2 <= tol_req)
            {
            /* try to set line 1 to gc1 */
            if (*can_set_line1)
                {
                /* select gc1 for sms clock line 1 */
                sms_dist_set_clk_line(SMS_CLK_LINE_1, MASTER_CLOCK_1, 0, dev); 
                *can_set_line1 = FALSE;  /* this line is now dedicated */
                return TRUE;  /* made a match, move on to next request */
                }
            else if (*can_set_line2)
                {
                /* select gc1 for sms clock line 2 */
                sms_dist_set_clk_line(SMS_CLK_LINE_2, MASTER_CLOCK_1, 0, dev);
                *can_set_line2 = FALSE;  /* this line is now dedicated */
                return TRUE;  /* made a match, move on to next request */
                }
            else if ((line1_type == MASTER_CLOCK_1)||(line2_type == MASTER_CLOCK_1))
                {
                /* a line is already set to use gc1, bail out and move on */
                return TRUE;  /* made a match, move on to next request */
                }
            }

        }

    /*
    ** we couldn't match on gc1 or gc1 was zero, or we couldn't set it for
    ** an sms clk line so we fall through to checking on gc2 here, where
    ** we will try again (as long as gc2_rate is nonzero)
    */
    if (gc2_rate > 0.0)
        {
        divider = IROUND(gc2_rate/rate_req);
        if (divider == 0)
            divider = 1;
        tol3 = fabs(rate_req - (gc2_rate/divider))/rate_req;
        if (tol3 <= tol_req)
            {
            /* try to set line 1 to gc2 */
            if (*can_set_line1)
                {
                /* select gc2 for sms clock line 1 */
                sms_dist_set_clk_line(SMS_CLK_LINE_1, MASTER_CLOCK_2, 0, dev); 
                *can_set_line1 = FALSE;  /* this line is now dedicated */
                return TRUE;  /* made a match, move on to next request */
                }
            else if (*can_set_line2)
                {
                /* select gc2 for sms clock line 2 */
                sms_dist_set_clk_line(SMS_CLK_LINE_2, MASTER_CLOCK_2, 0, dev);
                *can_set_line2 = FALSE;  /* this line is now dedicated */
                return TRUE;  /* made a match, move on to next request */
                }
            else if ((line1_type == MASTER_CLOCK_2)||(line2_type == MASTER_CLOCK_2))
                {
                /* a line is already set to use gc2, bail out and move on */
                return TRUE;
                }
            }
        }

    /*
    ** We've failed to get a match after trying both master clocks and the local
    ** pts (if available).  Bail out of the matching loop since there is no
    ** point in continuing further...
    */
    return FALSE;
    }


/*-h- static VOID tc_drvr_ch_word(DEV_ENT *dev) 
** 
**  This function checks to see which sms channel is being talked to.
**  It stores this info in the global list.
*/
static VOID tc_drvr_ch_word(DEV_ENT *dev)
    {
    WORD         in_chan;

    in_chan = *sms_dist_ap.wptr++;

    DEBUG_CODE(pr (P_LOG,"in_chan = %d\n", in_chan));

    if ( in_chan > MAX_SMS_COUNT )
        {
        DEBUG_CODE( pr (P_LOG, "Chan %d is larger than max sms chan(%d) - Aborting\n",
                            in_chan, MAX_SMS_COUNT )); 
        gen_fault( SMS_BAD_BANK, NO );
        dev->flt_code = SMS_BAD_BANK;
        }

    sms_dist_glbl_list[0] = 1;           /* elements in the list */
    sms_dist_glbl_list[1] = in_chan;     /* list element */

    /* See if the built list corresponds to the word/set/list we put in */
    DEBUG_CODE(print_tc_list("sms_dist_glbl_list",sms_dist_glbl_list));    
    }


/*-h- static VOID tc_drvr_pin_word(DEV_ENT *dev) 
** 
**  This function checks to see which sms channel/pin is being talked to.
**  It stores this info in the global list.
*/
static VOID tc_drvr_pin_word(DEV_ENT *dev)
    {
    WORD         in_pin;
    
    in_pin = *sms_dist_ap.wptr++;

    DEBUG_CODE(pr (P_LOG,"in_pin = %d\n", in_pin));

    pin_to_chan_list(evSMS, in_pin, sms_dist_glbl_list, MAX_SMS_COUNT);

    DEBUG_CODE(print_tc_list("sms_dist_glbl_list", sms_dist_glbl_list));
    }


/*-h- static VOID tc_drvr_ch_set(DEV_ENT *dev) 
** 
**  This function does the following:
**    1) Read in the set size, and check to make sure the set is not higher than
**       the largest SMS chan
**    2) Copy the action packet to a local array, and advance the pointer
**       past the set.
**    3) Create the global channel list for this action packet.  This is
**       needed because some syntax needs this info.
*/
static VOID tc_drvr_ch_set(DEV_ENT *dev)
    {
    WORD    set_size;
    //WORD    set_offset;
    WORD    set_num_wds;
    WORD    index;
    WORD    *st;
    //WORD    word;
    WORD    elem;
    WORD    n;
    //WORD    bit_pos;
    WORD    set_data[SET_NUM_WORDS(MAX_SMS_COUNT)];
    
    set_size = *sms_dist_ap.wptr++;   /* get # of bits in  pattern */

    DEBUG_CODE( pr (P_LOG, "set number of bits = %d\n", set_size ) );
    if ( set_size > MAX_SMS_COUNT )
        {
        DEBUG_CODE(pr (P_LOG,"Chans in set (%d max) are larger than max sms chan(%d) - Aborting\n",
                          set_size, MAX_SMS_COUNT));
        gen_fault( SMS_BAD_BANK, NO );
        dev->flt_code = SMS_BAD_BANK;
        }

    set_num_wds = SET_NUM_WORDS(set_size);                /* Convert to number of words */
    DEBUG_CODE( pr (P_LOG, "set number of words = %d\n", set_num_wds ) );

    /* Advance the pointer and load it into the array */
    for ( n = 0; n < set_num_wds; n++ )
        {
        set_data[n] = *sms_dist_ap.wptr++;
        DEBUG_CODE( pr (P_LOG, "set_data[%d] = %d\n", n, set_data[n] ) );
        }
        
    /*******************************************************
    * Build the global channel list out of the set
    *******************************************************/
    sms_dist_glbl_list[0] = 0;    /* initialize */
    
    /* Point to last word in set ( lower set elements ) */
    st = &set_data[set_num_wds - 1];

    for ( elem = 1; elem <= set_size; elem++ )
        {
        /* Find which word in the set contains the element by calculating
         * the negative offset from the beginning of the set.
         */ 
        index = ( elem-1 )/ BITS(WORD) ;

        /* If element within set size, check if bit is set within set.  */
        if ( set_num_wds >= index + 1 )
            {
            if ( *( st - index ) & ( 1 << ( ( elem-1 ) % BITS(WORD) )) )
                {
                sms_dist_glbl_list[0] = sms_dist_glbl_list[0] +1;  /* elems in the set */
                sms_dist_glbl_list[ sms_dist_glbl_list[0] ] = elem;  /* list element */
                DEBUG_CODE(pr (P_LOG,"current set elements = %d, element = %d = %d\n",
                                  sms_dist_glbl_list[0], elem,
                                  sms_dist_glbl_list[ sms_dist_glbl_list[0] ]));
                }
            }                    
        }

    /* See if the built list corresponds to the word/set/list we put in */
    DEBUG_CODE(print_tc_list("sms_dist_glbl_list", sms_dist_glbl_list));    
    }


/*-h- static VOID tc_drvr_ch_clist(DEV_ENT *dev) 
** 
**  This function does the following:
**    1) Read in the list, and advance the pointer to the next function ptr
**    2) Check to make sure the list has no elements higher than the largest SMS
**       chan and that there are no channel repeats.
**    3) Create the global channel list for this action packet.  This is
**       needed because we occasionally have to send apk's to sms's.
*/
static VOID tc_drvr_ch_clist(DEV_ENT *dev)
    {
    WORD    *list_size = sms_dist_glbl_list;       /* init to global list size */
    WORD    *list_data = sms_dist_glbl_list+1;     /* init to global list data */
    WORD    n;

    /* Read the chan list size into the global chan list size */
    *list_size = *sms_dist_ap.wptr++; 

    if ( *list_size > MAX_SMS_COUNT )
        {
        DEBUG_CODE( pr (P_LOG, "List size %d is larger than max sms chan(%d)\n",
                            *list_size , MAX_SMS_COUNT));
        gen_fault( SMS_BAD_BANK, NO );
        dev->flt_code = SMS_BAD_BANK;
        }
    
    /* Read the chan list data into the global chan list data */
    for ( n = 0; n < *list_size; n++ )
        {
        list_data[n] = *sms_dist_ap.wptr++; 
        }

    /* See if the built list corresponds to the word/set/list we put in */
    DEBUG_CODE(print_tc_list("sms_dist_glbl_list", sms_dist_glbl_list));
    }
    

/*-h- static VOID tc_drvr_pin_clist(DEV_ENT *dev) 
** 
**  This function does the following:
**    1) Read in the list, and advance the pointer to the next function ptr
**    2) Convert pin list to chan list
**    3) Create the global channel list for this action packet.  This is
**       needed because we occasionally have to send apk's to sms's.
*/
static VOID tc_drvr_pin_clist(DEV_ENT *dev)
    {
    WORD *pin_list;
    WORD  len;

    /* set pin_list ptr to list in apk */
    pin_list = sms_dist_ap.wptr;
    DEBUG_CODE(print_tc_list("pin_list", pin_list));

    /* convert pin list to channel list */
    pin_list_to_chan_list(evSMS, pin_list, sms_dist_glbl_list, MAX_SMS_COUNT);

    DEBUG_CODE(print_tc_list("sms_dist_glbl_list", sms_dist_glbl_list));

    /* bump ap_ptr past list data in apk */
    len = *sms_dist_ap.wptr++;  /* get list len */
    sms_dist_ap.wptr += len;  /* just bump ptr past data */
    }
    

/*-h- static VOID tc_drvr_ch_vd_list(DEV_ENT *dev) 
** 
**       VOID -
** 
*/
static VOID tc_drvr_ch_vd_list(DEV_ENT *dev)
    {
    WORD    *list_addr = NULL;
    WORD    *list_size = sms_dist_glbl_list;       /* init to global list size */
    WORD    *list_data = sms_dist_glbl_list+1;     /* init to global list data */
    WORD    n;

    /* Read the chan list size into the global chan list size */
    AP_LWORD(sms_dist_ap.lptr, list_addr);
    *list_size = *list_addr++;

    if ( *list_size > MAX_SMS_COUNT )
        {
        DEBUG_CODE( pr (P_LOG, "List size %d is larger than max sms chan(%d)\n",
                            *list_size , MAX_SMS_COUNT));
        gen_fault( SMS_BAD_BANK, NO );
        dev->flt_code = SMS_BAD_BANK;
        }
    
    /* Read the chan list data into the global chan list data */
    for ( n = 0; n < *list_size; n++ )
        {
        list_data[n] = list_addr[n];
        }

    check_chan_list_for_repeats ( sms_dist_glbl_list, dev ); 
        
    /* See if the built list corresponds to the word/set/list we put in */
    DEBUG_CODE(print_tc_list("sms_dist_glbl_list", sms_dist_glbl_list));    
    }


/*-h- static VOID tc_drvr_pin_vlist(DEV_ENT *dev) 
** 
*/
static VOID tc_drvr_pin_vlist(DEV_ENT *dev)
    {
    WORD *pin_list;
    //WORD  len;

    /* set pin_list ptr to list in apk */
    AP_LWORD(sms_dist_ap.lptr, pin_list);
    DEBUG_CODE(print_tc_list("pin_list", pin_list));

    /* convert pin list to channel list */
    pin_list_to_chan_list(evSMS, pin_list, sms_dist_glbl_list, MAX_SMS_COUNT);

    DEBUG_CODE(print_tc_list("sms_dist_glbl_list", sms_dist_glbl_list));
    }


/*-h- static VOID check_chan_list_for_repeats ( WORD *in_list, DEV_ENT *dev ) 
** 
**       *in_list - The list to check
**
**  This function checks a channel list to make sure there are no
**  repeated elements.  It throws a fault if there are.
*/
static VOID check_chan_list_for_repeats ( WORD *in_list, DEV_ENT *dev )
    {
    WORD n;
    BOOL is_already_in_list[MAX_SMS_COUNT + 1] = {FALSE};

    for ( n = 1; n <= in_list[0]; n++ )
        {
        if ( is_already_in_list[ in_list[n] ] )
            {
            DEBUG_CODE( pr (P_LOG, "Channel %d is in the channel list twice - Aborting\n",
                                in_list[n] ));
            gen_fault( SMS_BAD_BANK, NO );
            dev->flt_code = SMS_BAD_BANK;
            return;
            }
        else
            {
            is_already_in_list[ in_list[n] ] = TRUE;
            }
        }
    }


/*-h- static VOID pop_tc_any_string ( BOOL is_vd, STRING *str, DEV_ENT *dev ) 
** 
**       *str - The string to return
**
**  This function returns a STRING for non-vd strings.  
**  It also null-terminates the string while it is at it.
*/
static VOID pop_tc_any_string ( BOOL is_vd, STRING *str, DEV_ENT *dev )
    {
    WORD len_fields;
    WORD n;
    WORD txt_word;
    WORD low_byte = 0x00FF;
    WORD *str_ptr;
    
    if ( is_vd )          AP_LWORD(sms_dist_ap.lptr, str_ptr);
    else                  str_ptr = sms_dist_ap.wptr;
        
    len_fields = *str_ptr++;

    /* Strings are maxlength upper byte, length lower byte */
    str->maxlen = (BYTE) ( len_fields >> BITS(BYTE) );
    str->len    = (BYTE) ( len_fields & low_byte );

    /* Copy the string word by word */
    for ( n = 0; n < str->len; n = n+2 )
        {
        txt_word = *str_ptr++;
        str->txt[n]   = (TEXT) ( txt_word >> BITS(TEXT) );
        str->txt[n+1] = (TEXT) ( txt_word & low_byte );
        }

    /* Null terminate the string */
    str->txt[ str->len ] = '\0';
    DEBUG_CODE ( pr (P_LOG, "%s String is %s\n", (is_vd ? "VD":"Const"), str->txt ) );

    /* Set the action packet pointer to the new location */
    if ( ! is_vd ) sms_dist_ap.wptr = str_ptr;
    }
     
/* this functions frees the memory allocated for the SMS_DIST TM data space */
VOID free_sms_dist_data_space(DEV_ENT *tm)
    {
    if (tm && tm->data_space)
        {
        for (WORD hd = 0; hd <= MAX_HEAD_NUM; hd++)
            if (((SMS_DIST_DATA_SPACE *)tm->data_space)->ss_table[hd])
                tcfree (((SMS_DIST_DATA_SPACE *)tm->data_space)->ss_table[hd]);
        tcfree (tm->data_space);
        }
    }
            
