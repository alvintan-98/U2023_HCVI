/* 
 *                 ap_fcttab.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 *  AP_FCTTAB.H -- Opcodes for the AP, to be processed into a
 *                  branch table by "offset_functab"
 *
 *  Assumes :
 *     "include/global_opcodes.h"
 *
 *  Revision:
 *  11/01/93    bkd/pk  SPR #4323 - add AP_FV_ARRAY_VLIST opcode
 *  09-30-92    wendy   Added "AP_VIPTN_LST" -opcode spr700
 *  09-30-90    yur     Added "AP_HA_MEAS" -opcode for the high accuracy measurement
 *  
 *  11-01-89    YUR     Added "Fast AP Functions" AP_PR_FAST_S and AP_PR_FAST_M
 *                          for laser work.
 *  11-09-88    pbr     Created file using UTM's as a template.
 */

/*
 * Define the opcodes that CAN be stored.  Start by defining minimun stored
 *      opcode value and by defining the maximum stored opcode value.
 */                                                                                              
                    
#define AP_FV                TM_MAX_GLOBAL_OP + 1    /*  fv               */
#define AP_FV_A              TM_MAX_GLOBAL_OP + 2    /*  fv_a             */
#define AP_FV_MX             TM_MAX_GLOBAL_OP + 3    /*  fv_mx            */
#define AP_MS_I              TM_MAX_GLOBAL_OP + 4    /*  ms_i             */
#define AP_MS_I_MX           TM_MAX_GLOBAL_OP + 5    /*  ms_i_mx          */
#define AP_MS_I_LM           TM_MAX_GLOBAL_OP + 6    /*  ms_i_lm          */
#define AP_MS_I_MX_LM        TM_MAX_GLOBAL_OP + 7    /*  ms_i_mx_lm       */
#define AP_MS_LI             TM_MAX_GLOBAL_OP + 8    /*  msli             */
#define AP_MS_LI_LM          TM_MAX_GLOBAL_OP + 9    /*  msli_lm          */
#define AP_MS_LI_MX          TM_MAX_GLOBAL_OP + 10   /*  msli_mx          */
#define AP_MS_LI_MX_LM       TM_MAX_GLOBAL_OP + 11   /*  msli_mx_lm       */
#define AP_CLIST             TM_MAX_GLOBAL_OP + 12   /*  clist            */
#define AP_C_CLIST           TM_MAX_GLOBAL_OP + 13   /*  c_clist          */
#define AP_D_CLIST           TM_MAX_GLOBAL_OP + 14   /*  d_clist          */
#define AP_CSET              TM_MAX_GLOBAL_OP + 15   /*  even_cset        */
#define AP_SSET              TM_MAX_GLOBAL_OP + 16   /*  sngl_cset        */
#define AP_EVENT_WT          TM_MAX_GLOBAL_OP + 17   /*  event_wt         */
#define AP_FI                TM_MAX_GLOBAL_OP + 18   /*  fi               */
#define AP_FI_MX             TM_MAX_GLOBAL_OP + 19   /*  fi_mx            */
#define AP_MS_V              TM_MAX_GLOBAL_OP + 20   /*  ms_v             */
#define AP_MS_V_MX           TM_MAX_GLOBAL_OP + 21   /*  ms_v_mx          */
#define AP_MS_V_LM           TM_MAX_GLOBAL_OP + 22   /*  ms_v_lm          */
#define AP_MS_V_MX_LM        TM_MAX_GLOBAL_OP + 23   /*  ms_v_mx_lm       */
#define AP_VHI               TM_MAX_GLOBAL_OP + 24   /*  vhi              */
#define AP_VLO               TM_MAX_GLOBAL_OP + 25   /*  vlo              */
#define AP_CLAMPS            TM_MAX_GLOBAL_OP + 26   /*  clamps           */
#define AP_VPTN_LST          TM_MAX_GLOBAL_OP + 27   /*  vptn_lst         */
#define AP_VPTN_SET          TM_MAX_GLOBAL_OP + 28   /*  vptn_set         */
#define AP_VIPTN_SET         TM_MAX_GLOBAL_OP + 29   /*  vptn_set         */
#define AP_MS_AVG_RAW        TM_MAX_GLOBAL_OP + 30   /*  msraw            */
#define AP_MK_LST_MS         TM_MAX_GLOBAL_OP + 31   /*  mk_lst_ms        */
#define AP_SET_DEBUG         TM_MAX_GLOBAL_OP + 32   /*  set_debug        */
#define AP_MK_HP_MS          TM_MAX_GLOBAL_OP + 33   /*  mk_hp_ms         */
#define AP_ST_PN_TYPE        TM_MAX_GLOBAL_OP + 34   /*  ap_set_ptype     */
#define AP_XEQ_ON_EVENT      TM_MAX_GLOBAL_OP + 35   /*  store_ap_evt     */
#define AP_CB_OP             TM_MAX_GLOBAL_OP + 36   /*  cb_op            */
#define AP_CB_CL             TM_MAX_GLOBAL_OP + 37   /*  cb_cl            */
#define AP_CPTN_LST          TM_MAX_GLOBAL_OP + 38   /*  cptn_lst         */                                                         
#define AP_CPTN_SET          TM_MAX_GLOBAL_OP + 39   /*  cptn_set         */
#define AP_RCB_SET           TM_MAX_GLOBAL_OP + 40   /*  cb_rd            */
#define AP_RCB_LST           TM_MAX_GLOBAL_OP + 41   /*  cb_rd            */
#define AP_OUT_CON           TM_MAX_GLOBAL_OP + 42   /*  out_con          */
#define AP_OUT_DIS           TM_MAX_GLOBAL_OP + 43   /*  out_dis          */
#define AP_MAT_CON           TM_MAX_GLOBAL_OP + 44   /*  mat_con          */
#define AP_MAT_DIS           TM_MAX_GLOBAL_OP + 45   /*  mat_dis          */
#define AP_GATE              TM_MAX_GLOBAL_OP + 46   /*  ap_gate          */
#define AP_ST_LADR           TM_MAX_GLOBAL_OP + 47   /*  tm_set_lword     */
#define AP_ST_WADR           TM_MAX_GLOBAL_OP + 48   /*  tm_set_word      */
#define AP_ST_FADR           TM_MAX_GLOBAL_OP + 49   /*  tm_set_lword     */
#define AP_RD_LADR           TM_MAX_GLOBAL_OP + 50   /*  read_lword       */
#define AP_RD_WADR           TM_MAX_GLOBAL_OP + 51   /*  read_word        */
#define AP_RD_FADR           TM_MAX_GLOBAL_OP + 52   /*  read_lword       */
#define AP_ST_ST             TM_MAX_GLOBAL_OP + 53   /*  st_store         */
#define AP_LD_ST             TM_MAX_GLOBAL_OP + 54   /*  st_load          */
#define AP_CH_STAT           TM_MAX_GLOBAL_OP + 55   /*  ap_ch_stat       */
#define AP_RD_STATUS         TM_MAX_GLOBAL_OP + 56   /*  rd_status        */
#define AP_BANK_SEL          TM_MAX_GLOBAL_OP + 57   /*  bank_set         */
#define AP_NOM_CAL           TM_MAX_GLOBAL_OP + 58   /*  nom_cal          */
#define AP_LOAD_CAL          TM_MAX_GLOBAL_OP + 59   /*  load_cal         */
#define AP_SET_C_LIST        TM_MAX_GLOBAL_OP + 60   /*  set_list         */
#define AP_SET_V_LIST        TM_MAX_GLOBAL_OP + 61   /*  set_list         */ 
#define AP_SET_LCL           TM_MAX_GLOBAL_OP + 62   /*  set_local        */ 
#define AP_RD_LCL            TM_MAX_GLOBAL_OP + 63   /*  read_local       */ 

