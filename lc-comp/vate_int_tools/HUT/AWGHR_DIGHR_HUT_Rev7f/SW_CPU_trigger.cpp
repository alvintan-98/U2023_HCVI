//==============================================================================
// SW_CPU_trigger.cpp (User function)
//
//	void SW_CPU_trigger_user_init(test_function& func)
//	void SW_CPU_trigger(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "SW_CPU_trigger.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void SW_CPU_trigger_user_init(test_function& func)
{
	SW_CPU_trigger_params *ours;
	ours = (SW_CPU_trigger_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
extern bool offline_mode; // Offline mode use for code correction for passing in offline
extern bool debug_mode; // Debug mode use for calculation log spectrum and other parameters
extern int subtest; // Subtest number use for plot log spectrum and other graphics
extern int sumples; // Subtest samples use for plot log spectrum and other graphics

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

void SW_CPU_trigger(test_function& func)
{
	// The two lines below must be the first two in the function.
	SW_CPU_trigger_params *ours;
	ours = (SW_CPU_trigger_params *)func.params;

	offline_mode = ours->Offline_Mode; // Offline mode use for code correction for passing in offline

	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	int maxBoards = (maxSites == 1) ? 1: 2;
	for(int board = 1; board <= maxBoards; board++)
	{
		hw.AWGHR->initialize(2*(board-1)+100001, 0); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
		hw.DIGHR->initialize(2*(board-1)+100002, 0); // board 1: alias.DIGHR_11, board 2: alias.DIGHR_19
	}

	hw.awg->release_all_waveforms(pin_group.AWGHR_POS_GROUP);
	hw.dig->release_all_waveforms(pin_group.DIGHR_POS_GROUP);

	bool ana_bus_loop = ours->Connection_ABUS;

	if(!ana_bus_loop) // DUT connection
	{
		hw.CBITS->initialize(alias.CBITS);

		hw.relay->close(pin_group.CBITS1_4); // DUT connections
		hw.awg->connect_awg(pin_group.AWGHR_POS_GROUP);
		hw.dig->connect(pin_group.DIGHR_POS_GROUP);
	}

//	AWGHR SetUp parmeter preparation

//	Determine two clock source handles: internal and external.

	AWG_CLOCK_SRC_HANDLE_t awg_internal_ClkSource, awg_external_ClkSource;
	double fs_s = 768000.0; // max sample rate on source is 768kHz

	hw.awg->config_clock_source_internal(awg_internal_ClkSource);

	hw.awg->set_ref_clock(pin.AWGHR_CH1_P, awg_internal_ClkSource);

	//hw.awg->config_clock_source_external(pin.AWGHR_CH2_P, fs_s, awg_external_ClkSource); // freq not used for AWGHR

	hw.awg->set_ref_clock(pin.AWGHR_CH2_P, awg_internal_ClkSource);
	//hw.awg->set_ref_clock(pin.AWGHR_CH2_P, awg_external_ClkSource);

	msDouble awg_desired_sample_rate(pin_group.AWGHR_POS_GROUP), awg_actual_sample_rate(pin_group.AWGHR_POS_GROUP);
	awg_desired_sample_rate.set_value(fs_s);

	//hw.awg->set_sample_rate(pin_group.AWGHR_POS_GROUP, awg_desired_sample_rate, awg_actual_sample_rate);
	
//	Define two start generation handles: software and CPU (immediate).

	AWG_TRIGGER_HANDLE_t awg_software_TriggerSource, awg_immediate_TriggerSource;

	hw.awg->config_trigger_source_software(true, awg_software_TriggerSource);	//trigger_sw

	hw.awg->config_trigger_source_software(false, awg_immediate_TriggerSource);	//trigger_cpu

//	DIGHR SetUp parmeter preparation

//	Determine two clock source handles: internal and external.

	DIG_CLOCK_SRC_HANDLE_t dig_internal_ClkSource, dig_external_ClkSource;
	double fs_m = 491520.0; // max sample rate on measure is 500kHz

	hw.dig->config_clock_source_internal(dig_internal_ClkSource);

	//hw.dig->config_clock_source_external(pin.DIGHR_CH2_P, fs_m, dig_external_ClkSource); // freq not used for DIGHR

	msDouble dig_desired_sample_rate(pin_group.DIGHR_POS_GROUP), dig_actual_sample_rate(pin_group.DIGHR_POS_GROUP);
	dig_desired_sample_rate.set_value(fs_m);
	
//	Define two start generation handles: software and CPU (immediate).

	double	delay = ours->capture_delay;		// Delay before CPU capture start
	double	holdoff = ours->capture_holoff;		// Holdoff after CPU capturing started

	DIG_TRIGGER_HANDLE_t dig_software_TriggerSource, dig_immediate_TriggerSource;

	hw.dig->config_trigger_source_software(true, holdoff, delay, dig_software_TriggerSource);	//trigger_sw

	hw.dig->config_trigger_source_software(false, holdoff, delay, dig_immediate_TriggerSource);	//trigger_cpu


//	AWGHR and DIGHR Software and CPU handle test

	char source_name[80];
	strcpy(source_name, ours->Source_Waveform);

	int awg_chan, dig_chan, awg_chans, dig_chans;

	awg_chan = pin.AWGHR_CH1_P;
	dig_chan = pin.DIGHR_CH1_P;
	awg_chans = awg_chan;
	dig_chans = dig_chan;

/*
	awg_chans = pin_group.AWGHR_CH1_M_GROUP;
	dig_chans = pin_group.DIGHR_CH1_M_GROUP;

	awg_chans = pin_group.AWGHR_POS_GROUP;
	dig_chans = pin_group.DIGHR_POS_GROUP;
*/

	double ampl_s = 5.0; // 5V AWGHR signal p-p amplitude
	double maxv_m = 6.0; // 6V DIGHR range
	double common_offset  = 0.0; // 0V AWGHR and DIGHR offsets

//	AWGHR Software handle test

//	Create waveform variables and fill them with help of DSP library functions:
//	create_wf() and file_to_wf() using awav files paths as parameters.

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chan, N_s, RRECT, source_name);

	char wave_path[250]; // kb 20May2013

	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char patt_path[180] = "";

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);

	strcat(proj_path, dir_name);
	strcat(patt_path, proj_path);

	strcpy(wave_path, patt_path); // kb 20May2013
	strcat(wave_path, source_name); // kb 20May2013
	strcat(wave_path, ".awav");

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan, wave_path);
		}
	}

