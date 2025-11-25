//==============================================================================
// define_waveform.cpp (User function)
//
//	void define_waveform_user_init(test_function& func)
//	void define_waveform(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "define_waveform.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void define_waveform_user_init(test_function& func)
{
	define_waveform_params *ours;
	ours = (define_waveform_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void define_waveform(test_function& func)
{
	// The two lines below must be the first two in the function.
	define_waveform_params *ours;
	ours = (define_waveform_params *)func.params;
hw.vi->disable_alarm_checking();
	BOOL success;
	hw.QFVI->initialize(alias.QFVI);
	msDouble result(pin.DummyPin);
	msDouble result2(pin.DummyPin);
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_2P", 1024);

	
	error_ret = FALSE;
	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->select_waveform(pin_group.MSR_AP, "wave_1P");
	if(!success)
		result.set_value(0);
	else
	{
		success = hw.dig->select_waveform(pin_group.MSR_AP, "wave_3DP");
		if(success)
			result.set_value(0);
		else
		{
			success = hw.dig->select_waveform(pin_group.MSR_AP, "wave_2P");
				if(!success)
					result.set_value(0);
				else
				{
					error_ret = FALSE;
					hw.dig->define_waveform(pin_group.MSR_AP, "wave_3DP", 4097);
					if(!error_ret)
							result.set_value(0);
					success = hw.dig->select_waveform(pin_group.MSR_AP, "wave_3DP");
					if(success)
							result.set_value(0);
					else
					{
						error_ret = FALSE;
						hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 4096); // redefine
						success = hw.dig->select_waveform(pin_group.MSR_AP, "wave_1P");
							if(!success || error_ret)
								result.set_value(0);
					}
				}
		}
	}

	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_group.MSR_AP);
	
	msDouble msd_wave_info(pin_group.MSR_A, 455);
	msDouble msd_wave_info2(pin_group.MSR_A, 455);
	msDouble msd_wave_info3(pin_group.MSR_A, 455);
	hw.dig->define_waveform("msd_wave", msd_wave_info);
	hw.dig->define_waveform("msd_wave2", msd_wave_info2);
	error_ret = FALSE;
	suppress = TRUE;
	result2.set_value(1);
	success = hw.dig->select_waveform(pin.MSR_AP_S, "msd_wave");

	if(!success)
		result2.set_value(0);
	else
	{
		success = hw.dig->select_waveform(pin.MSR_AP_S, "msd_wave3");
		if(success)
			result2.set_value(0);
		else
		{
			success = hw.dig->select_waveform(pin.MSR_AP_S, "msd_wave2");
				if(!success)
					result2.set_value(0);
		}
		hw.dig->define_waveform(pin.MSR_AP_S, "msd_wave3", 4097);
		if(!error_ret)
			result2.set_value(0);
	}

	suppress = FALSE;
	error_ret = FALSE;
	hw.dig->release_all_waveforms(pin_group.MSR_A);
	//hw.dig->release_all_waveforms(pin_group.MSR_B);
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
	smartDatalog(result2, POWER_UNIT, 2, pin.DummyPin);


}
