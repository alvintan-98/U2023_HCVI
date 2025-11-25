//==============================================================================
// DIG_Markers.cpp (User function)
//
//	void DIG_Markers_user_init(test_function& func)
//	void DIG_Markers(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DIG_Markers.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DIG_Markers_user_init(test_function& func)
{
	DIG_Markers_params *ours;
	ours = (DIG_Markers_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void DIG_Markers(test_function& func)
{
	// The two lines below must be the first two in the function.
	DIG_Markers_params *ours;
	ours = (DIG_Markers_params *)func.params;

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

	int	awg_chan,
		dig_chan,
		awg_chans,
		dig_chans;

	// Single ended positive
	awg_chans = pin.AWGHR_CH1_P; 
	dig_chans = pin_group.DIGHR_CH1_WM1; // pin.DIGHR_CH1_P;
	awg_chan = awg_chans;
	dig_chan = pin.DIGHR_CH1_P;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);

	double VIH = 3.0, VIL = 0.0;
	double PulseInterval;

	double ampl_Vp  = ours->Source_Amp;	// Peak Amplitude
	double ampl_Vpp = ampl_Vp * 2.0;

	// src_filter = 1 = reconstruction (50KHz eliptical LPF)
	int src_filter = ours->Source_Filter;

	double common_offset = 0.0; // 0V
	double maxv_m = 6.0; // 6V

	// msr_filter = 1 = antialias (50KHz eliptical LPF) 
	int msr_filter = ours->Measure_Filter;

	hw.CBITS->initialize(alias.CBITS);
	hw.relay->close(pin_group.CBITS1_4);

	if (Initialize_DSP)
	{
		Initialize_DSP_Brds();
		UF.Timer.Delay(0.1);
	}
	hw.awg->release_all_waveforms(awg_chans);

	hw.dig->release_all_waveforms(dig_chans);

	// Setup Digital Pins for marker bits
	hw.ddp->set_drive_levels(pin_group.DDP_CH1_MARKERS, VIH, VIL);	
	hw.ddp->set_pin_control(pin_group.DDP_CH1_MARKERS, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW);
	hw.ddp->connect(pin_group.DDP_CH1_MARKERS);
	UF.Timer.Delay(1e-3);
	hw.ddp->set_pin_control(pin_group.DDP_CH1_M_NEG, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_HIGH);

	// Single ended positive
	awg_chans = pin.AWGHR_CH1_P; 
	dig_chans = pin_group.DIGHR_CH1_WM1; // pin.DIGHR_CH1_P;
	awg_chan = awg_chans;
	dig_chan = pin.DIGHR_CH1_P;

	// Load waveform
	char wave_name[MAX_PATH];
	strcpy(wave_name, ours->Source_Waveform); //"Sine_09975kHz")

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chans, N_s, RRECT, wave_name);

	char wave_path[MAX_PATH];
	strcpy(wave_path, wave_name);
	strcat(wave_path, ".awav");

	timerstart = UF.Timer.GetTimeMarker(0);	// Start timer 
	int activeSites = 0;
	for(int site = 1; site <= MaxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chans, wave_path);
			activeSites ++ ;
		}
	}
	hw.awg->load_waveform(awg_chans, source_data);

	AWG_CLOCK_SRC_HANDLE_t hClkSource;					// This after load waveform
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chans, hClkSource);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// Setup AWGHR
	hw.awg->connect_awg(awg_chans);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	// Setup AWGHR Trigger Source from software start immediate
	hw.awg->config_trigger_source_software(false, hTriggerSource);	
//	hw.awg->config_trigger_source_software(true, hTriggerSource);	// Software Trigger

	double Fs_s = 768000.0;

	msDouble desired_sample_rate_src(awg_chans), actual_sample_rate_src(awg_chans);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chans, desired_sample_rate_src, actual_sample_rate_src);
	
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION;
	double Fco = 50000.0;
	hw.awg->set_filter_lpf(awg_chans, Fco, lpf_usage);

	hw.awg->select_waveform(awg_chans, wave_name);

	// Setup DIGHR with markers
	char wf_name[MAX_PATH] = "dighr_mrkrs_wf_name";
    UINT32	M_bin = 133;			// Fundamental frequency bin 
    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
