//==============================================================================
// release_all_waveforms.cpp (User function)
//
//	void release_all_waveforms_user_init(test_function& func)
//	void release_all_waveforms(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "release_all_waveforms.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void release_all_waveforms_user_init(test_function& func)
{
	release_all_waveforms_params *ours;
	ours = (release_all_waveforms_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void release_all_waveforms(test_function& func)
{
	// The two lines below must be the first two in the function.
	release_all_waveforms_params *ours;
	ours = (release_all_waveforms_params *)func.params;
//1. Load waveforms "sin0" then "pulse",
//2. Start AWG (pin);
//3. Call release_all_waveforms(). Ensure that it reports an error WAVEFORM_IS_RUNNING.
//4. Stop AWG.
//5. Call release_all_waveform().
//6. Call select_waveform("sin0"). Ensure that it reports an error INVALID_WAVEFORM_NAME.
	int ACS_OUT_PIN = pin.ACS_OUT;
	bool is_ok = false;
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////
	//1. Load waveforms "sin0" then "pulse",
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024)) // load sinus from file
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	if (!create_wf_manually_and_load(ACS_OUT_PIN,"pulse"))//create and load pulse waveform
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
//2. Start AWG (pin);

	hw.awg->set_output(ACS_OUT_PIN, 5.0, 0.0);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN);
//3. Call release_all_waveforms(). Ensure that it reports an error WAVEFORM_IS_RUNNING.
	suppress = TRUE;
	error_ret = FALSE;
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	if(error_ret == FALSE)
		is_ok = false;
	else
		is_ok = true;
//4. Stop AWG.
	hw.awg->stop_awg();
//5. Call release_all_waveform().
	error_ret = FALSE;
	hw.awg->release_all_waveforms(ACS_OUT_PIN);

	if(error_ret == TRUE)
		is_ok = false;

//6. Call select_waveform("sin0"). Ensure that it DOES NOT reports an error INVALID_WAVEFORM_NAME.
	error_ret = FALSE;
	hw.awg->select_waveform(ACS_OUT_PIN,"sin0");
	if(error_ret == TRUE)
		is_ok = false;
	smart_datalog_bool(is_ok, 1, ACS_OUT_PIN);
//6. Stop AWG.
	hw.awg->stop_awg();
	suppress = FALSE;
	error_ret = FALSE;
}
