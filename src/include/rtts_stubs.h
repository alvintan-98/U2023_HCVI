#ifndef RTTS_STUBS_H
#define RTTS_STUBS_H

/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    Copyright (C) LTX 1989.  All rights reserved.

    -------------------------------
    | include file:  rtts_stubs.h |
    -------------------------------

    Created:  Mark Deome,  Oct. 17, 1989   RTTS (run-time tester support)

    Purpose:  To supply calling stubs for RTTS statements.

    History:
	10/18/89 Added utility/register RTTSs.
	10/23/89 Added analog/dutp RTTSs.
	11/02/89 Added RPC compiler capability.
	3-13-90 .MED.	Added __cplusplus define with __STDC__ to get compiler checking.
	3-16-90 .MED.	Added if defined __STDC__ because __STDC__ is defined to be a 0 and not a 1.
 	11/03/92  vas   Revised ev_pin_mode() and ev_get_pin_mode()
	2/16/93   vas   Revised for multiple TPAs
	3/12/93   vas   Modified tr_levels(), tr_get_levels(), ev_voltage_pmu(), ev_get_voltage_pmu(),
	                  ev_get_cbits() and ev_set_cbits()
         4/5/93   vas   Revised merge control for tr_read_int()
	 6/1/93   vas   Revised ev_set_cbits() and ev_get_cbits()
	 6/2/93   vas   Reversed 'tch' and 'tcl' for "levels" RTTSs
	 6/7/93   vas   Replaced code insertion with external merge routines
	 7/8/93   vas   Added tr_current_ppmu(), tr_get_current_ppmu(), ev_measure_voltage_ppmu() and
	                  ev_test_voltage_ppmu()
        10/5/93   vas   Added ev_set_bid_array()
       11/18/93   tjl   Added parameter for averaging to ev_measure_voltage_adc(), ev_measure_voltage_pmu(),
                        ev_measure_current_pmu(), tr_measure_current_ps(), and tr_measure_current_ps_pattern().
        3/30/94   vas   Added tr_write_float_tpa() and tr_write_int_tpa()
        3/31/94   bs    Added tr_diag_write_raw_tpa()
	 4/7/94   vas   Added tr_block_write_tpa()
	 5/4/94   vas   Added tr_ResetKey()
	 8/5/94   vas   Added ev_TimeSearch_apps()
        9/28/94   vas   Added parameters for averaging and measure range to test PMU and test/measure PPMU RTTSs
       10/13/94   vas   Added measure range and averages parameters to ev_test_voltage_adc() by overloading
        5/10/95   vas   Added tester channel parameter to adc_measure()
        6/21/95   vas   Added ev_load_reg_block()
	7-23-97   vas   Deleted obsolete functional test RTTSs (SPR LTXtr12059)
	6-17-98   vas   Deleted obsolete ev_load_reg_block() (SPR LTXsj21499)
	3-09-99   glt   Added ev_PT_scan-pins to setup loading scan patterns.
        9-10-99   vas   Update TSW For Two Test Heads (SPR LTXun05291)
        5-03-00   vas   Revised ev_PT_load_flat() and ev_PT_mod_flat() for VX500 (SPR LTXun10606)
        5-22-00   vas   Revised ev_PT_get_flat() for VX500 (SPR LTXun10606)
       12-01-00   jcp   Revised ev_PT_get_flat() for VX500 (SPR LTXun14655)

   +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

