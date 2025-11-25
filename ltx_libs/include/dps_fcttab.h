/* 
 *                 dps_fcttab.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1990, 1992, 1997 LTX Corporation
 *
 *
 *  DPS_FCTTAB.H -- Opcodes for the DPS, to be processed into a
 *                  branch table by "offset_functab"
 *
 *  Assumes :
 *     "include/global_opcodes.h"
 *
 *  Revision:
 *  
 *  97-06-24    ras     SPR 10491, Added DPS_IGNORE_ALARMS to allow users to ignore clamp alarms
 *  97-04-17    rice    SPR 9159, Added DPS_FI_A for 
 *                        "set dps <chanid> to fi <farray>...".
 *  92-04-17    tga     Changed DPS_EVENTS_CLR from dps_events_clr to clr_events.
 *  90-02-27    dre     Created file using AP's as a template.
 */ 

/*
 * Define the opcodes that CAN be stored.  Start by defining minimun stored
 *      opcode value and by defining the maximum stored opcode value.
 */                                                                                              
  
#define DPS_FV               TM_MAX_GLOBAL_OP + 1    /*  fv               */
#define DPS_FV_A             TM_MAX_GLOBAL_OP + 2    /*  fv_a             */
#define DPS_FV_MX            TM_MAX_GLOBAL_OP + 3    /*  fv_mx            */
#define DPS_MS_I             TM_MAX_GLOBAL_OP + 4    /*  ms_i             */
#define DPS_MS_I_MX          TM_MAX_GLOBAL_OP + 5    /*  ms_i_mx          */
#define DPS_MS_I_LM          TM_MAX_GLOBAL_OP + 6    /*  ms_i_lm          */
#define DPS_MS_I_MX_LM       TM_MAX_GLOBAL_OP + 7    /*  ms_i_mx_lm       */
#define DPS_APPLY_HW         TM_MAX_GLOBAL_OP + 8    /*  apply_dps_hw     */
#define DPS_WAIT             TM_MAX_GLOBAL_OP + 9    /*  hold_dps         */
#define DPS_F_VLIST          TM_MAX_GLOBAL_OP + 10   /*  dps_f_vlist      */
#define DPS_CLIST            TM_MAX_GLOBAL_OP + 12   /*  clist            */
#define DPS_C_CLIST          TM_MAX_GLOBAL_OP + 13   /*  c_clist          */
#define DPS_D_CLIST          TM_MAX_GLOBAL_OP + 14   /*  d_clist          */
#define DPS_CSET             TM_MAX_GLOBAL_OP + 15   /*  cset             */
#define DPS_SSET             TM_MAX_GLOBAL_OP + 16   /*  sngl_cset        */
#define DPS_EVENT_WT         TM_MAX_GLOBAL_OP + 17   /*  event_wt         */
#define DPS_FI               TM_MAX_GLOBAL_OP + 18   /*  fi               */
#define DPS_FI_MX            TM_MAX_GLOBAL_OP + 19   /*  fi_mx            */
#define DPS_MS_V             TM_MAX_GLOBAL_OP + 20   /*  ms_v             */
#define DPS_MS_V_MX          TM_MAX_GLOBAL_OP + 21   /*  ms_v_mx          */
#define DPS_MS_V_LM          TM_MAX_GLOBAL_OP + 22   /*  ms_v_lm          */
#define DPS_MS_V_MX_LM       TM_MAX_GLOBAL_OP + 23   /*  ms_v_mx_lm       */
#define DPS_PREP_FAST_S      TM_MAX_GLOBAL_OP + 24   /*  prep_f_s         */
#define DPS_PREP_FAST_M      TM_MAX_GLOBAL_OP + 25   /*  prep_f_m         */
#define DPS_CLAMPS           TM_MAX_GLOBAL_OP + 26   /*  clamps           */
#define DPS_FI_A             TM_MAX_GLOBAL_OP + 27   /*  fi_a             */
#define DPS_MK_LST_MS        TM_MAX_GLOBAL_OP + 31   /*  mk_lst_ms        */
#define DPS_SET_DEBUG        TM_MAX_GLOBAL_OP + 32   /*  set_debug        */
#define DPS_MK_HP_MS         TM_MAX_GLOBAL_OP + 33   /*  mk_hp_ms         */
#define DPS_MS_AVG_RAW       TM_MAX_GLOBAL_OP + 34   /*  msraw            */
#define DPS_XEQ_ON_EVENT     TM_MAX_GLOBAL_OP + 35   /*  store_ap_evt     */
#define DPS_LOOP             TM_MAX_GLOBAL_OP + 36   /*  loop_comp        */
#define DPS_CAP              TM_MAX_GLOBAL_OP + 37   /*  cap              */
#define DPS_RIP              TM_MAX_GLOBAL_OP + 38   /*  rip              */
#define DPS_RIP_WG           TM_MAX_GLOBAL_OP + 39   /*  rip_wg           */
#define DPS_HD_CON           TM_MAX_GLOBAL_OP + 40   /*  hd_con           */
#define DPS_MT_CON           TM_MAX_GLOBAL_OP + 41   /*  mt_con           */
#define DPS_CL_CON           TM_MAX_GLOBAL_OP + 42   /*  cl_con           */
#define DPS_DISCON           TM_MAX_GLOBAL_OP + 43   /*  discon           */
#define DPS_PK_BANK          TM_MAX_GLOBAL_OP + 45   /*  pick_dps_bank    */
#define DPS_GATE             TM_MAX_GLOBAL_OP + 46   /*  dps_gate         */
#define DPS_ST_LADR          TM_MAX_GLOBAL_OP + 47   /*  tm_set_lword     */
#define DPS_ST_WADR          TM_MAX_GLOBAL_OP + 48   /*  tm_set_word      */
#define DPS_ST_FADR          TM_MAX_GLOBAL_OP + 49   /*  dps_st_fadr      */
#define DPS_RD_LADR          TM_MAX_GLOBAL_OP + 50   /*  read_lword       */
#define DPS_RD_WADR          TM_MAX_GLOBAL_OP + 51   /*  read_word        */
#define DPS_RD_FADR          TM_MAX_GLOBAL_OP + 52   /*  dps_rd_fadr      */
#define DPS_ST_ST            TM_MAX_GLOBAL_OP + 53   /*  st_store         */
#define DPS_LD_ST            TM_MAX_GLOBAL_OP + 54   /*  st_load          */
#define DPS_CH_STAT          TM_MAX_GLOBAL_OP + 55   /*  dps_ch_stat      */
#define DPS_RD_STATUS        TM_MAX_GLOBAL_OP + 56   /*  rd_status        */
#define DPS_BANK_SEL         TM_MAX_GLOBAL_OP + 57   /*  bank_set         */
#define DPS_NOM_CAL          TM_MAX_GLOBAL_OP + 58   /*  nom_cal          */
#define DPS_LOAD_CAL         TM_MAX_GLOBAL_OP + 59   /*  load_cal         */
#define DPS_SET_C_LIST       TM_MAX_GLOBAL_OP + 60   /*  set_c_list       */
#define DPS_SET_V_LIST       TM_MAX_GLOBAL_OP + 61   /*  set_v_list       */
#define DPS_SET_LCL          TM_MAX_GLOBAL_OP + 62   /*  set_local        */
#define DPS_RD_LCL           TM_MAX_GLOBAL_OP + 63   /*  read_local       */
#define DPS_MM_VBL_SNG       TM_MAX_GLOBAL_OP + 64   /*  mmv              */
#define DPS_MS_VBL_SNG       TM_MAX_GLOBAL_OP + 65   /*  msv              */
#define DPS_MM_LCL_SNG       TM_MAX_GLOBAL_OP + 66   /*  mml              */
#define DPS_MS_LCL_SNG       TM_MAX_GLOBAL_OP + 67   /*  msl              */
#define DPS_MM_VBL_AVG       TM_MAX_GLOBAL_OP + 68   /*  mmva             */
#define DPS_MS_VBL_AVG       TM_MAX_GLOBAL_OP + 69   /*  msva             */
#define DPS_MM_LCL_AVG       TM_MAX_GLOBAL_OP + 70   /*  mmla             */
#define DPS_MS_LCL_AVG       TM_MAX_GLOBAL_OP + 71   /*  msla             */
#define DPS_E_MM_VBL_SNG     TM_MAX_GLOBAL_OP + 80   /*  mmv              */
#define DPS_E_MS_VBL_SNG     TM_MAX_GLOBAL_OP + 81   /*  msv              */
#define DPS_E_MM_LCL_SNG     TM_MAX_GLOBAL_OP + 82   /*  evt_ml           */
#define DPS_E_MS_LCL_SNG     TM_MAX_GLOBAL_OP + 83   /*  evt_ml           */
#define DPS_E_MM_VBL_AVG     TM_MAX_GLOBAL_OP + 84   /*  mmva             */
#define DPS_E_MS_VBL_AVG     TM_MAX_GLOBAL_OP + 85   /*  msva             */
#define DPS_E_MM_LCL_AVG     TM_MAX_GLOBAL_OP + 86   /*  mmla             */
#define DPS_RCV_MEAS         TM_MAX_GLOBAL_OP + 96   /*  rcv_meas         */
#define DPS_CLR_EVENTS       TM_MAX_GLOBAL_OP + 98   /*  clr_events       */
#define DPS_ENB_EVENT        TM_MAX_GLOBAL_OP + 99   /*  enb_event        */
#define DPS_DIS_EVENT        TM_MAX_GLOBAL_OP + 100  /*  dis_event        */
#define DPS_SEND_EVENT       TM_MAX_GLOBAL_OP + 101  /*  send_event       */
#define DPS_RD_ALARMS        TM_MAX_GLOBAL_OP + 102  /*  tm_rd_alarms     */  
#define DPS_MSK_ALARMS       TM_MAX_GLOBAL_OP + 103  /*  mask_alarms      */
#define DPS_UNMSK_ALARMS     TM_MAX_GLOBAL_OP + 104  /*  unmask_alarms    */
#define DPS_UPGRD_ALARMS     TM_MAX_GLOBAL_OP + 105  /*  upgrade_alarms   */
#define DPS_DNGRD_ALARMS     TM_MAX_GLOBAL_OP + 106  /*  downgrade_alarms */
#define DPS_IGNORE_ALARMS    TM_MAX_GLOBAL_OP + 107  /*  ignore_clamp_alarms */
#define DPS_RD_G256          TM_MAX_GLOBAL_OP + 108  /*  get_g256         */
#define DPS_WRT_G256         TM_MAX_GLOBAL_OP + 109  /*  set_g256         */
#define DPS_RD_DP_DAC        TM_MAX_GLOBAL_OP + 110  /*  get_dp_dac_adj   */
#define DPS_WRT_DP_DAC       TM_MAX_GLOBAL_OP + 111  /*  set_dp_dac_adj   */
#define DPS_RD_BIT_ERR       TM_MAX_GLOBAL_OP + 112  /*  get_bit_err      */
#define DPS_WRT_BIT_ERR      TM_MAX_GLOBAL_OP + 113  /*  set_bit_err      */
#define DPS_STORE_APC        TM_MAX_GLOBAL_OP + 114  /*  store_apc_cals   */

