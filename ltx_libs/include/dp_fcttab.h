/*******************************************************************************
 *  This header file is the property of LTX Corporation.
 *                
 *          Copyright 1988, LTX Corporation
 *
 *  dp_fcttab.h -- Opcodes for the dp, to be processed into a
 *                 branch table by "offset_functab"
 *******************************************************************************
 */
/*******************************************************************************
 *  REVISION HISTORY: 
 * 
 *  97-01-15    rtp     HSDP, added DP_MCLK_SET_VMS_DIV clk_set_vms_div
 *  96-08-13    JEC     HSDP, Added DP_MCLK_CONFIG, changed DP_MCLK_TYPE_PTS1000 to
 *                      unimplemented instruction. 
 *  96-12-12    RTP     SPR 9520 Added DP_CHAN_READ_CRC and DP_CHAN_READ_LDM_ADR
 *  96-11-22    rtp     SPR 9577 HSDP Added DP_CLK_CIF_CTRL_READ and DP_CLK_CIF_CTRL_SET 
 *                      to call clk_wr_cif_reg and clk_rd_cif_reg to read and set 
 *                      the registers on the MC_CIF
 *  96-06-24    JEC     spr 6903, Added DP_LOAD_MCC_CAL
 *  96-04-15    ctucker Added DP_DUMP_MEM to dump simulator memory for virtual test.    
 *  95-09-06    JEC     Added DP_TMUX_LD_STATE and DP_TMUX_ST_STATE for tmu mux project.
 *  95-08-16    RTP     SPR 7224 Added DP_LWF_RD_IGEN_SET and DP_LWF_RD_LAST_DP_CHAN
 *  95-Jan-19   RTP     Added DP_SET_VMS_FMTR_REG vms_set_reg_w_shadow
 *  94-Apr-14   RTP/Ken Added DP_RD_FAIL_CHAN_SGL
 *  94-Jan-26   RTP     Added DP_SSDP_READ_REC_MEM and DP_SSDP_LOAD_REC_MEM with real instructions
 *  94-Jan-17   RTP     Added DP_SSDP_READ_REC_MEM and DP_SSDP_LOAD_REC_MEM as unimplemented
 *  22-Oct-93   JEC     For opcode DP_SET_SEQ, replaced dp_sset_mbr() with unimplemented
 *                      instruction.  This opcode is no longer used, and therefore I want
 *                      to obsolete the driver code rather than revise it to deal with the
 *                      null set problem.  Part of spr2964.
 *  93-Oct-27   RTP     SPR 4025 Deleted dp_cpm_start_nvc
 *  16-Sep-93   Dan     Added DP_LWF_SSD_LOG.
 *  93-Sep-02   RTP     SPR 4004 Added v20_set_mux_mode
 *  93-Aug-21   RTP     SPR 4025 Added dp_cpm_start_nvc
 *  93-Aug-05   RTP     Added v8_wave_page_new
 *  93-Aug-20   JEC     For DP_CHAN_SIG_GUARD, replaced unimplement_instr with dp_sg_rails()
 *  93-Jun-21   RTP     merge 4.4.1 into 4.5
 *  93-Jun-14   JEC     Changed DP_VMS8_TEST_LOAD to unimplement_instr (NOT used).
 *  93-Jan-28   JEC     Added DP_CHAN_SIG_GUARD, DP_CHAN_SLEW_RATE, DP_CHAN_EXT_TH_CONN
 *                      for hiper pin card.
 *  92-Dec-8    JEC     Added DP_SET_TH_REG_EXT for hiper pin primitive.
 *  92-Mar-02   RTP     Added vmshr statements
 *                      Changed common names to be the save for vms connects
 *  92-Nov-19   RTP     SPR 3440  Added DP_VMS8_SRC_MAX_CA
 *   5-Nov-92   JEC     Changed call v20_rd_fails to unimplemented instruction because
 *                        function has never been used.  Both vms8 and vms20 call v8_rd_fails
 *  92-Nov-03   RTP     added DP_VMS8_SET_HEADI_REG for VMS20HR set head register
 *                      added space for DP_DSP_PRESCALE_I
 *                                      DP_VMS20_CLK_SCALAR
 *                                      DP_VMS8_CLK_SCALAR
 *                                      DP_VMSHR_LOAD_DIG_FILT
 *                                      DP_VMS_HR_HS_TYPE_SET
 *                                      DP_VMS_OFFSET_REF_CON
 *                                      DP_VMS_HR_HS_TYPE_READ
 *                                      DP_VMSHR_SET_DAC_MODE
 *  92-Nov-03   RTP     SPR 3440 Added DP_VMS8C_SET_TO_LUMA and DP_VMS8C_SET_TO_CHROMA
 *  26-Oct-92   SKIP    Added new opcode DP_RD_DPA_LOG for read dp ipg 1 pattern dpa log...
 *                      syntax.
 *  92-Oct-13   RTP     Added v_s_cacmode and v_m_cacmode spr 3316 v34
 *  08-Oct-92   SKIP    - Added new opcodes DP_CHAN_MARKER_ARR, and DP_CHAN_RAIL_ARR to
 *                        call dp_mark_all and dp_rail_all. The old opcodes DP_CHAN_MARKERS
 *                        and DP_CHAN_RAILS call dp_chan_trans to translate the pre-high accuracy
 *                        function packets to the new functionpacket formats. For SPR# 3260.
 *  92-Aug-11   Dan     - Changed constant name DP_SPG_RD_PAUSE_FLAG to DP_SPG_RUNNING_FLAG
 *                        and likewise changed the routine from spg_pause() to
 *                        spg_running_flag() (spr #2665).
 *                      - Changed constant name DP_SPG_DCON_VIOL to DP_SPG_CONN_VIOL
 *  92-JUN-15   JEC     For opcode DP_VMS8_PROC_STS, replaced unimplemented with v8_pr_status
 *  92-May-26   JEC     Added DP_VMS8_WAIT function wait_for_vms8()
 *  92-May-6    RTP     Implemented dsp_spg_connect
 *  92-Apr-27   JEC     Added DP_DSP_WAIT function wait_for_vms20(), also DP_DSP_56K_ERR
 *  92-Mar-10   Dan     Added the routines for DP_CHAN_HSC_ENABLE, DP_CHAN_HSC_CONFIG
 *                      DP_CHAN_HSC_SCALER, & DP_CHAN_HSC_ABORT
 *  92-Mar-03   Dan     Added DP_CHAN_HSC_REFRESH
 *  92-Feb-27   RTP     Added DP_VMS8_LD_PAT_NOMINAL
 *                      implemented DP_VMS20_LOAD_NOMINAL
 *  92-Feb-11   BET     Added DP_SPG_RD_LOG_MEM and DP_SPG_RD_PAUSE_FLAG
 *  92-Feb-10   Dan     Redefined some HSC opcodes at the previously reserved locations.
 *  92-Feb-10   BET     Restored the calls that RTP made unimplemented.
 *  92-Feb-08   RTP     Changed to call unimplement_instr:  DP_SPG_RD_CYCLE_CNTRS,
 *                      DP_CHAN_SET_HSC_REG, DP_CHAN_READ_HSC_REG, DP_CHAN_HSC_MARKERS
 *  92-Jan-06   RTP     Added VMS cal opcodes
 *  92-Jan-14   BET     Added DP_SPG_RD_CYCLE_CNTRS
 *      SKIP    11/14/91    ANSI TASK FORCE
 *  91-Nov-14   Dan     Added DP_CHAN_HSC_MARKERS
 *  91-OCT-29   RTP     Added VMS cal opcodes
 *  91-Oct-23   Dan     Added DP_CHAN_SET_HSC_REG & DP_CHAN_READ_HSC_REG
 *  91-OCT-13   BET     Added DP_SPG_LOAD_STATE
 *  91-OCT-09   JEC     Removed v20_sz_s, obsolete 
 *  91-Oct-08   Dan     Added DP_IPG_SET_REG_N_SHDW
 *  91-OCT-02   BET     Added DP_SPG_STORE_STATE 
 *  91-SEP-11   Wendy   Added DP_READ_HEAD_CNT
 *  91-Sep-09   JEC     Added calls to v8_str_state and v8_ld_state,
 *                      Removed call to v20_sz_state.
 *  91-JUL-16   BET     Added DP_SPG_DCON_SEND_RECV
 *  91-JUL-09   BET     Added DP_SPG_SEND_RECV
 *  91-JUL-08   Wendy   Added DP_SPG_STATUS_PAGE
 *  91-Jul-10   BET     Added DP_SPG_SET_BIT_MODE & DP_SPG_DCON_VIOL
 *  91-May-02   Dan     Added DP_CHAN_CON_SEND & DP_CHAN_CON_RECV
 *  91-Apr-24   RTP     Added DP_VMS8_RESET_FCT_IDX  DP_VMS20_RESET_FCT_IDX
 *  91-Apr-23   Izzy    Added DP_CHAN_RD_QFAILS opcode.
 *  91-Apr-21   SKIP    Added DP_CHAN_LCM_WRITE and DP_CHAN_LCM_READ opcodes.
 *  91-Apr-20   Izzy    Changed DP_QUICK_FAIL_LIST & DP_QUICK_FAIL_BOOL to call unimplement_instr
 *  91-Apr-20   SKIP    Added DP_CHAN_PV_RESIDUE opcode
 *  91-Apr-18   Lynn    Added v20_clr_fails and v20_rd_fails
 *  91-Apr-16   Izzy    Un-did below change at tm_integ level.
 *  91-Apr-16   Izzy    Temporarily changed v8_clr_fails and v8_rd_fails
 *                      to allow file to be pushed to hold.             
 *  91-Apr-07   Izzy    Added DP_CHAN_ST_STATE and DP_CHAN_LD_STATE.
 *  91-Mar-29   Lynn    Added DP_VMS8_FAIL_CTRL        DP_VMS20_FAIL_CTRL
 *                            DP_VMS8_CLEAR_FAILS      DP_VMS8_READ_FAILS
 *                            DP_VMS8_SYNC_CTRL        DP_VMS20_SYNC_CTRL
 *  91-Mar-28   Dan     Added DP_SPG_CONN_IPG
 *  91-Mar-27   RTP     changed DP_VMS20_SCR_CAL_UPD to DP_VMS20_SRC_CAL_UPD
 *                      changed DP_VMS8_SCR_CAL_UPD  to DP_VMS8_SRC_CAL_UPD
 *                      changed DP_VMS8_SET_SRC_DAC, DP_DSP_SET_SRC_DAC, 
 *                              DP_VMS8_SET_MEA_DAC, DP_DSP_SET_MEA_DAC to dsp_hd_wr_uncal
 *                      defined DP_VMS8_SET_TO_LUMA     as  v8_set_luma
 *                      defined DP_VMS8_SET_TO_CHROMA   as  v8_set_chroma
 *                      defined DP_VMS8_SET_TO_MAX      as  vms8_s_max
 *                      defined DP_VMS8_SET_TO_OFFSET   as  v8_s_cmode
 *                      defined DP_VMS8_SET_TO_ALIGN    as  v8_set_align_freq
 *  91-Mar-19   wendy   Added  DP_DUT_PATH_EXPR, DP_DUT_PATH_ARRAY
 *  91-Mar-13   Izzy    Changed DP_CMP_RAILS, DP_DRV_RAILS, DP_ISNK_RAILS,DP_ISRC_RAILS,
 *                              and DP_SET_MARKER to call unimplement_instr.
 *                              DP_SET_MODE to call dp_trans_chan().
 *  91-Mar-3    RTP      Deactivated DP_VMS8_RMS_CONNECT DP_VMS8_RMS_DISCONNECT DP_VMS8_RMS_MEASURE   
 *  91-Feb-26   RTP     Added DP_VMS8_SET_TO_LUMA
 *                            DP_VMS8_SET_TO_CHROMA
 *                            DP_VMS8_SET_TO_MAX
 *                            DP_VMS8_SET_TO_OFFSET
 *                            DP_VMS8_SET_TO_ALIGN
 *  91-Feb-25   wendy   Added  DP_CHAN_CONFIG    as unimplemented instr for now
 *                             DP_CHAN_CLK_CONFIG
 *                             DP_CHAN_TRISTATE  
 *                             DP_CHAN_DRIVER    
 *  91-Feb-22   SKIP    Added DP_TOFS_CTRL to enable or disable timing offset calculation
 *                      at start pattern time.
 *  91-Feb-20   RTP     Added DP_VMS8_GATE_ON_OFF and DP_DSP_GATE_ON_OFF
 *  91-Feb-15   wendy   Added DP_CHAN_MUX, DP_CHAN_STATIC_MODE as unimplemented instr for now
 *                            and DP_CHAN_LOAD_CURRENT for dp_quick
 *  91-Feb-11   RTP     Added DP_VMS8_RESET_ARY_IDX  DP_VMS20_RESET_ARY_IDX
 *  91-Feb-05   wendy   Added DP_HIVOLT_PIN_DIS
 *  91-Feb-01   Lynn    Added DP_VMS8_STATUS_PAGE
 *  91-Jan-24   RTP     Added DP_VMS8_LOAD_PAT_CAL
 *                            DP_VMS8_LOAD_NOMINAL DP_VMS20_LOAD_NOMINAL
 *                            DP_VMS8_LOAD_CAL_ARY  DP_VMS20_LOAD_CAL_ARY
 *                            DP_VMS8_LOAD_CAL_FILE  DP_VMS20_LOAD_CAL_FILE
 *  91-Jan-24   RTP     Added vms8_adc_read vms20_adc_read
 *  90-Nov-29   SKIP    Added DP_CHAN_RAILS,DP_CHAN_MARKERS, DP_F_SET for dp_quick
 *                      demo.
 *  90-Nov-20   RTP     Added DP_VMS8_OFFSET_REF_CON  DP_VMS8_RMS_CONNECT
 *                            DP_VMS8_RMS_DISCONNECT  DP_VMS8_RMS_MEASURE
 *                            DP_VMS8_CON_TO_SYNC     DP_DSP_CON_TO_SYNC
 *                            DP_VMS8_DCON_FRM_SYNC   DP_DSP_DCON_FRM_SYNC
 *                            DP_VMS8_STR_STATE       DP_DSP_STR_STATE
 *                            DP_VMS8_LOAD_STATE      DP_DSP_LOAD_STATE
 *  90-Oct-17   Ken     Added DP_DSP_READ_PROC_ADR & DP_DSP_READ_PROC_ADR
 *  90-Oct-09   ejg     Added DP_HIVOLT_PIN_ENB
 *  90-Sep-11   RTP     Added DP_VMS8_SET_HEAD_REG
 *  90-Sep-06   RTP     Added DP_VMS8_SET_HEAD_VAL
 *                            DP_VMS8_SET_SRC_DAC   DP_DSP_SET_SRC_DAC
 *                            DP_VMS8_SET_MEA_DAC   DP_DSP_SET_MEA_DAC
 *                            DP_VMS8_CAL_ADC       DP_DSP_CAL_ADC
 *                            DP_VMS8_READ_CAL_ADC  DP_DSP_READ_CAL_ADC
 *                            DP_VMS8_CONN_FAILS    DP_DSP_CONN_FAILS
 *                            DP_VMS8_DCONN_FAILS   DP_DSP_DCONN_FAILS
 *                            DP_VMS8_CLEAR_FAILS   DP_DSP_CLEAR_FAILS
 *                            DP_VMS8_READ_FAILS    DP_DSP_READ_FAILS
 *  10-Aug-90   wendy   Added DP_IPG_MASK_BUS
 *  24-Jul-90   Ross    Added DP_DPG_24BIT_CHECK
 *  05-Jul-90   ALEX    Added DP_SPG_READ_PULSE_CTR, DP_SPG_START_PULSE_CTR,
 *                      DP_SPG_TCAL_RD_PPF_REG and DP_SPG_TCAL_WR_PPF_REG.
 *  02-Jul-90  wendy    Added DP_IPG_5N_TEST
 *  29-May-90   ALEX    Added DP_CONN_CLK_PM_CLK and DP_DCON_CLK_PM_CLK
 *  09-May-90   ALEX    Added DP_MCLK_CONN_PM_LINE and DP_MCLK_DCON_PM_LINE
 *  08-May-90   Ross    Added DP_DPG_DPA_LOG
 *  19-Apr-90   Ross    Added DP_DPG_DEBUG_FLAG, DP_DPG_RD_MEM
 *  13-Apr-90   Ross    Added DP_DPG_WRTIE_MEM
 *  19-Jan-90   JEZ     Added DP_LWF_CHAN_WCM & DP_LWF_IPG_STATE
 *  18-Jan-90   Ross    Added IPG_DEBUG_MEM_CLR, IPG_FAIL_LOG_INIT
 *  12-Jan-90   Ross    Changed ipg_debug to ipg_debug_mem, added DP_IPG_DBG_MASK
 *  10-Jan-90 ALEX&JEZ  Added opcode DP_CHAN_CURRENT_LOADS.
 *  09-Jan-90   JEZ     Added cal relay (TCAL/DC_CAL & CAL) statements.
 *  27-Dec-89   JEZ     Added LWF formatter opcodes.
 *  11-Dec-89   SMH     Added VMS processor read back.
 *  01-Dec-89   SMH     Added DSP 56k processor read back.
 *  16_Nov-89   SMH     Added new VMS8 opcodes.
 *  12-Oct-89   blk     removed Ross's z from DP_IPG_SIM_DEBUG define statement
 *  27-Sep-89   Ross    Added opcodes for xtal and norm scaler rates
 *  22-Sep-89   Alex    Added DP_SET_IPG_CRYSTAL_RATE as unimplemented instr
 *  18-Sep-89   DST     Changed SPG dummies to real routine names
 *  28-Aug-89   DST     Added dummy SPG opcodes (jump to unimplement_instr)
 *  24-Jul-89   JEZ     Change nopes to unimplemented instruction which faults
 *  20-Jul-89   ALEX    Added DP_SET_IPG_PTTRN_SCLR as nop_opcode
 *  18-Jul-89   DST     Added Master Clock routine names
 *  14-Jul-89   JRH     Added debuuger ipg opcodes.
 *  12-Jul-89   DST     Added opcodes for new Master Clock syntax
 *                          Fixed DUMMY_DP_OPCODE
 *  05-Jul-89   AJB     Changed DP opcodes (DP_CHAN, DP_IPG) and added
 *                          DP opcodes (DP_CLK, DP_TIMELINE, DP_VMS20)
 *  26-Jun-89   Ross    Added break point opcode
 *  23-May-89   DST     Removed old clock opcodes from dp_clk.c
 *  16-May-89   DST     Added DP_LOAD_FAST_ARRAY opcode
 *  19-MAR-89   SMH     Added the hw_init opcode - temporaraly points to dsp_init
 *  09-MAR-89   SMH     Added the a primitive to set DSP test head registers - temp
 *  07-MAR-89   SMH     Added the read DSP digitizier learn opcode
 *  06-MAR-89   SMH     Added the DSP set wpm/jitter control opcodes
 *  01-MAR-89   SMH     Added the DSP connect/disconnect from ipg opcodes
 *  28-FEB-89   SMH     Added the DSP wpm/jitter load/read opcodes
 *  02-Sep-88   DAW     Added dp_set_clk, dp_connect_clk, dp_connect_ipg.
 *  01-SEP-88   daw     added dp_chan_list_vd, dp_dsp_load_wfm.
 *  31-AUG-88   daw     added dp_load_pat_f_vd, dp_start_ipg_vd,
 *                          dp_start_ipg_pat, & dp_start_ipg_cpm.
 *  26-Aug-88   JEZ     Fixed routine names & changed MAX_DP_OPCODE stuff.
 *  23-Aug-88   DAW     Added max_dp_opcode and dsp opcodes.
 *  18-Jul-88   JEZ     Added proc memory opcodes and removed dummy opcodes.
 *  23-Jun-88   JEZ     created file.
 *******************************************************************************
 */