#ifndef TR_TYPEDEFS
#include "tr_typedefs.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* **************************************************************************** */
/*   PRIMITIVES DIRECTORY                                                       */
/* *******************************************************************************
   Routine: tr_write_float()
   Purpose: Direct write access to registers via a float variable/constant.
   Parameters:
	int32 register_name;		* index into reg_names enum
	int32 instance;			* pin_group, dps #, slot, etc.
	tr_float_t float_value;		* value to be written into register
	int32 security_code;		* code for access to protected registers
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_write_f,write_float_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_write_float(int32 register_name, int32 instance, tr_float_t float_value, int32 security_code);
#else
void tr_write_float();
#endif

/* *******************************************************************************
   Routine: tr_write_float_sim()
   Purpose: Direct write access to registers via a float variable/constant for simulate mode readback.
   Parameters:
	int32 reg_name;			* index into reg_names enum
	int32 pins;			* pin_group, dps #, slot, etc.
	tr_float_t value;		* value to be written into register
	int32 range;			* hardware range
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_write_f_sim,write_float_sim_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_write_float_sim (int32 reg_name, int32 pins, tr_float_t value, int32 range);
#else
void tr_write_float_sim();
#endif

/* *******************************************************************************
   Routine: tr_write_float_tpa()
   Purpose: Direct write access to selected TPA registers via a float variable/constant.
   Parameters:
        tr_tpa_number tpa_num;          * bit mapped TPA number(s)
	int32 register_name;		* index into reg_names enum
	int32 instance;			* pin_group, dps #, slot, etc.
	tr_float_t float_value;		* value to be written into register
	int32 security_code;		* code for access to protected registers
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_write_f_tpa,write_float_tpa_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_write_float_tpa(tr_tpa_number tpa_num, int32 register_name, int32 instance, tr_float_t float_value, int32 security_code);
#else
void tr_write_float_tpa();
#endif

/* *******************************************************************************
   Routine: tr_write_int()
   Purpose: Direct write access to registers via a integer variable/constant.
   Parameters:
	int32 register_name;		* index into reg_names enum
	int32 instance;			* pin_group, dps #, slot, etc.
	int32 int_value;		* value to be written into register
	int32 security_code;		* code for access to protected registers
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_write_i,write_int_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_write_int(int32 register_name, int32 instance, int32 int_value, int32 security_code);
#else
void tr_write_int();
#endif

/* *******************************************************************************
   Routine: tr_write_int_sim()
   Purpose: Direct write access to registers via a integer variable/constant for simulate mode read.
   Parameters:
	int32 reg_name;			* index into reg_names enum
	int32 pins;			* pin_group, dps #, slot, etc.
	int32 value;			* value to be written into register
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_write_i_sim,write_int_sim_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_write_int_sim (int32 reg_name, int32 pins, int32 value);
#else
void tr_write_int_sim();
#endif

/* *******************************************************************************
   Routine: tr_write_int_tpa()
   Purpose: Direct write access to selected TPA registers via an integer variable/constant.
   Parameters:
        tr_tpa_number tpa_num;          * bit mapped TPA number(s)
	int32 register_name;		* index into reg_names enum
	int32 instance;			* pin_group, dps #, slot, etc.
	int32 int_value;		* value to be written into register
	int32 security_code;		* code for access to protected registers
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_write_i_tpa,write_int_tpa_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_write_int_tpa(tr_tpa_number tpa_num,int32 register_name, int32 instance, int32 int_value, int32 security_code);
#else
void tr_write_int_tpa();
#endif

/* *******************************************************************************
   Routine: tr_read_float()
   Purpose: Direct read access to registers into a float variable.
   Parameters:
	tr_tpa_number tpa_number;	* which absolute TPA to read from
	int32 register_name;		* index into reg_names enum
	int32 instance;			* pin_group, dps #, slot, etc.
   Returned:
	tr_float_t value;		* return read value
		TR_NO_FLOAT		* no pins in pin_group on this TPA
		TR_MULTIPLE_FLOAT	* different values in pin_group read
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_read_f,read_float_struct,single_float_struct,MERGE_COMPARE,NO_MERGE,ALL)
tr_float_t tr_read_float(tr_tpa_number tpa_number, int32 register_name, int32 instance);
#else
tr_float_t tr_read_float();
#endif

/* *******************************************************************************
   Routine: tr_read_int()
   Purpose: Direct read access to registers into a integer variable.
   Parameters:
	tr_tpa_number tpa_number;	* which absolute TPA to read from
	int32 register_name;		* index into reg_names enum
	int32 instance;			* pin_group, dps #, slot, etc.
	int32 *error_flag;		* pointer to returned error flag or NULL
   Returned:
	int32 value;			* return read value
	int32 error_flag (via error_flag pointer)
		NULL			* no errors
		TR_NO_INT		* no pins in pin_group on this TPA
		TR_MULTIPLE_INT		* different values in pin_group read
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_read_i,read_int_struct,read_int_ret_struct,EXTERNAL,EXTERNAL,ALL)
int32 tr_read_int(tr_tpa_number tpa_number, int32 register_name, int32 instance, int32 *error_flag);
#else
int32 tr_read_int();
#endif

/* *******************************************************************************
   Routine: tr_system_reset()
   Purpose: System reset routine.
   Parameters:
	int32 resource;			* bit settings for resource to reset (see rtls_bit_codes.h).
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_sys_rst,sys_reset,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_system_reset(int32 resource);
#else
void tr_system_reset();
#endif

/* *******************************************************************************
   Routine: tr_ResetKey()
   Purpose: Special reset routine.
   Parameters:
	int32 control;			*  reset control
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_tr_resetkey,resetkey_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_ResetKey(int32 control);
#else
void tr_ResetKey();
#endif

/* *******************************************************************************
   Routine: ev_tpa_sync()
   Purpose: Sync tpa to event in async stream.
   Parameters:
	int32 events;			* bit settings for events to sync to (see rtls_bit_codes.h).
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_tpa_sync,tpa_sync_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_tpa_sync(int32 events);
#else
void ev_tpa_sync();
#endif

/* *******************************************************************************
   Routine: tr_block_write()
   Purpose: Write a block of registers by register name.
   Parameters:
	void *buffer;			* pointer to buffer of register, instance, data.
	int32 elements;			* number of elements in buffer.
	int32 security_code;		* code for access to protected registers
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_blk_wr,blk_write,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_block_write(void *buffer, tr_send_block_size elements, int32 security_code);
#else
void tr_block_write();
#endif

/* *******************************************************************************
   Routine: tr_block_write_tpa()
   Purpose: Write a block of registers by register name to selected TPA.
   Parameters:
        tr_tpa_number tpa_num;          * bit mapped TPA number(s)
	void *buffer;			* pointer to buffer of register, instance, data.
	int32 elements;			* number of elements in buffer.
	int32 security_code;		* code for access to protected registers
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_blk_wr_tpa,blk_write_tpa,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_block_write_tpa(tr_tpa_number tpa, void *buffer, tr_send_block_size elements, int32 security_code);
#else
void tr_block_write_tpa();
#endif


/* **************************************************************************** */
/*   LEVELS/LEVELS DIRECTORY                                                    */
/* *******************************************************************************
   Routine: tr_levels()
   Purpose: To setup pin levels in 3GL statements.
   ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_lvls,tr_levels_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_levels(int32 pin_def, tr_float_t vil, tr_float_t vih, tr_float_t vol, tr_float_t voh, tr_float_t ioh, tr_float_t ioh_range, tr_float_t iol, tr_float_t iol_range, tr_float_t vref, tr_float_t tcl, tr_float_t tch);
#else
void tr_levels();
#endif

/* *******************************************************************************
   Routine: tr_get_levels()
   Purpose: To read-back pin levels in programmed form.
   ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_g_lvls,tr_get_levels_struct,tr_levels_struct,MERGE_AND,MERGE_COMPARE,ALL)
int32 tr_get_levels(tr_tpa_number tpa, int32 pin_def, tr_float_t *vil, tr_float_t *vih, tr_float_t *vol, tr_float_t *voh, tr_float_t *ioh, tr_float_t *ioh_range, tr_float_t *iol, tr_float_t *iol_range, tr_float_t *vref, tr_float_t *tcl, tr_float_t *tch);
#else
int32 tr_get_levels();
#endif

/* **************************************************************************** */
/*   LEVELS/DPS DIRECTORY                                                      */
/* *******************************************************************************
   Routine: tr_voltage_ps()
   Purpose: To manage force operations of the DUTP assembly.
   Parameters:
        int32 dps_def;			* power supply name/value/group
        tr_float_t voltage;		* voltage, +/- 10 volts or TR_NO_FLOAT
        tr_float_t m_range;		* nominal current range, +/- 20 amps or TR_NO_FLOAT
        tr_float_t i_clamp;		* current limit, +/- 20 amps or TR_NO_FLOAT
        int32 unit_c;			* power supply relay control ie. REMOVE=0, APPLY=1 or TR_NO_INT
        tr_float_t delay;		* user programmable time delay or TR_NO_FLOAT
        int32 mode;			* parallel power supply inter-connection or TR_NO_INT
					* mode=0=SINGLE_5AMP supply, =1=DUAL_10AMP, =2=QUAD_20AMP
        tr_float_t cap_load;		* DUT and load-board capacitance or TR_NO_FLOAT
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_v_ps,voltage_ps_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_voltage_ps(int32 dps_def, tr_float_t voltage, tr_float_t m_range, tr_float_t i_clamp, int32 unit_c, tr_float_t delay);

#else
void tr_voltage_ps();
#endif

/* *******************************************************************************
   Routine: tr_get_voltage_ps()
   Purpose: To manage read back the force operations of the DUTP assembly.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
        int32 dps_def;			* power supply name/value/group
        tr_float_t *voltage;		* pointer to voltage variable or NULL
        tr_float_t *m_range;		* pointer to current range variable or NULL
        tr_float_t *i_clamp;		* pointer to current limit variable or NULL
        int32 *unit_c;			* pointer to relay control variable or NULL
        tr_float_t *delay;		* pointer to user time delay variable or NULL
        int32 *mode;			* pointer to parallel inter-connection variable or NULL
        tr_float_t *cap_load;		* pointer to DUT capacitance variable or NULL
   Returned:
	Integrity result - 0 for everything the same and 1 for multiple defines.
	see tr_voltage_ps statement for values returned in pointers.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_get_v_ps,get_voltage_ps_struct,voltage_ps_struct,MERGE_AND,MERGE_COMPARE,ALL)
int32 tr_get_voltage_ps(tr_tpa_number tpa_number, int32 dps_def, tr_float_t *voltage, tr_float_t *m_range, tr_float_t *i_clamp, int32 *unit_c, tr_float_t *delay);

#else
int32 tr_get_voltage_ps();
#endif

/* *******************************************************************************
   Routine: tr_measure_current_ps()
   Purpose: To measure the current sourced by the DUTP into the DUT.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
        int32 dps_def;			* power supply name/value/group
        tr_float_t m_range;		* nominal current range, +/- 20 amps, TR_NO_FLOAT, TR_AUTO_RANGE
        tr_float_t delay;		* user programmable time delay, TR_NO_FLOAT, TR_AUTO_RANGE
        int32 averages;                 * number of averages
   Returned:
	value measured.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_measi_ps,measure_curr_ps_struct,single_float_struct,MERGE_ADD,NO_MERGE,ALL)
tr_float_t tr_measure_current_ps(tr_tpa_number tpa_number, int32 dps_def, tr_float_t m_range, tr_float_t delay, int32 averages);

#else
tr_float_t tr_measure_current_ps();
#endif

/* *******************************************************************************
   Routine: tr_measure_current_ps_pattern()
   Purpose: To measure the current sourced by the DUTP into the DUT during pattern strobe.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
        int32 dps_def;			* power supply name/value/group
        int32 averages;                 * number of averages
   Returned:
	value measured.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_measi_psp,measure_curr_psp_struct,single_float_struct,MERGE_ADD,NO_MERGE,ALL)
tr_float_t tr_measure_current_ps_pattern(tr_tpa_number tpa_number, int32 dps_def, int32 averages);

#else
tr_float_t tr_measure_current_ps_pattern();
#endif


/* ***************************************************************************** */
/* ***************************************************************************** */
/*   LEVELS/PPMU DIRECTORY                                                        */
/* *******************************************************************************
   Routine: ev_voltage_ppmu().
   Purpose: To manage force voltage operations of the PAPR assembly.
   Parameters:
        int32 pin_def;			* pin_group / pin number of PAPR
        tr_float_t value;		* force voltage or TR_NO_FLOAT
        tr_float_t m_range;		* measure current range or TR_NO_FLOAT
        int32 unit_c;			* PPMU relay control ie. REMOVE=0, APPLY=1
        tr_float_t delay;		* user programmable time delay or TR_NO_FLOAT
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_v_ppmu,voltage_ppmu_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_voltage_ppmu(int32 pin_def, tr_float_t value, tr_float_t i_range, int32 unit_c, tr_float_t delay);

#else
void ev_voltage_ppmu();
#endif

/* *******************************************************************************
   Routine: ev_get_voltage_ppmu()
   Purpose: To manage read back the force operations of the PAPR assembly.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
        int32 pin_def;			* pin_group / pin number of PAPR
        tr_float_t *value;		* pointer to voltage variable or NULL
        tr_float_t *i_range;		* pointer to current range variable or NULL
        int32      *unit_c;		* pointer to relay control variable or NULL
        tr_float_t *delay;		* pointer to user time delay variable or NULL
   Returned:
	Integrity result - 0 for everything the same and 1 for multiple defines.
	see ev_voltage_ppmu statement for values returned in pointers.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_get_v_ppmu,get_voltage_ppmu_struct,voltage_ppmu_struct,MERGE_AND,MERGE_COMPARE,ALL)
int32 ev_get_voltage_ppmu(tr_tpa_number tpa_number, int32 pin_def, tr_float_t *value, tr_float_t *i_range, int32 *unit_c, tr_float_t *delay);

#else
int32 ev_get_voltage_ppmu();
#endif

/* *******************************************************************************
   Routine: ev_measure_current_ppmu()
   Purpose: To measure the current sourced by the Pico Ammeter into the DUT.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
	int32 pin_number;		* pin_number to measure.
        tr_float_t i_range;		* measure current range, TR_NO_FLOAT, TR_AUTO_RANGE.
	int32 averages;                 * number of measurements to average for result.
        tr_float_t delay;		* user time delay or TR_NO_FLOAT
   Returned:
	value measured.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_measi_ppmu,measure_curr_ppmu_struct,single_float_struct,MERGE_ADD,NO_MERGE,ALL)
tr_float_t ev_measure_current_ppmu(tr_tpa_number tpa_number, int32 pin_number, tr_float_t i_range, int32 averages, tr_float_t delay);

#else
tr_float_t ev_measure_current_ppmu();
#endif

/* *******************************************************************************
   Routine: ev_test_current_ppmu()
   Purpose: To test the current sourced by the Pico Ammeter into the DUT.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
	int32 pin_def;			* pin_number or pin_group of VI.
        tr_float_t low_limit;		* lower limit to test.
        tr_float_t high_limit;		* upper limit to test.
        tr_float_t i_range;		* measure current range, TR_NO_FLOAT, TR_AUTO_RANGE.
	int32 averages;                 * number of measurements to average for result.
        tr_float_t delay;		* user time delay or TR_NO_FLOAT
        int32      unit_c;		* relay control
   Returned:
	TRUE or FALSE status.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_testi_ppmu,test_curr_ppmu_struct,single_int_struct,MERGE_AND,NO_MERGE,ALL)
int32 ev_test_current_ppmu(tr_tpa_number tpa_number, int32 pin_def, tr_float_t low_limit, tr_float_t high_limit, tr_float_t i_range, int32 averages, tr_float_t delay, int32 unit_c);

#else
int32 ev_test_current_ppmu();
#endif

/* *******************************************************************************
   Routine: tr_current_ppmu().
   Purpose: To manage force current operations of the FSU.
   Parameters:
        int32 pin_def;			* pin_group / pin number
        tr_float_t value;		* force current or TR_NO_FLOAT
        tr_float_t m_range;		* measure voltage range or TR_NO_FLOAT
        tr_float_t v_clamp_lo;		* lower voltage limit or TR_NO_FLOAT
        tr_float_t v_clamp_hi;		* upper voltage limit or TR_NO_FLOAT
        int32 unit_c;			* PMU relay control ie. REMOVE=0, APPLY=1
        tr_float_t delay;		* user programmable time delay or TR_NO_FLOAT
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_i_ppmu,current_ppmu_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_current_ppmu(int32 pin_def, tr_float_t value, tr_float_t m_range, tr_float_t v_clamp_lo, tr_float_t v_clamp_hi, int32 unit_c, tr_float_t delay);

#else
void tr_current_ppmu();
#endif

/* *******************************************************************************
   Routine: tr_get_current_ppmu()
   Purpose: To manage read back the force operations of the FSU.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
        int32 pin_def;			* pin_group / pin number
        tr_float_t *value;		* pointer to current variable or NULL
        tr_float_t *m_range;		* pointer to voltage range variable or NULL
        tr_float_t *v_clamp_lo;		* pointer to lower voltage limit or NULL
        tr_float_t *v_clamp_hi;		* pointer to upper voltage limit or NULL
        int32      *unit_c;		* pointer to relay control variable or NULL
        tr_float_t *delay;		* pointer to user time delay variable or NULL
   Returned:
	Integrity result - 0 for everything the same and 1 for multiple defines.
	see ev_current_ppmu statement for values returned in pointers.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_get_i_ppmu,get_current_ppmu_struct,current_ppmu_struct,MERGE_AND,MERGE_COMPARE,ALL)
int32 tr_get_current_ppmu(tr_tpa_number tpa_number, int32 pin_def, tr_float_t *value, tr_float_t *m_range, tr_float_t *v_clamp_lo, tr_float_t *v_clamp_hi, int32 *unit_c, tr_float_t *delay);

#else
int32 tr_get_current_ppmu();
#endif

/* *******************************************************************************
   Routine: ev_measure_voltage_ppmu()
   Purpose: To measure the voltage sourced by the FSU at the DUT.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
	int32 pin_number;		* pin_number to measure.
        tr_float_t m_range;		* measure voltage range, TR_NO_FLOAT, TR_AUTO_RANGE.
	int32 averages;                 * number of measurements to average for result.
        tr_float_t delay;		* user programmable time delay or TR_NO_FLOAT
   Returned:
	value measured.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_measv_ppmu,measure_volt_ppmu_struct,single_float_struct,NO_MERGE,NO_MERGE,ALL)
tr_float_t ev_measure_voltage_ppmu(tr_tpa_number tpa_number, int32 pin_number, tr_float_t m_range, int32 averages, tr_float_t delay);

#else
tr_float_t ev_measure_voltage_ppmu();
#endif

/* *******************************************************************************
   Routine: ev_test_voltage_ppmu()
   Purpose: To test the voltage sourced by the FSU at the DUT.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
	int32 pin_def;			* pin_number or pin_group of VI.
        tr_float_t low_limit;		* lower limit to test.
        tr_float_t high_limit;		* upper limit to test.
        tr_float_t m_range;		* measure voltage range, TR_NO_FLOAT, TR_AUTO_RANGE.
 	int32 averages;                 * number of measurements to average for result.
        tr_float_t delay;		* user programmable time delay or TR_NO_FLOAT
   Returned:
	TRUE or FALSE status.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_testv_ppmu,test_volt_ppmu_struct,single_int_struct,MERGE_AND,NO_MERGE,ALL)
int32 ev_test_voltage_ppmu(tr_tpa_number tpa_number, int32 pin_def, tr_float_t low_limit, tr_float_t high_limit, tr_float_t m_range, int32 averages, tr_float_t delay);

#else
int32 ev_test_voltage_ppmu();
#endif

/* **************************************************************************** */
/* **************************************************************************** */
/*   PIN/PIN GROUP DIRECTORY                                                    */
/* **************************************************************************** */

