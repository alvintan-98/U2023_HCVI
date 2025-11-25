/*************************************************************************

                   Copyright (c) 1989-1994 LTX Corporation
                            ALL RIGHTS RESERVED
                   Printed in the United States of America

This software is protected by the copyright law as an unpublished work.

This software is proprietary, trade secrets and confidential information
of LTX Corporation and may be disclosed and used only as authorized in a
license agreement authorizing and controlling such use and disclosure.

                        RESTRICTED RIGHTS LEGEND

Use, duplication or disclosure by the U.S. Government is subject to
restrictions as set forth in subparagraph (c) (1) (ii) of the Rights in
Technical Data and Computer Software clause at DFARS 252.227-7013 or
subparagraphs (c) (1) and (2) of the Commercial Computer
Software--Restricted Rights clause at 48 CFR 52.227-19 as applicable.

                     LTX Corporation,
                     LTX Park@University Avenue
                     Westwood, Massachusetts 02090-2306

*************************************************************************/

#ifndef TM_GLOBALS_H
#define TM_GLOBALS_H

#include <stdio.h>
#ifndef RTTS_STUBS_H
#endif

#ifndef RTLS_STUBS_H
#include <rtls_stubs.h>
#endif

#ifndef RTUS_STUBS_H
#endif

#ifndef DEVICE_HXX
#endif

#ifndef MID_HXX
#endif

#ifndef TMMID_HXX
#endif

#ifndef LOG_OBJECT_HXX
#endif

#ifndef LEVELS_HXX
#include <Levels.hxx>
#endif

#ifndef AXIS_HXX
#endif

#ifndef EVC_RUNTIME_HXX
#endif

#ifndef TESTPROG_HXX
#endif


#ifndef ENVISION_EXTERNALS
#include <EnvisionExternals.hxx>
#endif

#include <ExprEnums.2>

#ifndef __DATE__
#define __DATE__ ""
#endif


//##################################################### TM enumerated lists
//#                                                                       #
//#  Declarations of general enumerated lists.                            #
//#                                                                       #
//#########################################################################

enum EVt_log_column_types {
    TM_LOG_NONE,
    TM_LOG_FLOAT,
    TM_LOG_COMPOSITE_STRING,
    TM_LOG_STRING
};

enum ev_RTLS_period_mode {
    NORMAL   = 0,
    EXTERNAL = 1
};

enum EVt_simulator_reg {
    EVt_CAPACITANCE_REG,
    EVt_CURRENT_REG,
    EVt_FREQUENCY_REG,
    EVt_FUNCTIONAL_REG,
    EVt_EVEN_POWER_REG,
    EVt_ODD_POWER_REG,
    EVt_RELAY_REG,
    EVt_SEARCH_REG,
    EVt_VOLTAGE_REG,
    EVt_PPMU_CURRENT_REG
};


//##################################################### Global declarations
//#                                                                       #
//#  These are the TestMethod global file declarations.                   #
//#                                                                       #
//#########################################################################
const int EVt_MAX_SIZE_OF_ERR_MSG    = 256,
          EVt_NUMBER_OF_AVERAGES     =   5,
          EVt_CHAR_GROUP_ONLY        =   1,
          EVt_CHAR_PER_PIN_ONLY      =   2,
          EVt_CHAR_GROUP_AND_PER_PIN =   3;

extern char      EVt_msg[EVt_MAX_SIZE_OF_ERR_MSG * 2]; // String array.
extern char*     EVt_result_colors[];              // Array of colors
extern tm_rslt   EVt_global_result;
extern tm_rslt   EVt_latched_fail_result;
extern evc_Pgid  EVt_total_log_pins;
extern EVO_Log*  EVt_Cal_object;
extern int32     MF_minor_id;

#define EVt_DUT_PINS  (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_NULL)
#define EVt_DUT_POWER (const ev_RTLS_pin_type_flags)(PT_POWER | PT_DC | PT_HIGHPOWER | PT_NULL)


//############################################################### TM extern
//#                                                                       #
//#  External declarations and defines.                                   #
//#                                                                       #
//#########################################################################

