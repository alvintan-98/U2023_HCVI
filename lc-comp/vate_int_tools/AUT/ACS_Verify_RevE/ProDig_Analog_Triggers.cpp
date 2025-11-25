//==============================================================================
// ProDig_Analog_Triggers.cpp (User function)
//
//	void ProDig_Analog_Triggers_user_init(test_function& func)
//	void ProDig_Analog_Triggers(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ProDig_Analog_Triggers.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void ProDig_Analog_Triggers_user_init(test_function& func)
{
	ProDig_Analog_Triggers_params *ours;
	ours = (ProDig_Analog_Triggers_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ProDig_Analog_Triggers(test_function& func)
{
	// The two lines below must be the first two in the function.
	ProDig_Analog_Triggers_params *ours;
	ours = (ProDig_Analog_Triggers_params *)func.params;
const int    NUM_SRC_SAMPLES = 32768;
const int    NUM_MSR_SAMPLES = Ns_ds2; //16384;
const int    NUM_RESULTS_SAMPLES = 1;

	char	Clock_Select_Src[20] = {"INTERNAL"};
	char	Trigger_Select_Src[20] = {"IMMEDIATE"};	//"IMMEDIATE"
	char	Clock_Select_Msr[20] = {"INTERNAL"};
	char	Trigger_Select_Msr[20] = {"INTERNAL"};	// EXTERNAL

	int	awg_chan = pin.ACS_OUT,
		dig_chan = pin.PRODIG_INA,
		dig_analog_trig_chan = pin.PRODIG_ANALOG_TRIG_CH2;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);
	msDouble Ft_Src(awg_chan), Ff_Src(awg_chan);

	double Ampl_Vp  = ours->Source_Amp;	// Peak Amplitude
	double Ampl_Vpp = Ampl_Vp * 2.0;
	double analog_trigger_level = ours->Source_Amp*0.25;		// 0.9

	double common_offset = 0.0;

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
	strcpy(src_wave_name, "Sine1Mhz_Pro");

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chan, N_s, RRECT, src_wave_name);

	// Sinewave Parameters
	double src_offset = 0.0;
	double src_phase = 0.0;
	double temp;
	int M_s = ours->M_Bin;

	// Create SineWave
	for (int i = 0; i < int(N_s); i++)	{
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

	AWG_CLOCK_SRC_HANDLE_t hClkSource;				// Internal Clock source
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chan, hClkSource);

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
	// Set 100Khz BASE Low Pass Filter
	double Fco_Base_lpf = 100.0e3;
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_NOISE_REDUCTION;			
	hw.awg->set_filter_lpf(awg_chan, Fco_Base_lpf, lpf_usage);	

	hw.awg->set_output(awg_chan, 0.0, 0.0);
//	hw.awg->set_filter_none(awg_chan);

	hw.awg->connect_awg(awg_chan);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	hw.awg->config_trigger_source_software(false, hTriggerSource);	// Immediate Trigger

	msDouble desired_sample_rate_src(awg_chan), actual_sample_rate_src(awg_chan);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);
	
	hw.awg->select_waveform(awg_chan, src_wave_name);

