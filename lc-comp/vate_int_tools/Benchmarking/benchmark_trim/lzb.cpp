//==============================================================================
// lzb.cpp (User function)
//
//	void lzb_user_init(test_function& func)
//	void lzb(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "lzb.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************


#define NUMBER_OF_TESTS 100


void lzb_user_init(test_function& func)
{
	lzb_params *ours;
	ours = (lzb_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************



/*
// ------------------ SEQUENCE of tests --------------------
// is_charge_ready() whith voltage range change
// setup_pulse() whith voltage range change
// pulse() whith voltage range change
// connect() whith voltage range change
// disconnect() whith voltage range change
// connect_to_gnd() whith voltage range change
// disconnect_from_gnd() whith voltage range change
*/


void lzb(test_function& func)
{
	// The two lines below must be the first two in the function.
	lzb_params *ours;
	ours = (lzb_params *)func.params;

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
	double time_trim[NUMBER_OF_TESTS];								// performance time of the function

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


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_trim, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

// is_charge_ready()-------------------------------------
	// call is_charge_ready()
	sprintf(func_name, "%s\t", "<is_charge_ready()>");

	hw.LZB->initialize(alias.LZB_12);
	hw.LZB->initialize(alias.LZB_13);
	hw.LZB->initialize(alias.LZB_14);

	msBool charge_state(pin.lzb_out1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.trim->is_charge_ready(pin.lzb_out1, 5, charge_state);
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// setup_pulse()-------------------------------------
	// call setup_pulse()
	sprintf(func_name, "%s%s\t", func_name, "<setup_pulse()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.trim->setup_pulse(pin.lzb_out1, 10, 40e-3, 1, 5, TRUE, TRIM_MEAS_MODE_VOLTAGE);
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// pulse()-------------------------------------
	// call pulse()
	sprintf(func_name, "%s%s\t", func_name, "<pulse()>");

	msDouble meas_res1(pin.lzb_out1);
	hw.LZB->initialize(alias.LZB_12);
	hw.LZB->initialize(alias.LZB_13);
	hw.LZB->initialize(alias.LZB_14);

	hw.trim->setup_pulse(pin.lzb_out1, 10, 40e-3, 1, 5, TRUE, TRIM_MEAS_MODE_VOLTAGE);
	UF.Timer.Delay(1e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	//in offline mode returns error (timeout)
	hw.trim->pulse(pin.lzb_out1, pin.lzb_out2, 0, 10, 0.5, meas_res1);
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// connect()-------------------------------------
	// 
	sprintf(func_name, "%s%s\t", func_name, "<connect()>, was in disconnect state>");

	hw.LZB->initialize(alias.LZB_12);
	hw.LZB->initialize(alias.LZB_13);
	hw.LZB->initialize(alias.LZB_14);

	hw.trim->disconnect(pin.lzb_out1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.trim->connect(pin.lzb_out1);	// one site call
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// disconnect()-------------------------------------
	// 
	sprintf(func_name, "%s%s\t", func_name, "<disconnect()>, was in connect state>");

	hw.trim->connect(pin.lzb_out1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.trim->disconnect(pin.lzb_out1);	// one site call
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// connect_to_gnd()-------------------------------------
	// 
	sprintf(func_name, "%s%s\t", func_name, "<connect_to_gnd()>, was in disconnect state>");

	hw.trim->disconnect_from_gnd(pin.lzb_out1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.trim->connect_to_gnd(pin.lzb_out1);	// one site call
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// disconnect_from_gnd()-------------------------------------
	// 
	sprintf(func_name, "%s%s\t", func_name, "<disconnect_from_gnd()>, was in connect state>");


	hw.trim->connect_to_gnd(pin.lzb_out1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.trim->disconnect_from_gnd(pin.lzb_out1);	// one site call
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

	memset(s, 0, sizeof(s));

	sprintf(s, "trim_%dsite_case", active_sites_count);

	dump_data_to_file(s, func_name, time_trim, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
		if(site1_status)
			simpleDatalog(time_trim[api_count], POWER_UNIT, api_count + 1, 1);
}
}
