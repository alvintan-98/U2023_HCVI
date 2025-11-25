//==============================================================================
// connect_disconnect.cpp (User function)
//
//	void connect_disconnect_user_init(test_function& func)
//	void connect_disconnect(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "connect_disconnect.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void connect_disconnect_user_init(test_function& func)
{
	connect_disconnect_params *ours;
	ours = (connect_disconnect_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void connect_disconnect(test_function& func)
{
	// The two lines below must be the first two in the function.
	connect_disconnect_params *ours;
	ours = (connect_disconnect_params *)func.params;

	hw.vi->disable_alarm_checking();
	BOOL status = TRUE;

	hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);

	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	msDouble force_volt(pin.force_h);
	msDouble force_current(pin.force_h);
	msDouble vval_meas(pin.sense_h);
	msDouble ival_meas(pin.sense_h);


	if(UF.Site.IsSiteActive(1))  force_volt.set_site_pin_value(1, pin.force_h, ours->voltage_on_site1);
	if(UF.Site.IsSiteActive(2)) force_volt.set_site_pin_value(2, pin.force_h, ours->voltage_on_site2);
	if(UF.Site.IsSiteActive(3)) force_volt.set_site_pin_value(3, pin.force_h, ours->voltage_on_site3);
	if(UF.Site.IsSiteActive(4)) force_volt.set_site_pin_value(4, pin.force_h, ours->voltage_on_site4);
	force_current.set_value(ours->current);

	// test of connect()
	hw.relay->close(pin_group.group_conf1);
	UF.Timer.Delay(0.1);

	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);
	UF.Timer.Delay(0.01);

	status = hw.vi->set_dc(pin.force_h, force_volt, force_current);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.vi->measure_voltage(pin.sense_h, vval_meas, 1e-3);
	hw.vi->measure_current(pin.sense_h, ival_meas, 1e-3);

	status = hw.vi->set_dc(pin.force_h, 0.0, 0.0);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	smartDatalog(vval_meas, POWER_UNIT, 1, pin.sense_h);
	smartDatalog(ival_meas, POWER_UNIT, 2, pin.sense_h);
	// test of connect()


	// test of disconnect()
	hw.vi->disconnect(pin_group.group_qfvi_all_forces_senses);

	status = hw.vi->set_dc(pin.force_h, force_volt, force_current);
	if(!status)
		MessageBox(0, "error in set_dc() function", "set_dc()", MB_OK);

	hw.vi->measure_voltage(pin.sense_h, vval_meas, 1e-3);
	hw.vi->measure_current(pin.sense_h, ival_meas, 1e-3);

	smartDatalog(vval_meas, POWER_UNIT, 3, pin.sense_h);
	smartDatalog(ival_meas, POWER_UNIT, 4, pin.sense_h);
	// test of disconnect()


	hw.vi->set_dc(pin.force_h, 0.0, 0.0);
	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
	
}
