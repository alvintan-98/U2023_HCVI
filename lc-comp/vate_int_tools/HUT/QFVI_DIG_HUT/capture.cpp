//==============================================================================
// capture.cpp (User function)
//
//	void capture_user_init(test_function& func)
//	void capture(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "capture.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void capture_user_init(test_function& func)
{
	capture_params *ours;
	ours = (capture_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void capture(test_function& func)
{
	// The two lines below must be the first two in the function.
	capture_params *ours;
	ours = (capture_params *)func.params;

//	BOOL success;
	hw.vi->disable_alarm_checking();
	msDouble result(pin.DummyPin);
	msUShort wave_status(pin_group.MSR_AP);
	msDouble sample_rate(pin_group.MSR_AP);
	msUInt not_captured(pin_group.MSR_AP);
	msDouble act_sample_freq(pin_group.MSR_AP);
	result.set_value(1);
	sample_rate = 7000;
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 4096);
	hw.dig->select_waveform(pin_group.MSR_AP, "wave_1P");
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin_group.MSR_AP, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.MSR_AP,sample_rate,act_sample_freq);
	hw.dig->set_sample_count(pin_group.MSR_AP,4096);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);

	hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
	if ( EQUAL != Compare(wave_status, DIG_WF_WAITING_FOR_ARM))
		result.set_value(0);
	else
	{
		hw.dig->capture(pin_group.MSR_AP, "wave_1P", TRG_HANDLE); 
		hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
		if ( EQUAL != Compare(wave_status, DIG_WF_CAPTURING))
			result.set_value(0);
	}
	//hw.dig->stop();
	hw.QFVI->initialize(alias.QFVI);

	// deal with current waveform
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 4096);
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin_group.MSR_AP, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.MSR_AP,sample_rate,act_sample_freq);
	hw.dig->set_sample_count(pin_group.MSR_AP,4096);

	hw.dig->select_waveform(pin.MSR_AP_S, "wave_1P");
	hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
	if ( EQUAL != Compare(wave_status, DIG_WF_WAITING_FOR_ARM))
		result.set_value(0);
	else
	{
		hw.dig->capture(pin_group.MSR_AP, TRG_HANDLE); 
		hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
		if ( EQUAL != Compare(wave_status, DIG_WF_CAPTURING))
			result.set_value(0);
	}
	//hw.dig->stop();
	hw.QFVI->initialize(alias.QFVI);
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
