/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1986, 1987, LTX Corporation
 *
 *
 * DP_STATUS_PAGE.H -- defines for the Digital Pin driver
 *
 *  Revision:
 *              99-03-30    yam     add ALIGN_WORD to S1_DP_IPG_STATUS;
 *                                  for SPR LTXun02774
 *              96-08-21    JEC     Revised MASTER_DP_CLK_STATUS aws
 *              96-08-15    JEC     Revised MASTER_DP_CLK_STATUS for hsdp lite.
 *              1994-Aug-12 jfs     completed type definitions for gdb.
 *              1994-Jul-22 JEC     On 8-bit elements, replaced ALIGN_WORD with ALIGN_BYTE
 *              1994-Mar-28 RTP     SPR 4939 Split fail in CONNECT_DP_CHAN_STATUS struct
 *                                  to an array of 5 for fail_con and 2 ppf_fail words
 *              1994-Mar-29 alski   Added ALIGN_WORD to structs.
 *              1993-Dec-09 Dan     Added the SP_SSD_?* constants to create an index list for the
 *                                  status display of the SSD formats. The format register alone 
 *                                  would demand too large of a table in the editor. (spr 4793)
 *              1993-Oct-25 RTP     SPR Add alignment frequency to the vms8 status page
 *              1993-Jun-21 RTP     merge 4.4.1 into 4.5
 *              1993-May-03 Dan     In VAL_TMARK_DP_CHAN_STATUS, removed b_mode entry since it is
 *                                  no longer needed and changed all hsc_?* names to hsx_?* since
 *                                  this structure covers both the HSC and the SSD. In
 *                                  RAILS_DP_CHAN_STATUS, removed hsc_enabled since it is no longer
 *                                  used. In CONFIG_DP_CHAN_STATUS, modified the HSC entries to
 *                                  incorporate the SSD.
 *              1993-Apr-23 RTP     Added WORD vms320_divider[2] and WORD pts1000_set to MASTER_DP_CLK_STATUS
 *              1993-Feb-16 JEC     Added hiper pin fields to RAILS_DP_CHAN_STATUS
 *              1993-Jan-23 RTP     Added vmshr status structure
 *              1992-Nov-02 Dan     Added the cycle_valid element to the structure S3_DP_IPG_STATUS
 *                                  to indicate if the cycle counter value is valid for display.  It
 *                                  is not valid if the IPG is running or if the SPG_CIF is not present.
 *                                  SPR #3423.
 *              1992-Sep-29 Wendy   Added recalc_flags and hsc_recalc_flags VAL_TMARK_DP_CHAN_STATUS for 
 *                                  spr1538 to signal a marker value has been changed and will be 
 *                                  recalculated at start pattern so it is not active yet
 *              1992-Aug-31 Dan     Modified SPG_FLAG_STATUS to make the violation connections
 *                                  arrays.
 *              1992-Aug-05 Dan     - Changed the structures SPG_SEND_STATUS & SPG_RECV_STATUS
 *                                    to one common structure SPG_STATUS to reflect the changes
 *                                    in the status page routine.
 *                                  - Added TID_DP_SPGS_CHAN_STATUS & TID_DP_SPGS_CHAN_STATUS
 *                                  - Added SPG_CHAN_CONN_STATUS for the formatter connections.
 *                                  - Added the structure spg_range_block which is used in 
 *                                    displaying the formatter connections.
 *                                  - Added the f1_mux_conn & f2_mux_conn entries in SPG_FLAG_STATUS
 *              1992-Apr-02 Wendy   Fixed vms8 fail line bug, array was too small
 *              1992-Mar-30 Wendy   Added card_type and board_type to CONNECT_DP_CHAN_STATUS
 *                                  Added hsc_format,hsc_mux,hsc_scaler to CONFIG_DP_CHAN_STATUS
 *                                  Added hsc_enabled to RAILS_DP_CHAN_STATUS
 *                                  Added hsc_enabled hsc_marks[2] and b_mode to VAL_TMARK_DP_CHAN_STATUS
 *                                  for implementation of HSC status page.
 *              1992-Mar-27 Wendy   Changed cycle in S3_DP_IPG_STATUSto LWORD
 *              1992-Mar-24 Wendy   Added STAT_DP_VMS20_CLOCK_IPG1 and
 *                                  STAT_DP_VMS20_CLOCK_IPG2 for ipg clock only status
 *              1992-Mar-05 Wendy   Deleted unused  TID_ST_FMT_MODE_DP_CHAN_STATUS
 *                                                  TID_VMS8_RAW_DP_STATUS      
 *                                                  TID_VMS8_PAT_DP_STATUS      
 *                                                  TID_VMS8_DSPRAW_DP_STATUS   
 *                                                  TID_REF_TMARK_DP_CHAN_STATUS 
 *                                  
 *                                  Added TID_DUT_PATH_DP_CHAN_STATUS 
 *                                  
 *              1992-Feb-27 Wendy   Added cycle to S3_DP_IPG_STATUS
 *              1992-Feb-26 Wendy   OBSOLETED V8 stuctures
 *              1992-Feb-24 Wendy   Changed TID_VMS8_RAW.. to ...CONTROL
 *              1992-Feb-13 Wendy   Moved divider and ftick to IPG_DP_CLK_STATUS
 *              1992-Feb-12 wendy   Added V8_CONTROL_DP_STATUS
 *              1992-Feb-12 wendy   Deleted all references to dp_chan_tmarks_ref status page it will not
 *                                  be implemented, also, st_fmt_mode_dp_chan.
 *              1992-Feb-11 Dan     Added the structure DUT_PATH_DP_CHAN_STATUS and TID_DUT_PATH_DP_CHAN_STATUS
 *              1992-Feb-06 Wendy   Changed range in V8_SRC_DP_STATUS to a word
 *              1992-Feb-06 Wendy   Changed dpa member of S1_DP_IPG_STATUS to a LWORD
 *              1992-Jan-20 Wendy   Added type and changed size of fail[] in CONNECT_DP_CHAN_STATUS
 *              1992-Jan-20 Wendy   Added divider and ftick to MASTER_DP_CLK_STATUS
 *              1991-Dec-09 BLK     Added missing SPG Defines
 *              1991-May-08 Wendy   Added Mux constants for use by status page tables
 *              1991-Apr-22 lynn    Added VMS_FAIL and VMS_NO_FAIL
 *              1991-Apr-17 wendy   Added CONFIG_DP_CHAN_STATUS
 *              1991-Mar-20 wendy   Swapped isrc + isnk in RAILS_DP_CHAN_STATUS for dp_quick driver.
 *              1991-Mar-04 EYM     Modified for ansi c and c++
 *              1990-Dec-12 Lynn    added VMS8 raw, DSP and pattern status structures. 
 *              1990-Sep-04 RTP     added fail_connects to structs VMS20_MEAS_DP_STATUS & V8_MEAS_DP_STATUS
 *              1990-Feb-1  SMH     Changed measue connect defines for connect to DUT
 *              1990-Jan-30 RTP     Added VMS8 static chroma, static luma, waveform page status
 *              11-Jan-90   Ross    Added  IGEN debugger options
 *              07-Nov-89   ajb     changed FUNC_MODE_DP_CHAN_STATUS
 *              14-JUl-89   JRH     added data structures for preliminary
 *                                  pattern debugging.
 *              05-Jul-89   AJB     added data structures and constants to
 *                                  support the DP/Synchromaster Status Display.
 *              07-Jan-89   JEZ     created.
 *        
 *
 */

