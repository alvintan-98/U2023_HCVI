//==============================================================================
// benchmark_cases.cpp (User function)
//
//	void benchmark_cases_user_init(test_function& func)
//	void benchmark_cases(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "benchmark_cases.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void benchmark_cases_user_init(test_function& func)
{
	benchmark_cases_params *ours;
	ours = (benchmark_cases_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void benchmark_cases(test_function& func)
{
	// The two lines below must be the first two in the function.
	benchmark_cases_params *ours;
	ours = (benchmark_cases_params *)func.params;
	int sites_count = 0;											// number of sites
	int active_sites_count = 0;
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	//char s[1024];
	bool pin_or_pin_group = ours->pin_group_used;
	int pin_ID, pin_ID_diff,pin_ID_2;

	hw.vi->disable_alarm_checking();
	UF.Site.GetSiteCount(sites_count);

	for(int i_site = 1; i_site <= sites_count; i_site++)
	{
		if(UF.Site.IsSiteActive(i_site))
			active_sites_count++;
	}

	int first_active_site;
	for (int i = sites_count; i > 0; i--)
		if (UF.Site.IsSiteActive(i))
			first_active_site = i;

	site1_status = UF.Site.IsSiteActive(1);
	site2_status = UF.Site.IsSiteActive(2);
	site3_status = UF.Site.IsSiteActive(3);
	site4_status = UF.Site.IsSiteActive(4);


	if (pin_or_pin_group)
	{
		pin_ID = pin_group.FH1;
		pin_ID_diff = pin_group.MH1;
		pin_ID_2 = pin_group.FH2;
	}
	else
	{
		pin_ID  = pin.FH_1;
		pin_ID_diff = pin.MH_1;
		pin_ID_2 = pin.FH_2;
	}

	msDouble samp_rate_get_ms(pin_ID);
	int read_count = 0, write_count = 0;
	char test_desc[256] = {0};
	char msg[256] = {0};


	int TestNum = 1;
	//memset(time, 0, sizeof(double)*NUMBER_OF_TESTS);

/////////////////////////////////////////////////////////////////////
char	waveform_name_000001[] =  "waveform_name_000001",
		waveform_name_000002[] =  "waveform_name_000002",
		waveform_name_000003[] =  "waveform_name_000003",
		waveform_name_000004[] =  "waveform_name_000004",
		waveform_name_000005[] =  "waveform_name_000005",
		waveform_name_000006[] =  "waveform_name_000006",
		waveform_name_000007[] =  "waveform_name_000007",
		waveform_name_000008[] =  "waveform_name_000008",
		waveform_name_000009[] =  "waveform_name_000009",
		waveform_name_000010[] =  "waveform_name_000010"
		;

char wf_name[10][32] = 
{
	"waveform_name_000001",
	"waveform_name_000002",
	"waveform_name_000003",
	"waveform_name_000004",
	"waveform_name_000005",
	"waveform_name_000006",
	"waveform_name_000007",
	"waveform_name_000008",
	"waveform_name_000009",
	"waveform_name_000010"
};

	UINT32 samp_count_1024 = 1024;
	UINT32 samp_count_2 = 2;
	double samp_freq = 100e3;
	msUInt msu_wf_1024(pin_ID, 1024);
	msUInt msu_wf_2(pin_ID, 2);
	msDouble msd_wf_1024(pin_ID, 1024);
	msDouble msd_wf_2(pin_ID, 2);
	msWaveForm msWV_wf1_1024(pin_ID, 1024, RRECT, waveform_name_000001);
	msWV_wf1_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf2_1024(pin_ID, 1024, RRECT, waveform_name_000002);
	msWV_wf2_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf3_1024(pin_ID, 1024, RRECT, waveform_name_000003);
	msWV_wf3_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf4_1024(pin_ID, 1024, RRECT, waveform_name_000004);
	msWV_wf4_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf5_1024(pin_ID, 1024, RRECT, waveform_name_000005);
	msWV_wf5_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf6_1024(pin_ID, 1024, RRECT, waveform_name_000006);
	msWV_wf6_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf7_1024(pin_ID, 1024, RRECT, waveform_name_000007);
	msWV_wf7_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf8_1024(pin_ID, 1024, RRECT, waveform_name_000008);
	msWV_wf8_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf9_1024(pin_ID, 1024, RRECT, waveform_name_000009);
	msWV_wf9_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf10_1024(pin_ID, 1024, RRECT, waveform_name_000010);
	msWV_wf10_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf11_1024(pin_ID, 1024, RRECT, "waveform_name_000011");
	msWV_wf11_1024.set_x_scale(1/samp_freq);

	msWaveForm msWV_wf_1024(pin_ID, 1024, RRECT, waveform_name_000001);
	msWV_wf_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf_2(pin_ID, 2, RRECT, waveform_name_000002);
	msWV_wf_2.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf_1024_CRECT(pin_ID, 513, CRECT, waveform_name_000001);
	msWV_wf_1024_CRECT.set_x_scale(1/samp_freq);

	msWaveForm msWV_wf_2_CRECT(pin_ID, 9, CRECT, waveform_name_000002);
	msWV_wf_2_CRECT.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf_1024_POLAR(pin_ID, 513, POLAR, waveform_name_000001);
	msWV_wf_1024_POLAR.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf_2_POLAR(pin_ID, 9, POLAR, waveform_name_000002);
	msWV_wf_2_POLAR.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf_1024_RLONG(pin_ID, 1024, RLONG, waveform_name_000001);
	msWV_wf_1024_RLONG.set_x_scale(1/samp_freq);
	msWaveForm msWV_wf_2_RLONG(pin_ID, 2, RLONG, waveform_name_000002);
	msWV_wf_2_RLONG.set_x_scale(1/samp_freq);
	double timeout = 0;
	msBool ms_meas_valid(pin_ID);
	msUShort ms_capt_status(pin_ID);
	unsigned short status = 0;
	msUInt not_captured(pin_ID);
	unsigned int n_captured = 0;
	//double samp_freq = 0;

	msDouble des_samp_freq(pin_ID);
	msDouble act_samp_freq(pin_ID);
	double des_dig_freq = 199e3;
	des_samp_freq = des_dig_freq;

	msDouble des_samp_freq_diff(pin_ID_diff);
	msDouble act_samp_freq_diff(pin_ID_diff);
	des_samp_freq_diff = 200e3;


	DIG_TRIGGER_HANDLE_t hTriggerSource;
	DIG_TRIGGER_EDGE_e edge = DIG_TRIGGER_EDGE_RISING;
	DIG_CLOCK_SRC_HANDLE_t clcSext, clock_handle_none, clock_handle_internal, clock_handle_external;
	DIG_COUPLING_e coupling = DIG_COUPLING_HF_REJECT;
	double hyst = 0.5;

	double level = 3.5;
	double ext_clk_freq = 200;
	double v_range = 1.5;
	double offset = 3;
	msDouble ms_offset(pin_ID);
	double vdiff_range = 2;
	double i_range = 10e-3;
	msDouble ms_FC0(pin_ID);
	msDouble ms_FC0_diff(pin_ID_diff);
	double FC0;
	DIG_LPF_USAGE_e lpf_mode;
	ms_FC0 = 20e3;
	ms_FC0_diff= 20e3;
	FC0 = 20e3;
	lpf_mode = DIG_LPF_DEFAULT;
	msDouble get_FC0(pin_ID);

	msDouble ms_Fo(pin_ID);
	msDouble ms_F_3db_bw(pin_ID);
	ms_Fo = 1e3;
	ms_F_3db_bw = 2;
	msDouble get_Fo(pin_ID);
	msDouble get_F_3db_bw(pin_ID);
	msDouble result_ret(pin_ID);
// reset()-------------------------------------
	printf("\n", "<reset() 4.1.1.1>");

//	IDriver.ResetDelaysCallCountAndTotal();
//	IDriver.GetDelaysCallCount();
//	IDriver.GetDelaysTotal();
//	//START_FUNCTION_TRACE("<reset() 4.1.1.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->reset();
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//1
////
//////	//END_FUNCTION_TRACE;
//////-------------------------------------
////
// connect()-------------------------------------
	printf("\n<connect() 4.2.1.1>");
	hw.dig->disconnect(pin_ID);

	////START_FUNCTION_TRACE("<connect() 4.2.1.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->connect(pin_ID);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//2
	
	////END_FUNCTION_TRACE;

//-------------------------------------

// connect()-------------------------------------
	printf("\n<connect() 4.2.1.2>");
	hw.dig->connect(pin_ID);

	////START_FUNCTION_TRACE("<connect() 4.2.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->connect(pin_ID);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//3
	////END_FUNCTION_TRACE;
//-------------------------------------

// disconnect()-------------------------------------
	printf("\n<disconnect() 4.3.1.1>");
	hw.dig->connect(pin_ID);

	////START_FUNCTION_TRACE("<disconnect() 4.3.1.1>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->disconnect(pin_ID);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//4
	////END_FUNCTION_TRACE;
//-------------------------------------

// disconnect()-------------------------------------
	printf("\n<disconnect() 4.3.1.2>");
	hw.dig->disconnect(pin_ID);

	////START_FUNCTION_TRACE("<disconnect() 4.3.1.2>");
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->disconnect(pin_ID);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//5
	////END_FUNCTION_TRACE;
//-------------------------------------

// enable()-------------------------------------
	printf("\n<enable() 4.4.1.1>");
	hw.dig->disable();

	////START_FUNCTION_TRACE("<enable() 4.4.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->enable();	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//6
	////END_FUNCTION_TRACE;
//-------------------------------------

// enable()-------------------------------------
	printf("\n<enable() 4.4.1.2>");
	hw.dig->enable();

	////START_FUNCTION_TRACE("<enable() 4.4.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->enable();	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//7
	////END_FUNCTION_TRACE;
//-------------------------------------

// disable()-------------------------------------
	printf("\n<disable() 4.5.1.1>");
	hw.dig->enable();

	//START_FUNCTION_TRACE("<disable() 4.5.1.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->disable();	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//8
	//END_FUNCTION_TRACE;
//-------------------------------------

// disable()-------------------------------------
	printf("\n<disable() 4.5.1.2>");
	hw.dig->disable();

	//START_FUNCTION_TRACE("<disable() 4.5.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->disable();	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//9
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.1.1>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.01, 0.01, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults(pin_ID, false);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//10
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.1.2>");

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}

	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.00, 0.00, hTriggerSource);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000010, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.1.2>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults(pin_ID, false);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//11
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.1.3>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.00, 0.00, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.1.3>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults(pin_ID, true);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//12
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.1.4>");

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}

	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000010, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.1.4>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults(pin_ID, true);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//13
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.1.5>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0., 0., hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	UF.Timer.Delay(10/samp_freq * samp_count_1024);
	//START_FUNCTION_TRACE("<set_defaults() 4.6.1.5>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults(pin_ID, false);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//14
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.1.6>");

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}

	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000010);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);
	hw.dig->capture(pin_ID, waveform_name_000010, hTriggerSource);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.1.6>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults(pin_ID, false);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//15
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.1.7>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	UF.Timer.Delay(10/samp_freq * samp_count_1024);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.1.7>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults(pin_ID, true);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID); //16
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.1.8>");

	hw.dig->release_all_waveforms(pin_ID);

		for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}

	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000010);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);
	hw.dig->capture(pin_ID, waveform_name_000010, hTriggerSource);
	UF.Timer.Delay(10/samp_freq * samp_count_1024);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.1.8>");
		
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults(pin_ID, true);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID); //17
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.2.1>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);

	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.00, 0.00, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.2.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults();	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//18
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.2.2>");

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}

	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.00, 0.00, hTriggerSource);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000010, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);
	UF.Timer.Delay(10/samp_freq * samp_count_1024);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.2.2>");
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults();	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID); //19
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.2.3>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);

	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	UF.Timer.Delay(10/samp_freq * samp_count_1024);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.2.3>");
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults();	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID); //20
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_defaults()-------------------------------------
	printf("\n<set_defaults() 4.6.2.4>");

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_1024);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}

	hw.dig->connect(pin_ID);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000010);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);
	hw.dig->capture(pin_ID, waveform_name_000010, hTriggerSource);

	//START_FUNCTION_TRACE("<set_defaults() 4.6.2.4>");
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_defaults();	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//21	// 
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_waveform()-------------------------------------
	printf("\n<release_waveform() 4.7.1.1>");

	hw.dig->release_waveform(pin_ID);

	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);

	//START_FUNCTION_TRACE("<release_waveform() 4.7.1.1>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_waveform(pin_ID);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//22
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_waveform()-------------------------------------
	printf("\n<release_waveform() 4.7.1.2>");

	hw.dig->release_waveform(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}

	//START_FUNCTION_TRACE("<release_waveform() 4.7.1.2>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_waveform(pin_ID);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//23
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_waveform()-------------------------------------
	printf("\n<release_waveform() 4.7.1.3>");

	hw.dig->release_waveform(pin_ID);

	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);

	//START_FUNCTION_TRACE("<release_waveform() 4.7.1.3>");
		
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_waveform(pin_ID, waveform_name_000001);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//24
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_waveform()-------------------------------------
	printf("\n<release_waveform() 4.7.1.4>");

	hw.dig->release_waveform(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}

	//START_FUNCTION_TRACE("<release_waveform() 4.7.1.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_waveform(pin_ID, waveform_name_000010);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//25
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_waveform()-------------------------------------
	printf("\n<release_waveform() 4.7.1.5>");

	hw.dig->stop(pin_ID);
	hw.dig->release_waveform(pin_ID);

	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);

	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<release_waveform() 4.7.1.5>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_waveform(pin_ID);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//26
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_waveform()-------------------------------------
	printf("\n<release_waveform() 4.7.1.6>");

	hw.dig->release_waveform(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}

	hw.dig->select_waveform(pin_ID, waveform_name_000010);

	//START_FUNCTION_TRACE("<release_waveform() 4.7.1.6>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_waveform(pin_ID);	// 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//27
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_waveform()-------------------------------------
	printf("\n<release_waveform() 4.7.1.7>");

	hw.dig->release_waveform(pin_ID);

	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);

	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<release_waveform() 4.7.1.7>");
	
		
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_waveform(pin_ID, waveform_name_000001); 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//28
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_waveform()-------------------------------------
	printf("\n<release_waveform() 4.7.1.8>");

	hw.dig->release_waveform(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_count(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
		hw.dig->set_ref_clock(pin_ID, wf_name[i], clock_handle_internal);
	}
	hw.dig->select_waveform(pin_ID, waveform_name_000010);

	//START_FUNCTION_TRACE("<release_waveform() 4.7.1.8>");
		
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_waveform(pin_ID, waveform_name_000010); 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//29
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_all_waveforms()-------------------------------------
	printf("\n<release_all_waveforms() 4.8.1.1>");

	hw.dig->release_all_waveforms(pin_ID);

	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_2);

	//START_FUNCTION_TRACE("<release_all_waveforms() 4.8.1.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_all_waveforms(pin_ID); 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//30
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_all_waveforms()-------------------------------------
	printf("\n<release_all_waveforms() 4.8.1.2>");

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
	}

	//START_FUNCTION_TRACE("<release_all_waveforms() 4.8.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_all_waveforms(pin_ID); 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//31
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_all_waveforms()-------------------------------------
	printf("\n<release_all_waveforms() 4.8.1.3>");

	hw.dig->release_all_waveforms(pin_ID);

	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<release_all_waveforms() 4.8.1.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_all_waveforms(pin_ID); 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//32
	//END_FUNCTION_TRACE;
