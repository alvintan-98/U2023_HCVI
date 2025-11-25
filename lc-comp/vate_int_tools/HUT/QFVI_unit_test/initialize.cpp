//==============================================================================
// initialize.cpp (User function)
//
//	void initialize_user_init(test_function& func)
//	void initialize(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "initialize.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void initialize_user_init(test_function& func)
{
	initialize_params *ours;
	ours = (initialize_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void initialize(test_function& func)
{
	// The two lines below must be the first two in the function.
	initialize_params *ours;
	ours = (initialize_params *)func.params;

	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
    hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->clear_alarm_status();
	short test_number;
	msBool status(pin.force_h);
	msDouble meas1(pin.sense_h);
	msDouble force_volt_smart(pin.force_h);
	msDouble force_current_smart(pin.force_h);
	double meas_pulse_holdoff = 0.01;
	//check allarms status
	test_number = 1;
	hw.vi->did_alarm_occur(pin.force_h,status);
	smartDatalog(status, POWER_UNIT,test_number,pin.force_h);
	test_number++;
	//check voltage and current without connection
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_pulse_holdoff);
	smartDatalog(status, POWER_UNIT,test_number,pin.force_h);
	test_number++;

	hw.vi->measure_current(pin.sense_h, meas1, meas_pulse_holdoff);
	smartDatalog(status, POWER_UNIT,test_number,pin.force_h);
	test_number++;
	//check voltage and current with connected channel and gate on without load
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin_group.group_qfvi_all_forces_senses);
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	hw.vi->gate_on(pin.force_h);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_pulse_holdoff);
	smartDatalog(status, POWER_UNIT,test_number,pin.force_h);
	test_number++;

	hw.vi->measure_current(pin.sense_h, meas1, meas_pulse_holdoff);
	smartDatalog(status, POWER_UNIT,test_number,pin.force_h);
	test_number++;
	//check voltage and current with loads 1kOm

	hw.relay->close(pin_group.group_conf1);					// QFVI channels structured as four independent supplies

	hw.vi->measure_voltage(pin.sense_h, meas1, meas_pulse_holdoff);
	smartDatalog(status, POWER_UNIT,test_number,pin.force_h);
	test_number++;

	hw.vi->measure_current(pin.sense_h, meas1, meas_pulse_holdoff);
	smartDatalog(status, POWER_UNIT,test_number,pin.force_h);
	test_number++;
	
	//check gateOff
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_pulse_holdoff);
	smartDatalog(status, POWER_UNIT,test_number,pin.force_h);
	test_number++;

	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
}