#define DPS_DC100_CONN       TM_MAX_GLOBAL_OP + 118  /*  dc100_connect    */
#define DPS_DC100_DCON       TM_MAX_GLOBAL_OP + 119  /*  dc100_discon     */
#define DPS_DC100_MAX_V      TM_MAX_GLOBAL_OP + 120  /*  dc100_max        */
#define DPS_DC100_MAX_DEV    TM_MAX_GLOBAL_OP + 121  /*  dc100_max_dev    */
#define DPS_DC100_FILTER     TM_MAX_GLOBAL_OP + 122  /*  dc100_filter     */
#define DPS_DC100_SET_CAL    TM_MAX_GLOBAL_OP + 123  /*  dc100_set_cal    */
#define DPS_DC100_SET_CMRR   TM_MAX_GLOBAL_OP + 124  /*  dc100_set_cmrr   */
#define DPS_DC100_NULL       TM_MAX_GLOBAL_OP + 125  /*  dc100_null       */
#define DPS_DC100_MS         TM_MAX_GLOBAL_OP + 126  /*  dc100_ms         */
#define DPS_DC100_NOM_CAL    TM_MAX_GLOBAL_OP + 127  /*  dc100_ld_noms    */
#define DPS_DC100_LOAD_CAL   TM_MAX_GLOBAL_OP + 128  /*  dc100_ld_cals    */
#define DPS_DC100_STORE_CAL  TM_MAX_GLOBAL_OP + 129  /*  dc100_store_cals */
#define DPS_DC100_CHAN       TM_MAX_GLOBAL_OP + 130  /*  dc100_chan_sel   */
#define DPS_DC100_DVM        TM_MAX_GLOBAL_OP + 131  /*  dc100_dvm        */
#define DPS_DC100_HW_CONFIG  TM_MAX_GLOBAL_OP + 132  /*  dc100_iu_present */
#define DPS_DC100_STATUS     TM_MAX_GLOBAL_OP + 133  /*  dc100_status     */
#define DPS_DC100_DBG        TM_MAX_GLOBAL_OP + 134  /*  dc100_debug      */
#define DPS_DC100_WRITE_CALS TM_MAX_GLOBAL_OP + 135  /*  dc100_write_cals */
#define DPS_DC100_READ_CALS  TM_MAX_GLOBAL_OP + 136  /*  dc100_read_cals  */
#define DPS_DC100_STOR_VCALS TM_MAX_GLOBAL_OP + 137  /*  dc100_store_vcals */
#define DPS_DC100_RTRV_VCALS TM_MAX_GLOBAL_OP + 138  /*  dc100_retrieve_vcals */
/*
 * Define symbols so functab routine can process file.
 */

#define LAST_DPS_OPCODE      TM_MAX_GLOBAL_OP + 138  /* must be same as    */
                                                     /* last opcode        */

#define DUMMY_DPS_OPCODE     LAST_DPS_OPCODE + 1     /* must be 1 more     */
                                                     /* than last opcode   */