//-------------------------------------

// release_all_waveforms()-------------------------------------
	printf("\n<release_all_waveforms() 4.8.1.4>");

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_2);
		hw.dig->set_sample_rate(pin_ID, wf_name[i], des_samp_freq, act_samp_freq);
	}

	hw.dig->select_waveform(pin_ID, waveform_name_000010);

	//START_FUNCTION_TRACE("<release_all_waveforms() 4.8.1.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->release_all_waveforms(pin_ID); 
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//33
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_none()-------------------------------------
	printf("\n<set_filter_none() 4.9.1.1>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_none(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<set_filter_none() 4.9.1.1>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//34
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_none()-------------------------------------
	printf("\n<set_filter_none() 4.9.1.2>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_none() 4.9.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//35
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_none()-------------------------------------
	printf("\n<set_filter_none() 4.9.1.3>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_none(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<set_filter_none() 4.9.1.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//36
	//END_FUNCTION_TRACE;
//-------------------------------------
// set_filter_none()-------------------------------------
	printf("\n<set_filter_none() 4.9.1.4>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_none() 4.9.1.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//37
	//END_FUNCTION_TRACE;
// set_filter_none()-------------------------------------
	printf("\n<set_filter_none() 4.9.2.1>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_none(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<set_filter_none() 4.9.2.1>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_none(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//38
	//END_FUNCTION_TRACE;
//-------------------------------------
// set_filter_none()-------------------------------------
	printf("\n<set_filter_none() 4.9.2.2>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_none() 4.9.2.1>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_none(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//39
	//END_FUNCTION_TRACE;
//-------------------------------------
	// set_filter_none()-------------------------------------
	printf("\n<set_filter_none() 4.9.2.3>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_none(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<set_filter_none() 4.9.2.1>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_none(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//40
	//END_FUNCTION_TRACE;
//-------------------------------------
	// set_filter_none()-------------------------------------
	printf("\n<set_filter_none() 4.9.2.4>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_none() 4.9.2.4>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_none(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//41
	//END_FUNCTION_TRACE;
//-------------------------------------
// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.1.1>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.1.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//42
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.1.2>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	lpf_mode = DIG_LPF_NOISE_REDUCTION;

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//43
	//END_FUNCTION_TRACE;
	// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.1.3>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);
	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.1.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//44
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.1.4>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	lpf_mode = DIG_LPF_NOISE_REDUCTION;

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.1.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//45
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.2.1>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.2.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//46
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.2.2>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	
	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.2.2>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//47
	//END_FUNCTION_TRACE;


// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.2.3>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);

	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.2.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//48
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.2.4>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	
	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.2.4>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//49
	//END_FUNCTION_TRACE;

//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.3.1>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.3.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//50
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.3.2>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	lpf_mode = DIG_LPF_NOISE_REDUCTION;

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.3.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//51
	//END_FUNCTION_TRACE;

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.3.3>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);

	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.3.3>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//52
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.3.4>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	lpf_mode = DIG_LPF_NOISE_REDUCTION;

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.3.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//53
	//END_FUNCTION_TRACE;


//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.4.1>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	hw.dig->set_filter_lpf(pin_ID, FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.4.1>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//54
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.4.2>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	
	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.4.2>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//55
	//END_FUNCTION_TRACE;
// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.4.3>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);

	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	hw.dig->set_filter_lpf(pin_ID, FC0, lpf_mode);

	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.4.3>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//56
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_filter_lpf()-------------------------------------
	printf("\n<set_filter_lpf() 4.10.4.4>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	//hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->set_filter_none(pin_ID, waveform_name_000001);
	lpf_mode = DIG_LPF_NOISE_REDUCTION;
	
	//START_FUNCTION_TRACE("<set_filter_lpf() 4.10.4.4>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_filter_lpf(pin_ID, FC0, lpf_mode);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//57
	//END_FUNCTION_TRACE;
	//-------------------------------------

// get_lpf_filter()-------------------------------------
	printf("\n<get_lpf_filter() 4.11.1.1>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	lpf_mode = DIG_LPF_DEFAULT;
	hw.dig->set_filter_lpf(pin_ID, waveform_name_000001, ms_FC0, lpf_mode);
	
	//START_FUNCTION_TRACE("<get_lpf_filter() 4.11.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->get_lpf_filter(pin_ID, get_FC0);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//58
	//END_FUNCTION_TRACE;
//-------------------------------------

// get_lpf_filter()-------------------------------------
	printf("\n<get_lpf_filter() 4.11.1.2>");

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->set_filter_none(pin_ID);

	//START_FUNCTION_TRACE("<get_lpf_filter() 4.11.1.2>");

	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->get_lpf_filter(pin_ID, get_FC0);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);//59
	//END_FUNCTION_TRACE;

//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.1.1>");//60

	hw.dig->release_all_waveforms(pin_ID);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.1.2>");//61

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.1.3>");//62

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(pin_ID, wf_name[i], samp_count_1024);
	}

	//START_FUNCTION_TRACE("<define_waveform() 4.14.1.3>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(pin_ID, "waveform_name_000011", samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.1.4>");//63

	hw.dig->release_all_waveforms(pin_ID);

	char str256[256] = {0};
	str256[0] = 'A';
	for (int i = 1; i < 254; i++)
		str256[i] = 'a';

	//START_FUNCTION_TRACE("<define_waveform() 4.14.1.4>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(pin_ID, str256, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.2.1>");//64

	hw.dig->release_all_waveforms(pin_ID);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.2.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msd_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.2.2>");//65

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000001, msd_wf_1024);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.2.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msd_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.2.3>");//66

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 0; i < 10; i++)
	{
		hw.dig->define_waveform(wf_name[i], msd_wf_1024);
	}

	//START_FUNCTION_TRACE("<define_waveform() 4.14.2.3>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform("waveform_name_000011", msd_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.2.4>");//67

	hw.dig->release_all_waveforms(pin_ID);

	for (int i = 1; i < 254; i++)
		str256[i] = 'a';

	//START_FUNCTION_TRACE("<define_waveform() 4.14.2.4>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(str256, msd_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.1>");//68

	hw.dig->release_all_waveforms(pin_ID);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.2>");//69

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.3>");//70

	hw.dig->release_all_waveforms(pin_ID);
	//msWaveForm msWV_wf1_1024(pin_ID, 1024, RRECT, waveform_name_000001);
	//msWV_wf1_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf2_1024(pin_ID, 1024, RRECT, waveform_name_000002);
	//msWV_wf2_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf3_1024(pin_ID, 1024, RRECT, waveform_name_000003);
	//msWV_wf3_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf4_1024(pin_ID, 1024, RRECT, waveform_name_000004);
	//msWV_wf4_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf5_1024(pin_ID, 1024, RRECT, waveform_name_000005);
	//msWV_wf5_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf6_1024(pin_ID, 1024, RRECT, waveform_name_000006);
	//msWV_wf6_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf7_1024(pin_ID, 1024, RRECT, waveform_name_000007);
	//msWV_wf7_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf8_1024(pin_ID, 1024, RRECT, waveform_name_000008);
	//msWV_wf8_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf9_1024(pin_ID, 1024, RRECT, waveform_name_000009);
	//msWV_wf9_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf10_1024(pin_ID, 1024, RRECT, waveform_name_000010);
	//msWV_wf10_1024.set_x_scale(5.0e-6);
	//msWaveForm msWV_wf11_1024(pin_ID, 1024, RRECT, "waveform_name_000011");
	//	msWV_wf11_1024.set_x_scale(5.0e-6);
	hw.dig->define_waveform(wf_name[0], msWV_wf1_1024);
	hw.dig->define_waveform(wf_name[1], msWV_wf2_1024);
	hw.dig->define_waveform(wf_name[2], msWV_wf3_1024);
	hw.dig->define_waveform(wf_name[3], msWV_wf4_1024);
	hw.dig->define_waveform(wf_name[4], msWV_wf5_1024);
	hw.dig->define_waveform(wf_name[5], msWV_wf6_1024);
	hw.dig->define_waveform(wf_name[6], msWV_wf7_1024);
	hw.dig->define_waveform(wf_name[7], msWV_wf8_1024);
	hw.dig->define_waveform(wf_name[8], msWV_wf9_1024);
	hw.dig->define_waveform(wf_name[9], msWV_wf10_1024);

	
	
	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.3>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform("waveform_name_000011", msWV_wf11_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.4>");//71

	hw.dig->release_all_waveforms(pin_ID);

	str256[0] = 'A';
	for (int i = 1; i < 235; i++)
		str256[i] = 'a';
	str256[235] = 0;
	suppress = FALSE;

	msWaveForm msWV_wfMax_1024(pin_ID, 1024, RRECT, str256);
msWV_wfMax_1024.set_x_scale(5.0e-6);
	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.4>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(str256, msWV_wfMax_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.5>");//72

	hw.dig->release_all_waveforms(pin_ID);
	msWaveForm msWV_CRECT_wf_1024(pin_ID, 513, CRECT, waveform_name_000001);
	msWV_CRECT_wf_1024.set_x_scale(5.0e-6);
	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.5>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msWV_CRECT_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.6>");//73

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000001, msWV_CRECT_wf_1024);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.6>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msWV_CRECT_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.7>");//74

	hw.dig->release_all_waveforms(pin_ID);

	msWaveForm msWV_CRECT_wf1_1024(pin_ID, 513, CRECT, waveform_name_000001);
	msWV_CRECT_wf1_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf2_1024(pin_ID, 513, CRECT, waveform_name_000002);
	msWV_CRECT_wf2_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf3_1024(pin_ID, 513, CRECT, waveform_name_000003);
	msWV_CRECT_wf3_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf4_1024(pin_ID, 513, CRECT, waveform_name_000004);
	msWV_CRECT_wf4_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf5_1024(pin_ID, 513, CRECT, waveform_name_000005);
	msWV_CRECT_wf5_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf6_1024(pin_ID, 513, CRECT, waveform_name_000006);
	msWV_CRECT_wf6_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf7_1024(pin_ID, 513, CRECT, waveform_name_000007);
	msWV_CRECT_wf7_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf8_1024(pin_ID, 513, CRECT, waveform_name_000008);
	msWV_CRECT_wf8_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf9_1024(pin_ID, 513, CRECT, waveform_name_000009);
	msWV_CRECT_wf9_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf10_1024(pin_ID, 513, CRECT, waveform_name_000010);
	msWV_CRECT_wf10_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_CRECT_wf11_1024(pin_ID, 513, CRECT, "waveform_name_000011");
	msWV_CRECT_wf11_1024.set_x_scale(1/samp_freq);
	hw.dig->define_waveform(wf_name[0], msWV_CRECT_wf1_1024);
	hw.dig->define_waveform(wf_name[1], msWV_CRECT_wf2_1024);
	hw.dig->define_waveform(wf_name[2], msWV_CRECT_wf3_1024);
	hw.dig->define_waveform(wf_name[3], msWV_CRECT_wf4_1024);
	hw.dig->define_waveform(wf_name[4], msWV_CRECT_wf5_1024);
	hw.dig->define_waveform(wf_name[5], msWV_CRECT_wf6_1024);
	hw.dig->define_waveform(wf_name[6], msWV_CRECT_wf7_1024);
	hw.dig->define_waveform(wf_name[7], msWV_CRECT_wf8_1024);
	hw.dig->define_waveform(wf_name[8], msWV_CRECT_wf9_1024);
	hw.dig->define_waveform(wf_name[9], msWV_CRECT_wf10_1024);

	


	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.7>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform("waveform_name_000011", msWV_CRECT_wf11_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.8>");//75

	hw.dig->release_all_waveforms(pin_ID);

	str256[0] = 'A';
	for (int i = 1; i < 235; i++)
		str256[i] = 'a';
	str256[235] = 0;
	msWaveForm msWV_wf_CRECT_Max_1024(pin_ID, 513, CRECT, str256);
msWV_wf_CRECT_Max_1024.set_x_scale(5.0e-6);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.8>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(str256, msWV_wf_CRECT_Max_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.9>");//76

	hw.dig->release_all_waveforms(pin_ID);
	msWaveForm msWV_POLAR_wf_1024(pin_ID, 513, POLAR, waveform_name_000001);
	msWV_POLAR_wf_1024.set_x_scale(1/samp_freq);
	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.9>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msWV_POLAR_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.10>");//77

	hw.dig->release_all_waveforms(pin_ID);
	//msWaveForm msWV_POLAR_wf_1024(pin_ID, 1024, POLAR, waveform_name_000001);
	//msWV_POLAR_wf_1024.set_x_scale(5.0e-6);
	hw.dig->define_waveform(waveform_name_000001, msWV_POLAR_wf_1024);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.10>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msWV_POLAR_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.11>");//78

	hw.dig->release_all_waveforms(pin_ID);

msWaveForm msWV_POLAR_wf1_1024(pin_ID, 513, POLAR, waveform_name_000001);
	msWV_POLAR_wf1_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf2_1024(pin_ID, 513, POLAR, waveform_name_000002);
	msWV_POLAR_wf2_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf3_1024(pin_ID, 513, POLAR, waveform_name_000003);
	msWV_POLAR_wf3_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf4_1024(pin_ID, 513, POLAR, waveform_name_000004);
	msWV_POLAR_wf4_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf5_1024(pin_ID, 513, POLAR, waveform_name_000005);
	msWV_POLAR_wf5_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf6_1024(pin_ID, 513, POLAR, waveform_name_000006);
	msWV_POLAR_wf6_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf7_1024(pin_ID, 513, POLAR, waveform_name_000007);
	msWV_POLAR_wf7_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf8_1024(pin_ID, 513, POLAR, waveform_name_000008);
	msWV_POLAR_wf8_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf9_1024(pin_ID, 513, POLAR, waveform_name_000009);
	msWV_POLAR_wf9_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf10_1024(pin_ID, 513, POLAR, waveform_name_000010);
	msWV_POLAR_wf10_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_POLAR_wf11_1024(pin_ID, 513, POLAR, "waveform_name_000011");
	msWV_POLAR_wf11_1024.set_x_scale(1/samp_freq);
	hw.dig->define_waveform(wf_name[0], msWV_POLAR_wf1_1024);
	hw.dig->define_waveform(wf_name[1], msWV_POLAR_wf2_1024);
	hw.dig->define_waveform(wf_name[2], msWV_POLAR_wf3_1024);
	hw.dig->define_waveform(wf_name[3], msWV_POLAR_wf4_1024);
	hw.dig->define_waveform(wf_name[4], msWV_POLAR_wf5_1024);
	hw.dig->define_waveform(wf_name[5], msWV_POLAR_wf6_1024);
	hw.dig->define_waveform(wf_name[6], msWV_POLAR_wf7_1024);
	hw.dig->define_waveform(wf_name[7], msWV_POLAR_wf8_1024);
	hw.dig->define_waveform(wf_name[8], msWV_POLAR_wf9_1024);
	hw.dig->define_waveform(wf_name[9], msWV_POLAR_wf10_1024);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.11>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform("waveform_name_000011", msWV_POLAR_wf11_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.12>");//79

	hw.dig->release_all_waveforms(pin_ID);
	str256[0] = 'A';
	for (int i = 1; i < 235; i++)
		str256[i] = 'a';
	str256[235] = 0;
	msWaveForm msWV_wf_POLAR_Max_1024(pin_ID, 513, POLAR, str256);
msWV_wf_POLAR_Max_1024.set_x_scale(5.0e-6);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.12>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(str256, msWV_wf_POLAR_Max_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------
// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.13>");//80

	hw.dig->release_all_waveforms(pin_ID);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.13>");
	msWaveForm msWV_RLONG_wf_1024(pin_ID, 1024, RLONG, waveform_name_000001);
	msWV_RLONG_wf_1024.set_x_scale(5.0e-6);
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msWV_RLONG_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.14>");//81

	hw.dig->release_all_waveforms(pin_ID);

	hw.dig->define_waveform(waveform_name_000001, msWV_RLONG_wf_1024);

	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.14>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(waveform_name_000001, msWV_RLONG_wf_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.15>");//82

	hw.dig->release_all_waveforms(pin_ID);

msWaveForm msWV_RLONG_wf1_1024(pin_ID, 1024, RLONG, waveform_name_000001);
	msWV_RLONG_wf1_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf2_1024(pin_ID, 1024, RLONG, waveform_name_000002);
	msWV_RLONG_wf2_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf3_1024(pin_ID, 1024, RLONG, waveform_name_000003);
	msWV_RLONG_wf3_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf4_1024(pin_ID, 1024, RLONG, waveform_name_000004);
	msWV_RLONG_wf4_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf5_1024(pin_ID, 1024, RLONG, waveform_name_000005);
	msWV_RLONG_wf5_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf6_1024(pin_ID, 1024, RLONG, waveform_name_000006);
	msWV_RLONG_wf6_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf7_1024(pin_ID, 1024, RLONG, waveform_name_000007);
	msWV_RLONG_wf7_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf8_1024(pin_ID, 1024, RLONG, waveform_name_000008);
	msWV_RLONG_wf8_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf9_1024(pin_ID, 1024, RLONG, waveform_name_000009);
	msWV_RLONG_wf9_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf10_1024(pin_ID, 1024, RLONG, waveform_name_000010);
	msWV_RLONG_wf10_1024.set_x_scale(1/samp_freq);
	msWaveForm msWV_RLONG_wf11_1024(pin_ID, 1024, RLONG, "waveform_name_000011");
	msWV_RLONG_wf11_1024.set_x_scale(1/samp_freq);
	hw.dig->define_waveform(wf_name[0], msWV_RLONG_wf1_1024);
	hw.dig->define_waveform(wf_name[1], msWV_RLONG_wf2_1024);
	hw.dig->define_waveform(wf_name[2], msWV_RLONG_wf3_1024);
	hw.dig->define_waveform(wf_name[3], msWV_RLONG_wf4_1024);
	hw.dig->define_waveform(wf_name[4], msWV_RLONG_wf5_1024);
	hw.dig->define_waveform(wf_name[5], msWV_RLONG_wf6_1024);
	hw.dig->define_waveform(wf_name[6], msWV_RLONG_wf7_1024);
	hw.dig->define_waveform(wf_name[7], msWV_RLONG_wf8_1024);
	hw.dig->define_waveform(wf_name[8], msWV_RLONG_wf9_1024);
	hw.dig->define_waveform(wf_name[9], msWV_RLONG_wf10_1024);


	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.15>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform("waveform_name_000011", msWV_RLONG_wf11_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// define_waveform()-------------------------------------
	printf("\n<define_waveform() 4.14.3.16>");//83

	hw.dig->release_all_waveforms(pin_ID);

		str256[0] = 'A';
	for (int i = 1; i < 235; i++)
		str256[i] = 'a';
	str256[235] = 0;
	msWaveForm msWV_wf_RLONG_Max_1024(pin_ID, 1024, RLONG, str256);
msWV_wf_RLONG_Max_1024.set_x_scale(5.0e-6);


	//START_FUNCTION_TRACE("<define_waveform() 4.14.3.16>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->define_waveform(str256, msWV_wf_RLONG_Max_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
// select_waveform()-------------------------------------
	printf("\n<select_waveform() 4.15.1.1>");//84

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->set_defaults(pin_ID, true);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);

	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);

	//START_FUNCTION_TRACE("<select_waveform() 4.15.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_waveform()-------------------------------------
	printf("\n<select_waveform() 4.15.1.2>");//85

	//START_FUNCTION_TRACE("<select_waveform() 4.15.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------
	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->set_defaults(pin_ID, true);

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.1.1>");//86

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.00, 0.00, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.1.2>");//87

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.00, 0.00, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.1.3>");//88

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.00, 0.00, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_CURRENT);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.1.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.1.4>");//89

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_CURRENT);
	hw.dig->set_range(pin_ID,waveform_name_000001,5.0);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.1.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.2.1>");//90

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.2.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, DIG_CT_VOLTAGE);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.2.2>");//91

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.01, 0.01, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.2.2>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, DIG_CT_VOLTAGE);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.2.3>");//92

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.00, 0.00, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_CURRENT);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.2.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, DIG_CT_VOLTAGE);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.2.4>");//93

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_CURRENT);
	hw.dig->set_range(pin_ID,waveform_name_000001,5.0);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.2.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, DIG_CT_VOLTAGE);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------
//new omly for VSX
	// select_capture_type()-------------------------------------
	printf( "\n<select_capture_type() 4.16.3.1>");//94

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, waveform_name_000001, DIG_CT_VOLTAGE_DIFF);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.3.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, waveform_name_000001, DIG_CT_VOLTAGE_DIFF);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.3.2>");//95

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_range(pin_ID, waveform_name_000001, vdiff_range);
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, waveform_name_000001, DIG_CT_VOLTAGE_DIFF);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.3.2>");
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, waveform_name_000001, DIG_CT_VOLTAGE_DIFF);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf ("\n<select_capture_type() 4.16.3.3>");//96

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.3.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, waveform_name_000001, DIG_CT_VOLTAGE_DIFF);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.3.4>");//97

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_range(pin_ID, waveform_name_000001, vdiff_range);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.3.4>");
		error_ret = FALSE;
	suppress = TRUE;

	hw.dig->select_capture_type(pin_ID, pin_ID_diff, waveform_name_000001, DIG_CT_VOLTAGE_DIFF);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.4.1>");//98

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, waveform_name_000001, DIG_CT_VOLTAGE_DIFF);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.4.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, DIG_CT_VOLTAGE_DIFF);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.4.2>");//99

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, waveform_name_000001, DIG_CT_VOLTAGE_DIFF);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.4.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, DIG_CT_VOLTAGE_DIFF);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.4.3>");//100

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.4.3>");
	error_ret = FALSE;
	suppress = TRUE;

	hw.dig->select_capture_type(pin_ID, pin_ID_diff, DIG_CT_VOLTAGE_DIFF);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// select_capture_type()-------------------------------------
	printf("\n<select_capture_type() 4.16.4.4>");//101

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_range(pin_ID, waveform_name_000001, vdiff_range);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<select_capture_type() 4.16.4.4>");
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->select_capture_type(pin_ID, pin_ID_diff, DIG_CT_VOLTAGE_DIFF);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	
	//END_FUNCTION_TRACE;
