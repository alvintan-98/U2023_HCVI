//==============================================================================
// ACS_DC_Out.cpp (User function)
//
//	void ACS_DC_Out_user_init(test_function& func)
//	void ACS_DC_Out(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ACS_DC_Out.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void ACS_DC_Out_user_init(test_function& func)
{
	ACS_DC_Out_params *ours;
	ours = (ACS_DC_Out_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ACS_DC_Out(test_function& func)
{
	// The two lines below must be the first two in the function.
	ACS_DC_Out_params *ours;
	ours = (ACS_DC_Out_params *)func.params;

const int    NUM_SRC_SAMPLES = 16384;
const int    NUM_MSR_SAMPLES = 200; //1024;

	char	Clock_Select[20] = {"INTERNAL"};
	char	Trigger_Select_Src[20] = {"IMMEDIATE"};
	char	Trigger_Select_Msr[20] = {"INTERNAL"};
	char	Waveform_Select[20] = {"DC"};		// DC

	int	awg_chan = pin.ACS_OUT,
		awg_chans = pin_group.ACS_OUT_W_SYNCS,
		dig_chan = pin.XVI_INS;					// XVI digitizer needs to be on Sense pin
 
	msBool	awgstatus(awg_chan), awgclipped(awg_chan);
	msDouble Ft_Src(awg_chan), Ff_Src(awg_chan);

	double Ampl_Vp  = ours->Full_Scale_level_1V_Range;	// DC Amplitude
	double Ampl_Vpp = Ampl_Vp * 2.0;
	double WaitTime = 25e-3;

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
	strcpy(src_wave_name, "DC");

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chans, N_s, RRECT, src_wave_name);

	for (int i = 0; i < int(N_s); i++)
	{
		for ( int SiteI = FIRST_SITE; SiteI <= LAST_SITE; ++SiteI ) {
			if ( IsSiteActive(SiteI) ) {
				source_data.set_site_pin_sample_value(SiteI, awg_chan, i, Ampl_Vp);
			}
		}
	}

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

	hw.vi->set_dc(pin.K2_CBIT, relay_set_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);

	// Setup ACS
	double Fs_s = ours->Fs_Src;
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION;						// Sets ACS_MAIN_FILTER - Programmable 10->200Khz LPF
	// For best results, program the output Amplitude and Offset to 0.0V.
	// And select the appropriate filter prior to connecting the output.
	hw.awg->set_output(awg_chan, 0.0, 0.0);
	hw.awg->set_filter_none(awg_chan);
	hw.awg->connect_awg(awg_chan);
	hw.awg->connect_awg(pin_group.ACS_SYNC_ALL);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	if (0 == strcmp(Trigger_Select_Src, "SOFTWARE"))	// Check trigger source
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
	
	// Setup XVI Digitizer
	hw.vi->set_dc(pin_group.XVI_IN_ALL, 0.0, 2.0,  1.5e-3, 2.0e-3);
	hw.vi->connect(pin_group.XVI_IN_ALL);
	hw.XVI->enable_voltmeter_mode_mask(alias.XVI_Alias, XVI_CHANNEL_3);

	// Define Capture Waveform
	char cap_wf_name[20] = "xvi_1k_dc_cap"; 
	hw.dig->define_waveform(dig_chan, cap_wf_name, NUM_MSR_SAMPLES);

	// Define Waveform Capture parameters
	msDouble Meas_DC_Pos(dig_chan, NUM_MSR_SAMPLES);
	msDouble Meas_DC_Neg(dig_chan, NUM_MSR_SAMPLES);
	msDouble Meas_DC_Zero(dig_chan, NUM_MSR_SAMPLES);
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	// Setup XVI Clock Source
	double Fs_m = 100e3;
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Program trigger source
	{
		hw.dig->config_clock_source_internal(hClkrMeasure);
		hw.dig->set_ref_clock(dig_chan, cap_wf_name, hClkrMeasure);
	}
	else
	{
		hw.dig->config_clock_source_external(pin.XVI_EXT_CLK, Fs_m, hClkrMeasure);
		hw.dig->set_ref_clock(dig_chan, cap_wf_name, hClkrMeasure);
	}

	// Setup XVI Trigger Source
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = false;		// Delayed
	double					holdoff = 0.00;		// Holdoff
	double					delay = 0.00;		// Delay
	double	timeout = NUM_MSR_SAMPLES / Fs_m * 1.5;	

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);
	}
	else
	{
		hw.dig->config_trigger_source_external(pin.XVI_EXT_CLK, DIG_TRIGGER_EDGE_RISING, 1.0, hTriggerMeasure);
	}

	// Setup XVI Measure filter to OFF
	hw.dig->set_filter_none(dig_chan);

	// Setup XVI Capture Type to Current
	hw.dig->select_capture_type(dig_chan, cap_wf_name, DIG_CT_VOLTAGE);

	// Setup XVI Sample Rate
	msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan);	
	desired_sample_rate_msr = Fs_m;
	hw.dig->set_sample_rate(dig_chan, cap_wf_name, desired_sample_rate_msr, actual_sample_rate_msr);

	// Setup XVI Input Range
	hw.dig->set_range(dig_chan, cap_wf_name, Ampl_Vp*1.1);

	// Select XVI capture waveform
	hw.dig->select_waveform(dig_chan, cap_wf_name);

	// ******************************************************************************
	// Measure Pos Full Scale Output 1V Range
	// hw.awg->set_dc_output(awg_chan, Ampl_Vp, 0.0);	// This works as well
	hw.awg->set_dc_output(awg_chan, 0.0, Ampl_Vp);
	UF.Timer.Delay(WaitTime);

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}
	else{
		// Start digital pattern to clock XVI
		UF.Timer.Delay(timeout);
	}
	//StartTimer(0);
	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_DC_Pos, ms_wf_status, &ms_wf_valid);
	//PrintTimer(0, "XVI readback");
	if (StoreWaveforms){
		SaveFile("XVI DC Positive", Meas_DC_Pos);
	}

	// Returns the XVI waveform status  - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);
	// Stop digitizer if capture not complete
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(1e-3);
	}

