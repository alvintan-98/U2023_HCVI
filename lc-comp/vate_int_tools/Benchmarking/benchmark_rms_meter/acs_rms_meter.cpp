//==============================================================================
// acs_rms_meter.cpp (User function)
//
//	void acs_rms_meter_user_init(test_function& func)
//	void acs_rms_meter(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "acs_rms_meter.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************


#define NUMBER_OF_TESTS 100


void acs_rms_meter_user_init(test_function& func)
{
	acs_rms_meter_params *ours;
	ours = (acs_rms_meter_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************


/*
// ------------------ SEQUENCE of tests --------------------
// connect_meter() when the relay was in disconnect state
// disconnect_meter() when the relay was in connect state
// setup_dc_coupled_measurement() when the relay was in connect state
// setup_ac_coupled_measurement() when the relay was in connect state
// set_sample_count() when the relay was in connect state
// measure_rms() when the relay was in connect state
*/


void acs_rms_meter(test_function& func)
{
	// The two lines below must be the first two in the function.
	acs_rms_meter_params *ours;
	ours = (acs_rms_meter_params *)func.params;


	char func_test_case[4096];

	TimeMarker_t tm;
	int sites_count = 0;											// number of sites
	int active_sites_count = 0;
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	char s[1024];
	char file_path[256];
	int num_of_iterations = ours->num_of_iterations;
	char func_name[4096];
	double time_rms_meter[NUMBER_OF_TESTS];								// performance time of function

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
	memset(time_rms_meter, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

	hw.ACS->initialize(alias.ACS_5);
	hw.ACS->initialize(alias.ACS_8);
	hw.ACS->initialize(alias.ACS_12);
	hw.ACS->initialize(alias.ACS_15);


	// connect_meter()-------------------------------------
	// call connect_meter() when the relay was in disconnect state
	sprintf(func_name, "%s\t", "<connect_meter(), was in disconnect state>");

	hw.rms_meter->disconnect_meter(pin.rms_meter_pin);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.rms_meter->connect_meter(pin.rms_meter_pin);	// 
	time_rms_meter[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);



// disconnect_meter()-------------------------------------
	// call disconnect_meter() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect_meter(), was in connect state>");

	hw.rms_meter->connect_meter(pin.rms_meter_pin);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.rms_meter->disconnect_meter(pin.rms_meter_pin);	// one site call
	time_rms_meter[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);



// setup_dc_coupled_measurement()-------------------------------------
	// call setup_dc_coupled_measurement()
	sprintf(func_name, "%s%s\t", func_name, "<setup_dc_coupled_measurement()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.rms_meter->setup_dc_coupled_measurement(pin.rms_meter_pin, 10);	// 
	time_rms_meter[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);



// setup_ac_coupled_measurement()-------------------------------------
	// call setup_ac_coupled_measurement()
	sprintf(func_name, "%s%s\t", func_name, "<setup_ac_coupled_measurement()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.rms_meter->setup_ac_coupled_measurement(pin.rms_meter_pin, 10);	// 
	time_rms_meter[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_sample_count()-------------------------------------
	// call set_sample_count() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<set_sample_count()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.rms_meter->set_sample_count(pin.rms_meter_pin, 1000);	// 
	time_rms_meter[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_rms()-------------------------------------
	// call measure_rms() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<measure_rms(), 1 sample>");

	msDouble meas_res1(pin.rms_meter_pin);
	hw.rms_meter->setup_dc_coupled_measurement(pin.rms_meter_pin, 1);

	hw.rms_meter->set_sample_count(pin.rms_meter_pin, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.rms_meter->measure_rms(pin.rms_meter_pin, meas_res1);	// 
	time_rms_meter[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_rms()-------------------------------------
	// call measure_rms() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<measure_rms(), 1000 samples>");

	hw.rms_meter->setup_dc_coupled_measurement(pin.rms_meter_pin, 1);

	hw.rms_meter->set_sample_count(pin.rms_meter_pin, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.rms_meter->measure_rms(pin.rms_meter_pin, meas_res1);	// 
	time_rms_meter[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


	memset(s, 0, sizeof(s));
	sprintf(s, "rms_meter_%dsite_case", active_sites_count);
	dump_data_to_file(s, func_name, time_rms_meter, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
			simpleDatalog(time_rms_meter[api_count], POWER_UNIT, api_count + 1, 1);


}

}
