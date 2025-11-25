//==============================================================================
// AWGHR_DC_Example.cpp (User function)
//
//	void AWGHR_DC_Example_user_init(test_function& func)
//	void AWGHR_DC_Example(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWGHR_DC_Example.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWGHR_DC_Example_user_init(test_function& func)
{
	AWGHR_DC_Example_params *ours;
	ours = (AWGHR_DC_Example_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void AWGHR_DC_Example(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWGHR_DC_Example_params *ours;
	ours = (AWGHR_DC_Example_params *)func.params;

	// Loadboard loopback AWG-DIG connection 
	hw.relay->close(pin_group.CBITS1_4);

	// AWGHR setup for Balanced Output
	int awg_chans = pin_group.AWGHR_CH1_GROUP;
	
	// Set source filter to Reconstruction (50KHz eliptical LPF)
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION;
	double Fco = 50000.0;
	hw.awg->set_filter_lpf(awg_chans, Fco, lpf_usage);

	// Connect AWGHR output relays in Balanced configuration
	hw.awg->connect_awg(awg_chans);

	// set DC level and common offset
	double DC_Amp = 2.111;
	double src_offset = 0.0;
	hw.awg->set_dc_output(awg_chans, DC_Amp, src_offset);

	UF.Timer.Delay(0.01);

	// Reset AWGHR and Apps hardware
	hw.awg->set_dc_output(awg_chans, 0.0, src_offset);
	hw.awg->disconnect_awg(awg_chans);

	// Disconnect AWG-DIG loopback 
	hw.relay->open(pin_group.CBITS1_4);

}
