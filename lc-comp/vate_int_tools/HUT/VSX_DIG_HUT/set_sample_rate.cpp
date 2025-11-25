//==============================================================================
// set_sample_rate.cpp (User function)
//
//	void set_sample_rate_user_init(test_function& func)
//	void set_sample_rate(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_sample_rate.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_sample_rate_user_init(test_function& func)
{
	set_sample_rate_params *ours;
	ours = (set_sample_rate_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_sample_rate(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_sample_rate_params *ours;
	ours = (set_sample_rate_params *)func.params;
	BOOL success;
	hw.vi->disable_alarm_checking();
	msDouble result(pin.DummyPin);

	msDouble sample_freq(pin.FH_1);
	msDouble sample_freq_m(pin.FH_2);

	msDouble sample_freq_all(pin_group.ForceAndMeas);
	msDouble act_freq(pin_group.ForceAndMeas);
	msUShort status(pin_group.ForceHi);
	msUInt not_captured(pin_group.ForceHi);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);

	suppress = FALSE;
	error_ret = FALSE;
	double d_sample_freq = 10e3;
	sample_freq.set_value(d_sample_freq);
	sample_freq_all.set_value(d_sample_freq);
	
	sample_freq_m.set_value(1e6);
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);	
	hw.dig->define_waveform(pin_group.ForceAndMeas, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.ForceAndMeas, "wave_2P", 1024);
	hw.dig->set_sample_rate(pin.FH_1, "wave_1P", sample_freq, act_freq);
	result.set_value(1);
	suppress = TRUE;
	success = hw.dig->set_sample_rate(pin.FH_2, "wave_1P", sample_freq_m, act_freq);
	hw.dig->set_ref_clock(pin_group.ForceAndMeas, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	//hw.dig->select_waveform(pin_group.ForceHi, "wave_1P");
	//success = hw.dig->capture(pin_group.MSR_A,  "wave_1P", TRG_HANDLE);
		msDouble m_result(pin_group.ForceHi);
	if(success)
		result.set_value(0);
	else
	{

		hw.dig->select_capture_type(pin_group.ForceAndMeas,"wave_1P",DIG_CT_VOLTAGE);
		hw.dig->set_range(pin_group.ForceAndMeas,"wave_1P",1250);
		hw.dig->set_sample_rate(pin_group.ForceAndMeas, "wave_1P", sample_freq_all, act_freq); 
//hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);
		success = hw.dig->capture(pin_group.ForceHi,  "wave_1P", TRG_HANDLE);
		if(!success)
			result.set_value(0);
		//hw.dig->trigger(pin_group.ForceHi);

	}
	UF.Timer.Delay(1024*2/d_sample_freq);
	//hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);
	hw.dig->stop();
	msBool valid(pin_group.ForceHi);
	msDouble wf_data_D(pin_group.ForceHi,1024);
	msUShort wf_status(pin_group.ForceHi);
	//hw.dig->read_waveform(pin_group.ForceHi,"wave_1P",0.0025,wf_data_D,wf_status);
	//hw.dig->read_waveform(pin_group.ForceHi,"wave_1P",0.2,wf_data_D,wf_status,&valid);
	//hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);
	//hw.dig->stop(pin_group.ForceHi);
	//hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);

	act_freq =0;
	suppress = FALSE;

	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);
	//hw.dig->query_waveform(pin_group.ForceHi,"wave_1P",status,&not_captured);
	hw.dig->define_waveform(pin_group.ForceAndMeas, "wave_1P", 1024);
	suppress = TRUE;
	success = hw.dig->set_sample_rate(pin.FH_1, sample_freq, act_freq);
	if(!success)
		result.set_value(0);
	else
	{
		hw.dig->select_waveform(pin.FH_1, "wave_1P");
		success = hw.dig->set_sample_rate(pin.FH_1, sample_freq, act_freq);
		if(!success)
			result.set_value(0);
	}
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
