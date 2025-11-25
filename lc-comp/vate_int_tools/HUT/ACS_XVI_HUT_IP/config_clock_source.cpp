//==============================================================================
// config_clock_source.cpp (User function)
//
//	void config_clock_source_user_init(test_function& func)
//	void config_clock_source(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "config_clock_source.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void config_clock_source_user_init(test_function& func)
{
	config_clock_source_params *ours;
	ours = (config_clock_source_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void config_clock_source(test_function& func)
{
	// The two lines below must be the first two in the function.
	config_clock_source_params *ours;
	ours = (config_clock_source_params *)func.params;
	//////////////////////////////////////////////////////////////
	//config_clock_source_none(AWG_CLOCK_SRC_HANDLE_t& hClkSource);
	//////////////////////////////////////////////////////////////
	//1. Call config_clock_source_none(hClkSource).
	//2. Call set_ref_clock(hClkSource). Ensure that it reports an error INVALID_CLOCK_SOURCE.
	//1. Call config_clock_source_none(hClkSource).
	hw.dig->stop();
	AWG_CLOCK_SRC_HANDLE_t nClkSource;
	hw.awg->config_clock_source_none(nClkSource);
	int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	int site_count = 0;
	hw.vi->disable_alarm_checking();
	UF.Site.GetSiteCount(site_count);
	hw.vi->connect(XVI_DATA_PIN);
	hw.awg->connect_awg(ACS_OUT_PIN);
	//2. Call set_ref_clock(hClkSource). Ensure that it reports an error INVALID_CLOCK_SOURCE.
	error_ret = FALSE;
	suppress = TRUE;
	bool is_ok = true;
	hw.awg->set_ref_clock(ACS_OUT_PIN,nClkSource);
	if(error_ret= FALSE)
		is_ok = false;
	smart_datalog_bool(is_ok, 1, ACS_OUT_PIN);
	//////////////////////////////////////////////////////////////
	//config_clock_source_internal(AWG_CLOCK_SRC_HANDLE_t& hClkSource);
	//////////////////////////////////////////////////////////////
	//1. Call config_clock_source_internal(hClkSource).
	//2. Load waveform "sin0".
	//3. Call set_ref_clock(hClkSource).
	//4. Sart AWG. Ensure that it generates sine wave.
	//5. Stop AWG.
	suppress = FALSE;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	msDouble dig_desired_sf(XVI_DATA_PIN), dig_actual_sf(XVI_DATA_PIN);
	double xvi_digitizing_rate = 200.0e+3;
	awg_desired_sf = 10 * xvi_digitizing_rate;
	bool delayed;
	double holdoff = 0.0, delay = 0.0, timeout;
	msDouble results(XVI_DATA_PIN, 1024);
	msUShort dig_read_status(XVI_DATA_PIN);
	
	hw.dig->define_waveform(XVI_DATA_PIN, "dig_input", 1024);
	hw.dig->select_waveform(XVI_DATA_PIN, "dig_input");
	dig_desired_sf = xvi_digitizing_rate;
	hw.dig->set_sample_rate(XVI_DATA_PIN, "dig_input", dig_desired_sf, dig_actual_sf);
	DIG_TRIGGER_HANDLE_t h_dig_trig_source;
	delayed = false;
	hw.dig->config_trigger_source_software(delayed, holdoff, delay, h_dig_trig_source);
	//1. Call config_clock_source_internal(hClkSource).
	AWG_CLOCK_SRC_HANDLE_t intClkSource;
	hw.awg->config_clock_source_internal(intClkSource);
	//2. Load waveform "sin0".
	if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin0",1024)) // load sinus from file
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	hw.awg->set_output(ACS_OUT_PIN, 5.0, 0.0);
	hw.awg->set_filter_none(ACS_OUT_PIN);

	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	//3. Call set_ref_clock(hClkSource).
	hw.awg->set_ref_clock(ACS_OUT_PIN,intClkSource);
	//4. Sart AWG. Ensure that it generates sine wave.
	hw.awg->start_awg(ACS_OUT_PIN);
	UF.Timer.Delay(0.1);

	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	
	msWaveForm xvi_input(pin.XVI_DATA, 1024, RRECT, "xvi_input");
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
	//hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", 0, results, dig_read_status);
	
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
	//5. Stop AWG,
	UF.Timer.Delay(0.1);
	hw.awg->stop_awg();
	UF.Timer.Delay(0.1);
	awg_desired_sf = 200000;
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	//////////////////////////////////////////////////////////////
	//config_clock_source_external(int pin, double freq, AWG_CLOCK_SRC_HANDLE_t& hClkSource);
	//////////////////////////////////////////////////////////////
	//1. Call config_clock_source_external(hClkSource).
	//2. Load waveform "sin2_period".
	//3. Provide external clock.
	//4. Call set_ref_clock(hClkSource).
	//5. Start AWG. Ensure that it generates sine wave with external clock frequency.
	//6. Stop AWG.
	////////////////////////////////////////////////////////////////
	//1. Call config_clock_source_external(hClkSource).
	is_ok = true;
	double extClock = 100e3;
	AWG_CLOCK_SRC_HANDLE_t extClkSource;
	hw.awg->config_clock_source_external(pin.ACS_EXT_INPUT,extClock,extClkSource);
	////2. Load waveform "sin2_period".
	//if (!load_ms_wf_from_file(ACS_OUT_PIN, "sin2_period",1024)) // load sinus from file
	//{
	//	UF.Common.ErrorMessage("Cannot load a waveform to HW.");
	//	return;
	//}
	/////////////////////////////////////////////////////////////////////
	//4. Call set_ref_clock(hClkSource).
	hw.awg->connect_awg(pin.ACS_EXT_INPUT);
	hw.awg->set_output(ACS_OUT_PIN, 5.0, 0.0);
	hw.awg->set_filter_none(ACS_OUT_PIN);
	hw.awg->set_ref_clock(ACS_OUT_PIN,extClkSource);
	//set DIG external triggering and clock
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_EXT;
	hw.dig->config_clock_source_external(pin.XVI_EXT_TRG,100e3, DIG_CLOCK_HANDLE_EXT); 
	hw.dig->set_ref_clock(XVI_DATA_PIN, DIG_CLOCK_HANDLE_EXT);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE_EXT;
	hw.dig->config_trigger_source_external(pin.XVI_EXT_TRG, DIG_TRIGGER_EDGE_RISING, 2.5, TRG_HANDLE_EXT);
	hw.vi->connect(pin.ACS_EXT_CLOCK);
	UF.Timer.Delay(0.2);
	//5. Start AWG. Ensure that it generates sine wave with external clock frequency.
	hw.awg->start_awg(ACS_OUT_PIN);
	UF.Timer.Delay(0.5);
	///3. Provide external clock.
	hw.dig->capture(XVI_DATA_PIN, TRG_HANDLE_EXT);

	for(int sample =0; sample < 1100; sample++)
	{
		hw.vi->set_dc(pin.ACS_EXT_CLOCK,5.0,0.1);
		UF.Timer.Delay(0.005);
		hw.vi->set_dc(pin.ACS_EXT_CLOCK,0.0,0.1);
		UF.Timer.Delay(0.005);
	}
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", 0, xvi_input, dig_read_status);
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", 0, results, dig_read_status);
	/////////////////////////////////////////////////////////////////////
	//Ensure that it generates sine wave with external clock frequency.
	/////////////////////////////////////////////////////////////////////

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
			if ( max_index > 0)		// should be 1-nd harmonic
				is_ok = true;
			//printf("%d %d\n",site,max_index);
			simpleDatalog((unsigned short)max_index,POWER_UNIT,3,site);
		}
	}
	UF.Timer.Delay(0.1);
	hw.awg->stop_awg();
	UF.Timer.Delay(0.1);
	hw.dig->stop();
	hw.awg->disconnect_awg(ACS_OUT_PIN);
	hw.vi->disconnect(XVI_DATA_PIN);
	
}

