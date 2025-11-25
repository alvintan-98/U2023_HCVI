//==============================================================================
// connect_disconnect_awg_remote_sense.cpp (User function)
//
//	void connect_disconnect_awg_remote_sense_user_init(test_function& func)
//	void connect_disconnect_awg_remote_sense(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "connect_disconnect_awg_remote_sense.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void connect_disconnect_awg_remote_sense_user_init(test_function& func)
{
	connect_disconnect_awg_remote_sense_params *ours;
	ours = (connect_disconnect_awg_remote_sense_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void connect_disconnect_awg_remote_sense(test_function& func)
{
	// The two lines below must be the first two in the function.
	connect_disconnect_awg_remote_sense_params *ours;
	ours = (connect_disconnect_awg_remote_sense_params *)func.params;

	int ACS_OUT_PIN = pin.ACS_OUT;

	BOOL result = FALSE;
	suppress = true;
	result = hw.awg->connect_awg_remote_sense(ACS_OUT_PIN);
	check_function_ok_and_smartDatalog(result, 1, ACS_OUT_PIN);

	result = hw.awg->disconnect_awg_remote_sense(ACS_OUT_PIN);
	check_function_ok_and_smartDatalog(result, 2, ACS_OUT_PIN);
	suppress = false;
	error_ret = FALSE;

}
