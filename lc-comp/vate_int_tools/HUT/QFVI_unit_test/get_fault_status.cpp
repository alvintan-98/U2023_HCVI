//==============================================================================
// get_fault_status.cpp (User function)
//
//	void get_fault_status_user_init(test_function& func)
//	void get_fault_status(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_fault_status.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_fault_status_user_init(test_function& func)
{
	get_fault_status_params *ours;
	ours = (get_fault_status_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void get_fault_status(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_fault_status_params *ours;
	ours = (get_fault_status_params *)func.params;
	hw.vi->disable_alarm_checking();

}
