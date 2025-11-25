/*
 *  trans_digital.c - Stubs and implementations of digital translation routines
 *
 *  Revision History:
 *
 *      05-15-2009    ken     Created
 */
#include "include/trans_digital.h"

#include <string.h> 
                                             
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"  
#include "include/trans_expr.h"
#include "include/trans_cpmu.h"
#include "include/translator.h"
#include "include/translator_defs.h"
#include "include/globals.h"
#include "include/lex.h"
#include "/vobs/testscape/Extm/extm_opcodes.h"
#include "include/trans_extm.h"
//#include "/vobs/ltx_drivers/vx_driver/extm_wrapper_auto.h"
//#include "/vobs/ltx_drivers/sw_api_extm/extm_wrapper_def.h"

BOOL         digital_dbg_print = FALSE;
BOOL         digital_dbg_rtn_print = FALSE;
LWORD        digital_status = 0;   // If error condition is in effect so all output is commented

void dump_digital_stmt ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;

    fprintf (prgf, "// Translating %s\n", s->txt);
    if (digital_dbg_print)
        {
        fprintf (prgf, "\t\tFP opcode = %d\n", int(xlt_fp->opcode));
        for (xel_tmp = xlt_fp->elist; xel_tmp; xel_tmp = xel_tmp->next)
            if (digital_dbg_print)
                fprintf (prgf, "\t\t\t Arg = %s\n", xel_tmp->expr_str);
        }
    }

