//==============================================================================
// set_ref_clock.cpp (User function)
//
//	void set_ref_clock_user_init(test_function& func)
//	void set_ref_clock(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_ref_clock.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_ref_clock_user_init(test_function& func)
{
	set_ref_clock_params *ours;
	ours = (set_ref_clock_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_ref_clock(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_ref_clock_params *ours;
	ours = (set_ref_clock_params *)func.params;

	BOOL success;
	msDouble result(pin.DummyPin);
	msDouble sample_freq(pin.MSR_AP_S);
	msDouble act_freq(pin.MSR_AP_S);
	sample_freq.set_value(10e3);
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1, DIG_CLOCK_HANDLE_INT2, DIG_CLOCK_HANDLE_EXT, DIG_CLOCK_HANDLE;
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_2P", 1024);
	hw.dig->config_clock_source_external(pin.XVI_EXT_TRG, 100e3, DIG_CLOCK_HANDLE_EXT); 
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_sample_rate(pin.MSR_AP_S, "wave_1P",sample_freq,act_freq);
	hw.dig->set_sample_rate(pin.MSR_AP_S, "wave_2P",sample_freq,act_freq);

	hw.dig->config_clock_source_none(DIG_CLOCK_HANDLE); 

	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->set_ref_clock(pin.MSR_AP_S, "wave_1P", DIG_CLOCK_HANDLE_EXT);
	if(!success)
		result.set_value(0);
	else
	{
		success = hw.dig->set_ref_clock(pin.MSR_AP_S, "wave_1P", DIG_CLOCK_HANDLE);
		if(success)
			result.set_value(0);
	}
	//smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
	//set_ref_clock for current waveform
	hw.dig->select_waveform(pin.MSR_AP_S,"wave_2P");
	suppress = TRUE;
	success = hw.dig->set_ref_clock(pin.MSR_AP_S, DIG_CLOCK_HANDLE_EXT);
	if(!success)
		result.set_value(0);
	else
	{
		success = hw.dig->set_ref_clock(pin.MSR_AP_S, DIG_CLOCK_HANDLE);
		if(success)
			result.set_value(0);
	}
	success = hw.dig->set_ref_clock(pin.MSR_AP_S, DIG_CLOCK_HANDLE_INT1);
	if(!success)
		result.set_value(0);
	//check frequency limits for external handle
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_EXT_MAX,DIG_CLOCK_HANDLE_EXT_MIN, DIG_CLOCK_HANDLE_EXT_MID;
	hw.dig->config_clock_source_external(pin.XVI_EXT_TRG, 101e3, DIG_CLOCK_HANDLE_EXT_MAX); 
	hw.dig->config_clock_source_external(pin.XVI_EXT_TRG, 0.0, DIG_CLOCK_HANDLE_EXT_MIN);
	hw.dig->config_clock_source_external(pin.XVI_EXT_TRG, 100e3, DIG_CLOCK_HANDLE_EXT_MID); 

	success = hw.dig->set_ref_clock(pin.MSR_AP_S, DIG_CLOCK_HANDLE_EXT_MAX);
	if(success)
		result.set_value(0);
	
	success = hw.dig->set_ref_clock(pin.MSR_AP_S, DIG_CLOCK_HANDLE_EXT_MIN);
	if(success)
		result.set_value(0);

	success = hw.dig->set_ref_clock(pin.MSR_AP_S, NULL, DIG_CLOCK_HANDLE_EXT_MID);
	if(!success)
		result.set_value(0);

	suppress = FALSE;
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);

}
