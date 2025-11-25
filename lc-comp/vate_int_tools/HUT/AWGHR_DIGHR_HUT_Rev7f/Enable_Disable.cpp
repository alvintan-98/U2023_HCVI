//==============================================================================
// Enable_Disable.cpp (User function)
//
//	void Enable_Disable_user_init(test_function& func)
//	void Enable_Disable(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Enable_Disable.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Enable_Disable_user_init(test_function& func)
{
	Enable_Disable_params *ours;
	ours = (Enable_Disable_params *)func.params;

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

void Enable_Disable(test_function& func)
{
	// The two lines below must be the first two in the function.
	Enable_Disable_params *ours;
	ours = (Enable_Disable_params *)func.params;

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


//	AWGHR and DIGHR Enable/disable test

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



//	AWGHR Enable/disable test

//	Create msWaveForm variables and fill them with help of msWaveForm function
//	LoadFromFile() using awav files paths as parameters.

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
			source_data.LoadFromFile(site, awg_chans, wave_path);
		}
	}

//	Define and load waveforms to both channels on all sites of the AWGHR boards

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

//	Disable (mask) wave generation for all the mapped pins on all active sites
	
	//hw.awg->disable();

//	Start the cycle sequential execution

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{

//	Enable (unmask) wave generation for all the mapped pins on one of the active sites

			UF.Site.DisableAllSites();
			UF.Site.EnableSite(site);
			//hw.awg->enable();
			//UF.Site.EnableAllSites();

//	 Start AWG immediate with the parameter CPU trigger handle.

			hw.awg->start_awg(awg_chans, awg_immediate_TriggerSource);

//	Immediately after the generation started check the running status

			UF.Site.EnableAllSites();
			hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Every pass status should be TRUE only for the currently enabled pins, and FALSE for currently disabled pins

			UF.Site.DisableSite(site);
			AWGHR_status_datalog(awg_chans, awg_running, 3, false);
			UF.Site.DisableAllSites();
			UF.Site.EnableSite(site);
			if(!offline_mode) AWGHR_status_datalog(awg_chans, awg_running, 2, true);
			else AWGHR_status_datalog(awg_chans, awg_running, 2, false);
			UF.Site.EnableAllSites();

// Pause, enough to complete the generation of loaded waveform signal 10 times

			UF.Timer.Delay(0.2);

//	Then again to check the running status

			hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE for all pins

			AWGHR_status_datalog(awg_chans, awg_running, 4, false);

//	With each pass, the meaning of the running statuses of the enabled pins must change
//	and remain the same for disabled pins

			hw.dig->disable();
		}
	}

//	After the termination of the cycle of sequential execution again check the running status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE for all pins on all active sites

	AWGHR_status_datalog(awg_chans, awg_running, 5, false);

//	DIGHR Enable/disable test

//	Define the waveform with a parameter of the sample size.

	char capture_name[80] = "capture_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	//hw.dig->define_waveform(dig_chans, capture_name, N_m);
	msDouble ms_info(dig_chans, N_m);
	hw.dig->define_waveform(capture_name, ms_info);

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

	DIGHR_status_datalog(dig_chans, dig_status, 6, DIG_WF_WAITING_FOR_ARM);

//	Choose a software trigger data capture 

	hw.dig->capture(dig_chans, capture_name, dig_software_TriggerSource);

//	Check the status

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_WAITING_FOR_TRIGGER

	DIGHR_status_datalog(dig_chans, dig_status, 7, DIG_WF_WAITING_FOR_TRIGGER);

//	Disable (mask) capturing for all the mapped pins on all active sites
	
	hw.dig->disable();

//	Start the cycle sequential execution

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{

//	Enable (unmask) capturing for all the mapped pins on one of the active sites

			UF.Site.DisableAllSites();
			UF.Site.EnableSite(site);
			hw.dig->enable();
			UF.Site.EnableAllSites();

//	Initiate the capture of data with the function

			hw.dig->trigger(dig_chan);

//	Immediately after the capture started check the status

			hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Every pass status should be DIG_WF_CAPTURING only for the currently enabled pins
//	and DIG_WF_WAITING_FOR_TRIGGER or DIG_WF_IDLE for currently disabled anticipant or refined pins

			UF.Site.DisableSite(site);
			if(site == 1)
			{
				DIGHR_status_datalog(dig_chans, dig_status, 9, DIG_WF_WAITING_FOR_TRIGGER);
			}
			else if(site == maxSites)
			{
				DIGHR_status_datalog(dig_chans, dig_status, 9, DIG_WF_IDLE);
			}
			UF.Site.DisableAllSites();
			if(maxSites == 3 && site == 2)
			{
				UF.Site.EnableSite(1);
				DIGHR_status_datalog(dig_chans, dig_status, 9, DIG_WF_IDLE);
				UF.Site.DisableSite(1);
			}
			UF.Site.EnableSite(site);
			//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 8, DIG_WF_CAPTURING);
			//else DIGHR_status_datalog(dig_chans, dig_status, 8, DIG_WF_IDLE);
			DIGHR_status_datalog(dig_chans, dig_status, 8, DIG_WF_CAPTURING);
			UF.Site.EnableAllSites();

// Pause, enough to complete the capture

			UF.Timer.Delay(0.2);

//	Then again to check the running status
			
			hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);
			
