//==============================================================================
// Sinewave_Demo.cpp (User function)
//
//	void Sinewave_Demo_user_init(test_function& func)
//	void Sinewave_Demo(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Sinewave_Demo.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Sinewave_Demo_user_init(test_function& func)
{
	Sinewave_Demo_params *ours;
	ours = (Sinewave_Demo_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Sinewave_Demo(test_function& func)
{
	// The two lines below must be the first two in the function.
	Sinewave_Demo_params *ours;
	ours = (Sinewave_Demo_params *)func.params;

	bool use_local_dig_clock_setup = true; //true;

	int	awg_chan = pin.AWGHR_CH1_P;
	int	dig_chan = pin.DIGHR_CH1_P;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);

	hw.relay->close(pin_group.CBITS1_4);

	AWG_CLOCK_SRC_HANDLE_t hClkSource;					
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chan, hClkSource);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// Setup AWGHR
	hw.awg->connect_awg(awg_chan);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	// Setup AWGHR Trigger Source from software start immediate
	hw.awg->config_trigger_source_software(false, hTriggerSource);	
//	hw.awg->config_trigger_source_software(true, hTriggerSource);	// Software Trigger

	msDouble desired_sample_rate_src(awg_chan), actual_sample_rate_src(awg_chan);
	desired_sample_rate_src.set_value(Fs_s1);		// Fs_ss1 = 25.6e3;
//	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION; // AWG_LPF_DEFAULT;
	double Fco = 50000.0;		// Cutoff Frequency
	hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);

	hw.awg->select_waveform(awg_chan, src_wave_name_sine1);

	// Setup DIGHR
	double common_offset = 0.0;
	double maxv_m = 6.0;

	msWaveForm cap_data1(dig_chan, Ns_ds1, RRECT, "cap_data1");	// Capture Array for Sine1
	msWaveForm cap_data2(dig_chan, Ns_ds2, RRECT, "cap_data2"); 
	msWaveForm cap_data3(dig_chan, Ns_ds3, RRECT, "cap_data3");

	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	hw.dig->connect(dig_chan);

	//if (use_local_dig_clock_setup){
		msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan);	
		desired_sample_rate_msr = Fs_d1;
		//hw.dig->set_sample_rate(dig_chan, dig_wave_name_cap1, desired_sample_rate_msr, actual_sample_rate_msr);
	//}
		DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
		//hw.dig->config_clock_source_internal(hClkrMeasure);
		//hw.dig->set_ref_clock(dig_chan, dig_wave_name_cap1, hClkrMeasure);
	
		DIG_TRIGGER_HANDLE_t hTriggerMeasure;
		bool					delayed = true;		// Delayed
		double					holdoff = 0.0;		// Holdoff
		double					delay = 0.0;		// Delay
		double					timeout = Ns_ds1 / Fs_d1 * 1.5;	// 0.2;		// Capture timeout

		delayed = false; //true;
		// Delayed = true, trigger from API 
		if (delayed){
			hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
		}
		else{			//Delayed = false start immediate
			hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
		}

	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;
	//lpf_usage_msr = DIG_LPF_ANTIALIAS;		// Visualize Audio
	lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;	// Visualize Reconstruction

	//hw.dig->set_filter_lpf(dig_chan, dig_wave_name_cap1, Fco, lpf_usage_msr);
	//hw.dig->set_range(dig_chan, dig_wave_name_cap1, maxv_m);
	//hw.dig->set_offset(dig_chan, dig_wave_name_cap1, common_offset);

	hw.dig->select_waveform(dig_chan, dig_wave_name_cap1);

	// Start Waveform
	//double ampl_Vp_Sine1  = 5.0;
	//double ampl_Vpp = ampl_Vp_Sine1 * 2.0;
	//hw.awg->set_output(awg_chan, Ampl_Vpp_Sine1, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->start_awg(awg_chan, hTriggerSource);
	UF.Timer.Delay(0.1);

	if (delayed){
		// generate dighr dig_chan sw trigger
		hw.dig->capture(dig_chan, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}

	hw.dig->read_waveform(dig_chan, dig_wave_name_cap1, timeout, cap_data1, ms_wf_status, &ms_wf_valid);
	hw.dig->query_waveform(dig_chan, dig_wave_name_cap1, ms_wf_status, &ms_not_captured);

	hw.awg->stop_awg(awg_chan);

	// Calculate Results
	int fund_bin, num_harms = 20;
	fund_bin = int(M_ds1);

	msDouble freq(dig_chan);
	msDouble gain(dig_chan);
	msDouble offset(dig_chan);
	msDouble thd(dig_chan);
	msDouble sinad(dig_chan);
	msDouble snr(dig_chan);
	msDouble sfdr(dig_chan);
	msDouble fundamental(dig_chan);
	msDouble effective_num_bits(dig_chan);

	msDouble rms_noise(dig_chan), snr_rm(dig_chan), sdr_rm(dig_chan), snd_rm(dig_chan), mag_rm(dig_chan), offset_rm(dig_chan);
	ratios_meas(cap_data1,num_harms,&rms_noise,&snr_rm,&sdr_rm,&snd_rm,&mag_rm,&offset_rm);
	if (StoreWaveforms){
		SaveFileMSWave(dig_wave_name_cap1, cap_data1);
	}

	fund_bin = int(M_ds1);
	Sinad_calc_16K_J (dig_chan, cap_data1, fund_bin , num_harms, fundamental, sinad, thd, snr, sfdr, effective_num_bits, offset);
bool rc;
const int NUM_BINS = 2;

	msWaveForm filter_data(dig_chan, Ns_ds1, RRECT, "cap_data1");
	msInt	bin_arry(dig_chan, 2); // = {133,266};
	//msDouble mag_arry(dig_chan, Ns_ds1), phase_arry(dig_chan,Ns_ds1);
	msDouble mag_arry(dig_chan, 65536), phase_arry(dig_chan,65536);
	//mag_meas(&cap_data1, NULL, NUM_BINS, bin_arry, &mag_arry, &phase_arry);
	//mag_meas(&cap_data1, NULL, 2, bin_arry, NULL, NULL);

	double power, gain_db, fund_amp;

	for(int site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			fundamental.get_site_pin_sample_value(site, dig_chan, 0, &power);
			gain_db = 10.0 * log10( 2 * power / (Ampl_Vp_Sine1*Ampl_Vp_Sine1));
			gain.set_site_pin_value(site, dig_chan, gain_db);
			fund_amp = sqrt(power)*sqrt(2.0);
		}
	}

	// Datalog
	// smartDatalog(mag_rm, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	// smartDatalog(sdr_rm, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);

