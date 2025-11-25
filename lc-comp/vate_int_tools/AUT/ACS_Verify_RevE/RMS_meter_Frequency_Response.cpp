//==============================================================================
// RMS_meter_Frequency_Response.cpp (User function)
//
//	void RMS_meter_Frequency_Response_user_init(test_function& func)
//	void RMS_meter_Frequency_Response(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "RMS_meter_Frequency_Response.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void RMS_meter_Frequency_Response_user_init(test_function& func)
{
	RMS_meter_Frequency_Response_params *ours;
	ours = (RMS_meter_Frequency_Response_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void RMS_meter_Frequency_Response(test_function& func)
{
	// The two lines below must be the first two in the function.
	RMS_meter_Frequency_Response_params *ours;
	ours = (RMS_meter_Frequency_Response_params *)func.params;

const int    NUM_SRC_SAMPLES = 32768;
const int    MSR_SAMPLE_COUNT = 10;

	char	Clock_Select[20] = {"INTERNAL"};
	char	Trigger_Select[20] = {"IMMEDIATE"};

	int	awg_chan = pin.ACS_OUT,
		awg_chans = pin_group.ACS_OUT_W_SYNCS,
		dig_chan = pin.RMS_IN1;

	//if( ours->RMS_IN == 2 ) dig_chan = pin.RMS_IN2; TO DO: Modify Load Board
	//else if( ours->RMS_IN == 3 ) dig_chan = pin.RMS_IN3;
	//else if( ours->RMS_IN == 4 ) dig_chan = pin.RMS_IN4;

	// Connect Loadboard Signal Paths

	hw.vi->clear_alarm_status(pin_group.XVI_RELAY_ALL);
	hw.vi->disable_alarm_checking();

	hw.vi->set_dc(pin.K1_CBIT, relay_set_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);


	msBool	awgstatus(awg_chan), awgclipped(awg_chan);
	msDouble Ft_Src(awg_chan), Ff_Src(awg_chan);

	double Ampl_Vp  = ours->Source_Amp;	// Peak Amplitude
	double Ampl_Vpp = Ampl_Vp * 2.0;

	double common_offset = 0.0;
	double range = 100.0;

	range = ours->range;

	bool dc_coupling = true;
	if( 0 == strcmp(ours->coupling, "AC" )) dc_coupling = false;

	int freq_points = ours->Freq_points;
	if ( freq_points == 0 ) freq_points = 100;
	if ( freq_points > 400 ) freq_points = 400;

	double start_freq = ours->Source_Start_Frequency;
	double end_freq = ours->Source_End_Frequency;

	double M_start = 1024e-6*start_freq, M_end = 1024e-6*end_freq + 2, M_step;
	M_step = (M_end - M_start)/freq_points;
	int subtest = 1, dlog = 1, dlog_points = freq_points/10;

	double Fs_s = ours->Fs_Src;
	Ff_Src = Fs_s  / NUM_SRC_SAMPLES;			// Fourier Frequency for Dlog

	// kbabayan 24Nov2014

	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	int samples = freq_points+1;

	msDouble freq_response(dig_chan, freq_points+1);
	double meas_response;

	int f_bin = 0;

	int M_s;

	for ( double M_i = M_start; M_i <= M_end; M_i+=M_step )
	{
		M_s = M_i;
		if( M_s < 1 ) M_s = 1;

		Ft_Src = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog

		if (Initialize_DSP)	{
			for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
				if ( IsSiteActive(SiteI) ) {
					if ( FIRST_SITE == SiteI ) {
						hw.ACS->initialize(alias.ACS_Alias);
					} else {
						hw.ACS->initialize(alias.ACS_Alias2);
					}
				}
			}
			hw.awg->release_all_waveforms(awg_chan);
		}

		// Setup RMS Meter
		msDouble Meas_Vrms(dig_chan);
		hw.rms_meter->connect_meter(dig_chan);
		hw.rms_meter->set_sample_count(dig_chan, MSR_SAMPLE_COUNT);

		//if (Ampl_Vp >= 7){
		//	hw.rms_meter->setup_dc_coupled_measurement(dig_chan, Ampl_Vp*2.);	// To Prevent Hi Frequency Clipping of RMS meter
		//}
		//else {
		//	hw.rms_meter->setup_dc_coupled_measurement(dig_chan, Ampl_Vp);
		//}

		
		if( dc_coupling ) hw.rms_meter->setup_dc_coupled_measurement(dig_chan, range);
		else hw.rms_meter->setup_ac_coupled_measurement(dig_chan, range);

		// Load waveform
		char src_wave_name[MAX_PATH];
		strcpy(src_wave_name, "Sine1Mhz");

		UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
		msWaveForm source_data(awg_chans, N_s, RRECT, src_wave_name);

		// Sinewave Parameters
		double src_offset = 0.0;
		double src_phase = 0.0;
		double temp;
		//int M_s = ours->M_Bin;

		// Create SineWave
		for (int i = 0; i < int(N_s); i++)
		{
			temp = src_offset + Ampl_Vp * sin(2 * PI * i * M_s / N_s + src_phase);	// Waveform Data is upper 12 bits of 16 bit memory 
			for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
				if ( IsSiteActive(SiteI) ) {
					source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
				}
			}
		}

		// Load waveform from file
		//char wave_name[MAX_PATH], wave_path[MAX_PATH];
		//strcpy(wave_name, ours->Source_Waveform);
		//strcpy(wave_path, wave_name);
		//strcat(wave_path, ".awav");

	//	Load_WaveformFile(awg_chans, N_s, wave_path);
		hw.awg->load_waveform(awg_chans, source_data);

		if (StoreWaveforms){
			SaveFileMSWave(src_wave_name, source_data);
		}

		AWG_CLOCK_SRC_HANDLE_t hClkSource;				
		if (0 == strcmp(Clock_Select, "INTERNAL"))	// Check Clock source
		{
			hw.awg->config_clock_source_internal(hClkSource);
			hw.awg->set_ref_clock(awg_chan, hClkSource);
		}
		else
		{
			hw.awg->config_clock_source_external(pin.ACS_EXT_CLK_IN, ours->Fs_Src, hClkSource);
			hw.awg->set_ref_clock(awg_chan, hClkSource);
		}

		hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

		UF.Timer.Delay(1e-3);

		// Setup ACS

		// For best results, program the output Amplitude and Offset to 0.0V.
		// And select the appropriate filter prior to connecting the output.
		AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION;		// Sets ACS_MAIN_FILTER - Programmable 10->200Khz LPF
		hw.awg->set_output(awg_chan, 0.0, 0.0);
		hw.awg->set_filter_none(awg_chan);

		hw.awg->connect_awg(awg_chan);
		//hw.awg->connect_awg(pin_group.ACS_SYNC_ALL);

		AWG_TRIGGER_HANDLE_t hTriggerSource;
		if (0 == strcmp(Trigger_Select, "SOFTWARE"))	// Check trigger source
		{
			hw.awg->config_trigger_source_software(true, hTriggerSource);	// Software Trigger
		}
		else
		{
			hw.awg->config_trigger_source_software(false, hTriggerSource);	// Immediate Trigger
		}

		msDouble desired_sample_rate_src(awg_chan), actual_sample_rate_src(awg_chan);
		desired_sample_rate_src.set_value(Fs_s);
		hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);
		
		hw.awg->select_waveform(awg_chans, src_wave_name);

		// Test Max Output 
		hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

		// Start Waveform
		if (0 == strcmp(Trigger_Select, "SOFTWARE"))	// Check trigger source
		{
			hw.awg->start_awg(awg_chans, hTriggerSource);	// Software Trigger
			hw.awg->trigger(awg_chans);	// Software trigger
		}
		else
		{
			hw.awg->start_awg(awg_chans, hTriggerSource);	// Immediate Trigger
		}

		UF.Timer.Delay(200e-3);
		hw.rms_meter->measure_rms(dig_chan, Meas_Vrms);

		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				Meas_Vrms.get_site_pin_sample_value(site, dig_chan, 0, &meas_response);
				freq_response.set_site_pin_sample_value(site, dig_chan, f_bin, meas_response);
				if( f_bin == 0 )
				{
					freq_response.set_site_pin_sample_value(site, dig_chan, 1, meas_response);
				}

			}
		}
		if( f_bin == 0 )++f_bin;
		++f_bin;

		hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
		hw.awg->stop_awg(awg_chan);

		// Datalog
		if( dlog >= dlog_points || M_i == M_start )
		{
			if( subtest>21) break;
			smartDatalog(Ft_Src, POWER_UNIT, subtest, awg_chan, DATALOG_AVG, 1);
			smartDatalog(Meas_Vrms, POWER_UNIT, ++subtest, dig_chan, DATALOG_AVG, 1);
			++subtest;
			dlog = 1;
		}
		else
		{
			++dlog;
		}
	}


	// kbabayan 24Nov2014

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			plot_double(freq_response, site, dig_chan, samples, 1, 1, "Frequency Response", "Frequency , bin", "Amplitude, Volt");
		}
	}
	


	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);
	hw.awg->disconnect_awg(awg_chan);
	hw.awg->disconnect_awg(pin_group.ACS_SYNC_ALL);
	hw.rms_meter->disconnect_meter(dig_chan);

	hw.vi->set_dc(pin.K1_CBIT, relay_open_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);

}