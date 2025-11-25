//
// Copyright (C) Trillium A Division of LTX 2011
//               ALL RIGHTS RESERVED
//
// Author: Stuart Nelson
// Module: unetics.h
//
// History:
//    9/15/11  SHN  Initial version

// These functions have the same names as the old enVision etics.  However, in Unison, the new unetic
// lives in /vobs/idrivers/serdes/diag and will perform UTL language statements to achieve the same
// result as the old etic.
// These functions are only intended to be used by diags.  These should not be used by any new diags,
// instead, any new diags should use the UTL language statements directly.
//
// When an old etic is to be replaced,
//   - remove the function definition from /vobs/src/phase_exec_lib/etic/EVe_*.cxx
//   - move the declaration from /vobs/src/phase_exec_lib/include/etic/EVe_*.hxx to this file.
//   - add #include </vobs/src/pahse_exec_lib/include/etic/unetics.h> to the .hxx file
//   - add the new unetic function to /vobs/idrivers/x/diag/x_diag_driver.cxx
//

#ifndef UNETICS_H
#define UNETICS_H

#include <rtls_bit_codes.h>
//#include <EV_Pgid.hxx>         // these cause compilation errors to messy to track down and fix
//#include <etic/MinorId.hxx>    // so instead, use forward declaration and extern where necessary

class EV_Pgid;
class ev_multi_float;

void serdes_connect_pins( const EV_Pgid& pin_def,
						  //const unsigned pin_def,
						  ev_RTLS_serdes_relays relay_cntl,
						  float delay);/*,
						  const char *source_file = NULL,
						  unsigned32 line_num = 0,
						  boolean param_check = FALSE);
									   */

void serdes_disconnect_pins( const EV_Pgid &pin_def,
                             ev_RTLS_serdes_relays relay_cntl,
                             float delay = TR_NO_FLOAT);

void serdes_levels(	const EV_Pgid &pin_def,
					tr_float_t vil,
					tr_float_t vih,
					tr_float_t vob	,
					tr_float_t vcom,
					tr_float_t emphasis,
					tr_float_t vod,
					tr_float_t vref,
					tr_float_t equalization);/*,
					//const ev_MinorId& minor_id = ev_MinorId::NIL,  
					const ev_MinorId& minor_id = NIL,  
					const char *source_file = NULL,
					unsigned32 line_num = 0);
											 */
void serdes_voltage_ppmu( const EV_Pgid &pin_def,
						  const ev_multi_float &value,
						  float v_range,
						  float i_range,
						  float clamp_lo,
						  float clamp_hi,
						  ev_RTLS_on_off state,
						  float delay);

void serdes_current_ppmu( const EV_Pgid        &pin_def,
						  const ev_multi_float &value,
						  float            i_range,
						  float            v_range,
						  float            v_lim_lo,
						  float            v_lim_hi,
						  ev_RTLS_on_off        state,
						  float            delay);

const ev_multi_float & measure_serdes_current_ppmu(	const EV_Pgid       &pin_def,
													float                i_range,
													int32                 averages,
													ev_RTLS_on_off        state,
													ev_RTLS_meas_method   method,
													float            delay);//,
/*									const ev_MinorId&     minor_id = ev_MinorId::NIL,
									const char           *source_file = __FILE__,
									unsigned32            line_num = __LINE__
									);
*/

const ev_multi_float & measure_serdes_voltage_ppmu(	const EV_Pgid &pin_def,
													float v_range,
													int32 averages,
													ev_RTLS_on_off state,
													float delay); //,
/*					const ev_MinorId&  minor_id = ev_MinorId::NIL,
					const char*        source_file = __FILE__,
					unsigned32         line_num = __LINE__ );
*/

void serdes_pin_mode( const EV_Pgid& pin_def,
					  ev_RTLS_serdes_drv_mode drive_mode,
					  ev_RTLS_serdes_cmp_mode compare_mode,
					  ev_RTLS_serdes_load_mode load_mode,
					  ev_RTLS_serdes_vcom_mode vcmon_mode,
					  ev_RTLS_serdes_jitter_mode jitter_mode);

#endif // #ifndef UNETICS_H