#ifndef DP_FCTTAB_H 
#define DP_FCTTAB_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

/*******************************************************************************
 *                         Define the opcodes.
 *******************************************************************************
 */
#define DP_STATIC_MODE          TM_MAX_GLOBAL_OP + 1    /*  unimplement_instr */
#define DP_SET_MODE             TM_MAX_GLOBAL_OP + 2    /*  dp_trans_chan     */

#define DP_IPG_SET_FLAG         TM_MAX_GLOBAL_OP + 3    /*  dp_set_flag       */
#define DP_IPG_WAIT_FLAG        TM_MAX_GLOBAL_OP + 4    /*  dp_wait_flag      */
#define DP_IPG_READ_FLAG        TM_MAX_GLOBAL_OP + 5    /*  dp_rd_flag        */

#define DP_CMP_RAILS            TM_MAX_GLOBAL_OP + 6    /*  unimplement_instr */
#define DP_DRV_RAILS            TM_MAX_GLOBAL_OP + 7    /*  unimplement_instr */
#define DP_ISNK_RAILS           TM_MAX_GLOBAL_OP + 8    /*  unimplement_instr */
#define DP_ISRC_RAILS           TM_MAX_GLOBAL_OP + 9    /*  unimplement_instr */

/*******************************************************************************
 *******************************************************************************
 *  NOTE:   DP_?_ADR, DP_READ_?, and DP_SET_? opcodes MUST be consecutively
 *          ordered (reg, static, dynamic) in order for the Test Statement
 *          Compiler to work.
 *******************************************************************************
 *******************************************************************************
 */
