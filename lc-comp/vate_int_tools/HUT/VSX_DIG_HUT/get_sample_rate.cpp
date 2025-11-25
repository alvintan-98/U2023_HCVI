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
	hw.vi->disable_alarm_checking();
	BOOL success;
	msDouble result(pin.DummyPin);

	msDouble sample_freq(pin.FH_1);
	msDouble sample_freq_get(pin.FH_1);
	msDouble sample_freq_MH(pin.MH_1);
	msDouble sample_freq_all(pin_group.ForceAndMeas);
	msDouble act_freq(pin.FH_1);
	msDouble act_freq_MH(pin.MH_1);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);

	suppress = FALSE;
	error_ret = FALSE;
	sample_freq.set_value(10e3);
	sample_freq_all.set_value(10e3);
	
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);	
	hw.dig->define_waveform(pin_group.ForceHi, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MeasHi, "wave_2P", 1024);
	hw.dig->set_sample_rate(pin.FH_1,/* "wave_1P",*/ sample_freq, act_freq);

	result.set_value(1);

	suppress = TRUE;
	success = hw.dig->get_sample_rate(pin.FH_1, sample_freq_get);
	if ( EQUAL != Compare(sample_freq_get, act_freq))
		result.set_value(0);
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);
	//LL functions
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
	suppress = TRUE;
	error_ret = FALSE;
	sample_freq_MH = 30e3;
	hw.dig->set_sample_rate(pin.MH_1,/* "wave_1P",*/ sample_freq_MH, act_freq_MH);
	
	success = hw.VSX->set_sample_frequency(alias.VSX_1,0xF,30e3,VSX_MEASURE_V);
	success = hw.VSX->set_sample_frequency(alias.VSX_2,0xF,30e3,VSX_MEASURE_V);

	success = hw.dig->get_sample_rate(pin.FH_1, sample_freq_get);
	//act_freq = 30e3;
	result.set_value(1);
	if ( EQUAL != Compare(sample_freq_get, act_freq_MH))
		result.set_value(0);
	smartDatalog(result, POWER_UNIT, 2, pin.DummyPin);
	success = hw.VSX->set_sample_period(alias.VSX_1,0xF,1/30e3);
	success = hw.VSX->set_sample_period(alias.VSX_2,0xF,1/30e3);
	success = hw.dig->get_sample_rate(pin.FH_1, sample_freq_get);
	result.set_value(1);
	if ( EQUAL != Compare(sample_freq_get, act_freq_MH))
		result.set_value(0);
	smartDatalog(result, POWER_UNIT, 3, pin.DummyPin);

}
