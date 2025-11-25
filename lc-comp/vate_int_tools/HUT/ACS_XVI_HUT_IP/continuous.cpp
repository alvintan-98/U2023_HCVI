//==============================================================================
// continuous.cpp (User function)
//
//	void continuous_user_init(test_function& func)
//	void continuous(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "continuous.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void continuous_user_init(test_function& func)
{
	continuous_params *ours;
	ours = (continuous_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void continuous(test_function& func)
{
	// The two lines below must be the first two in the function.
	continuous_params *ours;
	ours = (continuous_params *)func.params;

}
