 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : OSpower.cxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 08/26/10 09:48:44
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.OSpower.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  OSpower.cxx                      ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  rhq   1.1     04/28/10    First releae of TI specific OSpower  ***/
/***  rhq   1.2     07/30/10    Add more ramp steps before test; Add ***/
/***                            3 step ramp after test               ***/
/***  rhq   1.3     08/26/10    Fix powerdown when only shorts test  ***/
/***                            is called                            ***/
/***                                                                 ***/
/***********************************************************************/


//################################################################################
//   Created:  Mark Deome, 1990.  Copyright (C) LTX 1990-2008.  All rights reserved.
//   Purpose:  This TestMethod is used to test Power Opens and Shorts. This is
//             done by applying a specified voltage to the DUT and testing the
//             resulting current for a maximum (short) and minimum (open).
//   History:
//         1991  -MED-  Took MID Discriptor out.
//         1992  -JFA-  Started the development of OSpower.cxx from OSPower.cxx.  Added Log/Device Tool outputs.  Added comments, debug, and breakpoints.  Moved other functions to separate files.  Updated to new Mid syntax.  Updated to handle Analysis differently.  Updated to Beta.2.2 level.  Fixed power pin check.  Implemented Parameter Check.  Changed Column_result to Test_result and Column_number to Column_test.  Upgraded Debug info.  Added Test_enable argument, and more Parameter checks.  Modified Log to LogTool to perform all columns.  Moved simulate results to after column execution, and gated Parameter check from Execute routine, with the Operator enable switch.  Added TestID support.
//               -DLC-  Added Log_enable condition to memory allocate, deallocate and initialization of log object.
//         1993  -JFA-  Added first example of characterization data (ASCII).  Changed the way to do Simulate_results and Log to be specified per column.  Created conditional named Log objects.  Eliminated column test function, and simplified code with the addition of several common functions.  Added Characterization_enable argument, and started DS support.  Fixed Minor_ID handling problem.  Upgraded to D100.  Modified all Test Method functions to start with EVt_, and created new macros to simplify Test Method code.  Added MicroFlow support.
//         1994  -JFA-  Changed Test_enable argument to enumeration.  Added Simulator setting of results.  Added ON_FAIL_ONLY_EXECUTION Test_enable support.  Corrected problem with simulated results, from even supplies. Changed RTLS call to define the range, in the Simulator.  Fixed problem with FLOW_ONLY Test_enable and parameter checks.
//         1995  -JFA-  Converted to support Multisite.  Added characterization support in Multisite mode.  Enabled Parameter checking at load time.  Added new characterization interface.
//         1996  -JFA-  Fixed problem with handling of shorts fails.
//         1997  -RST-  Added AutoProfiler.
//               -JFA-  Added PMU measurement support.  Corrected programming of the current clamp.  Added parameter check for low clamps.
//         1998  -JMD-  Replaced PS1 with DPS1 for DNT
//         1999  -JFA-  Added support for Cadence execution of synchronized measurements.  Added support for PPMU.
//         2000  -JFA-  Corrected the handling of PPMU in the Opens test.  Removed upper limit to number of averages.  Removed PPMU at the end of test.
//    3-23-2001  -JFA-  Updated for column per column execution.
//    6-23-2001  -JFA-  Correct handling of fails.
//    8-13-2001  -JFA-  Added serial mode execution.
//    6-26-2002  -JFA-  Changed execution to serial mode for PS unit.
//    7-15-2002  -LDO-  Moved column Levels into Serial execution loop.  Moved error checking to system function.  Moved MakeReady code to common initialization routine.
//    9-19-2002  -LDO-  Add Per_pin_shorts_measurements and Per_pin_opens_measurements arguments.
//    4-29-2003  -LDO-  Add run-time error check to ensure Measurement_averages is specified.
//    7-17-2003  -LDO-  Updates for JPEC support. Add run-time error check to ensure Execute_sites_serially is enabled when using the PMU in multi-site.
//    9- 8-2004  -LDO-  Added RTParamCheck() entry point and update run-time error checking.
//    5-25-2004  -LDO-  Improve error checking.
//    1- 3-2005  -LDO-  Update error checking for DCRef and SerDes pin type support.
//    4- 7-2005  -LDO-  Change -EVt_ABS() calls to EVt_NEG_ABS().
//    4-19-2005  -GLM-  Update register access routines.
//   12-19-2005  -LDO-  Fix EVt_incorrect_pin_type() error checking order.
//    6-19-2006  -LDO-  Updates to new evc_RunTime services.
//    4-19-2007  -GLM-  Add external AutoProfiler timers.
//    8-14-2007  -LDO-  Add support for HighVoltage pin type.
//   10-23-2007  -GLM-  Add validate calls to RTParamCheck for power supply instruments.
//    1-16-2008  -GLM-  Remove redundant EVt_invalid_minimum_clamp parameter check for power supplies.
//    7-18-2008  -LDO-  Fix RTParamCheck validate calls to only execute for power supplies.
//################################################################################