#ifndef DP_STATUS_PAGE_H 
#define DP_STATUS_PAGE_H  

#include <util/ltx_trans_path.h>
#include "include/dp.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


/*-------------------------------------------------------*/
/*----------    SPG  status page structures   -----------*/
/*-------------------------------------------------------*/

/*
 * SPG_NUM_COLUMNS is used only for status page uses and defines
 * the maximum number of columns that will be displayed for channel
 * connections.
 */
#define SPG_NUM_COLUMNS 4



typedef struct _spg_status
    {
    WORD               chan ALIGN_WORD;
    WORD               source ALIGN_WORD;
    WORD               bit_mode ALIGN_WORD;
    WORD               run_stat ALIGN_WORD;
    WORD               recv_proc ALIGN_WORD;
    WORD               exp_source ALIGN_WORD;
    WORD               ipg_run_flags ALIGN_WORD;
    WORD               recv_parity ALIGN_WORD;
    } SPG_STATUS;




/*
 * The connect field is defined as an array of 4 sets. SPG send channels
 * need 2 sets (chana & chanb connections).  SPG recv channels need all 4
 * sets (recv_h chana & chanb, recv_l chana & chanb connections).
 * See display_spg_connects() in editor/pr_hw_rtns.c.
 * NOTE: The set size is not specified in the array below
 */ 


typedef struct _spg_chan_conn_status
    {
    WORD               chan ALIGN_WORD;
    WORD               connect[SPG_NUM_COLUMNS][DP_MAX_CHAN >> 4] ALIGN_WORD;
    } SPG_CHAN_CONN_STATUS;



typedef struct spg_range_block SPG_RANGE_BLOCK;


struct spg_range_block
    {
    TEXT               str[10] ALIGN_BYTE;
    SPG_RANGE_BLOCK   *next ALIGN_WORD;
    };






typedef struct spg_flag_status
    {
    WORD    spgf[2][4] ALIGN_WORD;
    WORD    spgf_mux[2] ALIGN_WORD;
    } SPG_FLAG_STATUS;                      




/*-------------------------------------------------------*/
/*---------- FORMATTER status page structures -----------*/
/*-------------------------------------------------------*/

#define STAT_T1_MARKER   0
#define STAT_T2_MARKER   1
#define STAT_T3_MARKER   2
#define STAT_T4_MARKER   3
#define STAT_T5_MARKER   4
#define STAT_T6_MARKER   5
#define STAT_T7_MARKER   6
#define STAT_T8_MARKER   7



