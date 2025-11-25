//==============================================================================
// BenchMark_DDP.cpp (User function)
//
//	void BenchMark_DDP_user_init(test_function& func)
//	void BenchMark_DDP(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "BenchMark_DDP.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************
const double INVALID_DATA = -999.999;

void BenchMark_DDP_user_init(test_function& func)
{
	BenchMark_DDP_params *ours;
	ours = (BenchMark_DDP_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void BenchMark_DDP(test_function& func)
{
	// The two lines below must be the first two in the function.
	BenchMark_DDP_params *ours;
	ours = (BenchMark_DDP_params *)func.params;

	bool	cleanup = false;		//for wait_pattern_event API

	double time_ddp[DDP_API_COUNT];

	for(int i = 0; i < DDP_API_COUNT; i++)
		time_ddp[i] = INVALID_DATA;

	TimeMarker_t tm = 0;
	double elapsed_time = 0.0;

	update_factor_out();

	int iCount = 0;
	UF.Flow.GetSubtestCount(iCount);
	if (iCount != DDP_API_COUNT)
	MessageBox(0, "Number of subtests differs from number of enum items.", "DDP Benchmarking", MB_OK);

	//  1. Reset API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset], POWER_UNIT, DDP_API_reset + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->disable();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_disable] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_disable], POWER_UNIT, DDP_API_disable + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->enable();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_enable] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_enable], POWER_UNIT, DDP_API_enable + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_defaults();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_defaults] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_defaults], POWER_UNIT, DDP_API_set_defaults + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset_sequencer();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset_sequencer] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset_sequencer], POWER_UNIT, DDP_API_reset_sequencer + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset_dtmu();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset_dtmu] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset_dtmu], POWER_UNIT, DDP_API_reset_dtmu + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->high_z();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_high_z] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_high_z], POWER_UNIT, DDP_API_high_z + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset_clocks();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset_clocks] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset_clocks], POWER_UNIT, DDP_API_reset_clocks + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset_timing();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset_timing] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset_timing], POWER_UNIT, DDP_API_reset_timing + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset_levels();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset_levels] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset_levels], POWER_UNIT, DDP_API_reset_levels + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset_pmu();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset_pmu] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset_pmu], POWER_UNIT, DDP_API_reset_pmu + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset_pmu(pin.DD_CH1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset_pmu_PIN] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset_pmu_PIN], POWER_UNIT, DDP_API_reset_pmu_PIN + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset_keep_alive();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset_keep_alive] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset_keep_alive], POWER_UNIT, DDP_API_reset_keep_alive + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->reset_fails();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_reset_fails] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_reset_fails], POWER_UNIT, DDP_API_reset_fails + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->stop();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_stop] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_stop], POWER_UNIT, DDP_API_stop + 1, 1);
	
	//  9.3 Pattern Management API

	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char dir_pattern[20]= {"Patterns\\"};
	char patt_path[180] = "";
	char patt_list[180] = "";

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);

	strcat(proj_path, dir_name);
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);
	strcat(patt_list, proj_path);
	strcat(patt_list, dir_pattern);
	strcat(patt_list, ours->list_file);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_pattern_list(patt_list);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_pattern_list] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_pattern_list], POWER_UNIT, DDP_API_load_pattern_list + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->unload_pattern_list(patt_list);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_unload_pattern_list] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_unload_pattern_list], POWER_UNIT, DDP_API_unload_pattern_list + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_pattern(patt_path);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_pattern] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_pattern], POWER_UNIT, DDP_API_load_pattern + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->select_pattern(patt_path);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_select_pattern] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_select_pattern], POWER_UNIT, DDP_API_select_pattern + 1, 1);

	char levels_path[180]	= "";

	strcat(levels_path, proj_path); 
	strcat(levels_path, ours->levels_file);

	//  3. Levels API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->fetch_level_definitions(levels_path);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_fetch_level_definitions] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_fetch_level_definitions], POWER_UNIT, DDP_API_fetch_level_definitions + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_levels(pin_group.Drive_Pins,"Drive_Pins");	
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_levels] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_levels], POWER_UNIT, DDP_API_set_levels + 1, 1);

	hw.ddp->set_levels(pin_group.Compare_Pins,"Compare_Pins"); 

	//  6. Timing api

	char timing_file[100]	= "",
		 timing_setup[30]	= "",
		 tset_name[30]		= "",
		 timing_path[180]	= "";

	sprintf(timing_file, "%s", ours->timing_file);
	sprintf(timing_setup, "%s", ours->timing_setup);
	sprintf(tset_name, "%s", ours->timeset_name);

	strcat(timing_path, proj_path); 
	strcat(timing_path, timing_file);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->fetch_timing_definitions(timing_path);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_fetch_timing_definitions] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_fetch_timing_definitions], POWER_UNIT, DDP_API_fetch_timing_definitions + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_timing(patt_path,timing_setup);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_timing] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_timing], POWER_UNIT, DDP_API_set_timing + 1, 1);

	//  3. Clock API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->disable_loadboard_clocks();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_disable_loadboard_clocks] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_disable_loadboard_clocks], POWER_UNIT, DDP_API_disable_loadboard_clocks + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->enable_loadboard_clocks();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_enable_loadboard_clocks] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_enable_loadboard_clocks], POWER_UNIT, DDP_API_enable_loadboard_clocks + 1, 1);

	// 2. Connect/Disconnect API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->connect();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_connect] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_connect], POWER_UNIT, DDP_API_connect + 1, 1);

	UF.Timer.Delay(0.0);

	// 9.4 History RAM API

	UINT32 failure_count, cycles, stop_vect;
	bool p_flag;
	msBool f_flag(pin.DummyPin);
	msUInt pin_f_count(pin_group.Compare_Pins);
	double p_time = 10*1e-6;

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;

	hist_mode = HISTORY_LOG_ALL_CYCLES;

	char label_name[30] = "";
	sprintf(label_name, "%s", ours->label_name);

	char start_label[30] = "";
	char stop_label[30] = "";
	sprintf(start_label, "%s", ours->start_label_name);
	sprintf(stop_label, "%s", ours->stop_label_name);

	INT32 label_offset = 0;
	short offset_vector = 0;
	UINT32	 cycle_count		= 7;
	bool	 roll_over	 		= false;

	roll_over = FALSE; 
	fail_mode = CONTINUE_ON_FAIL;
	char vcd_file[180] = "";
	strcat(vcd_file, proj_path);
	strcat(vcd_file, "Waveforms\\");


    UINT32 vector = 5;
    UINT16 locationBufSize = 100;
    char location[100];
    UINT16 locationLength = 100;
    UINT16 opcodeBufSize = 100;
    char opcode[100];
    UINT16 opcodeLength = 100;
    UINT16 timesetBufSize = 128;
    char timeset[128];  
    UINT16 timesetLength = 100;

    UINT16 pattern_pin_index = 0;
    UINT16 bufsize = 128;
    char buffer[128] = {0};
    UINT16 pinNameLength = 10;
    UINT16 pinIndex = 0;

	bool c1 = true;
	bool c2 = true;
	bool s1 = true;
	bool s2 = true;

	cleanup = false;
	const char* label = start_label;

	INT32 labelOffset = 0;
	UINT32 cycleCount = 0;
	UINT32 hram_index_data = 0;
	UINT32 vectorNumber = 0;
	UINT16 labelLength= 0;
	UINT32 loopCount = 0;
	msUInt flags(pin_group.Compare_Pins);

	flags = 0;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_history_mode(hist_mode, roll_over);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_history] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_history], POWER_UNIT, DDP_API_set_history + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_history_trigger(patt_path, label_name, offset_vector);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_history_trigger_FILE] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_history_trigger_FILE], POWER_UNIT, DDP_API_set_history_trigger_FILE + 1, 1);

	cycle_count = 2;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_history_trigger(cycle_count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_history_trigger_CYCLE_COUNT] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_history_trigger_CYCLE_COUNT], POWER_UNIT, DDP_API_set_history_trigger_CYCLE_COUNT + 1, 1);

	//  9.5 Pattern Execution Results

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->mask_fails(pin_group.Compare_Pins);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_mask_fails] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_mask_fails], POWER_UNIT, DDP_API_mask_fails + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->unmask_fails(pin_group.Compare_Pins);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_unmask_fails] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_unmask_fails], POWER_UNIT, DDP_API_unmask_fails + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->clear_fails(pin_group.Compare_Pins);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_clear_fails] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_clear_fails], POWER_UNIT, DDP_API_clear_fails + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_fail_mode(fail_mode);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_fail_mode] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_fail_mode], POWER_UNIT, DDP_API_set_fail_mode + 1, 1);

	// 9.3 Pattern Execution API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->start_pattern(patt_path, label_name); 
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_start_pattern] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_start_pattern], POWER_UNIT, DDP_API_start_pattern + 1, 1);

	hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	//  9.5 Pattern Result API
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_pattern_execution_state(exec);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pattern_execution_state] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pattern_execution_state], POWER_UNIT, DDP_API_get_pattern_execution_state + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->define_func_dlog_char('0',COMPARE_PASSED,'X');
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_define_func_dlog_char] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_define_func_dlog_char], POWER_UNIT, DDP_API_define_func_dlog_char + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->did_pattern_pass(p_flag);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_did_pattern_pass] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_did_pattern_pass], POWER_UNIT, DDP_API_did_pattern_pass + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_pattern_fail_count(failure_count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pattern_fail_count] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pattern_fail_count], POWER_UNIT, DDP_API_get_pattern_fail_count + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->did_pattern_fail(f_flag);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_did_pattern_fail] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_did_pattern_fail], POWER_UNIT, DDP_API_did_pattern_fail + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_pin_fail_count(pin_f_count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pin_fail_count] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pin_fail_count], POWER_UNIT, DDP_API_get_pin_fail_count + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	if (ours->online)
		hw.ddp->get_pattern_stop_vector_number(stop_vect);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pattern_stop_vector_number] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pattern_stop_vector_number], POWER_UNIT, DDP_API_get_pattern_stop_vector_number + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_pattern_cycle_count(cycles);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pattern_cycle_count] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pattern_cycle_count], POWER_UNIT, DDP_API_get_pattern_cycle_count + 1, 1);

	msUInt first_fail(pin.DummyPin);
	msChar dlog_data(pin_group.Compare_Pins);
	msUInt first_cyc_fail(pin.DummyPin), first_loop_count(pin.DummyPin), hram_index(pin.DummyPin);
	msUInt seq_flags(pin_group.Compare_Pins);
	msChar func_dlog_info(pin_group.Compare_Pins);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->read_pattern_result(f_flag, first_fail, dlog_data, first_cyc_fail, first_loop_count, seq_flags, hram_index);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_read_pattern_result] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_read_pattern_result], POWER_UNIT, DDP_API_read_pattern_result + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	if (ours->online)
		hw.ddp->save_pattern_results_vcd(cycles, vcd_file, true, vcd_file);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_save_pattern_results_vcd_WAVE_LENGTH] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_save_pattern_results_vcd_WAVE_LENGTH], POWER_UNIT, DDP_API_save_pattern_results_vcd_WAVE_LENGTH + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	if (ours->online)
		hw.ddp->save_pattern_results_vcd(vcd_file, true, vcd_file);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_save_pattern_results_vcd] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_save_pattern_results_vcd], POWER_UNIT, DDP_API_save_pattern_results_vcd + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
    hw.ddp->get_pattern_source_info(vector, locationBufSize, location, locationLength, opcodeBufSize, opcode, opcodeLength, timesetBufSize, timeset, timesetLength);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pattern_source_info] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pattern_source_info], POWER_UNIT, DDP_API_get_pattern_source_info + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
    hw.ddp->get_pattern_pin_info(patt_path, pattern_pin_index, bufsize, buffer, pinNameLength, pinIndex);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pattern_pin_info] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pattern_pin_info], POWER_UNIT, DDP_API_get_pattern_pin_info + 1, 1);

	//  9.3 Pattern Management API
	//  Modifying Patterns

	strcpy(opcode, "nop");
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_vector_opcode(patt_path, opcode, label_name);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_vector_opcode] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_vector_opcode], POWER_UNIT, DDP_API_set_vector_opcode + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_vector_timeset(patt_path, tset_name, label_name);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_vector_timeset] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_vector_timeset], POWER_UNIT, DDP_API_set_vector_timeset + 1, 1);

	const char* pin_data = "NRZ";
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_vector_pindata(pin.DD_CH1, patt_path, pin_data, label_name);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_vector_pindata] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_vector_pindata], POWER_UNIT, DDP_API_set_vector_pindata + 1, 1);

	msChar pin_data_SMARTVAR(pin.DD_CH1);
	pin_data_SMARTVAR = 'T';
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_vector_pindata(pin.DD_CH1, patt_path, pin_data, label_name);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_vector_pindata_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_vector_pindata_SMARTVAR], POWER_UNIT, DDP_API_set_vector_pindata_SMARTVAR + 1, 1);

	const char* sdm_pattern = "0000";
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_serial_match(sdm_pattern);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_serial_match] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_serial_match], POWER_UNIT, DDP_API_set_serial_match + 1, 1);

	//  9.3 Pattern Execution

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_cpu_flag(c1, c2);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_cpu_flag] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_cpu_flag], POWER_UNIT, DDP_API_set_cpu_flag + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_seq_flag(s1, s2);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_seq_flag] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_seq_flag], POWER_UNIT, DDP_API_get_seq_flag + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->clear_seq_flag(s1, s2);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_clear_seq_flag] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_clear_seq_flag], POWER_UNIT, DDP_API_clear_seq_flag + 1, 1);

	UINT16 rcode;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_pattern_to_cpu_message(rcode);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pattern_to_cpu_message] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pattern_to_cpu_message], POWER_UNIT, DDP_API_get_pattern_to_cpu_message + 1, 1);

	hw.ddp->halt_pattern();
	UF.Timer.Delay(10.0e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->start_pattern(patt_path, start_label);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_start_pattern_START] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_start_pattern_START], POWER_UNIT, DDP_API_start_pattern_START + 1, 1);

	hw.ddp->halt_pattern();
	UF.Timer.Delay(10.0e-3);

	hw.ddp->set_pattern_pause(patt_path, "break_free", label_offset);
	hw.ddp->enable_pattern_pause_locations();
	hw.ddp->set_pattern_jump_indirect_target(patt_path, "go_here");
	hw.ddp->start_pattern(patt_path, "jump_idr");
	hw.ddp->wait_pattern_event(cleanup, exec, p_time);
	hw.ddp->get_pattern_execution_state(exec);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->single_step_pattern();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_single_step_pattern] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_single_step_pattern], POWER_UNIT, DDP_API_single_step_pattern + 1, 1);

	hw.ddp->halt_pattern();
	UF.Timer.Delay(10.0e-3);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->start_pattern(patt_path, start_label, stop_label, label_offset);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_start_pattern_START_STOP] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_start_pattern_START_STOP], POWER_UNIT, DDP_API_start_pattern_START_STOP + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->halt_pattern();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_halt_pattern] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_halt_pattern], POWER_UNIT, DDP_API_halt_pattern + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->clear_pattern_pause(patt_path, label);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_clear_pattern_pause] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_clear_pattern_pause], POWER_UNIT, DDP_API_clear_pattern_pause + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_pattern_pause(patt_path, label, 3);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_pattern_pause] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_pattern_pause], POWER_UNIT, DDP_API_set_pattern_pause + 1, 1);

	hw.ddp->enable_pattern_pause_locations();

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_pattern_jump_indirect_target(patt_path, label);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_pattern_jump_indirect_target] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_pattern_jump_indirect_target], POWER_UNIT, DDP_API_set_pattern_jump_indirect_target + 1, 1);

	hw.ddp->start_pattern(patt_path,ours->label_name); 
	hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->enable_pattern_pause_locations();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_enable_pattern_pause_locations] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_enable_pattern_pause_locations], POWER_UNIT, DDP_API_enable_pattern_pause_locations + 1, 1);

	hw.ddp->set_pattern_pause(patt_path, "break_free", label_offset);
	hw.ddp->set_pattern_jump_indirect_target(patt_path, "go_here");
	hw.ddp->start_pattern(patt_path, "jump_idr", "break_free", label_offset);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->wait_pattern_event(cleanup, exec, p_time);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_wait_pattern_event] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_wait_pattern_event], POWER_UNIT, DDP_API_wait_pattern_event + 1, 1);

	hw.ddp->get_pattern_execution_state(exec);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->continue_pattern();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_continue_pattern] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_continue_pattern], POWER_UNIT, DDP_API_continue_pattern + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->disable_pattern_pause_locations();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_disable_pattern_pause_locations] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_disable_pattern_pause_locations], POWER_UNIT, DDP_API_disable_pattern_pause_locations + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->run_pattern(patt_path);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_run_pattern] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_run_pattern], POWER_UNIT, DDP_API_run_pattern + 1, 1);

	PATTERN_EXECUTION_STATE_e return_reason;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->run_pattern(patt_path, return_reason);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_run_pattern_RET_REASON] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_run_pattern_RET_REASON], POWER_UNIT, DDP_API_run_pattern_RET_REASON + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->run_pattern(patt_path, start_label);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_run_pattern_START_LABEL] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_run_pattern_START_LABEL], POWER_UNIT, DDP_API_run_pattern_START_LABEL + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->run_pattern(patt_path, start_label, return_reason);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_run_pattern_START_LABEL_RET_REASON] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_run_pattern_START_LABEL_RET_REASON], POWER_UNIT, DDP_API_run_pattern_START_LABEL_RET_REASON + 1, 1);

	hw.ddp->halt_pattern();
	hw.ddp->stop_keep_alive();

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->run_pattern(patt_path, label_name, label_name, 2, p_time);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_run_pattern_START_STOP_LABEL] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_run_pattern_START_STOP_LABEL], POWER_UNIT, DDP_API_run_pattern_START_STOP_LABEL + 1, 1);

	hw.ddp->halt_pattern();

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->run_pattern(patt_path, label_name, label_name, 2, return_reason, p_time);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_run_pattern_START_STOP_RET_REASON] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_run_pattern_START_STOP_RET_REASON], POWER_UNIT, DDP_API_run_pattern_START_STOP_RET_REASON + 1, 1);

	hw.ddp->halt_pattern();

	// 9.5 Pattern Execution Results
	// Failure Handling Setup API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->mask_fails(patt_path);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_mask_fails_FILE] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_mask_fails_FILE], POWER_UNIT, DDP_API_mask_fails_FILE + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->unmask_fails(patt_path);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_unmask_fails_FILE] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_unmask_fails_FILE], POWER_UNIT, DDP_API_unmask_fails_FILE + 1, 1);

	//  9.5 Pattern Result API

	UINT32 hram_entries;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_history_count(hram_entries);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_history_count] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_history_count], POWER_UNIT, DDP_API_get_history_count + 1, 1);

	hw.ddp->halt_pattern();

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_history_data(hram_index_data, vectorNumber, bufsize, buffer, labelLength, labelOffset, cycleCount, loopCount, flags, func_dlog_info);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_history_data] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_history_data], POWER_UNIT, DDP_API_get_history_data + 1, 1);

	UINT16 pattern_pin_count;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_pattern_pin_count(patt_path, pattern_pin_count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pattern_pin_count] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pattern_pin_count], POWER_UNIT, DDP_API_get_pattern_pin_count + 1, 1);

	UINT32 vector_count;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_vector_count(patt_path, vector_count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_vector_count] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_vector_count], POWER_UNIT, DDP_API_get_vector_count + 1, 1);

	msBool fail_mask(pin.DD_CH1);
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_pin_fail_mask(fail_mask);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_pin_fail_mask] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_pin_fail_mask], POWER_UNIT, DDP_API_get_pin_fail_mask + 1, 1);

	//  5.2 Keep-Alive API

	const char* kaPinData =  "010101";
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_keep_alive_pindata(pin.DD_CH1, kaPinData);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_keep_alive_pindata] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_keep_alive_pindata], POWER_UNIT, DDP_API_set_keep_alive_pindata + 1, 1);

	msChar kaPinData_SMARTVAR(pin.DD_CH1);
	kaPinData_SMARTVAR = '1';
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_keep_alive_pindata(pin.DD_CH1, kaPinData_SMARTVAR);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_keep_alive_pindata_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_keep_alive_pindata_SMARTVAR], POWER_UNIT, DDP_API_set_keep_alive_pindata_SMARTVAR + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_keep_alive_timeset(patt_path, tset_name);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_keep_alive_timeset] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_keep_alive_timeset], POWER_UNIT, DDP_API_set_keep_alive_timeset + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->disable_keep_alive(pin.DD_CH1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_disable_keep_alive] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_disable_keep_alive], POWER_UNIT, DDP_API_disable_keep_alive + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->enable_keep_alive(pin.DD_CH1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_enable_keep_alive] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_enable_keep_alive], POWER_UNIT, DDP_API_enable_keep_alive + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->start_keep_alive();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_start_keep_alive] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_start_keep_alive], POWER_UNIT, DDP_API_start_keep_alive + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->stop_keep_alive(); 
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_stop_keep_alive ] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_stop_keep_alive ], POWER_UNIT, DDP_API_stop_keep_alive  + 1, 1);

	// 7.1 PMU API

	hw.ddp->reset_pmu();

	double ForceV = 0.0;
	double MeasureIRange = 1.0e-3;
	double ForceI = 0.0;
	double ForceIRange = 1.0e-3;
	msDouble ForceV_SMARTVAR(pin.DD_CH1);
	msDouble MeasureIRange_SMARTVAR(pin.DD_CH1);
	ForceV_SMARTVAR = ForceV;
	MeasureIRange_SMARTVAR = MeasureIRange;
	msDouble ForceI_SMARTVAR(pin.DD_CH1);
	msDouble ForceIRange_SMARTVAR(pin.DD_CH1);
	ForceI_SMARTVAR = ForceI;
	ForceIRange_SMARTVAR = ForceIRange;
	msDouble result(pin.DD_CH1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_pmu_fvmi(pin.DD_CH1, ForceV, MeasureIRange);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_pmu_fvmi] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_pmu_fvmi], POWER_UNIT, DDP_API_set_pmu_fvmi + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_pmu_fvmi(pin.DD_CH1, ForceV, MeasureIRange);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_pmu_fvmi_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_pmu_fvmi_SMARTVAR], POWER_UNIT, DDP_API_set_pmu_fvmi_SMARTVAR + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_pmu_fimv(pin.DD_CH1, ForceI, ForceIRange );
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_pmu_fimv] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_pmu_fimv], POWER_UNIT, DDP_API_set_pmu_fimv + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_pmu_fimv(pin.DD_CH1, ForceI, ForceIRange);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_pmu_fimv_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_pmu_fimv_SMARTVAR], POWER_UNIT, DDP_API_set_pmu_fimv_SMARTVAR + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->connect_pmu(pin.DD_CH1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_connect_pmu] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_connect_pmu], POWER_UNIT, DDP_API_connect_pmu + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->measure_pmu(pin.DD_CH1, result);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_measure_pmu] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_measure_pmu], POWER_UNIT, DDP_API_measure_pmu + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->measure_pmu_ganged(pin_group.Compare_Pins, result); 
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_measure_pmu_ganged ] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_measure_pmu_ganged], POWER_UNIT, DDP_API_measure_pmu_ganged  + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->disconnect_pmu(pin.DD_CH1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_disconnect_pmu] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_disconnect_pmu], POWER_UNIT, DDP_API_disconnect_pmu + 1, 1);

	// 3.8 DTMU API

	hw.ddp->reset_dtmu();

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_arm_immediate();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_arm_immediate] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_arm_immediate], POWER_UNIT, DDP_API_dtmu_arm_immediate + 1, 1);

	DTMU_ARM_HANDLE hDTMU_Arm;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_arm_immediate_HANDLE] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_arm_immediate_HANDLE], POWER_UNIT, DDP_API_dtmu_arm_immediate_HANDLE + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_arm_pattern(hDTMU_Arm);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_arm_pattern] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_arm_pattern], POWER_UNIT, DDP_API_dtmu_arm_pattern + 1, 1);

	COMPARATOR_ID_e cID = VOL;
	SLOPE_e slope = SLOPE_POSITIVE;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_arm_channel(pin.DD_CH1, cID, slope, hDTMU_Arm);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_arm_channel] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_arm_channel], POWER_UNIT, DDP_API_dtmu_arm_channel + 1, 1);

	DTMU_TRIGGER_HANDLE hDTMU_Start;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_start(pin.DD_CH1, cID, slope, hDTMU_Start);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_start] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_start], POWER_UNIT, DDP_API_dtmu_start + 1, 1);

	DTMU_TRIGGER_HANDLE hDTMU_Stop;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_stop(pin.DD_CH3, cID, slope, hDTMU_Stop);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_stop] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_stop], POWER_UNIT, DDP_API_dtmu_stop + 1, 1);

	double maxExpectedFrequency = 1.0e+6;
	double apertureTime = 1.0e-3;
	double timeOut = 0.00001;
	double maxExpectedTime = 1.0e-3;
	msInt tmu_status(pin.DD_CH1);
	msDouble riseStartLevel(pin.DD_CH1);
	msDouble riseStopLevel(pin.DD_CH1);
	riseStartLevel = 0.0;
	riseStopLevel = 0.0;
	msDouble fallStartLevel(pin.DD_CH1);
	msDouble fallStopLevel(pin.DD_CH1);
	fallStartLevel = 0.0;
	fallStopLevel = 0.0;
	double stop_holdOff = 0.0;
	msDouble level(pin.DD_CH1);
	level = 0.0;
	double aperture_time = 1.0e-3;

	hw.ddp->connect();

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_setup_frequency_measurement(hDTMU_Arm, hDTMU_Start, maxExpectedFrequency, apertureTime);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_setup_frequency_measurement] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_setup_frequency_measurement], POWER_UNIT, DDP_API_dtmu_setup_frequency_measurement + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm, hDTMU_Start, hDTMU_Stop, maxExpectedTime);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_setup_interval_measurement] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_setup_interval_measurement], POWER_UNIT, DDP_API_dtmu_setup_interval_measurement + 1, 1);

	hw.ddp->run_pattern(patt_path, start_label);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_read(timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_read] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_read], POWER_UNIT, DDP_API_dtmu_read + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_rise_time(pin.DD_CH1, maxExpectedTime, hDTMU_Arm, patt_path, start_label, 
												stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_rise_time] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_rise_time], POWER_UNIT, DDP_API_dtmu_measure_rise_time + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_rise_time(pin.DD_CH1, riseStartLevel, riseStopLevel, maxExpectedTime, hDTMU_Arm, 
									patt_path, start_label, stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_rise_time_LEVELS] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_rise_time_LEVELS], POWER_UNIT, DDP_API_dtmu_measure_rise_time_LEVELS + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_fall_time(pin.DD_CH1, maxExpectedTime, hDTMU_Arm, patt_path, start_label, 
										stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_fall_time] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_fall_time], POWER_UNIT, DDP_API_dtmu_measure_fall_time + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_fall_time(pin.DD_CH1, fallStartLevel, fallStopLevel, maxExpectedTime, hDTMU_Arm, patt_path,
										start_label, stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_fall_time_LEVELS] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_fall_time_LEVELS], POWER_UNIT, DDP_API_dtmu_measure_fall_time_LEVELS + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH1, stop_holdOff, maxExpectedTime, hDTMU_Arm, patt_path, 
										start_label, stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_pos_pulse] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_pos_pulse], POWER_UNIT, DDP_API_dtmu_measure_pos_pulse + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH1, level, stop_holdOff, maxExpectedTime, hDTMU_Arm, patt_path, 
										start_label, stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_pos_pulse_LEVEL] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_pos_pulse_LEVEL], POWER_UNIT, DDP_API_dtmu_measure_pos_pulse_LEVEL + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_neg_pulse(pin.DD_CH1, stop_holdOff, maxExpectedTime, hDTMU_Arm, patt_path, 
										start_label, stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_neg_pulse] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_neg_pulse], POWER_UNIT, DDP_API_dtmu_measure_neg_pulse + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_neg_pulse(pin.DD_CH1, level, stop_holdOff, maxExpectedTime, hDTMU_Arm, patt_path,
										start_label, stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_neg_pulse_LEVEL] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_neg_pulse_LEVEL], POWER_UNIT, DDP_API_dtmu_measure_neg_pulse_LEVEL + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_frequency(pin.DD_CH1, aperture_time, maxExpectedFrequency, hDTMU_Arm, patt_path, 
										start_label, stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_frequency] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_frequency], POWER_UNIT, DDP_API_dtmu_measure_frequency + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_frequency(pin.DD_CH1, level, aperture_time,  maxExpectedFrequency, hDTMU_Arm, patt_path,
										start_label, stop_label, label_offset, timeOut, result, tmu_status);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_frequency_LEVEL] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_frequency_LEVEL], POWER_UNIT, DDP_API_dtmu_measure_frequency_LEVEL + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->dtmu_measure_interval(hDTMU_Start, hDTMU_Stop, stop_holdOff, maxExpectedTime, hDTMU_Arm, patt_path, 
										start_label, stop_label, label_offset, timeOut, result, tmu_status); 
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_dtmu_measure_interval] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_dtmu_measure_interval], POWER_UNIT, DDP_API_dtmu_measure_interval + 1, 1);

	//  4. Levels API

	double Vih = 1.0; 
	double Vil = 1.0;
	msDouble arrVih(pin.DD_CH1);
	msDouble arrVil(pin.DD_CH1);
	arrVih = Vih;
	arrVil = Vil;
	double Voh = 1.0; 
	double Vol = 1.0;
	msDouble arrVoh(pin.DD_CH1);
	msDouble arrVol(pin.DD_CH1);
	arrVoh = Voh;
	arrVol = Vol;
	double Ioh = 1.0e-3; 
	double Iol = 1.0e-3;
	double Vc = 2.0;
	msDouble arrIoh(pin.DD_CH1);
	msDouble arrIol(pin.DD_CH1);
	msDouble arrVc(pin.DD_CH1);
	arrIoh = Ioh;
	arrIol = Iol;
	arrVc = Vc;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_drive_levels(pin.DD_CH1, Vih, Vil);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_drive_levels] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_drive_levels], POWER_UNIT, DDP_API_set_drive_levels + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_drive_levels(pin.DD_CH1, arrVih, arrVil);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_drive_levels_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_drive_levels_SMARTVAR], POWER_UNIT, DDP_API_set_drive_levels_SMARTVAR + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_compare_levels(pin.DD_CH1, Voh, Vol);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_compare_levels] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_compare_levels], POWER_UNIT, DDP_API_set_compare_levels + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_compare_levels(pin.DD_CH1, arrVoh, arrVol);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_compare_levels_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_compare_levels_SMARTVAR], POWER_UNIT, DDP_API_set_compare_levels_SMARTVAR + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_load_levels(pin.DD_CH1, Ioh, Iol, Vc);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_load_levels] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_load_levels], POWER_UNIT, DDP_API_set_load_levels + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_load_levels(pin.DD_CH1, arrIoh, arrIol, arrVc);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_load_levels_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_load_levels_SMARTVAR], POWER_UNIT, DDP_API_set_load_levels_SMARTVAR + 1, 1);

	msBool cState(pin.DD_CH1);
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->get_compare_result(pin.DD_CH1, cID, cState);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_get_compare_result] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_get_compare_result], POWER_UNIT, DDP_API_get_compare_result + 1, 1);

	PIN_STATE_CONTROLLER_e controlled_by = PIN_STATE_CONTROL_NO_CHANGE;
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_pin_control(pin.DD_CH1, controlled_by);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_pin_control] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_pin_control], POWER_UNIT, DDP_API_set_pin_control + 1, 1);

	// DSQ LL

	double		drv_start(pin_group.Drive_Pins),     drv_stop(pin_group.Drive_Pins),
				cmp_start(pin_group.Compare_Pins),   cmp_stop(pin_group.Compare_Pins);

	msDouble	drv_start_SMARTVAR(pin_group.Drive_Pins),     drv_stop_SMARTVAR(pin_group.Drive_Pins),
				cmp_start_SMARTVAR(pin_group.Compare_Pins),   cmp_stop_SMARTVAR(pin_group.Compare_Pins);

	double		mclk, c0_div, t0_div, tx,
				mclk_val;
	UINT32		c0_val, t0_val, a0_val, a1_val;

	DDP_MCLK_SOURCE_e clk_source;
	clk_source = INTERNAL;

	hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk_val, clk_source);
	hw.DSQ->get_c0_divider(alias.DDP_DSQ, tset_name, c0_val);
	hw.DSQ->get_t0_divider(alias.DDP_DSQ, tset_name, t0_val); 
	hw.DSQ->get_a0_divider(alias.DDP_DSQ, a0_val); 
	hw.DSQ->get_a1_divider(alias.DDP_DSQ, a1_val); 

	mclk	= mclk_val;
	c0_div	= c0_val;
	t0_div	= t0_val;
	tx		= 1/(mclk/((t0_div)*c0_div));

	// 6. Timing API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_period_source_c0(pin.DD_CH1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_period_source_c0] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_period_source_c0], POWER_UNIT, DDP_API_set_period_source_c0 + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_period_source_t0(pin.DD_CH1);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_period_source_t0] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_period_source_t0], POWER_UNIT, DDP_API_set_period_source_t0 + 1, 1);

	// 6.2 Format Control

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_data_format(pin.DD_CH1, NRZ);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_data_format] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_data_format], POWER_UNIT, DDP_API_set_data_format + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_absolute_timing_mode(pin.DD_CH1, patt_path, tset_name);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_absolute_timing_mode] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_absolute_timing_mode], POWER_UNIT, DDP_API_set_absolute_timing_mode + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_relative_timing_mode(pin.DD_CH1, patt_path, tset_name);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_relative_timing_mode] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_relative_timing_mode], POWER_UNIT, DDP_API_set_relative_timing_mode + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->refresh_timing();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_refresh_timing] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_refresh_timing], POWER_UNIT, DDP_API_refresh_timing + 1, 1);

	// 6.3 Edge Placement API

	drv_start = tx*0.1;
	drv_stop  = tx*0.9;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_drive_timing(pin_group.Drive_Pins, patt_path, tset_name, drv_start, drv_stop);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_drive_timing] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_drive_timing], POWER_UNIT, DDP_API_set_drive_timing + 1, 1);

	drv_start_SMARTVAR = tx*0.1;
	drv_stop_SMARTVAR  = tx*0.9;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_drive_timing(pin_group.Drive_Pins, patt_path, tset_name, drv_start_SMARTVAR, drv_stop_SMARTVAR);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_drive_timing_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_drive_timing_SMARTVAR], POWER_UNIT, DDP_API_set_drive_timing_SMARTVAR + 1, 1);

	cmp_start = tx*0.25;
	cmp_stop  = tx*0.75;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_compare_timing(pin_group.Compare_Pins, patt_path, tset_name, cmp_start, cmp_stop); 
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_compare_timing] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_compare_timing], POWER_UNIT, DDP_API_set_compare_timing + 1, 1);

	cmp_start_SMARTVAR = tx*0.25;
	cmp_stop_SMARTVAR  = tx*0.75;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_compare_timing(pin_group.Compare_Pins, patt_path, tset_name, cmp_start_SMARTVAR, cmp_stop_SMARTVAR); 
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_compare_timing_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_compare_timing_SMARTVAR], POWER_UNIT, DDP_API_set_compare_timing_SMARTVAR + 1, 1);

	cmp_start = tx*0.0;
	cmp_stop  = tx*1.0;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_inhibit_timing(pin_group.Compare_Pins, patt_path, tset_name, cmp_start, cmp_stop);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_inhibit_timing] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_inhibit_timing], POWER_UNIT, DDP_API_set_inhibit_timing + 1, 1);

	cmp_start_SMARTVAR = tx*0.0;
	cmp_stop_SMARTVAR  = tx*1.0;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_inhibit_timing(pin_group.Compare_Pins, patt_path, tset_name, cmp_start_SMARTVAR, cmp_stop_SMARTVAR);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_inhibit_timing_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_inhibit_timing_SMARTVAR], POWER_UNIT, DDP_API_set_inhibit_timing_SMARTVAR + 1, 1);

	//  6.4 Multiplex Mode API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_multiplex_mode(pin.DD_CH1, true);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_multiplex_mode] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_multiplex_mode], POWER_UNIT, DDP_API_set_multiplex_mode + 1, 1);

	double leading_edge_a, trailing_edge_a, leading_edge_b, trailing_edge_b = 0.0;

	leading_edge_a = tx*0.15;
	trailing_edge_a  = tx*0.85;
	leading_edge_b = tx*0.25;
	trailing_edge_b  = tx*0.75;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_multiplex_drive_timing(pin.DD_CH1, patt_path, tset_name, leading_edge_a, trailing_edge_a, 
																				 leading_edge_b, trailing_edge_b);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_multiplex_drive_timing] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_multiplex_drive_timing], POWER_UNIT, DDP_API_set_multiplex_drive_timing + 1, 1);

	msDouble  leading_edge_a_SMARTVAR(pin.DD_CH1);
	msDouble trailing_edge_a_SMARTVAR(pin.DD_CH1);
	msDouble  leading_edge_b_SMARTVAR(pin.DD_CH1);
	msDouble trailing_edge_b_SMARTVAR(pin.DD_CH1);

	leading_edge_a_SMARTVAR = tx*0.15;
	trailing_edge_a_SMARTVAR  = tx*0.85;
	leading_edge_b_SMARTVAR = tx*0.25;
	trailing_edge_b_SMARTVAR  = tx*0.75;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_multiplex_drive_timing(pin.DD_CH1, patt_path, tset_name, leading_edge_a_SMARTVAR, trailing_edge_a_SMARTVAR, 
																				 leading_edge_b_SMARTVAR, trailing_edge_b_SMARTVAR);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_multiplex_drive_timing_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_multiplex_drive_timing_SMARTVAR], POWER_UNIT, DDP_API_set_multiplex_drive_timing_SMARTVAR + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_multiplex_inhibit_timing(pin.DD_CH1, patt_path, tset_name, leading_edge_a, trailing_edge_a,
																				   leading_edge_b, trailing_edge_b);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_multiplex_inhibit_timing] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_multiplex_inhibit_timing], POWER_UNIT, DDP_API_set_multiplex_inhibit_timing + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_multiplex_inhibit_timing(pin.DD_CH1, patt_path, tset_name, leading_edge_a_SMARTVAR, trailing_edge_a_SMARTVAR,
																				   leading_edge_b_SMARTVAR, trailing_edge_b_SMARTVAR);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_multiplex_inhibit_timing_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_multiplex_inhibit_timing_SMARTVAR], POWER_UNIT, DDP_API_set_multiplex_inhibit_timing_SMARTVAR + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_multiplex_compare_timing(pin.DD_CH1, patt_path, tset_name, leading_edge_a, trailing_edge_a,
																				   leading_edge_b, trailing_edge_b);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_multiplex_compare_timing] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_multiplex_compare_timing], POWER_UNIT, DDP_API_set_multiplex_compare_timing + 1, 1);


	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->set_multiplex_compare_timing(pin.DD_CH1, patt_path, tset_name, leading_edge_a_SMARTVAR, trailing_edge_a_SMARTVAR,
																	 			   leading_edge_b_SMARTVAR, trailing_edge_b_SMARTVAR);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_set_multiplex_compare_timing_SMARTVAR] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_set_multiplex_compare_timing_SMARTVAR], POWER_UNIT, DDP_API_set_multiplex_compare_timing_SMARTVAR + 1, 1);

	hw.ddp->set_multiplex_mode(pin.DD_CH1, false);

	//  10. Waveform Control API

	DDP_WF_HANDLE send_handle;
	DDP_WF_TRIGGER_e trig_type;
	char load_wave_name[100] = "wide_load";
	char read_wave_name[100] = "wide_read";
	char send_wave_name[100] = "wide_send";

	msWaveForm	wf_s_data(pin.DummyPin,8,RRECT,load_wave_name), wf_r_data(pin.DummyPin,8,RRECT,read_wave_name);
	msUInt		ms_s_data(pin.DummyPin,8), ms_r_data(pin.DummyPin,8), read_count(pin.DummyPin);
	UINT32		s_data[8] = {10, 10, 10, 10, 10, 10, 10, 10};
	msUShort	send_status(pin.DummyPin);
	UINT32		samp = 8, bits_samp	= 6, offset = 0, count = 8;

	trig_type	= DDP_PATTERN_NEXT;

	wf_s_data.set_value(10.);
	wf_r_data.set_value(0.);
	ms_s_data.set_value(10.);
	ms_r_data.set_value(0.);

	//  10.1 Digital Send Memory API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->define_send_waveform(send_wave_name, DDP_WF_PARALLEL, samp, pin_group.sendPins, bits_samp, send_handle); 
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_define_send_waveform] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_define_send_waveform], POWER_UNIT, DDP_API_define_send_waveform + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_waveform (send_handle, wf_s_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_waveform_MSWF_SEND] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_waveform_MSWF_SEND], POWER_UNIT, DDP_API_load_waveform_MSWF_SEND + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_waveform (send_handle, s_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_waveform_ARRAY_SEND] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_waveform_ARRAY_SEND], POWER_UNIT, DDP_API_load_waveform_ARRAY_SEND + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_waveform (send_handle, ms_s_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_waveform_MSINT_SEND] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_waveform_MSINT_SEND], POWER_UNIT, DDP_API_load_waveform_MSINT_SEND + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->arm_waveform (send_handle, trig_type); 
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_arm_waveform_TRIGGER] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_arm_waveform_TRIGGER], POWER_UNIT, DDP_API_arm_waveform_TRIGGER + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->arm_waveform (send_handle, offset, count, trig_type); 
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_arm_waveform_OFFSET_COUNT_TRIGGER] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_arm_waveform_OFFSET_COUNT_TRIGGER], POWER_UNIT, DDP_API_arm_waveform_OFFSET_COUNT_TRIGGER + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->read_waveform (send_handle, wf_r_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_read_waveform_MSWF_SEND] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_read_waveform_MSWF_SEND], POWER_UNIT, DDP_API_read_waveform_MSWF_SEND + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->read_waveform (send_handle, ms_r_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_read_waveform_MSINT_SEND] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_read_waveform_MSINT_SEND], POWER_UNIT, DDP_API_read_waveform_MSINT_SEND + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->query_waveform(send_handle, send_status, read_count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_query_waveform_SEND] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_query_waveform_SEND], POWER_UNIT, DDP_API_query_waveform_SEND + 1, 1);

	DDP_WF_HANDLE recv_handle;
	char recv_wave_name[100] = "wide_recv";

	msWaveForm	blank_data(pin.DummyPin,8,RRECT,recv_wave_name);
	msUInt		ms_blank_data(pin.DummyPin,8);
	msUShort	recv_status(pin.DummyPin);
	msUInt		recv_count(pin.DummyPin);
	BOOL		test_recv = false;

	blank_data		= 0;
	ms_blank_data	= 0;

	//  10.2 Digital Receive API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->define_receive_waveform(recv_wave_name, DDP_WF_PARALLEL, samp, pin_group.ReceivePins, bits_samp, recv_handle);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_define_receive_waveform] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_define_receive_waveform], POWER_UNIT, DDP_API_define_receive_waveform + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_waveform (recv_handle, wf_s_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_waveform_MSWF] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_waveform_MSWF], POWER_UNIT, DDP_API_load_waveform_MSWF + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_waveform (recv_handle, s_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_waveform_ARRAY] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_waveform_ARRAY], POWER_UNIT, DDP_API_load_waveform_ARRAY + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_waveform (recv_handle, ms_s_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_waveform_MSINT] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_waveform_MSINT], POWER_UNIT, DDP_API_load_waveform_MSINT + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->read_waveform (recv_handle, wf_r_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_read_waveform_MSWF] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_read_waveform_MSWF], POWER_UNIT, DDP_API_read_waveform_MSWF + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->read_waveform (recv_handle, ms_r_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_read_waveform_MSINT] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_read_waveform_MSINT], POWER_UNIT, DDP_API_read_waveform_MSINT + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->arm_waveform(recv_handle);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_arm_waveform] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_arm_waveform], POWER_UNIT, DDP_API_arm_waveform + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->arm_waveform(recv_handle,offset,count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_arm_waveform_OFFSET_COUNT] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_arm_waveform_OFFSET_COUNT], POWER_UNIT, DDP_API_arm_waveform_OFFSET_COUNT + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->query_waveform(recv_handle, recv_status, recv_count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_query_waveform] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_query_waveform], POWER_UNIT, DDP_API_query_waveform + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->query_waveform(recv_handle, recv_status, recv_count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_query_waveform] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_query_waveform], POWER_UNIT, DDP_API_query_waveform + 1, 1);

	UF.Site.EnableAllSites();
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->abort_waveform(recv_handle);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_abort_waveform] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_abort_waveform], POWER_UNIT, DDP_API_abort_waveform + 1, 1);

	DDP_WF_HANDLE arec_handle;
	char arec_wave_name[100] = "wide_arec";

	msWaveForm	arec_data(pin.DummyPin,8,RRECT,arec_wave_name);
	msUInt		ms_arec_data(pin.DummyPin,8);
	msUShort	arec_status(pin.DummyPin);
	msUInt		arec_count(pin.DummyPin);
	BOOL		test_arec = false;

	msBool		inverted	 (pin_group.Async_Strobe); 
	inverted = false;

	arec_data		= 0;
	ms_arec_data	= 0;

	//  10.3 AREC API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->define_receive_waveform(arec_wave_name, DDP_WF_ASYNC_RECEIVE, samp, pin_group.ReceivePins, bits_samp, arec_handle);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_define_receive_waveform_AREC] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_define_receive_waveform_AREC], POWER_UNIT, DDP_API_define_receive_waveform_AREC + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_waveform (arec_handle, wf_s_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_waveform_MSWF_AREC] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_waveform_MSWF_AREC], POWER_UNIT, DDP_API_load_waveform_MSWF_AREC + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_waveform (arec_handle, s_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_waveform_ARRAY_AREC] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_waveform_ARRAY_AREC], POWER_UNIT, DDP_API_load_waveform_ARRAY_AREC + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->load_waveform (arec_handle, ms_s_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_load_waveform_MSINT_AREC] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_load_waveform_MSINT_AREC], POWER_UNIT, DDP_API_load_waveform_MSINT_AREC + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->read_waveform (arec_handle, wf_r_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_read_waveform_MSWF_AREC] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_read_waveform_MSWF_AREC], POWER_UNIT, DDP_API_read_waveform_MSWF_AREC + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->read_waveform (arec_handle, ms_r_data, offset, count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_read_waveform_MSINT_AREC] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_read_waveform_MSINT_AREC], POWER_UNIT, DDP_API_read_waveform_MSINT_AREC + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->config_waveform_strobe(arec_handle,pin.DD_CH16, inverted);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_config_waveform_strobe] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_config_waveform_strobe], POWER_UNIT, DDP_API_config_waveform_strobe + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->arm_waveform(arec_handle,DDP_PIN, pin.DD_CH11);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_arm_waveform_TRIGGER_PIN] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_arm_waveform_TRIGGER_PIN], POWER_UNIT, DDP_API_arm_waveform_TRIGGER_PIN + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->query_waveform(arec_handle, arec_status, arec_count);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_query_waveform_AREC] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_query_waveform_AREC], POWER_UNIT, DDP_API_query_waveform_AREC + 1, 1);

	// Pattern AND Waveform 

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->release_waveform(send_handle);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_release_waveform_SEND] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_release_waveform_SEND], POWER_UNIT, DDP_API_release_waveform_SEND + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->release_waveform(recv_handle);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_release_waveform] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_release_waveform], POWER_UNIT, DDP_API_release_waveform + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->release_waveform(arec_handle);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_release_waveform_AREC] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_release_waveform_AREC], POWER_UNIT, DDP_API_release_waveform_AREC + 1, 1);

	hw.ddp->halt_pattern();

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->unload_pattern(patt_path);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_unload_pattern] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_unload_pattern], POWER_UNIT, DDP_API_unload_pattern + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->release_patterns_and_waveforms();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_release_patterns_and_waveforms] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_release_patterns_and_waveforms], POWER_UNIT, DDP_API_release_patterns_and_waveforms + 1, 1);

	// 2. Connect/Disconnect API

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->disconnect();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_disconnect] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_disconnect], POWER_UNIT, DDP_API_disconnect + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->connect(pin_group.All_Digital_Pins);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_connect_PIN] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_connect_PIN], POWER_UNIT, DDP_API_connect_PIN + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->disconnect(pin_group.All_Digital_Pins);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_disconnect_PIN] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_disconnect_PIN], POWER_UNIT, DDP_API_disconnect_PIN + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->disconnect_all();
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_disconnect_all] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_disconnect_all], POWER_UNIT, DDP_API_disconnect_all + 1, 1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.ddp->disconnect_all(pin_group.All_Digital_Pins);
	elapsed_time = UF.Timer.ElapsedTime(tm) - factor_out;
	time_ddp[DDP_API_disconnect_all_PIN] = 1.0e+6 * elapsed_time;
	simpleDatalog(time_ddp[DDP_API_disconnect_all_PIN], POWER_UNIT, DDP_API_disconnect_all_PIN + 1, 1);

