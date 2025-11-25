//==============================================================================
// Load_AWG_Waveforms.cpp (User function)
//
//	void Load_AWG_Waveforms_user_init(test_function& func)
//	void Load_AWG_Waveforms(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Load_AWG_Waveforms.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Load_AWG_Waveforms_user_init(test_function& func)
{
	Load_AWG_Waveforms_params *ours;
	ours = (Load_AWG_Waveforms_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Load_AWG_Waveforms(test_function& func)
{
	// The two lines below must be the first two in the function.
	Load_AWG_Waveforms_params *ours;
	ours = (Load_AWG_Waveforms_params *)func.params;

#define    NUM_SRC_SAMPLES 25600;	// 102400

	int	awg_chan = pin.AWGHR_CH1_P;

//	char src_wave_name[MAX_PATH], src_wave_name2[MAX_PATH], src_wave_name3[MAX_PATH] ;
	strcpy(src_wave_name_sine1, "Sine1");
	strcpy(src_wave_name_sine2, "Sine2");
	strcpy(src_wave_name_sine3, "Sine3");

	if (Initialize_DSP)
	{
		Initialize_DSP_Brds();
	}
	hw.awg->release_all_waveforms(awg_chan);

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data1(awg_chan, Ns_ss1, RRECT, src_wave_name_sine1);
	msWaveForm source_data2(awg_chan, Ns_ss2, RRECT, src_wave_name_sine2);
	msWaveForm source_data3(awg_chan, Ns_ss3, RRECT, src_wave_name_sine3);

//	unsigned short MBin1 = 133, MBin2 = 267, MBin3 = 399;
//	double ampl_Vp  = 5.0; // ours->Source_Amp;
	double src_offset = 0.0;
	double src_phase = 0.0;
	double temp;

	for (int i = 0; i < int(Ns_ss1); i++)
	{
		temp = src_offset + Ampl_Vp_Sine1 * sin(2 * PI * i * M_ss1 / Ns_ss1 + src_phase);
		START_SERIALIZATION
			source_data1.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
		END_SERIALIZATION
	}

	for (int i = 0; i < int(Ns_ss2); i++)
	{
		temp = src_offset + Ampl_Vp_Sine1 * sin(2 * PI * i * M_ss2 / Ns_ss2 + src_phase);
		START_SERIALIZATION
			source_data2.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
		END_SERIALIZATION
	}

	for (int i = 0; i < int(Ns_ss3); i++)
	{
		temp = src_offset + Ampl_Vp_Sine1 * sin(2 * PI * i * M_ss3 / Ns_ss3 + src_phase);
		START_SERIALIZATION
			source_data3.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
		END_SERIALIZATION
	}

//	SaveFileMSWave(src_wave_name_sine1, source_data1);
//	"Sine1"
//	double Fs_s1 = 192e3;
	hw.awg->load_waveform(awg_chan, source_data1);

	AWG_CLOCK_SRC_HANDLE_t hClkSource;					// This after load waveform
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chan, hClkSource);

	msDouble desired_sample_rate_src(awg_chan), actual_sample_rate_src(awg_chan);
	desired_sample_rate_src.set_value(Fs_s1);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION; // AWG_LPF_DEFAULT, AWG_LPF_NOISE_REDUCTION;
	double Fco = 50000.0;		// Cutoff Frequency
	hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);

	hw.awg->set_output(awg_chan, Ampl_Vpp_Sine1, Offset_Sine1);

	hw.awg->select_waveform(awg_chan, src_wave_name_sine1);

//	"Sine2"
//	double Fs_s2 = 384e3;
	hw.awg->load_waveform(awg_chan, source_data2);

	// This after load waveform
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chan, hClkSource);

	desired_sample_rate_src.set_value(Fs_s2);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	lpf_usage = AWG_LPF_NOISE_REDUCTION;
	hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);

	hw.awg->set_output(awg_chan, Ampl_Vpp_Sine2, Offset_Sine2);

	hw.awg->select_waveform(awg_chan, src_wave_name_sine2);

//	"Sine3"
//	double Fs_s3 = 768000.0;
	hw.awg->load_waveform(awg_chan, source_data3);

	// This after load waveform
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chan, hClkSource);

	desired_sample_rate_src.set_value(Fs_s3);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	lpf_usage = AWG_LPF_DEFAULT;
	hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);

	hw.awg->set_output(awg_chan, Ampl_Vpp_Sine3, Offset_Sine3);

	hw.awg->select_waveform(awg_chan, src_wave_name_sine3);


}
