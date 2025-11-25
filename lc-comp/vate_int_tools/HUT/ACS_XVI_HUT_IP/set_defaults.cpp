//==============================================================================
// set_defaults.cpp (User function)
//
//	void set_defaults_user_init(test_function& func)
//	void set_defaults(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_defaults.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_defaults_user_init(test_function& func)
{
	set_defaults_params *ours;
	ours = (set_defaults_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_defaults(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_defaults_params *ours;
	ours = (set_defaults_params *)func.params;

	int ACS_OUT_PIN = pin.ACS_OUT;
	msInt dummy_BOOL(ACS_OUT_PIN);

//////////////////// set_defaults() //////////////////////////
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	error_is_reported = false;
	hw.awg->set_defaults();
	dummy_BOOL = TRUE - error_is_reported; error_is_reported = false;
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
	msDouble amp(ACS_OUT_PIN);
	msDouble offs(ACS_OUT_PIN);
	amp= 2.0;
	offs =0;
//hw.awg->set_output(ACS_OUT_PIN,5.0,0);
	hw.awg->select_waveform(ACS_OUT_PIN, "sin0");
	
	hw.awg->set_defaults();
	dummy_BOOL = TRUE - error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 2, ACS_OUT_PIN);

	hw.awg->select_waveform(ACS_OUT_PIN, "sin0");
	hw.awg->start_awg(ACS_OUT_PIN);
	
	hw.awg->set_defaults();
	dummy_BOOL = TRUE - error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 3, ACS_OUT_PIN);

//////////////////// set_defaults(pin) //////////////////////////
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	
	hw.awg->set_defaults(ACS_OUT_PIN, true);
	dummy_BOOL = TRUE - error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 4, ACS_OUT_PIN);

	load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024);
	create_wf_manually_and_load(ACS_OUT_PIN, "pulse");
	hw.awg->select_waveform(ACS_OUT_PIN, "sin0");
	
	hw.awg->set_defaults(ACS_OUT_PIN);
	dummy_BOOL = TRUE - error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 5, ACS_OUT_PIN);

	hw.awg->select_waveform(ACS_OUT_PIN, "sin0");
	hw.awg->start_awg(ACS_OUT_PIN);
	
	bool release_wf = false;
	hw.awg->set_defaults(ACS_OUT_PIN, release_wf);
	dummy_BOOL = TRUE - error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 6, ACS_OUT_PIN);

	hw.awg->select_waveform(ACS_OUT_PIN, "sin0");
	
	release_wf = true;
	hw.awg->set_defaults(ACS_OUT_PIN, release_wf);
	dummy_BOOL = TRUE - error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 7, ACS_OUT_PIN);

	hw.awg->select_waveform(ACS_OUT_PIN, "sin0");
	hw.awg->start_awg(ACS_OUT_PIN);

	hw.awg->set_defaults(ACS_OUT_PIN, release_wf);
	dummy_BOOL = TRUE - error_is_reported; error_is_reported = false;
	smartDatalog(dummy_BOOL, POWER_UNIT, 8, ACS_OUT_PIN);

	hw.awg->stop_awg();

}
