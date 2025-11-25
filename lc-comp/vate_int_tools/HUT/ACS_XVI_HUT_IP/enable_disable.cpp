//==============================================================================
// enable_disable.cpp (User function)
//
//	void enable_disable_user_init(test_function& func)
//	void enable_disable(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "enable_disable.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void enable_disable_user_init(test_function& func)
{
	enable_disable_params *ours;
	ours = (enable_disable_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void enable_disable(test_function& func)
{
	// The two lines below must be the first two in the function.
	enable_disable_params *ours;
	ours = (enable_disable_params *)func.params;

	int ACS_OUT_PIN = pin.ACS_OUT;

	BOOL result = FALSE;
	
	result = hw.awg->enable();
	check_function_ok_and_smartDatalog(result, 1, ACS_OUT_PIN);

	result = hw.awg->disable();
	check_function_ok_and_smartDatalog(result, 2, ACS_OUT_PIN);

}
