//==============================================================================
// enable_disable_ammeter_compensation.cpp (User function)
//
//	void enable_disable_ammeter_compensation_user_init(test_function& func)
//	void enable_disable_ammeter_compensation(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "enable_disable_ammeter_compensation.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void enable_disable_ammeter_compensation_user_init(test_function& func)
{
	enable_disable_ammeter_compensation_params *ours;
	ours = (enable_disable_ammeter_compensation_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void enable_disable_ammeter_compensation(test_function& func)
{
	// The two lines below must be the first two in the function.
	enable_disable_ammeter_compensation_params *ours;
	ours = (enable_disable_ammeter_compensation_params *)func.params;
	hw.vi->disable_alarm_checking();


}
