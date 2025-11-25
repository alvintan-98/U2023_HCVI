//==============================================================================
// set_sample_rate.cpp (User function)
//
//	void set_sample_rate_user_init(test_function& func)
//	void set_sample_rate(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_sample_rate.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_sample_rate_user_init(test_function& func)
{
	set_sample_rate_params *ours;
	ours = (set_sample_rate_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_sample_rate(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_sample_rate_params *ours;
	ours = (set_sample_rate_params *)func.params;


	BOOL success;
	msDouble result(pin.DummyPin);

	msDouble sample_freq(pin.MSR_AP_S);
	msDouble sample_freq_m(pin.MSR_AN_S);

	msDouble sample_freq_all(pin_group.MSR_A);
	msDouble act_freq(pin_group.MSR_A);

	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);

	suppress = FALSE;
	error_ret = FALSE;
	sample_freq.set_value(30e3);
	sample_freq_all.set_value(30e3);
	sample_freq_m.set_value(33e3);
	hw.dig->release_all_waveforms(pin_group.MSR_A);	
	hw.dig->define_waveform(pin_group.MSR_A, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MSR_A, "wave_2P", 1024);
	hw.dig->set_sample_rate(pin.MSR_AP_S, "wave_1P", sample_freq, act_freq);

	result.set_value(1);
	hw.dig->set_ref_clock(pin_group.MSR_A, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	success = hw.dig->set_sample_rate(pin.MSR_AN_S, "wave_1P", sample_freq_m, act_freq);
	suppress = TRUE;
	success = hw.dig->capture(pin_group.MSR_A, "wave_1P", TRG_HANDLE);
	if(success)
		result.set_value(0);
	else
	{
		hw.dig->stop();
		hw.dig->set_sample_rate(pin_group.MSR_A, "wave_1P", sample_freq_all, act_freq); 
		success = hw.dig->capture(pin_group.MSR_A, "wave_1P", TRG_HANDLE);
		if(!success)
			result.set_value(0);
	}
	hw.dig->stop();
	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_group.MSR_A);
	hw.dig->define_waveform(pin_group.MSR_A, "wave_1P", 1024);
	suppress = TRUE;
	success = hw.dig->set_sample_rate(pin.MSR_AP_S, sample_freq, act_freq);
	if(!success)
		result.set_value(0);
	else
	{
		hw.dig->select_waveform(pin.MSR_AP_S, "wave_1P");
		success = hw.dig->set_sample_rate(pin.MSR_AP_S, sample_freq, act_freq);
		if(!success)
			result.set_value(0);
	}

	hw.dig->stop();
	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_group.MSR_A);
	hw.dig->define_waveform(pin_group.MSR_A, "wave_1P", 1024);
	suppress = TRUE;
	success = hw.dig->set_sample_rate(pin.MSR_AP_S, NULL, sample_freq, act_freq);
	if(!success)
		result.set_value(0);
	else
	{
		hw.dig->select_waveform(pin.MSR_AP_S, "wave_1P");
		success = hw.dig->set_sample_rate(pin.MSR_AP_S, NULL, sample_freq, act_freq);
		if(!success)
			result.set_value(0);
	}

	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
	hw.dig->stop();

}
