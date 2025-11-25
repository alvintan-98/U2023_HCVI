//==============================================================================
// get_band_pass_filter.cpp (User function)
//
//	void get_band_pass_filter_user_init(test_function& func)
//	void get_band_pass_filter(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_band_pass_filter.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_band_pass_filter_user_init(test_function& func)
{
	get_band_pass_filter_params *ours;
	ours = (get_band_pass_filter_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)

}

// *************************************************************************

void get_band_pass_filter(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_band_pass_filter_params *ours;
	ours = (get_band_pass_filter_params *)func.params;
////	1. Set lpf filter none.
////2. Call get_band_pass_filter. Ensure that Fo = 0.0 Hz, F_3db_bw = 0.0 Hz.
////3. Call set_filter_band_pass filter(196.0e+3, 500.0).
////4. Call get_band_pass_filter. Ensure that Fo = 196.0 kHz, F_3db_bw = 1000.0 Hz.

	int ACS_OUT_PIN = pin.ACS_OUT;
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();
	msDouble Fco(ACS_OUT_PIN);
	msDouble F_3db(ACS_OUT_PIN);

//////////////////////////////////////////////////////////////////////
	////1. Set lpf filter none
	hw.awg->set_filter_none(ACS_OUT_PIN);
////2. Call get_band_pass_filter. Ensure that Fo = 0.0 Hz, F_3db_bw = 0.0 Hz.
	hw.awg->get_band_pass_filter(ACS_OUT_PIN, Fco,F_3db);
	smartDatalog(Fco, POWER_UNIT, 1, ACS_OUT_PIN);
	smartDatalog(F_3db, POWER_UNIT, 2, ACS_OUT_PIN);
////3. Call set_filter_band_pass filter(196.0e+3, 500.0).
	hw.awg->set_filter_band_pass(ACS_OUT_PIN,196.0e+3, 500.0);
////4. Call get_band_pass_filter. Ensure that Fo = 196.0 kHz, F_3db_bw = 1.0 Hz.
	hw.awg->get_band_pass_filter(ACS_OUT_PIN, Fco,F_3db);
	//hw.awg->set_filter_none(ACS_OUT_PIN);
	smartDatalog(Fco, POWER_UNIT, 3, ACS_OUT_PIN);
	smartDatalog(F_3db, POWER_UNIT, 4, ACS_OUT_PIN);
}
