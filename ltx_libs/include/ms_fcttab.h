/*******************************************************************************
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1986, 1987, LTX Corporation
 *
 *
 *  MS_FCTTAB.H -- Opcodes for the MS, to be processed into a
 *                  branch table by "offset_functab"
 *
 *  Assumes :
 *     "include/global_opcodes.h"
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:  
 *  
 *  08-30-93    bkd     Added 3 new commands: MS_LOAD_CAL_FILE, MS_LOAD_NOMINALS,
 *                      and WM_READ_CALS_ADR.
 * 	10/16/87  	DST   	Created file from old ms_fcn.c and ms_ap.h
 *  11/25/87  	DST   	MS_SET_DEBUG now calls tm_util's routine to
 *                          change debug_flag
 *  01/06/88  	DST   	Added new opcodes for READ MS STAT INTO, et al.
 *  03/10/88  	DST   	Changed read_float to read_lword (in TM_UTIL)
 *                          and changed 'write' to 'set', write_float to set_lword
 *  04/28/88  	DST   	Removed WS_LOAD_PS_MXB opcode -- equiv to WS_LOAD_PS_ARRAY
 *  08/19/88  	DST   	Added MS_SETUP_EVT opcode for events 
 *  09/08/88  	DST   	Added WM_RD_FS_VAL, WM_SET_MIN/MAX_LIMIT
 *  10/13/88  	DST     Added WM_SET_P2_GAIN, WM_RD_P2_GAIN, MS_SET_STATE_SIZE
 *                          MS_ST_STATE, MS_LD_STATE
 *  10/27/88    DST     Changed ws_gt_on/off to gate_on/off for compatibility w/tbox
 *  11/04/88    DST     Deleted WM_SET_MIN/MAX_LIMIT, MS_SET_PTRN_TYPE_CK -- not used
 *  11/17/88    DST     Added WM_CONNECT_DC_CHAN_TO_DVM opcode
 *  11/22/88    DST     Added dummy opcodes for RESET, INITIALIZE MS
 *  12/13/88    DST     Removed MS_RD_?_ADR & MS_WR_?_ADR -- using TM_SET_?, TM_READ_?
 *  12/14/88    DST     Added WM_LD_STATE, WS_LD_STATE, WM_SET_MIN/MAX_LIMIT
 *                          MS_SET_TM_VAR_SIZE
 *  03/07/89    DST     Removed WM_SET_MIN/MAX_LIMIT, MS_SET_TM_VAR_SIZE -- not linking
 *                          in those 'C' files
 *  11-07-89    FLB     Changed name of routine for MS_LD_STATE from ld_ms_state to
 *                          ms_ld_state so that it would be the same as those for
 *                          wm and ws.  The routine ld_ms_state now does what the
 *                          routines similarly names for the wm and ws do.
 *  01-16-90    ALEX    Added "MS_PREP_FAST_MEAS" as "ill_opcode".
 *  07-31-90    DRE     Changed definition of "MS_PREP_FAST_MEAS" to "prep_f_s()"
 *******************************************************************************
 */