//-------------------------------------


///////////////////////////////////////////////////////////////////////////////////
// set_range()-------------------------------------
	printf("\n<set_range() 4.17.1.1>");//102

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);

	v_range = 250;
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);

	v_range = 125;

	//START_FUNCTION_TRACE("<set_range() 4.17.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_range()-------------------------------------
	printf("\n<set_range() 4.17.1.2>");//103

	//START_FUNCTION_TRACE("<set_range() 4.17.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_range()-------------------------------------
	printf("\n<set_range() 4.17.1.3>");//104

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	v_range = 250;
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	UF.Timer.Delay(10e-6);

	v_range = 125;

	//START_FUNCTION_TRACE("<set_range() 4.17.1.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_range()-------------------------------------
	printf("\n<set_range() 4.17.1.4>");//105

	//START_FUNCTION_TRACE("<set_range() 4.17.1.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_range()-------------------------------------
	printf("\n<set_range() 4.17.2.1>");//106

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	v_range = 250;
	hw.dig->set_range(pin_ID, v_range);

	v_range = 125;

	//START_FUNCTION_TRACE("<set_range() 4.17.2.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_range(pin_ID, v_range);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_range()-------------------------------------
	printf("\n<set_range() 4.17.2.2>");//107

	//START_FUNCTION_TRACE("<set_range() 4.17.2.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_range(pin_ID, v_range);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------



