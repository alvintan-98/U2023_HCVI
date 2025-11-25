//==============================================================================
// mux.cpp (User function)
//
//	void mux_user_init(test_function& func)
//	void mux(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "mux.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************


#define NUMBER_OF_TESTS 100
//extern CTimer timer;
extern CMicroTimer timer;


void mux_user_init(test_function& func)
{
	mux_params *ours;
	ours = (mux_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************



// ------------------ SEQUENCE of tests --------------------
// close() when it was in opened state
// close() when it was in closed state
// open() when it was in closed state
// open() when it was in opened state
// set() UINT16 mask format, inverse the previous state of mux relay
// set() UINT16 mask format, when the previous state of mux relay was the same
// set() msBool& mask format, inverse the previous state of mux relay
// set() msBool& mask format, when the previous state of mux relay was the same
// is_open(int pin_or_pin_group, msBool& state);



void mux(test_function& func)
{
	// The two lines below must be the first two in the function.
	mux_params *ours;
	ours = (mux_params *)func.params;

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


	double time_mux[NUMBER_OF_TESTS];						// performance time of the function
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
	memset(time_mux, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


	//if(site1_status)
		hw.MUX->initialize(alias.MUX_20);



// close()-------------------------------------
	// call close() when it was in opened state
	sprintf(func_name, "%s\t", "<close() with mapped pin, was in open state>");
	hw.relay->open(pin.mux_1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->close(pin.mux_1);				// the case when a pin is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<close() with mapped pingroup, was in open state>");
	hw.relay->open(pin_group.mux_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->close(pin_group.mux_group);	// the case when pin group of 4 pins is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// close()-------------------------------------
	// call close() when it was in closed state
	sprintf(func_name, "%s%s\t", func_name, "<close() with mapped pin, was in closed state>");
	hw.relay->close(pin.mux_1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->close(pin.mux_1);	// the case when a pin is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<close() with mapped pingroup, was in close state>");
	hw.relay->close(pin_group.mux_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->close(pin_group.mux_group);	// the case when pin group of 4 pins is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// open()-------------------------------------
	// call open() when it was in closed state
	sprintf(func_name, "%s%s\t", func_name, "<open() with mapped pin, was in closed state>");
	hw.relay->close(pin.mux_1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->open(pin.mux_1);	// the case when a pin is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<open() with mapped pingroup, was in close state>");
	hw.relay->close(pin_group.mux_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->open(pin_group.mux_group);	// the case when pin group of 4 pins is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-----------------------------------------



// open()----------------------------------
	// calls open() when it was in opened state
	sprintf(func_name, "%s%s\t", func_name, "<open() with mapped pin, was in opened state>");
	hw.relay->open(pin.mux_1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->open(pin.mux_1);	// the case when a pin is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<open() with mapped pingroup, was in opened state>");
	hw.relay->open(pin_group.mux_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->open(pin_group.mux_group);	// the case when pin group of 4 pins is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set(int pin_or_pin_group, const UINT16 mask)
	// calls set() UINT16 mask format, inverse the previous state of mux relay
	sprintf(func_name, "%s%s\t", func_name, "<set(UINT16 mask), with mapped pin, inverse the state>");

	//if(site1_status)
		hw.MUX->initialize(alias.MUX_20);


	UINT16 mask1 = 0xAAAA;
	UINT16 mask2 = 0x5555;
	hw.relay->set(pin.mux_1, mask1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin.mux_1, mask2);	// the case when a pin is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set(UINT16 mask), with mapped pingroup, inverse the state>");
	//if(site1_status)
		hw.MUX->initialize(alias.MUX_20);

	hw.relay->set(pin_group.mux_group, mask1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin_group.mux_group, mask2);	// the case when pin group of 4 pins is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
// -------------------------------------



// set(int pin_or_pin_group, const UINT16 mask)
	// calls set() UINT16 mask format, when the previous state of mux relay was the same
	sprintf(func_name, "%s%s\t", func_name, "<set(UINT16 mask), with mapped pin, was in the same state>");
	//if(site1_status)
		hw.MUX->initialize(alias.MUX_20);

	hw.relay->set(pin.mux_1, mask2);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin.mux_1, mask2);	// the case when a pin is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
// -------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set(UINT16 mask), with mapped pingroup, was in the same state>");
	//if(site1_status)
		hw.MUX->initialize(alias.MUX_20);

	hw.relay->set(pin_group.mux_group, mask2);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin_group.mux_group, mask2);	// the case when pin group of 4 pins is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//// -------------------------------------



// set(int pin_or_pin_group, const msBool& mask)
	// calls set() msBool& mask format, inverse the previous state of mux relay
	sprintf(func_name, "%s%s\t", func_name, "<set(msBool& mask), with mapped pin, inverse the state>");
	//if(site1_status)
		hw.MUX->initialize(alias.MUX_20);

	msBool operation1(pin.mux_1);

	//preset the state
	operation1.set_site_value(1, 0);
	hw.relay->set(pin.mux_1, operation1);

	//new state
	operation1.set_site_value(1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin.mux_1, operation1);	// the case when a pin is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
// -------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set(msBool& mask), with mapped pingroup, inverse the state>");
	//if(site1_status)
		hw.MUX->initialize(alias.MUX_20);

	msBool operation5(pin_group.mux_group);

	//preset the state
	operation5.set_site_value(1, 0);
	hw.relay->set(pin_group.mux_group, operation5);

	//new state
	operation5.set_site_value(1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin_group.mux_group, operation5);	// the case when pin group of 4 pins is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//// -------------------------------------



// set(int pin_or_pin_group, const msBool& mask)
	// calls set() msBool& mask format, when the previous state of mux relay was the same
	sprintf(func_name, "%s%s\t", func_name, "<set(msBool& mask), with mapped pin, was in the same state>");
	//if(site1_status)
		hw.MUX->initialize(alias.MUX_20);

	//preset the state
	operation1.set_site_value(1, 0);
	hw.relay->set(pin.mux_1, operation1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin.mux_1, operation1);	// the case when a pin is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
// -------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set(msBool& mask), with mapped pingroup, was in the same state>");
	//if(site1_status)
		hw.MUX->initialize(alias.MUX_20);

	//preset the state
	operation5.set_site_value(1, 0);
	hw.relay->set(pin_group.mux_group, operation5);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->set(pin_group.mux_group, operation5);	// the case when pin group of 4 pins is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
// -------------------------------------



// is_open(int pin_or_pin_group, msBool& state);
	sprintf(func_name, "%s%s\t", func_name, "<is_open(), with mapped pin>");

	msBool state1(pin.mux_1);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->is_open(pin.mux_1, state1);	// the case when a pin is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
//-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<is_open(), with mapped pingroup>");
	msBool state5(pin_group.mux_group);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.relay->is_open(pin_group.mux_group, state5);	// the case when pin group of 4 pins is mapped
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



	memset(s, 0, sizeof(s));
	sprintf(s, "mux_%dsite_case", active_sites_count);

	dump_data_to_file(s, func_name, time_mux, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		if(site1_status)
			simpleDatalog(time_mux[api_count], POWER_UNIT, api_count + 1, 1);
		if(site2_status)
			simpleDatalog(time_mux[api_count], POWER_UNIT, api_count + 1, 2);
		if(site3_status)
			simpleDatalog(time_mux[api_count], POWER_UNIT, api_count + 1, 3);
		if(site4_status)
			simpleDatalog(time_mux[api_count], POWER_UNIT, api_count + 1, 4);
	}

}

}
