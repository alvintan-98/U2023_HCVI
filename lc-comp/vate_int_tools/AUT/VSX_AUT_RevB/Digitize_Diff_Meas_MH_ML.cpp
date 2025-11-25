//==============================================================================
// Digitize_Diff_Meas_MH_ML.cpp (User function)
//
//	void Digitize_Diff_Meas_MH_ML_user_init(test_function& func)
//	void Digitize_Diff_Meas_MH_ML(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Digitize_Diff_Meas_MH_ML.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Digitize_Diff_Meas_MH_ML_user_init(test_function& func)
{
	Digitize_Diff_Meas_MH_ML_params *ours;
	ours = (Digitize_Diff_Meas_MH_ML_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Digitize_Diff_Meas_MH_ML(test_function& func)
{
	// The two lines below must be the first two in the function.
	Digitize_Diff_Meas_MH_ML_params *ours;
	ours = (Digitize_Diff_Meas_MH_ML_params *)func.params;

	int VSX_Src_chan = pin.VSX1_F_A;
	int VSX_Dig_MVchan = pin.VSX1_MH_A, VSX_Diff_chan = pin.VSX1_ML_A, VSX_Dig_MIchan = pin.VSX1_F_A;
	int i, site, NumSamples = 512;
	double power, meas_result_v, meas_result_i, irange = 200e-6, vrange = 125, Rload = 300e3;
	double MinLimV = (ours->force_voltage)*0.975, MaxLimV = (ours->force_voltage) * 1.025;
	double MinLim = ((ours->force_voltage/Rload)*ours->force_voltage)*0.95, MaxLim = ((ours->force_voltage/Rload)*ours->force_voltage)*1.05;
	msDouble Meas_Power(VSX_Dig_MVchan, NumSamples);

	char cap_wv_name[20] = "vsx_diff_capv_MH_ML", cap_wi_name[20] = "vsx_diff_capi_MH_ML"; 
	hw.dig->define_waveform(VSX_Dig_MVchan, cap_wv_name, NumSamples);
	hw.dig->define_waveform(VSX_Dig_MIchan, cap_wi_name, NumSamples);

	msWaveForm cap_datav(VSX_Dig_MVchan, NumSamples, RRECT, "cap_diff_volts");
	msWaveForm cap_datai(VSX_Dig_MIchan, NumSamples, RRECT, "cap_data_current");
	msDouble cap_data_dblv(VSX_Dig_MVchan, NumSamples);
	msDouble cap_data_dbli(VSX_Dig_MIchan, NumSamples);
	msUShort wf_status_mv(VSX_Dig_MVchan), wf_status_mi(VSX_Dig_MIchan);
	msBool   wf_valid_mv(VSX_Dig_MVchan), wf_valid_mi(VSX_Dig_MIchan);
	msUInt   not_captured_mv(VSX_Dig_MVchan), not_captured_mi(VSX_Dig_MIchan);

	// Setup VSX Clock Source to internal
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);
	hw.dig->set_ref_clock(VSX_Dig_MVchan, cap_wv_name, hClkrMeasure);
	hw.dig->set_ref_clock(VSX_Dig_MIchan, cap_wi_name, hClkrMeasure);

	// Setup VSX Trigger Source to come from trigger() API
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true;		// Delayed
	double					holdoff = 0.0;		// Holdoff
	double					delay = 0.00;		// Delay

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

	hw.dig->select_capture_type(VSX_Dig_MVchan, VSX_Diff_chan, cap_wv_name, DIG_CT_VOLTAGE_DIFF);
	hw.dig->select_capture_type(VSX_Dig_MIchan, cap_wi_name, DIG_CT_CURRENT);

	// Setup VSX Sample Rate
	double Fs = 10e3;
	msDouble desired_sample_rate_msrv(VSX_Dig_MVchan), actual_sample_rate_msrv(VSX_Dig_MVchan);
	msDouble desired_sample_rate_msri(VSX_Dig_MIchan), actual_sample_rate_msri(VSX_Dig_MIchan);
	desired_sample_rate_msrv = Fs;		// Fs Max Vmeter = 4.98uS, Imeter = 49.98uS
	desired_sample_rate_msri = Fs;
	hw.dig->set_sample_rate(VSX_Dig_MVchan, cap_wv_name, desired_sample_rate_msrv, actual_sample_rate_msrv);
	hw.dig->set_sample_rate(VSX_Dig_MIchan, cap_wi_name, desired_sample_rate_msri, actual_sample_rate_msri);

	hw.vi->set_bandwidth(VSX_Src_chan, 800);

	// Setup VSX Input Range
	hw.dig->set_range(VSX_Dig_MVchan, cap_wv_name, vrange);		// 125 or 1250V
	hw.dig->set_range(VSX_Dig_MIchan, cap_wi_name, irange);		// 20ua, 200ua, 2ma, 10ma

	// Setup VSX Measure filter ON
	// Enable filter when Fco >2.6Khz and <10.6Khz
	// Disable filter when Fco >= 10.6Khz
	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;
	double Fco_VSX = 10.0e3;
	hw.dig->set_filter_lpf(VSX_Dig_MVchan, cap_wv_name, Fco_VSX, lpf_usage_msr);
//	hw.dig->set_filter_none(VSX_Dig_MVchan, cap_wv_name);
	hw.dig->set_filter_none(VSX_Dig_MIchan, cap_wi_name);

	// Select VSX capture waveform
	hw.dig->select_waveform(VSX_Dig_MVchan, cap_wv_name);
	hw.dig->select_waveform(VSX_Dig_MIchan, cap_wi_name);

	msDouble filter_freq(VSX_Dig_MVchan), sample_rate(VSX_Dig_MVchan);
	hw.dig->get_lpf_filter(VSX_Dig_MVchan, filter_freq);
	hw.dig->get_sample_rate(VSX_Dig_MVchan, sample_rate);

//	hw.vi->set_bandwidth(VSX_Src_chan, 800);
	hw.vi->connect(VSX_Src_chan);
	hw.vi->connect(VSX_Dig_MVchan);
	hw.vi->connect(VSX_Diff_chan);

	hw.relay->close(pin.k105_205);	//connect VSX channel 1 to Bus
	hw.relay->close(pin.k103_203);	//connect Bus to 300Kohm load
	hw.relay->close(pin.U103_203);	//connect VSX MH to force  for diff measure
	hw.relay->close(pin.U104_204);	//connect VSX ML to ground for diff measure
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(VSX_Src_chan, ours->force_voltage, vrange, -irange, irange);
	UF.Timer.Delay(ours->delay);
//	hw.vi->measure_diff_voltage(pin.VSX1_MH_A, pin.VSX1_ML_A, MH_ML_result_125V, 125, 200e-6);

	// Set capture timeout to 1.5 * the Unit Test Period of expected waveform
	double	timeout = NumSamples / Fs * 1.5;

	if (delayed){
		// generate vsx dig_chan sw trigger
		hw.dig->capture(VSX_Dig_MVchan, cap_wv_name, hTriggerMeasure);
		hw.dig->capture(VSX_Dig_MIchan, cap_wi_name, hTriggerMeasure);
		hw.dig->trigger(pin_group.Diff_MH_ML);
	}
	else{
		hw.dig->capture(VSX_Dig_MVchan, hTriggerMeasure);
		hw.dig->capture(VSX_Dig_MIchan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}

	// Read VSX capture waveform
	hw.dig->read_waveform(VSX_Dig_MVchan, cap_wv_name, timeout, cap_data_dblv, wf_status_mv, &wf_valid_mv);
	hw.dig->read_waveform(VSX_Dig_MIchan, cap_wi_name, 0.0,     cap_data_dbli, wf_status_mi, &wf_valid_mi);

	// Returns the VSX waveform status and clipped status - Optional -
	hw.dig->query_waveform(VSX_Dig_MVchan, cap_wv_name, wf_status_mv, &not_captured_mv);
	hw.dig->query_waveform(VSX_Dig_MIchan, cap_wi_name, wf_status_mi, &not_captured_mi);

	hw.vi->force_v(VSX_Src_chan, 0, vrange, -irange, irange);
	UF.Timer.Delay(10e-3);
	hw.vi->disconnect(VSX_Src_chan);
	hw.vi->disconnect(VSX_Dig_MVchan);
	hw.vi->disconnect(VSX_Diff_chan);

	if (not_captured_mv != 0){
		hw.dig->stop(VSX_Dig_MVchan);
		UF.Timer.Delay(1e-3);
	}

	if (StoreWaveforms){
		//SaveFileMSWave(cap_wave_name, cap_datav);
		SaveFile(cap_wv_name, cap_data_dblv);
		SaveFile(cap_wi_name, cap_data_dbli);
	}

	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		for (i = 0; i < NumSamples; i++)
		{
			cap_data_dbli.get_site_pin_sample_value(site, VSX_Dig_MIchan, i, &meas_result_i);
			cap_data_dblv.get_site_pin_sample_value(site, VSX_Dig_MVchan, i, &meas_result_v);
			power = meas_result_i * meas_result_v;  //expecting 0.3125W
			Meas_Power.set_site_pin_sample_value(site, VSX_Dig_MVchan, i, power);
		}
		SetSubtestLimitMinMaxDouble(1, site, 1, MinLimV, MaxLimV);
		SetSubtestLimitMinMaxDouble(2, site, 1, MinLim, MaxLim);
	}

	hw.relay->open(pin.k105_205);	//disconnect VSX channel 1 from Bus
	hw.relay->open(pin.k103_203);	//disconnect Bus from 300Kohm load
	hw.relay->open(pin.U103_203);	//disconnect VSX MH from force  for diff measure
	hw.relay->open(pin.U104_204);	//disconnect VSX ML from ground for diff measure

	smartDatalog(cap_data_dblv,  POWER_UNIT,  1, VSX_Dig_MVchan, DATALOG_AVG, 7);
	smartDatalog(Meas_Power,     POWER_MILLI, 2, VSX_Dig_MVchan, DATALOG_AVG, 7); 
}
