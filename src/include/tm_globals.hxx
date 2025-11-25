#ifndef TM_GLOBALS_H
#define TM_GLOBALS_H
/*************************************************************************
                   Copyright (c) 1989-2004 LTX Corporation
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

#include <stdio.h>
#include <math.h>

#include <tr_reg_bit_values.h>
#include <rtts_stubs.h>
#include <rtus_stubs.h>
#include <EnvisionExternals.hxx>
#include <exec_io.hxx>
#include <Mid.hxx>
#include <TMMid.hxx>
#include <ArrayId.hxx>
#include <Axis.hxx>
#include <Device.hxx>
#include <ExprEnums.0>
#include <ExprEnums.1>
#include <ExprEnums.2>
#include <Levels.hxx>
#include <Log.hxx>
#include <ev_timer.hxx>
#include <TMBaseMid.hxx>
#include <TMBaseMid_internal.hxx>
#include <array_typedefs.hxx>
#include <PinGroupExpr.hxx>
#include <TestProg.hxx>
#include <TestProg_TRIL.hxx>
#include <RunTimeData.hxx>
#include <evc_RunTime.hxx>
#include <ev_datalog.hxx>
#include <gpib.hxx>
#include <std_cal.h>
#include <wtdts2070.hxx>

#include <Profiler/Region_Timer.hxx>
#include "evxa/EVX_Types.hxx"
#include <dlog/EV_TestColDlog.hxx>
#include <etic/EVe_AnalogReceive.hxx>
#include "include/Multisite.hxx"
#include "include/ArrayId.hxx"
#include <etic/EVe_BitMap.hxx>
#include "include/tester_config.h"
#include "include/Multi_Int32.hxx"
#include "include/MemoryPageDescriptor.hxx"
#include <etic/EVe_Capacitance.hxx>
#include <etic/EVe_CBits.hxx>
#include "include/etic/EVe_Utilities.hxx"
#include "etic/EVe_CollectFails.hxx"
#include "include/evc_ArrayId.hxx"
#include <etic/EVe_Connect.hxx>
#include "include/rtls_bit_codes.h"
#include "include/Pgid.hxx"
#include "include/Profiler/Region_Timer.hxx"
#include <etic/EVe_CurrentPmu.hxx>
#include "include/rtts_stubs.h"
#include <etic/EVe_CurrentPs.hxx>
#include <etic/EVe_CurrentPsPattern.hxx>
#include <etic/EVe_DCTest.hxx>
#include <etic/EVe_DefaultMode.hxx>
#include <etic/EVe_DigitalReceive.hxx>
#include "include/STSupport.hxx"
#include <etic/EVe_DigitalSend.hxx>
#include <etic/EVe_ExecPatternContinue.hxx>
#include <etic/EVe_ExecutePatterns.hxx>
#include "include/CCTSupport.hxx"
#include <etic/EVe_Fifo.hxx>
#include <etic/EVe_Frequency.hxx>
#include <etic/EVe_LastTest.hxx>
#include <etic/EVe_Levels.hxx>
#include <etic/EVe_ParamSearch.hxx>
#include <etic/EVe_PinMode.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_PpmuSearch.hxx>
#include <etic/EVe_ReadFloat.hxx>
#include "include/Multi_Float.hxx"
#include "include/utility_macros.h"
#include <etic/EVe_ReadInt.hxx>
#include <etic/EVe_SetPins.hxx>
#include <etic/EVe_Sites.hxx>
#include <etic/EVe_TestFloat.hxx>
#include "include/Multi_Boolean.hxx"
#include <etic/EVe_TestInt.hxx>
#include "include/etic/EVe_Fifo.hxx"
#include <etic/EVe_TestPatternContinue.hxx>
#include <etic/EVe_TestPatterns.hxx>


#ifndef __DATE__
#define __DATE__ ""
#endif


//##################################################### TM enumerated lists
//#  Declarations of general enumerated lists.                            #
//#########################################################################
enum EVt_log_column_types {
    TM_LOG_NONE,
    TM_LOG_FLOAT,
    TM_LOG_COMPOSITE_STRING,
    TM_LOG_STRING
};

enum EVt_simulator_reg {
    EVt_FUNCTIONAL_REG,
    EVt_RELAY_REG,
    EVt_FORMAT_MODE_REG
};


EVt_reg_type_enum EVt_GetRegType(int);


//##################################################### Global declarations
//#  These are the TestMethod global file declarations.                   #
//#########################################################################
const int EVt_MAX_SIZE_OF_ERR_MSG      = 256,
          EVt_CHAR_GROUP_ONLY          =   1,
          EVt_CHAR_PER_PIN_ONLY        =   2,
          EVt_CHAR_GROUP_AND_PER_PIN   =   3,
          MAX_NUMBER_OF_CROSSTALK_PINS =  16,
          GPIB_STRING_MAX_LENGTH       = 500;

extern char       EVt_msg[EVt_MAX_SIZE_OF_ERR_MSG * 2]; // String array.
extern const char*      EVt_result_colors[];              // Array of colors
extern tm_rslt    EVt_global_result;
extern tm_rslt    EVt_latched_fail_result;
extern evc_Pgid   EVt_total_log_pins;
extern EVO_Log*   EVt_Cal_object;
extern EVO_Log*   EVt_log_object;
extern EVO_Log*   EVm_log_object;
extern boolean    EVt_PMU_being_used;
extern int32      MF_minor_id;
extern eVt_gpib*  EVt_GPIB_instrument;
extern int16      EVt_GPIB_address;

// Include NUll Pin Types.
#define EVt_DUT_PINS                      (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_NULL)
#define EVt_DUT_REF                       (const ev_RTLS_pin_type_flags)(PT_DCREF | PT_NULL)
#define EVt_DUT_SERDES                    (const ev_RTLS_pin_type_flags)(PT_SERDES | PT_NULL)
#define EVt_DUT_POWER                     (const ev_RTLS_pin_type_flags)(PT_POWER | PT_DC | PT_HIGHPOWER | PT_NULL)
#define EVt_DUT_OR_POWER                  (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_POWER | PT_DC | PT_HIGHPOWER | PT_NULL)
#define EVt_DUT_OR_REF                    (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_DCREF | PT_NULL)
#define EVt_DUT_OR_REF_OR_SERDES          (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_DCREF | PT_SERDES | PT_NULL)
#define EVt_DUT_OR_REF_OR_POWER           (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_DCREF | PT_POWER | PT_DC | PT_HIGHPOWER | PT_NULL)
#define EVt_DUT_OR_REF_OR_POWER_OR_SERDES (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_DCREF | PT_POWER | PT_DC | PT_HIGHPOWER | PT_SERDES | PT_NULL)

// Exclude NUll Pin Types.
#define EVt_NO_NULL_DUT_PINS                      (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE)
#define EVt_NO_NULL_DUT_REF                       (const ev_RTLS_pin_type_flags)(PT_DCREF)
#define EVt_NO_NULL_DUT_SERDES                    (const ev_RTLS_pin_type_flags)(PT_SERDES)
#define EVt_NO_NULL_DUT_POWER                     (const ev_RTLS_pin_type_flags)(PT_POWER | PT_DC | PT_HIGHPOWER)
#define EVt_NO_NULL_DUT_OR_POWER                  (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_POWER | PT_DC | PT_HIGHPOWER)
#define EVt_NO_NULL_DUT_OR_REF                    (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_DCREF)
#define EVt_NO_NULL_DUT_OR_REF_OR_SERDES          (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_DCREF | PT_SERDES)
#define EVt_NO_NULL_DUT_OR_REF_OR_POWER           (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_DCREF | PT_POWER | PT_DC | PT_HIGHPOWER)
#define EVt_NO_NULL_DUT_OR_REF_OR_POWER_OR_SERDES (const ev_RTLS_pin_type_flags)(PT_NORM | PT_MUX | PT_ANALOG | PT_HIGHVOLTAGE | PT_DCREF | PT_POWER | PT_DC | PT_HIGHPOWER | PT_SERDES)

#define LIN_OFFS_MEAS                     0
#define LIN_GAIN_MEAS                     1
#define LIN_DIFF_MEAS                     2
#define LIN_INTG_MEAS                     3


//############################################################### TM extern
//#  External declarations and defines.                                   #
//#########################################################################

//----- Macros:
#define char_out get_execfp( IO_CHAR )
#define datalog_out get_execfp( IO_DD )
#define EVm_CHAR_PINS_PER_USER (Char_by_pin ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY)
// now defined in Multi_Arith_Type.hxx
//#define EVt_ABS(value) (((value) == TR_NO_FLOAT) ? (value) : (((value) < 0.0) ? -(value) : (value)))
#define EVt_CHAR_PINS_PER_USER (Characterize_by_pin_arg[column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY)
#define EVt_CHAR_PINS_PER_USER_n(char_by_pin) ((char_by_pin) ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY)
#define EVt_CONNECTED_TO_TESTER tr_sp->hwp_to_hw
#define EVt_DATALOG_ON ((evc_RunTime::GetDatalogState() == EVC_DATALOG_ON) ? TRUE : FALSE)
#define EVt_EXECUTE_COLUMN_LOOP_END(Fail_test,Fail_DUT_setup,Fail_search) if (EVt_last_column_test(Fail_test, Fail_DUT_setup, Fail_search, &TM_result, column)) break; } EVt_TM_conclusion();
#define EVt_EXECUTE_COLUMN_LOOP_START for (column = 0; column < number_of_columns; column++) {\
        if (Test_enable_arg[column] == BYPASS || Test_enable_arg[column] == ON_FAIL_ONLY_EXECUTION && EVt_latched_fail_result == PASS) { Test_result_arg[column] = NO_TEST; continue; }\
        EVt_breakpoint(BIT_2, "before testing", column);\
        MF_minor_id = column * 10000 + 5000;
#define EVt_MAJOR_ID EV_CURTP->GetMajorId()
#define EVt_MAX_CONSTRAINT evc_RunTime::GetMaxConstraint
#define EVt_MIN_MAX(val1,val2) (((val1) == TR_NO_FLOAT) ? (val2) : ((EVt_ABS(val1) < EVt_ABS(val2)) ? (val2) : (val1)))
#define EVt_MIN_CONSTRAINT evc_RunTime::GetMinConstraint
#define EVt_MORE_NEGATIVE(t1,t2,r1,r2) ((t1 != TR_NO_FLOAT) ? ((t1 < 0.0) ? r1 : r2) : ((t2 < 0.0) ? r1 : r2))
// now defined in Multi_Arith_Type.hxx
//#define EVt_NEG_ABS(value) (((value) == TR_NO_FLOAT) ? (value) : (((value) < 0.0) ? (value) : -(value)))
#define EVt_NUMBER_OF_PATTERN_STOPS evc_RunTime::GetNumberOfStops()
#define EVt_PARAMCHECK_COLUMN_LOOP_END } if (EVt_invalid_device_tool_selection(__FILE__, __LINE__)) return(FALSE);
#define EVt_PARAMCHECK_COLUMN_LOOP_START for (column = 0; column < number_of_columns; column++) {if (Test_enable_arg[column] == BYPASS || Test_enable_arg[column] == FLOW_ONLY) continue;
#define EVt_PARAM_CHECK_ON (TRUE)
#define EVt_RELOAD_LOW_SPEED_MODES evc_RunTime::ReloadLospeedAttributes()
#define EVt_SET_ACTIVE_PINS(pins_under_test) evc_RunTime::MaskUntestedPins(pins_under_test)
#define EVt_TEST_OBJECT_NAME evc_RunTime::GetTestObjectName()
#define EVt_TM_RETURN(enum_value,color_table) { EVT_SetResultColor(color_table[(int)enum_value]); return(enum_value); }

//----- Multisite variables and macros:
extern ev_multi_int32  EVs_global_result;
extern ev_SiteInfo     EVs_active_sites;

#define EVs_ACTIVE_SITES EV_CURTP->GetActiveSites()
#define EVs_APPLY_TO_ACTIVE_SITES(Variable, Value) { ev_SiteIterator EVs_Iter(&EV_CURTP->GetActiveSites()); \
    for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next()) \
        Variable[EVs_site] = Value; }
#define EVs_DEACTIVATE_SITE(site) { EVs_active_sites = EV_CURTP->GetActiveSites(); \
        EVs_active_sites.RemoveSite(site); set_active_sites(EVs_active_sites); }
#define EVs_DISPLAYABLE_SITE EV_CURTP->GetDisplayableSite()
#define EVs_ENABLED_SITES EV_CURTP->GetEnabledSites()
#define EVs_END_TEST(Fail_test,Fail_DUT_setup,Fail_search) { EVs_APPLY_TO_ACTIVE_SITES(TM_result, PARAM_FAIL); \
        if (EVt_last_column_test(Fail_test, Fail_DUT_setup, Fail_search, &TM_result, column)) break; }
#define EVs_LOADED_SITES EV_CURTP->GetLoadedSites()
#define EVs_PIN_STATES_IF_SELECTED(Fail_test,Fail_DUT_setup,Fail_search,index,override,pins_high,pins_low,minor_id) { \
    if (Test_enable_arg[column] != FLOW_ONLY) {\
        if (index != TR_NO_INT)\
            if (!override) {\
    ev_SiteIterator EVs_Iter(&EV_CURTP->GetActiveSites());\
    boolean  EVt_one_site_failed = FALSE;\
    ev_multi_boolean  EVt_test_result = test_patterns(index, EV_PATT_NORM, EV_EX_PASS, TR_NO_INT, TR_NO_FLOAT, column * 10000 + 1000, __FILE__, __LINE__); \
                for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next()) \
                    if (!EVt_test_result[EVs_site]) {\
                        TM_result[EVs_site] = DUT_SETUP_FAIL;\
                        EVt_one_site_failed = TRUE;\
                    } \
                if (EVt_one_site_failed && EVt_last_column_test(Fail_test, Fail_DUT_setup, Fail_search, &TM_result, column))\
                    break; \
            }\
            else execute_patterns(index, TRUE, column * 10000 + 1000, __FILE__, __LINE__);\
        if ((pins_high).Valid())\
            set_pins(pins_high, LS_HIGH, minor_id, __FILE__, __LINE__);\
        if ((pins_low).Valid())\
            set_pins(pins_low, LS_LOW, minor_id, __FILE__, __LINE__); } \
    }
#define EVs_TM_RETURN(enum_value) { ev_SiteIterator EVs_Iter(&EV_CURTP->GetEnabledSites()); \
    for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next()) \
        EVs_global_result[EVs_site] = enum_value; \
    MF_minor_id = 4000; \
    return(EVs_global_result); }
#define EVs_UPDATE_TM_RESULT(value) { ev_SiteIterator EVs_Iter(&EV_CURTP->GetActiveSites()); \
    for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next()) \
        if (TM_result[EVs_site] == PASS) \
            TM_result[EVs_site] = value[EVs_site]; }


//########## Functions:
//----- MicroFlow:

void
EVm_breakpoint(const int    bit_value,
               const char*  bkpt_msg);

extern boolean
EVm_characterization(EVO_Axis*    Vary_axis,
                     evc_Pgid&    test_pins,
                     evc_Pgid&    char_pins,
               const int          per_pin_char,
               const float        (*char_function)(evc_Pgid&),
               const char*        dep_msg,
               const char*        dep_unit,
                     EVO_Axis*    Measure_axis,
               const Char_method  Char_algorithm,
               const char*        file,
               const int          line);

extern boolean
EVm_characterize_expression(const evc_Pgid&       char_pins,
                                  ev_multi_float  char_value,
                            const char*           char_unit,
                            const char*           char_parameter,
                            const char*           char_comment,
                            const char*           file,
                            const int             line);

extern boolean
EVm_characterize_margin_levels(evc_Pgid&  Pins,
                         const int        Level,
                         const int        Pattern_index,
                         const int        Execution,
                         const int        Range_selection,
                         const float      Start_level,
                         const float      Stop_level,
                         const float      Increment_size,
                         const float      Low_margin_limit,
                         const float      High_margin_limit,
                         const int        Write_to_file,
                         const char*      File_name,
                         const boolean    Bypass_scan,
                         const char*      file,
                         const int        line);

extern boolean
EVm_characterize_margin_timing(evc_Pgid&  Pins,
                         const int        Timing,
                         const int        Pattern_index,
                         const int        Execution,
                         const int        Range_selection,
                         const float      Start_timing,
                         const float      Stop_timing,
                         const float      Increment_size,
                         const float      Low_margin_limit,
                         const float      High_margin_limit,
                         const int        Write_to_file,
                         const char*      File_name,
                         const boolean    Bypass_scan,
                         const char*      file,
                         const int        line);

extern boolean
EVm_characterize_parameter_search(EVO_Axis*      Vary_axis,
                                  Search_method  search_type,
                                  BaseSymbol*    uFlow,
                            const char*          char_comment,
                            const char*          file,
                            const int            line);

extern void
EVm_error(const char*  error_msg,
          const char*  file,
          const int    line);


extern boolean
EVm_initialize_log_object(Log                   log_enable,
                          evc_Pgid&             test_pins,
                          evc_Pgid&             log_pins,
                          float*                low_limit,
                          float*                high_limit,
                    const int                   data_per_column,
                    const char*                 title,
                    const char*                 file,
                    const int                   line,
                    const char*                 msg1,
                    const char*                 unit1,
                    const EVt_log_column_types  type1 = TM_LOG_FLOAT,
                    const char*                 msg2 = "",
                    const char*                 unit2 = "",
                    const EVt_log_column_types  type2 = TM_LOG_NONE,
                    const char*                 msg3 = "",
                    const char*                 unit3 = "",
                    const EVt_log_column_types  type3 = TM_LOG_NONE);


extern boolean
EVm_log_data(const float      (*meas_function)(evc_Pgid&),
                   evc_Pgid&  test_pins,
                   evc_Pgid&  log_pins,
             const char*      file,
             const int        line);

extern boolean
EVm_log_data(const ev_multi_float  (*meas_function)(evc_Pgid&),
                   evc_Pgid&       test_pins,
                   evc_Pgid&       log_pins,
             const char*           file,
             const int             line);

extern boolean
EVm_log_pins_data(ev_RTLS_pin_states  state,
                  evc_Pgid&           test_pins,
                  evc_Pgid&           log_pins,
            const char*               file,
            const int                 line);

extern boolean
EVt_log_to_log_tool(ev_multi_float*       low_limit,
                    ev_multi_float*       high_limit,
                    const int             number_of_columns,
                    const int             current_column,
                    const int             site,
                    const ev_multi_float  (*meas_function)(evc_Pgid&),
                    const char*           title,
                    const char*           msg1,
                    const char*           unit1,
                    const char*           file,
                    const int             line);

extern boolean
EVt_log_to_log_tool(float*       low_limit,
                    float*       high_limit,
                    const int    data_per_column,
                    const int    current_column,
                    const float  (*meas_function)(evc_Pgid&),
                    const char*  title,
                    const char*  msg1,
                    const char*  unit1,
                    const char*  msg2,
                    const char*  unit2,
                    const char*  file,
                    const int    line);

extern boolean
EVt_func_to_log_tool(evc_Pgid*       pins,
                     ev_multi_int32  column_result,
                     const int       current_column,
                     const char*           file,
                     const int       line);


extern boolean
EVm_two_axis_char(EVO_Axis*      char_indep_axis,
                  EVO_Axis*      char_dep_axis,
                  evc_Pgid&      char_pins,
            const int            per_pin_char,
            const Search_method  Search_algorithm,
            const char*          file,
            const int            line);

extern boolean
EVm_two_axis_char(EVO_Axis*    char_indep_axis,
                  EVO_Axis*    char_dep_axis,
                  evc_Pgid&    char_pins,
            const int          per_pin_char,
            const Char_method  Char_algorithm,
            const char*        file,
            const int          line);


//----- Test Method:
ev_multi_int32
EVs_standard_results(const tm_rslt  control,
                     const tm_rslt  r1 = FLOW_SIM_OFF,
                     const tm_rslt  r2 = FLOW_SIM_OFF,
                     const tm_rslt  r3 = FLOW_SIM_OFF,
                     const tm_rslt  r4 = FLOW_SIM_OFF,
                     const tm_rslt  r5 = FLOW_SIM_OFF,
                     const tm_rslt  r6 = FLOW_SIM_OFF);

// Conversion routines for the Multi value classes:
extern ev_multi_boolean
EVt_ToMultiBoolean(const ev_multi_int32&);


extern void
EVt_breakpoint(const int    bit_value,
               const char*  bkpt_msg,
               const int    column_number = -1);


extern void
EVt_calibrate_capacitance(const char*    TM_name,
                          const char*    file,
                          const int32    line,
                          const boolean  TM_called = TRUE);

extern boolean
EVt_characterization(boolean      Char_enable_1,
               const Char_method  Char_algorithm_1,
                     BaseSymbol*  Micro_flow_control_1,
                     EVO_Axis*    Measure_axis_1,
                     boolean      Char_enable_2,
               const Char_method  Char_algorithm_2,
                     BaseSymbol*  Micro_flow_control_2,
                     EVO_Axis*    Measure_axis_2,
                     boolean      Char_enable_3,
               const Char_method  Char_algorithm_3,
                     BaseSymbol*  Micro_flow_control_3,
                     EVO_Axis*    Measure_axis_3,
                     boolean      Char_enable_4,
               const Char_method  Char_algorithm_4,
                     BaseSymbol*  Micro_flow_control_4,
                     EVO_Axis*    Measure_axis_4,
                     boolean      Char_enable_5,
               const Char_method  Char_algorithm_5,
                     BaseSymbol*  Micro_flow_control_5,
                     EVO_Axis*    Measure_axis_5,
               const int          per_pin_char_1,
               const int          per_pin_char_2,
               const int          per_pin_char_3,
               const int          per_pin_char_4,
               const int          per_pin_char_5,
               const int          column,
               const float        (*char_function)(evc_Pgid&),
               const char*        dep_msg,
               const char*        dep_unit,
               const char*        file,
               const int          line,
               const boolean      Iaxis_required = TRUE);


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
          const char*  TM_id,
          const char*  file,
          const int32  line);

extern void
EVt_dump_TMU_raw_data(evc_Pgid&  test_pins,
                      boolean    to_log_tool,
                      boolean    spawn_tool,
                      const char*      xyPlot_file,
                      int        points,
                      float      sim_value,
                      ExprType   unit,
                      int        column,
                const char*      file,
                const int32      line);

extern void
EVt_dump_linearity_raw_data(evc_Pgid&  test_pins,
                            int        bits,
                            int        samples,
                            boolean    segmented,
                            int        pattern_index,
                            boolean    to_log_tool,
                            const char*      xyPlot_file,
                            int        column,
                            const char*      file,
                      const int32      line);

extern void
EVt_error(const char*  error_msg,
          const char*  file,
          const int    line);

extern void
EVt_force_simulation_result(const evc_Pgid&          pin_def,
                            const EVt_simulator_reg  reg,
                            const int                reg_value,
                            const int                column,
                            const char*              file,
                            const int                line);

extern boolean
EVt_functional_log_data(EVO_Log*   log_object,
                  const boolean    test_result,
                  const int        column,
                        evc_Pgid&  log_pins,
                  const char*      file,
                  const int        line);

extern boolean
EVt_generic_param_check(const boolean  error,
                        const char*    err_msg,
                        const int      column,
                        const char*    file,
                        const int      line);


// diana, 1/15/08, LIN26 - I cannot find the function body for this
extern CBitValue
EVt_get_all_cbits(const evc_Pgid&  test_pins,
                  const char*      TM_id,
                  char*      file,
                  const int        line);

extern char*
EVt_get_float_string(const char*  msg,
                     const float  value,
                     const char*  unit);

extern boolean
EVt_incompatible_units(const char*  unit1,
                       const char*  unit2,
                       const float  arg1,
                       const float  arg2,
                       const char*  arg_msg1,
                       const char*  arg_msg2,
                       const int    column,
                       const char*  file,
                       const int    line);

extern boolean
EVt_incorrect_pin_type(const evc_Pgid&               pin_def,
                       const ev_RTLS_pin_type_flags  expected_type,
                       const char*                   argument_name,
                       const int                     column,
                       const char*                   file,
                       const int                     line,
                       const boolean                  output_err_msg = TRUE);

extern boolean
EVt_initialize_log_object(float*                low_limit,
                          float*                high_limit,
                    const int                   data_per_column,
                    const char*                 title,
                    const char*                 file,
                    const int                   line,
                    const char*                 msg1,
                    const char*                 unit1,
                    const EVt_log_column_types  type1 = TM_LOG_FLOAT,
                    const char*                 msg2 = "",
                    const char*                 unit2 = "",
                    const EVt_log_column_types  type2 = TM_LOG_NONE,
                    const char*                 msg3 = "",
                    const char*                 unit3 = "",
                    const EVt_log_column_types  type3 = TM_LOG_NONE,
                          int                   current_column = 0);

extern void
EVt_initialize_output_args(int              number_of_columns,
                           ev_multi_int32*  test_result,
                           ev_multi_float*  parameter_1_result = NULL,
                           ev_multi_float*  parameter_2_result = NULL,
                           int*             int_result = NULL);


extern boolean
EVt_invalid_char_arguments(boolean                 Characterization_enable_1,
                           boolean                 Characterization_enable_2,
                           boolean                 Characterization_enable_3,
                           boolean                 Characterization_enable_4,
                           boolean                 Characterization_enable_5,
                     const ev_RTLS_pin_type_flags  expected_type,
                     const int                     column,
                     const char*                   file,
                     const int                     line,
                           boolean                 char_pins_required = TRUE);


extern boolean
EVt_invalid_float_value(ev_multi_float  argument,
                  const char*           arg_msg,
                  const reg_names       constraint,
                  const int             prefix,
                  const char*           units,
                  const evc_Pgid&       pins,
                  const int             column,
                  const char*           file,
                  const int             line);


extern boolean
EVm_TMU_data_collection(ev_ArrayFloat*  Data,
                        const int       array_points,
                              int       stop_count_high,
                              double    measurement,
                        const char*     file,
                        const int       line);

extern boolean
EVt_TMU_data_collection(ev_ArrayFloat*   Data,
                        ev_ArrayFloat*   Additional_data,
                        const int32      array_ptr,
                        const int        array_points,
                              int        stop_count_high,
                        ev_multi_float   total_measurement,
                        const float      sim_value,
                        const boolean    output_errors,
                        const int        column,
                        const char*      file,
                        const int        line);

extern boolean
EVt_TMU_direct_path_setups(const boolean         direct_path,
                           const float           start_level,
                           const float           stop_level,
                           const float           arm_level,
                           const boolean         V_mode,
                           const float           Vstrobe_start,
                           const float           Vstrobe_stop,
                           const int             column,
                           const char*           file,
                           const int             line);

extern const void
EVt_TMU_error_print(const char*  error_msg,
                    int32  status,
                    int    column,
                    const char*  file,
                    int    line);

extern void
EVt_TMU_eye_width(ev_ArrayFloat*         Data,
                  ev_ArrayFloat*         Additional_data,
                  const int32            array_ptr,
                  const int              array_points,
                  const boolean          eye_width,
                        TMU_meas_type    meas_type,
                        int              start_count,
                        int              stop_count,
                        int              stop_count_high,
                        ev_multi_float   bit_cell,
                        ev_SiteNumber    site,
                        float&           total_measurement,
                        TMU_result_type  additional_result_type,
                        float&           additional_measurement,
                        char*            additional_msg,
                        ev_multi_int32&  method_result,
                  const float            sim_value,
                  const boolean          output_errors,
                  const int              column,
                  const char*            file,
                  const int              line,
                  const boolean          test = TRUE);

extern boolean
EVt_TMU_invalid_bit_cell(const float  bit_cell,
                         const int    column,
                         const char*  file,
                         const int    line);

extern boolean
EVt_TMU_invalid_direct_path_levels(const float  start_level,
                                   const float  stop_level,
                                   const float  arm_level,
                                   const float  vstart_delay,
                                   const float  vstop_delay,
                                   const int    column,
                                   const char*  file,
                                   const int    line);

extern boolean
EVt_TMU_invalid_char_arguments(boolean                 Characterization_enable_1,
                               boolean                 Characterization_enable_2,
                               boolean                 Characterization_enable_3,
                               boolean                 Characterization_enable_4,
                               boolean                 Characterization_enable_5,
                         const ev_RTLS_pin_type_flags  expected_type,
                         const int                     column,
                         const char*                   file,
                         const int                     line);

extern boolean
EVt_TMU_invalid_direct_path_selections(evc_Pgid&      test_pins,
                                       evc_Pgid&      ref_pin,
                                       const boolean  dual_ended_type,
                                       const int      column,
                                       const char*    file,
                                       const int      line);
                                       
extern boolean
EVt_TMU_invalid_eye_width_conditions(evc_Pgid&      test_pins,
                                     const int      number_of_samples,
                                     const int      stop_count_high,
                                     const int      stop_count,
                                     const boolean  eye_width_type,
                                     const float    bit_cell,
                                     const int      column,
                                     const char*    file,
                                     const int      line);

extern boolean
EVt_TMU_invalid_meas_filter(const float    min_filter,
                            const char*    min_filter_unit,
                            const float    max_filter,
                            const char*    max_filter_unit,
                            const boolean  meas_frequency,
                            const boolean  meas_voltage,
                            const int      column,
                            const char*    file,
                            const int      line);

extern boolean
EVt_TMU_invalid_resource_types(evc_Pgid&      test_pins,
                               const char*    arg_name,
                               const int      column,
                               const char*    file,
                               const int      line);

extern boolean
EVt_TMU_invalid_pin_settings(evc_Pgid&      test_pins,
                             evc_Pgid&      ref_pin,
                             const boolean  dual_mode_type,
                             const int      column,
                             const char*    file,
                             const int      line);

extern boolean
EVt_TMU_invalid_timeout(const float  timeout,
                        const int    column,
                        const char*  file,
                        const int    line);

extern boolean
EVt_TMU_invalid_trigger_stop_count_high(const int              stop_count_high,
                                        const int              stop_count,
                                              evc_Pgid&        pins,
                                        const boolean          eye_width,
                                        const int              samples,
                                        const int              column,
                                        const char*            file,
                                        const int              line);


extern boolean
EVt_TMU_measure(const boolean  eye_width,
                TMU_meas_type  meas_type,
                const int      column,
                const char*    file,
                const int      line);

extern boolean
EVt_TMU_read_value(double&          measurement,
                   TMU_result_type  result_type,
                   const float      timeout,
                   const float      sim_value,
                   const boolean    use_sim_value,
                   const boolean    output_errors,
                   const int        column,
                   const char*      file,
                   const int        line);

extern boolean
EVt_TMU_set_pins(evc_Pgid&      ch1,
                 evc_Pgid&      ch2,
                 const boolean  ch1_input,
                 const boolean  ch2_input,
                 ev_SiteNumber  site,
                 const int      column,
                 const char*    file,
                 const int      line);

extern boolean
EVt_TMU_setup_trigger(evc_Pgid&      test_pins,
                      TMU_meas_type  meas_type,
                      const boolean  auto_arm,
                      const boolean  trigger_on_start,
                      const boolean  trigger_on_stop,
                      const boolean  direct_trigger_arm,
                      const boolean  direct_path,
                      const boolean  single_ended_meas,
                      const int      start_count,
                      const int      stop_count,
                      const int      samples,
                      const int      column,
                      const char*    file,
                      const int      line);


extern boolean
EVt_Is_Pin_group(evc_Pgid&    Pin_test,
                 const char*  arg_name,
                 const int    column,
                 const char*  file,
                 const int    line);


extern boolean
EVt_log_cbit_data(const int    column,
                  const char*  file,
                  const int    line);

extern boolean
EVt_log_data(const int      column,
             const float    (*meas_function)(evc_Pgid&),
             const char*    file,
             const int      line,
             const boolean  send_to_log_tool = TRUE);

extern boolean
EVt_log_data(const int             column,
             const ev_multi_float  (*meas_function)(evc_Pgid&),
             const char*           file,
             const int             line,
             const boolean         send_to_log_tool = TRUE);

extern boolean
EVt_log_linearity(const int    column,
                  const float  (*meas_function)(evc_Pgid&),
                  const float  low_limit,
                  const float  high_limit,
                  const char*  file,
                  const int    line);

extern boolean
EVt_log_this_column(const int    column,
                    const char*  file,
                    const int    line);


extern float
EVt_min_real_value(const ev_multi_float&  value1,
                   const ev_multi_float&  value2);


extern boolean
EVt_negative_limits(const float  low_limit,
                    const float  high_limit,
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
EVt_no_integer_specified(const int    arg_value,
                         const char*  arg_name,
                         const int    column,
                         const char*  file,
                         const int    line,
                         const char*  extra_msg = "");


extern boolean
EVt_pattern_in_continuous_mode();






inline reg_names
EVt_pmu_voltage_constraint(const boolean  min_allowed_clamp,
                           const boolean  get_pmu) {

    if (min_allowed_clamp)
        return(get_pmu ? (reg_names)(EVp_PMU_VMIN) : (reg_names)(get_ppmu_clamp_register(FALSE)));
    else // max allowed clamp
        return(get_pmu ? (reg_names)(EVp_PMU_VMAX) : (reg_names)(get_ppmu_clamp_register(TRUE)));
    
} // End of EVt_pmu_voltage_constraint...


extern boolean
EVt_run_capacitance_calibration(const char*    file,
                          const int32    line,
                          const boolean  TM_called = TRUE);


class ev_TM_BaseContext {
private:
public:
    evm_BaseTestMethod*  TM;
    int                  NumColumns;
    Seq_en*              TestEnable;
    ev_multi_int32*      MultiTestEnable;
    evc_Pgid*            TestPins;
    int32*               PresetPatIndex;
    evc_Pgid*            AnalysisPins;
    Log*                 LogEnable;
    tm_rslt*             SimResults;
    boolean*             CharEnable;
    evc_Pgid*            CPins1;
    evc_Pgid*            CPins2;
    evc_Pgid*            CPins3;
    evc_Pgid*            CPins4;
    evc_Pgid*            CPins5;
    BaseSymbol**         IAxis1;
    BaseSymbol**         IAxis2;
    BaseSymbol**         IAxis3;
    BaseSymbol**         IAxis4;
    BaseSymbol**         IAxis5;
    statement_id         TMType;
    char                 TMName[256];
    const char*          FileName;
    int                  LineNo;
    boolean              Extended;
    boolean              DoChar;
    boolean              PinRequired;
    
    tm_rslt*             TestResultSingle;
    ev_multi_int32*      TestResultMulti;
    boolean              IsMulti;
    
    ev_multi_int32       LatchedFailResult;

    ev_TM_BaseContext();
    ~ev_TM_BaseContext();

    void Reset();
};

ev_TM_BaseContext* EVt_TM_GetContext();


extern boolean
EVt_two_axis_char(boolean      Char_enable_1,
            const Char_method  Char_algorithm_1,
                  BaseSymbol*  Micro_flow_control_1,
                  EVO_Axis*    char_dep_1,
                  boolean      Char_enable_2,
            const Char_method  Char_algorithm_2,
                  BaseSymbol*  Micro_flow_control_2,
                  EVO_Axis*    char_dep_2,
                  boolean      Char_enable_3,
            const Char_method  Char_algorithm_3,
                  BaseSymbol*  Micro_flow_control_3,
                  EVO_Axis*    char_dep_3,
                  boolean      Char_enable_4,
            const Char_method  Char_algorithm_4,
                  BaseSymbol*  Micro_flow_control_4,
                  EVO_Axis*    char_dep_4,
                  boolean      Char_enable_5,
            const Char_method  Char_algorithm_5,
                  BaseSymbol*  Micro_flow_control_5,
                  EVO_Axis*    char_dep_5,
            const int          per_pin_char_1,
            const int          per_pin_char_2,
            const int          per_pin_char_3,
            const int          per_pin_char_4,
            const int          per_pin_char_5,
            const int          column,
            const char*        file,
            const int          line);

extern void
EVt_warning(const char*  warning_msg,
            const char*  file,
            const int    line);

extern void
EVm_warning(const char*  warning_msg,
            const char*  file,
            const int    line);

/* Parameter Check column iterator. Needs to check all possible columns. */

