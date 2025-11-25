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
hw.vi->disable_alarm_checking();
	BOOL success;
	msDouble result(pin.DummyPin);
	msDouble result2(pin.DummyPin);
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_2P", 1024);
	hw.dig->select_waveform(pin_group.MSR_AP, "wave_1P");
	error_ret = FALSE;
	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->select_capture_type(pin.MSR_AP_S, "wave_1P", DIG_CT_VOLTAGE);
	error_ret = FALSE;
	hw.dig->select_capture_type(pin.MSR_AP_S, DIG_CT_VOLTAGE);
	if(!success || error_ret)
		result.set_value(0);
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);

	error_ret = FALSE;
	success = hw.dig->select_capture_type(pin.MSR_AP_S, "wave_2P", DIG_CT_CURRENT);
	result.set_value(1);
	if(!success)
		result.set_value(0);
	smartDatalog(result, POWER_UNIT, 2, pin.DummyPin);
	//waveform name - NULL
	error_ret = FALSE;
	success = hw.dig->select_capture_type(pin.MSR_AP_S, DIG_CT_VOLTAGE);
	result.set_value(1);
	if(!success)
		result.set_value(0);
	smartDatalog(result, POWER_UNIT, 3, pin.DummyPin);

	error_ret = FALSE;
	success = hw.dig->select_capture_type(pin.MSR_AP_S, DIG_CT_CURRENT);
	result.set_value(1);
	if(!success)
		result.set_value(0);
	smartDatalog(result, POWER_UNIT, 4, pin.DummyPin);
	result.set_value(1);
	error_ret = FALSE;
	success = hw.dig->select_capture_type(pin.MSR_AP_S,"wave_2P", DIG_CT_VOLTAGE_DIFF);
	if(success || !error_ret)
		result.set_value(0);
	smartDatalog(result, POWER_UNIT, 5, pin.DummyPin);// diff type should return error
//DIFF
	error_ret = FALSE;
	suppress = TRUE;
	result.set_value(1);
	success = hw.dig->select_capture_type(pin.MSR_AP_S, pin.QFVI_DIFF,"wave_1P", DIG_CT_VOLTAGE_DIFF);
	if(success || !error_ret)
		result.set_value(0);
	smartDatalog(result, POWER_UNIT, 6, pin.DummyPin);


	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_group.MSR_AP);		
}
