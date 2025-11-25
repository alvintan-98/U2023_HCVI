//==============================================================================
// AWGHR_Example.cpp (User function)
//
//	void AWGHR_Example_user_init(test_function& func)
//	void AWGHR_Example(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWGHR_Example.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWGHR_Example_user_init(test_function& func)
{
	AWGHR_Example_params *ours;
	ours = (AWGHR_Example_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void AWGHR_Example(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWGHR_Example_params *ours;
	ours = (AWGHR_Example_params *)func.params;

#define    NUM_SRC_SAMPLES 102400		// Number of Samples for Source Waveform

	int	awg_chan = pin.AWGHR_CH1_P,
		awg_chans = pin.AWGHR_CH1_P;	// AWGHR Single Ended Positive channel

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);

	double ampl_Vp  = ours->Source_Amp;	// Peak Amplitude of Source Waveform
	double ampl_Vpp = ampl_Vp * 2.0;	// Programmed Output level

	// Connect AWG-DIG loopback on loadboard 
	hw.relay->close(pin_group.CBITS1_4);

	// Define path to load awave file containing 1Khz Sinewave Waveform Data
	// This would typically be done during Program Load
	char wave_name[80];
	strcpy(wave_name, ours->Source_Waveform);

	char wave_path[MAX_PATH];
	strcpy(wave_path, wave_name);
	strcat(wave_path, ".awav");

    UINT32	N_s = NUM_SRC_SAMPLES;
	Load_WaveformFile(awg_chans, N_s, wave_path);	// This Routine correctly handles pin_groups as well
/*
	msWaveForm source_data(awg_chans, N_s, RRECT, ours->Source_Waveform);

	Load_WaveformFile(awg_chans, N_s, wave_path);

	for(int site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chans, wave_path);
		}
	}

	// Load waveform into AWGHR
	hw.awg->load_waveform(awg_chans, source_data);
*/
	// Set waveform to continuous mode
	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// Setup AWGHR Clock Source to internal
	AWG_CLOCK_SRC_HANDLE_t hClkSource;
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chans, hClkSource);

	// Setup AWGHR Trigger Source from software
	AWG_TRIGGER_HANDLE_t hTriggerSource;
	hw.awg->config_trigger_source_software(false, hTriggerSource);

	// Setup AWGHR Sample Rate
	double Fs_s = 768000.0;
	msDouble desired_sample_rate_src(awg_chans), actual_sample_rate_src(awg_chans);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chans, desired_sample_rate_src, actual_sample_rate_src);

	// Setup AWGHR Source filter to reconstruction	
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION;
	double Fco = 50000.0;
	hw.awg->set_filter_lpf(awg_chans, Fco, lpf_usage);

	// Select 1Khz source waveform
	hw.awg->select_waveform(awg_chans, wave_name);

	// Connect output channels
	hw.awg->connect_awg(awg_chans);

	// Set output Waveform amplitude and offset
	double common_offset = 0.0;
	hw.awg->set_output(awg_chans, ampl_Vpp, common_offset);

	// Returns the AWGHR waveform running and clipped status - Optional -
	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);

	// Start Waveform
	hw.awg->start_awg(awg_chans, hTriggerSource);


}
