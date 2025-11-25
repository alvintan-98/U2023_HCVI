//==============================================================================
// Redo_Dig_Power_Meas.cpp (User function)
//
//	void Redo_Dig_Power_Meas_user_init(test_function& func)
//	void Redo_Dig_Power_Meas(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Redo_Dig_Power_Meas.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Redo_Dig_Power_Meas_user_init(test_function& func)
{
	Redo_Dig_Power_Meas_params *ours;
	ours = (Redo_Dig_Power_Meas_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Redo_Dig_Power_Meas(test_function& func)
{
	// The two lines below must be the first two in the function.
	Redo_Dig_Power_Meas_params *ours;
	ours = (Redo_Dig_Power_Meas_params *)func.params;

	int VSX_Dig_MVchan = pin.VSX1_F_A, VSX_Dig_MIchan = pin.VSX1_F_A;
	int i, site, NumSamples = 1000;	// Check This with 1000 samples
	double power, meas_result_v, meas_result_i, irange = 2.0e-3, vrange = 125, Rload = 50e3;
	double MinLim = ((ours->force_voltage/Rload)*ours->force_voltage)*0.95, MaxLim = ((ours->force_voltage/Rload)*ours->force_voltage)*1.05;
	UINT16 filter_mask = 0x05;

	msDouble Meas_Power(VSX_Dig_MVchan, NumSamples);

	char cap_wv_name[20] = "vsx_1k_capv", cap_wi_name[20] = "vsx_1k_capi"; 
//	hw.dig->define_waveform(VSX_Dig_MVchan, cap_wv_name, NumSamples);
//	hw.dig->define_waveform(VSX_Dig_MIchan, cap_wi_name, NumSamples);
	hw.dig->release_all_waveforms(VSX_Dig_MVchan);
	hw.dig->release_all_waveforms(VSX_Dig_MIchan);

//	msWaveForm cap_datav(VSX_Dig_MVchan, NumSamples, RRECT, "cap_data_volts");
//	msWaveForm cap_datai(VSX_Dig_MIchan, NumSamples, RRECT, "cap_data_current");
	msDouble cap_data_dblv(VSX_Dig_MVchan, NumSamples);
	msDouble cap_data_dbli(VSX_Dig_MIchan, NumSamples);
	msUShort wf_status_mv(VSX_Dig_MVchan), wf_status_mi(VSX_Dig_MIchan);
	msBool   wf_valid_mv(VSX_Dig_MVchan), wf_valid_mi(VSX_Dig_MIchan);
	msUInt   not_captured_mv(VSX_Dig_MVchan), not_captured_mi(VSX_Dig_MIchan);

	msDouble vresult(VSX_Dig_MVchan, NumSamples);
	msDouble iresult(VSX_Dig_MVchan, NumSamples);
	msDouble Meas_Power_125V(VSX_Dig_MVchan, NumSamples);

	hw.VSX->disable_measure_filter(alias.Slot_17_VSX, filter_mask);

	// Setup VSX Clock Source to internal
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
//	hw.dig->config_clock_source_internal(hClkrMeasure);
//	hw.dig->set_ref_clock(VSX_Dig_MVchan, cap_wv_name, hClkrMeasure);
//	hw.dig->set_ref_clock(VSX_Dig_MIchan, cap_wi_name, hClkrMeasure);

	// Setup VSX Trigger Source to come from trigger() API
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true;		// Delayed
	double					holdoff = 0.0;		// Holdoff
	double					delay = 0.00;		// Delay

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

//	hw.dig->select_capture_type(VSX_Dig_MVchan, cap_wv_name, DIG_CT_VOLTAGE);
//	hw.dig->select_capture_type(VSX_Dig_MIchan, cap_wi_name, DIG_CT_CURRENT);

	// Setup VSX Sample Rate
	double Fs = 200e3;		// Fs Max Vmeter = 4.98uS, Imeter = 49.98uS
	double Fs_IMeter = 20e3;
	msDouble desired_sample_rate_msrv(VSX_Dig_MVchan), actual_sample_rate_msrv(VSX_Dig_MVchan);
	msDouble desired_sample_rate_msri(VSX_Dig_MIchan), actual_sample_rate_msri(VSX_Dig_MIchan);
	desired_sample_rate_msrv = Fs;
	desired_sample_rate_msri = Fs_IMeter;
//	hw.dig->set_sample_rate(VSX_Dig_MVchan, cap_wv_name, desired_sample_rate_msrv, actual_sample_rate_msrv);
//	hw.dig->set_sample_rate(VSX_Dig_MIchan, cap_wi_name, desired_sample_rate_msri, actual_sample_rate_msri);

	// Setup VSX Input Range
//	hw.dig->set_range(VSX_Dig_MVchan, cap_wv_name, vrange);	// 125 or 1250V
//	hw.dig->set_range(VSX_Dig_MIchan, cap_wi_name, irange);	// 20ua, 200ua, 2ma, 10ma

	hw.vi->set_bandwidth(VSX_Dig_MVchan, 400);

	// Setup VSX Measure filter ON
	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_NOISE_REDUCTION; //DIG_LPF_ANTIALIAS is not valid; 
	double Fco_VSX = 5000.0;
//	hw.dig->set_filter_lpf(VSX_Dig_MVchan, cap_wv_name, Fco_VSX, lpf_usage_msr);
//	hw.VSX->disable_measure_filter(alias.Slot_17_VSX, filter_mask);  
//	hw.dig->set_filter_none(VSX_Dig_MVchan, cap_wv_name);
//	hw.VSX->enable_measure_filter(alias.Slot_17_VSX, filter_mask);
//	hw.dig->set_filter_lpf(VSX_Dig_MVchan, cap_wv_name, Fco_VSX, lpf_usage_msr);
//	hw.dig->set_filter_none(VSX_Dig_MVchan, cap_wv_name);

	// Select VSX capture waveform
	hw.dig->select_waveform(VSX_Dig_MVchan, cap_wv_name);
	hw.dig->select_waveform(VSX_Dig_MIchan, cap_wi_name);

//	hw.dig->set_filter_lpf(VSX_Dig_MVchan, cap_wv_name, Fco_VSX, lpf_usage_msr);
//	hw.dig->set_filter_none(VSX_Dig_MVchan, cap_wv_name);

	hw.vi->connect(VSX_Dig_MVchan);

	hw.relay->close(pin.k105_205);	//connect VSX channel 1 to Bus
	hw.relay->close(pin.k102_202);	//connect Bus to 50Kohm load
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(VSX_Dig_MVchan, ours->force_voltage, vrange, -irange, irange);
	UF.Timer.Delay(ours->delay);

	// Set capture timeout to 1.5 * the Unit Test Period of expected waveform
	double	timeout = NumSamples / Fs_IMeter * 1.5;

	if (delayed){
		// generate vsx dig_chan sw trigger
		hw.dig->capture(VSX_Dig_MVchan, cap_wv_name, hTriggerMeasure);
		hw.dig->capture(VSX_Dig_MIchan, cap_wi_name, hTriggerMeasure);
		hw.dig->trigger(VSX_Dig_MVchan);
	}
	else{
		hw.dig->capture(VSX_Dig_MVchan, hTriggerMeasure);
		hw.dig->capture(VSX_Dig_MIchan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}

	// Read VSX capture waveform
	timerstart = UF.Timer.GetTimeMarker(0);	// Start timer 
	hw.dig->read_waveform(VSX_Dig_MVchan, cap_wv_name, timeout, cap_data_dblv, wf_status_mv, &wf_valid_mv);
	hw.dig->read_waveform(VSX_Dig_MIchan, cap_wi_name, 0.0, cap_data_dbli, wf_status_mi, &wf_valid_mi);
	timerdelta  = UF.Timer.ElapsedTime(timerstart);
	printf("\n %s %f %s %d \n", "VSX Readback time =", timerdelta, "Num Samples =", NumSamples);

	// Returns the VSX waveform status and clipped status - Optional -
	hw.dig->query_waveform(VSX_Dig_MVchan, cap_wv_name, wf_status_mv, &not_captured_mv);
	hw.dig->query_waveform(VSX_Dig_MIchan, cap_wi_name, wf_status_mi, &not_captured_mi);

	hw.vi->force_v(VSX_Dig_MVchan, 0, vrange, -irange, irange);
	UF.Timer.Delay(ours->delay);

// Set original method
	hw.vi->force_v(VSX_Dig_MVchan, ours->force_voltage/2, vrange, -irange, irange);
	UF.Timer.Delay(ours->delay);
	UF.Timer.Delay(20e-3);
	hw.vi->measure_dc(VSX_Dig_MVchan, vrange, irange, 200e-6, vresult, iresult);
	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		for (i = 0; i < NumSamples; i++)
		{
			iresult.get_site_pin_sample_value(site, VSX_Dig_MVchan, i, &meas_result_i);
			vresult.get_site_pin_sample_value(site, VSX_Dig_MVchan, i, &meas_result_v);
			power = meas_result_i * meas_result_v;
			Meas_Power_125V.set_site_pin_sample_value(site, VSX_Dig_MVchan, i, power);
		}
	}
	hw.vi->force_v(VSX_Dig_MVchan, 0, vrange, -irange, irange);
	UF.Timer.Delay(ours->delay);

// Redo with digitize
	// Select VSX capture waveform
	hw.dig->select_waveform(VSX_Dig_MVchan, cap_wv_name);
	hw.dig->select_waveform(VSX_Dig_MIchan, cap_wi_name);

	hw.vi->force_v(VSX_Dig_MVchan, ours->force_voltage, vrange, -irange, irange);
	UF.Timer.Delay(ours->delay);

	if (delayed){
		// generate vsx dig_chan sw trigger
		hw.dig->capture(VSX_Dig_MVchan, cap_wv_name, hTriggerMeasure);
		hw.dig->capture(VSX_Dig_MIchan, cap_wi_name, hTriggerMeasure);
		hw.dig->trigger(VSX_Dig_MVchan);
	}
	else{
		hw.dig->capture(VSX_Dig_MVchan, hTriggerMeasure);
		hw.dig->capture(VSX_Dig_MIchan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}

// Read VSX capture waveform
	hw.dig->read_waveform(VSX_Dig_MVchan, cap_wv_name, timeout, cap_data_dblv, wf_status_mv, &wf_valid_mv);
	hw.dig->read_waveform(VSX_Dig_MIchan, cap_wi_name, 0.0, cap_data_dbli, wf_status_mi, &wf_valid_mi);

	hw.vi->force_v(VSX_Dig_MVchan, 0, vrange, -irange, irange);
	UF.Timer.Delay(ours->delay);

	hw.relay->open(pin.k105_205);	//disconnect VSX from Bus
	hw.relay->open(pin.k102_202);	//disconnect 50Kohm load
	UF.Timer.Delay(5e-3);

	if (not_captured_mv != 0){
		hw.dig->stop(VSX_Dig_MVchan);
		UF.Timer.Delay(1e-3);
	}

	if (StoreWaveforms){
		SaveFile(cap_wv_name, cap_data_dblv);
		SaveFile(cap_wi_name, cap_data_dbli);
	}

	hw.vi->force_v(VSX_Dig_MVchan, 0, vrange, -irange, irange);
	hw.vi->disconnect(VSX_Dig_MVchan);

	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		for (i = 0; i < NumSamples; i++)
		{
			cap_data_dbli.get_site_pin_sample_value(site, VSX_Dig_MVchan, i, &meas_result_i);
			cap_data_dblv.get_site_pin_sample_value(site, VSX_Dig_MVchan, i, &meas_result_v);
			power = meas_result_i * meas_result_v;
			Meas_Power.set_site_pin_sample_value(site, VSX_Dig_MVchan, i, power);
		}
		SetSubtestLimitMinMaxDouble(1, site, 1, MinLim, MaxLim);
	}

	smartDatalog(Meas_Power,  POWER_MILLI, 1, VSX_Dig_MVchan, DATALOG_AVG, 7); 

}
