//==============================================================================
// Load_QFVI_Waveforms.cpp (User function)
//
//	void Load_QFVI_Waveforms_user_init(test_function& func)
//	void Load_QFVI_Waveforms(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Load_QFVI_Waveforms.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Load_QFVI_Waveforms_user_init(test_function& func)
{
	Load_QFVI_Waveforms_params *ours;
	ours = (Load_QFVI_Waveforms_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Load_QFVI_Waveforms(test_function& func)
{
	// The two lines below must be the first two in the function.
	Load_QFVI_Waveforms_params *ours;
	ours = (Load_QFVI_Waveforms_params *)func.params;

//LoadQFVIWaveforms = false;
// ********* Create Current Measure Waveform Definition  *************** //
	int dig_chan = pin_group.QFVI_DIG_MEAS_PINS;	// QFVI pin  QFVI_Dig_chans
	int NumSamples = NumIMeasSamples;
	char wf_name[20];	// "Qfvi_IMeas_Cap";
 
	double Dig_Fs = Dig_IMeas_Fs; //300e3;
	double irange = (ours->QFVI_DC_Level / QFVI_RLoad)*1.5;	//ours->QFVI_DC_level

	// Setup QFVI Clock Source to internal
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
//	hw.dig->config_clock_source_internal(hClkrMeasure);
//	hw.dig->set_ref_clock(dig_chan, wf_name, hClkrMeasure);

	// Setup QFVI Trigger Source to come from trigger() API
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true;		// Delayed
	double					holdoff = 0.0;		// Holdoff
	double					delay = 0.00;		// Delay

//	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

	// Setup QFVI Measure filter OFF - 20Khz -> <300Khz 2Pole LPF
	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;
	double Fco_QFVI = 300.0e3;

	// Setup QFVI Sample Rate
	msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan);

	if (LoadQFVIWaveforms){
		strcpy(wf_name, qfvi_IMeas_wf_name);
		hw.dig->define_waveform(dig_chan, wf_name, NumSamples);

		hw.dig->set_filter_lpf(dig_chan, wf_name, Fco_QFVI, lpf_usage_msr);
		//hw.dig->set_filter_none(dig_chan, wf_name);

		hw.dig->select_capture_type(dig_chan, wf_name, DIG_CT_CURRENT);

		// Setup QFVI Sample Rate
		//msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan);	
		desired_sample_rate_msr = Dig_IMeas_Fs;
		hw.dig->set_sample_rate(dig_chan, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

		// Setup QFVI Input Range
		hw.dig->set_range(dig_chan, wf_name, irange);

		// Select QFVI IMeas capture waveform
		hw.dig->select_waveform(dig_chan, wf_name);

// ********* Create Voltage Measure Waveform Definition  *************** //
		NumSamples = NumVMeasSamples;
		Dig_Fs = Dig_VMeas_Fs;

		strcpy(wf_name, qfvi_VMeas_wf_name);
		hw.dig->define_waveform(dig_chan, wf_name, NumSamples);

		// Setup QFVI Clock Source to internal
		//	hw.dig->config_clock_source_internal(hClkrMeasure);
		//	hw.dig->set_ref_clock(dig_chan, wf_name, hClkrMeasure);

		// Setup QFVI Trigger Source to come from trigger() API
		//hTriggerMeasure;
		delayed = false;	// Delayed
		holdoff = 0.0;		// Holdoff
		delay = 0.00;		// Delay

		//	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

		// Setup QFVI Measure filter ON - 20Khz 2 pole LPF
		lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;
		Fco_QFVI = 20.0e3;
		hw.dig->set_filter_lpf(dig_chan, wf_name, Fco_QFVI, lpf_usage_msr);

		hw.dig->select_capture_type(dig_chan, wf_name, DIG_CT_VOLTAGE);

		// Setup QFVI Sample Rate	
		desired_sample_rate_msr = Dig_Fs;
		hw.dig->set_sample_rate(dig_chan, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

		// Setup QFVI Input Range
		hw.dig->set_range(dig_chan, wf_name, QFVI_DC_VMeas_Level*1.1);

		// Select QFVI VMeas capture waveform
		hw.dig->select_waveform(dig_chan, wf_name);

		LoadQFVIStatus = true;
	}

}
