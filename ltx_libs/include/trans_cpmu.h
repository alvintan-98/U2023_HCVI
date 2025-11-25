/*******************************************************************************
 *             Copyright 2009, LTX/Credence Corporation, Westwood, MA
 *
 * Author: Ken Basque
 * trans_cpmu.h  --  
 * 
 *******************************************************************************
 */

#ifndef TRANS_CPMU_H
#define TRANS_CPMU_H

#include "include/ltx_std.h"  
#include "include/translator.h"
#include "include/translator_defs.h"

#define CPMU_FIRST_OPCODE 6001
#define CPMU_LAST_OPCODE  6016

extern void  trans_cpmu ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp);
extern void  trans_digital_sys ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s,
                                 XLT_FP_LIST *xlt_fp, int *total_chans);

// Extracted from /vobs/ltx_drivers/vx_driver/extm_wrapper_auto.h

/*
	For action_instrument_fp:	connect_digital_cpmu_fi_fp
*/

#define flag_connect_digital_cpmu_fi_fp_fi 0x1
#define flag_connect_digital_cpmu_fi_fp_ival 0x2
#define flag_connect_digital_cpmu_fi_fp_fimax 0x4
#define flag_connect_digital_cpmu_fi_fp_vrng 0x8
#define flag_connect_digital_cpmu_fi_fp_vclamps 0x10
#define flag_connect_digital_cpmu_fi_fp_vmin 0x20
#define flag_connect_digital_cpmu_fi_fp_vmax 0x40
#define flag_connect_digital_cpmu_fi_fp_delay 0x80

/*
	For action_instrument_fp:	connect_digital_cpmu_fv_fp
*/

#define flag_connect_digital_cpmu_fv_fp_fv 0x1
#define flag_connect_digital_cpmu_fv_fp_vval 0x2
#define flag_connect_digital_cpmu_fv_fp_fvmax 0x4
#define flag_connect_digital_cpmu_fv_fp_irng 0x8
#define flag_connect_digital_cpmu_fv_fp_iclamps 0x10
#define flag_connect_digital_cpmu_fv_fp_imin 0x20
#define flag_connect_digital_cpmu_fv_fp_imax 0x40
#define flag_connect_digital_cpmu_fv_fp_vdelay 0x80

/*
	For action_instrument_fp:	disable_digital_cpmu_fi_fp
*/

#define flag_disable_digital_cpmu_fi_fp_fi 0x1
#define flag_disable_digital_cpmu_fi_fp_ival 0x2
#define flag_disable_digital_cpmu_fi_fp_fimax 0x4
#define flag_disable_digital_cpmu_fi_fp_vrng 0x8
#define flag_disable_digital_cpmu_fi_fp_vclamps 0x10
#define flag_disable_digital_cpmu_fi_fp_vmin 0x20
#define flag_disable_digital_cpmu_fi_fp_vmax 0x40
#define flag_disable_digital_cpmu_fi_fp_delay 0x80

/*
	For action_instrument_fp:	disable_digital_cpmu_fv_fp
*/

#define flag_disable_digital_cpmu_fv_fp_fv 0x1
#define flag_disable_digital_cpmu_fv_fp_vval 0x2
#define flag_disable_digital_cpmu_fv_fp_fvmax 0x4
#define flag_disable_digital_cpmu_fv_fp_irng 0x8
#define flag_disable_digital_cpmu_fv_fp_iclamps 0x10
#define flag_disable_digital_cpmu_fv_fp_imin 0x20
#define flag_disable_digital_cpmu_fv_fp_imax 0x40
#define flag_disable_digital_cpmu_fv_fp_vdelay 0x80

/*
	For action_instrument_fp:	disconnect_digital_cpmu_fi_fp
*/

#define flag_disconnect_digital_cpmu_fi_fp_fi 0x1
#define flag_disconnect_digital_cpmu_fi_fp_ival 0x2
#define flag_disconnect_digital_cpmu_fi_fp_fimax 0x4
#define flag_disconnect_digital_cpmu_fi_fp_vrng 0x8
#define flag_disconnect_digital_cpmu_fi_fp_vclamps 0x10
#define flag_disconnect_digital_cpmu_fi_fp_vmin 0x20
#define flag_disconnect_digital_cpmu_fi_fp_vmax 0x40
#define flag_disconnect_digital_cpmu_fi_fp_delay 0x80

/*
	For action_instrument_fp:	disconnect_digital_cpmu_fv_fp
*/

