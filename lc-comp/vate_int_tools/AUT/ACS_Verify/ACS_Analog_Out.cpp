//==============================================================================
// ACS_Analog_Out.cpp (User function)
//
//	void ACS_Analog_Out_user_init(test_function& func)
//	void ACS_Analog_Out(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ACS_Analog_Out.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void ACS_Analog_Out_user_init(test_function& func)
{
	ACS_Analog_Out_params *ours;
	ours = (ACS_Analog_Out_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ACS_Analog_Out(test_function& func)
{
	// The two lines below must be the first two in the function.
	ACS_Analog_Out_params *ours;
	ours = (ACS_Analog_Out_params *)func.params;

const int    NUM_SRC_SAMPLES = 32768;
const int    MSR_SAMPLE_COUNT = 10;

	char	Clock_Select[20] = {"INTERNAL"};
	char	Trigger_Select[20] = {"IMMEDIATE"};

	int	awg_chan = pin.ACS_OUT,
		awg_chans = pin_group.ACS_OUT_W_SYNCS,
		dig_chan = pin.RMS_IN1;

	msBool	awgstatus(awg_chan), awgclipped(awg_chan);
	msDouble Ft_Src(awg_chan), Ff_Src(awg_chan);

	double Ampl_Vp  = ours->Source_Amp_Max;	// Peak Amplitude
	double Ampl_Vpp = Ampl_Vp * 2.0;

	double common_offset = 0.0;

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


	// Load waveform
	char src_wave_name[MAX_PATH];
	strcpy(src_wave_name, "Sine1Mhz");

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
		for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
			if ( IsSiteActive(SiteI) ) {
				source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
			}
		}
	}

	// Load waveform from file
	char wave_name[MAX_PATH], wave_path[MAX_PATH];
	strcpy(wave_name, ours->Source_Waveform);
	strcpy(wave_path, wave_name);
	strcat(wave_path, ".awav");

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

	// Connect Loadboard Signal Paths
	hw.vi->clear_alarm_status(pin_group.XVI_RELAY_ALL);
	hw.vi->disable_alarm_checking();

	hw.vi->set_dc(pin.K1_CBIT, relay_set_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);

	// Setup ACS
	double Fs_s = ours->Fs_Src, Fco;
	Ff_Src = Fs_s  / NUM_SRC_SAMPLES;			// Fourier Frequency for Dlog
	Ft_Src = (Fs_s * M_s) / NUM_SRC_SAMPLES;	// Test Frequency for Dlog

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

	// Setup RMS Meter
	msDouble Meas_Vrms_Max(dig_chan), Meas_Vrms_Min(dig_chan);
	hw.rms_meter->connect_meter(dig_chan);
	hw.rms_meter->set_sample_count(dig_chan, MSR_SAMPLE_COUNT);

	if (Ampl_Vp >= 7){
		hw.rms_meter->setup_dc_coupled_measurement(dig_chan, Ampl_Vp*2.);	// To Prevent Hi Frequency Clipping of RMS meter
	}
	else {
		hw.rms_meter->setup_dc_coupled_measurement(dig_chan, Ampl_Vp);
	}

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
	hw.rms_meter->measure_rms(dig_chan, Meas_Vrms_Max);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);

	// Test Min Output 
	Ampl_Vp  = ours->Source_Amp_Min;	// Peak Amplitude
	Ampl_Vpp = Ampl_Vp * 2.0;

	// Setup RMS Meter
	hw.rms_meter->setup_dc_coupled_measurement(dig_chan, Ampl_Vp);

	// Start Waveform
	hw.awg->set_output(awg_chan, Ampl_Vpp, common_offset);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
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
	hw.rms_meter->measure_rms(dig_chan, Meas_Vrms_Min);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);
	hw.awg->disconnect_awg(awg_chan);
	hw.awg->disconnect_awg(pin_group.ACS_SYNC_ALL);
	hw.rms_meter->disconnect_meter(dig_chan);


	// Datalog
	smartDatalog(Ff_Src, POWER_UNIT, 1, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Ft_Src, POWER_KILO, 2, awg_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms_Max, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_Vrms_Min, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);

	// Reset
	hw.vi->set_dc(pin.K1_CBIT, relay_open_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);



}
