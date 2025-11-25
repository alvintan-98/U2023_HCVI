//==============================================================================
// tmu_ext_drv.cpp (User function)
//
//	void tmu_ext_drv_user_init(test_function& func)
//	void tmu_ext_drv(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "tmu_ext_drv.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

#define NUMBER_OF_TESTS 100

void tmu_ext_drv_user_init(test_function& func)
{
	tmu_ext_drv_params *ours;
	ours = (tmu_ext_drv_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void tmu_ext_drv(test_function& func)
{
	// The two lines below must be the first two in the function.
	tmu_ext_drv_params *ours;
	ours = (tmu_ext_drv_params *)func.params;



	TimeMarker_t tm;
	int sites_count = 0;											// number of sites
	int active_sites_count = 0;
	char s[1024];
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	int num_of_iterations = ours->num_of_runs;
	char func_name[4096];

	double time_tmu_ext_drv[NUMBER_OF_TESTS];								// performance time of function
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

for(int i = 0; i < num_of_iterations; i++)
{
	int TestNum = 0;
	memset(time_tmu_ext_drv, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

	if(site1_status)
		hw.TMU->initialize(alias.TMU_5);
	if(site2_status)
		hw.TMU->initialize(alias.TMU_6);
	if(site3_status)
		hw.TMU->initialize(alias.TMU_7);
	if(site4_status)
		hw.TMU->initialize(alias.TMU_8);


// close()-------------------------------------
	// call close() when it was in opened state
	sprintf(func_name, "%s\t", "<close(), was in open state>");
	hw.relay->open(pin.tmu_ext_drv);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->close(pin.tmu_ext_drv);	// 1 site case when a pin is mapped to 1 site.
	time_tmu_ext_drv[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// close()-------------------------------------
	// call close() when it was in closed state
	sprintf(func_name, "%s%s\t", func_name, "<close(), was in closed state>");
	hw.relay->close(pin.tmu_ext_drv);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->close(pin.tmu_ext_drv);	// 1 site case when a pin is mapped to 1 site.
	time_tmu_ext_drv[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// open()-------------------------------------
	// call open() when it was in closed state
	sprintf(func_name, "%s%s\t", func_name, "<open(), was in closed state>");
	hw.relay->close(pin.tmu_ext_drv);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->open(pin.tmu_ext_drv);	// 1 site case when a pin is mapped to 1 site.
	time_tmu_ext_drv[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// open()-------------------------------------
	// calls open() when it was in opened state
	sprintf(func_name, "%s%s\t", func_name, "<open(), was in opened state>");
	hw.relay->open(pin.tmu_ext_drv);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->open(pin.tmu_ext_drv);	// 1 site case when a pin is mapped to 1 site.
	time_tmu_ext_drv[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set(int pin_or_pin_group, const UINT16 mask)
	// calls set() UINT16 mask format, inverse the previous state of tmu ext_drv
	sprintf(func_name, "%s%s\t", func_name, "<set(UINT16 mask), inverse the state>");
	hw.TMU->initialize(alias.TMU_5);
	hw.TMU->initialize(alias.TMU_6);
	hw.TMU->initialize(alias.TMU_7);
	hw.TMU->initialize(alias.TMU_8);
	UINT16 mask1 = 0xAAAA;
	UINT16 mask2 = 0x5555;
	hw.relay->set(pin.tmu_ext_drv, mask1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin.tmu_ext_drv, mask2);	// 1 site case when a pin is mapped to 1 site.
	time_tmu_ext_drv[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set(int pin_or_pin_group, const UINT16 mask)
	// calls set() UINT16 mask format, when the previous state of tmu ext_drv was the same
	sprintf(func_name, "%s%s\t", func_name, "<set(UINT16 mask), was in the same state>");
	hw.TMU->initialize(alias.TMU_5);
	hw.TMU->initialize(alias.TMU_6);
	hw.TMU->initialize(alias.TMU_7);
	hw.TMU->initialize(alias.TMU_8);
	hw.relay->set(pin.tmu_ext_drv, mask2);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin.tmu_ext_drv, mask2);	// 1 site case when a pin is mapped to 1 site.
	time_tmu_ext_drv[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set(int pin_or_pin_group, const msBool& mask)
	// calls set() msBool& mask format, inverse the previous state of tmu ext_drv
	sprintf(func_name, "%s%s\t", func_name, "<set(msBool& mask), inverse the state>");
	hw.TMU->initialize(alias.TMU_5);
	hw.TMU->initialize(alias.TMU_6);
	hw.TMU->initialize(alias.TMU_7);
	hw.TMU->initialize(alias.TMU_8);
	msBool operation1(pin.tmu_ext_drv);

	//preset the state
	operation1.set_site_value(1, 0);
	hw.relay->set(pin.tmu_ext_drv, operation1);

	//new state
	operation1.set_site_value(1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin.tmu_ext_drv, operation1);	// 1 site case when a pin is mapped to 1 site.
	time_tmu_ext_drv[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
// -------------------------------------



// set(int pin_or_pin_group, const msBool& mask)
	// calls set() msBool& mask format, when the previous state of tmu ext_drv was the same
	sprintf(func_name, "%s%s\t", func_name, "<set(msBool& mask), was in the same state>");
	hw.TMU->initialize(alias.TMU_5);
	hw.TMU->initialize(alias.TMU_6);
	hw.TMU->initialize(alias.TMU_7);
	hw.TMU->initialize(alias.TMU_8);

	//preset the state
	operation1.set_site_value(1, 0);
	hw.relay->set(pin.tmu_ext_drv, operation1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin.tmu_ext_drv, operation1);	// 1 site case when a pin is mapped to 1 site.
	time_tmu_ext_drv[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
// -------------------------------------



// is_open(int pin_or_pin_group, msBool& state);
	sprintf(func_name, "%s%s\t", func_name, "<is_open()>");

	msBool state1(pin.tmu_ext_drv);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->is_open(pin.tmu_ext_drv, state1);	// 1 site case when a pin is mapped to 1 site.
	time_tmu_ext_drv[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


	memset(s, 0, sizeof(s));
	sprintf(s, "tmu_ext_drv_%dsite_case", active_sites_count);

	dump_data_to_file(s, func_name, time_tmu_ext_drv, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		if(site1_status)
			simpleDatalog(time_tmu_ext_drv[api_count], POWER_UNIT, api_count + 1, 1);
		if(site2_status)
			simpleDatalog(time_tmu_ext_drv[api_count], POWER_UNIT, api_count + 1, 2);
		if(site3_status)
			simpleDatalog(time_tmu_ext_drv[api_count], POWER_UNIT, api_count + 1, 3);
		if(site4_status)
			simpleDatalog(time_tmu_ext_drv[api_count], POWER_UNIT, api_count + 1, 4);
	}

}


}
