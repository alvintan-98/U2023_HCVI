//==============================================================================
// ACS_Source_Filters.cpp (User function)
//
//	void ACS_Source_Filters_user_init(test_function& func)
//	void ACS_Source_Filters(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ACS_Source_Filters.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void ACS_Source_Filters_user_init(test_function& func)
{
	ACS_Source_Filters_params *ours;
	ours = (ACS_Source_Filters_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ACS_Source_Filters(test_function& func)
{
	// The two lines below must be the first two in the function.
	ACS_Source_Filters_params *ours;
	ours = (ACS_Source_Filters_params *)func.params;

const int    NUM_SRC_SAMPLES = 32768;
const int    MSR_SAMPLE_COUNT = 10;

	char	Clock_Select[20] = {"INTERNAL"};
	char	Trigger_Select[20] = {"IMMEDIATE"};

	int	awg_chan = pin.ACS_OUT,
		dig_chan = pin.RMS_IN1,
		TNum = 1;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);
	msDouble Ft_Src_IB(awg_chan), Ft_Src_OB(awg_chan), Ff_Src(awg_chan);

	double	Fs_LF_Tone = 1e6,	// Source sampling rate for LOW frequency tone
			Fs_MF_Tone = 16e6,	// Source sampling rate for Medium frequency tone
			Fs_HF_Tone = 32e6,	// Source sampling rate for High frequency tone
			Fs_s,
			Ampl_Vp  = ours->Source_Amp,	// Peak Amplitude
			Ampl_Vpp = Ampl_Vp * 2.0;

	double common_offset = 0.00;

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


	hw.vi->set_dc(pin.K1_CBIT, relay_set_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);
	hw.vi->connect(pin_group.XVI_RELAY_ALL);


	// Load waveform
	char src_wave_name[MAX_PATH];
	strcpy(src_wave_name, "Sine_Filters");

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chan, N_s, RRECT, src_wave_name);

	double src_offset = 0.0;
	double src_phase = 0.0;
	double temp;
	int M_s = ours->M_Bin;	// 101 seems to work well

	for (int i = 0; i < int(N_s); i++)
	{
		temp = src_offset + Ampl_Vp * sin(2 * PI * i * M_s / N_s + src_phase);
		for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
			if ( IsSiteActive(SiteI) ) {
				source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
			}
		}
	}

	hw.awg->load_waveform(awg_chan, source_data);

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

	// Connect Loadboard Signal Paths
	hw.vi->clear_alarm_status(pin_group.XVI_RELAY_ALL);

	hw.vi->disable_alarm_checking();

	hw.vi->set_dc(pin.K1_CBIT, relay_set_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);

	// Setup ACS
	hw.awg->set_output(awg_chan, 0.0, 0.0);
	hw.awg->set_filter_none(awg_chan);
	hw.awg->connect_awg(awg_chan);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	if (0 == strcmp(Trigger_Select, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->config_trigger_source_software(true, hTriggerSource);	// Software Trigger
	}
	else
	{
		hw.awg->config_trigger_source_software(false, hTriggerSource);	// Immediate Trigger
	}

	// Setup RMS Meter
	hw.rms_meter->connect_meter(dig_chan);
	hw.rms_meter->setup_dc_coupled_measurement(dig_chan, Ampl_Vp);
	hw.rms_meter->set_sample_count(dig_chan, MSR_SAMPLE_COUNT);

	msDouble Meas_Vrms_IB(dig_chan), Meas_Vrms_OB(dig_chan);

	// **************************************************************************************
	//		Test BandPass Filter IN and OUT of Band
	// **************************************************************************************
	double Fco_val, F_3db, Fbp = 196e3, Fbp_3dB = 1.0;
	Fs_s = Fs_HF_Tone;
	Ff_Src = Fs_s  / NUM_SRC_SAMPLES;			// Fourier Frequency for Dlog
	Ft_Src_IB = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog

	msDouble desired_sample_rate_src(awg_chan), actual_sample_rate_src(awg_chan);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	// Set Band Pass Filter
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_DEFAULT;
	hw.awg->set_filter_band_pass(awg_chan, Fbp, Fbp_3dB);	// Sets ACS_LC_FILTER BandPass

	hw.awg->select_waveform(awg_chan, src_wave_name);

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	if (0 == strcmp(Trigger_Select, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chan);	// Software trigger
	}
	else
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Immediate Trigger
	}

	UF.Timer.Delay(200e-3);
	hw.rms_meter->measure_rms(dig_chan, Meas_Vrms_IB);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);

// Test Bandpass Filter OUT of Band
	Fs_s = Fs_LF_Tone;
	Ft_Src_OB = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);