// set_sample_count()-------------------------------------
	printf("\n<set_sample_count() 4.19.1.1>");//108

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);

	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);

	//START_FUNCTION_TRACE("<set_sample_count() 4.19.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_count()-------------------------------------
	printf("\n<set_sample_count() 4.19.1.2>");//109

	//START_FUNCTION_TRACE("<set_sample_count() 4.19.1.2>");
error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_count()-------------------------------------
	printf("\n<set_sample_count() 4.19.1.3>");//110

	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	UF.Timer.Delay(10e-6);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);

	//START_FUNCTION_TRACE("<set_sample_count() 4.19.1.3>");
error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_count()-------------------------------------
	printf("\n<set_sample_count() 4.19.1.4>");//111
hw.dig->select_waveform(pin_ID, waveform_name_000001);
	//START_FUNCTION_TRACE("<set_sample_count() 4.19.1.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------
//hw.dig->release_all_waveforms(pin_ID);

// set_sample_count()-------------------------------------
	printf("\n<set_sample_count() 4.19.2.1>");//112

	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);

	//START_FUNCTION_TRACE("<set_sample_count() 4.19.2.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_count()-------------------------------------
	printf("\n<set_sample_count() 4.19.2.2>");//113

	//START_FUNCTION_TRACE("<set_sample_count() 4.19.2.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_count(pin_ID, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------
