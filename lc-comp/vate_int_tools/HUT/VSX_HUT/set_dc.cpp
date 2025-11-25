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
////////////////////////////////////////////////////////////////////////////////////////
//	1.Call force_v() with several voltage values with range and without range definition. 
//	2.Measure voltage value on the Force pin.
//	3.Compare measured voltage value with forced value.
////////////////////////////////////////////////////////////////////////////////////////
	printf("\n set_dc\n");
	int test_no = 1;
	msDouble meas_v_hv(pin_group.ForceHi, 10);
	msDouble force_v(pin_group.ForceHi, 10);
	double v_range;
	msDouble current(pin_group.ForceHi, 10);
	msBool   status(pin_group.ForceHi);
	double settlingTime = 2e-3;
	double voltmeterDelay = 500e-6;
	char     msg[256] = {0};
	current = 1e-3;
	stop_message = true;
	hw.vi->disable_alarm_checking();
	hw.vi->set_bandwidth(pin_group.ForceHi, 1600);
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		//1-2. set_dc with double voltage ,range and current definition
		double d_force_v = 100.0; 
		double d_v_range = 125.0;
		double d_current = 1e-3;
		double d_i_range = 10e-3;
		hw.vi->set_dc(pin_group.ForceHi,d_force_v, d_v_range,d_current,d_i_range);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//3-4
		d_force_v = 1000.0; 
		d_v_range = 1250.0;
		hw.vi->set_dc(pin_group.ForceHi,d_force_v, d_v_range,d_current,d_i_range);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);

		//5-6 set_dc with double voltage and current, autorange
		d_force_v = 100.0; 
		d_current = 1e-3;
		hw.vi->set_dc(pin_group.ForceHi,d_force_v,d_current);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//7-8
		d_force_v = 1000.0; 
		d_v_range = 1250.0;
		hw.vi->set_dc(pin_group.ForceHi,d_force_v,d_current);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);

		//9-10.set_dc with msDouble voltage ,current and range definition
		force_v = 100.0; 
		v_range = 125.0;
		current =1e-3;
		hw.vi->set_dc(pin_group.ForceHi,force_v, v_range,current,d_i_range);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//11-12
		force_v = 1000.0; 
		v_range = 1250.0;
		hw.vi->set_dc(pin_group.ForceHi,force_v, v_range,current,d_i_range);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//13-14.set_dc with msDouble voltage and current and autorange
		force_v = 100.0; 
		current =1e-3;
		hw.vi->set_dc(pin_group.ForceHi,force_v,current);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//15-16
		force_v = 1000.0; 
		hw.vi->set_dc(pin_group.ForceHi,force_v,current);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//
		hw.vi->force_v(pin_group.ForceHi,0);
		hw.vi->disconnect(pin_group.All_pins);
	}
	else
	{
		{
			sprintf(msg, "Set_dc. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