typedef struct _val_tmark_dp_chan_status
    {
    FLOAT   value[8] ALIGN_WORD;
    WORD    hsx_enabled ALIGN_WORD;
    FLOAT   hsx_marks[2] ALIGN_WORD;
    WORD    recalc_flags ALIGN_WORD;
    WORD    hsx_recalc_flags ALIGN_WORD;
    WORD    chan ALIGN_WORD;                          
    } VAL_TMARK_DP_CHAN_STATUS;



#define STAT_TMARK_ABSOLUTE  1
#define STAT_TMARK_RELATIVE  2




typedef struct _rails_dp_chan_status
    {
    FLOAT   dvh ALIGN_WORD;
    FLOAT   dvl ALIGN_WORD;
    FLOAT   cvh ALIGN_WORD;
    FLOAT   cvl ALIGN_WORD;
    FLOAT   vref ALIGN_WORD;
    FLOAT   isrc ALIGN_WORD;
    FLOAT   isnk ALIGN_WORD;        /***swapped for dp_quick ****/
    WORD    hiper_present ALIGN_WORD;
    FLOAT   sgh ALIGN_WORD;
    FLOAT   sgl ALIGN_WORD;
    WORD    slew_rate ALIGN_WORD;
    WORD    hiper_system ALIGN_WORD;
    WORD    rail_alarms ALIGN_WORD;
    WORD    chan ALIGN_WORD;
    } RAILS_DP_CHAN_STATUS;



/*
 *  #define YES 1
 *  #define NO  0
 */
#define STAT_DP_CHAN_OPEN        0
#define STAT_DP_CHAN_CLOSED      1
#define STAT_DP_CHAN_TIME_NONE   0
#define STAT_DP_CHAN_TIME_CVH    1
#define STAT_DP_CHAN_TIME_CVL    2
#define STAT_DP_CHAN_MUX_TEACH   0
#define STAT_DP_CHAN_MUX_SERIAL  1
#define STAT_DP_CHAN_FAIL        0
#define STAT_DP_CHAN_PASS        1
#define STAT_DP_CHAN_OFF         0
#define STAT_DP_CHAN_ON          1



typedef struct _connect_dp_chan_status
    {
    WORD    output ALIGN_WORD;
    WORD    ap ALIGN_WORD;
    WORD    ipg ALIGN_WORD;
    WORD    fail_con[5] ALIGN_WORD;
    WORD    ppf_fail[2] ALIGN_WORD;
    WORD    timeline[3] ALIGN_WORD;
    WORD    serial_mux ALIGN_WORD;
    WORD    gated ALIGN_WORD;
    WORD    card_type ALIGN_WORD;
    WORD    board_type ALIGN_WORD;
    WORD    chan ALIGN_WORD;
    } CONNECT_DP_CHAN_STATUS;





typedef struct _dut_path_dp_chan_status
    {
    FLOAT   ppfa_dut_path ALIGN_WORD;
    FLOAT   ppfb_dut_path ALIGN_WORD;
    WORD    chan ALIGN_WORD;
    } DUT_PATH_DP_CHAN_STATUS;





