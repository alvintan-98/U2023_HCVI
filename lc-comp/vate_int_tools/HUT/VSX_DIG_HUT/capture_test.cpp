//==============================================================================
// capture_test.cpp (User function)
//
//	void capture_test_user_init(test_function& func)
//	void capture_test(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "capture_test.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void capture_test_user_init(test_function& func)
{
	capture_test_params *ours;
	ours = (capture_test_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void capture_test(test_function& func)
{
	// The two lines below must be the first two in the function.
	capture_test_params *ours;
	ours = (capture_test_params *)func.params;
	BOOL success;
	hw.vi->disable_alarm_checking();
	msDouble result(pin.DummyPin);
	msDouble sample_freq(pin_group.ForceHi);
	msDouble act_freq(pin_group.ForceHi);

	msUShort status(pin_group.ForceHi);
	msUInt not_captured(pin_group.ForceHi);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->config_trigger_source_software(true, 0, 0, TRG_HANDLE);

	suppress = FALSE;
	error_ret = FALSE;
	double d_sample_freq = 10e3;
	sample_freq.set_value(d_sample_freq);
	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	//hw.dig->release_all_waveforms(pin.FH_1);
	//hw.dig->release_all_waveforms(pin.FH_2);
	//hw.dig->stop(pin_group.ForceHi);
	//UF.Timer.Delay(1024*1.5/d_sample_freq);
	//hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);
	//hw.dig->query_waveform(pin_group.ForceHi,"wave_2P",status,&not_captured);

	hw.dig->release_all_waveforms(pin_group.ForceHi);	
	//hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);
	//	hw.dig->query_waveform(pin_group.ForceHi,"wave_2P",status,&not_captured);

	hw.dig->stop(pin_group.ForceHi);
	//hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);
		//hw.dig->query_waveform(pin_group.ForceHi,"wave_2P",status,&not_captured);


	hw.dig->define_waveform(pin_group.ForceHi, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.ForceHi, "wave_2P", 1024);
	hw.dig->set_sample_rate(pin_group.ForceHi, "wave_1P", sample_freq, act_freq);
	hw.dig->set_sample_rate(pin_group.ForceHi, "wave_2P", sample_freq, act_freq);

	result.set_value(1);
	suppress = FALSE;
	hw.dig->set_ref_clock(pin_group.ForceHi, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_ref_clock(pin_group.ForceHi, "wave_2P", DIG_CLOCK_HANDLE_INT1);
	//hw.dig->select_waveform(pin_group.ForceHi, "wave_1P");
	msDouble m_result(pin_group.ForceHi);
	hw.dig->select_capture_type(pin_group.ForceHi,"wave_1P",DIG_CT_VOLTAGE);
	hw.dig->select_capture_type(pin.FH_1,"wave_2P",DIG_CT_CURRENT);
	hw.dig->set_range(pin_group.ForceHi,"wave_1P",1250);
	hw.dig->set_range(pin.FH_1,"wave_2P",0.001);
	hw.dig->select_waveform(pin.FH_1,"wave_1P");
hw.dig->select_waveform(pin.FH_1,"wave_2P");

	success = hw.dig->capture(pin_group.ForceHi,  "wave_1P", TRG_HANDLE);
success = hw.dig->capture(pin.FH_1,  "wave_2P", TRG_HANDLE);
	if(!success)
		result.set_value(0);
	hw.dig->trigger(pin_group.ForceHi);
	UF.Timer.Delay(1024*1.5/d_sample_freq);

	hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);
	//hw.dig->query_waveform(pin.FH_1,"wave_2P",status,&not_captured);
	hw.dig->stop(pin_group.ForceHi);
	//hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);

	suppress = FALSE;
	smartDatalog(status, POWER_UNIT, 1, pin_group.ForceHi);
	smartDatalog(not_captured, POWER_UNIT, 3, pin_group.ForceHi);

}
