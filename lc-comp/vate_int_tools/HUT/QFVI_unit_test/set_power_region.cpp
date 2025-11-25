//==============================================================================
// set_power_region.cpp (User function)
//
//	void set_power_region_user_init(test_function& func)
//	void set_power_region(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_power_region.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_power_region_user_init(test_function& func)
{
	set_power_region_params *ours;
	ours = (set_power_region_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_power_region(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_power_region_params *ours;
	ours = (set_power_region_params *)func.params;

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
	double meas_holdoff = 0.01;
	double clearance = 0.25;
	int test_number =0;
	double volt_ranges[6]= {1,2.5,5.0,10.0,25.0,60};
	msDouble iclmp_lo(pin.force_h);
	msDouble iclmp_hi(pin.force_h);
	iclmp_lo = -1;
	iclmp_hi = 1;
	
	hw.relay->close(pin_group.group_conf1);					// QFVI channels structured as four independent supplies
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	
	//power region automatic
	force_current_smart.set_value(1);
	hw.vi->set_power_region_automatic(pin.force_h);
	test_number=1;


	for (int meas_V_range =0; meas_V_range < 6; meas_V_range++)
	{
		force_volt_smart.set_value(volt_ranges[meas_V_range]);
		hw.vi->set_dc(pin.force_h,force_volt_smart,force_current_smart);
		UF.Timer.Delay(0.01);
		hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff,volt_ranges[meas_V_range]);
		smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
		test_number++;
		force_volt_smart.set_value(-volt_ranges[meas_V_range]);
		hw.vi->set_dc(pin.force_h,force_volt_smart,force_current_smart);
		UF.Timer.Delay(0.01);
		hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff,volt_ranges[meas_V_range]);
		smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
		test_number++;
	}

	hw.vi->gate_off(pin.force_h);
	hw.vi->force_v(pin.force_h, 1, 25, -0.5, 0.5);

	//power region +-25V
	hw.vi->set_power_region(pin.force_h, -25.0, 25.0);
	UF.Timer.Delay(0.1);
	force_volt_smart.set_value(-25.0);
	hw.vi->set_dc(pin.force_h, force_volt_smart, 25, force_current_smart, 1.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff, 25.0);
	smartDatalog(meas1, POWER_UNIT, test_number, pin.sense_h);
	test_number++;
	
	force_volt_smart.set_value(25.0);
	hw.vi->set_dc(pin.force_h, force_volt_smart, 25, force_current_smart, 1.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff, 25);
	smartDatalog(meas1, POWER_UNIT, test_number , pin.sense_h);
	test_number++;
	//power region +-25V


	//power region +1V -60V
	hw.vi->set_power_region(pin.force_h, -60.0, 1.0);
	UF.Timer.Delay(0.1);
	force_volt_smart.set_value(1.0);
	hw.vi->set_dc(pin.force_h, force_volt_smart, 2.5, force_current_smart, 1.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff, 1.0);
	smartDatalog(meas1, POWER_UNIT, test_number, pin.sense_h);
	test_number++;

	force_volt_smart.set_value(-60.0);
	hw.vi->set_dc(pin.force_h, force_volt_smart, 60, force_current_smart, 1.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff, 60);
	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	test_number++;
	//power region +1V -60V


	//power region -1V +60V
	hw.vi->set_power_region(pin.force_h, -1.0, 60.0);
	UF.Timer.Delay(0.1);
	force_volt_smart.set_value(-1.0);
	hw.vi->set_dc(pin.force_h, force_volt_smart, 2.5, force_current_smart, 1.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff, 2.5);
	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	test_number++;

	hw.vi->gate_off(pin.force_h);
	force_volt_smart.set_value(60.0);
	hw.vi->set_dc(pin.force_h, force_volt_smart, 60, force_current_smart, 1.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff, 60.0);
	hw.vi->gate_off(pin.force_h);
	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	test_number++;
	//power region -1V +60V


	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);

}
