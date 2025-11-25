//==============================================================================
// ovi2_LL.cpp (User function)
//
//	void ovi2_LL_user_init(test_function& func)
//	void ovi2_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ovi2_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

#define NUMBER_OF_TESTS 100

void ovi2_LL_user_init(test_function& func)
{
	ovi2_LL_params *ours;
	ours = (ovi2_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ovi2_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	ovi2_LL_params *ours;
	ours = (ovi2_LL_params *)func.params;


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
	double time_ovi2[NUMBER_OF_TESTS];								// performance time of function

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
	memset(time_ovi2, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.OVI->initialize(alias.OVI_1);
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


	memset(s, 0, sizeof(s));

	sprintf(s, "ovi2_LL");	

	dump_data_to_file(s, func_name, time_ovi2, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		simpleDatalog(time_ovi2[api_count], POWER_UNIT, api_count + 1, 1);
	}
}

}
