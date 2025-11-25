//################################################################################
//
//   Copyright (C) LTX 1999-2000.  All rights reserved.
//
//   Created:  Jose Avila,  Date 10-30-99
//   Purpose:  Custom resistance Test Method for TI Contact Resistance tests.
//   History:
//
//################################################################################

#include "CREStest.hxx"
#include "CREStest.mid"
// #define VX250 // R10.5.2 requires it

//######## Globals:
class ev_RM_Context : public ev_TM_LocalContext {
public:
    ev_multi_float  I1, I2;
    float           meas_delay, meas_range;
    boolean         Make_before_break;
    int             Averages;

    ev_RM_Context();
    ~ev_RM_Context();
};
ev_RM_Context::ev_RM_Context() : ev_TM_LocalContext(),
         I1(0.0), I2(0.0), meas_range(0.0), Averages(5) { };
inline ev_RM_Context::~ev_RM_Context() { };

//########################################################### CREStest_meas
//#                                                                       #
//#  Function to be invoked by characterization routine.                  #
//#                                                                       #
//#########################################################################
static const ev_multi_float CREStest_meas(evc_Pgid&  Test_pins) {
ev_SiteIterator  EVs_ActiveIter(&EVs_ACTIVE_SITES);
ev_multi_float   total_measurement = (ev_multi_float)TR_NO_FLOAT, measurement;
ev_RM_Context*   Globals = (ev_RM_Context*) EVt_TM_LocalContext();

    if (EVt_CONNECTED_TO_TESTER) {
        levels(Test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, EVt_ABS(Globals->I1), TR_NO_FLOAT, EVt_NEG_ABS(Globals->I1), TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, "I2_setup", __FILE__, __LINE__);
        measurement = measure_voltage_ppmu(Test_pins, Globals->meas_range, Globals->Averages, Globals->meas_delay, "CREStest_meas1", __FILE__, __LINE__);
        ev_SiteNumber EVs_site;
        for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next())
            total_measurement[EVs_site] = measurement[EVs_site];

        levels(Test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, EVt_ABS(Globals->I2), TR_NO_FLOAT, EVt_NEG_ABS(Globals->I2), TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, "I2_setup", __FILE__, __LINE__);
        measurement = measure_voltage_ppmu(Test_pins, Globals->meas_range, Globals->Averages, Globals->meas_delay, "CREStest_meas2", __FILE__, __LINE__);
        for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next())
            total_measurement[EVs_site] = EVt_ABS((total_measurement[EVs_site] - measurement[EVs_site]) / (Globals->I2[EVs_site] - Globals->I1[EVs_site]));
    }
    else total_measurement = EVt_simulated_user_result;
//----- Return measurement:
    return(total_measurement);
}  // End of CREStest_meas

//########################################################### CREStest_char
//#                                                                       #
//#  Acquire actual measurement.                                          #
//#                                                                       #
//#########################################################################
static const float CREStest_char(evc_Pgid&  char_test_pins) {

ev_multi_float measurement = CREStest_meas(char_test_pins);
ev_SiteIterator EVs_Iter(&EVs_ACTIVE_SITES);
    return(measurement[EVs_Iter.Start()]);
}  // End of CREStest_char

//################################################################# Execute
//#                                                                       #
//#  This is the actual main TestMethod function, where execution starts  #
//#                                                                       #
//#########################################################################
#define column Globals.Column

