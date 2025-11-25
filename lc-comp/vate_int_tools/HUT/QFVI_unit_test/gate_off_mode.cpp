//==============================================================================
// gate_off_mode.cpp (User function)
//
//	void gate_off_mode_user_init(test_function& func)
//	void gate_off_mode(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "gate_off_mode.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void gate_off_mode_user_init(test_function& func)
{
	gate_off_mode_params *ours;
	ours = (gate_off_mode_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void gate_off_mode(test_function& func)
{
	// The two lines below must be the first two in the function.
	gate_off_mode_params *ours;
	ours = (gate_off_mode_params *)func.params;
	hw.vi->disable_alarm_checking();
	hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	msDouble pulse_meas1(pin.sense_h); 
	msDouble pulse_meas2(pin.sense_h);
	UF.Timer.Delay(0.1);
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	hw.vi->set_dc(pin.force_h,10.0,1.0);
	UF.Timer.Delay(0.001);
	hw.vi->set_gate_off_mode(pin.force_h,VI_GATE_OFF_HIGH_Z);
	UF.Timer.Delay(0.2);
	hw.vi->gate_off(pin.force_h);
	hw.vi->measure_voltage(pin.sense_h, pulse_meas1, 0.1);
	hw.vi->set_gate_off_mode(pin.force_h,VI_GATE_OFF_LOW_Z);
	UF.Timer.Delay(0.001);
	UF.Timer.Delay(0.1);
	hw.vi->gate_off(pin.force_h);

	hw.vi->measure_voltage(pin.sense_h, pulse_meas2, 0.1);

	smartDatalog(pulse_meas2, POWER_UNIT, 1, pin.sense_h);
	smartDatalog(pulse_meas1, POWER_UNIT, 2, pin.sense_h);


	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);




}
