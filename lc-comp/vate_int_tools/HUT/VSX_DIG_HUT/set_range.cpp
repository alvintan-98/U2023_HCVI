//==============================================================================
// set_range.cpp (User function)
//
//	void set_range_user_init(test_function& func)
//	void set_range(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_range.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_range_user_init(test_function& func)
{
	set_range_params *ours;
	ours = (set_range_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_range(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_range_params *ours;
	ours = (set_range_params *)func.params;

	BOOL success;
	hw.vi->disable_alarm_checking();
	msDouble result(pin.DummyPin);
	msDouble result2(pin.DummyPin);
	
	hw.dig->release_all_waveforms(pin_group.ForceHi);	
	hw.dig->define_waveform(pin_group.ForceHi, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.ForceHi, "wave_2P", 1024);
	msDouble des_freq(pin_group.ForceHi);
	msDouble act_freq(pin_group.ForceHi);
	des_freq = 10000;
	hw.dig->set_sample_rate(pin_group.ForceHi,"wave_1P",des_freq,act_freq);
	hw.dig->set_sample_rate(pin_group.ForceHi,"wave_2P",des_freq,act_freq);


	hw.dig->select_waveform(pin_group.ForceHi, "wave_1P");
	
	hw.dig->select_capture_type(pin.FH_1, "wave_1P", DIG_CT_VOLTAGE);
			
	
	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->set_range(pin.FH_1, 10);
	error_ret = FALSE;
	hw.dig->set_range(pin.FH_1, "wave_1P", 10);
	if(error_ret || !success)
		result.set_value(0);
	else
	{
		success = hw.dig->set_range(pin.FH_1, "wave_1P", 1251);
		error_ret = FALSE;
		hw.dig->set_range(pin.FH_1, "wave_1P", 1251);
		if(success || !error_ret)
			result.set_value(0);
		else
		{
			suppress = TRUE;
			hw.dig->select_waveform(pin_group.ForceHi, "wave_2P");

			hw.dig->select_capture_type(pin.FH_1, "wave_2P", DIG_CT_CURRENT);
			success = hw.dig->set_range(pin.FH_1, "wave_2P", 10);
			error_ret = FALSE;
			hw.dig->set_range(pin.FH_1, 10);
			if(success || !error_ret)
				result.set_value(0);
			else
			{
				success = hw.dig->set_range(pin.FH_1, "wave_2P", 10e-3);
				if(!success)
					result.set_value(0);
				else
				{
					success = hw.dig->set_range(pin.FH_1, 10e-3);
					if(!success)
						result.set_value(0);
				}
			}
		}
	}
	suppress = FALSE;
	
	hw.dig->release_all_waveforms(pin_group.ForceHi);	
	hw.dig->select_capture_type(pin.FH_1, "wave_2P", DIG_CT_VOLTAGE);
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