//	hw.awg->select_waveform(awg_chan, src_wave_name);

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	if (0 == strcmp(Trigger_Select, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chan);	// Software trigger
	}
	else
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Immediate Trigger
	}

	UF.Timer.Delay(200e-3);
	hw.rms_meter->measure_rms(dig_chan, Meas_Vrms_OB);

	hw.awg->stop_awg(awg_chan);

	// Datalog
	smartDatalog(Ff_Src, POWER_UNIT, TNum++, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Ft_Src_IB, POWER_KILO, TNum++, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms_IB, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Ft_Src_OB, POWER_KILO, TNum++, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms_OB, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);


	// **************************************************************************************
	//		Test 100Khz LPF Base Filter IN and OUT of Band
	// **************************************************************************************
	double Fco_Base_lpf = 100.0e3;
	//hw.ACS->set_filter_100_kHz(alias.ACS_Alias, 100e3);		// Sets ACS_100K_FILTER - 100Khz LPF
	//hw.ACS->set_filter_500_kHz(alias.ACS_Alias, 500e3);		// Sets ACS_BASE_FILTER	- 500Khz LPF
	Fs_s = Fs_MF_Tone;
	Ff_Src = Fs_s  / NUM_SRC_SAMPLES;			// Fourier Frequency for Dlog
	Ft_Src_IB = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog

	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	// Set 100Khz Low Pass Filter
	lpf_usage = AWG_LPF_NOISE_REDUCTION;
	hw.awg->set_filter_lpf(awg_chan, Fco_Base_lpf, lpf_usage);	// Sets Fixed LPF

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	if (0 == strcmp(Trigger_Select, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chan);	// Software trigger
	}
	else
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Immediate Trigger
	}

	UF.Timer.Delay(200e-3);
	hw.rms_meter->measure_rms(dig_chan, Meas_Vrms_IB);

	hw.awg->stop_awg(awg_chan);

// Test Base Filter OUT of Band
	Fs_s = Fs_HF_Tone;
	Ft_Src_OB = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	if (0 == strcmp(Trigger_Select, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chan);	// Software trigger
	}
	else
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Immediate Trigger
	}

	UF.Timer.Delay(200e-3);
	hw.rms_meter->measure_rms(dig_chan, Meas_Vrms_OB);

	hw.awg->stop_awg(awg_chan);

	// Datalog
	smartDatalog(Ft_Src_IB, POWER_KILO, TNum++, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms_IB, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Ft_Src_OB, POWER_KILO, TNum++, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms_OB, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);


	// **************************************************************************************
	//		Test 10Khz LPF Main Filter IN and OUT of Band
	//		ACS with Main Filter - programmable LPF is limited to 2.1V Peak output
	// **************************************************************************************
	double Fco_Main_lpf = 10.0e3;
	Fs_s = Fs_LF_Tone;
	Ff_Src = Fs_s  / NUM_SRC_SAMPLES;			// Fourier Frequency for Dlog
	Ft_Src_IB = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog

	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	lpf_usage = AWG_LPF_RECONSTRUCTION;
	hw.awg->set_filter_lpf(awg_chan, Fco_Main_lpf, lpf_usage);		// Sets ACS_MAIN_FILTER - Programmable 10->200Khz LPF

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	if (0 == strcmp(Trigger_Select, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chan);	// Software trigger
	}
	else
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Immediate Trigger
	}

	UF.Timer.Delay(200e-3);
	hw.rms_meter->measure_rms(dig_chan, Meas_Vrms_IB);

	hw.awg->stop_awg(awg_chan);

// Test Main Filter OUT of Band
	Fs_s = Fs_HF_Tone;
	Ft_Src_OB = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chan, desired_sample_rate_src, actual_sample_rate_src);

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	if (0 == strcmp(Trigger_Select, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chan);	// Software trigger
	}
	else
	{
		hw.awg->start_awg(awg_chan, hTriggerSource);	// Immediate Trigger
	}

	UF.Timer.Delay(200e-3);
	hw.rms_meter->measure_rms(dig_chan, Meas_Vrms_OB);

	hw.awg->stop_awg(awg_chan);

	// Datalog
	smartDatalog(Ft_Src_IB, POWER_KILO, TNum++, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms_IB, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Ft_Src_OB, POWER_KILO, TNum++, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms_OB, POWER_UNIT, TNum++, dig_chan, DATALOG_AVG, 1);

	// Reset
	hw.awg->disconnect_awg(awg_chan);
	hw.rms_meter->disconnect_meter(dig_chan);

	hw.vi->set_dc(pin.K1_CBIT, relay_open_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);

}
