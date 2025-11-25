//==============================================================================
// Pulse_Width_25V.cpp (User function)
//
//	void Pulse_Width_25V_user_init(test_function& func)
//	void Pulse_Width_25V(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Pulse_Width_25V.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Pulse_Width_25V_user_init(test_function& func)
{
	Pulse_Width_25V_params *ours;
	ours = (Pulse_Width_25V_params *)func.params;

	// !!!! User initialization code below this comment (do not remove comment)

	// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Pulse_Width_25V(test_function& func)
{
	// The two lines below must be the first two in the function.
	Pulse_Width_25V_params *ours;
	ours = (Pulse_Width_25V_params *)func.params;

	int path = 0;
	int subtest_number = 1;
	double period;
	double timeout = 100e-3;
	double llimit, hlimit;
	double voh = 12.5; 
	double vol = 12.5; 
	UINT32 num_samples = 10;
	msDouble VminChannel(pin_group.QTMP_CH);
	msDouble VmaxChannel(pin_group.QTMP_CH);

	VminChannel = -5.0;
	VmaxChannel = 25.0;

	hw.time->reset();
	hw.QTMP->initialize(alias.QTMP_12);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.QFVI->initialize(alias.QFVI_14);
	hw.vi->disable_alarm_checking();
	//set up paths
	hw.time->set_path_high_z(pin_group.QTMP_CH, VminChannel, VmaxChannel); //Direct path

	//setup limits for datalog
	period = 1.0 / ours->test_frequency; //get frequency from the test function parameters
	llimit = (0.5 * period) * 0.95;
	hlimit = (0.5 * period) * 1.05;
	hw.time->connect(pin_group.QTMP_CH);
	hw.time->set_absolute_threshold_mode(pin_group.QTMP_CH);
	///connect CBITS
	hw.relay->close(pin.CBIT51);//connect QFVI_S1_QTMP1A,QFVI_S2_QTMP1B
	hw.relay->close(pin.CBIT52);//connect QFVI_S3_QTMP2A,QFVI_S4_QTMP2B
	hw.relay->close(pin.CBIT60);
	hw.relay->close(pin.CBIT61);
	hw.relay->close(pin.CBIT62);
	hw.relay->close(pin.CBIT63);
	hw.relay->close(pin.CBIT6);
	hw.relay->close(pin.CBIT4);
	hw.relay->close(pin.CBIT2);
	hw.relay->close(pin.CBIT1);

	//initiate QFVI
	hw.vi->connect(pin_group.QFVI_CH_A);
	hw.vi->connect(pin_group.QFVI_CH_B);

	hw.vi->set_bandwidth(pin_group.QFVI_CH_A, 5e-3);
	hw.vi->set_bandwidth(pin_group.QFVI_CH_B, 5e-3);
	hw.vi->set_power_region(pin_group.QFVI_HF_AB, -5.0, 25.0); //set qfvi  rails -5V -+25V;
	hw.vi->force_v(pin_group.QFVI_HF_AB, 0.0, 25.0, 5e-3, 50e-3);
	hw.vi->disable_alarm_checking();
	UF.Timer.Delay(0.005); //wait 5 ms
	hw.vi->setup_gate(pin_group.QFVI_HF_AB, 25.0, 25.0, 5, 5, period/2);

	for(path = 0; path < 3; path++)
	{
		switch(path)
		{
		case 0:  // 10MHz Filter
			hw.time->set_filter_lpf(pin_group.QTMP_CH, 10e6);
			break;
		case 1:  // 1MHz Filter
			hw.time->set_filter_lpf(pin_group.QTMP_CH, 1e6);
			break;
		case 2:	 // 100kHz Filter
			hw.time->set_filter_lpf(pin_group.QTMP_CH, 100.0e3);
			break;
		}
		hw.time->abort(pin_group.QTMP_AB);
		hw.time->setup_holdoff_counts(pin_group.QTMP_AB, 0);
		hw.time->setup_holdoff_times(pin_group.QTMP_AB, 0);
		UF.Timer.Delay(0.005); //wait 5 ms

		//*********************************************************************************
		//TEST QTMP CHANNEL A
		//*********************************************************************************

		PulseWidth_25V_meas('i', pin.QTMP_CH_A, pin.QTMP_CH_A, voh, vol, 1, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		PulseWidth_25V_meas('i', pin.QTMP_CH_A, pin.QTMP_CH_A, voh, vol, 1, period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		PulseWidth_25V_meas('p', pin.QTMP_CH_A, pin.QTMP_CH_A, voh, vol, num_samples, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		PulseWidth_25V_meas('p', pin.QTMP_CH_A, pin.QTMP_CH_A, voh, vol, num_samples, period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A, period*1.1);
		PulseWidth_25V_meas('p', pin.QTMP_CH_A, pin.QTMP_CH_A, voh, vol, num_samples, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A, 0);
		PulseWidth_25V_meas('p', pin.QTMP_CH_B, pin.QTMP_CH_A, voh, vol, num_samples, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		PulseWidth_25V_meas('p', pin.QTMP_CH_B, pin.QTMP_CH_A, voh, vol, num_samples, period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A, period*1.1);
		PulseWidth_25V_meas('p', pin.QTMP_CH_B, pin.QTMP_CH_A, voh, vol, num_samples, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_A, 0);

		//*********************************************************************************
		//TEST QTMP CHANNEL B
		//*********************************************************************************

		PulseWidth_25V_meas('i', pin.QTMP_CH_B, pin.QTMP_CH_B, voh, vol, 1, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		PulseWidth_25V_meas('i', pin.QTMP_CH_B, pin.QTMP_CH_B, voh, vol, 1, period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		PulseWidth_25V_meas('p', pin.QTMP_CH_B, pin.QTMP_CH_B, voh, vol, num_samples, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		PulseWidth_25V_meas('p', pin.QTMP_CH_B, pin.QTMP_CH_B, voh, vol, num_samples, period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B, period*1.1);
		PulseWidth_25V_meas('p', pin.QTMP_CH_B, pin.QTMP_CH_B, voh, vol, num_samples, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B, 0);
		PulseWidth_25V_meas('p', pin.QTMP_CH_A, pin.QTMP_CH_B, voh, vol, num_samples, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		PulseWidth_25V_meas('p', pin.QTMP_CH_A, pin.QTMP_CH_B, voh, vol, num_samples, period, TIME_SLOPE_NEGATIVE, TIME_SLOPE_POSITIVE, TIME_SLOPE_POSITIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B, period*1.1);
		PulseWidth_25V_meas('p', pin.QTMP_CH_A, pin.QTMP_CH_B, voh, vol, num_samples, period, TIME_SLOPE_POSITIVE, TIME_SLOPE_NEGATIVE, TIME_SLOPE_NEGATIVE, llimit, hlimit, &subtest_number);
		hw.time->setup_holdoff_times(pin.QTMP_CH_B, 0);
	}

	hw.vi->force_v(pin_group.QFVI_HF_AB, 0.0, 60.0, -5e-3, 5e-3);
	hw.vi->disconnect(pin_group.QFVI_CH_A);
	hw.vi->disconnect(pin_group.QFVI_CH_B);
	hw.time->disconnect(pin_group.QTMP_CH);
	hw.CBITS->initialize(alias.CBITS_23);
}

void PulseWidth_25V_meas(char arm_type, int arm_pin, int meas_pin, double start_level, double stop_level, UINT num_samples, double period, TIME_SLOPE_TYPE start_slope, TIME_SLOPE_TYPE stop_slope, TIME_SLOPE_TYPE arm_slope, double llimit, double hlimit, int *subtest_number)
{
	//double voh = 12.5; 
	//double vol = 12.5; 
	double hyst = 0.5;
	//double arm_pre_level = 0.5;

	msDouble meas_result(meas_pin, num_samples);
	msDouble meas_result_avg(meas_pin, 1);
	msInt status(meas_pin, 1);
	double meas_result_i, result_avg;
	double timeout = 100e-3;
	char meas_pin_str[6];

	TIME_ARM_HANDLE_t arm_condition;

	if (meas_pin == pin.QTMP_CH_A)
		strcpy(meas_pin_str, "QTMPA");
	else if (meas_pin == pin.QTMP_CH_B)
		strcpy(meas_pin_str, "QTMPB");

	//setup pulse width measurement
	hw.time->setup_start_trigger(pin_group.QTMP_CH, start_level, start_slope, hyst);
	hw.time->setup_stop_trigger(pin_group.QTMP_CH, stop_level, stop_slope, hyst);
	
	if (start_slope == TIME_SLOPE_POSITIVE)
	{
		hw.time->config_arm_source(arm_pin, stop_level, hyst, arm_slope, arm_condition);
		hw.time->setup_pos_pulse_measurement(meas_pin, num_samples);
	}
	else if (start_slope == TIME_SLOPE_NEGATIVE)
	{
		hw.time->config_arm_source(arm_pin, start_level, hyst, arm_slope, arm_condition);
		hw.time->setup_neg_pulse_measurement(meas_pin, num_samples);
	}

	meas_result     = 0;
	meas_result_avg = 0;
	result_avg		= 0;
	meas_result_i	= 0;
	
	//start measurement
	if (arm_type == 'i')
		hw.time->arm_immediate(meas_pin);
	else if (arm_type == 'p')
		hw.time->arm(meas_pin, arm_condition);

	QFVI_pulse(period);//activate pattern looping -25 pulses

//	if (*subtest_number == 4)
//		UF.Timer.Delay(0.005); //wait 5 ms


	hw.time->read(meas_pin, meas_result, timeout, status);
		
	if(status != 0)
		hw.time->abort(meas_pin);

	//********************************************
	//datalog results
	//********************************************
	for(int SiteI = FIRST_SITE; SiteI <= LAST_SITE; SiteI++)
	{
		for (int i = 0; i < num_samples; i++) //deconstruct the results array and eliminate the first value
		{
			meas_result.get_site_pin_sample_value(SiteI, meas_pin, i, &meas_result_i);
			meas_result_i = fabs(meas_result_i);
			result_avg = result_avg + meas_result_i;
		}
		result_avg = result_avg / num_samples;
		meas_result_avg.set_site_pin_sample_value(SiteI, meas_pin, 0, result_avg);
		result_avg = 0;

		UF.DataLog.SetSubtestNote(*subtest_number, SiteI, meas_pin_str);
		UF.DataLog.SetSubtestLimitMinMaxDouble(*subtest_number, SiteI, 1, llimit, hlimit);
	}
	UF.DataLog.smartDatalog(meas_result_avg, POWER_MICRO, (*subtest_number)++, meas_pin); 
}

