//==============================================================================
// set_sample_count.cpp (User function)
//
//	void set_sample_count_user_init(test_function& func)
//	void set_sample_count(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_sample_count.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_sample_count_user_init(test_function& func)
{
	set_sample_count_params *ours;
	ours = (set_sample_count_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_sample_count(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_sample_count_params *ours;
	ours = (set_sample_count_params *)func.params;

	BOOL success;
	msDouble result(pin.DummyPin);
hw.vi->disable_alarm_checking();
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 4096);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_2P", 4096);
	
	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->set_sample_count(pin_group.MSR_AP, "wave_1P", 4000);
	error_ret = FALSE;
	hw.dig->set_sample_count(pin_group.MSR_AP, 4000);
	hw.dig->set_sample_count(pin_group.MSR_AP, NULL,4000);
	if(!success || error_ret)
		result.set_value(0);
	else
	{
		suppress = FALSE;
		hw.dig->select_waveform(pin.MSR_AP_S, "wave_1P");
		error_ret = FALSE;
		suppress = TRUE;

		success = hw.dig->set_sample_count(pin_group.MSR_AP, 4000);
		success = hw.dig->set_sample_count(pin_group.MSR_AP,NULL, 4000);

		if(error_ret)
			result.set_value(0);
		else
		{
			success = hw.dig->set_sample_count(pin_group.MSR_AP, 4097);
			success = hw.dig->set_sample_count(pin_group.MSR_AP, NULL,4097);
			
			if(success)
				result.set_value(0);
		}
	}
	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_group.MSR_AP);		
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
