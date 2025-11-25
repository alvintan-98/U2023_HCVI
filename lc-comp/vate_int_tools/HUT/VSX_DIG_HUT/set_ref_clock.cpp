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
	hw.vi->disable_alarm_checking();
	msDouble result(pin.DummyPin);
	msDouble sample_freq(pin.FH_1);
	msDouble act_freq(pin.FH_1);
	sample_freq.set_value(10e3);
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1, DIG_CLOCK_HANDLE_INT2, DIG_CLOCK_HANDLE_EXT, DIG_CLOCK_HANDLE;
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);	
	hw.dig->define_waveform(pin_group.ForceAndMeas, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.ForceAndMeas, "wave_2P", 1024);
	hw.dig->config_clock_source_external(pin.FH_1, 100e3, DIG_CLOCK_HANDLE_EXT); 
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_sample_rate(pin.FH_1, "wave_1P",sample_freq,act_freq);
	hw.dig->set_sample_rate(pin.FH_1, "wave_2P",sample_freq,act_freq);

	hw.dig->config_clock_source_none(DIG_CLOCK_HANDLE); 

	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->set_ref_clock(pin.FH_1, "wave_1P", DIG_CLOCK_HANDLE_EXT);
	if(success)
		result.set_value(0);
	else
	{
		success = hw.dig->set_ref_clock(pin.FH_1, "wave_1P", DIG_CLOCK_HANDLE);
		if(success)
			result.set_value(0);
	}
	//smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
	//set_ref_clock for current waveform
	hw.dig->select_waveform(pin.FH_1,"wave_2P");
	suppress = TRUE;
	success = hw.dig->set_ref_clock(pin.FH_1, DIG_CLOCK_HANDLE_EXT);
	if(success)
		result.set_value(0);
	else
	{
		success = hw.dig->set_ref_clock(pin.FH_1, DIG_CLOCK_HANDLE);
		if(success)
			result.set_value(0);
	}
	success = hw.dig->set_ref_clock(pin.FH_1, DIG_CLOCK_HANDLE_INT1);
	if(!success)
		result.set_value(0);
	//hw.dig->release_all_waveforms(pin.FH_1);
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
