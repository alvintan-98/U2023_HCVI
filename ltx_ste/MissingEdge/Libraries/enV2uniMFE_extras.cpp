#include <Unison.h>

using namespace std;

#define ERROR_ENABLE true
#define ADVISORY_ENABLE false

// **************************************************************************************
// The following are of lesser importantance. Code up on an as needed basis...
// Please provide any additions so they can be included.
// **************************************************************************************


BoolM UMFE_Bitmap_accumulate_fails(StringS Source_bitmap, StringS Target_bitmap, BoolS Clear_target_bitmap, IntS Source_bitmap_fails, IntS Target_bitmap_fails){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Bitmap_accumulate_fails" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_Bitmap_clear_fails(StringS Bitmap){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Bitmap_clear_fails" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_Bitmap_inject_fails(StringS Bitmap, StringS Memory_descriptor, StringS Fail_string, BoolS Reset_bitmap){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Bitmap_inject_fails" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_Characterization_expression(PinML Char_pins, FloatM Char_expression, StringS Char_parameter, StringS Char_comment){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Characterization_expression" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_Characterization_parameter(StringS Search_axis, StringS Search_algorithm, StringS Search_micro_flow, StringS Char_comment){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Characterization_parameter" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_GPIB_access(IntS GPIB_address, StringS Operation, StringS Talk_message, StringS Listen_message, FloatM Measurement, FloatM GPIB_timeout){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "GPIB_access" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_Get_site_value(FloatM Multisite_value, IntS Site){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Get_site_value" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_Output_bitmap(StringS Bitmap, StringS Output_file, BoolS ASCII_output){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Output_bitmap" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_Output_solution(StringS Bitmap, StringS Output_file, BoolS Repairs_only){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Output_solution" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_Pattern_handshake(PinML Single_pin, StringS Operation, StringS Flag, FloatM Timeout, StringS Indirect_address, IntS Counter, IntS Counter_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Pattern_handshake" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_Register(PinML Pins, StringS Address, StringS Operation, FloatM Write_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Register" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_abort_pattern(IntS Ipg_num){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_abort_pattern" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_collect_fails(PinML Single_pin, IntS Pattern_index, IntS Max_fails, FloatM Failing_counts, IntS Number_of_counts, BoolS Single_exec){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_collect_fails" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_connect_pins(PinML Pins, StringS Connection, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_connect_pins" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_disconnect_pins(PinML Pins, StringS Connection, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_disconnect_pins" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_execute_pattern_continue(){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_execute_pattern_continue" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_execute_patterns(IntS Pattern_index, BoolS Override_fails){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_execute_patterns" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_get_cbits(PinML Pins){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_get_cbits" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_get_connect_pins(PinML Pins, StringS Connection, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_get_connect_pins" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_get_current_pmu(PinML Pins, FloatM Forced_value, FloatM Current_range, FloatM Voltage_range, FloatM Low_clamp, FloatM High_clamp, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_get_current_pmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_get_current_ppmu(PinML Pins, FloatM Forced_value, FloatM Current_range, FloatM Low_clamp, FloatM High_clamp, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_get_current_ppmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_get_levels(PinML Pins, FloatM Vin_low, FloatM Vin_high, FloatM Vout_low, FloatM Vout_high, FloatM Iout_low, FloatM Iout_low_range, FloatM Iout_high, FloatM Iout_high_range, FloatM VRef, FloatM Clamp_low, FloatM Clamp_high, FloatM Vtermination){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_get_levels" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_get_pin_mode(PinML Pins, StringS Driver_mode, StringS Strobe_mode, StringS Load_mode){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_get_pin_mode" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_get_voltage_pmu(PinML Pins, FloatM Forced_value, FloatM Voltage_range, FloatM Current_range, FloatM Low_clamp, FloatM High_clamp, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_get_voltage_pmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_get_voltage_ppmu(PinML Pins, FloatM Forced_value, FloatM Current_range, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_get_voltage_ppmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_get_voltage_ps(PinML Pins, FloatM Forced_value, FloatM Range, FloatM Clamp, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_get_voltage_ps" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_levels(PinML Pins, FloatM Vin_low, FloatM Vin_high, FloatM Vout_low, FloatM Vout_high, FloatM Vout_common, FloatM Iout_low, FloatM Iout_low_range, FloatM Iout_high, FloatM Iout_high_range, FloatM VRef, FloatM Clamp_low, FloatM Clamp_high, FloatM Vtermination){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_levels" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_measure_capacitance(PinML Single_pin, FloatM Waveform_period, FloatM Pull_up_current, FloatM Pull_up_voltage, FloatM Drive_voltage){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_capacitance" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_measure_current_ps(PinML Pins, FloatM Range, IntS Averages, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_current_ps" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_measure_current_ps_pattern(PinML Pins, IntS Averages, BoolS Asynchronous){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_current_ps_pattern" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_measure_frequency(PinML Single_pin, IntS Pattern_index, BoolS Override_fails, FloatM Interval, StringS Sample_size, StringS Period_mode, IntS Number_of_pulses, FloatM Gate_time, FloatM Resolution){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_frequency" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_measure_voltage_adc(PinML Single_pin, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_voltage_adc" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_measure_voltage_calibrator(PinML Single_pin, FloatM Range, FloatM Delay_value, FloatM Integration_time, StringS Control_mode){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_voltage_calibrator" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_none(StringS Unimplemented_ETIC_callback){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_none" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_pin_mode(PinML Pins, StringS Driver_mode, StringS Strobe_mode, StringS Load_mode){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_pin_mode" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_pin_type_mix(PinML Pins, StringS Pin_type){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_pin_type_mix" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_read_float(StringS Address, PinML Pins){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_read_float" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_read_int(StringS Address, PinML Pins){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_read_int" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_read_pattern_flag(IntS Ipg_num, IntS Flag_num){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_read_pattern_flag" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_search_ppmu(PinML Single_pin, FloatM Min_voltage, FloatM Max_voltage, FloatM Reset_voltage, FloatM Delay_value, FloatM Voltage_result, StringS Search_status){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_search_ppmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_set_active_sites(IntS Sites_in_binary){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_set_active_sites" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_set_cbits(PinML Pins, IntS Bit_pattern){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_set_cbits" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_set_default_mode(StringS Control_mode){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_set_default_mode" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_set_loaded_sites(){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_set_loaded_sites" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_set_pattern_flag(IntS Ipg_num, IntS Flag_num, IntS Flag_state){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_set_pattern_flag" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_set_pattern_jsri_addr(IntS Ipg_num, StringS Label){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_set_pattern_jsri_addr" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_set_pins(PinML Pins, StringS Pin_state){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_set_pins" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_setup_current_ps_pattern(PinML Pins, StringS Trigger_source){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_setup_current_ps_pattern" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_capacitance(PinML Pins, FloatM Waveform_period, FloatM Pull_up_current, FloatM Pull_up_voltage, FloatM Drive_voltage, FloatM Low_limit, FloatM High_limit, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_capacitance" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_current_pmu(PinML Pins, FloatM Low_limit, FloatM High_limit, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode, StringS Measurement_mode, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_current_pmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_current_ppmu(PinML Pins, FloatM Low_limit, FloatM High_limit, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode, StringS Measurement_mode, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_current_ppmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_current_ppmu_array(PinML Pins, FloatM Low_limit, FloatM High_limit, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode, StringS Measurement_mode, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_current_ppmu_array" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_current_ps(PinML Pins, FloatM Low_limit, FloatM High_limit, FloatM Range, IntS Averages, FloatM Delay_value, BoolS Serial, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_current_ps" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_current_ps_pattern(PinML Pins, FloatM Low_limit, FloatM High_limit, IntS Averages, BoolS Asynchronous, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_current_ps_pattern" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_float(PinML Pins, FloatM Test_value, FloatM Low_limit, FloatM High_limit, StringS Unit, StringS Datalog_message, StringS Expected_result){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_float" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_frequency(PinML Pins, IntS Pattern_index, BoolS Override_fails, FloatM Interval, StringS Sample_size, StringS Period_mode, FloatM Low_limit, FloatM High_limit, StringS Expected_result, StringS Datalog_message, IntS Number_of_pulses, FloatM Gate_time, FloatM Resolution){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_frequency" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_int(PinML Pins, IntS Test_value, IntS Low_limit, IntS High_limit, StringS Unit, StringS Datalog_message, StringS Expected_result){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_int" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_pattern_continue(BoolS Disable_datalog, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_pattern_continue" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_patterns(IntS Pattern_index, StringS Analysis_mode, StringS Expected_result, IntS Ignore_count, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_patterns" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_pins(PinML Pins, StringS Test_pin_state, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_pins" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_pins_seq(PinML Pins, StringS Set_pin_state, StringS Test_pin_state, FloatM Delay_value, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_pins_seq" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_voltage_adc(PinML Pins, FloatM Low_limit, FloatM High_limit, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode, StringS Expected_result){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_voltage_adc" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_voltage_pmu(PinML Pins, FloatM Low_limit, FloatM High_limit, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_voltage_pmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_voltage_ppmu(PinML Pins, FloatM Low_limit, FloatM High_limit, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_voltage_ppmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_test_voltage_ppmu_array(PinML Pins, FloatM Low_limit, FloatM High_limit, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode, StringS Expected_result, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_test_voltage_ppmu_array" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_voltage_ppmu_array(PinML Pins, FloatM Forced_value, FloatM Current_range, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_voltage_ppmu_array" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_voltage_ps(PinML Pins, FloatM Forced_value, FloatM Range, FloatM Clamp, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_voltage_ps" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_wait_for_pattern_flag(IntS Ipg_num, IntS Flag_num, IntS Flag_state, FloatM Timeout_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_wait_for_pattern_flag" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_etic_write_float(StringS Address, PinML Pins, FloatM Write_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_write_float" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_TMU_measure(PinML Pins, BoolS Pins_are_outputs, StringS Arming_mode, StringS Trigger_enable, StringS Measurement_type, PinML Reference_pin, BoolS Reference_is_input, IntS Number_of_samples, IntS Trigger_start_count, IntS Trigger_stop_count, IntS Trigger_stop_count_high, FloatM Bit_cell, FloatM Voltage_strobe_start, FloatM Voltage_strobe_stop, FloatM Measurement_timeout, IntS Pattern_index, BoolS Override_pattern_fails, BoolS Disable_patt_datalog, FloatM Measurement_filter_min, FloatM Measurement_filter_max, FloatM RMS_jitter, FloatM Range, FloatM Min_value, FloatM Max_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "TMU_measure" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_TMU_setup(FloatM Direct_path_start_level, FloatM Direct_path_stop_level, FloatM Direct_path_arm_level, BoolS Select_external_TMU){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "TMU_setup" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_TMU_test(PinML Pins, BoolS Pins_are_outputs, StringS Arming_mode, StringS Trigger_enable, StringS Measurement_type, PinML Reference_pin, BoolS Reference_is_input, IntS Number_of_samples, IntS Trigger_start_count, IntS Trigger_stop_count, IntS Trigger_stop_count_high, FloatM Bit_cell, FloatM Voltage_strobe_start, FloatM Voltage_strobe_stop, FloatM Measurement_timeout, IntS Pattern_index, BoolS Override_pattern_fails, BoolS Disable_patt_datalog, FloatM Measurement_filter_min, FloatM Measurement_filter_max, FloatM Low_limit, FloatM High_limit, StringS Additional_test, FloatM Additional_low_limit, FloatM Additional_high_limit, StringS Datalog_message){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "TMU_test" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

BoolM UMFE_XOR_mode(PinML Pins, StringS Control){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "XOR_mode" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

