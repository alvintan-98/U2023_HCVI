//==============================================================================
// DIGHR_DC_Option.cpp (User function)
//
//	void DIGHR_DC_Option_user_init(test_function& func)
//	void DIGHR_DC_Option(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DIGHR_DC_Option.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DIGHR_DC_Option_user_init(test_function& func)
{
	DIGHR_DC_Option_params *ours;
	ours = (DIGHR_DC_Option_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
extern bool debug_mode; // Debug mode use for calculation log spectrum and other parameters

void DIGHR_DC_Option(test_function& func)
{
	// The two lines below must be the first two in the function.
	DIGHR_DC_Option_params *ours;
	ours = (DIGHR_DC_Option_params *)func.params;

	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	UINT16 config; // 1:2:3
	int dig_chan = pin.DIGHR_CH1_P, awg_chans, dig_chans;

	double ampl_s, src_offset = 0;
	double msr_offset;

	double dc_level[5] = {ours->DC_Level_1,
							ours->DC_Level_2,
							ours->DC_Level_3,
							ours->DC_Level_4,
							ours->DC_Level_5};

	double measure_offset[3] = {ours->Measure_Offset_1,
								ours->Measure_Offset_2,
								ours->Measure_Offset_3};


	//int src_filter = 4; // 1 = reconstruction (50KHz eliptical LPF)
	int src_filter = ours->Source_Filter; // 1:2:3:4

	double common_offset = 0.0; // 0V
	double maxv_m = 6.0; // 6V

	// int msr_filter = 1 = antialise (50KHz eliptical LPF), 
	int msr_filter = ours->Measure_Filter; // 1:2:3

	bool ana_bus_loop = ours->Connection_ABUS;

	msDouble dc_lim(dig_chan);
	double value;

	// Single ended positive

	config = 1; // SE+
	awg_chans = pin.AWGHR_CH1_P;
	dig_chans = pin.DIGHR_CH1_P;

	msDouble dc_SE_Pos(dig_chan, 15);

	for(int i_dc = 0; i_dc < 5; i_dc++)
	{
		ampl_s = dc_level[i_dc];
		for(int i_offset = 0; i_offset < 3; i_offset++)
		{
			msr_offset = measure_offset[i_offset];

//			HR_DC_loopback(awg_chans, ampl_s, config, src_filter, src_offset,
//							dig_chans, maxv_m, msr_filter, msr_offset, ana_bus_loop, dc_lim);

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
	config = 3; // DIF
	awg_chans = pin_group.AWGHR_CH1_GROUP;
	dig_chans = pin_group.DIGHR_CH1_GROUP;

	msDouble dc_DIF(dig_chan, 15);

	for(int i_dc = 0; i_dc < 5; i_dc++)
	{
		for(int i_offset = 0; i_offset < 3; i_offset++)
		{
			ampl_s = dc_level[i_dc];
			msr_offset = measure_offset[i_offset];

//			HR_DC_loopback(awg_chans, ampl_s, config, src_filter, src_offset,
//							dig_chans, maxv_m, msr_filter, msr_offset, ana_bus_loop, dc_lim);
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
}