//----- Macros:
#define EVm_CHAR_PINS_PER_USER (Char_by_pin ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY)
// defined in Multi_Type.hxx now.
//#define EVt_ABS(value) (((value) == TR_NO_FLOAT) ? (value) : (((value) < 0.0) ? -(value) : (value)))
#define EVt_CHAR_PINS_PER_USER (Characterize_by_pin_arg[column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY)
#define EVt_COMPLEMENT(value) (((value) == TR_NO_FLOAT) ? (value) : -(value))
#define EVt_CONNECTED_TO_TESTER tr_sp->hwp_to_hw
#define EVt_CREATE_GROUP ev_PG_Allocate()
#define EVt_DATALOG_ON ((evc_RunTime::GetDatalogState() == EVC_DATALOG_ON) ? TRUE : FALSE)
#define EVt_DELETE_GROUP(group) ev_PG_Deallocate((int)(group))
#define EVt_END_TEST(Fail_test,Fail_DUT_setup,Fail_search) { TM_result = PARAM_FAIL; if (EVt_last_column_test(Fail_test, Fail_DUT_setup, Fail_search, &TM_result, column)) break; }
#define EVt_EXECUTE_COLUMN_LOOP_END(Fail_test,Fail_DUT_setup,Fail_search) if (EVt_last_column_test(Fail_test, Fail_DUT_setup, Fail_search, &TM_result, column)) break; } EVt_TM_conclusion();
#define EVt_EXECUTE_COLUMN_LOOP_START for (column = 0; column < number_of_columns; column++) {\
        if (Test_enable_arg[column] == BYPASS || Test_enable_arg[column] == ON_FAIL_ONLY_EXECUTION && EVt_latched_fail_result == PASS) { Test_result_arg[column] = NO_TEST; continue; }\
        EVt_breakpoint(BIT_2, "before testing", column);
#define EVt_MAJOR_ID EV_CURTP->GetMajorId()
#define EVt_MAX_CONSTRAINT evc_RunTime::GetMaxConstraint
#define EVt_MIN_MAX(val1,val2) (((val1) == TR_NO_FLOAT) ? (val2) : ((EVt_ABS(val1) < EVt_ABS(val2)) ? (val2) : (val1)))
#define EVt_MIN_CONSTRAINT evc_RunTime::GetMinConstraint
#define EVt_MORE_NEGATIVE(t1,t2,r1,r2) ((t1 != TR_NO_FLOAT) ? ((t1 < 0.0) ? r1 : r2) : ((t2 < 0.0) ? r1 : r2))
// defined in Multi_Type.hxx
//#define EVt_NEG_ABS(value) (((value) == TR_NO_FLOAT) ? (value) : (((value) < 0.0) ? (value) : -(value)))
#define EVt_NUMBER_OF_PATTERN_STOPS evc_RunTime::GetNumberOfStops()
#define EVt_PARAMCHECK_COLUMN_LOOP_END } if (EVt_invalid_device_tool_selection(__FILE__, __LINE__)) return(FALSE);
#define EVt_PARAMCHECK_COLUMN_LOOP_START for (column = 0; column < number_of_columns; column++) {if (Test_enable_arg[column] == BYPASS || Test_enable_arg[column] == FLOW_ONLY) continue;
#define EVt_PARAM_CHECK_ON ((param_checking_t)EV_CURTP->GetParamCheck() != PARAM_FORCE_OFF ? TRUE : TRUE) // Run-time error checks are always required in test methods. -- SPR 80592.
#define EVt_PIN_STATES_IF_SELECTED(Fail_test,Fail_DUT_setup,Fail_search,index,override,pins_high,pins_low,minor_id) { \
    if (Test_enable_arg[column] != FLOW_ONLY) {\
        if (index != TR_NO_INT)\
            if (!override) {\
                if (!test_patterns(index, EV_PATT_NORM, EV_EX_PASS, TR_NO_INT, TR_NO_INT, TR_NO_FLOAT, column * 10000 + 1000, __FILE__, __LINE__)) {\
                    TM_result = DUT_SETUP_FAIL;\
                    if (EVt_last_column_test(Fail_test, Fail_DUT_setup, Fail_search, &TM_result, column))\
                        break; \
                }\
            }\
            else execute_patterns(index, TRUE, column * 10000 + 1000, __FILE__, __LINE__);\
        if ((pins_high).Valid())\
            set_pins(pins_high, LS_HIGH, minor_id, __FILE__, __LINE__);\
        if ((pins_low).Valid())\
            set_pins(pins_low, LS_LOW, minor_id, __FILE__, __LINE__); } \
    }
