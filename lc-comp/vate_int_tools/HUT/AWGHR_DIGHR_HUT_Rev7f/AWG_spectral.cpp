//==============================================================================
// AWG_spectral.cpp (User function)
//
//	void AWG_spectral_user_init(test_function& func)
//	void AWG_spectral(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWG_spectral.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWG_spectral_user_init(test_function& func)
{
	AWG_spectral_params *ours;
	ours = (AWG_spectral_params *)func.params;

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

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

void AWG_spectral(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWG_spectral_params *ours;
	ours = (AWG_spectral_params *)func.params;

	offline_mode = ours->Offline_Mode; // Offline mode use for code correction for passing in offline
	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	waveform_type = POLAR;

	//int config = 1; // SE+
	//int config = 2; // SE-
	//int config = 3; // Config_Balanced
	int config = ours->Configuration; // 1:2:3

	int awg_chan, dig_chan, awg_chans, dig_chans;

	if(config == 1)
	{
		awg_chans = pin.AWGHR_CH1_P;
		dig_chans = pin.DIGHR_CH1_P;
		awg_chan = awg_chans;
		dig_chan = dig_chans;
		hw.dig->select_capture_type(dig_chans, DIG_CT_VOLTAGE);
	}
	else
		if(config == 2)
		{
			awg_chans = pin.AWGHR_CH1_N;
			dig_chans = pin.DIGHR_CH1_N;
			awg_chan = awg_chans;
			dig_chan = dig_chans;
			hw.dig->select_capture_type(dig_chans, DIG_CT_VOLTAGE);
		}
		else
			if(config == 3)
			{
				awg_chans = pin_group.AWGHR_CH1_GROUP;
				dig_chans = pin_group.DIGHR_CH1_GROUP;
				awg_chan = pin.AWGHR_CH1_P;
				dig_chan = pin.DIGHR_CH1_P;
				hw.dig->select_capture_type(pin.DIGHR_CH1_P, pin.DIGHR_CH1_N, DIG_CT_VOLTAGE_DIFF);
			}
			else
			{
				UF.Common.ErrorMessage("Incorrect configuration");
				return;
			}

	double ampl_s = ours->Source_Amp;
	double common_offset  = 0.0; // 0V
	double maxv_m = 6.0; // 6V
	int msr_filter = 1; // Msr_filter_Antialias
	int src_filter; // AWGHR filter configuration

	bool ana_bus_loop = ours->Connection_ABUS;

	capture_delay = ours->capture_delay;
	capture_holdoff = ours->capture_holdoff;
	read_timeout = ours->read_timeout;

	// Debugging parameters

	sumples = 1000; // 32000; // change SetPlotData() limitation
	double freq_norm, gain_norm, thd_norm, sinad_norm, snr_norm, sfdr_norm;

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
	msWaveForm source_data(awg_chan, N_s, RRECT, "");

	char capture_name[80] = "capture_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, capture_name, N_m);

	if(config == 3)
	{
		hw.dig->select_capture_type(pin.DIGHR_CH1_P, pin.DIGHR_CH1_N, capture_name, DIG_CT_VOLTAGE_DIFF);
	}
	else
	{
		hw.dig->select_capture_type(dig_chans, capture_name, DIG_CT_VOLTAGE);
	}

	int freq_bin;		// The oscillator frequency (1-45 kHz) in bin (samples)

	// Load waveform Sine 0.9975 kHz

	strcpy(source_name, ours->Source_Waveform_1);

	if( 0 == strcmp(source_name, "Sine_09975kHz"))
	{
		freq_bin = 133;
	}
	else
	{
		UF.Common.ErrorMessage("Incorrect source name for the first subtest");
		return;
	}

	strcpy(wave_path, patt_path); // kb 20May2013
	strcat(wave_path, source_name); // kb 20May2013
	strcat(wave_path, ".awav");

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan, wave_path);
		}
	}

	if( debug_mode )
	{
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				plot_waveform(source_data, site, awg_chan, sumples, 1, 1, "1 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
				break;
			}
		}
	}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// AWG filter 1KHz bandpass

	subtest = 2; // Subtest number for plot captured data graphics
	src_filter = 3;

	//	Set limits

	freq_norm = 1000;
	gain_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	snr_norm = 85;
	sfdr_norm = 97;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(1, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(1, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(2, site, 1, gain_norm + 1);
		UF.DataLog.SetSubtestLimitMinDouble(2, site, 1, gain_norm - 1);
		UF.DataLog.SetSubtestLimitMaxDouble(3, site, 1, thd_norm + 11); //kb 19Feb2015
		UF.DataLog.SetSubtestLimitMinActive(3, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(4, site, 1, sinad_norm - 9); //kb 19Feb2015
		UF.DataLog.SetSubtestLimitMaxActive(4, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(5, site, 1, snr_norm - 2);
		UF.DataLog.SetSubtestLimitMaxActive(5, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(6, site, 1, sfdr_norm - 14); //kb 19Feb2015
		UF.DataLog.SetSubtestLimitMaxActive(6, site, false);
	}

	msDouble freq_bandpass(dig_chan);
	msDouble gain_bandpass(dig_chan);
	msDouble thd_bandpass(dig_chan);
	msDouble sinad_bandpass(dig_chan);
	msDouble snr_bandpass(dig_chan);
	msDouble sfdr_bandpass(dig_chan);

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, 2, msr_filter, // No Notch
				capture_name, ana_bus_loop,
				freq_bandpass, gain_bandpass, thd_bandpass, sinad_bandpass, snr_bandpass, sfdr_bandpass);

	if(offline_mode)
	{
		//freq_bandpass = freq_norm;
		gain_bandpass = gain_norm;
		thd_bandpass = thd_norm;
		sinad_bandpass = sinad_norm;
		snr_bandpass = snr_norm;
		sfdr_bandpass = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_bandpass, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_bandpass, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_bandpass, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_bandpass, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_bandpass, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_bandpass, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);

	// Load waveform Sine 3 kHz

	strcpy(source_name, ours->Source_Waveform_2);

	if( 0 == strcmp(source_name, "Sine_3kHz"))
	{
		freq_bin = 400;
	}
	else
	{
		UF.Common.ErrorMessage("Incorrect source name for the second subtest");
		return;
	}

	strcpy(wave_path, patt_path); // kb 20May2013
	strcat(wave_path, source_name); // kb 20May2013
	strcat(wave_path, ".awav");

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan, wave_path);
		}
	}

	if( debug_mode )
	{
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				plot_waveform(source_data, site, awg_chan, sumples, 1, 7, "3 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
				break;
			}
		}
	}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// AWG filter OFF (bypass)

	subtest = 8; // Subtest number for plot captured data graphics
	src_filter = 4;

	//	Set limits

	freq_norm = 3000;
	gain_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	snr_norm = 85;
	sfdr_norm = 97;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(7, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(7, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(8, site, 1, gain_norm + 1);
		UF.DataLog.SetSubtestLimitMinDouble(8, site, 1, gain_norm - 1);
		UF.DataLog.SetSubtestLimitMaxDouble(9, site, 1, thd_norm + 11); // kb 02Mar2015
		UF.DataLog.SetSubtestLimitMinActive(9, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(10, site, 1, sinad_norm - 10); // kb 02Mar2015
		UF.DataLog.SetSubtestLimitMaxActive(10, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(11, site, 1, snr_norm - 8); // kb 02Mar2015
		UF.DataLog.SetSubtestLimitMaxActive(11, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(12, site, 1, sfdr_norm - 11);
		UF.DataLog.SetSubtestLimitMaxActive(12, site, false);
	}

	msDouble freq_OFF(dig_chan);
	msDouble gain_OFF(dig_chan);
	msDouble thd_OFF(dig_chan);
	msDouble sinad_OFF(dig_chan);
	msDouble snr_OFF(dig_chan);
	msDouble sfdr_OFF(dig_chan);

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, 2, msr_filter, // No Notch
				capture_name, ana_bus_loop,
				freq_OFF, gain_OFF, thd_OFF, sinad_OFF, snr_OFF, sfdr_OFF);

	if(offline_mode)
	{
		//freq_OFF = freq_norm;
		gain_OFF = gain_norm;
		thd_OFF = thd_norm;
		sinad_OFF = sinad_norm;
		snr_OFF = snr_norm;
		sfdr_OFF = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_OFF, POWER_UNIT, 7, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_OFF, POWER_UNIT, 8, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_OFF, POWER_UNIT, 9, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_OFF, POWER_UNIT, 10, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_OFF, POWER_UNIT, 11, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_OFF, POWER_UNIT, 12, dig_chan, DATALOG_AVG, 1);

	// Load waveform Sine 9 kHz

	strcpy(source_name, ours->Source_Waveform_3);

	if( 0 == strcmp(source_name, "Sine_9kHz"))
	{
		freq_bin = 1200;
	}
	else
	{
		UF.Common.ErrorMessage("Incorrect source name for the third subtest");
		return;
	}

	strcpy(wave_path, patt_path); // kb 20May2013
	strcat(wave_path, source_name); // kb 20May2013
	strcat(wave_path, ".awav");

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan, wave_path);
		}
	}

	if( debug_mode )
	{
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				plot_waveform(source_data, site, awg_chan, sumples, 1, 13, "9 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
				break;
			}
		}
	}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// AWG filter noise reduction (50KHz 2 pole bessel LPF)

	subtest = 14; // Subtest number for plot captured data graphics
	src_filter = 2;

	//	Set limits

	freq_norm = 9000;
	gain_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	snr_norm = 85;
	sfdr_norm = 97;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(13, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(13, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(14, site, 1, gain_norm + 1);
		UF.DataLog.SetSubtestLimitMinDouble(14, site, 1, gain_norm - 1);
		UF.DataLog.SetSubtestLimitMaxDouble(15, site, 1, thd_norm + 8);
		UF.DataLog.SetSubtestLimitMinActive(15, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(16, site, 1, sinad_norm - 5);
		UF.DataLog.SetSubtestLimitMaxActive(16, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(17, site, 1, snr_norm - 2);
		UF.DataLog.SetSubtestLimitMaxActive(17, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(18, site, 1, sfdr_norm - 10);
		UF.DataLog.SetSubtestLimitMaxActive(18, site, false);
	}

	msDouble freq_NR(dig_chan);
	msDouble gain_NR(dig_chan);
	msDouble thd_NR(dig_chan);
	msDouble sinad_NR(dig_chan);
	msDouble snr_NR(dig_chan);
	msDouble sfdr_NR(dig_chan);

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, 2, msr_filter, // No Notch
				capture_name, ana_bus_loop,
				freq_NR, gain_NR, thd_NR, sinad_NR, snr_NR, sfdr_NR);

	if(offline_mode)
	{
		//freq_NR = freq_norm;
		gain_NR = gain_norm;
		thd_NR = thd_norm;
		sinad_NR = sinad_norm;
		snr_NR = snr_norm;
		sfdr_NR = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_NR, POWER_UNIT, 13, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_NR, POWER_UNIT, 14, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_NR, POWER_UNIT, 15, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_NR, POWER_UNIT, 16, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_NR, POWER_UNIT, 17, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_NR, POWER_UNIT, 18, dig_chan, DATALOG_AVG, 1);

	// Load waveform Sine 45 kHz

	strcpy(source_name, ours->Source_Waveform_4);

	if( 0 == strcmp(source_name, "Sine_45kHz"))
	{
		freq_bin = 6000;
	}
	else
	{
		UF.Common.ErrorMessage("Incorrect source name for the fourth subtest");
		return;
	}

	strcpy(wave_path, patt_path); // kb 20May2013
	strcat(wave_path, source_name); // kb 20May2013
	strcat(wave_path, ".awav");

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan, wave_path);
		}
	}

	if( debug_mode )
	{
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				plot_waveform(source_data, site, awg_chan, sumples, 1, 19, "45 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
				break;
			}
		}
	}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// AWG filter reconstruction (50KHz eliptical LPF)

	subtest = 20; // Subtest number for plot captured data graphics
	src_filter = 1;

	//	Set limits

	freq_norm = 45000;
	gain_norm = 0.7; // kb 15Feb2015 AWGHR reconstruction + DIGHR antialiasing LPF
	//gain_norm = 0;
	thd_norm = -91;
	sinad_norm = 86;
	snr_norm = 85;
	sfdr_norm = 97;

	for(int site = 1; site <= maxSites; site++)
	{
		UF.DataLog.SetSubtestLimitMaxDouble(19, site, 1, freq_norm + 100);
		UF.DataLog.SetSubtestLimitMinDouble(19, site, 1, freq_norm - 100);
		UF.DataLog.SetSubtestLimitMaxDouble(20, site, 1, gain_norm + 1);
		UF.DataLog.SetSubtestLimitMinDouble(20, site, 1, gain_norm - 1);
		UF.DataLog.SetSubtestLimitMaxDouble(21, site, 1, thd_norm + 10);
		UF.DataLog.SetSubtestLimitMinActive(21, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(22, site, 1, sinad_norm - 9);
		UF.DataLog.SetSubtestLimitMaxActive(22, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(23, site, 1, snr_norm - 8);
		UF.DataLog.SetSubtestLimitMaxActive(23, site, false);
		UF.DataLog.SetSubtestLimitMinDouble(24, site, 1, sfdr_norm - 9);
		UF.DataLog.SetSubtestLimitMaxActive(24, site, false);
	}

	msDouble freq_reconst(dig_chan);
	msDouble gain_reconst(dig_chan);
	msDouble thd_reconst(dig_chan);
	msDouble sinad_reconst(dig_chan);
	msDouble snr_reconst(dig_chan);
	msDouble sfdr_reconst(dig_chan);

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, 2, msr_filter, // No Notch
				capture_name, ana_bus_loop,
				freq_reconst, gain_reconst, thd_reconst, sinad_reconst, snr_reconst, sfdr_reconst);

	if(offline_mode)
	{
		//freq_reconst = freq_norm;
		gain_reconst = gain_norm;
		thd_reconst = thd_norm;
		sinad_reconst = sinad_norm;
		snr_reconst = snr_norm;
		sfdr_reconst = sfdr_norm;
	}

	// Datalog

	smartDatalog(freq_reconst, POWER_UNIT, 19, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_reconst, POWER_UNIT, 20, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_reconst, POWER_UNIT, 21, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_reconst, POWER_UNIT, 22, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_reconst, POWER_UNIT, 23, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_reconst, POWER_UNIT, 24, dig_chan, DATALOG_AVG, 1);

	if(!ana_bus_loop) // DUT disconnection
	{
		hw.relay->open(pin_group.CBITS1_4);
	}
}
