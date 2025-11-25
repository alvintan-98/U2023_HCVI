//==============================================================================
// pv3_LL.cpp (User function)
//
//	void pv3_LL_user_init(test_function& func)
//	void pv3_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "pv3_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

#define NUMBER_OF_TESTS 100

// *************************************************************************

void pv3_LL_user_init(test_function& func)
{
	pv3_LL_params *ours;
	ours = (pv3_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************



// ------------------ SEQUENCE of tests --------------------




void pv3_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	pv3_LL_params *ours;
	ours = (pv3_LL_params *)func.params;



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
	double time_pv3[NUMBER_OF_TESTS];								// performance time of the function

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
	memset(time_pv3, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.PV3->initialize(alias.PVI100_5);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// set_compensation()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_compensation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.PV3->set_compensation(alias.PVI100_5, PV3_COMP_NORMAL);	//
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// curr_compensation()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<curr_compensation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.PV3->curr_compensation(alias.PVI100_5, PV3_CURR_NORMAL);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// volt_compensation()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<volt_compensation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.PV3->volt_compensation(alias.PVI100_5, PV3_VOLT_NORMAL);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_charge()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_charge(), 1sample>");
	double charge_val;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.PV3->measure_charge(alias.PVI100_5, charge_val, 1);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_charge()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_charge(), 1000samples>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.PV3->measure_charge(alias.PVI100_5, charge_val, 1000);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_temperature()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_temperature(), 1sample>");
	double temper_val;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.PV3->measure_temperature(alias.PVI100_5, temper_val, 1);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_temperature()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_temperature(), 1000samples>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.PV3->measure_temperature(alias.PVI100_5, temper_val, 1000);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);
	
	
	memset(s, 0, sizeof(s));
	sprintf(s, "pv3_LL");	
	dump_data_to_file(s, func_name, time_pv3, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		simpleDatalog(time_pv3[api_count], POWER_UNIT, api_count + 1, 1);
	}
}
}
