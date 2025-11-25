//==============================================================================
// ACS_Filter_Shmoo.cpp (User function)
//
//	void ACS_Filter_Shmoo_user_init(test_function& func)
//	void ACS_Filter_Shmoo(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ACS_Filter_Shmoo.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void ACS_Filter_Shmoo_user_init(test_function& func)
{
	ACS_Filter_Shmoo_params *ours;
	ours = (ACS_Filter_Shmoo_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ACS_Filter_Shmoo(test_function& func)
{
	// The two lines below must be the first two in the function.
	ACS_Filter_Shmoo_params *ours;
	ours = (ACS_Filter_Shmoo_params *)func.params;

const int    NUM_SRC_SAMPLES = 16384; //32767;
const int    MSR_SAMPLE_COUNT = 10;

	char	Clock_Select[20] = {"INTERNAL"};
	char	Trigger_Select[20] = {"IMMEDIATE"};

	int	awg_chan = pin.ACS_OUT,
		awg_chans = pin_group.ACS_OUT_W_SYNCS,
		dig_chan = pin.RMS_IN1;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);
	msDouble Ft_Src(awg_chan), Ff_Src(awg_chan);

	double Ampl_Vp  = ours->Source_Amp;	// Peak Amplitude
	double Ampl_Vpp = Ampl_Vp * 2.0;

	double common_offset = 0.0;

	if (Initialize_DSP)
	{
		hw.ACS->initialize(alias.ACS_Alias);
		hw.awg->release_all_waveforms(awg_chan);
	}

	// Load waveform
	char src_wave_name[MAX_PATH];
	//strcpy(wave_name, "Sine_09975kHz");		// "Sine_1kHz"
	strcpy(src_wave_name, "Sine_Shmoo");

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chans, N_s, RRECT, src_wave_name);

	// Sinewave Parameters
	double src_offset = 0.0;
	double src_phase = 0.0;
	double temp;
	int M_s = ours->M_Bin;

	// Create SineWave
	for (int i = 0; i < int(N_s); i++)
	{
		temp = src_offset + Ampl_Vp * sin(2 * PI * i * M_s / N_s + src_phase);	// Waveform Data is upper 12 bits of 16 bit memory 
		START_SERIALIZATION
			source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
		END_SERIALIZATION
	}

	// Load waveform from file
	char wave_name[MAX_PATH], wave_path[MAX_PATH];
	strcpy(wave_name, ours->Source_Waveform);
	strcpy(wave_path, wave_name);
	strcat(wave_path, ".awav");

	//Load_WaveformFile(awg_chans, N_s, wave_path);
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

	// Connect Loadboard Signal Paths
	//hw.vi->enable_alarm_checking();
	hw.vi->clear_alarm_status(pin_group.XVI_RELAY_ALL);

	hw.vi->disable_alarm_checking();

	hw.vi->set_dc(pin.K1_CBIT, relay_set_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);
	//hw.vi->did_alarm_occur(pin_group.RELAY_ALL, alarm_status);

	// Setup ACS
	double Fs_s = ours->Fs_Src, Fco;
	//Fs_s = 2e3;
	Ff_Src = Fs_s  / NUM_SRC_SAMPLES;			// Fourier Frequency for Dlog
	Ft_Src = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog
	Fco    = 50e3; //(Fs_s * M_s) / NUM_SRC_SAMPLES * 1.1;					//50000.0;
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION;						// Sets ACS_MAIN_FILTER - Programmable 10->200Khz LPF
	// For best results, program the output Amplitude and Offset to 0.0V.
	// And select the appropriate filter prior to connecting the output.
	hw.awg->set_output(awg_chan, 0.0, 0.0);
	hw.awg->set_filter_none(awg_chan);
	//hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);

	hw.awg->connect_awg(awg_chan);
	//hw.awg->connect_awg(pin_group.ACS_SYNC_ALL);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	// Setup ACS Trigger Source from software start immediate
	//hw.awg->config_trigger_source_software(false, hTriggerSource);	
//	hw.awg->config_trigger_source_software(true, hTriggerSource);	// Software Trigger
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
	
	lpf_usage = AWG_LPF_RECONSTRUCTION;
	// Set Low Pass Filter
	//double Fco_val, F_3db, Fbp = 196e3, Fbp_3dB = 1.0;
	//hw.awg->set_filter_none(awg_chan);
	//hw.awg->set_filter_band_pass(awg_chan, Fbp, Fbp_3dB);	// Sets ACS_LC_FILTER BandPass

	//hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);		// Sets ACS_MAIN_FILTER - Programmable 10->200Khz LPF
	//msDouble Fco_get(awg_chan);
	//hw.awg->get_lpf_filter(awg_chan, Fco_get);
	//Fco_get.get_site_pin_sample_value(1, awg_chan, 0, &Fco_val);
	//printf("\n %s %f \n", "ACS Programmable Filter frequency =", Fco_val);

	Fco = 10000.0;
	hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);		// Sets ACS_MAIN_FILTER - Programmable 10->200Khz LPF
	//hw.awg->get_lpf_filter(awg_chan, Fco_get);

	//Fco = 200000.0;
//	hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);		// Sets ACS_MAIN_FILTER - Programmable 10->200Khz LPF
	//hw.awg->get_lpf_filter(awg_chan, Fco_get);

	////hw.ACS->set_filter_100_kHz(alias.ACS_Alias, 100e3);		// Sets ACS_100K_FILTER - 100Khz LPF
	//Fco = 100e3;
	////hw.ACS->set_filter_500_kHz(alias.ACS_Alias, 500e3);		// Sets ACS_BASE_FILTER	- 500Khz LPF
	//Fco = 100e3;
	//lpf_usage = AWG_LPF_NOISE_REDUCTION;
	//hw.awg->set_filter_lpf(awg_chan, Fco, lpf_usage);		// Sets Fixed LPF
	//hw.awg->get_lpf_filter(awg_chan, Fco_get);
	//Fco_get.get_site_pin_sample_value(1, awg_chan, 0, &Fco_val);
	//printf("\n %s %f \n", "ACS Fixed Filter frequency =", Fco_val);

	//msDouble Fco_3db(awg_chan);
	//hw.awg->get_band_pass_filter(awg_chan, Fco_get, Fco_3db);
	//Fco_get.get_site_pin_sample_value(1, awg_chan, 0, &Fco_val);
	//Fco_3db.get_site_pin_sample_value(1, awg_chan, 0, &F_3db);

	//printf("\n %s %f \n", "ACS BandPass Filter frequency =", Fco_val);
	//printf("\n %s %f \n", "ACS Bandpass Filter 3dB =", F_3db);

	hw.awg->select_waveform(awg_chans, src_wave_name);

	// Setup RMS Meter
	hw.rms_meter->connect_meter(dig_chan);
	hw.rms_meter->setup_dc_coupled_measurement(dig_chan, 10.0);
	hw.rms_meter->set_sample_count(dig_chan, MSR_SAMPLE_COUNT);

	msDouble Meas_Vrms(dig_chan);

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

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

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);
	hw.awg->disconnect_awg(awg_chan);
	hw.awg->disconnect_awg(pin_group.ACS_SYNC_ALL);
	hw.rms_meter->disconnect_meter(dig_chan);

	// Datalog
	smartDatalog(Ff_Src, POWER_UNIT, 1, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Ft_Src, POWER_KILO, 2, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);

// Calculate 3dB
// Gain_dB	= 20 * log(Vout / Vin)
// GainF	= 10^(gain_db / 20)

	// Reset
	hw.vi->set_dc(pin.K1_CBIT, relay_open_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);



}
