//==============================================================================
// AWG_DIG_Timeout.cpp (User function)
//
//	void AWG_DIG_Timeout_user_init(test_function& func)
//	void AWG_DIG_Timeout(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWG_DIG_Timeout.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWG_DIG_Timeout_user_init(test_function& func)
{
	AWG_DIG_Timeout_params *ours;
	ours = (AWG_DIG_Timeout_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
extern bool debug_mode; // Debug mode use for calculation log spectrum and other parameters
extern int subtest; // Subtest number use for plot log spectrum and other graphics
extern int sumples; // Subtest samples use for plot log spectrum and other graphics

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

void AWG_DIG_Timeout(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWG_DIG_Timeout_params *ours;
	ours = (AWG_DIG_Timeout_params *)func.params;

	int awg_chan = pin.AWGHR_CH1_P;
	int dig_chan = pin.DIGHR_CH1_P;

	double maxv_m = 6;

	msDouble awg_sw_timeout(awg_chan);
	msDouble dig_sw_timeout(dig_chan);
	msDouble awg_trig_timeout(awg_chan);
	msDouble dig_trig_timeout(dig_chan);
	msDouble awg_clk_timeout(awg_chan);
	msDouble dig_clk_timeout(dig_chan);

	char wave_name[80];
	strcpy(wave_name, ours->Source_Waveform);

	double ampl_s = ours->Source_Amp;

	int src_filter = ours->Source_Filter; // 1:2:3:4

	double common_offset;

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

	hw.dig->release_all_waveforms(dig_chan);

	// Load waveform

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chan, N_s, RRECT, wave_name);

	char wave_path[30];
	strcpy(wave_path, wave_name);
	strcat(wave_path, ".awav");

	int activeSites = 0;
	for(int site = 1; site <= MaxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan, wave_path);
			activeSites ++ ;
		}
	}
	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, 1);

	char wf_name[20] = "dighr_wf_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chan, wf_name, N_m);

	common_offset  = 0.0; // 0V
	maxv_m = 6.0; // 6V

	HR_timeout_test(awg_chan, ampl_s, dig_chan, maxv_m,
					awg_sw_timeout, dig_sw_timeout,
					awg_trig_timeout, dig_trig_timeout,
					awg_clk_timeout, dig_clk_timeout);

	// Datalog

	smartDatalog(awg_sw_timeout, POWER_UNIT, 1, awg_chan, DATALOG_AVG, 1);
	smartDatalog(dig_sw_timeout, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);


}
