//==============================================================================
// LL_enable_disable_pattern_loop.cpp (User function)
//
//	void LL_enable_disable_pattern_loop_user_init(test_function& func)
//	void LL_enable_disable_pattern_loop(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "LL_enable_disable_pattern_loop.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void LL_enable_disable_pattern_loop_user_init(test_function& func)
{
	LL_enable_disable_pattern_loop_params *ours;
	ours = (LL_enable_disable_pattern_loop_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void LL_enable_disable_pattern_loop(test_function& func)
{
	// The two lines below must be the first two in the function.
	LL_enable_disable_pattern_loop_params *ours;
	ours = (LL_enable_disable_pattern_loop_params *)func.params;
//1. Release all waveforms
//2. Load waveforms "sin0".
//3. disable loop,
//4. Connect XVI to ACS OUT,
//5. Connect AWG.
//6. Start AWG(pin),
//7. Do capturing of the waveform by XVI. Ensure that the captured waveform has a finite length.
//8. Stop AWG,
//9. enable loop,
//10. Do capturing of the waveform by XVI. Ensure that the captured waveform has a form of infinite sine wave.
//11. Stop AWG.
	int ACS_OUT_PIN = pin.ACS_OUT;
	int XVI_DATA_PIN = pin.XVI_DATA;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	msDouble dig_desired_sf(XVI_DATA_PIN), dig_actual_sf(XVI_DATA_PIN);
	double xvi_digitizing_rate = 200.0e+3;
	bool is_ok = true;
	//1. Release all waveforms
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////
	//2. Load waveforms "pulse".
	hw.awg->clear_waveform_mem();//single mode emulation
	if (!create_wf_manually_and_load(ACS_OUT_PIN,"pulse"))//create and load pulse waveform
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	awg_desired_sf = 10 * xvi_digitizing_rate;
	hw.awg->set_sample_rate(ACS_OUT_PIN, awg_desired_sf, awg_actual_sf);
	hw.awg->set_output(ACS_OUT_PIN, 5.0, .0);
	//3. Set single run loop mode,
	//hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_SINGLE_RUN);
	hw.ACS->disable_pattern_loop(alias.ACS_5);
	hw.ACS->disable_pattern_loop(alias.ACS_15);

	//4. Connect XVI to ACS OUT,
	hw.vi->connect(XVI_DATA_PIN);
	//5. Connect AWG.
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
	//6. Start AWG(pin),
	hw.awg->start_awg(ACS_OUT_PIN);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	//7. Do capturing of the waveform by XVI. Ensure that the captured waveform has a finite length.
	msDouble xvi_input(pin.XVI_DATA, 1024);
	xvi_input =0;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
	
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
			xvi_input.get_avg(site,pin.XVI_DATA,&value);
			if( abs(value)> 0.5)
					is_ok = false;
		}
		simpleDatalog((unsigned short)is_ok,POWER_UNIT,1,site);
	}
	
//8. Stop AWG,
	hw.awg->stop_awg();
	
//9. Set continuous loop mode,
	hw.awg->set_loop_mode(ACS_OUT_PIN, AWG_LOOP_CONTINUOUS);
	hw.ACS->enable_pattern_loop(alias.ACS_5);
	hw.ACS->enable_pattern_loop(alias.ACS_15);
//10. Do capturing of the waveform by XVI. Ensure that the captured waveform has a form of infinite sine wave.
	hw.awg->start_awg(ACS_OUT_PIN);
	hw.dig->capture(XVI_DATA_PIN, h_dig_trig_source);
	timeout = 2 * 1024 / xvi_digitizing_rate;
	hw.dig->read_waveform(XVI_DATA_PIN, "dig_input", timeout, xvi_input, dig_read_status);
	is_ok = true;
	////////////////////////////////////////////////////////////////////////
	//Ensure that the captured waveform has a form of infinite sine wave
	////////////////////////////////////////////////////////////////////////
	//
	for(int site =1; site <= maxsite; site++)
	{
		double value =0;
		if(UF.Site.IsSiteActive(site))
		{
			is_ok = false;
			xvi_input.get_avg(site,pin.XVI_DATA,&value);
		
			if( 0.5 < (abs(value)) && (abs(value))< 1.5)
					is_ok = true;
		}
		simpleDatalog((unsigned short)is_ok,POWER_UNIT,2,site);
	}
	

	hw.awg->stop_awg(pin.ACS_OUT);

	hw.awg->disconnect_awg(ACS_OUT_PIN);
	hw.vi->disconnect(XVI_DATA_PIN);
}