#define EVt_PINS_USED_BY_PATTERN evc_RunTime::GetPatternPins()
#define EVt_RELOAD_LOW_SPEED_MODES evc_RunTime::ReloadLospeedAttributes()
#define EVt_SET_ACTIVE_PINS(pins_under_test) evc_RunTime::MaskUntestedPins(pins_under_test)
#define EVt_TEST_OBJECT_NAME evc_RunTime::GetTestObjectName()
#define EVt_TM_RETURN(enum_value,color_table) { EVT_SetResultColor(color_table[(int)enum_value]); return(enum_value); }


//########## Functions:
//----- MicroFlow:
extern boolean
EVm_both_limits_missing(const float  limit_1,
                        const float  limit_2,
                        const char*  file,
                        const int    line);

void EVm_breakpoint(const int    bit_value,
                    const char*  bkpt_msg);
extern void
EVm_error(const char*  error_msg,
          const char*  file,
          const int    line);

extern tr_float_t
EVm_execute_search(const Search_method  Search_algorithm,
                         evc_Search&    Param_search,
                   const boolean        OK_to_log,
                   const char*          file,
                   const int            line);

extern boolean
EVm_functional_log_data(const tm_rslt    test_result,
                              evc_Pgid&  log_pins,
                              char*      file,
                        const int        line);

extern boolean
EVm_incorrect_pin_type(const evc_Pgid&               pin_def,
                       const ev_RTLS_pin_type_flags  expected_type,
                       const char*                   argument_name,
                             char*                   file,
                       const int                     line);

extern boolean
EVm_invalid_analysis_arguments(Log                     log_enable,
                               evc_Pgid&               log_pins,
                         const ev_RTLS_pin_type_flags  expected_type,
                         const char*                   file,
                         const int                     line);

extern boolean
EVm_invalid_axis_object(const EVO_Axis*  Axis_input,
                        const char*      file,
                        const int        line);

extern boolean
EVm_invalid_char_arguments(BaseSymbol*             axis,
                           evc_Pgid&               char_pins,
                     const ev_RTLS_pin_type_flags  expected_type,
                     const char*                   file,
                     const int                     line);

extern boolean
EVm_invalid_char_pairs(BaseSymbol*  indep_axis,
                       BaseSymbol*  dep_axis,
                       evc_Pgid&    char_pins,
                 const char*        file,
                 const int          line);

extern boolean
EVm_invalid_float_value(const float      argument,
                        const char*      arg_msg,
                        const reg_names  constraint,
                        const evc_Pgid&  pins,
                        const int        prefix,
                        const char*      units,
                        const char*      file,
                        const int        line);

extern boolean
EVm_invalid_pattern_index(const int      pattern_index,
                          const boolean  required,
                          const char*    file,
                          const int      line);

extern boolean
EVm_Is_Pin_group(evc_Pgid&  Pin_test,
           const char*      file,
           const int        line);

extern void
EVm_MF_conclusion();

extern boolean
EVm_negative_limits(const float  low_limit,
                    const float  high_limit,
                    const char*  file,
                    const int    line);
                    
extern boolean
EVm_negative_meas_delay(const float  meas_delay,
                        const char*  file,
                        const int    line);

//----- Test Method:
extern boolean
EVt_both_limits_missing(const float  limit_1,
                        const float  limit_2,
                        const int    column,
                        const char*  file,
                        const int    line);

extern void
EVt_breakpoint(const int    bit_value,
               const char*  bkpt_msg,
               const int    column_number = -1);

extern void
EVt_breakpoint(const int        bit_value,
               const char*      bkpt_msg,
               const evc_Pgid&  test_pins,
               const int        column_number);

extern void
EVt_calibrate_capacitance(const char*    TM_name,
                          const char*    file,
                          const int32    line,
                          const boolean  TM_called = TRUE);

extern boolean
EVt_characterization(const int            per_pin_char,
                     const int            column,
                     const float          (*char_function)(evc_Pgid&),
                     const char*          dep_msg,
                     const char*          dep_unit,
                           EVO_Axis*      Axis_setup,
                     const Search_method  Search_algorithm,
                     const char*          file,
                     const int            line);