//##################################################### TM enumerated lists
//#  Declarations for the column loop support.                            #
//#########################################################################
enum EV_TM_PossibleResults {
    EV_NoFail                 = 0x0,
    EV_TestFail               = 0X1,
    EV_DutSetup               = 0X2,
    EV_SearchFail             = 0X4,
    EV_TimeOutFail            = 0X8,
    EV_TestAndDut             = (EV_TestFail   | EV_DutSetup),
    EV_TestAndSearch          = (EV_TestFail   | EV_SearchFail),
    EV_TestAndTimeOut         = (EV_TestFail   | EV_TimeOutFail),
    EV_DutAndSearch           = (EV_DutSetup   | EV_SearchFail),
    EV_DutAndTimeOut          = (EV_DutSetup   | EV_TimeOutFail),
    EV_SearchAndTimeOut       = (EV_SearchFail | EV_TimeOutFail),
    EV_TestAndDutAndSearch    = (EV_TestFail   | EV_DutSetup   | EV_SearchFail),
    EV_TestAndDutAndTimeOut   = (EV_TestFail   | EV_DutSetup   | EV_TimeOutFail),
    EV_DutAndSearchAndTimeOut = (EV_DutSetup   | EV_SearchFail | EV_TimeOutFail),
    EV_AllFails               = (EV_TestFail   | EV_DutSetup   | EV_SearchFail | EV_TimeOutFail)
};


