//==============================================================================
// DIGHR_Example.cpp (User function)
//
//	void DIGHR_Example_user_init(test_function& func)
//	void DIGHR_Example(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DIGHR_Example.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DIGHR_Example_user_init(test_function& func)
{
	DIGHR_Example_params *ours;
	ours = (DIGHR_Example_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void DIGHR_Example(test_function& func)
{
	// The two lines below must be the first two in the function.
	DIGHR_Example_params *ours;
	ours = (DIGHR_Example_params *)func.params;

#define    NUM_MSR_SAMPLES 65536	// Number of Samples for Source Waveform

	double common_offset = 0.0; // Common Mode Offset voltage for DIGHR
	double maxv_m = 6.0;		// Maximum Input Range for DIGHR
	double ampl_Vp  = 5.0;		// Peak Amplitude of Source for calculation

	int	dig_chan = pin.DIGHR_CH1_P,	// DIGHR Single Ended Positive channel
		awg_chans = pin.AWGHR_CH1_P,
		dig_chans = pin.DIGHR_CH1_P;	//pin_group.DIGHR_CH1_GROUP;

	// Setup DIGHR

	// Connect Digitizer channels
	hw.dig->connect(dig_chan);

	// Define Capture Waveform
	char wf_name[20] = "dighr_1k_cap";
    UINT32	M_bin = 133;			// Fundamental frequency bin 
    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, wf_name, N_m);

	msWaveForm cap_data(dig_chan, NUM_MSR_SAMPLES, RRECT, "cap_data");
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	// Setup DIGHR Clock Source to internal
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);
	hw.dig->set_ref_clock(dig_chans, wf_name, hClkrMeasure);

	// Setup DIGHR Trigger Source to come from trigger() API
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true;		// Delayed
	double					holdoff = 0.01;		// Holdoff
	double					delay = 0.001;		// Delay

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

	// Setup DIGHR Measure filter to 50Khz AntiAlias
	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_ANTIALIAS;
	double Fco = 50000.0;
	hw.dig->set_filter_lpf(dig_chans, wf_name, Fco, lpf_usage_msr);

	// Setup DIGHR Sample Rate
	double Fs_m = 491520;
	msDouble desired_sample_rate_msr(dig_chans), actual_sample_rate_msr(dig_chans);	
	desired_sample_rate_msr = Fs_m;
	hw.dig->set_sample_rate(dig_chans, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

	// Setup DIGHR Input Range
	hw.dig->set_range(dig_chans, wf_name, maxv_m);

	// Setup DIGHR Common Mode Offset
	hw.dig->set_offset(dig_chans, wf_name, common_offset);

	// Select DIGHR capture waveform
	hw.dig->select_waveform(dig_chans, wf_name);
	hw.dig->capture(dig_chans, hTriggerMeasure);

	UF.Timer.Delay(0.01);

	// Generate DIGHR sw trigger
	hw.dig->trigger(dig_chan);

	// Set capture timeout to 1.5 * the Unit Test Period of expected waveform
	double	timeout = N_m / Fs_m * 1.5;	

	// Read DIGHR capture waveform
	hw.dig->read_waveform(dig_chan, wf_name, timeout, cap_data, ms_wf_status, &ms_wf_valid);

	// Returns the DIGHR waveform status and clipped status - Optional -
	hw.dig->query_waveform(dig_chan, wf_name, ms_wf_status, &ms_not_captured);
//	hw.dig->stop(dig_chan);

	// Stop Source Waveform
	hw.awg->stop_awg(awg_chans);

	//Calculate Gain and Distortion of test waveform using ratio_meas function
	int num_harms = 20;
	msDouble fundamental(dig_chan),
			rms_noise(dig_chan),
			sinad(dig_chan),
			thd(dig_chan),
			snr(dig_chan),
			offset(dig_chan);

	ratios_meas(cap_data,num_harms,&rms_noise,&snr,&thd,&sinad,&fundamental,&offset);

//	SaveFileMSWave(wf_name, cap_data);

	// Datalog
	smartDatalog(fundamental, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);

	// Reset Apps hardware
	hw.relay->open(pin_group.CBITS1_4);
	
}
