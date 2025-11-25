//==============================================================================
// get_gate_credit.cpp (User function)
//
//	void get_gate_credit_user_init(test_function& func)
//	void get_gate_credit(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_gate_credit.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_gate_credit_user_init(test_function& func)
{
	get_gate_credit_params *ours;
	ours = (get_gate_credit_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void get_gate_credit(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_gate_credit_params *ours;
	ours = (get_gate_credit_params *)func.params;
	hw.vi->disable_alarm_checking();

}