extern void
EVt_MakeReady_init(evm_BaseTestMethod*  TM_used,
                   evm_BaseTestMethod::EVt_MethodStages     stage,
                   evc_Pgid&            test_pins,
                   BaseSymbol*          levels_setup,
                   int                  column);


//---- This function allocates array of evc_Pgid objects and array of PinGroup resources.
//---- Caller of this function should release both of them in following order.
//---- 1. Deallocate each PinGroup resource objects.  e.g., ret_pgids[ii].Deallocate ();
//---- 2. Delete the evc_Pgid array object created.   e.g., delete[] ret_pgids;
extern evc_Pgid*
Convert_from_pin_group_arrays(const int     number_of_columns,
                              evc_ArrayId*  pin_group_arrays);

//---- This function allocates evc_Pgid object and PinGroup resource.
//---- Caller of this function should release both of them in following order.
//---- 1. Deallocate PinGroup resource object.  e.g., ret_pgid -> Deallocate ();
//---- 2. Delete the evc_Pgid object created.   e.g., delete ret_pgid;
extern evc_Pgid*
Convert_from_pin_group_array(evc_ArrayId  pin_group_array);

extern void
Execute_levels_if_selected(BaseSymbol*  Levels_obj,
                           int          column);


//############################################## Macro replacement in-lines
//#  Functions designed to replace Macros.                                #
//#########################################################################
inline void Update_TM_result(ev_multi_int32*  TM_result,
                             ev_multi_int32   value) {
ev_SiteIterator EVs_Iter(&EV_CURTP->GetActiveSites());
    for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next())
        if ((*TM_result)[EVs_site] == PASS)
            (*TM_result)[EVs_site] = value[EVs_site];
}