extern void
EVt_column_error(const char*  error_msg,
                 const int    column,
                 const char*  file,
                 const int    line);

extern void
EVt_column_warning(const char*  warning_msg,
                   const int    column,
                   const char*  file,
                   const int    line);

extern void
EVt_delay(const float  value,
          const char*  pgid,
          const char*  file,
          const int32  line);

extern void
EVt_error(const char*  error_msg,
          const char*  file,
          const int    line);

extern tm_rslt
EVt_execute_micro_flow(BaseSymbol*  Micro_flow_sequence,
                 const int          column,
                 const char*        expected_type,
                 const char*        file,
                 const int          line);

extern void
EVt_force_simulation_result(const int                reg_value,
                            const EVt_simulator_reg  reg);

extern void
EVt_force_simulation_result(const tr_float_t         reg_value,
                            const EVt_simulator_reg  reg);

extern void
EVt_force_simulation_result(const tr_float_t         reg_value,
                            const tr_float_t         range,
                            const EVt_simulator_reg  reg);

extern boolean
EVt_float_argument_missing(const float  argument,
                           const char*  arg_msg,
                           const int    column,
                           const char*  file,
                           const int    line);

extern reg_names
EVt_freq_constraint();

extern boolean
EVt_functional_log_data(const boolean  test_result,
                        const int      column,
                              char*    file,
                        const int      line);

extern int32
EVt_get_cbits(const evc_Pgid&  test_pins,
              const char*      TM_id,
              const char*      file,
              const int        line);

extern char*
EVt_get_float_string(const char*  msg,
                     const float  value,
                     const char*  unit);

extern boolean
EVt_incorrect_pin_type(const evc_Pgid&               pin_def,
                       const ev_RTLS_pin_type_flags  expected_type,
                       const char*                   argument_name,
                       const int                     column,
                       const char*                   file,
                       const int                     line);

extern boolean
EVt_initialize_log_object(float*                low_limit,
                          float*                high_limit,
                    const int                   data_per_column,
                          char*                 title,
                    const char*                 file,
                    const int                   line,
                    const char*                 msg1,
                          char*                 unit1,
                    const EVt_log_column_types  type1 = TM_LOG_FLOAT,
                    const char*                 msg2 = "",
                    const char*                 unit2 = "",
                    const EVt_log_column_types  type2 = TM_LOG_NONE,
                    const char*                 msg3 = "",
                    const char*                 unit3 = "",
                    const EVt_log_column_types  type3 = TM_LOG_NONE);

extern void
EVt_initialize_output_args(int       number_of_columns,
                           tm_rslt*  test_result,
                           float*    parameter_1_result = NULL,
                           float*    parameter_2_result = NULL,
                           int*      int_result = NULL);

extern boolean
EVt_invalid_analysis_arguments(const ev_RTLS_pin_type_flags  expected_type,
                               const int                     column,
                                     char*                   file,
                               const int                     line,
                               const tm_rslt                 type_1 = NO_TEST,
                               const tm_rslt                 type_2 = NO_TEST,
                               const tm_rslt                 type_3 = NO_TEST);

extern boolean
EVt_invalid_axis_object(const EVO_Axis*  Axis_input,
                        const int        column,
                        const char*      file,
                        const int        line);

extern boolean
EVt_invalid_capacitance_value(const float  value,
                              const int    column,
                              const char*  file,
                              const int    line);

extern boolean
EVt_invalid_char_arguments(const ev_RTLS_pin_type_flags  expected_type,
                           const int                     column,
                                 char*                   file,
                           const int                     line);

extern boolean
EVt_invalid_char_pairs(const EVO_Axis*  char_dep_1,
                       const EVO_Axis*  char_dep_2,
                       const EVO_Axis*  char_dep_3,
                       const EVO_Axis*  char_dep_4,
                       const EVO_Axis*  char_dep_5,
                       const int        column,
                       const char*      file,
                       const int        line);

extern boolean
EVt_invalid_device_tool_selection(const char*  file,
                                  const int    line);

