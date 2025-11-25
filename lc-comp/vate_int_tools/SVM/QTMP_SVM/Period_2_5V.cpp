//==============================================================================
// Period_2_5V.cpp (User function)
//
//	void Period_2_5V_user_init(test_function& func)
//	void Period_2_5V(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Period_2_5V.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Period_2_5V_user_init(test_function& func)
{
	Period_2_5V_params *ours;
	ours = (Period_2_5V_params *)func.params;

	// !!!! User initialization code below this comment (do not remove comment)

	// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Period_2_5V(test_function& func)
{
	// The two lines below must be the first two in the function.
	Period_2_5V_params *ours;
	ours = (Period_2_5V_params *)func.params;

	int path = 0;
	int subtest_number = 1;
	const char *patt_path = "Data_Files\\Patterns\\qtmp_test_patterns.do";
	char label_name[128];
	double period;
	double HoldOffTime = 500e-6;
	double llimit, hlimit;
	double timeout = 100e-3;
	UINT32 num_avg = 10;
	msDouble ms_period(pin_group.QTMP_CH);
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
	hw.ddp->set_data_format(pin_group.DDP_CH1_Group, RZ);

	hw.time->connect(pin_group.QTMP_CH);
	hw.time->set_absolute_threshold_mode(pin_group.QTMP_CH);
	hw.time->abort(pin_group.QTMP_AB);

	for(path = 0; path < 4; path++)
	{
		switch(path)
		{
		case 0:	 //Direct Path, No Filter
			period = 1.0 / 32e6;//Hz
			ms_period = 1.0/20e6;  //workaround to avoid going into MUX MODE
			sprintf(label_name,"qtmp_clk_32MHz_start");
			setup_DDP(CLOCK_32MHZ);
			hw.time->set_path_low_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
			hw.time->set_filter_none(pin_group.QTMP_CH);
			break;
		case 1:  //Direct Path, 10MHz Filter
			period = 1.0 / 10e6;//MHz
			ms_period = period;
			sprintf(label_name,"qtmp_clk_10MHz_start");
			setup_DDP(CLOCK_10MHZ);
			hw.time->set_path_high_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
			hw.time->set_filter_lpf(pin_group.QTMP_CH,10e6);
			break;
		case 2:  //Direct Path, 1MHz Filter
			period = 1.0 / 1e6;//Hz
			ms_period = period;
			sprintf(label_name,"qtmp_clk_1MHz_start");
			setup_DDP(CLOCK_1MHZ);
			hw.time->set_path_high_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
			hw.time->set_filter_lpf(pin_group.QTMP_CH,1e6);
			break;
		case 3:	 //Direct Path, 100kHz Filter
			period = 1.0 / 0.1e6;//Hz
			ms_period = period;
			sprintf(label_name,"qtmp_clk_100KHz_start");
			setup_DDP(CLOCK_100KHZ);
			hw.time->set_path_high_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
			hw.time->set_filter_lpf(pin_group.QTMP_CH,100.0e3);
			break;
		}
		
		//setup limits for datalog
		llimit = period * 0.98;
		hlimit = period * 1.02;

		hw.time->setup_holdoff_counts(pin_group.QTMP_AB,0);
		hw.time->setup_holdoff_times(pin_group.QTMP_AB,0);
		UF.Timer.Delay(5e-3);

		//*********************************************************************************
		//TEST QTMP CHANNEL A
		//*********************************************************************************
//	tm1 = UF.Timer.GetTimeMarker(0);	// Start timer

		Period_meas('i', pin.QTMP_CH_A,	   pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);

		hw.time->setup_holdoff_counts(pin.QTMP_CH_A,10);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);

		hw.time->setup_holdoff_counts(pin.QTMP_CH_A,0);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A,HoldOffTime); // 10e-3);
	tm1 = UF.Timer.GetTimeMarker(0);	// Start timer
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
	tm2 = UF.Timer.GetTimeMarker(0);
	d1  = UF.Timer.TimeMarkerDelta(tm1, tm2);
	printf("\n %i %f \n", num_avg, d1);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A,0);

		Period_meas('i', pin.QTMP_CH_A,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_counts(pin.QTMP_CH_A,10);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_counts(pin.QTMP_CH_A,0);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A,HoldOffTime);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_A, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A,0);

		//***************************************************************************
		//TEST QTMP CHANNEL B 
		//***************************************************************************

		Period_meas('i', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_counts(pin.QTMP_CH_B,10);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_counts(pin.QTMP_CH_B,0);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B,HoldOffTime);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B,0);

		Period_meas('i', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_A,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		Period_meas('p', pin.QTMP_CH_TRIG, pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_counts(pin.QTMP_CH_B,10);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_counts(pin.QTMP_CH_B,0);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B,HoldOffTime);
		Period_meas('p', pin.QTMP_CH_B,    pin.QTMP_CH_B, patt_path, label_name, num_avg, ms_period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B,0);
//	tm2 = UF.Timer.GetTimeMarker(0);
//	d1  = UF.Timer.TimeMarkerDelta(tm1, tm2);
//	printf("\n %i %f \n", num_avg, d1);

	}

	hw.time->disconnect(pin_group.QTMP_CH);
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect(	pin_group.DDP_CH1_Group);
	hw.CBITS->initialize(alias.CBITS_23);
}

