//==============================================================================
// set_defaults.cpp (User function)
//
//	void set_defaults_user_init(test_function& func)
//	void set_defaults(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_defaults.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_defaults_user_init(test_function& func)
{
	set_defaults_params *ours;
	ours = (set_defaults_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_defaults(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_defaults_params *ours;
	ours = (set_defaults_params *)func.params;
	short TestNum =1;
hw.vi->disable_alarm_checking();
	msDouble result_ret(pin.MSR_AP_S);
	DIG_CLOCK_SRC_HANDLE_t clock_handle_internal;
	msDouble des_samp_freq(pin.MSR_AP_S);
	msDouble act_samp_freq(pin.MSR_AP_S);
	double des_dig_freq = 300e3;
	des_samp_freq = des_dig_freq;
	DIG_TRIGGER_HANDLE_t hTriggerSource;
	msUShort wave_status(pin.MSR_AP_S);
	msUInt not_captured(pin.MSR_AP_S);
	int maxSites;

	UF.Site.GetSiteCount(maxSites);
	hw.dig->release_all_waveforms(pin.MSR_AP_S);
	hw.dig->define_waveform(pin.MSR_AP_S, "waveform_name_000001", 1024);
	hw.dig->set_sample_rate(pin.MSR_AP_S, "waveform_name_000001", des_samp_freq, act_samp_freq);
	hw.dig->connect(pin.MSR_AP_S);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0., 0., hTriggerSource);
	hw.dig->set_ref_clock(pin.MSR_AP_S, "waveform_name_000001", clock_handle_internal);
	hw.dig->set_sample_rate(pin.MSR_AP_S, "waveform_name_000001", des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin.MSR_AP_S, "waveform_name_000001",1024);
	hw.dig->select_waveform(pin.MSR_AP_S, "waveform_name_000001");
	hw.dig->set_range(pin.MSR_AP_S, 5.0);
	hw.dig->capture(pin.MSR_AP_S, "waveform_name_000001", hTriggerSource);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.1.5>");
	UF.Timer.Delay(0.1);
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults(pin.MSR_AP_S, true);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;

	hw.dig->query_waveform(pin.MSR_AP_S,"waveform_name_000001",wave_status,&not_captured);
	unsigned short stat = 0;

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			
			wave_status.get_site_pin_sample_value(site,pin.MSR_AP_S,0,&stat);
			if(stat != DIG_WF_IDLE) 
				result_ret.set_site_value(site,0);
			//printf ("selected site %d ,status %d\n",site,stat);
		}
	}
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin.MSR_AP_S);
	suppress = FALSE;

}
