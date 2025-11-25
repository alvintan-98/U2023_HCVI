//==============================================================================
// Experimental_AWG_DIG.cpp (User function)
//
//	void Experimental_AWG_DIG_user_init(test_function& func)
//	void Experimental_AWG_DIG(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Experimental_AWG_DIG.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Experimental_AWG_DIG_user_init(test_function& func)
{
	Experimental_AWG_DIG_params *ours;
	ours = (Experimental_AWG_DIG_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Experimental_AWG_DIG(test_function& func)
{
	// The two lines below must be the first two in the function.
	Experimental_AWG_DIG_params *ours;
	ours = (Experimental_AWG_DIG_params *)func.params;

const int    NUM_SRC_SAMPLES = 102400;
const int    NUM_MSR_SAMPLES = 65536;

	int config; // 1:2:3
				// 1 - SE+ 
				// 2 - SE-
				// 3 - Config_Balanced
	int	awg_chan = pin.AWGHR_CH1_P,
		dig_chan = pin.DIGHR_CH1_P,
		awg_chans = pin_group.AWGHR_CH1_GROUP,
		dig_chans = pin_group.DIGHR_CH1_GROUP;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);

	double ampl_Vp  = ours->Source_Amp;	// Peak Amplitude
	double ampl_Vpp = ampl_Vp * 2.0;

	//int src_filter = 4; // 1 = reconstruction (50KHz eliptical LPF)
	int src_filter = 1;

	double common_offset = 0.0; // 0V
	double maxv_m = 6.0; // 6V

	// int msr_filter = 1 = antialias (50KHz eliptical LPF), 
	int msr_filter = 1;

	hw.CBITS->initialize(alias.CBITS);
	hw.relay->close(pin_group.CBITS1_4);

	if (Initialize_DSP)
	{
		Initialize_DSP_Brds();
		UF.Timer.Delay(0.1);
	}
	hw.awg->release_all_waveforms(awg_chans);


	hw.dig->release_all_waveforms(dig_chans);

	// Single ended positive
	config = 1;
	awg_chans = pin.AWGHR_CH1_P;
	dig_chans = pin.DIGHR_CH1_P;
	awg_chan = awg_chans;
	dig_chan = dig_chans;

	// Load waveform
	char wave_name[MAX_PATH];
	strcpy(wave_name, "Sine_09975kHz");		// "Sine_3kHz"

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
//source_data = 1.0;
	timerdelta  = UF.Timer.ElapsedTime(timerstart);
	printf("\n %s %f \n", "AWGHR LoadFrom File time =", timerdelta);

	timerstart = UF.Timer.GetTimeMarker(0);	// Start timer 
	hw.awg->load_waveform(awg_chans, source_data);
	timerdelta  = UF.Timer.ElapsedTime(timerstart);
	printf("\n %s %f \n", "AWGHR Load Waveform time =", timerdelta);

	AWG_CLOCK_SRC_HANDLE_t hClkSource;					// This after load waveform
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chans, hClkSource);

	msWaveForm source_data2(awg_chans, N_s, RRECT, "DC2");
	msWaveForm source_data3(awg_chans, N_s, RRECT, "DC3");
source_data2 = 2.0;
	hw.awg->load_waveform(awg_chans, source_data2);

source_data3 = 3.0;
//	hw.awg->load_waveform(awg_chans, source_data3);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// Setup AWGHR
	hw.awg->connect_awg(awg_chans);

//	AWG_CLOCK_SRC_HANDLE_t hClkSource;
//	hw.awg->config_clock_source_internal(hClkSource);
//	hw.awg->set_ref_clock(awg_chans, hClkSource);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	// Setup AWGHR Trigger Source from software start immediate
	hw.awg->config_trigger_source_software(false, hTriggerSource);	
//	hw.awg->config_trigger_source_software(true, hTriggerSource);	// Software Trigger

	double Fs_s = 768000.0;

	msDouble desired_sample_rate_src(awg_chans), actual_sample_rate_src(awg_chans);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chans, desired_sample_rate_src, actual_sample_rate_src);
	
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_DEFAULT;
	double Fco = 50000.0, Fco_val, F_3db;
	lpf_usage = AWG_LPF_RECONSTRUCTION;
	hw.awg->set_filter_lpf(awg_chans, Fco, lpf_usage);
	msDouble Fco_get(awg_chans);
	hw.awg->get_lpf_filter(awg_chans, Fco_get);
	Fco_get.get_site_pin_sample_value(1, awg_chans, 0, &Fco_val);
	printf("\n %s %f \n", "DIGHR Filter frequency =", Fco_val);

	msDouble Fco_3db(awg_chans);
	hw.awg->get_band_pass_filter(awg_chans, Fco_get,Fco_3db);
	Fco_get.get_site_pin_sample_value(1, awg_chans, 0, &Fco_val);
	Fco_3db.get_site_pin_sample_value(1, awg_chans, 0, &F_3db);

	printf("\n %s %f \n", "DIGHR BandPass Filter frequency =", Fco_val);
	printf("\n %s %f \n", "DIGHR Bandpass Filter 3dB =", F_3db);

	hw.awg->select_waveform(awg_chans, wave_name);
	//hw.awg->select_waveform(awg_chans, "DC2");

	// Setup DIGHR
	char wf_name[20] = "dighr_exp_wf_name";
    UINT32	M_bin = 133;			// Fundamental frequency bin 
    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	msUInt  N_ms = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR 65536;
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

	msWaveForm cap_data(dig_chan, NUM_MSR_SAMPLES, RRECT, "cap_data");
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	freq_SE = (Fs_s * M_bin) / NUM_SRC_SAMPLES;	// Set for Dlog

	hw.dig->connect(dig_chans);

	double Fs_m = 491520;
	msDouble desired_sample_rate_msr(dig_chans), actual_sample_rate_msr(dig_chans);	
	desired_sample_rate_msr = Fs_m;

	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);
	hw.dig->set_ref_clock(dig_chans, wf_name, hClkrMeasure);
	hw.dig->set_sample_rate(dig_chans, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true;		// Delayed
	double					holdoff = 0.00;		// Holdoff
	double					delay = 0.000;		// Delay
	double					timeout = N_m / Fs_m * 1.5;		// Capture timeout

	delayed = false; //true;
	// Delayed = true trigger API 
	if (delayed){
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}
	else{			//Delayed = false start immediate
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}
	// Program Measure Filters
	double Fo_1kHz = 1000, F_3db_bw = 3;
//	hw.dig->set_filter_band_reject(dig_chans, wf_name, Fo_1kHz, F_3db_bw);

	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_DEFAULT;// DIG_LPF_NOISE_REDUCTION
	lpf_usage_msr = DIG_LPF_ANTIALIAS;			// Visualize Audio
	lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;	// Visualize Reconstruction

	hw.dig->set_filter_lpf(dig_chans, wf_name, Fco, lpf_usage_msr);
	hw.dig->set_sample_rate(dig_chans, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);
	hw.dig->set_range(dig_chans, wf_name, maxv_m);
	hw.dig->set_offset(dig_chans, wf_name, common_offset);
	hw.dig->select_waveform(dig_chans, wf_name);

	// Start Waveform
	hw.awg->set_output(awg_chans, ampl_Vpp, common_offset);
	hw.AWGHR->set_gain(alias.AWGHR_1,AWGHR_CHANNEL_1,1.0);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->start_awg(awg_chans, hTriggerSource);
//	hw.awg->trigger(awg_chans);	// Software trigger 

	UF.Timer.Delay(0.01);
	if (delayed){
		// generate dighr dig_chan sw trigger
		hw.dig->capture(dig_chans, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chans, hTriggerMeasure);
		//hw.dig->trigger(dig_chan);
		UF.Timer.Delay(timeout);
	}

	hw.dig->read_waveform(dig_chan, wf_name, timeout, cap_data, ms_wf_status, &ms_wf_valid);
//	hw.dig->query_waveform(dig_chan,wf_name,ms_wf_status,&N_ms);
	hw.dig->query_waveform(dig_chan, wf_name, ms_wf_status, &ms_not_captured);

unsigned short	wf_status;
int 	wf_valid;
unsigned int	samples_not_captured;
	ms_wf_status.get_site_pin_sample_value(1, dig_chan, 0, &wf_status);
	ms_wf_valid.get_site_pin_sample_value(1, dig_chan, 0, &wf_valid);
	ms_not_captured.get_site_pin_sample_value(1, dig_chan, 0, &samples_not_captured);

	printf("\n %s %f \n", "DIGHR waveform status =", wf_status);
	printf("\n %s %f \n", "DIGHR waveform valid =", wf_valid);
	printf("\n %s %f \n", "DIGHR samples not captured =", samples_not_captured);
	// 0 - DIG_WF_ABORTED,
    // 1 - DIG_WF_IDLE,
    // 2 - DIG_WF_WAITING_FOR_ARM,
    // 3 - DIG_WF_WAITING_FOR_TRIGGER,
    // 4 - DIG_WF_CAPTURING,
    // 5 - DIG_WF_STATUS_NOT_AVAILABLE,

	hw.dig->stop(dig_chan);
	hw.dig->query_waveform(dig_chan, wf_name, ms_wf_status, &ms_not_captured);
	hw.dig->disconnect(dig_chan);
/*
	// DIGHR Capture Again
	hw.dig->select_waveform(dig_chans, wf_name);
	hw.dig->capture(dig_chans, hTriggerMeasure);
	hw.dig->trigger(dig_chan);
	hw.dig->read_waveform(dig_chan, wf_name, timeout, cap_data, ms_wf_status, &ms_wf_valid);
	hw.dig->query_waveform(dig_chan, wf_name, ms_wf_status, &ms_not_captured);
*/
	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chans);
	hw.awg->disconnect_awg(awg_chans);

	// Calculate Results
	int fund_bin, num_harms = 20;
	fund_bin = int(M_bin);

	Sinad_calc_64K_J (dig_chan, cap_data, fund_bin , num_harms, fundamental, sinad_SE, thd_SE, snr_SE, sfdr_SE, effective_num_bits, offset_SE);

	double power, gain, fund_amp;

	for(int site = 1; site <= MaxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			fundamental.get_site_pin_sample_value(site, dig_chan, 0, &power);
			gain = 10.0 * log10( 2 * power / (ampl_Vp*ampl_Vp));
			gain_SE.set_site_pin_value(site, dig_chan, gain);	// gain_db
			fund_amp = sqrt(power)*sqrt(2.0);
		}
	}

	// Datalog
	smartDatalog(freq_SE, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_SE, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	//smartDatalog(gain_error, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_SE, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_SE, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_SE, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_SE, POWER_UNIT, 7, dig_chan, DATALOG_AVG, 1);

	// Reset
	hw.relay->open(pin_group.CBITS1_4);

}
