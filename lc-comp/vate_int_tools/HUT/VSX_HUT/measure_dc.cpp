//==============================================================================
// measure_dc.cpp (User function)
//
//	void measure_dc_user_init(test_function& func)
//	void measure_dc(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "measure_dc.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void measure_dc_user_init(test_function& func)
{
	measure_dc_params *ours;
	ours = (measure_dc_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void measure_dc(test_function& func)
{
	// The two lines below must be the first two in the function.
	measure_dc_params *ours;
	ours = (measure_dc_params *)func.params;
////////////////////////////////////////////////////////////////////////////////////////
//	Connect channels
//	Force different voltage values on the channel
//	Measure voltage and current separately 
//	Call measure_dc() and compare results.
/////////////////////////////////////////////////////////////////////////////////////////
	printf("\n measure_dc\n");
	int test_no = 1;
	msDouble meas_i_hv(pin_group.ForceHi, 10);
	msDouble meas_v_hv(pin_group.ForceHi, 10);
	msDouble force_v(pin_group.ForceHi, 10);
	double i_range;
	double v_range;
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 4e-3;
	double holdoff = 5e-3;
	hw.vi->disable_alarm_checking();
	stop_message = true;
	hw.vi->set_bandwidth(pin_group.ForceHi, 1600);
	hw.vi->connect(pin_group.ForceAndMeas);
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		//1-4.Measure with range .
		force_v = 15.0; 
		v_range = 125.0;
		i_range = 20e-6;
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_dc(pin_group.ForceHi, v_range ,i_range, holdoff, meas_v_hv, meas_i_hv);

		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//5-8
		force_v = 150.0; 
		v_range = 1250.0;
		i_range = 200e-6;
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_dc(pin_group.ForceHi, v_range ,i_range, holdoff, meas_v_hv,meas_i_hv);

		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//9-12
		force_v = 750.0; 
		v_range = 1250.0;
		i_range = 2e-3;
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_dc(pin_group.ForceHi, v_range ,i_range, holdoff, meas_v_hv,meas_i_hv);

		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//13-16
		force_v = 750.0; 
		v_range = 1250.0;
		i_range = 10e-3;
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_dc(pin_group.ForceHi, v_range ,i_range, holdoff, meas_v_hv, meas_i_hv);

		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//autorange
		//17-20
		force_v = 15.0; 
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_dc(pin_group.ForceHi,holdoff, meas_v_hv, meas_i_hv);

		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//21-24
		force_v = 150.0; 
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_dc(pin_group.ForceHi,holdoff, meas_v_hv, meas_i_hv);

		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//25-28
		force_v = 750.0; 
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_dc(pin_group.ForceHi, holdoff, meas_v_hv, meas_i_hv);

		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
			//
		hw.vi->force_v(pin_group.ForceHi,0);
		hw.vi->disconnect(pin_group.All_pins);
	}
	else
	{
		{
			sprintf(msg, "Measure_dc. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
