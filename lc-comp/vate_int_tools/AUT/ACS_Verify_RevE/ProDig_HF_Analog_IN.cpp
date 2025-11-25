//==============================================================================
// ProDig_HF_Analog_IN.cpp (User function)
//
//	void ProDig_HF_Analog_IN_user_init(test_function& func)
//	void ProDig_HF_Analog_IN(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ProDig_HF_Analog_IN.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void ProDig_HF_Analog_IN_user_init(test_function& func)
{
	ProDig_HF_Analog_IN_params *ours;
	ours = (ProDig_HF_Analog_IN_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ProDig_HF_Analog_IN(test_function& func)
{
	// The two lines below must be the first two in the function.
	ProDig_HF_Analog_IN_params *ours;
	ours = (ProDig_HF_Analog_IN_params *)func.params;

	hw.NI_DIGITIZER->initialize(alias.DIGITIZER_Alias);

const int    NUM_MSR_SAMPLES = Ns_ds2*4; //32768;
const int    NUM_RESULTS_SAMPLES = 1;

	char	Clock_Select_Msr[20] = {"INTERNAL"};
	char	Trigger_Select_Msr[20] = {"EXTERNAL"};	// EXTERNAL

	int	 dig_chan = pin.PRODIG_INB;

	BOOL dpin_status = TRUE;
	unsigned long next_availableAddress;

	double Ampl_Vp  = 800e-3;	// Peak Amplitude
	msDouble Ft_Src(dig_chan);

	Ft_Src = OSC_Frequency;		// Test Frequency for Dlog

	// Connect Loadboard Signal Paths
	hw.vi->clear_alarm_status(pin_group.XVI_RELAY_ALL);
	hw.vi->disable_alarm_checking();

	hw.relay->close(pin.K6_K7_CBIT);
	UF.Timer.Delay(1e-3);

	// Setup Oscillator
	hw.vi->set_dc(pin.OSC_VDD, OSC_VDD_level, OSC_VDD_level*1.1,  OSC_VDD_ILimit, OSC_VDD_ILimit*1.1);
	UF.Timer.Delay(1e-3);
	hw.vi->connect(pin_group.DVI_ALL);
	hw.vi->set_dc(pin.OSC_VTT_F, OSC_Term_level, OSC_Term_level*1.1,  OSC_VDD_ILimit, OSC_VDD_ILimit*1.1);
	UF.Timer.Delay(1e-3);
	hw.vi->connect(pin_group.OSC_VTT_ALL);

/////////////////////////////////////////////////////////////////////////////
	// Define Capture Waveform
	char cap_wf_name[32] = "ProDig_100Mhz_Cap"; 
	hw.dig->define_waveform(dig_chan, cap_wf_name, NUM_MSR_SAMPLES);

	// Define Waveform Capture parameters
	msWaveForm Meas_MSWave(dig_chan, NUM_MSR_SAMPLES, RRECT, "Pro_cap_data");
	msWaveForm Meas_MSPolarWave(dig_chan, NUM_MSR_SAMPLES, POLAR, "Pro_cap_data_polar");
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	// Setup ProDig Clock Source
	//double Fs_m = 200e6; //200e6;							// 200Mhz Internal Clock			
	double Fs_m = ours->dig_sample_rate; // 0.4 - 4 GHz RIS Clock // kbabayan 02Oct2014			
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
	bool					delayed = true;		// Delayed immediate not available
	double					holdoff = 0.0;		// Holdoff
	double					delay = 0.00;		// Delay
	double	timeout = NUM_MSR_SAMPLES / Fs_m * 1.5;	
	//double  trig_level = 4.0, analog_holdoff = 0.0, analog_delay = 0.0, analog_hysteresis = 0.0;
	//DIG_COUPLING_e coupling = DIG_COUPLING_AC;
	DIG_TRIGGER_HANDLE_t hTriggerMeasure_Ch1, hTriggerMeasure_Ch2; // kbabayan 02Oct2014
	double  trig_level = 0.0, analog_holdoff = 0.0, analog_delay = 0.0, analog_hysteresis = 0.0; // kbabayan 02Oct2014
	DIG_COUPLING_e coupling = DIG_COUPLING_LF_REJECT; // kbabayan 02Oct2014
	DIG_TRIGGER_EDGE_e		trig_edge = DIG_TRIGGER_EDGE_RISING; // kbabayan 02Oct2014

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);  
	}
	else
	{
		hw.dig->config_trigger_source_external(pin.PRODIG_EXT_TRIG, DIG_TRIGGER_EDGE_RISING, 1.0, hTriggerMeasure);
		hw.dig->connect(pin.PRODIG_EXT_TRIG);
		hw.dig->config_trigger_source_analog(pin.PRODIG_ANALOG_TRIG_CH1, coupling, trig_level, analog_hysteresis, trig_edge, analog_holdoff, analog_delay, hTriggerMeasure_Ch1); // kbabayan 02Oct2014
		hw.dig->config_trigger_source_analog(pin.PRODIG_ANALOG_TRIG_CH2, coupling, trig_level, analog_hysteresis, trig_edge, analog_holdoff, analog_delay, hTriggerMeasure_Ch2); // kbabayan 02Oct2014
	}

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
	hw.dig->set_range(dig_chan, cap_wf_name, (Ampl_Vp *2.0)+dc_offset);

	// Setup ProDig Offset
	hw.dig->set_offset(dig_chan, cap_wf_name, dc_offset);

	// Setup ProDig Measure filter to OFF
	DIG_LPF_USAGE_e dig_lpf_usage = DIG_LPF_NOISE_REDUCTION;		// Sets 20Mhz 2-pole besel filter
//	dig_lpf_usage = DIG_LPF_ANTIALIAS;								// Sets 60Mhz 4-pole elliptical filter
//	hw.dig->set_filter_lpf(dig_chan, 20e6, dig_lpf_usage);		
	hw.dig->set_filter_none(dig_chan);

	// Select ProDig capture waveform
	hw.dig->select_waveform(dig_chan, cap_wf_name); // kbabayan 02Oct2014

	// dpin setup
	// Clock Period must be between 200Khz and 20Mhz
	double Fs_Pat = 200e3;
	hw.dpin->load_pattern("Data_Files\\ACS_XVI_ExtClkPattern_Extended.txt","ExtClk_Ext", 0, next_availableAddress);
	UF.Timer.Delay(50e-6);
	hw.dpin->set_period(pin_group.DDD_ALL, 1.0/(Fs_Pat*2.0)); //cycle period * 2 to accommodate NRX format
	hw.dpin->set_timing(pin_group.DDD_ALL, (0.0/(Fs_Pat*2.0)), (0.5/(Fs_Pat*2.0))); //TG1 & TG2 timing
	hw.dpin->set_drive_levels(pin_group.DDD_PRODIG_ALL,OSC_VDD_level, 0.0);

	UF.Timer.Delay(50e-3);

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
		dpin_status = hw.dpin->run_pattern("ExtClk_Ext", DPIN_RUN_PATTERN_LOOP_PATTERN);
		UF.Timer.Delay(timeout);
		//hw.dig->capture(dig_chan, hTriggerMeasure);
		//UF.Timer.Delay(timeout);
		int channel = ours->Channel; // kbabayan 02Oct2014
		// If the user specified channel for the trigger source is not active, e.g. site disabled, the capture will fail due to missing trigger/timeout
		if( channel == 1 )
			hw.dig->capture(dig_chan, cap_wf_name, hTriggerMeasure_Ch1);
		else
			hw.dig->capture(dig_chan, cap_wf_name, hTriggerMeasure_Ch2);

		unsigned short wait_time = ours->dig_sample_rate/200e6;  // this is the oversampling factor
		//MessageWaitBox( wait_time, "RIS capture");
		UF.Timer.Delay(0.5);	// gschuman 09Oct2014
	}

	msDouble meas_vps(pin.OSC_VDDS,10), meas_ips(pin.OSC_VDD,10);
	hw.vi->measure_voltage(pin.OSC_VDDS, meas_vps, 1e-3, MEASURE_AVERAGE);
	hw.vi->measure_current(pin.OSC_VDD, meas_ips, 1e-3, MEASURE_AVERAGE);


	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured); // kbabayan 02Oct2014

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
				plot_waveform(Meas_MSWave, site, dig_chan, samples, 1, 2, "Source sine WF sampling data", "Time, bin", "Amplitude, Volt");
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
		//SaveFile(cap_wf_name, Meas_Wave);
		SaveFileMSWave(cap_wf_name, Meas_MSWave);
	}

