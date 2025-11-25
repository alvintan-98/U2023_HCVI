//==============================================================================
// release_waveform.cpp (User function)
//
//	void release_waveform_user_init(test_function& func)
//	void release_waveform(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "release_waveform.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void release_waveform_user_init(test_function& func)
{
	release_waveform_params *ours;
	ours = (release_waveform_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void release_waveform(test_function& func)
{
	// The two lines below must be the first two in the function.
	release_waveform_params *ours;
	ours = (release_waveform_params *)func.params;
hw.vi->disable_alarm_checking();
	BOOL success;
	msDouble result(pin.DummyPin);
	msDouble result2(pin.DummyPin);
	msDouble result3(pin.DummyPin);
	msDouble result4(pin.DummyPin);
	msUShort status(pin_group.ForceHi) ;
	hw.dig->release_all_waveforms(pin_group.ForceHi);	
	hw.dig->define_waveform(pin_group.ForceHi, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.ForceHi, "wave_2P", 1024);
	hw.dig->define_waveform(pin_group.ForceHi, "wave_3P", 1024);
	error_ret = FALSE;
	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->set_sample_count(pin_group.ForceHi, "wave_1P", 1020);
	if(error_ret)
		result.set_value(0);
	else
	{
		success = hw.dig->set_sample_count(pin_group.ForceHi, "wave_2P", 1020);
		if(error_ret)
			result.set_value(0);
		else
		{
			success = hw.dig->set_sample_count(pin_group.ForceHi, "wave_3P", 1020);
				if(error_ret)
					result.set_value(0);
		}
	}
	
	error_ret = FALSE;
	result2.set_value(1);
	success = hw.dig->release_waveform(pin_group.ForceHi);
	if(error_ret)
		result2.set_value(0);
	status = 0;
	hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status);
	if ( EQUAL != Compare(status, DIG_WF_DEFINED)) 
		result2.set_value(0);

	suppress = FALSE;
	hw.dig->select_waveform(pin_group.ForceHi, "wave_3P");
	suppress = TRUE;
	error_ret = FALSE;
	result3.set_value(1);
	success = hw.dig->release_waveform(pin_group.ForceHi);
	if(error_ret)
		result3.set_value(0);
	status = 0;
	hw.dig->query_waveform(pin_group.ForceHi,"wave_3P",status);
	if ( EQUAL != Compare(status, DIG_WF_DEFINED) )
		result3.set_value(0);
	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_group.ForceHi);
	msDouble msd_wave_info(pin_group.ForceHi, 455);
	hw.dig->define_waveform("msd_wave", msd_wave_info);
	msUShort statusAPS(pin_group.ForceHi);
	error_ret = FALSE;
	result4.set_value(1);
	success = hw.dig->release_waveform(pin_group.ForceHi, "msd_wave");
	status = 0;
	hw.dig->query_waveform(pin_group.ForceHi,"msd_wave",statusAPS);
	if ( EQUAL != Compare(statusAPS, DIG_WF_DEFINED)) 
		result4.set_value(0);

	suppress = TRUE;

	/////
	hw.dig->release_waveform(pin_group.ForceHi, NULL);

	if(error_ret)
		result.set_value(0);
	/////

	/////
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin_group.ForceHi, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	hw.dig->config_trigger_source_software(true, 0, 0, TRG_HANDLE);
	hw.dig->select_waveform(pin_group.ForceHi, "wave_1P");

	hw.dig->capture(pin_group.ForceHi, "wave_1P", TRG_HANDLE);
	hw.dig->release_waveform(pin_group.ForceHi);
	if(!error_ret)
		result.set_value(0);
	hw.dig->trigger(pin_group.ForceHi);
	hw.dig->release_waveform(pin_group.ForceHi);
	if(!error_ret)
		result.set_value(0);
	/////


	hw.dig->stop();

	hw.dig->release_all_waveforms(pin_group.ForceHi);
	//hw.dig->release_all_waveforms(pin_group.MSR_B);

	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
	smartDatalog(result2, POWER_UNIT, 2, pin.DummyPin);
	smartDatalog(result3, POWER_UNIT, 3, pin.DummyPin);
	smartDatalog(result4, POWER_UNIT, 4, pin.DummyPin);
}