#define flag_disconnect_digital_cpmu_fv_fp_fv 0x1
#define flag_disconnect_digital_cpmu_fv_fp_vval 0x2
#define flag_disconnect_digital_cpmu_fv_fp_fvmax 0x4
#define flag_disconnect_digital_cpmu_fv_fp_irng 0x8
#define flag_disconnect_digital_cpmu_fv_fp_iclamps 0x10
#define flag_disconnect_digital_cpmu_fv_fp_imin 0x20
#define flag_disconnect_digital_cpmu_fv_fp_imax 0x40
#define flag_disconnect_digital_cpmu_fv_fp_vdelay 0x80

/*
	For action_instrument_fp:	enable_digital_cpmu_fi_fp
*/

#define flag_enable_digital_cpmu_fi_fp_fi 0x1
#define flag_enable_digital_cpmu_fi_fp_ival 0x2
#define flag_enable_digital_cpmu_fi_fp_fimax 0x4
#define flag_enable_digital_cpmu_fi_fp_vrng 0x8
#define flag_enable_digital_cpmu_fi_fp_vclamps 0x10
#define flag_enable_digital_cpmu_fi_fp_vmin 0x20
#define flag_enable_digital_cpmu_fi_fp_vmax 0x40
#define flag_enable_digital_cpmu_fi_fp_delay 0x80

/*
	For action_instrument_fp:	enable_digital_cpmu_fv_fp
*/

#define flag_enable_digital_cpmu_fv_fp_fv 0x1
#define flag_enable_digital_cpmu_fv_fp_vval 0x2
#define flag_enable_digital_cpmu_fv_fp_fvmax 0x4
#define flag_enable_digital_cpmu_fv_fp_irng 0x8
#define flag_enable_digital_cpmu_fv_fp_iclamps 0x10
#define flag_enable_digital_cpmu_fv_fp_imin 0x20
#define flag_enable_digital_cpmu_fv_fp_imax 0x40
#define flag_enable_digital_cpmu_fv_fp_vdelay 0x80

/*
	For action_instrument_fp:	measure_digital_cpmu_i_fp
*/

#define flag_measure_digital_cpmu_i_fp_current 0x1
#define flag_measure_digital_cpmu_i_fp_imax 0x2
#define flag_measure_digital_cpmu_i_fp_avg 0x4
#define flag_measure_digital_cpmu_i_fp_delay 0x8
#define flag_measure_digital_cpmu_i_fp_ser 0x10
#define flag_measure_digital_cpmu_i_fp_par 0x20
#define flag_measure_digital_cpmu_i_fp_gang 0x40
#define flag_measure_digital_cpmu_i_fp_dcl 0x80
#define flag_measure_digital_cpmu_i_fp_mbb 0x100
#define flag_measure_digital_cpmu_i_fp_bbm 0x200
#define flag_measure_digital_cpmu_i_fp_intof 0x400
#define flag_measure_digital_cpmu_i_fp_sintof 0x800
#define flag_measure_digital_cpmu_i_fp_pintof 0x1000
#define flag_measure_digital_cpmu_i_fp_gintof 0x2000
#define flag_measure_digital_cpmu_i_fp_lolim 0x4000
#define flag_measure_digital_cpmu_i_fp_hilim 0x8000
#define flag_measure_digital_cpmu_i_fp_dlog_msg 0x10000
#define flag_measure_digital_cpmu_i_fp_fintob 0x20000

/*
	For action_instrument_fp:	measure_digital_cpmu_ti_fp
*/

#define flag_measure_digital_cpmu_ti_fp_tcurrent 0x1
#define flag_measure_digital_cpmu_ti_fp_timax 0x2
#define flag_measure_digital_cpmu_ti_fp_tavg 0x4
#define flag_measure_digital_cpmu_ti_fp_tdelay 0x8
#define flag_measure_digital_cpmu_ti_fp_tser 0x10
#define flag_measure_digital_cpmu_ti_fp_tpar 0x20
#define flag_measure_digital_cpmu_ti_fp_tgang 0x40
#define flag_measure_digital_cpmu_ti_fp_tdcl 0x80
#define flag_measure_digital_cpmu_ti_fp_tmbb 0x100
#define flag_measure_digital_cpmu_ti_fp_tbbm 0x200
#define flag_measure_digital_cpmu_ti_fp_tiwithf 0x400
#define flag_measure_digital_cpmu_ti_fp_tfintob 0x800

/*
	For action_instrument_fp:	measure_digital_cpmu_v_fp
*/