#define AP_MM_VBL_SNG        TM_MAX_GLOBAL_OP + 64   /*  mmv              */
#define AP_MS_VBL_SNG        TM_MAX_GLOBAL_OP + 65   /*  msv              */
#define AP_MM_LCL_SNG        TM_MAX_GLOBAL_OP + 66   /*  mml              */
#define AP_MS_LCL_SNG        TM_MAX_GLOBAL_OP + 67   /*  msl              */
#define AP_MM_VBL_AVG        TM_MAX_GLOBAL_OP + 68   /*  mmva             */       
#define AP_MS_VBL_AVG        TM_MAX_GLOBAL_OP + 69   /*  msva             */       
#define AP_MM_LCL_AVG        TM_MAX_GLOBAL_OP + 70   /*  mmla             */       
#define AP_MS_LCL_AVG        TM_MAX_GLOBAL_OP + 71   /*  msla             */       
#define AP_MM_VBL_SNG_LI     TM_MAX_GLOBAL_OP + 72   /*  mmvli            */       
#define AP_MS_VBL_SNG_LI     TM_MAX_GLOBAL_OP + 73   /*  msvli            */       
#define AP_MM_LCL_SNG_LI     TM_MAX_GLOBAL_OP + 74   /*  mmlli            */       
#define AP_MS_LCL_SNG_LI     TM_MAX_GLOBAL_OP + 75   /*  mslli            */       
#define AP_MM_VBL_AVG_LI     TM_MAX_GLOBAL_OP + 76   /*  mmvali           */       
#define AP_MS_VBL_AVG_LI     TM_MAX_GLOBAL_OP + 77   /*  msvali           */       
#define AP_MM_LCL_AVG_LI     TM_MAX_GLOBAL_OP + 78   /*  mmlali           */       
#define AP_MS_LCL_AVG_LI     TM_MAX_GLOBAL_OP + 79   /*  mslali           */       

