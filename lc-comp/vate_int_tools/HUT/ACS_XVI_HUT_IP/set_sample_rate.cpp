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

	int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	msDouble dig_desired_sf(XVI_DATA_PIN), dig_actual_sf(XVI_DATA_PIN);
	double xvi_digitizing_rate = 200.0e+3;
	
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////

	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024))
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}

	awg_desired_sf = 10 * xvi_digitizing_rate;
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
	hw.dig->capture(XVI_DATA_PIN,"dig_input", h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	
	msWaveForm xvi_input(pin.XVI_DATA, 1024, RRECT, "xvi_input");
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
	
	// analyze results
	msWaveForm fft_xvi_input(pin.XVI_DATA, 1024 / 2 + 1, CRECT, "fft_xvi_input");
	double dest[513] = {0}, dest_real[513] = {0}, dest_imag[513] = {0};
	double max_value = 0.0;
	int max_index = 0;
	int site_count = 0;
	UF.Site.GetSiteCount(site_count);
	bool is_ok = true;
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

	awg_desired_sf = 20 * xvi_digitizing_rate;
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);

	hw.awg->start_awg(ACS_OUT_PIN);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
	
	// analyze results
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
			if (20 == max_index)		// should be 20-th harmonic
				is_ok = true;
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,2,site);
		}
	}
	hw.awg->stop_awg(ACS_OUT_PIN);
	xvi_digitizing_rate = 7000;
	timeout = 2 * 1024 / xvi_digitizing_rate;
	dig_desired_sf = xvi_digitizing_rate;
	hw.dig->set_sample_rate(XVI_DATA_PIN, "dig_input", dig_desired_sf, dig_actual_sf);
	double act_rate =0;
	dig_actual_sf.get_max(1,XVI_DATA_PIN,&act_rate);
timeout = 2 * 1024 / act_rate;

	///////////////////////////////////////////
	//check all dividers
	///////////////////////////////////////////
	awg_desired_sf = 1.5e3;
//hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);

	for(int n_test =0; n_test<16; n_test++)
	{
		
		hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);

		//hw.awg->start_awg(ACS_OUT_PIN);
		//UF.Timer.Delay(0.1);
		//hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
		//
		//hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
		//hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
		//// analyze results
		//fft(xvi_input, &fft_xvi_input);

		//for (int site = 1; site <= site_count; site++)
		//{
		//	if (UF.Site.IsSiteActive(site))
		//	{
		//		fft_xvi_input.get_site_pin_array(site, pin.XVI_DATA, dest_real, 513, REAL);
		//		fft_xvi_input.get_site_pin_array(site, pin.XVI_DATA, dest_imag, 513, IMAG);

		//		for (int i = 0; i < 513; i++)
		//			dest[i] = sqrt(pow(dest_real[i], 2) + pow(dest_imag[i], 2));
		//		get_max_of_array(dest, 513, max_value, max_index);
		//		is_ok = false;
		//		if (20 == max_index)		// should be 20-th harmonic
		//			is_ok = true;

		//		//simpleDatalog((unsigned short)is_ok,POWER_UNIT,3+n_test,site);
		//		double act_f =0;
		//		awg_actual_sf.get_site_pin_sample_value(site,ACS_OUT_PIN,0,&act_f);
		//		printf("\n%fHz - max_index =%d\n",act_f,max_index);
		//	}
		//}
		awg_desired_sf = awg_desired_sf*2;
		//hw.awg->stop_awg(ACS_OUT_PIN);
		smartDatalog(awg_actual_sf,POWER_UNIT,3+n_test,ACS_OUT_PIN);
	}
	hw.awg->disconnect_awg(ACS_OUT_PIN);
	hw.vi->disconnect(XVI_DATA_PIN);

}
