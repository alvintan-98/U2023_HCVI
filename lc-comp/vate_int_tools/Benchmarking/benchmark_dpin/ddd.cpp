//==============================================================================
// ddd.cpp (User function)
//
//	void ddd_user_init(test_function& func)
//	void ddd(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ddd.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************


#define NUMBER_OF_TESTS 100


void ddd_user_init(test_function& func)
{
	ddd_params *ours;
	ours = (ddd_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************


/*
// ------------------ SEQUENCE of tests --------------------
// reset_levels() when the relay was in disconnect state
// reset_timing() when the relay was in connect state
// connect() when the relay was in connect state
// disconnect() when the relay was in connect state
// set_drive_levels()
// get_drive_levels(), 1 sample
// get_drive_levels(), 1000 samples
// get_vih(), 1 sample
// get_vih(), 1000 samples
// get_vil(), 1 sample
// get_vil(), 1000 samples
// set_vref()
// get_vref(), 1 sample
// get_vref(), 1000 samples
// set_period()
// get_period()
// set_frequency()
// get_frequency()
// set_timing()
// get_timing()
// get_leading_edge()
// get_trailing_edge()
// load_pattern()
// set_source_pattern_data()
// read_pattern_result()
// capture_pattern_data()
// run_pattern()
// stop_pattern()
*/


void ddd(test_function& func)
{
	// The two lines below must be the first two in the function.
	ddd_params *ours;
	ours = (ddd_params *)func.params;


	TimeMarker_t tm;
	int sites_count = 0;											// number of sites
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	char s[1024];
	int num_of_runs = ours->num_of_runs;
	char func_name[4096];
	double time_ddd[NUMBER_OF_TESTS];								// performance time of function

	UF.Site.GetSiteCount(sites_count);

	site1_status = UF.Site.IsSiteActive(1);
	site2_status = UF.Site.IsSiteActive(2);
	site3_status = UF.Site.IsSiteActive(3);
	site4_status = UF.Site.IsSiteActive(4);

	char file_path[256];
	memset(file_path, 0, sizeof(file_path));
	sprintf(file_path, "%s%s", base_path(), "\\Users\\Lists\\benchmark_dpin\\ddd_pattern.txt");

	char pattern_name[256];
	memset(pattern_name, 0, sizeof(pattern_name));


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_ddd, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);
	

// reset_levels()-------------------------------------
	// call reset_levels() when the relay was in disconnect state
	sprintf(func_name, "%s\t", "<reset_levels()>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->reset_levels(pin_group.ddd_group);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// reset_timing()-------------------------------------
	// call reset_timing() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<reset_timing()>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->reset_timing(pin_group.ddd_group);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// connect()-------------------------------------
	// call connect() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<connect()>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->connect(pin_group.ddd_group);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// disconnect()-------------------------------------
	// call disconnect() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect()>");
	hw.DDD->initialize(alias.DDD_7);
	hw.dpin->connect(pin_group.ddd_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->disconnect(pin_group.ddd_group);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_drive_levels()-------------------------------------
	// call set_drive_levels()
	sprintf(func_name, "%s%s\t", func_name, "<set_drive_levels(), input params in msDouble>");
	hw.DDD->initialize(alias.DDD_7);

	msDouble vih1_set(pin_group.ddd_group);
	msDouble vil1_set(pin_group.ddd_group);
	vih1_set.set_value(5);
	vil1_set.set_value(0);


	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->set_drive_levels(pin_group.ddd_group, vih1_set, vil1_set);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_drive_levels()-------------------------------------
	// call get_drive_levels(), 1sample
	sprintf(func_name, "%s%s\t", func_name, "<get_drive_levels(), 1 sample>");
	hw.DDD->initialize(alias.DDD_7);

	msDouble vih1_get_1samp(pin_group.ddd_group);
	msDouble vil1_get_1samp(pin_group.ddd_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_drive_levels(pin_group.ddd_group, vih1_get_1samp, vil1_get_1samp);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_drive_levels()-------------------------------------
	// call get_drive_levels(), 1000 samples
	sprintf(func_name, "%s%s\t", func_name, "<get_drive_levels(), 1000 samples>");
	hw.DDD->initialize(alias.DDD_7);

	msDouble vih1_get_1000samp(pin_group.ddd_group, 1000);
	msDouble vil1_get_1000samp(pin_group.ddd_group, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_drive_levels(pin_group.ddd_group, vih1_get_1000samp, vil1_get_1000samp);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_vih()-------------------------------------
	// call get_vih()1, sample
	sprintf(func_name, "%s%s\t", func_name, "<get_vih(), 1 sample>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_vih(pin_group.ddd_group, vih1_get_1samp);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_vih()-------------------------------------
	// call get_vih(), 1000 samples
	sprintf(func_name, "%s%s\t", func_name, "<get_vih(), 1000 samples>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_vih(pin_group.ddd_group, vih1_get_1000samp);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_vil()-------------------------------------
	// call get_vil(), 1 sample
	sprintf(func_name, "%s%s\t", func_name, "<get_vil(), 1 sample>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_vih(pin_group.ddd_group, vil1_get_1samp);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_vil()-------------------------------------
	// call get_vil(), 1000 samples
	sprintf(func_name, "%s%s\t", func_name, "<get_vil(), 1000 samples>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_vih(pin_group.ddd_group, vil1_get_1000samp);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_vref()-------------------------------------
	// call set_vref()
	sprintf(func_name, "%s%s\t", func_name, "<set_vref(), vref in double>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->set_vref(pin_group.ddd_group, 1);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_vref()-------------------------------------
	// call get_vref(), 1 sample
	sprintf(func_name, "%s%s\t", func_name, "<get_vref(), 1 sample>");
	hw.DDD->initialize(alias.DDD_7);
	msDouble vref1_get_1samp(pin_group.ddd_group, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_vref(pin_group.ddd_group, vref1_get_1samp);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_vref()-------------------------------------
	// call get_vref(), 1000 samples
	sprintf(func_name, "%s%s\t", func_name, "<get_vref(), 1000 samples>");
	hw.DDD->initialize(alias.DDD_7);

	msDouble vref1_get_1000samp(pin_group.ddd_group, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_vref(pin_group.ddd_group, vref1_get_1000samp);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_period()-------------------------------------
	// call set_period()
	sprintf(func_name, "%s%s\t", func_name, "<set_period()>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->set_period(pin_group.ddd_group, 1e-6);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_period()-------------------------------------
	// call get_period()
	sprintf(func_name, "%s%s\t", func_name, "<get_period()>");
	hw.DDD->initialize(alias.DDD_7);

	msDouble period1_get(pin_group.ddd_group, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_period(pin_group.ddd_group, period1_get);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_frequency()-------------------------------------
	// call set_frequency()
	sprintf(func_name, "%s%s\t", func_name, "<set_frequency()>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->set_frequency(pin_group.ddd_group, 1e6);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_frequency()-------------------------------------
	// call get_frequency()
	sprintf(func_name, "%s%s\t", func_name, "<get_frequency()>");
	hw.DDD->initialize(alias.DDD_7);

	msDouble freq1_get(pin_group.ddd_group, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_frequency(pin_group.ddd_group, freq1_get);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_timing()-------------------------------------
	// call set_timing()
	sprintf(func_name, "%s%s\t", func_name, "<set_timing() input params in msDouble>");
	hw.DDD->initialize(alias.DDD_7);

	msDouble lead1_set(pin_group.ddd_group);
	msDouble trail1_set(pin_group.ddd_group);
	lead1_set.set_value(15e-9);
	trail1_set.set_value(50e-9);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->set_timing(pin_group.ddd_group, lead1_set, trail1_set);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_timing()-------------------------------------
	// call get_timing()
	sprintf(func_name, "%s%s\t", func_name, "<get_timing()>");
	hw.DDD->initialize(alias.DDD_7);

	msDouble lead1_get(pin_group.ddd_group);
	msDouble trail1_get(pin_group.ddd_group);
	hw.dpin->set_timing(pin_group.ddd_group, lead1_set, trail1_set);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_timing(pin_group.ddd_group, lead1_get, trail1_get);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_leading_edge()-------------------------------------
	// call get_leading_edge()
	sprintf(func_name, "%s%s\t", func_name, "<get_leading_edge()>");
	hw.DDD->initialize(alias.DDD_7);

	hw.dpin->set_timing(pin_group.ddd_group, lead1_set, trail1_set);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_leading_edge(pin_group.ddd_group, lead1_get);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_trailing_edge()-------------------------------------
	// call get_trailing_edge()
	sprintf(func_name, "%s%s\t", func_name, "<get_trailing_edge()>");
	hw.DDD->initialize(alias.DDD_7);

	hw.dpin->set_timing(pin_group.ddd_group, lead1_set, trail1_set);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->get_trailing_edge(pin_group.ddd_group, trail1_get);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// load_pattern()-------------------------------------
	// call load_pattern()
	sprintf(func_name, "%s%s\t", func_name, "<load_pattern(), not site num dependent>");
	hw.DDD->initialize(alias.DDD_7);

	unsigned long next_available_addr = 0;
	sprintf(pattern_name, "%s", "Pattern_0002");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->load_pattern(file_path, pattern_name, 0, next_available_addr);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_source_pattern_data()-------------------------------------
	// call set_source_pattern_data()
	sprintf(func_name, "%s%s\t", func_name, "<set_source_pattern_data()>");
	hw.DDD->initialize(alias.DDD_7);

	unsigned long offset0 = 0;
	unsigned long offset1 = 1;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->set_source_pattern_data(pattern_name, offset0, pin_group.ddd_group, "00");	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// read_pattern_result()-------------------------------------
	// call read_pattern_result()
	sprintf(func_name, "%s%s\t", func_name, "<read_pattern_result()>");
	//hw.DDD->initialize(alias.DDD_7);
	//hw.DDD->initialize(alias.DDD_10);

	//msBool res1(pin_group.ddd_group);
	msBool res1;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->read_pattern_result(pattern_name, res1);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// capture_pattern_data()-------------------------------------
	// call capture_pattern_data()
	sprintf(func_name, "%s%s\t", func_name, "<capture_pattern_data(), not site num dependent>");
	hw.DDD->initialize(alias.DDD_7);

	msChar cap_data1(pin_group.ddd_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->capture_pattern_data(pattern_name, offset0, cap_data1);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// run_pattern()-------------------------------------
	// call run_pattern()
	sprintf(func_name, "%s%s\t", func_name, "<run_pattern(), not site num dependent>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->run_pattern(pattern_name, DPIN_RUN_PATTERN_LOOP_PATTERN);	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// stop_pattern()-------------------------------------
	// call stop_pattern()
	sprintf(func_name, "%s%s\t", func_name, "<stop_pattern(), not site num dependent>");
	hw.DDD->initialize(alias.DDD_7);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.dpin->stop_pattern();	// 
	time_ddd[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


	memset(s, 0, sizeof(s));
	sprintf(s, "ddd_%dsite_case", sites_count);

	dump_data_to_file(s, func_name, time_ddd, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
			simpleDatalog(time_ddd[api_count], POWER_UNIT, api_count + 1, 1);
	
}


}
