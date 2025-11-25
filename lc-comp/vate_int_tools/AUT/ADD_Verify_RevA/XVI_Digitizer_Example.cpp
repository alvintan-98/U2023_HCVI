//==============================================================================
// XVI_Digitizer_Example.cpp (User function)
//
//	void XVI_Digitizer_Example_user_init(test_function& func)
//	void XVI_Digitizer_Example(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "XVI_Digitizer_Example.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void XVI_Digitizer_Example_user_init(test_function& func)
{
	XVI_Digitizer_Example_params *ours;
	ours = (XVI_Digitizer_Example_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void XVI_Digitizer_Example(test_function& func)
{
	// The two lines below must be the first two in the function.
	XVI_Digitizer_Example_params *ours;
	ours = (XVI_Digitizer_Example_params *)func.params;

	#define    NUM_MSR_SAMPLES 1000	// Number of Samples for Measure Waveform

	char	Trigger_Select[20] = {"INTERNAL"};
	double	SettleTime	= 1e-3;

	// Connect Resistive Loads on XVI channels 
	hw.relay->close(pin_group.CBITS5_8);

	// Set DC level for XVI
	double RLoad = 1e3;
	double XVI_DC_Level = 1.5;

	// Setup XVI Remote connection 
	hw.vi->set_dc(pin_group.XVI_ALL_MEAS, 0.0, 2.0,  1.5e-3, 2.0e-3);
	hw.vi->connect(pin_group.XVI_ALL_MEAS);
	// Define Capture Waveform
	int dig_chan = pin_group.XVI_DIG_Meas_PINS;	// XVI digitizer needs to be on Sense pin
	double ExpectedI = XVI_DC_Level / RLoad;
	double maxv_m = XVI_DC_Level * 2.0;	// Maximum Input Range
	double maxi_m = ExpectedI * 1.5;	// Maximum Current Range
	char wf_name[20] = "xvi_1k_cap";
 
    UINT32	N_m = NUM_MSR_SAMPLES;		// Number of Samples (N) for XVI
	hw.dig->define_waveform(dig_chan, wf_name, N_m);

	// Define Waveform Capture parameters
	msDouble cap_data_double(dig_chan, NUM_MSR_SAMPLES);
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	// Setup XVI Clock Source
	double Fs_m = 100e3;
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	if (0 == strcmp(Trigger_Select, "INTERNAL"))	// Program trigger source
	{
		hw.dig->config_clock_source_internal(hClkrMeasure);
		hw.dig->set_ref_clock(dig_chan, wf_name, hClkrMeasure);
	}
	else
	{
		hw.dig->config_clock_source_external(pin.XVI_EXT_TRIG, Fs_m, hClkrMeasure);
		hw.dig->set_ref_clock(dig_chan, wf_name, hClkrMeasure);
	}

	// Setup XVI Trigger Source
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = false;		// Delayed
	double					holdoff = 0.0;		// Holdoff
	double					delay = 0.00;		// Delay

	if (0 == strcmp(Trigger_Select, "INTERNAL"))	// Check trigger source
	{
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}
	else
	{
		hw.dig->config_trigger_source_external(pin.XVI_EXT_TRIG, DIG_TRIGGER_EDGE_RISING, 1.0, hTriggerMeasure);
	}

	// Setup XVI Measure filter to ON
	double Fco = 26e3; 
	hw.dig->set_filter_lpf(dig_chan, wf_name, Fco);

	// Setup XVI Capture Type to Current
	hw.dig->select_capture_type(dig_chan, wf_name, DIG_CT_CURRENT);

	// Setup XVI Sample Rate
	msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan);	
	desired_sample_rate_msr = Fs_m;
	hw.dig->set_sample_rate(dig_chan, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

	// Setup XVI Input Range
	hw.dig->set_range(dig_chan, wf_name, maxi_m);

	// Select XVI capture waveform
	hw.dig->select_waveform(dig_chan, wf_name);

	hw.vi->set_dc(pin_group.XVI_ALL_MEAS, XVI_DC_Level, maxv_m,  maxi_m, maxi_m);
	UF.Timer.Delay(SettleTime);

	// Generate XVI  trigger
	int ddp_chan = pin.DDP_XVI_EXT_TRIG;
	double VIH = 2.0, VIL = 0.0;
	double PulseInterval = 1.0/(Fs_m*2.0);
	// Set capture timeout to 1.5 * the Unit Test Period of expected waveform
	double	timeout = N_m / Fs_m * 1.5;	

	if (0 == strcmp(Trigger_Select, "INTERNAL"))	// Check trigger source
	{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		//hw.dig->trigger(dig_chan);
		UF.Timer.Delay(timeout);
	}
	else{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		//UF.Timer.Delay(SettleTime);
		hw.ddp->set_drive_levels(ddp_chan, VIH, VIL);	
		hw.ddp->set_pin_control(ddp_chan, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW);
		hw.ddp->connect(ddp_chan);
		UF.Timer.Delay(timeout);
		// Start digital pattern to clock XVI

	}

	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, wf_name, timeout, cap_data_double, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status  - Optional -
	hw.dig->query_waveform(dig_chan, wf_name, ms_wf_status, &ms_not_captured);

	// Stop digitizer if capture not complete
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(SettleTime);
	}

	// Datalog
	smartDatalog(cap_data_double, POWER_MILLI, 1, dig_chan, DATALOG_AVG, 1);


	// Reset and Disconnect Resources
	hw.vi->set_dc(pin_group.XVI_ALL_MEAS, 0.0, 2.0,  1.0e-3, 2.0e-3);
	UF.Timer.Delay(SettleTime);

	hw.relay->open(pin_group.CBITS5_8);
	hw.ddp->disconnect(ddp_chan);
	hw.vi->disconnect(pin_group.XVI_ALL_MEAS);

}
