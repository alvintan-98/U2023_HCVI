//==============================================================================
// tmu_LL.cpp (User function)
//
//	void tmu_LL_user_init(test_function& func)
//	void tmu_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "tmu_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************


#define NUMBER_OF_TESTS 100


void tmu_LL_user_init(test_function& func)
{
	tmu_LL_params *ours;
	ours = (tmu_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void tmu_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	tmu_LL_params *ours;
	ours = (tmu_LL_params *)func.params;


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
	double time_time[NUMBER_OF_TESTS];								// performance time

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


// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.TMU->initialize(alias.TMU_6);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_ext_io()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_ext_io()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.TMU->set_ext_io(alias.TMU_6, TMU_OUT);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_ext_out()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_ext_out()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.TMU->set_ext_out(alias.TMU_6, TMU_IO1, true);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// get_ext_in()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<get_ext_in()>");

	bool state = false;
	hw.TMU->set_ext_io(alias.TMU_6, TMU_IN);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.TMU->get_ext_in(alias.TMU_6, TMU_IO1, state);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// close_relay()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<close_relay()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.TMU->close_relay(alias.TMU_6, TMU_CHAN_A_BUS);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// open_relay()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<open_relay()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.TMU->open_relay(alias.TMU_6, TMU_CHAN_A_BUS);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


	memset(s, 0, sizeof(s));
	sprintf(s, "tmu_LL");

	dump_data_to_file(s, func_name, time_time, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
		simpleDatalog(time_time[api_count], POWER_UNIT, api_count + 1, 1);

}

}
