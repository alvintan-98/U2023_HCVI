//==============================================================================
// AWGHR_Sense_Check.cpp (User function)
//
//	void AWGHR_Sense_Check_user_init(test_function& func)
//	void AWGHR_Sense_Check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWGHR_Sense_Check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWGHR_Sense_Check_user_init(test_function& func)
{
	AWGHR_Sense_Check_params *ours;
	ours = (AWGHR_Sense_Check_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void AWGHR_Sense_Check(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWGHR_Sense_Check_params *ours;
	ours = (AWGHR_Sense_Check_params *)func.params;


#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

	int config; // 1:2:3
				// 1 - SE+ 
				// 2 - SE-
				// 3 - Config_Balanced
	int	awg_chan = pin.AWGHR_CH1_P,
		dig_chan = pin.DIGHR_CH1_P,
		awg_chans = pin_group.AWGHR_CH1_GROUP,
		dig_chans = pin_group.DIGHR_CH1_GROUP;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);

	int NAS = 0;
	NAS = GetActiveSiteCount();	//how many sites are active

	char wave_name[80];
	strcpy(wave_name, ours->Source_Waveform);

	double ampl_Vp  = ours->Source_Amp;	// Peak Amplitude
	double ampl_Vpp = ampl_Vp * 2.0;


	//int src_filter = 4; // 1 = reconstruction (50KHz eliptical LPF)
	int src_filter = ours->Source_Filter; // 1:2:3:4

	double common_offset = 0.0; // 0V
	double maxv_m = 6.0; // 6V

	// int msr_filter = 1 = antialise (50KHz eliptical LPF), 
	int msr_filter = ours->Measure_Filter; // 1:2:3

	bool ana_bus_loop = ours->Connection_ABUS;

	// Initialize XVI - AWGHR Low Sense input
	hw.XVI->initialize(alias.XVI_ALIAS);

	if(!ana_bus_loop) // DUT connection
	{
		hw.CBITS->initialize(alias.CBITS);
		hw.relay->close(pin_group.CBITS1_4);
		//hw.relay->close(pin.CBIT2);
	}

	if (Initialize_DSP)
	{
		Initialize_DSP_Brds();
		UF.Timer.Delay(0.1);
	}
	hw.awg->release_all_waveforms(awg_chans);

	// Setup XVI as AWGHR Low Sense Remote connection 
	hw.relay->close(pin_group.CBITS_AWGHR_RSENSE);
	hw.vi->set_dc(pin.XVI_AWGHR_CH1_NEG_FORCE, 0.0, 2.0,  1.0e-3, 2.0e-3);
	hw.vi->connect(pin_group.ALL_XVI);
	UF.Timer.Delay(1e-3);

//	config = 2; // SE-
//	awg_chans = pin.AWGHR_CH1_N;
//	dig_chans = pin.DIGHR_CH1_N;
//	awg_chan = awg_chans;
//	dig_chan = dig_chans;

	hw.dig->release_all_waveforms(dig_chans);

	// Load waveform

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chan, N_s, RRECT, wave_name);

	char wave_path[30];
//	strcpy(wave_path, ours->Source_WF);

	strcpy(wave_path, wave_name);
	strcat(wave_path, ".awav");

	for(int site = 1; site <= MaxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan, wave_path);
		}
	}
	hw.awg->load_waveform(awg_chan, source_data);

// Load a second waveform
	char wave_name2[80] = "Sine_3kHz";
	strcpy(wave_path, wave_name2);
	strcat(wave_path, ".awav");

	for(int site = 1; site <= MaxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan, wave_path);
		}
	}
//	hw.awg->load_waveform(awg_chan, source_data);
//
	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	char wf_name[20] = "dighr_wf_name";
    UINT32	M_bin = 133;			// Fundamental frequency bin 
    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, wf_name, N_m);

	// Single ended negative
	config = 1;
	awg_chans = pin.AWGHR_CH1_P;
	dig_chans = pin.DIGHR_CH1_P;
	awg_chan = awg_chans;
	dig_chan = dig_chans;

	msDouble freq_SE(dig_chan);
	msDouble gain_SE(dig_chan);
	msDouble offset_SE(dig_chan);
	msDouble thd_SE(dig_chan);
	msDouble sinad_SE(dig_chan);
	msDouble snr_SE(dig_chan);
	msDouble sfdr_SE(dig_chan);
	msDouble fundamental(dig_chan);
	msDouble effective_num_bits(dig_chan);

	hw.vi->set_dc(pin.XVI_AWGHR_CH1_NEG_FORCE, ours->Source_Offset, 2.0,  1.0e-3, 2.0e-3);
//	hw.vi->set_dc(pin.XVI_AWGHR_CH1_NEG_FORCE, -0.1, 2.0,  1.0e-3, 2.0e-3);
	UF.Timer.Delay(1e-3);

	// Setup AWGHR
	hw.awg->connect_awg(awg_chans);
	hw.awg->connect_awg_remote_sense(pin.AWGHR_CH1_N);

	AWG_CLOCK_SRC_HANDLE_t hClkSource;					// This after load waveform
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chans, hClkSource);

