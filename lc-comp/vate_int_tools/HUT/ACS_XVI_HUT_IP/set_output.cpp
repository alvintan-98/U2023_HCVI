//==============================================================================
// set_output.cpp (User function)
//
//	void set_output_user_init(test_function& func)
//	void set_output(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_output.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_output_user_init(test_function& func)
{
	set_output_params *ours;
	ours = (set_output_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_output(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_output_params *ours;
	ours = (set_output_params *)func.params;

	int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	msDouble awg_desired_fs(ACS_OUT_PIN), awg_actual_fs(ACS_OUT_PIN);
	msDouble dig_desired_fs(XVI_DATA_PIN), dig_actual_fs(XVI_DATA_PIN);
	
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	awg_desired_fs = 2e+6;
//////////////////////////////////////////////////////////////////////
//	BOOL set_output(int pin_or_pin_group, double amplitude_vpp, double offset);


	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024)) // load sinus from file
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_fs, awg_actual_fs);
	hw.awg->set_output(ACS_OUT_PIN, 10.0, -2.0);
	if (!create_wf_manually_and_load(ACS_OUT_PIN, "pulse"))
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_fs, awg_actual_fs);
	hw.awg->set_output(ACS_OUT_PIN, 10.0, -2.0);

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
	double max_value = 0.0, min_value = 0.0, avg_value = 0.0;
	msDouble Vpp(XVI_DATA_PIN);
	int site_count = 0;
	UF.Site.GetSiteCount(site_count);
	msDouble offset(XVI_DATA_PIN);

	for (int site = 1; site <= site_count; site++)
		{
			if (UF.Site.IsSiteActive(site))
			{
				results.get_max(site, XVI_DATA_PIN, &max_value);
				results.get_min(site, XVI_DATA_PIN, &min_value);
				results.get_avg(site, XVI_DATA_PIN, &avg_value);
				Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
				offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
			}
		}

	smartDatalog(Vpp, POWER_UNIT, 1, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 2, XVI_DATA_PIN);
	//////////////////////////////////////////////////////////////////////
//	set_output(int pin_or_pin_group, const msDouble& amplitude_vpp, const msDouble& offset);
	//////////////////////////////////////////////////////////////////////
	msDouble  amplitude_vpp(ACS_OUT_PIN, 1024);
	amplitude_vpp =5.0;
	msDouble awg_offset(ACS_OUT_PIN, 1024);
	awg_offset= 0;
	hw.awg->set_output(ACS_OUT_PIN, amplitude_vpp, awg_offset);

	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);

	hw.awg->start_awg(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	
	// analyze results
	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}

	smartDatalog(Vpp, POWER_UNIT, 3, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 4, XVI_DATA_PIN);

//////////////////////////////////////////////////////////////////////
//set_output(int pin_or_pin_group, const char* wf_name, double amplitude_vpp, double offset);	
	
	hw.awg->set_output(ACS_OUT_PIN, "sin0", 4, 1);
	hw.awg->set_output(ACS_OUT_PIN, "pulse", 2, 0);
	
	AWG_TRIGGER_HANDLE_t trigger_handle;
	hw.awg->config_trigger_source_software(false, trigger_handle);

	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	
	// analyze results
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 5, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 6, XVI_DATA_PIN);
/////////////////////

	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"pulse");
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	
	// analyze results
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 7, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 8, XVI_DATA_PIN);
	//////////////////////////////////////////////////////////////////////
//	set_output(int pin_or_pin_group, const msDouble& amplitude_vpp, const msDouble& offset);
	//////////////////////////////////////////////////////////////////////
	amplitude_vpp =5.0;
	awg_offset= 0;

	hw.awg->set_output(ACS_OUT_PIN,"sin0", amplitude_vpp, awg_offset);
		hw.awg->config_trigger_source_software(true, trigger_handle);

	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);

	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
		hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	
	// analyze results

////////////////////////////////////////////////////////////////////////////////////

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
////////////////////////////////////////////////////////////////////////////////////

	smartDatalog(Vpp, POWER_UNIT, 9, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 10, XVI_DATA_PIN);