/////////////////////////////////////////////////////////////////////////////
	// Define Capture Waveform
	char cap_wf_name[32] = "Prodig_Analog_Trig_IMD_Cap", cap_wf_name_pos_rising[32] = "ProDig_Analog_Trig_Pos_Rise", cap_wf_name_pos_falling[32] = "ProDig_Analog_Trig_Pos_Fall";
	char cap_wf_name_neg_rising[32] = "ProDig_Analog_Trig_Neg_Rise", cap_wf_name_neg_falling[32] = "ProDig_Analog_Trig_Neg_Fall";
	hw.dig->define_waveform(dig_chan, cap_wf_name, NUM_MSR_SAMPLES);

	// Define Waveform Capture parameters
	msWaveForm Meas_MSWave(dig_chan, NUM_MSR_SAMPLES, RRECT, "Pro_cap_data");
	msWaveForm Meas_MSPolarWave(dig_chan, NUM_MSR_SAMPLES, POLAR, "Pro_cap_data_polar");
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	// Setup ProDig Clock Source
	double Fs_m = 4e6; // Fs_d1;
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;		// Program Internal trigger source
	hw.dig->config_clock_source_internal(hClkrMeasure);
	hw.dig->set_ref_clock(dig_chan, cap_wf_name, hClkrMeasure);

	// Setup ProDig Trigger Source
	DIG_TRIGGER_HANDLE_t hTrigMsr_Immediate, hTrigMsr_Pos_Rising, hTrigMsr_Pos_Falling, hTrigMsr_Neg_Rising, hTrigMsr_Neg_Falling;
	bool					delayed = false;		// Delayed
	double					holdoff = 0.0;		// Holdoff
	double					delay = 0.00;		// Delay
	double	timeout = NUM_MSR_SAMPLES / Fs_m * 1.5;	
	double  analog_holdoff = 0.0, analog_delay = 0.0, analog_hysteresis = 0.0, analog_trig_delay = 50e-3;
	DIG_COUPLING_e coupling = DIG_COUPLING_DC;			// DC coupling doesn't work here

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTrigMsr_Immediate);

	// Setup ProDig Capture Type to Voltage
	hw.dig->select_capture_type(dig_chan, cap_wf_name, DIG_CT_VOLTAGE);

	// Setup ProDig Sample Rate
	double Actual_ProDig_Fs;
	msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan), Actual_Fs_m(dig_chan);	
	desired_sample_rate_msr = Fs_m;
	hw.dig->set_sample_rate(dig_chan, cap_wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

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

	// Connect ProDig Input Range
	hw.dig->connect(dig_chan);

	// Setup ProDig Input Range
	hw.dig->set_range(dig_chan, cap_wf_name, Ampl_Vpp+dc_offset);

	// Setup ProDig Offset
	hw.dig->set_offset(dig_chan, cap_wf_name, dc_offset);

	// Setup ProDig Measure filter to OFF
	DIG_LPF_USAGE_e dig_lpf_usage = DIG_LPF_NOISE_REDUCTION;		// Sets 20Mhz 2-pole besel filter
//	dig_lpf_usage = DIG_LPF_ANTIALIAS;								// Sets 60Mhz 4-pole elliptical filter
	hw.dig->set_filter_lpf(dig_chan, 20e6, dig_lpf_usage);			// This effects analog triggers on channel 1		
//	hw.dig->set_filter_none(dig_chan);

	// Select ProDig capture waveform
	hw.dig->select_waveform(dig_chan, cap_wf_name);

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	hw.awg->start_awg(awg_chan, hTriggerSource);	// Immediate Trigger
	UF.Timer.Delay(50e-3);

		if (delayed){
			// generate ProDig dig_chan sw trigger
			hw.dig->capture(dig_chan, hTrigMsr_Immediate);
			hw.dig->trigger(dig_chan);
		}
		else{
			hw.dig->capture(dig_chan, hTrigMsr_Immediate);
			UF.Timer.Delay(timeout);
		}

	// Read ProDig capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_MSWave, ms_wf_status, &ms_wf_valid);

	// Returns the ProDig waveform status and clipped status - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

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

		int num_bins = NUM_MSR_SAMPLES/2+1; 	// kbabayan 13Oct2014
		msWaveForm spectrum(dig_chan, num_bins, CRECT, "spectrum"); // Complex spectrum
		fft(Meas_MSWave, &spectrum); // take FFT of signal
		msWaveForm mag_spectrum(dig_chan, num_bins, RRECT, "mag_spectrum"); // Magnitude spectrum
		double real, imag, power, amp;
		int spectral = 1000;
		if( NUM_MSR_SAMPLES <1000 ) spectral = NUM_MSR_SAMPLES;
		double KRMS = sqrt(2.0);
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				for (int i = 0; i < spectral; i++)
				{
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &real, REAL);
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &imag, IMAG);
					power = 2*(real*real + imag*imag);
					amp = sqrt(power)*KRMS;
					mag_spectrum.set_site_pin_sample_value(site, dig_chan, i, amp);			// Magnitude
				}
				plot_waveform(mag_spectrum, site, dig_chan, spectral, 1, 4, "Spectrum of sine WF sampling data", "Frequency, bin", "Amplitude, Volt");
			}
		}
	}

	//hw.dig->reset();	// Reset for work with NI-Panel
	//	UF.Timer.Delay(1e-3);
	//hw.dig->reset();
	ProDig_NI_Panel = ours->Panel_Mode; // kbabayan 02Oct2014
	ProDig_NI_Panel_Toggle(ProDig_NI_Panel);	// Reset for work with NI-Panel
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(timeout);
	}

	if (StoreWaveforms){
		SaveFileMSWave(cap_wf_name, Meas_MSWave);
	}

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
/////////////////////////////////////////////////

	int Fund_Bin = int(M_ds2); //(freq_bin);
	msDouble	gain_db(dig_chan);
	msDouble	fund_amp(dig_chan);
	msDouble	fund(dig_chan);
	msDouble    rms_noise(dig_chan);
	msDouble	sinad(dig_chan);
	msDouble	thd(dig_chan);
	msDouble	snr(dig_chan);
	msDouble	sfdr(dig_chan);
	msDouble	enob(dig_chan);
	msDouble	dc(dig_chan);

	msDouble MagResults(dig_chan, NUM_RESULTS_SAMPLES);
	msDouble PhaseResults(dig_chan, NUM_RESULTS_SAMPLES);
	msInt    BinArray(dig_chan, NUM_RESULTS_SAMPLES);
	BinArray = ((Ft_Src * NUM_MSR_SAMPLES ) / Fs_m);

	for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
		if ( IsSiteActive(SiteI) ) {
			BinArray.get_site_pin_sample_value(SiteI, dig_chan, 0, &Fund_Bin);
			break;
		}
	}

	APIStatus = mag_meas(Meas_MSWave, NULL, NUM_RESULTS_SAMPLES, BinArray, &MagResults, &PhaseResults);	// Fundamental Amplitude in Volts Peak / 2, phase in degrees
