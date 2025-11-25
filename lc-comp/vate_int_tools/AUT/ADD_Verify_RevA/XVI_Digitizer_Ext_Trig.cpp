//==============================================================================
// XVI_Digitizer_Ext_Trig.cpp (User function)
//
//	void XVI_Digitizer_Ext_Trig_user_init(test_function& func)
//	void XVI_Digitizer_Ext_Trig(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "XVI_Digitizer_Ext_Trig.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void XVI_Digitizer_Ext_Trig_user_init(test_function& func)
{
	XVI_Digitizer_Ext_Trig_params *ours;
	ours = (XVI_Digitizer_Ext_Trig_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void XVI_Digitizer_Ext_Trig(test_function& func)
{
	// The two lines below must be the first two in the function.
	XVI_Digitizer_Ext_Trig_params *ours;
	ours = (XVI_Digitizer_Ext_Trig_params *)func.params;

#define    NUM_MSR_SAMPLES 1000	// Number of Samples for Measure Waveform

	char	Clock_Select[20] = {"EXINTERNAL"};
	char	Trigger_Select[20] = {"EXINTERNAL"};
	double	SettleTime	= 1e-3;

	// Loadboard loopback AWG-DIG connection 
	hw.relay->close(pin_group.CBITS5_8);

	// AWGHR setup for Balanced Output
	int awg_chans = pin_group.AWGHR_CH1_2_GROUP;	// pin_group.AWGHR_CH1_GROUP;
	
	// Set source filter to Reconstruction (50KHz eliptical LPF)
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION;
	double Fco_AWG = 50000.0;
	hw.awg->set_filter_lpf(awg_chans, Fco_AWG, lpf_usage);

	// Connect AWGHR output relays in Balanced configuration
	hw.awg->connect_awg(awg_chans);

	// set DC level and common offset
	double RLoad = 1e3;
	double XVI_DC_Level = 1.5;
	double AWG_DC_Level = 0.0;
	double src_offset = 0.0;
	hw.awg->set_dc_output(awg_chans, AWG_DC_Level, src_offset);

	UF.Timer.Delay(0.01);

	// Setup XVI Remote connection 
	hw.vi->set_dc(pin_group.XVI_ALL_MEAS, 0.0, 2.0,  1.0e-3, 2.0e-3);
	hw.vi->connect(pin_group.XVI_ALL_MEAS);
	// Define Capture Waveform
	int dig_chan = pin_group.XVI_DIG_Meas_PINS;	// XVI needs to be on Sense pin
	double ExpectedI = (XVI_DC_Level - AWG_DC_Level) / RLoad;
	double common_offset = 0.0;			// Common Mode Offset voltage
	double maxv_m = XVI_DC_Level * 2.0;	// Maximum Input Range
	double maxi_m = ExpectedI * 1.5;	// Maximum Current Range
	char wf_name[20] = "xvi_1k_cap_ext";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chan, wf_name, N_m);

//	msWaveForm cap_data(dig_chan, NUM_MSR_SAMPLES, RRECT, "cap_data");
	msDouble cap_data_double(dig_chan, NUM_MSR_SAMPLES);
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	// Setup XVI Clock Source to external
	// When internal Clock source is used, Trigger source can be internal or external
	// When external Clock source is used, Trigger source must be external
	double Fs_m = 50e3;
	double	timeout = N_m / Fs_m * 1.5;	// Set capture timeout to 1.5 * UTP	

	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	if (0 == strcmp(Clock_Select, "INTERNAL"))	// Check Clock source
	{
		hw.dig->config_clock_source_internal(hClkrMeasure);
		hw.dig->set_ref_clock(dig_chan, wf_name, hClkrMeasure);
	}
	else
	{
		hw.dig->config_clock_source_external(pin.XVI_EXT_TRIG, Fs_m, hClkrMeasure);
		hw.dig->set_ref_clock(dig_chan, wf_name, hClkrMeasure);
	}

	// Setup XVI Trigger Source to come from external connection
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = false; //true;		// Delayed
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
	double Fco_XVI = 26e3;
	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;
	//hw.dig->set_filter_lpf(dig_chan, wf_name, Fco, lpf_usage_msr);
	hw.dig->set_filter_lpf(dig_chan, wf_name, Fco_XVI);

	hw.dig->select_capture_type(dig_chan, wf_name, DIG_CT_CURRENT);

	// Setup XVI Sample Rate
	msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan);	
	desired_sample_rate_msr = Fs_m;
	hw.dig->set_sample_rate(dig_chan, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

	// Setup XVI Input Range
	hw.dig->set_range(dig_chan, wf_name, maxi_m);

	// Select XVI capture waveform
	hw.dig->select_waveform(dig_chan, wf_name);
	//hw.dig->capture(dig_chan, hTriggerMeasure);

	hw.vi->set_dc(pin_group.XVI_ALL_MEAS, XVI_DC_Level, maxv_m,  maxi_m, maxi_m);
	UF.Timer.Delay(SettleTime);

	// Generate XVI  trigger
	int ddp_chan = pin.DDP_XVI_EXT_TRIG;
	double VIH = 3.0, VIL = 0.0;
	double PulseInterval = 1.0/(Fs_m*2.0);

	if (0 == strcmp(Trigger_Select, "INTERNAL"))	// Check trigger source
	{
		if (delayed){
			// generate XVI dig_chan sw trigger
			hw.dig->capture(dig_chan, hTriggerMeasure);
			hw.dig->trigger(dig_chan);
		}
		else{
			hw.dig->capture(dig_chan, hTriggerMeasure);
			UF.Timer.Delay(timeout);
		}
	}
	else{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		hw.ddp->set_drive_levels(ddp_chan, VIH, VIL);	
		hw.ddp->set_pin_control(ddp_chan, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW);
		hw.ddp->connect(ddp_chan);

		for(int i = 1; i <= N_m+10; i++)
		{
			hw.ddp->set_pin_control(ddp_chan, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_HIGH);
			UF.Timer.Delay(PulseInterval);
			hw.ddp->set_pin_control(ddp_chan, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW);
			UF.Timer.Delay(PulseInterval);
		}
	}

	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, wf_name, timeout, cap_data_double, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status and clipped status - Optional -
	hw.dig->query_waveform(dig_chan, wf_name, ms_wf_status, &ms_not_captured);
//	hw.dig->stop(dig_chan);

	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(SettleTime);
	}
	// Stop Source Waveform
	hw.awg->stop_awg(awg_chans);
	hw.vi->set_dc(pin_group.XVI_ALL_MEAS, 0.0, 2.0,  1.0e-3, 2.0e-3);

	if (StoreWaveforms)
//		SaveFileMSWave(wf_name, cap_data);
		SaveFile("XVI_Dig_1k_ext", cap_data_double);

	// Datalog
//	smartDatalog(IMeas, POWER_MILLI, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(cap_data_double, POWER_MILLI, 1, dig_chan, DATALOG_AVG, 1);

	// Reset AWGHR and Apps hardware
	hw.awg->set_dc_output(awg_chans, 0.0, src_offset);
	hw.awg->disconnect_awg(awg_chans);

	// Disconnect AWG-DIG loopback 
	hw.relay->open(pin_group.CBITS5_8);
	hw.ddp->disconnect(ddp_chan);
	hw.vi->disconnect(pin_group.XVI_ALL_MEAS);

}
