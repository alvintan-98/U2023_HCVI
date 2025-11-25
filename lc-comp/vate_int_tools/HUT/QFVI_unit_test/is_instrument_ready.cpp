//==============================================================================
// is_instrument_ready.cpp (User function)
//
//	void is_instrument_ready_user_init(test_function& func)
//	void is_instrument_ready(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "is_instrument_ready.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void is_instrument_ready_user_init(test_function& func)
{
	is_instrument_ready_params *ours;
	ours = (is_instrument_ready_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void is_instrument_ready(test_function& func)
{
	// The two lines below must be the first two in the function.
	is_instrument_ready_params *ours;
	ours = (is_instrument_ready_params *)func.params;

	hw.vi->disable_alarm_checking();
	hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();

	msDouble meas1(pin.sense_h);
	msDouble force_volt_smart(pin.force_h);
	msDouble force_current_smart(pin.force_h);
	msBool status(pin.force_h);
	double meas_holdoff = 0.01;
	double clearance = 0.25;
	int test_number =0;
	double volt_ranges[6]= {1,2.5,5.0,10.0,25.0,60};
	hw.relay->close(pin_group.group_conf1);					// QFVI channels structured as four independent supplies
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	hw.vi->set_power_region(pin.force_h,-25,+25);
	//UF.Timer.Delay(0.5);
	hw.vi->set_power_region(pin.force_h,-1.0,60.0);
	hw.vi->is_instrument_ready(pin.force_h,0,status); //should be "not ready"
	smartDatalog(status, POWER_UNIT,1,pin.force_h);
	UF.Timer.Delay(0.5);
	hw.vi->is_instrument_ready(pin.force_h,1e-6,status); //should be "ready"
	smartDatalog(status, POWER_UNIT,2,pin.force_h);

	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);


}
