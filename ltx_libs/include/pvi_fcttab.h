#ifndef PVI_FCTTAB_H
#define PVI_FCTTAB_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991 LTX Corporation
 *
 *
 *  PVI_FCTTAB.H -- Opcodes for the PVI, to be processed into a
 *                  branch table by "offset_functab"
 *
 *                  In global_opcodes.h, TM_MAX_GLOBAL_OP defined as 63
 *
 *  Revision:  
 *             
 *      07/16/92    pk  add opcodes to set/clear sequencer trace, set sequencer
 *                          data, and reset local variables
 *      03/02/92    pk  change PVI_SET_CHAN_CAP_LOAD to PVI_SET_CHAN_VLOOP_WITH_CAPL
 *      02/18/92    pk  *cal*() -> pvi_*_*cal()
 *      01/09/92   tga  added PVI_SET_CHAN_ILOOP.
 *      09/01/91    pk  add PVI_MEAS_RAW
 *      08/28/91    pk  *_seq_*() -> pvi_*seq_*()
 *      08/21/91    pk  *_cbits() ->pvi_*_cbits(), *_flag(), *_clk() -> pvi_*_()
 *      08/12/91    pk  remove PVI_SET_CHAN_[VI]MAX
 *      08/11/91    pk  add PVI_RD_CAL_FACTOR, PVI_SET_MAX_SEQUENCE
 *      07/20/91    pk  replace PVI_SET_CHAN_FORCE_TIME with
 *                          PVI_GATE_CHAN_WITH_FT, PVI_SET_RPS_COMPLIANCE_V 
 *                          with PVI_SET_OPER_RANGE_WITH_CV
 *      07/19/91    pk  remove PVI_SET_RPS_VMAX, _VMIN, _IMAX
 *      07/18/91    pk  add PVI_MEAS_DELAY (delayed by <fexpr> in meas into local)
 *      07/17/91    pk  change PVI_SET_CHAN_LOOP to PVI_SET_CHAN_VLOOP
 *      06/26/91    pk  redo list to reflect changes to spec
 *      06/11/91    pk  move PVI_SET_CHAN_*_CLAMP to pvi_opcodes.h
 *      06/10/91    pk  replace PVI_SET_RPS_FORCE_TIME with PVI_SET_CHAN_FORCE_TIME,
 *                          make PVI_CH_WORD, _CH_SET, _CH_CLIST, _CH_VLIST op codes
 *      06/06/91    pk  Add PVI_MEAS_CHAN[_LCL] variations
 *      05/30/91    pk  Add PVI_AT_EVENT
 *      05/16/91    tga Created this file from 5/16/91 design spec.
 */

#define PVI_EOAP                     TM_MAX_GLOBAL_OP + 1      /* eoap */
#define PVI_SET_MAX_LCL_VAR          TM_MAX_GLOBAL_OP + 2      /* pvi_set_max_lcl_var */
#define PVI_SET_LCL_VAR_DEPTH        TM_MAX_GLOBAL_OP + 3      /* pvi_set_lcl_var_depth */
#define PVI_SET_OPER_RANGE           TM_MAX_GLOBAL_OP + 4      /* set_rps_oper_range */
#define PVI_RD_CAL_FACTOR            TM_MAX_GLOBAL_OP + 5      /* pvi_read_cal_factor    */
#define PVI_SET_MAX_SEQUENCE         TM_MAX_GLOBAL_OP + 6      /* pvi_set_max_sequence */
#define PVI_MEAS_RAW                 TM_MAX_GLOBAL_OP + 7      /* pvi_meas_raw */
#define PVI_SET_OPER_RANGE_WITH_CV   TM_MAX_GLOBAL_OP + 8      /* set_rps_oper_range */
#define PVI_GATE_CHAN_WITH_FT        TM_MAX_GLOBAL_OP + 9      /* gate_chan */
#define PVI_SET_CHAN_CLAMPS          TM_MAX_GLOBAL_OP + 10     /* set_chan_clamps */
#define PVI_SET_CHAN_CONTROL         TM_MAX_GLOBAL_OP + 11     /* set_chan_control */
#define PVI_SET_CHAN_VLOOP           TM_MAX_GLOBAL_OP + 12     /* set_chan_vloop */
#define PVI_SET_CHAN_VLOOP_WITH_CAPL TM_MAX_GLOBAL_OP + 13     /* set_chan_vloop */
#define PVI_SET_CHAN_FI_MODE         TM_MAX_GLOBAL_OP + 14     /* set_chan_fi_mode */
#define PVI_SET_CHAN_MI_RANGE        TM_MAX_GLOBAL_OP + 15     /* set_chan_mi_range */
#define PVI_SET_CHAN_ILOOP           TM_MAX_GLOBAL_OP + 16     /* set_chan_iloop */
#define PVI_SET_CHAN_MV_RANGE        TM_MAX_GLOBAL_OP + 17     /* set_chan_mv_range */
#define PVI_SET_CHAN_FV_MODE         TM_MAX_GLOBAL_OP + 18     /* set_chan_fv_mode */

