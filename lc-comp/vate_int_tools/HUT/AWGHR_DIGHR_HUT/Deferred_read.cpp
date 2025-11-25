//==============================================================================
// Deferred_read.cpp (User function)
//
//	void Deferred_read_user_init(test_function& func)
//	void Deferred_read(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Deferred_read.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Deferred_read_user_init(test_function& func)
{
	Deferred_read_params *ours;
	ours = (Deferred_read_params *)func.params;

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

void Deferred_read(test_function& func)
{
	// The two lines below must be the first two in the function.
	Deferred_read_params *ours;
	ours = (Deferred_read_params *)func.params;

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

	//hw.awg->config_clock_source_external(pin.AWGHR_CH2_P, fs_s, awg_external_ClkSource); // freq not used for AWGHR

//	Using the above defined clock source handles, assign to each channel as an internal source,
//	its own synthesizer. In this setting, for each slot simultaneously signal generation on both channels
//	will not be possible and the need to sequential execution

	hw.awg->set_ref_clock(pin_group.AWGHR_POS_GROUP, awg_internal_ClkSource);

	//hw.awg->set_ref_clock(pin.AWGHR_CH1_P, awg_internal_ClkSource);
	//hw.awg->set_ref_clock(pin.AWGHR_CH2_P, awg_internal_ClkSource);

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

//	AWGHR and DIGHR Both channels simultaneous generation and capture test

	char source_name[80];
	strcpy(source_name, ours->Source_Waveform);

	int awg_chan, dig_chan, awg_chans, dig_chans;

	awg_chan = pin.AWGHR_CH1_P;
	dig_chan = pin.DIGHR_CH1_P;
/*
	awg_chans = awg_chan;
	dig_chans = dig_chan;

	awg_chans = pin_group.AWGHR_CH1_M_GROUP;
	dig_chans = pin_group.DIGHR_CH1_M_GROUP;
*/
	awg_chans = pin_group.AWGHR_POS_GROUP;
	dig_chans = pin_group.DIGHR_POS_GROUP;

	msBool clip_detected(awg_chans);
	msBool awg_running(awg_chans);

	msUShort dig_status(dig_chans);
	msUInt not_captured(dig_chans);
	msBool valid(dig_chans);

	double ampl_s = 5.0; // 5V AWGHR signal p-p amplitude
	double maxv_m = 6.0; // 6V DIGHR range
	double common_offset  = 0.0; // 0V AWGHR and DIGHR offsets

//	AWGHR Single channel separate generation test

//	Create msWaveForm variables and fill them with help of msWaveForm function
//	LoadFromFile() using awav files paths as parameters.

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chans, N_s, RRECT, source_name);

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
			source_data.LoadFromFile(site, pin.AWGHR_CH1_P, wave_path);
			source_data.LoadFromFile(site, pin.AWGHR_CH2_P, wave_path);
		}
	}

//	Define one waveform for the group of pins of the first channel and a second channel
//	on all the defined sites of the AWGHR boards

	hw.awg->load_waveform(awg_chans, source_data);

	hw.awg->set_filter_none(awg_chans);

	hw.awg->set_output(awg_chans, source_name, 2*ampl_s, common_offset); // ABS amp problem

//	For the group of pins set the waveform finite generation mode with the loop parameter equal 1

	hw.awg->set_loop_mode(awg_chans, 1);

//	DIGHR Deferred read test

//	Define one waveform for the group of pins of the first channel and a second channel on all the defined sites

	char capture_name[80] = "capture_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	msWaveForm capture_data(dig_chans, N_m, RRECT, capture_name);
	//hw.dig->define_waveform(capture_name, capture_data);
	hw.dig->define_waveform(dig_chans, capture_name, N_m);

	hw.dig->set_sample_rate(dig_chans, capture_name, dig_desired_sample_rate, dig_actual_sample_rate);

