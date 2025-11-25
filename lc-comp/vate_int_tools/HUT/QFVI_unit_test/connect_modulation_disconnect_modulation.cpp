//==============================================================================
// connect_modulation_disconnect_modulation.cpp (User function)
//
//	void connect_modulation_disconnect_modulation_user_init(test_function& func)
//	void connect_modulation_disconnect_modulation(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "connect_modulation_disconnect_modulation.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void connect_modulation_disconnect_modulation_user_init(test_function& func)
{
	connect_modulation_disconnect_modulation_params *ours;
	ours = (connect_modulation_disconnect_modulation_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void connect_modulation_disconnect_modulation(test_function& func)
{
	// The two lines below must be the first two in the function.
	connect_modulation_disconnect_modulation_params *ours;
	ours = (connect_modulation_disconnect_modulation_params *)func.params;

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
	double meas_pulse_holdoff = 0.01;
	double clearance = 0.25;
	//////double volt_ranges[6]= {1,2.5,5.0,10.0,25.0,60};
	//////hw.relay->close(pin_group.group_conf1);					// QFVI channels structured as four independent supplies
	//////hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	////////UF.Timer.Delay(0.1);
	//////
	//////for (int meas_V_range =0; meas_V_range < 6; meas_V_range++)
	//////{
	//////	int test_number = meas_V_range+1;
	//////	force_volt_smart.set_site_pin_value(1, pin.force_h, volt_ranges[meas_V_range]*0.2);
	//////	force_volt_smart.set_site_pin_value(2, pin.force_h, volt_ranges[meas_V_range]*0.4);
	//////	force_volt_smart.set_site_pin_value(3, pin.force_h, volt_ranges[meas_V_range]*0.6);
	//////	force_volt_smart.set_site_pin_value(4, pin.force_h, volt_ranges[meas_V_range]*0.8);
	//////	force_current_smart.set_value(0.1);

	//////	hw.vi->set_dc(pin.force_h,force_volt_smart,force_current_smart);

	//////	hw.vi->measure_voltage(pin.sense_h, meas1, meas_pulse_holdoff,volt_ranges[meas_V_range]);
	//////	
	//////	UF.DataLog.SetSubtestLimitMinMaxDouble(test_number,1,1,volt_ranges[meas_V_range]*0.2*(1- clearance),volt_ranges[meas_V_range]*0.2*(1+ clearance));
	//////	UF.DataLog.SetSubtestLimitMinMaxDouble(test_number,2,1,volt_ranges[meas_V_range]*0.4*(1- clearance),volt_ranges[meas_V_range]*0.4*(1+ clearance));
	//////	UF.DataLog.SetSubtestLimitMinMaxDouble(test_number,3,1,volt_ranges[meas_V_range]*0.6*(1- clearance),volt_ranges[meas_V_range]*0.6*(1+ clearance));
	//////	UF.DataLog.SetSubtestLimitMinMaxDouble(test_number,4,1,volt_ranges[meas_V_range]*0.8*(1- clearance),volt_ranges[meas_V_range]*0.8*(1+ clearance));
	//////		
	//////	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	//////}

	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
}
