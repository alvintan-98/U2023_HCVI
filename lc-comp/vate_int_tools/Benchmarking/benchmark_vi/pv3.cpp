//==============================================================================
// pv3.cpp (User function)
//
//	void pv3_user_init(test_function& func)
//	void pv3(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "pv3.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

#define NUMBER_OF_TESTS 100

// *************************************************************************

void pv3_user_init(test_function& func)
{
	pv3_params *ours;
	ours = (pv3_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void pv3(test_function& func)
{
	// The two lines below must be the first two in the function.
	pv3_params *ours;
	ours = (pv3_params *)func.params;


// ------------------ SEQUENCE of tests --------------------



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


	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

// connect_high()-------------------------------------
	// call connect_high() when the relay was in disconnect state
	sprintf(func_name, "%s\t", "<connect_high(), was in disconnect state>");

	hw.vi->disconnect(pin_group.pv3_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect_high(pin_group.pv3_group);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// connect_high()-------------------------------------
	// call connect_high() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<connect_high(), was in disconnect state>");

	hw.vi->disconnect(pin_group.pv3_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect_high(pin_group.pv3_group);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// connect_low()-------------------------------------
	// call connect_low() when the relay was in disconnect state
	sprintf(func_name, "%s%s\t", func_name, "<connect_low(), was in disconnect state>");

	hw.vi->disconnect(pin_group.pv3_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect_high(pin_group.pv3_group);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// connect_low()-------------------------------------
	// call connect_low() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<connect_low(), was in disconnect state>");

	hw.vi->disconnect(pin_group.pv3_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect_high(pin_group.pv3_group);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// disconnect()-------------------------------------
	// call disconnect() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in connect state>");

	hw.vi->connect_high(pin_group.pv3_group);
	hw.vi->connect_low(pin_group.pv3_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disconnect(pin_group.pv3_group);	// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// disconnect()-------------------------------------
	// call disconnect() when the relay was in disconnect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in disconnect st>");

	hw.vi->disconnect(pin_group.pv3_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disconnect(pin_group.pv3_group);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_voltage()-------------------------------------
	// with meas mode change from measure_current() to measure_voltage(), and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), was in measure_current(), 1samp>");

	msDouble v_val_1(pin_group.pv3_group, 1);

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

	hw.vi->measure_current(pin_group.pv3_group, v_val_1, 100e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.pv3_group, v_val_1, 100e-6);		// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_voltage()-------------------------------------
	// with meas mode change from measure_current() to measure_voltage(), and 1000 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), was in measure_current(), 1000samp>");

	msDouble v_val_1000(pin_group.pv3_group, 1000);

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

	hw.vi->measure_current(pin_group.pv3_group, v_val_1000, 100e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.pv3_group, v_val_1000, 100e-6);		// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_voltage()-------------------------------------
	// with meas_range change from minimal to maximal value, and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), meas_range min->max, 1samp>");

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

	hw.vi->measure_voltage(pin_group.pv3_group, v_val_1, 100e-6, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.pv3_group, v_val_1, 100e-6, 100);		// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_voltage()-------------------------------------
	// with meas_range change from minimal to maximal value, and 1000 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), meas_range min->max, 1000samp>");

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

	hw.vi->measure_current(pin_group.pv3_group, v_val_1000, 100e-6, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.pv3_group, v_val_1000, 100e-6, 100);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_current()-------------------------------------
	// with meas mode change from measure_voltage() to measure_current(), and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), was in measure_voltage(), 1samp>");

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

	hw.vi->measure_voltage(pin_group.pv3_group, v_val_1, 100e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.pv3_group, v_val_1, 100e-6);		// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_current()-------------------------------------
	// with meas mode change from measure_voltage() to measure_current(), and 1000 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), was in <measure_voltage(), 1000samp>");

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

	hw.vi->measure_voltage(pin_group.pv3_group, v_val_1000, 100e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.pv3_group, v_val_1000, 100e-6);		// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_current()-------------------------------------
	// with meas_range change from minimal to maximal value, and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), meas_range min->max, 1samp>");

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

	hw.vi->measure_current(pin_group.pv3_group, v_val_1, 100e-6, 100e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.pv3_group, v_val_1, 100e-6, 100);		// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_current()-------------------------------------
	// with meas_range change from minimal to maximal value, and 1000 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), meas_range min->max, 1000samp>");

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

	hw.vi->measure_current(pin_group.pv3_group, v_val_1000, 100e-6, 100e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.pv3_group, v_val_1000, 100e-6, 100);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// setup_gate()-------------------------------------
	// with voltage_range change from a minimal value to maxvalue
	// the voltage, voltage range, current, current_range are varying values
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate()>");

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);

	hw.vi->setup_gate(pin_group.pv3_group, 0.1, 1, 1e-3, 300e-3, 1e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.pv3_group, 50, 100, 50, 100, 100e-6);
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// is_instrument_ready(int pin_or_pin_group, double timeout, msBool& status); ---------
	sprintf(func_name, "%s%s\t", func_name, "<is_instrument_ready()>");

	msBool is_instr_ready_status_1(pin_group.pv3_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->is_instrument_ready(pin_group.pv3_group, 0.1, is_instr_ready_status_1);	// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// gate_on(int pin_or_pin_group); ---------
	sprintf(func_name, "%s%s\t", func_name, "<gate_on()>");

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);
	UF.Timer.Delay(0.01);

	hw.vi->setup_gate(pin_group.pv3_group, 5, 10, 2e-3, 10e-3, 100e-6);
	UF.Timer.Delay(0.01);
	hw.vi->is_instrument_ready(pin_group.pv3_group, 0.1, is_instr_ready_status_1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->gate_on(pin_group.pv3_group);	// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;

	hw.vi->gate_off(pin_group.pv3_group);
//-------------------------------------
	UF.Timer.Delay(0.0001);

// gate_off(int pin_or_pin_group); ---------
	sprintf(func_name, "%s%s\t", func_name, "<gate_off()>");

	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);
	UF.Timer.Delay(0.1);

	hw.vi->setup_gate(pin_group.pv3_group, 5, 10, 2e-3, 10e-3, 100e-6);
	hw.vi->is_instrument_ready(pin_group.pv3_group, 0.1, is_instr_ready_status_1);
	hw.vi->gate_on(pin_group.pv3_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->gate_off(pin_group.pv3_group);	// 
	time_pv3[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


	hw.PV3->initialize(alias.PVI100_5);
	hw.PV3->initialize(alias.PVI100_6);
	//hw.PV3->initialize(alias.PVI100_7);
	//hw.PV3->initialize(alias.PVI100_8);



	memset(s, 0, sizeof(s));

	sprintf(s, "pv3_%dsite_case", active_sites_count);

	dump_data_to_file(s, func_name, time_pv3, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		if(site1_status)
			simpleDatalog(time_pv3[api_count], POWER_UNIT, api_count + 1, 1);
		if(site2_status)
			simpleDatalog(time_pv3[api_count], POWER_UNIT, api_count + 1, 2);
		if(site3_status)
			simpleDatalog(time_pv3[api_count], POWER_UNIT, api_count + 1, 3);
		if(site4_status)
			simpleDatalog(time_pv3[api_count], POWER_UNIT, api_count + 1, 4);
	}

}
}
