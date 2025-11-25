//==============================================================================
// BenchMark_DPC.cpp (User function)
//
//	void BenchMark_DPC_user_init(test_function& func)
//	void BenchMark_DPC(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "BenchMark_DPC.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************
const double INVALID_DATA = -999.999;

void BenchMark_DPC_user_init(test_function& func)
{
	BenchMark_DPC_params *ours;
	ours = (BenchMark_DPC_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void BenchMark_DPC(test_function& func)
{
	// The two lines below must be the first two in the function.
	BenchMark_DPC_params *ours;
	ours = (BenchMark_DPC_params *)func.params;

	double time_ddp[DPC_API_COUNT];

	for(int i = 0; i < DPC_API_COUNT; i++)
		time_ddp[i] = INVALID_DATA;

	TimeMarker_t tm = 0;
	double elapsed_time = 0.0;

	update_factor_out();

	int iCount = 0;
	UF.Flow.GetSubtestCount(iCount);
	if (iCount != DPC_API_COUNT)
	MessageBox(0, "Number of subtests differs from number of enum items.", "DDP Benchmarking", MB_OK);

	// DPC LL

	UINT64		open_relayMask = 0xffffffff, close_relayMask = 0xffffffff, relayMask;

	DDP_MCLK_SOURCE_e clk_source;
	clk_source = INTERNAL;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DPC->initialize(alias.DDP_Site1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DPC_LL_API_initialize] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DPC_LL_API_initialize], POWER_UNIT, DPC_LL_API_initialize + 1, 1);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DPC->open_relay(alias.DDP_Site1, open_relayMask);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DPC_LL_API_open_relay] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DPC_LL_API_open_relay], POWER_UNIT, DPC_LL_API_open_relay + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DPC->close_relay(alias.DDP_Site1, close_relayMask);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DPC_LL_API_close_relay] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DPC_LL_API_close_relay], POWER_UNIT, DPC_LL_API_close_relay + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DPC->get_relay_state(alias.DDP_Site1, relayMask);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DPC_LL_API_get_relay_state] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DPC_LL_API_get_relay_state], POWER_UNIT, DPC_LL_API_get_relay_state + 1, 1);

/*	
	hw.ddp->disconnect();

	hw.ddp->connect(pin_group.All_Digital_Pins);

	hw.ddp->disconnect(pin_group.All_Digital_Pins);
*/
//	hw.ddp->unload_pattern(patt_path);

////////////////////////////////////////////////

	for (int api_id = 0; api_id < DPC_API_COUNT; api_id++)
		simpleDatalog(time_ddp[api_id], POWER_UNIT, api_id + 1, 1);

	char info[256];
	UF.Site.GetSiteCount(iCount);
	sprintf(info, "Number of sites = %d" , iCount);

	char header[8192];
	memset(header, 0, 8192);

	for (int api_id = 0; api_id < DPC_API_COUNT; api_id++)
	{

		if (api_id == DPC_LL_API_open_relay) strcat(header, "<open_relay>\t");
		if (api_id == DPC_LL_API_close_relay) strcat(header, "<close_relay>\t");
		if (api_id == DPC_LL_API_get_relay_state) strcat(header, "<get_relay_state>\t");
		if (api_id == DPC_LL_API_initialize) strcat(header, "<initialize>\t");
	}

	dump_data_to_file("DPC", time_ddp, DPC_API_COUNT, info, header);

}
