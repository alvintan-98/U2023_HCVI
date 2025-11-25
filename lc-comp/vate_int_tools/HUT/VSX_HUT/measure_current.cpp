//==============================================================================
// measure_current.cpp (User function)
//
//	void measure_current_user_init(test_function& func)
//	void measure_current(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "measure_current.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void measure_current_user_init(test_function& func)
{
	measure_current_params *ours;
	ours = (measure_current_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void measure_current(test_function& func)
{
	// The two lines below must be the first two in the function.
	measure_current_params *ours;
	ours = (measure_current_params *)func.params;
////////////////////////////////////////////////////////////////////////////////////////
//	Connect channel;
//	Force several different voltages on the channel
//	Measure current on the channel and check it according formula V/1.5e6
//	Use measure current with range definition and without range definition.
//	Use measure current average and multiple samples.
/////////////////////////////////////////////////////////////////////////////////////////
	printf("\n measure_current\n");
	int test_no = 1;
	msDouble meas_i_hv(pin_group.ForceHi, 10);
	msDouble force_v(pin_group.ForceHi, 10);
	double i_range;
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 4e-3;
	double holdoff = 5e-3;
	stop_message = true;
	hw.vi->disable_alarm_checking();
	hw.vi->set_bandwidth(pin_group.ForceHi, 800);
	hw.vi->connect(pin_group.ForceAndMeas);
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		//1-2.Measure with range .
		force_v = 15.0; 
		i_range = 20e-6;
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_current(pin_group.ForceHi, meas_i_hv, holdoff,i_range);

		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		//3-4
		force_v = 150.0; 
		i_range = 200e-6;
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_current(pin_group.ForceHi, meas_i_hv, holdoff,i_range);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		//5-6
		force_v = 750.0; 
		i_range = 2e-3;
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_current(pin_group.ForceHi, meas_i_hv, holdoff,i_range);
		smartDatalog(meas_i_hv, POWER_MILLI, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MILLI, test_no++, pin.FH_2);
		//7-8
		force_v = 750.0; 
		i_range = 10e-3;
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_current(pin_group.ForceHi, meas_i_hv, holdoff,i_range);
		smartDatalog(meas_i_hv, POWER_MILLI, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MILLI, test_no++, pin.FH_2);
		//autorange
		//9-10.
		force_v = 15.0; 
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_current(pin_group.ForceHi, meas_i_hv, holdoff);

		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		//11-12
		force_v = 150.0; 
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_current(pin_group.ForceHi, meas_i_hv, holdoff);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MICRO, test_no++, pin.FH_2);
		//13-14
		force_v = 750.0; 
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_current(pin_group.ForceHi, meas_i_hv, holdoff);
		smartDatalog(meas_i_hv, POWER_MILLI, test_no++, pin.FH_1);
		smartDatalog(meas_i_hv, POWER_MILLI, test_no++, pin.FH_2);
		//
		hw.vi->force_v(pin_group.ForceHi,0);
		hw.vi->disconnect(pin_group.All_pins);
		
	}
	else
	{
		{
			sprintf(msg, "Measure_current. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message =false;
}