void xlt_initialize_digital_dsp_send_init( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_load_digital_dsp_send_load_data( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_select_digital_dsp_send_select_data( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_tmu_read( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_tmu_connect_dir( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_tmu_disconnect_dir( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_initialize_digital_tmu_void( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_tmu_read( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_tmu_read_board_info( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_hsdiv( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_istart( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_refclkdiv( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_pll( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_debug( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_measure_duty_cycle( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_measure_frequency( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_measure_period( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_measure_pulse( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_measure_delay( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_measure_rise_time( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_measure_fall_time( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_measure_digitized( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_arm( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_levels_dir( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_tmu_nominal_cal( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_start_digital_tmu_void( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_wait_digital_tmu_wait( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_abort_digital_pattern_void( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_abort_digital_pattern_fxpattern( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pattern_sync( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pattern_msdiconsync( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pattern_msdicongf( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disable_digital_pattern_gf( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_pattern_sync( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_pattern_msdidisconsync( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_pattern_msdidisgf( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_enable_digital_pattern_fail_at( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_enable_digital_pattern_gf( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_execute_digital_pattern_void( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_execute_digital_pattern_fx1( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_execute_digital_pattern_eptimeupd( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_execute_digital_pattern_voidgen( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_execute_digital_pattern_overridefail( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_load_digital_pattern_fxpattern( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pattern_void( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pattern_fx1_ms( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pattern_cycle_count( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pattern_seg_fail_flag( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pattern_seg_fail_count( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pattern_fail_flag( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pattern_fail_count( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pattern_loop_counter( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pattern_gen_cycle_counter( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pattern_void( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pattern_fxcurrent( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pattern_fx_pattern_dir( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pattern_fx1_ka( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pattern_fail_mode( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pattern_msdi_ka( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_unload_digital_pattern_fxpattern( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_wait_digital_pattern_void( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_wait_digital_pattern_stop_ka( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_clear_digital_pin_armlatch( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_clear_digital_pin_msdiarmlatch( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_close_digital_pin_fxclose_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pin_to_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pin_fxto_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pin_clsel( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pin_chtosynctriggerline( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pin_chtosyncclockline( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pin_msdichtosbtrgline( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_pin_msdichtosbclkline( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disable_digital_pin_ddoff( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_pin_from_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_pin_fxfrom_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_pin_fxall_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_pin_disconnchfromsync( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_pin_msdidisconchfromsync( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_enable_digital_pin_edoff( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_load_digital_pin_update_vectors( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_measure_digital_pin_freq_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_measure_digital_pin_tfreq_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_open_digital_pin_fxopen_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_fxclose_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_relay_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_levels_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_modes_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_state_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_tstate_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_fails_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_rlm_fails( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_rdrv( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_rcmp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_msdirdrv( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_pin_msdircmp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_reset_digital_pin_reset_spec_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pin_levels_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pin_modes_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pin_driver_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pin_spec_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pin_sdrv( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pin_scmp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pin_fxdriver( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pin_msdisdrv( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_pin_msdiscmp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_ppmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_ppmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disable_digital_ppmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disable_digital_ppmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_ppmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_ppmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_enable_digital_ppmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_enable_digital_ppmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_measure_digital_ppmu_i_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_measure_digital_ppmu_ti_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_measure_digital_ppmu_v_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_measure_digital_ppmu_tv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_ppmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_ppmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_ppmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_ppmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_connect_digital_clock_a0sync( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disconnect_digital_clock_a0sync( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_initialize_digital_clock_clkinit( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_clkpert0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_clkfreqt0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_clkperc0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_clkfreqc0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_clkpera0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_clkfreqa0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_clkbper( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_clkbfreq( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_msdiclkpert0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_msdiclkperc0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_msdiclkpera0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_msdiclkfreqt0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_msdiclkfreqc0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_clock_msdiclkfreqa0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_clkref( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_clkbfreq( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_clkper( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_clkfreq( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_clkpa0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_clkfa0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_clkrfreq( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_msdiclkper( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_msdiclkfreq( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_msdiclkpa0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_clock_msdiclkfa0( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_debug_pin_reg( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_debug_global_reg_fmt( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_debug_global_reg( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_debug_pin_reg( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_debug_global_reg_fmt( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_clear_digital_reg_send_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_define_digital_reg_send_single( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_enable_digital_reg_send_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_load_digital_reg_send_single( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_clear_digital_capture_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_define_digital_capture_single( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_enable_digital_capture_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_load_digital_capture_single( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_capture_single( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_wait_digital_capture_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_close_digital_msd_block_write( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_disable_digital_msd_dmsd( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_enable_digital_msd_emsd( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_execute_digital_msd_block_write( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_open_digital_msd_block_write( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_close_digital_cbit_cdcbit( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_open_digital_cbit_odcbit( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_set_digital_cbit_sdcbit( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_reset_digital_setup_msdicachesetup( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_syncref_msdisrcsyncread( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_syncref_msdidessyncread( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_syncref_msdigflread( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_clear_digital_histogram_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_define_digital_histogram_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_enable_digital_histogram_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_read_digital_histogram_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }

void xlt_wait_digital_histogram_wave( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    dump_digital_stmt (prgf, hdrf, procf, s, xlt_fp);
    return;
    }



void  trans_digital ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp)
    {
    XLT_FP_LIST *fp_ptr;
    XLT_E_LIST  *xel_tmp;
    XLT_EXTM_FPTR  fptr;
    int          f_idx = 0;
    char        *sys_txt;
    int          total_chans = 0;
    
    digital_status = 0;  //Starts out OK

    for (fp_ptr = xlt_fp ; fp_ptr; fp_ptr = fp_ptr->next)
        {
        if (digital_dbg_print)
            fprintf (prgf, "\t\tFP opcode = %d\n", int(fp_ptr->opcode));
        if ((fp_ptr->opcode >= CPMU_FIRST_OPCODE) && (fp_ptr->opcode <= CPMU_LAST_OPCODE))
            trans_cpmu(prgf, hdrf, procf, s, fp_ptr);
        else if ((fp_ptr->opcode < 1000) && (fp_ptr->opcode > TM_MAX_GLOBAL_OP))
            trans_digital_sys(prgf, hdrf, procf, s, fp_ptr, &total_chans);
        else
            {
            switch (fp_ptr->opcode)
                {
                case 1001:  /* initialize_digital_dsp_send_init */
                    xlt_initialize_digital_dsp_send_init(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 1002:  /* load_digital_dsp_send_load_data */
                    xlt_load_digital_dsp_send_load_data(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 1003:  /* select_digital_dsp_send_select_data */
                    xlt_select_digital_dsp_send_select_data(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32787:  /* connect_digital_tmu_read */
                    xlt_connect_digital_tmu_read(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32788:  /* connect_digital_tmu_connect_dir */
                    xlt_connect_digital_tmu_connect_dir(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32789:  /* disconnect_digital_tmu_disconnect_dir */
                    xlt_disconnect_digital_tmu_disconnect_dir(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32774:  /* initialize_digital_tmu_void */
                    xlt_initialize_digital_tmu_void(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32786:  /* read_digital_tmu_read */
                    xlt_read_digital_tmu_read(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32791:  /* read_digital_tmu_read_board_info */
                    xlt_read_digital_tmu_read_board_info(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32769:  /* set_digital_tmu_hsdiv */
                    xlt_set_digital_tmu_hsdiv(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32770:  /* set_digital_tmu_istart */
                    xlt_set_digital_tmu_istart(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32771:  /* set_digital_tmu_refclkdiv */
                    xlt_set_digital_tmu_refclkdiv(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32772:  /* set_digital_tmu_pll */
                    xlt_set_digital_tmu_pll(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32773:  /* set_digital_tmu_debug */
                    xlt_set_digital_tmu_debug(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32775:  /* set_digital_tmu_measure_duty_cycle */
                    xlt_set_digital_tmu_measure_duty_cycle(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32776:  /* set_digital_tmu_measure_frequency */
                    xlt_set_digital_tmu_measure_frequency(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32777:  /* set_digital_tmu_measure_period */
                    xlt_set_digital_tmu_measure_period(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32778:  /* set_digital_tmu_measure_pulse */
                    xlt_set_digital_tmu_measure_pulse(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32779:  /* set_digital_tmu_measure_delay */
                    xlt_set_digital_tmu_measure_delay(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32780:  /* set_digital_tmu_measure_rise_time */
                    xlt_set_digital_tmu_measure_rise_time(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32781:  /* set_digital_tmu_measure_fall_time */
                    xlt_set_digital_tmu_measure_fall_time(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32782:  /* set_digital_tmu_measure_digitized */
                    xlt_set_digital_tmu_measure_digitized(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32783:  /* set_digital_tmu_arm */
                    xlt_set_digital_tmu_arm(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32790:  /* set_digital_tmu_levels_dir */
                    xlt_set_digital_tmu_levels_dir(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32792:  /* set_digital_tmu_nominal_cal */
                    xlt_set_digital_tmu_nominal_cal(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32784:  /* start_digital_tmu_void */
                    xlt_start_digital_tmu_void(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32785:  /* wait_digital_tmu_wait */
                    xlt_wait_digital_tmu_wait(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 4005:  /* abort_digital_pattern_void */
                    xlt_abort_digital_pattern_void(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32799:  /* abort_digital_pattern_fxpattern */
                    xlt_abort_digital_pattern_fxpattern(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32870:  /* connect_digital_pattern_sync */
                    xlt_connect_digital_pattern_sync(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32902:  /* connect_digital_pattern_msdiconsync */
                    xlt_connect_digital_pattern_msdiconsync(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32908:  /* connect_digital_pattern_msdicongf */
                    xlt_connect_digital_pattern_msdicongf(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32869:  /* disable_digital_pattern_gf */
                    xlt_disable_digital_pattern_gf(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32871:  /* disconnect_digital_pattern_sync */
                    xlt_disconnect_digital_pattern_sync(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32903:  /* disconnect_digital_pattern_msdidisconsync */
                    xlt_disconnect_digital_pattern_msdidisconsync(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32909:  /* disconnect_digital_pattern_msdidisgf */
                    xlt_disconnect_digital_pattern_msdidisgf(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32807:  /* enable_digital_pattern_fail_at */
                    xlt_enable_digital_pattern_fail_at(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32868:  /* enable_digital_pattern_gf */
                    xlt_enable_digital_pattern_gf(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 4002:  /* execute_digital_pattern_void */
                    xlt_execute_digital_pattern_void(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32800:  /* execute_digital_pattern_fx1 */
                    xlt_execute_digital_pattern_fx1(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32809:  /* execute_digital_pattern_eptimeupd */
                    xlt_execute_digital_pattern_eptimeupd(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32894:  /* execute_digital_pattern_voidgen */
                    xlt_execute_digital_pattern_voidgen(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32895:  /* execute_digital_pattern_overridefail */
                    xlt_execute_digital_pattern_overridefail(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32795:  /* load_digital_pattern_fxpattern */
                    xlt_load_digital_pattern_fxpattern(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 4003:  /* read_digital_pattern_void */
                    xlt_read_digital_pattern_void(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32793:  /* read_digital_pattern_fx1_ms */
                    xlt_read_digital_pattern_fx1_ms(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32802:  /* read_digital_pattern_cycle_count */
                    xlt_read_digital_pattern_cycle_count(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32803:  /* read_digital_pattern_seg_fail_flag */
                    xlt_read_digital_pattern_seg_fail_flag(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32804:  /* read_digital_pattern_seg_fail_count */
                    xlt_read_digital_pattern_seg_fail_count(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32805:  /* read_digital_pattern_fail_flag */
                    xlt_read_digital_pattern_fail_flag(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32806:  /* read_digital_pattern_fail_count */
                    xlt_read_digital_pattern_fail_count(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32897:  /* read_digital_pattern_loop_counter */
                    xlt_read_digital_pattern_loop_counter(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32898:  /* read_digital_pattern_gen_cycle_counter */
                    xlt_read_digital_pattern_gen_cycle_counter(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 4001:  /* set_digital_pattern_void */
                    xlt_set_digital_pattern_void(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32797:  /* set_digital_pattern_fxcurrent */
                    xlt_set_digital_pattern_fxcurrent(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32798:  /* set_digital_pattern_fx_pattern_dir */
                    xlt_set_digital_pattern_fx_pattern_dir(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32801:  /* set_digital_pattern_fx1_ka */
                    xlt_set_digital_pattern_fx1_ka(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32808:  /* set_digital_pattern_fail_mode */
                    xlt_set_digital_pattern_fail_mode(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32896:  /* set_digital_pattern_msdi_ka */
                    xlt_set_digital_pattern_msdi_ka(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32796:  /* unload_digital_pattern_fxpattern */
                    xlt_unload_digital_pattern_fxpattern(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 4004:  /* wait_digital_pattern_void */
                    xlt_wait_digital_pattern_void(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32794:  /* wait_digital_pattern_stop_ka */
                    xlt_wait_digital_pattern_stop_ka(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32875:  /* clear_digital_pin_armlatch */
                    xlt_clear_digital_pin_armlatch(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32906:  /* clear_digital_pin_msdiarmlatch */
                    xlt_clear_digital_pin_msdiarmlatch(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32814:  /* close_digital_pin_fxclose_fp */
                    xlt_close_digital_pin_fxclose_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5001:  /* connect_digital_pin_to_fp */
                    xlt_connect_digital_pin_to_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32810:  /* connect_digital_pin_fxto_fp */
                    xlt_connect_digital_pin_fxto_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32839:  /* connect_digital_pin_clsel */
                    xlt_connect_digital_pin_clsel(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32872:  /* connect_digital_pin_chtosynctriggerline */
                    xlt_connect_digital_pin_chtosynctriggerline(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32873:  /* connect_digital_pin_chtosyncclockline */
                    xlt_connect_digital_pin_chtosyncclockline(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32904:  /* connect_digital_pin_msdichtosbtrgline */
                    xlt_connect_digital_pin_msdichtosbtrgline(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32905:  /* connect_digital_pin_msdichtosbclkline */
                    xlt_connect_digital_pin_msdichtosbclkline(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32821:  /* disable_digital_pin_ddoff */
                    xlt_disable_digital_pin_ddoff(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5002:  /* disconnect_digital_pin_from_fp */
                    xlt_disconnect_digital_pin_from_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32811:  /* disconnect_digital_pin_fxfrom_fp */
                    xlt_disconnect_digital_pin_fxfrom_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32812:  /* disconnect_digital_pin_fxall_fp */
                    xlt_disconnect_digital_pin_fxall_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32874:  /* disconnect_digital_pin_disconnchfromsync */
                    xlt_disconnect_digital_pin_disconnchfromsync(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32907:  /* disconnect_digital_pin_msdidisconchfromsync */
                    xlt_disconnect_digital_pin_msdidisconchfromsync(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32820:  /* enable_digital_pin_edoff */
                    xlt_enable_digital_pin_edoff(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32863:  /* load_digital_pin_update_vectors */
                    xlt_load_digital_pin_update_vectors(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5010:  /* measure_digital_pin_freq_fp */
                    xlt_measure_digital_pin_freq_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5012:  /* measure_digital_pin_tfreq_fp */
                    xlt_measure_digital_pin_tfreq_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32813:  /* open_digital_pin_fxopen_fp */
                    xlt_open_digital_pin_fxopen_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32815:  /* read_digital_pin_fxclose_fp */
                    xlt_read_digital_pin_fxclose_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5003:  /* read_digital_pin_relay_fp */
                    xlt_read_digital_pin_relay_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5005:  /* read_digital_pin_levels_fp */
                    xlt_read_digital_pin_levels_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5007:  /* read_digital_pin_modes_fp */
                    xlt_read_digital_pin_modes_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5009:  /* read_digital_pin_state_fp */
                    xlt_read_digital_pin_state_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5011:  /* read_digital_pin_tstate_fp */
                    xlt_read_digital_pin_tstate_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5014:  /* read_digital_pin_fails_fp */
                    xlt_read_digital_pin_fails_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5016:  /* read_digital_pin_rlm_fails */
                    xlt_read_digital_pin_rlm_fails(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32817:  /* read_digital_pin_rdrv */
                    xlt_read_digital_pin_rdrv(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32819:  /* read_digital_pin_rcmp */
                    xlt_read_digital_pin_rcmp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32891:  /* read_digital_pin_msdirdrv */
                    xlt_read_digital_pin_msdirdrv(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32892:  /* read_digital_pin_msdircmp */
                    xlt_read_digital_pin_msdircmp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5015:  /* reset_digital_pin_reset_spec_fp */
                    xlt_reset_digital_pin_reset_spec_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5004:  /* set_digital_pin_levels_fp */
                    xlt_set_digital_pin_levels_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5006:  /* set_digital_pin_modes_fp */
                    xlt_set_digital_pin_modes_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5008:  /* set_digital_pin_driver_fp */
                    xlt_set_digital_pin_driver_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 5013:  /* set_digital_pin_spec_fp */
                    xlt_set_digital_pin_spec_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32816:  /* set_digital_pin_sdrv */
                    xlt_set_digital_pin_sdrv(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32818:  /* set_digital_pin_scmp */
                    xlt_set_digital_pin_scmp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32822:  /* set_digital_pin_fxdriver */
                    xlt_set_digital_pin_fxdriver(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32889:  /* set_digital_pin_msdisdrv */
                    xlt_set_digital_pin_msdisdrv(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32890:  /* set_digital_pin_msdiscmp */
                    xlt_set_digital_pin_msdiscmp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7008:  /* connect_digital_ppmu_fi_fp */
                    xlt_connect_digital_ppmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7007:  /* connect_digital_ppmu_fv_fp */
                    xlt_connect_digital_ppmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7014:  /* disable_digital_ppmu_fi_fp */
                    xlt_disable_digital_ppmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7013:  /* disable_digital_ppmu_fv_fp */
                    xlt_disable_digital_ppmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7010:  /* disconnect_digital_ppmu_fi_fp */
                    xlt_disconnect_digital_ppmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7009:  /* disconnect_digital_ppmu_fv_fp */
                    xlt_disconnect_digital_ppmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7012:  /* enable_digital_ppmu_fi_fp */
                    xlt_enable_digital_ppmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7011:  /* enable_digital_ppmu_fv_fp */
                    xlt_enable_digital_ppmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7006:  /* measure_digital_ppmu_i_fp */
                    xlt_measure_digital_ppmu_i_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7016:  /* measure_digital_ppmu_ti_fp */
                    xlt_measure_digital_ppmu_ti_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7005:  /* measure_digital_ppmu_v_fp */
                    xlt_measure_digital_ppmu_v_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7015:  /* measure_digital_ppmu_tv_fp */
                    xlt_measure_digital_ppmu_tv_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7004:  /* read_digital_ppmu_fi_fp */
                    xlt_read_digital_ppmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7002:  /* read_digital_ppmu_fv_fp */
                    xlt_read_digital_ppmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7003:  /* set_digital_ppmu_fi_fp */
                    xlt_set_digital_ppmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 7001:  /* set_digital_ppmu_fv_fp */
                    xlt_set_digital_ppmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32866:  /* connect_digital_clock_a0sync */
                    xlt_connect_digital_clock_a0sync(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32867:  /* disconnect_digital_clock_a0sync */
                    xlt_disconnect_digital_clock_a0sync(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32823:  /* initialize_digital_clock_clkinit */
                    xlt_initialize_digital_clock_clkinit(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32831:  /* read_digital_clock_clkpert0 */
                    xlt_read_digital_clock_clkpert0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32832:  /* read_digital_clock_clkfreqt0 */
                    xlt_read_digital_clock_clkfreqt0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32833:  /* read_digital_clock_clkperc0 */
                    xlt_read_digital_clock_clkperc0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32834:  /* read_digital_clock_clkfreqc0 */
                    xlt_read_digital_clock_clkfreqc0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32835:  /* read_digital_clock_clkpera0 */
                    xlt_read_digital_clock_clkpera0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32836:  /* read_digital_clock_clkfreqa0 */
                    xlt_read_digital_clock_clkfreqa0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32837:  /* read_digital_clock_clkbper */
                    xlt_read_digital_clock_clkbper(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32838:  /* read_digital_clock_clkbfreq */
                    xlt_read_digital_clock_clkbfreq(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32883:  /* read_digital_clock_msdiclkpert0 */
                    xlt_read_digital_clock_msdiclkpert0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32884:  /* read_digital_clock_msdiclkperc0 */
                    xlt_read_digital_clock_msdiclkperc0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32885:  /* read_digital_clock_msdiclkpera0 */
                    xlt_read_digital_clock_msdiclkpera0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32886:  /* read_digital_clock_msdiclkfreqt0 */
                    xlt_read_digital_clock_msdiclkfreqt0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32887:  /* read_digital_clock_msdiclkfreqc0 */
                    xlt_read_digital_clock_msdiclkfreqc0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32888:  /* read_digital_clock_msdiclkfreqa0 */
                    xlt_read_digital_clock_msdiclkfreqa0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32824:  /* set_digital_clock_clkref */
                    xlt_set_digital_clock_clkref(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32825:  /* set_digital_clock_clkbfreq */
                    xlt_set_digital_clock_clkbfreq(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32826:  /* set_digital_clock_clkper */
                    xlt_set_digital_clock_clkper(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32827:  /* set_digital_clock_clkfreq */
                    xlt_set_digital_clock_clkfreq(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32828:  /* set_digital_clock_clkpa0 */
                    xlt_set_digital_clock_clkpa0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32829:  /* set_digital_clock_clkfa0 */
                    xlt_set_digital_clock_clkfa0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32830:  /* set_digital_clock_clkrfreq */
                    xlt_set_digital_clock_clkrfreq(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32879:  /* set_digital_clock_msdiclkper */
                    xlt_set_digital_clock_msdiclkper(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32880:  /* set_digital_clock_msdiclkfreq */
                    xlt_set_digital_clock_msdiclkfreq(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32881:  /* set_digital_clock_msdiclkpa0 */
                    xlt_set_digital_clock_msdiclkpa0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32882:  /* set_digital_clock_msdiclkfa0 */
                    xlt_set_digital_clock_msdiclkfa0(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32846:  /* read_digital_debug_pin_reg */
                    xlt_read_digital_debug_pin_reg(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32847:  /* read_digital_debug_global_reg_fmt */
                    xlt_read_digital_debug_global_reg_fmt(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32843:  /* set_digital_debug_global_reg */
                    xlt_set_digital_debug_global_reg(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32844:  /* set_digital_debug_pin_reg */
                    xlt_set_digital_debug_pin_reg(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32845:  /* set_digital_debug_global_reg_fmt */
                    xlt_set_digital_debug_global_reg_fmt(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32849:  /* clear_digital_reg_send_wave */
                    xlt_clear_digital_reg_send_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32848:  /* define_digital_reg_send_single */
                    xlt_define_digital_reg_send_single(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32851:  /* enable_digital_reg_send_wave */
                    xlt_enable_digital_reg_send_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32850:  /* load_digital_reg_send_single */
                    xlt_load_digital_reg_send_single(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32853:  /* clear_digital_capture_wave */
                    xlt_clear_digital_capture_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32852:  /* define_digital_capture_single */
                    xlt_define_digital_capture_single(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32856:  /* enable_digital_capture_wave */
                    xlt_enable_digital_capture_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32854:  /* load_digital_capture_single */
                    xlt_load_digital_capture_single(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32855:  /* read_digital_capture_single */
                    xlt_read_digital_capture_single(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32857:  /* wait_digital_capture_wave */
                    xlt_wait_digital_capture_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32841:  /* close_digital_msd_block_write */
                    xlt_close_digital_msd_block_write(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32865:  /* disable_digital_msd_dmsd */
                    xlt_disable_digital_msd_dmsd(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32864:  /* enable_digital_msd_emsd */
                    xlt_enable_digital_msd_emsd(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32842:  /* execute_digital_msd_block_write */
                    xlt_execute_digital_msd_block_write(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32840:  /* open_digital_msd_block_write */
                    xlt_open_digital_msd_block_write(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32876:  /* close_digital_cbit_cdcbit */
                    xlt_close_digital_cbit_cdcbit(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32877:  /* open_digital_cbit_odcbit */
                    xlt_open_digital_cbit_odcbit(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32878:  /* set_digital_cbit_sdcbit */
                    xlt_set_digital_cbit_sdcbit(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32893:  /* reset_digital_setup_msdicachesetup */
                    xlt_reset_digital_setup_msdicachesetup(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32899:  /* read_digital_syncref_msdisrcsyncread */
                    xlt_read_digital_syncref_msdisrcsyncread(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32900:  /* read_digital_syncref_msdidessyncread */
                    xlt_read_digital_syncref_msdidessyncread(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32901:  /* read_digital_syncref_msdigflread */
                    xlt_read_digital_syncref_msdigflread(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32859:  /* clear_digital_histogram_wave */
                    xlt_clear_digital_histogram_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32858:  /* define_digital_histogram_wave */
                    xlt_define_digital_histogram_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32861:  /* enable_digital_histogram_wave */
                    xlt_enable_digital_histogram_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32860:  /* read_digital_histogram_wave */
                    xlt_read_digital_histogram_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                case 32862:  /* wait_digital_histogram_wave */
                    xlt_wait_digital_histogram_wave(prgf, hdrf, procf, s, fp_ptr);
                    break;
                }
            }
        if (fp_ptr->opcode == EXTM_EOAP)
            if (digital_dbg_print)
                fprintf (prgf, "\t\tFP opcode = EXTM_EOAP (end of action packet)\n");
            else
                {
                if (digital_dbg_print)
                    fprintf (prgf, "\t\tFP opcode = %d\n", int(fp_ptr->opcode));
                for (xel_tmp = fp_ptr->elist; xel_tmp; xel_tmp = xel_tmp->next)
                    if (digital_dbg_print)
                        fprintf (prgf, "\t\t\t Arg = %s\n", xel_tmp->expr_str);
                }
        }
    if (digital_dbg_print)
        fprintf (prgf, "\n\n");
    
    }
