//==============================================================================
// trigger.cpp (User function)
//
//	void trigger_user_init(test_function& func)
//	void trigger(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "trigger.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void trigger_user_init(test_function& func)
{
	trigger_params *ours;
	ours = (trigger_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void trigger(test_function& func)
{
	// The two lines below must be the first two in the function.
	trigger_params *ours;
	ours = (trigger_params *)func.params;

	int ACS_OUT_PIN = pin.ACS_OUT;
	msInt dummy_BOOL(ACS_OUT_PIN);

	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	suppress = TRUE;
	error_ret =FALSE;
	hw.awg->trigger(ACS_OUT_PIN);				// Should report an error
	dummy_BOOL = error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 1, ACS_OUT_PIN);
	
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024))
	{
		UF.Common.ErrorMessage("Cannot load a waveform from file or load to HW.");
		return;
	}
	
	if (!create_wf_manually_and_load(ACS_OUT_PIN, "pulse"))
	{
		UF.Common.ErrorMessage("Cannot create a waveform manually or load to HW.");
		return;
	}
	
	hw.awg->set_dc_output(ACS_OUT_PIN, 1.0, 0.0);

	hw.awg->trigger(ACS_OUT_PIN);				// Should report an error
	dummy_BOOL = error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 2, ACS_OUT_PIN);

	hw.awg->select_waveform(ACS_OUT_PIN, "sin0");
	
	hw.awg->trigger(ACS_OUT_PIN);				// Should report an error
	dummy_BOOL = error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 3, ACS_OUT_PIN);
	dummy_BOOL = FALSE;
	
	AWG_TRIGGER_HANDLE_t trigger_handle;
	
	hw.awg->config_trigger_source_software(false, trigger_handle);
	
	hw.awg->start_awg(ACS_OUT_PIN, trigger_handle);
	
	hw.awg->trigger(ACS_OUT_PIN);				// Should report an error
	dummy_BOOL = error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 4, ACS_OUT_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);
	
	hw.awg->config_trigger_source_software(true, trigger_handle);
	
	hw.awg->trigger(ACS_OUT_PIN);				// Should report an error
	dummy_BOOL = error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 5, ACS_OUT_PIN);
	
	hw.awg->start_awg(ACS_OUT_PIN, trigger_handle);
	
	hw.awg->trigger(ACS_OUT_PIN);				// Should not report an error
	dummy_BOOL = TRUE - error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 6, ACS_OUT_PIN);
	
	hw.awg->trigger(ACS_OUT_PIN);				// Should report an error
	dummy_BOOL = error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 7, ACS_OUT_PIN);
	suppress = FALSE;
	error_ret = FALSE;
	hw.awg->stop_awg();
	
	return;
}