// set_sample_count()-------------------------------------
	printf("\n<set_sample_count() 4.19.2.3>");//114

	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);
hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<set_sample_count() 4.19.2.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_count()-------------------------------------
	printf("\n<set_sample_count() 4.19.2.4>");//115
hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<set_sample_count() 4.19.2.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------
// config_clock_source_none()-------------------------------------
	printf("\n<config_clock_source_none() 4.20.1.1>");//116

	//START_FUNCTION_TRACE("<config_clock_source_none() 4.20.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->config_clock_source_none(clock_handle_none);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// config_clock_source_internal()-------------------------------------
	printf("\n<config_clock_source_internal() 4.21.1.1>");//117

	//START_FUNCTION_TRACE("<config_clock_source_internal() 4.21.1.1>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->config_clock_source_internal(clock_handle_internal);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_ref_clock()-------------------------------------
	printf("\n<set_ref_clock() 4.23.1.1>");//118

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);

	hw.dig->config_clock_source_none(clcSext);
	error_ret = FALSE;
	suppress = TRUE;
	//hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	UF.Timer.Delay(10e-6);

	hw.dig->config_clock_source_internal(clcSext);

	//START_FUNCTION_TRACE("<set_ref_clock() 4.23.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_ref_clock()-------------------------------------
	printf("\n<set_ref_clock() 4.23.1.2>");//119

	//START_FUNCTION_TRACE("<set_ref_clock() 4.23.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_ref_clock()-------------------------------------
	printf("\n<set_ref_clock() 4.23.1.3>");//120

	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	hw.dig->config_clock_source_none(clcSext);
	
	//hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	UF.Timer.Delay(10e-6);

	hw.dig->config_clock_source_internal(clcSext);

	//START_FUNCTION_TRACE("<set_ref_clock() 4.23.1.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_ref_clock()-------------------------------------
	printf("\n<set_ref_clock() 4.23.1.4>");//121

	//START_FUNCTION_TRACE("<set_ref_clock() 4.23.1.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_ref_clock()-------------------------------------
	printf("\n<set_ref_clock() 4.23.2.1>");//122

	hw.dig->release_all_waveforms(pin_ID);

	hw.dig->config_clock_source_none(clcSext);
	error_ret = FALSE;
	suppress = TRUE;
	//hw.dig->set_ref_clock(pin_ID, clcSext);

	//ext_clk_freq = 1000;
	hw.dig->config_clock_source_internal( clcSext);

	//START_FUNCTION_TRACE("<set_ref_clock() 4.23.2.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_ref_clock(pin_ID, clcSext);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_ref_clock()-------------------------------------
	printf("\n<set_ref_clock() 4.23.2.2>");//123

	//START_FUNCTION_TRACE("<set_ref_clock() 4.23.2.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_ref_clock(pin_ID, clcSext);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_rate()-------------------------------------
	printf("\n<set_sample_rate() 4.24.1.1>");//124

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	des_samp_freq = 21e3;
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);

	des_samp_freq = 41e3;

	//START_FUNCTION_TRACE("<set_sample_rate() 4.24.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_rate()-------------------------------------
	printf("\n<set_sample_rate() 4.24.1.2>");//125

	//START_FUNCTION_TRACE("<set_sample_rate() 4.24.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_rate()-------------------------------------
	printf("\n<set_sample_rate() 4.24.1.3>");//126

	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	des_samp_freq = 21e3;
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);

	des_samp_freq = 41e3;

	//START_FUNCTION_TRACE("<set_sample_rate() 4.24.1.3>");