typedef struct _raw_dp_chan_status
    {
    WORD    th_data_relay ALIGN_WORD;
    WORD    th_data_pin ALIGN_WORD;
    WORD    th_intf ALIGN_WORD;
    WORD    a_send_mux ALIGN_WORD;
    WORD    b_send_mux ALIGN_WORD;
    WORD    pinmode_sel ALIGN_WORD;

    LWORD   a_tga ALIGN_WORD;
    LWORD   a_tgb ALIGN_WORD;
    LWORD   a_tgc ALIGN_WORD;
    LWORD   a_tgd ALIGN_WORD;
    WORD    a_vern1 ALIGN_WORD;
    WORD    a_vern2 ALIGN_WORD;
    WORD    a_vern3 ALIGN_WORD;
    WORD    a_vern4 ALIGN_WORD;
    LWORD   a_ppfcmd ALIGN_WORD;
    LWORD   a_gate21 ALIGN_WORD;
    LWORD   a_gate22 ALIGN_WORD;
    LWORD   a_gate23 ALIGN_WORD;
    WORD    a_servo ALIGN_WORD;
    WORD    a_trim1_2[3] ALIGN_WORD;   
    WORD    a_trim3[3] ALIGN_WORD;     
    WORD    a_trim4[3] ALIGN_WORD;     

    LWORD   b_tga ALIGN_WORD;
    LWORD   b_tgb ALIGN_WORD;
    LWORD   b_tgc ALIGN_WORD;
    LWORD   b_tgd ALIGN_WORD;
    WORD    b_vern1 ALIGN_WORD;
    WORD    b_vern2 ALIGN_WORD;
    WORD    b_vern3 ALIGN_WORD;
    WORD    b_vern4 ALIGN_WORD;
    LWORD   b_ppfcmd ALIGN_WORD;
    LWORD   b_gate21 ALIGN_WORD;
    LWORD   b_gate22 ALIGN_WORD;
    LWORD   b_gate23 ALIGN_WORD;
    WORD    b_servo ALIGN_WORD;
    WORD    b_trim1_2[3] ALIGN_WORD;
    WORD    b_trim3[3] ALIGN_WORD;
    WORD    b_trim4[3] ALIGN_WORD;

    WORD    drv_range ALIGN_WORD;
    WORD    cmp_range ALIGN_WORD;
    WORD    isrc_range ALIGN_WORD;
    WORD    isnk_range ALIGN_WORD;
    WORD    dvh_data ALIGN_WORD;
    WORD    dvl_data ALIGN_WORD;
    WORD    cvh_data ALIGN_WORD;
    WORD    cvl_data ALIGN_WORD; 
    WORD    vref_data ALIGN_WORD;
    WORD    isrc_data ALIGN_WORD;
    WORD    isnk_data ALIGN_WORD;

    WORD    dc_gate ALIGN_WORD;
    WORD    agnd_dz_thgnd ALIGN_WORD;
    WORD    thb_mux ALIGN_WORD;
    WORD    tha_mux ALIGN_WORD;

    WORD    thb_tha ALIGN_WORD;
    WORD    pg2_pg1 ALIGN_WORD;
    WORD    dsm_send ALIGN_WORD;
    WORD    crf_wrf ALIGN_WORD;

    WORD    time1 ALIGN_WORD;
    WORD    time2 ALIGN_WORD;
    WORD    time3 ALIGN_WORD;

    WORD    track1 ALIGN_WORD;
    WORD    track2 ALIGN_WORD;

    WORD    recvhi1 ALIGN_WORD;
    WORD    recvhi2 ALIGN_WORD;
    WORD    recvhi3 ALIGN_WORD;
    WORD    recvhi4 ALIGN_WORD;
    WORD    recvlo1 ALIGN_WORD;
    WORD    recvlo2 ALIGN_WORD;
    WORD    recvlo3 ALIGN_WORD;
    WORD    recvlo4 ALIGN_WORD;

    WORD    id_class ALIGN_WORD;
    WORD    id_card ALIGN_WORD;
    WORD    id_code ALIGN_WORD;
    WORD    event ALIGN_WORD;
    WORD    clr_sys ALIGN_WORD;
    
    WORD    pin_no ALIGN_WORD;
    } RAW_DP_CHAN_STATUS;



#define STAT_CMP  0
#define STAT_DRV  1

#define STAT_EDGE_FAIL      0
#define STAT_EDGE_NO_FAIL   1



typedef struct _func_ppf_mode_dp_chan_status
    {
    WORD    type ALIGN_WORD;
    WORD    mode ALIGN_WORD;
    WORD    mode_arg ALIGN_WORD;
    } FUNC_PPF_MODE_DP_CHAN_STATUS;





typedef struct _func_mode_dp_chan_status
    {
    WORD                            chan ALIGN_WORD;
    WORD                            muxed ALIGN_WORD;
    WORD                            load ALIGN_WORD;
    FUNC_PPF_MODE_DP_CHAN_STATUS    side[2] ALIGN_WORD;
    } FUNC_MODE_DP_CHAN_STATUS;    



#define SSD_LABEL_LENGTH           32



typedef struct _config_dp_chan_status
    {
    WORD                           chan ALIGN_WORD;
    WORD                           a_control ALIGN_WORD;
    WORD                           a_tristate ALIGN_WORD;
    WORD                           a_drv_fmt ALIGN_WORD;
    WORD                           a_drv_marker ALIGN_WORD;
    WORD                           a_drv_source ALIGN_WORD;
    WORD                           a_cmp_fmt ALIGN_WORD;
    WORD                           a_cmp_marker ALIGN_WORD;
    WORD                           a_cmp_source ALIGN_WORD;
    WORD                           a_clk_fmt ALIGN_WORD;
    WORD                           a_mode ALIGN_WORD;
    WORD                           b_control ALIGN_WORD;
    WORD                           b_tristate ALIGN_WORD;
    WORD                           b_drv_fmt ALIGN_WORD;
    WORD                           b_drv_marker ALIGN_WORD;
    WORD                           b_drv_source ALIGN_WORD;
    WORD                           b_cmp_fmt ALIGN_WORD;
    WORD                           b_cmp_marker ALIGN_WORD;
    WORD                           b_cmp_source ALIGN_WORD;
    WORD                           b_clk_fmt ALIGN_WORD;
    WORD                           b_mode ALIGN_WORD;
    WORD                           a_data ALIGN_WORD;
    WORD                           b_data ALIGN_WORD;
    WORD                           driver ALIGN_WORD;
    WORD                           muxed ALIGN_WORD;
    WORD                           static_tri ALIGN_WORD;
    WORD                           static_dri ALIGN_WORD;
    WORD                           load ALIGN_WORD;
    WORD                           hsc_ssd_enabled ALIGN_WORD;
    WORD                           hsx_format ALIGN_WORD;
    WORD                           hsx_mux ALIGN_WORD;
    WORD                           hsx_scaler ALIGN_WORD;
#ifdef OBSOLETE
    WORD                           ssd_max_vector ALIGN_WORD;
    WORD                           ssd_record_address ALIGN_WORD;
    WORD                           ssd_record_type ALIGN_WORD;
    TEXT                           ssd_record_label[SSD_LABEL_LENGTH] ALIGN_BYTE;
#endif
    } CONFIG_DP_CHAN_STATUS;




