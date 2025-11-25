//==============================================================================
// config_clock_source_external.cpp (User function)
//
//	void config_clock_source_external_user_init(test_function& func)
//	void config_clock_source_external(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "config_clock_source_external.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void config_clock_source_external_user_init(test_function& func)
{
	config_clock_source_external_params *ours;
	ours = (config_clock_source_external_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void config_clock_source_external(test_function& func)
{
	// The two lines below must be the first two in the function.
	config_clock_source_external_params *ours;
	ours = (config_clock_source_external_params *)func.params;

	BOOL success;
	msDouble result(pin.DummyPin);
hw.vi->disable_alarm_checking();
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE;
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);	
	hw.dig->define_waveform(pin_group.ForceAndMeas, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.ForceAndMeas, "wave_2P", 1024);
	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->config_clock_source_external(pin.FH_1, 100e3, DIG_CLOCK_HANDLE); 
	if(!success)
		result.set_value(0);
	else
	{
		success = hw.dig->set_ref_clock(pin.FH_1, "wave_1P", DIG_CLOCK_HANDLE);
		if(success)
			result.set_value(0);
	}
	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);		
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
