//==============================================================================
// configure.cpp (User function)
//
//	void configure_user_init(test_function& func)
//	void configure(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "configure.h"



// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void configure_user_init(test_function& func)
{
	configure_params *ours;
	ours = (configure_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void configure(test_function& func)
{
	// The two lines below must be the first two in the function.
	configure_params *ours;
	ours = (configure_params *)func.params;
	printf("\n configure\n");
	int test_no = 1;
	BOOL status;
	hw.vi->disable_alarm_checking();
	stop_message = true;
	status = hw.vi->configure(pin_group.ForceHi,2000.0,20e-3);
	msInt st_result(pin.DummyPin);
	st_result = status;
	smartDatalog(st_result, POWER_UNIT, test_no++, pin.DummyPin);

	status = hw.vi->configure(pin_group.ForceHi,1000.0,10e-3);
	st_result = status;
	smartDatalog(st_result, POWER_UNIT, test_no++, pin.DummyPin);
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
