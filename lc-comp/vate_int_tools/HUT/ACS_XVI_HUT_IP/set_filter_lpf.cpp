//==============================================================================
// set_filter_lpf.cpp (User function)
//
//	void set_filter_lpf_user_init(test_function& func)
//	void set_filter_lpf(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_filter_lpf.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_filter_lpf_user_init(test_function& func)
{
	set_filter_lpf_params *ours;
	ours = (set_filter_lpf_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_filter_lpf(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_filter_lpf_params *ours;
	ours = (set_filter_lpf_params *)func.params;

		int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	msDouble dig_desired_sf(XVI_DATA_PIN), dig_actual_sf(XVI_DATA_PIN);
	double xvi_digitizing_rate = 200.0e+3;
	awg_desired_sf = 8e6;//250000Hz

	bool is_ok = true;
	int site_count = 0;
	UF.Site.GetSiteCount(site_count);
	hw.awg->stop_awg(pin.ACS_OUT);

	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////
	int sample_count = 32;
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin_1MHz",sample_count)) // load sinus from file 1 mH if rate = 32mHz
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	hw.awg->set_output(ACS_OUT_PIN, 10.0, .0);
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);

	hw.vi->connect(XVI_DATA_PIN);
	hw.awg->connect_awg(ACS_OUT_PIN);

	DIG_TRIGGER_HANDLE_t h_dig_trig_source;
	bool delayed;
	double holdoff = 0.0, delay = 0.0, timeout;
	msDouble results(XVI_DATA_PIN, 1024);
	msUShort dig_read_status(XVI_DATA_PIN);
	
	hw.dig->define_waveform(XVI_DATA_PIN, "dig_input", 1024);
	hw.dig->select_waveform(XVI_DATA_PIN, "dig_input");
	
	dig_desired_sf = xvi_digitizing_rate;
	hw.dig->set_sample_rate(XVI_DATA_PIN, "dig_input", dig_desired_sf, dig_actual_sf);
	hw.dig->set_range(XVI_DATA_PIN,30.0);
	delayed = false;
	hw.dig->config_trigger_source_software(delayed, holdoff, delay, h_dig_trig_source);
	AWG_TRIGGER_HANDLE_t trigger_handle;
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_filter_none(ACS_OUT_PIN);
	hw.awg->start_awg(ACS_OUT_PIN, trigger_handle,"sin_1MHz");
	hw.awg->trigger(ACS_OUT_PIN);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);

	// analyze results
	//********************************************************************//

	double max_value =0;
	double min_value =0;
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			results.get_max(site,pin.XVI_DATA,&max_value);
			results.get_min(site,pin.XVI_DATA,&min_value);
			simpleDatalog(max_value - min_value,POWER_UNIT,1,site);
		}
	}

	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);//,AWG_LPF_NOISE_REDUCTION
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);

	// analyze results
	//********************************************************************//


	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			results.get_max(site,pin.XVI_DATA,&max_value);
			results.get_min(site,pin.XVI_DATA,&min_value);
			simpleDatalog(max_value - min_value,POWER_UNIT,2,site);
		}
	}
	hw.awg->set_filter_lpf(ACS_OUT_PIN,500e3);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);

	// analyze results
	//********************************************************************//

	for (int site = 1; site <= site_count; site++)
	{
	if (UF.Site.IsSiteActive(site))
		{
			results.get_max(site,pin.XVI_DATA,&max_value);
			results.get_min(site,pin.XVI_DATA,&min_value);
			simpleDatalog(max_value - min_value,POWER_UNIT,3,site);
		}
	}
	hw.awg->set_filter_none(ACS_OUT_PIN);
	hw.awg->stop_awg(pin.ACS_OUT);
}
