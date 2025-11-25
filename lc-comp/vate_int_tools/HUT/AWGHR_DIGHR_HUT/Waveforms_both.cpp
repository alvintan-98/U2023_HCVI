//==============================================================================
// Waveforms_both.cpp (User function)
//
//	void Waveforms_both_user_init(test_function& func)
//	void Waveforms_both(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Waveforms_both.h"

// !!!! User #includes and externs can be placed between the comments
#include <map>
// !!!!

// *************************************************************************

void Waveforms_both_user_init(test_function& func)
{
	Waveforms_both_params *ours;
	ours = (Waveforms_both_params *)func.params;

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

void Waveforms_both(test_function& func)
{
	// The two lines below must be the first two in the function.
	Waveforms_both_params *ours;
	ours = (Waveforms_both_params *)func.params;

	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	int config = ours->Configuration; // 1:2:3
										// SE+
										// SE-
										// Config_Balanced

	int awg_chan, dig_chan, awg_chans, dig_chans;

	if(config == 1)
	{
		awg_chans = pin_group.AWGHR_POS_GROUP;
		dig_chans = pin_group.DIGHR_POS_GROUP;
		awg_chan = pin.AWGHR_CH1_P;
		dig_chan = pin.DIGHR_CH1_P;
	}
	else
		if(config == 2)
		{
			awg_chans = pin_group.AWGHR_NEG_GROUP;
			dig_chans = pin_group.DIGHR_NEG_GROUP;
			awg_chan = pin.AWGHR_CH1_N;
			dig_chan = pin.DIGHR_CH1_N;
		}
		else
			if(config == 3)
			{
				awg_chans = pin_group.AWGHR_DIFF_GROUP;
				dig_chans = pin_group.DIGHR_DIFF_GROUP;
				awg_chan = pin.AWGHR_CH1_P;
				dig_chan = pin.AWGHR_CH1_P;
			}
			else
			{
				UF.Common.ErrorMessage("Incorrect configuration");
				return;
			}

	//hw.awg->release_all_waveforms(awg_chans);
	//hw.dig->release_all_waveforms(dig_chans);

	typedef struct awg_wf_data
	{
		int				wf_index;		// waveform index
		char			wf_name[256];	// waveform name string
		int				wf_samples;		// waveform samples
		int				wf_address;		// waveform address
	}awg_wf_data;

	map <int, awg_wf_data>		awg_wf;			// awg waveform

	
	int last_wf_address;		// last waveform address


	last_wf_address = 0;
	for (int i = 1; i <= 128; ++i)
    {
		awg_wf[i].wf_index = 1;
		sprintf(awg_wf[i].wf_name, "awg_wf_%d", i);
		awg_wf[i].wf_samples = 1532 + 8*i;
		awg_wf[i].wf_address = last_wf_address;
		last_wf_address += awg_wf[i].wf_samples;
    }

	typedef struct dig_wf_data
	{
		int				wf_index;		// waveform index
		char			wf_name[256];	// waveform name string
		int				wf_samples;		// waveform samples
		int				wf_address;		// waveform address
	}dig_wf_data;

	map <int, dig_wf_data>		dig_wf;			// awg waveform


	last_wf_address = 0;
	for (int i = 1; i <= 128; ++i)
    {
		dig_wf[i].wf_index = 1;
		sprintf(dig_wf[i].wf_name, "dig_wf_%d", i);
		dig_wf[i].wf_samples = 3064 + 20*i;			// new 14May2013
		dig_wf[i].wf_address = last_wf_address;
		last_wf_address += dig_wf[i].wf_samples;
    }

	int maxSites;
	UF.Site.GetSiteCount(maxSites);

	int maxBoards = (maxSites == 1) ? 1: 2;
	for(int board = 1; board <= maxBoards; board++)
	{
		hw.AWGHR->initialize(2*(board-1)+100001, 1); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
		hw.DIGHR->initialize(2*(board-1)+100002, 1); // board 1: alias.DIGHR_11, board 2: alias.DIGHR_19
	}

	// AWGHR_Setup_simple(awg_chans, "hoho", 262144); // work correctly

	// After initialization of the AWGHR and DIGHR devices create a set of new waveforms having different names
	// and lengths with help of functions: AWG::load_waveform() and DIG::define_waveform().
	// The total volume of the waveforms should be completely covering 256K vectors for each channel memory
	// of the AWGHR and 512K vectors for each channel memory of the DIGHR devices.

	bool awg_status = true, dig_status = true;
	msBool awg_wf_status(awg_chan), dig_wf_status(dig_chan);

	awg_wf_status = true;
	START_SERIALIZATION
		for (int i = 1; i <= 128; ++i)
		{
			awg_status = AWGHR_Setup_simple(awg_chans, awg_wf[i].wf_name, awg_wf[i].wf_samples);
			if(!awg_status) break;
		}
		awg_wf_status.set_site_pin_value(SiteI, awg_chan, awg_status);
	END_SERIALIZATION

	status_datalog(awg_chan, awg_wf_status, 1, true); // awg load

	dig_wf_status = true;
	START_SERIALIZATION
		//for (int i = 1; i <= 128; ++i)
		for (int i = 1; i <= 122; ++i) // 14May2013
		{
			dig_status = DIGHR_Setup_simple(dig_chans, dig_wf[i].wf_name, dig_wf[i].wf_samples);
			if(!dig_status) break;
		}
		dig_wf_status.set_site_pin_value(SiteI, dig_chan, dig_status);
	END_SERIALIZATION

	status_datalog(dig_chan, dig_wf_status, 2, true); // dig define

	AWG_TRIGGER_HANDLE_t awg_immediate_TriggerSource;
	hw.awg->config_trigger_source_software(false, awg_immediate_TriggerSource);	//trigger_cpu

	DIG_TRIGGER_HANDLE_t dig_immediate_TriggerSource;

	bool					delayed = false;		// Delayed
	double					holdoff = ours->capture_holoff; //0.01;		// Holdoff
	double					delay = ours->capture_delay; //0.001;		// Delay

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, dig_immediate_TriggerSource);	//trigger_cpu
	
	//double timeout = ours->read_timeout;
	double timeout = 0.003;
	//double timeout = 1.9*N_m/491520;

	char source_name[256], capture_name[256];

	BOOL AWG_status = TRUE, DIG_status = TRUE;

	//for (int i = 1; i <= 128; ++i)
	for (int i = 1; i <= 122; ++i)
	{
		strcpy(source_name, awg_wf[i].wf_name);
		AWG_status = hw.awg->select_waveform(awg_chans, source_name);
		//hw.awg->start_awg(awg_chans, awg_wf[i].wf_address)
		hw.awg->start_awg(awg_chans, 0); // For AWGHR start address should be 0 kbabayan 07May2013

		//hw.awg->start_awg(awg_chans, awg_immediate_TriggerSource);

		strcpy(capture_name, dig_wf[i].wf_name);
		msDouble ms_wf_double(dig_chans, dig_wf[i].wf_samples);
		msUShort ms_wf_status(dig_chans);
		msBool ms_wf_valid(dig_chans);
		DIG_status = hw.dig->select_waveform(dig_chans, capture_name);
		//hw.dig->capture(dig_chans, capture_name, dig_immediate_TriggerSource);
		//hw.dig->read_waveform(dig_chans, capture_name, timeout, ms_wf_double, ms_wf_status, &ms_wf_valid);
		hw.dig->stop(dig_chans);
		hw.awg->stop_awg(awg_chans);
		if(!AWG_status||!DIG_status) break;
	}

	// 518387 + 5504 = 523891 = 0x7FE73 < 0x80000 : 518387 = 0x7E8F3
	// 518364 + 5504 = 523868 = 0x7FE5C ; 0x80000 - 0x7FE5C = 0x1A4 = 420 (422?)

	awg_wf_status.set_site_pin_value(SiteI, awg_chan, AWG_status);
	dig_wf_status.set_site_pin_value(SiteI, dig_chan, DIG_status);

	status_datalog(awg_chan, awg_wf_status, 3, true); // awg select
	status_datalog(dig_chan, dig_wf_status, 4, true); // dig select

	// After that, partially deallocate the memory of the AWGHR and DIGHR devices
	// using different functions of release waveforms.

	hw.awg->release_waveform(awg_chans, "awg_wf_34"); // release awg_wf_34
	int awg_wf_34_samples = awg_wf[34].wf_samples; // save awg_wf_34 number of samples
	hw.awg->release_waveform(awg_chans, "awg_wf_46"); // release awg_wf_46
	int awg_wf_46_samples = awg_wf[46].wf_samples; // save awg_wf_46 number of samples
	hw.awg->release_waveform(awg_chans, "awg_wf_52"); // release awg_wf_52
	int awg_wf_52_samples = awg_wf[52].wf_samples; // save awg_wf_52 number of samples
	hw.awg->release_waveform(awg_chans, "awg_wf_53"); // release awg_wf_53
	int awg_wf_53_samples = awg_wf[53].wf_samples; // save awg_wf_53 number of samples
	hw.awg->release_waveform(awg_chans, "awg_wf_62"); // release awg_wf_62
	int awg_wf_62_samples = awg_wf[52].wf_samples; // save awg_wf_62 number of samples
	hw.awg->release_waveform(awg_chans, "awg_wf_63"); // release awg_wf_63
	int awg_wf_63_samples = awg_wf[53].wf_samples; // save awg_wf_63 number of samples

	hw.dig->release_waveform(dig_chans, "dig_wf_34"); // release dig_wf_34
	int dig_wf_34_samples = dig_wf[34].wf_samples; // save dig_wf_34 number of samples
	hw.dig->release_waveform(dig_chans, "dig_wf_46"); // release dig_wf_46
	int dig_wf_46_samples = dig_wf[46].wf_samples; // save dig_wf_46 number of samples
	hw.dig->release_waveform(dig_chans, "dig_wf_52"); // release dig_wf_52
	int dig_wf_52_samples = dig_wf[52].wf_samples; // save dig_wf_52 number of samples
	hw.dig->release_waveform(dig_chans, "dig_wf_53"); // release dig_wf_53
	int dig_wf_53_samples = dig_wf[53].wf_samples; // save dig_wf_53 number of samples
	hw.dig->release_waveform(dig_chans, "dig_wf_62"); // release dig_wf_62
	int dig_wf_62_samples = dig_wf[52].wf_samples; // save dig_wf_62 number of samples
	hw.dig->release_waveform(dig_chans, "dig_wf_63"); // release dig_wf_63
	int dig_wf_63_samples = dig_wf[53].wf_samples; // save dig_wf_63 number of samples

	for(int board = 1; board <= maxBoards; board++) // Added after change concept kb 28Jun2013
	{
		hw.AWGHR->initialize(2*(board-1)+100001, 1); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
		//hw.DIGHR->initialize(2*(board-1)+100002, 0); // board 1: alias.DIGHR_11, board 2: alias.DIGHR_19
	}

	// And then again recreate a new set of waveforms but, with new other names,
	// not repeated in the previous creation.

	sprintf(awg_wf[201].wf_name, "awg_wf_%d", 201);
	awg_wf[201].wf_samples = awg_wf_34_samples - 5;
	sprintf(awg_wf[202].wf_name, "awg_wf_%d", 202);
	awg_wf[202].wf_samples = awg_wf_46_samples - 10;
	sprintf(awg_wf[203].wf_name, "awg_wf_%d", 203);
	awg_wf[203].wf_samples = awg_wf_52_samples + awg_wf_53_samples - 3;
	sprintf(awg_wf[204].wf_name, "awg_wf_%d", 204);
	awg_wf[204].wf_samples = (awg_wf_62_samples + awg_wf_63_samples)/3;
	sprintf(awg_wf[205].wf_name, "awg_wf_%d", 205);
	awg_wf[205].wf_samples = (awg_wf_62_samples + awg_wf_63_samples)/3;
	sprintf(awg_wf[206].wf_name, "awg_wf_%d", 206);
	awg_wf[206].wf_samples = (awg_wf_62_samples + awg_wf_63_samples)/3;

	sprintf(dig_wf[201].wf_name, "dig_wf_%d", 201);
	dig_wf[201].wf_samples = dig_wf_34_samples - 5;
	sprintf(dig_wf[202].wf_name, "dig_wf_%d", 202);
	dig_wf[202].wf_samples = dig_wf_46_samples - 10;
	sprintf(dig_wf[203].wf_name, "dig_wf_%d", 203);
	dig_wf[203].wf_samples = dig_wf_52_samples + dig_wf_53_samples - 3;
	sprintf(dig_wf[204].wf_name, "dig_wf_%d", 204);
	dig_wf[204].wf_samples = (dig_wf_62_samples + dig_wf_63_samples)/3;
	sprintf(dig_wf[205].wf_name, "dig_wf_%d", 205);
	dig_wf[205].wf_samples = (dig_wf_62_samples + dig_wf_63_samples)/3;
	sprintf(dig_wf[206].wf_name, "dig_wf_%d", 206);
	dig_wf[206].wf_samples = (dig_wf_62_samples + dig_wf_63_samples)/3;

	// At any time, the maximum number of defined for DIGHR or loaded to the AWGHR waveforms can not exceed
	// 128 on each channel.
	// With the release of waveforms the new can be defined for DIGHR or loaded to the AWGHR, but within that limit.

	//hw.awg->release_all_waveforms(awg_chans); // kb 28Jun2013

	awg_wf_status = true;
	START_SERIALIZATION
		for (int i = 201; i <= 206; ++i) // 123 is allowed kb 28Jun2013
		{
			awg_status = AWGHR_Setup_simple(awg_chans, awg_wf[i].wf_name, awg_wf[i].wf_samples);
			if(!awg_status) break;
		}
		awg_wf_status.set_site_pin_value(SiteI, awg_chan, awg_status);
	END_SERIALIZATION

	status_datalog(awg_chan, awg_wf_status, 5, true); // awg release

	dig_wf_status = true;
	START_SERIALIZATION
		for (int i = 201; i <= 206; ++i)
		{
			dig_status = DIGHR_Setup_simple(dig_chans, dig_wf[i].wf_name, dig_wf[i].wf_samples);
			if(!dig_status) break;
		}
		dig_wf_status.set_site_pin_value(SiteI, dig_chan, dig_status);
	END_SERIALIZATION

	for (int i = 201; i <= 206; ++i)
	{
		strcpy(source_name, awg_wf[i].wf_name);
		AWG_status = hw.awg->select_waveform(awg_chans, source_name);
		//hw.awg->start_awg(awg_chans, awg_wf[i].wf_address)
		hw.awg->start_awg(awg_chans, 0); // For AWGHR start address should be 0 kbabayan 07May2013

		//hw.awg->start_awg(awg_chans, awg_immediate_TriggerSource);

		strcpy(capture_name, dig_wf[i].wf_name);
		msDouble ms_wf_double(dig_chans, dig_wf[i].wf_samples);
		msUShort ms_wf_status(dig_chans);
		msBool ms_wf_valid(dig_chans);
		DIG_status = hw.dig->select_waveform(dig_chans, capture_name);
		//hw.dig->capture(dig_chans, capture_name, dig_immediate_TriggerSource);
		//hw.dig->read_waveform(dig_chans, capture_name, timeout, ms_wf_double, ms_wf_status, &ms_wf_valid);
		hw.dig->stop(dig_chans);
		hw.awg->stop_awg(awg_chans);
		if(!AWG_status||!DIG_status) break;
	}

	// Reassign -20

	dig_wf_status = true;
	START_SERIALIZATION
		for (int i = 201; i <= 206; ++i)
		{
			dig_status = DIGHR_Setup_simple(dig_chans, dig_wf[i].wf_name, (dig_wf[i].wf_samples - 20) );
			if(!dig_status) break;
		}
		dig_wf_status.set_site_pin_value(SiteI, dig_chan, dig_status);
	END_SERIALIZATION

	// Reassign +20 test prolong

	dig_wf_status = true;
	START_SERIALIZATION
		for (int i = 201; i <= 206; ++i)
		{
			dig_status = DIGHR_Setup_simple(dig_chans, dig_wf[i].wf_name, (dig_wf[i].wf_samples + 20) );
			if(!dig_status) break;
		}
		dig_wf_status.set_site_pin_value(SiteI, dig_chan, dig_status);
	END_SERIALIZATION

	// Reassign +50 test move

	dig_wf_status = true;
	START_SERIALIZATION
		for (int i = 201; i <= 206; ++i)
		{
			dig_status = DIGHR_Setup_simple(dig_chans, dig_wf[i].wf_name, (dig_wf[i].wf_samples + 50) );
			if(!dig_status) break;
		}
		dig_wf_status.set_site_pin_value(SiteI, dig_chan, dig_status);
	END_SERIALIZATION


	status_datalog(dig_chan, dig_wf_status, 6, true); // dig release

	// After that, fully deallocate the memory of the AWGHR and DIGHR devices
	// using functions of release all waveforms.

	//hw.awg->release_all_waveforms(awg_chans);
	hw.dig->release_all_waveforms(dig_chans);


	for (int i = 201; i <= 206; ++i)
	{
		strcpy(source_name, awg_wf[i].wf_name);
		AWG_status = hw.awg->select_waveform(awg_chans, source_name);
		//hw.awg->start_awg(awg_chans, awg_wf[i].wf_address)
		hw.awg->start_awg(awg_chans, 0); // For AWGHR start address should be 0 kbabayan 07May2013

		//hw.awg->start_awg(awg_chans, awg_immediate_TriggerSource);

		strcpy(capture_name, dig_wf[i].wf_name);
		msDouble ms_wf_double(dig_chans, dig_wf[i].wf_samples);
		msUShort ms_wf_status(dig_chans);
		msBool ms_wf_valid(dig_chans);
		DIG_status = hw.dig->select_waveform(dig_chans, capture_name);
		//hw.dig->capture(dig_chans, capture_name, dig_immediate_TriggerSource);
		//hw.dig->read_waveform(dig_chans, capture_name, timeout, ms_wf_double, ms_wf_status, &ms_wf_valid);
		hw.dig->stop(dig_chans);
		hw.awg->stop_awg(awg_chans);
		if(!AWG_status||!DIG_status) break;
	}

	// And then again recreate a new waveforms but, with new name
	// not repeated in the previous creations.

	for(int board = 1; board <= maxBoards; board++) // Added after change concept
	{
		hw.AWGHR->initialize(2*(board-1)+100001, 1); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
		hw.DIGHR->initialize(2*(board-1)+100002, 1); // board 1: alias.DIGHR_11, board 2: alias.DIGHR_19
	}

	sprintf(awg_wf[301].wf_name, "awg_wf_%d", 301);
	//awg_wf[301].wf_samples = 262144; // awg max space = 262144 (256K)
	awg_wf[301].wf_samples = 255000; // work! AWGHR release all waveforms bug

	sprintf(dig_wf[301].wf_name, "dig_wf_%d", 301);
	dig_wf[301].wf_samples = 524288; // dig max space = 524288 (512K)

	awg_wf_status = true;
	START_SERIALIZATION
		awg_status = AWGHR_Setup_simple(awg_chans, awg_wf[301].wf_name, awg_wf[301].wf_samples);
		awg_wf_status.set_site_pin_value(SiteI, awg_chan, awg_status);
	END_SERIALIZATION

	status_datalog(awg_chan, awg_wf_status, 7, true); // awg release all

	dig_wf_status = true;
	START_SERIALIZATION
		dig_status = DIGHR_Setup_simple(dig_chans, dig_wf[301].wf_name, dig_wf[301].wf_samples);
		dig_wf_status.set_site_pin_value(SiteI, dig_chan, dig_status);
	END_SERIALIZATION

	status_datalog(dig_chan, dig_wf_status, 8, true); // dig release all
}