//	Every pass the status should be DIG_WF_IDLE only for the currently enabled pins,
//	and DIG_WF_WAITING_FOR_TRIGGER or DIG_WF_IDLE for currently disabled anticipant or refined pins

			UF.Site.DisableSite(site);
			if(site == 1)
			{
				DIGHR_status_datalog(dig_chans, dig_status, 11, DIG_WF_WAITING_FOR_TRIGGER);
			}
			else if(site == maxSites)
			{
				DIGHR_status_datalog(dig_chans, dig_status, 11, DIG_WF_IDLE);
			}
			UF.Site.DisableAllSites();
			if(maxSites == 3 && site == 2)
			{
				UF.Site.EnableSite(1);
				DIGHR_status_datalog(dig_chans, dig_status, 11, DIG_WF_IDLE);
				UF.Site.DisableSite(1);
			}
			UF.Site.EnableSite(site);
			DIGHR_status_datalog(dig_chans, dig_status, 10, DIG_WF_IDLE);
			UF.Site.EnableAllSites();

//	With each pass, the meaning of the statuses of the enabled pins must change
//	and remain the same for disabled pins

			hw.dig->disable();
		}
	}

//	After the termination of the cycle of sequential execution again check the waveform status

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);
			
//	Status should be DIG_WF_IDLE for all pins on all active sites

	DIGHR_status_datalog(dig_chans, dig_status, 12, DIG_WF_IDLE);

//	AWGHR Stop waveform test

//	Select a waveform

	hw.awg->select_waveform(awg_chans, source_name);

//	Check the running status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE

	AWGHR_status_datalog(awg_chans, awg_running, 13, false);

//	Set the waveform continuous generation mode

	if( offline_mode ) hw.awg->stop_awg();

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

//	Disable (mask) wave generation for all the mapped pins on all active sites
	
	//hw.awg->disable();

//	Start the cycle sequential execution

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{

//	Enable (unmask) wave generation for all the mapped pins on one of the active sites

			UF.Site.DisableAllSites();
			UF.Site.EnableSite(site);
			//hw.awg->enable();
			//UF.Site.EnableAllSites();

//	 Start AWG immediate with the parameter CPU trigger handle.

			hw.awg->start_awg(awg_chans, awg_immediate_TriggerSource);

//	Immediately after the generation started check the running status

			UF.Site.EnableAllSites();
			hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Every pass status should be TRUE only for the currently enabled pins, and FALSE for currently disabled pins

			UF.Site.DisableSite(site);
			AWGHR_status_datalog(awg_chans, awg_running, 15, false);
			UF.Site.DisableAllSites();
			UF.Site.EnableSite(site);
			if(!offline_mode) AWGHR_status_datalog(awg_chans, awg_running, 14, true);
			else AWGHR_status_datalog(awg_chans, awg_running, 14, false);
			UF.Site.EnableAllSites();

//	Terminate generatin, not allowing him to finish

			hw.awg->stop_awg(awg_chans);

//	Then again to check the running status

			hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE for all pins

			AWGHR_status_datalog(awg_chans, awg_running, 16, false);

//	With each pass, the meaning of the running statuses of the enabled pins must change
//	and remain the same for disabled pins

			hw.dig->disable();
		}
	}

//	After the termination of the cycle of sequential execution again check the running status

	hw.awg->get_waveform_status(awg_chans, awg_running, clip_detected);

//	Status should be FALSE for all pins on all active sites

	AWGHR_status_datalog(awg_chans, awg_running, 17, false);

//	Release the current waveform with specifying the name of the waveform

	hw.awg->release_waveform(awg_chans, source_name);

//	DIGHR Abort waveform test

//	Select a waveform

	hw.dig->select_waveform(dig_chans, capture_name);

//	Check the status

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Status should be DIG_WF_WAITING_FOR_ARM

	DIGHR_status_datalog(dig_chans, dig_status, 18, DIG_WF_WAITING_FOR_ARM);

//	Disable (mask) capturing for all the mapped pins on all active sites
	
	hw.dig->disable();

