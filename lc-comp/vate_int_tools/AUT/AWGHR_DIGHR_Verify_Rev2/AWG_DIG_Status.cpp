//==============================================================================
// AWG_DIG_Status.cpp (User function)
//
//	void AWG_DIG_Status_user_init(test_function& func)
//	void AWG_DIG_Status(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWG_DIG_Status.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWG_DIG_Status_user_init(test_function& func)
{
	AWG_DIG_Status_params *ours;
	ours = (AWG_DIG_Status_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void AWG_DIG_Status(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWG_DIG_Status_params *ours;
	ours = (AWG_DIG_Status_params *)func.params;

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

	bool debug_mode; // Debug mode use for calculation log spectrum and other parameters

	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	//int config = 1; // SE+
	//int config = 2; // SE-
	//int config = 3; // Config_Balanced
	int config = ours->Configuration; // 1:2:3

	int awg_chan, dig_chan, awg_chans, dig_chans;

	if(config == 1)
	{
		awg_chans = pin.AWGHR_CH1_P;
		dig_chans = pin.DIGHR_CH1_P;
		awg_chan = awg_chans;
		dig_chan = dig_chans;
	}
	else
		if(config == 2)
		{
			awg_chans = pin.AWGHR_CH1_N;
			dig_chans = pin.DIGHR_CH1_N;
			awg_chan = awg_chans;
			dig_chan = dig_chans;
		}
		else
			if(config == 3)
			{
				awg_chans = pin_group.AWGHR_CH1_GROUP;
				dig_chans = pin_group.DIGHR_CH1_GROUP;
				awg_chan = pin.AWGHR_CH1_P;
				dig_chan = pin.DIGHR_CH1_P;
			}
			else
			{
				UF.Common.ErrorMessage("Incorrect configuration");
			}

	msBool	 awg_status(awg_chan);
	msBool   awg_clipped(awg_chan);
	msDouble awg_sw_timeout(awg_chan);
	msDouble dig_sw_timeout(dig_chan);
	msDouble awg_trig_timeout(awg_chan);
	msDouble dig_trig_timeout(dig_chan);
	msDouble awg_clk_timeout(awg_chan);
	msDouble dig_clk_timeout(dig_chan);

	char wave_name[80];
	strcpy(wave_name, "Waveform_Status");

	double ampl_Vp = ours->Source_Amp;

	if (config == 3)		// balanced  
        ampl_Vp = ampl_Vp / 2.0 ;
	double ampl_Vpp = ampl_Vp * 2.0;

	//int src_filter = 1; // Reconstruction (50KHz eliptical LP)
	//int src_filter = 2; // Noise Reduction
	//int src_filter = 3; // 1KHz bandpass
	//int src_filter = 4; // Bypass (Off)
	int src_filter = ours->Source_Filter; // 1:2:3:4

	double common_offset = 0.0;
	double maxv_m = 6.0;

	bool ana_bus_loop = ours->Connection_ABUS;

	if(!ana_bus_loop) // DUT connection
	{
		hw.CBITS->initialize(alias.CBITS);

		hw.relay->close(pin_group.CBITS1_4);
	}

	if (Initialize_DSP)
	{
		Initialize_DSP_Brds();
	}
	hw.dig->release_all_waveforms(dig_chans);

	// Load waveform
	double	Fs_s = 768000.0;
	UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	int		MBin = 133;
	double	Src_UTP  = N_s / Fs_s;
	msWaveForm source_data(awg_chan, N_s, RRECT, wave_name);

	// Load Clipped Waveform
	double src_offset = 0;
	double src_phase = 0;
	double temp;
	double ampl_clipped = 6.1;

	for (int i = 0; i < int(N_s); i++)
	{
		temp = src_offset + ampl_clipped * sin(2 * PI * i * MBin / N_s + src_phase);
		START_SERIALIZATION
			source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
		END_SERIALIZATION
	}

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->get_waveform_status(awg_chan, awg_status, awg_clipped);

	// Datalog
	smartDatalog(awg_clipped, POWER_UNIT, 1, awg_chan, DATALOG_AVG, 1);

	hw.awg->release_all_waveforms(awg_chans);

	// ReLoad UnClipped Waveform
	for (int i = 0; i < int(N_s); i++)
	{
		temp = src_offset + ampl_Vp * sin(2 * PI * i * MBin / N_s + src_phase);
		START_SERIALIZATION
			source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
		END_SERIALIZATION
	}

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->get_waveform_status(awg_chan, awg_status, awg_clipped);

	// Datalog
	smartDatalog(awg_clipped, POWER_UNIT, 2, awg_chan, DATALOG_AVG, 1);
	smartDatalog(awg_status, POWER_UNIT, 3, awg_chan, DATALOG_AVG, 1);

	// Setup AWGHR Immediate Trigger
	hw.awg->connect_awg(awg_chans);

	AWG_CLOCK_SRC_HANDLE_t hClkSource;
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chans, hClkSource);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	hw.awg->config_trigger_source_software(false, hTriggerSource);	//trigger cpu

	msDouble desired_sample_rate_src(awg_chans), actual_sample_rate_src(awg_chans);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chans, desired_sample_rate_src, actual_sample_rate_src);
	
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_DEFAULT;
	double Fco = 50000.0;
	lpf_usage = AWG_LPF_RECONSTRUCTION;
	hw.awg->set_filter_lpf(awg_chans, Fco, lpf_usage);

	hw.awg->select_waveform(awg_chans, wave_name);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);
	hw.awg->set_output(awg_chans, ampl_Vpp, common_offset);
