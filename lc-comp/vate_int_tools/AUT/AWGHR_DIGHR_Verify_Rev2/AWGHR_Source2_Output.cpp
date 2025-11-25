//==============================================================================
// AWGHR_Source2_Output.cpp (User function)
//
//	void AWGHR_Source2_Output_user_init(test_function& func)
//	void AWGHR_Source2_Output(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWGHR_Source2_Output.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWGHR_Source2_Output_user_init(test_function& func)
{
	AWGHR_Source2_Output_params *ours;
	ours = (AWGHR_Source2_Output_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void AWGHR_Source2_Output(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWGHR_Source2_Output_params *ours;
	ours = (AWGHR_Source2_Output_params *)func.params;

bool debug_mode; // Debug mode use for calculation log spectrum and other parameters
//int subtest; // Subtest number use for plot log spectrum and other graphics
int sumples; // Subtest samples use for plot log spectrum and other graphics

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	int config; // 1:2:3
				// 1 - SE+ 
				// 2 - SE-
				// 3 - Config_Balanced
	int	awg_chan = pin.AWGHR_CH2_P,
		dig_chan = pin.DIGHR_CH2_P,
		awg_chans = pin_group.AWGHR_CH2_GROUP,
		dig_chans = pin_group.DIGHR_CH2_GROUP;

	char wave_name[80];
	strcpy(wave_name, ours->Source_Waveform);

	double ampl_s = ours->Source_Amp;
	//ampl_s = 5.0; // 5V

	//int src_filter = 4; // 1 = reconstruction (50KHz eliptical LPF)
	int src_filter = ours->Source_Filter; // 1:2:3:4

	double common_offset = 0.0; // 0V
	double maxv_m = 6.0; // 6V

	// int msr_filter = 1 = antialise (50KHz eliptical LPF), 
	int msr_filter = ours->Measure_Filter; // 1:2:3

	bool ana_bus_loop = ours->Connection_ABUS;

	sumples = 1000; // 32000; // change SetPlotData() limitation

	if(!ana_bus_loop) // DUT connection
	{
		hw.CBITS->initialize(alias.CBITS);
		hw.relay->close(pin_group.CBITS1_4);
		//hw.relay->close(pin.CBIT2);
	}

	if (Initialize_DSP)
	{
		Initialize_DSP_Brds();
	}

	hw.dig->release_all_waveforms(dig_chans);

	// Load waveform

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chan, N_s, RRECT, wave_name);

	char wave_path[30];
//	strcpy(wave_path, ours->Source_WF);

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

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);
//	hw.awg->set_loop_mode(awg_chan, 2);

	char wf_name[20] = "dighr_wf_name";
    UINT32	M_bin = 133;			// Fundamental frequency bin 
    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, wf_name, N_m);

	// Single ended positive

	config = 1; // SE+
	awg_chans = pin.AWGHR_CH2_P;
	dig_chans = pin.DIGHR_CH2_P;

//	config = 3; // Balanced
//	awg_chans = pin_group.AWGHR_CH1_GROUP;
//	dig_chans = pin_group.DIGHR_CH1_GROUP;
//	awg_chan = awg_chans;
//	dig_chan = dig_chans;
	awg_chan = pin.AWGHR_CH2_P;
	dig_chan = pin.DIGHR_CH2_P;

	msDouble freq_SE_Pos(dig_chan);
	msDouble gain_SE_Pos(dig_chan);
	msDouble thd_SE_Pos(dig_chan);
	msDouble sinad_SE_Pos(dig_chan);
	msDouble snr_SE_Pos(dig_chan);
	msDouble sfdr_SE_Pos(dig_chan);
	msDouble offset_Pos(dig_chan);

	HR_loopback_eval_J(config, awg_chans, ampl_s, common_offset, src_filter, wave_name,
							config, dig_chans, M_bin, maxv_m, common_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_SE_Pos, gain_SE_Pos, thd_SE_Pos, sinad_SE_Pos, snr_SE_Pos, sfdr_SE_Pos, offset_Pos);

	// Datalog

	smartDatalog(freq_SE_Pos, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_SE_Pos, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_SE_Pos, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_SE_Pos, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_SE_Pos, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_SE_Pos, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);

	// Single ended negative

	config = 2; // SE-
	awg_chans = pin.AWGHR_CH2_N;
	dig_chans = pin.DIGHR_CH2_N;
	awg_chan = awg_chans;
	dig_chan = dig_chans;

	msDouble freq_SE_Neg(dig_chan);
	msDouble gain_SE_Neg(dig_chan);
	msDouble thd_SE_Neg(dig_chan);
	msDouble sinad_SE_Neg(dig_chan);
	msDouble snr_SE_Neg(dig_chan);
	msDouble sfdr_SE_Neg(dig_chan);
	msDouble offset_Neg(dig_chan);

	HR_loopback_eval_J(config, awg_chans, ampl_s, common_offset, src_filter, wave_name,
							config, dig_chans, M_bin, maxv_m, common_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_SE_Neg, gain_SE_Neg, thd_SE_Neg, sinad_SE_Neg, snr_SE_Neg, sfdr_SE_Neg, offset_Neg);

	// Datalog

	smartDatalog(freq_SE_Neg, POWER_UNIT, 7, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_SE_Neg, POWER_UNIT, 8, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_SE_Neg, POWER_UNIT, 9, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_SE_Neg, POWER_UNIT, 10, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_SE_Neg, POWER_UNIT, 11, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_SE_Neg, POWER_UNIT, 12, dig_chan, DATALOG_AVG, 1);

	if(!ana_bus_loop) // DUT connection
	{
		hw.relay->open(pin_group.CBITS1_4);
	}


}