//	Start the cycle sequential execution

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{

//	Enable (unmask) capturing for all the mapped pins on one of the active sites

			UF.Site.DisableAllSites();
			UF.Site.EnableSite(site);
			hw.dig->enable();
			UF.Site.EnableAllSites();

//	This time, select a trigger of immediate capture data with a parameter of the CPU handle

			hw.dig->capture(dig_chans, capture_name, dig_immediate_TriggerSource);

//	Check the status

			hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Every pass status should be DIG_WF_CAPTURING only for the currently enabled pins
//	and DIG_WF_WAITING_FOR_ARM or DIG_WF_ABORTED for currently disabled anticipant or refined pins

			UF.Site.DisableSite(site);
			if(site == 1)
			{
				DIGHR_status_datalog(dig_chans, dig_status, 20, DIG_WF_WAITING_FOR_ARM);
			}
			else if(site == maxSites)
			{
				//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 20, DIG_WF_ABORTED);
				//else DIGHR_status_datalog(dig_chans, dig_status, 20, DIG_WF_IDLE); // query_waveform() set if offline CAPTURING
				DIGHR_status_datalog(dig_chans, dig_status, 20, DIG_WF_ABORTED);
			}
			UF.Site.DisableAllSites();
			if(maxSites == 3 && site == 2)
			{
				UF.Site.EnableSite(1);
				//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 20, DIG_WF_ABORTED);
				//else DIGHR_status_datalog(dig_chans, dig_status, 20, DIG_WF_IDLE); // query_waveform() set if offline CAPTURING
				DIGHR_status_datalog(dig_chans, dig_status, 20, DIG_WF_ABORTED);
				UF.Site.DisableSite(1);
			}
			UF.Site.EnableSite(site);
			//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 19, DIG_WF_CAPTURING);
			//else DIGHR_status_datalog(dig_chans, dig_status, 19, DIG_WF_IDLE); // query_waveform() set if offline CAPTURING
			DIGHR_status_datalog(dig_chans, dig_status, 19, DIG_WF_CAPTURING);
			UF.Site.EnableAllSites();

//	Terminate data capture, not allowing him to finish

			hw.dig->stop(dig_chans);

//	Check the status

			hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);

//	Every pass the status should be DIG_WF_ABORTED only for the currently enabled pins
//	and DIG_WF_WAITING_FOR_ARM or DIG_WF_ABORTED for currently disabled anticipant or refined pins

			UF.Site.DisableSite(site);
			if(site == 1)
			{
				DIGHR_status_datalog(dig_chans, dig_status, 22, DIG_WF_WAITING_FOR_ARM);
			}
			else if(site == maxSites)
			{
				//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 22, DIG_WF_ABORTED);
				//else DIGHR_status_datalog(dig_chans, dig_status, 22, DIG_WF_IDLE); // query_waveform() set if offline CAPTURING
				DIGHR_status_datalog(dig_chans, dig_status, 22, DIG_WF_ABORTED);
			}
			UF.Site.DisableAllSites();
			if(maxSites == 3 && site == 2)
			{
				UF.Site.EnableSite(1);
				//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 22, DIG_WF_ABORTED);
				//else DIGHR_status_datalog(dig_chans, dig_status, 22, DIG_WF_IDLE); // query_waveform() set if offline CAPTURING
				DIGHR_status_datalog(dig_chans, dig_status, 22, DIG_WF_IDLE); // query_waveform() set if offline CAPTURING
				UF.Site.DisableSite(1);
			}
			UF.Site.EnableSite(site);
			//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 21, DIG_WF_ABORTED);
			//else DIGHR_status_datalog(dig_chans, dig_status, 21, DIG_WF_IDLE); // query_waveform() set if offline CAPTURING
			DIGHR_status_datalog(dig_chans, dig_status, 21, DIG_WF_ABORTED);
			UF.Site.EnableAllSites();

//	With each pass, the meaning of the statuses of the enabled pins must change
//	and remain the same for disabled pins

			hw.dig->disable();
		}
	}

//	After the termination of the cycle of sequential execution again check the waveform status

	hw.dig->query_waveform(dig_chan, capture_name, dig_status, &not_captured);
			
//	Status should be DIG_WF_IDLE for all pins on all active sites

	//if(!offline_mode) DIGHR_status_datalog(dig_chans, dig_status, 23, DIG_WF_ABORTED);
	//else DIGHR_status_datalog(dig_chans, dig_status, 23, DIG_WF_IDLE); // query_waveform() set if offline CAPTURING
	DIGHR_status_datalog(dig_chans, dig_status, 23, DIG_WF_ABORTED);

//	Release the current waveform with specifying the name of the waveform

	hw.dig->release_waveform(dig_chans, capture_name);

}
