//==============================================================================
// ovi2.cpp (User function)
//
//	void ovi2_user_init(test_function& func)
//	void ovi2(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ovi2.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

#define NUMBER_OF_TESTS 100

// *************************************************************************

void ovi2_user_init(test_function& func)
{
	ovi2_params *ours;
	ours = (ovi2_params *)func.params;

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
// measure_voltage() with meas mode change from measure_current() to measure_voltage(), and 1 measured sample
// measure_voltage() with meas mode change from measure_current() to measure_voltage(), and 1000 measured samples
// measure_voltage() with meas_range change from minimal to maximal value, and 1 measured sample
// measure_voltage() with meas_range change from minimal to maximal value, and 1000 measured sample
// measure_current() with meas mode change from measure_voltage() to measure_current(), 1 measured sample
// measure_current() with meas mode change from measure_voltage() to measure_current(), 1000 measured sample
// measure_current() with meas_range change from minimal to maximal value, and 1 measured sample
// measure_current() with meas_range change from minimal to maximal value, and 1000 measured sample
// setup_gate() with voltage_range change from a minimal value to a midvalue, the current and current_range are nonvarying values
// setup_gate() with voltage_range change from a minimal value to maximal value, the current and current_range are nonvarying values
// setup_gate() with current_range change from a minimal value to a midvalue, the voltage and voltage_range are nonvarying values
// setup_gate() with current_range change from a minimal value to maximal value, the voltage and voltage_range are nonvarying values
// setup_gate() with pulse_width change
// setup_gate() with with load change
// is_instrument_ready()
// gate_on()
// gate_off()
*/



void ovi2(test_function& func)
{
	// The two lines below must be the first two in the function.
	ovi2_params *ours;
	ours = (ovi2_params *)func.params;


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


	if(ours->alarm_checking)
		hw.vi->enable_alarm_checking();
	else
		hw.vi->disable_alarm_checking();


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_ovi2, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);


// connect()-------------------------------------
	// call connect() when the relay was in disconnect state
	sprintf(func_name, "%s\t", "<connect(), was in disconnect state>");

	hw.vi->disconnect(pin_group.ovi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect(pin_group.ovi_group);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// connect()-------------------------------------
	// call connect() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<connect(), was in connect state>");

	hw.vi->connect(pin_group.ovi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->connect(pin_group.ovi_group);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// disconnect()-------------------------------------
	// call disconnect() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in connect state>");

	hw.vi->connect(pin_group.ovi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disconnect(pin_group.ovi_group);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// disconnect()-------------------------------------
	// call disconnect() when the relay was in disconnect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in disconnect st>");

	hw.vi->disconnect(pin_group.ovi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->disconnect(pin_group.ovi_group);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double current);
	// with votage change from a minimal value to a midvalue and auto range
	// the current is a nonvarying midvalue
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), v min->midval>");

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 0.1, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, 5, 2e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double current);
	// with votage change from a minimal value to maximal value and auto range
	// the current is a some nonvarying midvalue
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), v min->maxval>");

	hw.vi->set_dc(pin_group.ovi_group, 0.1, 2e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, 20, 2e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double current);
	// with current change from some minimal value to a midvalue and auto range
	// the voltage is a nonvarying value
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), i min->midval>");

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 5, 3e-6);	// 

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, 5, 300e-6);
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double current);
	// with current change from a minimal value to maximal value and auto range
	// the voltage is a nonvarying value
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), i min->maxval>");

	hw.vi->set_dc(pin_group.ovi_group, 5, 3e-6);	// 

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, 5, 30e-3);
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range);
	// with voltage_range change from a minimal value to a midvalue
	// the current and current_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), v_range min->midval>");

	hw.vi->set_dc(pin_group.ovi_group, 0.1, 1, 300e-6, 300e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, 0.1, 20, 300e-6, 300e-6);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range);
	// with voltage_range change from a minimal value to maximal value
	// the current and current_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), v_range min->maxval>");

	hw.vi->set_dc(pin_group.ovi_group, 0.1, 1, 300e-6, 300e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, 0.1, 20, 300e-6, 300e-6);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range);
	// with current_range change from a minimal value to a midvalue
	// the voltage and voltage_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), i_range min->midval>");

	hw.vi->set_dc(pin_group.ovi_group, 5, 5, 3e-6, 3e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, 5, 5, 3e-6, 300e-6);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// set_dc(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range);
	// with current_range change from a minimal value to maximal value
	// the voltage and voltage_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), i_range min->maxval>");

	hw.vi->set_dc(pin_group.ovi_group, 5, 5, 2e-6, 3e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, 5, 5, 2e-6, 30e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_dc() msValues
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), msValues>");
	msDouble voltage(pin_group.ovi_group);
	msDouble current(pin_group.ovi_group);
	
	voltage.set_value(10.0);
	current.set_value(2e-3);
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, voltage, current); 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// set_dc() msValues with ranges
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), msValues with ranges>");
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->set_dc(pin_group.ovi_group, voltage, 20, current, 5e-3); 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// measure_voltage(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas mode change from measure_current() to measure_voltage(), and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), was in measure_current(), 1samp>");

	msDouble v_val_1(pin_group.ovi_group, 1);

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 1, 300e-6);

	hw.vi->measure_current(pin_group.ovi_group, v_val_1, 100e-6);