// Load Waveform
	hw.awg->load_waveform(awg_chan, source_data);		// This after loading first waveform and setting clock

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	hw.awg->config_trigger_source_software(false, hTriggerSource);	//trigger internal software

	double Fs_s = 768000.0;
	freq_SE = (Fs_s * M_bin) / NUM_SRC_SAMPLES;

	msDouble desired_sample_rate_src(awg_chans), actual_sample_rate_src(awg_chans);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chans, desired_sample_rate_src, actual_sample_rate_src);
	
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_NOISE_REDUCTION; //AWG_LPF_DEFAULT;
	double Fco = 50000.0;
	hw.awg->set_filter_lpf(awg_chans, Fco, lpf_usage);

	hw.awg->select_waveform(awg_chans, wave_name);

	// Setup DIGHR
	msWaveForm raw_cap_data(dig_chan, NUM_MSR_SAMPLES, RRECT, "raw_cap_data");
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);

	hw.dig->connect(dig_chans);

	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);

	double Fs_m = 491520;
	msDouble desired_sample_rate_msr(dig_chans), actual_sample_rate_msr(dig_chans);	
	desired_sample_rate_msr = Fs_m;

	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true;		// Delayed
	double					holdoff = 0.00;		// Holdoff
	double					delay = 0.000;		// Delay
	double					timeout = N_m / Fs_m * 1.5;		// Capture timeout

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_ANTIALIAS;

	hw.dig->set_filter_lpf(dig_chans, wf_name, Fco, lpf_usage_msr);
	hw.dig->set_ref_clock(dig_chans, wf_name, hClkrMeasure);
	hw.dig->set_sample_rate(dig_chans, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);
	hw.dig->set_range(dig_chans, wf_name, maxv_m);
	hw.dig->set_offset(dig_chans, wf_name, common_offset);
	hw.dig->select_waveform(dig_chans, wf_name);
	hw.dig->capture(dig_chans, hTriggerMeasure);

	// Start Waveform
	hw.awg->set_output(awg_chans, ampl_Vpp, common_offset);
	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->start_awg(awg_chans, hTriggerSource);
	UF.Timer.Delay(0.01);
	// generate dighr dig_chan sw trigger
	hw.dig->trigger(dig_chan);
	hw.dig->read_waveform(dig_chan, wf_name, timeout, raw_cap_data, ms_wf_status, &ms_wf_valid);
	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chans);
	hw.awg->disconnect_awg_remote_sense(pin.AWGHR_CH1_N);
	hw.awg->disconnect_awg(awg_chans);

	// Calculate Results
	int fund_bin, num_harms = 20;
	fund_bin = int(M_bin);

	Sinad_calc_64K_J (dig_chan, raw_cap_data, fund_bin , num_harms, fundamental, sinad_SE, thd_SE, snr_SE, sfdr_SE, effective_num_bits, offset_SE);
/*
	HR_loopback_eval(config, awg_chans, ampl_s, common_offset, src_filter, wave_name,
							config, dig_chans, M_bin, maxv_m, common_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_SE_Neg, gain_SE_Neg, thd_SE_Neg, sinad_SE_Neg, snr_SE_Neg, sfdr_SE_Neg, offset_Neg);
*/

	double power, gain;

	for(int site = 1; site <= MaxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			fundamental.get_site_pin_sample_value(site, dig_chan, 0, &power);
			gain = 10.0 * log10( 2 * power / (ampl_Vp*ampl_Vp));
			gain_SE.set_site_pin_value(site, dig_chan, gain);	// gain_db
		}
	}
/*	freq_lim = Ft_s;
	gain_lim = gain_db;
	thd_lim = thd;
	sinad_lim = sinad;
	snr_lim = snr;
	sfdr_lim = sfdr;
	dc_offset = dc; */
	// Datalog
//int NumSamples = 10000;
//msDouble Avg_Array(dig_chan, NumSamples);
//Avg_Array = 1.1111;

	smartDatalog(freq_SE, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_SE, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(offset_SE, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
//	timerstart = UF.Timer.GetTimeMarker(0);	// Start timer 
//	smartDatalog(Avg_Array, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
//	timerdelta  = UF.Timer.ElapsedTime(timerstart);
//	printf("\n %s %d %f \n", "Smart Datalog time =", NumSamples, timerdelta);
	smartDatalog(thd_SE, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_SE, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_SE, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_SE, POWER_UNIT, 7, dig_chan, DATALOG_AVG, 1);

	// Reset XVI
	hw.vi->set_dc(pin.XVI_AWGHR_CH1_NEG_FORCE, 0.0, 2.0,  1.0e-3, 2.0e-3);
	UF.Timer.Delay(1e-3);

	hw.relay->open(pin_group.CBITS_AWGHR_RSENSE);
	if(!ana_bus_loop) // DUT connection
	{
		hw.relay->open(pin_group.CBITS1_4);
		hw.relay->open(pin_group.CBITS1_4);
	}


}