ev_multi_int32 CREStest::Execute() {
Region_Timer rt("CREStest::Execute", __FILE__, __LINE__, 0);
CREStest_ARGUMENT_ARRAYS;
ev_RM_Context Globals;

//############## Run common initialization routines:
float*  limit_low = new float[number_of_columns];
float*  limit_high = new float[number_of_columns];
ev_SiteIterator  EVs_ActiveIter(&EVs_ACTIVE_SITES);
ev_SiteNumber    active_site= EVs_ActiveIter.Start();
    for (column = 0; column < number_of_columns; column++) {
        limit_low[column] = Low_limit_arg[column][active_site];
        limit_high[column] = High_limit_arg[column][active_site];
    }
    if (!EVt_TM_initialization((evm_BaseTestMethod*)this, number_of_columns,
       Test_enable_arg, Test_pins_arg, NULL, Analysis_pins_arg,
       Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg,
       Characterization_pins_1_arg, Independent_axis_1_arg,
       Characterization_pins_2_arg, Independent_axis_2_arg,
       Characterization_pins_3_arg, Independent_axis_3_arg,
       Characterization_pins_4_arg, Independent_axis_4_arg,
       TM_CURRENT, "CREStest", __FILE__, __LINE__, Test_result_arg)
    || !EVt_initialize_log_object(limit_low, limit_high, 1, "Measured Resistance", __FILE__, __LINE__, "", "Ohm")) {
        delete[] limit_low;
        delete[] limit_high;
        EVs_TM_RETURN(PARAM_FAIL);
    }

//############## Start the actual testing...
{
EVt_EXECUTE_COLUMN_LOOP_START;
Region_Timer rt1("CREStest::Execute -- Column Loop", __FILE__, __LINE__, 0);

//----- Check additional errors, if enabled:
ev_SiteIterator EVs_Iter1(&EVs_ACTIVE_SITES);
    if (Test_enable_arg[column] != FLOW_ONLY && EVt_PARAM_CHECK_ON) {
        if (EVt_float_argument_missing(Forced_current_1_arg[column], "Forced_current_1", column, __FILE__, __LINE__))
            EVs_TM_RETURN(PARAM_FAIL);
        if (EVt_float_argument_missing(Forced_current_2_arg[column], "Forced_current_2", column, __FILE__, __LINE__))
            EVs_TM_RETURN(PARAM_FAIL);
        if (EVt_both_limits_missing(Low_limit_arg[column], High_limit_arg[column], column, __FILE__, __LINE__))
            EVs_TM_RETURN(PARAM_FAIL);
    }

//############## Perform test...
    Globals.I1         = Forced_current_1_arg[column];
    Globals.I2         = Forced_current_2_arg[column];
    Globals.meas_range = Max_expected_voltage_arg[column];
    Globals.meas_delay = Measurement_delay_arg[column];
    Globals.Averages   = Measurement_averages_arg[column];

//----- Change return result, if in simulator:
    if (!EVt_CONNECTED_TO_TESTER)
        EVt_simulated_user_result = Simulator_measurement_arg[column] == TR_NO_FLOAT ? 0.0 : Simulator_measurement_arg[column];

//----- Setup levels, if requested:
    if (Test_enable_arg[column] != FLOW_ONLY && Levels_setup_arg[column] != NULL)
        ev_RunTime.ExecuteColumnSetup (column, Levels_setup_arg[column]);

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
ev_multi_int32  MF_result, TM_result;
    TM_result = (ev_multi_int32)PASS;  // Initialize variable
    if (Test_enable_arg[column] == DEFAULT_EXECUTION
     || Test_enable_arg[column] == ON_FAIL_ONLY_EXECUTION
     || Test_enable_arg[column] == UNCONDITIONAL_EXECUTION
     || Test_enable_arg[column] == FLOW_AFTER_PRESET
     || Test_enable_arg[column] == FLOW_ONLY)
        TM_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);

//----- Set the Pin cards to the Forced_current_1 value:
    if (Test_enable_arg[column] != FLOW_ONLY)
        levels(Test_pins_arg[column], TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, EVt_NEG_ABS(Globals.I1), EVt_NEG_ABS(Globals.I1), EVt_ABS(Globals.I1), EVt_ABS(Globals.I1), TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, "I1_setup", __FILE__, __LINE__);
        set_pins(Test_pins_arg[column], LS_OFF, "Loads_setup", __FILE__, __LINE__);

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
    if (Test_enable_arg[column] == FLOW_AFTER_SETUP) {
        MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
        EVs_UPDATE_TM_RESULT(MF_result);
    }

//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& START ACTUAL TEST:
    if (Test_enable_arg[column] != FLOW_ONLY) {
ev_SiteIterator EVs_ActiveIter1(&EVs_ACTIVE_SITES);
//----- Make first measurment:
        (void)test_voltage_ppmu(Test_pins_arg[column], -Globals.meas_range, Globals.meas_range, Globals.meas_range, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_EX_PASS, column * 10000 + 1, __FILE__, __LINE__);

//----- Breakpoint if used:
        EVt_breakpoint(BIT_2, "after first vo;tage measurement", column);

//----- Save each pin's data:
ev_multi_float first_meas[1024];
        int pin_counter = 0;
        for (pin_counter = 0; ; pin_counter++) { // Save values
evc_Pgid    Pin_test = EVt_next_pin(Test_pins_arg[column], pin_counter);
            if (!Pin_test.Valid())
                break;  // End of pin group
            EVe_BaseEtic::ResultFloat(Pin_test, first_meas[pin_counter]);
//----- Terminate loop if single pin or fail:
            if ((Test_pins_arg[column]).IsPin())
                break;  // Single pin group
        } // End of for (pin_counter = 0; ... loop

//----- Setup second current and measure again:
        levels(Test_pins_arg[column], TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, EVt_NEG_ABS(Globals.I2), TR_NO_FLOAT, EVt_NEG_ABS(Globals.I2), TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, "I1_setup", __FILE__, __LINE__);
        (void)test_voltage_ppmu(Test_pins_arg[column], -Globals.meas_range, Globals.meas_range, Globals.meas_range, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_EX_PASS, column * 10000 + 2, __FILE__, __LINE__);

//----- Compute resistance and test for each pin:
evc_Pgid  worst_pin_max;
evc_Pgid  worst_pin_min;

        for (ev_SiteNumber EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
ev_multi_float max_value = (ev_multi_float) -1e50;
ev_multi_float min_value = (ev_multi_float) 1e50;

            for (pin_counter = 0; ; pin_counter++) {
evc_Pgid Pin_test = EVt_next_pin(Test_pins_arg[column], pin_counter);
                if (!Pin_test.Valid())
                    break;  // End of pin group
//----- Make pass/fail decision:
float           measurement, test_value;
                measurement = EVe_BaseEtic::ResultFloat(Pin_test, EVs_site);
                if (EVt_CONNECTED_TO_TESTER)
                    test_value = EVt_ABS(Globals.I2[EVs_site] - Globals.I1[EVs_site]) > 1e-20
                        ? EVt_ABS((measurement - first_meas[pin_counter][EVs_site]) / (Globals.I2[EVs_site] - Globals.I1[EVs_site])) : TR_NO_FLOAT;
                else test_value = EVt_simulated_user_result;
//----- printf("I1=%f, I2=%f, pin_result=%f, measurement=%f, test_value=%f\n",Globals.I1[EVs_site],Globals.I2[EVs_site],first_meas[pin_counter][EVs_site],measurement,test_value);
                if (test_value > max_value[EVs_site]) {
                    max_value[EVs_site] = test_value;
                    worst_pin_max = Pin_test;
                }
                if (test_value < min_value[EVs_site]) {
                    min_value[EVs_site] = test_value;
                    worst_pin_min = Pin_test;
                }

//----- Terminate loop if single pin or fail:
                if ((Test_pins_arg[column]).IsPin())
                    break;  // Single pin group
            } // End of for (pin_counter = 0; ... loop
ev_multi_boolean column_result_max = test_float(worst_pin_max, max_value, Low_limit_arg[column], High_limit_arg[column], "Ohm", "Worst pin max", EV_EX_PASS, column * 10000 + 3, __FILE__, __LINE__);
ev_multi_boolean column_result_min = test_float(worst_pin_min, min_value, Low_limit_arg[column], High_limit_arg[column], "Ohm", "Worst pin min", EV_EX_PASS, column * 10000 + 3, __FILE__, __LINE__);
            if (TM_result[EVs_site] == PASS)
                TM_result[EVs_site] = (column_result_max[EVs_site] && column_result_min[EVs_site]) ? PASS : FAIL;
        } // End of site
    }
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& END ACTUAL TEST.

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
    if (Test_enable_arg[column] == FLOW_AFTER_MEASUREMENT) {
        MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
        EVs_UPDATE_TM_RESULT(MF_result);
    }

    if (Test_enable_arg[column] != FLOW_ONLY) {
//############## Log results, if selected...
        if (EVt_log_this_column(column, __FILE__, __LINE__) && !EVt_log_data(column, CREStest_meas, __FILE__, __LINE__))
            EVs_END_TEST(TRUE, TRUE, FALSE);

//############## Perform characterization, if selected...
        if ((Characterization_enable_arg[column] || Characterization_enable_1_arg[column]
        || Characterization_enable_2_arg[column] || Characterization_enable_3_arg[column]
        || Characterization_enable_4_arg[column]) && !EVt_characterization(
           Characterization_enable_arg[column], BINARY, Micro_flow_control_arg[column], NULL,
           Characterization_enable_1_arg[column], BINARY, Micro_flow_control_1_arg[column], NULL,
           Characterization_enable_2_arg[column], BINARY, Micro_flow_control_2_arg[column], NULL,
           Characterization_enable_3_arg[column], BINARY, Micro_flow_control_3_arg[column], NULL,
           Characterization_enable_4_arg[column], BINARY, Micro_flow_control_4_arg[column], NULL,
           EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY,
           column, CREStest_char, "Resistance measurement", "Ohm", __FILE__, __LINE__))
            EVs_END_TEST(TRUE, TRUE, FALSE);

    levels(Test_pins_arg[column], TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, "I1_setup", __FILE__, __LINE__);

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
        if (Test_enable_arg[column] ==  FLOW_AT_END) {
            MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
            EVs_UPDATE_TM_RESULT(MF_result);
        }
    } // End of if (Test_enable_arg...

EVt_EXECUTE_COLUMN_LOOP_END(TRUE, TRUE, FALSE);
} // for AutoProfiler -- column loop
    delete[] limit_low;
    delete[] limit_high;
    return(EVs_global_result);
} // End of CREStest::Execute

