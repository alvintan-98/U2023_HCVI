//==============================================================================
// qtmp.cpp (User function)
//
//	void qtmp_user_init(test_function& func)
//	void qtmp(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "qtmp.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void qtmp_user_init(test_function& func)
{
	qtmp_params *ours;
	ours = (qtmp_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
#define NUMBER_OF_TESTS 100


// ------------------ SEQUENCE of tests --------------------
// connect()
// disconnect()
// setup_start_trigger() whith voltage range change
// setup_stop_trigger() whith voltage range change
// setup_holdoff_times()
// setup_holdoff_counts()
// clear_holdoff()
// arm_immediate()
// setup_external_arm()
// config_arm_source()
// arm()
// config_arm_source()
// read()
// read()
// set_filter_none()
// set_filter_lpf()
// get_lpf_filter()
// setup_rise_time_measurement()
// setup_fall_time_measurement()
// setup_pos_pulse_measurement()
// setup_neg_pulse_measurement()
// setup_delay_measurement()
// setup_frequency_measurement()
// setup_period_measurement()
// setup_duty_cycle_measurement()
// set_absolute_threshold_mode()
// set_relative_threshold_mode()
// set_path_low_z()
// set_path_high_z()
// setup_event_capture()
// setup_event_counter()
// setup_capture_vcd()
// set_defaults()
// enable()
// disable()
// abort()

void qtmp(test_function& func)
{
	// The two lines below must be the first two in the function.
	qtmp_params *ours;
	ours = (qtmp_params *)func.params;


	TimeMarker_t tm;
	int sites_count = 0;											// number of sites
	int active_sites_count = 0;
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	char s[1024];
	int num_of_runs = ours->num_of_runs;
	char func_name[4096];
	double time_time[NUMBER_OF_TESTS];								// performance time of function

	UF.Site.GetSiteCount(sites_count);

	for(int i_site = 1; i_site <= sites_count; i_site++)
	{
		if(UF.Site.IsSiteActive(i_site))
			active_sites_count++;
	}

	site1_status = UF.Site.IsSiteActive(1);
	site2_status = UF.Site.IsSiteActive(2);
	site3_status = UF.Site.IsSiteActive(3);
	site4_status = UF.Site.IsSiteActive(4);

	msDouble meas_res(pin_group.qtmp_a_g, 1);
	msInt read_st(pin_group.qtmp_a_g);
	msDouble freq(pin_group.qtmp_a_g);
	freq = 2e6;
	UINT32 sample_cnt = 1;
	TIME_ARM_HANDLE_t arm_handle;

	// AWGHR
	int mem_num = 3;
	waveform wf;
	char name[16] = "ggg";
	wf.w_name = name;
	wf.w_asize = mem_num;
	wf.w_aptr = new double[mem_num];
	memset(wf.w_aptr, (double)0.0, sizeof(wf.w_aptr));
    ((double*)wf.w_aptr)[0] = 0.0;
	((double*)wf.w_aptr)[1] = 1.0;
	((double*)wf.w_aptr)[2] = 0.0;
	//msDouble desired_sample_rate(pin_group.awghr_ch1_g);
	//msDouble actual_sample_rate(pin_group.awghr_ch1_g);
	// AWGHR

	// DPC
	const char *patt_path = "Data_Files\\Patterns\\qtmp_test_patterns.do";
	char label_name[128];
	// DPC

	char file_name_vcd[256];
	char file_name_sav[256];
	sprintf(file_name_vcd, "%s\\%s\\%s", base_path(), "Users\\Lists\\benchmark_qtmp\\Data_Files", "QTMP_unit_test.vcd");
	sprintf(file_name_sav, "%s\\%s\\%s", base_path(), "Users\\Lists\\benchmark_qtmp\\Data_Files", "QTMP_unit_test.sav");
	char *path_vcd = file_name_vcd;
	char *path_sav = file_name_sav;


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_time, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

	if(site1_status)
		hw.QTMP->initialize(alias.QTMP_12);
	if(site2_status)
		hw.QTMP->initialize(alias.QTMP_12);
	if(site3_status)
		hw.QTMP->initialize(alias.QTMP_12);
	if(site4_status)
		hw.QTMP->initialize(alias.QTMP_12);


// connect()-------------------------------------
	sprintf(func_name, "%s\t", "<connect()>");

	hw.time->disconnect(pin_group.qtmp_a_g);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->connect(pin_group.qtmp_a_g);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// disconnect()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disconnect()>");

	hw.time->connect(pin_group.qtmp_a_g);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->disconnect(pin_group.qtmp_a_g);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_start_trigger()-------------------------------------
	// whith reference voltage range and hysteresis range change
	sprintf(func_name, "%s%s\t", func_name, "<setup_start_trigger()");

	msDouble vmin(pin_group.qtmp_a_g);
	msDouble vmax(pin_group.qtmp_a_g);
	vmin = -2.5;
	vmax = 2.5;
	hw.time->set_path_high_z(pin_group.qtmp_a_g, vmin, vmax);
	hw.time->set_filter_lpf(pin_group.qtmp_a_g, 500e3);

	hw.time->setup_start_trigger(pin_group.qtmp_a_g, 2.5 - 10e-3, TIME_SLOPE_POSITIVE, 20e-3);

	vmin = -5;
	vmax = 25;
	hw.time->set_path_high_z(pin_group.qtmp_a_g, vmin, vmax);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_start_trigger(pin_group.qtmp_a_g, 10.0, TIME_SLOPE_POSITIVE, 200e-3);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_stop_trigger()-------------------------------------
	// whith voltage range change
	sprintf(func_name, "%s%s\t", func_name, "<setup_stop_trigger()");

	vmin = -2.5;
	vmax = 2.5;
	hw.time->set_path_high_z(pin_group.qtmp_a_g, vmin, vmax);
	hw.time->setup_stop_trigger(pin_group.qtmp_a_g, 2.5 - 10e-3, TIME_SLOPE_POSITIVE, 20e-3);

	vmin = -5;
	vmax = 25;
	hw.time->set_path_high_z(pin_group.qtmp_a_g, vmin, vmax);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_stop_trigger(pin_group.qtmp_a_g, 10.0, TIME_SLOPE_POSITIVE, 200e-3);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_holdoff_times()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_holdoff_times()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_holdoff_times(pin_group.qtmp_a_g, 2.5e-3);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_holdoff_counts()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_holdoff_counts()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_holdoff_counts(pin_group.qtmp_a_g, 10);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// clear_holdoff()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<clear_holdoff()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->clear_holdoff(pin_group.qtmp_a_g);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// arm_immediate()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<arm_immediate()>");

	hw.QTMP->initialize(alias.QTMP_12);

	vmin = -2.5;
	vmax = 2.5;

	hw.time->abort(pin_group.qtmp_a_g);
	hw.time->set_absolute_threshold_mode(pin_group.qtmp_a_g);
	hw.time->connect(pin_group.qtmp_a_g);
	hw.time->set_path_low_z(pin_group.qtmp_a_g, vmin, vmax);
	hw.time->set_filter_none(pin_group.qtmp_a_g);
	hw.time->setup_start_trigger(pin_group.qtmp_a_g, 2.5*0.5, TIME_SLOPE_POSITIVE, 0.02);
	hw.time->setup_stop_trigger(pin_group.qtmp_a_g, 2.5*0.5, TIME_SLOPE_NEGATIVE, 0.02);
	hw.time->setup_event_capture(pin_group.qtmp_a_g, CET_MODE_ABSOLUTE, freq, 2);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->arm_immediate(pin_group.qtmp_a_g);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_external_arm()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_external_arm()>");

	hw.time->set_path_high_z(pin_group.qtmp_a_g, vmin, vmax);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_external_arm(pin_group.qtmp_a_g, TIME_ARM_SLOPE_POSITIVE, 1);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// config_arm_source()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<config_arm_source()>");

	msDouble vmin_trig(pin_group.qtmp_trig_g);
	msDouble vmax_trig(pin_group.qtmp_trig_g);
	vmin_trig = -2.5;
	vmax_trig = 2.5;

	hw.time->set_path_high_z(pin_group.qtmp_trig_g, vmin_trig, vmax_trig);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->config_arm_source(pin_group.qtmp_trig_g, 1, 20e-3, TIME_SLOPE_POSITIVE, arm_handle);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// arm()-------------------------------------
	// call arm()
	sprintf(func_name, "%s%s\t", func_name, "<arm()>");

	//hw.AWGHR->initialize(alias.AWGHR_4);
	hw.QTMP->initialize(alias.QTMP_12);
	msDouble vmin2(pin_group.qtmp_a_b_trig);
	msDouble vmax2(pin_group.qtmp_a_b_trig);
	msDouble freq2(pin_group.qtmp_a_b_trig);
	vmin2 = -2.5;
	vmax2 = 2.5;
	freq2 = 2e6;
	hw.time->abort(pin_group.qtmp_a_g);
	hw.time->set_absolute_threshold_mode(pin_group.qtmp_a_b_trig);
	hw.time->connect(pin_group.qtmp_a_b_trig);
	hw.time->set_path_low_z(pin_group.qtmp_a_b_trig, vmin2, vmax2);
	hw.time->set_filter_none(pin_group.qtmp_a_b_trig);
	hw.time->set_absolute_threshold_mode(pin_group.qtmp_a_b_trig);
	hw.time->setup_start_trigger(pin_group.qtmp_a_b_trig, 2.5*0.5, TIME_SLOPE_POSITIVE, 0.02);
	hw.time->setup_stop_trigger(pin_group.qtmp_a_b_trig, 2.5*0.5, TIME_SLOPE_NEGATIVE, 0.02);
	hw.time->setup_event_capture(pin_group.qtmp_a_b, CET_MODE_ABSOLUTE, freq2, 2);

	hw.time->config_arm_source(pin_group.qtmp_trig_g, 1, 20e-3, TIME_SLOPE_POSITIVE, arm_handle);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->arm(pin_group.qtmp_a_g, arm_handle);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// config_arm_source() Sync_BUS-------------------------------------
	// with triggering from Sync_BUS 
	sprintf(func_name, "%s%s\t", func_name, "<config_arm_source(), Sync_BUS>");

	SYNC_HANDLE sync_b;

	tm = UF.Timer.GetTimeMarker(0.0);
	//hw.time->config_arm_source(sync_b, arm_handle);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// read() measured time value-------------------------------------
	// measured time value
	sprintf(func_name, "%s%s\t", func_name, "<read(), time value meas>");

	hw.QTMP->initialize(alias.QTMP_12);
	hw.DPC->initialize(alias.DPC_16);

	msDouble meas_res(pin_group.qtmp_a_g, 1);
	msInt read_st(pin_group.qtmp_a_g);
	msDouble freq(pin_group.qtmp_a_g);
	freq = 2e6;
	UINT32 sample_cnt = 1;
	vmin = -2.5;
	vmax = 2.5;

	hw.time->abort(pin_group.qtmp_a_g);
	hw.time->set_absolute_threshold_mode(pin_group.qtmp_a_g);
	hw.time->connect(pin_group.qtmp_a_g);
	hw.time->set_path_low_z(pin_group.qtmp_a_g, vmin, vmax);
	hw.time->set_filter_none(pin_group.qtmp_a_g);
	hw.time->setup_start_trigger(pin_group.qtmp_a_g, 2.5*0.2, TIME_SLOPE_POSITIVE, 0.02);
	hw.time->setup_stop_trigger(pin_group.qtmp_a_g, 2.5*0.8, TIME_SLOPE_POSITIVE, 0.02);
	hw.time->setup_rise_time_measurement(pin_group.qtmp_a_g, 1);

	////////////////////// ddp
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings();
	hw.ddp->set_data_format(pin.ddp_to_a, NRZ);
	sprintf(label_name, "sqa_1MHz_pulsewidth_start");
	setup_DDP(CLOCK_1MHZ);//////////////////////////
	////////////////////// ddp

	hw.ddp->start_pattern(patt_path, label_name);
	hw.time->arm_immediate(pin_group.qtmp_a_g);
	set_CPU_flag(); //activate pattern looping

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->read(pin_group.qtmp_a_g, meas_res, 10e3, read_st);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;

	set_CPU_flag(); //deactivate pattern looping
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect(pin.ddp_to_a);
	hw.QTMP->initialize(alias.QTMP_12);
	hw.DPC->initialize(alias.DPC_16);
//-------------------------------------

// read() number of the captured events-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<read(), captured events num>");

	msUInt event_count(pin_group.qtmp_a_g);

	hw.time->setup_event_counter(pin_group.qtmp_a_g, freq);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->read(pin_group.qtmp_a_g, event_count, read_st);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// set_filter_none()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_filter_none>");

	vmin = -2.5;
	vmax = 2.5;

	hw.time->set_path_low_z(pin_group.qtmp_a_g, vmin, vmax);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->set_filter_none(pin_group.qtmp_a_g);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_filter_lpf>");

	msDouble Fco(pin_group.qtmp_a_g);

	vmin = -5.0;
	vmax = 25.0;
	hw.time->set_path_high_z(pin_group.qtmp_a_g, vmin, vmax);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->set_filter_lpf(pin_group.qtmp_a_g, Fco);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// get_lpf_filter()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<get_lpf_filter>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->get_lpf_filter(pin_group.qtmp_a_g, Fco);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_rise_time_measurement()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_rise_time_measurement>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_rise_time_measurement(pin_group.qtmp_a_g, sample_cnt);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_fall_time_measurement()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_fall_time_measurement>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_fall_time_measurement(pin_group.qtmp_a_g, sample_cnt);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_pos_pulse_measurement()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_pos_pulse_measurement>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_pos_pulse_measurement(pin_group.qtmp_a_g, sample_cnt);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_neg_pulse_measurement()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_neg_pulse_measurement>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_neg_pulse_measurement(pin_group.qtmp_a_g, sample_cnt);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_delay_measurement()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_delay_measurement>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_delay_measurement(pin_group.qtmp_a_g, pin_group.qtmp_b_g, sample_cnt);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_frequency_measurement()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_frequency_measurement>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_frequency_measurement(pin_group.qtmp_a_g, freq, sample_cnt);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_period_measurement()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_period_measurement>");

	msDouble period(pin_group.qtmp_a_g);
	period = 1e-3;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_period_measurement(pin_group.qtmp_a_g, period, sample_cnt);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_duty_cycle_measurement()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_duty_cycle_measurement>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_duty_cycle_measurement(pin_group.qtmp_a_g, freq, sample_cnt);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// set_absolute_threshold_mode()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_absolute_threshold_mode>");

	hw.time->set_relative_threshold_mode(pin_group.qtmp_a_g);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->set_absolute_threshold_mode(pin_group.qtmp_a_g);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// set_relative_threshold_mode()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_relative_threshold_mode>");

	hw.time->set_absolute_threshold_mode(pin_group.qtmp_a_g);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->set_relative_threshold_mode(pin_group.qtmp_a_g);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// set_path_low_z()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_path_low_z>");

	vmin = -2.5;
	vmax = 2.5;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->set_path_low_z(pin_group.qtmp_a_g, vmin, vmax);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// set_path_high_z()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_path_high_z>");

	vmin = -5.0;
	vmax = 25.0;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->set_path_high_z(pin_group.qtmp_a_g, vmin, vmax);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_event_capture()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_event_capture>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_event_capture(pin_group.qtmp_a_g, CET_MODE_ABSOLUTE, freq, sample_cnt);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_event_counter()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_event_counter>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_event_counter(pin_group.qtmp_a_g, freq);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// save_event_times_vcd()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<save_event_times_vcd>");

	//hw.AWGHR->initialize(alias.AWGHR_4);
	hw.QTMP->initialize(alias.QTMP_12);
	hw.DPC->initialize(alias.DPC_16);
	vmin = -2.5;
	vmax = 2.5;

	hw.time->abort(pin_group.qtmp_a_g);
	hw.time->set_absolute_threshold_mode(pin_group.qtmp_a_g);
	hw.time->connect(pin_group.qtmp_a_g);
	hw.time->set_path_low_z(pin_group.qtmp_a_g, vmin, vmax);
	hw.time->set_filter_none(pin_group.qtmp_a_g);
	hw.time->set_absolute_threshold_mode(pin_group.qtmp_a_g);
	hw.time->setup_start_trigger(pin_group.qtmp_a_g, 2.5*0.5, TIME_SLOPE_POSITIVE, 0.02);
	hw.time->setup_stop_trigger(pin_group.qtmp_a_g, 2.5*0.5, TIME_SLOPE_NEGATIVE, 0.02);
	hw.time->setup_event_capture(pin_group.qtmp_a_g, CET_MODE_ABSOLUTE, freq, 2);

	//// configuring AWGHR for generating a signal
	//hw.awg->config_clock_source_internal(hClkSource);
	//hw.awg->set_ref_clock(pin_group.awghr_ch1_g, hClkSource);
	//desired_sample_rate.set_value(0.1e6);
	//hw.awg->set_sample_rate(pin_group.awghr_ch1_g, desired_sample_rate, actual_sample_rate);
	//hw.awg->load_waveform(pin_group.awghr_ch1_g, wf);
	//hw.awg->set_output(pin_group.awghr_ch1_g, 0.5*2.5, 0);
	//hw.awg->set_filter_none(pin_group.awghr_ch1_g);
	//hw.awg->connect_awg(pin_group.awghr_ch1_g);
	//// configuring AWGHR for generating a signal

	////////////////////// ddp
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings();
	hw.ddp->set_data_format(pin.ddp_to_a, NRZ);
	sprintf(label_name, "sqa_32MHz_pulsewidth_start");
	setup_DDP(CLOCK_1MHZ);//////////////////////////
	////////////////////// ddp

	//hw.awg->start_awg(pin_group.awghr_ch1_g);		// starts generating signal
	hw.ddp->start_pattern(patt_path, label_name);
	hw.time->arm_immediate(pin_group.qtmp_a_g);
	set_CPU_flag(); //activate pattern looping
	hw.time->read(pin_group.qtmp_a_g, meas_res, 10e3, read_st);
	//hw.awg->stop_awg(pin_group.awghr_ch1_g);		// stops generating signal
	set_CPU_flag(); //deactivate pattern looping

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->save_capture_vcd(pin_group.qtmp_a_g, path_vcd, true, path_sav);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// set_defaults()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_defaults>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->set_defaults(pin_group.qtmp_a_g);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// enable()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<enable>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->enable();
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// disable()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disable>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->disable();
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// abort()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<abort>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->abort(pin_group.qtmp_a_g);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


	hw.QTMP->initialize(alias.QTMP_12);



	memset(s, 0, sizeof(s));
	sprintf(s, "qtmp_%dsite_case", active_sites_count);

	dump_data_to_file(s, func_name, time_time, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
		simpleDatalog(time_time[api_count], POWER_UNIT, api_count + 1, 1);

}


}