/*********************************************************************************
   Routine: tr_grp_alloc()
   Purpose: Allocate a pin group number and initiallize the pin group.
   Parameters:
	tr_tpa_number  tpa_number;	* tpa number.
	int32 grp_number;		* group number to allocate.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_grp_al,grp_alloc_struct,grp_alloc_rtn_struct,NO_MERGE,NO_MERGE,ALL)
int32 tr_grp_alloc(tr_tpa_number tpa_number, int32 grp_number);
#else
int32 tr_grp_alloc();
#endif

/*********************************************************************************
   Routine: tr_grp_change()
   Purpose: Change an item in the pin list.
   Parameters:
	tr_tpa_number  tpa_number;	* tpa number.
	int32 grp_index;		* group number of the list to change.
	int32 index;			* item number to change.
	int32 pin_number;		* number to change item to .
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_grp_ch,grp_change_struct,grp_change_rtn_struct,NO_MERGE,NO_MERGE,ALL)
int32 tr_grp_change(tr_tpa_number tpa_number, int32 grp_index, int32 index, int32 pin_number);
#else
int32 tr_grp_change();
#endif


/*********************************************************************************
   Routine: tr_grp_change_list()
   Purpose: Change an entire list for a pin group.
   Parameters:
	int32 tpa_number;		* tpa number.
	int32 grp_index;		* group number of the list to change.
	int32 *item;			* item list to change to.
	int32 size;			* number to items in the new list.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_grp_chl,grp_ch_list_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_grp_change_list(int32 tpa, int32 grp_index, tr_int_array item, tr_send_block_size size);
#else
void tr_grp_change_list();
#endif

/*********************************************************************************
   Routine: tr_grp_dealloc()
   Purpose: Deallocate a pin group number and free its memory.
   Parameters:
	tr_tpa_number  tpa_number;	* tpa number.
	int32 grp_number;		* group number to deallocate.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_grp_deal,grp_dealloc_struct,grp_dealloc_rtn_struct,NO_MERGE,NO_MERGE,ALL)
int32 tr_grp_dealloc(tr_tpa_number tpa_number, int32 grp_number);
#else
int32 tr_grp_dealloc();
#endif


/*********************************************************************************
   Routine: tr_pin_map()
   Purpose: Map a set of pins to a set of channels.
   Parameters:
	int32 SiteNumber		* site number of this pin map
	int32 *pin_num;			* array of pin numbers to map
	int32 p_size;			* size of the channel number.
	int32 *channel;			* array of channel number to map to.
	int32 c_size;			* size of the channel number.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_pin_map,pin_map_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_pin_map(int32 SiteNumber, tr_int_array pin_num, tr_send_block_size p_size, tr_int_array channel, tr_send_block_size c_size);
#else
void tr_pin_map();
#endif

/*********************************************************************************
   Routine: ev_load_pin_types()
   Purpose: Load pin to pin_type configuration.
   Parameters:
	tr_int_array pins		* array of pins for operation.
	tr_send_block_size p_size	* size of the pin array.
	tr_int_array keys;		* array of pin_type numbers.
	tr_send_block_size size;	* size of the array.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_ld_pt,ld_pt_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_load_pin_types(tr_int_array pins, tr_send_block_size p_size, tr_int_array keys, tr_send_block_size size);
#else
void ev_load_pin_types();
#endif

/*********************************************************************************
   Routine: ev_pin_mode()
   Purpose: set the low speed control for pins
   Parameters:
	int32 pin_def;			* pin_number or pin_group
 	int32 drive_format_efm          * EFM drive format
	int32 drive_mode		* new driver mode
	int32 strobe_mode		* new strobe mode
	int32 load_mode			* new load mode
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_pin_mode,pin_mode_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_pin_mode(int32 pin_def, int32 drive_format, int32 driver_mode, int32 strobe_mode, int32 load_mode);
#else
void ev_pin_mode();
#endif

/*********************************************************************************
   Routine: ev_get_pin_mode()
   Purpose: Obtain pin_mode from TPA.
   Parameters:
	int32 pin_def;			* pin_number or pin_group
 	int32 *drive_format             * pointer to EFM drive format
	int32 *drive_mode		* pointer to drive mode
	int32 *strobe_mode		* pointer to strobe mode
	int32 *load_mode		* pointer to load mode
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_get_pm,get_pin_mode_struct,get_pin_mode_ret_struct,NO_MERGE,NO_MERGE,ALL)
int32 ev_get_pin_mode(tr_tpa_number tpa, int32 pin_def, int32 *drive_format, int32 *driver_mode, int32 *strobe_mode, int32 *load_mode);
#else
int32 ev_get_pin_mode();
#endif

/* **************************************************************************** */
/*   UTILITY DIRECTORY                                                          */
/* **************************************************************************** */

