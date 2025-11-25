//==============================================================================
// get_filter_lpf.cpp (User function)
//
//	void get_filter_lpf_user_init(test_function& func)
//	void get_filter_lpf(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_filter_lpf.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_filter_lpf_user_init(test_function& func)
{
	get_filter_lpf_params *ours;
	ours = (get_filter_lpf_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void get_filter_lpf(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_filter_lpf_params *ours;
	ours = (get_filter_lpf_params *)func.params;
////1. Set lpf filter none
////2. Call get_lpf_filter. Ensure that Fco is 1 MHz
////3. Set call set_lpf_filter(100.0e+3, NOIS_REDUCTION)
////4. Call get_lpf_filter. Ensure that Fco is 100.0 kHz.
	int ACS_OUT_PIN = pin.ACS_OUT;
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();
	msDouble Fco(ACS_OUT_PIN);
//////////////////////////////////////////////////////////////////////
	////1. Set lpf filter none
	hw.awg->set_filter_none(ACS_OUT_PIN);
	////2. Call get_lpf_filter. Ensure that Fco is 1 MHz
	hw.awg->get_lpf_filter(ACS_OUT_PIN, Fco);
	smartDatalog(Fco, POWER_UNIT, 1, ACS_OUT_PIN);
////3. Set call set_lpf_filter(100.0e+3, NOIS_REDUCTION)
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3,AWG_LPF_NOISE_REDUCTION);
////4. Call get_lpf_filter. Ensure that Fco is 100.0 kHz.
	hw.awg->get_lpf_filter(ACS_OUT_PIN, Fco);
	smartDatalog(Fco, POWER_UNIT, 2, ACS_OUT_PIN);

}