#include "OSpower.hxx"
#include "OSpower.mid"

//######## Globals:
class ev_OSP_Context : public ev_TM_LocalContext {
public:
    boolean  log_data, using_PMU;
    int      Averages;
    float    meas_delay;
    ev_OSP_Context();
    ~ev_OSP_Context();
};
inline ev_OSP_Context::ev_OSP_Context() : ev_TM_LocalContext(), meas_delay(0.0), log_data(FALSE), Averages(1), using_PMU(FALSE) { };
inline ev_OSP_Context::~ev_OSP_Context() { };

//############################################################ OSpower_char
//#  Acquire actual measurement.                                          #
//#########################################################################
static const float OSpower_char(evc_Pgid&  char_test_pins) {
  ev_OSP_Context* Globals = (ev_OSP_Context*)EVt_TM_LocalContext();

  //----- Get pin type first:
  ev_pintype_states_t types_used;
  (void)pin_type_mix(char_test_pins, types_used, "OSpower_read_types", __FILE__, __LINE__);
  ev_multi_float measurement;
  if (types_used.Power)
    measurement = measure_current_ps(char_test_pins, TR_NO_FLOAT, Globals->Averages, Globals->meas_delay, "OSpower_meas", __FILE__, __LINE__);
  else if (Globals->using_PMU)
    measurement = measure_current_pmu(char_test_pins, TR_NO_FLOAT, Globals->Averages, Globals->meas_delay, "OSpower_meas", __FILE__, __LINE__);
  else 
    measurement = measure_current_ppmu(char_test_pins, TR_NO_FLOAT, Globals->Averages, Globals->meas_delay, OO_NC, "OSpower_meas", __FILE__, __LINE__);

  //----- Breakpoint if used:
  EVt_breakpoint(BIT_2, "after measuring pin(s)", char_test_pins, Globals->Column);
  //----- Return measurement:
  ev_SiteIterator EVs_Iter(&EV_CURTP->GetActiveSites());
  return(measurement[EVs_Iter.Start()]);
}  // End of OSpower_char


//############################################################# OSpower_log
//#  Return the measured results to the Log function.                     #
//#########################################################################
static const float OSpower_log(evc_Pgid&  Test_pin) {
  ev_OSP_Context* Globals = (ev_OSP_Context*)EVt_TM_LocalContext();
  if (!Globals->log_data)
    return(TR_NO_FLOAT);
  return(EVe_BaseEtic::ResultFloat(Test_pin, EV_CURTP->GetDisplayableSite()));
}  // End of OSpower_log


