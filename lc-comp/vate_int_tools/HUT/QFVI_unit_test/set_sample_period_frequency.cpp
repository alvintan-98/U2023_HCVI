//==============================================================================
// set_sample_period_frequency.cpp (User function)
//
//	void set_sample_period_frequency_user_init(test_function& func)
//	void set_sample_period_frequency(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_sample_period_frequency.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_sample_period_frequency_user_init(test_function& func)
{
	set_sample_period_frequency_params *ours;
	ours = (set_sample_period_frequency_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_sample_period_frequency(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_sample_period_frequency_params *ours;
	ours = (set_sample_period_frequency_params *)func.params;
	hw.vi->disable_alarm_checking();
}
