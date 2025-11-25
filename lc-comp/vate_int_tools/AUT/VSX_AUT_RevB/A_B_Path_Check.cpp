//==============================================================================
// A_B_Path_Check.cpp (User function)
//
//	void A_B_Path_Check_user_init(test_function& func)
//	void A_B_Path_Check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "A_B_Path_Check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void A_B_Path_Check_user_init(test_function& func)
{
	A_B_Path_Check_params *ours;
	ours = (A_B_Path_Check_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void A_B_Path_Check(test_function& func)
{
	// The two lines below must be the first two in the function.
	A_B_Path_Check_params *ours;
	ours = (A_B_Path_Check_params *)func.params;

	 msBool	 vsx_status_a (pin.VSX1_F_A,1);
	 vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 


	 HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);  //end of test

}
