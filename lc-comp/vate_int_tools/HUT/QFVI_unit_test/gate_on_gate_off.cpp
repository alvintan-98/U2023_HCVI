//==============================================================================
// gate_on_gate_off.cpp (User function)
//
//	void gate_on_gate_off_user_init(test_function& func)
//	void gate_on_gate_off(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "gate_on_gate_off.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void gate_on_gate_off_user_init(test_function& func)
{
	gate_on_gate_off_params *ours;
	ours = (gate_on_gate_off_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void gate_on_gate_off(test_function& func)
{
	// The two lines below must be the first two in the function.
	gate_on_gate_off_params *ours;
	ours = (gate_on_gate_off_params *)func.params;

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
	msDouble pulse_meas3(pin.sense_h);
	msDouble pulse_measOn(pin.sense_h);
	msDouble pulse_measOff(pin.sense_h);
	double pulse_voltage = ours->pulse_v;
	double pulse_voltage_range = ours->pulse_vrange;
	double pulse_current = ours->pulse_i;
	double pulse_current_range = ours->pulse_iramge;
	double pulse_width = ours->pulse_width;
	double meas_pulse_holdoff = 0.5*pulse_width;
	//hw.vi->set_gate_off_mode(pin.force_h,VI_GATE_OFF_HIGH_Z);
	hw.relay->close(pin_group.group_conf1);					// QFVI channels structured as four independent supplies
	UF.Timer.Delay(0.1);
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	UF.Timer.Delay(0.001);
	hw.vi->setup_gate(pin.force_h, pulse_voltage, pulse_voltage_range, pulse_current, pulse_current_range, pulse_width);
	msBool status(pin.force_h);
	hw.vi->is_instrument_ready(pin.force_h, 0.05, status);

	int status_val_1 = 1;
	int status_val_2 = 1;
	int status_val_3 = 1;
	int status_val_4 = 1;
	if(UF.Site.IsSiteActive(1))status.get_site_pin_sample_value(1, pin.force_h, 0, &status_val_1);
	if(UF.Site.IsSiteActive(2))status.get_site_pin_sample_value(2, pin.force_h, 0, &status_val_2);
	if(UF.Site.IsSiteActive(3))status.get_site_pin_sample_value(3, pin.force_h, 0, &status_val_3);
	if(UF.Site.IsSiteActive(4))status.get_site_pin_sample_value(4, pin.force_h, 0, &status_val_4);

	if(!status_val_1)
		MessageBox(0, "error in is_instrument_ready() function", "is_instrument_ready()", MB_OK);
	if(!status_val_1)
		MessageBox(0, "error in is_instrument_ready() function", "is_instrument_ready()", MB_OK);
	if(!status_val_1)
		MessageBox(0, "error in is_instrument_ready() function", "is_instrument_ready()", MB_OK);
	if(!status_val_1)
		MessageBox(0, "error in is_instrument_ready() function", "is_instrument_ready()", MB_OK);



	hw.vi->measure_voltage(pin.sense_h, pulse_meas1, meas_pulse_holdoff);
	//hw.vi->force_v(pin.force_h, 10.0, 10, -0.01, 0.01);
	hw.vi->gate_on(pin.force_h);

	//UF.Timer.Delay(0.5*pulse_width);
	hw.vi->measure_voltage(pin.sense_h, pulse_meas2,meas_pulse_holdoff);//meas_pulse_holdoff

	UF.Timer.Delay(0.5*pulse_width);
	hw.vi->measure_voltage(pin.sense_h, pulse_meas3, meas_pulse_holdoff);
	hw.vi->gate_off(pin.force_h);
	//check gate_on / gate_off in continues mode

	hw.vi->set_dc(pin.force_h,pulse_voltage,pulse_voltage_range,pulse_current,pulse_current_range);
	UF.Timer.Delay(0.1);

	hw.vi->gate_off(pin.force_h);
	hw.vi->measure_voltage(pin.sense_h, pulse_measOff, meas_pulse_holdoff);
	hw.vi->set_dc(pin.force_h,pulse_voltage,pulse_voltage_range,pulse_current,pulse_current_range);
	hw.vi->measure_voltage(pin.sense_h, pulse_measOn, meas_pulse_holdoff);
	hw.vi->gate_off(pin.force_h);
	if(UF.Site.IsSiteActive(1)) 
	{
		UF.DataLog.SetSubtestLimitMinMaxDouble(5,1,1,pulse_voltage*0.8,pulse_voltage*1.2);
		UF.DataLog.SetSubtestLimitMinMaxDouble(2,1,1,pulse_voltage*0.8,pulse_voltage*1.2);
	}

	if(UF.Site.IsSiteActive(2))
	{
		UF.DataLog.SetSubtestLimitMinMaxDouble(5,2,1,pulse_voltage*0.8,pulse_voltage*1.2);
		UF.DataLog.SetSubtestLimitMinMaxDouble(2,2,1,pulse_voltage*0.8,pulse_voltage*1.2);
	}

	if(UF.Site.IsSiteActive(3))
	{
		UF.DataLog.SetSubtestLimitMinMaxDouble(5,3,1,pulse_voltage*0.8,pulse_voltage*1.2);
		UF.DataLog.SetSubtestLimitMinMaxDouble(2,3,1,pulse_voltage*0.8,pulse_voltage*1.2);
	}
	if(UF.Site.IsSiteActive(4))
	{
		UF.DataLog.SetSubtestLimitMinMaxDouble(5,4,1,pulse_voltage*0.8,pulse_voltage*1.2);
		UF.DataLog.SetSubtestLimitMinMaxDouble(2,4,1,pulse_voltage*0.8,pulse_voltage*1.2);
	}


	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);

	smartDatalog(pulse_meas1, POWER_UNIT, 1, pin.sense_h);
	smartDatalog(pulse_meas2, POWER_UNIT, 2, pin.sense_h);
	smartDatalog(pulse_meas3, POWER_UNIT, 3, pin.sense_h);
	smartDatalog(pulse_measOff, POWER_UNIT, 4, pin.sense_h);
	smartDatalog(pulse_measOn, POWER_UNIT, 5, pin.sense_h);

}