//################################################################# Execute
//#  This is the actual main TestMethod function, where execution starts  #
//#########################################################################
ev_multi_int32 OSpower::Execute() {
  const char *method_name = "OSpower";
  OSpower_ARGUMENT_ARRAYS;
  ev_OSP_Context Globals;
  ev_multi_int32 TM_result = PASS;
  boolean serial_mode = (EV_CURTP->Stage2()->GetControlFlags() & EVt_DisableOSPowerFix) ? FALSE : TRUE;

  EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, NULL,
                    Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg,
                    Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg,
                    Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg,
                    Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
                    TM_OPENS, method_name, __FILE__, __LINE__, Test_result_arg, &TM_result);

  //############## Execute the loop through each column...
  for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
    ProfilerTimer pt1("Column", __FILE__, __LINE__, evc_RunTime::GetTestColTitle(Globals.Column));
    if (Check_for_reset(&TM_result))
      continue;
    ev_pintype_states_t types_used;
    ev_SiteIterator Site_loop(&EV_CURTP->GetActiveSites());
    ev_SiteInfo present_sites = EV_CURTP->GetActiveSites();

    //----- Get pin type first:
    if (Test_enable_arg[Globals.Column][Site_loop.Start()] != FLOW_ONLY) {
      (void)pin_type_mix(Test_pins_arg[Globals.Column], types_used, "OSpower_read_types", __FILE__, __LINE__);
      Globals.using_PMU = EVt_pmu_required_for_current(EVt_max_positive_value(Shorts_voltage_arg[Globals.Column],
                                                       Opens_voltage_arg[Globals.Column]), Shorts_limit_arg[Globals.Column],
                                                       Opens_limit_arg[Globals.Column], SERIAL, Test_pins_arg[Globals.Column]);
    } // End of if (Test_enable_arg...

    TM_result = (ev_multi_int32)PASS;  // Initialize variable
    for (ev_SiteNumber active_site = Site_loop.Start(); !Site_loop.Done(); active_site = Site_loop.Next()) {
      ProfilerTimer pt2("Site Loop", __FILE__, __LINE__, EVt_site_string(Execute_sites_serially_arg[Globals.Column]?active_site:ev_AllSites));
      if (Execute_sites_serially_arg[Globals.Column])
        set_active_sites(active_site, __FILE__, __LINE__, "Execute_sites_serially");
      Execute_levels_if_selected(Levels_setup_arg[Globals.Column], Globals.Column);
      Execute_microflow_if_default(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
      Execute_microflow_if_preset(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);

      //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& START ACTUAL TEST:
      boolean     OK_to_log = EVt_log_this_column(Globals.Column, __FILE__, __LINE__);
      ev_multi_boolean shorts_result = TRUE, opens_result = TRUE;

      if (Test_enable_arg[Globals.Column][active_site] != FLOW_ONLY) {
        tr_float_t      measure_range;
        //----- SHORTS test:
        if (Shorts_limit_arg[Globals.Column] != TR_NO_FLOAT) {
          //----- Change return result, if in simulator:
          measure_range = EVt_ABS(Shorts_limit_arg[Globals.Column]);
          if (!evc_RunTime::ConnectedToTester()) {
            measure_range = EVt_max_positive_value(measure_range, Simulator_measurement_arg[Globals.Column]);
            EVt_simulated_user_result = Simulator_measurement_arg[Globals.Column] == TR_NO_FLOAT ? 0.0 : Simulator_measurement_arg[Globals.Column];
          }

          if (types_used.Power)
            voltage_ps(Test_pins_arg[Globals.Column], Shorts_voltage_arg[Globals.Column], measure_range,
                       EVt_ABS(Max_allowed_current_arg[Globals.Column]), OO_NC, 1e-3, "OSpower_shorts_setup", __FILE__, __LINE__);
          else if (Globals.using_PMU)
            voltage_pmu(Test_pins_arg[Globals.Column], Shorts_voltage_arg[Globals.Column], Shorts_voltage_arg[Globals.Column],
                        measure_range, EVt_NEG_ABS(Max_allowed_current_arg[Globals.Column]), EVt_ABS(Max_allowed_current_arg[Globals.Column]),
                        POWER_UP, 0.1e-3, "OSpower_shorts_setup", __FILE__, __LINE__);
          else 
            voltage_ppmu(Test_pins_arg[Globals.Column], Shorts_voltage_arg[Globals.Column], measure_range, APPLY, 0.1e-3,
                         "OSpower_shorts_setup", __FILE__, __LINE__);

          Execute_microflow_if_setup(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);

          if (types_used.Power)
            shorts_result = test_current_ps(Test_pins_arg[Globals.Column], Shorts_limit_arg[Globals.Column] > 0 ? TR_NO_FLOAT
                                            : Shorts_limit_arg[Globals.Column], Shorts_limit_arg[Globals.Column] > 0 ? Shorts_limit_arg[Globals.Column] 
                                            : TR_NO_FLOAT, evc_RunTime::ConnectedToTester() ? TR_NO_FLOAT 
                                            : measure_range, Globals.Averages, Measurement_delay_arg[Globals.Column], serial_mode,
                                            EV_EX_PASS, "PS", Globals.Column * 10000 + 1, __FILE__, __LINE__);
          else if (Globals.using_PMU)
            shorts_result = test_current_pmu(Test_pins_arg[Globals.Column], Shorts_limit_arg[Globals.Column] > 0 ? TR_NO_FLOAT
                                             : Shorts_limit_arg[Globals.Column], Shorts_limit_arg[Globals.Column] > 0 ? Shorts_limit_arg[Globals.Column] 
                                             : TR_NO_FLOAT, evc_RunTime::ConnectedToTester() ? TR_NO_FLOAT 
                                             : measure_range, Globals.Averages, Measurement_delay_arg[Globals.Column], OO_NC,
                                             EV_EX_PASS, Globals.Column * 10000 + 1, __FILE__, __LINE__);
          else 
            shorts_result = test_current_ppmu(Test_pins_arg[Globals.Column], Shorts_limit_arg[Globals.Column] > 0 ? TR_NO_FLOAT
                                              : Shorts_limit_arg[Globals.Column], Shorts_limit_arg[Globals.Column] > 0 ? Shorts_limit_arg[Globals.Column] 
                                              : TR_NO_FLOAT, evc_RunTime::ConnectedToTester() ? TR_NO_FLOAT 
                                              : measure_range, Globals.Averages, Measurement_delay_arg[Globals.Column], OO_NC, PARALLEL,
                                              EV_EX_PASS, Globals.Column * 10000 + 1, __FILE__, __LINE__);

          Update_TM_boolean_result(&TM_result, shorts_result);
          EVt_per_pin_data(Per_pin_shorts_measurements_arg, Globals.Column);
          if (Opens_limit_arg[Globals.Column] == TR_NO_FLOAT)
            Per_pin_opens_measurements_arg[Globals.Column].SetNumPoints(0);
   
          EVt_breakpoint(BIT_2, "after Shorts test", Globals.Column);
          if (Check_for_reset(&TM_result))
            break;

          //----- Log results if selected:
          if ((Execute_sites_serially_arg[Globals.Column] && active_site == EV_CURTP->GetDisplayableSite() || !Execute_sites_serially_arg[Globals.Column]) && OK_to_log) {
            Globals.log_data = TRUE;
            if (!EVt_log_to_log_tool(Opens_limit_arg, Shorts_limit_arg, 2, Globals.Column, OSpower_log, "Measured Power Pins Opens/Shorts Current", "Shorts", "A", "Opens", "A", __FILE__, __LINE__)) {
              Update_TM_result(&TM_result, PARAM_FAIL);
              break;
            }

            if (Opens_limit_arg[Globals.Column] == TR_NO_FLOAT) {  // No Opens
              Globals.log_data = FALSE;
              if (!EVt_log_to_log_tool(Opens_limit_arg, Shorts_limit_arg, 2, Globals.Column, OSpower_log, "Measured Power Pins Opens/Shorts Current", "Shorts", "A", "Opens", "A", __FILE__, __LINE__)) {
                Update_TM_result(&TM_result, PARAM_FAIL);
                break;
              }
            }
          } // End of if (OK_to_log)
        } // End of if (Shorts_limit_arg

        ev_SiteIterator EVs_Iter(&EV_CURTP->GetActiveSites());
        boolean one_site_passed = FALSE;
        for (ev_SiteNumber site = EVs_Iter.Start(); !EVs_Iter.Done(); site = EVs_Iter.Next())
          if (shorts_result[site] || OK_to_log)
            one_site_passed = TRUE;

        //----- Shorts did not fail on all sites and OPENS test requested:
        if (Opens_limit_arg[Globals.Column] != TR_NO_FLOAT && one_site_passed) {
          //----- Change return result, if in simulator:
          measure_range = EVt_ABS(Opens_limit_arg[Globals.Column]);
          if (!evc_RunTime::ConnectedToTester()) {
            measure_range = EVt_max_positive_value(measure_range, Simulator_measurement_arg[Globals.Column]);
            EVt_simulated_user_result = Simulator_measurement_arg[Globals.Column] == TR_NO_FLOAT ? 0.0 : Simulator_measurement_arg[Globals.Column];
          }

          if (types_used.Power) {
	    ev_SiteInfo  site_info = EV_CURTP->GetActiveSites();
	    opens_result = FALSE;
    	    ev_multi_boolean temp_result = FALSE, site_result = TRUE;
            boolean firstpassbool = FALSE;
            float firstpassv = Opens_voltage_arg[Globals.Column] * 0.6;
            float loopv = 0.0; 
            float lastpassv = Opens_voltage_arg[Globals.Column];
            float vinc  = Opens_voltage_arg[Globals.Column] * 0.3;

            ev_multi_float pin_meas;

            while (EVt_ABS(loopv) < EVt_ABS(Opens_voltage_arg[Globals.Column])) {
              if (EVt_ABS(vinc) < 0.05) {
                if (Opens_voltage_arg[Globals.Column] < 0.0) 
                  vinc = -0.05;
                else
                  vinc = 0.05;
              }

              voltage_ps(Test_pins_arg[Globals.Column], loopv, measure_range,
                         EVt_ABS(Max_allowed_current_arg[Globals.Column]), OO_NC, 1e-5, "OSpower_opens_setup", __FILE__, __LINE__);

              vinc = vinc / 2.0;
              loopv = loopv + vinc;
            }            

            voltage_ps(Test_pins_arg[Globals.Column], Opens_voltage_arg[Globals.Column], measure_range,
                       EVt_ABS(Max_allowed_current_arg[Globals.Column]), OO_NC, 1e-3, "OSpower_opens_setup", __FILE__, __LINE__);

            Execute_microflow_if_setup(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);

            opens_result = test_current_ps(Test_pins_arg[Globals.Column], Opens_limit_arg[Globals.Column] > 0 ? Opens_limit_arg[Globals.Column]
                                           : TR_NO_FLOAT, Opens_limit_arg[Globals.Column] > 0 ? TR_NO_FLOAT 
                                           : Opens_limit_arg[Globals.Column], evc_RunTime::ConnectedToTester() ? TR_NO_FLOAT 
                                           : measure_range, Globals.Averages,Measurement_delay_arg[Globals.Column], serial_mode,
                                           EV_EX_PASS, "PS", Globals.Column * 10000 + 2, __FILE__, __LINE__);

          }
          else if (Globals.using_PMU) {
            voltage_pmu(Test_pins_arg[Globals.Column], Opens_voltage_arg[Globals.Column], Opens_voltage_arg[Globals.Column], measure_range,
                        EVt_NEG_ABS(Max_allowed_current_arg[Globals.Column]), EVt_ABS(Max_allowed_current_arg[Globals.Column]),
                        POWER_UP, 1e-3, "OSpower_opens_setup", __FILE__, __LINE__);
            Execute_microflow_if_setup(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
            opens_result = test_current_pmu(Test_pins_arg[Globals.Column], Opens_limit_arg[Globals.Column] > 0 ? Opens_limit_arg[Globals.Column]
                                            : TR_NO_FLOAT, Opens_limit_arg[Globals.Column] > 0 ? TR_NO_FLOAT 
                                            : Opens_limit_arg[Globals.Column], evc_RunTime::ConnectedToTester() ? TR_NO_FLOAT 
                                            : measure_range, Globals.Averages, Measurement_delay_arg[Globals.Column],OO_NC,
                                            EV_EX_PASS, Globals.Column * 10000 + 2, __FILE__, __LINE__);
          }
          else {
            voltage_ppmu(Test_pins_arg[Globals.Column], Opens_voltage_arg[Globals.Column], measure_range, APPLY, 0.1e-3, 
                         "OSpower_opens_setup", __FILE__, __LINE__);
            Execute_microflow_if_setup(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
            opens_result = test_current_ppmu(Test_pins_arg[Globals.Column], Opens_limit_arg[Globals.Column] > 0 ? Opens_limit_arg[Globals.Column]
                                             : TR_NO_FLOAT, Opens_limit_arg[Globals.Column] > 0 ? TR_NO_FLOAT 
                                             : Opens_limit_arg[Globals.Column], evc_RunTime::ConnectedToTester() ? TR_NO_FLOAT 
                                             : measure_range, Globals.Averages, Measurement_delay_arg[Globals.Column], OO_NC, PARALLEL,
                                             EV_EX_PASS, Globals.Column * 10000 + 2, __FILE__, __LINE__);
          }

          Update_TM_boolean_result(&TM_result, opens_result);

          EVt_per_pin_data(Per_pin_opens_measurements_arg, Globals.Column);
          if (Shorts_limit_arg[Globals.Column] == TR_NO_FLOAT)
            Per_pin_shorts_measurements_arg[Globals.Column].SetNumPoints(0);
          EVt_breakpoint(BIT_2, "after Opens test", Globals.Column);
          if (Check_for_reset(&TM_result))
            break;

          //----- Log results if selected:
          if ((Execute_sites_serially_arg[Globals.Column] && active_site == EV_CURTP->GetDisplayableSite() || !Execute_sites_serially_arg[Globals.Column]) && OK_to_log) {
            if (Shorts_limit_arg[Globals.Column] == TR_NO_FLOAT) {  // No Shorts
              Globals.log_data = FALSE;
              if (!EVt_log_to_log_tool(Opens_limit_arg, Shorts_limit_arg, 2, Globals.Column, OSpower_log, "Measured Power Pins Opens/Shorts Current", "Shorts", "A", "Opens", "A", __FILE__, __LINE__)) {
                Update_TM_result(&TM_result, PARAM_FAIL);
                break;
              }
            }

            Globals.log_data = TRUE;
            if (!EVt_log_to_log_tool(Opens_limit_arg, Shorts_limit_arg, 2, Globals.Column, OSpower_log, "Measured Power Pins Opens/Shorts Current", "Shorts", "A", "Opens", "A", __FILE__, __LINE__)) {
              Update_TM_result(&TM_result, PARAM_FAIL);
              break;
            }
          } // End of if (OK_to_log)
        } // End of if (Opens_limit_arg

        Execute_microflow_if_measure(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
        //############## Perform characterization, if selected...
        //----- Load global variables for run_char function call:
        Globals.meas_delay = Measurement_delay_arg[Globals.Column];
        if ((Characterization_enable_arg[Globals.Column] || Characterization_enable_1_arg[Globals.Column] 
             || Characterization_enable_2_arg[Globals.Column] || Characterization_enable_3_arg[Globals.Column] 
             || Characterization_enable_4_arg[Globals.Column]) 
             && !EVt_characterization(Characterization_enable_arg[Globals.Column], BINARY, Micro_flow_control_arg[Globals.Column], NULL,
                                      Characterization_enable_1_arg[Globals.Column], BINARY, Micro_flow_control_1_arg[Globals.Column], NULL,
                                      Characterization_enable_2_arg[Globals.Column], BINARY, Micro_flow_control_2_arg[Globals.Column], NULL,
                                      Characterization_enable_3_arg[Globals.Column], BINARY, Micro_flow_control_3_arg[Globals.Column], NULL,
                                      Characterization_enable_4_arg[Globals.Column], BINARY, Micro_flow_control_4_arg[Globals.Column], NULL,
                                      Characterize_by_pin_arg[Globals.Column]   ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                                      Characterize_by_pin_1_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                                      Characterize_by_pin_2_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                                      Characterize_by_pin_3_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                                      Characterize_by_pin_4_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY, Globals.Column,
                                      OSpower_char, "Supply current measurement", "A", __FILE__, __LINE__)) {
          Update_TM_result(&TM_result, PARAM_FAIL);
          break;
        }

        //----- Restore PS to high range:
        if (types_used.Power) {
          if (Opens_voltage_arg[Globals.Column] != TR_NO_FLOAT) {
            float vinc  = Opens_voltage_arg[Globals.Column] / 10.0;
            float loopv = Opens_voltage_arg[Globals.Column];
            float mpx   = 1.0;
            if (Opens_voltage_arg[Globals.Column] > 0.0)
              mpx = -1.0;
            else
              mpx = 1.0;

            while ((loopv * mpx) < 0.0) {
              voltage_ps(Test_pins_arg[Globals.Column], loopv, measure_range,
                         TR_NO_FLOAT, OO_NC, 1e-4, "OSpower_reset", __FILE__, __LINE__);
              loopv = loopv - vinc;
            }
          }

          voltage_ps(Test_pins_arg[Globals.Column], _NC_, evc_RunTime::GetMaxConstraint(get_icc_max_register(), Test_pins_arg[Globals.Column]),
                     TR_NO_FLOAT, OO_NC, 0.0, "OSpower_reset", __FILE__, __LINE__);
	}
        else if (Globals.using_PMU)
          voltage_pmu(Test_pins_arg[Globals.Column], _NC_, evc_RunTime::GetMaxConstraint((reg_names)EVp_PMU_IMAX, Test_pins_arg[Globals.Column]),
                      TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, OO_NC, 0.0, "OSpower_reset", __FILE__, __LINE__);
        else 
          voltage_ppmu(Test_pins_arg[Globals.Column], _NC_, TR_NO_FLOAT, REMOVE, 0.0, "OSpower_reset", __FILE__, __LINE__);

        Execute_microflow_if_at_end(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
      } // End of if (Test_enable_arg...
      //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& END ACTUAL TEST.

      if (!Execute_sites_serially_arg[Globals.Column])
        break;
    } // Site loop

    if (Execute_sites_serially_arg[Globals.Column])
      set_active_sites(present_sites, __FILE__, __LINE__, "Reset sites");
  } // ColIter loop

  EVt_TM_conclusion();
  return(EVs_global_result);
} // End of OSpower::Execute


//############################################################ RTParamCheck
//#  RunTime Parameter check function, to check integrity of user inputs. #
//#########################################################################
evm_ReturnValue OSpower::RTParamCheck( boolean &result ) {
  const char *method_name = "OSpower";
  OSpower_ARGUMENT_ARRAYS;
  ev_OSP_Context Globals;
  ev_multi_int32 TM_result = NO_TEST;
  boolean serial_mode = (EV_CURTP->Stage2()->GetControlFlags() & EVt_DisableOSPowerFix) ? FALSE : TRUE;
  result = TRUE;

  EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, NULL,
                    Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, 
                    Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg,
                    Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
                    TM_OPENS, method_name, __FILE__, __LINE__, Test_result_arg, &TM_result);
  //############## Execute the loop through each column...
  EV_TMPCheckIter PIter(ColIter);
  for (Globals.Column = PIter.Start(); !PIter.Done(); Globals.Column = PIter.Next()) {
    ProfilerTimer pt1("Column", __FILE__, __LINE__, evc_RunTime::GetTestColTitle(Globals.Column));
    ev_SiteIterator Site_loop(&EV_CURTP->GetActiveSites());
    ev_SiteInfo present_sites = EV_CURTP->GetActiveSites();

    //----- Check additional errors, if enabled:
    if (Test_enable_arg[Globals.Column][Site_loop.Start()] != FLOW_ONLY) {
      //----- Determine measure and clamp ranges for limited capability power supply instruments:
      const char *opens_clamp_range_name, *shorts_clamp_range_name;
      tr_float_t opens_clamp_range, shorts_clamp_range;
      if (Max_allowed_current_arg[Globals.Column] != TR_NO_FLOAT) {
        opens_clamp_range = Max_allowed_current_arg[Globals.Column];
        shorts_clamp_range = Max_allowed_current_arg[Globals.Column];
        opens_clamp_range_name = "Max_allowed_current";
        shorts_clamp_range_name = "Max_allowed_current";
      }
      else {
        opens_clamp_range = TR_NO_FLOAT;
        shorts_clamp_range = TR_NO_FLOAT;
        opens_clamp_range_name = "";
        shorts_clamp_range_name = "";
      }

      //----- Get pin type first:
      ev_pintype_states_t types_used;
      (void)pin_type_mix(Test_pins_arg[Globals.Column], types_used, "OSpower_read_types", __FILE__, __LINE__);
      Globals.using_PMU = EVt_pmu_required_for_current(EVt_max_positive_value(Shorts_voltage_arg[Globals.Column],
                          Opens_voltage_arg[Globals.Column]), Shorts_limit_arg[Globals.Column], Opens_limit_arg[Globals.Column],
                          SERIAL, Test_pins_arg[Globals.Column]);

      //----- Check that at least one limit is specified:
      if (EVt_both_limits_missing(Opens_limit_arg[Globals.Column], Shorts_limit_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check that if a limit is specified, the respective force voltage is also specified:
          || Opens_limit_arg[Globals.Column] != TR_NO_FLOAT && EVt_float_argument_missing(Opens_voltage_arg[Globals.Column], "Opens_voltage", Globals.Column, __FILE__, __LINE__)
          || Shorts_limit_arg[Globals.Column] != TR_NO_FLOAT && EVt_float_argument_missing(Shorts_voltage_arg[Globals.Column], "Shorts_voltage", Globals.Column, __FILE__, __LINE__)
          //----- Check that Measurement_averages is specified:
          || EVt_no_integer_specified(Measurement_averages_arg[Globals.Column], "Measurement_averages", Globals.Column, __FILE__, __LINE__)
          //----- Check that PMU is only used for single site execution mode:
          || EVt_generic_param_check(Test_pins_arg[Globals.Column].Valid() && !Execute_sites_serially_arg[Globals.Column] && !types_used.Power && Globals.using_PMU && present_sites.NumberOfSites() > 1, "The PMU can only be used in single site execution mode.\n\tThis can be accomplished using the\n\tExecute_sites_serially Analysis argument.", Globals.Column, __FILE__, __LINE__)
          //----- If opens test setup is present, check voltage_ps arguments for opens:
          || (Opens_limit_arg[Globals.Column] != TR_NO_FLOAT && types_used.Power && !validate_voltage_ps(method_name, TRUE, Test_pins_arg[Globals.Column], "Opens_voltage", Opens_voltage_arg[Globals.Column], "Opens_limit", Opens_limit_arg[Globals.Column], opens_clamp_range_name, opens_clamp_range, "", OO_NC, "", TR_NO_FLOAT))
          //----- If shorts test setup is present, check voltage_ps arguments for shorts:
          || (Shorts_limit_arg[Globals.Column] != TR_NO_FLOAT && types_used.Power && !validate_voltage_ps(method_name, TRUE, Test_pins_arg[Globals.Column], "Shorts_voltage", Shorts_voltage_arg[Globals.Column], "Shorts_limit", Shorts_limit_arg[Globals.Column], shorts_clamp_range_name, shorts_clamp_range, "", OO_NC, "", TR_NO_FLOAT))
          //----- Check Characterization arguments:
          || EVt_invalid_char_arguments(Characterization_enable_arg[Globals.Column], Characterization_enable_1_arg[Globals.Column], Characterization_enable_2_arg[Globals.Column], Characterization_enable_3_arg[Globals.Column], Characterization_enable_4_arg[Globals.Column], types_used.Power ? EVt_DUT_POWER : EVt_DUT_PINS, Globals.Column, __FILE__, __LINE__)) {
        PIter.SetResult(PARAM_FAIL); // Global result is set here as well.
        result = FALSE;
      } // End of if (EVt_both_limits_missing...
    } // End of if (Test_enable_arg...
    else
      PIter.SetResult(NO_TEST);
  }
  TM_result = PIter.GetFinalResult(); // UnLoadColumns executes here as well.
  return(TM_result);
} // End of OSpower::RTParamCheck


//############################################################## ParamCheck
//#  Parameter check function, to check integrity of user inputs.         #
//#########################################################################
boolean OSpower::ParamCheck() {
  const char *method_name = "OSpower";
  OSpower_ARGUMENT_ARRAYS;
  ev_OSP_Context Globals;
  EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, NULL,
                    Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg,
                    Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg,
                    Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
                    TM_OPENS, method_name, __FILE__, __LINE__, Test_result_arg, NULL);
  for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
    ProfilerTimer pt1("Column", __FILE__, __LINE__, evc_RunTime::GetTestColTitle(Globals.Column));
    //----- Check for correct pin types:
    if (EVt_incorrect_pin_type(Test_pins_arg[Globals.Column], EVt_DUT_OR_POWER, "Test_pins", Globals.Column, __FILE__, __LINE__))
      return(FALSE);

    ev_pintype_states_t types_used;
    boolean normal_pin = FALSE;
    if (Test_pins_arg[Globals.Column].Valid()) {
      (void)pin_type_mix(Test_pins_arg[Globals.Column], types_used, "OSpower_read_types", __FILE__, __LINE__);
      normal_pin = (boolean)(types_used.Normal || types_used.Muxed || types_used.Resource || types_used.DutTrigger 
                             || types_used.SyncClock || types_used.HighVoltagePin);
      boolean mixed_pin_types = (boolean)(normal_pin && types_used.CbitPin || normal_pin && types_used.Power || normal_pin && types_used.DCRef 
                                          || normal_pin && types_used.SerDesPin || types_used.CbitPin && types_used.Power 
                                          || types_used.CbitPin && types_used.DCRef || types_used.CbitPin && types_used.SerDesPin 
                                          || types_used.Power && types_used.DCRef || types_used.Power && types_used.SerDesPin 
                                          || types_used.DCRef && types_used.SerDesPin);

      //----- Check for mixed pin types:
      if (EVt_generic_param_check(mixed_pin_types, "Mixed pin types in Test_pins group.\n\tPlease separate groups using different columns.", Globals.Column, __FILE__, __LINE__))
        return(FALSE);
    } // End of if (Test_pins.Valid...

    if (normal_pin) {
      Globals.using_PMU = EVt_pmu_required_for_current(EVt_max_positive_value(Shorts_voltage_arg[Globals.Column], Opens_voltage_arg[Globals.Column]), Shorts_limit_arg[Globals.Column], Opens_limit_arg[Globals.Column], SERIAL, Test_pins_arg[Globals.Column]);

      //----- Check for correct pin types:
      if (EVt_incorrect_pin_type(Test_pins_arg[Globals.Column], EVt_DUT_PINS, "Test_pins", Globals.Column, __FILE__, __LINE__)
          //----- Check Shorts_voltage and Opens_voltage values:
          || EVt_invalid_float_value(Shorts_voltage_arg[Globals.Column], "Shorts_voltage", EVt_pmu_voltage_constraint(Globals.using_PMU), 0, "V", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          || EVt_invalid_float_value(Opens_voltage_arg[Globals.Column], "Opens_voltage", EVt_pmu_voltage_constraint(Globals.using_PMU), 0, "V", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check Shorts_limit value:
          || EVt_invalid_float_value(Shorts_limit_arg[Globals.Column], "Shorts_limit", EVt_pmu_current_constraint(FALSE, Globals.using_PMU), -3, "A", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check Opens_limit value:
          || EVt_invalid_float_value(Opens_limit_arg[Globals.Column], "Opens_limit", EVt_pmu_current_constraint(FALSE, Globals.using_PMU), -3, "A", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check Max_allowed_current value:
          || Globals.using_PMU && EVt_invalid_float_value(Max_allowed_current_arg[Globals.Column], "Max_allowed_current", EVt_pmu_current_constraint(FALSE, Globals.using_PMU), -3, "A", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check minimum clamp value:
          || Globals.using_PMU && EVt_invalid_minimum_clamp(Max_allowed_current_arg[Globals.Column], TRUE, Globals.Column, __FILE__, __LINE__)
          //----- Check Simulator_measurement value:
          || EVt_invalid_float_value(Simulator_measurement_arg[Globals.Column], "Simulator_measurement", EVt_pmu_current_constraint(FALSE, Globals.using_PMU), -3, "A", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check Analysis argument:
          || EVt_invalid_analysis_arguments(EVt_DUT_PINS, Globals.Column, __FILE__, __LINE__, DUT_SETUP_FAIL, SEARCH_FAIL, TIME_OUT_FAIL, REPAIRABLE))
        return(FALSE);
    }
    else {
      //----- Check for correct pin types:
      if (EVt_incorrect_pin_type(Test_pins_arg[Globals.Column], EVt_DUT_POWER, "Test_pins", Globals.Column, __FILE__, __LINE__)
          //----- Check Shorts_voltage and Opens_voltage values:
          || EVt_invalid_float_value(Shorts_voltage_arg[Globals.Column], "Shorts_voltage", get_vcc_register(), 0, "V", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          || EVt_invalid_float_value(Opens_voltage_arg[Globals.Column], "Opens_voltage", get_vcc_register(), 0, "V", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check Shorts_limit value:
          || EVt_invalid_float_value(Shorts_limit_arg[Globals.Column], "Shorts_limit", get_icc_max_register(), -3, "A", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check Opens_limit value:
          || EVt_invalid_float_value(Opens_limit_arg[Globals.Column], "Opens_limit", get_icc_max_register(), -3, "A", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check Max_allowed_current value:
          || EVt_invalid_float_value(Max_allowed_current_arg[Globals.Column], "Max_allowed_current", get_icc_max_register(), -3, "A", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check Simulator_measurement value:
          || EVt_invalid_float_value(Simulator_measurement_arg[Globals.Column], "Simulator_measurement", get_icc_max_register(), -3, "A", Test_pins_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
          //----- Check Analysis argument:
          || EVt_invalid_analysis_arguments(EVt_DUT_POWER, Globals.Column, __FILE__, __LINE__, DUT_SETUP_FAIL, SEARCH_FAIL, TIME_OUT_FAIL, REPAIRABLE))
        return(FALSE);
    }

    //----- Check Measurement_delay value:
    if (EVt_negative_meas_delay(Measurement_delay_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
        //----- Verify Levels_input is of type Levels:
        || EVt_invalid_levels_object((Levels*)Levels_setup_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
        //----- Check Measurement_averages argument:
        || EVt_invalid_averages(Measurement_averages_arg[Globals.Column], "Measurement_averages", Globals.Column, __FILE__, __LINE__))
      return(FALSE);
  } // ColIter loop

  //----- Check Analysis argument across columns:
  if (EVt_invalid_device_tool_selection(__FILE__, __LINE__))
    return(FALSE);
  return(TRUE);
} // End of OSpower::ParamCheck


//############################################################### MakeReady
//#  This function is executed at load time.                              #
//#########################################################################
void OSpower::MakeReady( EVt_MethodStages stage ) {
  OSpower_ARGUMENT_ARRAYS;

  EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, NULL,
                    Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg,
                    Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg,
                    Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
                    TM_OPENS, "OSpower", __FILE__, __LINE__, Test_result_arg, NULL);

  //############## Run common initialization routine:
  EVt_MakeReady_init(this, stage, Test_pins_arg, Levels_setup_arg, &ColIter);
} // End of OSpower::MakeReady


//############################################################### CompileDate
//#  The compile time stamp routine.  This function SHOULD NOT be modified. #
//###########################################################################
const char* OSpower::CompileDate() {
   return(__DATE__ " " __TIME__);
} // End of OSpower::CompileDate
