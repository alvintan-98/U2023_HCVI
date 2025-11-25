//==============================================================================
// Continuity.cpp (User function)
//
//	void Continuity_user_init(test_function& func)
//	void Continuity(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Continuity.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Continuity_user_init(test_function& func)
{
	Continuity_params *ours;
	ours = (Continuity_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Continuity(test_function& func)
{
	// The two lines below must be the first two in the function.
	Continuity_params *ours;
	ours = (Continuity_params *)func.params;

}