////////////////////////////////////////////////

	for (int api_id = 0; api_id < DDP_API_COUNT; api_id++)
		simpleDatalog(time_ddp[api_id], POWER_UNIT, api_id + 1, 1);

	char info[256];
	UF.Site.GetSiteCount(iCount);
	sprintf(info, "Number of sites = %d" , iCount);

	char header[8192];
	memset(header, 0, 8192);

	for (int api_id = 0; api_id < DDP_API_COUNT; api_id++)
	{
		if (api_id == DDP_API_reset) strcat(header, "<reset>\t");
		if (api_id == DDP_API_disable) strcat(header, "<disable>\t");
		if (api_id == DDP_API_enable) strcat(header, "<enable>\t");
		if (api_id == DDP_API_set_defaults) strcat(header, "<set_defaults>\t");
		if (api_id == DDP_API_stop) strcat(header, "<stop>\t");
		if (api_id == DDP_API_reset_sequencer) strcat(header, "<reset_sequencer>\t");
		if (api_id == DDP_API_reset_dtmu) strcat(header, "<reset_dtmu>\t");
		if (api_id == DDP_API_high_z) strcat(header, "<high_z>\t");
		if (api_id == DDP_API_reset_clocks) strcat(header, "<reset_clocks>\t");
		if (api_id == DDP_API_reset_timing) strcat(header, "<reset_timing>\t");
		if (api_id == DDP_API_reset_levels) strcat(header, "<reset_levels>\t");
		if (api_id == DDP_API_reset_pmu) strcat(header, "<reset_pmu>\t");
		if (api_id == DDP_API_reset_pmu_PIN) strcat(header, "<reset_pmu_PIN>\t");
		if (api_id == DDP_API_reset_keep_alive) strcat(header, "<reset_keep_alive>\t");
		if (api_id == DDP_API_release_patterns_and_waveforms) strcat(header, "<release_patterns_and_waveforms>\t");
		if (api_id == DDP_API_reset_fails) strcat(header, "<reset_fails>\t");
		if (api_id == DDP_API_connect) strcat(header, "<connect>\t");
		if (api_id == DDP_API_connect_PIN) strcat(header, "<connect_PIN>\t");
		if (api_id == DDP_API_disconnect) strcat(header, "<disconnect>\t");
		if (api_id == DDP_API_disconnect_PIN) strcat(header, "<disconnect_PIN>\t");
		if (api_id == DDP_API_connect_pmu) strcat(header, "<connect_pmu>\t");
		if (api_id == DDP_API_disconnect_pmu) strcat(header, "<disconnect_pmu>\t");
		if (api_id == DDP_API_disconnect_all) strcat(header, "<disconnect_all>\t");
		if (api_id == DDP_API_disconnect_all_PIN) strcat(header, "<disconnect_all_PIN>\t");
		if (api_id == DDP_API_set_period_source_c0) strcat(header, "<set_period_source_c0>\t");
		if (api_id == DDP_API_set_period_source_t0) strcat(header, "<set_period_source_t0>\t");
		if (api_id == DDP_API_set_multiplex_mode) strcat(header, "<set_multiplex_mode>\t");
		if (api_id == DDP_API_set_data_format) strcat(header, "<set_data_format>\t");
		if (api_id == DDP_API_set_absolute_timing_mode) strcat(header, "<set_absolute_timing_mode>\t");
		if (api_id == DDP_API_set_relative_timing_mode) strcat(header, "<set_relative_timing_mode>\t");
		if (api_id == DDP_API_refresh_timing) strcat(header, "<refresh_timing>\t");
		if (api_id == DDP_API_set_drive_timing) strcat(header, "<set_drive_timing>\t");
		if (api_id == DDP_API_set_drive_timing_SMARTVAR) strcat(header, "<set_drive_timing_SMARTVAR>\t");
		if (api_id == DDP_API_set_inhibit_timing) strcat(header, "<set_inhibit_timing>\t");
		if (api_id == DDP_API_set_inhibit_timing_SMARTVAR) strcat(header, "<set_inhibit_timing_SMARTVAR>\t");
		if (api_id == DDP_API_set_compare_timing) strcat(header, "<set_compare_timing>\t");
		if (api_id == DDP_API_set_compare_timing_SMARTVAR) strcat(header, "<set_compare_timing_SMARTVAR>\t");
		if (api_id == DDP_API_set_multiplex_drive_timing) strcat(header, "<set_multiplex_drive_timing>\t");
		if (api_id == DDP_API_set_multiplex_drive_timing_SMARTVAR) strcat(header, "<set_multiplex_drive_timing_SMARTVAR>\t");
		if (api_id == DDP_API_set_multiplex_inhibit_timing) strcat(header, "<set_multiplex_inhibit_timing>\t");
		if (api_id == DDP_API_set_multiplex_inhibit_timing_SMARTVAR) strcat(header, "<set_multiplex_inhibit_timing_SMARTVAR>\t");
		if (api_id == DDP_API_set_multiplex_compare_timing) strcat(header, "<set_multiplex_compare_timing>\t");
		if (api_id == DDP_API_set_multiplex_compare_timing_SMARTVAR) strcat(header, "<set_multiplex_compare_timing_SMARTVAR>\t");
		if (api_id == DDP_API_fetch_timing_definitions) strcat(header, "<fetch_timing_definitions>\t");
		if (api_id == DDP_API_set_timing) strcat(header, "<set_timing>\t");
		if (api_id == DDP_API_enable_loadboard_clocks) strcat(header, "<enable_loadboard_clocks>\t");
		if (api_id == DDP_API_disable_loadboard_clocks) strcat(header, "<disable_loadboard_clocks>\t");
		if (api_id == DDP_API_set_keep_alive_pindata) strcat(header, "<set_keep_alive_pindata>\t");
		if (api_id == DDP_API_set_keep_alive_pindata_SMARTVAR) strcat(header, "<set_keep_alive_pindata_SMARTVAR>\t");
		if (api_id == DDP_API_set_keep_alive_timeset) strcat(header, "<set_keep_alive_timeset>\t");
		if (api_id == DDP_API_disable_keep_alive) strcat(header, "<disable_keep_alive>\t");
		if (api_id == DDP_API_enable_keep_alive) strcat(header, "<enable_keep_alive>\t");
		if (api_id == DDP_API_start_keep_alive) strcat(header, "<start_keep_alive>\t");
		if (api_id == DDP_API_stop_keep_alive ) strcat(header, "<stop_keep_alive >\t");
		if (api_id == DDP_API_set_pmu_fvmi) strcat(header, "<set_pmu_fvmi>\t");
		if (api_id == DDP_API_set_pmu_fvmi_SMARTVAR) strcat(header, "<set_pmu_fvmi_SMARTVAR>\t");
		if (api_id == DDP_API_set_pmu_fimv) strcat(header, "<set_pmu_fimv>\t");
		if (api_id == DDP_API_set_pmu_fimv_SMARTVAR) strcat(header, "<set_pmu_fimv_SMARTVAR>\t");
		if (api_id == DDP_API_measure_pmu) strcat(header, "<measure_pmu>\t");
		if (api_id == DDP_API_measure_pmu_ganged ) strcat(header, "<measure_pmu_ganged >\t");
		if (api_id == DDP_API_dtmu_arm_immediate) strcat(header, "<dtmu_arm_immediate>\t");
		if (api_id == DDP_API_dtmu_arm_immediate_HANDLE) strcat(header, "<dtmu_arm_immediate_HANDLE>\t");
		if (api_id == DDP_API_dtmu_arm_pattern) strcat(header, "<dtmu_arm_pattern>\t");
		if (api_id == DDP_API_dtmu_arm_channel) strcat(header, "<dtmu_arm_channel>\t");
		if (api_id == DDP_API_dtmu_start) strcat(header, "<dtmu_start>\t");
		if (api_id == DDP_API_dtmu_stop) strcat(header, "<dtmu_stop>\t");
		if (api_id == DDP_API_dtmu_setup_frequency_measurement) strcat(header, "<dtmu_setup_frequency_measurement>\t");
		if (api_id == DDP_API_dtmu_setup_interval_measurement) strcat(header, "<dtmu_setup_interval_measurement>\t");
		if (api_id == DDP_API_dtmu_read) strcat(header, "<dtmu_read>\t");
		if (api_id == DDP_API_dtmu_measure_rise_time) strcat(header, "<dtmu_measure_rise_time>\t");
		if (api_id == DDP_API_dtmu_measure_rise_time_LEVELS) strcat(header, "<dtmu_measure_rise_time_LEVELS>\t");
		if (api_id == DDP_API_dtmu_measure_fall_time) strcat(header, "<dtmu_measure_fall_time>\t");
		if (api_id == DDP_API_dtmu_measure_fall_time_LEVELS) strcat(header, "<dtmu_measure_fall_time_LEVELS>\t");
		if (api_id == DDP_API_dtmu_measure_pos_pulse) strcat(header, "<dtmu_measure_pos_pulse>\t");
		if (api_id == DDP_API_dtmu_measure_pos_pulse_LEVEL) strcat(header, "<dtmu_measure_pos_pulse_LEVEL>\t");
		if (api_id == DDP_API_dtmu_measure_neg_pulse) strcat(header, "<dtmu_measure_neg_pulse>\t");
		if (api_id == DDP_API_dtmu_measure_neg_pulse_LEVEL) strcat(header, "<dtmu_measure_neg_pulse_LEVEL>\t");
		if (api_id == DDP_API_dtmu_measure_frequency) strcat(header, "<dtmu_measure_frequency>\t");
		if (api_id == DDP_API_dtmu_measure_frequency_LEVEL) strcat(header, "<dtmu_measure_frequency_LEVEL>\t");
		if (api_id == DDP_API_dtmu_measure_interval) strcat(header, "<dtmu_measure_interval>\t");
		if (api_id == DDP_API_set_drive_levels) strcat(header, "<set_drive_levels>\t");
		if (api_id == DDP_API_set_drive_levels_SMARTVAR) strcat(header, "<set_drive_levels_SMARTVAR>\t");
		if (api_id == DDP_API_set_compare_levels) strcat(header, "<set_compare_levels>\t");
		if (api_id == DDP_API_set_compare_levels_SMARTVAR) strcat(header, "<set_compare_levels_SMARTVAR>\t");
		if (api_id == DDP_API_set_load_levels) strcat(header, "<set_load_levels>\t");
		if (api_id == DDP_API_set_load_levels_SMARTVAR) strcat(header, "<set_load_levels_SMARTVAR>\t");
		if (api_id == DDP_API_fetch_level_definitions) strcat(header, "<fetch_level_definitions>\t");
		if (api_id == DDP_API_set_levels) strcat(header, "<set_levels>\t");
		if (api_id == DDP_API_get_compare_result) strcat(header, "<get_compare_result>\t");
		if (api_id == DDP_API_set_pin_control) strcat(header, "<set_pin_control>\t");
		if (api_id == DDP_API_define_send_waveform) strcat(header, "<define_send_waveform>\t");
		if (api_id == DDP_API_define_receive_waveform) strcat(header, "<define_receive_waveform>\t");
		if (api_id == DDP_API_define_receive_waveform_AREC) strcat(header, "<define_receive_waveform_AREC>\t");
		if (api_id == DDP_API_load_waveform_MSWF_SEND) strcat(header, "<load_waveform_MSWF_SEND>\t");
		if (api_id == DDP_API_load_waveform_MSINT_SEND) strcat(header, "<load_waveform_MSINT_SEND>\t");
		if (api_id == DDP_API_load_waveform_ARRAY_SEND) strcat(header, "<load_waveform_ARRAY_SEND>\t");
		if (api_id == DDP_API_load_waveform_MSWF) strcat(header, "<load_waveform_MSWF>\t");
		if (api_id == DDP_API_load_waveform_MSINT) strcat(header, "<load_waveform_MSINT>\t");
		if (api_id == DDP_API_load_waveform_ARRAY) strcat(header, "<load_waveform_ARRAY>\t");
		if (api_id == DDP_API_load_waveform_MSWF_AREC) strcat(header, "<load_waveform_MSWF_AREC>\t");
		if (api_id == DDP_API_load_waveform_MSINT_AREC) strcat(header, "<load_waveform_MSINT_AREC>\t");
		if (api_id == DDP_API_load_waveform_ARRAY_AREC) strcat(header, "<load_waveform_ARRAY_AREC>\t");
		if (api_id == DDP_API_arm_waveform) strcat(header, "<arm_waveform>\t");
		if (api_id == DDP_API_arm_waveform_OFFSET_COUNT) strcat(header, "<arm_waveform_OFFSET_COUNT>\t");
		if (api_id == DDP_API_arm_waveform_TRIGGER) strcat(header, "<arm_waveform_TRIGGER>\t");
		if (api_id == DDP_API_arm_waveform_OFFSET_COUNT_TRIGGER) strcat(header, "<arm_waveform_OFFSET_COUNT_TRIGGER>\t");
		if (api_id == DDP_API_arm_waveform_TRIGGER_PIN) strcat(header, "<arm_waveform_TRIGGER_PIN>\t");
		if (api_id == DDP_API_read_waveform_MSWF_SEND) strcat(header, "<read_waveform_MSWF_SEND>\t");
		if (api_id == DDP_API_read_waveform_MSINT_SEND) strcat(header, "<read_waveform_MSINT_SEND>\t");
		if (api_id == DDP_API_read_waveform_MSWF) strcat(header, "<read_waveform_MSWF>\t");
		if (api_id == DDP_API_read_waveform_MSINT) strcat(header, "<read_waveform_MSINT>\t");
		if (api_id == DDP_API_read_waveform_MSWF_AREC) strcat(header, "<read_waveform_MSWF_AREC>\t");
		if (api_id == DDP_API_read_waveform_MSINT_AREC) strcat(header, "<read_waveform_MSINT_AREC>\t");
		if (api_id == DDP_API_release_waveform_SEND) strcat(header, "<release_waveform_SEND>\t");
		if (api_id == DDP_API_release_waveform) strcat(header, "<release_waveform>\t");
		if (api_id == DDP_API_release_waveform_AREC) strcat(header, "<release_waveform>\t");
		if (api_id == DDP_API_query_waveform_SEND) strcat(header, "<query_waveform_SEND>\t");
		if (api_id == DDP_API_query_waveform) strcat(header, "<query_waveform>\t");
		if (api_id == DDP_API_query_waveform_AREC) strcat(header, "<query_waveform_AREC>\t");
		if (api_id == DDP_API_abort_waveform) strcat(header, "<abort_waveform>\t");
		if (api_id == DDP_API_config_waveform_strobe) strcat(header, "<config_waveform_strobe>\t");
		if (api_id == DDP_API_load_pattern) strcat(header, "<load_pattern>\t");
		if (api_id == DDP_API_select_pattern) strcat(header, "<select_pattern>\t");
		if (api_id == DDP_API_unload_pattern) strcat(header, "<unload_pattern>\t");
		if (api_id == DDP_API_load_pattern_list) strcat(header, "<load_pattern_list>\t");
		if (api_id == DDP_API_unload_pattern_list) strcat(header, "<unload_pattern_list>\t");
		if (api_id == DDP_API_set_vector_opcode) strcat(header, "<set_vector_opcode>\t");
		if (api_id == DDP_API_set_vector_timeset) strcat(header, "<set_vector_timeset>\t");
		if (api_id == DDP_API_set_vector_pindata) strcat(header, "<set_vector_pindata>\t");
		if (api_id == DDP_API_set_vector_pindata_SMARTVAR) strcat(header, "<set_vector_pindata_SMARTVAR>\t");
		if (api_id == DDP_API_set_serial_match) strcat(header, "<set_serial_match>\t");
		if (api_id == DDP_API_set_cpu_flag) strcat(header, "<set_cpu_flag>\t");
		if (api_id == DDP_API_get_seq_flag) strcat(header, "<get_seq_flag>\t");
		if (api_id == DDP_API_clear_seq_flag) strcat(header, "<clear_seq_flag>\t");
		if (api_id == DDP_API_get_pattern_to_cpu_message) strcat(header, "<get_pattern_to_cpu_message>\t");
		if (api_id == DDP_API_start_pattern) strcat(header, "<start_pattern>\t");
		if (api_id == DDP_API_start_pattern_START) strcat(header, "<start_pattern_START>\t");
		if (api_id == DDP_API_start_pattern_START_STOP) strcat(header, "<start_pattern_START_STOP>\t");
		if (api_id == DDP_API_halt_pattern) strcat(header, "<halt_pattern>\t");
		if (api_id == DDP_API_set_pattern_jump_indirect_target) strcat(header, "<set_pattern_jump_indirect_target>\t");
		if (api_id == DDP_API_get_pattern_cycle_count) strcat(header, "<get_pattern_cycle_count>\t");
		if (api_id == DDP_API_get_pattern_execution_state) strcat(header, "<get_pattern_execution_state>\t");
		if (api_id == DDP_API_set_pattern_pause) strcat(header, "<set_pattern_pause>\t");
		if (api_id == DDP_API_clear_pattern_pause) strcat(header, "<clear_pattern_pause>\t");
		if (api_id == DDP_API_wait_pattern_event) strcat(header, "<wait_pattern_event>\t");
		if (api_id == DDP_API_single_step_pattern) strcat(header, "<single_step_pattern>\t");
		if (api_id == DDP_API_continue_pattern) strcat(header, "<continue_pattern>\t");
		if (api_id == DDP_API_enable_pattern_pause_locations) strcat(header, "<enable_pattern_pause_locations>\t");
		if (api_id == DDP_API_disable_pattern_pause_locations) strcat(header, "<disable_pattern_pause_locations>\t");
		if (api_id == DDP_API_run_pattern) strcat(header, "<run_pattern>\t");
		if (api_id == DDP_API_run_pattern_RET_REASON) strcat(header, "<run_pattern_RET_REASON>\t");
		if (api_id == DDP_API_run_pattern_START_LABEL) strcat(header, "<run_pattern_START_LABEL>\t");
		if (api_id == DDP_API_run_pattern_START_LABEL_RET_REASON) strcat(header, "<run_pattern_START_LABEL_RET_REASON>\t");
		if (api_id == DDP_API_run_pattern_START_STOP_LABEL) strcat(header, "<run_pattern_START_STOP_LABEL>\t");
		if (api_id == DDP_API_run_pattern_START_STOP_RET_REASON) strcat(header, "<run_pattern_START_STOP_RET_REASON>\t");
		if (api_id == DDP_API_set_history) strcat(header, "<set_history>\t");
		if (api_id == DDP_API_set_history_trigger_FILE) strcat(header, "<set_history_trigger_FILE>\t");
		if (api_id == DDP_API_set_history_trigger_CYCLE_COUNT) strcat(header, "<set_history_trigger_CYCLE_COUNT>\t");
		if (api_id == DDP_API_set_fail_mode) strcat(header, "<set_fail_mode>\t");
		if (api_id == DDP_API_clear_fails) strcat(header, "<clear_fails>\t");
		if (api_id == DDP_API_mask_fails) strcat(header, "<mask_fails>\t");
		if (api_id == DDP_API_mask_fails_FILE) strcat(header, "<mask_fails_FILE>\t");
		if (api_id == DDP_API_unmask_fails) strcat(header, "<unmask_fails>\t");
		if (api_id == DDP_API_unmask_fails_FILE) strcat(header, "<unmask_fails_FILE>\t");
		if (api_id == DDP_API_did_pattern_pass) strcat(header, "<did_pattern_pass>\t");
		if (api_id == DDP_API_get_pattern_fail_count) strcat(header, "<get_pattern_fail_count>\t");
		if (api_id == DDP_API_did_pattern_fail) strcat(header, "<did_pattern_fail>\t");
		if (api_id == DDP_API_get_pin_fail_count) strcat(header, "<get_pin_fail_count>\t");
		if (api_id == DDP_API_get_history_count) strcat(header, "<get_history_count>\t");
		if (api_id == DDP_API_get_history_data) strcat(header, "<get_history_data>\t");
		if (api_id == DDP_API_define_func_dlog_char) strcat(header, "<define_func_dlog_char>\t");
		if (api_id == DDP_API_read_pattern_result) strcat(header, "<read_pattern_result>\t");
		if (api_id == DDP_API_get_pattern_pin_count) strcat(header, "<get_pattern_pin_count>\t");
		if (api_id == DDP_API_get_vector_count) strcat(header, "<get_vector_count>\t");
		if (api_id == DDP_API_get_pin_fail_mask) strcat(header, "<get_pin_fail_mask>\t");
		if (api_id == DDP_API_get_pattern_stop_vector_number) strcat(header, "<get_pattern_stop_vector_number>\t");
		if (api_id == DDP_API_get_pattern_pin_info) strcat(header, "<get_pattern_pin_info>\t");
		if (api_id == DDP_API_get_pattern_source_info) strcat(header, "<get_pattern_source_info>\t");
		if (api_id == DDP_API_save_pattern_results_vcd_WAVE_LENGTH) strcat(header, "<save_pattern_results_vcd_WAVE_LENGTH>\t");
		if (api_id == DDP_API_save_pattern_results_vcd) strcat(header, "<save_pattern_results_vcd>\t");
	}

	dump_data_to_file("DDP", time_ddp, DDP_API_COUNT, info, header);

}