/*********************************************************************************
   Routine: ev_set_bid_array()
   Purpose: Load an array of board IDs that define the tester hardware config for the TPA.
   Parameters:
	tr_tpa_number  tpa_number;	* tpa number.
	int32 test_heads                * number of test heads in system
	void *bid_array;		* pointer to buffer for bid array.
	tr_send_block_size size;	* size of buffer.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_set_bid_array,set_bid_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_set_bid_array(tr_tpa_number tpa_number, int32 test_heads, void *bid_array, tr_send_block_size w_size);
#else
void ev_set_bid_array();
#endif

/*********************************************************************************
   Routine: evR_get_board_ids()
   Purpose: Obtain board ids from tester registers.
   Parameters:
	tr_tpa_number  tpa_number;	* tpa number.
 	int32 mode;			* control mode.
	void *bid_array;		* pointer to buffer for bid array.
	tr_read_block_size size;	* size of buffer.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_g_bid,get_bid_struct,read_bid_struct,NO_MERGE,NO_MERGE,ALL)
int32 ev_get_board_ids(tr_tpa_number tpa_number, int32 mode, void *bid_array, tr_read_block_size r_size);
#else
int32 ev_get_board_ids();
#endif

/*********************************************************************************
   Routine: ev_initialize_tester()
   Purpose: Tester power control and register initialization routine.
   Parameters:
	tr_tpa_number  tpa_number;	* tpa number.
 	int32 crate;			* crates to initialize.
	int32 mode;			* initialization mode.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_init_t,init_tester_struct,init_return_struct,NO_MERGE,NO_MERGE,ALL)
int32 ev_initialize_tester(tr_tpa_number tpa_number, int32 crate, int32 init_control);
#else
int32 ev_initialize_tester();
#endif

/*********************************************************************************
   Routine: tr_tester_start()
   Purpose: Test start routine to establish user's known state.
   Parameters:
	int32 state;			* connect / disconnect state.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_t_start,dummy_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_tester_start(int32 state);
#else
void tr_tester_start();
#endif

/*********************************************************************************
   Routine: ev_load_tpa_config()
   Purpose: Load user's config to TPA's dynamic config array.
   Parameters:
	int32 mode;			* config load mode - user or physical
 	void *config;			* user's config structure.
	tr_send_block_size size;	* size in bytes of structure.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_tpa_cf,tpa_config_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_load_tpa_config(int32 mode, void *config, tr_send_block_size size);
#else
void ev_load_tpa_config();
#endif

/*********************************************************************************
   Routine: tr_load_sys_type()
   Purpose: Load system type into TPA simulator
   Parameters:
 	int32 sys_index;		* index into evS_systems array.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_ld_sys_t,load_sys_type_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_load_sys_type(int32 sys_index);
#else
void tr_load_sys_type();
#endif

/* **************************************************************************** */
/*   MISC DIRECTORY                                                             */
/* **************************************************************************** */