// *************************************************************************************
//			Sinewave #2
// *************************************************************************************
	//double ampl_Vp_Sine2  = ampl_Vp_Sine1 / 2.0;
	//ampl_Vpp = ampl_Vp_Sine2 * 2.0;
	hw.awg->select_waveform(awg_chan, src_wave_name_sine2);

	//hw.awg->set_output(awg_chan, Ampl_Vpp_Sine2, common_offset);

	desired_sample_rate_src.set_value(Fs_s2);	// Fs_s2 = 384e3;
	//hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	// DIGHR Capture Again
	//hw.dig->set_range(dig_chan, dig_wave_name_cap2, maxv_m/2.0);
	//hw.dig->set_offset(dig_chan, dig_wave_name_cap2, common_offset);

	hw.dig->select_waveform(dig_chan, dig_wave_name_cap2);
	//hw.dig->config_clock_source_internal(hClkrMeasure);
	//hw.dig->set_ref_clock(dig_chan, dig_wave_name_cap2, hClkrMeasure);

	hw.awg->start_awg(awg_chan, hTriggerSource);
	UF.Timer.Delay(0.1);

	if (delayed){
		// generate dighr dig_chan sw trigger
		hw.dig->capture(dig_chan, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}

	hw.dig->read_waveform(dig_chan, dig_wave_name_cap2, timeout, cap_data2, ms_wf_status, &ms_wf_valid);
	hw.dig->query_waveform(dig_chan, dig_wave_name_cap2, ms_wf_status, &ms_not_captured);

	hw.awg->stop_awg(awg_chan);

	// Calculate Results
	ratios_meas(cap_data2,num_harms,&rms_noise,&snr_rm,&sdr_rm,&snd_rm,&mag_rm,&offset_rm);
	if (StoreWaveforms){
		SaveFileMSWave(dig_wave_name_cap2, cap_data2);
	}
	fund_bin = int(M_ds2);
	Sinad_calc_32K_J (dig_chan, cap_data2, fund_bin , num_harms, fundamental, sinad, thd, snr, sfdr, effective_num_bits, offset);

	for(int site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			fundamental.get_site_pin_sample_value(site, dig_chan, 0, &power);
			gain_db = 10.0 * log10( 2 * power / (Ampl_Vp_Sine2*Ampl_Vp_Sine2));
			gain.set_site_pin_value(site, dig_chan, gain_db);
			fund_amp = sqrt(power)*sqrt(2.0);
		}
	}

	// Datalog
	smartDatalog(gain, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);

