//==============================================================================
// Step_Function.cpp (User function)
//
//	void Step_Function_user_init(test_function& func)
//	void Step_Function(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Step_Function.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Step_Function_user_init(test_function& func)
{
	Step_Function_params *ours;
	ours = (Step_Function_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Step_Function(test_function& func)
{
	// The two lines below must be the first two in the function.
	Step_Function_params *ours;
	ours = (Step_Function_params *)func.params;

	msDouble meas_v_hf(pin.VSX1_F_A, 1);
	msDouble meas_v_hi(pin.VSX1_MH_A, 1);
	msDouble meas_v_lo(pin.VSX1_ML_A, 1);
	msDouble meas_i   (pin.VSX1_MH_A, 1);
	msBool	 vsx_status_a (pin.VSX1_F_A,1);
	
	double	i;
	double k;

	vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); 	

 k = 1; 
	for( i = 1; i <= 4; i = i++)
	{
	hw.vi->set_bandwidth(pin.VSX1_F_A, k*ours->Bandwidth);
	hw.vi->force_v(pin.VSX1_F_A, ours->End_V, ours->End_V);
	UF.Timer.Delay(ours->Delay);
	hw.vi->force_v(pin.VSX1_F_A, ours->Start_V, ours->End_V);
	UF.Timer.Delay(ours->Delay);
	k = 2*k; 
	}

	HVSX_EOT(pin_group.ALL_FA,pin_group.ALL_MA,pin_group.ALL_CBITS);// sets all outs to 0v, disconnects all Force and Measure

	

}