//	ratios_meas(Meas_MSWave, num_harms, &rms_noise, &snr, &thd, &sinad, &fund_amp, &dc);		// Fundamental Amplitude in Volts Peak
	Sinad_calc_32K(dig_chan, Meas_MSWave, Fund_Bin, num_harms, fund, sinad, thd, snr, sfdr, enob, dc);	// Magnitude in power

	double fund_pwr, amp;
	msDouble Meas_Amp(dig_chan);

	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			//fund.get_site_pin_sample_value(site, dig_chan, 0, &fund_pwr);	
			MagResults.get_site_pin_sample_value(site, dig_chan, 0, &fund_pwr);
			//amp = sqrt(fund_pwr)*SQRT2;
			amp = fund_pwr*2;
			Meas_Amp.set_site_pin_value(site, dig_chan, amp);
		}
	}

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);

	// Datalog
	//UF.DataLog.SetSubtestLimitMinMaxDouble(Subtest,Site,Limit,Min,Max);
	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			UF.DataLog.SetSubtestLimitMinMaxDouble(3, site, 1, ours->Source_Amp*0.80, ours->Source_Amp*1.1);
		}
	}


	smartDatalog(Ff_Src, POWER_UNIT, 1, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Ft_Src, POWER_KILO, 2, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Amp, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(PhaseResults, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);

// -----------------------------------------------------------------------------
// Measure Analog Trigger Positive Rising
// -----------------------------------------------------------------------------
	// Setup ProDig Trigger Source
	//DIG_TRIGGER_HANDLE_t hTrigMsr_Immediate, hTrigMsr_Pos_Rising, hTrigMsr_Pos_Falling, hTrigMsr_Neg_Rising, hTrigMsr_Neg_Falling;
	hw.dig->config_trigger_source_analog(dig_analog_trig_chan, coupling, analog_trigger_level, analog_hysteresis, DIG_TRIGGER_EDGE_RISING, analog_holdoff, analog_delay, hTrigMsr_Pos_Rising);  
	UF.Timer.Delay(analog_trig_delay);

		if (delayed){
			// generate ProDig dig_chan sw trigger
			hw.dig->capture(dig_chan, hTrigMsr_Pos_Rising);
			hw.dig->trigger(dig_chan);
		}
		else{
			hw.dig->capture(dig_chan, hTrigMsr_Pos_Rising);
			UF.Timer.Delay(timeout);
		}

	// Read ProDig capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_MSWave, ms_wf_status, &ms_wf_valid);

	// Returns the ProDig waveform status and clipped status - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

	// kbabayan 30Sep2014

	if( debug_mode )
	{
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				plot_waveform(Meas_MSWave, site, dig_chan, samples, 1, 5, "Source sine WF sampling data", "Time, bin", "Amplitude, Volt");
			}
		}

		int num_bins = NUM_MSR_SAMPLES/2+1; 	// kbabayan 13Oct2014
		msWaveForm spectrum(dig_chan, num_bins, CRECT, "spectrum"); // Complex spectrum
		fft(Meas_MSWave, &spectrum); // take FFT of signal
		msWaveForm mag_spectrum(dig_chan, num_bins, RRECT, "mag_spectrum"); // Magnitude spectrum
		double real, imag, power, amp;
		int spectral = 1000;
		if( NUM_MSR_SAMPLES <1000 ) spectral = NUM_MSR_SAMPLES;
		double KRMS = sqrt(2.0);
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				for (int i = 0; i < spectral; i++)
				{
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &real, REAL);
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &imag, IMAG);
					power = 2*(real*real + imag*imag);
					amp = sqrt(power)*KRMS;
					mag_spectrum.set_site_pin_sample_value(site, dig_chan, i, amp);			// Magnitude
				}
				plot_waveform(mag_spectrum, site, dig_chan, spectral, 1, 6, "Spectrum of sine WF sampling data", "Frequency, bin", "Amplitude, Volt");
			}
		}
	}

	hw.dig->reset();	// Reset for work with NI-Panel
		UF.Timer.Delay(1e-3);
	hw.dig->reset();

	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(timeout);
	}

	APIStatus = mag_meas(Meas_MSWave, NULL, NUM_RESULTS_SAMPLES, BinArray, &MagResults, &PhaseResults);	// Fundamental Amplitude in Volts Peak / 2, phase in degrees

	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			MagResults.get_site_pin_sample_value(site, dig_chan, 0, &fund_pwr);
			amp = fund_pwr*2;
			Meas_Amp.set_site_pin_value(site, dig_chan, amp);
		}
	}

	if (StoreWaveforms){
		SaveFileMSWave(cap_wf_name_pos_rising, Meas_MSWave);
	}

	// Datalog
	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			UF.DataLog.SetSubtestLimitMinMaxDouble(5, site, 1, ours->Source_Amp*0.80, ours->Source_Amp*1.1);
		}
	}

	smartDatalog(Meas_Amp, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(PhaseResults, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);

// -----------------------------------------------------------------------------
// Measure Analog Trigger Positive Falling
// -----------------------------------------------------------------------------
	// Setup ProDig Trigger Source
	//DIG_TRIGGER_HANDLE_t hTrigMsr_Immediate, hTrigMsr_Pos_Rising, hTrigMsr_Pos_Falling, hTrigMsr_Neg_Rising, hTrigMsr_Neg_Falling;
	hw.dig->config_trigger_source_analog(dig_analog_trig_chan, coupling, analog_trigger_level, analog_hysteresis, DIG_TRIGGER_EDGE_FALLING, analog_holdoff, analog_delay, hTrigMsr_Pos_Falling);  
	UF.Timer.Delay(analog_trig_delay);

		if (delayed){
			// generate ProDig dig_chan sw trigger
			hw.dig->capture(dig_chan, hTrigMsr_Pos_Falling);
			hw.dig->trigger(dig_chan);
		}
		else{
			hw.dig->capture(dig_chan, hTrigMsr_Pos_Falling);
			UF.Timer.Delay(timeout);
		}

	// Read ProDig capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_MSWave, ms_wf_status, &ms_wf_valid);

	// Returns the ProDig waveform status and clipped status - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

	// kbabayan 30Sep2014

	if( debug_mode )
	{
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				plot_waveform(Meas_MSWave, site, dig_chan, samples, 1, 7, "Source sine WF sampling data", "Time, bin", "Amplitude, Volt");
			}
		}

		int num_bins = NUM_MSR_SAMPLES/2+1; 	// kbabayan 13Oct2014
		msWaveForm spectrum(dig_chan, num_bins, CRECT, "spectrum"); // Complex spectrum
		fft(Meas_MSWave, &spectrum); // take FFT of signal
		msWaveForm mag_spectrum(dig_chan, num_bins, RRECT, "mag_spectrum"); // Magnitude spectrum
		double real, imag, power, amp;
		int spectral = 1000;
		if( NUM_MSR_SAMPLES <1000 ) spectral = NUM_MSR_SAMPLES;
		double KRMS = sqrt(2.0);
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				for (int i = 0; i < spectral; i++)
				{
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &real, REAL);
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &imag, IMAG);
					power = 2*(real*real + imag*imag);
					amp = sqrt(power)*KRMS;
					mag_spectrum.set_site_pin_sample_value(site, dig_chan, i, amp);			// Magnitude
				}
				plot_waveform(mag_spectrum, site, dig_chan, spectral, 1, 8, "Spectrum of sine WF sampling data", "Frequency, bin", "Amplitude, Volt");
			}
		}
	}

	//hw.dig->reset();	// Reset for work with NI-Panel
	//	UF.Timer.Delay(1e-3);
	//hw.dig->reset();
	ProDig_NI_Panel = ours->Panel_Mode; // kbabayan 02Oct2014
	ProDig_NI_Panel_Toggle(ProDig_NI_Panel);	// Reset for work with NI-Panel
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(timeout);
	}

	APIStatus = mag_meas(Meas_MSWave, NULL, NUM_RESULTS_SAMPLES, BinArray, &MagResults, &PhaseResults);	// Fundamental Amplitude in Volts Peak / 2, phase in degrees

	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			MagResults.get_site_pin_sample_value(site, dig_chan, 0, &fund_pwr);
			amp = fund_pwr*2;
			Meas_Amp.set_site_pin_value(site, dig_chan, amp);
		}
	}

	if (StoreWaveforms){
		SaveFileMSWave(cap_wf_name_pos_falling, Meas_MSWave);
	}

	// Datalog
	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			UF.DataLog.SetSubtestLimitMinMaxDouble(7, site, 1, ours->Source_Amp*0.80, ours->Source_Amp*1.1);
		}
	}

	smartDatalog(Meas_Amp, POWER_UNIT, 7, dig_chan, DATALOG_AVG, 1);
	smartDatalog(PhaseResults, POWER_UNIT, 8, dig_chan, DATALOG_AVG, 1);

