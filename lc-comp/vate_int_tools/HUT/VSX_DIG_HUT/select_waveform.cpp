//==============================================================================
// select_waveform.cpp (User function)
//
//	void select_waveform_user_init(test_function& func)
//	void select_waveform(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "select_waveform.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void select_waveform_user_init(test_function& func)
{
	select_waveform_params *ours;
	ours = (select_waveform_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void select_waveform(test_function& func)
{
	// The two lines below must be the first two in the function.
	select_waveform_params *ours;
	ours = (select_waveform_params *)func.params;
hw.vi->disable_alarm_checking();
	BOOL success;
	msDouble result(pin.DummyPin);
	msDouble result2(pin.DummyPin);
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);	
	hw.dig->define_waveform(pin_group.ForceAndMeas, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.ForceAndMeas, "wave_2P", 1024);
	//hw.dig->define_waveform(pin_group.MSR_AP, "wave_3P", 1024);
	error_ret = FALSE;
	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->set_sample_count(pin_group.ForceAndMeas, 1020);
	if(!success)
		result.set_value(0);
	else
	{
		suppress = FALSE;
		hw.dig->select_waveform(pin.FH_1, "wave_1P");
		error_ret = FALSE;
		suppress = TRUE;

		success = hw.dig->set_sample_count(pin_group.ForceAndMeas, 1020);
		if(error_ret)
			result.set_value(0);
		else
		{
			success = hw.dig->select_waveform(pin.MH_1, "wave_3SP");
			if(success)
				result.set_value(0);
		}
	}
	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);		
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