inline void Update_MF_result(ev_multi_int32*   MF_result,
                             ev_multi_boolean  value) {
ev_SiteIterator EVs_Iter(&EV_CURTP->GetActiveSites());
    for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next())
        if ((*MF_result)[EVs_site] == PASS)
            (*MF_result)[EVs_site] = value[EVs_site] ? PASS : FAIL;
}


inline void TM_pre_return(ev_multi_int32*  TM_result,
                          tm_rslt          enum_value) {
ev_SiteIterator EVs_Iter(&EV_CURTP->GetActiveSites());
    for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next())
        EVs_global_result[EVs_site] = enum_value;
    Update_TM_result(TM_result, enum_value);
}


inline ev_multi_int32 Cast_boolean_to_tm_rslt(ev_multi_boolean  value) {
ev_SiteIterator EVs_ActiveIter(&EVs_ACTIVE_SITES);
ev_multi_int32 col_result;
    for (ev_SiteNumber EVs_Site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_Site = EVs_ActiveIter.Next())
        col_result[EVs_Site] = value[EVs_Site] ? PASS : FAIL;
    return(col_result);
}


inline void Update_TM_boolean_result(ev_multi_int32*   TM_result,
                                     ev_multi_boolean  value) {
    Update_TM_result(TM_result, Cast_boolean_to_tm_rslt(value));
}

