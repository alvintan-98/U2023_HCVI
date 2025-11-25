//==============================================================================
// dvi2k.cpp (User function)
//
//	void dvi2k_user_init(test_function& func)
//	void dvi2k(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "dvi2k.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

#define NUMBER_OF_TESTS 100
// *************************************************************************

void dvi2k_user_init(test_function& func)
{
	dvi2k_params *ours;
	ours = (dvi2k_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

/*
// ------------------ SEQUENCE of tests --------------------
// connect() when the relay was in disconnect state
// connect() when the relay was in connect state
// disconnect() when the relay was in connect state
// disconnect() when the relay was in disconnect state
// set_dc() with votage change from a minimal value to a midvalue and auto range, the current is a nonvarying midvalue
// set_dc() with votage change from a minimal value to maximal value and auto range, the current is a some nonvarying midvalue
// set_dc() with current change from some minimal value to a midvalue and auto range, the voltage is a nonvarying value
// set_dc() with current change from a minimal value to maximal value and auto range, the voltage is a nonvarying value
// set_dc() with voltage_range change from a minimal value to a midvalue, the current and current_range are nonvarying values
// set_dc() with voltage_range change from a minimal value to maximal value, the current and current_range are nonvarying values
// set_dc() with current_range change from a minimal value to a midvalue, the voltage and voltage_range are nonvarying values
// set_dc() with current_range change from a minimal value to maximal value, the voltage and voltage_range are nonvarying values
// set_dc() msValues
// set_dc() msValues with ranges
// measure_voltage() without meas_range, and 1 measured sample
// measure_voltage() without meas_range, and 1000 measured samples
// measure_voltage() with meas_range, and 1 measured sample
// measure_voltage() with meas_range, and 1000 measured samples
// measure_current() without meas_range, and 1 measured sample
// measure_current() without meas_range, and 1000 measured samples
// measure_current() with meas_range change, and 1 measured sample
// measure_current() with meas_range change, and 1000 measured samples
// measure_diff_voltage() with meas_range change, and 1 measured sample
// measure_diff_voltage() with meas_range change, and 1000 measured sample
// setup_gate() with voltage_range change from a minimal value to a midvalue, the current and current_range are nonvarying values
// setup_gate() with voltage_range change from a minimal value to maximal value, the current and current_range are nonvarying values
// setup_gate() with current_range change from a minimal value to a midvalue, the voltage and voltage_range are nonvarying values
// setup_gate() with current_range change from a minimal value to maximal value, the voltage and voltage_range are nonvarying values
// setup_gate() with pulse_width change
// setup_gate() with load change
// is_instrument_ready()
// gate_on()
// gate_off()
*/

void dvi2k(test_function& func)
{
	// The two lines below must be the first two in the function.
	dvi2k_params *ours;
	ours = (dvi2k_params *)func.params;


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
	double time_dvi2k[NUMBER_OF_TESTS];								// performance time of function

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


	if(ours->alarm_checking)
		hw.vi->enable_alarm_checking();
	else
		hw.vi->disable_alarm_checking();


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_dvi2k, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

	hw.DVI->initialize(alias.DVI_9);
	hw.DVI->initialize(alias.DVI_10);
	hw.DVI->initialize(alias.DVI_11);
	hw.DVI->initialize(alias.DVI_12);


// connect()-------------------------------------
	// call connect() when the relay was in disconnect state
	sprintf(func_name, "%s\t", "<connect(), was in disconnect state>");
	hw.vi->disconnect(pin_group.dvi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect(pin_group.dvi_group);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// connect()-------------------------------------
	// call connect() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<connect(), was in connect state>");

	hw.vi->connect(pin_group.dvi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect(pin_group.dvi_group);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// disconnect()-------------------------------------
	// calling disconnect() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in connect state>");

	hw.vi->connect(pin_group.dvi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disconnect(pin_group.dvi_group);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-----------------------------------------



// disconnect()-------------------------------------
	// calls disconnect() when the relay was in disconnect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in disconnect st>");

	hw.vi->disconnect(pin_group.dvi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disconnect(pin_group.dvi_group);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-----------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double current);
	// with votage change from a minimal value to a midvalue and auto range
	// the current is a nonvarying midvalue
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), v min->midval>");

	hw.DVI->initialize(alias.DVI_9);
	hw.DVI->initialize(alias.DVI_10);
	hw.DVI->initialize(alias.DVI_11);
	hw.DVI->initialize(alias.DVI_12);

	hw.vi->set_dc(pin_group.dvi_group, 0.1, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.dvi_group, 5, 2e-3);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double current);
	// with votage change from a minimal value to maximal value and auto range
	// the current is a some nonvarying midvalue
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), v min->maxval>");

	hw.vi->set_dc(pin_group.dvi_group, 0.1, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.dvi_group, 50, 2e-3);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double current);
	// with current change from some minimal value to a midvalue and auto range
	// the voltage is a nonvarying value
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), i min->midval>");

//	hw.vi->set_dc(pin_group.dvi_group, 5, 20e-6);	// 
	hw.vi->set_dc(pin_group.dvi_group, 5, 2e-6);	// 

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.dvi_group, 5, 2e-3);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double current);
	// with current change from a minimal value to maximal value and auto range
	// the voltage is a nonvarying value
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), i min->maxval>");