#define AP_E_MM_VBL_SNG      TM_MAX_GLOBAL_OP + 80   /*  mmv              */       
#define AP_E_MS_VBL_SNG      TM_MAX_GLOBAL_OP + 81   /*  msv              */       
#define AP_E_MM_LCL_SNG      TM_MAX_GLOBAL_OP + 82   /*  evt_ml           */       
#define AP_E_MS_LCL_SNG      TM_MAX_GLOBAL_OP + 83   /*  evt_ml           */       
#define AP_E_MM_VBL_AVG      TM_MAX_GLOBAL_OP + 84   /*  mmva             */       
#define AP_E_MS_VBL_AVG      TM_MAX_GLOBAL_OP + 85   /*  msva             */       
#define AP_E_MM_LCL_AVG      TM_MAX_GLOBAL_OP + 86   /*  mmla             */       
#define AP_E_MS_LCL_AVG      TM_MAX_GLOBAL_OP + 87   /*  msla             */       
#define AP_E_MM_VBL_SNG_LI   TM_MAX_GLOBAL_OP + 88   /*  mmvli            */       
#define AP_E_MS_VBL_SNG_LI   TM_MAX_GLOBAL_OP + 89   /*  msvli            */       
#define AP_E_MM_LCL_SNG_LI   TM_MAX_GLOBAL_OP + 90   /*  emmlli           */       
#define AP_E_MS_LCL_SNG_LI   TM_MAX_GLOBAL_OP + 91   /*  emmlli           */       
#define AP_E_MM_VBL_AVG_LI   TM_MAX_GLOBAL_OP + 92   /*  mmvali           */       
#define AP_E_MS_VBL_AVG_LI   TM_MAX_GLOBAL_OP + 93   /*  msvali           */       
#define AP_E_MM_LCL_AVG_LI   TM_MAX_GLOBAL_OP + 94   /*  mmlali           */       
#define AP_E_MS_LCL_AVG_LI   TM_MAX_GLOBAL_OP + 95   /*  mslali           */       

#define AP_RCV_MEAS          TM_MAX_GLOBAL_OP + 96   /*  rcv_meas         */       
#define AP_RCV_LI_MEAS       TM_MAX_GLOBAL_OP + 97   /*  rcv_li_meas      */

#define AP_CLR_EVENTS        TM_MAX_GLOBAL_OP + 98   /*  clr_events       */
#define AP_ENB_EVENT         TM_MAX_GLOBAL_OP + 99   /*  enb_event        */
#define AP_DIS_EVENT         TM_MAX_GLOBAL_OP + 100  /*  dis_event        */
#define AP_SEND_EVENT        TM_MAX_GLOBAL_OP + 101  /*  send_event       */

#define AP_RD_ALARMS         TM_MAX_GLOBAL_OP + 102  /*  tm_rd_alarms     */  
#define AP_MSK_ALARMS        TM_MAX_GLOBAL_OP + 103  /*  mask_alarms      */
#define AP_UNMSK_ALARMS      TM_MAX_GLOBAL_OP + 104  /*  unmask_alarms    */
#define AP_UPGRD_ALARMS      TM_MAX_GLOBAL_OP + 105  /*  upgrade_alarms   */
#define AP_DNGRD_ALARMS      TM_MAX_GLOBAL_OP + 106  /*  downgrade_alarms */

