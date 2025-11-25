//==============================================================================
// disable_enable_measure_filter.cpp (User function)
//
//	void disable_enable_measure_filter_user_init(test_function& func)
//	void disable_enable_measure_filter(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "disable_enable_measure_filter.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void disable_enable_measure_filter_user_init(test_function& func)
{
	disable_enable_measure_filter_params *ours;
	ours = (disable_enable_measure_filter_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void disable_enable_measure_filter(test_function& func)
{
	// The two lines below must be the first two in the function.
	disable_enable_measure_filter_params *ours;
	ours = (disable_enable_measure_filter_params *)func.params;
	hw.vi->disable_alarm_checking();

}
