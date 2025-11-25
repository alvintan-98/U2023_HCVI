//==============================================================================
// DUT_Clk_Example.cpp (User function)
//
//	void DUT_Clk_Example_user_init(test_function& func)
//	void DUT_Clk_Example(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DUT_Clk_Example.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DUT_Clk_Example_user_init(test_function& func)
{
	DUT_Clk_Example_params *ours;
	ours = (DUT_Clk_Example_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void DUT_Clk_Example(test_function& func)
{
	// The two lines below must be the first two in the function.
	DUT_Clk_Example_params *ours;
	ours = (DUT_Clk_Example_params *)func.params;

	double test_frequency = 20e6;

	// Set DUT clock waveform type to Sinewave
	WF_TYPE_e wf_type = CLOCK_WF_SINE;	// or CLOCK_WF_SQUARE 

	// Enable DUT clock on AWGHR channel
	hw.clock->enable(pin.AWGHR_PCLK, wf_type, test_frequency);

	UF.Timer.Delay(0.01);

	// Disable DUT clock on AWGHR channel
	hw.clock->disable(pin.AWGHR_PCLK);

}