#define DP_ADR_REG              TM_MAX_GLOBAL_OP + 10   /*  dp_reg_address     */
#define DP_ADR_STC              TM_MAX_GLOBAL_OP + 11   /*  dp_stc_address     */
#define DP_ADR_DYN              TM_MAX_GLOBAL_OP + 12   /*  dp_dyn_address     */

#define DP_READ_REG             TM_MAX_GLOBAL_OP + 13   /*  dp_reg_read        */
#define DP_READ_STC             TM_MAX_GLOBAL_OP + 14   /*  dp_stc_read        */
#define DP_READ_DYN             TM_MAX_GLOBAL_OP + 15   /*  dp_dyn_read        */

#define DP_SET_REG              TM_MAX_GLOBAL_OP + 16   /*  dp_reg_set         */
#define DP_SET_STC              TM_MAX_GLOBAL_OP + 17   /*  dp_stc_set         */
#define DP_SET_DYN              TM_MAX_GLOBAL_OP + 18   /*  dp_dyn_set         */

#define DP_MOVE                 TM_MAX_GLOBAL_OP + 19   /*  unimplement_instr  */

#define DP_SET_MARKER           TM_MAX_GLOBAL_OP + 20   /*  unimplement_instr  */
#define DP_SET_CLK              TM_MAX_GLOBAL_OP + 21   /*  unimplement_instr  */

#define DP_GET_LWF_DATA         TM_MAX_GLOBAL_OP + 22   /*  dp_get_lwf_data    */
#define DP_QUICK_FAIL_LIST      TM_MAX_GLOBAL_OP + 23   /*  unimplement_instr  */

#define DP_QUICK_FAIL_BOOL      TM_MAX_GLOBAL_OP + 24   /*  unimplement_instr  */
#define DP_IPG_RUN_FLAG         TM_MAX_GLOBAL_OP + 25   /*  ipg_run_flag       */
#define DP_START_IPG_CPM        TM_MAX_GLOBAL_OP + 26   /*  dp_cpm_start       */

#define DP_CONNECT_CLK          TM_MAX_GLOBAL_OP + 27   /*  unimplement_instr  */
#define DP_CONNECT_IPG          TM_MAX_GLOBAL_OP + 28   /*  unimplement_instr  */
#define DP_UNUSED_OPCODE_0      TM_MAX_GLOBAL_OP + 29   /*  unimplement_instr  */

#define DP_WORD                 TM_MAX_GLOBAL_OP + 30   /*  dp_word_mbr        */
#define DP_WORD_SEQ             TM_MAX_GLOBAL_OP + 31   /*  dp_word_mbr        */
#define DP_SET                  TM_MAX_GLOBAL_OP + 32   /*  dp_set_mbr         */
#define DP_SET_SEQ              TM_MAX_GLOBAL_OP + 33   /*  unimplement_instr  */
#define DP_LIST                 TM_MAX_GLOBAL_OP + 34   /*  dp_nc_list_mbr     */
#define DP_LIST_SEQ             TM_MAX_GLOBAL_OP + 35   /*  dp_c_list_mbr      */
#define DP_LIST_VD              TM_MAX_GLOBAL_OP + 36   /*  dp_nv_list_mbr     */
#define DP_LIST_SEQ_VD          TM_MAX_GLOBAL_OP + 37   /*  dp_v_list_mbr      */

#define DP_CON_CH_IPG           TM_MAX_GLOBAL_OP + 38   /*  dp_chan_ipg_connect */
#define DP_CON_CH_FWORD         TM_MAX_GLOBAL_OP + 39   /*  dp_cw_fail_line    */
#define DP_CON_CH_FSET          TM_MAX_GLOBAL_OP + 40   /*  unimplement_instr  */
#define DP_CON_CH_FLIST         TM_MAX_GLOBAL_OP + 41   /*  unimplement_instr  */
#define DP_CON_CH_FLIST_VD      TM_MAX_GLOBAL_OP + 42   /*  unimplement_instr  */
#define DP_CON_CH_TLINE         TM_MAX_GLOBAL_OP + 43   /*  unimplement_instr  */
#define DP_CON_TLINE_PM         TM_MAX_GLOBAL_OP + 44   /*  unimplement_instr  */

