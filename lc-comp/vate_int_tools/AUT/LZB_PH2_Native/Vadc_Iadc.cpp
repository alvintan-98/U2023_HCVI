//==============================================================================
// Vadc_Iadc.cpp (User function)
//
//	void Vadc_Iadc_user_init(test_function& func)
//	void Vadc_Iadc(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Vadc_Iadc.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Vadc_Iadc_user_init(test_function& func)
{
	Vadc_Iadc_params *ours;
	ours = (Vadc_Iadc_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Vadc_Iadc(test_function& func)
{
	// The two lines below must be the first two in the function.
	Vadc_Iadc_params *ours;
	ours = (Vadc_Iadc_params *)func.params;

}