//	Define and load waveforms to first channel on all sites of the AWGHR boards

	hw.awg->load_waveform(awg_chans, source_data);

	hw.awg->set_sample_rate(awg_chans, awg_desired_sample_rate, awg_actual_sample_rate); // 11Apr2013

	hw.awg->set_filter_none(awg_chans);

	hw.awg->set_output(awg_chans, 2*ampl_s, common_offset);

//	Select a waveform

	hw.awg->select_waveform(awg_chans, source_name);

//	Check the running status

	msBool clip_detected(awg_chans);
	msBool awg_running(awg_chans);

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE

	AWGHR_status_datalog(awg_chans, awg_running, 1, false);

//	Set the waveform finite generation mode, with the loop parameter equal 10

	hw.awg->set_loop_mode(awg_chan, 1);

//	Start AWG with the parameter software trigger handle

	hw.awg->start_awg(awg_chans, awg_software_TriggerSource);

//	Check the running status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE

	AWGHR_status_datalog(awg_chans, awg_running, 2, false);

//	Initiate the generation 

	hw.awg->trigger(awg_chans);

//	Immediately after the generation started check the running status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be TRUE

	if(!offline_mode) AWGHR_status_datalog(awg_chans, awg_running, 3, true);
	else AWGHR_status_datalog(awg_chans, awg_running, 3, false);

// Pause, enough to complete the generation of loaded waveform signal 10 times

	UF.Timer.Delay(0.2);

//	Then again to check the running status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE

	AWGHR_status_datalog(awg_chans, awg_running, 4, false);

//	DIGHR Software handle test

