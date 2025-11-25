//==============================================================================
// set_defaults.cpp (User function)
//
//	void set_defaults_user_init(test_function& func)
//	void set_defaults(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_defaults.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_defaults_user_init(test_function& func)
{
	set_defaults_params *ours;
	ours = (set_defaults_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_defaults(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_defaults_params *ours;
	ours = (set_defaults_params *)func.params;

}
