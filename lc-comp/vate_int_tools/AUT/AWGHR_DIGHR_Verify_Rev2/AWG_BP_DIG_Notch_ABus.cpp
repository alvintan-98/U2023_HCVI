//==============================================================================
// AWG_BP_DIG_Notch_ABus.cpp (User function)
//
//	void AWG_BP_DIG_Notch_ABus_user_init(test_function& func)
//	void AWG_BP_DIG_Notch_ABus(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWG_BP_DIG_Notch_ABus.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWG_BP_DIG_Notch_ABus_user_init(test_function& func)
{
	AWG_BP_DIG_Notch_ABus_params *ours;
	ours = (AWG_BP_DIG_Notch_ABus_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
extern bool debug_mode; // Debug mode use for calculation log spectrum and other parameters
extern int subtest; // Subtest number use for plot log spectrum and other graphics
extern int sumples; // Subtest samples use for plot log spectrum and other graphics

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

void AWG_BP_DIG_Notch_ABus(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWG_BP_DIG_Notch_ABus_params *ours;
	ours = (AWG_BP_DIG_Notch_ABus_params *)func.params;

	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	int config = ours->Configuration; // 1:2:3
										// SE+
										// SE-
										// Config_Balanced

	int awg_chan, dig_chan, awg_chans, dig_chans;

	if(config == 1)
	{
		awg_chans = pin.AWGHR_CH1_P;
		dig_chans = pin.DIGHR_CH1_P;
		awg_chan = awg_chans;
		dig_chan = dig_chans;
	}
	else
		if(config == 2)
		{
			awg_chans = pin.AWGHR_CH1_N;
			dig_chans = pin.DIGHR_CH1_N;
			awg_chan = awg_chans;
			dig_chan = dig_chans;
		}
		else
			if(config == 3)
			{
				awg_chans = pin_group.AWGHR_CH1_GROUP;
				dig_chans = pin_group.DIGHR_CH1_GROUP;
				awg_chan = pin.AWGHR_CH1_P;
				dig_chan = pin.DIGHR_CH1_P;
			}
			else
			{
				UF.Common.ErrorMessage("Incorrect configuration");
			}

	char wave_name[80];
	strcpy(wave_name, ours->Source_Waveform);
	char ancil_name[80];
	strcpy(ancil_name, ours->Ancillary_Waveform);

	double ampl_Vp  = ours->Source_Amp;
	double ampl_Vpp = ampl_Vp * 2.0;

	int src_filter = ours->Source_Filter; // 1:2:3:4

	double common_offset;

	double maxv_m;
	int msr_filter = ours->Measure_Filter; // 1:2:3;

	bool ana_bus_loop = ours->Connection_ABUS;

	sumples = 1000; // 32000; // change SetPlotData() limitation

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

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	char wf_name[20] = "dighr_wf_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, wf_name, N_m);

	common_offset  = 0.0; // 0V
	maxv_m = 6.0; // 6V

	// 1kHz
	// Subtests 1-6

	subtest = 2;

	msDouble freq_1kHz(dig_chan);
	msDouble gain_1kHz(dig_chan);
	msDouble thd_1kHz(dig_chan);
	msDouble sinad_1kHz(dig_chan);
	msDouble snr_1kHz(dig_chan);
	msDouble sfdr_1kHz(dig_chan);

	HR_loopback_eval_new(config, awg_chans, ampl_Vp, common_offset, src_filter, wave_name, 133,
							config, dig_chans, maxv_m, common_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_1kHz, gain_1kHz, thd_1kHz, sinad_1kHz, snr_1kHz, sfdr_1kHz);


	// Subtests 7-12

	subtest = 8;

	msDouble freq_2pass(dig_chan);
	msDouble gain_2pass(dig_chan);
	msDouble thd_2pass(dig_chan);
	msDouble sinad_2pass(dig_chan);
	msDouble snr_2pass(dig_chan);
	msDouble sfdr_2pass(dig_chan);
	msDouble notch_gain(dig_chan);

	bool two_pass = true;					// Notch
	char Pat_Name[64] = {"Test_Pattern"};
	char Pat_Label[64] = {"Start"};
	bool A_weighted = false;
	bool ext_clk = false;

	HR_1KHz_2Pass_loopback_new(awg_chans, ampl_Vp, config, src_filter, common_offset, wave_name,
							dig_chans, maxv_m, msr_filter, two_pass, notch_gain,				// Notch
							Pat_Name, Pat_Label, A_weighted, ana_bus_loop, ext_clk,
							freq_2pass, gain_2pass, thd_2pass, sinad_2pass, snr_2pass, sfdr_2pass);
	// _45kHz

	// Load waveform

	strcpy(wave_path, ancil_name);
	strcat(wave_path, ".awav");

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

	// Subtests 13-18
	src_filter = 1;	// Set Source filter to reconstruction
	subtest = 14;

	msDouble freq_45kHz(dig_chan);
	msDouble gain_45kHz(dig_chan);
	msDouble thd_45kHz(dig_chan);
	msDouble sinad_45kHz(dig_chan);
	msDouble snr_45kHz(dig_chan);
	msDouble sfdr_45kHz(dig_chan);

	HR_loopback_eval_new(config, awg_chans, ampl_Vp, common_offset, src_filter, ancil_name, 6000,
							config, dig_chans, maxv_m, common_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_45kHz, gain_45kHz, thd_45kHz, sinad_45kHz, snr_45kHz, sfdr_45kHz);
	// Datalog

	smartDatalog(freq_1kHz, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_1kHz, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_1kHz, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_1kHz, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_1kHz, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_1kHz, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);

	smartDatalog(freq_2pass, POWER_UNIT, 7, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_2pass, POWER_UNIT, 8, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_2pass, POWER_UNIT, 9, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_2pass, POWER_UNIT, 10, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_2pass, POWER_UNIT, 11, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_2pass, POWER_UNIT, 12, dig_chan, DATALOG_AVG, 1);

	smartDatalog(freq_45kHz, POWER_UNIT, 13, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_45kHz, POWER_UNIT, 14, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_45kHz, POWER_UNIT, 15, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_45kHz, POWER_UNIT, 16, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_45kHz, POWER_UNIT, 17, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_45kHz, POWER_UNIT, 18, dig_chan, DATALOG_AVG, 1);

	smartDatalog(notch_gain, POWER_UNIT, 19, dig_chan, DATALOG_AVG, 1);

	if(!ana_bus_loop) // DUT connection
	{
		hw.relay->open(pin_group.CBITS1_4);
	}
}