//	Define the waveform with a parameter of the sample size.

	char capture_name[80] = "capture_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, capture_name, N_m);

	hw.dig->set_sample_rate(dig_chans, capture_name, dig_desired_sample_rate, dig_actual_sample_rate);

	hw.dig->set_ref_clock(pin.DIGHR_CH1_P, capture_name, dig_internal_ClkSource);
	if( dig_chans < 0) hw.dig->set_ref_clock(pin.DIGHR_CH2_P, capture_name, dig_internal_ClkSource);
	//if( dig_chans < 0) hw.dig->set_ref_clock(pin.DIGHR_CH2_P, capture_name, dig_external_ClkSource);

	hw.dig->set_filter_none(dig_chans, capture_name);

	hw.dig->set_range(dig_chans, capture_name, maxv_m);

	hw.dig->set_offset(dig_chans, capture_name, common_offset);

//	Select a waveform

	hw.dig->select_waveform(dig_chans, capture_name);

//	Check the status

	msUShort dig_status(dig_chan);
	msUInt not_captured(dig_chan);

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_WAITING_FOR_ARM

	DIGHR_status_datalog(dig_chans, dig_status, 5, DIG_WF_WAITING_FOR_ARM);

//	Select a trigger capture data with the parameter software handle

	//hw.dig->capture(dig_chans, dig_software_TriggerSource);
	hw.dig->capture(dig_chans, capture_name, dig_software_TriggerSource);

//	Check the status

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_WAITING_FOR_TRIGGER

	DIGHR_status_datalog(dig_chans, dig_status, 6, DIG_WF_WAITING_FOR_TRIGGER);

//	Initiate the capture of data with the function

	hw.dig->trigger(dig_chan);

//	Immediately after the capture started check the status

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_CAPTURING

	//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 7, DIG_WF_CAPTURING);
	//else DIGHR_status_datalog(dig_chans, dig_status, 7, DIG_WF_IDLE);
	DIGHR_status_datalog(dig_chans, dig_status, 7, DIG_WF_CAPTURING);

//	Pause, enough to complete the capture

	UF.Timer.Delay(0.2);

//	Then again to check the status

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_IDLE

	DIGHR_status_datalog(dig_chans, dig_status, 8, DIG_WF_IDLE);

//	AWGHR and DIGHR CPU handle test

//	AWGHR CPU handle test

//	 Start AWG immediate with the parameter CPU trigger handle.

	hw.awg->start_awg(awg_chans, awg_immediate_TriggerSource);

//	Immediately after the generation started check the running status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be TRUE

	if(!offline_mode) AWGHR_status_datalog(awg_chans, awg_running, 9, true);
	else AWGHR_status_datalog(awg_chans, awg_running, 9, false);

// Pause, enough to complete the generation of loaded waveform signal 10 times

	UF.Timer.Delay(0.2);

//	Then again to check the running status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE

	AWGHR_status_datalog(awg_chans, awg_running, 10, false);

// Release the current waveform without specifying the name of the waveform

	if( offline_mode ) hw.awg->stop_awg();

	hw.awg->release_waveform(awg_chans);

//	DIGHR CPU handle test

//	Select a waveform

	hw.dig->select_waveform(dig_chans, capture_name);

//	Check the status

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_WAITING_FOR_ARM

	DIGHR_status_datalog(dig_chans, dig_status, 11, DIG_WF_WAITING_FOR_ARM);

//	This time, select a trigger immediate capture data with a parameter of the CPU handle

	hw.dig->capture(dig_chans, capture_name, dig_immediate_TriggerSource);

//	Check the status
/*
	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_CAPTURING

	if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 12, DIG_WF_CAPTURING);
	else DIGHR_status_datalog(dig_chans, dig_status, 12, DIG_WF_IDLE);
*/
//	Terminate data capture, not allowing him to finish

	hw.dig->stop(dig_chans);

//	Check the status

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_ABORTED

	//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 13, DIG_WF_ABORTED);
	//else DIGHR_status_datalog(dig_chans, dig_status, 13, DIG_WF_IDLE);
	DIGHR_status_datalog(dig_chans, dig_status, 13, DIG_WF_ABORTED);

//	Release the current waveform without specifying the name of the waveform

	hw.dig->release_waveform(dig_chans);
}