/** CONSTANTS TO BE USED FOR THE STATUS PAGE TABLES
**  BECAUSE THE ACTION PACKET CONSTANTS WERE TOO
**  LARGE, THEY WERE MAPPED INTO THESE IN 
**  dp_chan_status_page.c
**/

#define SP_UNMUXED         0
#define SP_MUXED_DOWN      1
#define SP_MUXED_UP        2
#define SP_DRV_A_DOWN_MUX  3 
#define SP_CMP_A_DOWN_MUX  4
#define SP_DRV_A_MUXED_UP  5
#define SP_CMP_A_MUXED_UP  6
#define SP_DRV_B_DOWN_MUX  7
#define SP_CMP_B_DOWN_MUX  8
#define SP_DRV_B_MUXED_UP  9
#define SP_CMP_B_MUXED_UP  0xa
#define SP_ECL_INTERFACE   0xb


#define SP_SSD_CLKHI       0
#define SP_SSD_CLKLO       1
#define SP_SSD_RZ          2
#define SP_SSD_IRZ         3
#define SP_SSD_RO          4
#define SP_SSD_IRO         5
#define SP_SSD_NRZ         6
#define SP_SSD_INRZ        7
#define SP_SSD_HIGH        8
#define SP_SSD_LOW         9
#define SP_SSD_NOCHANGE    10
#define SP_SSD_CMP_DATA    11
#define SP_SSD_CMP_LOGIC   12
#define SP_SSD_RECORD      13


#define STAT_STATIC_MODE_TO        0
#define STAT_STATIC_MODE_MASKED    1
#define STAT_STATIC_MODE_OFF       2

#define STAT_STATIC_MODE_MARKED     0
#define STAT_STATIC_MODE_ENABLED    1

#define STAT_DP_TIMELINE_A           0
#define STAT_DP_TIMELINE_B           1
#define STAT_DP_TIMELINE_C           2
#define STAT_DP_TIMELINE_INVERT_A    3
#define STAT_DP_TIMELINE_INVERT_B    4
#define STAT_DP_TIMELINE_INVERT_C    5
#define STAT_DP_PM_CLK_LINE_NONE     0
#define STAT_DP_PM_CLK_LINE_1        1
#define STAT_DP_PM_CLK_LINE_2        2
#define STAT_DP_PM_CLK_LINE_3        3
#define STAT_DP_PM_CLK_LINE_4        4



typedef struct _dp_timeline_status
    {
    WORD    a_dp_timeline ALIGN_WORD;  /* offset = 00 */
    WORD    a_pm_clk_line ALIGN_WORD;  /* offset = 02 */
    WORD    b_dp_timeline ALIGN_WORD;  /* offset = 04 */
    WORD    b_pm_clk_line ALIGN_WORD;  /* offset = 06 */
    WORD    a_line ALIGN_WORD;         /* offset = 08 : set to 1 */
    WORD    b_line ALIGN_WORD;         /* offset = 10 : set to 2 */
    } DP_TIMELINE_STATUS;



#define STAT_DP_MASTER_CLK_INT   0
#define STAT_DP_MASTER_CLK_EXT   1
    
#define STAT_DP_MASTER_CLK_DISC  0
#define STAT_DP_MASTER_CLK_CONN  1

#define STAT_DP_HS_SOURCE_DISC     0
#define STAT_DP_HS_SOURCE_CONN     1
#define STAT_DP_HS_SOURCE_EXT_CONN  2



typedef struct _master_dp_clk_status
    {
    WORD    ref[2] ALIGN_WORD;
    WORD    vms_bus[2] ALIGN_WORD;
    DOUBLE  freq[2] ALIGN_WORD;
    LWORD   times[2] ALIGN_WORD;
    DOUBLE  period[2] ALIGN_WORD;
    LWORD   over[2] ALIGN_WORD;
    BYTE    vms320_divider[2] ALIGN_BYTE;   /* obsolete */
    WORD    pts1000_set ALIGN_WORD;         /* obsolete */
    WORD    dp_divider ALIGN_WORD;
    WORD    aws_divider ALIGN_WORD;
    WORD    vms_src1 ALIGN_WORD;
    WORD    vms_src2 ALIGN_WORD;
    WORD    alt_pts_ext_sel ALIGN_WORD;
    WORD    alt_pts_head_sel ALIGN_WORD;
    WORD    mc_hdw[2] ALIGN_WORD;
    WORD    tm_type ALIGN_WORD;
    } MASTER_DP_CLK_STATUS;



