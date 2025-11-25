//==============================================================================
// start_awg.cpp (User function)
//
//	void start_awg_user_init(test_function& func)
//	void start_awg(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "start_awg.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void start_awg_user_init(test_function& func)
{
	start_awg_params *ours;
	ours = (start_awg_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void start_awg(test_function& func)
{
	// The two lines below must be the first two in the function.
	start_awg_params *ours;
	ours = (start_awg_params *)func.params;

	//start_awg(int pin_or_pin_group, DWORD addr = 0);
	int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	msDouble dig_desired_sf(XVI_DATA_PIN), dig_actual_sf(XVI_DATA_PIN);
	double xvi_digitizing_rate = 200.0e+3;
	bool is_ok = true;
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();
	awg_desired_sf = 10 * xvi_digitizing_rate;

//////////////////////////////////////////////////////////////////////
	
	if (!create_wf_manually_and_load(ACS_OUT_PIN,"pulse"))//create and load pulse waveform
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	hw.awg->set_output(ACS_OUT_PIN, 5.0, .0);
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024)) // load sinus from file
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}

	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	hw.awg->set_output(ACS_OUT_PIN, 5.0, .0);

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
	
	delayed = false;
	hw.dig->config_trigger_source_software(delayed, holdoff, delay, h_dig_trig_source);
	
	hw.awg->start_awg(ACS_OUT_PIN);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	
	msWaveForm xvi_input(pin.XVI_DATA, 1024, RRECT, "xvi_input");
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
	
	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a sine wave.					  //
	//********************************************************************//
	msWaveForm fft_xvi_input(pin.XVI_DATA, 1024 / 2 + 1, CRECT, "fft_xvi_input");
	double dest[513] = {0}, dest_real[513] = {0}, dest_imag[513] = {0};
	double max_value = 0.0;
	int max_index = 0;
	int site_count = 0;
	UF.Site.GetSiteCount(site_count);
	fft(xvi_input, &fft_xvi_input);

	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			fft_xvi_input.get_site_pin_array(site, pin.XVI_DATA, dest_real, 513, REAL);
			fft_xvi_input.get_site_pin_array(site, pin.XVI_DATA, dest_imag, 513, IMAG);

			for (int i = 0; i < 513; i++)
				dest[i] = sqrt(pow(dest_real[i], 2) + pow(dest_imag[i], 2));
			get_max_of_array(dest, 513, max_value, max_index);
			is_ok = false;
			if (10 == max_index)		// should be 10-th harmonic
				is_ok = true;
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,1,site);
		}
	}

	hw.awg->stop_awg(pin.ACS_OUT);

	//start_awg(int pin_or_pin_group, const AWG_TRIGGER_HANDLE_t& tHandle, const char* wf_name = NULL, const char* start_label = NULL, const char* end_label = NULL);

	AWG_TRIGGER_HANDLE_t trigger_handle;
	
	hw.awg->config_trigger_source_software(false, trigger_handle);
	
	hw.awg->start_awg(ACS_OUT_PIN, trigger_handle,"pulse");
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a pulse.					  //
	//********************************************************************//
	//
	fft(xvi_input, &fft_xvi_input);
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			fft_xvi_input.get_site_pin_array(site, pin.XVI_DATA, dest_real, 513, REAL);
			fft_xvi_input.get_site_pin_array(site, pin.XVI_DATA, dest_imag, 513, IMAG);

			for (int i = 0; i < 513; i++)
				dest[i] = sqrt(pow(dest_real[i], 2) + pow(dest_imag[i], 2));
			get_max_of_array(dest, 513, max_value, max_index);
			is_ok = false;
			if (0 == max_index)		// should be 0-th harmonic
				is_ok = true;
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,2,site);
		}
	}
	hw.awg->stop_awg(pin.ACS_OUT);
	//check start address
	//hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS /*AWG_SINGLE_RUN*/);//AA
	hw.awg->start_awg(ACS_OUT_PIN,512);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	// analyze results
	//********************************************************************//
	//Ensure that the captured waveform has a finite length.					  //
	//********************************************************************//
	int maxsite; 
	UF.Site.GetSiteCount(maxsite);
	is_ok = true;
	for(int site =1; site <= maxsite; site++)
	{
		double value =0;
		if(UF.Site.IsSiteActive(site))
		{
			is_ok = true;
			results.get_avg(site,pin.XVI_DATA,&value);
			results.get_site_pin_sample_value(site,pin.XVI_DATA,0,&value);
			if( abs(value)< 2.0)
					is_ok = false;
		}
		simpleDatalog((unsigned short)is_ok,POWER_UNIT,3,site);
	}
	hw.awg->stop_awg(pin.ACS_OUT);
	hw.awg->disconnect_awg(ACS_OUT_PIN);
	hw.vi->disconnect(XVI_DATA_PIN);

}
