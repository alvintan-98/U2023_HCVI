//==============================================================================
// xvi_LL.cpp (User function)
//
//	void xvi_LL_user_init(test_function& func)
//	void xvi_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "xvi_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

#define NUMBER_OF_TESTS 100

void xvi_LL_user_init(test_function& func)
{
	xvi_LL_params *ours;
	ours = (xvi_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void xvi_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	xvi_LL_params *ours;
	ours = (xvi_LL_params *)func.params;



	TimeMarker_t tm;
	int sites_count = 0;
	int active_sites_count = 0;// number of sites
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	char s[1024];
	int num_of_runs = ours->num_of_runs;
	char func_name[4096];
	double time_xvi[NUMBER_OF_TESTS];								// performance time of function

	UF.Site.GetSiteCount(sites_count);
	
	for(int i_site = 0; i_site <= sites_count; i_site++)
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
	memset(time_xvi, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.XVI->initialize(alias.XVI_16);
	time_xvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


//  select_force_voltage_mode() ---------
	sprintf(func_name, "%s%s\t", func_name, "<select_force_voltage_mode()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.XVI->select_force_voltage_mode(alias.XVI_16, XVI_FVM_LOW_VOLTAGE); 
	time_xvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


//  enable_measure_filter() ---------
	sprintf(func_name, "%s%s\t", func_name, "<enable_measure_filter()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.XVI->enable_measure_filter(alias.XVI_16, 0x00FF); 
	time_xvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


//  disable_measure_filter() ---------
	sprintf(func_name, "%s%s\t", func_name, "<disable_measure_filter()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.XVI->disable_measure_filter(alias.XVI_16, 0x00FF);
	time_xvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


//  enable_voltmeter_mode_mask() ---------
	sprintf(func_name, "%s%s\t", func_name, "<enable_voltmeter_mode_mask()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.XVI->enable_voltmeter_mode_mask(alias.XVI_16, 0x00FF);
	time_xvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


//  disable_voltmeter_mode_mask() ---------
	sprintf(func_name, "%s%s\t", func_name, "<disable_voltmeter_mode_mask()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.XVI->disable_voltmeter_mode_mask(alias.XVI_16, 0x00FF);
	time_xvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


//  measure_temperature() ---------
	sprintf(func_name, "%s%s\t", func_name, "<measure_temperature()>");

	hw.XVI->initialize(alias.XVI_16);
	double res_t;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.XVI->measure_temperature(alias.XVI_16, res_t); 
	time_xvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


//  set_sample_period() ---------
	sprintf(func_name, "%s%s\t", func_name, "<set_sample_period()>");

	double period = 10e-6;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.XVI->set_sample_period(alias.XVI_16, period);
	time_xvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_sample_frequency() ---------
	sprintf(func_name, "%s%s\t", func_name, "<set_sample_frequency()>");

	double freq = 100e3;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.XVI->set_sample_frequency(alias.XVI_16, freq);
	time_xvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);



	memset(s, 0, sizeof(s));
	sprintf(s, "xvi_LL");	
	dump_data_to_file(s, func_name, time_xvi, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		simpleDatalog(time_xvi[api_count], POWER_UNIT, api_count + 1, 1);
	}
}

}
