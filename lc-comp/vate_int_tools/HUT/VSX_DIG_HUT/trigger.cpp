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
	hw.vi->disable_alarm_checking();
	BOOL success;
	msDouble result(pin.DummyPin);
	msUShort wave_status(pin_group.ForceHi);
	msUInt not_captured(pin_group.ForceHi);
	msDouble sample_rate(pin_group.ForceHi);
	msDouble act_sample_freq(pin_group.ForceHi);
	result.set_value(1);
	sample_rate = 7000;
	hw.dig->release_all_waveforms(pin_group.ForceHi);	
	hw.dig->define_waveform(pin_group.ForceHi, "wave_1P", 1024);
	hw.dig->select_waveform(pin_group.ForceHi, "wave_1P");
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	DIG_TRIGGER_HANDLE_t hTriggerSource;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin_group.ForceHi, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.ForceHi,sample_rate,act_sample_freq);
	hw.dig->set_sample_count(pin_group.ForceHi,1024);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource); // start waveform from trigger() API

	hw.dig->query_waveform(pin_group.ForceHi, "wave_1P", wave_status, &not_captured);
	if ( EQUAL != Compare(wave_status, DIG_WF_WAITING_FOR_ARM))
		result.set_value(0);
	else
	{
		suppress = TRUE;
		success = hw.dig->trigger(pin_group.ForceHi);//trigger without arming == false
		if (success)
			result.set_value(0);
		hw.dig->query_waveform(pin_group.ForceHi, "wave_1P", wave_status, &not_captured);
		if ( EQUAL != Compare(wave_status, DIG_WF_WAITING_FOR_ARM))
			result.set_value(0);
		success = hw.dig->capture(pin_group.ForceHi, hTriggerSource);
		if (!success)
			result.set_value(0);
		hw.dig->query_waveform(pin_group.ForceHi, "wave_1P", wave_status, &not_captured);
		if ( EQUAL != Compare(wave_status, DIG_WF_WAITING_FOR_TRIGGER))
			result.set_value(0);
		success = hw.dig->trigger(pin_group.ForceHi);//trigger after arming  
		if (!success)
			result.set_value(0);
		hw.dig->query_waveform(pin_group.ForceHi, "wave_1P", wave_status, &not_captured);
		if ( EQUAL != Compare(wave_status, DIG_WF_CAPTURING))
			result.set_value(0);
		success = hw.dig->trigger(pin_group.ForceHi);//re-trigger while capture  
		if (success)
			result.set_value(0);

	}
	hw.dig->stop();
	suppress = FALSE;
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
