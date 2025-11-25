//==============================================================================
// ACS_SYNC_Bits.cpp (User function)
//
//	void ACS_SYNC_Bits_user_init(test_function& func)
//	void ACS_SYNC_Bits(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ACS_SYNC_Bits.h"

// !!!! User #includes and externs can be placed between the comments
// See SITE_SERIALIZATION performance enhancements
// !!!!

// *************************************************************************

void ACS_SYNC_Bits_user_init(test_function& func)
{
	ACS_SYNC_Bits_params *ours;
	ours = (ACS_SYNC_Bits_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ACS_SYNC_Bits(test_function& func)
{
	// The two lines below must be the first two in the function.
	ACS_SYNC_Bits_params *ours;
	ours = (ACS_SYNC_Bits_params *)func.params;

const int    NUM_SRC_SAMPLES = 1024;
const int    NUM_MSR_SAMPLES = 1024;
const int    MSR_SAMPLE_COUNT = 10;
//const int    NUM_CLOCK_BITS = 2;	// Number of vectors for setting clock rate

	char	Clock_Select_Src[20] = {"EXTERNAL"};
	char	Trigger_Select_Src[20] = {"IMMEDIATE"};	//"IMMEDIATE"
	char	Clock_Select_Msr[20] = {"EXTERNAL"};
	char	Trigger_Select_Msr[20] = {"EXTERNAL"};	// INTERNAL
	char	Waveform_Select[20] = {"Sinewave"};		// DC Sinewave Ramp

	int	awg_chan = pin.ACS_OUT,
		awg_chans = pin_group.ACS_OUT_W_SYNCS,
		dig_chan = pin.RMS_IN1,
		sync_dig_chan = pin_group.XVI_SYNC_ALL;

	BOOL dpin_status = TRUE;
	unsigned long next_availableAddress;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);
	msDouble Ft_Src(awg_chan), Ff_Src(awg_chan);

	double Ampl_Vp  = ours->Source_Amp;	// Peak Amplitude
	double Ampl_Vpp = Ampl_Vp * 2.0;
	double common_offset = 0.0;

	// The Sync Bits are CMOS level type Min => 3.5V

	if (Initialize_DSP)	{
		for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
			if ( IsSiteActive(SiteI) ) {
				if ( FIRST_SITE == SiteI ) {
					hw.ACS->initialize(alias.ACS_Alias);
				} else {
					hw.ACS->initialize(alias.ACS_Alias2);
				}
			}
		}
		hw.awg->release_all_waveforms(awg_chan);
	}

	// Load waveform
	char src_wave_name[MAX_PATH];
	strcpy(src_wave_name, "Sine_Sync");

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chans, N_s, RRECT, src_wave_name);		// Does this need to include sync bits?

	// Sinewave Parameters
	double src_offset = 0.0;
	double src_phase = 0.0;
	double temp;
	int M_s = ours->M_Bin;

	// Ramp Parameters
	//double step_size = (ours->stop_value - ours->start_value)/(N_s/2-1);
	double start_value = 0.0, stop_value = Ampl_Vp;
	double step_size = (stop_value - start_value)/(N_s/2-1);
	bool bipolar = false;

	if (0 == strcmp(Waveform_Select, "Sinewave"))	// Waveform Select
	{
		// Create SineWave
		for (int i = 0; i < int(N_s); i++)
		{
			temp = src_offset + Ampl_Vp * sin(2 * PI * i * M_s / N_s + src_phase);	// Waveform Data is upper 12 bits of 16 bit memory 
			for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
				if ( IsSiteActive(SiteI) ) {
					source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
				}
			}
		}
	}
	else if (0 == strcmp(Waveform_Select, "Ramp"))	
	{
		for (int i = 0; i < int(N_s/2); i++)
		{
			temp = start_value + step_size*(i);
			if (temp < 0.0)
				bipolar = true;
			for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
				if ( IsSiteActive(SiteI) ) {
					source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
					source_data.set_site_pin_sample_value(SiteI, awg_chan, (N_s-1)-i, temp);
				}
			}
		}
	}

	bool LoadSyncBits = true;
	int  Num_Syncs = 10, Sync1_start = 1, Sync2_start = NUM_MSR_SAMPLES / 4, Sync3_start = NUM_MSR_SAMPLES / 2;
	// Create SYNC BIT Pulses
	if (LoadSyncBits)
	{
		for (int i = 0; i < int(N_s); i++)	// Clear all Sync Bits
		{
			for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
				if ( IsSiteActive(SiteI) ) {
					source_data.set_site_pin_sample_value(SiteI, pin.ACS_SYNC1, i, 0.0);
					source_data.set_site_pin_sample_value(SiteI, pin.ACS_SYNC2, i, 0.0);
					source_data.set_site_pin_sample_value(SiteI, pin.ACS_SYNC3, i, 0.0);
				}
			}
		}

		for (int i = 0; i < int(Num_Syncs); i++)	// Set Sync Bits
		{
			for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
				if ( IsSiteActive(SiteI) ) {
					//source_data.set_site_pin_sample_value(SiteI, pin.ACS_SYNC1, i, 1.0);
					source_data.set_site_pin_sample_value(SiteI, pin.ACS_SYNC1, Sync1_start + i, 1.0);
					source_data.set_site_pin_sample_value(SiteI, pin.ACS_SYNC2, Sync2_start + i, 1.0);
					source_data.set_site_pin_sample_value(SiteI, pin.ACS_SYNC3, Sync3_start + i, 1.0);
				}
			}
		}
	}

	// Load waveform from file
	char wave_name[MAX_PATH], wave_path[MAX_PATH];
	strcpy(wave_name, ours->Source_Waveform);
	strcpy(wave_path, wave_name);
	strcat(wave_path, ".awav");

	//Load_WaveformFile(awg_chans, N_s, wave_path);
	hw.awg->load_waveform(awg_chans, source_data);

	if (StoreWaveforms){
		SaveFileMSWave(src_wave_name, source_data);
	}

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	AWG_CLOCK_SRC_HANDLE_t hClkSource;				
	if (0 == strcmp(Clock_Select_Src, "INTERNAL"))	// Check Clock source
	{
		hw.awg->config_clock_source_internal(hClkSource);
		hw.awg->set_ref_clock(awg_chan, hClkSource);
	}
	else
	{
		hw.awg->config_clock_source_external(pin.ACS_EXT_CLK_IN, ours->Fs_Src, hClkSource);
		hw.awg->set_ref_clock(awg_chan, hClkSource);
	}

	// Connect Loadboard Signal Paths
	hw.vi->clear_alarm_status(pin_group.XVI_RELAY_ALL);

	hw.vi->disable_alarm_checking();

	hw.vi->set_dc(pin.K1_CBIT, relay_set_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);

	// Setup ACS
	double Fs_s = ours->Fs_Src, Fco;
	Ff_Src = Fs_s  / NUM_SRC_SAMPLES;			// Fourier Frequency for Dlog
	Ft_Src = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog
	Fco    = 100e3;								// 100khz;

	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_NOISE_REDUCTION;						// Sets ACS_BASE_FILTER	- 100Khz LPF
	// For best results, program the output Amplitude and Offset to 0.0V.
	// And select the appropriate filter prior to connecting the output.
	hw.awg->set_output(awg_chan, 0.0, 0.0);
	//hw.awg->set_filter_none(awg_chan);
	hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);
	hw.awg->connect_awg(awg_chan);
	hw.awg->connect_awg(pin_group.ACS_SYNC_ALL);
	hw.awg->connect_awg(pin.ACS_EXT_CLK_IN);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	if (0 == strcmp(Trigger_Select_Src, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->config_trigger_source_software(true, hTriggerSource);	// Software Trigger
	}
	else if (0 == strcmp(Trigger_Select_Src, "IMMEDIATE"))
	{
		hw.awg->config_trigger_source_software(false, hTriggerSource);	// Immediate Trigger
	}
	else if (0 == strcmp(Trigger_Select_Src, "EXTERNAL"))
	{
		hw.awg->config_trigger_source_none(hTriggerSource);
	}

	msDouble desired_sample_rate_src(awg_chan), actual_sample_rate_src(awg_chan);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);
	
	// GMS - Why are these next three statements needed?
	// - Filter was already set to none (bypass)
	// - Waveform was automatically selected when it was loaded, since no other waveform was loaded since then and it was not released since then
	//lpf_usage = AWG_LPF_RECONSTRUCTION;
	//hw.awg->set_filter_none(awg_chan);

	hw.awg->select_waveform(awg_chans, src_wave_name);

	// Setup RMS Meter
	hw.rms_meter->connect_meter(dig_chan);
	hw.rms_meter->setup_dc_coupled_measurement(dig_chan, Ampl_Vp);
	hw.rms_meter->set_sample_count(dig_chan, MSR_SAMPLE_COUNT);

	msDouble Meas_Vrms(dig_chan, 100);

	// Setup XVI Digitizer
	hw.vi->set_dc(pin_group.XVI_SYNC_ALL, 0.0, 5.0,  1.5e-3, 2.0e-3);
	hw.vi->connect(pin_group.XVI_SYNC_ALL);
	hw.XVI->enable_voltmeter_mode_mask(alias.XVI_Alias, XVI_CHANNEL_0 | XVI_CHANNEL_1 | XVI_CHANNEL_2);

	// Define Capture Waveform
	char cap_wf_name[20] = "xvi_sync_cap"; 
	hw.dig->define_waveform(sync_dig_chan, cap_wf_name, NUM_MSR_SAMPLES);

	// Define Waveform Capture parameters
	msDouble Meas_Sync_Bits(sync_dig_chan, NUM_MSR_SAMPLES);
	msUShort ms_wf_status(sync_dig_chan);
	msBool ms_wf_valid(sync_dig_chan);
	msUInt ms_not_captured(sync_dig_chan);

	// Setup XVI Clock Source
	double Fs_m = ours->Fs_Src;
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	if (0 == strcmp(Clock_Select_Msr, "INTERNAL"))	// Program trigger source
	{
		hw.dig->config_clock_source_internal(hClkrMeasure);
		hw.dig->set_ref_clock(sync_dig_chan, cap_wf_name, hClkrMeasure);
	}
	else
	{
		hw.dig->config_clock_source_external(pin.XVI_EXT_CLK, Fs_m, hClkrMeasure);	// Divide by 2 for Clk
		hw.dig->set_ref_clock(sync_dig_chan, cap_wf_name, hClkrMeasure);
	}

	// Setup XVI Trigger Source
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = false;		// Delayed
	double					holdoff = 0.0;		// Holdoff
	double					delay = 0.00;		// Delay
	double	timeout = NUM_MSR_SAMPLES / Fs_m * 1.5;	

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}
	else
	{
		hw.dig->config_trigger_source_external(pin.XVI_EXT_CLK, DIG_TRIGGER_EDGE_RISING, 1.0, hTriggerMeasure);
	}

	// Setup XVI Capture Type to Voltage
	hw.dig->select_capture_type(sync_dig_chan, cap_wf_name, DIG_CT_VOLTAGE);

	// Setup XVI Sample Rate
	msDouble desired_sample_rate_msr(sync_dig_chan), actual_sample_rate_msr(sync_dig_chan);	
	desired_sample_rate_msr = Fs_m;
	hw.dig->set_sample_rate(sync_dig_chan, cap_wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

	// Setup XVI Input Range
	hw.dig->set_range(sync_dig_chan, cap_wf_name, Ampl_Vp);

	// Select XVI capture waveform
	hw.dig->select_waveform(sync_dig_chan, cap_wf_name);

	// Setup XVI Measure filter to OFF
	hw.dig->set_filter_none(sync_dig_chan);

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	// dpin setup
	// Clock Period must be between 200Khz and 20Mhz
	double Fs_Pat = 200e3;
	hw.dpin->load_pattern("Data_Files\\ACS_XVI_ExtClkPattern_Extended.txt","ExtClk_Ext", 0, next_availableAddress);
	UF.Timer.Delay(50e-6);
	hw.dpin->set_period(pin_group.DDD_ALL, 1.0/(Fs_Pat*2.0)); //cycle period * 2 to accommodate NRX format
	hw.dpin->set_timing(pin_group.DDD_ALL, (0.0/(Fs_Pat*2.0)), (0.5/(Fs_Pat*2.0))); //TG1 & TG2 timing

	UF.Timer.Delay(50e-3);
		//dpin_status = hw.dpin->run_pattern("ExtClk", DPIN_RUN_PATTERN_LOOP_PATTERN);
		//dpin_status = hw.dpin->run_pattern("ExtClk_Ext", DPIN_RUN_PATTERN_LOOP_PATTERN);
		//dpin_status = hw.dpin->run_pattern("ExtClk_Ext",100, 108, DPIN_RUN_PATTERN_LOOP_PATTERN);
		//dpin_status = hw.dpin->run_pattern("ExtClk_Ext", "Start_Ext", "End_Ext", DPIN_RUN_PATTERN_LOOP_PATTERN);
	UF.Timer.Delay(50e-6);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);

	if (0 == strcmp(Trigger_Select_Src, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chans, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chans);
	}
	else
	{
		hw.awg->start_awg(awg_chans, hTriggerSource);	// Immediate Trigger
	}

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		if (delayed){
			// generate XVI dig_chan sw trigger
			hw.dig->capture(sync_dig_chan, hTriggerMeasure);
			hw.dig->trigger(dig_chan);
		}
		else{
			hw.dig->capture(sync_dig_chan, hTriggerMeasure);
			UF.Timer.Delay(timeout);
		}
	}
	else{
		hw.dig->capture(sync_dig_chan, hTriggerMeasure);
		dpin_status = hw.dpin->run_pattern("ExtClk_Ext", DPIN_RUN_PATTERN_LOOP_PATTERN);
		//UF.Timer.Delay(10e-3);  // GMS - allow time for the AWG output to reach full amplitude
		UF.Timer.Delay(timeout);
	}

	// Read XVI capture waveform
	hw.dig->read_waveform(sync_dig_chan, cap_wf_name, timeout, Meas_Sync_Bits, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status and clipped status - Optional -
	hw.dig->query_waveform(sync_dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

//	hw.dig->stop(dig_chan);
	if (ms_not_captured != 0){
		hw.dig->stop(sync_dig_chan);
		UF.Timer.Delay(timeout);
	}

	if (StoreWaveforms){
		SaveFile(cap_wf_name, Meas_Sync_Bits);
	}

	UF.Timer.Delay(200e-3);
	hw.rms_meter->measure_rms(dig_chan, Meas_Vrms);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);

	hw.dpin->stop_pattern();
	hw.awg->disconnect_awg(awg_chan);
	hw.awg->disconnect_awg(pin_group.ACS_SYNC_ALL);
	hw.awg->disconnect_awg(pin.ACS_EXT_CLK_IN);
	hw.rms_meter->disconnect_meter(dig_chan);
	hw.vi->disconnect(pin_group.XVI_SYNC_ALL);

	// Determine location and length of Sync Bits
	// DIGHR Marker Waveform on pin index = 1
	int		Num_Calc_Syncs = Num_Syncs-2;	// Lets skip 2 end points in Data

	double Avg1=0, Avg2=0, Avg3=0, Temp;
	msDouble Sync1_Avg(pin.XVI_SYNC1), Sync2_Avg(pin.XVI_SYNC2), Sync3_Avg(pin.XVI_SYNC3);

	//START_SERIALIZATION
	for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
		if ( IsSiteActive(SiteI) ) {
			for (int i = 1; i <= int(Num_Calc_Syncs); i++){	// Check Sync Bits
				Meas_Sync_Bits.get_site_pin_sample_value(SiteI,pin.XVI_SYNC1, Sync1_start + i, &Temp);
				Avg1 = Avg1 + Temp;
				Meas_Sync_Bits.get_site_pin_sample_value(SiteI,pin.XVI_SYNC2, Sync2_start + i, &Temp);
				Avg2 = Avg2 + Temp;
				Meas_Sync_Bits.get_site_pin_sample_value(SiteI,pin.XVI_SYNC3, Sync3_start + i, &Temp);
				Avg3 = Avg3 + Temp;

			}
			Avg1 = Avg1 / Num_Calc_Syncs;
			Sync1_Avg.set_site_pin_value(SiteI, pin.XVI_SYNC1, Avg1);
			Avg2 = Avg2 / Num_Calc_Syncs;
			Sync2_Avg.set_site_pin_value(SiteI, pin.XVI_SYNC2, Avg2);
			Avg3 = Avg3 / Num_Calc_Syncs;
			Sync3_Avg.set_site_pin_value(SiteI, pin.XVI_SYNC3, Avg3);
		}
	}
	//END_SERIALIZATION

	// Datalog
	smartDatalog(Ff_Src, POWER_UNIT, 1, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Ft_Src, POWER_KILO, 2, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Sync1_Avg, POWER_UNIT, 4, pin.XVI_SYNC1, DATALOG_AVG, 1);
	smartDatalog(Sync2_Avg, POWER_UNIT, 5, pin.XVI_SYNC2, DATALOG_AVG, 1);
	smartDatalog(Sync3_Avg, POWER_UNIT, 6, pin.XVI_SYNC3, DATALOG_AVG, 1);

	// Reset
	hw.vi->set_dc(pin.K1_CBIT, relay_open_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);

}
