//==============================================================================
// AC_scaling.cpp (User function)
//
//	void AC_scaling_user_init(test_function& func)
//	void AC_scaling(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AC_scaling.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AC_scaling_user_init(test_function& func)
{
	AC_scaling_params *ours;
	ours = (AC_scaling_params *)func.params;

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

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

void AC_scaling(test_function& func)
{
	// The two lines below must be the first two in the function.
	AC_scaling_params *ours;
	ours = (AC_scaling_params *)func.params;

	offline_mode = ours->Offline_Mode; // Offline mode use for code correction for passing in offline
	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	//int config = 1; // SE+
	//int config = 2; // SE-
	//int config = 3; // Config_Balanced
	int config = ours->Configuration; // 1:2:3

	AWGHR_CHANNEL_ID_e chan;
	double awg_gain;

	int awg_chan, dig_chan, awg_chans, dig_chans;

	if(config == 1)
	{
		awg_chans = pin.AWGHR_CH1_P;
		dig_chans = pin.DIGHR_CH1_P;
		awg_chan = awg_chans;
		dig_chan = dig_chans;
		chan = AWGHR_CHANNEL_1;
	}
	else
		if(config == 2)
		{
			//awg_chans = pin.AWGHR_CH1_N;
			//dig_chans = pin.DIGHR_CH1_N;
			awg_chans = pin.AWGHR_CH2_P;
			dig_chans = pin.DIGHR_CH2_P;
			awg_chan = awg_chans;
			dig_chan = dig_chans;
			chan = AWGHR_CHANNEL_2;
		}
		else
			if(config == 3)
			{
				awg_chans = pin_group.AWGHR_CH1_GROUP;
				dig_chans = pin_group.DIGHR_CH1_GROUP;
				awg_chan = pin.AWGHR_CH1_P;
				dig_chan = pin.DIGHR_CH1_P;
  				//chan = AWGHR_ALL_CHANNELS;
				chan = AWGHR_CHANNEL_1;
			}
			else
			{
				UF.Common.ErrorMessage("Incorrect configuration");
				return;
			}

	double ampl_s;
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

	src_filter = ours->Source_Filter;
	msr_filter = ours->Measure_Filter;
	br_filter = 2;


	bool ana_bus_loop = ours->Connection_ABUS;

	capture_delay = ours->capture_delay;
	capture_holdoff = ours->capture_holdoff;
	read_timeout = ours->read_timeout;

	// Debugging parameters

	sumples = 200; // 32000; // change SetPlotData() limitation
	//double freq_norm, gain_norm, thd_norm, sinad_norm, snr_norm, sfdr_norm;
	subtest=0;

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

	msBool dig_clip(dig_chan);	// Clipped DIGHR
	msBool awg_clip(awg_chan);	// Clipped AWGHR

	msDouble freq(dig_chan);
	msDouble dc(dig_chan);
	msDouble gain(dig_chan);
	msDouble clipped(pin.DummyPin);
	double gain_tab[4][20], dc_tab[4][20],gain_d, dc_d;
	int awg_clip_tab[4][20], dig_clip_tab[4][20], clip_d;

	// AC accuracy test

	// The passing criterion of these tests is coincidence of actual and expected values
	// of the measured AC level in limits of tolerances which represented in the Table.

	//	AWGHR sine waveform parameters	DIGHR accuracy of measurement
	//	Freq,	Amplitude,	Range,	Gain   Range,	Single		Balanced,
	//  kHz		  V			  V				 V		ended, mV	 mV
	//	1		5			6		1.0		6		± 2.5		± 5
	//			2.5			3		0.5		3		± 1.75		± 3.5
	//			1.25		1.5		0.25	1.5		± 1.375		± 2.75
	//			0.625		0.75	0.125	0.75	± 1.188		± 2.375
	//			0.3125		0.375	0.0625	0.375	± 1.094		± 2.188
	//	3		5			6		1.0		6		± 2.5		± 5
	//			2.5			3		0.5		3		± 1.75		± 3.5
	//			1.25		1.5		0.25	1.5		± 1.375		± 2.75
	//			0.625		0.75	0.125	0.75	± 1.188		± 2.375
	//			0.3125		0.375	0.0625	0.375	± 1.094		± 2.188
	//	9		5			6		1.0		6		± 2.5		± 5
	//			2.5			3		0.5		3		± 1.75		± 3.5
	//			1.25		1.5		0.25	1.5		± 1.375		± 2.75
	//			0.625		0.75	0.125	0.75	± 1.188		± 2.375
	//			0.3125		0.375	0.0625	0.375	± 1.094		± 2.188
	//	45		5			6		1.0		6		± 2.5		± 5
	//			2.5			3		0.5		3		± 1.75		± 3.5
	//			1.25		1.5		0.25	1.5		± 1.375		± 2.75
	//			0.625		0.75	0.125	0.75	± 1.188		± 2.375
	//			0.3125		0.375	0.0625	0.375	± 1.094		± 2.188


	// 4 tests with 1, 3, 9 and 45 kHz
	// 5 subtest with 5, 2.5, 1.25, 0.625, 0.3125 V 
	// AWGHR - off ; DIGHR - off
	//

	// AWG filter off DIGHR low pass filter off band reject off

	//src_filter = 4;
	//msr_filter = 3;
	//br_filter = 2;

	int freq_bin;		// The oscillator frequency in bin (samples)

	// Load waveform Sine 9 kHz 0.1 V

	strcpy(source_name, ours->Source_Waveform_1);

	if( 0 == strcmp(source_name, "Sine_9kHz_01V"))
	{
		freq_bin = 1200;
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

	//if( debug_mode )
	//{
	//	for(int site = 1; site <= maxSites; site++)
	//	{
	//		if(UF.Site.IsSiteActive(site))
	//		{
	//			plot_waveform(source_data, site, awg_chan, sumples, 1, 1, "1 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
	//			break;
	//		}
	//	}
	//}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);
 
	// AWG filter off DIGHR low pass filter off band reject off

	//src_filter = 4;
	//msr_filter = 3;
	//br_filter = 2;

	//			5			6		1.0		6		± 2.5		± 5
	//			2.5			3		0.5		3		± 1.75		± 3.5
	//			1.25		1.5		0.25	1.5		± 1.375		± 2.75
	//			0.625		0.75	0.125	0.75	± 1.188		± 2.375
	//			0.3125		0.375	0.0625	0.375	± 1.094		± 2.188

	ampl_s = 0.5*ours->Source_Amp; // start amp
	awg_gain = 1.; // start gain
	maxv_m = 6.; // start range

	for(int scale = 0; scale < 5; scale++)
	{
		if(scale)
		{
			ampl_s = ampl_s/2; // current amp
			awg_gain = awg_gain/2.; // current gain
			maxv_m = maxv_m/2.; // current range
		}

		//for(int board = 1; board <= maxBoards; board++)
		//{
		//	hw.AWGHR->set_gain(2*(board-1)+100001, chan, awg_gain); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
		//}

		ACgain(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
					config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
					capture_name, ana_bus_loop, chan, awg_gain,
					freq, gain, dc, awg_clip, dig_clip);

		hw.awg->stop_awg(); // Now not permitted change sample rate on fly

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
				gain_tab[site-1][scale] = gain_d;
				dc.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
				dc_tab[site-1][scale] = gain_d;
				awg_clip.get_site_pin_sample_value(site, awg_chan, 0, &clip_d);
				awg_clip_tab[site-1][scale] = clip_d;
				dig_clip.get_site_pin_sample_value(site, dig_chan, 0, &clip_d);
				dig_clip_tab[site-1][scale] = clip_d;
			}
		}
	}

	maxv_m = 6.; // max range

	// Load waveform Sine 9 kHz 0.5 V

	strcpy(source_name, ours->Source_Waveform_2);

	if( 0 == strcmp(source_name, "Sine_9kHz_05V"))
	{
		freq_bin = 1200;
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

	//if( debug_mode )
	//{
	//	for(int site = 1; site <= maxSites; site++)
	//	{
	//		if(UF.Site.IsSiteActive(site))
	//		{
	//			plot_waveform(source_data, site, awg_chan, sumples, 1, 13, "45 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
	//			break;
	//		}
	//	}
	//}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// AWG filter off DIGHR low pass filter off band reject off

	//src_filter = 4;
	//msr_filter = 3;
	//br_filter = 2;

	//			5			6		1.0		6		± 2.5		± 5
	//			2.5			3		0.5		3		± 1.75		± 3.5
	//			1.25		1.5		0.25	1.5		± 1.375		± 2.75
	//			0.625		0.75	0.125	0.75	± 1.188		± 2.375
	//			0.3125		0.375	0.0625	0.375	± 1.094		± 2.188

	ampl_s = ours->Source_Amp; // start amp
	awg_gain = 1.1; // start gain
	maxv_m = 0.75; // start range

	for(int scale = 0; scale < 5; scale++)
	{
		if(scale)
		{
			ampl_s = ampl_s/2; // current amp
			awg_gain = awg_gain + 0.1; // current gain
			//maxv_m = maxv_m/2.; // current range
		}

		//for(int board = 1; board <= maxBoards; board++)
		//{
		//	hw.AWGHR->set_gain(2*(board-1)+100001, chan, awg_gain); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
		//}

		ACgain(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
					config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
					capture_name, ana_bus_loop, chan, awg_gain,
					freq, gain, dc, awg_clip, dig_clip);

		hw.awg->stop_awg(); // Now not permitted change sample rate on fly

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
				gain_tab[site-1][scale+5] = gain_d;
				dc.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
				dc_tab[site-1][scale+5] = gain_d;
				awg_clip.get_site_pin_sample_value(site, awg_chan, 0, &clip_d);
				awg_clip_tab[site-1][scale+5] = clip_d;
				dig_clip.get_site_pin_sample_value(site, dig_chan, 0, &clip_d);
				dig_clip_tab[site-1][scale+5] = clip_d;
			}
		}
	}

	// Load waveform Sine 9 kHz 20V

	strcpy(source_name, ours->Source_Waveform_3);

	if( 0 == strcmp(source_name, "Sine_9kHz_20V"))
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

	//if( debug_mode )
	//{
	//	for(int site = 1; site <= maxSites; site++)
	//	{
	//		if(UF.Site.IsSiteActive(site))
	//		{
	//			plot_waveform(source_data, site, awg_chan, sumples, 1, 19, "54 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
	//			break;
	//		}
	//	}
	//}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// AWG filter off DIGHR low pass filter off band reject off

	//src_filter = 4;
	//msr_filter = 3;
	//br_filter = 2;

	//			5			6		1.0		6		± 2.5		± 5
	//			2.5			3		0.5		3		± 1.75		± 3.5
	//			1.25		1.5		0.25	1.5		± 1.375		± 2.75
	//			0.625		0.75	0.125	0.75	± 1.188		± 2.375
	//			0.3125		0.375	0.0625	0.375	± 1.094		± 2.188

	ampl_s = ours->Source_Amp; // start amp
	awg_gain = 1.; // start gain
	maxv_m = 6.; // start range

	for(int scale = 0; scale < 5; scale++)
	{
		if(scale)
		{
			ampl_s = ampl_s/2; // current amp
			awg_gain = awg_gain/2.; // current gain
			maxv_m = maxv_m/2.; // current range
		}

		ACgain(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
					config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
					capture_name, ana_bus_loop, 0, awg_gain,
					freq, gain, dc, awg_clip, dig_clip);

		hw.awg->stop_awg(); // Now not permitted change sample rate on fly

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
				gain_tab[site-1][scale+10] = gain_d;
				dc.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
				dc_tab[site-1][scale+10] = gain_d;
				awg_clip.get_site_pin_sample_value(site, awg_chan, 0, &clip_d);
				awg_clip_tab[site-1][scale+10] = clip_d;
				dig_clip.get_site_pin_sample_value(site, dig_chan, 0, &clip_d);
				dig_clip_tab[site-1][scale+10] = clip_d;
			}
		}
	}

	// Load waveform Sine 9 kHz 5V

	strcpy(source_name, ours->Source_Waveform_4);

	if( 0 == strcmp(source_name, "Sine_9kHz"))
	{
		freq_bin = 1200;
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

	//if( debug_mode )
	//{
	//	for(int site = 1; site <= maxSites; site++)
	//	{
	//		if(UF.Site.IsSiteActive(site))
	//		{
	//			plot_waveform(source_data, site, awg_chan, sumples, 1, 19, "54 kHz source sine WF sampling data", "Time, bin", "Amplitude, Volt");
	//			break;
	//		}
	//	}
	//}

	hw.awg->stop_awg();
	hw.awg->release_all_waveforms(awg_chan);

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	// AWG filter off DIGHR low pass filter off band reject off

	//src_filter = 4;
	//msr_filter = 3;
	//br_filter = 2;

	//			5			6		1.0		6		± 2.5		± 5
	//			2.5			3		0.5		3		± 1.75		± 3.5
	//			1.25		1.5		0.25	1.5		± 1.375		± 2.75
	//			0.625		0.75	0.125	0.75	± 1.188		± 2.375
	//			0.3125		0.375	0.0625	0.375	± 1.094		± 2.188

	ampl_s = ours->Source_Amp; // start amp
	awg_gain = 1.; // start gain
	maxv_m = 6.; // start range

	for(int scale = 0; scale < 5; scale++)
	{
		if(scale)
		{
			//ampl_s = ampl_s/2; // current amp
			//awg_gain = awg_gain/2.; // current gain
			maxv_m = maxv_m/2.; // current range
		}

		//for(int board = 1; board <= maxBoards; board++)
		//{
		//	hw.AWGHR->set_gain(2*(board-1)+100001, chan, awg_gain); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
		//}

		ACgain(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
					config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
					capture_name, ana_bus_loop, 0, awg_gain,
					freq, gain, dc, awg_clip, dig_clip);

		hw.awg->stop_awg(); // Now not permitted change sample rate on fly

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
				gain_tab[site-1][scale+15] = gain_d;
				dc.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
				dc_tab[site-1][scale+15] = gain_d;
				awg_clip.get_site_pin_sample_value(site, awg_chan, 0, &clip_d);
				awg_clip_tab[site-1][scale+15] = clip_d;
				dig_clip.get_site_pin_sample_value(site, dig_chan, 0, &clip_d);
				dig_clip_tab[site-1][scale+15] = clip_d;
			}
		}
	}

	// Source clip test

	double src_offset  = 6.0; // 6V max AWGHR offset

	ampl_s = ours->Source_Amp; // start amp
	awg_gain = 1.; // start gain
	maxv_m = 6.; // start range

	for(int scale = 0; scale < 5; scale++)
	{
		if(scale)
		{
			//ampl_s = ampl_s/2; // current amp
			//awg_gain = awg_gain/2.; // current gain
			//maxv_m = maxv_m/2.; // current range
			src_offset = src_offset - 3;
		}

		ACgain(config, awg_chans, ampl_s, src_offset, src_filter, source_name, freq_bin,
					config, dig_chans, maxv_m, common_offset, br_filter, msr_filter,
					capture_name, ana_bus_loop, 0, awg_gain,
					freq, gain, dc, awg_clip, dig_clip);

		hw.awg->stop_awg(); // Now not permitted change sample rate on fly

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
				gain_tab[site-1][scale+20] = gain_d;
				dc.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
				dc_tab[site-1][scale+20] = gain_d;
				awg_clip.get_site_pin_sample_value(site, awg_chan, 0, &clip_d);
				awg_clip_tab[site-1][scale+20] = clip_d;
				dig_clip.get_site_pin_sample_value(site, dig_chan, 0, &clip_d);
				dig_clip_tab[site-1][scale+20] = clip_d;
			}
		}
	}

	// Measure clip test

	double msr_offset  = 6.0; // 6V max DIGHR offset

	ampl_s = ours->Source_Amp; // start amp
	awg_gain = 1.; // start gain
	maxv_m = 6.; // start range

	for(int scale = 0; scale < 5; scale++)
	{
		if(scale)
		{
			//ampl_s = ampl_s/2; // current amp
			//awg_gain = awg_gain/2.; // current gain
			//maxv_m = maxv_m/2.; // current range
			msr_offset = msr_offset - 3;
		}

		ACgain(config, awg_chans, ampl_s, common_offset, src_filter, source_name, freq_bin,
					config, dig_chans, maxv_m, msr_offset, br_filter, msr_filter,
					capture_name, ana_bus_loop, 0, awg_gain,
					freq, gain, dc, awg_clip, dig_clip);

		hw.awg->stop_awg(); // Now not permitted change sample rate on fly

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
				gain_tab[site-1][scale+25] = gain_d;
				dc.get_site_pin_sample_value(site, dig_chan, 0, &gain_d);
				dc_tab[site-1][scale+25] = gain_d;
				awg_clip.get_site_pin_sample_value(site, awg_chan, 0, &clip_d);
				awg_clip_tab[site-1][scale+25] = clip_d;
				dig_clip.get_site_pin_sample_value(site, dig_chan, 0, &clip_d);
				dig_clip_tab[site-1][scale+25] = clip_d;
			}
		}
	}

	// Results

	for(int sub = 1; sub <= 30; sub++)
	{
		for(int site = 1; site <= maxSites; site++)
		{
			gain_d = gain_tab[site-1][sub-1];
			gain.set_site_pin_sample_value(site, dig_chan, 0, gain_d);
			UF.DataLog.SetSubtestLimitMaxDouble(sub, site, 1, (int)(gain_d) + 1);
			UF.DataLog.SetSubtestLimitMinDouble(sub, site, 1, (int)(gain_d) - 1);
		}

		// Datalog

		smartDatalog(gain, POWER_UNIT, sub, dig_chan, DATALOG_AVG, 1);
	}

	for(int sub = 1; sub <= 30; sub++)
	{
		for(int site = 1; site <= maxSites; site++)
		{
			dc_d = dc_tab[site-1][sub-1];
			dc.set_site_pin_sample_value(site, dig_chan, 0, dc_d);
			UF.DataLog.SetSubtestLimitMaxDouble(sub+30, site, 1, (int)(dc_d) + 1);
			UF.DataLog.SetSubtestLimitMinDouble(sub+30, site, 1, (int)(dc_d) - 1);
		}

		// Datalog

		smartDatalog(dc, POWER_UNIT, sub+30, dig_chan, DATALOG_AVG, 1);
	}

	for(int sub = 1; sub <= 30; sub++)
	{
		for(int site = 1; site <= maxSites; site++)
		{
			clip_d = awg_clip_tab[site-1][sub-1];
			clipped.set_site_pin_sample_value(site, pin.DummyPin, 0, clip_d);
			UF.DataLog.SetSubtestLimitMaxDouble(sub+60, site, 1, clip_d + 1);
			UF.DataLog.SetSubtestLimitMinDouble(sub+60, site, 1, clip_d - 1);
		}

		// Datalog

		smartDatalog(clipped, POWER_UNIT, sub+60, pin.DummyPin, DATALOG_AVG, 1);
	}

	for(int sub = 1; sub <= 30; sub++)
	{
		for(int site = 1; site <= maxSites; site++)
		{
			clip_d = dig_clip_tab[site-1][sub-1];
			clipped.set_site_pin_sample_value(site, pin.DummyPin, 0, clip_d);
			UF.DataLog.SetSubtestLimitMaxDouble(sub+90, site, 1, clip_d + 1);
			UF.DataLog.SetSubtestLimitMinDouble(sub+90, site, 1, clip_d - 1);
		}

		// Datalog

		smartDatalog(clipped, POWER_UNIT, sub+90, pin.DummyPin, DATALOG_AVG, 1);
	}

	if(!ana_bus_loop) // DUT disconnection
	{
		hw.relay->open(pin_group.CBITS1_4);
	}
}