#define flag_measure_digital_cpmu_v_fp_voltage 0x1
#define flag_measure_digital_cpmu_v_fp_vmax 0x2
#define flag_measure_digital_cpmu_v_fp_vavg 0x4
#define flag_measure_digital_cpmu_v_fp_vdelay 0x8
#define flag_measure_digital_cpmu_v_fp_vdcl 0x10
#define flag_measure_digital_cpmu_v_fp_vmbb 0x20
#define flag_measure_digital_cpmu_v_fp_vbbm 0x40
#define flag_measure_digital_cpmu_v_fp_vfintof 0x80
#define flag_measure_digital_cpmu_v_fp_vlolim 0x100
#define flag_measure_digital_cpmu_v_fp_vhilim 0x200
#define flag_measure_digital_cpmu_v_fp_vdlog_msg 0x400
#define flag_measure_digital_cpmu_v_fp_vfintob 0x800

/*
	For action_instrument_fp:	measure_digital_cpmu_tv_fp
*/

#define flag_measure_digital_cpmu_tv_fp_tvoltage 0x1
#define flag_measure_digital_cpmu_tv_fp_tvmax 0x2
#define flag_measure_digital_cpmu_tv_fp_tvavg 0x4
#define flag_measure_digital_cpmu_tv_fp_tvdelay 0x8
#define flag_measure_digital_cpmu_tv_fp_tvdcl 0x10
#define flag_measure_digital_cpmu_tv_fp_tvmbb 0x20
#define flag_measure_digital_cpmu_tv_fp_tvbbm 0x40
#define flag_measure_digital_cpmu_tv_fp_tvwithf 0x80
#define flag_measure_digital_cpmu_tv_fp_tvfintob 0x100

/*
	For action_instrument_fp:	read_digital_cpmu_fi_fp
*/

#define flag_read_digital_cpmu_fi_fp_fi 0x1
#define flag_read_digital_cpmu_fi_fp_ival 0x2
#define flag_read_digital_cpmu_fi_fp_fimax 0x4
#define flag_read_digital_cpmu_fi_fp_vrng 0x8
#define flag_read_digital_cpmu_fi_fp_vclamps 0x10
#define flag_read_digital_cpmu_fi_fp_vmin 0x20
#define flag_read_digital_cpmu_fi_fp_vmax 0x40
#define flag_read_digital_cpmu_fi_fp_state 0x80
#define flag_read_digital_cpmu_fi_fp_delay 0x100

/*
	For action_instrument_fp:	read_digital_cpmu_fv_fp
*/

#define flag_read_digital_cpmu_fv_fp_rfv 0x1
#define flag_read_digital_cpmu_fv_fp_rvval 0x2
#define flag_read_digital_cpmu_fv_fp_rfvmax 0x4
#define flag_read_digital_cpmu_fv_fp_rirng 0x8
#define flag_read_digital_cpmu_fv_fp_riclamps 0x10
#define flag_read_digital_cpmu_fv_fp_rimin 0x20
#define flag_read_digital_cpmu_fv_fp_rimax 0x40
#define flag_read_digital_cpmu_fv_fp_rvstate 0x80
#define flag_read_digital_cpmu_fv_fp_rvdelay 0x100

/*
	For action_instrument_fp:	set_digital_cpmu_fi_fp
*/

#define flag_set_digital_cpmu_fi_fp_fi 0x1
#define flag_set_digital_cpmu_fi_fp_ival 0x2
#define flag_set_digital_cpmu_fi_fp_fimax 0x4
#define flag_set_digital_cpmu_fi_fp_vrng 0x8
#define flag_set_digital_cpmu_fi_fp_vclamps 0x10
#define flag_set_digital_cpmu_fi_fp_vmin 0x20
#define flag_set_digital_cpmu_fi_fp_vmax 0x40
#define flag_set_digital_cpmu_fi_fp_delay 0x80

/*
	For action_instrument_fp:	set_digital_cpmu_fv_fp
*/

#define flag_set_digital_cpmu_fv_fp_fv 0x1
#define flag_set_digital_cpmu_fv_fp_vval 0x2
#define flag_set_digital_cpmu_fv_fp_fvmax 0x4
#define flag_set_digital_cpmu_fv_fp_irng 0x8
#define flag_set_digital_cpmu_fv_fp_iclamps 0x10
#define flag_set_digital_cpmu_fv_fp_imin 0x20
#define flag_set_digital_cpmu_fv_fp_imax 0x40
#define flag_set_digital_cpmu_fv_fp_vdelay 0x80


#endif

