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

	BOOL success;
	msDouble result(pin.DummyPin);

	msDouble sample_freq(pin_group.MSR_AP);
	msDouble sample_freq_get(pin_group.MSR_AP);

	msDouble sample_freq_all(pin_group.MSR_AP);
	msDouble act_freq(pin_group.MSR_AP);

	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);

	suppress = FALSE;
	error_ret = FALSE;
	sample_freq.set_value(30e3);
	sample_freq_all.set_value(30e3);
	
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	//hw.dig->define_waveform(pin_group.MSR_A, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_2P", 1024);
	hw.dig->set_sample_rate(pin_group.MSR_AP, /*"wave_1P",*/ sample_freq, act_freq);

	result.set_value(1);

	suppress = TRUE;
	success = hw.dig->get_sample_rate(pin_group.MSR_AP, sample_freq_get);

	if(!success)
		result.set_value(0);
	else
		{
			if ( EQUAL != Compare(sample_freq_get, act_freq))
				result.set_value(0);
		}
//check external rate
	suppress = FALSE;
	hw.dig->select_waveform(pin_group.MSR_AP,"wave_2P");
	hw.dig->set_sample_rate(pin_group.MSR_AP,  sample_freq, act_freq);

	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_EXT;
	hw.dig->config_clock_source_external(pin.XVI_EXT_TRG,7000,DIG_CLOCK_HANDLE_EXT);
	hw.dig->set_ref_clock(pin_group.MSR_AP,DIG_CLOCK_HANDLE_EXT);
	success = hw.dig->get_sample_rate(pin_group.MSR_AP, sample_freq_get);
	if(!success)
		result.set_value(0);
	else
		{
			if ( EQUAL != Compare(sample_freq_get, 7000.0))
				result.set_value(0);
		}
	hw.dig->set_ref_clock(pin_group.MSR_AP,DIG_CLOCK_HANDLE_INT1);
	success = hw.dig->get_sample_rate(pin_group.MSR_AP, sample_freq_get);
	if(!success)
		result.set_value(0);
	else
		{
			if ( EQUAL != Compare(sample_freq_get, act_freq))
				result.set_value(0);
		}
	hw.dig->release_all_waveforms(pin_group.MSR_AP);
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);

}