#define DP_DCON_CH_FWORD        TM_MAX_GLOBAL_OP + 45   /*  unimplement_instr  */
#define DP_DCON_CH_FSET         TM_MAX_GLOBAL_OP + 46   /*  unimplement_instr  */
#define DP_DCON_CH_FLIST        TM_MAX_GLOBAL_OP + 47   /*  unimplement_instr  */
#define DP_DCON_CH_FLIST_VD     TM_MAX_GLOBAL_OP + 48   /*  unimplement_instr  */
#define DP_DCON_CH_TLINE        TM_MAX_GLOBAL_OP + 49   /*  unimplement_instr  */
#define DP_DCON_TLINE_PM        TM_MAX_GLOBAL_OP + 50   /*  unimplement_instr  */
#define DP_CHAN_STATUS_PAGE     TM_MAX_GLOBAL_OP + 51   /*  chan_status_page   */
#define DP_IPG_STATUS_PAGE      TM_MAX_GLOBAL_OP + 52   /*  ipg_status_page    */
#define DP_DPC_STATUS_PAGE      TM_MAX_GLOBAL_OP + 53   /*  unimplement_instr  */
#define DP_IPG_READ_PAT_FLAG    TM_MAX_GLOBAL_OP + 54   /*  unimplement_instr  */
#define DP_CHAN_READ_PAT_FLAG   TM_MAX_GLOBAL_OP + 55   /*  unimplement_instr  */
#define DP_IPG_READ_PAT_LOG     TM_MAX_GLOBAL_OP + 56   /*  dp_rd_log          */
#define DP_CHAN_CONN_OUTPUT     TM_MAX_GLOBAL_OP + 57   /*  dp_con_chan_output */
#define DP_CHAN_DCON_OUTPUT     TM_MAX_GLOBAL_OP + 58   /*  dp_dcon_chan_output */
#define DP_CHAN_CONN_AP_RELAY   TM_MAX_GLOBAL_OP + 59   /*  dp_con_ap_relay    */
#define DP_CHAN_DCON_AP_RELAY   TM_MAX_GLOBAL_OP + 60   /*  dp_dcn_ap_relay    */
#define DP_GATE                 TM_MAX_GLOBAL_OP + 61   /*  dp_gate            */
#define DP_ABORT_IPG            TM_MAX_GLOBAL_OP + 62   /*  dp_abort           */
#define DP_LEARN_READ           TM_MAX_GLOBAL_OP + 63   /*  dp_lrn_read        */
#define DP_CHAN_CONN_TCAL_RLY   TM_MAX_GLOBAL_OP + 64   /*  dp_con_tcal_relay  */
#define DP_CHAN_CONN_CAL_RLY    TM_MAX_GLOBAL_OP + 65   /*  dp_con_relay_cal   */
#define DP_CHAN_CONN_DCCAL_RLY  TM_MAX_GLOBAL_OP + 66   /*  dp_con_dc_cal_relay */
#define DP_CHAN_DCON_TCAL_RLY   TM_MAX_GLOBAL_OP + 67   /*  dp_con_tcal_relay  */
#define DP_CHAN_DCON_CAL_RLY    TM_MAX_GLOBAL_OP + 68   /*  dp_dcn_relay_cal   */
#define DP_CHAN_DCON_DCCAL_RLY  TM_MAX_GLOBAL_OP + 69   /*  dp_con_tcal_relay  */
#define DP_SET_DATA_REG         TM_MAX_GLOBAL_OP + 70   /*  dp_dac_set         */
#define DP_SET_TH_REG           TM_MAX_GLOBAL_OP + 71   /*  dp_th_set          */
#define DP_SET_PIN_MODE_REG     TM_MAX_GLOBAL_OP + 72   /*  dp_pin_mode_set    */
#define DP_READ_TH_REG          TM_MAX_GLOBAL_OP + 73   /*  dp_th_read         */
#define DP_START_PULSE_CTR      TM_MAX_GLOBAL_OP + 74   /*  dp_str_pulse       */
#define DP_STOP_PULSE_CTR       TM_MAX_GLOBAL_OP + 75   /*  dp_stp_pulse       */
#define DP_READ_PULSE_CTR_RAW   TM_MAX_GLOBAL_OP + 76   /*  dp_rd_pulse        */

/*******************************************************************************
 *                       Define the DSP opcodes.
 *******************************************************************************
 */
#define DP_HW_INIT              TM_MAX_GLOBAL_OP + 77   /*  unimplement_instr  */
#define DP_DSP_WPM_LOAD         TM_MAX_GLOBAL_OP + 78   /*  dsp_ld_wpm         */
#define DP_DSP_WPM_READ         TM_MAX_GLOBAL_OP + 79   /*  dsp_rd_wpm         */
#define DP_DSP_JITTER_LOAD      TM_MAX_GLOBAL_OP + 80   /*  dsp_ld_jitter      */
#define DP_DSP_JITTER_READ      TM_MAX_GLOBAL_OP + 81   /*  dsp_rd_jitter      */
#define DP_DSP_SET_WPM_CTRL     TM_MAX_GLOBAL_OP + 82   /*  dsp_st_wpm_ctrl    */
#define DP_DSP_SET_JIT_CTRL     TM_MAX_GLOBAL_OP + 83   /*  dsp_st_jit_ctrl    */
#define DP_DSP_READ_LRN         TM_MAX_GLOBAL_OP + 84   /*  dsp_rd_lrn         */
#define DP_DSP_SET_HEAD_REG     TM_MAX_GLOBAL_OP + 85   /*  dsp_hd_set         */
#define DP_DSP_EX_UCODE         TM_MAX_GLOBAL_OP + 86   /*  dsp_ex_ucode       */
#define DP_DSP_SET_UCODE        TM_MAX_GLOBAL_OP + 87   /*  dsp_set_ucode      */
#define DP_DSP_SRC_END          TM_MAX_GLOBAL_OP + 88   /*  vms_s_ended        */
#define DP_DSP_MEA_END          TM_MAX_GLOBAL_OP + 89   /*  vms_m_ended        */
#define DP_DSP_GAUSSIAN         TM_MAX_GLOBAL_OP + 90   /*  vms_gaussian       */
#define DP_DSP_TERMINATION      TM_MAX_GLOBAL_OP + 91   /*  vms_termination    */
#define DP_DSP_SRC_IMPEDANCE    TM_MAX_GLOBAL_OP + 92   /*  vms_s_impedence    */
#define DP_DSP_MEA_IMPEDANCE    TM_MAX_GLOBAL_OP + 93   /*  vms_m_impedence    */
#define DP_DSP_SRC_LPF          TM_MAX_GLOBAL_OP + 94   /*  vms_s_lpf          */
#define DP_DSP_MEA_LPF          TM_MAX_GLOBAL_OP + 95   /*  vms_m_lpf          */
#define DP_DSP_CLR_CNTRL        TM_MAX_GLOBAL_OP + 96   /*  dsp_clr_control    */
#define DP_DSP_SRC_MAX          TM_MAX_GLOBAL_OP + 97   /*  vms_s_max          */
#define DP_DSP_SRC_CMODE        TM_MAX_GLOBAL_OP + 98   /*  v_s_cmode          */
#define DP_DSP_MEA_MAX          TM_MAX_GLOBAL_OP + 99   /*  vms_m_max          */
#define DP_DSP_MEA_CMODE        TM_MAX_GLOBAL_OP + 100  /*  v_m_cmode          */
#define DP_DSP_CONN_IPG         TM_MAX_GLOBAL_OP + 101  /*  dsp_pg_connect     */
#define DP_DSP_CONN_SRC         TM_MAX_GLOBAL_OP + 102  /*  vms_s_connect      */
#define DP_DSP_CONN_MEAS        TM_MAX_GLOBAL_OP + 103  /*  vms_m_connect      */
#define DP_DSP_DCONN_SRC        TM_MAX_GLOBAL_OP + 104  /*  vms_s_disconnect   */
#define DP_DSP_DCONN_MEAS       TM_MAX_GLOBAL_OP + 105  /*  vms_m_disconnect   */
#define DP_DSP_WAIT             TM_MAX_GLOBAL_OP + 106  /*  wait_for_vms20     */
#define DP_DSP_GATE             TM_MAX_GLOBAL_OP + 107  /*  dsp_gate           */
#define DP_DSP_PRESCALE         TM_MAX_GLOBAL_OP + 108  /*  dsp_prescale       */
#define DP_DSP_STORE_STATE      TM_MAX_GLOBAL_OP + 109  /*  v20_str_state      */
#define DP_DSP_LOAD_STATE       TM_MAX_GLOBAL_OP + 110  /*  v20_ld_state       */
#define DP_DSP_STATE_SIZE       TM_MAX_GLOBAL_OP + 111  /*  unimplement_instr  */
#define DP_DSP_SET_JIT_ADR_CTR  TM_MAX_GLOBAL_OP + 112  /*  dsp_jit_adr        */
#define DP_DSP_SET_SRC_T_REG    TM_MAX_GLOBAL_OP + 113  /*  dsp_streg          */
#define DP_DSP_SET_SRC_ADR_CTR  TM_MAX_GLOBAL_OP + 114  /*  dsp_sadr           */
#define DP_DSP_SET_HEAD_VAL     TM_MAX_GLOBAL_OP + 115  /*  dsp_hd_value       */
#define DP_DSP_MIX_BUS          TM_MAX_GLOBAL_OP + 116  /*  vms_mix_bus        */

#define DP_LD_SMATCH            TM_MAX_GLOBAL_OP + 117  /*  dp_ld_smatch       */
#define DP_JSRI_SET             TM_MAX_GLOBAL_OP + 118  /*  dp_jsri_set        */
#define DP_SM_CONNECT           TM_MAX_GLOBAL_OP + 119  /*  dp_sm_connect      */
#define DP_CLR_SMATCH           TM_MAX_GLOBAL_OP + 120  /*  dp_clr_smatch      */

#define DP_LOAD_FAST_ARRAY      TM_MAX_GLOBAL_OP + 121  /*  dp_fseq_array_ld   */

#define DP_SET_MAX_PATTERNS     TM_MAX_GLOBAL_OP + 122  /*  set_max_patterns   */
#define DP_LOAD_PATTERN         TM_MAX_GLOBAL_OP + 123  /*  load_pattern       */
#define DP_PATCH_CPM            TM_MAX_GLOBAL_OP + 124  /*  patch_cpm          */

#define DP_IPG_CK_REGISTER      TM_MAX_GLOBAL_OP + 125  /*  ipg_ck_reg         */
#define DP_IPG_MEM_WR           TM_MAX_GLOBAL_OP + 126  /*  ipg_ck_mem         */
#define DP_IPG_LOG_CTR_INIT     TM_MAX_GLOBAL_OP + 127  /*  ipg_log_ctr_init   */
#define DP_IPG_EN_PPP           TM_MAX_GLOBAL_OP + 128  /*  ipg_en_ppp         */
#define DP_READ_CTR             TM_MAX_GLOBAL_OP + 129  /*  dp_rd_ctr          */
#define DP_SET_BREAK_PT         TM_MAX_GLOBAL_OP + 130  /*  unimplement_instr  */

