//==============================================================================
// Load_DIG_Waveforms.cpp (User function)
//
//	void Load_DIG_Waveforms_user_init(test_function& func)
//	void Load_DIG_Waveforms(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Load_DIG_Waveforms.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Load_DIG_Waveforms_user_init(test_function& func)
{
	Load_DIG_Waveforms_params *ours;
	ours = (Load_DIG_Waveforms_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Load_DIG_Waveforms(test_function& func)
{
	// The two lines below must be the first two in the function.
	Load_DIG_Waveforms_params *ours;
	ours = (Load_DIG_Waveforms_params *)func.params;

//			Setup DIGHR Waveform Captures
	int	dig_chan = pin.DIGHR_CH1_P;
	double msr_offset = 0.0;

	strcpy(dig_wave_name_cap1, "Dig_Demo_cap1");
	strcpy(dig_wave_name_cap2, "Dig_Demo_cap2");
	strcpy(dig_wave_name_cap3, "Dig_Demo_cap3");

//	"Capture 1"
//	Ns_ds1 = 16384;
//	Fs_d1 = 122880.0;
	hw.dig->define_waveform(dig_chan, dig_wave_name_cap1, Ns_ds1);

	// Set Digitizer Sample Rate
	msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan);	
	desired_sample_rate_msr = Fs_d1;
	hw.dig->set_sample_rate(dig_chan, dig_wave_name_cap1, desired_sample_rate_msr, actual_sample_rate_msr);

	// Set Digitizer Clock Source
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);
	hw.dig->set_ref_clock(dig_chan, dig_wave_name_cap1, hClkrMeasure);

	// Set Digitizer Trigger Source
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true;		// Delayed
	double					holdoff = 0.00;		// Holdoff
	double					delay = 0.000;		// Delay
	double					timeout = Ns_ds1 / Fs_d1 * 1.5;	// Capture timeout

	delayed = false; //true;
	// Delayed = true trigger API 
	if (delayed){
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}
	else{			//Delayed = false start immediate
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}

	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_DEFAULT;// DIG_LPF_NOISE_REDUCTION
	lpf_usage_msr = DIG_LPF_ANTIALIAS;	// Visualize Audio
//	lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;	// Visualize Reconstruction
	double Fco = 50000.0;		// Cutoff Frequency
	hw.dig->set_filter_lpf(dig_chan, dig_wave_name_cap1, Fco, lpf_usage_msr);

	hw.dig->set_range(dig_chan, dig_wave_name_cap1, Ampl_Vp_Sine1);
	hw.dig->set_offset(dig_chan, dig_wave_name_cap1, -Offset_Sine1);

	hw.dig->select_waveform(dig_chan, dig_wave_name_cap1);

//	"Capture 2"
//	Ns_ds1 = 32768;
//	Fs_d1 = 245760.0;
	hw.dig->define_waveform(dig_chan, dig_wave_name_cap2, Ns_ds2);

	// Set Digitizer Sample Rate	
	desired_sample_rate_msr = Fs_d2;
	hw.dig->set_sample_rate(dig_chan, dig_wave_name_cap2, desired_sample_rate_msr, actual_sample_rate_msr);

	// Set Digitizer Clock Source
	hw.dig->config_clock_source_internal(hClkrMeasure);
	hw.dig->set_ref_clock(dig_chan, dig_wave_name_cap2, hClkrMeasure);

	lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;	// Visualize Reconstruction
	hw.dig->set_filter_lpf(dig_chan, dig_wave_name_cap2, Fco, lpf_usage_msr);

	hw.dig->set_range(dig_chan, dig_wave_name_cap2, Ampl_Vp_Sine2);
	hw.dig->set_offset(dig_chan, dig_wave_name_cap2, -Offset_Sine2);

	// Set Digitizer Trigger Source
	timeout = Ns_ds2 / Fs_d2 * 1.5;	// Capture timeout

	delayed = false; //true;
	// Delayed = true trigger API 
	if (delayed){
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}
	else{			//Delayed = false start immediate
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}

	hw.dig->select_waveform(dig_chan, dig_wave_name_cap2);

//	"Capture 3"
//	Ns_ds1 = 65536;
//	Fs_d1 = 491520.0;
	hw.dig->define_waveform(dig_chan, dig_wave_name_cap3, Ns_ds3);

	// Set Digitizer Sample Rate	
	desired_sample_rate_msr = Fs_d3;
	hw.dig->set_sample_rate(dig_chan, dig_wave_name_cap3, desired_sample_rate_msr, actual_sample_rate_msr);

	// Set Digitizer Clock Source
	hw.dig->config_clock_source_internal(hClkrMeasure);
	hw.dig->set_ref_clock(dig_chan, dig_wave_name_cap3, hClkrMeasure);

	hw.dig->set_filter_none(dig_chan, dig_wave_name_cap3); //lpf_usage_msr = DIG_LPF_BYPASS;
	//hw.dig->set_filter_lpf(dig_chan, dig_wave_name_cap3, Fco, lpf_usage_msr);

	hw.dig->set_range(dig_chan, dig_wave_name_cap3, Ampl_Vp_Sine3);
	hw.dig->set_offset(dig_chan, dig_wave_name_cap3, -Offset_Sine3);

	// Set Digitizer Trigger Source
	timeout = Ns_ds3 / Fs_d3 * 1.5;	// Capture timeout

	delayed = false; //true;
	// Delayed = true trigger API 
	if (delayed){
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}
	else{			//Delayed = false start immediate
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}

	hw.dig->select_waveform(dig_chan, dig_wave_name_cap3);

}