//	hw.vi->set_dc(pin_group.dvi_group, 5, 20e-6);	// 
	hw.vi->set_dc(pin_group.dvi_group, 5, 2e-6);	// 

	tm = UF.Timer.GetTimeMarker(0.0);
//	hw.vi->set_dc(pin_group.dvi_group, 5, 200e-3);
	hw.vi->set_dc(pin_group.dvi_group, 5, 2.0);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
	hw.vi->set_dc(pin_group.dvi_group, 5, 2e-6);	// 
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range);
	// with voltage_range change from a minimal value to a midvalue
	// the current and current_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), v_range min->midval>");

	hw.vi->set_dc(pin_group.dvi_group, 0.1, 1, 2e-3, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.dvi_group, 0.1, 5, 2e-3, 2e-3);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range);
	// with voltage_range change from a minimal value to maximal value
	// the current and current_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), v_range min->maxval>");

	hw.vi->set_dc(pin_group.dvi_group, 0.1, 1, 2e-3, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.dvi_group, 0.1, 50, 2e-3, 2e-3);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range);
	// with current_range change from a minimal value to a midvalue
	// the voltage and voltage_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), i_range min->midval>");

//	hw.vi->set_dc(pin_group.dvi_group, 5, 5, 20e-6, 20e-6);
	hw.vi->set_dc(pin_group.dvi_group, 5, 5, 1e-6, 2e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.dvi_group, 5, 5, 20e-6, 2e-3);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range);
	// with current_range change from a minimal value to maximal value
	// the voltage and voltage_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), i_range min->maxval>");

//	hw.vi->set_dc(pin_group.dvi_group, 5, 5, 20e-6, 20e-6);
	hw.vi->set_dc(pin_group.dvi_group, 5, 5, 1e-6, 2e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.dvi_group, 5, 5, 20e-6, 2.0);	
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
	hw.vi->set_dc(pin_group.dvi_group, 5, 5, 1e-6, 2e-6);
//-------------------------------------


