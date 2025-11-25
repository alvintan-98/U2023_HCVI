//==============================================================================
// is_instrument_ready.cpp (User function)
//
//	void is_instrument_ready_user_init(test_function& func)
//	void is_instrument_ready(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "is_instrument_ready.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void is_instrument_ready_user_init(test_function& func)
{
	is_instrument_ready_params *ours;
	ours = (is_instrument_ready_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void is_instrument_ready(test_function& func)
{
	// The two lines below must be the first two in the function.
	is_instrument_ready_params *ours;
	ours = (is_instrument_ready_params *)func.params;
	printf("\n is_instrument_ready\n");

}
