//==============================================================================
// load_waveform.cpp (User function)
//
//	void load_waveform_user_init(test_function& func)
//	void load_waveform(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "load_waveform.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void load_waveform_user_init(test_function& func)
{
	load_waveform_params *ours;
	ours = (load_waveform_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void load_waveform(test_function& func)
{
	// The two lines below must be the first two in the function.
	load_waveform_params *ours;
	ours = (load_waveform_params *)func.params;
	int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	msDouble dig_desired_sf(XVI_DATA_PIN), dig_actual_sf(XVI_DATA_PIN);
	double xvi_digitizing_rate = 200.0e+3;
	awg_desired_sf = 10 * xvi_digitizing_rate;

	bool is_ok = true;
	int site_count = 0;
	UF.Site.GetSiteCount(site_count);
	hw.awg->stop_awg(pin.ACS_OUT);
//hw.awg->set_filter_none(ACS_OUT_PIN);
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////
	
	if (!create_wf_manually_and_load(ACS_OUT_PIN,"pulse"))//create and load pulse waveform
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	hw.awg->set_output(ACS_OUT_PIN, 3.0, .0);
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024)) // load sinus from file msWF
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	hw.awg->set_output(ACS_OUT_PIN, 3.0, .0);

	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);

	hw.vi->connect(pin_group.XVI_FULL);
	hw.awg->connect_awg(pin_group.ASC_FULL);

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
	//hw.dig->set_sample_rate(XVI_DATA_PIN, "dig_input", dig_desired_sf, dig_actual_sf);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	
	msWaveForm xvi_input(pin.XVI_DATA, 1024, RRECT, "xvi_input");
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
		//hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);

	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a sine wave.					  //
	//********************************************************************//
	msWaveForm fft_xvi_input(pin.XVI_DATA, 1024 / 2 + 1, CRECT, "fft_xvi_input");
	double dest[513] = {0}, dest_real[513] = {0}, dest_imag[513] = {0};
	double max_value = 0.0;
	int max_index = 0;
	fft(xvi_input, &fft_xvi_input);
