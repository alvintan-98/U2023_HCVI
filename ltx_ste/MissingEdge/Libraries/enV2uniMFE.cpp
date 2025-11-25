#include <Unison.h>

/** UnisonMicroFlowEmulation Library **/

using namespace std;

// enVision To Unison MicroFlow Emulation functions

// General support assumes that Force values can be multisite but limits, ranges,
// etc will be single site

// **************************************************************************************
// These functions are the primary ones used in general programs!
// Note: These routines have not been fully debugged. Please verify correct operation
// Please provide any updates so they can be included.
// **************************************************************************************

// this can be compiled with coding error warnings enabled or with it turned off once verified
#define ERROR_ENABLE true
#define ADVISORY_ENABLE false

BoolM UMFE_Continue_patterns(BoolS Override_fails, BoolS Disable_datalog, StringS Datalog_message){
	BoolM MyValue;
	DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
	DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, MyValue, UTL_VOID);
	if (MyValue.AnyEqual(true)) {
// 	IO.Print(IO.Stdout,"TRUE");
	}
	else {
// 	IO.Print(IO.Stdout,"FALSE");
	}
	return MyValue;
}

// *********************************************************************************

BoolM UMFE_Time_delay(FloatS Delay_value){
	BoolM RETVAL;
	RETVAL = true;
	TIME.Wait(Delay_value);
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Set_active_adapterboard(Adapterboard Adapterboard_name){
	BoolM RETVAL;
	RETVAL = true;
	TestProg.SetActiveAdapterboard(Adapterboard_name);
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Set_active_binmap(BinMap Binmap_name){
	BoolM RETVAL;
	RETVAL = true;
	TestProg.SetActiveBinMap(Binmap_name);
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Set_active_flow(Flow Flow_name){
	BoolM RETVAL;
	RETVAL = true;
	TestProg.SetActiveFlow(Flow_name);
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Set_active_patternmap(PatternMap Patternmap_name){
	BoolM RETVAL;
	RETVAL = true;
	TestProg.SetActivePatternMap(Patternmap_name);
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Test_patterns(StringS Pattern_index, StringS Operation, IntS Ignore_fail_count, BoolS Override_fails, BoolS Disable_datalog, StringS Datalog_message, StringS Log_enable, PinML Log_pins, BoolS Char_enable, PinML Char_pins, BoolS Char_by_pin, StringS Acquisition_method, StringS Independent_char_axis, StringS Dependent_char_axis){
	TMResultM pat_boolean;
	DIGITAL.TestPattern (Pattern_index, Disable_datalog, pat_boolean);
	if (ADVISORY_ENABLE) cout << "UMFE " << "Test_patterns" << "-- only partially coded" << endl;
	return(pat_boolean);
}

// *********************************************************************************

BoolM UMFE_Pin_connections(PinML Pins, StringS Control_mode, StringS Connection){
	BoolM RETVAL;
	RETVAL = true;
	if (Control_mode == "Operation:CONNECT_TO_DUT") {
		if (Connection == "Connect:HIGH_SPEED") {
			DIGITAL.Connect(Pins, DIGITAL_DCL_TO_DUT);
		}
		else if (Connection == "Connect:PARALLEL_PARAMETRIC_UNIT") {
			VI.Connect(Pins, VI_TO_DUT, VI_MODE_LOCAL);
		}
		else {
			// ?? CPMU.Connect(Pins);
			if (ERROR_ENABLE) cout << "UMFE " << "Pin_connections -- action not coded yet" << endl;
		}
	}
	else if (Control_mode == "Operation:DISCONNECT_FROM_DUT") {
		if (Connection == "Connect:HIGH_SPEED") {
			DIGITAL.Disconnect(Pins, DIGITAL_DCL_TO_DUT);
		}
		else if (Connection == "Connect:PARALLEL_PARAMETRIC_UNIT") {
			VI.Disconnect(Pins);
		}
		else {
			if (ERROR_ENABLE) cout << "UMFE " << "Pin_connections -- action not coded yet" << endl;
			// ?? CPMU.Disconnect(Pins);
		}
	}
	else if (Control_mode == "Operation:RELAY_CONTROL") {
		if (Connection == "Connect:LOW") if (ERROR_ENABLE) {
			CBIT.Close(Pins);
		}
		else if (Connection == "Connect:HIGH") if (ERROR_ENABLE) {
			CBIT.Open(Pins);
		}
	}
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Pin_modes(PinML Pins, StringS Operation, StringS Driver, StringS Comparator, StringS Load){
	BoolM RETVAL;
	RETVAL = true;
	if (Operation ==   "Mode:CHANGE") {
		if (Driver == "Drivers:DRIVER_NO_CHANGE") ;

		if (Comparator == "Comparators:COMPARATOR_NO_CHANGE"); 
		if (Comparator == "Comparators:DISABLE_ALL_FAILS") {
			if (ERROR_ENABLE) cout << "UMFE " << "Pin_modes" << " -- action not coded yet" << endl;
		}
		if ( Load == "Loads:LOADS_OFF") {
			DIGITAL.SetLoadMode(Pins, DIGITAL_LD_MODE_OFF);
		}
		else if ( Load == "Loads:LOADS_NORMAL") { // assume Rload for diamondX
			DIGITAL.SetLoadMode(Pins, DIGITAL_LD_MODE_RLOAD);
		}
		else if (Load == "Loads:DRIVE_HIGH") {
			if (ERROR_ENABLE) cout << "UMFE " << "Pin_modes" << " -- action not coded yet" << endl;
		}
		else if (Load == "Loads:DRIVE_LOW") {
			if (ERROR_ENABLE) cout << "UMFE " << "Pin_modes" << " -- action not coded yet" << endl;
		}
		else {
			if (ERROR_ENABLE) cout << "UMFE " << "Pin_modes" << " -- action not coded yet" << endl;
		}
	}
	else {
	if (ERROR_ENABLE) cout << "UMFE " << "Pin_modes" << " -- action not coded yet" << endl;
	}
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Set_pin_state(PinML Pins, StringS Pin_state){
	BoolM RETVAL;
	RETVAL = true;
	if (Pin_state == "State:HIGH_LEVEL") {
		DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_HIGH);
	}
	else if (Pin_state == "State:LOW_LEVEL") {
		DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_LOW);
	}
	else if (Pin_state == "State:DRIVE_OFF") {
		DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_OFF);
	}
	else {
		if (ERROR_ENABLE) cout << "UMFE " << "Test_pin_state" << " unknown drive state!" << endl;
	}
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Test_pin_state(PinML Pins, StringS Pin_state, StringS Datalog_message, StringS Log_enable, PinML Log_pins){
	TMResultM RETVAL;
	if (Pin_state == "State:COMPARE_HIGH") {
		RETVAL = DIGITAL.TestCompareState(Pins, DIGITAL_CMP_STATE_HIGH);
	}
	else if (Pin_state == "State:COMPARE_LOW") {
		RETVAL = DIGITAL.TestCompareState(Pins, DIGITAL_CMP_STATE_LOW);
	}
	else if (Pin_state == "State:COMPARE_FLOAT") {
		RETVAL = DIGITAL.TestCompareState(Pins, DIGITAL_CMP_STATE_FLOAT);
	}
	else {
		if (ERROR_ENABLE) cout << "UMFE " << "Test_pin_state" << " unknown drive state!" << endl;
	}
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Pin_levels(PinML Pins, FloatM Vin_low, FloatM Vin_high, FloatM Vout_low, FloatM Vout_high, FloatM Vout_common, FloatM Iout_low, FloatM Iout_high, FloatM V_reference, FloatM Clamp_low, FloatM Clamp_high, FloatM V_termination){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Pin_levels" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Current(PinML Pins, StringS Control_mode, FloatM Forced_value, FloatM Min_allowed_voltage, FloatM Max_allowed_voltage, FloatM Max_expected_voltage){
	BoolM RETVAL;
	RETVAL = true;
	if (Control_mode == "Control:APPLY") {
		VI.Gate(Pins, VI_GATE_OFF_LOZ);
		TIME.WaitForAllDelays();

		VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
		VI.Force(Pins, VI_FORCE_I, Forced_value, Forced_value*1.2, Max_allowed_voltage, Min_allowed_voltage);
		VI.SetMeasureVRange(Pins, Max_expected_voltage);
		VI.Gate(Pins, VI_GATE_ON);
	}
	else if (Control_mode == "Control:REMOVE") {
		VI.Gate(Pins, VI_GATE_OFF_LOZ);
		TIME.WaitForAllDelays();

		VI.Force(Pins, VI_FORCE_I, Forced_value, Forced_value*1.2, Max_allowed_voltage, Min_allowed_voltage);
		VI.SetMeasureVRange(Pins, Max_expected_voltage);
		VI.Disconnect(Pins);
	}
	else if (Control_mode == "Control:CONNECT") {
		VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.WaitForAllDelays();

		VI.Force(Pins, VI_FORCE_I, Forced_value, Forced_value*1.2, Max_allowed_voltage, Min_allowed_voltage);
		VI.SetMeasureVRange(Pins, Max_expected_voltage);
		VI.Disconnect(Pins);
	}
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Voltage(PinML Pins, StringS Control_mode, FloatM Forced_value, FloatS Max_expected_current, FloatS Min_allowed_current, FloatS Max_allowed_current){
	BoolM RETVAL;
	RETVAL = true;
	if (Control_mode == "Control:APPLY") {
		VI.Gate(Pins, VI_GATE_OFF_LOZ);
		TIME.WaitForAllDelays();

		VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
		VI.Force(Pins, VI_FORCE_V, Forced_value, Forced_value*1.2, Max_allowed_current, Min_allowed_current);
		VI.SetMeasureIRange(Pins, Max_expected_current);
		VI.Gate(Pins, VI_GATE_ON);
	}
	else if (Control_mode == "Control:REMOVE") {
		VI.Gate(Pins, VI_GATE_OFF_LOZ);
		TIME.WaitForAllDelays();

		VI.Force(Pins, VI_FORCE_V, Forced_value, Forced_value*1.2, Max_allowed_current, Min_allowed_current);
		VI.SetMeasureIRange(Pins, Max_expected_current);
		VI.Disconnect(Pins);
	}
	else if (Control_mode == "Control:CONNECT") {
		VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.WaitForAllDelays();

		VI.Force(Pins, VI_FORCE_V, Forced_value, Forced_value*1.2, Max_allowed_current, Min_allowed_current);
		VI.SetMeasureIRange(Pins, Max_expected_current);
		VI.Disconnect(Pins);
	}
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Test_current(PinML Pins, FloatM Max_expected_current, FloatM Measurement_delay, IntS Averages, IntS Pattern_index, StringS Method_of_test, FloatM Low_limit, FloatM High_limit, StringS Datalog_message, StringS Log_enable, BoolS Char_enable, StringS Char_axis){
	TMResultM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Test_current" << " not populated yet!" << endl;
	RETVAL=TM_PARAM_FAIL;
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Test_voltage(PinML Pins, FloatM Max_expected_voltage, IntS Averages, FloatM Measurement_delay, FloatM Low_limit, FloatM High_limit, StringS Datalog_message, StringS Log_enable, BoolS Char_enable, StringS Char_axis){
	TMResultM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Test_voltage" << " not populated yet!" << endl;
	RETVAL=TM_PARAM_FAIL;
	return(RETVAL);
}

// *********************************************************************************

FloatM UMFE_Measure_current(PinML Pins, FloatM Max_expected_current, FloatM Measurement_delay, IntS Averages, IntS Pattern_index, StringS Method_of_test, StringS Log_enable, BoolS Char_enable, StringS Char_axis){
	FloatM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Measure_current" << " not populated yet!" << endl;
	RETVAL=-999.999;
	return(RETVAL);
}

// *********************************************************************************

FloatM UMFE_Measure_voltage(PinML Single_pin, FloatM Max_expected_voltage, FloatM Measurement_delay, IntS Averages, StringS Log_enable, BoolS Char_enable, StringS Char_axis){
	FloatM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Measure_voltage" << " not populated yet!" << endl;
	RETVAL=-999.999;
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Multi_test_current(PinML Pins, FloatM Max_expected_current, FloatM Measurement_delay, IntS Averages, FloatM Low_limit, FloatM High_limit, StringS Datalog_message, StringS Log_enable, BoolS Char_enable, StringS Char_axis){
	TMResultM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Multi_test_current" << " not populated yet!" << endl;
	RETVAL=TM_PARAM_FAIL;
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Multi_test_voltage(PinML Pins, FloatM Max_expected_voltage, FloatM Measurement_delay, IntS Averages, FloatM Low_limit, FloatM High_limit, StringS Datalog_message, StringS Log_enable, BoolS Char_enable, StringS Char_axis){
	TMResultM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Multi_test_voltage" << " not populated yet!" << endl;
	RETVAL=TM_PARAM_FAIL;
	return(RETVAL);
}

// *********************************************************************************

FloatM UMFE_Multi_measure_current(PinML Pins, FloatM Max_expected_current, FloatM Measurement_delay, IntS Averages, StringS Log_enable, BoolS Char_enable, StringS Char_axis){
	FloatM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Multi_measure_current" << " not populated yet!" << endl;
	RETVAL=-999.999;
	return(RETVAL);
}

// *********************************************************************************

FloatM UMFE_Multi_measure_voltage(PinML Pins, FloatM Max_expected_voltage, IntS Averages, FloatM Measurement_delay, StringS Log_enable, BoolS Char_enable, StringS Char_axis){
	FloatM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Multi_measure_voltage" << " not populated yet!" << endl;
	RETVAL=-999.999;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Multi_voltage(PinML Pins, StringS Control_mode, FloatM Forced_value, FloatM Max_expected_current){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Multi_voltage" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Test_float(FloatM Test_value, FloatS Low_limit, FloatS High_limit, StringS Datalog_message, PinML Message_pins){
	TMResultM RETVAL;
	if (Message_pins.ValidGroup()) RETVAL = DLOG.Value( Test_value, Low_limit, High_limit, UTL_VOID, Datalog_message);
	else RETVAL = DLOG.Value( Message_pins, Test_value, Low_limit, High_limit, UTL_VOID, Datalog_message);
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Test_float_array(FloatM Test_value, FloatS Low_limit, FloatS High_limit, StringS Datalog_message, PinML Message_pins){
	TMResultM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Test_float_array" << " not populated yet!" << endl;
	RETVAL = TM_PARAM_FAIL;
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Test_integer(IntS Test_value, IntS Low_limit, IntS High_limit, StringS Datalog_message, PinML Message_pins){
	TMResultM RETVAL;
	if (Message_pins.ValidGroup()) RETVAL = DLOG.Value( Test_value, Low_limit, High_limit, UTL_VOID, Datalog_message);
	else RETVAL = DLOG.Value( Message_pins, Test_value, Low_limit, High_limit, UTL_VOID, Datalog_message);
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Search_multi_parameter(StringS Axis_setup, StringS Search_algorithm, StringS Search_micro_flow, BoolS Output_run_time_errors, StringS Log_enable, PinML Log_pins, BoolS Char_enable, PinML Char_pins, BoolS Char_by_pin, StringS Acquisition_method, StringS Char_axis){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Search_multi_parameter" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Search_one_parameter(PinML Pins, Parameter _Parameter, FloatS Start_search_at, FloatS Stop_search_at, FloatS Search_step_size, StringS Search_algorithm, StringS Search_micro_flow, BoolS Output_run_time_errors, StringS Log_enable, PinML Log_pins, BoolS Char_enable, PinML Char_pins, BoolS Char_by_pin, StringS Acquisition_method, StringS Char_axis){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Search_one_parameter" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

// *********************************************************************************

FloatM UMFE_Measure_frequency(PinML Single_pin, FloatM Max_expected_frequency, StringS Sample_size, StringS Method_of_test, IntS Pattern_index, StringS Log_enable, BoolS Char_enable, StringS Char_axis, IntS Number_of_pulses, FloatM Gate_time, FloatM Resolution){
	FloatM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Measure_frequency" << " not populated yet!" << endl;
	RETVAL=-999.999;
	return(RETVAL);
}

// *********************************************************************************

TMResultM UMFE_Test_frequency(PinML Single_pin, FloatM Max_expected_frequency, StringS Sample_size, StringS Method_of_test, IntS Pattern_index, FloatM Low_limit, FloatM High_limit, StringS Datalog_message, StringS Log_enable, BoolS Char_enable, StringS Char_axis, IntS Number_of_pulses, FloatM Gate_time, FloatM Resolution){
	TMResultM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "Test_frequency" << " not populated yet!" << endl;
	RETVAL=TM_PARAM_FAIL;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_etic_write_int(StringS Address, PinML Pins, IntS Write_value){
	BoolM RETVAL;
	RETVAL = false;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_write_int" << " not supported!" << endl;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_etic_current_pmu(PinML Pins, FloatM Forced_value, FloatM Current_range, FloatM Voltage_range, FloatM Low_clamp, FloatM High_clamp, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_current_pmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_etic_current_ppmu(PinML Pins, FloatM Forced_value, FloatM Current_range, FloatM Low_clamp, FloatM High_clamp, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_current_ppmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

// *********************************************************************************

FloatM UMFE_etic_measure_current_pmu(PinML Pins, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode){
	FloatM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_current_pmu" << " not populated yet!" << endl;
	RETVAL=-999.999;
	return(RETVAL);
}

// *********************************************************************************

FloatM UMFE_etic_measure_current_ppmu(PinML Pins, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode){
	FloatM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_current_ppmu" << " not populated yet!" << endl;
	RETVAL=-999.999;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_etic_voltage_pmu(PinML Pins, FloatM Forced_value, FloatM Voltage_range, FloatM Current_range, FloatM Low_clamp, FloatM High_clamp, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_voltage_pmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_etic_voltage_ppmu(PinML Pins, FloatM Forced_value, FloatM Current_range, StringS Control_mode, FloatM Delay_value){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_voltage_ppmu" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

// *********************************************************************************

FloatM UMFE_etic_measure_voltage_pmu(PinML Single_pin, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode){
	FloatM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_voltage_pmu" << " not populated yet!" << endl;
	RETVAL=-999.999;
	return(RETVAL);
}

// *********************************************************************************

FloatM UMFE_etic_measure_voltage_ppmu(PinML Single_pin, FloatM Range, IntS Averages, FloatM Delay_value, StringS Control_mode){
	FloatM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_measure_voltage_ppmu" << " not populated yet!" << endl;
	RETVAL=-999.999;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_etic_read_pattern_running(IntS Ipg_num){
	BoolM RETVAL;
	if (ERROR_ENABLE) cout << "UMFE " << "etic_read_pattern_running" << " not populated yet!" << endl;
	RETVAL=false;
	return(RETVAL);
}

// *********************************************************************************

BoolM UMFE_Update_hardware(){
	BoolM RETVAL;
	RETVAL = false;
	if (ERROR_ENABLE) cout << "UMFE " << "Update_hardware" << " not supported!" << endl;
	return(RETVAL);
}