#define WM_LD_STATE                     TM_MAX_GLOBAL_OP + 1       /* wm_ld_state */
#define WS_LD_STATE                     TM_MAX_GLOBAL_OP + 2       /* ws_ld_state */
#define WM_STATUS                       TM_MAX_GLOBAL_OP + 7       /* wm_status */
#define WS_STATUS                       TM_MAX_GLOBAL_OP + 8       /* ws_status */
#define WM_CONNECT_DC_CHAN_TO_DVM       TM_MAX_GLOBAL_OP + 9       /* dc_chan_to_dvm */
#define WM_SET_P2_GAIN                  TM_MAX_GLOBAL_OP + 11      /* set_wm_p2_gain */
#define WM_RD_P2_GAIN                   TM_MAX_GLOBAL_OP + 12      /* rd_wm_p2_gain */
#define MS_SET_STATE_SIZE               TM_MAX_GLOBAL_OP + 13      /* use_states */
#define MS_ST_STATE                     TM_MAX_GLOBAL_OP + 14      /* store_state */
#define MS_LD_STATE                     TM_MAX_GLOBAL_OP + 15      /* ms_ld_state */
#define WM_INPUT                        TM_MAX_GLOBAL_OP + 17      /* ill_opcode */
#define WM_INPUT_MAX                    TM_MAX_GLOBAL_OP + 18      /* wm_max */
#define WM_INPUT_MAX_DEV                TM_MAX_GLOBAL_OP + 19      /* wm_max_dev */
#define WM_INPUT_LPF                    TM_MAX_GLOBAL_OP + 20      /* wm_lpf */
#define WM_INPUT_NOTCH                  TM_MAX_GLOBAL_OP + 21      /* wm_notch */
#define WM_INPUT_PM_CLK                 TM_MAX_GLOBAL_OP + 22      /* wm_pm_clk */
#define WM_INPUT_PM_CLK_DIVIDE          TM_MAX_GLOBAL_OP + 23      /* wm_pm_div */
#define WM_HA_SAMPLES                   TM_MAX_GLOBAL_OP + 24      /* wm_ha_points */
#define WM_HA_PM_CLK                    TM_MAX_GLOBAL_OP + 25      /* wm_ha_clk */
#define WM_HA_PM_CLK_DIVIDE             TM_MAX_GLOBAL_OP + 26      /* wm_ha_div */
#define WM_MEASURE_MODE                 TM_MAX_GLOBAL_OP + 27      /* wm_measure */
#define WM_SINGLE_POINT                 TM_MAX_GLOBAL_OP + 28      /* ill_opcode */
#define WM_N_POINTS                     TM_MAX_GLOBAL_OP + 29      /* ill_opcode */
#define WM_AVERAGE                      TM_MAX_GLOBAL_OP + 30      /* wm_average */
#define WM_INTO_MEM                     TM_MAX_GLOBAL_OP + 31      /* wm_to_mem */
#define WM_INTO_ARRAY                   TM_MAX_GLOBAL_OP + 32      /* wm_array */
#define WM_NULL_MODE                    TM_MAX_GLOBAL_OP + 33      /* wm_null */
#define WM_OPEN                         TM_MAX_GLOBAL_OP + 34      /* wm_open */
#define WM_READ                         TM_MAX_GLOBAL_OP + 35      /* wm_read */
#define WM_PORT                         TM_MAX_GLOBAL_OP + 36      /* wm_port */
#define WM_TIMEOUT                      TM_MAX_GLOBAL_OP + 37      /* wm_set_timeout */
#define MS_READ_STAT_INTO               TM_MAX_GLOBAL_OP + 38      /* ms_rd_stat_into */ 
#define WM_READ_STAT_INTO               TM_MAX_GLOBAL_OP + 39      /* wm_rd_stat_into */ 
#define WS_READ_STAT_INTO               TM_MAX_GLOBAL_OP + 40      /* ws_rd_stat_into */ 
#define MS_SETUP_EVT                    TM_MAX_GLOBAL_OP + 41      /* ms_setup_evt */
#define MS_RESET                        TM_MAX_GLOBAL_OP + 42      /* ms_hw_init */
#define MS_INITIALIZE                   TM_MAX_GLOBAL_OP + 43      /* ms_init */
#define WM_RD_FS_VAL                    TM_MAX_GLOBAL_OP + 45      /* rd_wm_fs_val */
#define WS_Y_MAX                        TM_MAX_GLOBAL_OP + 47      /* ws_y_max */
#define WS_M_MAX                        TM_MAX_GLOBAL_OP + 48      /* ill_opcode */
#define WS_X_MAX                        TM_MAX_GLOBAL_OP + 49      /* ill_opcode */
#define WS_B_MAX                        TM_MAX_GLOBAL_OP + 50      /* ill_opcode */
#define WS_PRESCALE_MXB                 TM_MAX_GLOBAL_OP + 52      /* ws_ps_mxb */
#define WS_PRESCALE_TYPE                TM_MAX_GLOBAL_OP + 53      /* ws_ps_type */
#define WS_PRESCALE_PATTERN             TM_MAX_GLOBAL_OP + 54      /* ws_prescale */
#define WS_LOAD_PRESCALED               TM_MAX_GLOBAL_OP + 56      /* ill_opcode */
#define WS_LOAD_MXB                     TM_MAX_GLOBAL_OP + 57      /* ws_ld_mxb */
#define WS_LOAD_TYPE                    TM_MAX_GLOBAL_OP + 58      /* ws_ld_type */
#define WS_LOAD_ARRAY                   TM_MAX_GLOBAL_OP + 59      /* ws_ld_array */
#define WS_LOAD_PS_ARRAY                TM_MAX_GLOBAL_OP + 60      /* ws_lps_array */
#define WS_SET_M                        TM_MAX_GLOBAL_OP + 62      /* ws_set_m */
#define WS_SET_X                        TM_MAX_GLOBAL_OP + 63      /* ws_set_x */
#define WS_SET_B                        TM_MAX_GLOBAL_OP + 64      /* ws_set_b */
#define WS_SET_R                        TM_MAX_GLOBAL_OP + 65      /* ws_set_r */
#define WS_SET_LPF                      TM_MAX_GLOBAL_OP + 66      /* ws_set_lpf */
#define WS_SET_HA                       TM_MAX_GLOBAL_OP + 67      /* ws_set_ha */
#define WS_SET_PM_CLK                   TM_MAX_GLOBAL_OP + 68      /* ws_pm_clk */
#define WS_SET_PM_CLK_DIVIDE            TM_MAX_GLOBAL_OP + 69      /* ws_pm_div */
#define WS_START                        TM_MAX_GLOBAL_OP + 72      /* ws_start */
#define WS_STOP_ADR                     TM_MAX_GLOBAL_OP + 73      /* ill_opcode */
#define WS_FOR_N_POINTS                 TM_MAX_GLOBAL_OP + 74      /* ill_opcode */
#define WS_LOOP_VALUE                   TM_MAX_GLOBAL_OP + 75      /* ws_loop */
#define WS_END_OF_START                 TM_MAX_GLOBAL_OP + 76      /* ws_go */
#define WS_START_WS                     TM_MAX_GLOBAL_OP + 77      /* ws_go */
#define WS_STOP_WS                      TM_MAX_GLOBAL_OP + 78      /* stop_ws */
#define WS_CONNECT                      TM_MAX_GLOBAL_OP + 79      /* ws_connect */
#define WS_DISCONNECT                   TM_MAX_GLOBAL_OP + 80      /* ws_disconnect */
#define WS_GATE_ON                      TM_MAX_GLOBAL_OP + 81      /* gate_on */
#define WS_GATE_OFF                     TM_MAX_GLOBAL_OP + 82      /* gate_off */
#define WS_TIMEOUT                      TM_MAX_GLOBAL_OP + 83      /* ws_set_timeout */
#define WS_FIX_M                        TM_MAX_GLOBAL_OP + 84      /* ws_fix_m */
#define WS_FIX_X                        TM_MAX_GLOBAL_OP + 85      /* ws_fix_x */
#define WS_FIX_B                        TM_MAX_GLOBAL_OP + 86      /* ws_fix_b */
#define MS_SET_DEBUG                    TM_MAX_GLOBAL_OP + 87      /* set_debug */
#define WM_SET_DEBUG                    TM_MAX_GLOBAL_OP + 88      /* wm_set_dbg */
#define WS_SET_DEBUG                    TM_MAX_GLOBAL_OP + 89      /* ws_set_dbg */
#define MS_READ_STAT                    TM_MAX_GLOBAL_OP + 90      /* dump_ms_regs */
#define WM_READ_STAT                    TM_MAX_GLOBAL_OP + 91      /* dump_wm_regs */
#define WS_READ_STAT                    TM_MAX_GLOBAL_OP + 92      /* dump_ws_regs */
#define WM_LOAD_NOMINALS                TM_MAX_GLOBAL_OP + 93      /* wm_ld_nominals */
#define WM_LOAD_CAL_FACTORS             TM_MAX_GLOBAL_OP + 94      /* wm_ld_cals */
#define WS_LOAD_NOMINALS                TM_MAX_GLOBAL_OP + 95      /* ws_ld_nominals */
#define WS_LOAD_CAL_FACTORS             TM_MAX_GLOBAL_OP + 96      /* ws_ld_cals */
#define WS_READ_CALS_ADR                TM_MAX_GLOBAL_OP + 97      /* ws_rd_cals_adr */
#define WM_READ_CAL_STAT                TM_MAX_GLOBAL_OP + 98      /* wm_cal_dump */
#define WS_READ_CAL_STAT                TM_MAX_GLOBAL_OP + 99      /* ws_cal_dump */
#define WM_READ_CAL_STAT_INTO           TM_MAX_GLOBAL_OP + 100     /* wm_rd_cstat_into */ 
#define WS_READ_CAL_STAT_INTO           TM_MAX_GLOBAL_OP + 101     /* ws_rd_cstat_into */ 
#define MS_SET_REF                      TM_MAX_GLOBAL_OP + 102     /* wm_ref */
#define MS_SET_REF_DIV                  TM_MAX_GLOBAL_OP + 103     /* wm_ref_div */
#define MS_CONNECT_REF                  TM_MAX_GLOBAL_OP + 104     /* ref_connect */
#define MS_DISCONNECT_REF               TM_MAX_GLOBAL_OP + 105     /* ref_disconnect */
#define MS_PREP_FAST_MEAS               TM_MAX_GLOBAL_OP + 106     /* prep_f_s */
#define MS_LOAD_CAL_FILE                TM_MAX_GLOBAL_OP + 107     /* ms_load_cal_file */
#define MS_LOAD_NOMINALS                TM_MAX_GLOBAL_OP + 108     /* ms_load_nominals */
#define WM_READ_CALS_ADR                TM_MAX_GLOBAL_OP + 109     /* wm_rd_cals_adr */
 
#define LAST_MS_OPCODE                  TM_MAX_GLOBAL_OP + 109
#define DUMMY_MS_OPCODE                 TM_MAX_GLOBAL_OP + 110     /* must be 1 more than last in table! */
