//==============================================================================
// Delay_2_5V.cpp (User function)
//
//	void Delay_2_5V_user_init(test_function& func)
//	void Delay_2_5V(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Delay_2_5V.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Delay_2_5V_user_init(test_function& func)
{
	Delay_2_5V_params *ours;
	ours = (Delay_2_5V_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Delay_2_5V(test_function& func)
{
	// The two lines below must be the first two in the function.
	Delay_2_5V_params *ours;
	ours = (Delay_2_5V_params *)func.params;

	int path = 0;
	int subtest_number = 1;
	const char		*patt_path		= "Data_Files\\Patterns\\qtmp_test_patterns.do";
	char label_name[128];
	double period,frequency;
	double llimit,hlimit,llimit2,hlimit2,llimit3,hlimit3;
	double timeout = 100e-3;
	UINT32 num_avg  =  10;
	msDouble ms_frequency(pin_group.QTMP_CH);
	msDouble VminChannel(pin_group.QTMP_CH);
	msDouble VmaxChannel(pin_group.QTMP_CH);

	VminChannel = -2.5;
	VmaxChannel = 2.5;

	hw.time->reset();
	hw.QTMP->initialize(alias.QTMP_12);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings(patt_path);
	hw.ddp->set_data_format(pin_group.DDP_CH1_Group, NRZ);

	hw.time->connect(pin_group.QTMP_CH);
	hw.time->set_absolute_threshold_mode(pin_group.QTMP_CH);
	hw.time->abort(pin_group.QTMP_AB);
	path = 0;	

	for(path = 0; path<4;path++)
	{
		switch(path)
		{
		case 0:	 //Direct Path, No Filter
			period = 1.0 / 32e6;
			frequency = 32e6;//Hz
			ms_frequency = 20e6;  //workaround to avoid going into MUX MODE
			sprintf(label_name,"sqa_32MHz_delay_start");
			setup_DDP(CLOCK_32MHZ);
			hw.time->set_path_low_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
			hw.time->set_filter_none(pin_group.QTMP_CH);
			break;
		case 1:  //Direct Path, 10MHz Filter
			period = 1.0 / 10e6;
			frequency = 10e6;//MHz
			ms_frequency = frequency;
			sprintf(label_name,"sqa_10MHz_delay_start");
			setup_DDP(CLOCK_10MHZ);
			hw.time->set_path_high_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
			hw.time->set_filter_lpf(pin_group.QTMP_CH,10e6);
			break;
		case 2:  //Direct Path, 1MHz Filter
			period = 1.0 / 1.0e6;
			frequency = 1e6;//Hz
			ms_frequency = frequency;
			sprintf(label_name,"sqa_1MHz_delay_start");
			setup_DDP(CLOCK_1MHZ);
			hw.time->set_path_high_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
			hw.time->set_filter_lpf(pin_group.QTMP_CH,1e6);
			break;
		case 3:	 //Direct Path, 100kHz Filter
			period = 1.0 / 100.0e3;
			frequency = 0.1e6;//Hz
			ms_frequency = frequency/2;
			sprintf(label_name,"sqa_100kHz_delay_start");
			setup_DDP(CLOCK_100KHZ);
			hw.time->set_path_high_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
			hw.time->set_filter_lpf(pin_group.QTMP_CH,100.0e3);
			break;
		}

		//setup limits for datalog
		llimit = (100.0 * period) * 0.98;
        hlimit = (100.0 * period) * 1.02;
        llimit2 = (150.0 * period) * 0.98;
        hlimit2 = (150.0 * period) * 1.02;
        llimit3 = (50.0 * period) * 0.98;
        hlimit3 = (50.0 * period) * 1.02;

		hw.time->setup_holdoff_counts(pin_group.QTMP_AB,0);
		hw.time->setup_holdoff_times(pin_group.QTMP_AB,0);
		UF.Timer.Delay(5e-3);

		//*********************************************************************************
		//TEST QTMP CHANNEL A and B
		//*********************************************************************************
		
		Delay_meas('i', pin.QTMP_CH_A,    pin.QTMP_CH_A, pin.QTMP_CH_B, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE,   llimit,   hlimit, &subtest_number);
		Delay_meas('i', pin.QTMP_CH_A,    pin.QTMP_CH_A, pin.QTMP_CH_B, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE,  llimit2,  hlimit2, &subtest_number);
		Delay_meas('i', pin.QTMP_CH_A,    pin.QTMP_CH_A, pin.QTMP_CH_B, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE,  llimit3,  hlimit3, &subtest_number);
		Delay_meas('i', pin.QTMP_CH_A,    pin.QTMP_CH_A, pin.QTMP_CH_B, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE,   llimit,   hlimit, &subtest_number);
		Delay_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_A, pin.QTMP_CH_B, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE,  llimit3,  hlimit3, &subtest_number);
		Delay_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_A, pin.QTMP_CH_B, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE,   llimit,   hlimit, &subtest_number);
		Delay_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_A, pin.QTMP_CH_B, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE,   llimit,   hlimit, &subtest_number);
		Delay_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_A, pin.QTMP_CH_B, patt_path, label_name,		 1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE,  llimit3,  hlimit3, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B, 105.0 * period);
		Delay_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_A, pin.QTMP_CH_B, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE,  llimit2,  hlimit2, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B, 0);

		//*********************************************************************************
		//TEST QTMP CHANNEL B and A
		//*********************************************************************************
		
		Delay_meas('i', pin.QTMP_CH_B,    pin.QTMP_CH_B, pin.QTMP_CH_A, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE,   llimit,   hlimit, &subtest_number);
		Delay_meas('i', pin.QTMP_CH_B,    pin.QTMP_CH_B, pin.QTMP_CH_A, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE,  llimit3,  hlimit3, &subtest_number);
		Delay_meas('i', pin.QTMP_CH_B,    pin.QTMP_CH_B, pin.QTMP_CH_A, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE,  llimit2,  hlimit2, &subtest_number);
		Delay_meas('i', pin.QTMP_CH_B,    pin.QTMP_CH_B, pin.QTMP_CH_A, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE,   llimit,   hlimit, &subtest_number);
		Delay_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_B, pin.QTMP_CH_A, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE,  llimit3,  hlimit3, &subtest_number);
		Delay_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_B, pin.QTMP_CH_A, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE,   llimit,   hlimit, &subtest_number);
		Delay_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_B, pin.QTMP_CH_A, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE,   llimit,   hlimit, &subtest_number);
		Delay_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_B, pin.QTMP_CH_A, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE,  llimit3,  hlimit3, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A, 105.0 * period);
		Delay_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_B, pin.QTMP_CH_A, patt_path, label_name,       1, ms_frequency, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE,  llimit2,  hlimit2, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A, 0);
	}

	hw.time->disconnect(pin_group.QTMP_CH);
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect(	pin_group.DDP_CH1_Group);
	hw.CBITS->initialize(alias.CBITS_23);
}

