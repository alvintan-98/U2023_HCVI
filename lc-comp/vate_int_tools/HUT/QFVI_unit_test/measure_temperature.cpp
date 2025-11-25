//==============================================================================
// measure_temperature.cpp (User function)
//
//	void measure_temperature_user_init(test_function& func)
//	void measure_temperature(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "measure_temperature.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void measure_temperature_user_init(test_function& func)
{
	measure_temperature_params *ours;
	ours = (measure_temperature_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void measure_temperature(test_function& func)
{
	// The two lines below must be the first two in the function.
	measure_temperature_params *ours;
	ours = (measure_temperature_params *)func.params;

	hw.vi->disable_alarm_checking();
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	double temperature = 0;
	hw.QFVI->measure_temperature(alias.QFVI_2,temperature);
	msDouble meas1(pin.sense_h);
	meas1.set_value(temperature);
	smartDatalog(meas1, POWER_UNIT,1,pin.sense_h);

}
