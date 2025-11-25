//==============================================================================
// pv3_xvi_hv_hi.cpp (User function)
//
//	void pv3_xvi_hv_hi_user_init(test_function& func)
//	void pv3_xvi_hv_hi(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "pv3_xvi_hv_hi.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void pv3_xvi_hv_hi_user_init(test_function& func)
{
	pv3_xvi_hv_hi_params *ours;
	ours = (pv3_xvi_hv_hi_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void pv3_xvi_hv_hi(test_function& func)
{
	// The two lines below must be the first two in the function.
	pv3_xvi_hv_hi_params *ours;
	ours = (pv3_xvi_hv_hi_params *)func.params;

}