//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################
boolean CREStest::ParamCheck() {
CREStest_ARGUMENT_ARRAYS;
ev_RM_Context Globals;

//----- Run initialization routine:
    EVt_ParamCheck_init(number_of_columns, Test_enable_arg, Test_result_arg,
        Test_pins_arg, NULL, Analysis_pins_arg, Log_enable_arg,
        Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg,
        Characterization_pins_1_arg, Independent_axis_1_arg,
        Characterization_pins_2_arg, Independent_axis_2_arg,
        Characterization_pins_3_arg, Independent_axis_3_arg,
        Characterization_pins_4_arg, Independent_axis_4_arg,
        TM_CURRENT, "CREStest");

EVt_PARAMCHECK_COLUMN_LOOP_START;
//----- Entry objects:
    if (EVt_incorrect_pin_type(Test_pins_arg[column], EVt_DUT_PINS, "Test_pins", column, __FILE__, __LINE__)
//----- Check Max_allowed_current and Max_expected_current values:
    || EVt_invalid_float_value(Max_expected_voltage_arg[column], "Max_expected_voltage", EVt_pmu_voltage_constraint(FALSE), 0, "V", Test_pins_arg[column], column, __FILE__, __LINE__)
//----- Check Measurement_delay value:
    || EVt_negative_meas_delay(Measurement_delay_arg[column], column, __FILE__, __LINE__)
//----- Verify Levels_input is of type Levels:
    || EVt_invalid_levels_object((Levels*)Levels_setup_arg[column], column, __FILE__, __LINE__)
//----- Check Analysis argument:
    || EVt_invalid_analysis_arguments(EVt_DUT_PINS, column, __FILE__, __LINE__, SEARCH_FAIL)
//----- Check Characterization arguments:
    || EVt_invalid_char_arguments(Characterization_enable_arg[column], Characterization_enable_1_arg[column], Characterization_enable_2_arg[column], Characterization_enable_3_arg[column], Characterization_enable_4_arg[column], EVt_DUT_PINS, column, __FILE__, __LINE__))
        return(FALSE);

//----- Check Forced_current values:
    if (EVt_invalid_float_value(EVt_ABS(Forced_current_1_arg[column]), "Forced_current_1", (reg_names)EVp_IOL, -3, "A", Test_pins_arg[column], column, __FILE__, __LINE__))
        return(FALSE);
    if (EVt_invalid_float_value(EVt_ABS(Forced_current_2_arg[column]), "Forced_current_2", (reg_names)EVp_IOL, -3, "A", Test_pins_arg[column], column, __FILE__, __LINE__))
        return(FALSE);

//----- Do one site at a time:
ev_SiteIterator EVs_Iter(&EVs_LOADED_SITES);
    for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next()) {
//----- Check Low_limit and High_limit values: 
        if (EVt_negative_limits(Low_limit_arg[column][EVs_site], High_limit_arg[column][EVs_site], column, __FILE__, __LINE__))
            return(FALSE);
float   highest_currect_force = (float)(Forced_current_1_arg[column][EVs_site] == TR_NO_FLOAT ? Forced_current_2_arg[column][EVs_site]
            : (Forced_current_2_arg[column][EVs_site] == TR_NO_FLOAT ? Forced_current_1_arg[column][EVs_site]
                : (EVt_ABS(Forced_current_1_arg[column][EVs_site]) > EVt_ABS(Forced_current_2_arg[column][EVs_site])
                    ? Forced_current_1_arg[column][EVs_site] : Forced_current_2_arg[column][EVs_site])));
        if (Low_limit_arg[column][EVs_site] != TR_NO_FLOAT && EVt_invalid_float_value(Low_limit_arg[column][EVs_site] * highest_currect_force, "Low_limit (in V)", EVt_pmu_voltage_constraint(FALSE), 0, "V", Test_pins_arg[column], column, __FILE__, __LINE__)
        || High_limit_arg[column][EVs_site] != TR_NO_FLOAT && EVt_invalid_float_value(High_limit_arg[column][EVs_site] * highest_currect_force, "High_limit (in V)", EVt_pmu_voltage_constraint(FALSE), 0, "V", Test_pins_arg[column], column, __FILE__, __LINE__))
            return(FALSE);
    }
