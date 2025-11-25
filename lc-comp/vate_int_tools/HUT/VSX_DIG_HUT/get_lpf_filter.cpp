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

	hw.dig->release_all_waveforms(pin_group.ForceHi);
//	BOOL success;
	#define dig_buffer_size 1024
	msDouble result(pin_group.ForceHi);
	msUShort wave_status(pin_group.ForceHi);
	msDouble dig_sample_rate(pin_group.ForceHi);
	msDouble dig_act_sample_freq(pin_group.ForceHi);
	result.set_value(1);
	dig_sample_rate.set_value(200000);
	int maxSites;
	UF.Site.GetSiteCount(maxSites);

	//configure DIG instrument
	hw.dig->define_waveform(pin_group.ForceHi, "wave_1P", dig_buffer_size);
	hw.dig->select_waveform(pin_group.ForceHi, "wave_1P");
	
//	hw.dig->set_ref_clock(pin_group.ForceHi, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.ForceHi,"wave_1P",dig_sample_rate,dig_act_sample_freq);
	hw.dig->set_sample_count(pin_group.ForceHi,"wave_1P",dig_buffer_size);

	msDouble FCo(pin_group.ForceHi);
	//////////////////////////////////////////////////////////////////
	//set different lpf filters on different pins
	//////////////////////////////////////////////////////////////////
	hw.dig->set_filter_lpf(pin.FH_1,500e3);// turn off filter
	hw.dig->get_lpf_filter(pin.FH_1,FCo);
	hw.dig->set_filter_lpf(pin.FH_2,3e3);// turn on filter
	hw.dig->get_lpf_filter(pin.FH_2,FCo);
	smartDatalog(FCo, POWER_UNIT,1,pin.FH_1);
	smartDatalog(FCo, POWER_UNIT,2,pin.FH_2);
	//check LL functions
	hw.dig->set_filter_lpf(pin.FH_2,3e3);// turn on filter
	hw.VSX->disable_measure_filter(alias.VSX_1,0xF);
	hw.VSX->disable_measure_filter(alias.VSX_2,0xF);
	hw.dig->get_lpf_filter(pin.FH_1,FCo);
	smartDatalog(FCo, POWER_UNIT,3,pin.FH_1);
	hw.VSX->enable_measure_filter(alias.VSX_1,0xF);
	hw.VSX->enable_measure_filter(alias.VSX_2,0xF);
	hw.dig->get_lpf_filter(pin.FH_1,FCo);
	smartDatalog(FCo, POWER_UNIT,4,pin.FH_1);
}
