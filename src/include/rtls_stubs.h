#if !defined(RTLS_STUBS_H)
#define RTLS_STUBS_H
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: ev_rtls.hxx

    Created:  Mark Deome,  11/10/89

    Purpose: House RTLS calling stubs.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	
  3-7-90  .MED.   Moved RTLS enumerations from tr_typedefs.h to here.
  3-12-90 .MED.   Added primitive RTLS routines.
  3-14-90 .MED.   Added pin_group RTLS routines.
  3-27-90 .MED.   Moved enumerations to rtls_bit_codes.h.
 10-30-92  vas    Added additional function declarations for pin_mode()
   4-2-93  vas    Added additional function declarations for levels(), get_levels(),
                    voltage_pmu(), get_voltage_pmu(), set_cbits() and get_cbits()
  5-27-93  vas    Revised set_cbits() and get_cbits()
   6-2-93  vas    Reversed 'tcl' and 'tch' for "levels" RTLSs
   7-1-93  vas    Revised existing PPMU RTLSs and added Delta Series PPMU RTLSs
  3-29-94  vas    Revised write_int() and write_float() to be overloaded functions
   4-6-94  vas    Revised block_write() to be an overloaded function
  4-15-94  vas    Revised test_float() and test_int() to be overloaded functions for
                    passing of units for datalogging
  9-23-94  vas    Added additional parameters to test/measure PMU and PPMU RTLSs
 10/12/94  vas    Added measure range parameter to test_current_ps() by overloading
 10/13/94  vas    Added measure range and averages parameters to measure/test_voltage_adc() by overloading
  5-30-95  vas    Added measure_voltage_calibrator()
  1-10-96  vas    Added integration time parameter to measure_voltage_calibrator()
 03-25-97  dhj    LTXtr10059:  Don't default value to 0 for write_int since a two parameter
                  write_int would conflict with EVe_WriteInt.hxx   
  7-23-97  vas    Deleted obsolete functional test RTLSs (SPR LTXtr12059)
 07-31-97  MWS    Remove `#ifdef S_TPA #else' code.
                  Remove unneeded S_TPA #defines.
   ***************************************************************************** */
#include <stdio.h>

#if !defined(TR_TYPEDEFS)
#endif


#if !defined(RTLS_BIT_CODES_H)
#include "rtls_bit_codes.h"
#endif

#ifndef WIN32 //added for porting to ASLX
#if !defined(SHMEM_STRUCT_H)
#endif
#endif // WIN32 //added for porting to ASLX

#if !defined(TPA_H)
#endif

#if !defined(TESTPROG_HXX)
#endif

#if !defined(TR_REG_BIT_VALUES_H)
#endif

#if defined(__cplusplus)
#if !defined(PATTERN_LABELS_HXX)
#endif
    
/* ***************************************************************************** */
/* ***************************************************************************** */
/* THE FOLLOWING PARAMETERS ARE COMMON TO EVERY RTLS DESCRIBED HERE:             */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* Parameters:
    minor_id    : int or const char * - specifies the MinorID, used by datalog, etc.
	source_file	: char * - enter __FILE__ variable or NULL.
	line_num	: unsigned32 - enter __LINE__ or 0.
	param_check	: boolean - parameter check control when in NORMAL parameter checking mode.
*/
/* ***************************************************************************** */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* ***************************************************************************** */
/* PRIMITIVES DIRECTORY */
/* ***************************************************************************** */
/* Routine: read_int()
   Purpose: RTLS to read binary content of system register.
   Parameters:
	reg_name	: reg_names or int32 - register name as defined in register manual.
	pin_def		: int32 - pin_number or pin_group identifier.
   Returned: none.
	result		: int32 - value read or 0 if error occured. */
/* ***************************************************************************** */
// Implementation for following read_int methods call the ones in /vobs/src/include/etic/EVe_ReadInt.hxx
int read_int(reg_names reg_name, int32 pin_def, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
int read_int(reg_names reg_name, int32 pin_def, int minor_id,  const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
int read_int(reg_names reg_name, int32 pin_def, const char *minor_id,  const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

/* ***************************************************************************** */
/* Routine: read_float()
   Purpose: RTLS to read floating point content of system register.
   Parameters:
	reg_name	: reg_names or int32 - register name as defined in register manual.
	pin_def		: int32 - pin_number or pin_group identifier.
   Returned: none.
	result		: float - value read or 0 if error occured. */
/* ***************************************************************************** */
// Implementation for following read_float methods call the ones in /vobs/src/include/etic/EVe_ReadFloat.hxx
float read_float(reg_names reg_name, int32 pin_def, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
float read_float(reg_names reg_name, int32 pin_def, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
float read_float(reg_names reg_name, int32 pin_def, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

/* ***************************************************************************** */
/* Routine: write_int()
   Purpose: RTLS to write a system register with binary information.
   Parameters:
        tpa             : bit mapped TPA number(s)
        reg_name	: reg_names or int32 - register name as defined in register manual.
	pin_def		: int32 - pin_number or pin_group identifier.
	value		: int32 - binary value to write to register.
   Returned: none.
	none. */
/* ***************************************************************************** */
// Implementation for following write_int methods call the ones in /vobs/src/include/etic/EVe_WriteInt.hxx
void write_int(reg_names reg_name, int32 pin_def, int value, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void write_int(reg_names reg_name, int32 pin_def, int value, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void write_int(reg_names reg_name, int32 pin_def, int value, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

void write_int(tr_tpa_number tpa, reg_names reg_name, int32 pin_def, int value=0, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void write_int(tr_tpa_number tpa, reg_names reg_name, int32 pin_def, int value, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void write_int(tr_tpa_number tpa, reg_names reg_name, int32 pin_def, int value, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

/* ***************************************************************************** */
/* Routine: write_float()
   Purpose: RTLS to write a system register with floating point information.
   Parameters:
        tpa             : bit mapped TPA number(s)
	reg_name	: reg_names or int32 - register name as defined in register manual.
	pin_def		: int32 - pin_number or pin_group identifier.
	value		: float - floating point value to write to register.
   Returned: none.
	none. */
/* ***************************************************************************** */
// Implementation for following write_float methods call the ones in /vobs/src/include/etic/EVe_WriteFloat.hxx
void write_float(reg_names reg_name, int32 pin_def, float value=0.0, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void write_float(reg_names reg_name, int32 pin_def, float value, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void write_float(reg_names reg_name, int32 pin_def, float value, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

void write_float(tr_tpa_number tpa, reg_names reg_name, int32 pin_def, float value=0.0, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void write_float(tr_tpa_number tpa, reg_names reg_name, int32 pin_def, float value, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void write_float(tr_tpa_number tpa, reg_names reg_name, int32 pin_def, float value, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

/* ***************************************************************************** */
/* Routine: block_write()
   Purpose: RTLS to write a block of registers with values.
   Parameters:
    tpa         :EVe_WriteFloat.hxx bit mapped TPA number(s)
	buff		: ev_block_array - array of ev_block_struct_t (see rtls_bit_codes.h).
	size		: int32 - amount of elements in block array.
   Returned: none.
	none. */
/* ***************************************************************************** */
void block_write(ev_block_array buff, int size, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void block_write(ev_block_array buff, int size, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void block_write(ev_block_array buff, int size, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

void block_write(tr_tpa_number tpa, ev_block_array buff, int size, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void block_write(tr_tpa_number tpa, ev_block_array buff, int size, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void block_write(tr_tpa_number tpa, ev_block_array buff, int size, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

/* ***************************************************************************** */
/* Routine: system_reset()
   Purpose: RTLS to reset tester hardware and software to known state.
   Parameters:
	resource	: int32 - resource to use command bits.
   Returned: none.
	none. */
/* ***************************************************************************** */
void system_reset(ev_RTLS_sys_resources resource=RESET_NORM, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

/* ***************************************************************************** */
/* ***************************************************************************** */
/* PINS DIRECTORY */
/* ***************************************************************************** */
/* Routine: mod_pin_type()
   Purpose: RTLS to define a pin_type and get a pin_type identifier.
   Parameters:
   Returned: */
/* ***************************************************************************** */
void mod_pin_type(int32 pin_number, boolean mux_mode, ev_RTLS_pin_type pin_type=RESOURCE_PIN, ev_RTLS_pin_direction pin_dir=INPUT_PIN, ev_RTLS_pin_mode pin_mode=NO_TERMINATION, float range=TR_NO_FLOAT, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void mod_pin_type(int32 pin_number, boolean mux_mode, ev_RTLS_pin_type pin_type, ev_RTLS_pin_direction pin_dir, ev_RTLS_pin_mode pin_mode, float range, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
void mod_pin_type(int32 pin_number, boolean mux_mode, ev_RTLS_pin_type pin_type, ev_RTLS_pin_direction pin_dir, ev_RTLS_pin_mode pin_mode, float range, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

/* ***************************************************************************** */
/* Routine: get_pin_type()
   Purpose: RTLS to read a pin's pin_type information.
   Parameters:
   Returned:  */
/* ***************************************************************************** */
boolean get_pin_type(int32 pin_number, boolean *mux_mode=NULL, ev_RTLS_pin_type *pin_type=NULL, ev_RTLS_pin_direction *pin_dir=NULL, ev_RTLS_pin_mode *pin_mode=NULL, float *range=NULL, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
boolean get_pin_type(int32 pin_number, boolean *mux_mode, ev_RTLS_pin_type *pin_type, ev_RTLS_pin_direction *pin_dir, ev_RTLS_pin_mode *pin_mode, float *range, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
boolean get_pin_type(int32 pin_number, boolean *mux_mode, ev_RTLS_pin_type *pin_type, ev_RTLS_pin_direction *pin_dir, ev_RTLS_pin_mode *pin_mode, float *range, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

/* ***************************************************************************** */
/* Routine: test_pin_type()
   Purpose: RTLS to test for pin_group pin_type characteristics.
   Parameters:
	pin_def		: int32 - pin_group to test.
	wanted		: ev_RTLS_pin_type_flags - expected characteristics of PT_POWER, PT_NORM, PT_MUX, PT_RES,
			  PT_CBIT, PT_IN, PT_OUT, PT_BI, PT_PUP, PT_PDOWN, PT_NT, or any combination there of.
	actual		: ev_RTLS_pin_type_flags * or NULL - actual characteristics.
	expect		: ev_RTLS_expected - EV_EX_PASS, EV_EX_FAIL, or EV_DONT_CARE.
   Returned:
	actual		: expected characteristics.
	result		: TRUE for pass, FALSE for fail. */
/* ***************************************************************************** */
// lshil  uncommented following one
#include "include/Profiler/Region_Timer.hxx"

/* ***************************************************************************** */
/* Routine: pin_type_mix()
   Purpose: RTLS to check for pin_group pin_type characteristics.
   Parameters:
	pin_def		: int32 - pin_group to read.
   Returned: 
	result		: boolean - TRUE if a mixture of pin_types exists or FALSE.
			  */
/* ***************************************************************************** */

/* ***************************************************************************** */
/*   Routine: get_pin_mode()
   Purpose: RTLS to read a pin's pin_mode information.
   Parameters:
   Returned:  */
/* ***************************************************************************** */

/* ***************************************************************************** */
/*   Routine: pin_mode()
   Purpose: RTLS to define pin_mode
   Parameters:
   Returned: */
/* ***************************************************************************** */
/* #include "etic/EVe_PinMode.hxx" */

/* ***************************************************************************** */
/* ***************************************************************************** */
/* LEVELS/DPS DIRECTORY */
/* ***************************************************************************** */
/* Routine: voltage_ps()
   Purpose: Apply levels and ranges to System Device Power Supplies.
   Parameters:
       dps_def		: int32 - pin_number or pin_group identifier.
       vcc		: float - voltage to force or TR_NO_FLOAT.
       i_range		: float - current measure range or TR_NO_FLOAT.
       i_limit		: float - current clamp value or TR_NO_FLOAT.
       state		: ev_RTLS_on_off enum. APPLY, REMOVE, POWER_UP, POWER_DOWN, or TR_NO_INT.
       delay		: float - delay after RTLS or TR_NO_FLOAT.
       mode		: NGM only! int32 or enum. range 0 - 2 or SINGLE_5AMP, DUAL_10AMP, QUAD_20AMP or TR_NO_INT.
       cap_load		: NGM only! float - decoupling capacitor value or TR_NO_FLOAT.
   Returned: none. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Routine: get_voltage_ps()
   Purpose: Read back levels and ranges from System Device Power Supplies.
   Parameters:
       dps_def		: int32 - pin_number or pin_group identifier.
       vcc		: float variable or NULL.
       i_range		: float variable or NULL.
       i_limit		: float variable or NULL.
       state		: ev_RTLS_on_off variable or NULL.
       delay		: float variable or NULL.
       mode		: NGM only! int32 variable or NULL.
       cap_load		: NGM only! float variable or NULL.
   Returned: 
       status		: int32. 1 for process completed, 0 for error. */
/* ***************************************************************************** */
// #include "etic/EVe_VoltagePs.hxx"

/* ***************************************************************************** */
/* Routine: measure_current_ps()
   Purpose: Measure current sourced by DPS in static conditions.
   Parameters:
       dps_def		: int32 - pin_number or pin_group identifier.
       i_range		: float - current measure range or TR_NO_FLOAT.
       delay		: float - delay before measurement or TR_NO_FLOAT.
   Returned: 
	result		: float. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Routine: measure_current_ps_pattern()
   Purpose: Measure current sourced by DPS in dynamic conditions.
   Parameters:
       dps_def		: int32 - pin_number or pin_group identifier.
   Returned: 
	result		: float. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Routine: test_current_ps()
   Purpose: Test current sourced by DPS in static conditions between test values.
   Parameters:
       dps_def		: int32 - pin_number or pin_group identifier.
       i_min		: float - minimum current limit or TR_NO_FLOAT to omit test.
       i_max		: float - maximum current limit or TR_NO_FLOAT to omit test.
       delay		: float - delay before measurement or TR_NO_FLOAT.
       m_range		: float - current measure range, TR_AUTO_RANGE or TR_NO_FLOAT.
       expect		: int32 - program_result control TR_DONT_CARE, EV_EX_PASS, or EV_EX_FAIL.
   Returned: 
	result		: boolean - TRUE or FALSE. */
/* ***************************************************************************** */
// #include "etic/EVe_CurrentPs.hxx"

/* ***************************************************************************** */
/* Routine: test_current_ps_pattern()
   Purpose: Test current sourced by DPS in static conditions between test values.
   Parameters:
       dps_def		: int32 - pin_number or pin_group identifier.
       i_min		: float - minimum current limit or TR_NO_FLOAT to omit test.
       i_max		: float - maximum current limit or TR_NO_FLOAT to omit test.
       delay		: float - delay before measurement or TR_NO_FLOAT.
       expect		: int32 - program_result control TR_DONT_CARE, EV_EX_PASS, or EV_EX_FAIL.
   Returned: 
	result		: boolean - TRUE or FALSE. */
/* ***************************************************************************** */
// #include "etic/EVe_CurrentPsPattern.hxx"

/* ***************************************************************************** */
/* ***************************************************************************** */
/* LEVELS/LEVELS DIRECTORY */
/* ***************************************************************************** */
/*   Routine: levels()
   Purpose: Setup pin levels for device.
   Parameters:
       pin_def		: int - pin_number or pin_group identifier .
       vil		: float - input voltage low or TR_NO_FLOAT.
       vih		: float - input voltage high or TR_NO_FLOAT.
       vol		: float - output voltage low or TR_NO_FLOAT.
       voh		: float - output voltage high or TR_NO_FLOAT.
       ioh		: float - output current high or TR_NO_FLOAT.
       ioh_range	: float - current range high or TR_NO_FLOAT or TR_AUTO_RANGE.
       iol		: float - output current low or TR_NO_FLOAT.
       iol_range	: float - current range low or TR_NO_FLOAT or TR_AUTO_RANGE.
       vref		: float - output load reference voltage or TR_NO_FLOAT.
       tcl		: float - comparator clamp low or TR_NO_FLOAT.
       tch		: float - comparator clamp high or TR_NO_FLOAT.
   Returned: 
	none. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/*   Routine: get_levels()
   Purpose: Setup pin levels for device.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       vil		: pointer to float or NULL.
       vih		: pointer to float or NULL.
       vol		: pointer to float or NULL.
       voh		: pointer to float or NULL.
       ioh		: pointer to float or NULL.
       ioh_range	: pointer to float or NULL.
       iol		: pointer to float or NULL.
       iol_range	: pointer to float or NULL.
       vref		: pointer to float or NULL.
       tcl		: pointer to float or NULL.
       tch		: pointer to float or NULL.
   Returned: 
       status		: boolean. TRUE for process completed, FALSE for error. */
/* ***************************************************************************** */
//

/* ***************************************************************************** */
/* ***************************************************************************** */
/* LEVELS/PMU DIRECTORY */
/* ***************************************************************************** */
/*   Routine: current_pmu()
   Purpose: Apply current and ranges to pin/s with system PMU resource.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       value		: float - current to force or TR_NO_FLOAT.
       i_range		: float - current force range or TR_NO_FLOAT.
       v_range		: float - voltage measure range or TR_NO_FLOAT.
       clamp_lo		: float - lower voltage clamp value or TR_NO_FLOAT.
       clamp_hi		: float - upper voltage clamp value or TR_NO_FLOAT.
       state		: int32 or enum. range 0 - 1 or APPLY - REMOVE or TR_NO_INT.
       delay		: float - delay after RTLS or TR_NO_FLOAT.
   Returned: none. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/*   Routine: get_current_pmu()
   Purpose: Read back levels and ranges from System PMU as programmed.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier.
       value		: float variable or NULL.
       i_range		: float variable or NULL.
       v_range		: float variable or NULL.
       v_lim_lo		: float variable or NULL.
       v_lim_hi		: float variable or NULL.
       state		: int32 variable or NULL.
       delay		: float variable or NULL.
   Returned: 
       status		: int32. 1 for process completed, 0 for error. */
/* ***************************************************************************** */
//#include "etic/EVe_CurrentPmu.hxx"

/* ***************************************************************************** */
/*   Routine: voltage_pmu()
   Purpose: Apply voltage and ranges to pin/s with system PMU resource.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       value		: float - voltage to force or TR_NO_FLOAT.
       i_range		: float - voltage force range or TR_NO_FLOAT.
       v_range		: float - current measure range or TR_NO_FLOAT.
       i_limit		: float - absolute current clamp value or TR_NO_FLOAT.
       i_limit		: float - absolute current clamp value or TR_NO_FLOAT.
       state		: int32 or enum. range 0 - 1 or APPLY - REMOVE or TR_NO_INT.
       delay		: float - delay after RTLS or TR_NO_FLOAT.
   Returned: none. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/*   Routine: get_voltage_pmu()
   Purpose: Read back levels and ranges from System PMU as programmed.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier.
       value		: float variable or NULL.
       v_range		: float variable or NULL.
       i_range		: float variable or NULL.
       i_limit		: float variable or NULL.
       i_limit		: float variable or NULL.
       state		: int32 variable or NULL.
       delay		: float variable or NULL.
   Returned: 
       status		: int32. 1 for process completed, 0 for error. */
/* ***************************************************************************** */
//#include "etic/EVe_VoltagePmu.hxx"

/* ***************************************************************************** */
/*   Routine: measure_current_pmu()
   Purpose: Measure current sourced by DUT in static conditions.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       i_range		: float - current measure range, TR_AUTO_RANGE, or TR_NO_FLOAT.
       averages         : int32 - number of measurements to average for result.
       delay		: float - delay before measurement or TR_NO_FLOAT.
   Returned: 
	result		: float. */
/* ***************************************************************************** */
//#include "etic/EVe_CurrentPmu.hxx"

/* ***************************************************************************** */
/*   Routine: measure_voltage_pmu()
   Purpose: Measure voltage sourced by DUT in static conditions.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       v_range		: float - voltage measure range, TR_AUTO_RANGE, or TR_NO_FLOAT.
       averages         : int32 - number of measurements to average for result.
       delay		: float - delay before measurement or TR_NO_FLOAT.
   Returned: 
	result		: float. */
/* ***************************************************************************** */
//#include "etic/EVe_VoltagePmu.hxx"

/* ***************************************************************************** */
/*   Routine: test_current_pmu()
   Purpose: Test current sourced by DUT in static conditions between test values.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       i_min		: float - minimum current limit or TR_NO_FLOAT to omit test.
       i_max		: float - maximum current limit or TR_NO_FLOAT to omit test.
       i_range		: float - current measure range, TR_AUTO_RANGE, or TR_NO_FLOAT.
       averages         : int32 - number of measurements to average for result.
       delay		: float - delay before measurement or TR_NO_FLOAT.
       test_mode	: int32 - test mode EV_SERIAL, EV_PARALLEL, or TR_NO_INT.
       expect		: int32 - program_result control TR_DONT_CARE, EV_EX_PASS, or EV_EX_FAIL.
   Returned: 
	result		: boolean - TRUE or FALSE. */
/* ***************************************************************************** */
//#include "etic/EVe_CurrentPmu.hxx"

/* ***************************************************************************** */
/*   Routine: test_voltage_pmu()
   Purpose: Test voltage sourced by DUT in static conditions between test values.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       v_min		: float - minimum voltage limit or TR_NO_FLOAT to omit test.
       v_max		: float - maximum voltage limit or TR_NO_FLOAT to omit test.
       m_range		: float - voltage measure range or TR_AUTO_RANGE, or TR_NO_FLOAT.
       averages         : int32 - number of measurements to average for result.
       delay		: float - delay before measurement or TR_NO_FLOAT.
       expect		: int32 - program_result control TR_DONT_CARE, EV_EX_PASS, or EV_EX_FAIL.
   Returned: 
	result		: boolean - TRUE or FALSE. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* ***************************************************************************** */
/* LEVELS/PPMU DIRECTORY */
/* ***************************************************************************** */
/* Routine: voltage_ppmu()
   Purpose: Apply voltage and ranges to pin/s with per_pin PMU resource.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       value		: float - voltage to force or TR_NO_FLOAT.
       i_range		: float - measure current range, TR_AUTO_RANGE, or TR_NO_FLOAT.
       state		: int32 or enum. range 0 - 1 or APPLY - REMOVE or TR_NO_INT.
       delay		: float - delay after RTLS or TR_NO_FLOAT.
   Returned: none. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Routine: get_voltage_ppmu()
   Purpose: Read back levels and ranges from per_pin PMU as programmed.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier.
       value		: float variable or NULL.
       i_range		: float variable or NULL.
       state		: int32 variable or NULL.
       delay		: float variable or NULL.
   Returned: 
       status		: int32. 1 for process completed, 0 for error. */
/* ***************************************************************************** */
// #include "etic/EVe_VoltagePmu.hxx"

/* ***************************************************************************** */
/* Routine: measure_current_ppmu()
   Purpose: Measure current sourced by DUT in static conditions.
   Parameters:
       pin_number	: int32 - pin_number to measure from.
       i_range		: float - current measure range, TR_AUTO_RANGE, or TR_NO_FLOAT.
       averages         : int32 - number of measurements to average for result.
       delay		: float variable or NULL.
   Returned: 
	result		: float. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Routine: test_current_ppmu()
   Purpose: Test current sourced by DUT in static conditions between test values.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       i_min		: float - minimum current limit or TR_NO_FLOAT to omit test.
       i_max		: float - maximum current limit or TR_NO_FLOAT to omit test.
       i_range		: float - current measure range, TR_AUTO_RANGE, or TR_NO_FLOAT.
       averages         : int32 - number of measurements to average for result.
       delay		: float variable or NULL.
       state		: int32 or enum. range 0 - 1 or APPLY - REMOVE or TR_NO_INT.
       expect		: int32 - program_result control TR_DONT_CARE, EV_EX_PASS, or EV_EX_FAIL.
   Returned: 
	result		: boolean - TRUE or FALSE. */
/* ***************************************************************************** */
// #include "etic/EVe_CurrentPmu.hxx"

/* ***************************************************************************** */
/* Routine: current_ppmu()
   Purpose: Apply current and ranges to pin/s with per_pin PMU resource.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       value		: float - current to force or TR_NO_FLOAT.
       i_range		: float - current force range, TR_AUTO_RANGE, or TR_NO_FLOAT.
       v_clamp_lo	: float - lower voltage clamp value or TR_NO_FLOAT.
       v_clamp_hi	: float - upper voltage clamp value or TR_NO_FLOAT.
       state		: int32 or enum. range 0 - 1 or APPLY - REMOVE or TR_NO_INT.
       delay		: float - delay after RTLS or TR_NO_FLOAT.
   Returned: none. */
/* ***************************************************************************** */
// #include "etic/EVe_CurrentPmu.hxx"

/* ***************************************************************************** */
/* Routine: get_current_ppmu()
   Purpose: Read back levels and ranges from per_pin PMU as programmed.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier.
       value		: float variable or NULL.
       i_range		: float variable or NULL.
       v_clamp_lo	: float variable or NULL.
       v_clamp_hi	: float variable or NULL.
       state		: int32 variable or NULL.
       delay		: float variable or NULL.
   Returned: 
       status		: int32. 1 for process completed, 0 for error. */
/* ***************************************************************************** */
// #include "etic/EVe_CurrentPmu.hxx"

/* ***************************************************************************** */
/* Routine: measure_voltage_ppmu()
   Purpose: Measure voltage sourced by DUT in static conditions.
   Parameters:
       pin_number	: int32 - pin_number to measure from.
       m_range		: float - voltage measure range or TR_AUTO_RANGE.
       averages         : int32 - number of measurements to average for result.
       delay		: float variable or NULL.
   Returned: 
	result		: float. */
/* ***************************************************************************** */
// #include "etic/EVe_VoltagePmu.hxx"

/* ***************************************************************************** */
/* Routine: test_voltage_ppmu()
   Purpose: Test voltage sourced by DUT in static conditions between limit values.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       v_min		: float - minimum voltage limit or TR_NO_FLOAT to omit test.
       v_max		: float - maximum voltage limit or TR_NO_FLOAT to omit test.
       m_range		: float - voltage measure range or TR_AUTO_RANGE, or TR_NO_FLOAT.
       averages         : int32 - number of measurements to average for result.
       delay		: float variable or NULL.
       expect		: int32 - program_result control TR_DONT_CARE, EV_EX_PASS, or EV_EX_FAIL.
   Returned: 
	result		: boolean - TRUE or FALSE. */
/* ***************************************************************************** */
// #include "etic/EVe_VoltagePmu.hxx"

/* ***************************************************************************** */
/* ***************************************************************************** */
/* LEVELS/ADC DIRECTORY */
/* ***************************************************************************** */
/*   Routine: measure_voltage_adc()
   Purpose: Measure voltage levels at pin with system ADC.
   Parameters:
	pin_number	: int32 - pin_number identifier .	
	v_range		: float - voltage measure range or TR_AUTO_RANGE.
	averages        : int32 - number of ADC	measurements to make and average for result
	delay		: float - delay before measurement or TR_NO_FLOAT for default.
	unit_c		: ev_RTLS_on_off - pin relay sequence control - CONN, DISCONN,
				RSEQ, or TR_NO_INT.
   Returned: 
	result		: float. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Routine: test_voltage_adc()
   Purpose: Test voltage levels at pin with system ADC.
   Parameters:
	pin_number	: int32 - pin_number identifier .
	low_limit	: float - low compare limit or TR_NO_FLOAT to omit.
	high_limit	: float - high compare limit or TR_NO_FLOAT to omit.
	v_range		: float - voltage measure range or TR_AUTO_RANGE.
	averages        : int32 - number of ADC measurements to make and average for result
	delay		: float - delay before measurement or TR_NO_FLOAT for default.
	unit_c		: ev_RTLS_on_off - pin relay sequence control - CONN, DISCONN,
				RSEQ, or TR_NO_INT.
	expect		: ev_RTLS_expected - program_result control TR_DONT_CARE, EV_EX_PASS, or EV_EX_FAIL.
   Returned: 
	result		: boolean - TRUE or FALSE. */
/* ***************************************************************************** */
// #include "etic/EVe_VoltageAdc.hxx"

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* MISC DIRECTORY */
/* ***************************************************************************** */
/* Routine: test_float()
   Purpose: Test floating point value against limits.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       value		: float - value to test.
       min		: float - lower test limit or TR_NO_FLOAT to omit lower limit test.
       max		: float - upper test limit or TR_NO_FLOAT to omit upper limit test.
       unit             : char * - unit for value to test (used for datalog access only).
       expect		: int32 or enum - Expect status control - EV_EX_PASS, EV_EX_FAIL, or
			  EV_DONT_CARE to omit status test (used for datalog access only).
   Returned: none. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Routine: test_int()
   Purpose: Test integer value against limits.
   Parameters:
       pin_def		: int32 - pin_number or pin_group identifier .
       value		: int32 - value to test.
       min		: int32 - lower test limit or TR_NO_INT to omit lower limit test.
       max		: int32 - upper test limit or TR_NO_INT to omit upper limit test.
       unit             : char * - unit for value to test (used for datalog access only).
       expect		: int32 or enum - Expect status control - EV_EX_PASS, EV_EX_FAIL, or
			  EV_DONT_CARE to omit status test (used for datalog access only).
   Returned: none. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/*   Routine: connect_pins()
   Purpose: Connect a specified relay or source to DUT.
   Parameters:
	pin_def		: int32 - pin_number or pin_group identifier .
	relay_cntl	: int32 - relay connection control.
	delay		: float - delay after relay connection.
   Returned: none. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/*   Routine: disconnect_pins()
   Purpose: Disconnect a specified relay or source from DUT.
   Parameters:
	pin_def		: int32 - pin_number or pin_group identifier .
	relay_cntl	: int32 - relay disconnection control.
	delay		: float - delay after relay disconnection.
	source_file	: char *. enter __FILE__ variable or NULL.
	line_num	: unsigned32. enter __LINE__ or 0.
	param_check	: int32 or boolean. range 0 - 1 or FALSE to TRUE.
   Returned: none. */
/* ***************************************************************************** */
//#include "etic/EVe_Connect.hxx"

/* ***************************************************************************** */
/*   Routine: get_connect_pins()
   Purpose: Readback connections as programmed by connect and disconnect.
   Parameters:
	pin_def		: int32 - pin_number or pin_group identifier .
	relay_cntl	: int32 * - relay connection control.
	delay		: float * - delay after relay connection.
   Returned: none. */
/* ***************************************************************************** */
//#include "etic/EVe_Connect.hxx"

/* ***************************************************************************** */
/* Routine: get_cbits()
   Purpose: RTLS to read a pin's cbits information.
   Parameters:
        bit_pattern         : int32 * - Control Bits Pattern array.
   Returned:  */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Routine: set_cbits()
   Purpose: RTLS to set cbits	 
   Parameters:
	pattern    	: int32 - Control Bits Pattern array.
   Returned: */
/* ***************************************************************************** */
// #include "etic/EVe_CBits.hxx"

/* ***************************************************************************** */
/* Routine: measure_voltage_calibrator()
   Purpose: RTLS utilizing HP 3458a Calibrator	 
   Parameters:
        pattern    	: int32 - Control Bits Pattern array.
        v_range         : float - voltage measure range
	delay		: float - Calibrator connect delay
	integration_time: float - Calibrator measurement integration time
	unit_c		: ev_RTLS_on_off - pin relay sequence control
   Returned: */
/* ***************************************************************************** */
#include "etic/EVe_VoltageCalibrator.hxx"

/* ***************************************************************************** */
/*   Routine: test_pins()
   Purpose: Test low speed state of pins.
   Parameters:
	pin_def		: int32 - pin_number or pin_group identifier .
	pin_state	: enum - expected pin_state LS_FLOAT, LS_LOW, LS_HIGH, or LS_VALID_LEVEL.
   Returned:
	TRUE if passed or FALSE if error occured. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/*   Routine: test_pins_seq()
   Purpose: Test sequentially the low speed state of pins.
   Parameters:
	pin_def		: int32 - pin_number or pin_group identifier .
	set_pin_state	: enum - set pin_state LS_LOW, LS_HIGH, or LS_OFF.
	test_pin_state	: enum - expected pin_state LS_FLOAT, LS_LOW, LS_HIGH, or LS_VALID_LEVEL.
   Returned:
	TRUE if passed or FALSE if error occured. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* logic_wf/3gl directory */
/* ***************************************************************************** */
/*   Routine: set_pins()
   Purpose: Set low speed state of pins.
   Parameters:
	pin_def		: int32 - pin_number or pin_group identifier .
	pin_state	: int32 or enum - pin_state identifier LS_OFF, LS_LOW, LS_HIGH.
   Returned:
	none. */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Routine: get_set_pins()
   Purpose: Get low speed driver state of pins.
   Parameters:
	pin_def		: int32 - pin_number or pin_group identifier .
	pin_state	: int32 * or enum * - pointer to pin_state identifier LS_OFF, LS_LOW, LS_HIGH, or TR_MULTI_INT.
   Returned:
	TRUE if passed or FALSE if error occured. */
/* ***************************************************************************** */
boolean get_set_pins(int32 pin_def, ev_RTLS_pin_states *pin_state, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
boolean get_set_pins(int32 pin_def, ev_RTLS_pin_states *pin_state, int minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);
boolean get_set_pins(int32 pin_def, ev_RTLS_pin_states *pin_state, const char *minor_id, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=FALSE);

/* ***************************************************************************** */
/* ***************************************************************************** */
/* UTILITY
   *****************************************************************************   
   Routine: set_default_mode()
   Purpose: setup pin_mode aspects of DUT using enVision data .
   Parameters:
	state		: ev_RTLS_on_off - CONN to connect or DISCONN to disconnect.
   Returned:
	none.   
   ***************************************************************************** */

/* ***************************************************************************** */

#endif		/* __cplusplus */
#endif		/* ifndef RTLS_STUBS_H */

