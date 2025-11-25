//==============================================================================
// QFVI_Digitizer_IMeas.cpp (User function)
//
//	void QFVI_Digitizer_IMeas_user_init(test_function& func)
//	void QFVI_Digitizer_IMeas(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "QFVI_Digitizer_IMeas.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void QFVI_Digitizer_IMeas_user_init(test_function& func)
{
	QFVI_Digitizer_IMeas_params *ours;
	ours = (QFVI_Digitizer_IMeas_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void QFVI_Digitizer_IMeas(test_function& func)
{
	// The two lines below must be the first two in the function.
	QFVI_Digitizer_IMeas_params *ours;
	ours = (QFVI_Digitizer_IMeas_params *)func.params;

	int Qfvi_ch;
	int dig_chan = pin_group.QFVI_DIG_MEAS_PINS;	// QFVI_Dig_chans
	int NumSamples = NumIMeasSamples;				// 1024;
	char name[256], t_name[256];
	char wf_name[20];								// = "Qfvi_IMeas_Cap";
 
	double Rload = 1e3;
	double Dig_Fs = Dig_IMeas_Fs;					// 300e3;
	double bandwidth = 80e3;
	double MeasDelay = 200e-6;
	double i_max = (ours->QFVI_DC_level / Rload)*1.5;
	double i_clamp = i_max;
	double VRange = ours->QFVI_DC_level * 1.2;
	double credit = 0, time = 0;
	double LLimit = (ours->QFVI_DC_level / Rload)* 0.90, HLimit = (ours->QFVI_DC_level / Rload) * 1.1;

	QFVI_CHANNEL_e ch;
	Qfvi_ch = pin.QFVI_CHANA_HF;
	ch = QFVI_CH_1;

	bool LoadLocalWaveforms = false;

//	PrintTimer = true;
	StartPrintTimer(true, 99, "NEW Program Start", PrintTimer);
	StartPrintTimer(true, 0, "Start of IMeas", false);

	strcpy(wf_name, qfvi_IMeas_wf_name);

	if (LoadLocalWaveforms){
		hw.dig->define_waveform(dig_chan, wf_name, NumSamples);
	}
	msWaveForm cap_data(dig_chan, NumSamples, RRECT, "qfvi_cap_data");
	msDouble cap_data_double(dig_chan, NumSamples);
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);
	msUInt ms_not_captured(dig_chan);

	hw.relay->close(pin_group.XVI_MSR_RELAYS);	//close XVI measure relays
	hw.relay->close(pin_group.QFVI_MSR_RELAYS); //close QFVI measure relays
	UF.Timer.Delay(0.002);						//wait(2ms)

	// Setup XVI Remote connection 
	hw.vi->set_dc(pin_group.XVI_ALL_MEAS, 0.0, 2.0,  20.0e-3, 30.0e-3);
	hw.vi->connect(pin_group.XVI_ALL_MEAS);
	hw.vi->disable_alarm_checking();

	hw.vi->set_power_region(dig_chan, -1, 60);			// set qfvi rails to min -1V max 60V
	hw.vi->set_bandwidth(dig_chan, bandwidth);			//set qfvi Qfvi_ch bandwidth to 80KHz
	hw.vi->set_gate_off_mode(dig_chan, VI_GATE_OFF_LOW_Z);

	// Setup QFVI Clock Source to internal
	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);
	hw.dig->set_ref_clock(dig_chan, wf_name, hClkrMeasure);

	// Setup QFVI Trigger Source to come from trigger() API
	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = true;		// Delayed false not working
	double					holdoff = 0.0;		// Holdoff
	double					delay = 0.00;		// Delay

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

	// Setup QFVI Measure filter ON - 20Khz -> <300Khz 2Pole LPF
	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_NOISE_REDUCTION;
	double Fco_QFVI = 300.0e3;

	// Setup QFVI Sample Rate
	msDouble desired_sample_rate_msr(dig_chan), actual_sample_rate_msr(dig_chan);	
	desired_sample_rate_msr = Dig_Fs;

	if (LoadLocalWaveforms){
		hw.dig->set_filter_lpf(dig_chan, wf_name, Fco_QFVI, lpf_usage_msr);
		hw.dig->select_capture_type(dig_chan, wf_name, DIG_CT_CURRENT);
		hw.dig->set_range(dig_chan, wf_name, i_max);
		hw.dig->set_sample_rate(dig_chan, wf_name, desired_sample_rate_msr, actual_sample_rate_msr);
	}

	hw.dig->set_range(dig_chan, wf_name, i_max);	// This also controls ammeter setting <50mA

	// Select QFVI capture waveform
	hw.dig->select_waveform(dig_chan, wf_name);

	hw.vi->connect(pin_group.ALL_QFVI);							// Connect qfvi remote and set clamps
	UF.Timer.Delay(0.001);										// wait(1ms)   
	hw.vi->force_i(dig_chan, 0.0e-6, i_max, -1.0, VRange);		// set qfvi Qfvi_ch vrange and vclamps
	UF.Timer.Delay(0.001);
	hw.vi->force_v(dig_chan, 0.0, VRange, -i_clamp, i_clamp);	// set qfvi Qfvi_ch irange and iclamps
	hw.vi->gate_on(dig_chan);
	UF.Timer.Delay(0.001);
	hw.vi->clear_alarm_status(dig_chan);

	while (credit + 1e-9 < 1.0  && time < 80e-3){
		time += 100e-6;
		UF.Timer.Delay(0.0001);									//wait for qfvi Qfvi_ch pulse ready;
		hw.QFVI->get_gate_credit(alias.QFVI_ALIAS, ch, credit);
	}
	if (credit + 1e-9 < 1.0){
		UF.Common.GetPinName(Qfvi_ch, 11, name);
		sprintf(t_name, " %s: timed out while waiting for credit",name);
		UF.Common.InfoMessage(t_name);   
	}

	//Check accuracy of current measurement
	hw.vi->force_v(dig_chan, ours->QFVI_DC_level, VRange, -i_clamp, i_clamp); //set qfvi Qfvi_ch  
	UF.Timer.Delay(0.001);

	// Set capture timeout to 1.5 * the Unit Test Period of expected waveform
	double	timeout = NumSamples / Dig_Fs * 1.5;

	if (delayed){
		// generate QFVI dig_chan sw trigger
		hw.dig->capture(dig_chan, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chan, hTriggerMeasure);
		UF.Timer.Delay(timeout);
	}

	// Read QFVI IMeas capture waveform
//	hw.dig->read_waveform(dig_chan, wf_name, timeout, cap_data, ms_wf_status, &ms_wf_valid);
	hw.dig->read_waveform(dig_chan, wf_name, timeout, cap_data_double, ms_wf_status, &ms_wf_valid);

	// Returns the Digitizer waveform status and clipped status - Optional -
	hw.dig->query_waveform(dig_chan, wf_name, ms_wf_status, &ms_not_captured);

	if (ms_not_captured != 0){
		hw.dig->stop(dig_chan);
		DigitizerNotComplete(dig_chan, ms_not_captured);	// Digitizer Capture Not Complete Error Message
		UF.Timer.Delay(0.001);
	}

	for (int site = FIRST_SITE; site <= LAST_SITE; site++){
		//SetSubtestLimitMinMaxDouble(subtest, site, Limit, min, max)
		SetSubtestLimitMinMaxDouble(1, site, 1, LLimit, HLimit);
		SetSubtestLimitMinMaxDouble(2, site, 1, LLimit, HLimit);
	}

	hw.vi->force_i(dig_chan, 0.0e-6, i_max, -1.0, VRange);	//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
	UF.Timer.Delay(0.001);	
	//	hw.vi->force_v(dig_chan, 0.0, 60.0, -i_clamp, i_clamp);

	// Datalog IMeas Results
	smartDatalog(cap_data_double, POWER_MILLI, 1 , dig_chan);

	hw.vi->gate_off(dig_chan);					//gate qfvi Qfvi_ch off
	hw.vi->disconnect(pin_group.ALL_QFVI);		//disconnect qfvi Qfvi_ch    
	hw.relay->open(pin_group.XVI_MSR_RELAYS);	//close XVI measure relays
	hw.relay->open(pin_group.QFVI_MSR_RELAYS);	//close QFVI measure relays
	UF.Timer.Delay(0.002);						//wait(2ms)
	hw.vi->disconnect(pin_group.XVI_ALL_MEAS);

	if (StoreWaveforms)
		//SaveFileMSWave(wf_name, cap_data);
		SaveFile(wf_name, cap_data_double);

	StartPrintTimer(false, 0, "QFVI Digitize IMeasure  =", PrintTimer);
}