#define STAT_DP_PLL_CLK_NORM     0
#define STAT_DP_PLL_CLK_XTAL     1
#define STAT_DP_PLL_CLK_TRACK    2
#define STAT_DP_PLL_CLK_RISING   0
#define STAT_DP_PLL_CLK_FALLING  1



typedef struct _pll_dp_clk_status
    {
    WORD    mode ALIGN_WORD;
    DOUBLE  track_freq ALIGN_WORD;
    WORD    over ALIGN_WORD;
    DOUBLE  track_period ALIGN_WORD;
    WORD    times ALIGN_WORD;
    WORD    ipg ALIGN_WORD;
    WORD    ti_chan ALIGN_WORD;        /* tracking input */
    WORD    ti_edge ALIGN_WORD;
    WORD    ti_over ALIGN_WORD;
    WORD    ri_chan ALIGN_WORD;        /* reference input */
    WORD    ri_edge ALIGN_WORD;
    WORD    ri_over ALIGN_WORD;
    } PLL_DP_CLK_STATUS;





typedef struct _sync_dp_clk_status
    {
    DOUBLE  freq ALIGN_WORD;           /* delta freq */
    WORD    times ALIGN_WORD;
    DOUBLE  period ALIGN_WORD;         /* delta period */
    WORD    over ALIGN_WORD;
    WORD    ipg ALIGN_WORD;
    WORD    track_ref ALIGN_WORD;
    WORD    locked ALIGN_WORD;
    } SYNC_DP_CLK_STATUS;



#define STAT_DP_CLK_TRACK    0
#define STAT_DP_CLK_REF      1



typedef struct _ipg_dp_clk_status
    {
    WORD    clock[2] ALIGN_WORD;
    WORD    divider[2] ALIGN_WORD;
    WORD    rate_scalar[2][4] ALIGN_WORD;
    FLOAT   pat_rate[2][4] ALIGN_WORD;
    WORD    xtal_scalar[2] ALIGN_WORD;
    FLOAT   xtal_rate[2] ALIGN_WORD;
    DOUBLE	ftick[2] ALIGN_WORD;
    } IPG_DP_CLK_STATUS;



#define STAT_DP_IPG_COND_NONE        0
#define STAT_DP_IPG_COND_NZC1        1
#define STAT_DP_IPG_COND_NZC2        2
#define STAT_DP_IPG_COND_NZC3        3
#define STAT_DP_IPG_COND_NZC4        4
#define STAT_DP_IPG_COND_SMATCH1     5
#define STAT_DP_IPG_COND_SMATCH2     6
#define STAT_DP_IPG_COND_SMATCH3     7
#define STAT_DP_IPG_COND_SMATCH4     8



typedef struct _s1_dp_ipg_status
    {
    WORD    ipg ALIGN_WORD;
    LWORD   start_adr ALIGN_WORD;    
    LWORD   cpa ALIGN_WORD;
    LWORD   dpa ALIGN_WORD;
    WORD    flag[4] ALIGN_WORD;        /* flags 1, 2, 3, s4     */
    LWORD   counter[5] ALIGN_WORD;     /* counters 1-4 & repeat */
    } S1_DP_IPG_STATUS;





typedef struct _s2_dp_ipg_status
    {
    WORD    ipg ALIGN_WORD;
    LWORD   tos ALIGN_WORD;
    WORD    running ALIGN_WORD;
    WORD    smatch_conn ALIGN_WORD;
    WORD    jsri_reg ALIGN_WORD;
    WORD    stfail ALIGN_WORD;
    WORD    ifail ALIGN_WORD;
    WORD    swc ALIGN_WORD;
    WORD    tci ALIGN_WORD;
    WORD    cond ALIGN_WORD;
    } S2_DP_IPG_STATUS;





typedef struct _s3_dp_ipg_status
    {
    WORD    ipg ALIGN_WORD;
    WORD    nzc[4] ALIGN_WORD;         /* NZC 1-4    */
    WORD    smatch[4] ALIGN_WORD;      /* smatch 1-4 */
    WORD    cycle_valid ALIGN_WORD;    /* valid cycle counter value */
    LWORD   cycle ALIGN_WORD;          /* cycle counter from SPG */
    } S3_DP_IPG_STATUS;




/*-----------------------------------------------------------*/
/*------- simulator VMS SOURCE OR MEASURE STATUS ------------*/
/*-----------------------------------------------------------*/