//	msUInt  N_ms = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR 65536;
    UINT32	N_MB = 2;				// Number of Marker pulses for DIGHR

	hw.dig->define_waveform(dig_chans, wf_name, N_m);

	msDouble freq_SE(dig_chan);
	msDouble gain_SE(dig_chan);
	msDouble offset_SE(dig_chan);
	msDouble thd_SE(dig_chan);
	msDouble sinad_SE(dig_chan);
	msDouble snr_SE(dig_chan);
	msDouble sfdr_SE(dig_chan);
	msDouble fundamental(dig_chan);
	msDouble effective_num_bits(dig_chan);
	msDouble gain_error(dig_chan);

	msWaveForm cap_data(dig_chans, NUM_MSR_SAMPLES, RRECT, "cap_data");
	msUShort ms_wf_status(dig_chans);
	msBool ms_wf_valid(dig_chans);
	msUInt ms_not_captured(dig_chans);

	freq_SE = (Fs_s * M_bin) / NUM_SRC_SAMPLES;	// Set for Dlog

	//hw.dig->connect(dig_chans);
	hw.dig->connect(dig_chans);
	//hw.dig->connect(pin.DIGHR_CH1_M1);

	double Fs_m = 491520;
	msDouble desired_sample_rate_msr(dig_chans), actual_sample_rate_msr(dig_chans);	
	desired_sample_rate_msr = Fs_m;

	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);
	hw.dig->set_ref_clock(dig_chans, wf_name, hClkrMeasure);
	hw.dig->set_sample_rate(dig_chans, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = false;		// Delayed
	double					holdoff = 0.00;		// Holdoff
	double					delay = 0.000;		// Delay
	double					timeout = N_m / Fs_m * 1.5;	// 0.2;		// Capture timeout

	// Delayed = true trigger API 
	if (delayed){
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}
	else{			//Delayed = false start immediate
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}

	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_ANTIALIAS;

	hw.dig->set_filter_lpf(dig_chans, wf_name, Fco, lpf_usage_msr);
	hw.dig->set_sample_rate(dig_chans, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);
	hw.dig->set_range(dig_chans, wf_name, maxv_m);
	hw.dig->set_offset(dig_chans, wf_name, common_offset);
	hw.dig->select_waveform(dig_chans, wf_name);
//	hw.dig->capture(dig_chans, hTriggerMeasure);

	PulseInterval = 1.0/(Fs_m*2.0);

	// Start Waveform
	hw.awg->set_output(awg_chans, ampl_Vpp, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->start_awg(awg_chans, hTriggerSource);

	UF.Timer.Delay(0.01);
	if (delayed){
		// generate dighr dig_chan sw trigger
		hw.dig->capture(dig_chans, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chans, hTriggerMeasure);
		//UF.Timer.Delay(timeout);
	}

	for(int i = 1; i <= N_MB; i++)
	{
		hw.ddp->set_pin_control(pin_group.DDP_CH1_M_POS, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_HIGH);
		hw.ddp->set_pin_control(pin_group.DDP_CH1_M_NEG, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW);
		UF.Timer.Delay(PulseInterval);
		hw.ddp->set_pin_control(pin_group.DDP_CH1_M_POS, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW);
		hw.ddp->set_pin_control(pin_group.DDP_CH1_M_NEG, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_HIGH);
		UF.Timer.Delay(PulseInterval);
	}

	UF.Timer.Delay(timeout);
	hw.dig->read_waveform(dig_chans, wf_name, timeout, cap_data, ms_wf_status, &ms_wf_valid);
	hw.dig->query_waveform(dig_chan, wf_name, ms_wf_status, &ms_not_captured);

	hw.dig->stop(dig_chan);
	hw.dig->query_waveform(dig_chan, wf_name, ms_wf_status, &ms_not_captured);
	hw.dig->disconnect(dig_chan);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chans);
	hw.awg->disconnect_awg(awg_chans);

	if (StoreWaveforms){
		SaveFileMSWave(wf_name, cap_data);
	}

	// Calculate Results
	int		NumPins	= 0,
			pin_index,
			test_pin;

	int rc;
	double p_noise;
	double p_snr;
	double p_sdr;
	double p_sndr;
	double p_mag, mag_gain;
	double p_offset;
	int num_harms = 20;

	// DIGHR Analog Waveform on pin index = 0
	NumPins	= cap_data.get_pin_count();
	for ( int site = FIRST_SITE; site <= LAST_SITE; ++site ) {
		for ( pin_index = 0; pin_index < cap_data.get_pin_count(); pin_index++ ) {
			rc = cap_data.GetPinIDByPinIndex(pin_index, test_pin);
			cap_data.ratios_meas(site, test_pin, num_harms, &p_noise, &p_snr, &p_sdr, &p_sndr, &p_mag, &p_offset);			
			thd_SE.set_site_pin_value(site, test_pin, p_sdr);
			sinad_SE.set_site_pin_value(site, test_pin, p_sndr);
			snr_SE.set_site_pin_value(site, test_pin, p_snr);
			mag_gain = 20.0 * log10(p_mag / ampl_Vp);
			gain_SE.set_site_pin_value(site, test_pin, mag_gain);
		}
	}

	// DIGHR Marker Waveform on pin index = 1
	int Min_Loc;
	int Max_Loc;
	double Min;
	double Max;
	msDouble Min_Val(pin.DIGHR_CH1_M1);
	msDouble Max_Val(pin.DIGHR_CH1_M1);
	msDouble Min_Index(pin.DIGHR_CH1_M1);
	msDouble Max_Index(pin.DIGHR_CH1_M1);

	START_SERIALIZATION;
		//cap_data.min_max_idx_meas(SiteI,dig_chan,VALUE,Start_Calc_OnSample,Stop_Calc_OnSample,&Min,&Max,&Min_Loc,&Max_Loc); 	
		cap_data.min_max_meas(SiteI,test_pin,VALUE,&Min,&Max,&Min_Loc,&Max_Loc); 	
		Min_Val.set_site_value(SiteI,Min);
		Max_Val.set_site_value(SiteI,Max);
		Min_Index.set_site_value(SiteI,Min_Loc);
		Max_Index.set_site_value(SiteI,Max_Loc);
	END_SERIALIZATION

	// Datalog
	smartDatalog(freq_SE, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_SE, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	//smartDatalog(gain_error, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_SE, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_SE, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_SE, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
//	smartDatalog(sfdr_SE, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);

	smartDatalog(Min_Index, POWER_UNIT, 7, pin.DIGHR_CH1_M1, DATALOG_AVG, 1);
	smartDatalog(Max_Index, POWER_UNIT, 8, pin.DIGHR_CH1_M1, DATALOG_AVG, 1);

	// Reset

	hw.ddp->set_pin_control(pin_group.DDP_CH1_MARKERS, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW);
	hw.ddp->disconnect(pin_group.DDP_CH1_MARKERS);

	hw.relay->open(pin_group.CBITS1_4);


}