#define DP_CLK_STATUS_PAGE      TM_MAX_GLOBAL_OP + 131  /*  clk_status_page    */
#define DP_VMS20_STATUS_PAGE    TM_MAX_GLOBAL_OP + 132  /*  vms20_status_page  */
#define DP_TIMELINE_STATUS_PAGE TM_MAX_GLOBAL_OP + 133  /*  general_status_page */

#define DP_SET_CLK_FREQ         TM_MAX_GLOBAL_OP + 134  /*  set_clk_freq       */
#define DP_CONN_CLK_TO_IPG      TM_MAX_GLOBAL_OP + 135  /*  clk_ipg_conn       */
#define DP_CONN_CLK_TO_VMS      TM_MAX_GLOBAL_OP + 136  /*  conn_clk_vms       */
#define DP_CONN_CLK_TO_REF      TM_MAX_GLOBAL_OP + 137  /*  clk_ref_conn       */
#define DP_DCON_CLK_FROM_VMS    TM_MAX_GLOBAL_OP + 138  /*  dcon_clk_vms       */

#define DP_IPG_R818_RD          TM_MAX_GLOBAL_OP + 139  /*  ipg_818r_rd        */

#define DP_GET_IPG_DEBUG_STATUS TM_MAX_GLOBAL_OP + 140  /*  ipg_d_stat         */
#define DP_SET_DEBUG_BITS       TM_MAX_GLOBAL_OP + 141  /*  ipg_debug_mem      */

#define DP_SET_IPG_PTTRN_SCLR   TM_MAX_GLOBAL_OP + 142  /*  ipg_norm_scaler    */

#define DP_READ_SPG_DATA_MEM    TM_MAX_GLOBAL_OP + 143  /*  rd_spg_data_mem    */
#define DP_LOAD_SPG_DATA_MEM    TM_MAX_GLOBAL_OP + 144  /*  ld_spg_data_mem    */
#define DP_SET_SPG_START_ADR    TM_MAX_GLOBAL_OP + 145  /*  set_spg_start_adr  */

#define DP_UNLOAD_PATTERN       TM_MAX_GLOBAL_OP + 146  /*  dp_unload_pattern  */
#define DP_CHAN_CURRENT_LOADS   TM_MAX_GLOBAL_OP + 147  /*  dp_trans_chan      */
#define DP_CHAN_MUXED           TM_MAX_GLOBAL_OP + 148  /*  unimplement_instr  */
#define DP_CHAN_UNMUXED         TM_MAX_GLOBAL_OP + 149  /*  unimplement_instr  */
#define DP_LWF_CHAN_WCM         TM_MAX_GLOBAL_OP + 150  /*  lwf_wcm_chan       */
#define DP_LWF_IPG_STATE        TM_MAX_GLOBAL_OP + 151  /*  lwf_st_ipg         */

#define DP_VMS8_SET_HEAD_REG    TM_MAX_GLOBAL_OP + 197  /*  dsp_d_m_hd_set     */
#define DP_VMS8_SET_HEAD_VAL    TM_MAX_GLOBAL_OP + 198  /*  unimplement_instr  */
#define DP_VMS8_TEST_LOAD       TM_MAX_GLOBAL_OP + 199  /*  unimplement_instr  */
#define DP_VMS8_SRC_END         TM_MAX_GLOBAL_OP + 200  /*  vms_s_ended        */
#define DP_VMS8_MEA_END         TM_MAX_GLOBAL_OP + 201  /*  vms_m_ended        */
#define DP_VMS8_GAUSSIAN        TM_MAX_GLOBAL_OP + 202  /*  vms_gaussian       */
#define DP_VMS8_TERMINATION     TM_MAX_GLOBAL_OP + 203  /*  vms_termination    */
#define DP_VMS8_SRC_IMPEDANCE   TM_MAX_GLOBAL_OP + 204  /*  vms_s_impedence    */
#define DP_VMS8_MEA_IMPEDANCE   TM_MAX_GLOBAL_OP + 205  /*  vms_m_impedence    */
#define DP_VMS8_SRC_LPF         TM_MAX_GLOBAL_OP + 206  /*  vms_s_lpf          */
#define DP_VMS8_MEA_LPF         TM_MAX_GLOBAL_OP + 207  /*  vms_m_lpf          */
#define DP_VMS8_SRC_MAX         TM_MAX_GLOBAL_OP + 208  /*  vms_s_max          */
#define DP_VMS8_SRC_CMODE       TM_MAX_GLOBAL_OP + 209  /*  v_s_cmode          */
#define DP_VMS8_MEA_MAX         TM_MAX_GLOBAL_OP + 210  /*  vms_m_max          */
#define DP_VMS8_MEA_CMODE       TM_MAX_GLOBAL_OP + 211  /*  v_m_cmode          */
#define DP_VMS8_CONN_IPG        TM_MAX_GLOBAL_OP + 212  /*  v8_pg_connect      */
#define DP_VMS8_CONN_SRC        TM_MAX_GLOBAL_OP + 213  /*  vms_s_connect      */
#define DP_VMS8_CONN_MEAS       TM_MAX_GLOBAL_OP + 214  /*  vms_m_connect      */
#define DP_VMS8_DCONN_SRC       TM_MAX_GLOBAL_OP + 215  /*  vms_s_disconnect   */
#define DP_VMS8_DCONN_MEAS      TM_MAX_GLOBAL_OP + 216  /*  vms_m_disconnect   */
#define DP_VMS8_WAIT            TM_MAX_GLOBAL_OP + 217  /*  wait_for_vms8      */
#define DP_VMS8_STORE_STATE     TM_MAX_GLOBAL_OP + 218  /*  v8_str_state       */
#define DP_VMS8_LOAD_STATE      TM_MAX_GLOBAL_OP + 219  /*  v8_ld_state        */
#define DP_VMS8_STATE_SIZE      TM_MAX_GLOBAL_OP + 220  /*  unimplement_instr  */
#define DP_VMS8_MIX_BUS         TM_MAX_GLOBAL_OP + 221  /*  vms_mix_bus        */
#define DP_VMS_ADC_RD_BK        TM_MAX_GLOBAL_OP + 222  /*  dsp_adc_read       */

#define DP_IPG_SIM_DEBUG        TM_MAX_GLOBAL_OP + 223  /*  ipg_sim_debug      */

#define DP_VMS8_WAVE_LOAD       TM_MAX_GLOBAL_OP + 224  /*  v8_ld_wpm          */
#define DP_VMS8_WAVE_PAGE       TM_MAX_GLOBAL_OP + 225  /*  v8_wpm_page        */
#define DP_VMS8_LOAD_CAL_TABLE  TM_MAX_GLOBAL_OP + 226  /*  unimplement_instr  */
#define DP_SET_IPG_CRYSTAL_RATE TM_MAX_GLOBAL_OP + 227  /*  ipg_xtal_scaler    */
#define DP_VMS8_WAVE_READ       TM_MAX_GLOBAL_OP + 228  /*  v8_rd_wpm          */
#define DP_VMS8_LEARN_READ      TM_MAX_GLOBAL_OP + 229  /*  vms8_lrn_read      */

#define DP_VMS20_ERROR_STS      TM_MAX_GLOBAL_OP + 230  /*  v20_rd_status      */
#define DP_VMS20_PROC_STS       TM_MAX_GLOBAL_OP + 231  /*  v20_pr_status      */

#define DP_DSP_OFFSET_REF_CON   TM_MAX_GLOBAL_OP + 232  /*  vms_z_connect      */
#define DP_DSP_RMS_CONNECT      TM_MAX_GLOBAL_OP + 233  /*  vms_r_connect      */
#define DP_DSP_RMS_DISCONNECT   TM_MAX_GLOBAL_OP + 234  /*  vms_r_disconnect   */
#define DP_DSP_RMS_MEASURE      TM_MAX_GLOBAL_OP + 235  /*  dsp_r_measure      */

#define DP_VMS_LOAD_PROC_FUNC   TM_MAX_GLOBAL_OP + 236  /*  proc_func_ld       */
#define DP_VMS20_LOAD_PROC_DATA TM_MAX_GLOBAL_OP + 237  /*  proc_data_ld       */
#define DP_VMS20_READ_PROC_RES  TM_MAX_GLOBAL_OP + 238  /*  proc_result_rd     */

#define DP_VMS20_SRC_CAL_UPD    TM_MAX_GLOBAL_OP + 239  /*  v20_s_cal_factor   */
#define DP_VMS20_MEA_CAL_UPD    TM_MAX_GLOBAL_OP + 240  /*  v20_m_cal_factor   */
#define DP_VMS8_SRC_CAL_UPD     TM_MAX_GLOBAL_OP + 241  /*  v8_s_cal_factor    */
#define DP_VMS8_MEA_CAL_UPD     TM_MAX_GLOBAL_OP + 242  /*  v8_m_cal_factor    */

#define DP_VMS8_ERROR_STS       TM_MAX_GLOBAL_OP + 243  /*  unimplement_instr  */
#define DP_VMS8_PROC_STS        TM_MAX_GLOBAL_OP + 244  /*  v8_pr_status       */
#define DP_VMS8_SET_LUMA        TM_MAX_GLOBAL_OP + 245  /*  v8_set_luma        */
#define DP_VMS8_SET_CHROMA      TM_MAX_GLOBAL_OP + 246  /*  v8_set_chroma      */
#define DP_IPG_DEBUG            TM_MAX_GLOBAL_OP + 247  /*  ipg_apkt           */
#define DP_LWF_CHAN_STATE       TM_MAX_GLOBAL_OP + 248  /*  lwf_st_chan        */
#define DP_LWF_CHAN_LOG         TM_MAX_GLOBAL_OP + 249  /*  lwf_log_chan       */

