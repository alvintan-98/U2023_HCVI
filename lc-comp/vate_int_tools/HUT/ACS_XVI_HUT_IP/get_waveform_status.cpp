//==============================================================================
// get_waveform_status.cpp (User function)
//
//	void get_waveform_status_user_init(test_function& func)
//	void get_waveform_status(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_waveform_status.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_waveform_status_user_init(test_function& func)
{
	get_waveform_status_params *ours;
	ours = (get_waveform_status_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void get_waveform_status(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_waveform_status_params *ours;
	ours = (get_waveform_status_params *)func.params;
//1. Release all waveforms
//2. Load waveforms "sin0", "pulse".
//3. Set continuous loop mode,
//4. Call get_waveform status. Ensure that running is FALSE and clip_detected is FALSE.
//5. Start AWG(pin),
//6. Call get_waveform status. Ensure that running is TRUE and clip_detected is FALSE.
//7. Stop AWG
	int ACS_OUT_PIN = pin.ACS_OUT;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	bool is_ok = true;
//1. Release all waveforms
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////
//2. Load waveforms "sin0", "pulse".
	if (!create_wf_manually_and_load(ACS_OUT_PIN,"pulse"))//create and load pulse waveform
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024)) // load sinus from file
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
////awg_desired_sf = 100e6;
////hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
//3. Set continuous loop mode,
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
//4. Call get_waveform status. Ensure that running is FALSE and clip_detected is FALSE.
 	msBool run(ACS_OUT_PIN);
	msBool clip(ACS_OUT_PIN);
	is_ok = true;
	hw.awg->get_waveform_status(ACS_OUT_PIN,run,clip);
	if(EQUAL != Compare(run,FALSE))
		is_ok = false;
	if(EQUAL != Compare(clip,FALSE))
		is_ok = false;
//5. Start AWG(pin),
	hw.awg->start_awg(ACS_OUT_PIN);
//6. Call get_waveform status. Ensure that running is TRUE and clip_detected is FALSE.
	hw.awg->get_waveform_status(ACS_OUT_PIN,run,clip);
	if(EQUAL != Compare(run,TRUE))
		is_ok = false;
	if(EQUAL != Compare(clip,FALSE))
		is_ok = false;

	smart_datalog_bool(is_ok, 1, ACS_OUT_PIN);
//7. Stop AWG
	hw.awg->stop_awg();
}
