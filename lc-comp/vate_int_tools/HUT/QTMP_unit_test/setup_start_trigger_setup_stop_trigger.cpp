//==============================================================================
// setup_start_trigger_setup_stop_trigger.cpp (User function)
//
//	void setup_start_trigger_setup_stop_trigger_user_init(test_function& func)
//	void setup_start_trigger_setup_stop_trigger(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "setup_start_trigger_setup_stop_trigger.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void setup_start_trigger_setup_stop_trigger_user_init(test_function& func)
{
	setup_start_trigger_setup_stop_trigger_params *ours;
	ours = (setup_start_trigger_setup_stop_trigger_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void setup_start_trigger_setup_stop_trigger(test_function& func)
{
	// The two lines below must be the first two in the function.
	setup_start_trigger_setup_stop_trigger_params *ours;
	ours = (setup_start_trigger_setup_stop_trigger_params *)func.params;



	int path = 0;
	const char		*patt_path		= "Data_Files\\Patterns\\qtmp_test_patterns.do";

	char label_name[128];

	double period, frequency;
	msDouble VminChannel(pin_group.QTMP_CH);
	msDouble VmaxChannel(pin_group.QTMP_CH);
	VminChannel = -2.5;
	VmaxChannel = 2.5;

	double voh =   2.5*0.70;//0.75
	double vol =   2.5*0.2;//0.15
	double voh_hyst = 0.02; 
	double vol_hyst = 0.02; 
	UINT32 num_avg  =  10;
	double arm_pre_level = 0.01;
	double llimit;  
	double hlimit;
	msDouble meas_result_avg_A(pin.QTMP_CH_A, 1);
	msDouble meas_result_avg_B(pin.QTMP_CH_B, 1);
	msDouble meas(pin_group.QTMP_CH);
	meas_result_avg_A = 0;

	msInt status_A(pin.QTMP_CH_A,1);
	msInt status_B(pin.QTMP_CH_B,1);
	double timeout = 100e-3;
	int subtest_number = 1;

	hw.time->reset();
	hw.time->set_defaults();
	hw.QTMP->initialize(alias.QTMP_12);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings();
	hw.ddp->set_data_format(pin_group.DDP_CH1_Group, NRZ);

	//setup paths
	hw.time->set_path_high_z(pin_group.QTMP_CH, VminChannel, VmaxChannel); //Direct path

	hw.time->connect(pin_group.QTMP_CH);
	hw.time->set_absolute_threshold_mode(pin_group.QTMP_CH);
	hw.time->abort(pin_group.QTMP_AB);
	UF.Timer.Delay(10e-3);

	period = 1.0 / 32e6;
	frequency = 32.0; //MHz
	sprintf(label_name,"sqa_32MHz_pulsewidth_start");
	setup_DDP(CLOCK_32MHZ);

	hw.time->set_path_low_z(pin_group.QTMP_CH, VminChannel, VmaxChannel); //Direct path
	hw.time->set_filter_none(pin_group.QTMP_CH);
	llimit = 120.0/32000000.0 - 1e-6;
	hlimit = 120.0/32000000.0 + 1e-6;

	hw.time->setup_holdoff_counts(pin_group.QTMP_AB, 0);
	hw.time->setup_holdoff_times(pin_group.QTMP_AB, 0);
	UF.Timer.Delay(5e-3);

	// reading "wrong" data
	msDouble ms_period(pin_group.QTMP_CH);
	ms_period = period*2;
	//hw.time->setup_start_trigger(pin_group.QTMP_CH, 1.25, TIME_SLOPE_POSITIVE, voh_hyst);
	//hw.time->setup_stop_trigger(pin_group.QTMP_CH, 1.25, TIME_SLOPE_NEGATIVE, vol_hyst);
	//hw.time->setup_period_measurement(pin.QTMP_CH_A, ms_period, num_avg);
	////hw.time->setup_period_measurement(pin.QTMP_CH_A, ms_period, num_avg);
	//hw.time->arm_immediate(pin.QTMP_CH_A);
	//hw.time->read(pin.QTMP_CH_A, meas_result_avg_A, timeout, status_A);
	//// reading "wrong" data

	//*********************************************************************************
	//TEST QTMP CHANNEL A
	// arm immediately
	hw.time->setup_start_trigger(pin_group.QTMP_CH, 1.25, TIME_SLOPE_POSITIVE, vol_hyst);
	hw.time->setup_stop_trigger(pin_group.QTMP_CH, 1.25, TIME_SLOPE_NEGATIVE, voh_hyst);
	//hw.time->setup_rise_time_measurement(pin.QTMP_CH_A, 1);
hw.time->setup_period_measurement(pin.QTMP_CH_A, ms_period, num_avg);
//start measurement immediately
	hw.ddp->start_pattern(patt_path, label_name);
	set_CPU_flag();//activate pattern looping
	UF.Timer.Delay(0.001);
	hw.time->arm_immediate(pin.QTMP_CH_A);
	UF.Timer.Delay(0.01);
	hw.time->read(pin.QTMP_CH_A, meas_result_avg_A, timeout, status_A);
	set_CPU_flag();//stop looping pattern halts

	//********************************************
	//datalog results 
	//********************************************
		START_SERIALIZATION
	UF.DataLog.SetSubtestNote(subtest_number, SiteI, "QTMPA");
	UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
		END_SERIALIZATION
	UF.DataLog.smartDatalog(meas_result_avg_A, POWER_NANO, subtest_number++, pin.QTMP_CH_A);
	//////////////////////////////////////////////////////////////////////


	hw.time->disconnect(pin_group.QTMP_CH);
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect(	pin_group.DDP_CH1_Group);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.QTMP->initialize(alias.QTMP_12);
	hw.DPC->initialize(alias.DPC_16);
	hw.DSQ->initialize(alias.DSQ);
}