#define DP_IPG_DBG_MASK         TM_MAX_GLOBAL_OP + 250  /*  ipg_en_dbg_mask    */
#define DP_IPG_DBG_MEM_CLR      TM_MAX_GLOBAL_OP + 251  /*  ipg_d_mem_clr      */
#define DP_IPG_FAIL_LOG_INIT    TM_MAX_GLOBAL_OP + 252  /*  ipg_flog_init      */
#define DP_IPG_CHECKER          TM_MAX_GLOBAL_OP + 253  /*  ipg_checker        */
#define DP_IPG_SCRATCH_RD       TM_MAX_GLOBAL_OP + 254  /*  dp_r_scratch_ipg   */
#define DP_DPG_WRITE_MEM        TM_MAX_GLOBAL_OP + 255  /*  dpg_wr_mem         */
#define DP_DBG_DEBUG_FLAG       TM_MAX_GLOBAL_OP + 256  /*  dpg_debug_flag     */
#define DP_DPG_READ_MEM         TM_MAX_GLOBAL_OP + 257  /*  dpg_rd_mem         */
#define DP_DPG_GENERAL          TM_MAX_GLOBAL_OP + 258  /*  dpg_gen_routine    */
#define DP_DPG_DPA_LOG          TM_MAX_GLOBAL_OP + 259  /*  dp_dpa_log         */

#define DP_MCLK_CONN_PM_LINE    TM_MAX_GLOBAL_OP + 260  /*  clk_c_src_pm       */
#define DP_MCLK_DCON_PM_LINE    TM_MAX_GLOBAL_OP + 261  /*  clk_d_src_pm       */
#define DP_CONN_CLK_PM_CLK      TM_MAX_GLOBAL_OP + 262  /*  clk_c_ref_pm       */
#define DP_DCON_CLK_PM_CLK      TM_MAX_GLOBAL_OP + 263  /*  clk_d_ref_pm       */
#define DP_IPG_5N_TEST          TM_MAX_GLOBAL_OP + 264  /*  ipg_5n_test        */

#define DP_SPG_READ_PULSE_CTR   TM_MAX_GLOBAL_OP + 265  /*  unimplement_instr  */
#define DP_SPG_START_PULSE_CTR  TM_MAX_GLOBAL_OP + 266  /*  unimplement_instr  */
#define DP_SPG_TCAL_RD_PPF_REG  TM_MAX_GLOBAL_OP + 267  /*  unimplement_instr  */
#define DP_SPG_TCAL_WR_PPF_REG  TM_MAX_GLOBAL_OP + 268  /*  unimplement_instr  */

#define DP_CLK_SET_FLG          TM_MAX_GLOBAL_OP + 269  /*  clk_s_flg          */
#define DP_DPG_24BIT_CHECK      TM_MAX_GLOBAL_OP + 270  /*  dpg_24bit_write    */
#define DP_IPG_MASK_BUS         TM_MAX_GLOBAL_OP + 271  /*  ipg_mask_bus       */

#define DP_VMS8_SET_SRC_DAC     TM_MAX_GLOBAL_OP + 272  /*  dsp_hd_wr_uncal    */
#define DP_DSP_SET_SRC_DAC      TM_MAX_GLOBAL_OP + 273  /*  dsp_hd_wr_uncal    */
#define DP_VMS8_SET_MEA_DAC     TM_MAX_GLOBAL_OP + 274  /*  dsp_hd_wr_uncal    */
#define DP_DSP_SET_MEA_DAC      TM_MAX_GLOBAL_OP + 275  /*  dsp_hd_wr_uncal    */
#define DP_VMS8_CAL_ADC         TM_MAX_GLOBAL_OP + 276  /*  unimplement_instr  */
#define DP_DSP_CAL_ADC          TM_MAX_GLOBAL_OP + 277  /*  unimplement_instr  */
#define DP_VMS8_READ_CAL_ADC    TM_MAX_GLOBAL_OP + 278  /*  vms8_adc_read      */
#define DP_DSP_READ_CAL_ADC     TM_MAX_GLOBAL_OP + 279  /*  vms20_adc_read     */

#define DP_VMS8_FAIL_CTRL       TM_MAX_GLOBAL_OP + 280  /*  v8_fail_control    */
#define DP_VMS20_FAIL_CTRL      TM_MAX_GLOBAL_OP + 281  /*  v20_fail_control   */
#define DP_VMS8_DCONN_FAILS     TM_MAX_GLOBAL_OP + 282  /*  unimplement_instr  */
#define DP_DSP_DCONN_FAILS      TM_MAX_GLOBAL_OP + 283  /*  unimplement_instr  */
#define DP_VMS8_CLEAR_FAILS     TM_MAX_GLOBAL_OP + 284  /*  v8_clr_fails       */
#define DP_DSP_CLEAR_FAILS      TM_MAX_GLOBAL_OP + 285  /*  v20_clr_fails      */
#define DP_VMS8_READ_FAILS      TM_MAX_GLOBAL_OP + 286  /*  v8_rd_fails        */
#define DP_DSP_READ_FAILS       TM_MAX_GLOBAL_OP + 287  /*  unimplement_instr  */

#define DP_HIVOLT_PIN_ENB       TM_MAX_GLOBAL_OP + 288  /*  dp_hivpin_enb      */

#define DP_DSP_READ_PROC_ADR    TM_MAX_GLOBAL_OP + 289  /*  dp_fct_proc_rd     */
#define DP_DSP_READ_PROC_FCT    TM_MAX_GLOBAL_OP + 290  /*  dp_fct_proc_rd     */

#define DP_HIVOLT_PIN_DIS       TM_MAX_GLOBAL_OP + 291  /*  dp_hv_disable      */
#define DP_VMS8_STATUS_PAGE     TM_MAX_GLOBAL_OP + 292  /*  vms8_status_page   */

#define DP_VMS8_OFFSET_REF_CON  TM_MAX_GLOBAL_OP + 293  /*  unimplement_instr  */
#define DP_VMS8_RMS_CONNECT     TM_MAX_GLOBAL_OP + 294  /*  unimplement_instr  */
#define DP_VMS8_RMS_DISCONNECT  TM_MAX_GLOBAL_OP + 295  /*  unimplement_instr  */
#define DP_VMS8_RMS_MEASURE     TM_MAX_GLOBAL_OP + 296  /*  unimplement_instr  */

#define DP_VMS8_SYNC_CTRL       TM_MAX_GLOBAL_OP + 297  /*  v8_sync_control    */
#define DP_VMS20_SYNC_CTRL      TM_MAX_GLOBAL_OP + 298  /*  v20_sync_control   */
#define DP_VMS8_DCON_FRM_SYNC   TM_MAX_GLOBAL_OP + 299  /*  unimplement_instr  */
#define DP_DSP_DCON_FRM_SYNC    TM_MAX_GLOBAL_OP + 300  /*  unimplement_instr  */
#define DP_VMS8_STR_STATE       TM_MAX_GLOBAL_OP + 301  /*  unimplement_instr  */
#define DP_DSP_STR_STATE        TM_MAX_GLOBAL_OP + 302  /*  unimplement_instr  */

#define DP_VMS8_LOAD_PAT_CAL    TM_MAX_GLOBAL_OP + 303  /*  v8_ld_pat_cal_ary  */

#define DP_VMS8_LOAD_NOMINAL    TM_MAX_GLOBAL_OP + 304  /*  v8_ld_nom_cals     */
#define DP_VMS20_LOAD_NOMINAL   TM_MAX_GLOBAL_OP + 305  /*  v20_ld_nom_cals    */

#define DP_VMS8_LOAD_CAL_ARY    TM_MAX_GLOBAL_OP + 306  /*  vms_ld_cal_ary     */
#define DP_VMS20_LOAD_CAL_ARY   TM_MAX_GLOBAL_OP + 307  /*  vms_ld_cal_ary     */

#define DP_VMS8_LOAD_CAL_FILE   TM_MAX_GLOBAL_OP + 308  /*  unimplement_instr  */
#define DP_VMS20_LOAD_CAL_FILE  TM_MAX_GLOBAL_OP + 309  /*  unimplement_instr  */

#define DP_VMS20_CLEAR_SM       TM_MAX_GLOBAL_OP + 310  /*  dsp_clear_sm       */

#define DP_VMS20_CONN_SPG       TM_MAX_GLOBAL_OP + 311  /*  dsp_spg_connect  */

#define DP_VMS8_RESET_FCT_IDX   TM_MAX_GLOBAL_OP + 312  /*  dp_v20_rst_fct_indx */
#define DP_VMS20_RESET_FCT_IDX  TM_MAX_GLOBAL_OP + 313  /*  dp_v20_rst_fct_indx */

#define DP_VMS8_GATE_ON_OFF     TM_MAX_GLOBAL_OP + 314  /*  unimplement_instr  */
#define DP_VMS20_GATE_ON_OFF    TM_MAX_GLOBAL_OP + 315  /*  unimplement_instr  */