//	Using the above defined clock source handles, assign to each channel as an internal source, its own synthesizer. 
//	In this setting, for each slot simultaneously capture data on both channels will not be possible
//	and the need to sequential execution

	hw.dig->set_ref_clock(dig_chans, capture_name, dig_internal_ClkSource);

	hw.dig->set_filter_none(dig_chans, capture_name);

	hw.dig->set_range(dig_chans, capture_name, maxv_m);

	hw.dig->set_offset(dig_chans, capture_name, common_offset);

//	Select the waveform for the group of pins of the first and second channels

	hw.dig->select_waveform(dig_chans, capture_name);

//	Check the status

	hw.dig->query_waveform(dig_chans, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_WAITING_FOR_ARM

	DIGHR_status_datalog(dig_chans, dig_status, 1, DIG_WF_WAITING_FOR_ARM);

//	Select a trigger to capture data pins of the first channel with a parameter of the CPU handle.

	hw.dig->capture(pin.DIGHR_CH1_P, capture_name, dig_immediate_TriggerSource);

//	For pins of the first channel select AWGHR waveform and start it immediately
//	with the parameter CPU trigger handle and waveform name

	hw.awg->set_sample_rate(pin_group.AWGHR_POS_GROUP, awg_desired_sample_rate, awg_actual_sample_rate);
	hw.awg->start_awg(pin.AWGHR_CH1_P, awg_immediate_TriggerSource);

//	Check the AWGHR running status and DIGHR status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);
	hw.dig->query_waveform(dig_chans, capture_name, dig_status, &not_captured);

//	Status should be TRUE for pins of the first channel and FALSE for pins of the second channel

	if(!offline_mode)
	{
		AWGHR_status_datalog(pin.AWGHR_CH1_P, awg_running, 2, true);
		AWGHR_status_datalog(pin.AWGHR_CH2_P, awg_running, 3, false);
	}
	else
	{
		AWGHR_status_datalog(pin.AWGHR_CH1_P, awg_running, 2, false);
		AWGHR_status_datalog(pin.AWGHR_CH2_P, awg_running, 3, false);
	}
	
//	As used trigger immediate data capture, the DIGHR status should be DIG_WF_CAPTURING for all pins
//	of the first channel and DIG_WF_WAITING_FOR_ARM for all pins of the second channel.

	//if(!offline_mode) DIGHR_status_datalog(pin.DIGHR_CH1_P, dig_status, 4, DIG_WF_CAPTURING);
	//else DIGHR_status_datalog(pin.DIGHR_CH1_P, dig_status, 4, DIG_WF_IDLE);
	DIGHR_status_datalog(pin.DIGHR_CH1_P, dig_status, 4, DIG_WF_CAPTURING);
	DIGHR_status_datalog(pin.DIGHR_CH2_P, dig_status, 5, DIG_WF_WAITING_FOR_ARM);
	
// Pause, enough to complete the generation and the capture

	UF.Timer.Delay(0.2);

//	Then again to check the AWGHR and DIGHR status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);
	hw.dig->query_waveform(dig_chans, capture_name, dig_status, &not_captured);

//	AWGHR status should be FALSE for all pins of the group.

	AWGHR_status_datalog(awg_chans, awg_running, 6, false);

//	DIGHR status should be DIG_WF_IDLE for all pins of the first channel
//	and DIG_WF_WAITING_FOR_ARM for all pins of the second channel

	DIGHR_status_datalog(pin.DIGHR_CH1_P, dig_status, 7, DIG_WF_IDLE);
	DIGHR_status_datalog(pin.DIGHR_CH2_P, dig_status, 8, DIG_WF_WAITING_FOR_ARM);

//	Release the current AWGHR waveform for pins of the first channel

	if( offline_mode ) hw.awg->stop_awg();

	hw.awg->release_waveform(pin.AWGHR_CH1_P);

//	Select AWGHR waveform for pins of the second channel

	hw.awg->select_waveform(pin.AWGHR_CH2_P, source_name);

//	Check the AWGHR running status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE for all pins of the group

	AWGHR_status_datalog(awg_chans, awg_running, 9, false);

//	Select a trigger to capture data pins of the second channel with a parameter of the CPU handle

	hw.dig->capture(pin.DIGHR_CH2_P, capture_name, dig_immediate_TriggerSource);

//	For pins of the second channel start a waveform immediately using with the parameter
//	CPU trigger handle and start address equal half of size of samples

	//hw.awg->start_awg(pin.AWGHR_CH2_P, N_s/2);
	hw.awg->start_awg(pin.AWGHR_CH2_P); // For AWGHR start address should be 0 kbabayan 07May2013

//	Check the AWGHR running status and DIGHR status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);
	hw.dig->query_waveform(dig_chans, capture_name, dig_status, &not_captured);

//	AWGHR status should be TRUE for pins of the second channel and FALSE for pins of the first channel

	if(!offline_mode)
	{
		AWGHR_status_datalog(pin.AWGHR_CH1_P, awg_running, 10, false);
		AWGHR_status_datalog(pin.AWGHR_CH2_P, awg_running, 11, true);
	}
	else
	{
		AWGHR_status_datalog(pin.AWGHR_CH1_P, awg_running, 10, false);
		AWGHR_status_datalog(pin.AWGHR_CH2_P, awg_running, 11, false);
	}
	
//	DIGHR status should be DIG_WF_CAPTURING for all pins of the second channel
//	and DIG_WF_IDLE for all pins of the first channel

	DIGHR_status_datalog(pin.DIGHR_CH1_P, dig_status, 12, DIG_WF_IDLE);
	//if(!offline_mode) DIGHR_status_datalog(pin.DIGHR_CH2_P, dig_status, 13, DIG_WF_CAPTURING);
	//else DIGHR_status_datalog(pin.DIGHR_CH2_P, dig_status, 13, DIG_WF_IDLE);
	DIGHR_status_datalog(pin.DIGHR_CH2_P, dig_status, 13, DIG_WF_CAPTURING);

//	Without waiting for the data capture on the second channel, initiate read for the group of pins
//	consisting first channel pin and second channel pin with a timeout, sufficient to complete
//	the data capture on the second channel, but not more than twice the required value

	double timeout = ours->read_timeout;
	hw.dig->read_waveform(dig_chans, capture_name, timeout, capture_data, dig_status, &valid);
	//hw.dig->read_waveform(pin.DIGHR_CH2_P, capture_name, timeout, capture_data, dig_status, &valid);
	//hw.dig->read_waveform(pin.DIGHR_CH1_P, capture_name, timeout, capture_data, dig_status, &valid);


//	Along with the data capture function returns status.
//	If the status is DIG_WF_IDLE for both channels, this means that the number of the last read data
//	on all pins of the second channel corresponds to the requested and the timeout was right.
//	Otherwise, the function will return an error.

//	Then again to check the AWGHR and DIGHR status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);
	//hw.dig->query_waveform(dig_chans, capture_name, dig_status, &not_captured);

//	AWGHR status should be FALSE for all pins of the group.

	AWGHR_status_datalog(awg_chans, awg_running, 14, false);

//	DIGHR status should be DIG_WF_IDLE for all pins of the first channel
//	and DIG_WF_WAITING_FOR_ARM for all pins of the second channel

	DIGHR_status_datalog(dig_chans, dig_status, 15, DIG_WF_IDLE);

//	Release the current DIHR waveform with the parameter of waveform name.
//	Release the current waveform of the two-session with the parameter of pins of the first channel and
//	with the parameter of pins of the second channel

	hw.dig->release_waveform(pin.DIGHR_CH1_P, capture_name);
	hw.dig->release_waveform(pin.DIGHR_CH2_P, capture_name);

//	Release the current AWGHR waveform for pins of the second channel

	if( offline_mode ) hw.awg->stop_awg();

	hw.awg->release_waveform(pin.AWGHR_CH2_P);

}
