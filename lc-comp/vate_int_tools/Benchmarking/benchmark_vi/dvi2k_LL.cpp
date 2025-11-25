//==============================================================================
// dvi2k_LL.cpp (User function)
//
//	void dvi2k_LL_user_init(test_function& func)
//	void dvi2k_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "dvi2k_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

#define NUMBER_OF_TESTS 100

void dvi2k_LL_user_init(test_function& func)
{
	dvi2k_LL_params *ours;
	ours = (dvi2k_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void dvi2k_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	dvi2k_LL_params *ours;
	ours = (dvi2k_LL_params *)func.params;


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
	double time_dvi2k[NUMBER_OF_TESTS];								// performance time of function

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
	memset(time_dvi2k, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->initialize(alias.DVI_10);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// get_ext_in() ---------
	sprintf(func_name, "%s%s\t", func_name, "<get_ext_in()>");

	unsigned short st1;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->get_ext_in(alias.DVI_10, DVI_EXT_IN1, st1);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_current_range_delay() ---------
	sprintf(func_name, "%s%s\t", func_name, "<set_current_range_delay()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->set_current_range_delay(alias.DVI_10, TRUE);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_voltmeter_mode() ---------
	sprintf(func_name, "%s%s\t", func_name, "<set_voltmeter_mode()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->set_voltmeter_mode(alias.DVI_10, DVI_CHANNEL_0, 10);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// close_relay() ---------
	sprintf(func_name, "%s%s\t", func_name, "<close_relay()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->close_relay(alias.DVI_10, DVI_MOD_CHAN0);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// open_relay() ---------
	sprintf(func_name, "%s%s\t", func_name, "<open_relay()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->open_relay(alias.DVI_10, DVI_MOD_CHAN0);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_compensation() ---------
	sprintf(func_name, "%s%s\t", func_name, "<set_compensation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->set_compensation(alias.DVI_10, DVI_CHANNEL_0, DVI_SLOW_VOLTAGE_MODE);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_bus() ---------
	sprintf(func_name, "%s%s\t", func_name, "<measure_bus(), 1sample>");

	double average;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->measure_bus(alias.DVI_10, DVI_CHANNEL_0, average, 1);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_bus(), 1000samples ---------
	sprintf(func_name, "%s%s\t", func_name, "<measure_bus(), 1000samples>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->measure_bus(alias.DVI_10, DVI_CHANNEL_0, average, 1000);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_temp() ---------
	sprintf(func_name, "%s%s\t", func_name, "<measure_temp()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->measure_temp(alias.DVI_10, DVI_CHANNEL_0, average, 1);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// i2c_write() ---------
	sprintf(func_name, "%s%s\t", func_name, "<i2c_write()>");

	unsigned short address = 4;
	unsigned char data[35];
	unsigned long numBytes = 32;
	unsigned long numBytes_actual;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->i2c_write(alias.DVI_10, address, data, numBytes, numBytes_actual);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// i2c_read() ---------
	sprintf(func_name, "%s%s\t", func_name, "<i2c_read()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.DVI->i2c_read(alias.DVI_10, address, data, numBytes, numBytes_actual);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);



	memset(s, 0, sizeof(s));
	sprintf(s, "dvi2k_LL");	
	dump_data_to_file(s, func_name, time_dvi2k, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		simpleDatalog(time_dvi2k[api_count], POWER_UNIT, api_count + 1, 1);
	}
}

}
