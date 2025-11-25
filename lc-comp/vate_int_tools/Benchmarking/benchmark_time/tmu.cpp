//==============================================================================
// tmu.cpp (User function)
//
//	void tmu_user_init(test_function& func)
//	void tmu(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "tmu.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************


#define NUMBER_OF_TESTS 100


void tmu_user_init(test_function& func)
{
	tmu_params *ours;
	ours = (tmu_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************




/*
// ------------------ SEQUENCE of tests --------------------
// setup_start_trigger() whith voltage range change
// setup_stop_trigger() whith voltage range change
// arm_immediate()
// setup_external_arm()
// read()
// setup_holdoff_times()
// setup_holdoff_counts()
// clear_holdoff()
// connect()
// disconnect()
*/


void tmu(test_function& func)
{
	// The two lines below must be the first two in the function.
	tmu_params *ours;
	ours = (tmu_params *)func.params;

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


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_time, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

	if(site1_status)
		hw.TMU->initialize(alias.TMU_6);
	if(site2_status)
		hw.TMU->initialize(alias.TMU_12);
	if(site3_status)
		hw.TMU->initialize(alias.TMU_16);
	if(site4_status)
		hw.TMU->initialize(alias.TMU_18);


// setup_start_trigger()-------------------------------------
	// call setup_start_trigger() whith voltage range change
	sprintf(func_name, "%s\t", "<setup_start_trigger(), v_range change>");

	hw.time->setup_start_trigger(pin.tmu_pin_chan_a_dut1, 2.5, TIME_SLOPE_POSITIVE, 2.5);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_start_trigger(pin.tmu_pin_chan_a_dut1, 2.5, TIME_SLOPE_POSITIVE, 10);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_stop_trigger()-------------------------------------
	// call setup_stop_trigger() whith voltage range change
	sprintf(func_name, "%s%s\t", func_name, "<setup_stop_trigger(), v_range change>");

	hw.time->setup_stop_trigger(pin.tmu_pin_chan_a_dut1, 2.5, TIME_SLOPE_POSITIVE, 2.5);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_stop_trigger(pin.tmu_pin_chan_a_dut1, 2.5, TIME_SLOPE_POSITIVE, 10);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// arm_immediate()-------------------------------------
	// call arm_immediate()
	sprintf(func_name, "%s%s\t", func_name, "<arm_immediate()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->arm_immediate(pin.tmu_pin_chan_a_dut1);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_external_arm()-------------------------------------
	// call setup_external_arm()
	sprintf(func_name, "%s%s\t", func_name, "<setup_external_arm()>");
	if(site1_status)
		hw.TMU->initialize(alias.TMU_6);
	if(site2_status)
		hw.TMU->initialize(alias.TMU_12);
	if(site3_status)
		hw.TMU->initialize(alias.TMU_16);
	if(site4_status)
		hw.TMU->initialize(alias.TMU_18);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_external_arm(pin.tmu_pin_ext_arm, TIME_ARM_SLOPE_POSITIVE, 1);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// read()-------------------------------------
	// call read()
	sprintf(func_name, "%s%s\t", func_name, "<read()>");

	msDouble time_res1(pin.tmu_pin_chan_a_dut1);
	msInt time_status1(pin.tmu_pin_chan_a_dut1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->read(pin.tmu_pin_chan_a_dut1, time_res1, 10e-3, time_status1);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_holdoff_times()-------------------------------------
	// call setup_holdoff_times()
	sprintf(func_name, "%s%s\t", func_name, "<setup_holdoff_times()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_holdoff_times(pin.tmu_pin_chan_a_dut1, 2.5e-3);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_holdoff_counts()-------------------------------------
	// call setup_holdoff_counts()
	sprintf(func_name, "%s%s\t", func_name, "<setup_holdoff_counts()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->setup_holdoff_counts(pin.tmu_pin_chan_a_dut1, 10, 10);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// clear_holdoff()-------------------------------------
	// call clear_holdoff()
	sprintf(func_name, "%s%s\t", func_name, "<clear_holdoff()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->clear_holdoff(pin.tmu_pin_chan_a_dut1);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------




// connect()-------------------------------------
	// call connect()
	sprintf(func_name, "%s%s\t", func_name, "<connect(), was in disconnect state>");

	hw.time->disconnect(pin.tmu_pin_chan_a_dut1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->connect(pin.tmu_pin_chan_a_dut1);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------




// disconnect()-------------------------------------
	// call disconnect()
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in connect state>");

	hw.time->connect(pin.tmu_pin_chan_a_dut1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.time->disconnect(pin.tmu_pin_chan_a_dut1);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



	memset(s, 0, sizeof(s));
	sprintf(s, "tmu_%dsite_case", active_sites_count);

	dump_data_to_file(s, func_name, time_time, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
		simpleDatalog(time_time[api_count], POWER_UNIT, api_count + 1, 1);

}

}