//	hw.vi->measure_voltage(pin_group.ovi_group, v_val_1, 100e-6);
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.ovi_group, v_val_1, 100e-6);		// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_voltage(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas mode change from measure_current() -> measure_voltage(), and 1000 measured samples
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), was in measure_current(), 1000samp>");

	msDouble v_val_1_2(pin_group.ovi_group, 1000);

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 1, 300e-6);

	hw.vi->measure_current(pin_group.ovi_group, v_val_1_2, 100e-6);

//	hw.vi->measure_voltage(pin_group.ovi_group, v_val_1_2, 100e-6);
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.ovi_group, v_val_1_2, 100e-6);		// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_voltage(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas_range change from minimal to maximal value, and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), meas_range min->max, 1samp>");

	msDouble v_val_1_3(pin_group.ovi_group, 1);

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 1, 300e-6);

	hw.vi->measure_voltage(pin_group.ovi_group, v_val_1_3, 100e-6, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.ovi_group, v_val_1_3, 100e-6, 20);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_voltage(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas_range change from minimal to maximal value, and 1000 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), meas_range min->max, 1000samp>");

	msDouble v_val_1_4(pin_group.ovi_group, 1000);

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 1, 300e-6);

	hw.vi->measure_voltage(pin_group.ovi_group, v_val_1_4, 100e-6, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_voltage(pin_group.ovi_group, v_val_1_4, 100e-6, 20);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_current(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas mode change from measure_voltage() to measure_current(), 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), was in measure_voltage(), 1samp>");

	msDouble i_val_1(pin_group.ovi_group, 1);

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 1, 300e-6);
	
	hw.vi->measure_voltage(pin_group.ovi_group, i_val_1, 100e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.ovi_group, i_val_1, 100e-6);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_current(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas mode change from measure_voltage() to measure_current(), 1000 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), was in measure_voltage(), 1000samp>");

	msDouble i_val_1_2(pin_group.ovi_group, 1000);

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 1, 300e-6);
	
	hw.vi->measure_voltage(pin_group.ovi_group, i_val_1_2, 100e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.ovi_group, i_val_1_2, 100e-6);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_current(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas_range change from minimal to maximal value, and 1 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), meas_range() min->max, 1samp>");

	msDouble i_val_1_3(pin_group.ovi_group, 1);

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 1, 3e-6);

	hw.vi->measure_current(pin_group.ovi_group, i_val_1_3, 100e-6, 3e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.ovi_group, i_val_1_3, 100e-6, 30e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// measure_current(int pin_or_pin_group, msDouble& results, double holdoff, double meas_range);
	// with meas_range change from minimal to maximal value, and 1000 measured sample
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), meas_range() min->max, 1000samp>");

	msDouble i_val_1_4(pin_group.ovi_group, 1000);

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->set_dc(pin_group.ovi_group, 1, 3e-6);

	hw.vi->measure_current(pin_group.ovi_group, i_val_1_4, 100e-6, 3e-6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->measure_current(pin_group.ovi_group, i_val_1_4, 100e-6, 30e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	// with voltage_range change from a minimal value to a midvalue
	// the current and current_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate() voltage_range min->midval>");

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->setup_gate(pin_group.ovi_group, 0.1, 1, 300e-6, 300e-6, 1e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.ovi_group, 0.1, 5, 300e-6, 300e-6, 1e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	// with voltage_range change from a minimal value to maximal value
	// the current and current_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate() voltage_range min->maxval>");
	
	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->setup_gate(pin_group.ovi_group, 0.1, 1, 300e-6, 300e-6, 1e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.ovi_group, 0.1, 20, 300e-6, 300e-6, 1e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



//// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	// with current_range change from a minimal value to a midvalue
	// the voltage and voltage_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate() current_range min->midval>");

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->setup_gate(pin_group.ovi_group, 5, 5, 3e-6, 3e-6, 1e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.ovi_group, 5, 5, 3e-6, 300e-6, 1e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



//// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	// with current_range change from a minimal value to maximal value
	// the voltage and voltage_range are nonvarying values
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate() current_range min->maxval>");

	hw.vi->setup_gate(pin_group.ovi_group, 5, 5, 3e-6, 3e-6, 1e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.ovi_group, 5, 5, 3e-6, 30e-3, 1e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



//// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	//with pulse_width change
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate(), pulse_width change>");

	hw.vi->setup_gate(pin_group.ovi_group, 5, 10, 300e-6, 300e-6, 20e-6);
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.ovi_group, 5, 10, 300e-6, 300e-6, 20e-3);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// setup_gate(int pin_or_pin_group, double voltage, double voltage_range, double current, double current_range, double pulse_width, double load);
	//with with load change
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate(), pulse_width change>");

	hw.vi->setup_gate(pin_group.ovi_group, 5, 10, 300e-6, 300e-6, 20e-3, 100);
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->setup_gate(pin_group.ovi_group, 5, 10, 300e-6, 300e-6, 20e-3, 1000);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



// is_instrument_ready(int pin_or_pin_group, double timeout, msBool& status); ---------
	sprintf(func_name, "%s%s\t", func_name, "<is_instrument_ready()>");

	msBool is_instr_ready_status_1(pin_group.ovi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->is_instrument_ready(pin_group.ovi_group, 0.1, is_instr_ready_status_1);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



//// gate_on(int pin_or_pin_group); ---------
	sprintf(func_name, "%s%s\t", func_name, "<gate_on()>");

	hw.OVI->initialize(alias.OVI_1);
	hw.OVI->initialize(alias.OVI_2);
	hw.OVI->initialize(alias.OVI_3);
	hw.OVI->initialize(alias.OVI_4);

	hw.vi->setup_gate(pin_group.ovi_group, 5, 10, 30e-6, 30e-6, 1e-3);

	hw.vi->is_instrument_ready(pin_group.ovi_group, 0.01, is_instr_ready_status_1); 

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->gate_on(pin_group.ovi_group);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;

	hw.vi->gate_off(pin_group.ovi_group);	
//-------------------------------------



//// gate_off(int pin_or_pin_group); ---------
	sprintf(func_name, "%s%s\t", func_name, "<gate_off()>");

	hw.vi->setup_gate(pin_group.ovi_group, 5, 10, 30e-6, 30e-6, 1e-3);
	hw.vi->gate_on(pin_group.ovi_group);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.vi->gate_off(pin_group.ovi_group);	// 
	time_ovi2[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


	memset(s, 0, sizeof(s));

	if(ours->alarm_checking)
		sprintf(s, "ovi2_%dsite_case_alarm_checking_enabled", active_sites_count);
	else
		sprintf(s, "ovi2_%dsite_case", active_sites_count);
	

	dump_data_to_file(s, func_name, time_ovi2, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		if(site1_status)
			simpleDatalog(time_ovi2[api_count], POWER_UNIT, api_count + 1, 1);
		if(site2_status)
			simpleDatalog(time_ovi2[api_count], POWER_UNIT, api_count + 1, 2);
		if(site3_status)
			simpleDatalog(time_ovi2[api_count], POWER_UNIT, api_count + 1, 3);
		if(site4_status)
			simpleDatalog(time_ovi2[api_count], POWER_UNIT, api_count + 1, 4);
	}

}

}