#define DP_VMS8_SET_TO_LUMA     TM_MAX_GLOBAL_OP + 316  /*  v8_set_luma        */
#define DP_VMS8_SET_TO_CHROMA   TM_MAX_GLOBAL_OP + 317  /*  v8_set_chroma      */
#define DP_VMS8_SET_TO_MAX      TM_MAX_GLOBAL_OP + 318  /*  vms_s_max          */
#define DP_VMS8_SET_TO_OFFSET   TM_MAX_GLOBAL_OP + 319  /*  v_s_cmode          */
#define DP_VMS8_SET_TO_ALIGN    TM_MAX_GLOBAL_OP + 320  /*  v8_set_align_freq  */

#define DP_SPG_CONN_IPG         TM_MAX_GLOBAL_OP + 321  /*  spg_connect_ipg    */
#define DP_SPG_SET_BIT_MODE     TM_MAX_GLOBAL_OP + 322  /*  spg_set_bitmode    */
#define DP_SPG_CONN_VIOL        TM_MAX_GLOBAL_OP + 323  /*  spg_conn_viol      */
#define DP_SPG_STATUS_PAGE      TM_MAX_GLOBAL_OP + 324  /*  spg_status_page    */
#define DP_SPG_SEND_RECV        TM_MAX_GLOBAL_OP + 325  /*  spg_send_recv      */
#define DP_SPG_DCON_SEND_RECV   TM_MAX_GLOBAL_OP + 326  /*  spg_dcon_send      */
#define DP_SPG_STORE_STATE      TM_MAX_GLOBAL_OP + 327  /*  spg_st_state       */

#define DP_IPG_SET_REG_N_SHDW   TM_MAX_GLOBAL_OP + 328  /*  ipg_set_reg_shdw   */

#define DP_SPG_LOAD_STATE       TM_MAX_GLOBAL_OP + 329  /*  spg_ld_state       */
#define DP_SPG_RD_CYCLE_CNTRS   TM_MAX_GLOBAL_OP + 330  /*  spg_cycle_rd       */
#define DP_SPG_RD_LOG_MEM       TM_MAX_GLOBAL_OP + 331  /*  spg_log_mem        */
#define DP_SPG_RUNNING_FLAG     TM_MAX_GLOBAL_OP + 332  /*  spg_running_flag   */

#define DP_LWF_RD_LOG           TM_MAX_GLOBAL_OP + 333  /*  dp_lwf_rd_log      */
#define DP_RD_DPA_LOG           TM_MAX_GLOBAL_OP + 334  /*  dp_rd_dpa_log      */

#define DP_CHAN_RAILS           TM_MAX_GLOBAL_OP + 350  /*  dp_trans_chan      */
#define DP_CHAN_MARKERS         TM_MAX_GLOBAL_OP + 351  /*  dp_trans_chan      */
#define DP_F_SET                TM_MAX_GLOBAL_OP + 352  /*  dp_fset_mbr        */
#define DP_CHAN_CONNECT_OUT     TM_MAX_GLOBAL_OP + 353  /*  dp_con_chan_output */
#define DP_CHAN_OUTPUT_DCON     TM_MAX_GLOBAL_OP + 354  /*  dp_dcon_chan_output */
#define DP_CHAN_CON_AP_RELAY    TM_MAX_GLOBAL_OP + 355  /*  dp_con_ap_relay    */
#define DP_CHAN_DCONN_AP_RELAY  TM_MAX_GLOBAL_OP + 356  /*  dp_dcn_ap_relay    */
#define DP_CHAN_CON_TCAL_RLY    TM_MAX_GLOBAL_OP + 357  /*  dp_con_tcal_relay  */              
#define DP_CHAN_CON_CAL_RLY     TM_MAX_GLOBAL_OP + 358  /*  dp_con_relay_cal   */              
#define DP_CHAN_CON_DCCAL_RLY   TM_MAX_GLOBAL_OP + 359  /*  dp_con_dc_cal_relay */              
#define DP_CHAN_DCONN_TCAL_RLY  TM_MAX_GLOBAL_OP + 360  /*  dp_con_tcal_relay  */              
#define DP_CHAN_DCONN_CAL_RLY   TM_MAX_GLOBAL_OP + 361  /*  dp_dcn_relay_cal   */              
#define DP_CHAN_DCONN_DCCAL_RLY TM_MAX_GLOBAL_OP + 362  /*  dp_con_tcal_relay  */              
#define DP_GATE_RELAY           TM_MAX_GLOBAL_OP + 363  /*  dp_gate            */              
#define DP_CHAN_MUX             TM_MAX_GLOBAL_OP + 364  /*  dp_mux_chan        */
#define DP_CHAN_STATIC_DEF      TM_MAX_GLOBAL_OP + 365  /*  dp_def_static      */
#define DP_CHAN_LOAD_CURRENT    TM_MAX_GLOBAL_OP + 366  /*  dp_th_loads        */
#define DP_TOFS_CTRL            TM_MAX_GLOBAL_OP + 367  /*  dp_tofs_ctrl       */
#define DP_CHAN_CONFIG          TM_MAX_GLOBAL_OP + 368  /*  dp_channel_config  */
#define DP_CHAN_CLK_CONFIG      TM_MAX_GLOBAL_OP + 369  /*  dp_clk_config      */
#define DP_CHAN_TRISTATE        TM_MAX_GLOBAL_OP + 370  /*  dp_tristate        */
#define DP_CHAN_DRIVER          TM_MAX_GLOBAL_OP + 371  /*  dp_set_driver      */
#define DP_DUT_PATH_EXPR        TM_MAX_GLOBAL_OP + 372  /*  dp_dut_path_expr   */
#define DP_DUT_PATH_ARRAY       TM_MAX_GLOBAL_OP + 373  /*  dp_array_dut_path  */
#define DP_CHAN_ST_STATE        TM_MAX_GLOBAL_OP + 374  /*  chan_st_state      */
#define DP_CHAN_LD_STATE        TM_MAX_GLOBAL_OP + 375  /*  chan_ld_state      */
#define DP_CHAN_PV_RESIDUE      TM_MAX_GLOBAL_OP + 376  /*  chan_pv_residue    */
#define DP_CHAN_LCM_WRITE       TM_MAX_GLOBAL_OP + 377  /*  chan_wr_lcm        */
#define DP_CHAN_LCM_READ        TM_MAX_GLOBAL_OP + 378  /*  chan_rd_lcm        */
#define DP_CHAN_RD_QFAILS       TM_MAX_GLOBAL_OP + 379  /*  rd_cfails          */
#define DP_CHAN_CON_SEND        TM_MAX_GLOBAL_OP + 380  /*  con_send_chan      */              
#define DP_CHAN_CON_RECV        TM_MAX_GLOBAL_OP + 381  /*  con_recv_chan      */              
#define DP_READ_HEAD_CNT        TM_MAX_GLOBAL_OP + 382  /*  rd_head_cnt        */              

#define DP_CHAN_SET_HSC_REG     TM_MAX_GLOBAL_OP + 383  /*  dp_hsc_wr_reg      */
#define DP_CHAN_READ_HSC_REG    TM_MAX_GLOBAL_OP + 384  /*  dp_hsc_rd_reg      */
#define DP_CHAN_HSC_MARKERS     TM_MAX_GLOBAL_OP + 385  /*  dp_hsc_markers     */
#define DP_CHAN_HSC_ENABLE      TM_MAX_GLOBAL_OP + 386  /*  dp_hsc_enable      */
#define DP_CHAN_HSC_ABORT       TM_MAX_GLOBAL_OP + 387  /*  dp_hsc_abort       */
#define DP_CHAN_HSC_CONFIG      TM_MAX_GLOBAL_OP + 388  /*  dp_hsc_config      */
#define DP_CHAN_HSC_SCALER      TM_MAX_GLOBAL_OP + 389  /*  dp_hsc_scaler      */

/*******************************************************************************
 *                       Define the DSP calibration related opcodes.
 *******************************************************************************
 */
#define DP_VMS_CHAN_CONFIG      TM_MAX_GLOBAL_OP + 390  /*  dp_vms_chan_config */

#define DP_VMS_CAL_FACT_LD      TM_MAX_GLOBAL_OP + 391  /*  dp_vms_load_cals   */

#define DP_VMS8_LD_PAT_NOMINAL  TM_MAX_GLOBAL_OP + 393  /*  v8_ld_pat_nom_cals */
#define DP_VMS8_LD_PAT_CALS_AU  TM_MAX_GLOBAL_OP + 394  /*  vms8_mak_pat_cals  */

#define DP_VMS8_RD_SRC_SPECT    TM_MAX_GLOBAL_OP + 395  /*  v_s_cal_spectrum   */
#define DP_VMS8_RD_SRC_OFST_VA  TM_MAX_GLOBAL_OP + 396  /*  v_rd_s_ofst_val    */
#define DP_VMS8_RD_SRC_RNG_VAL  TM_MAX_GLOBAL_OP + 397  /*  v_rd_s_rng_val     */
#define DP_VMS8_RD_SRC_DLY_VAL  TM_MAX_GLOBAL_OP + 398  /*  v_rd_delay_val     */