// -----------------------------------------------------------------------------
// Measure Analog Trigger Negative Rising
// -----------------------------------------------------------------------------
	// Setup ProDig Trigger Source
	//DIG_TRIGGER_HANDLE_t hTrigMsr_Immediate, hTrigMsr_Pos_Rising, hTrigMsr_Pos_Falling, hTrigMsr_Neg_Rising, hTrigMsr_Neg_Falling;
	hw.dig->config_trigger_source_analog(dig_analog_trig_chan, coupling, -analog_trigger_level, analog_hysteresis, DIG_TRIGGER_EDGE_RISING, analog_holdoff, analog_delay, hTrigMsr_Neg_Rising);  
	UF.Timer.Delay(analog_trig_delay);

		if (delayed){
			// generate ProDig dig_chan sw trigger
			hw.dig->capture(dig_chan, hTrigMsr_Neg_Rising);
			hw.dig->trigger(dig_chan);
		}
		else{
			hw.dig->capture(dig_chan, hTrigMsr_Neg_Rising);
			UF.Timer.Delay(timeout);
		}

	// Read ProDig capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_MSWave, ms_wf_status, &ms_wf_valid);

	// Returns the ProDig waveform status and clipped status - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

	// kbabayan 30Sep2014

	if( debug_mode )
	{
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				plot_waveform(Meas_MSWave, site, dig_chan, samples, 1, 9, "Source sine WF sampling data", "Time, bin", "Amplitude, Volt");
			}
		}

		int num_bins = NUM_MSR_SAMPLES/2+1; 	// kbabayan 13Oct2014
		msWaveForm spectrum(dig_chan, num_bins, CRECT, "spectrum"); // Complex spectrum
		fft(Meas_MSWave, &spectrum); // take FFT of signal
		msWaveForm mag_spectrum(dig_chan, num_bins, RRECT, "mag_spectrum"); // Magnitude spectrum
		double real, imag, power, amp;
		int spectral = 1000;
		if( NUM_MSR_SAMPLES <1000 ) spectral = NUM_MSR_SAMPLES;
		double KRMS = sqrt(2.0);
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				for (int i = 0; i < spectral; i++)
				{
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &real, REAL);
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &imag, IMAG);
					power = 2*(real*real + imag*imag);
					amp = sqrt(power)*KRMS;
					mag_spectrum.set_site_pin_sample_value(site, dig_chan, i, amp);			// Magnitude
				}
				plot_waveform(mag_spectrum, site, dig_chan, spectral, 1, 10, "Spectrum of sine WF sampling data", "Frequency, bin", "Amplitude, Volt");
			}
		}
	}

	//hw.dig->reset();	// Reset for work with NI-Panel
	//	UF.Timer.Delay(1e-3);
	//hw.dig->reset();
	ProDig_NI_Panel = ours->Panel_Mode; // kbabayan 02Oct2014
	ProDig_NI_Panel_Toggle(ProDig_NI_Panel);	// Reset for work with NI-Panel
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(timeout);
	}

	APIStatus = mag_meas(Meas_MSWave, NULL, NUM_RESULTS_SAMPLES, BinArray, &MagResults, &PhaseResults);	// Fundamental Amplitude in Volts Peak / 2, phase in degrees

	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			MagResults.get_site_pin_sample_value(site, dig_chan, 0, &fund_pwr);
			amp = fund_pwr*2;
			Meas_Amp.set_site_pin_value(site, dig_chan, amp);
		}
	}

	if (StoreWaveforms){
		SaveFileMSWave(cap_wf_name_neg_rising, Meas_MSWave);
	}

	// Datalog
	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			UF.DataLog.SetSubtestLimitMinMaxDouble(9, site, 1, ours->Source_Amp*0.80, ours->Source_Amp*1.1);
		}
	}

	smartDatalog(Meas_Amp, POWER_UNIT, 9, dig_chan, DATALOG_AVG, 1);
	smartDatalog(PhaseResults, POWER_UNIT, 10, dig_chan, DATALOG_AVG, 1);

