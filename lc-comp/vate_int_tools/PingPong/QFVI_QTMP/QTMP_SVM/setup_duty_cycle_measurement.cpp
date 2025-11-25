//==============================================================================
// setup_duty_cycle_measurement.cpp (User function)
//
//	void setup_duty_cycle_measurement_user_init(test_function& func)
//	void setup_duty_cycle_measurement(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "setup_duty_cycle_measurement.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void setup_duty_cycle_measurement_user_init(test_function& func)
{
	setup_duty_cycle_measurement_params *ours;
	ours = (setup_duty_cycle_measurement_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void setup_duty_cycle_measurement(test_function& func)
{
	// The two lines below must be the first two in the function.
	setup_duty_cycle_measurement_params *ours;
	ours = (setup_duty_cycle_measurement_params *)func.params;

	int path = 0;
	const char	*patt_path	= "Data_Files\\Patterns\\qtmp_test_patterns.do";
	//char* start_label = NULL;
	char label_name[128];
	//char subtest_comment[128];
	double period,frequency;
	msDouble VminChannel(pin_group.QTMP_CH);
	msDouble VmaxChannel(pin_group.QTMP_CH);
	VminChannel = -2.5;
	VmaxChannel = 2.5;

	double voh =   1.05; 
	double vol =   1.05; 
	double voh_hyst = 0.02;
	double vol_hyst = 0.02;
	UINT32 num_avg  =  10;
	double arm_pre_level = 0.02;
	double llimit;
	double hlimit;
	msDouble meas_result_avg_A(pin.QTMP_CH_A,1);
	msDouble meas_result_avg_B(pin.QTMP_CH_B,1);
	msDouble meas(pin_group.QTMP_CH);
	msDouble ms_frequency(pin_group.QTMP_CH);
	msInt status_A(pin.QTMP_CH_A,1);
	msInt status_B(pin.QTMP_CH_B,1);
	double timeout = 100e-3;
	int subtest_number = 1;

	hw.time->reset();
	hw.QTMP->initialize(alias.QTMP_12);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings();
	hw.ddp->set_data_format(pin_group.DDP_CH1_Group, RZ);
	//set up paths
	hw.time->set_path_high_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path

	hw.time->connect(pin_group.QTMP_CH);
	hw.time->set_absolute_threshold_mode(pin_group.QTMP_CH);
	hw.time->abort(pin_group.QTMP_AB);

	period = 1.0/32e6;
	frequency = 32e6; //Hz
	sprintf(label_name,"qtmp_clk_32MHz_start");
	setup_DDP(CLOCK_32MHZ);
	hw.time->set_path_low_z(pin_group.QTMP_CH,VminChannel,VmaxChannel); //Direct path
	hw.time->set_filter_none(pin_group.QTMP_CH);

	//setup limits for datalog
	llimit = 50;
	hlimit = 60;
	ms_frequency = frequency/2;
	hw.time->setup_holdoff_counts(pin_group.QTMP_AB, 0);
	hw.time->setup_holdoff_times(pin_group.QTMP_AB, 0);
	UF.Timer.Delay(5e-3);
	//*********************************************************************************
	//TEST QTMP CHANNEL A
	//*********************************************************************************
	//setup frequency measurement rising arm immediately
	//setup start and stop conditions
	hw.time->setup_start_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_POSITIVE, voh_hyst);
	hw.time->setup_stop_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_NEGATIVE, vol_hyst);
	hw.time->setup_duty_cycle_measurement(pin.QTMP_CH_A, ms_frequency, num_avg);
	meas_result_avg_A = 0;
	//start measurement immediately
	hw.ddp->start_pattern(patt_path,label_name);
	set_CPU_flag(); //activate pattern looping
	hw.time->arm_immediate(pin.QTMP_CH_A);
	hw.time->read(pin.QTMP_CH_A,meas_result_avg_A, timeout, status_A);
	set_CPU_flag(); //stop looping pattern halts
	if(status_A != 0)
	{
		hw.time->abort(pin.QTMP_CH_A);
	}
	//********************************************
	//datalog results -  positive 
	//********************************************
		START_SERIALIZATION
	UF.DataLog.SetSubtestNote(subtest_number,SiteI,"QTMPA");
	UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
		END_SERIALIZATION
	UF.DataLog.smartDatalog(meas_result_avg_A, POWER_UNIT, subtest_number++, pin.QTMP_CH_A); 


	hw.time->disconnect(pin_group.QTMP_CH);
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect(	pin_group.DDP_CH1_Group);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.QTMP->initialize(alias.QTMP_12);
	hw.DPC->initialize(alias.DPC_16);
	hw.DSQ->initialize(alias.DSQ);
}
