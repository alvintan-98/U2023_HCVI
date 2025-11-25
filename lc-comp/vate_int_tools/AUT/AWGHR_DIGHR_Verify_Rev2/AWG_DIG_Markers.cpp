//==============================================================================
// AWG_DIG_Markers.cpp (User function)
//
//	void AWG_DIG_Markers_user_init(test_function& func)
//	void AWG_DIG_Markers(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWG_DIG_Markers.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWG_DIG_Markers_user_init(test_function& func)
{
	AWG_DIG_Markers_params *ours;
	ours = (AWG_DIG_Markers_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
extern bool debug_mode; // Debug mode use for calculation log spectrum and other parameters
extern int subtest; // Subtest number use for plot log spectrum and other graphics
extern int sumples; // Subtest samples use for plot log spectrum and other graphics

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536


void AWG_DIG_Markers(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWG_DIG_Markers_params *ours;
	ours = (AWG_DIG_Markers_params *)func.params;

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
	char marker1_name[80];
	strcpy(marker1_name, ours->Marker_1_Waveform);

	double ampl_s = ours->Source_Amp;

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
//	msWaveForm source_data(pin_group.AWGHR_CH1_M1_GROUP, N_s, RRECT, wave_name);
	msWaveForm source_data(awg_chans, N_s, RRECT, wave_name);
	msWaveForm marke1_data(pin.AWGHR_CH1_M1, N_s, RRECT, wave_name);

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

	// Load marker

	strcpy(wave_path, marker1_name);
	strcat(wave_path, ".awav");

	for(int site = 1; site <= MaxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, pin.AWGHR_CH1_M1, wave_path);
			//marke1_data.LoadFromFile(site, pin.AWGHR_CH1_M1, wave_path);
			activeSites ++ ;
		}
	}
	//hw.awg->load_waveform(pin.AWGHR_CH1_M1, marke1_data);
	//hw.awg->load_waveform(pin_group.AWGHR_CH1_M1_GROUP, source_data); //kbabayan 29Apr2013
	hw.awg->load_waveform(pin.AWGHR_CH1_P, source_data); //kbabayan 29Apr2013

	if( debug_mode )
	{
		plot_waveform(source_data, 1, pin.AWGHR_CH1_M1, sumples, 1, /*subtest*/1, "Time sampling data", "Time, bin", "Amplitude, Volt");
	}

	//hw.awg->read_waveform(pin.AWGHR_CH1_M1, marke1_data); //kbabayan 29Apr2013

	if( debug_mode )
	{
		plot_waveform(marke1_data, 1, pin.AWGHR_CH1_M1, sumples, 1, /*subtest*/1, "Time sampling data", "Time, bin", "Amplitude, Volt");
	}

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);
	
	hw.awg->connect_awg(pin.AWGHR_CH1_M1);
	hw.dig->connect(pin.DIGHR_CH1_M1);

	char wf_name[20] = "dighr_wf_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
//	hw.dig->define_waveform(pin_group.DIGHR_CH1_M_GROUP, wf_name, N_m);
//	dig_chans = pin.DIGHR_CH1_M1;

	hw.dig->define_waveform(dig_chans, wf_name, N_m);

	char dig_mkr_wf_name[20] = "dighr_mrkr_wf_name";

	int dig_marker_chan = pin_group.DIGHR_CH1_M_GROUP;
	hw.dig->define_waveform(dig_marker_chan, dig_mkr_wf_name, N_m);

//	dig_chans = pin.DIGHR_CH1_M1;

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
/*
	HR_loopback_eval_new(config, awg_chans, ampl_s, common_offset, src_filter, wave_name, 133,
							config, dig_chans, maxv_m, common_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_1kHz, gain_1kHz, thd_1kHz, sinad_1kHz, snr_1kHz, sfdr_1kHz);
*/
	HR_loopback_eval(config, awg_chans, ampl_s, common_offset, src_filter, wave_name,
							config, dig_chans, maxv_m, common_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_1kHz, gain_1kHz, thd_1kHz, sinad_1kHz, snr_1kHz, sfdr_1kHz);


		// Datalog

	smartDatalog(freq_1kHz, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_1kHz, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_1kHz, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_1kHz, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_1kHz, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_1kHz, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);

}