typedef struct _dp_vms_sim_status
    {
    FLOAT   src_luma_gain ALIGN_WORD;
    FLOAT   src_chroma_gain ALIGN_WORD;
    FLOAT   src_common_mode ALIGN_WORD;
    FLOAT   mea_offset ALIGN_WORD;
    FLOAT   src_alignment_val ALIGN_WORD;  /*  VMS8_S_PGM_ALIGNMENT_VAL */

    WORD    vmshr_flag ALIGN_WORD;

    TEXT    dsp_error ALIGN_BYTE;

    TEXT    src_running ALIGN_BYTE;
    TEXT    src_filter ALIGN_BYTE;
    TEXT    src_gaussian ALIGN_BYTE;
    TEXT    src_mix_bus ALIGN_BYTE;
    TEXT    src_impedence ALIGN_BYTE;
    TEXT    src_output ALIGN_BYTE;
    TEXT    src_connected ALIGN_BYTE;
    TEXT    src_gated ALIGN_BYTE;
    TEXT    src_range ALIGN_BYTE;
    TEXT    src_vmshr_filter_rng ALIGN_BYTE;   /* vmshr filter range */
    TEXT    src_vmshr_filter_con ALIGN_BYTE;   /* vmshr filter connect */
    TEXT    src_scaler ALIGN_BYTE;
    TEXT    src_vmshr_offset_ref ALIGN_BYTE;   /* vmshr offset ref  */

    TEXT    mea_input ALIGN_BYTE;
    TEXT    mea_connect ALIGN_BYTE;
    TEXT    mea_range ALIGN_BYTE;
    TEXT    mea_impedence ALIGN_BYTE;
    TEXT    mea_filter ALIGN_BYTE;
    TEXT    mea_terminate ALIGN_BYTE;
    TEXT    mea_vmshr_filter_rng ALIGN_BYTE;   /* vmshr filter range */
    TEXT    mea_vmshr_filter_con ALIGN_BYTE;   /* vmshr filter connect */
    TEXT    mea_scaler ALIGN_BYTE;

    TEXT    spg_waveform_page_conn ALIGN_BYTE;

    TEXT    ipg ALIGN_BYTE;
    TEXT    sync_connections ALIGN_BYTE;
    TEXT    fail_lines ALIGN_BYTE;

    TEXT    padding ALIGN_BYTE;    /* so that I can move words */

    } DP_VMS_SIM_STATUS;





typedef struct _vms_src_dp_status
    {
    WORD    vms_num ALIGN_WORD;        
    WORD    filter ALIGN_WORD;         
    WORD    gaussian ALIGN_WORD;       
    WORD    mix_bus ALIGN_WORD;        
    FLOAT   common_mode ALIGN_WORD;    
    WORD    range ALIGN_WORD;          
    WORD    impedence ALIGN_WORD;      
    WORD    output ALIGN_WORD;         
    WORD    connected ALIGN_WORD;      
    WORD    gated ALIGN_WORD;          
    WORD    vmshr_flag ALIGN_WORD;
    WORD    vmshr_filter_rng ALIGN_WORD;   /*  vmshr filter range      */
    WORD    vmshr_filter_con ALIGN_WORD;   /*  vmshr filter connect    */
    WORD    scaler ALIGN_WORD;
    WORD    vmshr_offset_ref ALIGN_WORD;   /*  vmshr offset ref        */
    WORD    running ALIGN_WORD;        
    FLOAT   chroma_gain ALIGN_WORD;        /*  unused by vms20         */
    FLOAT   luma_gain ALIGN_WORD;          /*  unused by vms20         */
    FLOAT   alignment_freq ALIGN_WORD;     /*  unused by vms20         */
    WORD    streg ALIGN_WORD;              /*  source timing register  */
   } VMS_SRC_DP_STATUS;





typedef struct _vms_meas_dp_status
    {
    WORD    vms_num ALIGN_WORD;        
    WORD    input ALIGN_WORD;          
    WORD    connect ALIGN_WORD;        
    WORD    range ALIGN_WORD;          
    FLOAT   offset ALIGN_WORD;         
    WORD    impedence ALIGN_WORD;      
    WORD    filter ALIGN_WORD;         
    WORD    terminate ALIGN_WORD;      
    WORD    vmshr_flag ALIGN_WORD;
    WORD    vmshr_filter_rng ALIGN_WORD;   /* vmshr filter range */
    WORD    vmshr_filter_con ALIGN_WORD;   /* vmshr filter connect */
    WORD    scaler ALIGN_WORD;
    WORD    running ALIGN_WORD;        
    } VMS_MEAS_DP_STATUS;





typedef struct _vms_control_dp_status
    {
    WORD    vms_num ALIGN_WORD;       
    WORD    ipg ALIGN_WORD;           
    WORD    fail_reg ALIGN_WORD;      
    WORD    sync_connections ALIGN_WORD; 
    WORD    fail_lines ALIGN_WORD;
/*    WORD    spg_connection;  unused by vms8 */
    WORD    spg_waveform_page_conn ALIGN_WORD;
    WORD    vmshr_flag ALIGN_WORD;
    WORD    dsp_error ALIGN_WORD;     
    } VMS_CONTROL_DP_STATUS;