//----- Check Measurement_averages argument:
    if (Measurement_averages_arg[column] < 1 || Measurement_averages_arg[column] > 100) {
        EVt_column_error("Measurement_averages value must be an integer between 1 and 100, inclusive.", column, __FILE__, __LINE__);
        Test_result_arg[column] = PARAM_FAIL;
        return(FALSE);
    }

EVt_PARAMCHECK_COLUMN_LOOP_END;
    return(TRUE);
} // End of CREStest::ParamCheck

//############################################################### MakeReady
//#                                                                       #
//#  This function is executed at load time.                              #
//#                                                                       #
//#########################################################################
void CREStest::MakeReady(EVt_MethodStages stage) {
CREStest_ARGUMENT_ARRAYS;

    if (stage == evm_BaseTestMethod::EVt_PRE_SETUP) {
        EVt_initialize_output_args(number_of_columns, Test_result_arg);
        (void)CREStest::ParamCheck();
    }
    else if (stage == evm_BaseTestMethod::EVt_POST_ON_LOAD) {
ev_RM_Context Globals;
        for (column = 0; column < number_of_columns; column++) {
            if (Test_enable_arg[column] == BYPASS || Test_enable_arg[column] == FLOW_ONLY)
                continue;
            evc_RunTime::VerifyPinGroup(Test_pins_arg[column]);
            if (Levels_setup_arg[column] != NULL)
                ev_RunTime.ExecuteColumnSetup(column, Levels_setup_arg[column]);
        }
    }
} // End of CREStest::MakeReady

//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#                                                                       #
//#########################################################################
const char* CREStest::CompileDate() {

   return(__DATE__ " " __TIME__);
} // End of CREStest::CompileDate
