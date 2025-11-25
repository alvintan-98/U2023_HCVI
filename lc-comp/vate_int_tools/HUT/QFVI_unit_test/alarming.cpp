//==============================================================================
// alarming.cpp (User function)
//
//	void alarming_user_init(test_function& func)
//	void alarming(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "alarming.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void alarming_user_init(test_function& func)
{
	alarming_params *ours;
	ours = (alarming_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void alarming(test_function& func)
{
	// The two lines below must be the first two in the function.
	alarming_params *ours;
	ours = (alarming_params *)func.params;

	hw.vi->disable_alarm_checking();

	hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	msBool st_alarm_1(pin.force_h);
	msBool st_i_limit_1(pin.force_h);
	msBool st_v_alarm_1(pin.force_h);
	msBool st_alarm_2(pin.force_h);
	msBool st_i_limit_2(pin.force_h);
	msBool st_v_alarm_2(pin.force_h);
	msBool st_alarm_3(pin.force_h);
	msBool st_i_limit_3(pin.force_h);
	msBool st_v_alarm_3(pin.force_h);
	msBool st_alarm_4(pin.force_h);
	msBool st_i_limit_4(pin.force_h);
	msBool st_v_alarm_4(pin.force_h);

	double v1 = ours->v1;
	double v2 = ours->v2;
	double vrange = ours->vrange;
	double iclamp_lo = ours->iclamp_lo;
	double iclamp_hi = ours->iclamp_hi;
	double i1 = ours->i1;
	double i2 = ours->i2;
	double irange = ours->irange;
	double vclamp_lo = ours->vclamp_lo;
	double vclamp_hi = ours->vclamp_hi;

	hw.relay->close(pin_group.group_conf1);					// QFVI channels structured as four independent supplies
	UF.Timer.Delay(0.1);
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	UF.Timer.Delay(0.001);

	
// calling force_v() - no alarm condition.

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(3e-3);
	hw.vi->clear_alarm_status(pin.force_h);
	hw.vi->force_v(pin.force_h, v1, vrange, iclamp_lo, iclamp_hi);
	//hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(3e-3);
	hw.vi->clear_alarm_status(pin.force_h);
	hw.vi->force_v(pin.force_h, v1, vrange, iclamp_lo, iclamp_hi);
	UF.Timer.Delay(3e-3);
	hw.vi->did_alarm_occur(pin.force_h, st_alarm_1);
	hw.vi->did_current_limit_occur(pin.force_h, st_i_limit_1);
	hw.vi->did_voltage_alarm_occur(pin.force_h, st_v_alarm_1);

	hw.vi->clear_alarm_status(pin.force_h);


// calling force_v() - alarm condition
	hw.vi->force_v(pin.force_h, v2, vrange, iclamp_lo, iclamp_hi);
	UF.Timer.Delay(3e-3);
	hw.vi->clear_alarm_status(pin.force_h);
	hw.vi->force_v(pin.force_h, v2, vrange, iclamp_lo, iclamp_hi);
	UF.Timer.Delay(3e-3);
	hw.vi->did_alarm_occur(pin.force_h, st_alarm_2);
	hw.vi->did_current_limit_occur(pin.force_h, st_i_limit_2);
	hw.vi->did_voltage_alarm_occur(pin.force_h, st_v_alarm_2);
	hw.vi->clear_alarm_status(pin.force_h);


// calling force_i() - no alarm condition
	hw.vi->force_i(pin.force_h, i1, irange, vclamp_lo, vclamp_hi);
	UF.Timer.Delay(3e-3);
	hw.vi->clear_alarm_status(pin.force_h);
	hw.vi->force_i(pin.force_h, i1, irange, vclamp_lo, vclamp_hi);
	hw.vi->did_alarm_occur(pin.force_h, st_alarm_3);
	hw.vi->did_current_limit_occur(pin.force_h, st_i_limit_3);
	hw.vi->did_voltage_alarm_occur(pin.force_h, st_v_alarm_3);
	hw.vi->clear_alarm_status(pin.force_h);


// calling force_i() - alarm condition
	hw.vi->force_i(pin.force_h, i2, irange, vclamp_lo, vclamp_hi);
	UF.Timer.Delay(3e-3);
	hw.vi->clear_alarm_status(pin.force_h);
	hw.vi->force_i(pin.force_h, i2, irange, vclamp_lo, vclamp_hi);
	UF.Timer.Delay(3e-3);
	hw.vi->did_alarm_occur(pin.force_h, st_alarm_4);
	hw.vi->did_current_limit_occur(pin.force_h, st_i_limit_4);
	hw.vi->did_voltage_alarm_occur(pin.force_h, st_v_alarm_4);
	hw.vi->clear_alarm_status(pin.force_h);

	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);


	smartDatalog(st_alarm_1, POWER_UNIT, 1, pin.force_h);
	smartDatalog(st_i_limit_1, POWER_UNIT, 2, pin.force_h);
	smartDatalog(st_v_alarm_1, POWER_UNIT, 3, pin.force_h);
	smartDatalog(st_alarm_2, POWER_UNIT, 4, pin.force_h);
	smartDatalog(st_i_limit_2, POWER_UNIT, 5, pin.force_h);
	smartDatalog(st_v_alarm_2, POWER_UNIT, 6, pin.force_h);
	smartDatalog(st_alarm_3, POWER_UNIT, 7, pin.force_h);
	smartDatalog(st_i_limit_3, POWER_UNIT, 8, pin.force_h);
	smartDatalog(st_v_alarm_3, POWER_UNIT, 9, pin.force_h);
	smartDatalog(st_alarm_4, POWER_UNIT, 10, pin.force_h);
	smartDatalog(st_i_limit_4, POWER_UNIT, 11, pin.force_h);
	smartDatalog(st_v_alarm_4, POWER_UNIT, 12, pin.force_h);

}
