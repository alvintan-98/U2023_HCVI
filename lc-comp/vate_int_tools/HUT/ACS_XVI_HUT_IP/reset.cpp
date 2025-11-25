//==============================================================================
// reset.cpp (User function)
//
//	void reset_user_init(test_function& func)
//	void reset(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "reset.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void reset_user_init(test_function& func)
{
	reset_params *ours;
	ours = (reset_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void reset(test_function& func)
{
	// The two lines below must be the first two in the function.
	reset_params *ours;
	ours = (reset_params *)func.params;
	
	int ACS_OUT_PIN = pin.ACS_OUT;
	
	BOOL result = hw.awg->reset();
	check_function_ok_and_smartDatalog(result, 1, ACS_OUT_PIN);
	//UF.Site.DisableAllSites();

}
