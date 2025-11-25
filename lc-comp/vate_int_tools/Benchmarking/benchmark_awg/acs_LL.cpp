//==============================================================================
// acs_LL.cpp (User function)
//
//	void acs_LL_user_init(test_function& func)
//	void acs_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "acs_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

#define NUMBER_OF_TESTS 100

void acs_LL_user_init(test_function& func)
{
	acs_LL_params *ours;
	ours = (acs_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void acs_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	acs_LL_params *ours;
	ours = (acs_LL_params *)func.params;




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
	double time_acs[NUMBER_OF_TESTS];								// performance time of function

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
	memset(time_acs, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->initialize(alias.ACS_5);
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// enable_pattern_loop()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<enable_pattern_loop()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->enable_pattern_loop(alias.ACS_5, 32);
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// disable_pattern_loop()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disable_pattern_loop()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->disable_pattern_loop(alias.ACS_5, 32);
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_filter_off()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_filter_off()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->set_filter_off(alias.ACS_5);
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_filter_bpf()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_filter_bpf()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->set_filter_bpf(alias.ACS_5);
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_filter_lpf()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_filter_lpf()>");

	double filt_freq = 15e3;

	hw.ACS->set_filter_lpf(alias.ACS_5, filt_freq, 10); 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_filter_100_kHz()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_filter_100_kHz()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->set_filter_100_kHz(alias.ACS_5, 10); 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_filter_500_kHz()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_filter_500_kHz()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->set_filter_500_kHz(alias.ACS_5, 10); 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// enable_sync()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<enable_sync()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->enable_sync(alias.ACS_5, ACS_SYNC_1, 32); 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// disable_sync()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disable_sync()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->disable_sync(alias.ACS_5, ACS_SYNC_1, 32); 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// read_waveform_data()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<read_waveform_data()>");

	WORD data = 0x0000;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->read_waveform_data(alias.ACS_5, 32,  data); 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// write_waveform_data()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<write_waveform_data()>");

	WORD data_wr_wf = 2048*16; 

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->write_waveform_data(alias.ACS_5, 32, data_wr_wf);
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// read_pattern_data()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<read_pattern_data()>");
	
	WORD data_rd[1024];

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->read_pattern_data(alias.ACS_5, 0, 32, data_rd);
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// write_pattern_data()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<write_pattern_data()>");

	WORD data_wr[1024];

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ACS->write_pattern_data(alias.ACS_5, 5, 10, data_wr);
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


	memset(s, 0, sizeof(s));

	sprintf(s, "acs_LL" );

	dump_data_to_file(s, func_name, time_acs, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
	{
			simpleDatalog(time_acs[api_count], POWER_UNIT, api_count + 1, 1);
	}

}
}