#define AP_MC_I              TM_MAX_GLOBAL_OP + 107  /*  ms_i             */
#define AP_MC_I_MX           TM_MAX_GLOBAL_OP + 108  /*  ms_i_mx          */
#define AP_MC_I_LM           TM_MAX_GLOBAL_OP + 109  /*  ms_i_lm          */
#define AP_MC_I_MX_LM        TM_MAX_GLOBAL_OP + 110  /*  ms_i_mx_lm       */
#define AP_MC_LI             TM_MAX_GLOBAL_OP + 111  /*  msli             */
#define AP_MC_LI_LM          TM_MAX_GLOBAL_OP + 112  /*  msli_lm          */
#define AP_MC_LI_MX          TM_MAX_GLOBAL_OP + 113  /*  msli_mx          */
#define AP_MC_LI_MX_LM       TM_MAX_GLOBAL_OP + 114  /*  msli_mx_lm       */
#define AP_MC_V              TM_MAX_GLOBAL_OP + 115  /*  ms_v             */
#define AP_MC_V_MX           TM_MAX_GLOBAL_OP + 116  /*  ms_v_mx          */
#define AP_MC_V_LM           TM_MAX_GLOBAL_OP + 117  /*  ms_v_lm          */
#define AP_MC_V_MX_LM        TM_MAX_GLOBAL_OP + 118  /*  ms_v_mx_lm       */

#define AP_DZ_HEAD           TM_MAX_GLOBAL_OP + 120  /*  dz_to_head       */
#define AP_DZ_CRATE          TM_MAX_GLOBAL_OP + 121  /*  dz_to_crate      */
#define AP_PK_BANK           TM_MAX_GLOBAL_OP + 122  /*  pick_ap_bank     */
#define AP_RD_C_ALARMS       TM_MAX_GLOBAL_OP + 123  /*  read_chan_alarms */

/* Start of Digital AP Functions */

#define AP_DD_DPAT           TM_MAX_GLOBAL_OP + 124  /*  dd_dpat          */
#define AP_RC_DPAT           TM_MAX_GLOBAL_OP + 125  /*  rc_dpat          */
#define AP_DDHZ_DPAT         TM_MAX_GLOBAL_OP + 126  /*  ddhz_dpat        */
#define AP_DDRC_DPAT         TM_MAX_GLOBAL_OP + 127  /*  ddrc_dpat        */
#define AP_DDDC_DPAT         TM_MAX_GLOBAL_OP + 128  /*  dddc_dpat        */

#define AP_SET_DPAT          TM_MAX_GLOBAL_OP + 129  /*  set_dpat         */
#define AP_LOAD_DPAT         TM_MAX_GLOBAL_OP + 130  /*  load_dpat        */

#define AP_CAL_CON           TM_MAX_GLOBAL_OP + 131  /*  cal_con          */
#define AP_CAL_DIS           TM_MAX_GLOBAL_OP + 132  /*  cal_dis          */
#define AP_RD_PTYPE          TM_MAX_GLOBAL_OP + 133  /*  ap_rd_ptype      */

#define AP_OUT_MODE          TM_MAX_GLOBAL_OP + 134  /*  out_mode         */
#define AP_SET_MATRIX        TM_MAX_GLOBAL_OP + 135  /*  set_matrix       */
#define AP_OPEN_MATRIX       TM_MAX_GLOBAL_OP + 136  /*  open_matrix      */
#define AP_CLOSE_MATRIX      TM_MAX_GLOBAL_OP + 137  /*  close_matrix     */

#define AP_EXPLICIT_CONN     TM_MAX_GLOBAL_OP + 138  /*  exp_con          */      
#define AP_EXPLICIT_DISCONN  TM_MAX_GLOBAL_OP + 139  /*  exp_dis          */      

#define AP_ENB_EXT_LOW_I     TM_MAX_GLOBAL_OP + 140  /*  set_ext_low_i    */
#define AP_DIS_EXT_LOW_I     TM_MAX_GLOBAL_OP + 141  /*  set_ext_low_i    */

/* Start of Fast AP Functions */

#define AP_PR_FAST_S         TM_MAX_GLOBAL_OP + 145  /*  prep_f_s         */
#define AP_PR_FAST_M         TM_MAX_GLOBAL_OP + 146  /*  prep_f_m         */  

#define AP_HA_MEAS           TM_MAX_GLOBAL_OP + 147 /*   meas_ha          */
#define AP_VIPTN_LST         TM_MAX_GLOBAL_OP + 148  /*  vptn_lst         */

#define AP_F_ARRAY_VLIST     TM_MAX_GLOBAL_OP + 149  /*  ap_f_vlist      */
#define AP_FI_A              TM_MAX_GLOBAL_OP + 150  /*  fi_a             */
/*
 * Define symbols so functab routine can process file.
 */

#define LAST_AP_OPCODE        TM_MAX_GLOBAL_OP +  150  /* must be same as    */
                                                       /* last opcode        */

#define DUMMY_AP_OPCODE       LAST_AP_OPCODE +  1      /* must be 1 more     */
                                                       /* than last opcode   */