/*********************************************************************************
   Routine: tr_connect()
   Purpose: relay connection driver.
   Parameters:
 	int32 pin_def;			* pins to make connection on.
	int32 relay_cntl;		* relay connection selection.
	tr_float_t delay;		* delay after connection.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_conn,conn_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_connect(int32 pin_def, int32 relay_cntl, tr_float_t delay);
#else
void tr_connect();
#endif

/*********************************************************************************
   Routine: tr_disconnect()
   Purpose: relay disconnection driver.
   Parameters:
 	int32 pin_def;			* pins to make disconnection on.
	int32 relay_cntl;		* relay disconnection selection.
	tr_float_t delay;		* delay after disconnection.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_disconn,conn_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_disconnect(int32 pin_def, int32 relay_cntl, tr_float_t delay);
#else
void tr_disconnect();
#endif

/*********************************************************************************
   Routine: tr_get_connect()
   Purpose: relay connection readback.
   Parameters:
        tr_tpa_number tpa;		* tpa number.
 	int32 pin_def;			* pins to make disconnection on.
	int32 *relay_cntl;		* relay disconnection selection.
	tr_float_t *delay;		* delay after disconnection.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_getconn,get_conn_struct,conn_struct,MERGE_AND,MERGE_COMPARE,ALL)
int32 tr_get_connect(tr_tpa_number tpa, int32 pin_def, int32 *relay_cntl, tr_float_t *delay);
#else
int32 tr_get_connect();
#endif

/*********************************************************************************
   Routine: ev_set_cbits()
   Purpose: set the cbits on the load-board.
   Parameters:
 	int32 pin_def;			* cbit pins
	int32 bit_pattern;		* cbit bit pattern.
	int32 *bit_pattern_array;	* cbit bit pattern array pointer.
	int32 cbit_size;	        * cbit bit pattern array size.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_set_cbits,set_cbit_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_set_cbits(int32 pin_def, int32 bit_pattern, tr_int_array bit_pattern_array, tr_send_block_size cbit_size);
#else
void ev_set_cbits();
#endif

/*********************************************************************************
   Routine: ev_get_cbits()
   Purpose: cbits readback.
   Parameters:
        tr_tpa_number tpa;	        * tpa number.
 	int32 pin_def;			* cbit pins
	int32 *bit_pattern_array;	* cbit bit pattern array pointer.
	int32 cbit_size;	        * cbit bit pattern array size.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_get_cbits,get_cbit_struct,get_cbit_ret_struct,MERGE_OR,MERGE_OR,ALL)
int32 ev_get_cbits(tr_tpa_number tpa, int32 pin_def, tr_int_array bit_pattern_array, tr_read_block_size cbit_size);
#else
int32 ev_get_cbits();
#endif

/* ***************************************************************************** */
/* LOGIC_WF/3GL DIRECTORY							 */
/* ***************************************************************************** */


/*********************************************************************************
   Routine: tr_get_set_pins()
   Purpose: readback of pin low speed state driver.
   Parameters:
 	int32 pin_def;			* pins to make state on.
	int32 state;			* pin state enumeration.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_gsetp,gsetp_struct,setp_struct,MERGE_AND,MERGE_COMPARE,ALL)
int32 tr_get_set_pins(tr_tpa_number tpa, int32 pin_def, int32 *state);
#else
int32 tr_get_set_pins();
#endif

/*********************************************************************************
   Routine: ev_markers()
   Purpose: diagnostic marker driver
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_markers,mrkrs_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_markers(int32 pin_def, int32 tset, tr_float_t dt1_val, tr_float_t dt2_val, tr_float_t dt3_val, tr_float_t dt4_val, tr_float_t ct1_val, tr_float_t ct2_val);
#else
void ev_markers();
#endif

/*********************************************************************************
   Routine: ev_TimeSearch_apps()
   Purpose: apps time search
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_TimeSearch_apps,ev_TimeSearchStruct,ev_TimeSearchStruct_Ret,NO_MERGE,NO_MERGE,ALL)
tr_float_t ev_TimeSearch_apps(tr_tpa_number tpa, int32 pin_def, int32 marker,int32 timeset, int32 search_type, tr_float_t start_value, tr_float_t stop_value, tr_float_t res1, tr_float_t res2, int32 *status);
#else
float ev_TimeSearch_apps();
#endif

/*********************************************************************************
   Routine: ev_get_markers()
   Purpose: diagnostic marker driver readback
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_get_markers,get_mrkrs_struct,mrkrs_struct,NO_MERGE,NO_MERGE,ALL)
int32 ev_get_markers(tr_tpa_number tpa, int32 pin_def, int32 tset, tr_float_t *dt1_val, tr_float_t *dt2_val, tr_float_t *dt3_val, tr_float_t *dt4_val, tr_float_t *ct1_val, tr_float_t *ct2_val);
#else
int32 ev_get_markers();
#endif

/* ***************************************************************************** */
/* LEVELS/ADC DIRECTORY							         */
/* ***************************************************************************** */
#ifdef TPA
/*********************************************************************************
   Routine: adc_measure()
   Purpose: global adc measurement routine.
   Parameters:
        int32 samples;			* sample count (for averaging).
 	int32 amdif_value;		* value to set AMDIF to.
	tr_float_t delay;		* delay before measurement.
	int32 channel;                  * tester channel (used for D50 ADCU selection)
******************************************************************************* */
#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
tr_float_t adc_measure(int32 samples, int32 amdif_value, tr_float_t delay, int32 channel);
#else
tr_float_t adc_measure();
#endif
#endif /* TPA */

