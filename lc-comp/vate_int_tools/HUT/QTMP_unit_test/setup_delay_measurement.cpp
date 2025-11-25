//==============================================================================
// setup_delay_measurement.cpp (User function)
//
//	void setup_delay_measurement_user_init(test_function& func)
//	void setup_delay_measurement(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "setup_delay_measurement.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void setup_delay_measurement_user_init(test_function& func)
{
	setup_delay_measurement_params *ours;
	ours = (setup_delay_measurement_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void setup_delay_measurement(test_function& func)
{
	// The two lines below must be the first two in the function.
	setup_delay_measurement_params *ours;
	ours = (setup_delay_measurement_params *)func.params;


	int path = 0;
	const char	*patt_path	= "Data_Files\\Patterns\\qtmp_test_patterns.do";
	char label_name[128];
	double period,frequency;
	msDouble VminChannel(pin_group.QTMP_CH);
	msDouble VmaxChannel(pin_group.QTMP_CH);
	VminChannel = -2.5;
	VmaxChannel = 2.5;

	double voh =   1.25; 
	double vol =   1.25; 
	double voh_hyst = 0.02;
	double vol_hyst = 0.02;
	UINT32 num_avg  =  10;
	double arm_pre_level = 0.025;
	double llimit3, hlimit3;

	msDouble meas_result_avg_B(pin.QTMP_CH_B,1);
	msDouble ms_frequency(pin_group.QTMP_CH);
	msInt status_B(pin.QTMP_CH_B,1);
	double timeout = 100e-3;
	int subtest_number = 1;

	TIME_ARM_HANDLE_t arming_A_fall,arming_A_rising;

	hw.time->reset();
	hw.QTMP->initialize(alias.QTMP_12);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings();
	hw.ddp->set_data_format(pin_group.DDP_CH1_Group, NRZ);
	hw.time->set_path_high_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
	hw.time->config_arm_source(pin.QTMP_CH_A,voh+arm_pre_level,voh_hyst,TIME_SLOPE_POSITIVE,arming_A_rising);
	hw.time->connect(pin_group.QTMP_CH);
	hw.time->set_absolute_threshold_mode(pin_group.QTMP_CH);
	hw.time->abort(pin_group.QTMP_AB);

	period = 1.0 / 32e6;
	frequency = 32e6;
	sprintf(label_name,"sqa_32MHz_delay_start");
	setup_DDP(CLOCK_32MHZ);
	hw.time->set_path_low_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
	hw.time->set_filter_none(pin_group.QTMP_CH);

	llimit3 = (50.0 * period) * 0.98;
	hlimit3 = (50.0 * period) * 1.02;

	ms_frequency = frequency/2;
	hw.time->setup_holdoff_counts(pin_group.QTMP_AB,0);
	hw.time->setup_holdoff_times(pin_group.QTMP_AB,0);
	UF.Timer.Delay(5e-3);

	hw.time->setup_start_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_NEGATIVE, voh_hyst);
	hw.time->setup_stop_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_POSITIVE, vol_hyst);
	hw.time->setup_delay_measurement(pin.QTMP_CH_A, pin.QTMP_CH_B, 1);
	meas_result_avg_B = 0;

	hw.ddp->start_pattern(patt_path,label_name);
	hw.time->arm(pin.QTMP_CH_B, arming_A_rising);
	set_CPU_flag();
	hw.time->read(pin.QTMP_CH_B, meas_result_avg_B, timeout, status_B);
	set_CPU_flag();
	if(status_B != 0)
	{
		hw.time->abort(pin.QTMP_CH_B);
	}
		//********************************************
		//datalog results  
		START_SERIALIZATION
	UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPB");
	UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit3, hlimit3);
		END_SERIALIZATION
	UF.DataLog.smartDatalog(meas_result_avg_B, POWER_MICRO, subtest_number++, pin.QTMP_CH_B); 


	hw.time->disconnect(pin_group.QTMP_CH);
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect(	pin_group.DDP_CH1_Group);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.QTMP->initialize(alias.QTMP_12);
	hw.DPC->initialize(alias.DPC_16);
	hw.DSQ->initialize(alias.DSQ);
}