#define PVI_SET_FLAG                 TM_MAX_GLOBAL_OP + 20     /* pvi_set_flag */
#define PVI_SET_CBITS                TM_MAX_GLOBAL_OP + 21     /* pvi_set_cbits */
#define PVI_SET_SEQ_WAIT             TM_MAX_GLOBAL_OP + 22     /* pvi_set_seq_wait */
#define PVI_SET_RPS_MODE             TM_MAX_GLOBAL_OP + 23     /* set_rps_rmode */
#define PVI_GATE_RAIL                TM_MAX_GLOBAL_OP + 24     /* gate_rail */
#define PVI_GATE_CHAN                TM_MAX_GLOBAL_OP + 25     /* gate_chan */
#define PVI_CONN_RAIL                TM_MAX_GLOBAL_OP + 26     /* conn_rail */
#define PVI_CONN_CHAN                TM_MAX_GLOBAL_OP + 27     /* conn_chan */
#define PVI_CONN_SEQ_CLK             TM_MAX_GLOBAL_OP + 28     /* pvi_conn_seq_clk */
#define PVI_CONN_FLAG                TM_MAX_GLOBAL_OP + 29     /* pvi_conn_flag */
#define PVI_DISCONN_RAIL             TM_MAX_GLOBAL_OP + 30     /* disconn_rail */
#define PVI_DISCONN_CHAN             TM_MAX_GLOBAL_OP + 31     /* disconn_chan */
#define PVI_DISCONN_SEQ_CLK          TM_MAX_GLOBAL_OP + 32     /* pvi_disconn_seq_clk */
#define PVI_DISCONN_FLAG             TM_MAX_GLOBAL_OP + 33     /* pvi_disconn_flag */
#define PVI_LOAD_CALS                TM_MAX_GLOBAL_OP + 34     /* pvi_load_cals */
#define PVI_OPEN_CBITS               TM_MAX_GLOBAL_OP + 35     /* pvi_open_cbits */
#define PVI_CLOSE_CBITS              TM_MAX_GLOBAL_OP + 36     /* pvi_close_cbits */
#define PVI_READ_CBITS               TM_MAX_GLOBAL_OP + 37     /* pvi_read_cbits */
#define PVI_READ_CBITS_TO_LCL        TM_MAX_GLOBAL_OP + 38     /* pvi_read_cbits_to_lcl */
#define PVI_READ_CBITS_FROM_LCL      TM_MAX_GLOBAL_OP + 39     /* pvi_read_cbits_from_lcl */
#define PVI_READ_CHAN_FROM_LCL       TM_MAX_GLOBAL_OP + 40     /* read_chan_from_lcl */
#define PVI_READ_ALARMS              TM_MAX_GLOBAL_OP + 41     /* read_chan_alarms */
#define PVI_READ_SEQ_MEM_SIZE        TM_MAX_GLOBAL_OP + 42     /* pvi_read_seq_mem */
#define PVI_MEAS_CHAN_V              TM_MAX_GLOBAL_OP + 43     /* meas_chan_v */
#define PVI_MEAS_CHAN_I              TM_MAX_GLOBAL_OP + 44     /* meas_chan_i */
#define PVI_MEAS_CHAN_V_I            TM_MAX_GLOBAL_OP + 45     /* meas_chan_v_i */
#define PVI_MEAS_CHAN_TEMP           TM_MAX_GLOBAL_OP + 46     /* meas_chan_temp */
#define PVI_MEAS_LCL_V               TM_MAX_GLOBAL_OP + 47     /* meas_lcl_v */
#define PVI_MEAS_LCL_I               TM_MAX_GLOBAL_OP + 48     /* meas_lcl_i */
#define PVI_MEAS_LCL_V_I             TM_MAX_GLOBAL_OP + 49     /* meas_lcl_v_i */
#define PVI_MEAS_LCL_TEMP            TM_MAX_GLOBAL_OP + 50     /* meas_lcl_temp */
#define PVI_MEAS_DELAY               TM_MAX_GLOBAL_OP + 51     /* ill_opcode */
#define PVI_RESET                    TM_MAX_GLOBAL_OP + 52     /* pvi_reset */
#define PVI_BEGIN_SEQUENCE           TM_MAX_GLOBAL_OP + 53     /* pvi_begin_seq */
#define PVI_END_SEQUENCE             TM_MAX_GLOBAL_OP + 54     /* pvi_end_seq */
#define PVI_STORE_CAL_FACTOR         TM_MAX_GLOBAL_OP + 55     /* pvi_store_cal_factor */
#define PVI_WAIT                     TM_MAX_GLOBAL_OP + 56     /* pvi_wait */
#define PVI_CLEAR_SEQUENCER          TM_MAX_GLOBAL_OP + 57     /* pvi_clr_sequencer */
#define PVI_CLEAR_LAST_SEQUENCE      TM_MAX_GLOBAL_OP + 58     /* pvi_clr_last_seq */
#define PVI_START_SEQUENCE           TM_MAX_GLOBAL_OP + 59     /* pvi_start_seq */
#define PVI_STOP_SEQUENCE            TM_MAX_GLOBAL_OP + 60     /* pvi_stop_seq */
#define PVI_ABORT_SEQUENCE           TM_MAX_GLOBAL_OP + 61     /* pvi_abort_seq */
#define PVI_WRITE_CAL_FACTORS        TM_MAX_GLOBAL_OP + 62     /* pvi_write_cals */ 
#define PVI_RD_STATUS                TM_MAX_GLOBAL_OP + 63	   /* read_status */
#define PVI_AT_EVENT                 TM_MAX_GLOBAL_OP + 64     /* at_event */
#define PVI_CH_WORD                  TM_MAX_GLOBAL_OP + 65     /* set_chan */
#define PVI_CH_SET                   TM_MAX_GLOBAL_OP + 66     /* set_chan */
#define PVI_CH_CLIST                 TM_MAX_GLOBAL_OP + 67     /* set_chan */
#define PVI_CH_VLIST                 TM_MAX_GLOBAL_OP + 68     /* set_chan */
#define PVI_SET_CHAN_REG             TM_MAX_GLOBAL_OP + 69     /* pvi_set_chan_reg */
#define PVI_CLR_CHAN_REG             TM_MAX_GLOBAL_OP + 70     /* pvi_clr_chan_reg */
#define PVI_RESET_LCL_VAR            TM_MAX_GLOBAL_OP + 71     /* pvi_reset_lcl_var */
#define PVI_SET_SEQ_TRACE            TM_MAX_GLOBAL_OP + 72     /* pvi_set_seq_trace */
#define PVI_SET_SEQ_DATA             TM_MAX_GLOBAL_OP + 73     /* pvi_set_seq_data */

#define LAST_PVI_OPCODE			 TM_MAX_GLOBAL_OP + 73
#define DUMMY_PVI_OPCODE         LAST_PVI_OPCODE + 1	


#endif  /* PVI_FCTTAB_H */





