/* *******************************************************************************
   Routine: ev_measure_voltage_adc()
   Purpose: To measure the voltage sourced by the DUT into the VI.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
	int32 pin_def;			* pin_number or pin_group of VI.
        tr_float_t v_range;		* measure voltage range, TR_NO_FLOAT, TR_AUTO_RANGE.
        tr_float_t delay;		* user programmable time delay or TR_NO_FLOAT.
	int32 state;			* control state - APPLY, REMOVE, RELAY_SEQUENCE, or TR_NO_INT.
        int32 averages;                 * number of averages
   Returned:
	value measured.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_measv_adc,measure_volt_adc_struct,single_float_struct,NO_MERGE,NO_MERGE,ALL)
tr_float_t ev_measure_voltage_adc(tr_tpa_number tpa_number, int32 pin_def, tr_float_t v_range, tr_float_t delay, int32 state, int32 averages);

#else
tr_float_t ev_measure_voltage_adc();
#endif

/* *******************************************************************************
   Routine: ev_test_voltage_adc()
   Purpose: To test the voltage sourced by the DUT into the VI.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
	int32 pin_def;			* pin_number or pin_group of VI.
        tr_float_t low_limit;		* test limit low or TR_NO_FLOAT.
        tr_float_t high_limit;		* test limit high or TR_NO_FLOAT.
        tr_float_t v_range;		* measure voltage range, TR_NO_FLOAT, TR_AUTO_RANGE.
        tr_float_t delay;		* user programmable time delay or TR_NO_FLOAT.
	int32 state;			* control state - APPLY, REMOVE, RELAY_SEQUENCE, or TR_NO_INT.
        int32 averages;                 * number of averages
   Returned:
	value measured.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_testv_adc,test_volt_adc_struct,single_int_struct,MERGE_AND,MERGE_COMPARE,ALL)
int32 ev_test_voltage_adc(tr_tpa_number tpa_number, int32 pin_def, tr_float_t low_limit, tr_float_t high_limit, tr_float_t v_range, tr_float_t delay, int32 state, int32 averages);

#else
int32 ev_test_voltage_adc();
#endif

/* ***************************************************************************** */
/* AC DIRECTORY							                 */
/* ***************************************************************************** */

/* *******************************************************************************
   Routine: tr_test_pins()
   Purpose: To test the low speed comparator state of the pins.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
	int32 pin_def;			* pin_number or pin_group of VI.
	int32 state;			* control state - LS_LOW, LS_HIGH, LS_FLOAT, or LS_VALID_LEVEL.
   Returned:
	TRUE if passed, FALSE if failed.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_test_pins,test_pins_struct,single_int_struct,MERGE_AND,MERGE_COMPARE,ALL)
int32 tr_test_pins(tr_tpa_number tpa_number, int32 pin_def, int32 state);

#else
int32 tr_test_pins();
#endif

/* *******************************************************************************
   Routine: ev_test_pins_seq()
   Purpose: To test sequentially the low speed comparator state of the pins.
   Parameters:
        tr_tpa_number tpa_number;	* Physical TPA number to perform operation on
	int32 pin_def;			* pin_number or pin_group of VI.
	int32 set_state;			* control state - LS_LOW, LS_HIGH, LS_OFF.
	int32 test_state;			* control state - LS_LOW, LS_HIGH, LS_FLOAT, or LS_VALID_LEVEL.
   Returned:
	TRUE if passed, FALSE if failed.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_test_pins_seq,test_pins_seq_struct,single_int_struct,MERGE_AND,MERGE_COMPARE,ALL)
#else
#endif

/* *******************************************************************************
   Routine: ev_get_error_log()
   Purpose: To collect functional pattern error log information.
   Parameters:
   Returned:
	TRUE if passed, FALSE if failed.
******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_get_errlog,get_errl_struct,get_errl_read_struct,NO_MERGE,NO_MERGE,ALL)
int32 ev_get_error_log (tr_tpa_number tpa, int32 pgid, int32 start, int32 stop, tr_int_array rec_sizes, tr_read_block_size s_size, tr_int_array info, tr_read_block_size r_size);

#else
int32 ev_get_error_log();
#endif



/* ***************************************************************************** */

/* ***************************************************************************** */
/* PATTERN/MANAGEMENT DIRECTORY */
/* ***************************************************************************** */

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_pt_alloc,pt_alloc_struct,single_int_struct,EXTERNAL,EXTERNAL,ALL)
int32 ev_PT_alloc(tr_tpa_number tpa, int32 patt_type, int32 patt_size, int32 pmid, int32 load_phase, int32 exec_mode);

#else
int32 ev_PT_alloc();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_pt_dealloc , single_pid_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_PT_dealloc(int32 pid);

#else
void ev_PT_dealloc();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_deal_contig , single_pid_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_PT_dealloc_contig(int32 pid);

#else
void ev_PT_dealloc_contig();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_pt_cpm_overlay_size_check , single_pid_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_PT_cpm_overlay_size_check(int32 pid);

#else
void ev_PT_cpm_overlay_size_check();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_pt_reconf, pt_reconf_struct, single_int_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_PT_reconfigure(tr_tpa_number tpa, int32 pmid, tr_int_array pids, tr_send_block_size p_size, tr_int_array sizes, tr_send_block_size s_size);

#else
int32 ev_PT_reconfigure();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_pt_reset, dummy_struct, NO_STRUCT, NO_MERGE,NO_MERGE,ALL)
void ev_PT_reset();

#else
void ev_PT_reset();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_pt_dump, dummy_struct, NO_STRUCT, NO_MERGE,NO_MERGE,ALL)
void ev_PT_dump();

#else
void ev_PT_dump();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_pt_size, pt_size_struct, get_pt_size_struct, EXTERNAL,EXTERNAL,ALL)
int32 ev_PT_size(tr_tpa_number tpa, int32 type, int32 id, int32 *group, int32 *users);

#else
int32 ev_PT_size();
#endif

/* ***************************************************************************** */
/* PATTERN/LOAD DIRECTORY */
/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_ld_bytes_h, load_bytes_h_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_PT_load_bytes_h(tr_tpa_number tpas, int32 max_pin, int32 pid, int32 vector, int32 type, void *data, tr_send_block_size d_words);

#else
void ev_PT_load_bytes_h();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_ld_attr, load_attr_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_PT_load_attr(int32 max_pin, int32 all_pins, int32 pin_under_test, tr_int_array mask, tr_send_block_size m_words, tr_int_array data, tr_send_block_size d_words, int32 site, tr_int_array ssids, tr_send_block_size num_ssid, int32 cmp_off, int32 wfc_pins, int32 wfcls_pins);

#else
void ev_PT_load_attr();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_ld_flat, load_flat_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
	 void ev_PT_load_flat(int32 super, int32 pid, int32 mem_type, int32 offset, int32 vec_count, void *vectors, tr_send_block_size v_size, int32 exec_mode, int32 hdcard);
#else
void ev_PT_load_flat();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_pt_pins, pt_pins_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_PT_pins(int32 super_pat, tr_int_array pins, tr_send_block_size size, int32 site);

#else
void ev_PT_pins();
#endif


/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_get_flat, get_flat_struct, rd_get_flat_struct, NO_MERGE,NO_MERGE,ALL)
int32 ev_PT_get_flat(tr_tpa_number tpa, int32 super, int32 pid, int32 mem_type, int32 offset, int32 vec_count, void *vectors, tr_read_block_size v_size, int32 exec_mode, int32 tsint_num);

#else
int32 ev_PT_get_flat();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_ucode, ucode_res_struct, NO_STRUCT, NO_MERGE,NO_MERGE,ALL)
void ev_PT_ucode_resolve(int32 vsegid, int32 pid, tr_int_array f_offs, tr_send_block_size f_size, tr_int_array t_pids, tr_send_block_size p_size, tr_int_array t_offs, tr_send_block_size t_size);

#else
void ev_PT_ucode_resolve();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_exec_load, exec_load_struct, single_int_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_PT_exec_load(tr_tpa_number tpa, int32 ThreadId, int32 VSegmentId, int32 ExecMode, int32 FirstExecSetup, int32 TotalExecSetup, int32 CurrentStartingExecSetup, void *PatternExecSetups, tr_send_block_size PatternExecSetupsSize);

#else
int32 ev_PT_exec_load();
#endif

