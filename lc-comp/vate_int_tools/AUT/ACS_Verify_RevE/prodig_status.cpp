//==============================================================================
// ProDig_Status.cpp (User function)
//
//	void ProDig_Status_user_init(test_function& func)
//	void ProDig_Status(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ProDig_Status.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void ProDig_Status_user_init(test_function& func)
{
	ProDig_Status_params *ours;
	ours = (ProDig_Status_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ProDig_Status(test_function& func)
{
	// The two lines below must be the first two in the function.
	ProDig_Status_params *ours;
	ours = (ProDig_Status_params *)func.params;

const int    NUM_SRC_SAMPLES = 32768;
const int    NUM_MSR_SAMPLES = Ns_ds2; //16384;

	char	Clock_Select_Src[20] = {"INTERNAL"};
	char	Trigger_Select_Src[20] = {"IMMEDIATE"};	//"IMMEDIATE"
	char	Clock_Select_Msr[20] = {"INTERNAL"};
	char	Trigger_Select_Msr[20] = {"EXTERNAL"};	// EXTERNAL

	int	awg_chan = pin.ACS_OUT,
		dig_chan = pin.PRODIG_INA;

	BOOL dpin_status = TRUE;
	unsigned long next_availableAddress;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);
	msDouble Ft_Src(awg_chan), Ff_Src(awg_chan);

	double Ampl_Vp  = ours->Source_Amp;	// Peak Amplitude
	double Ampl_Vpp = Ampl_Vp * 2.0;

	double common_offset = 0.0;

	if (Initialize_DSP)	{
		for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
			if ( IsSiteActive(SiteI) ) {
				if ( FIRST_SITE == SiteI ) {
					hw.ACS->initialize(alias.ACS_Alias);
					hw.PRO->initialize(alias.PRODIG_Alias);
				} else {
					hw.ACS->initialize(alias.ACS_Alias2);
				}
			}
		}
		hw.awg->release_all_waveforms(awg_chan);
	}


	// Load waveform
	char src_wave_name[MAX_PATH];
	strcpy(src_wave_name, "Sine1Mhz_Status_Pro");

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chan, N_s, RRECT, src_wave_name);


	// Sinewave Parameters
	double src_offset = 0.0;
	double src_phase = 0.0;
	double temp;
	int M_s = ours->M_Bin;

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

	// Load waveform from file
	char wave_name[MAX_PATH], wave_path[MAX_PATH];
	strcpy(wave_name, ours->Source_Waveform);
	strcpy(wave_path, wave_name);
	strcat(wave_path, ".awav");

//	Load_WaveformFile(awg_chans, N_s, wave_path);
	hw.awg->load_waveform(awg_chan, source_data);

	if (StoreWaveforms){
		SaveFileMSWave(src_wave_name, source_data);
	}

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

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// Connect Loadboard Signal Paths
	hw.vi->clear_alarm_status(pin_group.XVI_RELAY_ALL);
	hw.vi->disable_alarm_checking();

	hw.vi->set_dc(pin.K3_CBIT, relay_set_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);

	// Setup ACS
	double Fs_s = ours->Fs_Src;
	Ff_Src = Fs_s  / NUM_SRC_SAMPLES;			// Fourier Frequency for Dlog
	Ft_Src = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog

	// For best results, program the output Amplitude and Offset to 0.0V.
	// And select the appropriate filter prior to connecting the output.
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION;		// Sets ACS_MAIN_FILTER - Programmable 10->200Khz LPF
	hw.awg->set_output(awg_chan, 0.0, 0.0);
	hw.awg->set_filter_none(awg_chan);

	hw.awg->connect_awg(awg_chan);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	if (0 == strcmp(Trigger_Select_Src, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->config_trigger_source_software(true, hTriggerSource);	// Software Trigger
	}
	else
	{
		hw.awg->config_trigger_source_software(false, hTriggerSource);	// Immediate Trigger
	}

	msDouble desired_sample_rate_src(awg_chan), actual_sample_rate_src(awg_chan);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);
	
	hw.awg->select_waveform(awg_chan, src_wave_name);