// -----------------------------------------------------------------------------
// Measure Analog Trigger Negative Falling
// -----------------------------------------------------------------------------
	// Setup ProDig Trigger Source
	//DIG_TRIGGER_HANDLE_t hTrigMsr_Immediate, hTrigMsr_Pos_Rising, hTrigMsr_Pos_Falling, hTrigMsr_Neg_Rising, hTrigMsr_Neg_Falling;
	hw.dig->config_trigger_source_analog(dig_analog_trig_chan, coupling, -analog_trigger_level, analog_hysteresis, DIG_TRIGGER_EDGE_FALLING, analog_holdoff, analog_delay, hTrigMsr_Neg_Falling);  
	UF.Timer.Delay(analog_trig_delay);

		if (delayed){
			// generate ProDig dig_chan sw trigger
			hw.dig->capture(dig_chan, hTrigMsr_Neg_Falling);
			hw.dig->trigger(dig_chan);
		}
		else{
			hw.dig->capture(dig_chan, hTrigMsr_Neg_Falling);
			UF.Timer.Delay(timeout);
		}

	// Read ProDig capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_MSWave, ms_wf_status, &ms_wf_valid);

	// Returns the ProDig waveform status and clipped status - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

	// kbabayan 30Sep2014

	if( debug_mode )
	{
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				plot_waveform(Meas_MSWave, site, dig_chan, samples, 1, 11, "Source sine WF sampling data", "Time, bin", "Amplitude, Volt");
			}
		}

		int num_bins = NUM_MSR_SAMPLES/2+1; 	// kbabayan 13Oct2014
		msWaveForm spectrum(dig_chan, num_bins, CRECT, "spectrum"); // Complex spectrum
		fft(Meas_MSWave, &spectrum); // take FFT of signal
		msWaveForm mag_spectrum(dig_chan, num_bins, RRECT, "mag_spectrum"); // Magnitude spectrum
		double real, imag, power, amp;
		int spectral = 1000;
		if( NUM_MSR_SAMPLES <1000 ) spectral = NUM_MSR_SAMPLES;
		double KRMS = sqrt(2.0);
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				for (int i = 0; i < spectral; i++)
				{
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &real, REAL);
					spectrum.get_site_pin_sample_value(site, dig_chan, i, &imag, IMAG);
					power = 2*(real*real + imag*imag);
					amp = sqrt(power)*KRMS;
					mag_spectrum.set_site_pin_sample_value(site, dig_chan, i, amp);			// Magnitude
				}
				plot_waveform(mag_spectrum, site, dig_chan, spectral, 1, 12, "Spectrum of sine WF sampling data", "Frequency, bin", "Amplitude, Volt");
			}
		}
	}

	//hw.dig->reset();	// Reset for work with NI-Panel
	//	UF.Timer.Delay(1e-3);
	//hw.dig->reset();
	ProDig_NI_Panel = ours->Panel_Mode; // kbabayan 02Oct2014
	ProDig_NI_Panel_Toggle(ProDig_NI_Panel);	// Reset for work with NI-Panel
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(timeout);
	}

	APIStatus = mag_meas(Meas_MSWave, NULL, NUM_RESULTS_SAMPLES, BinArray, &MagResults, &PhaseResults);	// Fundamental Amplitude in Volts Peak / 2, phase in degrees

	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			MagResults.get_site_pin_sample_value(site, dig_chan, 0, &fund_pwr);
			amp = fund_pwr*2;
			Meas_Amp.set_site_pin_value(site, dig_chan, amp);
		}
	}

	if (StoreWaveforms){
		SaveFileMSWave(cap_wf_name_neg_falling, Meas_MSWave);
	}

	// Datalog
	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			UF.DataLog.SetSubtestLimitMinMaxDouble(11, site, 1, ours->Source_Amp*0.80, ours->Source_Amp*1.1);
		}
	}

	smartDatalog(Meas_Amp, POWER_UNIT, 11, dig_chan, DATALOG_AVG, 1);
	smartDatalog(PhaseResults, POWER_UNIT, 12, dig_chan, DATALOG_AVG, 1);

	// Reset
	hw.dpin->stop_pattern();
	hw.awg->stop_awg(awg_chan);
	hw.awg->disconnect_awg(awg_chan);
	hw.dig->disconnect(dig_chan);
	hw.vi->set_dc(pin.K3_CBIT, relay_open_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);

}
