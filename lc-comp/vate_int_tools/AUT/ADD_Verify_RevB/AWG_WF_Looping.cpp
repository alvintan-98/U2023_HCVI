//==============================================================================
// AWG_WF_Looping.cpp (User function)
//
//	void AWG_WF_Looping_user_init(test_function& func)
//	void AWG_WF_Looping(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWG_WF_Looping.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWG_WF_Looping_user_init(test_function& func)
{
	AWG_WF_Looping_params *ours;
	ours = (AWG_WF_Looping_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void AWG_WF_Looping(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWG_WF_Looping_params *ours;
	ours = (AWG_WF_Looping_params *)func.params;

#define    NUM_SRC_SAMPLES 25600
#define    NUM_MSR_SAMPLES 262144	
#define    NUM_CALC_SAMPLES 1000

const int  NUM_MSR_SAMPLESsss = 65538; //85000;  //262144;

	double	On_Time;
	double	Start_Calc_OnTime, Stop_Calc_OnTime;
	double	Start_Calc_OffTime, Stop_Calc_OffTime;
	int		Start_Calc_OnSample, Stop_Calc_OnSample;
	int		Start_Calc_OffSample, Stop_Calc_OffSample;

	bool debug_mode; // Debug mode use for calculation log spectrum and other parameters

	debug_mode = ours->Debug_Mode; // Debug mode use for calculation log spectrum and other parameters

	//int config = 1; // SE+
	//int config = 2; // SE-
	//int config = 3; // Config_Balanced
	int config = ours->Configuration; // 1:2:3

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
	strcpy(wave_name, "Waveform_Loop");

	double ampl_Vp  = ours->Source_Amp;

	if (config == 3)		// balanced  
        ampl_Vp = ampl_Vp / 2.0 ;

	double ampl_Vpp = ampl_Vp * 2.0;

	//int src_filter = 1; // Reconstruction (50KHz eliptical LP)
	//int src_filter = 2; // Noise Reduction
	//int src_filter = 3; // 1KHz bandpass
	//int src_filter = 4; // Bypass (Off)
	int src_filter = ours->Source_Filter; // 1:2:3:4

	double common_offset = 0.0;
	double maxv_m = 6.0;

	bool ana_bus_loop = false; // ours->Connection_ABUS;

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
//freq_SE = (Fs_s * M_bin) / NUM_SRC_SAMPLES;

	double	Fs_s = 768000.0;
	UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	int		Src_MBin = (ours->Test_Frequency * N_s)/ Fs_s;	// 133;
	double	Src_UTP  = N_s / Fs_s;
	msWaveForm source_data(awg_chan, N_s, RRECT, wave_name);

	double src_offset = 0;
	double src_phase = 0;
	double temp;
	for (int i = 0; i < int(N_s); i++)
	{
		temp = src_offset + ampl_Vp * sin(2 * PI * i * Src_MBin / N_s + src_phase);
		START_SERIALIZATION
			source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
		END_SERIALIZATION
	}

	hw.awg->load_waveform(awg_chan, source_data);

	// Setup AWGHR
	hw.awg->connect_awg(awg_chans);

	AWG_CLOCK_SRC_HANDLE_t hClkSource;
	hw.awg->config_clock_source_internal(hClkSource);
	hw.awg->set_ref_clock(awg_chans, hClkSource);

	AWG_TRIGGER_HANDLE_t hTriggerSource;
	hw.awg->config_trigger_source_software(false, hTriggerSource);	//trigger_cpu

	msDouble desired_sample_rate_src(awg_chans), actual_sample_rate_src(awg_chans);
	desired_sample_rate_src.set_value(Fs_s);
	hw.awg->set_sample_rate(awg_chans, desired_sample_rate_src, actual_sample_rate_src);
	
	AWG_LPF_USAGE_e lpf_usage = AWG_LPF_RECONSTRUCTION;
	double Fco = 50000.0;
	hw.awg->set_filter_lpf(awg_chans, Fco, lpf_usage);

	hw.awg->select_waveform(awg_chans, wave_name);

	// Setup DIGHR
	char cap_name[20] = "dighr_cap_looping";
	double Fs_m = 491520;
	double Msr_SampleTime = 1.0 / Fs_m;
    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	int Msr_MBin = (ours->Test_Frequency * N_m)/ Fs_m;	// 133;
	double	Msr_UTP  = N_m / Fs_m;

	hw.dig->define_waveform(dig_chan, cap_name, N_m);
	msWaveForm raw_cap_data(dig_chan, NUM_MSR_SAMPLES, RRECT, "raw_cap_data");
//	msWaveForm raw_cap_data(dig_chan, N_m, RRECT, "raw_cap_data");
	msUShort ms_wf_status(dig_chan);
	msBool ms_wf_valid(dig_chan);

	hw.dig->connect(dig_chans);

	DIG_CLOCK_SRC_HANDLE_t hClkrMeasure;
	hw.dig->config_clock_source_internal(hClkrMeasure);

	msDouble desired_sample_rate_msr(dig_chans), actual_sample_rate_msr(dig_chans);	
	desired_sample_rate_msr = Fs_m;
	actual_sample_rate_msr = Fs_m;

	DIG_TRIGGER_HANDLE_t hTriggerMeasure;
	bool					delayed = false; //true;		// Delayed
	double					holdoff = 0.00;		// Holdoff
	double					delay = 0.000;		// Delay
	double					timeout = Msr_UTP * 2;		// Capture timeout

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerMeasure);

	DIG_LPF_USAGE_e lpf_usage_msr = DIG_LPF_DEFAULT;
	lpf_usage_msr = DIG_LPF_ANTIALIAS;

	hw.dig->set_filter_lpf(dig_chans, cap_name, Fco, lpf_usage_msr);
	hw.dig->set_ref_clock(dig_chans, cap_name, hClkrMeasure);
	hw.dig->set_sample_rate(dig_chans, cap_name, desired_sample_rate_msr, actual_sample_rate_msr);
	hw.dig->set_range(dig_chans, cap_name, maxv_m);
	hw.dig->set_offset(dig_chans, cap_name, common_offset);
	hw.dig->select_waveform(dig_chan, cap_name);

	// Start Waveform Loop 1
	int AWG_LOOP_COUNT = 1;
	On_Time = Src_UTP * AWG_LOOP_COUNT;
	Start_Calc_OnTime = On_Time / 2;
	Stop_Calc_OnTime = Start_Calc_OnTime + (NUM_CALC_SAMPLES * Msr_SampleTime);
	Start_Calc_OnSample = Start_Calc_OnTime / Msr_SampleTime;
	Stop_Calc_OnSample  = Start_Calc_OnSample + NUM_CALC_SAMPLES;

	Start_Calc_OffTime = On_Time * 1.2;
	Stop_Calc_OffTime = Start_Calc_OffTime + (NUM_CALC_SAMPLES * Msr_SampleTime);
	Start_Calc_OffSample = Start_Calc_OffTime / Msr_SampleTime;
	Stop_Calc_OffSample  = Start_Calc_OffSample + NUM_CALC_SAMPLES;
	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_COUNT);
//	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);
	hw.awg->set_output(awg_chans, ampl_Vpp, common_offset);
	hw.awg->start_awg(awg_chans, hTriggerSource);

	// Start Dig
	if (delayed){
		// generate dighr dig_chan sw trigger
		hw.dig->capture(dig_chans, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chans, hTriggerMeasure);
		//hw.dig->trigger(dig_chan); // I believe this causes a crash
		UF.Timer.Delay(timeout);
	}

	hw.dig->read_waveform(dig_chan, cap_name, timeout, raw_cap_data, ms_wf_status, &ms_wf_valid);
//	hw.awg->get_waveform_status(awg_chan, awgstatus, awgclipped);
	hw.awg->stop_awg(awg_chans);
//	hw.awg->disconnect_awg(awg_chans);

StoreWaveforms = false;
	if (StoreWaveforms)		
		SaveFileMSWave(cap_name, raw_cap_data);

StoreWaveforms = false;

	// Loop 1 Post Processing and Datalog
	int Min_Loc(dig_chan);
	int Max_Loc(dig_chan);
	double Min(dig_chan);
	double Max(dig_chan);
	msDouble Loop1_Min_On(dig_chan);
	msDouble Loop1_Max_On(dig_chan);
	msDouble Loop1_Min_Off(dig_chan);
	msDouble Loop1_Max_Off(dig_chan);

	// Calculate Results
	START_SERIALIZATION;
		raw_cap_data.min_max_idx_meas(SiteI,dig_chan,VALUE,Start_Calc_OnSample,Stop_Calc_OnSample,&Min,&Max,&Min_Loc,&Max_Loc); 	
		Loop1_Min_On.set_site_value(SiteI,Min);
		Loop1_Max_On.set_site_value(SiteI,Max);
		raw_cap_data.min_max_idx_meas(SiteI,dig_chan,VALUE,Start_Calc_OffSample,Stop_Calc_OffSample,&Min,&Max,&Min_Loc,&Max_Loc); 	
		Loop1_Min_Off.set_site_value(SiteI,Min);
		Loop1_Max_Off.set_site_value(SiteI,Max);
	END_SERIALIZATION

	// Start Waveform Loop 4
	AWG_LOOP_COUNT = 4;
	On_Time = Src_UTP * AWG_LOOP_COUNT;
	Start_Calc_OnTime = On_Time / 2;
	Stop_Calc_OnTime = Start_Calc_OnTime + (NUM_CALC_SAMPLES * Msr_SampleTime);
	Start_Calc_OnSample = Start_Calc_OnTime / Msr_SampleTime;
	Stop_Calc_OnSample  = Start_Calc_OnSample + NUM_CALC_SAMPLES;

	Start_Calc_OffTime = On_Time * 1.2;
	Stop_Calc_OffTime = Start_Calc_OffTime + (NUM_CALC_SAMPLES * Msr_SampleTime);
	Start_Calc_OffSample = Start_Calc_OffTime / Msr_SampleTime;
	Stop_Calc_OffSample  = Start_Calc_OffSample + NUM_CALC_SAMPLES;
	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_COUNT);
