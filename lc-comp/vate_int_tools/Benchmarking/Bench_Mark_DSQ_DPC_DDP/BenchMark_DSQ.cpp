//==============================================================================
// BenchMark_DSQ.cpp (User function)
//
//	void BenchMark_DSQ_user_init(test_function& func)
//	void BenchMark_DSQ(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "BenchMark_DSQ.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

const double INVALID_DATA = -999.999;

void BenchMark_DSQ_user_init(test_function& func)
{
	BenchMark_DSQ_params *ours;
	ours = (BenchMark_DSQ_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void BenchMark_DSQ(test_function& func)
{
	// The two lines below must be the first two in the function.
	BenchMark_DSQ_params *ours;
	ours = (BenchMark_DSQ_params *)func.params;

	double time_ddp[DSQ_API_COUNT];

	for(int i = 0; i < DSQ_API_COUNT; i++)
		time_ddp[i] = INVALID_DATA;

	TimeMarker_t tm = 0;
	double elapsed_time = 0.0;

	update_factor_out();

	int iCount = 0;
	UF.Flow.GetSubtestCount(iCount);
	if (iCount != DSQ_API_COUNT)
	MessageBox(0, "Number of subtests differs from number of enum items.", "DDP Benchmarking", MB_OK);

	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char dir_pattern[20]= {"Patterns\\"};
	char patt_path[180] = "";

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);

	strcat(proj_path, dir_name);
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	hw.ddp->load_pattern(patt_path);
	hw.ddp->select_pattern(patt_path);

	char tset_name[30]		= "";
	sprintf(tset_name, "%s", ours->timeset_name);

	// DSQ LL

	double		mclk = 100e6, period = 10e-9;
	double		c0 = 25e6, c0_period = 40e-9;
	double		t0 = 25e6, t0_period = 400e-9;
	double		a0 = 50e6, a0_period = 200e-9;
	double		a1 = 25e6, a1_period = 400e-9;

	UINT32		c0_div = 4, t0_div = 10, a0_div = 20, a1_div = 40;

	DDP_MCLK_SOURCE_e clk_source;
	clk_source = INTERNAL;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->initialize(alias.DDP_DSQ);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_initialize] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_initialize], POWER_UNIT, DSQ_LL_API_initialize + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->mclk_off(alias.DDP_DSQ);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_mclk_off] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_mclk_off], POWER_UNIT, DSQ_LL_API_mclk_off + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_mclk_frequency(alias.DDP_DSQ, mclk, clk_source);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_mclk_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_mclk_frequency], POWER_UNIT, DSQ_LL_API_set_mclk_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_mclk_period(alias.DDP_DSQ, period, clk_source);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_mclk_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_mclk_period], POWER_UNIT, DSQ_LL_API_get_mclk_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_c0_period(alias.DDP_DSQ, patt_path, tset_name, c0_period);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_c0_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_c0_period], POWER_UNIT, DSQ_LL_API_set_c0_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_c0_frequency(alias.DDP_DSQ, patt_path, tset_name, c0);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_c0_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_c0_frequency], POWER_UNIT, DSQ_LL_API_set_c0_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_c0_divider(alias.DDP_DSQ, patt_path, tset_name, c0_div);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_c0_divider] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_c0_divider], POWER_UNIT, DSQ_LL_API_set_c0_divider + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_t0_period(alias.DDP_DSQ, patt_path, tset_name, t0_period);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_t0_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_t0_period], POWER_UNIT, DSQ_LL_API_set_t0_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_t0_frequency(alias.DDP_DSQ, patt_path, tset_name, t0);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_t0_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_t0_frequency], POWER_UNIT, DSQ_LL_API_set_t0_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_t0_divider(alias.DDP_DSQ, patt_path, tset_name, t0_div);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_t0_divider] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_t0_divider], POWER_UNIT, DSQ_LL_API_set_t0_divider + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_a0_period(alias.DDP_DSQ, a0_period);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_a0_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_a0_period], POWER_UNIT, DSQ_LL_API_set_a0_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_a0_frequency(alias.DDP_DSQ, a0);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_a0_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_a0_frequency], POWER_UNIT, DSQ_LL_API_set_a0_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_a0_divider(alias.DDP_DSQ, a0_div);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_a0_divider] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_a0_divider], POWER_UNIT, DSQ_LL_API_set_a0_divider + 1, 1);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_a1_period(alias.DDP_DSQ, a1_period);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_a1_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_a1_period], POWER_UNIT, DSQ_LL_API_set_a1_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_a1_frequency(alias.DDP_DSQ, a1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_a1_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_a1_frequency], POWER_UNIT, DSQ_LL_API_set_a1_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->set_a1_divider(alias.DDP_DSQ, a1_div);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_set_a1_divider] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_set_a0_divider], POWER_UNIT, DSQ_LL_API_set_a1_divider + 1, 1);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->synchronize_clocks(alias.DDP_DSQ);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_synchronize_clocks] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_synchronize_clocks], POWER_UNIT, DSQ_LL_API_synchronize_clocks + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk, clk_source);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_mclk_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_mclk_frequency], POWER_UNIT, DSQ_LL_API_get_mclk_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_mclk_period(alias.DDP_DSQ, period, clk_source);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_mclk_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_mclk_period], POWER_UNIT, DSQ_LL_API_get_mclk_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_c0_period(alias.DDP_DSQ, tset_name, c0_period);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_c0_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_c0_period], POWER_UNIT, DSQ_LL_API_get_c0_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_c0_frequency(alias.DDP_DSQ, tset_name, c0);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_c0_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_c0_frequency], POWER_UNIT, DSQ_LL_API_get_c0_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_c0_divider(alias.DDP_DSQ, tset_name, c0_div);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_c0_divider] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_c0_divider], POWER_UNIT, DSQ_LL_API_get_c0_divider + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_t0_period(alias.DDP_DSQ, tset_name, t0_period);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_t0_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_t0_period], POWER_UNIT, DSQ_LL_API_get_t0_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_t0_frequency(alias.DDP_DSQ, tset_name, t0);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_t0_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_t0_frequency], POWER_UNIT, DSQ_LL_API_get_t0_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_t0_divider(alias.DDP_DSQ, tset_name, t0_div);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_t0_divider] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_t0_divider], POWER_UNIT, DSQ_LL_API_get_t0_divider + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_a0_period(alias.DDP_DSQ, a0_period);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_a0_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_a0_period], POWER_UNIT, DSQ_LL_API_get_a0_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_a0_frequency(alias.DDP_DSQ, a0);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_a0_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_a0_frequency], POWER_UNIT, DSQ_LL_API_get_a0_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_a0_divider(alias.DDP_DSQ, a0_div);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_a0_divider] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_a0_divider], POWER_UNIT, DSQ_LL_API_get_a0_divider + 1, 1);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_a1_period(alias.DDP_DSQ, a1_period);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_a1_period] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_a1_period], POWER_UNIT, DSQ_LL_API_get_a1_period + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_a1_frequency(alias.DDP_DSQ, a1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_a1_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_a1_frequency], POWER_UNIT, DSQ_LL_API_get_a1_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DSQ->get_a1_divider(alias.DDP_DSQ, a1_div);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DSQ_LL_API_get_a1_divider] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DSQ_LL_API_get_a0_divider], POWER_UNIT, DSQ_LL_API_get_a1_divider + 1, 1);
