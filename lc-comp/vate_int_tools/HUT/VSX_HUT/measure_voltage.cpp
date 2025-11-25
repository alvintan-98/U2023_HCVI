//==============================================================================
// measure_voltage.cpp (User function)
//
//	void measure_voltage_user_init(test_function& func)
//	void measure_voltage(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "measure_voltage.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void measure_voltage_user_init(test_function& func)
{
	measure_voltage_params *ours;
	ours = (measure_voltage_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void measure_voltage(test_function& func)
{
	// The two lines below must be the first two in the function.
	measure_voltage_params *ours;
	ours = (measure_voltage_params *)func.params;
////////////////////////////////////////////////////////////////////////////////////////
//	Connect channel
//	Force any voltage value
//	Measure average voltage on the Force, MeasHi and MeasLo pins.
//	Measure multiple samples.
//	Measure with defined range and without range definition
/////////////////////////////////////////////////////////////////////////////////////////
	printf("\n measure_voltage\n");
	int test_no = 1;
	msDouble meas_v_hv(pin_group.ForceHi, 10);
	msDouble meas_v_mh(pin_group.MeasHi, 10);
	msDouble meas_v_ml(pin_group.MeasLo, 10);
	msDouble force_v(pin_group.ForceHi, 10);
	double v_range;
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 2e-3;
	double voltmeterDelay = 500e-6;
	stop_message = true;
	hw.vi->disable_alarm_checking();
	hw.vi->set_bandwidth(pin_group.ForceHi, 1600);
	hw.vi->connect(pin_group.ForceAndMeas);
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		//1-2.Measure with range .
		force_v = 100.0; 
		v_range = 125.0;
		hw.vi->force_v(pin_group.ForceHi,force_v, v_range);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay,v_range);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//3-4
		hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, voltmeterDelay,v_range);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
		//5-6
		hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, voltmeterDelay,v_range);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
		//7-8
		force_v = 1000.0; 
		v_range = 1250.0;
		hw.vi->force_v(pin_group.ForceHi,force_v, v_range);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay,v_range);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//9-10
		hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, voltmeterDelay,v_range);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
		//11-12
		hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, 200e-6,v_range);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
		//measure with autorange
		//13-14
		force_v = 100.0; 
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//15-16
		hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, voltmeterDelay);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
		//17-18
		hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, voltmeterDelay);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
		//19-20
		force_v = 1000.0; 
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, voltmeterDelay);

		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//21-22
		hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, voltmeterDelay);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
		//23-24
		hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, voltmeterDelay);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
		//
		hw.vi->force_v(pin_group.ForceHi,0);
		hw.vi->disconnect(pin_group.All_pins);
	}
	else
	{
		{
			sprintf(msg, "Measure_voltage. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
