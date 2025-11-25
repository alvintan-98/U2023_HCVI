//==============================================================================
// measure_diff_voltage.cpp (User function)
//
//	void measure_diff_voltage_user_init(test_function& func)
//	void measure_diff_voltage(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "measure_diff_voltage.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void measure_diff_voltage_user_init(test_function& func)
{
	measure_diff_voltage_params *ours;
	ours = (measure_diff_voltage_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void measure_diff_voltage(test_function& func)
{
	// The two lines below must be the first two in the function.
	measure_diff_voltage_params *ours;
	ours = (measure_diff_voltage_params *)func.params;
////////////////////////////////////////////////////////////////////////////////////////
//	Connect channel.
//	Force voltage on the channel
//	Measure voltage on ForceA, MeasHi and MeasLo pins
//	Call measure_diff_voltage() HF_MH, HF_ML, MH_ML, and ML_MH and compare results
//	Use measure_diff_voltage() with defind ranges and without it.
//	Use measure_diff_voltage() average and with multiple samples
/////////////////////////////////////////////////////////////////////////////////////////
	printf("\n measure_diff_voltage\n");
	int test_no = 1;
	msDouble meas_v_hv(pin_group.ForceHi, 10);
	msDouble meas_v_mh(pin_group.MeasHi, 10);
	msDouble meas_v_ml(pin_group.MeasLo, 10);
	msDouble force_v(pin_group.ForceHi, 10);
	double v_range;
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 3e-3;
	double holdoff = 1000e-6;
	stop_message = true;
	hw.vi->disable_alarm_checking();
	hw.vi->connect(pin_group.ForceAndMeas);
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		//1-2
		force_v = 100.0; 
		v_range = 125.0;
		hw.vi->force_v(pin_group.ForceHi,force_v, v_range);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, holdoff,v_range);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//3-4
		hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, holdoff,v_range);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
		//5-6
		hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, holdoff,v_range);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
		//7-8

		hw.vi->measure_diff_voltage(pin_group.ForceHi,pin_group.MeasHi, meas_v_hv,v_range, holdoff);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//9-10
		hw.vi->measure_diff_voltage(pin_group.ForceHi,pin_group.MeasLo, meas_v_hv, v_range, holdoff);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
		//11-12
		hw.vi->measure_diff_voltage(pin_group.MeasHi,pin_group.MeasLo, meas_v_mh, v_range, holdoff);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.MH_2);
		//13-14
		hw.vi->measure_diff_voltage(pin_group.MeasLo,pin_group.MeasHi, meas_v_ml, v_range, holdoff);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
		hw.vi->force_v(pin_group.ForceHi,0);
		hw.vi->disconnect(pin_group.All_pins);
	
	}
	else
	{
		{
			sprintf(msg, "Measure_diff_voltage. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