/*	
	hw.ddp->disconnect();

	hw.ddp->connect(pin_group.All_Digital_Pins);

	hw.ddp->disconnect(pin_group.All_Digital_Pins);
*/
	hw.ddp->unload_pattern(patt_path);

////////////////////////////////////////////////

	for (int api_id = 0; api_id < DSQ_API_COUNT; api_id++)
		simpleDatalog(time_ddp[api_id], POWER_UNIT, api_id + 1, 1);

	char info[256];
	UF.Site.GetSiteCount(iCount);
	sprintf(info, "Number of sites = %d" , iCount);

	char header[8192];
	memset(header, 0, 8192);

	for (int api_id = 0; api_id < DSQ_API_COUNT; api_id++)
	{
		if (api_id == DSQ_LL_API_get_mclk_frequency) strcat(header, "<get_mclk_frequency>\t");
		if (api_id == DSQ_LL_API_set_mclk_period) strcat(header, "<set_mclk_period>\t");
		if (api_id == DSQ_LL_API_mclk_off) strcat(header, "<mclk_off>\t");
		if (api_id == DSQ_LL_API_set_c0_period) strcat(header, "<set_c0_period>\t");
		if (api_id == DSQ_LL_API_set_c0_frequency) strcat(header, "<set_c0_frequency>\t");
		if (api_id == DSQ_LL_API_set_c0_divider) strcat(header, "<set_c0_divider>\t");
		if (api_id == DSQ_LL_API_set_t0_period) strcat(header, "<set_t0_period>\t");
		if (api_id == DSQ_LL_API_set_t0_frequency) strcat(header, "<set_t0_frequency>\t");
		if (api_id == DSQ_LL_API_set_t0_divider) strcat(header, "<set_t0_divider>\t");
		if (api_id == DSQ_LL_API_set_a0_period) strcat(header, "<set_a0_period>\t");
		if (api_id == DSQ_LL_API_set_a0_frequency) strcat(header, "<set_a0_frequency>\t");
		if (api_id == DSQ_LL_API_set_a0_divider) strcat(header, "<set_a0_divider>\t");
		if (api_id == DSQ_LL_API_set_a1_period) strcat(header, "<set_a1_period>\t");
		if (api_id == DSQ_LL_API_set_a1_frequency) strcat(header, "<set_a1_frequency>\t");
		if (api_id == DSQ_LL_API_set_a1_divider) strcat(header, "<set_a1_divider>\t");
		if (api_id == DSQ_LL_API_synchronize_clocks) strcat(header, "<synchronize_clocks>\t");
		if (api_id == DSQ_LL_API_get_mclk_frequency) strcat(header, "<get_mclk_frequency>\t");
		if (api_id == DSQ_LL_API_get_mclk_period) strcat(header, "<get_mclk_period>\t");
		if (api_id == DSQ_LL_API_get_c0_period) strcat(header, "<get_c0_period>\t");
		if (api_id == DSQ_LL_API_get_c0_frequency) strcat(header, "<get_c0_frequency>\t");
		if (api_id == DSQ_LL_API_get_c0_divider) strcat(header, "<get_c0_divider>\t");
		if (api_id == DSQ_LL_API_get_t0_period) strcat(header, "<get_t0_period>\t");
		if (api_id == DSQ_LL_API_get_t0_frequency) strcat(header, "<get_t0_frequency>\t");
		if (api_id == DSQ_LL_API_get_t0_divider) strcat(header, "<get_t0_divider>\t");
		if (api_id == DSQ_LL_API_get_a0_period) strcat(header, "<get_a0_period>\t");
		if (api_id == DSQ_LL_API_get_a0_frequency) strcat(header, "<get_a0_frequency>\t");
		if (api_id == DSQ_LL_API_get_a0_divider) strcat(header, "<get_a0_divider>\t");
		if (api_id == DSQ_LL_API_get_a1_period) strcat(header, "<get_a1_period>\t");
		if (api_id == DSQ_LL_API_get_a1_frequency) strcat(header, "<get_a1_frequency>\t");
		if (api_id == DSQ_LL_API_get_a1_divider) strcat(header, "<get_a1_divider>\t");
		if (api_id == DSQ_LL_API_initialize) strcat(header, "<initialize>\t");
	}

	dump_data_to_file("DSQ", time_ddp, DSQ_API_COUNT, info, header);

}
