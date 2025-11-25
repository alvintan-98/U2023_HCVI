//==============================================================================
// AWGHR_DC_Option.cpp (User function)
//
//	void AWGHR_DC_Option_user_init(test_function& func)
//	void AWGHR_DC_Option(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWGHR_DC_Option.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWGHR_DC_Option_user_init(test_function& func)
{
	AWGHR_DC_Option_params *ours;
	ours = (AWGHR_DC_Option_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
void AWGHR_DC_Option(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWGHR_DC_Option_params *ours;
	ours = (AWGHR_DC_Option_params *)func.params;

#define NUM_SRC_SAMPLES 102400
#define	NUM_MSR_SAMPLES 65536
#define	NUM_DC_LEVELS	5 //5
#define	NUM_DC_OFFSETS	3 // 3

	bool debug_mode; // Debug mode use for calculation log spectrum and other parameters

	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	UINT16 config; // 1:2:3
	int dig_chan = pin.DIGHR_CH1_P, awg_chans, dig_chans = pin_group.DIGHR_CH1_GROUP;

	//char wave_name[80];
	//strcpy(wave_name, ours->Source_Waveform);

	double ampl_s, src_offset;
	double msr_offset = 0.0;

	double dc_level[5] = {ours->DC_Level_1,
							ours->DC_Level_2,
							ours->DC_Level_3,
							ours->DC_Level_4,
							ours->DC_Level_5};

	double source_offset[3] = {ours->Source_Offset_1,
								ours->Source_Offset_2,
								ours->Source_Offset_3};


	//int src_filter = 4; // 1 = reconstruction (50KHz eliptical LPF)
	int src_filter = ours->Source_Filter; // 1:2:3:4

	double common_offset = 0.0; // 0V
	double maxv_m = 6.0; // 6V

	// int msr_filter = 1 = antialise (50KHz eliptical LPF), 
	int msr_filter = ours->Measure_Filter; // 1:2:3

	bool ana_bus_loop = ours->Connection_ABUS;

	if(!ana_bus_loop) // DUT connection
	{
		hw.CBITS->initialize(alias.CBITS);

		hw.relay->close(pin_group.CBITS1_4);
	}

	if (Initialize_DSP)
	{
		Initialize_DSP_Brds();
	}

	hw.dig->release_all_waveforms(dig_chans);

//	char wf_name[20] = "dighr_wf_name";
	char dig_wf_name[20] = "dighr_dc_wf_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, dig_wf_name, N_m);

	msDouble dc_lim(dig_chan);
	double value;

	// Single ended positive

	config = 1; // SE+
	awg_chans = pin.AWGHR_CH1_P;
	dig_chans = pin.DIGHR_CH1_P;

	msDouble dc_SE_Pos(dig_chan, 15);

	for(int i_dc = 0; i_dc < NUM_DC_LEVELS; i_dc++)
	{
		ampl_s = dc_level[i_dc];
		for(int i_offset = 0; i_offset < NUM_DC_OFFSETS; i_offset++)
		{
			src_offset = source_offset[i_offset];

			HR_DC_loopback_new(awg_chans, ampl_s, config, src_filter, src_offset,
							dig_chans, maxv_m, msr_filter, msr_offset, ana_bus_loop, dc_lim);

			smartDatalog(dc_lim, POWER_UNIT, 1+i_dc*3+i_offset, dig_chan, DATALOG_AVG, 1);	// Datalog

			for(int site = 1; site <= MaxSites; site++)
			{
				if(UF.Site.IsSiteActive(site))
				{
					dc_lim.get_site_pin_sample_value(site, dig_chan, 0, &value);
					dc_SE_Pos.set_site_pin_sample_value(site, dig_chan, i_dc*3+i_offset, value);
				}
			}
		}
	}

	// Balanced
	config = 3; // DIFF
	awg_chans = pin_group.AWGHR_CH1_GROUP;
	dig_chans = pin_group.DIGHR_CH1_GROUP;

	msDouble dc_DIF(dig_chan, 15);

	for(int i_dc = 0; i_dc < NUM_DC_LEVELS; i_dc++)
	{
		for(int i_offset = 0; i_offset < NUM_DC_OFFSETS; i_offset++)
		{
			ampl_s = dc_level[i_dc];
			src_offset = source_offset[i_offset];

			HR_DC_loopback_new(awg_chans, ampl_s, config, src_filter, src_offset,
							dig_chans, maxv_m, msr_filter, msr_offset, ana_bus_loop, dc_lim);

			smartDatalog(dc_lim, POWER_UNIT, 16+i_dc*3+i_offset, dig_chan, DATALOG_AVG, 1);	// Datalog

			for(int site = 1; site <= MaxSites; site++)
			{
				if(UF.Site.IsSiteActive(site))
				{
					dc_lim.get_site_pin_sample_value(site, dig_chan, 0, &value);
					dc_DIF.set_site_pin_sample_value(site, dig_chan, i_dc*3+i_offset, value);
				}
			}
		}
	}
	if(!ana_bus_loop) // DUT connection
	{
		hw.relay->open(pin_group.CBITS1_4);
	}
}