void Period_meas(char arm_type, int arm_pin, int meas_pin, const char *patt_path, char *label_name, UINT32 num_avg, msDouble& ms_period, TIME_SLOPE_TYPE meas_slope, TIME_SLOPE_TYPE arm_slope, double llimit, double hlimit, int *subtest_number)
{
	int		Tnum = 1;
	double voh =   1.25; 
	double vol =   1.25; 
	double voh_hyst = 0.02;
	double vol_hyst = 0.02;
	double arm_pre_level = 0.05;

	msDouble meas_result_avg(meas_pin, 1);
	msInt status(meas_pin, 1);
	double timeout = 200e-3;
	char meas_pin_str[6];

	TIME_ARM_HANDLE_t arm_condition;

	if (meas_pin == pin.QTMP_CH_A)
		strcpy(meas_pin_str, "QTMPA");
	else if (meas_pin == pin.QTMP_CH_B)
		strcpy(meas_pin_str, "QTMPB");

	//setup period measurement
	hw.time->config_arm_source(arm_pin, voh-arm_pre_level, voh_hyst, arm_slope, arm_condition);
	hw.time->setup_start_trigger(pin_group.QTMP_CH, voh, meas_slope, voh_hyst);
	hw.time->setup_stop_trigger(pin_group.QTMP_CH, vol, meas_slope, vol_hyst);
	hw.time->setup_period_measurement(meas_pin, ms_period, num_avg);
	meas_result_avg = 0;
	
	//start measurement
	hw.ddp->start_pattern(patt_path, label_name);

	if (arm_type == 'i')
		hw.time->arm_immediate(meas_pin);
	else if (arm_type == 'p')
		hw.time->arm(meas_pin, arm_condition);

	hw.ddp->set_cpu_flag(true,false);//activate pattern flag
	UF.Timer.Delay(750e-6);
	//set_CPU_flag();//activate pattern looping
	hw.time->read(meas_pin, meas_result_avg, timeout, status);
	//set_CPU_flag();//stop looping pattern halts
	hw.ddp->set_cpu_flag(true,false);//activate pattern flag
	UF.Timer.Delay(750e-6);

	if(status != 0)
	{
		hw.time->abort(meas_pin);
		printf("\n %i \n", status);
	}
	//********************************************
	//datalog results
	//********************************************
/*	for(int SiteI = FIRST_SITE; SiteI <= LAST_SITE; SiteI++)
	{
		UF.DataLog.SetSubtestNote(*subtest_number, SiteI, meas_pin_str);
		UF.DataLog.SetSubtestLimitMinMaxDouble(*subtest_number, SiteI, 1, llimit, hlimit);
	}

	UF.DataLog.smartDatalog(meas_result_avg, POWER_NANO, (*subtest_number)++, meas_pin);
*/
	//UF.DataLog.smartDatalog(meas_result_avg, POWER_NANO, Tnum++, meas_pin, DATALOG_AVG);
	UF.DataLog.smartDatalog(meas_result_avg, POWER_NANO, (*subtest_number)++, meas_pin, DATALOG_AVG);
}
