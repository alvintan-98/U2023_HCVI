//==============================================================================
// config_trigger_source.cpp (User function)
//
//	void config_trigger_source_user_init(test_function& func)
//	void config_trigger_source(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "config_trigger_source.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void config_trigger_source_user_init(test_function& func)
{
	config_trigger_source_params *ours;
	ours = (config_trigger_source_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void config_trigger_source(test_function& func)
{
	// The two lines below must be the first two in the function.
	config_trigger_source_params *ours;
	ours = (config_trigger_source_params *)func.params;
	////////////////////////////////////////////////////////////////////
	//config_trigger_source_none(AWG_TRIGGER_HANDLE_t& hTriggerSource);
	///////////////////////////////////////////////////////////////////
	//1. Release all waveforms
	//2. Load waveforms "sin0".
	//3. Configure trigger source none (tTriggerHandle)
	//4. Set continuous loop mode,
	//5. Connect XVI to ACS OUT,
	//6. Connect AWG.
	//7. Start AWG(pin, "sin0", tTriggerHandle). Ensure that it reports an error INVALID_TRIGGER_TYPE.
	
	int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	msDouble dig_desired_sf(XVI_DATA_PIN), dig_actual_sf(XVI_DATA_PIN);
	double xvi_digitizing_rate = 200.0e+3;
	bool is_ok = true;
	//1. Release all waveforms
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();
	int site_count = 0;
	UF.Site.GetSiteCount(site_count);
//////////////////////////////////////////////////////////////////////
	//2. Load waveforms "sin0".
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024)) // load sinus from file
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	//3. Configure trigger source none (tTriggerHandle)
	AWG_TRIGGER_HANDLE_t tTriggerHandle;
	hw.awg->config_trigger_source_none(tTriggerHandle);
	awg_desired_sf = 10 * xvi_digitizing_rate;
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	hw.awg->set_output(ACS_OUT_PIN, 5.0, .0);
	//4. Set continuous loop mode,
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	//5. Connect XVI to ACS OUT,
	hw.vi->connect(XVI_DATA_PIN);
	//6. Connect AWG.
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
	//7. Start AWG(pin, "sin0", tTriggerHandle). Ensure that it reports an error INVALID_TRIGGER_TYPE.
	error_ret = FALSE;
	suppress = TRUE;
	is_ok = true;
	hw.awg->start_awg(ACS_OUT_PIN,tTriggerHandle);
	if(error_ret == FALSE)
	{
		is_ok= false;
	}
	smart_datalog_bool(is_ok, 1, ACS_OUT_PIN);
	////
	/////////////////////////////////////////////////////////////////////////
	//config_trigger_source_software(bool delay, AWG_TRIGGER_HANDLE_t& hTriggerSource);
	//////////////////////////////////////////////////////////////////////////
	//1. Release all waveforms
	//2. Load waveforms "sin0".
	//3. Configure trigger source internal with delay = false (tTriggerHandle)
	//4. Set continuous loop mode,
	//5. Connect XVI to ACS OUT,
	//6. Connect AWG.
	//7. Start AWG(pin, "sin0", tTriggerHandle),
	//8. Do capturing of the waveform by XVI. Ensure that the captured waveform has a form of sine.
	//9. Stop AWG,
	//10. Configure trigger source internal with delay = true (tTriggerHandle)
	//11. Start AWG(pin, "sin0", tTriggerHandle),
	//12. Do capturing of the waveform by XVI. Ensure that the captured waveform has a random character.
	//13. Call trigger(),
	//14. Do capturing of the waveform by XVI. Ensure that the captured waveform has a form of sine.
	//15. Stop AWG.
	//////////////////////////////////////////////////////////////////////////
	
	hw.dig->define_waveform(XVI_DATA_PIN, "dig_input", 1024);
	hw.dig->select_waveform(XVI_DATA_PIN, "dig_input");

	hw.dig->set_sample_rate(XVI_DATA_PIN, "dig_input", dig_desired_sf, dig_actual_sf);
	
	delayed = false;
	hw.dig->config_trigger_source_software(delayed, holdoff, delay, h_dig_trig_source);
	
	////1. Release all waveforms
	////hw.awg->release_all_waveforms(ACS_OUT_PIN);

	////2. Load waveforms "sin0".

	//3. Configure trigger source internal with delay = false (tTriggerHandle)

	AWG_TRIGGER_HANDLE_t sTriggerHandle;
	bool awg_delayed = false;
	hw.awg->config_trigger_source_software(awg_delayed,sTriggerHandle);
	//4. Set continuous loop mode,
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	//5. Connect XVI to ACS OUT,
	//6. Connect AWG.
	//7. Start AWG(pin, "sin0", tTriggerHandle),
	is_ok = true;
	hw.awg->start_awg(ACS_OUT_PIN,sTriggerHandle,"sin0");
	//8. Do capturing of the waveform by XVI. Ensure that the captured waveform has a form of sine.
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	
	msWaveForm xvi_input(pin.XVI_DATA, 1024, RRECT, "xvi_input");
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
		hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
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
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,2,site);
		}
	}

	////////////////////////////////////////////////////////////////////////
	//9. Stop AWG,
	hw.awg->stop_awg();
	hw.awg->set_dc_output(ACS_OUT_PIN,0.0,0.0);
	//10. Configure trigger source internal with delay = true (tTriggerHandle)
	awg_delayed = true;
	hw.awg->config_trigger_source_software(awg_delayed,sTriggerHandle);
	//11. Start AWG(pin, "sin0", tTriggerHandle),
	
	hw.awg->start_awg(ACS_OUT_PIN,sTriggerHandle,"sin0");

	//12. Do capturing of the waveform by XVI. Ensure that the captured waveform has a random character.
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	///////////////////////////////////////////////////////////
	//Ensure that the captured waveform has a random character.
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
			if (0 == max_index && max_value <0.05)		// should be 0-th harmonic
				is_ok = true;
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,3,site);
		}
	}

	
	///////////////////////////////////////////////////////////
	//13. Call trigger(),
	hw.awg->trigger(ACS_OUT_PIN);
	//14. Do capturing of the waveform by XVI. Ensure that the captured waveform has a form of sine.
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, results, dig_read_status);
	///////////////////////////////////////////////////////////
	//Ensure that the captured waveform has a form of sine.
////////////////////////////////////////////////////////////////////////////////////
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
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,4,site);
		}
	}

	//15. Stop AWG.
	hw.awg->stop_awg();
	error_ret = FALSE;
	suppress = FALSE;
}
