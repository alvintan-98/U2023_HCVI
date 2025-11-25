//==============================================================================
// Loop_Wait.cpp (User function)
//
//	void Loop_Wait_user_init(test_function& func)
//	void Loop_Wait(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Loop_Wait.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Loop_Wait_user_init(test_function& func)
{
	Loop_Wait_params *ours;
	ours = (Loop_Wait_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Loop_Wait(test_function& func)
{
	// The two lines below must be the first two in the function.
	Loop_Wait_params *ours;
	ours = (Loop_Wait_params *)func.params;

	UF.Timer.Delay(ours->Wait_Time);


}
