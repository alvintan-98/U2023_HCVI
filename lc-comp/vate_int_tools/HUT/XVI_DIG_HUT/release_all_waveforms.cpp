//==============================================================================
// release_all_waveforms.cpp (User function)
//
//	void release_all_waveforms_user_init(test_function& func)
//	void release_all_waveforms(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "release_all_waveforms.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void release_all_waveforms_user_init(test_function& func)
{
	release_all_waveforms_params *ours;
	ours = (release_all_waveforms_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void release_all_waveforms(test_function& func)
{
	// The two lines below must be the first two in the function.
	release_all_waveforms_params *ours;
	ours = (release_all_waveforms_params *)func.params;

	BOOL success;
	msDouble result(pin.DummyPin);
	msDouble result2(pin.DummyPin);
	msDouble desired_freq(pin_group.MSR_AP);
	msDouble actual_freq(pin_group.MSR_AP);
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_2P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_3RP", 1024);
	error_ret = FALSE;
	suppress = TRUE;
	result.set_value(1);
	desired_freq = 1e5;
	success = hw.dig->set_sample_count(pin_group.MSR_AP, "wave_1P", 1020);
	if(error_ret)
		result.set_value(0);
	else
	{
		success = hw.dig->set_sample_count(pin_group.MSR_AP, "wave_2P", 1020);
		if(error_ret)
			result.set_value(0);
		else
		{
			success = hw.dig->set_sample_count(pin_group.MSR_AP, "wave_3RP", 1020);
				if(error_ret)
					result.set_value(0);
		}
	}
	suppress = FALSE;
	error_ret = FALSE;
	result2.set_value(1);

	msUShort status(pin_group.MSR_AP) ;
	msUInt not_captured(pin_group.MSR_AP);
	status.set_value(0);
	hw.dig->select_waveform(pin_group.MSR_AP,"wave_1P");
	hw.dig->query_waveform(pin_group.MSR_AP,"wave_1P",status);
	hw.dig->query_waveform(pin_group.MSR_AP,"wave_1P",status,&not_captured);
	if ( EQUAL != Compare(status, 2))//XVI_WF_WAITING_FOR_ARM
		result2.set_value(0);

	status = 0;
	hw.dig->select_waveform(pin_group.MSR_AP,"wave_2P");
	hw.dig->query_waveform(pin_group.MSR_AP,"wave_2P",status,&not_captured);
	if ( EQUAL != Compare(status, 2))//XVI_WF_WAITING_FOR_ARM
		result2.set_value(0);

	status = 0;
	hw.dig->select_waveform(pin_group.MSR_AP,"wave_3RP");
	hw.dig->query_waveform(pin_group.MSR_AP,"wave_3RP",status,&not_captured);
	if ( EQUAL != Compare(status, 2))//XVI_WF_WAITING_FOR_ARM
		result2.set_value(0);

	hw.dig->release_all_waveforms(pin_group.MSR_AP);

	status = 0;
	hw.dig->query_waveform(pin_group.MSR_AP,"wave_1P",status,&not_captured);
	if ( EQUAL != Compare(status, DIG_WF_DEFINED)) 
		result2.set_value(0);

	status = 0;
	hw.dig->query_waveform(pin_group.MSR_AP,"wave_2P",status,&not_captured);
	if ( EQUAL != Compare(status, DIG_WF_DEFINED)) 
		result2.set_value(0);

	status = 0;
	hw.dig->query_waveform(pin_group.MSR_AP,"wave_3RP",status,&not_captured);
	if ( EQUAL != Compare(status, DIG_WF_DEFINED)) 
		result2.set_value(0);

	suppress = TRUE;

	//
	hw.dig->release_all_waveforms(pin_group.MSR_AN);

	if(error_ret)
		result.set_value(0);
	//


	//
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin_group.MSR_AP, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	hw.dig->config_trigger_source_software(true, 0, 0, TRG_HANDLE);
	hw.dig->select_waveform(pin_group.MSR_AP, "wave_1P");

	hw.dig->capture(pin_group.MSR_AP, "wave_1P", TRG_HANDLE);
	hw.dig->release_all_waveforms(pin_group.MSR_AP);
	if(!error_ret)
		result.set_value(0);
	hw.dig->trigger(pin_group.MSR_AP);
	hw.dig->release_all_waveforms(pin_group.MSR_AP);
	if(!error_ret)
		result.set_value(0);
	//

	hw.dig->stop();
	hw.dig->release_all_waveforms(pin_group.MSR_AP);

	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
	smartDatalog(result2, POWER_UNIT, 2, pin.DummyPin);

}