/////////////////////////////////////////////////////////////////////////////
	// Define Capture Waveform
	char cap_wf_name[32] = "Prodig_1Mhz_Ststus_Cap"; 
	hw.dig->define_waveform(dig_chan, cap_wf_name, NUM_MSR_SAMPLES);

	// Define Waveform Capture parameters
	msWaveForm Meas_MSWave(dig_chan, NUM_MSR_SAMPLES, RRECT, "Pro_cap_data");
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan), ms_wfd_valid(dig_chan), ms_wfr_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	// Setup ProDig Clock Source
	double Fs_m = Fs_d1; //8e6;
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	if (0 == strcmp(Clock_Select_Msr, "INTERNAL"))	// Program trigger source
	{
		hw.dig->config_clock_source_internal(hClkrMeasure);
		hw.dig->set_ref_clock(dig_chan, cap_wf_name, hClkrMeasure);
	}
	else
	{
		hw.dig->config_clock_source_external(pin.PRODIG_EXT_CLK, Fs_m, hClkrMeasure);	
		hw.dig->set_ref_clock(dig_chan, cap_wf_name, hClkrMeasure);
		hw.dig->connect(pin.PRODIG_EXT_CLK);
	}

	// Setup ProDig Trigger Source
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true; //false;		// Delayed
	double					holdoff = 0.0;		// Holdoff
	double					delay = 0.00;		// Delay
	double	timeout = NUM_MSR_SAMPLES / Fs_m * 1.5;
	double  trig_level = OSC_VDD_level / 2.0;
	DIG_COUPLING_e coupling = DIG_COUPLING_AC;

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure); 
	}
	else
	{
		hw.dig->config_trigger_source_external(pin.PRODIG_EXT_TRIG, DIG_TRIGGER_EDGE_RISING, trig_level, hTriggerMeasure);
		hw.dig->connect(pin.PRODIG_EXT_TRIG);
	}

	// Setup ProDig Capture Type to Voltage
	hw.dig->select_capture_type(dig_chan, cap_wf_name, DIG_CT_VOLTAGE);

	// Setup ProDig Sample Rate
	double Actual_ProDig_Fs;
	msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan), Actual_Fs_m(dig_chan);	
	desired_sample_rate_msr = Fs_m;
	hw.dig->set_sample_rate(dig_chan, cap_wf_name, desired_sample_rate_msr, actual_sample_rate_msr);
	hw.dig->get_sample_rate(dig_chan, Actual_Fs_m);														// To be done after select waveform

	for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
		double site_timeout = 0;
		if ( IsSiteActive(SiteI) ) {
			actual_sample_rate_msr.get_site_pin_sample_value(SiteI, dig_chan, 0, &Actual_ProDig_Fs);
			site_timeout = NUM_MSR_SAMPLES / Actual_ProDig_Fs * 1.5;
			if ( timeout < site_timeout ) {
				timeout = site_timeout;
			}
		}
	}

	double dc_offset=0.0;

	// Connect ProDig Input
	hw.dig->connect(dig_chan);

	// Setup ProDig Input Range
	hw.dig->set_range(dig_chan, cap_wf_name, (Ampl_Vpp+dc_offset) * 0.1);		// Set a range to cause clipping < 0.566*Vp
//	hw.dig->set_range(dig_chan, cap_wf_name, 1.0);								// 0.2, 0.4, 1.0, 2.0, 4.0, 10.0, 20.0

	// Setup ProDig Offset
	hw.dig->set_offset(dig_chan, cap_wf_name, dc_offset);

	// Setup ProDig Measure filter to OFF
	DIG_LPF_USAGE_e dig_lpf_usage = DIG_LPF_NOISE_REDUCTION;		// Sets 20Mhz 2-pole besel filter