error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_rate()-------------------------------------
	printf("\n<set_sample_rate() 4.24.1.4>");//127

	//START_FUNCTION_TRACE("<set_sample_rate() 4.24.1.4>");
error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_rate()-------------------------------------
	printf("\n<set_sample_rate() 4.24.2.1>");//128

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	des_samp_freq = 21e3;
	hw.dig->set_sample_rate(pin_ID, des_samp_freq, act_samp_freq);

	des_samp_freq = 41e3;

	//START_FUNCTION_TRACE("<set_sample_rate() 4.24.2.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_rate(pin_ID, des_samp_freq, act_samp_freq);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_rate()-------------------------------------
	printf("\n<set_sample_rate() 4.24.2.2>");//129

	//START_FUNCTION_TRACE("<set_sample_rate() 4.24.2.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_rate(pin_ID, des_samp_freq, act_samp_freq);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;

// set_sample_rate()-------------------------------------
	printf("\n<set_sample_rate() 4.24.2.3>");//130

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	des_samp_freq = 21e3;
	hw.dig->set_sample_rate(pin_ID, des_samp_freq, act_samp_freq);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	des_samp_freq = 20e3;
	des_dig_freq = 20e3;
	//START_FUNCTION_TRACE("<set_sample_rate() 4.24.2.3>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_rate(pin_ID, des_samp_freq, act_samp_freq);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// set_sample_rate()-------------------------------------
	printf("\n<set_sample_rate() 4.24.2.4>");//131

	//START_FUNCTION_TRACE("<set_sample_rate() 4.24.2.4>");
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->set_sample_rate(pin_ID, des_samp_freq, act_samp_freq);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

