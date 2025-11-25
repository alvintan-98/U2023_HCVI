//==============================================================================
// save_event_times_vcd.cpp (User function)
//
//	void save_event_times_vcd_user_init(test_function& func)
//	void save_event_times_vcd(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "save_event_times_vcd.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void save_event_times_vcd_user_init(test_function& func)
{
	save_event_times_vcd_params *ours;
	ours = (save_event_times_vcd_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void save_event_times_vcd(test_function& func)
{
	// The two lines below must be the first two in the function.
	save_event_times_vcd_params *ours;
	ours = (save_event_times_vcd_params *)func.params;


	const char *patt_path = "Data_Files\\Patterns\\qtmp_test_patterns.do";
	char label_name[128];
	char file_name_vcd[256];
	char* vate_base = getenv("CSC_VATE_BASE");
	sprintf(file_name_vcd, "%s\\Users\\Lists\\QTMP_unit_test\\Datalog\\QTMP_unit_test.vcd", vate_base);

	msDouble VminChannel(pin_group.QTMP_CH);
	msDouble VmaxChannel(pin_group.QTMP_CH);
	VminChannel = -2.5;
	VmaxChannel = 2.5;
	double voh =   2.5*0.5;
	double vol =   2.5*0.5;
	msDouble freq(pin.QTMP_CH_A);

	msInt status_A(pin.QTMP_CH_A,1);
	msDouble meas_result_avg_A(pin.QTMP_CH_A, 1);

	hw.time->connect(pin_group.QTMP_CH);
	hw.time->set_absolute_threshold_mode(pin_group.QTMP_CH);
	hw.time->abort(pin_group.QTMP_AB);
	hw.time->set_path_low_z(pin_group.QTMP_CH, VminChannel, VmaxChannel);
	hw.time->set_filter_none(pin_group.QTMP_CH);
	hw.time->setup_start_trigger(pin_group.QTMP_CH, vol, TIME_SLOPE_POSITIVE, 0.02);
	hw.time->setup_stop_trigger(pin_group.QTMP_CH, voh, TIME_SLOPE_POSITIVE, 0.02);
	hw.time->setup_event_capture(pin.QTMP_CH_A, CET_MODE_ABSOLUTE, freq, 2);

	////////////////////// ddp
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings();
	hw.ddp->set_data_format(pin_group.DDP_CH1_Group, NRZ);
	sprintf(label_name, "sqa_32MHz_pulsewidth_start");
	setup_DDP(CLOCK_1MHZ);//////////////////////////
	////////////////////// ddp

	hw.ddp->start_pattern(patt_path, label_name);
	hw.time->arm_immediate(pin.QTMP_CH_A);
	set_CPU_flag(); //activate pattern looping
	hw.time->read(pin.QTMP_CH_A, meas_result_avg_A, 3, status_A);
	set_CPU_flag(); //deactivate pattern looping
	hw.time->save_capture_vcd(pin.QTMP_CH_A, file_name_vcd, true);

	//MessageBox(0, "check .sav & .vcd files in ..Users\\Lists\\QTMP_unit_test\\Datalog", "save_event_times_vcd()", MB_TOPMOST);

	hw.QTMP->initialize(alias.QTMP_12);
	hw.DPC->initialize(alias.DPC_16);
}