extern boolean
EVt_invalid_float_value(const float      argument,
                        const char*      arg_msg,
                        const reg_names  constraint,
                        const int        prefix,
                        const char*      units,
                        const int        column,
                        const char*      file,
                        const int        line);

extern boolean
EVt_invalid_levels_object(const Levels*  Levels_input,
                          const int      column,
                          const char*    file,
                          const int      line);

extern boolean
EVt_invalid_pattern_index(const boolean  required,
                          const int      column,
                          const char*    file,
                          const int      line);

extern boolean
EVt_Is_Pin_group(const int    column,
                 const char*  file,
                 const int    line);

extern boolean
EVt_last_column_test(const boolean   Fail_test,
                     const boolean   DUT_setup,
                     const boolean   Fail_search,
                           tm_rslt*  TM_result,
                     const int       column);

extern boolean
EVt_log_data(const int      column,
             const float    (*meas_function)(evc_Pgid&),
             const char*    file,
             const int      line,
             const boolean  send_to_log_tool = TRUE);

extern float
EVt_max_positive_value(const float  value1,
                       const float  value2);

extern float
EVt_measure_capacitance(      evc_Pgid&  Test_pin,
                        const float      period,
                        const float      pull_up_I,
                        const float      pull_up_V,
                        const float      drive_V,
                        const char*      pgid,
                              char*      file,
                        const int32      line);

extern tr_float_t
EVt_measure_current_pmu(const evc_Pgid&   Test_pins,
                        const tr_float_t  current_range,
                        const tr_float_t  simulator_measurement,
                        const tr_float_t  delay,
                        const char*       pgid,
                              char*       file,
                        const int         line);

extern float
EVt_measure_frequency(const evc_Pgid&            Test_pin,
                      const int32                pattern_index,
                      const float                interval,
                      const ev_RTLS_period_mode  period_mode,
                            int32*               number_of_pulses,
                      const char*                pgid,
                            char*                file,
                      const int32                line);

extern boolean
EVt_negative_limits(const float  low_limit,
                    const float  high_limit,
                    const int    column,
                    const char*  file,
                    const int    line);

boolean
EVt_negative_meas_delay(const float  meas_delay,
                        const int    column,
                        const char*  file,
                        const int    line);

inline evc_Pgid
EVt_next_pin(evc_Pgid&  pin_group,
             int        next_pin)
{
    if (pin_group.IsGroup())
        return(pin_group.GetPgid(next_pin));
    else
        return(pin_group);
}

extern boolean
EVt_No_PatSeq(const int    column,
              const char*  file,
              const int    line);

extern boolean
EVt_pattern_continue();

extern boolean
EVt_pattern_in_continuous_mode();

extern void
EVt_ParamCheck_init(int           number_of_columns,
                    Seq_en*       test_enable,
                    tm_rslt*      test_result,
                    evc_Pgid*     test_pins,
                    int32*        preset_pattern_index,
                    evc_Pgid*     analysis_pins,
                    Log*          log_enable,
                    tm_rslt*      simulate_results,
                    boolean*      characterization_enable,
                    evc_Pgid*     characterization_pins,
                    BaseSymbol**  independent_axis_1,
                    BaseSymbol**  independent_axis_2,
                    BaseSymbol**  independent_axis_3,
                    BaseSymbol**  independent_axis_4,
                    BaseSymbol**  independent_axis_5,
              const statement_id  TM_type,
              const char*         TM_name);

extern reg_names
EVt_pmu_current_constraint(const boolean  get_pmu = TRUE);

extern reg_names
EVt_pmu_voltage_constraint(const boolean  get_pmu = TRUE);

extern void
EVt_stop_pattern_if_running();

extern void
EVt_TM_conclusion();

extern boolean
EVt_TM_initialization(evm_BaseTestMethod*  TM_used,
                      int                  number_of_columns,
                      Seq_en*              test_enable,
                      evc_Pgid*            test_pins,
                      int32*               preset_pattern_index,
                      evc_Pgid*            analysis_pins,
                      Log*                 log_enable,
                      tm_rslt*             simulate_results,
                      boolean*             characterization_enable,
                      evc_Pgid*            characterization_pins,
                      BaseSymbol**         independent_axis_1,
                      BaseSymbol**         independent_axis_2,
                      BaseSymbol**         independent_axis_3,
                      BaseSymbol**         independent_axis_4,
                      BaseSymbol**         independent_axis_5,
                const statement_id         TM_type,
                const char*                TM_name,
                const char*                file,
                const int                  line,
                      tm_rslt*             test_result,
                const boolean              extended = TRUE,
                const boolean              characterization = TRUE,
                const boolean              pins_required = TRUE);