//-------------------------------------

// get_sample_rate()-------------------------------------
	printf("\n<get_sample_rate() 4.25.1.1>");//132

	//START_FUNCTION_TRACE("<get_sample_rate() 4.25.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->get_sample_rate(pin_ID, act_samp_freq);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// config_trigger_source_none()-------------------------------------
	printf("\n<config_trigger_source_none() 4.26.1.1>");//133

	//START_FUNCTION_TRACE("<config_trigger_source_none() 4.26.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->config_trigger_source_none(hTriggerSource);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// config_trigger_source_software()-------------------------------------
	printf("\n<config_trigger_source_software() 4.27.1.1>");//134

	//START_FUNCTION_TRACE("<config_trigger_source_software() 4.27.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->config_trigger_source_software(true, 0.01, 0.01, hTriggerSource);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// trigger()-------------------------------------
	printf("\n<trigger() 4.31.1.1>");//135

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);

	//START_FUNCTION_TRACE("<trigger() 4.31.1.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->trigger(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	//END_FUNCTION_TRACE;
//-------------------------------------

// trigger()-------------------------------------
	printf("\n<trigger() 4.31.1.2>");//136
	error_ret = FALSE;
	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->define_waveform(pin_ID_diff, waveform_name_000002, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_rate(pin_ID_diff, waveform_name_000002, des_samp_freq_diff, act_samp_freq_diff);
	hw.dig->config_clock_source_internal(clock_handle_internal);	
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);	
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_ref_clock(pin_ID_diff, waveform_name_000002, clock_handle_internal);	
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_count(pin_ID_diff, waveform_name_000002, samp_count_1024);	
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->select_waveform(pin_ID_diff, waveform_name_000002);	
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->set_filter_lpf(pin_ID_diff, ms_FC0_diff, lpf_mode);
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	hw.dig->set_range(pin_ID_diff, waveform_name_000002, v_range);	
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	hw.dig->capture(pin_ID_2, waveform_name_000002, hTriggerSource);

	//START_FUNCTION_TRACE("<trigger() 4.31.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->trigger(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

//-------------------------------------

// capture()-------------------------------------
	printf("\n<capture() 4.32.1.1>");//137

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<capture() 4.32.1.1>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

//-------------------------------------

// capture()-------------------------------------
	printf("\n<capture() 4.32.1.2>");//138

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<capture() 4.32.1.2>");
	error_ret = FALSE;
suppress = TRUE;
hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	msUShort wf_status(pin_ID);
	msUInt num_not_captured(pin_ID);
	//hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status,&num_not_captured);
	hw.dig->stop(pin_ID);
//-------------------------------------
	hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status,&num_not_captured);

// capture()-------------------------------------
	printf("\n<capture() 4.32.1.3>");//139

	hw.dig->release_all_waveforms(pin_ID);
		//hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status,&num_not_captured);

	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
		//hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status,&num_not_captured);

	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_CURRENT);
	hw.dig->set_range(pin_ID,waveform_name_000001,i_range);
		//hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status,&num_not_captured);

	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<capture() 4.32.1.3>");
		error_ret = FALSE;
	suppress = TRUE;
		//hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status,&num_not_captured);

	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
		//hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status,&num_not_captured);

	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	//hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status,&num_not_captured);

//-------------------------------------

// capture()-------------------------------------
	printf("\n<capture() 4.32.2.1>");//140

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<capture() 4.32.2.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->capture(pin_ID, hTriggerSource);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

//-------------------------------------

// capture()-------------------------------------
	printf("\n<capture() 4.32.2.2>");//141

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<capture() 4.32.2.2>");
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->capture(pin_ID, hTriggerSource);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	hw.dig->stop();
//-------------------------------------

// capture()-------------------------------------
	printf("\n<capture() 4.32.2.3>");//142

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clock_handle_internal);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clock_handle_internal);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_CURRENT);
	hw.dig->set_range(pin_ID, waveform_name_000001,i_range);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	//START_FUNCTION_TRACE("<capture() 4.32.2.3>");
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->capture(pin_ID, hTriggerSource);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	//msUShort wf_status(pin_ID);
	hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status);
	//END_FUNCTION_TRACE;
//-------------------------------------
// stop()-------------------------------------
	printf("\n<stop() 4.33.1.1>");//143

	//hw.dig->get_sample_rate(pin_ID, samp_rate_get_ms);
	//samp_rate_get_ms.get_max(1, pin.pin1_vsx_force, &samp_freq);
	//UF.Timer.Delay(2/samp_freq * samp_count_1024);

	hw.dig->stop(pin_ID);
	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);

	// CAPTURING state
	//START_FUNCTION_TRACE("<stop() 4.33.1.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
// stop()-------------------------------------
	printf("\n<stop() 4.33.1.2>");//144

	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);			// makes it WAITING_FOR_ARM
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);	// makes it WAITING_FOR_TRIGGER
	hw.dig->stop(pin_ID);		// makes it ABORTED

	// ABORTED state
	//START_FUNCTION_TRACE("<stop() 4.33.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// stop()-------------------------------------
	printf("\n<stop() 4.33.1.3>");//145

	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	// WAITING_FOR_ARM
	//START_FUNCTION_TRACE("<stop() 4.33.1.3>");

		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// stop()-------------------------------------
	printf("\n<stop() 4.33.1.4>");//146

	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);

	// WAITING_FOR_TRIGGER
	//START_FUNCTION_TRACE("<stop() 4.33.1.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// stop()-------------------------------------
	printf("\n<stop() 4.33.1.5>");//147

	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	/*hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);*/
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status);
	// IDLE state
	//START_FUNCTION_TRACE("<stop() 4.33.1.5>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------
// stop()-------------------------------------
	printf("\n<stop() 4.33.2.1>");//148

	hw.dig->stop(pin_ID);
	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->config_trigger_source_software(false, 0.0, 0.0, hTriggerSource);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	hw.dig->set_filter_lpf(pin_ID, ms_FC0, lpf_mode);
	hw.dig->select_capture_type(pin_ID, waveform_name_000001, DIG_CT_VOLTAGE);
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);

	// CAPTURING state
//	START_FUNCTION_TRACE("<stop() 4.33.2.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop(pin_ID);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
//	END_FUNCTION_TRACE;
//-------------------------------------
// stop()-------------------------------------
	printf("\n<stop() 4.33.2.2>");//149

	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);			// makes it WAITING_FOR_ARM
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);	// makes it WAITING_FOR_TRIGGER
	hw.dig->stop(pin_ID);		// makes it ABORTED

	// ABORTED state
	//START_FUNCTION_TRACE("<stop() 4.33.2.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop();
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
//-------------------------------------

