//==============================================================================
// stop_awg.cpp (User function)
//
//	void stop_awg_user_init(test_function& func)
//	void stop_awg(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "stop_awg.h"
#define SITES_NUMBER 2
// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void stop_awg_user_init(test_function& func)
{
	stop_awg_params *ours;
	ours = (stop_awg_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void stop_awg(test_function& func)
{
	// The two lines below must be the first two in the function.
	stop_awg_params *ours;
	ours = (stop_awg_params *)func.params;

	int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	msDouble awg_desired_fs(ACS_OUT_PIN), awg_actual_fs(ACS_OUT_PIN);
	msDouble dig_desired_fs(XVI_DATA_PIN), dig_actual_fs(XVI_DATA_PIN);
	
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	
	if (!create_wf_manually_and_load(ACS_OUT_PIN, "pulse"))
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	//check start_awg(pin_or_pin_group);
	awg_desired_fs = 1.6e+6;
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_fs, awg_actual_fs);
	hw.awg->set_output(ACS_OUT_PIN, 5.0, 0.0);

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
	
	dig_desired_fs = 200.0e+3;
	hw.dig->set_sample_rate(XVI_DATA_PIN, "dig_input", dig_desired_fs, dig_actual_fs);
	
	delayed = false;
	hw.dig->config_trigger_source_software(delayed, holdoff, delay, h_dig_trig_source);
	
	hw.awg->start_awg(ACS_OUT_PIN);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	
	// analyze results
	int site_count = 0;
	UF.Site.GetSiteCount(site_count);
	double wf_max_value = 0.0, wf_min_value = 0.0, Vpp[SITES_NUMBER];

	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &wf_max_value);
			results.get_min(site, XVI_DATA_PIN, &wf_min_value);
			Vpp[site-1] = wf_max_value - wf_min_value;
		}
	}

	UF.Timer.Delay(0.1);
	hw.awg->stop_awg(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	double stop_max_value = 0.0, stop_min_value = 0.0, stop_Vpp[SITES_NUMBER];

	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &wf_max_value);
			results.get_min(site, XVI_DATA_PIN, &wf_min_value);
	
			stop_Vpp[site-1] = stop_max_value - stop_min_value;
		}
	}
	BOOL result = FALSE;
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			result = FALSE;
			if ((2.0 < Vpp[site-1]) && (Vpp[site-1] < 3.0) && (stop_Vpp[site-1] < 1.0))
				result = TRUE;
			simpleDatalog((unsigned short)result,POWER_UNIT,1,site);

		}
	}
	

//check stop_awg();
///////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN, 6.0, 0.0);

	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	
	hw.dig->select_waveform(XVI_DATA_PIN, "dig_input");
	
	dig_desired_fs = 200.0e+3;
	hw.dig->set_sample_rate(XVI_DATA_PIN, "dig_input", dig_desired_fs, dig_actual_fs);
	
	delayed = false;
	hw.dig->config_trigger_source_software(delayed, holdoff, delay, h_dig_trig_source);
	
	hw.awg->start_awg(ACS_OUT_PIN);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	
	// analyze results
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &wf_max_value);
			results.get_min(site, XVI_DATA_PIN, &wf_min_value);
			Vpp[site-1] = wf_max_value - wf_min_value;
		}
	}
	UF.Timer.Delay(0.1);
	hw.awg->stop_awg();
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &wf_max_value);
			results.get_min(site, XVI_DATA_PIN, &wf_min_value);
	
			stop_Vpp[site-1] = stop_max_value - stop_min_value;
		}
	}
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			result = FALSE;
			if ((2.0 < Vpp[site-1]) && (Vpp[site-1] < 3.5) && (stop_Vpp[site-1] < 1.0))
				result = TRUE;
			simpleDatalog((unsigned short)result,POWER_UNIT,2,site);

		}
	}

	
	hw.awg->disconnect_awg(ACS_OUT_PIN);
	hw.vi->disconnect(XVI_DATA_PIN);

}
