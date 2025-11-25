//==============================================================================
// qfvi.cpp (User function)
//
//	void qfvi_user_init(test_function& func)
//	void qfvi(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "qfvi.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

#define NUMBER_OF_TESTS 100
// *************************************************************************

void qfvi_user_init(test_function& func)
{
	qfvi_params *ours;
	ours = (qfvi_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

/*
// ------------------ SEQUENCE of tests --------------------
// configure()
// set_power_region()
// set_power_region_automatic()
// connect() when the relay was in disconnect state
// connect() when the relay was in connect state
// disconnect() when the relay was in disconnect state
// disconnect() when the relay was in connect state
// connect_modulation()
// disconnect_modulation()
// force_i()
// force_v()
// gate_on()
// gate_off()
// is_current_limited()
// is_instrument_ready()
// measure_current() with auto_range, 1 sample
// measure_current() with auto_range, 1000 samples
// measure_current() with meas_range, 1 sample
// measure_current() with meas_range, 1000 samples
// measure_voltage() with auto_range, 1 sample
// measure_voltage() with auto_range, 1000 samples
// measure_voltage() with meas_range, 1sample
// measure_voltage() with meas_range, 1000samples
// set_bandwidth()
// set_cap_load()
// set_dc()
// set_dc() with ranges
// set_dc() msValues
// set_dc() msValues with ranges
// set_fault_response()
// set_gain()
// set_gate_off_mode()
// setup_gate()
// enable_alarm_checking()
// disable_alarm_checking()
// did_alarm_occur()
// did_current_limit_occur()
// did_fault_occur()
// did_voltage_alarm_occur()
// clear_alarm_status()
// clear_alarm_status() with no parameters
*/

void qfvi(test_function& func)
{
	// The two lines below must be the first two in the function.
	qfvi_params *ours;
	ours = (qfvi_params *)func.params;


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
	double time_qfvi[NUMBER_OF_TESTS];								// performance time of function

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
	memset(time_qfvi, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

	hw.QFVI->initialize(alias.QFVI_13);
	//hw.QFVI->initialize(alias.QFVI_14);

// configure()-------------------------------------
	// calls configure()
	sprintf(func_name, "%s\t", "<configure()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->configure(pin_group.qfvi_all, 35, 2.5); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;

	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
//-------------------------------------

// set_power_region()----------------------------------
	// calls set_power_region()
	sprintf(func_name, "%s%s\t", func_name, "<set_power_region()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_power_region(pin_group.qfvi_all, -25, 25); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_power_region_automatic()----------------------------------
	// calls set_power_region_automatic()
	sprintf(func_name, "%s%s\t", func_name, "<set_power_region_automatic()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_power_region_automatic(pin_group.qfvi_all); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// connect()-------------------------------------
	// calls connect() when the relay was in disconnect state
	sprintf(func_name, "%s%s\t", func_name, "<connect(), was in disconnect state>");

	hw.vi->disconnect(pin_group.qfvi_all);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect(pin_group.qfvi_all);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// connect()-------------------------------------
	// calls connect() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<connect(), was in connect state>");

	hw.vi->connect(pin_group.qfvi_all);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect(pin_group.qfvi_all); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------
	
// disconnect()-------------------------------------
	// calls disconnect() when the relay was in disconnect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in disconnect st>");

	hw.vi->disconnect(pin_group.qfvi_all);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disconnect(pin_group.qfvi_all);	
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-----------------------------------------

// disconnect()-------------------------------------
	// calls disconnect() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in connect state>");

	hw.vi->connect(pin_group.qfvi_all);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disconnect(pin_group.qfvi_all);	
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-----------------------------------------

// connect_modulation()-------------------------------------
	// calls connect_modulation()
	sprintf(func_name, "%s%s\t", func_name, "<connect_modulation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect_modulation(pin_group.qfvi_all);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// disconnect_modulation()-------------------------------------
	// calls disconnect_modulation()
	sprintf(func_name, "%s%s\t", func_name, "<disconnect_modulation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disconnect_modulation(pin_group.qfvi_all);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// force_i()-------------------------------------
	// calls force_i()
	sprintf(func_name, "%s%s\t", func_name, "<force_i()>");
	msDouble current(pin_group.qfvi_all);
	msDouble vclamp_lo(pin_group.qfvi_all);
	msDouble vclamp_hi(pin_group.qfvi_all);
	current.set_value(15e-3);
	vclamp_lo.set_value(-15);
	vclamp_hi.set_value(15);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->force_i(pin_group.qfvi_all, current, 50-3, vclamp_lo, vclamp_hi);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// force_v()-------------------------------------
	// calls force_v()
	sprintf(func_name, "%s%s\t", func_name, "<force_v()>");
	msDouble voltage(pin_group.qfvi_all);
	msDouble iclamp_lo(pin_group.qfvi_all);
	msDouble iclamp_hi(pin_group.qfvi_all);
	voltage.set_value(15);
	iclamp_lo.set_value(-10e-3);
	iclamp_hi.set_value(10e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->force_v(pin_group.qfvi_all, voltage, 60, iclamp_lo, iclamp_hi);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// gate_on()-----------------------------------
	// calls gate_on()
	sprintf(func_name, "%s%s\t", func_name, "<gate_on()>");

	hw.vi->setup_gate(pin_group.qfvi_all, 5, 5, 2e-3, 2e-3, 0.001);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->gate_on(pin_group.qfvi_all);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;

	hw.vi->gate_off(pin_group.qfvi_all);
//-------------------------------------

// gate_off()----------------------------------
	// calls gate_off()
	sprintf(func_name, "%s%s\t", func_name, "<gate_off()>");

	hw.vi->setup_gate(pin_group.qfvi_all, 5, 10, 2e-3, 2e-3, 0.001);

	hw.vi->gate_on(pin_group.qfvi_all);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->gate_off(pin_group.qfvi_all); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// is_current_limited()----------------------------------
	// calls is_current_limited()
	sprintf(func_name, "%s%s\t", func_name, "<is_current_limited()>");
	msBool current_limited_status(pin_group.qfvi_all);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->is_current_limited(pin_group.qfvi_all, current_limited_status); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// is_instrument_ready()---------------------------------
	// calls is_instrument_ready()
	sprintf(func_name, "%s%s\t", func_name, "<is_instrument_ready()>");
	msBool instrument_status(pin_group.qfvi_all);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->is_instrument_ready(pin_group.qfvi_all, 0.1, instrument_status); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// measure_current()---------------------------------
	// calls measure_current()
	sprintf(func_name, "%s%s\t", func_name, "<measure_current() auto-range, 1sample>");
	msDouble i_val_1(pin_group.qfvi_all, 1);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.qfvi_all, i_val_1, 2e-3); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// measure_current()---------------------------------
	// calls measure_current()
	sprintf(func_name, "%s%s\t", func_name, "<measure_current() auto-range 1000samples>");
	msDouble i_val_2(pin_group.qfvi_all, 1000);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.qfvi_all, i_val_2, 2e-3); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// measure_current()---------------------------------
	// calls measure_current() with meas_range
	sprintf(func_name, "%s%s\t", func_name, "<measure_current() meas_range 1sample>");
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.qfvi_all, i_val_1, 2e-3, 200e-3); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// measure_current()---------------------------------
	// calls measure_current() with meas_range
	sprintf(func_name, "%s%s\t", func_name, "<measure_current() meas_range 1000samples>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.qfvi_all, i_val_2, 2e-3, 200e-3); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// measure_voltage()---------------------------------
	// calls measure_voltage()
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage() auto-range 1sample>");
	msDouble v_val_1(pin_group.qfvi_all, 1);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.qfvi_all, v_val_1, 100e-6); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// measure_voltage()---------------------------------
	// calls measure_voltage()
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), auto-range 1000samples>");
	msDouble v_val_2(pin_group.qfvi_all, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.qfvi_all, v_val_2, 100e-6);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// measure_voltage()---------------------------------
	// calls measure_voltage() with meas_range
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), with meas_range 1sample>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.qfvi_all, v_val_1, 100e-6, 5); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// measure_voltage()---------------------------------
	// calls measure_voltage() with meas_range
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), with meas_range 1000samples>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.qfvi_all, v_val_2, 100e-6, 5); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_bandwidth()---------------------------------
	// calls set_bandwidth()
	sprintf(func_name, "%s%s\t", func_name, "<set_bandwidth()>");
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_bandwidth(pin_group.qfvi_all, 7e3); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_cap_load()----------------------------------
	// calls set_cap_load()
	sprintf(func_name, "%s%s\t", func_name, "<set_cap_load()>");
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_cap_load(pin_group.qfvi_all, 10e-9); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_dc()----------------------------------
	// calls set_dc()
	sprintf(func_name, "%s%s\t", func_name, "<set_dc()>");
	hw.QFVI->initialize(alias.QFVI_13);
	//hw.QFVI->initialize(alias.QFVI_14);

	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.qfvi_all, 38, 2e-3); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_dc()----------------------------------
	// calls set_dc() with ranges
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), with ranges>");
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.qfvi_all, 38, 60, 2e-3, 5e-3); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_dc()----------------------------------
	// calls set_dc() msValues
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), msValues>");
	voltage.set_value(38);
	current.set_value(2e-3);
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.qfvi_all, voltage, current); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_dc()----------------------------------
	// calls set_dc() msValues with ranges
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), msValues with ranges>");
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.qfvi_all, voltage, 60, current, 5e-3); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_fault_response()----------------------------------
	// calls set_fault_response()
	sprintf(func_name, "%s%s\t", func_name, "<set_fault_response()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_fault_response(pin_group.qfvi_all, VI_FAULT_RESPONSE_OPEN_RELAYS); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_gain()----------------------------------
	// calls set_gain()
	sprintf(func_name, "%s%s\t", func_name, "<set_gain()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_gain(pin_group.qfvi_all, 0); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_gate_off_mode()----------------------------------
	// calls set_gate_off_mode()
	sprintf(func_name, "%s%s\t", func_name, "<set_gate_off_mode()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_gate_off_mode(pin_group.qfvi_all, VI_GATE_OFF_HIGH_Z); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// setup_gate()----------------------------------
	// calls setup_gate()
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate()>");
	hw.QFVI->initialize(alias.QFVI_13);
	//hw.QFVI->initialize(alias.QFVI_14);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.qfvi_all, 15, 60, 2e-3, 5e-3, 0.001); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// enable_alarm_checking()-------------------------------------
	// calls disable_alarm_checking()
	sprintf(func_name, "%s%s\t", func_name, "<enable_alarm_checking()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->enable_alarm_checking();
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// disable_alarm_checking()-------------------------------------
	// calls disable_alarm_checking()
	sprintf(func_name, "%s%s\t", func_name, "<disable_alarm_checking()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disable_alarm_checking();
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// did_alarm_occur()-------------------------------------
	// calls did_alarm_occur()
	sprintf(func_name, "%s%s\t", func_name, "<did_alarm_occur()>");
	msBool status(pin_group.qfvi_all);

	hw.vi->enable_alarm_checking();

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->did_alarm_occur(pin_group.qfvi_all, status);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// did_current_limit_occur()-------------------------------------
	// calls did_current_limit_occur()
	sprintf(func_name, "%s%s\t", func_name, "<did_current_limit_occur()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->did_current_limit_occur(pin_group.qfvi_all, status);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// did_fault_occur()-------------------------------------
	// calls did_fault_occur()
	sprintf(func_name, "%s%s\t", func_name, "<did_fault_occur()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->did_fault_occur(pin_group.qfvi_all, status);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// did_voltage_alarm_occur()-------------------------------------
	// calls did_voltage_alarm_occur()
	sprintf(func_name, "%s%s\t", func_name, "<did_voltage_alarm_occur()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->did_voltage_alarm_occur(pin_group.qfvi_all, status);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// clear_alarm_status()-------------------------------------
	// calls clear_alarm_status()
	sprintf(func_name, "%s%s\t", func_name, "<clear_alarm_status()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->clear_alarm_status(pin_group.qfvi_all);
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// clear_alarm_status()-------------------------------------
	// calls clear_alarm_status() with no parameters
	sprintf(func_name, "%s%s\t", func_name, "<clear_alarm_status(), with no parameters>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->clear_alarm_status(); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------


	hw.QFVI->initialize(alias.QFVI_13);
	//hw.QFVI->initialize(alias.QFVI_14);

	memset(s, 0, sizeof(s));
	sprintf(s, "qfvi_%dsite_case", active_sites_count);	
	dump_data_to_file(s, func_name, time_qfvi, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		time_qfvi[api_count] /= 1000;
		if(site1_status)
			simpleDatalog(time_qfvi[api_count], POWER_MILLI, api_count + 1, 1);
		//if(site2_status)
		//	simpleDatalog(time_qfvi[api_count], POWER_MILLI, api_count + 1, 2);
		//if(site3_status)
		//	simpleDatalog(time_qfvi[api_count], POWER_MILLI, api_count + 1, 3);
		//if(site4_status)
		//	simpleDatalog(time_qfvi[api_count], POWER_MILLI, api_count + 1, 4);
	}

}

}