//==============================================================================
// arm_config_arm_source.cpp (User function)
//
//	void arm_config_arm_source_user_init(test_function& func)
//	void arm_config_arm_source(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "arm_config_arm_source.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void arm_config_arm_source_user_init(test_function& func)
{
	arm_config_arm_source_params *ours;
	ours = (arm_config_arm_source_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void arm_config_arm_source(test_function& func)
{
	// The two lines below must be the first two in the function.
	arm_config_arm_source_params *ours;
	ours = (arm_config_arm_source_params *)func.params;


	const char *patt_path = "Data_Files\\Patterns\\qtmp_test_patterns.do";
	char label_name[128];
	double period,frequency;
	msDouble VminChannel(pin_group.QTMP_CH);
	msDouble VmaxChannel(pin_group.QTMP_CH);
	VminChannel = -2.5;
	VmaxChannel = 2.5;

	double voh =   2.5*0.75;
	double vol =   2.5*0.15;
	double voh_hyst = 0.02;
	double vol_hyst = 0.02;
	UINT32 num_avg  =  10;
	double arm_pre_level = 0.01;
	double llimit;  
	double hlimit;
	msDouble meas_result_avg_A(pin.QTMP_CH_A, 1);
	msDouble meas_result_avg_B(pin.QTMP_CH_B, 1);
	msDouble meas(pin_group.QTMP_CH);

	msInt status_A(pin.QTMP_CH_A, 1);
	msInt status_B(pin.QTMP_CH_B, 1);
	double timeout = 100e-3;
	int subtest_number = 1;

	TIME_ARM_HANDLE_t arming_A_fall, arming_A_rise;
	TIME_ARM_HANDLE_t arming_B_fall, arming_B_rise;
	TIME_ARM_HANDLE_t arming_T_fall, arming_T_rise;
	hw.time->reset();
	hw.QTMP->initialize(alias.QTMP_12);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings();
	hw.ddp->set_data_format(pin_group.DDP_CH1_Group, NRZ);

	//set up paths
	hw.time->set_path_high_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
	//setup arming configs
	hw.time->config_arm_source(pin.QTMP_CH_A, vol-arm_pre_level, vol_hyst, TIME_SLOPE_NEGATIVE, arming_A_fall);
	hw.time->config_arm_source(pin.QTMP_CH_A, voh+arm_pre_level, voh_hyst, TIME_SLOPE_POSITIVE, arming_A_rise);
	hw.time->config_arm_source(pin.QTMP_CH_B, vol-arm_pre_level, vol_hyst, TIME_SLOPE_NEGATIVE, arming_B_fall);
	hw.time->config_arm_source(pin.QTMP_CH_B, voh+arm_pre_level, voh_hyst, TIME_SLOPE_POSITIVE, arming_B_rise);
	hw.time->config_arm_source(pin.QTMP_CH_TRIG, vol-arm_pre_level, vol_hyst, TIME_SLOPE_NEGATIVE, arming_T_fall);
	hw.time->config_arm_source(pin.QTMP_CH_TRIG, voh+arm_pre_level, vol_hyst, TIME_SLOPE_POSITIVE, arming_T_rise);

	hw.time->connect(pin_group.QTMP_CH);
	hw.time->set_absolute_threshold_mode(pin_group.QTMP_CH);
	hw.time->abort(pin_group.QTMP_AB);
	UF.Timer.Delay(10e-3);

	period = 1.0 / 32e6;
	frequency = 32.0;//MHz
	sprintf(label_name,"sqa_32MHz_pulsewidth_start");
	setup_DDP(CLOCK_32MHZ);
	hw.time->set_path_low_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
	hw.time->set_filter_none(pin_group.QTMP_CH);
	llimit = 0;
	hlimit = 10e-9;

	hw.time->setup_holdoff_counts(pin_group.QTMP_AB,0);
	hw.time->setup_holdoff_times(pin_group.QTMP_AB,0);
	UF.Timer.Delay(5e-3);

		//*************************************************************************
		// self arming 2
		//*************************************************************************
		hw.time->setup_start_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_POSITIVE, vol_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_POSITIVE, voh_hyst);
		hw.time->setup_rise_time_measurement(pin.QTMP_CH_A, num_avg);
		hw.ddp->start_pattern(patt_path, label_name);
		hw.time->arm(pin.QTMP_CH_A, arming_A_fall);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_A, meas_result_avg_A, timeout,status_A);
		set_CPU_flag();//stop looping pattern halts

		//********************************************
		//datalog results 
		START_SERIALIZATION
			UF.DataLog.SetSubtestNote(subtest_number, SiteI, "QTMPA");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
		END_SERIALIZATION
			UF.DataLog.smartDatalog(meas_result_avg_A, POWER_NANO, subtest_number++, pin.QTMP_CH_A); 
		/////////////////////////////////////////////////////////////////////

		//*************************************************************************
		// arm on other pin(B) 3
		//*************************************************************************
		hw.time->setup_start_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_POSITIVE, vol_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_POSITIVE, voh_hyst);
		hw.time->setup_rise_time_measurement(pin.QTMP_CH_A, num_avg);
		hw.ddp->start_pattern(patt_path, label_name);
		hw.time->arm(pin.QTMP_CH_A, arming_B_fall);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_A, meas_result_avg_A, timeout, status_A);
		set_CPU_flag();//stop looping pattern halts
		//********************************************
		//datalog results 
		START_SERIALIZATION
			UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPA");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
		END_SERIALIZATION
			UF.DataLog.smartDatalog(meas_result_avg_A, POWER_NANO, subtest_number++, pin.QTMP_CH_A); 
		/////////////////////////////////////////////////////////////////////
		//*************************************************************************
		//  arm on trigger 4
		//*************************************************************************
		hw.time->setup_start_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_POSITIVE, vol_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_POSITIVE, voh_hyst);
		hw.time->setup_rise_time_measurement(pin.QTMP_CH_A, num_avg);
		hw.ddp->start_pattern(patt_path, label_name);
		hw.time->arm(pin.QTMP_CH_A, arming_T_fall);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_A, meas_result_avg_A, timeout, status_A);
		set_CPU_flag();//stop looping pattern halts
		//********************************************
		//datalog results 
		START_SERIALIZATION
			UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPA");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
		END_SERIALIZATION
			UF.DataLog.smartDatalog(meas_result_avg_A, POWER_NANO, subtest_number++, pin.QTMP_CH_A); 
		/////////////////////////////////////////////////////////////////////


		///arm mode self arm falling arming rising 7
		hw.time->setup_start_trigger(pin_group.QTMP_CH,voh, TIME_SLOPE_NEGATIVE, voh_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH,vol, TIME_SLOPE_NEGATIVE, vol_hyst);
		hw.time->setup_fall_time_measurement(pin.QTMP_CH_A,num_avg);
		hw.ddp->start_pattern(patt_path,label_name);
		hw.time->arm(pin.QTMP_CH_A,arming_A_rise);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_A,meas_result_avg_A,timeout,status_A);
		set_CPU_flag();//stop looping pattern halts

		//********************************************
		//datalog results  
			START_SERIALIZATION
		UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPA");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
			END_SERIALIZATION
		UF.DataLog.smartDatalog(meas_result_avg_A, POWER_NANO, subtest_number++, pin.QTMP_CH_A); 

		/////////////////////////////////////////////////////////////////////
		//*************************************************************************
		// arm on other pin(B) 8
		//*************************************************************************
		///falling arming falling B
		hw.time->setup_start_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_NEGATIVE, voh_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_NEGATIVE, vol_hyst);
		hw.time->setup_fall_time_measurement(pin.QTMP_CH_A,num_avg);
		hw.ddp->start_pattern(patt_path,label_name);
		hw.time->arm(pin.QTMP_CH_A,arming_B_rise);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_A,meas_result_avg_A, timeout, status_A);
		set_CPU_flag();//stop looping pattern halts
		//********************************************
		//datalog results 

			START_SERIALIZATION
		UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPA");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
			END_SERIALIZATION
		UF.DataLog.smartDatalog(meas_result_avg_A, POWER_NANO, subtest_number++, pin.QTMP_CH_A); 
		/////////////////////////////////////////////////////////////////////
		//*************************************************************************
		//  arm on trigger 9
		//*************************************************************************
		///falling arming rising Trigger
		hw.time->setup_start_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_NEGATIVE, voh_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_NEGATIVE, vol_hyst);
		hw.time->setup_fall_time_measurement(pin.QTMP_CH_A, num_avg);
		hw.ddp->start_pattern(patt_path,label_name);
		hw.time->arm(pin.QTMP_CH_A,arming_T_rise);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_A, meas_result_avg_A, timeout, status_A);
		set_CPU_flag();//stop looping pattern halts
		//********************************************
		//datalog results 
			START_SERIALIZATION
		UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPA");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
			END_SERIALIZATION
		UF.DataLog.smartDatalog(meas_result_avg_A, POWER_NANO, subtest_number++, pin.QTMP_CH_A); 
		/////////////////////////////////////////////////////////////////////


		//*********************************************************************************
		//TEST QTMP CHANNEL B
		//*********************************************************************************
		//*************************************************************************
		// arm immediately 11
		//*************************************************************************
		//setup measurement rising arm immediately
		hw.time->setup_start_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_POSITIVE, vol_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_POSITIVE, voh_hyst);
		hw.time->setup_rise_time_measurement(pin.QTMP_CH_B,1);

		//*************************************************************************
		// self arming 12
		//*************************************************************************
		///rising arming falling

		hw.time->setup_start_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_POSITIVE, vol_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_POSITIVE, voh_hyst);
		hw.time->setup_rise_time_measurement(pin.QTMP_CH_B, num_avg);
		hw.ddp->start_pattern(patt_path,label_name);
		hw.time->arm(pin.QTMP_CH_B,arming_B_fall);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_B,meas_result_avg_B, timeout, status_B);
		set_CPU_flag();//stop looping pattern halts

		//********************************************
		//datalog results 
			START_SERIALIZATION
		UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPB");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
			END_SERIALIZATION
		UF.DataLog.smartDatalog(meas_result_avg_B, POWER_NANO, subtest_number++, pin.QTMP_CH_B); 
		/////////////////////////////////////////////////////////////////////

		//*************************************************************************
		// arm on other pin(A) 13
		//*************************************************************************
		///rising arming falling
		hw.time->setup_start_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_POSITIVE, vol_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_POSITIVE, voh_hyst);
		hw.time->setup_rise_time_measurement(pin.QTMP_CH_B, num_avg);
		hw.ddp->start_pattern(patt_path,label_name);
		hw.time->arm(pin.QTMP_CH_B,arming_A_fall);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_B,meas_result_avg_B, timeout, status_B);
		set_CPU_flag();//stop looping pattern halts
		//********************************************
		//datalog results 
			START_SERIALIZATION
		UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPB");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
			END_SERIALIZATION
		UF.DataLog.smartDatalog(meas_result_avg_B, POWER_NANO, subtest_number++, pin.QTMP_CH_B); 
		/////////////////////////////////////////////////////////////////////
		//*************************************************************************
		//  arm on trigger 14
		//*************************************************************************
		///rising arming falling
		hw.time->setup_start_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_POSITIVE, vol_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_POSITIVE, voh_hyst);
		hw.time->setup_rise_time_measurement(pin.QTMP_CH_B, num_avg);
		hw.ddp->start_pattern(patt_path,label_name);
		hw.time->arm(pin.QTMP_CH_B,arming_T_fall);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_B,meas_result_avg_B, timeout, status_B);
		set_CPU_flag();//stop looping pattern halts
		//********************************************
		//datalog results 
			START_SERIALIZATION
		UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPB");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
			END_SERIALIZATION
		UF.DataLog.smartDatalog(meas_result_avg_B, POWER_NANO, subtest_number++, pin.QTMP_CH_B); 

		///arm mode self arm falling arming rising 17
		hw.time->setup_start_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_NEGATIVE, voh_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_NEGATIVE, vol_hyst);
		hw.time->setup_fall_time_measurement(pin.QTMP_CH_B,num_avg);
		hw.ddp->start_pattern(patt_path,label_name);
		hw.time->arm(pin.QTMP_CH_B,arming_B_rise);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_B,meas_result_avg_B,timeout,status_B);
		set_CPU_flag();//stop looping pattern halts

		//********************************************
		//datalog results  
			START_SERIALIZATION
		UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPB");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
			END_SERIALIZATION
		UF.DataLog.smartDatalog(meas_result_avg_B, POWER_NANO, subtest_number++, pin.QTMP_CH_B); 

		/////////////////////////////////////////////////////////////////////
		//*************************************************************************
		// arm on other pin(A) 18
		//*************************************************************************
		///falling arming falling A
		hw.time->setup_start_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_NEGATIVE, voh_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_NEGATIVE, vol_hyst);
		hw.time->setup_fall_time_measurement(pin.QTMP_CH_B,num_avg);
		hw.ddp->start_pattern(patt_path,label_name);
		hw.time->arm(pin.QTMP_CH_B,arming_A_rise);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_B,meas_result_avg_B, timeout, status_B);
		set_CPU_flag();//stop looping pattern halts
		//********************************************
		//datalog results 
			START_SERIALIZATION
		UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPB");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
			END_SERIALIZATION
		UF.DataLog.smartDatalog(meas_result_avg_B, POWER_NANO, subtest_number++, pin.QTMP_CH_B); 
		/////////////////////////////////////////////////////////////////////
		//*************************************************************************
		//  arm on trigger 19
		//*************************************************************************
		///falling arming rising Trigger
		hw.time->setup_start_trigger(pin_group.QTMP_CH,voh,TIME_SLOPE_NEGATIVE,voh_hyst);
		hw.time->setup_stop_trigger(pin_group.QTMP_CH,vol,TIME_SLOPE_NEGATIVE,vol_hyst);
		hw.time->setup_fall_time_measurement(pin.QTMP_CH_B,num_avg);
		hw.ddp->start_pattern(patt_path,label_name);
		hw.time->arm(pin.QTMP_CH_B,arming_T_rise);
		set_CPU_flag();//activate pattern looping
		hw.time->read(pin.QTMP_CH_B,meas_result_avg_B,timeout,status_B);
		set_CPU_flag();//stop looping pattern halts
		//********************************************
		//datalog results 
			START_SERIALIZATION
		UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPB");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
			END_SERIALIZATION
		UF.DataLog.smartDatalog(meas_result_avg_B, POWER_NANO, subtest_number++, pin.QTMP_CH_B); 
		/////////////////////////////////////////////////////////////////////


	hw.time->disconnect(pin_group.QTMP_CH);
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect(	pin_group.DDP_CH1_Group);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.QTMP->initialize(alias.QTMP_12);
	hw.DPC->initialize(alias.DPC_16);
	hw.DSQ->initialize(alias.DSQ);

}