void Delay_meas(char arm_type, int arm_pin, int start_pin, int stop_pin, const char *patt_path, char *label_name, UINT32 num_samples, msDouble& ms_frequency, TIME_SLOPE_TYPE start_slope, TIME_SLOPE_TYPE stop_slope, TIME_SLOPE_TYPE arm_slope, double llimit, double hlimit, int *subtest_number)
{
	double voh =   1.25; 
	double vol =   1.25; 
	double voh_hyst = 0.02;
	double vol_hyst = 0.02;
	double arm_pre_level = 0.05;

	msDouble meas_result(stop_pin, num_samples);
	msDouble meas_result_avg(stop_pin, 1);
	msInt status(stop_pin, 1);
	double meas_result_i, result_avg;
	double timeout = 100e-3;
	char stop_pin_str[6];

	TIME_ARM_HANDLE_t arm_condition;

	if (stop_pin == pin.QTMP_CH_A)
		strcpy(stop_pin_str, "QTMPA");
	else if (stop_pin == pin.QTMP_CH_B)
		strcpy(stop_pin_str, "QTMPB");

	//setup delay measurement
	hw.time->config_arm_source(arm_pin, voh-arm_pre_level, voh_hyst, arm_slope, arm_condition);
	hw.time->setup_start_trigger(pin_group.QTMP_CH, voh, start_slope, voh_hyst);
	hw.time->setup_stop_trigger(pin_group.QTMP_CH, voh, stop_slope, voh_hyst);
	hw.time->setup_delay_measurement(start_pin, stop_pin, num_samples);

	meas_result     = 0;
	meas_result_avg = 0;
	result_avg		= 0;
	meas_result_i	= 0;
	
	//start measurement
	hw.ddp->start_pattern(patt_path, label_name);

	if (arm_type == 'i')
		hw.time->arm_immediate(stop_pin);
	else if (arm_type == 'p')
		hw.time->arm(stop_pin, arm_condition);

	set_CPU_flag();//activate pattern looping
	//UF.Timer.Delay(1e-3);
	hw.time->read(stop_pin, meas_result, timeout, status);
	set_CPU_flag();//stop looping pattern halts
		
	if(status != 0)
		hw.time->abort(stop_pin);

	//********************************************
	//datalog results
	//********************************************
	for(int SiteI = FIRST_SITE; SiteI <= LAST_SITE; SiteI++)
	{
		for (int i = 0; i < num_samples; i++) //deconstruct the results array and eliminate the first value
		{
			meas_result.get_site_pin_sample_value(SiteI, stop_pin, i, &meas_result_i);
			meas_result_i = fabs(meas_result_i);
			result_avg = result_avg + meas_result_i;
		}
		result_avg = result_avg / num_samples;
		meas_result_avg.set_site_pin_sample_value(SiteI, stop_pin, 0, result_avg);
		result_avg = 0;

		UF.DataLog.SetSubtestNote(*subtest_number, SiteI, stop_pin_str);
		UF.DataLog.SetSubtestLimitMinMaxDouble(*subtest_number, SiteI, 1, llimit, hlimit);
	}
	UF.DataLog.smartDatalog(meas_result_avg, POWER_MICRO, (*subtest_number)++, stop_pin); 
}