extern boolean
EVt_two_axis_char(EVO_Axis*      char_dep_1,
                  EVO_Axis*      char_dep_2,
                  EVO_Axis*      char_dep_3,
                  EVO_Axis*      char_dep_4,
                  EVO_Axis*      char_dep_5,
            const int            per_pin_char,
            const int            column,
            const Search_method  Search_algorithm,
            const char*          file,
            const int            line);

extern void
EVt_voltage_pmu(const evc_Pgid&       Test_pins,
                const tr_float_t      voltage_value,
                const tr_float_t      voltage_range,
                const tr_float_t      current_range,
                const tr_float_t      lo_clamp,
                const tr_float_t      hi_clamp,
                const ev_RTLS_on_off  unit_control,
                const tr_float_t      delay,
                const char*           pgid,
                      char*           file,
                const int             line);

extern void
EVt_warning(const char*  warning_msg,
            const char*  file,
            const int    line);


//################################################### PECX support routines
//#                                                                       #
//#  The following routines are designed to support the programming of    #
//#  the MM option for High Voltage pin card.                             #
//#                                                                       #
//#########################################################################
extern void
EVm_PECX_cbits(      evc_Pgid&  control_pins,
               const int        cbit_pattern,
               const char*      pgid,
                     char*      file,
               const int32      line);

extern void
EVm_PECX_define_pins(const evc_Pgid&  Control_pin,
                     const evc_Pgid&  Device_pin,
                     const evc_Pgid&  Select_1,
                     const evc_Pgid&  Select_2,
                     const boolean    PECX3_card_type);

extern boolean
EVm_PECX_calibrate(const char* file_name);

extern boolean
EVm_PECX_diagnostic(const boolean  scope_loop);

extern tr_float_t
EVm_PECX_levels(const evc_Pgid&  device_pin,
                const float      desired_value);

extern boolean
EVm_PECX_load_calfile(const char* file_name);

extern tr_float_t
EVm_PECX_timing(const evc_Pgid&  device_pin,
                const float      desired_value,
                const boolean    rising_edge_cal);


//########################################## duplicate overloading routines
//#                                                                       #
//#  The following routines are old forms of macros/functions declared    #
//#  above.                                                               #
//#                                                                       #
//#########################################################################
extern boolean
EVt_TM_initialization(evm_BaseTestMethod*  TM_used,
                      int                  number_of_columns,
                      boolean*             test_enable,
                      evc_Pgid*            test_pins,
                      int32*               preset_pattern_index,
                      evc_Pgid*            analysis_pins,
                      Log*                 log_enable,
                      tm_rslt*             simulate_results,
                      boolean*             characterization_enable,
                      evc_Pgid*            characterization_pins,
                      BaseSymbol**         independent_axis_1,
                      BaseSymbol**         independent_axis_2,
                      BaseSymbol**         independent_axis_3,
                      BaseSymbol**         independent_axis_4,
                      BaseSymbol**         independent_axis_5,
                const statement_id         TM_type,
                const char*                TM_name,
                const char*                file,
                const int                  line,
                      tm_rslt*             test_result,
                const boolean              extended = TRUE,
                const boolean              characterization = TRUE);

extern void
EVt_ParamCheck_init(int           number_of_columns,
                    boolean*      test_enable,
                    tm_rslt*      test_result,
                    evc_Pgid*     test_pins,
                    int32*        preset_pattern_index,
                    evc_Pgid*     analysis_pins,
                    Log*          log_enable,
                    tm_rslt*      simulate_results,
                    boolean*      characterization_enable,
                    evc_Pgid*     characterization_pins,
                    BaseSymbol**  independent_axis_1,
                    BaseSymbol**  independent_axis_2,
                    BaseSymbol**  independent_axis_3,
                    BaseSymbol**  independent_axis_4,
                    BaseSymbol**  independent_axis_5,
              const statement_id  TM_type,
              const char*         TM_name);


#endif