inline boolean Param_check_on() {
    return TRUE;
}


inline ev_multi_int32 Set_pin_states_if_selected(int        pat_index,
                                                 boolean    override,
                                           const evc_Pgid&  pins_high,
                                           const evc_Pgid&  pins_low,
                                           const char*      minor_id,
                                                 int        column,
                                           const char*      file,
                                           const int        line,
                                           const boolean    datalog_control = FALSE) {
ev_multi_int32 ret_value = (ev_multi_int32)PASS;
    if (pat_index != TR_NO_INT) {
        if (!override) {
ev_multi_boolean test_result = test_patterns(pat_index, datalog_control ? EV_NO_DLOG : EV_PATT_NORM, EV_EX_PASS, TR_NO_INT, TR_NO_FLOAT, column * 10000 + 2000, file, line);
ev_SiteIterator EVs_Iter(&EV_CURTP->GetActiveSites());
            for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next())
                ret_value[EVs_site] = (test_result[EVs_site] ? PASS : DUT_SETUP_FAIL);
        }
        else execute_patterns(pat_index, TRUE, "Run pattern", file, line);
    }
    if (pins_high.Valid())
        set_pins(pins_high, LS_HIGH, minor_id, file, line);
    if (pins_low.Valid())
        set_pins(pins_low, LS_LOW, minor_id, file, line);
    return(ret_value);
}

