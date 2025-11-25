//==============================================================================
// select_capture_type.cpp (User function)
//
//	void select_capture_type_user_init(test_function& func)
//	void select_capture_type(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "select_capture_type.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void select_capture_type_user_init(test_function& func)
{
	select_capture_type_params *ours;
	ours = (select_capture_type_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void select_capture_type(test_function& func)
{
	// The two lines below must be the first two in the function.
	select_capture_type_params *ours;
	ours = (select_capture_type_params *)func.params;

	BOOL success;
	msDouble result(pin.DummyPin);
	msDouble result2(pin.DummyPin);
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_2P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_3P", 1024);
	hw.dig->select_waveform(pin_group.MSR_AP, "wave_1P");
	error_ret = FALSE;
	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->select_capture_type(pin.MSR_AP_S, "wave_1P", DIG_CT_VOLTAGE);
	error_ret = FALSE;
	hw.dig->select_capture_type(pin.MSR_AP_S, DIG_CT_VOLTAGE);
	if(!success || error_ret)
		result.set_value(0);
	else
	{
		success = hw.dig->select_capture_type(pin.MSR_AP_S, "wave_2P", DIG_CT_CURRENT);

		if(!success)
			result.set_value(0);
		else
		{
			success = hw.dig->set_range(pin.MSR_AP_S, "wave_1P", 10);
			if(!success)
				result.set_value(0);
			else
			{
				success = hw.dig->set_range(pin.MSR_AP_S, "wave_2P", 0.1);
				hw.dig->select_waveform(pin_group.MSR_AP, "wave_2P");
				success = hw.dig->set_range(pin.MSR_AP_S, "wave_2P", 10);
				if(success)
					result.set_value(0);
				else
				{
					hw.dig->select_capture_type(pin.MSR_AP_S, "wave_2P", DIG_CT_VOLTAGE);
					hw.dig->select_waveform(pin_group.MSR_AP, "wave_2P");
					error_ret = FALSE;
					hw.dig->select_capture_type(pin.MSR_AP_S, DIG_CT_CURRENT);
					success = hw.dig->set_range(pin.MSR_AP_S, 10);
					if(success)
						result.set_value(0);

					else
					{
						error_ret = FALSE;
						success = hw.dig->set_range(pin.MSR_AP_S, "wave_3P", 0.1);
						hw.dig->select_waveform(pin_group.MSR_AP, "wave_3P");
						success = hw.dig->set_range(pin.MSR_AP_S, "wave_3P", 10);
						hw.dig->select_waveform(pin_group.MSR_AP, "wave_3P");
						success = hw.dig->select_capture_type(pin.MSR_AP_S, pin.MSR_AN_S, "wave_3P", DIG_CT_VOLTAGE_DIFF);
	
						hw.dig->select_capture_type(pin.MSR_AP_S, pin.MSR_AN_S, NULL, DIG_CT_VOLTAGE_DIFF);
							if(!success || error_ret)
								result.set_value(0);
							else
							{
								success = hw.dig->set_range(pin.MSR_AP_S, "wave_3P", 11);
								if(success)
									result.set_value(0);
							}


					}
				}
			}
		}
	}
	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_group.MSR_AP);		
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
