//==============================================================================
// AWG_DIG_AC_Amp.cpp (User function)
//
//	void AWG_DIG_AC_Amp_user_init(test_function& func)
//	void AWG_DIG_AC_Amp(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWG_DIG_AC_Amp.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWG_DIG_AC_Amp_user_init(test_function& func)
{
	AWG_DIG_AC_Amp_params *ours;
	ours = (AWG_DIG_AC_Amp_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************


void AWG_DIG_AC_Amp(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWG_DIG_AC_Amp_params *ours;
	ours = (AWG_DIG_AC_Amp_params *)func.params;

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

	extern bool debug_mode; // Debug mode use for calculation log spectrum and other parameters
	extern int subtest; // Subtest number use for plot log spectrum and other graphics
	extern int sumples; // Subtest samples use for plot log spectrum and other graphics

	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	int config = ours->Configuration; // 1:SE+; 2:SE-; 3:Config_Balanced

	int awg_chan, dig_chan, awg_chans, dig_chans;
	int TNum = 1;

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

	double ampl_Vp = ours->Source_Amp;

	int src_filter = ours->Source_Filter; // 1:2:3:1KHz bandpass; 4:Bypass (Off)
	double src_offset;

	double maxv_m;
	int msr_filter;
	double msr_offset;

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

    UINT32	M_bin = 133;			// Fundamental frequency bin 
    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, wf_name, N_m);

	// Filters_Antialias_1KHz

	src_offset  = 1.0; // 
	msr_filter = 1; // Msr_filter_Antialias
	msr_offset  = 0.0; //
	maxv_m = ampl_Vp + abs(src_offset) + abs(msr_offset); // 6V

	msDouble freq_antialias(dig_chan);
	msDouble gain_antialias(dig_chan);
	msDouble thd_antialias(dig_chan);
	msDouble sinad_antialias(dig_chan);
	msDouble snr_antialias(dig_chan);
	msDouble sfdr_antialias(dig_chan);
	msDouble offset_antialias(dig_chan);

	HR_loopback_eval_J(config, awg_chans, ampl_Vp, src_offset, src_filter, wave_name,
							config, dig_chans, M_bin, maxv_m, msr_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
		freq_antialias, gain_antialias, thd_antialias, sinad_antialias, snr_antialias, sfdr_antialias, offset_antialias);

//	hw.awg->stop_awg(awg_chans);

	// Filters_NR_1KHz

	src_offset  = -1.0; // 
	msr_filter = 2; // Msr_filter_NR (noise reduction)
	msr_offset  = 1.0; // 
	maxv_m = ampl_Vp + abs(src_offset) + abs(msr_offset); // 6V

	msDouble freq_NR(dig_chan);
	msDouble gain_NR(dig_chan);
	msDouble thd_NR(dig_chan);
	msDouble sinad_NR(dig_chan);
	msDouble snr_NR(dig_chan);
	msDouble sfdr_NR(dig_chan);
	msDouble offset_NR(dig_chan);

	HR_loopback_eval_J(config, awg_chans, ampl_Vp, src_offset, src_filter, wave_name,
							config, dig_chans, M_bin, maxv_m, msr_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_NR, gain_NR, thd_NR, sinad_NR, snr_NR, sfdr_NR, offset_NR);

	// Filters_OFF_1KHz
	src_offset  = -1.0; // 0V
	msr_filter = 3; // Msr_filter_Off
	msr_offset  = 2.0; // 
	maxv_m = ampl_Vp + abs(src_offset) + abs(msr_offset); // 6V

	msDouble freq_OFF(dig_chan);
	msDouble gain_OFF(dig_chan);
	msDouble thd_OFF(dig_chan);
	msDouble sinad_OFF(dig_chan);
	msDouble snr_OFF(dig_chan);
	msDouble sfdr_OFF(dig_chan);
	msDouble offset_OFF(dig_chan);

	HR_loopback_eval_J(config, awg_chans, ampl_Vp, src_offset, src_filter, wave_name,
							config, dig_chans, M_bin, maxv_m, msr_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_OFF, gain_OFF, thd_OFF, sinad_OFF, snr_OFF, sfdr_OFF, offset_OFF);
	
	// Differential Filters_OFF_1KHz

	config = 3;
	awg_chans = pin_group.AWGHR_CH1_GROUP;
	dig_chans = pin_group.DIGHR_CH1_GROUP;
	awg_chan = pin.AWGHR_CH1_P;
	dig_chan = pin.DIGHR_CH1_P;

	src_offset  = 2.0; // 0V
	msr_filter = 3; // Msr_filter_Off
	msr_offset  = 0.0; // 
	maxv_m = ampl_Vp + abs(src_offset) + abs(msr_offset); // 6V

	msDouble freq_Diff(dig_chan);
	msDouble gain_Diff(dig_chan);
	msDouble thd_Diff(dig_chan);
	msDouble sinad_Diff(dig_chan);
	msDouble snr_Diff(dig_chan);
	msDouble sfdr_Diff(dig_chan);
	msDouble offset_Diff(dig_chan);

	HR_loopback_eval_J(config, awg_chans, ampl_Vp, src_offset, src_filter, wave_name,
							config, dig_chans, M_bin, maxv_m, msr_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_Diff, gain_Diff, thd_Diff, sinad_Diff, snr_Diff, sfdr_Diff, offset_Diff);

	// Datalog
	smartDatalog(freq_antialias, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_antialias, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(offset_antialias, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_antialias, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_antialias, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_antialias, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_antialias, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);

	smartDatalog(freq_NR, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_NR, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(offset_NR, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_NR, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_NR, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_NR, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_NR, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);

	smartDatalog(freq_OFF, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_OFF, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(offset_OFF, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_OFF, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_OFF, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_OFF, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_OFF, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);

	smartDatalog(freq_Diff, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_Diff, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(offset_Diff, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_Diff, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_Diff, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_Diff, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_Diff, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);

	if(!ana_bus_loop) // DUT connection
	{
		hw.relay->open(pin_group.CBITS1_4);
	}

}