// stop()-------------------------------------
	printf("\n<stop() 4.33.2.3>");//150

	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	// WAITING_FOR_ARM
	//START_FUNCTION_TRACE("<stop() 4.33.2.3>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop();
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
	//END_FUNCTION_TRACE;
//-------------------------------------

// stop()-------------------------------------
	printf("\n<stop() 4.33.2.4>");//151

	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);

	// WAITING_FOR_TRIGGER
	//START_FUNCTION_TRACE("<stop() 4.33.2.4>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop();
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	//END_FUNCTION_TRACE;
	//END_FUNCTION_TRACE;
//-------------------------------------

// stop()-------------------------------------
	printf("\n<stop() 4.33.2.5>");//152

	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	/*hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);*/
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	hw.dig->query_waveform(pin_ID,waveform_name_000001,wf_status);
	// IDLE state
	//START_FUNCTION_TRACE("<stop() 4.33.2.5>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->stop();
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.1.1>");//153
	error_ret = FALSE;
	suppress = FALSE;
	hw.dig->release_all_waveforms(pin_ID);

	hw.dig->define_waveform(waveform_name_000002, msWV_wf_2);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000002, samp_count_2);
	hw.dig->select_waveform(pin_ID, waveform_name_000002);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000002, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.1.1>");
	
	error_ret = FALSE;
	suppress = FALSE;//TRUE
	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msWV_wf_2, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);	
	//END_FUNCTION_TRACE;
	
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.1.2>");//154

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.1.2>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msWV_wf_1024, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.1.3>");//155

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000002, msWV_wf_2_CRECT);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000002, 19);
	hw.dig->select_waveform(pin_ID, waveform_name_000002);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000002, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.1.3>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msWV_wf_2_CRECT, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.1.4>");//156

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024_CRECT);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.1.4>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msWV_wf_1024_CRECT, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.1.5>");//157

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000002, msWV_wf_2_POLAR);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000002, 19);
	hw.dig->select_waveform(pin_ID, waveform_name_000002);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000002, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.1.5>");
	
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msWV_wf_2_POLAR, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.1.6>");//158

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024_POLAR);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.1.6>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msWV_wf_1024_POLAR, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.1.7>");//159

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000002, msWV_wf_2_RLONG);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000002, samp_count_2);
	hw.dig->select_waveform(pin_ID, waveform_name_000002);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
	hw.dig->trigger(pin_ID);

		////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000002, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.1.7>");
		error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msWV_wf_2_RLONG, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.1.8>");//160

	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000001, msWV_wf_1024_RLONG);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.1.8>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msWV_wf_1024_RLONG, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);

	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.2.1>");//161

	hw.dig->stop(pin_ID);
	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000002, msd_wf_2);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000002, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000002, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000002, samp_count_2);
	hw.dig->select_waveform(pin_ID, waveform_name_000002);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000002, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000002, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 1;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.2.1>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000002, timeout, msd_wf_2, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.2.2>");//162

	hw.dig->stop(pin_ID);
	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(waveform_name_000001, msd_wf_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.2.2>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msd_wf_1024, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.3.1>");//163

	hw.dig->stop(pin_ID);
	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_2);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	hw.dig->trigger(pin_ID);

		////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.3.1>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msu_wf_2, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// read_waveform()-------------------------------------
	printf("\n<read_waveform() 4.34.3.2>");//164

	hw.dig->stop(pin_ID);
	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, v_range);
	//hw.dig->set_offset(pin_ID, offset);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
	hw.dig->trigger(pin_ID);

	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status, &not_captured);
	result_ret = 1;
	for(int site = 1; site <= sites_count; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			status = 0;
			ms_capt_status.get_site_pin_sample_value(site, pin.FH_1, 0, &status);
			if(status != DIG_WF_IDLE)
				result_ret = 0;
		}
	}

	//START_FUNCTION_TRACE("<read_waveform() 4.34.3.2>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->read_waveform(pin_ID, waveform_name_000001, timeout, msu_wf_1024, ms_capt_status, &ms_meas_valid);
	if(error_ret)
		result_ret = 0;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// query_waveform()-------------------------------------
	printf("\n<query_waveform() 4.35.1.1>");//165

	hw.dig->stop(pin_ID);
	hw.dig->release_all_waveforms(pin_ID);
	hw.dig->define_waveform(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->config_clock_source_internal(clcSext);
	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->set_sample_rate(pin_ID, waveform_name_000001, des_samp_freq, act_samp_freq);
	hw.dig->set_sample_count(pin_ID, waveform_name_000001, samp_count_1024);
	hw.dig->set_ref_clock(pin_ID, waveform_name_000001, clcSext);
	//hw.dig->set_filter_band_reject(pin_ID, ms_Fo, ms_F_3db_bw);
	hw.dig->set_range(pin_ID, waveform_name_000001, v_range);
	//hw.dig->set_offset(pin_ID, waveform_name_000001, offset);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);

	// CAPTURING state
	//START_FUNCTION_TRACE("<query_waveform() 4.35.1.1>");
	UF.Timer.Delay(2/des_dig_freq * samp_count_1024);
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// query_waveform()-------------------------------------
	printf("\n<query_waveform() 4.35.1.2>");//166

	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);			// makes it WAITING_FOR_ARM
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);	// makes it WAITING_FOR_TRIGGER
	hw.dig->stop(pin_ID);		// makes it ABORTED

	// ABORTED state
	//START_FUNCTION_TRACE("<query_waveform() 4.35.1.2>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// query_waveform()-------------------------------------
	printf("\n<query_waveform() 4.35.1.3>");//167

	hw.dig->select_waveform(pin_ID, waveform_name_000001);

	// WAITING_FOR_ARM
	//START_FUNCTION_TRACE("<query_waveform() 4.35.1.3>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------

// query_waveform()-------------------------------------
	printf("\n<query_waveform() 4.35.1.4>");//168

	hw.dig->config_trigger_source_software(true, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);

	// WAITING_FOR_TRIGGER
	//START_FUNCTION_TRACE("<query_waveform() 4.35.1.4>");
	
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;
	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	hw.dig->stop(pin_ID);		// makes it ABORTED
	//END_FUNCTION_TRACE;
//-------------------------------------

// query_waveform()-------------------------------------
	printf("\n<query_waveform() 4.35.1.5>");//169

	hw.dig->config_trigger_source_software(false, 0, 0, hTriggerSource);
	hw.dig->select_waveform(pin_ID, waveform_name_000001);
	////hw.dig->get_sample_rate(pin.FH_1, act_samp_freq);
	////act_samp_freq.get_site_pin_sample_value(1, pin.FH_1, 0, &samp_freq);
	hw.dig->capture(pin_ID, waveform_name_000001, hTriggerSource);
UF.Timer.Delay(2/des_dig_freq * samp_count_1024);

	// IDLE state
	//START_FUNCTION_TRACE("<query_waveform() 4.35.1.5>");
	error_ret = FALSE;
	suppress = TRUE;
	hw.dig->query_waveform(pin_ID, waveform_name_000001, ms_capt_status);
	if(error_ret)
		result_ret = 0;
	else
		result_ret = 1;

	smartDatalog(result_ret, POWER_UNIT, TestNum++, pin_ID);
	//	smartDatalog(result_ret, POWER_UNIT, 169, pin_ID);
	//END_FUNCTION_TRACE;
//-------------------------------------




}
