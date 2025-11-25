//==============================================================================
// Cross_spectral.cpp (User function)
//
//	void Cross_spectral_user_init(test_function& func)
//	void Cross_spectral(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Cross_spectral.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Cross_spectral_user_init(test_function& func)
{
	Cross_spectral_params *ours;
	ours = (Cross_spectral_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
extern bool offline_mode; // Offline mode use for code correction for passing in offline
extern bool debug_mode; // Debug mode use for calculation log spectrum and other parameters
extern int subtest; // Subtest number use for plot log spectrum and other graphics
extern int sumples; // Subtest samples use for plot log spectrum and other graphics
extern double capture_delay; // 
extern double capture_holdoff; // 
extern double read_timeout; // 
extern int waveform_type;

extern double awg_delay;
extern double dig_delay;

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536
void Cross_spectral(test_function& func)
{
	// The two lines below must be the first two in the function.
	Cross_spectral_params *ours;
	ours = (Cross_spectral_params *)func.params;


	// This program cross checking the channels and boards dynamic properties of generating
	// and digitizing. For estimation of AWGHR and DIGHR boards behaviors use criteria of cross
	// spectral analyses technique implemented with usage of DSP library.


	offline_mode = ours->Offline_Mode; // Offline mode use for code correction for passing in offline
	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	waveform_type = RRECT;

	//int config = 1; // SE+
	//int config = 2; // SE-
	//int config = 3; // Config_Balanced
	int config = ours->Configuration; // 1:2:3

	int awg_chan1, dig_chan1, awg_chan2, dig_chan2, awg_chans, dig_chans;

	if(config == 1)
	{
		awg_chans = pin_group.AWGHR_POS_GROUP;
		dig_chans = pin_group.DIGHR_POS_GROUP;
		awg_chan1 = pin.AWGHR_CH1_P;
		dig_chan1 = pin.DIGHR_CH1_P;
		awg_chan2 = pin.AWGHR_CH2_P;
		dig_chan2 = pin.DIGHR_CH2_P;
	}
	else
		if(config == 2)
		{
			awg_chans = pin_group.AWGHR_NEG_GROUP;
			dig_chans = pin_group.DIGHR_NEG_GROUP;
			awg_chan1 = pin.AWGHR_CH1_N;
			dig_chan1 = pin.DIGHR_CH1_N;
			awg_chan2 = pin.AWGHR_CH2_N;
			dig_chan2 = pin.DIGHR_CH2_N;
		}
		else
			if(config == 3)
			{
				awg_chans = pin_group.AWGHR_DIFF_GROUP;
				dig_chans = pin_group.DIGHR_DIFF_GROUP;
				awg_chan1 = pin.AWGHR_CH1_P;
				dig_chan1 = pin.AWGHR_CH1_P;
				awg_chan2 = pin.AWGHR_CH2_P;
				dig_chan2 = pin.DIGHR_CH2_P;
			}
			else
			{
				UF.Common.ErrorMessage("Incorrect configuration");
				return;
			}

	double	Fs_s1 = 768000.;		// Converter Sample Rate (Fs) for AWGHR Ch1
	double	Fs_m1 = 491520.;		// Converter Sample Rate (Fs) for DIGHR Ch1
	double	Fs_s2 = 768000.;		// Converter Sample Rate (Fs) for AWGHR Ch2
	double	Fs_m2 = 491520.;		// Converter Sample Rate (Fs) for DIGHR Ch2

	double ampl_s = ours->Source_Amp;
	double common_offset  = 0.0; // 0V
	double maxv_m = 6.0; // 6V

	int src_filter; // AWGHR filter configuration
					// Short description of source filter (RECON, NOISE, NOTCH, OFF)
					// 1 = reconstruction (50KHz eliptical LPF),  
					// 2 = noise reduction (50KHz 2 pole Bessel LPF)  
					// 3 = 1KHz bandpass,  
					// 4 = off
	int msr_filter; // DIGHR low pass filter configuration
					// Short description of measure low pass filter (ANTIALIAS, NOISE, OFF)
					// 1 = antialise (50KHz eliptical LPF),  
					// 2 = noise reduction (50KHz 2 pole Bessel LPF)  
					// 3 = off
	int br_filter; // DIGHR band reject filter configuration
					// Short description of measure band reject 1 = Notch, 2 = Not Notch

	msr_filter = ours->Measure_Filter; // Msr filter Antialias
	br_filter = 2;  // No notch
	src_filter = ours->Source_Filter; // Src filter OFF (bypass)

	dig_delay = 0;
	awg_delay = 0;

	bool ana_bus_loop = ours->Connection_ABUS;

	capture_delay = 0;
	capture_holdoff = 0;
	read_timeout = 0.2;

	// Debugging parameters

	sumples = ours->samples_show; // 32000; // change SetPlotData() limitation
	if(sumples>1000) sumples = 1000;

	double freq_norm, gain_norm, corr_norm, rate_norm, delay_norm, thd_norm, sinad_norm, snr_norm, sfdr_norm;

	if(!ana_bus_loop) // DUT connection
	{
		hw.CBITS->initialize(alias.CBITS);

		hw.relay->close(pin_group.CBITS1_4);
	}

	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	int maxBoards = (maxSites == 1) ? 1: 2;
	for(int board = 1; board <= maxBoards; board++)
	{
		hw.AWGHR->initialize(2*(board-1)+100001, 0); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
		hw.DIGHR->initialize(2*(board-1)+100002, 0); // board 1: alias.DIGHR_11, board 2: alias.DIGHR_19
	}

	hw.awg->release_all_waveforms(awg_chans);
	hw.dig->release_all_waveforms(dig_chans);

	// Define new waveforms

	char wave_path[250]; // kb 20May2013

	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char patt_path[180] = "";

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);

	strcat(proj_path, dir_name);
	strcat(patt_path, proj_path);

	char source_name[80] = "source_name";

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chans, N_s, RRECT, "");

	char capture_name[80] = "capture_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, capture_name, N_m);

	int freq_bin;		// The oscillator frequency in bin (samples)

	// Load waveform Sine 6 kHz

	strcpy(source_name, ours->Source_Waveform);

	if( 0 == strcmp(source_name, "Sine_6kHz"))
	{
		freq_bin = 800;
	}
	else
	{
		UF.Common.ErrorMessage("Incorrect source name for the second subtest");
		return;
	}

	strcpy(wave_path, patt_path);
	strcat(wave_path, source_name);
	strcat(wave_path, ".awav");

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan1, wave_path);
			source_data.LoadFromFile(site, awg_chan2, wave_path);
		}
	}

	hw.awg->load_waveform(awg_chans, source_data);

	hw.awg->set_loop_mode(awg_chans, AWG_LOOP_CONTINUOUS);

	// Base test: synch

	subtest = 2; // Subtest number for plot captured data graphics

	//	Set limits

	freq_norm = 6000;
	gain_norm = 1;
	corr_norm = 1;
	rate_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	//snr_norm = 85;
	//sfdr_norm = 97;
	snr_norm = 40;
	sfdr_norm = 40;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(1, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(1, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(2, site, 1, corr_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(2, site, 1, corr_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(3, site, 1, gain_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(3, site, 1, gain_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(4, site, 1, rate_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(4, site, 1, rate_norm - 100);
		//UF.DataLog.SetSubtestLimitMaxDouble(3, site, 1, thd_norm + 4);
		//UF.DataLog.SetSubtestLimitMinActive(3, site, false);
		//UF.DataLog.SetSubtestLimitMinDouble(4, site, 1, sinad_norm - 2);
		//UF.DataLog.SetSubtestLimitMaxActive(4, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(5, site, 1, snr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(5, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(6, site, 1, sfdr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(6, site, false);
	}

	msDouble freq_base_test(dig_chan1);
	msDouble corr_base_test(dig_chan1);
	msDouble gain_base_test(dig_chan1);
	msDouble rate_base_test(dig_chan1);
	msDouble thd_base_test(dig_chan1);
	msDouble sinad_base_test(dig_chan1);
	msDouble snr_base_test(dig_chan1);
	msDouble sfdr_base_test(dig_chan1);

	rate_base_test = 0.0;

	CrossSpectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq_base_test, gain_base_test, thd_base_test, sinad_base_test, snr_base_test, sfdr_base_test, corr_base_test,
				Fs_s1, Fs_m1, Fs_s2, Fs_m2);	// awg and dig channel sample rates

	if(offline_mode)
	{
		//freq_base_test = freq_norm;
		gain_base_test = gain_norm;
		corr_base_test = corr_norm;
		rate_base_test = rate_norm;
		thd_base_test = thd_norm;
		sinad_base_test = sinad_norm;
		snr_base_test = snr_norm;
		sfdr_base_test = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_base_test, POWER_UNIT, 1, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(corr_base_test, POWER_UNIT, 2, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(gain_base_test, POWER_UNIT, 3, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(rate_base_test, POWER_UNIT, 4, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(thd_base_test, POWER_UNIT, 3, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(sinad_base_test, POWER_UNIT, 4, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(snr_base_test, POWER_UNIT, 5, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(sfdr_base_test, POWER_UNIT, 6, dig_chan1, DATALOG_AVG, 1);

	// Inaccuracy test: second channel sample rate inaccuracy

	Fs_s2 = 768000.* ours->sample_rate_inaccuracy;

	hw.awg->stop_awg();

	subtest = 8; // Subtest number for plot captured data graphics

	//	Set limits

	corr_norm = 0.2;
	gain_norm = 0.5;
	rate_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	//snr_norm = 85;
	//sfdr_norm = 97;
	snr_norm = 40;
	sfdr_norm = 40;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(7, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(7, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(8, site, 1, corr_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(8, site, 1, corr_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(9, site, 1, gain_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(9, site, 1, gain_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(10, site, 1, rate_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(10, site, 1, rate_norm - 100);
		//UF.DataLog.SetSubtestLimitMaxDouble(9, site, 1, thd_norm + 7);
		//UF.DataLog.SetSubtestLimitMinActive(9, site, false);
		//UF.DataLog.SetSubtestLimitMinDouble(10, site, 1, sinad_norm - 4);
		//UF.DataLog.SetSubtestLimitMaxActive(10, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(11, site, 1, snr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(11, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(12, site, 1, sfdr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(12, site, false);
	}

	msDouble freq_inaccuracy_test(dig_chan1);
	msDouble gain_inaccuracy_test(dig_chan1);
	msDouble corr_inaccuracy_test(dig_chan1);
	msDouble rate_inaccuracy_test(dig_chan1);
	msDouble thd_inaccuracy_test(dig_chan1);
	msDouble sinad_inaccuracy_test(dig_chan1);
	msDouble snr_inaccuracy_test(dig_chan1);
	msDouble sfdr_inaccuracy_test(dig_chan1);


	CrossSpectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq_inaccuracy_test, gain_inaccuracy_test, thd_inaccuracy_test, sinad_inaccuracy_test, snr_inaccuracy_test, sfdr_inaccuracy_test, corr_inaccuracy_test,
				Fs_s1, Fs_m1, Fs_s2, Fs_m2);	// awg and dig channel sample rates


	rate_inaccuracy_test = freq_inaccuracy_test * ((Fs_s1 - Fs_s2 )/Fs_s1);

	if(offline_mode)
	{
		//freq_rate_test = freq_norm;
		gain_inaccuracy_test = gain_norm;
		corr_inaccuracy_test = corr_norm;
		rate_inaccuracy_test = rate_norm;
		thd_inaccuracy_test = thd_norm;
		sinad_inaccuracy_test = sinad_norm;
		snr_inaccuracy_test = snr_norm;
		sfdr_inaccuracy_test = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_inaccuracy_test, POWER_UNIT, 7, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(corr_inaccuracy_test, POWER_UNIT, 8, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(gain_inaccuracy_test, POWER_UNIT, 9, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(rate_inaccuracy_test, POWER_UNIT, 10, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(thd_inaccuracy_test, POWER_UNIT, 9, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(sinad_inaccuracy_test, POWER_UNIT, 10, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(snr_inaccuracy_test, POWER_UNIT, 11, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(sfdr_inaccuracy_test, POWER_UNIT, 12, dig_chan1, DATALOG_AVG, 1);

	// Digitizer inaccuracy test: second channel sample rate inaccuracy

	Fs_s2 = 768000.;
	Fs_m2 = 491520.* ours->capture_rate_linaccuracy;

	hw.awg->stop_awg();

	subtest = 14; // Subtest number for plot captured data graphics

	//	Set limits

	corr_norm = -0.2;
	gain_norm = 0.5;
	rate_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	//snr_norm = 85;
	//sfdr_norm = 97;
	snr_norm = 40;
	sfdr_norm = 40;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(13, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(13, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(14, site, 1, corr_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(14, site, 1, corr_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(15, site, 1, gain_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(15, site, 1, gain_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(16, site, 1, rate_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(16, site, 1, rate_norm - 100);
		//UF.DataLog.SetSubtestLimitMaxDouble(15, site, 1, thd_norm + 8);
		//UF.DataLog.SetSubtestLimitMinActive(15, site, false);
		//UF.DataLog.SetSubtestLimitMinDouble(16, site, 1, sinad_norm - 5);
		//UF.DataLog.SetSubtestLimitMaxActive(16, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(17, site, 1, snr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(17, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(18, site, 1, sfdr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(18, site, false);
	}

	msDouble freq_diger_test(dig_chan1);
	msDouble gain_diger_test(dig_chan1);
	msDouble rate_diger_test(dig_chan1);
	msDouble thd_diger_test(dig_chan1);
	msDouble sinad_diger_test(dig_chan1);
	msDouble snr_diger_test(dig_chan1);
	msDouble sfdr_diger_test(dig_chan1);
	msDouble corr_diger_test(dig_chan1);

	CrossSpectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq_diger_test, gain_diger_test, thd_diger_test, sinad_diger_test, snr_diger_test, sfdr_diger_test, corr_diger_test,
				Fs_s1, Fs_m1, Fs_s2, Fs_m2);	// awg and dig channel sample rates

	rate_diger_test = freq_diger_test * ((Fs_m1 - Fs_m2)/Fs_m1);

	if(offline_mode)
	{
		//freq_dig_test = freq_norm;
		gain_diger_test = gain_norm;
		corr_diger_test = corr_norm;
		rate_diger_test = rate_norm;
		thd_diger_test = thd_norm;
		sinad_diger_test = sinad_norm;
		snr_diger_test = snr_norm;
		sfdr_diger_test = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_diger_test, POWER_UNIT, 13, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(corr_diger_test, POWER_UNIT, 14, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(gain_diger_test, POWER_UNIT, 15, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(rate_diger_test, POWER_UNIT, 16, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(thd_diger_test, POWER_UNIT, 15, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(sinad_diger_test, POWER_UNIT, 16, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(snr_diger_test, POWER_UNIT, 17, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(sfdr_diger_test, POWER_UNIT, 18, dig_chan1, DATALOG_AVG, 1);

	// Deviation test: second channel sample rate deviation

	Fs_s2 = 768000.* ours->sample_rate_deviation;
	Fs_m2 = 491520.;

	hw.awg->stop_awg();

	subtest = 20; // Subtest number for plot captured data graphics

	//	Set limits

	corr_norm = 0;
	gain_norm = 0;
	rate_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	//snr_norm = 85;
	//sfdr_norm = 97;
	snr_norm = 40;
	sfdr_norm = 40;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(19, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(19, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(20, site, 1, corr_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(20, site, 1, corr_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(21, site, 1, gain_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(21, site, 1, gain_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(22, site, 1, rate_norm + 400);
		UF.DataLog.SetSubtestLimitMinDouble(22, site, 1, rate_norm - 400);
		//UF.DataLog.SetSubtestLimitMaxDouble(21, site, 1, thd_norm + 7);
		//UF.DataLog.SetSubtestLimitMinActive(21, site, false);
		//UF.DataLog.SetSubtestLimitMinDouble(22, site, 1, sinad_norm - 4);
		//UF.DataLog.SetSubtestLimitMaxActive(22, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(23, site, 1, snr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(23, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(24, site, 1, sfdr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(24, site, false);
	}

	msDouble freq_rate_test(dig_chan1);
	msDouble gain_rate_test(dig_chan1);
	msDouble corr_rate_test(dig_chan1);
	msDouble rate_rate_test(dig_chan1);
	msDouble thd_rate_test(dig_chan1);
	msDouble sinad_rate_test(dig_chan1);
	msDouble snr_rate_test(dig_chan1);
	msDouble sfdr_rate_test(dig_chan1);

	CrossSpectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq_rate_test, gain_rate_test, thd_rate_test, sinad_rate_test, snr_rate_test, sfdr_rate_test, corr_rate_test,
				Fs_s1, Fs_m1, Fs_s2, Fs_m2);	// awg and dig channel sample rates

	rate_rate_test = freq_rate_test * ((Fs_s1 - Fs_s2)/Fs_s1);

	if(offline_mode)
	{
		//freq_rate_test = freq_norm;
		gain_rate_test = gain_norm;
		corr_rate_test = corr_norm;
		rate_rate_test = rate_norm;
		thd_rate_test = thd_norm;
		sinad_rate_test = sinad_norm;
		snr_rate_test = snr_norm;
		sfdr_rate_test = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_rate_test, POWER_UNIT, 19, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(corr_rate_test, POWER_UNIT, 20, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(gain_rate_test, POWER_UNIT, 21, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(rate_rate_test, POWER_UNIT, 22, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(thd_rate_test, POWER_UNIT, 21, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(sinad_rate_test, POWER_UNIT, 22, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(snr_rate_test, POWER_UNIT, 23, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(sfdr_rate_test, POWER_UNIT, 24, dig_chan1, DATALOG_AVG, 1);

	// Digitizer deviation test: second channel sample rate deviation

	Fs_s2 = 768000.;
	Fs_m2 = 491520.* ours->capture_rate_deviation;

	hw.awg->stop_awg();

	subtest = 26; // Subtest number for plot captured data graphics

	//	Set limits

	gain_norm = 0;
	corr_norm = 0;
	rate_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	//snr_norm = 85;
	//sfdr_norm = 97;
	snr_norm = 40;
	sfdr_norm = 40;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(25, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(25, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(26, site, 1, corr_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(26, site, 1, corr_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(27, site, 1, gain_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(27, site, 1, gain_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(28, site, 1, rate_norm + 400);
		UF.DataLog.SetSubtestLimitMinDouble(28, site, 1, rate_norm - 400);
		//UF.DataLog.SetSubtestLimitMaxDouble(27, site, 1, thd_norm + 8);
		//UF.DataLog.SetSubtestLimitMinActive(27, site, false);
		//UF.DataLog.SetSubtestLimitMinDouble(28, site, 1, sinad_norm - 5);
		//UF.DataLog.SetSubtestLimitMaxActive(28, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(29, site, 1, snr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(29, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(30, site, 1, sfdr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(30, site, false);
	}

	msDouble freq_dig_test(dig_chan1);
	msDouble gain_dig_test(dig_chan1);
	msDouble corr_dig_test(dig_chan1);
	msDouble rate_dig_test(dig_chan1);
	msDouble thd_dig_test(dig_chan1);
	msDouble sinad_dig_test(dig_chan1);
	msDouble snr_dig_test(dig_chan1);
	msDouble sfdr_dig_test(dig_chan1);

	CrossSpectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq_dig_test, gain_dig_test, thd_dig_test, sinad_dig_test, snr_dig_test, sfdr_dig_test, corr_dig_test,
				Fs_s1, Fs_m1, Fs_s2, Fs_m2);	// awg and dig channel sample rates

	rate_dig_test = freq_dig_test * ((Fs_m1 - Fs_m2)/Fs_m1);

	if(offline_mode)
	{
		//freq_dig_test = freq_norm;
		gain_dig_test = gain_norm;
		corr_dig_test = corr_norm;
		rate_dig_test = rate_norm;
		thd_dig_test = thd_norm;
		sinad_dig_test = sinad_norm;
		snr_dig_test = snr_norm;
		sfdr_dig_test = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_dig_test, POWER_UNIT, 25, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(corr_dig_test, POWER_UNIT, 26, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(gain_dig_test, POWER_UNIT, 27, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(rate_dig_test, POWER_UNIT, 28, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(thd_dig_test, POWER_UNIT, 27, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(sinad_dig_test, POWER_UNIT, 28, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(snr_dig_test, POWER_UNIT, 29, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(sfdr_dig_test, POWER_UNIT, 30, dig_chan1, DATALOG_AVG, 1);

		// Time shift test: second channel signal awg phase shift

	Fs_m2 = 491520.;
	awg_delay = ours->start_delay;
	dig_delay = 0;

	hw.awg->stop_awg();

	subtest = 32; // Subtest number for plot captured data graphics

	//	Set limits

	corr_norm = -1;
	gain_norm = 1;
	delay_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	//snr_norm = 85;
	//sfdr_norm = 97;
	snr_norm = 40;
	sfdr_norm = 40;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(31, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(31, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(32, site, 1, corr_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(32, site, 1, corr_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxActive(32, site, false); // kb 19Feb2015
		UF.DataLog.SetSubtestLimitMinActive(32, site, false); // kb 19Feb2015
		UF.DataLog.SetSubtestLimitMaxDouble(33, site, 1, gain_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(33, site, 1, gain_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(34, site, 1, rate_norm + 1);
		UF.DataLog.SetSubtestLimitMinDouble(34, site, 1, rate_norm - 1);
		//UF.DataLog.SetSubtestLimitMaxDouble(33, site, 1, thd_norm + 3);
		//UF.DataLog.SetSubtestLimitMinActive(33, site, false);
		//UF.DataLog.SetSubtestLimitMinDouble(34, site, 1, sinad_norm - 9);
		//UF.DataLog.SetSubtestLimitMaxActive(34, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(35, site, 1, snr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(35, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(36, site, 1, sfdr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(36, site, false);
	}

	msDouble freq_phase_test(dig_chan1);
	msDouble gain_phase_test(dig_chan1);
	msDouble corr_phase_test(dig_chan1);
	msDouble delay_phase_test(dig_chan1);
	msDouble thd_phase_test(dig_chan1);
	msDouble sinad_phase_test(dig_chan1);
	msDouble snr_phase_test(dig_chan1);
	msDouble sfdr_phase_test(dig_chan1);

	delay_phase_test = awg_delay * 1000.;

	CrossSpectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq_phase_test, gain_phase_test, thd_phase_test, sinad_phase_test, snr_phase_test, sfdr_phase_test, corr_phase_test,
				Fs_s1, Fs_m1, Fs_s2, Fs_m2);	// awg and dig channel sample rates

	if(offline_mode)
	{
		//freq_phase_test = freq_norm;
		gain_phase_test = gain_norm;
		corr_phase_test = corr_norm;
		delay_phase_test = delay_norm;
		thd_phase_test = thd_norm;
		sinad_phase_test = sinad_norm;
		snr_phase_test = snr_norm;
		sfdr_phase_test = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_phase_test, POWER_UNIT, 31, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(corr_phase_test, POWER_UNIT, 32, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(gain_phase_test, POWER_UNIT, 33, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(delay_phase_test, POWER_UNIT, 34, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(thd_phase_test, POWER_UNIT, 33, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(sinad_phase_test, POWER_UNIT, 34, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(snr_phase_test, POWER_UNIT, 35, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(sfdr_phase_test, POWER_UNIT, 36, dig_chan1, DATALOG_AVG, 1);

	// Time delay test: second channel signal awg phase shift

	awg_delay = 0;
	dig_delay = ours->capture_delay;

	hw.awg->stop_awg();

	subtest = 38; // Subtest number for plot captured data graphics

	//	Set limits

	corr_norm = -1;
	gain_norm = 1;
	delay_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	//snr_norm = 85;
	//sfdr_norm = 97;
	snr_norm = 40;
	sfdr_norm = 40;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(37, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(37, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(38, site, 1, corr_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(38, site, 1, corr_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxActive(38, site, false); // kb 19Feb2015
		UF.DataLog.SetSubtestLimitMinActive(38, site, false); // kb 19Feb2015
		UF.DataLog.SetSubtestLimitMaxDouble(39, site, 1, gain_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(39, site, 1, gain_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(40, site, 1, delay_norm + 1);
		UF.DataLog.SetSubtestLimitMinDouble(40, site, 1, delay_norm - 1);
		//UF.DataLog.SetSubtestLimitMaxDouble(39, site, 1, thd_norm + 8);
		//UF.DataLog.SetSubtestLimitMinActive(39, site, false);
		//UF.DataLog.SetSubtestLimitMinDouble(40, site, 1, sinad_norm - 5);
		//UF.DataLog.SetSubtestLimitMaxActive(40, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(41, site, 1, snr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(41, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(42, site, 1, sfdr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(42, site, false);
	}

	msDouble freq_delay_test(dig_chan1);
	msDouble gain_delay_test(dig_chan1);
	msDouble corr_delay_test(dig_chan1);
	msDouble delay_delay_test(dig_chan1);
	msDouble thd_delay_test(dig_chan1);
	msDouble sinad_delay_test(dig_chan1);
	msDouble snr_delay_test(dig_chan1);
	msDouble sfdr_delay_test(dig_chan1);

	delay_delay_test = dig_delay * 1000.;

	CrossSpectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq_delay_test, gain_delay_test, thd_delay_test, sinad_delay_test, snr_delay_test, sfdr_delay_test, corr_delay_test,
				Fs_s1, Fs_m1, Fs_s2, Fs_m2);	// awg and dig channel sample rates

	if(offline_mode)
	{
		//freq_delay_test = freq_norm;
		gain_delay_test = gain_norm;
		corr_delay_test = corr_norm;
		delay_delay_test = delay_norm;
		thd_delay_test = thd_norm;
		sinad_delay_test = sinad_norm;
		snr_delay_test = snr_norm;
		sfdr_delay_test = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_delay_test, POWER_UNIT, 37, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(corr_delay_test, POWER_UNIT, 38, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(gain_delay_test, POWER_UNIT, 39, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(delay_delay_test, POWER_UNIT, 40, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(thd_delay_test, POWER_UNIT, 39, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(sinad_delay_test, POWER_UNIT, 40, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(snr_delay_test, POWER_UNIT, 41, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(sfdr_delay_test, POWER_UNIT, 42, dig_chan1, DATALOG_AVG, 1);

	// Markers test: 

	int ddp_chans;

	if(config == 1)
	{
		dig_chans = pin_group.DIGHR_CH2_1M1;
		dig_chan1 = pin.DIGHR_CH2_P;
		ddp_chans = pin_group.DDP_M1;

	}
	else
		if(config == 2)
		{
			dig_chans = pin_group.DIGHR_CH2_1M2;
			dig_chan1 = pin.DIGHR_CH2_P;
			ddp_chans = pin_group.DDP_M2;
		}
		else
			if(config == 3)
			{
				dig_chans = pin_group.DIGHR_ALL_GROUP;
				dig_chan1 = pin.AWGHR_CH1_P;
				dig_chan2 = pin.DIGHR_CH2_P;
				ddp_chans = pin_group.DDP_CH1_MARKERS;
			}
			else
			{
				UF.Common.ErrorMessage("Incorrect configuration");
				return;
			}


	awg_delay = ours->start_delay;
	dig_delay = ours->capture_delay;

	// Time delay test: second channel signal awg phase shift

	awg_delay = 0;
	dig_delay = ours->capture_delay;

	hw.awg->stop_awg();

	subtest = 44; // Subtest number for plot captured data graphics

	//	Set limits

	corr_norm = 0.0;
	gain_norm = 0.2;
	delay_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	//snr_norm = 85;
	//sfdr_norm = 97;
	snr_norm = 40;
	sfdr_norm = 40;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(43, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(43, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(44, site, 1, corr_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(44, site, 1, corr_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxActive(44, site, false); // kb 19Feb2015
		UF.DataLog.SetSubtestLimitMinActive(44, site, false); // kb 19Feb2015
		UF.DataLog.SetSubtestLimitMaxDouble(45, site, 1, gain_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(45, site, 1, gain_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(46, site, 1, delay_norm + 1);
		UF.DataLog.SetSubtestLimitMinDouble(46, site, 1, delay_norm - 1);
		//UF.DataLog.SetSubtestLimitMaxDouble(45, site, 1, thd_norm + 8);
		//UF.DataLog.SetSubtestLimitMinActive(45, site, false);
		//UF.DataLog.SetSubtestLimitMinDouble(46, site, 1, sinad_norm - 5);
		//UF.DataLog.SetSubtestLimitMaxActive(46, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(47, site, 1, snr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(47, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(48, site, 1, sfdr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(48, site, false);
	}

	msDouble freq_mark1_test(dig_chan1);
	msDouble gain_mark1_test(dig_chan1);
	msDouble corr_mark1_test(dig_chan1);
	msDouble delay_mark1_test(dig_chan1);
	msDouble thd_mark1_test(dig_chan1);
	msDouble sinad_mark1_test(dig_chan1);
	msDouble snr_mark1_test(dig_chan1);
	msDouble sfdr_mark1_test(dig_chan1);

	delay_mark1_test = 0.;

	hw.ddp->connect(ddp_chans);

	UF.Timer.Delay(0.01);

	CrossMarkers(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ddp_chans, ana_bus_loop,
				freq_mark1_test, gain_mark1_test, thd_mark1_test, sinad_mark1_test, snr_mark1_test, sfdr_mark1_test, corr_mark1_test,
				Fs_s1, Fs_m1, Fs_s2, Fs_m2);	// awg and dig channel sample rates

	hw.ddp->disconnect(ddp_chans);

	if(offline_mode)
	{
		//freq_delay_test = freq_norm;
		gain_mark1_test = gain_norm;
		corr_mark1_test = corr_norm;
		delay_mark1_test = delay_norm;
		thd_mark1_test = thd_norm;
		sinad_mark1_test = sinad_norm;
		snr_mark1_test = snr_norm;
		sfdr_mark1_test = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_mark1_test, POWER_UNIT, 43, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(corr_mark1_test, POWER_UNIT, 44, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(gain_mark1_test, POWER_UNIT, 45, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(delay_mark1_test, POWER_UNIT, 46, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(thd_mark1_test, POWER_UNIT, 45, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(sinad_mark1_test, POWER_UNIT, 46, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(snr_mark1_test, POWER_UNIT, 47, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(sfdr_mark1_test, POWER_UNIT, 48, dig_chan1, DATALOG_AVG, 1);

	// Time delay test: second channel signal awg phase shift

	awg_delay = 0;
	dig_delay = 0;

	dig_chans = pin_group.DIGHR_CH2_1M2;
	dig_chan1 = pin.DIGHR_CH2_P;
	ddp_chans = pin_group.DDP_M2;

	hw.awg->stop_awg();

	subtest = 50; // Subtest number for plot captured data graphics

	//	Set limits

	corr_norm = 0.0;
	gain_norm = 0.2;
	delay_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	//snr_norm = 85;
	//sfdr_norm = 97;
	snr_norm = 40;
	sfdr_norm = 40;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(49, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(49, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(50, site, 1, corr_norm + 0.4);
		UF.DataLog.SetSubtestLimitMinDouble(50, site, 1, corr_norm - 0.4);
		UF.DataLog.SetSubtestLimitMaxActive(50, site, false); // kb 19Feb2015
		UF.DataLog.SetSubtestLimitMinActive(50, site, false); // kb 19Feb2015
		UF.DataLog.SetSubtestLimitMaxDouble(51, site, 1, gain_norm + 0.2);
		UF.DataLog.SetSubtestLimitMinDouble(51, site, 1, gain_norm - 0.2);
		UF.DataLog.SetSubtestLimitMaxDouble(52, site, 1, delay_norm + 1);
		UF.DataLog.SetSubtestLimitMinDouble(52, site, 1, delay_norm - 1);
		//UF.DataLog.SetSubtestLimitMaxDouble(51, site, 1, thd_norm + 8);
		//UF.DataLog.SetSubtestLimitMinActive(51, site, false);
		//UF.DataLog.SetSubtestLimitMinDouble(52, site, 1, sinad_norm - 5);
		//UF.DataLog.SetSubtestLimitMaxActive(52, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(53, site, 1, snr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(53, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(54, site, 1, sfdr_norm - 1);
		UF.DataLog.SetSubtestLimitMaxActive(54, site, false);
	}

	msDouble freq_mark2_test(dig_chan1);
	msDouble gain_mark2_test(dig_chan1);
	msDouble corr_mark2_test(dig_chan1);
	msDouble delay_mark2_test(dig_chan1);
	msDouble thd_mark2_test(dig_chan1);
	msDouble sinad_mark2_test(dig_chan1);
	msDouble snr_mark2_test(dig_chan1);
	msDouble sfdr_mark2_test(dig_chan1);

	delay_mark1_test = 0.;

	hw.ddp->connect(ddp_chans);

	UF.Timer.Delay(0.01);

	CrossMarkers(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ddp_chans, ana_bus_loop,
				freq_mark2_test, gain_mark2_test, thd_mark2_test, sinad_mark2_test, snr_mark2_test, sfdr_mark2_test, corr_mark2_test,
				Fs_s1, Fs_m1, Fs_s2, Fs_m2);	// awg and dig channel sample rates

	hw.ddp->disconnect(ddp_chans);

	if(offline_mode)
	{
		//freq_delay_test = freq_norm;
		gain_mark2_test = gain_norm;
		corr_mark2_test = corr_norm;
		delay_mark2_test = delay_norm;
		thd_mark2_test = thd_norm;
		sinad_mark2_test = sinad_norm;
		snr_mark2_test = snr_norm;
		sfdr_mark2_test = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_mark2_test, POWER_UNIT, 49, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(corr_mark2_test, POWER_UNIT, 50, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(gain_mark2_test, POWER_UNIT, 51, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(delay_mark2_test, POWER_UNIT, 52, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(thd_mark2_test, POWER_UNIT, 51, dig_chan1, DATALOG_AVG, 1);
	//smartDatalog(sinad_mark2_test, POWER_UNIT, 52, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(snr_mark2_test, POWER_UNIT, 53, dig_chan1, DATALOG_AVG, 1);
	smartDatalog(sfdr_mark2_test, POWER_UNIT, 54, dig_chan1, DATALOG_AVG, 1);

	if(!ana_bus_loop) // DUT disconnection
	{
		hw.relay->open(pin_group.CBITS1_4);
	}
}