//	dig_lpf_usage = DIG_LPF_ANTIALIAS;								// Sets 60Mhz 4-pole elliptical filter
//	hw.dig->set_filter_lpf(dig_chan, 20e6, dig_lpf_usage);		
	hw.dig->set_filter_none(dig_chan);

	// Select ProDig capture waveform
	hw.dig->select_waveform(dig_chan, cap_wf_name);
	hw.dig->get_sample_rate(dig_chan, Actual_Fs_m);														// To be done after select waveform

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	// Dpin setup	-- Clock Period must be between 200Khz and 20Mhz
	double Fs_Pat = 200e3;
	hw.dpin->load_pattern("Data_Files\\ACS_XVI_ExtClkPattern_Extended.txt","ExtClk_Ext", 0, next_availableAddress);
	UF.Timer.Delay(50e-6);
	hw.dpin->set_period(pin_group.DDD_ALL, 1.0/(Fs_Pat*2.0)); //cycle period * 2 to accommodate NRX format
	hw.dpin->set_timing(pin_group.DDD_ALL, (0.0/(Fs_Pat*2.0)), (0.5/(Fs_Pat*2.0))); //TG1 & TG2 timing
	hw.dpin->set_drive_levels(pin_group.DDD_PRODIG_ALL, OSC_VDD_level, 0);
	UF.Timer.Delay(50e-3);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);

	if (0 == strcmp(Trigger_Select_Src, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chan);
	}
	else
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Immediate Trigger
	}
	UF.Timer.Delay(50e-3);								// Wait for AWG to settle 

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		if (delayed){
			// generate ProDig dig_chan sw trigger
			hw.dig->capture(dig_chan, hTriggerMeasure);
			hw.dig->trigger(dig_chan);
		}
		else{
			hw.dig->capture(dig_chan, hTriggerMeasure);
			UF.Timer.Delay(timeout);
		}
	}
	else{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		dpin_status = hw.dpin->run_pattern("ExtClk_Ext", DPIN_RUN_PATTERN_LOOP_PATTERN);
		UF.Timer.Delay(timeout);
	}

	// Read ProDig capture waveform
	// Returns the ProDig waveform status and clipped status - Optional -
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_MSWave, ms_wf_status, &ms_wf_valid);

	// Returns the ProDig waveform status and number of missing samples - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

	ProDig_NI_Panel_Toggle(ProDig_NI_Panel);	// Reset for work with NI-Panel

//unsigned int Captured_Samples;
//if (Captured_Samples <= 0){
//		UF.Timer.Delay(1e-3);
//}
	//ms_not_captured.get_site_pin_sample_value(1, dig_chan, 0, &Captured_Samples);

	//	for ( int site = FIRST_SITE; site <= LAST_SITE; ++site ) {
	//		if(UF.Site.IsSiteActive(site)){
	//			ms_not_captured.get_site_pin_sample_value(site, dig_chan, 0, &Captured_Samples);
	//			if (Captured_Samples <= NUM_MSR_SAMPLES){
	//				hw.dig->stop(dig_chan);
	//			}
	//		}
	//	}

	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(timeout);
	}

	if (StoreWaveforms){
		//SaveFile(cap_wf_name, Meas_Wave);
		SaveFileMSWave(cap_wf_name, Meas_MSWave);
	}

