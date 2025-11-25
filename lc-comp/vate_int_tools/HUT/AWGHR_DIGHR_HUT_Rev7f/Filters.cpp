//==============================================================================
// Filters.cpp (User function)
//
//	void Filters_user_init(test_function& func)
//	void Filters(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Filters.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Filters_user_init(test_function& func)
{
	Filters_params *ours;
	ours = (Filters_params *)func.params;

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

void Filters(test_function& func)
{
	// The two lines below must be the first two in the function.
	Filters_params *ours;
	ours = (Filters_params *)func.params;

	offline_mode = ours->Offline_Mode; // Offline mode use for code correction for passing in offline
	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	waveform_type = RRECT;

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
				return;
			}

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

	bool ana_bus_loop = ours->Connection_ABUS;

	capture_delay = ours->capture_delay;
	capture_holdoff = ours->capture_holdoff;
	read_timeout = ours->read_timeout;

	// Debugging parameters

	sumples = 1000; // 32000; // change SetPlotData() limitation
	//double freq_norm, gain_norm, thd_norm, sinad_norm, snr_norm, sfdr_norm;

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

	int freq_bin;		// The oscillator frequency in bin (samples)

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

	// 4 tests with 1 kHz 
	// AWGHR - off 1KHz bandpass,; DIGHR - off, notch
	// 
	// 4 tests with 48 kHz 
	// AWGHR - off, 1KHz bandpass, reconstruction, noise reduction; DIGHR - off
	// 
	// 2 tests with 48 kHz 
	// AWGHR - off; DIGHR - antialising, noise reduction
	//
	// 4 tests with 57 kHz 
	// AWGHR - off, 1KHz bandpass, reconstruction, noise reduction; DIGHR - off
	// 
	// 2 tests with 57 kHz 
	// AWGHR - off; DIGHR - antialising, noise reduction
	// 

	msDouble freq(dig_chan);
	msDouble gain(dig_chan);
	msDouble thd(dig_chan);
	msDouble sinad(dig_chan);
	msDouble snr(dig_chan);
	msDouble sfdr(dig_chan);
	double gain_tab[4][16], gain_d;

	// AWG filter off DIGHR low pass filter off band reject off

	src_filter = 4;
	msr_filter = 3;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	double gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][0] = gain_d;
		}
	}

	// AWG filter off DIGHR low pass filter off band reject on

	src_filter = 4;
	msr_filter = 3;
	br_filter = 1;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][1] = gain_d;
		}
	}

	// AWG filter 1KHz bandpass DIGHR low pass filter off band reject off

	src_filter = 3;
	msr_filter = 3;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][2] = gain_d;
		}
	}

	// AWG filter 1KHz bandpass DIGHR low pass filter off band reject on

	src_filter = 3;
	msr_filter = 3;
	br_filter = 1;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][3] = gain_d;
		}
	}

	// Load waveform Sine 48 kHz

	strcpy(source_name, ours->Source_Waveform_2);

	if( 0 == strcmp(source_name, "Sine_48kHz"))
	{
		freq_bin = 6400;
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
				plot_waveform(source_data, site, awg_chan, sumples, 1, 13, "48 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
				break;
			}
		}
	}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// AWG filter off DIGHR low pass filter off band reject off

	src_filter = 4;
	msr_filter = 3;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][4] = gain_d;
		}
	}

	// AWG filter 1KHz bandpass DIGHR low pass filter off band reject off

	src_filter = 3;
	msr_filter = 3;
	br_filter = 2;
	
	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][5] = gain_d;
		}
	}

	// AWG filter noise reduction DIGHR low pass filter off band reject off

	src_filter = 2;
	msr_filter = 3;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][6] = gain_d;
		}
	}

	// AWG filter reconstruction DIGHR low pass filter off band reject off

	src_filter = 1;
	msr_filter = 3;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][7] = gain_d;
		}
	}

	// AWG filter off DIGHR low pass filter antialising band reject off

	src_filter = 4;
	msr_filter = 1;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][8] = gain_d;
		}
	}

	// AWG filter off DIGHR low pass filter noise reduction band reject off

	src_filter = 4;
	msr_filter = 2;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][9] = gain_d;
		}
	}

	// Load waveform Sine 57 kHz

	strcpy(source_name, ours->Source_Waveform_3);

	if( 0 == strcmp(source_name, "Sine_57kHz"))
	{
		freq_bin = 7600;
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
				plot_waveform(source_data, site, awg_chan, sumples, 1, 19, "57 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
				break;
			}
		}
	}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);


	// AWG filter off DIGHR low pass filter off band reject off

	src_filter = 4;
	msr_filter = 3;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][10] = gain_d;
		}
	}

	// AWG filter 1KHz bandpass DIGHR low pass filter off band reject off

	src_filter = 3;
	msr_filter = 3;
	br_filter = 2;
	
	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][11] = gain_d;
		}
	}

	// AWG filter noise reduction DIGHR low pass filter off band reject off

	src_filter = 2;
	msr_filter = 3;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][12] = gain_d;
		}
	}

	// AWG filter reconstruction DIGHR low pass filter off band reject off

	src_filter = 1;
	msr_filter = 3;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][13] = gain_d;
		}
	}

	// AWG filter off DIGHR low pass filter antialising band reject off

	src_filter = 4;
	msr_filter = 1;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][14] = gain_d;
		}
	}

	// AWG filter off DIGHR low pass filter noise reduction band reject off

	src_filter = 4;
	msr_filter = 2;
	br_filter = 2;

	Spectral(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
				config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
				capture_name, ana_bus_loop,
				freq, gain, thd, sinad, snr, sfdr);

	//	Set limits

	gain_norm = 0;

	if(offline_mode)
	{
		gain = gain_norm;
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if( UF.Site.IsSiteActive(site) )
		{
			gain.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
			gain_tab[site-1][15] = gain_d;
		}
	}

	// Results

	for(int sub = 1; sub <= 16; sub++)
	{
		for(int site = 1; site <= maxSites; site++)
		{
			//UF.DataLog.SetSubtestLimitMaxDouble(sub, site, 1, gain_norm + 2);
			//UF.DataLog.SetSubtestLimitMinDouble(sub, site, 1, gain_norm - 2);
			gain_d = gain_tab[site-1][sub-1];
			gain.set_site_pin_sample_value(site, dig_chan, 0, gain_d);
		}

		// Datalog

		smartDatalog(gain, POWER_UNIT, sub, dig_chan, DATALOG_AVG, 1);
	}

	if(!ana_bus_loop) // DUT disconnection
	{
		hw.relay->open(pin_group.CBITS1_4);
	}
}