/////////////////////////////////////////////////////////////////////////////////////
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


	AWG_TRIGGER_HANDLE_t trigger_handle;
	
	hw.awg->config_trigger_source_software(false, trigger_handle);


	hw.awg->start_awg(ACS_OUT_PIN, trigger_handle,"pulse");
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
		//hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);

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
	//Load SYNC waveforms
	char path[MAX_PATH] = {0}, full_path[MAX_PATH] = {0};
	UF.FlowManagement.GetProjectDirectoryLocation(path, sizeof(path));
	sprintf(full_path, "%s\\Data_Files\\%s.awav", path, "sin0");
	msWaveForm ms_wf(pin_group.ASC_FULL, 1024, RRECT, "sin0");
	bool loaded_ok = true;
	site_count = 0;
	UF.Site.GetSiteCount(site_count);
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			if (!ms_wf.LoadFromFile(site, ACS_OUT_PIN,  full_path))
				loaded_ok = false;
		}
	}
	sprintf(full_path, "%s\\Data_Files\\%s.awav", path, "pulse0");
	loaded_ok = true;
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			if (!ms_wf.LoadFromFile(site, pin.ACS_SYNC1,  full_path))
				loaded_ok = false;
			if (!ms_wf.LoadFromFile(site, pin.ACS_SYNC3,  full_path))
				loaded_ok = false;
		}
	}
	if (!hw.awg->load_waveform(pin_group.ASC_FULL, ms_wf))
		loaded_ok = false;
	msDouble awg_des_sf(pin_group.ASC_FULL), awg_act_sf(pin_group.ASC_FULL);
	msDouble dig_des_sf(pin_group.XVI_FULL), dig_act_sf(pin_group.XVI_FULL);
	
	awg_des_sf = 10 * xvi_digitizing_rate;
	hw.awg->set_output(pin_group.ASC_FULL, 3.0, .0);
	
	hw.awg->set_sample_rate(pin_group.ASC_FULL, awg_des_sf, awg_act_sf);
	
	hw.awg->set_loop_mode(pin_group.ASC_FULL, AWG_LOOP_CONTINUOUS);
	msDouble resultsF (pin_group.XVI_FULL, 1024);
	msUShort dig_read_statusF(pin_group.XVI_FULL);
	
	hw.dig->define_waveform(pin_group.XVI_FULL, "dig_inputF", 1024);
	//msWaveForm fft_xvi_inputF(pin_group.XVI_FULL, 1024 / 2 + 1, CRECT, "dig_inputF");
	//hw.dig->define_waveform("dig_inputF", fft_xvi_inputF);
	hw.dig->select_waveform(pin_group.XVI_FULL, "dig_inputF");
	
	dig_des_sf = xvi_digitizing_rate;
	hw.dig->set_sample_rate(pin_group.XVI_FULL, "dig_inputF", dig_des_sf, dig_act_sf);
	
	delayed = false;
	hw.dig->config_trigger_source_software(delayed, holdoff, delay, h_dig_trig_source);
	
	hw.awg->start_awg(pin_group.ASC_FULL);
	hw.dig->capture(pin_group.XVI_FULL, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	
	msWaveForm xvi_inputF(pin_group.XVI_FULL, 1024, RRECT, "xvi_input");
	hw.dig->read_waveform(pin_group.XVI_FULL, "dig_inputF", timeout, xvi_inputF, dig_read_statusF);
	//hw.dig->read_waveform(pin_group.XVI_FULL, "dig_inputF", timeout, resultsF, dig_read_statusF);
	//hw.dig->read_waveform(pin_group.XVI_FULL, "dig_inputF", timeout, fft_xvi_inputF, dig_read_statusF);
	//
	msWaveForm fft_xvi_inputF(pin_group.XVI_FULL, 1024 / 2 + 1, CRECT, "fft_xvi_input");

	fft(xvi_inputF, &fft_xvi_inputF);

	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			fft_xvi_inputF.get_site_pin_array(site, pin.XVI_DATA, dest_real, 513, REAL);
			fft_xvi_inputF.get_site_pin_array(site, pin.XVI_DATA, dest_imag, 513, IMAG);

			for (int i = 0; i < 513; i++)
				dest[i] = sqrt(pow(dest_real[i], 2) + pow(dest_imag[i], 2));
			get_max_of_array(dest, 513, max_value, max_index);
			is_ok = false;
			if (10 == max_index)		// should be 10-th harmonic
				is_ok = true;
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,3,site);//data sinus
			fft_xvi_inputF.get_site_pin_array(site, pin.XVI_SYNC1, dest_real, 513, REAL);
			fft_xvi_inputF.get_site_pin_array(site, pin.XVI_SYNC1, dest_imag, 513, IMAG);

			for (int i = 0; i < 513; i++)
				dest[i] = sqrt(pow(dest_real[i], 2) + pow(dest_imag[i], 2));
			get_max_of_array(dest, 513, max_value, max_index);
			is_ok = false;
			if (0 == max_index)		// should be 0-th harmonic - pulse
				is_ok = true;
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,4,site);//SYNC1

			fft_xvi_inputF.get_site_pin_array(site, pin.XVI_SYNC1, dest_real, 513, REAL);
			fft_xvi_inputF.get_site_pin_array(site, pin.XVI_SYNC1, dest_imag, 513, IMAG);

			for (int i = 0; i < 513; i++)
				dest[i] = sqrt(pow(dest_real[i], 2) + pow(dest_imag[i], 2));
			get_max_of_array(dest, 513, max_value, max_index);
			is_ok = false;
			if (0 == max_index)		// should be 0-th harmonic - pulse
				is_ok = true;
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,5,site);//SYNC3
		}
	}
	msBool running(ACS_OUT_PIN);
	msBool clipping(ACS_OUT_PIN); 
	running = FALSE;
	clipping = FALSE;
	hw.awg->get_waveform_status(ACS_OUT_PIN,running,clipping);
	if(clipping == FALSE)
		clipping = TRUE;
	else
		clipping = FALSE;
	smartDatalog(clipping,POWER_UNIT,6,ACS_OUT_PIN);
	
	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	//check clipings data and clock
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin_data_clipped",1024)) // load sinus from file msWF
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}

	running = FALSE;
	clipping = FALSE;
	hw.awg->get_waveform_status(ACS_OUT_PIN,running,clipping);
	smartDatalog(clipping,POWER_UNIT,7,ACS_OUT_PIN);
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin_clock_clipped",1024)) // load sinus from file msWF
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}

	running = FALSE;
	clipping = FALSE;
	hw.awg->get_waveform_status(ACS_OUT_PIN,running,clipping);
	smartDatalog(clipping,POWER_UNIT,8,ACS_OUT_PIN);
	hw.awg->stop_awg();
	//check max length of the waveform
	hw.awg->clear_waveform_mem();
	waveform* wf = NULL;
	clipping = TRUE;
	double d_array[ACS_MAX_BUFFER_SIZE] = {0};
	if (arr_to_wf(d_array, ACS_MAX_BUFFER_SIZE, RRECT, "max", &wf))
		clipping = FALSE;
	waveform& wf2 = *wf;
	if (!hw.awg->load_waveform(ACS_OUT_PIN, wf2))
		clipping = FALSE;
	smartDatalog(clipping,POWER_UNIT,9,ACS_OUT_PIN);
	free_wf(wf);
	hw.awg->disconnect_awg(pin_group.ASC_FULL);
	hw.vi->disconnect(pin_group.XVI_FULL);



}