/////////////////////////////////////////////////

	int fund_bin = int(M_ds2); //(freq_bin);

	msDouble	gain_db(dig_chan);
	msDouble	fund_amp(dig_chan);
	msDouble    rms_noise(dig_chan);
	msDouble	sinad(dig_chan);
	msDouble	thd(dig_chan);
	msDouble	snr(dig_chan);
	msDouble	sfdr(dig_chan);
	msDouble	enob(dig_chan);
	msDouble	dc(dig_chan);

	ratios_meas(Meas_MSWave, num_harms, &rms_noise, &snr, &thd, &sinad, &fund_amp, &dc);		// Fundamental Amplitude in Volts Peak

	// kbabayan 30Sep2014

	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	bool debug_mode = ours->Debug_Mode;
	int samples = 1000;
	if( NUM_MSR_SAMPLES <1000 ) samples = NUM_MSR_SAMPLES;

	if( debug_mode )
	{
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				plot_waveform(Meas_MSWave, site, dig_chan, samples, 1, 3, "Source sine WF sampling data", "Time, bin", "Amplitude, Volt");
			}
		}
	}

	msUInt Meas_MSInt(dig_chan, NUM_MSR_SAMPLES);

	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_MSInt, ms_wf_status, &ms_wfr_valid);

	msDouble Meas_MSDouble(dig_chan, NUM_MSR_SAMPLES);

	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_MSDouble, ms_wf_status, &ms_wfd_valid);

	msBool ms_wf_clipped(dig_chan);
	ms_wf_clipped =	(EQUAL == Compare(ms_wf_valid, 1)) || (EQUAL == Compare(ms_wfd_valid, 1)) || (EQUAL == Compare(ms_wfr_valid, 1));	// JDW - removed sub

	hw.dpin->stop_pattern();

	// Datalog
	//UF.DataLog.SetSubtestLimitMinMaxDouble(Subtest,Site,Limit,Min,Max);
	//for(int site = 1; site <= MaxSites; site++){ // kbabayan 03Oct2014
	//	if(UF.Site.IsSiteActive(site)){
	//		UF.DataLog.SetSubtestLimitMinMaxDouble(3, site, 1, ours->Source_Amp*0.80, ours->Source_Amp*1.1);
	//	}
	//}
	smartDatalog(Ff_Src, POWER_UNIT, 1, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Ft_Src, POWER_KILO, 2, awg_chan, DATALOG_AVG, 1);
	smartDatalog(fund_amp, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(ms_wf_clipped, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);

/////////////////////////////////////////////////////////////////////////////
//			Test Timeout of ProDig 
/////////////////////////////////////////////////////////////////////////////
	// Select ProDig capture waveform
	hw.dig->select_waveform(dig_chan, cap_wf_name);

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		if (delayed){
			// generate ProDig dig_chan sw trigger
			hw.dig->capture(dig_chan, hTriggerMeasure);
			//hw.dig->trigger(dig_chan);					// Do not provide trigger to verify status
		}
		else{
			hw.dig->capture(dig_chan, hTriggerMeasure);
			UF.Timer.Delay(timeout);
		}
	}
	else{
		hw.dig->capture(dig_chan, hTriggerMeasure);
//		dpin_status = hw.dpin->run_pattern("ExtClk_Ext", DPIN_RUN_PATTERN_LOOP_PATTERN);	// Do not provide trigger to verify status
		UF.Timer.Delay(timeout);
	}

	// Read ProDig capture waveform
	// Returns the ProDig waveform status and clipped status - Optional -
	ms_wf_status = 7;  // 7 = DIGITIZER_STATUS_NOT_AVAILABLE
	ms_wf_valid = 0;   // FALSE
	ms_not_captured = NUM_MSR_SAMPLES;
	timeout_expected = true;  // set flag for user_error_callback() to ignore this expected timeout error
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_MSWave, ms_wf_status, &ms_wf_valid);
	timeout_expected = false;

	// Returns the ProDig waveform status and number of missing samples - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

	//hw.dig->reset();	// Reset for work with NI-Panel
	//	UF.Timer.Delay(1e-3);
	//hw.dig->reset();
	ProDig_NI_Panel = ours->Panel_Mode; // kbabayan 02Oct2014
	ProDig_NI_Panel_Toggle(ProDig_NI_Panel);	// Reset for work with NI-Panel
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(timeout);
	}

	smartDatalog(ms_wf_valid, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);

	// Reset
	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.dpin->stop_pattern();
	hw.awg->stop_awg(awg_chan);
	hw.awg->disconnect_awg(awg_chan);

	hw.dig->disconnect(dig_chan);
	hw.dig->disconnect(pin.PRODIG_EXT_CLK);
	hw.dig->disconnect(pin.PRODIG_EXT_TRIG);

	hw.vi->set_dc(pin.K3_CBIT, relay_open_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);





}