typedef struct _vms_dsp_dp_status
    {
    WORD    vms_num ALIGN_WORD;        /* offset = 00 */
    WORD    meas_name ALIGN_WORD;      /* offset = 02 */
    WORD    sample_size ALIGN_WORD;    /* offset = 04 */
    WORD    sample_div ALIGN_WORD;     /* offset = 06 */
    WORD    delay_time ALIGN_WORD;     /* offset = 08 */
    WORD    rel_meas ALIGN_WORD;       /* offset = 10 */
    WORD    funct_type ALIGN_WORD;     /* offset = 12 */
    } VMS_DSP_DP_STATUS;




/*****************
 *** Table IDs ***
 *****************/

#define TID_VAL_TMARK_DP_CHAN_STATUS    1
#define TID_RAILS_DP_CHAN_STATUS        3
#define TID_CONNECT_DP_CHAN_STATUS      4
#define TID_RAW_DP_CHAN_STATUS          5
#define TID_DP_TIMELINE_STATUS          6
#define TID_MASTER_DP_CLK_STATUS        7
#define TID_PLL_DP_CLK_STATUS           8
#define TID_SYNC_DP_CLK_STATUS          9
#define TID_IPG_DP_CLK_STATUS           10
#define TID_S1_DP_IPG_STATUS            11
#define TID_S2_DP_IPG_STATUS            12
#define TID_S3_DP_IPG_STATUS            13
#define TID_VMS20_SRC_DP_STATUS         14
#define TID_VMS8_SRC_DP_STATUS          14

#define TID_VMS20_MEAS_DP_STATUS        15
#define TID_VMS8_MEAS_DP_STATUS         15

#define TID_FUNC_MODE_DP_CHAN_STATUS    16

#define TID_VMS8_CONTROL_DP_STATUS      18
#define TID_VMS20_CONTROL_DP_STATUS     19
#define TID_VMS8_DSP_DP_STATUS          20

#define TID_DUT_PATH_DP_CHAN_STATUS     22

#define TID_DP_SPG_SEND_STATUS          1
#define TID_DP_SPG_RECV_STATUS          2
#define TID_DP_SPGS_CHAN_STATUS         3
#define TID_DP_SPGR_CHAN_STATUS         4
#define TID_DP_SPG_FLAG_STATUS          5

/********************************
 *** Action Packet Structures ***
 ********************************/



typedef struct _dp_ap_struct
    {
    WORD    tab_id /*ALIGN_WORD*/;     /* which status struct to fill up */
    WORD    chan_num /*ALIGN_WORD*/;   /* which channel # to use */
    } DP_AP_STRUCT;





/* definitions for pattern debugger */
#define IPG1        1
#define IPG2        2

#define IPG_STOPPED 0
#define IPG_RUNNING 1

#define IPG_CLEAR   0
#define IPG_SET     1

/* WORD 9 definitions */  
#define DBG_WCA_MASK    0x0001
#define DBG_WCA_RECORD  0x0002
#define DBG_WCA_SYNC    0x0004
#define DBG_WCA_IFAIL   0x0008
#define DBG_WCA_STOP    0x0010
#define DBG_SPARE_765   0x00e0
#define DBG_CPA_MASK    0x0100
#define DBG_CPA_RECORD1 0x0200
#define DBG_CPA_RECORD2 0x0400
#define DBG_CPA_SYNCH   0x0800
#define DBG_CPA_IFAIL   0x1000
#define DBG_CPA_STOP    0x2000
#define DBG_SPARE_15_14 0xc000

/* DBG_MASK definitions */
#define MASK_CPA                0x0001
#define MASK_DPA                0x0002
#define MASK_WCA                0x0004
#define MASK_CYCLE_CTR          0x0008                   
#define INVERT_CPA_BOUND        0x0010
#define INVERT_DPA_BOUND        0x0020
#define INVERT_WCA_BOUND        0x0040
#define INVERT_CYCLE_CTR_BOUND  0x0080
#define ALWAYS_RECORD           0x0800
#define MASK_FAIL_LINES         0x1000

/* structures for pattern debugging */



typedef struct _dp_ipg_debug_status
	{                             
	WORD    state ALIGN_WORD;          /* 0 - running; non-zero - reson for stopping. */
    WORD    cpa_adr ALIGN_WORD;        /* cpa address;                                */
	} DP_IPG_DEBUG_STATUS;




/* IPG status struct returned to debugger from IPGs */
                     
typedef struct _dp_ipgs_debug_status
    {
    DP_IPG_DEBUG_STATUS    ipg1;
    DP_IPG_DEBUG_STATUS    ipg2;
    } DP_IPGS_DEBUG_STATUS;


/* debugger action packet sent to IPG to set bits */



typedef struct _dp_ipg_debug_action
    {
    WORD    ipg_id ALIGN_WORD;         /* which ipg (IPG1 or IPG2) */
    WORD    adr ALIGN_WORD;            /* vector address           */
    WORD    action ALIGN_WORD;         /* IPG_SET or IPG_CLEAR     */
    WORD    bit ALIGN_WORD;            /* CPA_SYNCH or CPA_STOP    */
    } DP_IPG_DEBUG_ACTION;



                              
#ifdef  _LTX_CXX
    }
#endif


#endif /* DP_STATUS_PAGE_H  */
