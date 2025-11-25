//==============================================================================
// force_v.cpp (User function)
//
//	void force_v_user_init(test_function& func)
//	void force_v(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "force_v.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void force_v_user_init(test_function& func)
{
	force_v_params *ours;
	ours = (force_v_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void force_v(test_function& func)
{
	// The two lines below must be the first two in the function.
	force_v_params *ours;
	ours = (force_v_params *)func.params;

	hw.vi->disable_alarm_checking();
	hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	BOOL status = TRUE;


	msDouble force_v_pos1(pin.force_h);		// positive voltage below clamping region
	msDouble force_v_pos2(pin.force_h);		// positive voltage causes current hi clamping
	msDouble force_v_neg1(pin.force_h);		// negative voltage below clamping region
	msDouble force_v_neg2(pin.force_h);		// negative voltage causes current lo clamping
	msDouble iclamp_hi(pin.force_h);
	msDouble iclamp_lo(pin.force_h);
	double vrange = ours->voltage_range;
	msDouble vval_meas1(pin.sense_h, 5);
	msDouble vval_meas2(pin.sense_h, 5);
	msDouble vval_meas3(pin.sense_h, 5);
	msDouble vval_meas4(pin.sense_h, 5);

	force_v_pos1 = ours->voltage_pos1;
	force_v_pos2 = ours->voltage_pos2;
	force_v_neg1 = ours->voltage_neg1;
	force_v_neg2 = ours->voltage_neg2;
	iclamp_hi = ours->iclamp_hi;
	iclamp_lo = ours->iclamp_lo;


	hw.relay->close(pin_group.group_conf1);					// QFVI channels structured as four independent supplies
	UF.Timer.Delay(0.1);
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	UF.Timer.Delay(0.001);

	// test of force_v() with positive v/i outside of clamping region //////////////////////////
	hw.vi->force_v(pin.force_h, force_v_pos1, vrange, iclamp_lo, iclamp_hi);
	if(!status)
		MessageBox(0, "error in force_v()() function", "force_v()()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(3e-3);
	hw.vi->measure_voltage(pin.sense_h, vval_meas1, 1e-3);
	hw.vi->force_v(pin.force_h, 0.0, vrange, iclamp_lo, iclamp_hi);		// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();// temporary, should be deleted after gate_off has been implemented
	hw.vi->gate_off(pin.force_h);



	// test of force_v() with negative v/i outside of clamping region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be deleted after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be deleted after gate_off has been implemented

	hw.vi->force_v(pin.force_h, force_v_neg1, vrange, iclamp_lo, iclamp_hi);
	if(!status)
		MessageBox(0, "error in force_v()() function", "force_v()()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(3e-3);
	hw.vi->measure_voltage(pin.sense_h, vval_meas2, 1e-3);
	hw.vi->force_v(pin.force_h, 0.0, vrange, iclamp_lo, iclamp_hi);		// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();// temporary, should be deleted after gate_off has been implemented
	hw.vi->gate_off(pin.force_h);
	// test of force_v() with negative v/i outside of clamping region //////////////////////////



	// test of force_v() with positive v/i in iclamp_hi region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be deleted after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be deleted after gate_off has been implemented

	hw.vi->force_v(pin.force_h, force_v_pos2, vrange, iclamp_lo, iclamp_hi);
	if(!status)
		MessageBox(0, "error in force_v()() function", "force_v()()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(3e-3);
	hw.vi->measure_voltage(pin.sense_h, vval_meas3, 1e-3);
	hw.vi->force_v(pin.force_h, 0.0, vrange, iclamp_lo, iclamp_hi);		// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);	
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();// temporary, should be deleted after gate_off has been implemented
	hw.vi->gate_off(pin.force_h);
	// test of force_v() with positive v/i in iclamp_hi region //////////////////////////



	// test of force_v() with negative v/i in iclamp_lo region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be eliminated after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be eliminated after gate_off has been implemented

	hw.vi->force_v(pin.force_h, force_v_neg2, vrange, iclamp_lo, iclamp_hi);
	if(!status)
		MessageBox(0, "error in force_v()() function", "force_v()()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(3e-3);
	hw.vi->measure_voltage(pin.sense_h, vval_meas4, 1e-3);
	hw.vi->force_v(pin.force_h, 0.0, vrange, iclamp_lo, iclamp_hi);		// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);// temporary, should be deleted after gate_off has been implemented
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.vi->gate_off(pin.force_h);
	// test of force_v() with negative v/i in iclamp_lo region //////////////////////////


	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);

	smartDatalog(vval_meas1, POWER_UNIT, 1, pin.sense_h);
	smartDatalog(vval_meas2, POWER_UNIT, 2, pin.sense_h);
	smartDatalog(vval_meas3, POWER_UNIT, 3, pin.sense_h);
	smartDatalog(vval_meas4, POWER_UNIT, 4, pin.sense_h);
}