//	hw.awg->get_waveform_status(awg_chan, awg_status, awg_clipped);
	hw.awg->start_awg(awg_chans, hTriggerSource);
	UF.Timer.Delay(0.0);

	hw.awg->get_waveform_status(awg_chan, awg_status, awg_clipped);
	hw.awg->stop_awg(awg_chans);

	// Datalog
	smartDatalog(awg_status, POWER_UNIT, 4, awg_chan, DATALOG_AVG, 1);
// Next Software Trig

	hw.awg->config_trigger_source_software(true, hTriggerSource);	//trigger software

	hw.awg->start_awg(awg_chans, hTriggerSource);
	UF.Timer.Delay(0.0);

	hw.awg->trigger(awg_chan);
	UF.Timer.Delay(0.2);
	hw.awg->get_waveform_status(awg_chan, awg_status, awg_clipped);
	hw.awg->stop_awg(awg_chans);

	// Datalog
	smartDatalog(awg_status, POWER_UNIT, 5, awg_chan, DATALOG_AVG, 1);

	// Setup DIGHR
	char cap_name[20] = "dighr_cap_status";
	double Fs_m = 491520;
    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR

	hw.dig->define_waveform(dig_chan, cap_name, N_m);
	msWaveForm cap_data(dig_chan, NUM_MSR_SAMPLES, RRECT, "cap_data");
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);

	hw.dig->connect(dig_chans);

	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);

	msDouble desired_sample_rate_msr(dig_chans), actual_sample_rate_msr(dig_chans);	
	desired_sample_rate_msr = Fs_m;
	actual_sample_rate_msr = Fs_m;

	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = false;		// Delayed
	double					holdoff = 0.00;		// Holdoff
	double					delay = 0.000;		// Delay
	double					timeout = N_m / Fs_m * 1.5;		// Capture timeout

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_DEFAULT;
	lpf_usage_msr = DIG_LPF_ANTIALIAS;

	hw.dig->set_filter_lpf(dig_chans, cap_name, Fco, lpf_usage_msr);
	hw.dig->set_ref_clock(dig_chans, cap_name, hClkrMeasure);
	hw.dig->set_sample_rate(dig_chans, cap_name, desired_sample_rate_msr, actual_sample_rate_msr);
	hw.dig->set_range(dig_chans, cap_name, maxv_m);
	hw.dig->set_offset(dig_chans, cap_name, common_offset);
	hw.dig->select_waveform(dig_chan, cap_name);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);
	hw.awg->set_output(awg_chans, ampl_Vpp, common_offset);
	hw.awg->get_waveform_status(awg_chan, awg_status, awg_clipped);
	hw.awg->start_awg(awg_chans, hTriggerSource);

	UF.Timer.Delay(0.01);
	if (delayed){
		// generate dighr dig_chan sw trigger
		hw.dig->capture(dig_chans, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chans, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}

	hw.dig->read_waveform(dig_chan, cap_name, timeout, cap_data, ms_wf_status, &ms_wf_valid);
//	hw.dig->query_waveform(dig_chan,wf_name,ms_wf_status,&N_ms);
//	hw.dig->query_waveform(dig_chan, cap_name, ms_wf_status, &ms_not_captured);


	// Datalog

//	smartDatalog(awg_sw_timeout, POWER_UNIT, 10, awg_chan, DATALOG_AVG, 1);
//	smartDatalog(dig_sw_timeout, POWER_UNIT, 11, dig_chan, DATALOG_AVG, 1);

	// Reset Hardware
	hw.awg->stop_awg(awg_chans);
//	hw.awg->disconnect_awg(awg_chans);

	hw.dig->stop(dig_chan);
//	hw.dig->query_waveform(dig_chan, cap_name, ms_wf_status, &ms_not_captured);
	hw.dig->disconnect(dig_chan);

}
