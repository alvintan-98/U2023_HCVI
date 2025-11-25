//==============================================================================
// oal.cpp (User function)
//
//	void oal_user_init(test_function& func)
//	void oal(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "oal.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

#define NUMBER_OF_TESTS 100


void oal_user_init(test_function& func)
{
	oal_params *ours;
	ours = (oal_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

// ------------------ SEQUENCE of tests --------------------
// setup_swing_test()
// setup_output_drive_test()
// setup_slew_rate_test()
// setup_gain_bandwidth_test()
// measure_vio()
// measure_input_bias()
// measure_avd()
// measure_svr()
// measure_cmr()
// setup_compensation()
// set_compensation()
// disconnect() whith the relay was in disconnected state
// disconnect() whith the relay was in connected state
// connect() with the relay was in disconnected state
// connect() with the relay was in connected state
// disconnect_load()
// connect_load()
// get_effective_load()
// force()
// measure_current()
// measure_voltage()
// measure_diff_voltage()
// set_input_bias()


void oal(test_function& func)
{
	// The two lines below must be the first two in the function.
	oal_params *ours;
	ours = (oal_params *)func.params;

	TimeMarker_t tm;
	int sites_count = 0;											// number of sites
	int active_sites_count = 0;
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	char s[1024];
	int num_of_iterations = ours->num_of_runs;
	char func_name[4096];
	double time_oal[NUMBER_OF_TESTS];								// performance time of function

	UF.Site.GetSiteCount(sites_count);

	for(int i_site = 1; i_site <= sites_count; i_site++)
		if(UF.Site.IsSiteActive(i_site))
			active_sites_count++;

	site1_status = UF.Site.IsSiteActive(1);
	site2_status = UF.Site.IsSiteActive(2);
	site3_status = UF.Site.IsSiteActive(3);
	site4_status = UF.Site.IsSiteActive(4);



for(int i = 0; i < num_of_iterations; i++)
{
	int TestNum = 0;
	memset(time_oal, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

	hw.OAL->initialize(alias.OAL_8);
	hw.OAL->initialize(alias.OAL_12);
	hw.OAL->initialize(alias.OAL_14);
	hw.OAL->initialize(alias.OAL_16);
	UF.Timer.Delay(0.0001);


// setup_swing_test()-------------------------------
	// call setup_swing_test()
	sprintf(func_name, "%s\t", "<setup_swing_test()>");

	msDouble vforce(pin.oal_dut_pos_out);
	msDouble load(pin.oal_dut_pos_out);
	vforce = 10.0;
	load = 0;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->setup_swing_test(pin.oal_dut_pos_out, vforce, load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// setup_output_drive_test()-------------------------------
	// call setup_output_drive_test()
	sprintf(func_name, "%s%s\t", func_name, "<setup_output_drive_test()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->setup_output_drive_test(pin.oal_dut_pos_out, vforce, load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// setup_slew_rate_test()-------------------------------
	// call setup_slew_rate_test()
	sprintf(func_name, "%s%s\t", func_name, "<setup_slew_rate_test()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->setup_slew_rate_test(pin.oal_dut_pos_out, vforce, load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// setup_gain_bandwidth_test()-------------------------------
	// call setup_gain_bandwidth_test()
	sprintf(func_name, "%s%s\t", func_name, "<setup_gain_bandwidth_test()>");

	msDouble pole(pin.oal_dut_pos_out);
	msDouble zero(pin.oal_dut_pos_out);
	msDouble v_force(pin.oal_dut_pos_out);
	pole = 0.5;
	zero = 0.5;
	v_force = 1.5;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->setup_gain_bandwidth_test(pin.oal_dut_pos_out, pole, zero, v_force);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_vio()-------------------------------
	// call measure_vio()
	sprintf(func_name, "%s%s\t", func_name, "<measure_vio(), 1sample>");

	msDouble ia_range(pin.oal_dut_pos_out);
	msDouble v_meas(pin.oal_dut_pos_out, 1);

	pole = 0.5;
	zero = 0.5;
	ia_range = 0.05;//32000;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_vio(pin.oal_dut_pos_out, pole, zero, CLOSED_LOOP, OPEN_INPUT, ia_range, 0*50e-2, v_meas);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_vio()-------------------------------
	// call measure_vio()
	sprintf(func_name, "%s%s\t", func_name, "<measure_vio(), 1000samples>");

	msDouble v_meas_2(pin.oal_dut_pos_out, 1000);

	ia_range = 0.05;//32000;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_vio(pin.oal_dut_pos_out, pole, zero, CLOSED_LOOP, OPEN_INPUT, ia_range, 0*50e-2, v_meas_2);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_input_bias()-------------------------------
	// call measure_input_bias()
	sprintf(func_name, "%s%s\t", func_name, "<measure_input_bias(), 1sample>");

	msDouble i_meas(pin.oal_dut_pos_out, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_input_bias(pin.oal_dut_pos_out, pole, zero, v_force, NEGATIVE_SELECT, 0*50e-2, i_meas);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_input_bias()-------------------------------
	// call measure_input_bias()
	sprintf(func_name, "%s%s\t", func_name, "<measure_input_bias(), 1000samples>");

	msDouble i_meas_2(pin.oal_dut_pos_out, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_input_bias(pin.oal_dut_pos_out, pole, zero, v_force, NEGATIVE_SELECT, 0*50e-2, i_meas_2);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_avd()-------------------------------
	// call measure_avd()
	sprintf(func_name, "%s%s\t", func_name, "<measure_avd(), 1sample>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_avd(pin.oal_dut_pos_out, pole, zero, v_force, ia_range, 0*50e-2, v_meas, load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_avd()-------------------------------
	// call measure_avd()
	sprintf(func_name, "%s%s\t", func_name, "<measure_avd(), 1000samples>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_avd(pin.oal_dut_pos_out, pole, zero, v_force, ia_range, 0*50e-2, v_meas_2, load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_svr()-------------------------------
	// call measure_svr()
	sprintf(func_name, "%s%s\t", func_name, "<measure_svr(), 1sample>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_svr(pin.oal_dut_pos_out, pole, zero, v_force, ia_range, 0*50e-2, v_meas, load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_svr()-------------------------------
	// call measure_svr()
	sprintf(func_name, "%s%s\t", func_name, "<measure_svr(), 1000samples>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_svr(pin.oal_dut_pos_out, pole, zero, v_force, ia_range, 0*50e-2, v_meas_2, load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_cmr()-------------------------------
	// call measure_cmr()
	sprintf(func_name, "%s%s\t", func_name, "<measure_cmr(), 1sample>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_cmr(pin.oal_dut_pos_out, pole, zero, v_force, ia_range, 0*50e-2, v_meas, load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_cmr()-------------------------------
	// call measure_cmr()
	sprintf(func_name, "%s%s\t", func_name, "<measure_cmr(), 1000samples>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_cmr(pin.oal_dut_pos_out, pole, zero, v_force, ia_range, 0*50e-2, v_meas_2, load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// setup_compensation()-------------------------------
	// call setup_compensation()
	sprintf(func_name, "%s%s\t", func_name, "<setup_compensation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->setup_compensation(pin.oal_dut_pos_out, pole, zero, v_force);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_compensation()-------------------------------
	// call set_compensation()
	sprintf(func_name, "%s%s\t", func_name, "<set_compensation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->set_compensation(pin.oal_dut_pos_out, pole, zero);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

/*
// disconnect()-------------------------------------
	// call disconnect() when the relay was in disconnected state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(oal_dut_out), was in connect state>");

	hw.opamp->connect(pin.oal_dut_out);
	UF.Timer.Delay(0.001);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->disconnect(pin.oal_dut_out);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// disconnect()-------------------------------------
	// call disconnect() when the relay was in connected state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(oal_dut_out), was in disconnect state>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->disconnect(pin.oal_dut_out);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// connect()-------------------------------------
	// call connect() when the relay was in disconnected state
	sprintf(func_name, "%s%s\t", func_name, "<connect(oal_dut_out), was in disconnect state>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->connect(pin.oal_dut_out);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// connect()-------------------------------------
	// call connect() when the relay was in connected state
	sprintf(func_name, "%s%s\t", func_name, "<connect(oal_dut_out), was in connect state>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->connect(pin.oal_dut_out);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);
*/

// disconnect_load()-------------------------------
	// call disconnect_load()
	sprintf(func_name, "%s%s\t", func_name, "<disconnect_load()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->disconnect_load(pin.oal_ext_load_conn);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// connect_load()-------------------------------
	// call connect_load()
	sprintf(func_name, "%s%s\t", func_name, "<connect_load()>");

	double act_load;
	double des_load = 1000; // 1000Ohm = 1kOhm

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->connect_load(pin.oal_dut_out, act_load, des_load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// get_effective_load()-------------------------------
	// call get_effective_load()
	sprintf(func_name, "%s%s\t", func_name, "<get_effective_load()>");

	msDouble eff_load(pin.oal_dut_out);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->get_effective_load(pin.oal_dut_out, eff_load);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// force()-------------------------------
	// call force()
	sprintf(func_name, "%s%s\t", func_name, "<force()>");

	double voltage = 1.5;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->force(pin.oal_dut_out, voltage);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_current()-------------------------------
	// call measure_current()
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), 1sample>");

	msDouble result_curr(pin.oal_dut_pos_out, 1);
	double range = 10e-6;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_current(pin.oal_dut_pos_out, range, result_curr, 0*50e-2);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_current()-------------------------------
	// call measure_current()
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), 1000samples>");

	msDouble result_curr_2(pin.oal_dut_pos_out, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_current(pin.oal_dut_pos_out, range, result_curr_2, 0*50e-2);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);



// measure_voltage()-------------------------------
	// call measure_voltage()
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), 1sample>");

	msDouble result_volt(pin.oal_dut_out, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_voltage(pin.oal_dut_out, result_volt, 0*50e-2);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_voltage()-------------------------------
	// call measure_voltage()
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), 1000samples>");

	msDouble result_volt_2(pin.oal_dut_out, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_voltage(pin.oal_dut_out, result_volt_2, 0*50e-2);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// measure_diff_voltage()-------------------------------
	// call measure_diff_voltage()
	sprintf(func_name, "%s%s\t", func_name, "<measure_diff_voltage(), 1sample>");

	msDouble result_diff(pin.oal_dut_pos_out, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_diff_voltage(pin.oal_dut_pos_out, range, result_diff, 0*50e-2);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// measure_diff_voltage()-------------------------------
	// call measure_diff_voltage()
	sprintf(func_name, "%s%s\t", func_name, "<measure_diff_voltage(), 1000samples>");

	msDouble result_diff_2(pin.oal_dut_pos_out, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->measure_diff_voltage(pin.oal_dut_pos_out, range, result_diff_2, 0*50e-2);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_input_bias()-------------------------------
	// call set_input_bias()
	sprintf(func_name, "%s%s\t", func_name, "<set_input_bias()>");

	msDouble ia_offset(pin.oal_dut_pos_out);
	ia_offset = 1e-6;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.opamp->set_input_bias(pin.oal_dut_pos_out, range, ia_offset);	//
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);



	memset(s, 0, sizeof(s));
	sprintf(s, "oal_%dsite_case", active_sites_count);

	dump_data_to_file(s, func_name, time_oal, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
		simpleDatalog(time_oal[api_count], POWER_UNIT, api_count + 1, 1);

}


}
