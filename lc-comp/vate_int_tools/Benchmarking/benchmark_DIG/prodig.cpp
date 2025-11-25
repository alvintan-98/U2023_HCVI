//==============================================================================
// prodig.cpp (User function)
//
//	void prodig_user_init(test_function& func)
//	void prodig(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "prodig.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

#define NUMBER_OF_TESTS 200

// *************************************************************************

void prodig_user_init(test_function& func)
{
	prodig_params *ours;
	ours = (prodig_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void prodig(test_function& func)
{
	// The two lines below must be the first two in the function.
	prodig_params *ours;
	ours = (prodig_params *)func.params;


//	TimeMarker_t tm = 0;
//
//	update_factor_out("DIG");
//
//	int sites_count = 0;											// number of sites
//	int active_sites_count = 0;
//	bool site1_status, site2_status, site3_status, site4_status;
//	site1_status = false,
//	site2_status = false,
//	site3_status = false,
//	site4_status = false;
//
//	char s[1024];
//	int num_of_runs = ours->num_of_runs;
//	bool pin_or_pin_group = ours->pin_group_used;
//	int pin_ID;
//	char func_name[8192];
//	double time[NUMBER_OF_TESTS];								// performance time of function
//	hw.vi->disable_alarm_checking();
//	UF.Site.GetSiteCount(sites_count);
//
//	for(int i_site = 1; i_site <= sites_count; i_site++)
//	{
//		if(UF.Site.IsSiteActive(i_site))
//			active_sites_count++;
//	}
//
//	int first_active_site;
//	for (int i = sites_count; i > 0; i--)
//		if (UF.Site.IsSiteActive(i))
//			first_active_site = i;
//
//	site1_status = UF.Site.IsSiteActive(1);
//	site2_status = UF.Site.IsSiteActive(2);
//	site3_status = UF.Site.IsSiteActive(3);
//	site4_status = UF.Site.IsSiteActive(4);
//
//
//	if (pin_or_pin_group)
//	{
//		pin_ID = pin_group.group_xvi_sense;
//	}
//	else
//	{
//		pin_ID  = pin.pin1_xvi_sense;
//	}
//
//
//	int read_count = 0, write_count = 0;
//	char test_desc[256] = {0};
//	char msg[256] = {0};
//
//#ifndef BENCHMARK_ONLY
//
//	int count_delay_1_us = 0, count_delay_10_us = 0, count_delay_ms = 0, count_delay_Xbus = 0, total_delay_us = 0;
//	int sum_delay_1_us, sum_delay_10_us, sum_delay_ms, sum_delay_Xbus;
//
//	IBridge_Wrapper IDriver;
//#ifdef ENABLE_IO_AND_DELAYS_TRACE
//	IDriver.EnableIoTrace();
//	IDriver.EnableDelaysTrace();
//#else
//	IDriver.DisableIoTrace();
//	IDriver.DisableDelaysTrace();
//#endif
//
//	EXEC_TIME_INFO exec_time_result[NUMBER_OF_TESTS];
//	memset(exec_time_result, 0, sizeof(EXEC_TIME_INFO)*NUMBER_OF_TESTS);
//
//#endif
//
//for(int i = 0; i < num_of_runs; i++)
//{
//	int TestNum = 0;
//	memset(time, 0, sizeof(double)*NUMBER_OF_TESTS);
//
//
///////////////////////////////////////////////////////////////////////
////char* wf_name_sig1 = "sig_in_dig_xvi";
//char	wf_name_sig1[] =  "wf_name_sig1",
//		wf_name_sig2[] =  "wf_name_sig2",
//		wf_name_sig3[] =  "wf_name_sig3",
//		wf_name_sig4[] =  "wf_name_sig4",
//		wf_name_sig5[] =  "wf_name_sig5",
//		wf_name_sig6[] =  "wf_name_sig6",
//		wf_name_sig7[] =  "wf_name_sig7",
//		wf_name_sig8[] =  "wf_name_sig8",
//		wf_name_sig9[] =  "wf_name_sig9",
//		wf_name_sig10[]=  "wf_name_sig10"
//		;
//
//char wf_name[10][32] = 
//{
//	"wf_name_sig1",
//	"wf_name_sig2",
//	"wf_name_sig3",
//	"wf_name_sig4",
//	"wf_name_sig5",
//	"wf_name_sig6",
//	"wf_name_sig7",
//	"wf_name_sig8",
//	"wf_name_sig9",
//	"wf_name_sig10"
//};
//	UINT32 samp_count_4096 = 4096;
//	UINT32 samp_count_2 = 2;
//	msUInt msu_wf_4096(pin_ID, 4096);
//	msUInt msu_wf_2(pin_ID, 2);
//	msDouble msd_wf_4096(pin_ID, 4096);
//	msDouble msd_wf_2(pin_ID, 2);
//	msWaveForm msWV_wf_4096(pin_ID, 4096, RRECT, wf_name_sig1);
//	msWaveForm msWV_wf_2(pin_ID, 2, RRECT, wf_name_sig2);
//	msWaveForm msWV_wf_1024_CRECT(pin_ID, 1024, CRECT, waveform_name_000001);
//	msWaveForm msWV_wf_2_CRECT(pin_ID, 2, CRECT, waveform_name_000002);
//	msWaveForm msWV_wf_1024_POLAR(pin_ID, 1024, POLAR, waveform_name_000001);
//	msWaveForm msWV_wf_2_POLAR(pin_ID, 2, POLAR, waveform_name_000002);
//	msWaveForm msWV_wf_1024_RLONG(pin_ID, 1024, RLONG, waveform_name_000001);
//	msWaveForm msWV_wf_2_RLONG(pin_ID, 2, RLONG, waveform_name_000002);
//
//	double timeout = 0;
//	msBool ms_meas_valid(pin_ID);
//	msUShort ms_capt_status(pin_ID);
//
//	msDouble des_samp_freq(pin_ID);
//	msDouble act_samp_freq(pin_ID);
//	//msd_wf_4096 = 4096;
//	//msd_wf_2 = 2;
//	des_samp_freq = 41e3;
//
//	DIG_TRIGGER_HANDLE_t hTriggerSource;
//	DIG_TRIGGER_EDGE_e edge = DIG_TRIGGER_EDGE_RISING;
//	DIG_CLOCK_SRC_HANDLE_t clcSext, clock_handle_none, clock_handle_internal, clock_handle_external;
//	DIG_COUPLING_e coupling = DIG_COUPLING_HF_REJECT;
//	double hyst = 0.5;
//
//	double level = 3.5;
//	double ext_clk_freq = 300;
//	double range = 1.5;
//	double offset = 3;
//	msDouble ms_offset(pin_ID);
//	
//	msDouble FC0(pin_ID);
//	DIG_LPF_USAGE_e lpf_mode;
//	FC0 = 50e3;
//	lpf_mode = DIG_LPF_DEFAULT;
//	msDouble get_FC0(pin_ID);
//
//	msDouble ms_Fo(pin_ID);
//	msDouble ms_F_3db_bw(pin_ID);
//	ms_Fo = 1e3;
//	ms_F_3db_bw = 2;
//	msDouble get_Fo(pin_ID);
//	msDouble get_F_3db_bw(pin_ID);
//
//
//// reset()-------------------------------------
//	sprintf(func_name, "%s\t", "<reset() 4.1.1.1>");
//
////	IDriver.ResetDelaysCallCountAndTotal();
////	IDriver.GetDelaysCallCount();
////	IDriver.GetDelaysTotal();
//	START_FUNCTION_TRACE("<reset() 4.1.1.1>");
//	hw.dig->reset();
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// connect()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<connect() 4.2.1.1>");
//	hw.dig->disconnect(pin_ID);
//
//	START_FUNCTION_TRACE("<connect() 4.2.1.1>");
//	hw.dig->connect(pin_ID);	// 
//	END_FUNCTION_TRACE;
//
////-------------------------------------
//
//// connect()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<connect() 4.2.1.2>");
//	hw.dig->connect(pin_ID);
//
//	START_FUNCTION_TRACE("<connect() 4.2.1.2>");
//	hw.dig->connect(pin_ID);	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// disconnect()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<disconnect() 4.3.1.1>");
//	hw.dig->connect(pin_ID);
//
//	START_FUNCTION_TRACE("<disconnect() 4.3.1.1>");
//	hw.dig->disconnect(pin_ID);	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// disconnect()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<disconnect() 4.3.1.2>");
//	hw.dig->disconnect(pin_ID);
//
//	START_FUNCTION_TRACE("<disconnect() 4.3.1.2>");
//	hw.dig->disconnect(pin_ID);	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// enable()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<enable() 4.4.1.1>");
//	hw.dig->disable();
//
//	START_FUNCTION_TRACE("<enable() 4.4.1.1>");
//	hw.dig->enable();	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// enable()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<enable() 4.4.1.2>");
//	hw.dig->enable();
//
//	START_FUNCTION_TRACE("<enable() 4.4.1.2>");
//	hw.dig->enable();	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// disable()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<disable() 4.5.1.1>");
//	hw.dig->enable();
//
//	START_FUNCTION_TRACE("<disable() 4.5.1.1>");
//	hw.dig->disable();	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// disable()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<disable() 4.5.1.2>");
//	hw.dig->disable();
//
//	START_FUNCTION_TRACE("<disable() 4.5.1.2>");
//	hw.dig->disable();	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_defaults()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_defaults() 4.6.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->connect(pin_ID);
//	hw.dig->config_clock_source_internal(clock_handle_internal);
//	hw.dig->config_trigger_source_software(false, 0.01, 0.01, hTriggerSource);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource); //?????????????????????????
//
//	START_FUNCTION_TRACE("<set_defaults() 4.6.1.1>");
//	hw.dig->set_defaults(pin_ID, false);	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_defaults()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_defaults() 4.6.1.2>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//
//	for (int i = 0; i < 10; i++)
//	{
//		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_4096);
//		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
//	}
//
//	hw.dig->connect(pin_ID);
//
//	//hw.dig->config_clock_source_external(pin_ID, ext_clk_freq, clcSext);
//	hw.dig->config_clock_source_internal(clock_handle_internal);
//
//	//hw.dig->config_trigger_source_external(pin_ID, edge, level, hTriggerSource);
//	hw.dig->config_trigger_source_software(false, 0.01, 0.01, hTriggerSource);
//
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//
//	//hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource); //?????????????????????????
//
//	START_FUNCTION_TRACE("<set_defaults() 4.6.1.2>");
//	hw.dig->set_defaults(pin_ID, false);	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_defaults()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_defaults() 4.6.1.3>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->connect(pin_ID);
//	hw.dig->config_clock_source_internal(clock_handle_internal);
//	hw.dig->config_trigger_source_software(false, 0.01, 0.01, hTriggerSource);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource); //?????????????????????????
//
//	START_FUNCTION_TRACE("<set_defaults() 4.6.1.3>");
//	hw.dig->set_defaults(pin_ID, true);	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_defaults()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_defaults() 4.6.1.4>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//
//		for (int i = 0; i < 10; i++)
//	{
//		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_4096);
//		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
//	}
//
//	hw.dig->connect(pin_ID);
//	hw.dig->config_clock_source_internal(clock_handle_internal);
//	hw.dig->config_trigger_source_software(false, 0.01, 0.01, hTriggerSource);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource); //?????????????????????????
//
//	START_FUNCTION_TRACE("<set_defaults() 4.6.1.4>");
//	hw.dig->set_defaults(pin_ID, true);	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_defaults()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_defaults() 4.6.2.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//
//	hw.dig->connect(pin_ID);
//	hw.dig->config_clock_source_internal(clock_handle_internal);
//	hw.dig->config_trigger_source_software(false, 0.01, 0.01, hTriggerSource);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource); //?????????????????????????
//
//	START_FUNCTION_TRACE("<set_defaults() 4.6.2.1>");
//	hw.dig->set_defaults();	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_defaults()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_defaults() 4.6.2.2>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//
//	for (int i = 0; i < 10; i++)
//	{
//		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_4096);
//		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
//	}
//
//	hw.dig->connect(pin_ID);
//	hw.dig->config_clock_source_internal(clock_handle_internal);
//	hw.dig->config_trigger_source_software(false, 0.01, 0.01, hTriggerSource);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource); //?????????????????????????
//
//	START_FUNCTION_TRACE("<set_defaults() 4.6.2.2>");
//	hw.dig->set_defaults();	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// release_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<release_waveform() 4.7.1.1>");
//
//	hw.dig->release_waveform(pin_ID);
//
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_2);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_2);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	START_FUNCTION_TRACE("<release_waveform() 4.7.1.1>");
//	hw.dig->release_waveform(pin_ID);	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// release_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<release_waveform() 4.7.1.2>");
//
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	START_FUNCTION_TRACE("<release_waveform() 4.7.1.2>");
//	hw.dig->release_waveform(pin_ID);	// 
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// release_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<release_waveform() 4.7.1.3>");
//
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_2);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_2);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	START_FUNCTION_TRACE("<release_waveform() 4.7.1.3>");
//	hw.dig->release_waveform(pin_ID, wf_name_sig1);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// release_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<release_waveform() 4.7.1.4>");
//
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	START_FUNCTION_TRACE("<release_waveform() 4.7.1.4>");
//	hw.dig->release_waveform(pin_ID, wf_name_sig1);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// release_all_waveforms()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<release_all_waveforms() 4.8.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->define_waveform(pin_ID, wf_name_sig2, samp_count_4096);
//	hw.dig->define_waveform(pin_ID, wf_name_sig3, samp_count_4096);
//	hw.dig->define_waveform(pin_ID, wf_name_sig4, samp_count_4096);
//	hw.dig->define_waveform(pin_ID, wf_name_sig5, samp_count_4096);
//	hw.dig->define_waveform(pin_ID, wf_name_sig6, samp_count_4096);
//	hw.dig->define_waveform(pin_ID, wf_name_sig7, samp_count_4096);
//	hw.dig->define_waveform(pin_ID, wf_name_sig8, samp_count_4096);
//	hw.dig->define_waveform(pin_ID, wf_name_sig9, samp_count_4096);
//	hw.dig->define_waveform(pin_ID, wf_name_sig10, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig2, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig3, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig4, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig5, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig6, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig7, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig8, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig9, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig10, des_samp_freq, act_samp_freq);
//
//	START_FUNCTION_TRACE("<release_all_waveforms() 4.8.1.1>");
//	hw.dig->release_all_waveforms(pin_ID);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// release_all_waveforms()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<release_all_waveforms() 4.8.1.2>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//
//	START_FUNCTION_TRACE("<release_all_waveforms() 4.8.1.2>");
//	hw.dig->release_all_waveforms(pin_ID);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_none()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_none() 4.9.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_none(pin_ID, wf_name_sig1);
//
//	START_FUNCTION_TRACE("<set_filter_none() 4.9.1.1>");
//	hw.dig->set_filter_none(pin_ID, wf_name_sig1);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_none()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_none() 4.9.1.2>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//
//	START_FUNCTION_TRACE("<set_filter_none() 4.9.1.2>");
//	hw.dig->set_filter_none(pin_ID, wf_name_sig1);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_none()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_none() 4.9.1.3>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//
//	START_FUNCTION_TRACE("<set_filter_none() 4.9.1.3>");
//	hw.dig->set_filter_none(pin_ID, wf_name_sig1);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_none()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_none() 4.9.2.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//
//	START_FUNCTION_TRACE("<set_filter_none() 4.9.2.1>");
//	hw.dig->set_filter_none(pin_ID);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_lpf()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_lpf() 4.10.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	lpf_mode = DIG_LPF_DEFAULT;
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//	
//	START_FUNCTION_TRACE("<set_filter_lpf() 4.10.1.1>");
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_lpf()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_lpf() 4.10.1.2>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	lpf_mode = DIG_LPF_NOISE_REDUCTION;
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//	lpf_mode = DIG_LPF_ANTIALIAS;
//
//	START_FUNCTION_TRACE("<set_filter_lpf() 4.10.1.2>");
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_lpf()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_lpf() 4.10.1.3>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	lpf_mode = DIG_LPF_NOISE_REDUCTION;
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//	lpf_mode = DIG_LPF_ANTIALIAS;
//
//	START_FUNCTION_TRACE("<set_filter_lpf() 4.10.1.3>");
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_lpf()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_lpf() 4.10.1.4>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	hw.dig->set_filter_none(pin_ID, wf_name_sig1);
//	
//	START_FUNCTION_TRACE("<set_filter_lpf() 4.10.1.4>");
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// get_lpf_filter()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<get_lpf_filter() 4.11.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	lpf_mode = DIG_LPF_DEFAULT;
//	hw.dig->set_filter_lpf(pin_ID, wf_name_sig1, FC0, lpf_mode);
//	
//	START_FUNCTION_TRACE("<get_lpf_filter() 4.11.1.1>");
//	hw.dig->get_lpf_filter(pin_ID, get_FC0);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// get_lpf_filter()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<get_lpf_filter() 4.11.1.2>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	hw.dig->set_filter_none(pin_ID);
//
//	START_FUNCTION_TRACE("<get_lpf_filter() 4.11.1.2>");
//	hw.dig->get_lpf_filter(pin_ID, get_FC0);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_band_reject()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_band_reject() 4.12.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//
//	START_FUNCTION_TRACE("<set_filter_band_reject() 4.12.1.1>");
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_filter_band_reject()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_filter_band_reject() 4.12.1.2>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	hw.dig->set_filter_none(pin_ID, wf_name_sig1);
//
//	START_FUNCTION_TRACE("<set_filter_band_reject() 4.12.1.2>");
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// get_band_reject_filter()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<get_band_reject_filter() 4.13.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	lpf_mode = DIG_LPF_DEFAULT;
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	
//	START_FUNCTION_TRACE("<get_band_reject_filter() 4.13.1.1>");
//	hw.dig->get_band_reject_filter(pin_ID, get_Fo, get_F_3db_bw);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// get_band_reject_filter()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<get_band_reject_filter() 4.13.1.2>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	hw.dig->set_filter_none(pin_ID);
//	
//	START_FUNCTION_TRACE("<get_band_reject_filter() 4.13.1.2>");
//	hw.dig->get_band_reject_filter(pin_ID, get_Fo, get_F_3db_bw);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// define_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<define_waveform() 4.14.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//
//	START_FUNCTION_TRACE("<define_waveform() 4.14.1.1>");
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// define_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<define_waveform() 4.14.2.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//
//	START_FUNCTION_TRACE("<define_waveform() 4.14.2.1>");
//	hw.dig->define_waveform(wf_name_sig1, msd_wf_4096);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// define_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<define_waveform() 4.14.3.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//
//	START_FUNCTION_TRACE("<define_waveform() 4.14.3.1>");
//	hw.dig->define_waveform(wf_name_sig1, msWV_wf_4096);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// select_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<select_waveform() 4.15.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->set_defaults(pin_ID, true);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->config_clock_source_internal(clock_handle_internal);
//	hw.dig->config_trigger_source_software(false, 0.01, 0.01, hTriggerSource);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clock_handle_internal);
//
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource);
//
//	START_FUNCTION_TRACE("<select_waveform() 4.15.1.1>");
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// select_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<select_waveform() 4.15.1.2>");
//
//	START_FUNCTION_TRACE("<select_waveform() 4.15.1.2>");
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	END_FUNCTION_TRACE;
////-------------------------------------
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->set_defaults(pin_ID, true);
//
//// select_capture_type()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<select_capture_type() 4.16.1.1>");
//
//	hw.dig->select_capture_type(pin_ID, wf_name_sig1, DIG_CT_CURRENT);
//
//	START_FUNCTION_TRACE("<select_capture_type() 4.16.1.1>");
//	hw.dig->select_capture_type(pin_ID, wf_name_sig1, DIG_CT_VOLTAGE);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// select_capture_type()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<select_capture_type() 4.16.1.2>");
//
//	START_FUNCTION_TRACE("<select_capture_type() 4.16.1.2>");
//	hw.dig->select_capture_type(pin_ID, wf_name_sig1, DIG_CT_VOLTAGE);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// select_capture_type()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<select_capture_type() 4.16.2.1>");
//
//	hw.dig->select_capture_type(pin_ID, DIG_CT_CURRENT);
//
//	START_FUNCTION_TRACE("<select_capture_type() 4.16.2.1>");
//	hw.dig->select_capture_type(pin_ID, DIG_CT_VOLTAGE);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// select_capture_type()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<select_capture_type() 4.16.2.2>");
//
//	START_FUNCTION_TRACE("<select_capture_type() 4.16.2.2>");
//	hw.dig->select_capture_type(pin_ID, DIG_CT_VOLTAGE);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_range()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_range() 4.17.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//
//	range = 0.75;
//	hw.dig->set_range(pin_ID, wf_name_sig1, range);
//
//	range = 6;
//
//	START_FUNCTION_TRACE("<set_range() 4.17.1.1>");
//	hw.dig->set_range(pin_ID, wf_name_sig1, range);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_range()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_range() 4.17.1.2>");
//
//	START_FUNCTION_TRACE("<set_range() 4.17.1.2>");
//	hw.dig->set_range(pin_ID, wf_name_sig1, range);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_range()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_range() 4.17.1.3>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	range = 0.75;
//	hw.dig->set_range(pin_ID, wf_name_sig1, range);
//	UF.Timer.Delay(10e-6);
//
//	range = 6;
//
//	START_FUNCTION_TRACE("<set_range() 4.17.1.3>");
//	hw.dig->set_range(pin_ID, wf_name_sig1, range);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_range()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_range() 4.17.1.4>");
//
//	START_FUNCTION_TRACE("<set_range() 4.17.1.4>");
//	hw.dig->set_range(pin_ID, wf_name_sig1, range);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_range()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_range() 4.17.2.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//
//	range = 0.75;
//	hw.dig->set_range(pin_ID, range);
//
//	range = 6;
//
//	START_FUNCTION_TRACE("<set_range() 4.17.2.1>");
//	hw.dig->set_range(pin_ID, range);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_range()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_range() 4.17.2.2>");
//
//	START_FUNCTION_TRACE("<set_range() 4.17.2.2>");
//	hw.dig->set_range(pin_ID, range);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//
//	ms_offset = 1;
//	hw.dig->set_offset(pin_ID, wf_name_sig1, ms_offset);
//
//	ms_offset = 3;
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.1.1>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, ms_offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.1.2>");
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.1.2>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, ms_offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.1.3>");
//
//	ms_offset = 1;
//	hw.dig->set_offset(pin_ID, wf_name_sig1, ms_offset);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	UF.Timer.Delay(10e-6);
//
//	ms_offset = 3;
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.1.3>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, ms_offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.1.4>");
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.1.4>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, ms_offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.2.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//
//	offset = 1;
//	hw.dig->set_offset(pin_ID, wf_name_sig1, offset);
//
//	offset = 3;
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.2.1>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.2.2>");
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.2.2>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.2.3>");
//
//	offset = 1;
//	hw.dig->set_offset(pin_ID, wf_name_sig1, offset);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	UF.Timer.Delay(10e-6);
//
//	offset = 3;
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.2.3>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.2.4>");
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.2.4>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//	hw.dig->release_all_waveforms(pin_ID);
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.3.1>");
//
//	ms_offset = 1;
//	hw.dig->set_offset(pin_ID, ms_offset);
//
//	ms_offset = 3;
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.3.1>");
//	hw.dig->set_offset(pin_ID, ms_offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.3.2>");
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.3.2>");
//	hw.dig->set_offset(pin_ID, ms_offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.4.1>");
//
//	offset = 1;
//	hw.dig->set_offset(pin_ID, wf_name_sig1, offset);
//
//	offset = 3;
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.4.1>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_offset()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_offset() 4.18.4.2>");
//
//	START_FUNCTION_TRACE("<set_offset() 4.18.4.2>");
//	hw.dig->set_offset(pin_ID, wf_name_sig1, offset);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_count()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_count() 4.19.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_2);
//
//	START_FUNCTION_TRACE("<set_sample_count() 4.19.1.1>");
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_count()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_count() 4.19.1.2>");
//
//	START_FUNCTION_TRACE("<set_sample_count() 4.19.1.2>");
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_count()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_count() 4.19.1.3>");
//
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	UF.Timer.Delay(10e-6);
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_2);
//
//	START_FUNCTION_TRACE("<set_sample_count() 4.19.1.3>");
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_count()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_count() 4.19.1.4>");
//
//	START_FUNCTION_TRACE("<set_sample_count() 4.19.1.4>");
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	END_FUNCTION_TRACE;
////-------------------------------------
//hw.dig->release_all_waveforms(pin_ID);
//
//// set_sample_count()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_count() 4.19.2.1>");
//
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_2);
//
//	START_FUNCTION_TRACE("<set_sample_count() 4.19.2.1>");
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_count()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_count() 4.19.2.2>");
//
//	START_FUNCTION_TRACE("<set_sample_count() 4.19.2.2>");
//	hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// config_clock_source_none()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<config_clock_source_none() 4.20.1.1>");
//
//	START_FUNCTION_TRACE("<config_clock_source_none() 4.20.1.1>");
//	hw.dig->config_clock_source_none(clock_handle_none);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// config_clock_source_internal()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<config_clock_source_internal() 4.21.1.1>");
//
//	START_FUNCTION_TRACE("<config_clock_source_internal() 4.21.1.1>");
//	hw.dig->config_clock_source_internal(clock_handle_internal);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// config_clock_source_external()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<config_clock_source_external() 4.22.1.1>");
//
//	START_FUNCTION_TRACE("<config_clock_source_external() 4.22.1.1>");
//	hw.dig->config_clock_source_external(pin_ID, 100, clock_handle_external);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_ref_clock()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_ref_clock() 4.23.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//
//	hw.dig->config_clock_source_none(clcSext);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clcSext);
//	UF.Timer.Delay(10e-6);
//
//	hw.dig->config_clock_source_external(pin_ID, ext_clk_freq, clcSext);
//
//	START_FUNCTION_TRACE("<set_ref_clock() 4.23.1.1>");
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clcSext);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_ref_clock()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_ref_clock() 4.23.1.2>");
//
//	START_FUNCTION_TRACE("<set_ref_clock() 4.23.1.2>");
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clcSext);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_ref_clock()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_ref_clock() 4.23.1.3>");
//
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	hw.dig->config_clock_source_none(clcSext);
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clcSext);
//	UF.Timer.Delay(10e-6);
//
//	hw.dig->config_clock_source_external(pin_ID, ext_clk_freq, clcSext);
//
//	START_FUNCTION_TRACE("<set_ref_clock() 4.23.1.3>");
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clcSext);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_ref_clock()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_ref_clock() 4.23.1.4>");
//
//	START_FUNCTION_TRACE("<set_ref_clock() 4.23.1.4>");
//	hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clcSext);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_ref_clock()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_ref_clock() 4.23.2.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//
//	hw.dig->config_clock_source_none(clcSext);
//	hw.dig->set_ref_clock(pin_ID, clcSext);
//
//	ext_clk_freq = 1000;
//	hw.dig->config_clock_source_external(pin_ID, ext_clk_freq, clcSext);
//
//	START_FUNCTION_TRACE("<set_ref_clock() 4.23.2.1>");
//	hw.dig->set_ref_clock(pin_ID, clcSext);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_ref_clock()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_ref_clock() 4.23.2.2>");
//
//	START_FUNCTION_TRACE("<set_ref_clock() 4.23.2.2>");
//	hw.dig->set_ref_clock(pin_ID, clcSext);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_rate()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_rate() 4.24.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	des_samp_freq = 21e3;
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//
//	des_samp_freq = 41e3;
//
//	START_FUNCTION_TRACE("<set_sample_rate() 4.24.1.1>");
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_rate()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_rate() 4.24.1.2>");
//
//	START_FUNCTION_TRACE("<set_sample_rate() 4.24.1.2>");
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_rate()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_rate() 4.24.1.3>");
//
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	des_samp_freq = 21e3;
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//
//	des_samp_freq = 41e3;
//
//	START_FUNCTION_TRACE("<set_sample_rate() 4.24.1.3>");
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_rate()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_rate() 4.24.1.4>");
//
//	START_FUNCTION_TRACE("<set_sample_rate() 4.24.1.4>");
//	hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_rate()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_rate() 4.24.2.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	des_samp_freq = 21e3;
//	hw.dig->set_sample_rate(pin_ID, des_samp_freq, act_samp_freq);
//
//	des_samp_freq = 41e3;
//
//	START_FUNCTION_TRACE("<set_sample_rate() 4.24.2.1>");
//	hw.dig->set_sample_rate(pin_ID, des_samp_freq, act_samp_freq);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// set_sample_rate()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_sample_rate() 4.24.2.2>");
//
//	START_FUNCTION_TRACE("<set_sample_rate() 4.24.2.2>");
//	hw.dig->set_sample_rate(pin_ID, des_samp_freq, act_samp_freq);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// get_sample_rate()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<get_sample_rate() 4.25.1.1>");
//
//	START_FUNCTION_TRACE("<get_sample_rate() 4.25.1.1>");
//	hw.dig->get_sample_rate(pin_ID, act_samp_freq);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// config_trigger_source_none()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<config_trigger_source_none() 4.26.1.1>");
//
//	START_FUNCTION_TRACE("<config_trigger_source_none() 4.26.1.1>");
//	hw.dig->config_trigger_source_none(hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// config_trigger_source_software()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<config_trigger_source_software() 4.27.1.1>");
//
//	START_FUNCTION_TRACE("<config_trigger_source_software() 4.27.1.1>");
//	hw.dig->config_trigger_source_software(true, 0.01, 0.01, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// config_trigger_source_external()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<config_trigger_source_external() 4.28.1.1>");
//
//	START_FUNCTION_TRACE("<config_trigger_source_external() 4.28.1.1>");
//	hw.dig->config_trigger_source_external(pin_ID, DIG_TRIGGER_EDGE_RISING, level, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// config_trigger_source_analog()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<config_trigger_source_analog() 4.29.1.1>");
//
//	START_FUNCTION_TRACE("<config_trigger_source_analog() 4.29.1.1>");
//	hw.dig->config_trigger_source_analog(pin_ID, coupling, level, hyst, edge, 0.01, 0.01, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// config_trigger_source_digital()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<config_trigger_source_digital() 4.30.1.1>");
//
//	START_FUNCTION_TRACE("<config_trigger_source_digital() 4.30.1.1>");
//	hw.dig->config_trigger_source_digital(pin_ID, edge, 0.01, 0.01, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// trigger()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<trigger() 4.31.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	//hw.dig->set_sample_rate(pin_ID, wf_name_sig1, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_external(pin_ID, ext_clk_freq, clcSext);
//	hw.dig->config_trigger_source_software(true, 0.01, 0.01, hTriggerSource);
//	//hw.dig->set_ref_clock(pin_ID, wf_name_sig1, clcSext);
//	//hw.dig->set_sample_count(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	//hw.dig->set_range(pin_ID, range);
//	//hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource);
//
//	START_FUNCTION_TRACE("<trigger() 4.31.1.1>");
//	hw.dig->trigger(pin_ID);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// capture()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<capture() 4.32.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, wf_name_sig1, samp_count_4096);
//	hw.dig->config_trigger_source_external(pin_ID, edge, level, hTriggerSource);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource);
//
//	hw.dig->config_trigger_source_software(true, 0.01, 0.01, hTriggerSource);
//
//	START_FUNCTION_TRACE("<capture() 4.32.1.1>");
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// capture()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<capture() 4.32.1.2>");
//
//	START_FUNCTION_TRACE("<capture() 4.32.1.2>");
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// capture()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<capture() 4.32.1.3>");
//
//	hw.dig->select_waveform(pin_ID, wf_name_sig1);
//
//	hw.dig->config_trigger_source_external(pin_ID, edge, level, hTriggerSource);
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource);
//
//	hw.dig->config_trigger_source_software(true, 0.01, 0.01, hTriggerSource);
//
//	START_FUNCTION_TRACE("<capture() 4.32.1.3>");
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// capture()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<capture() 4.32.1.4>");
//
//	START_FUNCTION_TRACE("<capture() 4.32.1.4>");
//	hw.dig->capture(pin_ID, wf_name_sig1, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// capture()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<capture() 4.32.2.1>");
//
//	hw.dig->config_trigger_source_external(pin_ID, edge, level, hTriggerSource);
//	hw.dig->capture(pin_ID, hTriggerSource);
//
//	hw.dig->config_trigger_source_software(true, 0.01, 0.01, hTriggerSource);
//
//	START_FUNCTION_TRACE("<capture() 4.32.2.1>");
//	hw.dig->capture(pin_ID, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// capture()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<capture() 4.32.2.2>");
//
//	START_FUNCTION_TRACE("<capture() 4.32.2.2>");
//	hw.dig->capture(pin_ID, hTriggerSource);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.1.1>");
//
//	hw.dig->stop(pin_ID);
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, waveform_name_000001, range);
//	hw.dig->set_offset(pin_ID, waveform_name_000001, offset);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//
//	// CAPTURING state
//	START_FUNCTION_TRACE("<stop() 4.33.1.1>");
//	hw.dig->stop(pin_ID);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.1.2>");
//
//	// ABORTED state
//	START_FUNCTION_TRACE("<stop() 4.33.1.2>");
//	hw.dig->stop(pin_ID);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.1.3>");
//
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//
//	// WAITING_FOR_ARM
//	START_FUNCTION_TRACE("<stop() 4.33.1.3>");
//	hw.dig->stop(pin_ID);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.1.4>");
//
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//
//	// WAITING_FOR_TRIGGER
//	START_FUNCTION_TRACE("<stop() 4.33.1.4>");
//	hw.dig->stop(pin_ID);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.1.5>");
//
//	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//	UF.Timer.Delay(1/samp_freq * 1024);
//
//	// IDLE state
//	START_FUNCTION_TRACE("<stop() 4.33.1.5>");
//	hw.dig->stop(pin_ID);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.2.1>");
//
//	hw.dig->stop(pin_ID);
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, waveform_name_000001, range);
//	hw.dig->set_offset(pin_ID, waveform_name_000001, offset);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//
//	// CAPTURING state
//	START_FUNCTION_TRACE("<stop() 4.33.2.1>");
//	hw.dig->stop();
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.2.2>");
//
//	// ABORTED state
//	START_FUNCTION_TRACE("<stop() 4.33.2.2>");
//	hw.dig->stop();
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.2.3>");
//
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//
//	// WAITING_FOR_ARM
//	START_FUNCTION_TRACE("<stop() 4.33.2.3>");
//	hw.dig->stop();
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.2.4>");
//
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//
//	// WAITING_FOR_TRIGGER
//	START_FUNCTION_TRACE("<stop() 4.33.2.4>");
//	hw.dig->stop();
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// stop()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<stop() 4.33.2.5>");
//
//	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//	UF.Timer.Delay(1/samp_freq * 1024);
//
//	// IDLE state
//	START_FUNCTION_TRACE("<stop() 4.33.2.5>");
//	hw.dig->stop();
//	END_FUNCTION_TRACE;
//-------------------------------------
//
// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.1.1>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000002, msWV_wf_2);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000002, samp_count_2);
//	hw.dig->select_waveform(pin_ID, waveform_name_000002);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(1/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.1.1>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msWV_wf_2, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.1.2>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(2/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.1.2>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msWV_wf_1024, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.1.3>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000002, msWV_wf_2_CRECT);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000002, samp_count_2);
//	hw.dig->select_waveform(pin_ID, waveform_name_000002);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(1/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.1.3>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msWV_wf_2_CRECT, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.1.4>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024_CRECT);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(2/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.1.4>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msWV_wf_1024_CRECT, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.1.5>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000002, msWV_wf_2_POLAR);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000002, samp_count_2);
//	hw.dig->select_waveform(pin_ID, waveform_name_000002);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(1/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.1.5>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msWV_wf_2_POLAR, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.1.6>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024_POLAR);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(2/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.1.6>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msWV_wf_1024_POLAR, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.1.7>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000002, msWV_wf_2_RLONG);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000002, samp_count_2);
//	hw.dig->select_waveform(pin_ID, waveform_name_000002);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(1/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.1.7>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msWV_wf_2_RLONG, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.1.8>");
//
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024_RLONG);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(2/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.1.8>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msWV_wf_1024_RLONG, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.2.1>");
//
//	hw.dig->stop(pin_ID);
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000002, msd_wf_2);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000002, samp_count_2);
//	hw.dig->select_waveform(pin_ID, waveform_name_000002);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(2/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.2.1>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msd_wf_2, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.2.2>");
//
//	hw.dig->stop(pin_ID);
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(waveform_name_000001, msd_wf_1024);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(2/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.2.2>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msd_wf_1024, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.3.1>");
//
//	hw.dig->stop(pin_ID);
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_2);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(2/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.3.1>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msu_wf_2, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// read_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<read_waveform() 4.34.3.2>");
//
//	hw.dig->stop(pin_ID);
//	hw.dig->release_all_waveforms(pin_ID);
//	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
//	hw.dig->config_clock_source_internal(clcSext);
//	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
//	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
//	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
//	hw.dig->select_waveform(pin_ID, waveform_name_000001);
//	hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
//	hw.dig->set_range(pin_ID, range);
//	hw.dig->set_offset(pin_ID, offset);
//	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
//	hw.dig->trigger(pin_ID);
//
//	hw.dig->get_sample_rate(pin., act_samp_freq);
//	act_samp_freq.get_site_pin_sample_value(1, pin., 0, &samp_freq);
//	UF.Timer.Delay(2/samp_freq * 1024);
//
//	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
//	for(int site = 1; site <= sites_count; site++)
//	{
//		if(UF.Site.IsSiteActive(site))
//		{
//			status = 0;
//			ms_capt_status.get_site_pin_sample_value(site, pin., 0, &status);
//			if(status != DIG_WF_IDLE)
//				UF.Common.ErrorMessage("The capturing is not completed.");
//		}
//	}
//
//	START_FUNCTION_TRACE("<read_waveform() 4.34.3.2>");
//	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msu_wf_1024, ms_capt_status, &ms_meas_valid);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//// query_waveform()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<query_waveform() 4.35.1.1>");
//
//
//	START_FUNCTION_TRACE("<query_waveform() 4.35.1.1>");
//	hw.dig->query_waveform(pin_ID, wf_name_sig1, ms_capt_status);
//	END_FUNCTION_TRACE;
////-------------------------------------
//
//
//
//	memset(s, 0, sizeof(s));
//	sprintf(s, "DIG_XVI_%dsite_case", active_sites_count);
//
//	dump_data_to_file(s, func_name, time, TestNum);
//
//	for (int api_count = 0; api_count < TestNum; api_count++)
//	{
//		simpleDatalog(time[api_count], POWER_UNIT, api_count + 1, first_active_site);
//	}
//
//#ifndef BENCHMARK_ONLY
//	dump_data_to_file_ex(s, func_name, exec_time_result, TestNum);
//#endif
//}
}