//	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);
	hw.awg->set_output(awg_chans, ampl_Vpp / 2, common_offset);
	hw.awg->start_awg(awg_chans, hTriggerSource);

	// Start Dig
	if (delayed){
		// generate dighr dig_chan sw trigger
		hw.dig->capture(dig_chans, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chans, hTriggerMeasure);
		//hw.dig->trigger(dig_chan);
		UF.Timer.Delay(timeout);
	}
	hw.dig->read_waveform(dig_chan, cap_name, timeout, raw_cap_data, ms_wf_status, &ms_wf_valid);
	hw.awg->stop_awg(awg_chans);

	// Loop 4 Post Processing and Datalog
	msDouble Loop4_Min_On(dig_chan);
	msDouble Loop4_Max_On(dig_chan);
	msDouble Loop4_Min_Off(dig_chan);
	msDouble Loop4_Max_Off(dig_chan);

	// Calculate Results
	START_SERIALIZATION;
		raw_cap_data.min_max_idx_meas(SiteI,dig_chan,VALUE,Start_Calc_OnSample,Stop_Calc_OnSample,&Min,&Max,&Min_Loc,&Max_Loc); 	
		Loop4_Min_On.set_site_value(SiteI,Min);
		Loop4_Max_On.set_site_value(SiteI,Max);
		raw_cap_data.min_max_idx_meas(SiteI,dig_chan,VALUE,Start_Calc_OffSample,Stop_Calc_OffSample,&Min,&Max,&Min_Loc,&Max_Loc); 	
		Loop4_Min_Off.set_site_value(SiteI,Min);
		Loop4_Max_Off.set_site_value(SiteI,Max);
	END_SERIALIZATION

	// Start Waveform Loop 12
	AWG_LOOP_COUNT = 12;
	On_Time = Src_UTP * AWG_LOOP_COUNT;
	Start_Calc_OnTime = On_Time / 2;
	Stop_Calc_OnTime = Start_Calc_OnTime + (NUM_CALC_SAMPLES * Msr_SampleTime);
	Start_Calc_OnSample = Start_Calc_OnTime / Msr_SampleTime;
	Stop_Calc_OnSample  = Start_Calc_OnSample + NUM_CALC_SAMPLES;

	Start_Calc_OffTime = On_Time * 1.2;
	Stop_Calc_OffTime = Start_Calc_OffTime + (NUM_CALC_SAMPLES * Msr_SampleTime);
	Start_Calc_OffSample = Start_Calc_OffTime / Msr_SampleTime;
	Stop_Calc_OffSample  = Start_Calc_OffSample + NUM_CALC_SAMPLES;
	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_COUNT);
	hw.awg->set_output(awg_chans, ampl_Vpp / 4, common_offset);
	hw.awg->start_awg(awg_chans, hTriggerSource);

	// Start Dig
	if (delayed){
		// generate dighr dig_chan sw trigger
		hw.dig->capture(dig_chans, hTriggerMeasure);
		hw.dig->trigger(dig_chan);
	}
	else{
		hw.dig->capture(dig_chans, hTriggerMeasure);
		//hw.dig->trigger(dig_chan);
		UF.Timer.Delay(timeout);
	}
	hw.dig->read_waveform(dig_chan, cap_name, timeout, raw_cap_data, ms_wf_status, &ms_wf_valid);
	hw.awg->stop_awg(awg_chans);

	// Loop 12 Post Processing and Datalog
	msDouble Loop12_Min_On(dig_chan);
	msDouble Loop12_Max_On(dig_chan);
	msDouble Loop12_Min_Off(dig_chan);
	msDouble Loop12_Max_Off(dig_chan);

	// Calculate Results
	START_SERIALIZATION;
		raw_cap_data.min_max_idx_meas(SiteI,dig_chan,VALUE,Start_Calc_OnSample,Stop_Calc_OnSample,&Min,&Max,&Min_Loc,&Max_Loc); 	
		Loop12_Min_On.set_site_value(SiteI,Min);
		Loop12_Max_On.set_site_value(SiteI,Max);
		raw_cap_data.min_max_idx_meas(SiteI,dig_chan,VALUE,Start_Calc_OffSample,Stop_Calc_OffSample,&Min,&Max,&Min_Loc,&Max_Loc); 	
		Loop12_Min_Off.set_site_value(SiteI,Min);
		Loop12_Max_Off.set_site_value(SiteI,Max);
	END_SERIALIZATION

	// Datalog

	smartDatalog(Loop1_Min_On, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Loop1_Max_On, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Loop1_Min_Off, POWER_MILLI, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Loop1_Max_Off, POWER_MILLI, 4, dig_chan, DATALOG_AVG, 1);

	smartDatalog(Loop4_Min_On, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Loop4_Max_On, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Loop4_Min_Off, POWER_MILLI, 7, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Loop4_Max_Off, POWER_MILLI, 8, dig_chan, DATALOG_AVG, 1);

	smartDatalog(Loop12_Min_On, POWER_UNIT, 9, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Loop12_Max_On, POWER_UNIT, 10, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Loop12_Min_Off, POWER_MILLI, 11, dig_chan, DATALOG_AVG, 1);
	smartDatalog(Loop12_Max_Off, POWER_MILLI, 12, dig_chan, DATALOG_AVG, 1);

	// Reset

	hw.awg->disconnect_awg(awg_chans);

	if(!ana_bus_loop) // DUT connection
	{
		hw.relay->open(pin_group.CBITS1_4);
	}

}
