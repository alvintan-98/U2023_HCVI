//==============================================================================
// Ramp_Demo.cpp (User function)
//
//	void Ramp_Demo_user_init(test_function& func)
//	void Ramp_Demo(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Ramp_Demo.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Ramp_Demo_user_init(test_function& func)
{
	Ramp_Demo_params *ours;
	ours = (Ramp_Demo_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Ramp_Demo(test_function& func)
{
	// The two lines below must be the first two in the function.
	Ramp_Demo_params *ours;
	ours = (Ramp_Demo_params *)func.params;

	int	awg_chan = pin.AWGHR_CH1_P;
	int dig_chan = pin.DIGHR_CH1_P;

	char src_wave_name[MAX_PATH];
	strcpy(src_wave_name, "Ramp");

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);

	UINT32	N_s = 100;	// Number of Samples (N) for AWGHR
	msWaveForm source_ramp(awg_chan, N_s, RRECT, src_wave_name);

	bool use_local_waves = false;

	double start_level = 0;
	double stop_level = 1;
	double step_size = (stop_level - start_level)/N_s;
	double temp;

	if (use_local_waves){
		// DC waveform 
		for (int i = 0; i < int(N_s); i++)
		{
			temp = stop_level;
			START_SERIALIZATION
				source_ramp.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
			END_SERIALIZATION
		}
	}

	// My temp Ramp
	for (int i = 0; i < int(N_s); i++)
	{
		temp = step_size*(i+1);
		START_SERIALIZATION
			source_ramp.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
		END_SERIALIZATION
	}
	hw.awg->load_waveform(awg_chan, source_ramp);

	SaveFileMSWave(src_wave_name, source_ramp);

	hw.relay->close(pin_group.CBITS1_4);

	// Setup AWGHR
	hw.awg->connect_awg(awg_chan);

	AWG_CLOCK_SRC_HANDLE_t hClkSource;
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chan, hClkSource);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	// Setup AWGHR Trigger Source from software start immediate
	hw.awg->config_trigger_source_software(false, hTriggerSource);	
//	hw.awg->config_trigger_source_software(true, hTriggerSource);	// Software Trigger

	double Fs_s = 10e3; // 192e3; // 768000.0;
	msDouble desired_sample_rate_src(awg_chan), actual_sample_rate_src(awg_chan);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_DEFAULT;
	double Fco = 50000.0;
	lpf_usage = AWG_LPF_RECONSTRUCTION;
	hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);

	hw.awg->select_waveform(awg_chan, src_wave_name);

	// Setup DIGHR
	char dig_wf_name[20] = "dighr_ramp_wf_name";
    UINT32	N_m = N_s * 4;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chan, dig_wf_name, N_m);

	msWaveForm ramp_cap_data(dig_chan, N_m, RRECT, "ramp_cap");
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	hw.dig->connect(dig_chan);

	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);

	double Fs_m = Fs_s;
	msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan);	
	desired_sample_rate_msr = Fs_m;

	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true;		// Delayed
	double					holdoff = 0.01;		// Holdoff
	double					delay = 0.001;		// Delay
	double					timeout = 1.0 / Fs_m * N_m;		// Capture timeout

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_DEFAULT;
	lpf_usage_msr = DIG_LPF_ANTIALIAS;

	hw.dig->set_filter_lpf(dig_chan, dig_wf_name, Fco, lpf_usage_msr);
	hw.dig->set_ref_clock(dig_chan, dig_wf_name, hClkrMeasure);
	hw.dig->set_sample_rate(dig_chan, dig_wf_name, desired_sample_rate_msr, actual_sample_rate_msr);
	hw.dig->set_range(dig_chan, dig_wf_name, stop_level);
	hw.dig->set_offset(dig_chan, dig_wf_name, 0.0);
	hw.dig->select_waveform(dig_chan, dig_wf_name);
	hw.dig->capture(dig_chan, hTriggerMeasure);

	// Start Waveform
	double ampl_Vp  = 5.0; // ours->Source_Amp;
	double ampl_Vpp = ampl_Vp * 2.0;
	double common_offset = 0.0;
	hw.awg->set_output(awg_chan, stop_level, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->start_awg(awg_chan, hTriggerSource);
//	hw.awg->trigger(awg_chans);	// Software trigger
	// generate dighr dig_chan sw trigger
	hw.dig->trigger(dig_chan);
	hw.dig->read_waveform(dig_chan, dig_wf_name, timeout, ramp_cap_data, ms_wf_status, &ms_wf_valid);
	hw.dig->stop(dig_chan);
	hw.dig->query_waveform(dig_chan, dig_wf_name, ms_wf_status, &ms_not_captured);

	SaveFileMSWave(dig_wf_name, ramp_cap_data);

	msDouble Max_val(dig_chan);

	for(int site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			// ramp_cap_data.get_site_pin_sample_value(site, dig_chan, 0, &isthisit);
			Max_val.set_site_pin_value(site, dig_chan, 1.1122);
		}
	}
	// Datalog
	smartDatalog(Max_val, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);

	// Reset
	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);
	hw.awg->disconnect_awg(awg_chan);

	hw.relay->open(pin_group.CBITS1_4);

}
