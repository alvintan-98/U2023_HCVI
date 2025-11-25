//==============================================================================
// get_sample_rate.cpp (User function)
//
//	void get_sample_rate_user_init(test_function& func)
//	void get_sample_rate(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_sample_rate.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_sample_rate_user_init(test_function& func)
{
	get_sample_rate_params *ours;
	ours = (get_sample_rate_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void get_sample_rate(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_sample_rate_params *ours;
	ours = (get_sample_rate_params *)func.params;
	
	int ACS_OUT_PIN = pin.ACS_OUT;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////

	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024))
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	awg_desired_sf = 15.625e+3;
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	hw.awg->get_sample_rate(ACS_OUT_PIN, awg_actual_sf);
	smartDatalog(awg_actual_sf, POWER_UNIT, 1, ACS_OUT_PIN);

}
