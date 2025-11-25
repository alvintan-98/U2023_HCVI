//==============================================================================
// connect_awg.cpp (User function)
//
//	void connect_awg_user_init(test_function& func)
//	void connect_awg(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "connect_awg.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void connect_awg_user_init(test_function& func)
{
	connect_awg_params *ours;
	ours = (connect_awg_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void connect_awg(test_function& func)
{
	// The two lines below must be the first two in the function.
	connect_awg_params *ours;
	ours = (connect_awg_params *)func.params;

	int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	hw.awg->set_defaults();
	hw.dig->set_defaults();
	msDouble dc_input(XVI_DATA_PIN, 10);
	hw.vi->disable_alarm_checking();

	hw.vi->connect(XVI_DATA_PIN);
	hw.awg->connect_awg(ACS_OUT_PIN);
	UF.Timer.Delay(1e-3);
	hw.awg->set_dc_output(ACS_OUT_PIN, 5.0, 0);
	UF.Timer.Delay(1e-3);
	hw.vi->measure_voltage(XVI_DATA_PIN, dc_input, 1e-3, 10);
	hw.awg->set_dc_output(ACS_OUT_PIN, 0, 0);
	hw.awg->disconnect_awg(ACS_OUT_PIN);
	hw.vi->disconnect(XVI_DATA_PIN);

	smartDatalog(dc_input, POWER_UNIT, 1, XVI_DATA_PIN);

}
