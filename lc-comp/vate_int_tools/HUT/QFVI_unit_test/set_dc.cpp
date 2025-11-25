//==============================================================================
// set_dc.cpp (User function)
//
//	void set_dc_user_init(test_function& func)
//	void set_dc(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_dc.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_dc_user_init(test_function& func)
{
	set_dc_params *ours;
	ours = (set_dc_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_dc(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_dc_params *ours;
	ours = (set_dc_params *)func.params;

	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	BOOL status = TRUE;


	msDouble force_volt_smart(pin.force_h);
	msDouble force_current_smart(pin.force_h);
	double vrange = ours->voltage_range;
	double irange = ours->current_range;
	msDouble vval_meas(pin.sense_h);
	msDouble ival_meas(pin.sense_h);

	if(UF.Site.IsSiteActive(1))force_volt_smart.set_site_pin_value(1, pin.force_h, ours->voltage_on_site1);
	if(UF.Site.IsSiteActive(2))force_volt_smart.set_site_pin_value(2, pin.force_h, ours->voltage_on_site2);
	if(UF.Site.IsSiteActive(3))force_volt_smart.set_site_pin_value(3, pin.force_h, ours->voltage_on_site3);
	if(UF.Site.IsSiteActive(4))force_volt_smart.set_site_pin_value(4, pin.force_h, ours->voltage_on_site4);
	force_current_smart.set_value(ours->current);

	hw.relay->close(pin_group.group_conf1); // QFVI channels structured as four independent supplies
	UF.Timer.Delay(0.1);


	//test of set_dc with smart vars /////////////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);
	UF.Timer.Delay(0.001);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	status = hw.vi->set_dc(pin.force_h, force_volt_smart, vrange, force_current_smart, irange);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.vi->measure_voltage(pin.sense_h, vval_meas, 1e-3);
	hw.vi->measure_current(pin.sense_h, ival_meas, 1e-3);

	status = hw.vi->set_dc(pin.force_h, 0.0, 0.0);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.QFVI->initialize(alias.QFVI_2);


	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	// test of set_dc with double vars ////////////////////////////////
	double force_voltage_double = 2;
	double force_current_double = 1e-2;

	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);
	UF.Timer.Delay(0.001);

	status = hw.vi->set_dc(pin.force_h, force_voltage_double, vrange, force_current_double, irange);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.vi->measure_voltage(pin.sense_h, vval_meas, 1e-3);
	hw.vi->measure_current(pin.sense_h, ival_meas, 1e-3);

	status = hw.vi->set_dc(pin.force_h, 0.0, 0.0);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.QFVI->initialize(alias.QFVI_2);

	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();

	//test of set_dc with smart vars and autorange ////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);
	UF.Timer.Delay(0.001);

	status = hw.vi->set_dc(pin.force_h, force_volt_smart, force_current_smart);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.vi->measure_voltage(pin.sense_h, vval_meas, 1e-3);
	hw.vi->measure_current(pin.sense_h, ival_meas, 1e-3);

	status = hw.vi->set_dc(pin.force_h, 0.0, 0.0);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.QFVI->initialize(alias.QFVI_2);

	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();

	//test of set_dc with double vars with auto range /////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);
	UF.Timer.Delay(0.001);

	status = hw.vi->set_dc(pin.force_h, force_voltage_double, force_current_double);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.vi->measure_voltage(pin.sense_h, vval_meas, 1e-3);
	hw.vi->measure_current(pin.sense_h, ival_meas, 1e-3);

	status = hw.vi->set_dc(pin.force_h, 0.0, 0.0);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);


	smartDatalog(vval_meas, POWER_UNIT, 1, pin.sense_h);
	smartDatalog(ival_meas, POWER_UNIT, 2, pin.sense_h);
	smartDatalog(vval_meas, POWER_UNIT, 3, pin.sense_h);
	smartDatalog(ival_meas, POWER_UNIT, 4, pin.sense_h);
	smartDatalog(vval_meas, POWER_UNIT, 5, pin.sense_h);
	smartDatalog(ival_meas, POWER_UNIT, 6, pin.sense_h);
	smartDatalog(vval_meas, POWER_UNIT, 7, pin.sense_h);
	smartDatalog(ival_meas, POWER_UNIT, 8, pin.sense_h);
}
