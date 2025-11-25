//==============================================================================
// get_lpf_filter.cpp (User function)
//
//	void get_lpf_filter_user_init(test_function& func)
//	void get_lpf_filter(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_lpf_filter.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_lpf_filter_user_init(test_function& func)
{
	get_lpf_filter_params *ours;
	ours = (get_lpf_filter_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void get_lpf_filter(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_lpf_filter_params *ours;
	ours = (get_lpf_filter_params *)func.params;
	hw.vi->disable_alarm_checking();

	hw.dig->release_all_waveforms(pin_group.MSR_A);
//	BOOL success;
	msDouble result(pin_group.MSR_A);
	msUShort wave_status(pin_group.MSR_A);
	msDouble dig_sample_rate(pin_group.MSR_A);
	msDouble dig_act_sample_freq(pin_group.MSR_A);
	result.set_value(1);
	dig_sample_rate.set_value(200000);
	int maxSites;
	UF.Site.GetSiteCount(maxSites);

	//configure DIG instrument
	hw.dig->define_waveform(pin_group.MSR_A, "wave_1P", 1024);
	hw.dig->select_waveform(pin_group.MSR_A, "wave_1P");
	
//	hw.dig->set_ref_clock(pin_group.MSR_A, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.MSR_A,"wave_1P",dig_sample_rate,dig_act_sample_freq);
	hw.dig->set_sample_count(pin_group.MSR_A,"wave_1P",1024);

	msDouble FCo(pin_group.MSR_A);
	//////////////////////////////////////////////////////////////////
	//set different lpf filters on different pins
	//////////////////////////////////////////////////////////////////
	hw.dig->set_filter_lpf(pin_group.MSR_AP,500e3);// turn off filter
	hw.dig->get_lpf_filter(pin_group.MSR_AP,FCo);
	hw.dig->set_filter_lpf(pin_group.MSR_AN,30e3);// turn on filter
	hw.dig->get_lpf_filter(pin_group.MSR_AN,FCo);
	smartDatalog(FCo, POWER_UNIT,1,pin.MSR_AP_S);
	smartDatalog(FCo, POWER_UNIT,2,pin.MSR_AN_S);
	//check LL functions
	hw.dig->set_filter_lpf(pin_group.MSR_AN,30e3);// turn on filter
	hw.QFVI->disable_measure_filter(alias.QFVI,0xF);
	hw.dig->get_lpf_filter(pin_group.MSR_AP,FCo);
	smartDatalog(FCo, POWER_UNIT,3,pin.MSR_AP_S);
	hw.QFVI->enable_measure_filter(alias.QFVI,0xF);
	hw.dig->get_lpf_filter(pin_group.MSR_AP,FCo);
	smartDatalog(FCo, POWER_UNIT,4,pin.MSR_AP_S);
}