inline ev_multi_float Cast_to_multi_float(EV_multi_Float Any_real_value) {
ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
ev_multi_float  value;
    for (ev_SiteNumber active_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); active_site = EVs_ActiveIter.Next())
        value[active_site] = Any_real_value[active_site]; // Casting to ev_multi_float
    return(value);
}

// these cast routine make no sense all ints are int32s (now)
inline ev_multi_int32 Cast_from_multi_int32_to_multi_int(ev_multi_int32 int32_value) {
ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
  return int32_value;
}

inline ev_multi_int32 Cast_from_multi_int_to_multi_int32(ev_multi_int32 int_value) {
ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
  return int_value;
}
//---------------------------------------------------------------

inline ev_multi_int32 Cast_to_multi_int(EV_multi_Float Any_real_value) {
ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
ev_multi_int32  value;
    for (ev_SiteNumber active_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); active_site = EVs_ActiveIter.Next())
        value[active_site] = (int)Any_real_value[active_site]; // Casting to ev_multi_int32
    return(value);
}

inline EV_multi_Float Cast_to_multi_any_real(ev_multi_float float_value) {
ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
EV_multi_Float  value;
    for (ev_SiteNumber active_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); active_site = EVs_ActiveIter.Next())
        value[active_site] = float_value[active_site]; // Casting to EV_multi_Float
    return(value);
}

inline EV_multi_Float Cast_to_multi_any_real(ev_multi_int32 int_value) {
ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
EV_multi_Float  value;
    for (ev_SiteNumber active_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); active_site = EVs_ActiveIter.Next())
        value[active_site] = int_value[active_site]; // Casting to EV_multi_Float
    return(value);
}


#endif // ifndef TM_GLOBALS_H