// *************************************************************************************
//			Sinewave #3
// *************************************************************************************
	//double ampl_Vp_Sine3  = ampl_Vp_Sine1 / 4.0;
	//ampl_Vpp = ampl_Vp_Sine3 * 2.0;
	hw.awg->select_waveform(awg_chan, src_wave_name_sine3);
	hw.awg->set_output(awg_chan, Ampl_Vpp_Sine3, Offset_Sine3);
	// It seems to need this Amplitude here to work properly

	desired_sample_rate_src.set_value(Fs_s3);	// Fs_s3 = 768000.0;
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);
	// It seems to need this Sample Rate here to work properly

	// DIGHR Capture Again
	//hw.dig->set_range(dig_chan, dig_wave_name_cap3, maxv_m/4.);
	//hw.dig->set_offset(dig_chan, dig_wave_name_cap3, common_offset);

	hw.dig->select_waveform(dig_chan, dig_wave_name_cap3);
	//hw.dig->config_clock_source_internal(hClkrMeasure);
	//hw.dig->set_ref_clock(dig_chan, dig_wave_name_cap3, hClkrMeasure);

	hw.awg->start_awg(awg_chan, hTriggerSource);
	UF.Timer.Delay(0.1);

	if (delayed){
		// generate dighr dig_chan sw trigger
		hw.dig->capture(dig_chan, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}

	hw.dig->read_waveform(dig_chan, dig_wave_name_cap3, timeout, cap_data3, ms_wf_status, &ms_wf_valid);
	hw.dig->query_waveform(dig_chan, dig_wave_name_cap3, ms_wf_status, &ms_not_captured);

	// Calculate Results

	ratios_meas(cap_data3,num_harms,&rms_noise,&snr_rm,&sdr_rm,&snd_rm,&mag_rm,&offset_rm);
	if (StoreWaveforms){
		SaveFileMSWave(dig_wave_name_cap3, cap_data3);
	}
	fund_bin = int(M_ds3);
	Sinad_calc_64K_J (dig_chan, cap_data3, fund_bin , num_harms, fundamental, sinad, thd, snr, sfdr, effective_num_bits, offset);
	for(int site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			fundamental.get_site_pin_sample_value(site, dig_chan, 0, &power);
			gain_db = 10.0 * log10( 2 * power / (Ampl_Vp_Sine3*Ampl_Vp_Sine3));
			gain.set_site_pin_value(site, dig_chan, gain_db);
			fund_amp = sqrt(power)*sqrt(2.0);
		}
	}

	// Datalog
	smartDatalog(gain, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);

	int ddp_chan = pin.SCOPE_SYNC;
	double VIH = 4.0, VIL = 0.0;

	hw.ddp->set_drive_levels(ddp_chan, VIH, VIL);	
	hw.ddp->set_pin_control(ddp_chan, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW);
	hw.ddp->connect(ddp_chan);

	hw.ddp->set_pin_control(ddp_chan, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_HIGH);
	hw.ddp->set_pin_control(ddp_chan, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);
	hw.awg->disconnect_awg(awg_chan);

}