// Try Measure Average APIs
	//msDouble Meas_DC_Avg(dig_chan, NUM_MSR_SAMPLES);	
	//MEASURE_AVERAGE_e = DO_NOT_MEASURE_AVERAGE = false,
	//MEASURE_AVERAGE,
	//hw.vi->measure_voltage(dig_chan, Meas_DC_Avg, 10e-3, MEASURE_AVERAGE);	// MEASURE_AVERAGE_e measure_average
//	hw.vi->measure_average_voltage(dig_chan, Meas_DC_Avg, 10e-3);

	// Measure Neg Full Scale Output 1V Range
	// hw.awg->set_dc_output(awg_chan, -Ampl_Vp, 0.0);
	hw.awg->set_dc_output(awg_chan, 0.0, -Ampl_Vp);
	UF.Timer.Delay(WaitTime);

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}
	else{
		// Start digital pattern to clock XVI
		UF.Timer.Delay(timeout);
	}

	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_DC_Neg, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status  - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);
	// Stop digitizer if capture not complete
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(1e-3);
	}

	// Measure 0V Output 1V Range
	hw.awg->set_dc_output(awg_chan, 0.0, 0.0);
	UF.Timer.Delay(WaitTime);

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}
	else{
		// Start digital pattern to clock XVI
		UF.Timer.Delay(timeout);
	}

	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_DC_Zero, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status  - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);
	// Stop digitizer if capture not complete
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(1e-3);
	}

	// Datalog 1V Range
	smartDatalog(Meas_DC_Pos, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_DC_Neg, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_DC_Zero, POWER_MILLI, 3, dig_chan, DATALOG_AVG, 1);

	// ******************************************************************************
	// Measure Pos Full Scale Output 10V Range
	Ampl_Vp  = ours->Full_Scale_level_10V_Range;	// DC Amplitude

	// Setup XVI Input Range
	hw.dig->set_range(dig_chan, cap_wf_name, Ampl_Vp*1.1);

	hw.awg->set_dc_output(awg_chan, 0.0, Ampl_Vp);
	UF.Timer.Delay(WaitTime);

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}
	else{
		// Start digital pattern to clock XVI
		UF.Timer.Delay(timeout);
	}

	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_DC_Pos, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status  - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);
	// Stop digitizer if capture not complete
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(1e-3);
	}

	// Measure Neg Full Scale Output 10V Range
	hw.awg->set_dc_output(awg_chan, 0.0, -Ampl_Vp);
	UF.Timer.Delay(WaitTime);

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}
	else{
		// Start digital pattern to clock XVI
		UF.Timer.Delay(timeout);
	}

	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_DC_Neg, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status  - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);
	// Stop digitizer if capture not complete
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(1e-3);
	}

	// Measure 0V Output 10V Range
	hw.awg->set_dc_output(awg_chan, 0.0, 0.0);
	UF.Timer.Delay(WaitTime);

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}
	else{
		// Start digital pattern to clock XVI
		UF.Timer.Delay(timeout);
	}

	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_DC_Zero, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status  - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);
	// Stop digitizer if capture not complete
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(1e-3);
	}
	hw.awg->stop_awg(awg_chan);

	// Datalog 10V Range
	smartDatalog(Meas_DC_Pos, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_DC_Neg, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Meas_DC_Zero, POWER_MILLI, 6, dig_chan, DATALOG_AVG, 1);

	// ******************************************************************************
	//				DC Output using Waverform Memory
	// ******************************************************************************
	// Measure Pos Full Scale Output 10V Range
	Ampl_Vp  = ours->Full_Scale_level_10V_Range;	// DC Amplitude

	// Start Waveform
	hw.awg->select_waveform(awg_chans, src_wave_name);

	hw.awg->set_output(awg_chan, 0.0, Ampl_Vp);
	UF.Timer.Delay(WaitTime);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	if (0 == strcmp(Trigger_Select_Src, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chans, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chans);	// Software trigger
	}
	else
	{
		hw.awg->start_awg(awg_chans, hTriggerSource);	// Immediate Trigger
	}

	UF.Timer.Delay(200e-3);

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}
	else{
		// Start digital pattern to clock XVI
		UF.Timer.Delay(timeout);
	}

	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_DC_Pos, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status  - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

	// Stop digitizer if capture not complete
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(1e-3);
	}

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);

	// Datalog ACS Mem Source on Pos Fs Range
	smartDatalog(Meas_DC_Pos, POWER_UNIT, 7, dig_chan, DATALOG_AVG, 1);

	// ******************************************************************************
	// Measure Neg Full Scale Output 10V Range
	Ampl_Vp  = -ours->Full_Scale_level_10V_Range;	// DC Amplitude

	// Start Waveform
	hw.awg->select_waveform(awg_chans, src_wave_name);

	hw.awg->set_output(awg_chan, 0.0, Ampl_Vp);
	UF.Timer.Delay(WaitTime);

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	if (0 == strcmp(Trigger_Select_Src, "SOFTWARE"))	// Check trigger source
	{
		hw.awg->start_awg(awg_chans, hTriggerSource);	// Software Trigger
		hw.awg->trigger(awg_chans);	// Software trigger
	}
	else
	{
		hw.awg->start_awg(awg_chans, hTriggerSource);	// Immediate Trigger
	}

	UF.Timer.Delay(200e-3);

	if (0 == strcmp(Trigger_Select_Msr, "INTERNAL"))	// Check trigger source
	{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}
	else{
		// Start digital pattern to clock XVI
		UF.Timer.Delay(timeout);
	}

	// Read XVI capture waveform
	hw.dig->read_waveform(dig_chan, cap_wf_name, timeout, Meas_DC_Neg, ms_wf_status, &ms_wf_valid);

	// Returns the XVI waveform status  - Optional -
	hw.dig->query_waveform(dig_chan, cap_wf_name, ms_wf_status, &ms_not_captured);

	// Stop digitizer if capture not complete
	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		UF.Timer.Delay(1e-3);
	}

	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chan);

	// Datalog ACS Mem Source on Neg Fs Range
	smartDatalog(Meas_DC_Neg, POWER_UNIT, 8, dig_chan, DATALOG_AVG, 1);

	hw.awg->disconnect_awg(awg_chan);
	hw.awg->disconnect_awg(pin_group.ACS_SYNC_ALL);
	hw.vi->disconnect(pin_group.XVI_IN_ALL);

	// Reset
	hw.vi->set_dc(pin.K2_CBIT, relay_open_level, 12.0,  20e-3, 50e-3);
	UF.Timer.Delay(1e-3);


}