/////////////////////////////////////////////////

	int Fund_Bin = int(M_ds2); //(freq_bin);
	int num_harmonics = 1;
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

//	APIStatus = mag_meas(Meas_MSWave, NULL, NUM_RESULTS_SAMPLES, BinArray, &MagResults, &PhaseResults);	// Fundamental Amplitude in Volts Peak / 2, phase in degrees
	APIStatus = ratios_meas(Meas_MSWave, num_harmonics, &rms_noise, &snr, &thd, &sinad, &fund_amp, &dc);				// Fundamental Amplitude in Volts Peak
//	Sinad_calc_32K(dig_chan, Meas_MSWave, Fund_Bin, num_harms, fund, sinad, thd, snr, sfdr, enob, dc);	// Magnitude in power

	double fund_pwr, amp;
	msDouble Meas_Amp(dig_chan);

	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			fund.get_site_pin_sample_value(site, dig_chan, 0, &fund_pwr);			// Fundamental Amplitude in Volts Peak / 2
			amp = sqrt(fund_pwr)*SQRT2;											// Convert from power to amplitude peak
			//Meas_Amp.set_site_pin_sample_value(site, dig_chan, 0, amp);
			Meas_Amp.set_site_pin_value(site, dig_chan, amp);
		}
	}

	msDouble MinVal(dig_chan), MaxVal(dig_chan), DeltaV(dig_chan);
	msInt MinIdx(dig_chan), MaxIdx(dig_chan);
	double Min, Max;

	min_max_meas(Meas_MSWave, VALUE, &MinVal, &MaxVal, &MinIdx, &MaxIdx);

	//START_SERIALIZATION for Min and Max values
	for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
		if ( IsSiteActive(SiteI) ) {
//			min_max_meas(Meas_MSWave ,VALUE, MinVal, MaxVal, MinIdx, MaxIdx);
			MinVal.get_site_pin_sample_value(SiteI, dig_chan, 0, &Min);
			MaxVal.get_site_pin_sample_value(SiteI, dig_chan, 0, &Max);
//			Avg1 = Avg1 / Num_Calc_Syncs;
			DeltaV.set_site_pin_value(SiteI, dig_chan, Max - Min);

		}
	}
	//END_SERIALIZATION

	hw.dpin->stop_pattern();
	hw.dig->disconnect(dig_chan);
	hw.dig->disconnect(pin.PRODIG_EXT_CLK);
	hw.dig->disconnect(pin.PRODIG_EXT_TRIG);

	// Datalog
	//UF.DataLog.SetSubtestLimitMinMaxDouble(Subtest,Site,Limit,Min,Max);
	for(int site = 1; site <= MaxSites; site++){
		if(UF.Site.IsSiteActive(site)){
			UF.DataLog.SetSubtestLimitMinMaxDouble(4, site, 1, Ampl_Vp*0.80, Ampl_Vp*1.1);
		}
	}
//	smartDatalog(Ff_Src, POWER_UNIT, 1, awg_chan, DATALOG_AVG, 1);
//	smartDatalog(Ft_Src, POWER_KILO, 2, awg_chan, DATALOG_AVG, 1);
//	smartDatalog(fund_amp, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(MaxVal, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(MinVal, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(dc, POWER_MILLI, 3, dig_chan, DATALOG_AVG, 1);

	// Reset
	// PowerDown Oscillator
	hw.vi->set_dc(pin.OSC_VTT_F, 0.0, OSC_Term_level*1.1,  OSC_VDD_ILimit, OSC_VDD_ILimit*1.1);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.OSC_VDD, 0.0, OSC_VDD_level*1.1,  OSC_VDD_ILimit, OSC_VDD_ILimit*1.1);
	UF.Timer.Delay(1e-3);
	hw.vi->disconnect(pin_group.OSC_VTT_ALL);
	hw.vi->disconnect(pin_group.DVI_ALL);

	hw.relay->open(pin.K6_K7_CBIT);
	UF.Timer.Delay(1e-3);
}
