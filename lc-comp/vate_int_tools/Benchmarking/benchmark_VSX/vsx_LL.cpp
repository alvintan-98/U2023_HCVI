//==============================================================================
// vsx_LL.cpp (User function)
//
//	void vsx_LL_user_init(test_function& func)
//	void vsx_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "vsx_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

#define NUMBER_OF_TESTS 100

void vsx_LL_user_init(test_function& func)
{
	vsx_LL_params *ours;
	ours = (vsx_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void vsx_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	vsx_LL_params *ours;
	ours = (vsx_LL_params *)func.params;


	TimeMarker_t tm = 0;
	int sites_count = 0;
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	char s[1024];
	int num_of_runs = ours->num_of_runs;
	char func_name[4096];
	double time_vsx[NUMBER_OF_TESTS];								// performance time of function
	int read_count = 0, write_count = 0;
	char test_desc[256] = {0};
	char msg[256] = {0};

#ifndef BENCHMARK_ONLY

	int count_delay_1_us = 0, count_delay_10_us = 0, count_delay_ms = 0, count_delay_Xbus = 0, total_delay_us = 0;
	int sum_delay_1_us, sum_delay_10_us, sum_delay_ms, sum_delay_Xbus;

	IBridge_Wrapper IDriver;
#ifdef ENABLE_IO_AND_DELAYS_TRACE
	IDriver.EnableIoTrace();
	IDriver.EnableDelaysTrace();
#else
	IDriver.DisableIoTrace();
	IDriver.DisableDelaysTrace();
#endif

	EXEC_TIME_INFO exec_time_result[NUMBER_OF_TESTS];
	memset(exec_time_result, 0, sizeof(EXEC_TIME_INFO)*NUMBER_OF_TESTS);

#endif

	UF.Site.GetSiteCount(sites_count);
	
	int first_active_site;
	for (int i = sites_count; i > 0; i--)
		if (UF.Site.IsSiteActive(i))
			first_active_site = i;

	site1_status = UF.Site.IsSiteActive(1);
	site2_status = UF.Site.IsSiteActive(2);
	site3_status = UF.Site.IsSiteActive(3);
	site4_status = UF.Site.IsSiteActive(4);

	msBool instr_status(pin.pin1_vsx_force);

for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_vsx, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	START_FUNCTION_TRACE("<initialize()>");
	hw.VSX->initialize(alias.VSX_4);
	END_FUNCTION_TRACE;
//-------------------------------------
	hw.vi->clear_alarm_status();
	hw.vi->is_instrument_ready(pin.pin1_vsx_force, 5, instr_status);
	UF.Timer.Delay(0.0001);


// set_relay_state() ---------
	sprintf(func_name, "%s%s\t", func_name, "<set_relay_state()>");

	UINT16 mask_close = 0x0001;
	UINT16 mask_open = 0x0008;

	START_FUNCTION_TRACE("<set_relay_state()>");
	hw.VSX->set_relay_state(alias.VSX_4, mask_close, mask_open);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// get_relay_state() ---------
	sprintf(func_name, "%s%s\t", func_name, "<get_relay_state()>");

	UINT16 relay_state_mask;

	START_FUNCTION_TRACE("<get_relay_state()>");
	hw.VSX->get_relay_state(alias.VSX_4, relay_state_mask);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// enable_measure_filter() ---------
	sprintf(func_name, "%s%s\t", func_name, "<enable_measure_filter()>");

	UINT16 chan_mask = 0x000F;

	START_FUNCTION_TRACE("<enable_measure_filter()>");
	hw.VSX->enable_measure_filter(alias.VSX_4, chan_mask);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// disable_measure_filter() ---------
	sprintf(func_name, "%s%s\t", func_name, "<disable_measure_filter()>");

	START_FUNCTION_TRACE("<disable_measure_filter()>");
	hw.VSX->disable_measure_filter(alias.VSX_4, chan_mask);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// get_fault_status()---------
	sprintf(func_name, "%s%s\t", func_name, "<get_fault_status()>");

	UINT16 fault_status;

	START_FUNCTION_TRACE("<get_fault_status()>");
	hw.VSX->get_fault_status(alias.VSX_4, fault_status, chan_mask);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// get_gate_credit() ---------
	sprintf(func_name, "%s%s\t", func_name, "<get_gate_credit()>");
	msDouble meas_v(pin.pin1_vsx_force, 0);

	//hw.VSX->set_sample_period(alias.VSX_4, 0xf, 500e-6);
	hw.vi->measure_voltage(pin.pin1_vsx_force, meas_v, 0);

	double credit;

	START_FUNCTION_TRACE("<get_gate_credit()>");
	hw.VSX->get_gate_credit(alias.VSX_4, VSX_CS_CHAN_0, credit);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_temperature() ---------
	sprintf(func_name, "%s%s\t", func_name, "<measure_temperature()>");

	double temper_res;

	START_FUNCTION_TRACE("<measure_temperature()>");
	hw.VSX->measure_temperature(alias.VSX_4, VSX_TS_BASE_BOARD, temper_res);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_guard_disconnect_mode() ---------
	sprintf(func_name, "%s%s\t", func_name, "<set_guard_disconnect_mode()>");

	chan_mask = 0x0F;

	START_FUNCTION_TRACE("<set_guard_disconnect_mode()>");
	hw.VSX->set_guard_disconnect_mode(alias.VSX_4, chan_mask, VSX_GM_GROUNDED);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_sample_frequency() ---------
	sprintf(func_name, "%s%s\t", func_name, "<set_sample_frequency()>");

	UINT16 ch_mask = 0xf;
	double freq = 800;

	START_FUNCTION_TRACE("<set_sample_frequency()>");
	hw.VSX->set_sample_frequency(alias.VSX_4, ch_mask, freq, VSX_MEASURE_VI);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_sample_period() ---------
	sprintf(func_name, "%s%s\t", func_name, "<set_sample_period()>");
	double period = 50e-6;

	START_FUNCTION_TRACE("<set_sample_period()>");
	hw.VSX->set_sample_period(alias.VSX_4, ch_mask, period, VSX_MEASURE_VI);
	END_FUNCTION_TRACE;
//-------------------------------------
	UF.Timer.Delay(0.0001);

/////////////////////////////////////////////////////////////////////////////

	memset(s, 0, sizeof(s));
	sprintf(s, "VSX_LL");	

	dump_data_to_file(s, func_name, time_vsx, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		simpleDatalog(time_vsx[api_count], POWER_UNIT, api_count + 1, first_active_site);
	}

#ifndef BENCHMARK_ONLY
	dump_data_to_file_ex(s, func_name, exec_time_result, TestNum);
#endif

}
}