//////////////////////////////////////////////////////////////////////

	hw.awg->stop_awg(ACS_OUT_PIN);
	////////////////////////////////////////////////////////////////////////////////
	//Check set_output behavior according 33997_AWG_ACS_Checklist_v1_mm.xls
	////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////
	//UOD = 1 LPF - none Only Offset magnitude increase, range - 10V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_filter_none(ACS_OUT_PIN);
	double d_offset = 2.0;
	double d_level = 5.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 11, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 12, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	////////////////////////////////////////////////////////////////////////////////
	//UOD = 2 LPF - none Only level magnitude increase, range - 10V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_filter_none(ACS_OUT_PIN);
	d_offset = 2.0;
	d_level = 6.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 13, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 14, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);
	////////////////////////////////////////////////////////////////////////////////
	//UOD = 3 LPF - none Level and Offset magnitude increase, range - 10V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_filter_none(ACS_OUT_PIN);
	 d_offset = 3.0;
	 d_level = 7.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 15, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 16, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	////////////////////////////////////////////////////////////////////////////////
	//UOD = 1 LPF - 100K Only Offset magnitude increase, range - 10V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 4.0;
	 d_level = 7.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 17, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 18, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	////////////////////////////////////////////////////////////////////////////////
	//UOD = 2 LPF - 100K Only level magnitude increase, range - 10V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 4.0;
	 d_level = 8.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 19, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 20, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);
	////////////////////////////////////////////////////////////////////////////////
	//UOD = 3 LPF - 100K Level and Offset magnitude increase, range - 10V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 4.2;
	 d_level = 8.5;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 21, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 22, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	////////////////////
	////////////////////////////////////////////////////////////////////////////////
	//UOD = 1 LPF - 100K Only Offset magnitude increase, range - 1V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN,"sin0", 1.0, 0); //set range 1V
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 0.5;
	 d_level = 1.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 23, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 24, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	////////////////////////////////////////////////////////////////////////////////
	//UOD = 2 LPF - 100K Only level magnitude increase, range - 1V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 0.5;
	 d_level = 1.2;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 25, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 26, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);
	////////////////////////////////////////////////////////////////////////////////
	//UOD = 3 LPF - 100K Level and Offset magnitude increase, range - 1V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 0.7;
	 d_level = 1.3;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 27, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 28, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);
	///////////////////////////////////////////////////////////////////////////////
	//range increase
	////////////////////////////////////////////////////////////////////////////////
	//UOD = 3 LPF - 100K Level and Offset magnitude increase, range - 1V-10V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN,"sin0", 1.0, 0); //set range 1V
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 2;
	 d_level = 4.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 29, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 30, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	////////////////////////////////////////////////////////////////////////////////
	//UOD = 5 LPF - 100K level magnitude increase,offset decrease range - 1V-10V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN,"sin0", 1.0, 1); //set range 1V
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 0.5;
	 d_level = 3.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 31, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 32, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);
	////////////////////////////////////////////////////////////////////////////////
	//UOD = 4 LPF - 100K Level decrease,Offset magnitude increase, range - 1V-10V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN,"sin0", 1.0, 1); //set range 1V
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 3.0;
	 d_level = 0.5;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 33, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 34, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	///////////////////////////////////////////////////////////////////////////////
	//range decrease
	////////////////////////////////////////////////////////////////////////////////
	//UOD = - LPF - 100K Only Offset magnitude increase, range - 10V-1V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN,"sin0", 5.0, 0); //set range 10V
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 1.0;
	 d_level = 5.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 35, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 36, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	////////////////////////////////////////////////////////////////////////////////
	//UOD = - LPF - 100K level and offset increase range - 10V-1V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN,"sin0", 5.0, 1); //set range 10V
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 1.5;
	 d_level = 5.5;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 37, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 38, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);
	////////////////////////////////////////////////////////////////////////////////
	//UOD = 5 LPF - 100K Level increasee,Offset magnitude decrease, range - 10V-1V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN,"sin0", 5.0, 1); //set range 10V
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 0.5;
	 d_level = 6.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 39, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 40, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	////////////////////////////////////////////////////////////////////////////////
	//UOD = 6 LPF - 100K Level decrease,Offset magnitude increase, range - 10V-1V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN,"sin0", 5.0, 1); //set range 10V
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 1.5;
	 d_level = 4.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 41, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 42, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);

	////////////////////////////////////////////////////////////////////////////////
	//UOD = 3 LPF - 100K Level and Offset magnitude decrease, range - 10V-1V
	///////////////////////////////////////////////////////////////////////////////
	hw.awg->set_output(ACS_OUT_PIN,"sin0", 5.0, 1); //set range 10V
	hw.awg->set_filter_lpf(ACS_OUT_PIN,100e3);
	 d_offset = 0.5;
	 d_level = 3.0;
	hw.awg->set_output(ACS_OUT_PIN,"sin0", d_level, d_offset);
	hw.awg->config_trigger_source_software(true, trigger_handle);
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.awg->start_awg(ACS_OUT_PIN,trigger_handle,"sin0");
	hw.awg->trigger(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / 200.0e+3;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			results.get_max(site, XVI_DATA_PIN, &max_value);
			results.get_min(site, XVI_DATA_PIN, &min_value);
			results.get_avg(site, XVI_DATA_PIN, &avg_value);
			Vpp.set_site_pin_value(site,XVI_DATA_PIN,max_value - min_value);
			offset.set_site_pin_value(site,XVI_DATA_PIN,avg_value);
		}
	}
	smartDatalog(Vpp, POWER_UNIT, 43, XVI_DATA_PIN);
	smartDatalog(offset, POWER_UNIT, 44, XVI_DATA_PIN);
	hw.awg->stop_awg(ACS_OUT_PIN);





	hw.awg->disconnect_awg(ACS_OUT_PIN);
	hw.vi->disconnect(XVI_DATA_PIN);

}