/* ***************************************************************************** */
/* LOGIC_WF/WF_CAPTURE DIRECTORY */
/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_patt_trans, patt_trans_struct, rt_patt_tr_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_pattern_translate(tr_tpa_number tpa, int32 start_pid, int32 start_off, int32 end_pid, int32 end_off, int32 *res_pid, int32 *res_off);

#else
int32 ev_pattern_translate();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_cap_levels, cap_levels_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_capture_levels(int32 pins, tr_float_t VOL_value, int32 VOL_pct, tr_float_t VOH_value, int32 VOH_pct);

#else
void ev_capture_levels();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_get_pli, get_pli_struct, rt_get_pli_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_get_PL_info(tr_tpa_number tpa, int32 t_pin, int32 is_efm, int32 exec_alt_cycle, int32 start_count, void *plog_info, tr_read_block_size size);

#else
int32 ev_get_PL_info();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_get_gpl, get_gpl_struct, rt_get_gpl_struct,EXTERNAL,EXTERNAL, ALL)
int32 ev_get_global_PL(tr_tpa_number tpa, int32 VSegID, void *info, tr_read_block_size size, int32 dig_ctrl);

#else
int32 ev_get_global_PL();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_fire_cap, fire_cap_struct, single_int_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_RL_fire_capture(tr_tpa_number tpas, int32 num_segments, void *info, tr_send_block_size size, int32 pass_num, int32 num_passes, int32 iContinousDepthLevel);

#else
int32 ev_RL_fire_capture();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_calc_trans, calc_trans_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_RL_calc_transitions(tr_tpa_number tpas, int32 t_pin, tr_float_t duration, tr_float_t offset);

#else
void ev_RL_calc_transitions();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_wf_capt, wf_capt_struct, rt_wf_capt_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_wf_capture(tr_tpa_number tpa, int32 t_pin, tr_float_t *base_per, void *info, tr_read_block_size size);

#else
int32 ev_wf_capture();
#endif

/* ***************************************************************************** */
/* MSD services                                                                  */
/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_msd_alloc_overlay_id, msd_alloc_struct, rt_msd_alloc_struct, NO_MERGE, NO_MERGE, ALL)
int32 ev_msd_alloc_overlay_id (tr_tpa_number tpa_number);
#else
int32 ev_msd_alloc_overlay_id();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_msd_dealloc_overlay_id, msd_dealloc_struct, NO_STRUCT, NO_MERGE, NO_MERGE, ALL)
void ev_msd_dealloc_overlay_id (int32 cpm_overlay_id);
#else
void ev_msd_dealloc_cpm_overlay_id();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_msd_create_overlay, msd_create_overlay_struct, rt_msd_create_overlay_struct, NO_MERGE, NO_MERGE, ALL)
int32 ev_msd_create_overlay (tr_tpa_number tpa_number, int32 cpm_overlay_id, int32 first_addr, int32 last_addr, int32 exec_mode);
#else
int32 ev_msd_create_overlay();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_msd_restore_overlay, msd_restore_overlay_struct, rt_msd_restore_overlay_struct, NO_MERGE, NO_MERGE, ALL)
int32 ev_msd_restore_overlay (tr_tpa_number tpa_number, int32 cpm_overlay_id);
#else
int32 ev_msd_restore_overlay();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_msd_create_timing_ss, msd_create_timing_ss_struct, rt_msd_create_timing_ss_struct, NO_MERGE, NO_MERGE, ALL)
int32 ev_msd_create_timing_ss (tr_tpa_number tpa_number, int32 pgid, int32 start_marker, int32 end_marker, int32 start_period, int32 end_period, tr_int_array SyncBusResources, tr_send_block_size NumSyncBusResources);
#else
int32 ev_msd_create_timing_ss();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_msd_create_lowspeed_ss, msd_create_lowspeed_ss_struct, rt_msd_create_lowspeed_ss_struct, NO_MERGE, NO_MERGE, ALL)
int32 ev_msd_create_lowspeed_ss (tr_tpa_number tpa_number, int32 pgid);
#else
int32 ev_msd_create_lowspeed_ss();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_msd_execute_ss, msd_execute_ss_struct, rt_msd_execute_ss_struct, NO_MERGE, NO_MERGE, ALL)
int32 ev_msd_execute_ss (tr_tpa_number tpa_number, int32 msd_id);
#else
int32 ev_msd_execute_ss();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_msd_delete_ss, msd_delete_ss_struct, rt_msd_delete_ss_struct, NO_MERGE, NO_MERGE, ALL)
int32 ev_msd_delete_ss (tr_tpa_number tpa_number, int32 msd_id);
#else
int32 ev_msd_delete_ss();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_power_status_query, power_status_struct, rt_power_status_struct, NO_MERGE, NO_MERGE, ALL)
int32 ev_power_status_query (tr_tpa_number tpa_number, int32 query_mode, int32 power_status_type);
#else
int32 ev_power_status_query();
#endif

/* ***************************************************************************** */
/* MSD to VLSI context services                                                  */
/* ***************************************************************************** */
#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_msd_vlsi_context, ev_msd_vlsi_context_struct, NO_STRUCT, NO_MERGE, NO_MERGE, ALL)
void ev_msd_vlsi_context (int32 task);
#else
void ev_msd_vlsi_context ();
#endif

/* ***************************************************************************** */
/* VLSI services                                                                 */
/* ***************************************************************************** */
#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_vlsi_noaction_upper_timesets, dummy_struct, NO_STRUCT, NO_MERGE,NO_MERGE,ALL)
void ev_vlsi_noaction_upper_timesets();
#else
void ev_vlsi_noaction_upper_timesets();
#endif

/* ***************************************************************************** */
/* Cadence HFM Fail Processing register cache update service                                          */
/* ***************************************************************************** */
#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_hfm_update_fail_register_cache, dummy_struct, NO_STRUCT, NO_MERGE, NO_MERGE, ALL)
void ev_hfm_update_fail_register_cache ();
#else
void ev_hfm_update_fail_register_cache ();
#endif

/* ***************************************************************************** */
/* Cadence HFM FAFFLG register service                                          */
/* ***************************************************************************** */
#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_hfm_get_site_fails, hfm_get_site_fails_struct, single_int_struct, NO_MERGE, NO_MERGE, ALL)
int32 ev_hfm_get_site_fails (tr_tpa_number tpa_number);
#else
int32 ev_hfm_get_site_fails ();
#endif

/* ***************************************************************************** */
/* enVision Quick Diagnostics */
/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC( hndlr_q_diag , send_q_diag_struct , recv_q_diag_struct ,NO_MERGE,NO_MERGE, ALL )
int32 ev_quick_diag(tr_tpa_number tpa_number, int32 config_dat, void *results, tr_read_block_size r_elements );
#else
int32 ev_quick_diag();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hn_ev_fifo_sync , ev_fifo_sync_struct, single_int_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_fifo_sync(tr_tpa_number tpa_number);

#else
void ev_bft_alloc();
#endif


/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hn_ev_bft_alloc , ev_bft_alloc_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_bft_alloc(int32 bft_num);

#else
void ev_bft_alloc();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hn_ev_bft_dealloc , ev_bft_dealloc_struct, NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_bft_dealloc(int32 bft_num);

#else
void ev_bft_dealloc();
#endif


/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hn_ev_bft_set , ev_bft_set_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_bft_set(int32 bft_num);

#else
void ev_bft_set();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hn_ev_bft_finished , ev_bft_finished_struct, NO_STRUCT, NO_MERGE,NO_MERGE,ALL)
void ev_bft_finished(int32 bft_num);