#define DP_VMS8_RD_MEA_SPECT    TM_MAX_GLOBAL_OP + 399  /*  v_m_cal_spectrum   */
#define DP_VMS8_RD_MEA_OFST_VA  TM_MAX_GLOBAL_OP + 400  /*  v_rd_m_ofst_val    */
#define DP_VMS8_RD_MEA_RNG_VAL  TM_MAX_GLOBAL_OP + 401  /*  v_rd_m_rng_val     */
#define DP_VMS8_RD_MEA_DLY_VAL  TM_MAX_GLOBAL_OP + 402  /*  v_rd_delay_val     */

#define DP_VMS20_RD_SRC_SPECT   TM_MAX_GLOBAL_OP + 403  /*  v_s_cal_spectrum   */
#define DP_VMS20_RD_SRC_OFST_VA TM_MAX_GLOBAL_OP + 404  /*  v_rd_s_ofst_val    */
#define DP_VMS20_RD_SRC_RNG_VAL TM_MAX_GLOBAL_OP + 405  /*  v_rd_s_rng_val     */
#define DP_VMS20_RD_SRC_DLY_VAL TM_MAX_GLOBAL_OP + 406  /*  v_rd_delay_val     */

#define DP_VMS20_RD_MEA_SPECT   TM_MAX_GLOBAL_OP + 407  /*  v_m_cal_spectrum   */
#define DP_VMS20_RD_MEA_OFST_VA TM_MAX_GLOBAL_OP + 408  /*  v_rd_m_ofst_val    */
#define DP_VMS20_RD_MEA_RNG_VAL TM_MAX_GLOBAL_OP + 409  /*  v_rd_m_rng_val     */
#define DP_VMS20_RD_MEA_DLY_VAL TM_MAX_GLOBAL_OP + 410  /*  v_rd_delay_val     */

#define DP_VMS_RD_DMEM          TM_MAX_GLOBAL_OP + 411  /*  v_rd_dmem_into_w   */
#define DP_VMS_WR_DMEM          TM_MAX_GLOBAL_OP + 412  /*  v_wr_dmem_with_w   */

#define DP_V20_UPD_SRC_CAL      TM_MAX_GLOBAL_OP + 413  /*  v20_c_s_factor     */
#define DP_V20_UPD_MEA_CAL      TM_MAX_GLOBAL_OP + 414  /*  v20_c_m_factor     */
#define DP_V8_UPD_SRC_CAL       TM_MAX_GLOBAL_OP + 415  /*  v8_c_s_factor      */
#define DP_V8_UPD_MEA_CAL       TM_MAX_GLOBAL_OP + 416  /*  v8_c_m_factor      */

#define DP_CHAN_HSC_REFRESH     TM_MAX_GLOBAL_OP + 417  /*  hsc_refresh_cals   */              

#define DP_DSP_56K_ERR          TM_MAX_GLOBAL_OP + 418  /*  dsp_rd_56k_status  */              

#define DP_CHAN_MARKER_ARR      TM_MAX_GLOBAL_OP + 419  /*  dp_mark_all        */
#define DP_CHAN_RAIL_ARR        TM_MAX_GLOBAL_OP + 420  /*  dp_rails_all       */

#define DP_VMS_SRC_ST_CMODE_CA  TM_MAX_GLOBAL_OP + 421  /*  v_s_cacmode        */
#define DP_VMS_MEA_ST_CMODE_CA  TM_MAX_GLOBAL_OP + 422  /*  v_m_cacmode        */

#define DP_DSP_PRESCALE_I       TM_MAX_GLOBAL_OP + 423  /*  dsp_iprescale      */
#define DP_VMS20_CLK_SCALAR     TM_MAX_GLOBAL_OP + 424  /*  vms_scaler_set     */
#define DP_VMS8_CLK_SCALAR      TM_MAX_GLOBAL_OP + 425  /*  vms_scaler_set     */
#define DP_VMS8_SET_HEADI_REG   TM_MAX_GLOBAL_OP + 426  /*  vhr_d_m_hd_set     */
#define DP_VMSHR_LOAD_DIG_FILT  TM_MAX_GLOBAL_OP + 427  /*  unimplement_instr  */
#define DP_VMS_HR_HS_TYPE_SET   TM_MAX_GLOBAL_OP + 428  /*  vhr_type_set       */
#define DP_VMS_OFFSET_REF_CON   TM_MAX_GLOBAL_OP + 429  /*  vms_s_ref_connect  */
#define DP_VMS_HR_HS_TYPE_READ  TM_MAX_GLOBAL_OP + 430  /*  vms_type_read      */
#define DP_VMSHR_SET_DAC_MODE   TM_MAX_GLOBAL_OP + 431  /*  vhr_dac_mode_set   */

#define DP_VMS8C_SET_TO_LUMA    TM_MAX_GLOBAL_OP + 432  /*  v8c_set_luma       */
#define DP_VMS8C_SET_TO_CHROMA  TM_MAX_GLOBAL_OP + 433  /*  v8c_set_chroma     */

#define DP_VMS8_SRC_MAX_CA      TM_MAX_GLOBAL_OP + 434  /*  vms8_ca_s_max      */
#define DP_VMS_INIT_CHAN        TM_MAX_GLOBAL_OP + 435  /*  dp_vms_reinit      */
#define DP_VMS_FAIL_CONN_DCONN  TM_MAX_GLOBAL_OP + 436  /*  vms_fail_control   */

#define DP_SET_TH_REG_EXT       TM_MAX_GLOBAL_OP + 437  /*  dp_ext_th_set      */
#define DP_CHAN_SIG_GUARD       TM_MAX_GLOBAL_OP + 438  /*  dp_sg_rails        */
#define DP_CHAN_SLEW_RATE       TM_MAX_GLOBAL_OP + 439  /*  dp_chan_slew_rate  */
#define DP_CHAN_EXT_TH_CONN     TM_MAX_GLOBAL_OP + 440  /*  set_hiper_cmp_mux  */

#define DP_MCLK_TYPE_PTS1000    TM_MAX_GLOBAL_OP + 441  /*  unimplement_instr  */

#define DP_VMS8_WAVE_PAGE_N     TM_MAX_GLOBAL_OP + 442  /*  v8_wpm_page_new    */

#define DP_VMS20_SET_MUX_MODE   TM_MAX_GLOBAL_OP + 444  /*  v20_set_mux_mode   */

#define DP_LWF_SSD_LOG          TM_MAX_GLOBAL_OP + 445  /*  lwf_log_ssd        */
#define DP_SSDP_READ_REC_MEM    TM_MAX_GLOBAL_OP + 446  /*  ssdp_read_rec_mem  */
#define DP_SSDP_LOAD_REC_MEM    TM_MAX_GLOBAL_OP + 447  /*  ssdp_load_rec_mem  */

#define DP_RD_FAIL_CHAN_SGL     TM_MAX_GLOBAL_OP + 448  /*  dp_rd_1st_fail_chans  */
#define DP_SET_VMS_FMTR_REG     TM_MAX_GLOBAL_OP + 449  /*  vms_set_reg_w_shadow  */
#define DP_LWF_RD_IGEN_SET      TM_MAX_GLOBAL_OP + 450  /*  lwf_rd_igen_set      */
#define DP_LWF_RD_LAST_DP_CHAN  TM_MAX_GLOBAL_OP + 451  /*  lwf_rd_last_dp_chan  */
#define DP_TMUX_LD_STATE        TM_MAX_GLOBAL_OP + 452  /*  load_hiper_cmp_mux   */
#define DP_TMUX_ST_STATE        TM_MAX_GLOBAL_OP + 453  /*  store_hiper_cmp_mux  */
#define DP_DUMP_MEM             TM_MAX_GLOBAL_OP + 454  /*  dump_dp_mem          */
#define DP_LOAD_MCC_CAL         TM_MAX_GLOBAL_OP + 455  /*  load_mcc_calfactor  */
#define DP_MCLK_CONFIG          TM_MAX_GLOBAL_OP + 456  /*  dp_set_clk_inventory */

#define DP_CLK_CIF_CTRL_READ    TM_MAX_GLOBAL_OP + 457  /*  clk_rd_cif_reg   */
#define DP_CLK_CIF_CTRL_SET     TM_MAX_GLOBAL_OP + 458  /*  clk_wr_cif_reg  */

#define DP_CHAN_READ_CRC        TM_MAX_GLOBAL_OP + 459  /*  dp_chan_read_crc_diff  */
#define DP_CHAN_READ_LDM_ADR    TM_MAX_GLOBAL_OP + 460  /*  dp_chan_read_cal_adr */

#define DP_MCLK_SET_AWS_DIV     TM_MAX_GLOBAL_OP + 461  /*  clk_set_aws_div    */
#define DP_MCLK_READ_AWS_FREQ   TM_MAX_GLOBAL_OP + 462  /*  clk_read_aws_freq   */

#define DP_MCLK_CON_DISCON_PTS2 TM_MAX_GLOBAL_OP + 463  /*  clk_con_dcon_pts2  */

/*******************************************************************************
 *            Define symbols so functab routine can process file.
 *******************************************************************************
 */
#define LAST_DP_OPCODE          TM_MAX_GLOBAL_OP + 463   /* must be same as  */
                                                        /* last opcode      */

#define DUMMY_DP_OPCODE         LAST_DP_OPCODE + 1
                                /* must be 1 more than last opcode */
#ifdef _LTX_CXX
    }
#endif

#endif /* DP_FCTTAB_H  */