// set_dc() msValues
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), msValues>");
	msDouble voltage(pin_group.dvi_group);
	msDouble current(pin_group.dvi_group);
	
	voltage.set_value(10.0);
	current.set_value(2e-3);
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.dvi_group, voltage, current); 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// set_dc() msValues with ranges
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), msValues with ranges>");
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.dvi_group, voltage, 20, current, 5e-3); 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// measure_voltage(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// without meas_range, and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage() without meas_range, 1 samp>");

	msDouble v_val_1(pin.dvi2k_sense, 1);

	hw.DVI->initialize(alias.DVI_9);
	hw.DVI->initialize(alias.DVI_10);
	hw.DVI->initialize(alias.DVI_11);
	hw.DVI->initialize(alias.DVI_12);

	hw.vi->set_dc(pin_group.dvi_group, 5, 20, 2e-3, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);

	hw.vi->measure_voltage(pin.dvi2k_sense, v_val_1, 100e-6);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_voltage(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// without meas_range, and 1000 measured samples
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage() without meas_range, 1000 samp>");

	msDouble v_val_1_2(pin.dvi2k_sense, 1000);

	hw.vi->set_dc(pin_group.dvi_group, 5, 20, 2e-3, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin.dvi2k_sense, v_val_1_2, 100e-6);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_voltage(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas_range, and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage() with meas_range, 1 samp>");

	msDouble v_val_1_3(pin.dvi2k_sense, 1);

	hw.vi->set_dc(pin_group.dvi_group, 5, 20, 2e-3, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin.dvi2k_sense, v_val_1_3, 100e-6, 5);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------




// measure_voltage(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas_range, and 1000 measured samples
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage() with meas_range, 1000 samp>");

	msDouble v_val_1_4(pin.dvi2k_sense, 1000);

	hw.vi->set_dc(pin_group.dvi_group, 5, 20, 2e-3, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin.dvi2k_sense, v_val_1_4, 100e-6, 5);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_current(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	//without meas_range, and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_current() without meas_range, 1 samp>");

	msDouble i_val_1(pin.dvi2k_sense, 1);

	hw.vi->set_dc(pin_group.dvi_group, 5, 10, 200e-6, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin.dvi2k_sense, i_val_1, 100e-6);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_current(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	//without meas_range, and 1000 measured samples
	sprintf(func_name, "%s%s\t", func_name, "<measure_current() without meas_range, 1000 samp>");
	
	msDouble i_val_1_2(pin.dvi2k_sense, 1000);

	hw.vi->set_dc(pin_group.dvi_group, 5, 10, 200e-6, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin.dvi2k_sense, i_val_1_2, 100e-6);		// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_current(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	//with meas_range, and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_current() with meas_range, 1 samp>");

	msDouble i_val_1_3(pin.dvi2k_sense, 1);

	hw.vi->set_dc(pin_group.dvi_group, 5, 10, 200e-6, 200e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin.dvi2k_sense, i_val_1_3, 100e-6, 200e-3);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_current(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	//with meas_range, and 1000 measured samples
	sprintf(func_name, "%s%s\t", func_name, "<measure_current() with meas_range, 1000 samp>");
	
	msDouble i_val_1_4(pin.dvi2k_sense, 1000);

	hw.vi->set_dc(pin_group.dvi_group, 5, 10, 200e-6, 200e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin.dvi2k_sense, i_val_1_4, 100e-6, 200e-3);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------




// measure_diff_voltage(int pin1_or_pin_group1, int pin2_or_pin_group2, msDouble& results, double meas_range, double holdoff);
	// with meas_range change, and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_diff_voltage(), meas_range min->max, 1samp>");
//	hw.DVI->initialize(alias.DVI_13);
//	hw.DVI->initialize(alias.DVI_21);
	msDouble diff_v1(pin.dvi2k_sense, 1);
	hw.vi->set_dc(pin_group.dvi_group, 5, 10, 200e-3, 200e-3);
//	hw.vi->measure_diff_voltage(pin.dvi2k_sense, pin.dvi2k_ch1_sense, diff_v1, 1, 100e-6);	// one site call

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_diff_voltage(pin.dvi2k_sense, pin.dvi2k_ch1_sense, diff_v1, 10, 100e-6);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//////-------------------------------------



// measure_diff_voltage(int pin1_or_pin_group1, int pin2_or_pin_group2, msDouble& results, double meas_range, double holdoff);
	// with meas_range change, and 1000 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_diff_voltage(), meas_range min->max, 1000samp>");
//	hw.DVI->initialize(alias.DVI_13);
//	hw.DVI->initialize(alias.DVI_21);
	msDouble diff_v2(pin.dvi2k_sense, 1000);
	hw.vi->set_dc(pin_group.dvi_group, 5, 10, 200e-3, 200e-3);
//	hw.vi->measure_diff_voltage(pin.dvi2k_sense, pin.dvi2k_ch1_sense, diff_v2, 1, 100e-6);	// one site call

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_diff_voltage(pin.dvi2k_sense, pin.dvi2k_ch1_sense, diff_v2, 10, 100e-6);
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//////-------------------------------------



// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	// with voltage_range change from a minimal value to a midvalue
	// the current and current_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate() voltage_range min->midval>");

	hw.DVI->initialize(alias.DVI_9);
	hw.DVI->initialize(alias.DVI_10);
	hw.DVI->initialize(alias.DVI_11);
	hw.DVI->initialize(alias.DVI_12);

	hw.vi->setup_gate(pin_group.dvi_group, 1, 1, 2e-3, 2e-3, 0.001, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.dvi_group, 1, 5, 2e-3, 2e-3, 0.001, 1000);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	// with voltage_range change from a minimal value to maximal value
	// the current and current_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate() voltage_range min->maxval>");

	hw.vi->setup_gate(pin_group.dvi_group, 0.1, 1, 2e-3, 2e-3, 0.001, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.dvi_group, 0.1, 50, 2e-3, 2e-3, 0.001, 1000);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	// with current_range change from a minimal value to a midvalue
	// the voltage and voltage_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate() current_range min->midval>");

	hw.DVI->initialize(alias.DVI_9);
	hw.DVI->initialize(alias.DVI_10);
	hw.DVI->initialize(alias.DVI_11);
	hw.DVI->initialize(alias.DVI_12);

	hw.vi->setup_gate(pin_group.dvi_group, 5, 5, 20e-6, 20e-6, 0.001, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.dvi_group, 5, 5, 20e-6, 2e-3, 0.001, 1000);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	// with current_range change from a minimal value to maximal value
	// the voltage and voltage_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate() current_range min->maxval>");

	hw.vi->setup_gate(pin_group.dvi_group, 5, 5, 20e-6, 20e-6, 0.001, 1000);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.dvi_group, 5, 5, 20e-6, 200e-3, 0.001, 1000);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------




// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	//with pulse_width change
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate(), pulse_width change>");
	
	hw.vi->setup_gate(pin_group.dvi_group, 5, 10, 2e-3, 20e-3, 0.001, 1000);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.dvi_group, 5, 10, 2e-3, 20e-3, 1, 1000);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	// with load change
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate(), load change>");
	
	hw.vi->setup_gate(pin_group.dvi_group, 5, 10, 2e-3, 20e-3, 0.001, 100);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.dvi_group, 5, 10, 2e-3, 20e-3, 0.001, 1000);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// is_instrument_ready(int pin_or_pin_group, double timeout, msBool& status); ---------
	sprintf(func_name, "%s%s\t", func_name, "<is_instrument_ready()>");
	
	msBool is_instr_ready_status_1(pin_group.dvi_group);
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->is_instrument_ready(pin_group.dvi_group, 0.1, is_instr_ready_status_1);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// gate_on(int pin_or_pin_group); ---------
	sprintf(func_name, "%s%s\t", func_name, "<gate_on()>");

	hw.DVI->initialize(alias.DVI_9);
	hw.DVI->initialize(alias.DVI_10);
	hw.DVI->initialize(alias.DVI_11);
	hw.DVI->initialize(alias.DVI_12);

	hw.vi->setup_gate(pin_group.dvi_group, 5, 5, 2e-3, 2e-3, 0.001);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->gate_on(pin_group.dvi_group);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;

	hw.vi->gate_off(pin_group.dvi_group);
//-------------------------------------



// gate_off(int pin_or_pin_group); ---------
	sprintf(func_name, "%s%s\t", func_name, "<gate_off()>");

	hw.vi->setup_gate(pin_group.dvi_group, 5, 10, 2e-3, 20e-3, 0.001, 1000);

	hw.vi->gate_on(pin_group.dvi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->gate_off(pin_group.dvi_group);	// 
	time_dvi2k[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


	memset(s, 0, sizeof(s));

	if(ours->alarm_checking)
		sprintf(s, "dvi2k_%dsite_case_alarm_checking_enabled", active_sites_count);
	else
		sprintf(s, "dvi2k_%dsite_case", active_sites_count);
	

	dump_data_to_file(s, func_name, time_dvi2k, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		if(site1_status)
			simpleDatalog(time_dvi2k[api_count], POWER_UNIT, api_count + 1, 1);
		if(site2_status)
			simpleDatalog(time_dvi2k[api_count], POWER_UNIT, api_count + 1, 2);
		if(site3_status)
			simpleDatalog(time_dvi2k[api_count], POWER_UNIT, api_count + 1, 3);
		if(site4_status)
			simpleDatalog(time_dvi2k[api_count], POWER_UNIT, api_count + 1, 4);
	}

}

}