#else
void ev_bft_finished();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hn_ev_bft_adjust , ev_bft_adjust_struct, NO_STRUCT, NO_MERGE,NO_MERGE,ALL)
void ev_bft_adjust(int32 bft_num, int32 reg, tr_float_t offset);

#else
void ev_bft_adjust();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hn_ev_bft_stuff , ev_bft_stuff_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_bft_stuff(int32 bft_num, int32 reg, int32 instance, int32 tss_num, tr_float_t offset);

#else
void ev_bft_stuff();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hn_ev_bft_create_composite , ev_bft_create_composite_struct, NO_STRUCT,NO_MERGE,NO_MERGE, ALL)
void ev_bft_create_composite(int32 comp_bft_num, tr_int_array cal_ids, tr_send_block_size num_cal_ids);

#else
void ev_bft_create_composite();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_focus_cal,f_cal_write,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
#else
#endif




/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_ss_create,ev_ss_create_struct,single_int_struct,NO_MERGE,NO_MERGE,ALL)
int32 ev_ss_create(tr_tpa_number tpa_num,int32 ss_type);
#else
int32 ev_ss_create();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_ss_open,ev_ss_open_struct,single_int_struct,NO_MERGE,NO_MERGE,ALL)
int32 ev_ss_open(tr_tpa_number tpa_num,int32 id);
#else
int32 ev_ss_open();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_ss_close,ev_ss_close_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_ss_close();
#else
void ev_ss_close();
#endif


/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_ss_execute,ev_ss_execute_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_ss_execute(int32 ss_id);
#else
void ev_ss_execute();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_ss_par_exec,ev_ss_par_exec_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_ss_par_exec(tr_int_array ss_ids, tr_send_block_size nssids);
#else
void ev_ss_execute();
#endif

/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_ss_delete,ev_ss_delete_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void ev_ss_delete(int32 ss_id);
#else
void ev_ss_delete();
#endif


/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_ss_recreate,ev_ss_recreate_struct,single_int_struct,NO_MERGE,NO_MERGE,ALL)
int32 ev_ss_recreate(tr_tpa_number tpa_num, int32 ss_id);
#else
int32 ev_ss_recreate();
#endif


/* ***************************************************************************** */
/* Asks the stored state to be dumped in string format back to the TC.           */
/* Anything between "DIRECT_MAP_TO_WR" and "END_DIRECT_MAP_TO_WR" is eched into  */
/* "tpa_rtts_wr.c" as is.                                                        */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_ss_dump,ev_ss_dump_struct,NO_STRUCT,EXTERNAL,EXTERNAL,ALL)
void ev_ss_dump(int32 tpa_num, int32 ss_id);
#else
void ev_ss_dump();
#endif




/* *******************************************************************************
   Routine: tr_diag_fast_loop()
   Purpose: Run a Fast Scope Loop on the TPA
   Parameters:
   int32 loop_parts
   void *loop_data
   tr_send_block_size data_block_size

******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_diag_loop,loop_raw_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_diag_fast_loop(int32 loop_parts, void *loop_data, tr_send_block_size data_block_size);
#else
void tr_diag_fast_loop();
#endif






/* *******************************************************************************
   Routine: tr_diag_write_raw_tpa()
   Purpose: Direct write access to registers via vsb bus address.
   Parameters:
    tr_tpa_number tpa_num;      * bit mapped TPA number(s)	
	int32 register_address;		* hardware address
	int32 int_value;		* value to be written into register
	int32 security_code;		* code for access to protected registers

******************************************************************************* */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_diag_rw_tpa,write_raw_tpa_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_diag_write_raw_tpa(tr_tpa_number tpa_num, int32 register_address, int32 int_value, int32 security_code);
#else
void tr_diag_write_raw_tpa();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_diag_mem,diag_mm_struct,diag_mem_struct,NO_MERGE,NO_MERGE,ALL)
int32 tr_memory_diag( tr_tpa_number tpa_number, int32 memory, int32 test_type, int32 instance );
#else
int32 tr_memory_diag( );
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_bus_blast,d_b_blast,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_diag_bus_blast( int32 repeats, int32 address, void *data, tr_send_block_size size);
#else
void tr_diag_bus_blast();
#endif



#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_tpat_tim,tpat_tim_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_download_tpat_timing();
#else
void tr_download_tpat_timing();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC( hndlr_diag_log , send_diag_log_struct , recv_diag_log_struct,NO_MERGE,NO_MERGE, ALL )
int32 tr_diag_datalog(tr_tpa_number tpa_number, void *results, tr_read_block_size r_elements );

#else
int32 tr_diag_datalog();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hndlr_diag_dma,diag_dma_struct,NO_STRUCT,NO_MERGE,NO_MERGE,ALL)
void tr_diag_dma_decompress( int32 Command ,
                            int32 Instance ,
                            void *Data ,
                            tr_send_block_size DataBlockSize,
                            int32 PatternTwoOffset,
                            int32 StoredOffset
                            );

#else
void tr_diag_dma_decompress();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_caldata_save , caldata_save_struct, NO_STRUCT, EXTERNAL, EXTERNAL, ALL)
void ev_caldata_save(int32 tpa_num, int32 cid, int32 size, void* tcptr);
#else
void ev_caldata_save();
#endif


#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
TPA_RPC(hn_ev_caldata_restore,ev_caldata_restore_struct,NO_STRUCT,EXTERNAL,EXTERNAL,ALL)
void ev_caldata_restore(int32 tpa_num, int32 cid, int32 size, void* tcptr);
#else
void ev_caldata_restore();
#endif

/******************************************************************************* */
/* RTTS For VX4 HardwareTool Support */
/* ***************************************************************************** */
#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_get_segment_result_info,get_segment_result_info_struct,segment_result_info_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_PT_get_segment_result_info(tr_tpa_number tpa, int32 num_segs, void *records, tr_read_block_size r_size, int32 site);

#else
int32 ev_PT_get_segment_result_info();
#endif


/* ***************************************************************************** */
/* Hsio set period stub */
/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_hsio_set_lapis_clocks, send_hsio_set_lapis_clocks_struct, receive_hsio_set_lapis_clocks_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_dcv_hsio_set_lapis_clocks(tr_tpa_number tpa_number, int32 pid, void *LapisDataArray, tr_send_block_size ArrayDataSize);

#else
int32 ev_dcv_hsio_set_lapis_clocks();
#endif


/* ***************************************************************************** */
/* Hsio Tx/Rx load sequence stub */
/* ***************************************************************************** */

#if defined __STDC__ | defined __cplusplus		/* if ANSI C */

TPA_RPC(hndlr_hsio_load_sequence, send_hsio_load_sequence_struct, receive_hsio_load_sequence_struct,NO_MERGE,NO_MERGE, ALL)
int32 ev_hsio_load_sequence(tr_tpa_number tpa_number, int32 tx_seq, int32 seq_pgid, int32 seq_start_addr, void *seq_entries_array, tr_send_block_size seq_entries_array_size);

#else
int32 ev_hsio_load_sequence();
#endif


/******************************************************************************* */
/* RTTS For FX1 RefClk Support */
/* ***************************************************************************** */
#if defined __STDC__ | defined __cplusplus		/* if ANSI C */
int32 ev_init_refclk ();
int32 ev_set_refclk_freq (const unsigned32 clk_num, 
                          const int64 steps);
#else
int32 ev_init_refclk ();
int32 ev_set_refclk_freq ();
#endif

/* ***************************************************************************** */
/* insure that this line stays below all wrapper definitions */

#ifdef __cplusplus
}
#endif

#endif					/* ifndef RTTS_STUBS_H */

